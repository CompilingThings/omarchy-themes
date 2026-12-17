// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Snow settles on ledges of broken basalt where the ice meets the shore.
namespace bank {
constexpr int S = 6, W = 342 * S + 1, H = 207 * S + 1;
struct Ledge {
    Img surface;
    std::vector<float> mask;
    float relief(float x, float z, bool east) {
        float a = x + (east ? 700 : 0), b = z + 18;
        float fold = fbm2(.024f * a, .031f * b, 5);
        float u = a + .28f * z + 12 * fold;
        float v = b - .16f * x + 3 * fbm2(.024f * a, .062f * b, 5);
        float line = east ? 394 + .27f * x + 42 * sm(137, 206, x) : 439 + .35f * x;
        float noise = fbm2(u * .019f, v * .042f, 6);
        float rough = sm(.16f, .53f, noise);
        float cut = sm(.41f, .65f, fold);
        float ridge = 0, amp = 31;
        u *= .017f;
        v *= .039f;
        for (int k = 0; k < 7; k++) {
            ridge += amp * (fabsf(n2(u, v) - .49f) - .149f);
            float m = u * 1.87f + v * .92f;
            v = v * 1.87f - u * .92f;
            u = m + 49;
            amp *= .47f;
        }
        return line + .44f * z + 52 * sm(253, 331, x) + .26f * fabsf(z - 48) + 21 * cut + (rough - .5f) * 23 +
               ridge * (.15f + .61f * rough) + 23 * (noise - .52f);
    }
    void draw(bool east) {
        surface = {W, H, std::vector<V3>(W * H)};
        mask.resize(W * H);
        constexpr int D = 195 * S;
        std::vector<float> dem(D * W), illum(D * W);
#pragma omp parallel for
        for (int j = 0; j < D; j++) {
            float horizon = 1000;
            for (int i = W - 1; i >= 0; i--) {
                float y = relief(float(i) / S, float(j) / S, east);
                dem[i + j * W] = y;
                illum[i + j * W] = sm(4, -.5f, y - horizon);
                horizon = fminf(horizon, y) + .34f / S;
            }
        }
#pragma omp parallel for schedule(static, 32)
        for (int i = 0; i < W; i++) {
            int d = std::min({8, i, W - i - 1});
            float x = float(i) / S;
            int bot = H;
            V3 prev{};
            float last = H;
            for (int j = D - 9; j >= 8; --j) {
                auto p = dem.data() + i + j * W;
                float y = *p;
                float h = (y - 333) * S;
                if (h > bot + 1) continue;
                float dx = d ? (p[1] - p[-1]) * S * .5f : 0;
                float dz = (p[W] - p[-W]) * S * .5f - .28f;
                V3 n = norm(v3(dx, 1, dz));
                float slope =
                    1 / sqrtf(1 + sq((p[d] - p[-d]) * .375f) + sq((p[8 * W] - p[-8 * W]) * .375f - .28f));
                float edge = sm(-.51f, .64f, p[d] + p[-d] + p[8 * W] + p[-8 * W] - 4 * y);
                float layer = fbm2(.18f * x, .32f * y, 5);
                float snow = sm(.27f, .69f, .39f * n.y + .44f * slope + .17f * edge + .11f * (layer - .5f));
                float light = sat(.83f * n.x + .51f * n.y - .09f * n.z) * illum[i + j * W];
                float water = gauss((x - (east ? 175 : 109)) / 121) * gauss((y - 417) / 75);
                float depth = sm(145, 27, float(j) / S);
                V3 rock = steel * (.007f + .014f * sq(layer) + .014f * edge);
                V3 crust = steel * (.15f + .19f * edge + .092f * layer);
                V3 c = mix(rock, crust, snow);
                float blue = (.06f + .31f * water) * (.25f + depth);
                c += mix(ice, frost, snow) * blue * (sq(light) + .18f * snow) * (.45f + .55f * edge);
                if (east)
                    c += brass * (gauss((y - 396) / 31) * gauss((x - 78) / 89) * (.012f + .24f * snow) *
                                  (.24f + .83f * n.y));
                c *= .55f + .45f * depth;
                int top = std::max(0, int(ceilf(h)));
                while (bot > top) {
                    --bot;
                    surface.p[i + bot * W] = mix(c, prev, sat((bot - h) / fmaxf(.001f, last - h)));
                    mask[i + bot * W] = 1;
                }
                prev = c;
                last = h;
            }
        }
    }
    V3 paint(float x, float y, V3 c) const {
        if (x > 341 || y < 333) return c;
        x *= S;
        y = (y - 333) * S;
        int i = x, j = y;
        auto p = surface.p.data() + i + j * W;
        auto a = mask.data() + i + j * W;
        float u = x - i, v = y - j;
        float alpha = mixf(mixf(a[0], a[1], u), mixf(a[W], a[W + 1], u), v);
        return c * (1 - alpha) + mix(mix(p[0], p[1], u), mix(p[W], p[W + 1], u), v);
    }
};
static Ledge east, west;
static void init() {
    east.draw(true);
    west.draw(false);
}
static V3 paint(float x, float y, V3 c) { return x < 480 ? west.paint(x, y, c) : east.paint(960 - x, y, c); }
} // namespace bank
