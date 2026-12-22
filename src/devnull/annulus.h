// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Machinery and glass seen at a grazing angle all the way around the rim.
enum { DISTRICT = M_USER, ROOF, VENT };
static void lit(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        return;
    int seed = pr.seed;
    V3 up = pr.Vv;
    float w = heat(-up.x, -up.y);
    V3 local = mix(azure, ORANGE, w), outer = mix(ice, YELLOW, w);
    float near = sm(518, 302, -p.z);
    float district = n2(7 * up.x, 7 * up.y);
    float attenuation = (.22f + 1.13f * sq(district)) * (1 - near * .82f);
    float rim = sq(1 - sat(-dot(h.n, rd)));
    float u = h.face % 3 == 0 ? h.lp.z : h.lp.x, v = h.face % 3 == 1 ? h.lp.z : h.lp.y;
    float a = h.face % 3 == 0 ? pr.h.z : pr.h.x, b = h.face % 3 == 1 ? pr.h.z : pr.h.y;
    float edge = fminf(a - fabsf(u), b - fabsf(v));
    float bright = sm(470, 341, sqrtf(sq(p.x) + sq(p.y)));
    float side = sat(dot(h.n, up) + .62f * dot(h.n, pr.U));
    s.emis += local * ((.039f + .39f * bright) * side * attenuation * (.88f + .84f * rim));
    s.emis += outer * (sm(.12f, .01f, edge) * (.12f + side * .25f + bright * .16f) * (1.21f * attenuation));
    float step = .85f + .74f * h1(seed);
    float U = (u + a) / step, V = (v + b) / step;
    int x = int(U), y = int(V);
    float f = fr(U), g = fr(V);
    if (pr.mat == ROOF || h.face % 3 == 1) {
        s.alb *= .48f + .73f * h3(x / 3, y / 3, seed);
        if (f < .12f || g < .08f)
            s.alb *= .13f;
        if (y % 4 == 1 && h3(x / 4, y, seed) > .5f && f < .68f && g < .23f)
            s.emis += outer * (1.43f * attenuation);
        return;
    }
    if (pr.mat == VENT) {
        if (fr(V * 1.5f) < .47f)
            s.alb *= .09f;
        if (fr(U / 4) < .12f)
            s.alb *= 3;
        return;
    }
    float row = h2(y, seed);
    float unit = h3(x / 3, y / 5, seed);
    s.alb *= .4f + unit;
    if (f < .23f || g < .16f)
        s.alb *= .38f;
    if (edge > .27f && f > .14f && f < .82f && g > .36f && g < .84f) {
        float lot = h3(x, y, seed);
        float lum = (.12f + 4.9f * sq(lot)) * sq(.41f + h1(seed + 3811));
        if (lot > .14f && (unit > .6f || row > .69f)) {
            float hue = h2(y / 6, seed + 31);
            V3 lamp = hue < .17f ? mix(ORANGE, azure, w) : mix(local, outer, hue);
            s.emis += lamp * (lum * (fr(3 * f) < .14f ? .34f : 1.f));
        }
    }
    if (h1(seed) < .21f && f > .31f && f < .56f && h2(x, seed) < .29f)
        s.emis += local * .67f;
    s.emis *= .21f + .9f * attenuation;
}
static void district(float theta, float z, float height, float width, float depth, int row, Rng rng) {
    V3 out = {cosf(theta), sinf(theta), 0}, tangent = {-out.y, out.x, 0}, Z = {0, 0, 1};
    V3 origin = out * (445 - height) - Z * z;
    float yaw = (rng.f() - .5f) * .75f;
    V3 X = tangent * cosf(yaw) + Z * sinf(yaw), Y = -out, F = Z * cosf(yaw) - tangent * sinf(yaw);
    auto place = [&](float x, float y, float f) { return origin + X * x + Y * y + F * f; };
    auto slab = [&](float x, float y, float f, float w, float h, float d) {
        Prim &p = prims[box(place(x, y, f), {w * .5f, h * .5f, d * .5f})];
        p.U = X;
        p.Vv = Y;
        p.Wv = F;
    };
    float hot = heat(out.x, out.y);
    V3 ray = mix(azure, ORANGE, hot);
    V3 lights = mix(ray, mix(ice, YELLOW, hot), rng.f());
    V3 metal = mix(BLUE, FOREGROUND, rng.f()) * (.06f + .36f * rng.f());
    pen(DISTRICT, metal);
    slab(0, -height * .5f, 0, width, height, depth);
    pen(ROOF, metal * 1.3f);
    slab(0, -1.1f, 0, width * 1.057f, 2.2f, depth * 1.04f);
    slab(0, 1, 0, width * .81f, 2, depth * .77f);
    if (rng.f() < .55f) {
        lit(lights * (.4f + 2 * rng.f()));
        slab(0, -2.35f, 0, width * 1.028f, .52f, depth * 1.068f);
    }
    if (rng.f() < .28f) {
        pen(VENT, metal);
        slab(0, 2.81f, 0, width * .47f, 2.9f, depth * .59f);
        lit(ray * 2.71f);
        slab(0, 4.36f, 0, width * .48f, .28f, depth * .6f);
    }
    if (height > 55 || rng.f() < .13f) {
        float spire = 2.8f + 22 * sq(rng.f());
        V3 base = place(width * .11f, 1, 0);
        pen(M_PLAIN, metal);
        cyl(base, base + Y * spire, .167f);
        cyl(base, base + Y * (spire * .43f), .345f);
        lit(lights * 4);
        sph(base + Y * spire, .42f);
        if (height > 65) {
            P p = view(base + Y * spire);
            gem(p, .43f, lights * 4, 1.46f);
        }
    }
    if (row == 0)
        return;
    for (int s : {-1, 1}) {
        pen(ROOF, metal);
        slab(s * width * .476f, -height * .5f, depth * .11f, width * .087f, height + 1, depth * .88f);
        if (rng.f() < .52f) {
            lit(lights * .89f);
            slab(s * width * .475f, -height * .32f, depth * .56f, .39f, height * .59f, .33f);
        }
    }
    if (rng.f() < .6f) {
        pen(VENT, metal * .41f);
        slab(0, -height * .41f, depth * .54f, width * .77f, height * .21f, depth * .127f);
        lit(ray * .84f);
        slab(0, -height * .3f, depth * .54f, width * .796f, .63f, depth * .15f);
    }
}
static void ring() {
    Rng rng{2753};
    for (int j = 0; j < 13; j++) {
        int n = int(390.f / (1 + .104f * j));
        float pitch = 2 * PI * 430 / n;
        float z = 540 - 11 * j - .69f * j * j;
        for (int i = 0; i < n; i++) {
            float t = 2 * PI * (i + .67f * rng.f()) / n;
            float g = fbm2(7 * cosf(t), 7 * sinf(t), 4);
            float h = (10 + (.2f + g) * (20 + 39 * sq(rng.f()))) * (1 + .11f * j);
            if (j == 3 || j == 1)
                h *= 1.24f;
            float gradient = n2(4 * cosf(t), 4 * sinf(t));
            h *= .61f + .77f * gradient;
            if (j == 2 && i % 29 == 12)
                h += 50;
            float width = (.46f + .58f * rng.f()) * pitch;
            float depth = (.53f + .51f * rng.f()) * (10 + 1.06f * j);
            district(t, z + (rng.f() - .5f) * 6, h, width, depth, j, Rng{hsh(j * 1487 + i)});
        }
    }
}

// Packets are seen almost edge-on here. Longer tracks touch the far
// skyline and split into fibres with slightly different inclinations.
static void bands() {
    Rng r{788};
    for (int i = 0; i < 16200; i++) {
        float a = r.f() * 2 * PI;
        float radius = 367 + 59 * dust(r);
        float t = heat(cosf(a), sinf(a));
        P p = point(a, radius);
        V3 col = mix(mix(azure, ORANGE, t), mix(ice, YELLOW, t), r.f()) * (.2f + 4.2f * sq(sq(r.f())));
        float d = .043f + sq(r.f()) * .215f;
        if (i % 119 == 0)
            gem(p, d * 1.85f, col * 1.84f, 1.32f);
        else
            dotlight(p, d, col);
    }
    for (int j = 0; j < 30; j++) {
        float origin = r.f() * 6.28f;
        float radius = 340 + dust(r) * 55;
        float amp = dust(r) * 38, span = .31f + 1.69f * r.f();
        float phase = r.f() * 6.28f;
        V3 lamp = j % 3 == 1 ? azure : ORANGE;
        int count = 4 + int(29 * sq(r.f()));
        for (int i = 0; i < count; i++) {
            float dy = dust(r) * 5.8f, theta = r.f() * 6.28f;
            float width = .068f + .156f * sq(r.f());
            V3 col = mix(lamp, j % 3 == 1 ? ice : YELLOW, r.f());
            float k = (.04f + .91f * sq(r.f()));
            auto pos = [&](float t) {
                float a = origin + t * span;
                float b = radius + amp * sinf(phase + t * 3.42f) + dy + 3.4f * sinf(t * 7 + theta);
                return point(a, b);
            };
            P a = pos(0);
            for (int m = 1; m <= 300; m++) {
                float t = m / 300.f;
                P b = pos(t);
                float power = sm(0, .2f, t) * sm(1, .66f, t) * (.07f + 1.83f * sq(n2(t * 11, theta * 8)));
                silk(a, b, width, col * (k * power));
                if (r.f() < .022f) {
                    float f = r.f();
                    silk(a, mix(a, b, 1 + f * 2), width * 1.3f, col * (power * 4 * sq(f)));
                    if (r.f() < .1f)
                        gem(b, width * 1.66f, col * (power * 4));
                }
                a = b;
            }
        }
    }
    P p = point(-2.68f, 358);
    gem(p, 3.27f, YELLOW * 11.3f, 1.3f);
    dab(p, 116, .53f, ACCENT * 2.83f);
    dotlight(p, 47, ORANGE * .63f);
    p = point(.232f, 358);
    gem(p, 1.26f, ice * 8.1f, 1.6f);
    dab(p, 57, .45f, azure * 1.6f);
    dotlight(p, 20, azure * .45f);
}
