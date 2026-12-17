// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Screen-space bins keep the drifting snow and the two kinds of spray
// (sheets shedding drops, and droplets thrown up at impact) independent.
namespace air {
constexpr int side = 6;
struct Drop {
    float x, y, rx, ry, slope;
    V3 colour;
};
static std::vector<Drop> bins[540 / side][960 / side];
static void place(float x, float y, float rx, float ry, float slope, V3 colour) {
    float dx = rx + ry * fabsf(slope);
    Drop d{x, y, 1 / rx, 1 / ry, slope, colour};
    for (int j = std::max(0, int((y - ry) / side)); j <= std::min(540 / side - 1, int((y + ry) / side)); j++)
        for (int i = std::max(0, int((x - dx) / side)); i <= std::min(960 / side - 1, int((x + dx) / side));
             i++)
            bins[j][i].push_back(d);
}
static void init() {
    Rng rng{254048};
    for (auto &f : feeds) {
        if (f.size < .11f) continue;
        for (int j = 0; j < 15300 * sq(f.size); j++) {
            float x, y, tilt;
            float t = rng.f(), r = (.063f + .54f * sq(rng.f())) * f.size;
            float length = f.fall;
            float aim = water::impact(length);
            if (j % 3 != 0) {
                float base = (rng.f() - .5f) * 135 - aim;
                float height = 6 + 91 * sq(rng.f());
                x = base + (rng.f() - .5f) * 112 * t;
                y = length + .108f * aim - 4 * height * t * (1 - t);
                y += (rng.f() - .51f) * 43 + 13 * sinf(base * .062f);
                tilt = -.23f + .64f * rng.f();
            } else {
                float flow = t * water::flight(length);
                float launch = -56 + (rng.f() - .66f) * (5 + 55 * flow);
                if (j % 4 == 1) launch = 53 + (rng.f() - .5f) * (12 + 16 * flow);
                x = launch - (water::reach + 42 * (rng.f() - .5f)) * flow;
                y = water::launch + water::gravity * sq(flow) - .108f * x +
                    (rng.f() - .47f) * (14 + 31 * flow);
                tilt = -.37f / (.36f + flow);
            }
            float power = .27f + 3.88f * sq(rng.f());
            place(f.x + x * f.size * f.dir, f.y + y * f.size, r, r * (.8f + t), tilt * f.dir, frost * power);
        }
    }
    for (int i = 0; i < 20800; i++) {
        float x = 960 * rng.f(), y = 540 * rng.f();
        float n = fbm2(x * .015f, y * .022f, 4);
        float size = .082f + .31f * sq(rng.f()) + .61f * sq(sq(sq(rng.f())));
        float value = (.082f + 1.48f * sq(rng.f())) * sm(.16f, .61f, n) * sm(6, 57, y);
        place(x, y, size, size * (.91f + rng.f()), -.29f - .95f * n, frost * value);
    }
}
static V3 paint(float x, float y, V3 c) {
    float gap = gauss((x - 378) / 178);
    float air = gauss((y - 230) / 139);
    float a = fbm2(.011f * x, .025f * y + .008f * x, 5);
    float n = fbm2(x * .024f, y * .053f + .026f * x + 3.4f * a, 6);
    float v = sm(.33f, .72f, n * .59f + a * .41f);
    float gust = (.31f + v * .74f) * gap * air;
    float veil = gauss((y - 155 + .39f * (x - 306) + 45 * (a - .48f)) / 51) * sm(.35f, .67f, n) *
                 gauss((x - 327) / 217);
    c += frost * (veil * .24f);
    float wall = gauss((x - 372) / 76) * gauss((y - 288) / 55);
    float haze = .39f * gust + .56f * wall + .25f * sq(v) * gauss((y - 255) / 158);
    V3 light = mix(frost * .32f, frost * .61f + gold * .23f, air * gap);
    c = mix(c, light, sat(haze));
    for (auto &d : bins[int(y) / side][int(x) / side]) {
        float u = (x - d.x - (y - d.y) * d.slope) * d.rx;
        float v = (y - d.y) * d.ry;
        c += d.colour * sm(1, .021f, u * u + v * v);
    }
    return c;
}
} // namespace air
