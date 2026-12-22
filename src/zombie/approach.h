// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace ridge {
// The two paths share the last few metres of the climb. Each strand
// of lamps gets its own small change of height and its own crosswind.
const night::Path climb = {entrance,       {-51, 47, -253}, {-12, 41, -245}, {48, 42, -248},
                           {89, 35, -227}, {76, 27, -203},  {27, 17, -174},  {-22, 9, -144},
                           {-33, 3, -116}, {6, -2, -102},   {43, -10, -93},  {82, -13, -82}};
const night::Path fork = {entrance,         {-65, 48, -255},  {-109, 43, -249},
                          {-156, 32, -221}, {-129, 25, -192}, {-91, 16, -173},
                          {-78, 9, -154},   {-95, 1, -121},   {-137, -5, -95}};
// Measure the distance to both trails in plan, then form a rock
// shelf at the height of the nearest switchback.
struct Segment {
    V3 a, d;
    float inv;
};
std::vector<Segment> roads;
struct Trail {
    float level, distance;
};
Trail nearest(float x, float z) {
    float d2 = 1e9f, h = 0;
    for (const auto &s : roads) {
        float u = x - s.a.x, v = z - s.a.z;
        float t = sat((u * s.d.x + v * s.d.z) * s.inv);
        float k = sq(u - s.d.x * t) + sq(v - s.d.z * t);
        if (k < d2) {
            h = s.a.y + s.d.y * t;
            d2 = k;
        }
    }
    return {h, sqrtf(d2)};
}
float height(float x, float z, Trail path) {
    float a = fbm2(x * .026f, z * .031f, 7);
    float b = fbm2(x * .13f + a * 1.86f, z * .11f + a * 1.36f, 5);
    float k = fbm2(x * .69f, z * .73f, 3);
    float y = -z * .234f - 30 + 22 * (a - .51f) + 8 * (b - .46f) + 2.6f * (k - .47f);
    y += sm(-110, -68, z) * sm(-12, -46, x) * 14;
    y -= sm(11, 76, x) * sm(14, 89, path.distance) * (.79f + .47f * (a - .39f)) * (166 + y);
    float h = 52 + 6 * (b - .48f) + 12 * (a - .53f);
    float r = sqrtf(sq(x - hub.x) + sq(z - hub.z));
    y = mixf(y, h, sm(101, 47, r));
    y -= sm(380, 458, -z) * (104 + 68 * b);
    float edge = sm(4, 17, path.distance);
    return mixf(path.level + .51f * (k - .5f) + .71f * (b - .37f), y, edge);
}
struct Point {
    V3 p, n;
    float distance;
};
struct Face {
    V3 n0, n1, n2;
    float a, b, c;
};
std::vector<Face> slope;
void tri(V3 a, V3 b, V3 c) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    p.Wv = norm(cross(p.U, p.Vv));
    prims.push_back(p);
}
void face(Point a, Point b, Point c) {
    tri(a.p, b.p, c.p);
    prims.back().seed = slope.size();
    slope.push_back({a.n, b.n, c.n, a.distance, b.distance, c.distance});
}
void shape() {
    constexpr int W = 521, H = 381;
    std::vector<Point> grid(W * H);
    for (int j = 0; j < H; j++) {
        float z = -52 * expf(j * 2.18f / (H - 1));
        for (int i = 0; i < W; i++) {
            float x = -z * (i * 1.75f / (W - 1) - .875f);
            Trail road = nearest(x, z);
            grid[j * W + i] = {v3(x, height(x, z, road), z), {}, road.distance};
        }
    }
    for (int j = 1; j < H - 1; j++)
        for (int i = 1; i < W - 1; i++) {
            int k = j * W + i;
            grid[k].n = norm(cross(grid[k + 1].p - grid[k - 1].p, grid[k + W].p - grid[k - W].p));
        }
    pen(ROCK, nightBlue);
    for (int j = 2; j < H - 1; j++)
        for (int i = 2; i < W - 1; i++) {
            int k = j * W + i;
            face(grid[k - 1], grid[k], grid[k - W]);
            face(grid[k - W - 1], grid[k - 1], grid[k - W]);
        }
}
void earth(const Prim &pr, const Hit &hit, V3 p, Surf &s) {
    if (pr.mat == REED)
        return;
    float road = 0;
    if (pr.type == TRI) {
        const Face &f = slope[pr.seed];
        float u = hit.lp.x, v = hit.lp.y, w = 1 - u - v;
        s.n = norm(f.n0 * w + f.n1 * u + f.n2 * v);
        road = sm(7, 2.5f, f.a * w + f.b * u + f.c * v);
    }
    float a = fbm3(p * v3(.24f, .32f, .29f), 5);
    float b = fbm3(p * 1.52f + v3(a, a, a), 4);
    float c = fbm3(p * v3(8, 6, 4), 3);
    float frost = sat(s.n.y) * sm(.42f, .73f, .64f * a + .36f * b);
    s.alb = mix(midnight, nightBlue, .71f * b + .29f * a) * (.49f + .82f * c);
    s.alb += lavender * (.43f * frost);
    V3 hue = mix(ice, rose, sm(16, 52, p.y));
    s.emis += hue * (road * (.048f + .31f * sm(.29f, .74f, b)) * (.49f + .75f * c));
    s.emis += blue * (.021f * a + .014f * frost);
}
void flora() {
    Rng rng{7931};
    auto r = [&]() { return rng.f(); };
    for (int i = 0; i < 9400; i++) {
        float z = -61 - 241 * sq(r());
        float x = -z * (r() * 1.52f - .76f);
        Trail path = nearest(x, z);
        if (path.distance < 4)
            continue;
        V3 p = v3(x, height(x, z, path), z);
        float y = view(p).y;
        if (y > 587 || y < 235)
            continue;
        float v = fbm2(.27f * x, .24f * z, 4);
        if (v < .38f)
            continue;
        if (r() < .23f) {
            pen(ROCK, nightBlue);
            float w = (.1f + sq(r()) * 2.66f) * (.36f + sm(4, 21, path.distance));
            ell(p, v3(w, w * (.24f + .55f * r()), w * .62f), r() * PI);
            continue;
        }
        float bank = sm(-139, -77, z) * sm(433, 511, y);
        float h = (.55f + 3.1f * sq(r())) * (.73f + .56f * v) * (1 + 1.45f * bank);
        V3 hue = r() < .33f ? rose : ice;
        bool seed = r() < .22f;
        for (int j = 0; j < 8; j++) {
            V3 a = p + v3(r() - .5f, -.39f, r() - .5f);
            float height = (.49f + .94f * r()) * h;
            float lean = (r() - .71f) * height;
            V3 c = a + v3(lean, height, (r() - .48f) * .52f);
            V3 b = mix(a, c, .63f) - X * (.26f * lean) + UP * (.09f * height);
            V3 w = X * (.016f + .029f * r());
            pen(REED, mix(midnight, nightBlue, r()));
            penEmis = blue * (.005f + .047f * sq(r()));
            tri(a - w, b + w, a + w);
            tri(a - w, b + w, b - w);
            tri(b - w, b + w, c);
            if (seed && j < 3) {
                float size = .036f + .072f * r();
                lit(hue * (.26f + 1.42f * sq(r())));
                V3 n = norm(c - b);
                rcone(c, c + n * (size * 1.95f), size * .55f, size);
                if (bank > .32f) {
                    for (int k = 1; k < 5; k++) {
                        V3 q = c - n * (size * 3.f * k);
                        V3 side = cross(n, Z) * (k % 2 == 0 ? 1.f : -1.f);
                        lit(hue * (.16f + .62f * sq(r())));
                        rcone(q, q + (n + side * .86f) * (size * 1.72f), size * .21f, size * .66f);
                    }
                }
            }
        }
    }
}
void procession(const night::Path &road, int count, int seed) {
    Rng rng{hsh(seed)};
    auto r = [&]() { return rng.f(); };
    for (int i = 0; i < count; i++) {
        float t = (i + .89f * r()) / count;
        V3 p = road(t);
        V3 d = norm(road(t - .001f) - road(t + .001f));
        V3 side = norm(cross(d, UP));
        float w = night::dust(rng) * 1.78f;
        float h = 2.26f + sq(r()) * 1.73f + .74f * sinf(36 * t) + sm(.32f, 0, t) * 2.7f;
        if (r() < .165f) {
            w *= 1.88f;
            h += 1.71f + 4 * sq(r());
        }
        p += UP * h + side * w;
        float sz = (.11f + .74f * powf(r(), 4) + .21f * r()) * (1 - .16f * t);
        float k = sm(.74f, .06f, t + .14f * night::dust(rng));
        V3 tone = mix(mix(ice, blue, r() * .63f), mix(rose, pearl, r()), k);
        pen(SIGNAL, {}, 0);
        penEmis = tone * (1.1f + 7.64f * sq(r()));
        sph(p, sz);
        V3 halo = view(p);
        float width = F * sz / halo.z;
        halo.z = 0;
        night::gem(halo, width * .66f, penEmis * .31f, sz > .53f ? 1.6f : 0);
        night::dotlight(halo, width * 2.4f, penEmis * .051f);
        lit(pearl * .12f + tone * 1.46f);
        V3 q = p - d * (sz * 1.9f);
        rcone(q, p, sz * .16f, sz * .72f);
        if (sz > .72f && r() < .46f) {
            lit(tone * .72f);
            rcone(q - d * sz * 2.1f, q, sz * .062f, sz * .21f);
            sph(q - d * sz * 3, sz * .15f);
        }
        if (i % 13 == 5) {
            lamp(p - UP * (sz + .34f), tone * 69, -UP, .12f, .91f, .38f);
        }
    }
}
// The phosphor fades slowly enough to keep a trace of the switchbacks.
void traces(const night::Path &road, int count, int seed) {
    Rng rng{hsh(seed)};
    auto r = [&]() { return rng.f(); };
    for (int j = 0; j < count; j++) {
        float phase = r() * 2 * PI;
        float lift = 1.9f + 2.2f * r();
        float w = night::dust(rng) * 2.63f;
        float power = .035f + .19f * sq(r());
        V3 cool = mix(blue, ice, r()), warm = mix(rose, pearl, r() * .8f);
        V3 a{};
        for (int i = 0; i <= 280; i++) {
            float t = float(i) / 280;
            V3 d = norm(road(t - .001f) - road(t + .001f)), side = norm(cross(d, UP));
            float h = lift + .81f * sinf(36 * t) + 1.14f * sinf(29 * t + phase) + sm(.32f, 0, t) * 2.7f;
            V3 b = view(road(t) + UP * h + side * (w + sinf(32 * t + phase)));
            b.z = 0;
            if (i) {
                float fade = sm(0, .045f, t) * (.46f + .68f * sq(sinf(17 * t + phase)));
                V3 col = mix(cool, warm, sm(.61f, .11f, t)) * (power * fade);
                night::silk(a, b, .146f, col);
                if (j % 4 == 1)
                    night::silk(a, b, 1.16f, col * .24f);
            }
            a = b;
        }
    }
}
void approach() {
    for (auto path : {&climb, &fork}) {
        V3 a = (*path)(0);
        for (int i = 1; i <= 65; i++) {
            V3 b = (*path)(i / 65.f), d = b - a;
            roads.push_back({a, d, 1 / (sq(d.x) + sq(d.z))});
            a = b;
        }
    }
    shape();
    flora();
    night::scale = 4;
    night::plate.w = 960 * night::scale;
    night::plate.h = 540 * night::scale;
    night::plate.p.resize(night::plate.w * night::plate.h);
    traces(climb, 36, 77);
    traces(fork, 21, 1472);
    procession(climb, 445, 827);
    procession(fork, 138, 319);
}
} // namespace ridge
