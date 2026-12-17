// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The local x axis points back towards the exhaust. The harvesters have
// a short, armoured body between two much longer intake sleds.
struct Launch {
    V3 o, a, b, c;
    V3 P(float x, float y, float z) const { return o + a * x + b * y + c * z; }
    V3 local(V3 d) const { return {dot(a, d), dot(b, d), dot(c, d)}; }
    void block(float x, float y, float z, float l, float h, float w, V3 col) {
        plate(col, PLATE);
        cube(P(x, y, z), {l, h, w}, a, b, c);
    }
    void ridge(const std::vector<Station> &path, V3 col, int mat = PLATE) {
        Section prev{};
        for (size_t i = 0; i < path.size(); ++i) {
            auto st = section(path[i]);
            for (V3 &v : st)
                v = P(v.x, v.y, v.z);
            if (i == 0 || i + 1 == path.size()) {
                plate(col * .7f, mat);
                for (int j = 1; j < 7; ++j)
                    face(st[0], st[j], st[j + 1]);
            }
            if (i > 0) {
                for (int j = 0; j < 8; ++j) {
                    int k = (j + 1) % 8;
                    float f = j == 7 ? 1.f : j == 0 || j == 6 ? .88f : j == 3 ? .42f : .66f;
                    plate(col * f, mat);
                    quad(prev[j], prev[k], st[k], st[j]);
                }
            }
            prev = st;
        }
    }
    void spinner(V3 p, float r, float phase) {
        auto D = [&](float a0) { return b * cosf(a0) + c * sinf(a0); };
        auto pos = [&](float x, float y, float t) { return p + (a * x + D(t) * y) * r; };
        plate(ink);
        cyl(p - a * r, p, r);
        plate(zinc * .6f);
        cyl(p - a * (.36f * r), p + a * (.12f * r), .95f * r);
        plate(ink);
        cyl(p, p + a * (.23f * r), .89f * r);
        glow(heat * 2.3f);
        cyl(p + a * (r * .236f), p + a * (.28f * r), .78f * r);
        dotlamp(p + a * (.21f * r), r * .36f, hot * 3.21f);
        for (int j = 0; j < 40; ++j) {
            float t = 2 * PI * j / 40, end = t + 2 * PI / 40;
            V3 d = D(t), v = D(t + PI * .5f);
            line(pos(.33f, .66f, t), pos(.33f, .66f, end), r * .054f, ORANGE * 3.6f);
            // A continuous liner behind the fins keeps the far side of the
            // bright aperture from showing between the blades at grazing angles.
            plate(steel * .48f);
            quad(pos(.16f, .885f, t), pos(.16f, .885f, end), pos(.53f, .885f, end), pos(.53f, .885f, t));
            plate(j % 2 ? steel : zinc);
            cube(pos(.23f, .97f, t), v3(.35f, .098f, .044f) * r, a, d, v);
            plate(brass * .86f);
            quad(pos(.28f, .57f, t + phase), pos(.31f, .83f, t), pos(.31f, .83f, t + .052f),
                 pos(.3f, .57f, t + phase + .024f));
            if (j % 4 == 0)
                line(pos(.592f, .97f, t), pos(.592f, .97f, end), r * .051f, hot * 4);
            if ((j % 10) < 8)
                line(pos(-.34f, 1.1f, t), pos(-.34f, 1.1f, end), r * .062f, aqua * 3);
        }
        lamp(p + a * (1.2f * r), hot * (r * r * 16), -a, -.6f, .18f, .33f * r);
    }
    void wing(float k) {
        // Swept spar carrying a hot collector and the cold stabilising vanes.
        ridge({{-10, 0, 3 * k, .56f, 2}, {-3, 0, 6 * k, .95f, 4}, {5, 0, 8 * k, .7f, 6}, {11, 0, 11 * k, .33f, 3}},
              zinc);
        ridge({{-7, 0, 5 * k, .62f, 1},
               {1, 0, 9 * k, .77f, 2.25f},
               {11, 0, 12 * k, .68f, 2.1f},
               {14, 0, 14 * k, .19f, 1.1f}},
              steel);
        ridge({{-7, .4f, 5 * k, .61f, .8f},
               {1, .65f, 9 * k, .48f, 1.f},
               {11, .6f, 12 * k, .31f, .85f},
               {14, .13f, 14 * k, .22f, .61f}},
              brass);
        ridge({{-2, 0, 14 * k, .41f, .71f},
               {4, 0, 14 * k, 1.3f, 1.11f},
               {8, 0, 14 * k, 1.3f, 1.31f},
               {15, .7f, 14 * k, .56f, .83f}},
              frost);
        for (int i = 0; i < 3; ++i) {
            float v = i * .42f - .42f;
            line(P(6, v, 15.34f * k), P(8, v, 15.34f * k), .057f, hot * 3);
            line(P(8, v, 15.34f * k), P(14.5f, v + .67f, 14.9f * k), .042f, aqua * 1.94f);
            plate(brass);
            cyl(P(15, .74f, k * (14 + v)), P(16.81f, .74f, k * (14 + v)), .082f);
            dotlamp(P(16.83f, .74f, k * (14 + v)), .117f, RED * 4);
        }
        line(P(3.7f, 1.29f, 14 * k), P(8, 1.29f, 14 * k), .126f, heat * 2.9f);
        line(P(-3, 0, 14 * k), P(2, 0, 14 * k), .157f, aqua * 4);
        for (int i = 0; i < 6; ++i) {
            float z = (5.34f + .51f * i) * k;
            float x = -4 + i * .95f;
            plate(steel);
            cyl(P(x, 1.f, z), P(x + 3.74f, 1.f, z), .2f);
            line(P(x, 1.18f, z), P(x + 1.06f, 1.18f, z), .078f, ORANGE * 1.3f);
        }
        // A pair of long spars delimit each of the two intake channels.
        float z = 8.3f * k;
        ridge({{-13, .3f, z, 1.1f, 1.22f},
               {-8, .24f, z, 1.81f, 1.73f},
               {3, 0, z, 2.1f, 2.35f},
               {9, .2f, z, 2, 2.13f},
               {13, .34f, z, 1.77f, 1.8f}},
              steel);
        for (float j : {-1.f, 1.f}) {
            ridge({{-19, j * 1.6f, z, .18f, .49f},
                   {-14, j * 1.65f, z, .53f, .89f},
                   {-5, j * 1.6f, z, .62f, 1.71f},
                   {2, j * 1.44f, z, 1.14f, 2.2f},
                   {7, j * 1.78f, z, .9f, 2.1f},
                   {12, j * 1.67f, z, .44f, 1.4f}},
                  j > 0 ? frost : zinc);
            block(-10, j * 1.87f, z, .52f, .41f, 1.12f, brass);
            line(P(-19, j * 1.36f, z), P(-11, j * .812f, z), .129f, heat * 2.3f);
            block(3, j * 2.09f, z, 2.11f, .53f, 1.56f, ink);
            for (int i = 0; i < 11; ++i) {
                float x = 1 + i * .4f;
                block(x, j * 2.61f, z, .119f, .118f, 1.28f, steel);
                if (i % 4)
                    line(P(x, j * 2.75f, z - .83f), P(x, j * 2.75f, z + .83f), .054f, aqua);
            }
            block(6, j * 2.16f, z, .71f, .62f, 1.76f, brass);
            block(7.34f, j * 2.16f, z, .21f, .52f, 1.61f, brass);
            line(P(-13, j * 1.73f, z + 1.12f * k), P(-6, j * 1.73f, z + 1.74f * k), .067f, aqua * 4);
            line(P(-6, j * 1.73f, z + 1.74f * k), P(2, j * 1.73f, z + 2.24f * k), .067f, aqua * 4);
        }
        plate(steel);
        for (int i = 0; i < 6; ++i) {
            float h = (i - 2.5f) * .28f;
            cyl(P(-3, h, z + k * 2.1f), P(10, h + .11f, z + k * 2.18f), .102f);
        }
        spinner(P(13, .26f, z), 1.92f, .27f * k);
        // Canted tailfin and small trailing trim tabs.
        V3 u = P(3, 2, z), v = P(10.5f, 2, z), l = P(13, 6.1f, z + k * 2.1f), m = P(11, 6.1f, z + k * 2.1f);
        V3 t = c * .16f;
        plate(zinc, PLATE);
        quad(u + t, v + t, l + t, m + t);
        quad(u - t, v - t, l - t, m - t);
        plate(steel);
        quad(v - t, v + t, l + t, l - t);
        quad(m - t, m + t, u + t, u - t);
        plate(brass);
        quad(m - t, m + t, l + t, l - t);
        line(m, l, .17f, heat * 3);
        for (int i = 0; i < 5; ++i) {
            float s = .14f + .117f * i;
            line(mix(v, l, s), mix(v, l, s + .04f), .208f, ORANGE * 2);
        }
    }
    void fuselage() {
        ridge({{-20, 0, 0, .52f, 1.16f},
               {-15, 0, 0, 1.22f, 1.86f},
               {-5, 0, 0, 2.33f, 3.46f},
               {3, 0, 0, 2.87f, 4.13f},
               {8, 0, 0, 2.63f, 4.1f},
               {11, 0, 0, 2.06f, 3.37f}},
              steel);
        ridge({{-22, 0, 0, .16f, .62f},
               {-18, .66f, 0, .71f, 1.36f},
               {-11, 1.11f, 0, .96f, 2.39f},
               {-4, 1.22f, 0, 1.49f, 3.35f},
               {2, 1.4f, 0, 1.69f, 3.72f},
               {8, 1.69f, 0, 1.06f, 3.26f}},
              frost);
        ridge({{-13, 1.83f, 0, .18f, 1.27f},
               {-8, 2.31f, 0, 1.26f, 1.74f},
               {-4, 2.46f, 0, 1.35f, 1.95f},
               {2, 2.6f, 0, 1.56f, 1.77f},
               {6, 2.39f, 0, .91f, 1.51f}},
              ink, VISOR);
        ridge({{-5, 3.61f, 0, .21f, 1.49f},
               {3, 3.62f, 0, .53f, 1.59f},
               {7, 2.69f, 0, .43f, 1.44f},
               {9, 2.17f, 0, .38f, 1}},
              zinc);
        spinner(P(10.33f, 0, 0), 2.95f, .34f);
        block(3, 3.87f, 0, 1.71f, .32f, 1.03f, steel);
        for (int i = 0; i < 7; ++i) {
            float x = 1.6f + i * .40f;
            block(x, 4.18f, 0, .11f, .11f, .89f, zinc);
            line(P(x, 4.29f, -.61f), P(x, 4.29f, .61f), .038f, aqua * 2);
        }
        for (float k : {-1.f, 1.f}) {
            line(P(-20, .12f, k * .9f), P(-10, .1f, k * 2.83f), .11f, aqua * 2.42f);
            line(P(-10, .1f, k * 2.83f), P(-1, .16f, k * 3.92f), .11f, aqua * 2.42f);
            for (int i = 0; i < 11; ++i) {
                float x = -10 + i * 1.42f, z = (2.14f + i * .123f) * k;
                block(x, 1.86f, z, .21f, .37f, .43f, i % 5 ? steel : brass);
                if (i % 3)
                    line(P(x, 2.25f, z - .28f), P(x, 2.25f, z + .28f), .063f, ORANGE * 3.f);
            }
            for (V3 pos : {P(-8, 2.28f, k * 1.74f), P(-4, 2.46f, k * 1.95f), P(2, 2.6f, k * 1.77f)}) {
                plate(zinc);
                beam(pos, pos + b * 1.54f - c * (k * .76f), .11f, .14f);
            }
            plate(brass);
            cyl(P(-22, .16f, k * .33f), P(-25, .16f, k * .33f), .127f);
            dotlamp(P(-25, .16f, k * .33f), .19f, hot * 4);
            wing(k);
        }
    }
};
static Launch craft;
static void assemble() {
    V3 a = norm({.78f, .438f, -.451f}), up = norm(cross(Z, a)), n = cross(a, up);
    float angle = .567f;
    craft = {pixel(.509f, .616f, 52), a, up * cosf(angle) - n * sinf(angle), n * cosf(angle) + up * sinf(angle)};
    craft.fuselage();
}

struct Flash {
    V3 p, hue;
    float width;
};
static std::vector<Flash> flashes;

static V3 filament(V3 start, V3 a, V3 b, V3 end, float t) {
    float u = 1 - t;
    return start * (u * u * u) + a * (3 * u * u * t) + b * (3 * u * t * t) + end * (t * t * t);
}

static void gather() {
    Rng r{29851};
    const Sheet &s = walls[0];
    for (int bank : {-1, 0, 1}) {
        V3 mouth = bank ? craft.P(-14, 0, 8.3f * bank) : craft.P(-22.31f, .15f, 0);
        V3 tail = bank ? craft.P(13, .26f, 8.3f * bank) : craft.P(10.33f, 0, 0);
        float w = bank ? 1 : 1.51f;
        lamp(mouth - craft.a * 1.3f, heat * 135, craft.a, -.3f, .38f, .44f);
        flashes.push_back({mouth, hot, .96f});
        flashes.push_back({tail, ORANGE, w * .93f});
        for (int i = 0; i < (bank ? 18 : 11); ++i) {
            float g = r.f() - .5f, h = r.f() - .5f, q = r.f(), r0 = .026f + .058f * q;
            float j = bank == -1 ? 12 : bank == 1 ? 3 : 8;
            float edge = bank == 1 ? 3.04f : bank == 0 ? 6.98f : 1.82f;
            V3 start = s.point(edge * s.size + g * .21f, -(j - s.row + .48f + h * .23f) * s.size * 1.53f, .24f);
            V3 a = start + s.u * (7 + r.f() * 14) + s.n * (4 + 5 * g);
            V3 b =
                mouth - craft.a * (11 + 4 * g) - craft.c * (2 + h * 5) - craft.b * ((bank == 1 ? -2.3f : .8f) + 2 * h);
            V3 finish = mouth + craft.b * g * 1.1f + craft.c * h * 1.4f;
            if (i == 0) {
                flashes.push_back({start, phosphor, 1.28f});
                lamp(start + s.n * 1.8f, aqua * 16);
            }
            V3 old = start;
            for (int k = 1; k <= 52; k++) {
                float t = k / 52.f;
                V3 p = filament(start, a, b, finish, t);
                V3 color = mix(phosphor, heat, sm(.12f, .78f, t)) * (.58f + 2.74f * sq(q));
                line(old, p, r0 * .84f, color);
                if (r.f() < .093f) {
                    glow(color * 2.5f);
                    rcone(old, mix(old, p, .77f), r0 * .52f, r0 * 1.55f);
                }
                old = p;
            }
            for (int n = 0; n < 5; n++) {
                V3 d = norm(-craft.a * 1.8f + craft.b * (r.f() * 2 - 1) + craft.c * (r.f() * 2 - 1));
                V3 p = mouth + d * (.56f + 8.4f * sq(r.f()));
                glow(mix(RED, ORANGE, r.f()) * (1.3f + 3 * r.f()));
                rcone(p, p + d * (r.f() * .8f + .08f), .016f + .022f * r.f(), .003f);
            }
            start = tail + (craft.b * h + craft.c * g) * (2.21f * w);
            a = start + craft.a * (9 + 4 * bank + g * 5);
            b = pixel(.888f + g * .124f, .61f - .168f * bank + h * .11f, 73);
            finish = focus + (craft.b * g + craft.c * h) * 18;
            old = start;
            for (int k = 1; k <= 84; k++) {
                float t = k / 84.f;
                V3 p = filament(start, a, b, finish, t);
                V3 col = mix(hot, heat, t) * (.61f + sq(q) * 2.6f);
                line(old, p, r0 * (.91f + t), col);
                if (r.f() < .11f) {
                    glow(col * 2.3f);
                    rcone(old, mix(old, p, .84f), r0 * (.57f + t), r0 * (1.8f + t));
                }
                old = p;
            }
        }
    }
}
static bool laminate(const Prim &pr, V3 p, V3 d, Surf &s) {
    if (pr.mat != PLATE && pr.mat != VISOR)
        return false;
    V3 q = craft.local(p - craft.o), n = craft.local(s.n);
    float x = q.x, z = fabsf(q.z), y = q.y;
    float grazing = 1 - sat(-dot(s.n, d));
    if (pr.mat == VISOR) {
        s.alb = ink;
        float mirror = sm(.1f, .5f, n.y + .07f * n.z);
        mirror *= (.31f + .24f * n2(x * .18f, z * 2) + .31f * sm(2.7f, 3.76f, y)) * (.56f + .32f * sm(-6, -7, x));
        s.emis = mix(BACKGROUND * .5f, phosphor * .17f, mirror) + aqua * sq(grazing) * .46f;
        if (y < 2.82f && fr(x * 1.1f) > .25f)
            s.emis += ORANGE * .67f;
        float skyLine = x - y * 3.f + z * .64f;
        s.emis += aqua * (.17f * sq(sin(13 * skyLine)) + .41f) * expf(-sq((skyLine + 18.f) * .83f));
        s.rough = .21f;
        return true;
    }
    float v = fabsf(n.y) > .48f ? z : y;
    if (fabsf(n.x) > .79f)
        x = z;
    float row = floorf(v * 1.61f), u = .35f * (x + .25f * v) + h1(int(row));
    float r = h2(int(floorf(u)), int(row)), a = fr(u), b = fr(v * 1.61f);
    float edge = fminf(fminf(a, 1 - a) * 4.48f, fminf(b, 1 - b));
    float grain = fbm2(x * 1.13f, v * 5, 4);
    s.alb *= (.71f + .45f * r) * (.81f + .42f * grain);
    if (edge < .016f)
        s.alb *= .083f;
    else if (edge < .041f)
        s.alb *= 1.48f;
    else if (r < .065f && a > .24f && a < .79f && b > .16f && b < .84f)
        s.alb *= fr(19 * a) > .32f ? .067f : .56f;
    else if (r > .76f && sq(4.48f * (a - .93f)) + sq(b - .78f) < .0064f)
        s.alb *= .24f;
    if ((x > -16 && x < -14.5f) || (x > -14 && x < -13.6f) || (x > -.4f && x < .23f && z > 5) ||
        (x > 8 && x < 10.4f && z > 12))
        s.alb = s.alb * RED * 1.7f;
    if ((x < -6.24f || x > 5.21f) && r > .765f && a > .61f && a < .91f && b > .11f && b < .44f) {
        s.alb *= fr(a * 32) > .5f ? .16f : .68f;
    }
    float glint = expf(-sq((.61f * n.y + .19f * n.z - .32f + .08f * grain + .021f * r) * 8.1f));
    s.emis = s.alb * aqua * (.043f + .29f * glint + .44f * sq(grazing));
    s.emis += s.alb * RED * (.39f * sm(4, 12, x));
    s.rough = .32f + .19f * r;
    return true;
}
