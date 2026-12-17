// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
// The near ridges are painted in depth order. They share one texture for
// the two sides of the gorge, with finer sampling than the output image.
namespace gorge {
constexpr int S = 6, W = 390 * S, H = 460 * S;
struct Ridge {
    std::vector<V3> light;
    std::vector<float> cover;
    int side;
    float high(float x, int k) const {
        using alps::Knot;
        static const Knot crag[] = {{0, 212},   {39, 223},  {52, 261},  {76, 266},  {121, 303},
                                    {146, 369}, {171, 391}, {190, 442}, {235, 466}, {310, 571}};
        static const Knot bluff[] = {{0, 115},   {20, 141},  {44, 152},  {77, 205},  {101, 252}, {105, 349},
                                     {153, 396}, {161, 461}, {201, 506}, {275, 531}, {355, 589}};
        static const Knot wood[] = {{0, 395},   {48, 428},  {111, 423}, {155, 478}, {208, 502},
                                    {223, 510}, {312, 516}, {356, 543}, {373, 592}};
        static const Knot wood2[] = {{0, 365},   {59, 371},  {107, 432}, {121, 463}, {171, 516},
                                     {213, 535}, {274, 553}, {332, 581}, {373, 615}};
        if (k == 0) return side ? alps::through(bluff, x) : alps::through(crag, x);
        return side ? alps::through(wood2, x) : alps::through(wood, x);
    }
    void pixel(int x, int y, V3 c, float a = 1) {
        if (unsigned(x) >= W || unsigned(y) >= H) return;
        int i = y * W + x;
        light[i] = mix(light[i], c, a);
        cover[i] += a * (1 - cover[i]);
    }
    void branch(float x, float y, float dx, float dy, float width, V3 col) {
        float l = fmaxf(.5f, sqrtf(dx * dx + dy * dy));
        int n = ceilf(l * 1.14f);
        for (int j = 0; j <= n; j++) {
            float t = float(j) / n;
            float cx = x + dx * t, cy = y + dy * t;
            float r = width * (1 - .78f * t);
            int a = ceilf(r);
            for (int i = int(cx) - a; i <= int(cx) + a; i++)
                for (int k = int(cy) - a; k <= int(cy) + a; k++) {
                    float d = (sq(i - cx) + sq(k - cy)) / (r + .62f);
                    if (d < r + .62f) pixel(i, k, col, sat(r + .63f - d));
                }
        }
    }
    void fir(float x, float y, float h, int k, float lit, Rng &r) {
        float lean = (r.f() - .5f) * h * .13f;
        V3 rim = mix(ice, brass, sm(220, 450, y / S)) * (.018f + .27f * lit);
        V3 dark = steel * ((k ? .0029f : .008f) + lit * .014);
        branch(x, y, lean, -h, h * .011f + .19f, dark + rim * .066);
        float width = (.10f + .112f * r.f()) * h;
        int n = 12 + h * .092f;
        float crown = .76f + r.f() * .18f;
        for (int i = 0; i < n; i++) {
            float z = 1 - crown * (1 - (i + .9f) / n);
            float dx = lean * z, dy = -h * z;
            for (int side : {-1, 1}) {
                float reach = width * powf(1.01f - z, .74f) * (.34f + .88f * r.f());
                float angle = r.f() * .63f + .21f;
                V3 c = dark + rim * sq(r.f()) * sq(z) * (side == 1 ? .74f : .14f);
                branch(x + dx, y + dy, side * reach, reach * angle, reach * .054f + .21f, c * .71f);
                int count = 3 + reach * .23f;
                for (int m = 0; m < count; m++) {
                    float t = r.f();
                    float w = reach * (.12f + .42f * r.f()) * (1.1f - t);
                    float px = x + dx + t * side * reach, py = y + dy + t * angle * reach;
                    float wx = side * w * (.14f + .89f * r.f()), wy = w * (r.f() * 1.5f - .72f);
                    float shade = .53f + .77f * r.f();
                    branch(px, py, wx, wy, .16f + w * .112f, c * shade);
                    if (w > 2.8f) {
                        // Split the nearest boughs into tufts of needles.
                        Rng leaf{hsh(unsigned(m + 715 * i + 112 * int(h)))};
                        for (int j = 0; j < 9; j++) {
                            float q = leaf.f();
                            float reach = (.35f + .4f * leaf.f()) * w * (1 - .72f * q);
                            float angle = leaf.f() * 2.2f - 1.29f;
                            float len = side * reach * cosf(angle);
                            V3 needles =
                                c * shade * (.4f + .83f * leaf.f()) + rim * (sq(z) * .18f * sq(leaf.f()));
                            branch(px + q * wx, py + q * wy, len, reach * sinf(angle), .33f + reach * .054f,
                                   needles);
                        }
                    }
                }
            }
        }
    }
    float relief(float x, float z, int layer) const {
        float r = x + side * 197, b = z + 671 * layer;
        float u = r - .34f * z + 31 * (fbm2(r * .013f, b * .017f, 4) - .5f);
        float v = b + .32f * r + 8 * fbm2(r * .032f, b * .019f, 4);
        float h = high(fmaxf(0, x - .24f * z), layer);
        float flutes = 0;
        float amp = 47 - 25 * layer;
        float p = u * .032f, q = v * .027f;
        for (int i = 0; i < 7; i++) {
            flutes += amp * (fabsf(n2(p, q) - .46f) - .138f);
            float t = p * 1.94f - q * .73f;
            q = q * 1.94f + p * .73f;
            p = t + 13;
            amp *= .507f;
        }
        h += flutes + (layer ? 20 : 47) * (fbm2(u * .026f, v * .017f, 5) - .51f);
        h += 1.67f * (n2(u * .029f, v * .25f) - .5f);
        return (h + z * 1.56f - 80) * S;
    }
    void draw(int which) {
        side = which;
        light.resize(size_t(W) * H);
        cover.resize(size_t(W) * H);
        Rng rng{12030u + 564u * which};
        for (int k = 0; k < 2; k++) {
            std::vector<float> prev(W), cur(W), next(W);
            for (int i = 0; i < W; i++)
                cur[i] = relief(float(i) / S, 0, k);
            prev = cur;
            for (float z = 0; z < (k ? 181 : 446); z += 1.f / S) {
                for (int i = 0; i < W; i++)
                    next[i] = relief(float(i) / S, z + 1.f / S, k);
                for (int i = 0; i < W; i++) {
                    float h = cur[i];
                    if (h >= H + 85 || h < 0) continue;
                    float px = float(i) / S, py = h / S + 80;
                    float dx = (cur[std::min(i + 1, W - 1)] - cur[std::max(i - 1, 0)]) * .5f;
                    float dz = (next[i] - prev[i]) * .5f;
                    V3 N = norm(v3(dx, 1, dz - .67f));
                    float l = sat(.83f * N.x + .39f * N.y - .34f * N.z);
                    float ao =
                        sat(.55f + .067f * (cur[std::min(i + 12, W - 1)] + cur[std::max(i - 12, 0)] - 2 * h));
                    float g = fbm2(px * .073f, py * .154f, 5);
                    float v = fbm2(px * .022f, z * .034f, 3);
                    float depth = sm(0, 230, z);
                    float cliff = sm(.58, .13, N.y + v * .19f);
                    float ambient = .032f + .017f * ao + .014f * g;
                    V3 base = mix(soot, steel, cliff);
                    V3 rim = mix(ice, brass, sm(245, 411, py - 23 * side));
                    float strength = (k ? .093f : .225f) * (.75f + g) * (1 - .81f * depth);
                    V3 col = base * (ambient * (.6f + .8f * cliff) * (.46f + v) * (k ? .21f : .51f));
                    col += rim * (sq(l) * ao * strength * (.27f + .73f * cliff));
                    if (!k) {
                        float bounce = gauss((py - crest(side ? 960 - px : px)) / 56);
                        col += ice * (.104f * bounce * gauss(z / 92) * (.41f + v));
                        col += steel * (.042f * gauss(z / 112) * (.51f + v));
                        col += signal * (gauss((py - 415) / 49) * gauss((px - 179) / 64) * .016f);
                    }
                    for (int j = fmaxf(0, floorf(h)); j <= fmaxf(h, next[i]) && j < H; j++)
                        pixel(i, j, col);
                    if (i > 2 && i < W - 2 && dz > 0 && v > .26f &&
                        rng.f() < (k ? .00155f : .0045f) * sm(.18f, .77f, N.y)) {
                        float tall = (k ? 21 : 4) * (1 + sm(4, 130, z) * .77f) * (.48f + .85f * rng.f());
                        fir(i, h, tall * S, k, (.13f + .55f * l) * ao, rng);
                    }
                }
                std::swap(prev, cur);
                std::swap(next, cur);
            }
        }
        // A few tall crowns within reach of the lookout.
        for (int j = 0; j < 36; j++) {
            float x = rng.f() * (side ? 187 : 318);
            float h = (.62f + .74f * rng.f()) * (side ? 155 - x * .35f : 122 - x * .17f);
            fir(x * S, (468 + 22 * rng.f()) * S, h * S, 1, .18f + rng.f() * .51f, rng);
        }
    }
    V3 over(float x, float y, V3 c) const {
        x *= S;
        y = (y - 80) * S;
        if (x < 0 || x >= W - 1 || y < 0) return c;
        y = fminf(y, H - 1.001f);
        int i = int(y) * W + int(x);
        float u = fr(x), v = fr(y);
        auto at = [&](int n) { return light[n] + c * (1 - cover[n]); };
        return mix(mix(at(i), at(i + 1), u), mix(at(i + W), at(i + W + 1), u), v);
    }
};
static Ridge ridges[2];
static void init() {
#pragma omp parallel for
    for (int i = 0; i < 2; i++)
        ridges[i].draw(i);
}
static V3 paint(float x, float y, V3 c) {
    if (x > 480) return ridges[1].over(960 - x, y, c);
    return ridges[0].over(x, y, c);
}
} // namespace gorge
