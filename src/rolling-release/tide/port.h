// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The town occupies three reefs. All dimensions are in world space, including
// the signal lens, so low rays from the water catch the underside of the quays.
namespace port {
enum Finish { ENAMEL, GLASS, ROCK, SHINE, CERAMIC, LAMP, IRON };
static const V3 bronze = mix(RED, BACKGROUND, .64f);
static const V3 slate = mix(BLUE, BACKGROUND, .36f);
static const V3 gilt = YELLOW * v3(1.65f, 1.05f, .67f);
static const V3 vermilion = RED * v3(1.40f, .49f, .26f);
static const V3 mint = BLUE * v3(.46f, 1.8f, 1.48f);
static const V3 lens = {190, 148.25f, 900};

static V3 rise(float y) { return {0, y, 0}; }
static V3 polar(float a, float r) { return {r * cosf(a), 0, r * sinf(a)}; }
static V3 station(float x, float y, float z) { return {(x - 480) * z / 720, y, z}; }
static void shine(V3 c) { pen(SHINE, c); }
static void light(V3 point, float r, V3 c) {
    shine(c);
    sph(point, r);
}
static void post(V3 a, float h, float size, V3 hue) {
    V3 p = a + rise(h);
    auto band = [&](float low, float high, float r, int mat, V3 col) {
        pen(mat, col);
        cyl(p + rise(size * low), p + rise(size * high), size * r);
    };
    pen(ENAMEL, FOREGROUND);
    cyl(a, p, size * .29f);
    cyl(a, a + rise(.32f * h), size * .54f);
    band(-.91f, -.63f, 1.06f, IRON, bronze);
    band(-.63f, .83f, .78f, LAMP, hue);
    band(.83f, 1.11f, 1.28f, IRON, bronze);
    band(1.11f, 1.91f, .38f, ENAMEL, bronze);
    for (int i = 0; i < 4; i++) {
        V3 q = p + polar(.4f + i * PI * .5f, size * .82f);
        cyl(q - rise(.64f * size), q + rise(.87f * size), size * .096f);
    }
}
static void chimney(V3 foot, float h) {
    pen(ENAMEL, slate);
    cyl(foot, foot + rise(h), .13f);
    for (int k = 1; k < 4; k++) {
        V3 p = foot + rise(h * .2f * k);
        cyl(p, p + rise(.53f), .32f);
    }
    light(foot + rise(h), .31f, vermilion * 5);
}

// The tower is built as a stack of galleries and converging ribs.
static void lantern() {
    V3 o = {lens.x, 0, lens.z};
    auto section = [&](float a, float b, float r, V3 col, int surface = ENAMEL) {
        pen(surface, col);
        cyl(o + rise(a), o + rise(b), r);
    };
    section(-2, 71, 19, slate, GLASS);
    section(71, 75, 17, bronze, GLASS);
    section(75, 78, 16.5f, gilt * 1.68f, LAMP);
    section(78, 81, 18, bronze);
    section(81, 81.6f, 18, vermilion * 2.05f, SHINE);
    section(81.6f, 83, 13.2f, FOREGROUND);
    section(83, 85, 14, bronze);
    auto radius = [](float t) { return 4.51f + 6.63f * sq(1 - t); };
    for (int i = 0; i < 220; i++) {
        float t = i / 220.f;
        V3 col = (i / 44) % 2 ? RED * v3(1.1f, .15f, .15f) : FOREGROUND;
        section(85 + .25f * i, 85.26f + .25f * i, radius(t), col, CERAMIC);
        if (i % 44 == 0)
            section(85 + .25f * i, 85.48f + .25f * i, radius(t) + .25f, bronze, IRON);
    }
    for (int i = 0; i < 5; i++) {
        float t = .1f + .2f * i, a = -1.75f + .19f * i;
        V3 p = o + rise(85 + t * 55) + polar(a, radius(t)), n = polar(a, 1);
        pen(IRON, bronze);
        cyl(p - n * .55f, p + n * .62f, 1.33f);
        shine(gilt * 1.46f);
        cyl(p + n * .58f, p + n * .66f, .85f);
        pen(ENAMEL, slate);
        cyl(p + n * .68f - rise(1), p + n * .68f + rise(1), .1f);
    }
    for (int k = 0; k < 12; k++) {
        float a = 2 * PI * k / 12 + .1f;
        auto rib = [&](float t) { return o + polar(a, radius(t) + .08f) + rise(85 + t * 55); };
        for (int i = 0; i < 8; i++) {
            pen(ENAMEL, bronze * .47f);
            cyl(rib(i / 8.f), rib((i + 1) / 8.f), .36f);
            if (k % 2 == 0) {
                shine(gilt * 1.54f);
                cyl(rib(i / 8.f) + polar(a, .37f), rib((i + 1) / 8.f) + polar(a, .37f), .11f);
            }
        }
        V3 p = o + polar(a, 16.55f);
        pen(ENAMEL, bronze);
        beam(p + rise(79), o + polar(a, 19) + rise(56), .81f, 1.1f);
        post(p + rise(81), 1.6f, .6f, gilt * 5);
        p = o + polar(a, 4.36f);
        pen(IRON, bronze);
        cyl(p + rise(143), p + rise(153), .23f);
        light(p + rise(142), .4f, gilt * 3);
    }
    section(134, 135, 4.8f, bronze);
    section(136, 141, 5.14f, bronze);
    section(138.5f, 139, 5.31f, gilt * 1.3f, SHINE);
    section(140, 141.3f, 6.56f, RED);
    section(141, 142, 8.1f, slate);
    section(142, 143, 7.52f, FOREGROUND);
    section(143, 144, 5.37f, bronze);
    section(144, 152, 3.81f, vermilion * 2.8f, LAMP);
    light(lens, 3.95f, gilt * 19);
    for (int i = 0; i < 3; i++)
        section(145.4f + i * 2.86f, 145.55f + i * 2.86f, 4.49f, bronze, IRON);
    section(152, 153, 6.32f, slate);
    section(153, 153.5f, 6.13f, gilt * 1.6f, SHINE);
    for (int i = 0; i < 10; i++)
        section(153.5f + .46f * i, 154 + .46f * i, 6 - .47f * i, RED);
    chimney(o + rise(157), 7);
    for (int k = 0; k < 4; k++)
        for (int i = 0; i < 32; i++) {
            float a = i * PI / 16;
            pen(IRON, bronze);
            V3 p = o + rise((k < 2 ? 142.9f : 81.5f) + 1.97f * (k % 2));
            float r = k < 2 ? 7.65f : 17.61f;
            cyl(p + polar(a, r), p + polar(a + PI / 16, r), .15f);
            if (!(k % 2))
                cyl(p + polar(a, r), p + rise(2) + polar(a, r), .11f);
        }
}

static void block(Rng &g, V3 p, float w, float d, float h, float yaw) {
    float r = g.f();
    V3 brick = mix(slate * .31f, bronze, r) * (.4f + g.f());
    auto floor = [&](float y0, float y1, float extent, V3 c, int mat = ENAMEL) {
        pen(mat, c);
        boxY(p + rise((y0 + y1) * .5f), v3(extent * w, (y1 - y0) * .5f, extent * d), yaw);
    };
    floor(-1, h, 1, brick, GLASS);
    floor(h - .31f, h + .52f, 1.09f, mix(brick, RED, .24f));
    if (g.f() < .42f)
        floor(h - .7f, h - .32f, 1.03f, mix(gilt, vermilion, g.f()) * (.15f + .63f * sq(g.f())), SHINE);
    if (g.f() < .67f) {
        float top = h + .81f + g.f() * 3;
        floor(h + .31f, top, .67f, slate * .41f);
        if (g.f() < .51f)
            chimney(p + rise(top), 2.41f + 6 * g.f());
    }
    if (g.f() < .44f) {
        V3 q = p - polar(yaw + PI * .5f, d);
        for (int s : {-1, 1}) {
            V3 f = q + polar(yaw, s * w);
            pen(ENAMEL, bronze);
            cyl(f + rise(1), f + rise(h), .32f);
            if (g.f() < .28f) {
                shine(g.f() < .36f ? mint * .59f : vermilion * .91f);
                cyl(f + rise(h * .51f), f + rise(h - .53f), .36f);
            }
        }
    }
}

static void reef(Rng &g, V3 o, float w, float d, float h, float yaw) {
    // Columns meet the water in broken fans. Houses step up the slope
    // behind the outside stair of dark stone.
    V3 u = polar(yaw, 1), v = polar(yaw + PI * .5f, 1);
    for (int i = 0; i < int(5 * w); i++) {
        float t = sqrtf(g.f()), a = g.f() * PI * 2;
        float r = t * (1 + .05f * sinf(a * 11) + .09f * cosf(a * 4));
        V3 p = o + (u * (w * cosf(a)) + v * (d * sinf(a))) * r;
        float height = 2 + h * sm(1.25f, .04f, r) * (.61f + .42f * g.f());
        float radius = 1.52f + 4 * sq(g.f());
        pen(ROCK, mix(slate, bronze, g.f()) * (.28f + .51f * g.f()));
        int id = boxY(p + rise(height * .5f - 1), v3(radius, height * .5f + 1, radius * .86f), yaw + g.f());
        prims[id].cut = 1;
        prims[id].cutA = g.f() - .5f;
        prims[id].cutB = g.f() - .5f;
    }
    for (int j = -8; j <= 9; j++)
        for (int i = -12; i <= 12; i++) {
            float x = (i + g.f() * .23f) * 8.4f;
            float z = (j + g.f() * .23f) * 7.7f;
            float r = sqrtf(sq(x / w) + sq(z / d));
            if (r > .94f + .09f * sinf(x * .18f) || g.f() < .11f)
                continue;
            V3 p = o + u * x + v * z;
            float floor = h * sm(1.18f, -.09f, r) * (.81f + .22f * g.f());
            float height = 4.25f + (10 + 13 * sm(0, 70, h)) * sq(g.f());
            if (h > 45 && r > .3f && r < .67f && g.f() > .92f)
                height += 12 + 12 * g.f();
            block(g, p, 2.3f + 1.71f * g.f(), 2.23f + 1.43f * g.f(), floor + height, yaw);
        }
}

static void crane(V3 p, float dir, float span) {
    V3 a = p + rise(span * .73f);
    V3 b = a + v3(dir * span, span * .32f, 0);
    V3 c = a + rise(span * .43f);
    V3 d = a - v3(dir * span * .4f, 0, 0);
    pen(ENAMEL, bronze);
    for (int s : {-1, 1}) {
        beam(p + v3(3 * s, 0, 0), a, .64f, .91f);
        beam(a + v3(1.5f * s, 0, 0), c, .38f, .58f);
    }
    beam(a, d, 1, .94f);
    boxY(d, {2.4f, 2.8f, 1.8f}, 0);
    beam(a, b, .7f, .82f);
    boxY(a, {2.2f, 2.1f, 2}, 0);
    cyl(c, b, .16f);
    cyl(c, d, .22f);
    cyl(c, mix(a, b, .63f), .14f);
    cyl(b, b - rise(span * .72f), .13f);
    pen(IRON, FOREGROUND);
    for (int k = 0; k < 14; k++) {
        V3 q = mix(a, b, k / 14.f), r = mix(a, b, (k + 1) / 14.f);
        cyl(q + rise(1.25f), r + rise(1.25f), .21f);
        cyl(q + rise(1.25f), r - rise(.26f), .1f);
    }
    pen(IRON, bronze);
    cyl(b - rise(span * .67f), b - rise(span * .72f), .63f);
    light(c, .49f, vermilion * 6.7f);
    light(b, .36f, gilt * 5);
    shine(gilt * 1.4f);
    boxY(a - v3(0, 0, 2), {1.4f, .51f, .16f}, 0);
}
static void dock(V3 a, V3 b, float h) {
    pen(IRON, slate * .6f);
    beam(a + rise(h - 1.35f), b + rise(h - 1.35f), 1.35f, 3);
    shine(vermilion * .88f);
    beam(a + rise(h - .78f), b + rise(h - .78f), .24f, 3.1f);
    int n = int(len(b - a) / 4);
    for (int i = 0; i <= n; i++) {
        V3 p = mix(a, b, float(i) / n) - v3(0, 0, 2.1f);
        pen(ENAMEL, bronze);
        cyl(p - rise(1), p + rise(h + .37f), .7f);
        if (i % 2 == 0)
            post(p + rise(h), 2.9f, .77f, gilt * 10);
        else
            light(p + rise(h - 1) - v3(0, 0, 1.2f), .31f, mint * 3);
    }
}
static void viaduct(V3 a, V3 b, float h) {
    // The elevated train curves around the rock on a succession of short piers.
    auto curve = [&](float t) { return mix(a, b, t) + v3(0, h * (1 - sq(2 * t - 1)), -14.f * t * (1 - t)); };
    for (int j = 0; j < 32; j++) {
        V3 p = curve(j / 32.f), q = curve((j + 1) / 32.f);
        pen(IRON, bronze * .48f);
        beam(p, q, 1.57f, 2.26f);
        V3 n = norm(cross(q - p, rise(1))) * -2.34f;
        cyl(p + n + rise(1.94f), q + n + rise(1.94f), .12f);
        cyl(p + n, q + n + rise(1.94f), .12f);
        cyl(p + n, q + n, .14f);
        cyl(p + n, p + n + rise(1.94f), .11f);
        shine(gilt * 1.87f);
        beam(p + rise(.55f), q + rise(.55f), .25f, 2.37f);
        if (h > 8 && j >= 12 && j < 19) {
            V3 r = p + rise(3.09f), s = q + rise(3.09f);
            pen(ENAMEL, RED);
            beam(r, s, 1.42f, 1.71f);
            pen(IRON, slate);
            beam(r + rise(1.11f), s + rise(1.11f), .31f, 1.85f);
            shine(gilt * 2.86f);
            beam(mix(r, s, .14f), mix(r, s, .88f), .72f, 1.73f);
        }
        if (!(j % 4))
            post(p + rise(1.5f) + n * .87f, 2.1f, .69f, vermilion * 12);
        if (!(j % 8)) {
            pen(ENAMEL, slate * .37f);
            V3 foot = p - rise(p.y + 1);
            cyl(foot, p, 1.68f);
            cyl(foot, foot + rise(4), 2.45f);
            for (int s : {-1, 1})
                beam(p - rise(6), p + v3(5 * s, -1, 0), .6f, 1.21f);
        }
    }
    // Solid abutments, with a waiting room one level above the deck.
    for (V3 p : {a, b}) {
        float yaw = atan2f(b.z - a.z, b.x - a.x);
        pen(IRON, slate);
        boxY(p - rise(p.y / 2), v3(3.85f, p.y / 2 + 1, 4.5f), yaw);
        boxY(p + rise(1.29f), v3(5.3f, .69f, 5.2f), yaw);
        pen(GLASS, bronze);
        boxY(p + rise(4.67f), v3(4.09f, 2.87f, 4), yaw);
        pen(IRON, bronze);
        boxY(p + rise(7.8f), v3(4.89f, .51f, 4.78f), yaw);
        shine(gilt * .96f);
        boxY(p + rise(6.72f), v3(4.47f, .23f, 4.21f), yaw);
    }
}
static void ferry(V3 o, float yaw, float scale) {
    auto at = [&](float u, float y) { return o + polar(yaw, scale * u) + rise(y * scale); };
    auto deck = [&](float x, float y, float w, float dy, V3 c) {
        pen(ENAMEL, c);
        boxY(at(x, y), v3(w, dy, 2.1f) * scale, yaw);
    };
    deck(-1, .61f, 9, 1.37f, slate * .38f);
    beam(at(7, .8f), at(11, 2.45f), scale, 2 * scale);
    deck(-1, 2.42f, 6.8f, .68f, RED);
    shine(gilt * 2.91f);
    boxY(at(-1, 1.46f), v3(8.97f, .17f, 2.17f) * scale, yaw);
    boxY(at(-1, 3.56f), v3(5.2f, .52f, 1.95f) * scale, yaw);
    for (int i = -3; i <= 3; i++)
        deck(-1 + 1.53f * i, 3.56f, .16f, .58f, bronze);
    deck(-1, 4.34f, 5.9f, .3f, FOREGROUND);
    deck(-4, 5.04f, 1.21f, 1.2f, bronze);
    V3 fore = polar(yaw, scale), side = polar(yaw - PI * .5f, scale);
    for (int s : {-1, 1}) {
        V3 a = at(6, 3.12f) + side * (2 * s), b = at(11, 3.96f) + side * s;
        cyl(a, b, .12f * scale);
        for (int k = 1; k <= 4; k++) {
            V3 p = mix(a, b, k * .25f);
            cyl(p, p - rise(scale), .09f * scale);
        }
        V3 p = at(1, 8.32f);
        cyl(p, p + fore * (s * 7.43f) - rise(scale * 5.41f), .091f * scale);
    }
    deck(-4, 6.16f, 1.42f, .27f, RED);
    deck(1, 5.27f, 1.34f, .69f, slate);
    shine(mint * 2);
    boxY(at(1, 5.69f), v3(1.19f, .21f, 2.14f) * scale, yaw);
    post(at(1, 4.5f), 4 * scale, .42f * scale, gilt * 6);
    light(at(10, 3.23f), .41f * scale, vermilion * 5);
}

static void build() {
    Rng g{1427};
    lantern();
    // Keep the windows independent of detailing on the lighthouse.
    penSeed = 401;
    reef(g, station(629, 0, 900), 79, 63, 59, .19f);
    reef(g, station(583, 0, 935), 39, 41, 31, -.42f);
    reef(g, station(674, 0, 887), 36, 49, 30, .27f);
    reef(g, station(746, 0, 990), 32, 47, 35, .42f);
    reef(g, station(539, 0, 870), 24, 23, 9, .29f);
    dock(station(511, 0, 847), station(551, 0, 840), 5);
    dock(station(568, 0, 856), station(623, 0, 815), 5);
    dock(station(642, 0, 812), station(699, 0, 859), 6.2f);
    dock(station(731, 0, 953), station(777, 0, 964), 5);
    crane(station(532, 5, 847), -1, 27);
    crane(station(547, 5, 852), -1, 21);
    crane(station(758, 5, 960), 1, 22);
    viaduct(station(544, 10, 872), station(586, 18, 897), 6);
    viaduct(station(677, 17, 861), station(747, 14, 966), 11);
    viaduct(station(582, 11, 842), station(674, 10, 826), 6.5f);
    ferry(station(626, 0, 699), -.21f, 1.22f);
    ferry(station(715, 0, 807), .42f, .86f);
    ferry(station(574, 0, 802), -.61f, .75f);
}

static V3 shade(V3 origin, V3 ray, Hit h) {
    const Prim &p = prims[h.id];
    if (p.mat == SHINE)
        return p.col;
    V3 x = origin + ray * h.t;
    float left = sat(dot(h.n, v3(-.84f, .61f, .1f)));
    float right = sat(dot(h.n, v3(.96f, .29f, .36f)));
    float high = sm(3, 77, x.y);
    V3 sun = mint * (left * (.37f + .38f * high)) + vermilion * (right * (.39f + .64f * high));
    V3 col = p.col * (sun + v3(.067f, .082f, .13f)) * (.56f + high * .53f);
    if (p.mat == LAMP) {
        float v = h.lp.y / p.h.y;
        float centre = sm(0, .5f, v) * sm(1, .5f, v);
        float edge = sat(-dot(h.n, ray));
        return p.col * ((.44f + centre * .91f) * (.2f + .8f * edge));
    }
    if (p.mat == IRON) {
        float a = sat(dot(h.n, v3(.61f, .39f, -.69f)));
        float b = sat(dot(h.n, v3(-.63f, .35f, -.69f)));
        col += gilt * (.31f * powf(a, 11)) + mint * (.13f * powf(b, 16));
        if (p.type == BOX && h.face % 3 == 2) {
            float edge = p.h.y - fabsf(h.lp.y);
            col += gilt * (.31f * sm(.26f, 0, edge));
            if (fabsf(fr(h.lp.x * .31f) - .5f) > .47f)
                col *= .55f;
        }
    }
    if (p.mat == CERAMIC) {
        float angle = atan2f(h.n.x, -h.n.z);
        float u = angle * 4.2f + floorf(x.y / 1.9f) * .5f, v = x.y / 1.9f;
        float seam = sm(.45f, .51f, fabsf(fr(u) - .5f)) + sm(.38f, .51f, fabsf(fr(v) - .5f));
        float weather = fbm3(x * 1.3f, 3);
        col += p.col * (mint * .081f + gilt * .063f);
        col *= (.82f + .32f * weather - .15f * seam);
        col += mint * (.48f * expf(-sq((angle + 1.18f) * 9)));
        col += gilt * (.56f * expf(-sq((angle - 1.11f) * 13)));
    }
    if (p.mat == ROCK) {
        col *= .32f + .81f * fbm3(x * .6f, 3);
    } else if (p.mat == GLASS && fabsf(h.n.y) < .5f) {
        // Lit rooms share the hue of the local district, with occasional
        // dark floors, sunshades and corner strips.
        float u = p.type == BOX && h.face % 3 == 0 ? h.lp.z : h.lp.x;
        int seed = p.seed;
        float a = u / (1.28f + .57f * h1(seed)) + .13f * seed;
        float b = (h.lp.y - p.h.y) / 1.95f;
        int i = int(floorf(a)), j = int(floorf(b));
        float fu = fabsf(fr(a) - .5f), fv = fabsf(fr(b) - .5f);
        float q = h3(i, j, seed), row = h2(j, seed);
        bool open = q < (.13f + .46f * row);
        V3 heat = mix(vermilion, gilt, .28f + .49f * h1(seed * 7) + .23f * row);
        if (h1(seed * 11) < .09f)
            heat = mint * .83f;
        if (open) {
            float gain = .23f + 2.75f * sq(h3(i + 271, j, seed));
            if (h3(i, j, seed + 117) < .064f)
                gain *= 4.1f;
            float shade = fu < .25f + .11f * row && fv < .22f;
            col += heat * (gain * (.031f + shade * (.66f + .34f * fr(b))));
        } else if (q > .86f && fu < .12f && fv < .11f)
            col += gilt * 1.53f;
        if (fv > .42f)
            col *= .56f;
    }
    col += gilt * (.051f * sm(26, 2, fabsf(x.y - 10)) * (.1f + n2(x.x * .3f, x.z * .4f)));
    col += mix(mint, vermilion, sm(129, 220, x.x)) * (.044f * sm(46, 3, fabsf(x.y - 42)));
    col += vermilion * (.027f * sm(789, 1040, x.z));
    return col;
}
} // namespace port
