// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "kit.h"

// Looking down the channel from the night ferry terminal.
namespace port {
static const V3 slate = mix(BG, BLUE, .15f);
static const V3 metal = mix(BG, CYAN, .07f);
static const V3 brass = mix(ORANGE, MAGENTA, .1f) * .55f;
static const V3 amber = mix(ORANGE, YELLOW, .2f);
static const V3 coral = mix(RED, ORANGE, .23f);
static V3 bank(float x, float depth) { return {depth * (x - 480) / 640, 0, -depth}; }
static V3 spoke(float angle) { return v3(cosf(angle), 0, sinf(angle)); }

static void light(V3 c) {
    pen(M_GLOW, BG, 0);
    penEmis = c;
}
static void pin(V3 q, float r, V3 c) {
    light(c);
    sph(q, r);
}
static void stripe(V3 a, V3 b, float r, V3 c) {
    light(c);
    rcone(a, b, r, r);
}

// Flats and studios. Light rooms in pairs, lower blinds independently,
// and let the evening sky appear between the lit bays.
static void glazing(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == M_USER + 1) {
        float x = p.x - pr.c.x, z = p.z - pr.c.z;
        float angle = atan2f(x, z) * (6 / PI);
        float course = fr(p.y / 1.38f), fluting = fabsf(fr(angle) - .5f);
        float groove = sm(.35f, .31f, fluting) * sm(.14f, .19f, course) * sm(.82f, .76f, course);
        float edge = sm(.09f, 0, fabsf(fluting - .37f));
        float glint = sq(sat(.68f - x * .18f));
        float trim = (.2f + .8f * sq(cosf(angle * 12 * PI))) * (.42f + sq(course));
        float shade = .61f + .46f * n2(angle * 19, p.y * .16f);
        s.emis = BLUE * ((.039f + trim * .16f + edge * .29f) * glint * shade * (.71f - .48f * groove));
        s.emis += ORANGE * (.096f * glint * (edge + .34f * sq(course)));
        s.alb *= .79f + glint;
        return;
    }
    if (pr.type == ELL) {
        float glow = 1 - sq(dot(h.n, UP));
        float band = sm(.51f, .43f, fabsf(fr((p.y - pr.c.y) * 13) - .5f));
        s.emis = mix(coral, ORANGE, glow) * (.48f + 2.6f * glow) * (.79f + .21f * band);
        return;
    }
    float u, v, w, ht;
    face_uv(pr, h, u, v, w, ht);
    if (fabsf(h.n.y) > .5f)
        return;
    int id = pr.seed + h.face * 641;
    float nx = fmaxf(2, roundf(2 * w / pr.cutB)), ny = fmaxf(1, roundf(2 * ht / 3.36f));
    float x = (u / w + 1) * .5f * nx, y = (v / ht + 1) * .5f * ny;
    int i = floorf(x), j = floorf(y);
    float xu = fr(x), yv = fr(y);
    float dx = fabsf(xu - .5f), dy = fabsf(yv - .5f);
    float rw = pr.cutC, rh = pr.cutD;
    float rib = sm(.025f, 0, fabsf(dx - (rw + .055f)));
    float sill = sm(.04f, .005f, fabsf(yv - .5f + rh + .04f));
    float ref = n2(p.x * .12f + p.z * .1f, p.y * .072f);
    s.alb *= (.85f + .32f * ref + .7f * rib + .6f * sill) * (.47f + .53f * sm(0, 20, p.y));
    // The copper roofs and fluted piers pick up bands of light from
    // the whale. At street level the rosy glow comes from below.
    float up = sat(y / ny), lip = sq(sat(1 - (ny - y) * .48f));
    float edge = sm(.85f, 0, w - fabsf(u));
    float reflected = .17f + .62f * n2(i * .8f + id, p.y * .019f) + .31f * ref;
    float street = sq(sat(1 - .032f * p.y)) * n2(p.x * .16f, p.z * .1f);
    float pane = .3f + .7f * sq(.5f + .5f * dot(h.n, SUN_DIR));
    s.emis += BLUE * ((rib * .049f + sill * .028f + .092f * edge + .024f * up) * reflected * pane);
    s.emis += ORANGE * (lip * pane * .103f * (.36f + ref) + street * .115f * ref);
    s.alb *= (1 + 1.7f * reflected);
    if (dist < 485.f) {
        // Thin copper lintels and the seams of the stone cladding on the quay.
        float side = sm(.038f, .013f, fabsf(dx - rw)) * sm(rh + .05f, rh, dy);
        float cap = sm(.052f, .018f, fabsf(yv - .5f - rh - .028f)) * sm(rw + .045f, rw, dx);
        float mortar = sm(.015f, 0, fabsf(fr(y * 6) - .5f));
        float joint = sm(.014f, 0, fabsf(fr(x * 3 + floorf(y * 6 + .5f) * .5f) - .5f));
        float relief = h2(int(floorf(x * 3)), int(floorf(y * 6)));
        s.alb *= (.89f + .22f * relief) * (1 - .39f * fmaxf(mortar, joint));
        s.emis += mix(BLUE, ORANGE, .41f) * ((.062f * side + .093f * cap) * (.61f + ref));
    }
    if (dx >= rw || dy >= rh)
        return;
    bool lit = h3(i / 2, j, id) < pr.par && h3(i, j, id + 35) < .82f;
    if (j == ny - 1 && h1(pr.seed + 1289) < .1f)
        lit = true;
    float lum = h3(i, j, id + 8);
    float beam = yv > .5f + rh * .48f || dx < .022f ? .24f : 1.f;
    if (lit) {
        V3 hue = mix(RED, YELLOW, h3(id, j, i / 2));
        if (h3(i / 2, j - 1, id + 321) < .19f)
            hue = mix(BLUE, BCYA, .34f);
        float blind = yv < 1.f - .88f * sq(h3(i, id, j)) ? 1 : .15f;
        float intensity = pr.cutA * (.46f + 2.71f * lum * lum) * (.38f + yv);
        float shade = h3(id + 2451, i, j);
        float curtain = sm(.53f, .84f, dx / rw) * (.59f + .4f * cosf(xu * 78));
        float screen = shade > .67f ? sm(.13f, .04f, fr(yv * 17 + .3f)) : curtain;
        float crosspiece = shade < .45f && fabsf(yv - .5f - .054f) < .018f ? .29f : 1;
        s.emis = hue * (intensity * beam * blind * (1 - .61f * screen) * crosspiece);
    } else {
        s.emis = mix(BLUE * BLUE, MAGENTA, .15f * ref) * (beam * (.015f + .11f * ref * ref) * (.4f + .6f * lum));
    }
    s.alb *= .2f;
    s.refl = .09f;
    s.rough = .29f;
}
static void flats(V3 o, float r, float h, float yaw, V3 wall, float power, float chance, bool rounded) {
    pen(M_USER, wall);
    int id = rounded ? cyl(o, o + UP * h, r) : boxY(o + UP * (.5f * h), v3(r, h * .5f, r * .79f), yaw);
    auto &b = prims[id];
    b.par = chance;
    b.cutA = power;
    b.cutB = 1.87f + h1(id + 8) * 1.17f;
    b.cutC = .21f + .15f * h1(id + 9);
    b.cutD = .21f + .13f * h1(id + 11);
}
static void needle(V3 o, float h, float r, bool signal) {
    pen(M_PLAIN, metal);
    rcone(o, o + UP * h, r, r * .16f);
    for (float k : {.12f, .33f, .56f})
        cyl(o + UP * (h * k), o + UP * (h * k + .34f), r * (2 - k));
    if (signal)
        pin(o + UP * h, .22f, RED * 6);
}

// Bands of round and chamfered buildings rise in groups like organ pipes.
// Keep the centreline low enough to see the far shore through the bridge.
static void city() {
    Rng r{789731};
    for (float d : {2300.f, 1600.f, 1250.f, 1090.f, 970.f, 866.f, 780.f, 710.f, 637.f, 565.f, 498.f, 442.f, 380.f,
                    328.f, 286.f, 242.f}) {
        bool near = d < 650;
        float island = d < 640 ? 182.f + (640 - d) * .53f : 0;
        for (float x = -40; x < 1000;) {
            float z = d + (r.f() - .5f) * 26;
            float radius = (5 + r.f() * 7) * std::clamp(d / 660, .8f, 2.f);
            x += (radius * 2 + 1) * 640 / z;
            float span = x - 451;
            if (fabsf(span) < island)
                continue;
            V3 base = bank(x, z) - UP;
            float side = sm(120, 475, fabsf(span));
            float envelope = 17 + side * 42 + 17 * n2(.018f * x, z * .003f);
            envelope += sm(100, 0, fabsf(x - 443)) * sm(800, 1300, d) * 24;
            envelope *= 1 - .56f * sm(118, 24, fabsf(x - 724));
            float h = 30 + (envelope * (.2f + .8f * r.f()) - 6) * d / 640;
            if (near)
                h *= mixf(.47f, 1, sm(205, 530, d));
            float yaw = r.f() * .7f - .36f;
            bool circular = r.f() < .27f;
            float intensity = (.38f + 1.56f * sq(r.f())) * (near ? .74f : 1.f);
            float chance = .08f + r.f() * .26f;
            V3 wall = mix(slate, MAGENTA * .22f, r.f() * .5f) * (.8f + .8f * r.f());
            flats(base, radius, h, yaw, wall, intensity, chance, circular);
            V3 top = base + UP * h;
            pen(M_PLAIN, metal);
            if (circular)
                cyl(top, top + UP * .6f, radius + .75f);
            else
                boxY(top, v3(radius + .46f, .54f, radius * .79f + .46f), yaw);
            if (r.f() < .28f) {
                float rise = fminf(h * .21f, radius * 1.45f);
                flats(top, radius * .61f, rise, yaw, wall, intensity, chance * .74f, circular);
                top += UP * rise;
            }
            pen(M_PANEL, metal);
            if (circular && r.f() < .46f) {
                dome(top, v3(radius, radius * .54f, radius));
                top += UP * (radius * .42f);
            } else {
                float w = .46f * radius;
                boxY(top, v3(w, w * .58f, w * .73f), yaw);
            }
            if (r.f() < .23f)
                needle(top, 4 + 12 * sq(r.f()), .35f, r.f() < .4f);
            if (z < 990) {
                Rng detail{hsh(int(z + x * 47))};
                pen(M_PLAIN, metal);
                int count = int(3 + 8 * detail.f());
                for (int j = 0; j < count; j++) {
                    V3 q = top + X * (.86f * radius * (detail.f() - .5f));
                    float h1 = radius * (.36f + detail.f() * .86f);
                    cyl(q - UP * (.29f * radius), q + UP * h1, .11f + .58f * sq(detail.f()));
                }
                if (detail.f() < .49f) {
                    V3 q = top + X * (.28f * radius);
                    needle(q, 1.46f * radius, .2f, true);
                }
                float y = base.y + .90f * h;
                V3 q = base + UP * y;
                V3 key = mix(BLUE, coral, detail.f());
                if (detail.f() < .23f) {
                    if (circular) {
                        light(key * 2);
                        ring(q, UP, radius + .29f, .116f, 24);
                    } else {
                        V3 front = spoke(yaw + PI * .5f), side = spoke(yaw);
                        q += front * (radius * .79f + .15f);
                        stripe(q + side * radius, q - side * radius, .13f, key * 2);
                    }
                }
            }
            if (near) {
                for (int j = 0; j < 4; j++) {
                    V3 q = top + X * (radius * (r.f() - .5f));
                    pen(M_TANK, slate);
                    cyl(q - UP * (.25f * radius), q + UP * (r.f() * 4 + 1), .34f + .6f * r.f());
                }
            }
        }
    }
}

// Stepped music halls. Vertical lancets and slender ribs meet at the crown.
static void hall(float x, float d, float y, float width, V3 key) {
    V3 o = bank(x, d);
    float unit = d / 640, h = 30 + (365 - y) * unit, r = width * unit;
    for (int i = 0; i < 4; i++) {
        float top = h * (.70f + i * .06f), radius = r * (1 - i * .19f);
        float bottom = i ? top - h * .06f : 0;
        flats(o + UP * bottom, radius, top - bottom, 0, slate, 1.2f, .19f, true);
        pen(M_PANEL, metal);
        cyl(o + UP * top, o + UP * (top + .62f), radius + .63f);
        if (i == 0 || i == 3) {
            light(key * 1.3f);
            ring(o + UP * (top - .55f), UP, radius, .14f, 40);
        }
        for (int n = 0; n < 32 - 4 * i; n++) {
            V3 radial = spoke(n * PI / (16 - 2 * i));
            V3 q = o + radial * radius;
            pen(M_PANEL, metal);
            cyl(q + UP * bottom, q + UP * top, .34f);
            if (i == 0 && n % 2 == 0) {
                V3 tip = q + UP * (top + 3.5f);
                rcone(tip - UP * 5, tip, .54f, .14f);
                stripe(tip + radial * .46f - UP * (h * (.27f + .08f * cosf(n * PI / 2))),
                       tip + radial * .46f - UP * 5, .14f, key * .76f);
            }
        }
    }
    V3 q = o + UP * (.885f * h);
    pen(M_PANEL, metal);
    dome(q, v3(r * .46f, h * .065f, r * .46f));
    for (int n = 0; n < 16; n++) {
        V3 last = q + spoke(n * PI / 8) * (.46f * r);
        for (int i = 1; i <= 8; i++) {
            float a = i * PI / 16;
            V3 p = q + spoke(n * PI / 8) * (.46f * r * cosf(a)) + UP * (.065f * h * sinf(a));
            stripe(last, p, .115f, key * .75f);
            last = p;
        }
    }
    needle(q + UP * (.045f * h), h * .11f, r * .075f, true);
    for (int n = 0; n < 11; n++) {
        V3 t = o + UP * (.686f * h) + spoke(n * 2 * PI / 11) * r * .89f;
        needle(t, .16f * h, .32f, n % 3 == 1);
    }
}

// A small forest of antennae above the listening station.
static void station(float x, float d, float y, float width) {
    V3 o = bank(x, d);
    float h = 30 + (365 - y) * d / 640, r = width * d / 640;
    for (int n = -3; n <= 3; n++) {
        V3 q = o + v3(n * r * .42f, 0, fabsf(n) * .56f);
        float rise = h * (.92f - fabsf(n) * .072f);
        float depth = r * (.62f - .075f * fabsf(n));
        flats(q, depth, rise, .12f, slate * 2.3f, 1.93f, .17f, false);
        V3 t = q + UP * rise;
        pen(M_PANEL, metal);
        boxY(t, v3(depth + .2f, .8f, depth * .81f), .12f);
        needle(t, h * (n == 0 ? .104f : .071f), .49f, true);
        t += spoke(.12f + PI * .5f) * (.79f * depth);
        stripe(t - UP * .98f, t - UP * (.29f * h), .17f, mix(BLUE, BBLU, .29f) * 1.6f);
        for (int j = 0; j < 4; j++) {
            V3 tip = t - UP * (1 + j * .79f);
            stripe(tip - X, tip + X, .115f, BBLU);
        }
    }
}

// Gold cradle at the tip of the breakwater.
static void receiver() {
    constexpr float d = 270;
    V3 o = bank(724, d);
    V3 core = o + UP * (30 + 55 * d / 640);
    pen(M_STONE, slate);
    cyl(o - UP, o + UP * 2.4f, 14);
    cyl(o + UP * 2, o + UP * 4, 10);
    flats(o + UP * 4, 7.8f, 8, 0, metal, 1.54f, .88f, true);
    pen(M_PANEL, metal);
    cyl(o + UP * 12, o + UP * 13, 8.51f);
    pen(M_USER + 1, slate);
    rcone(o + UP * 11, core - UP * 7, 4.2f, 1.6f);
    for (int i = 0; i < 12; i++) {
        V3 v = spoke(i * PI / 6);
        V3 a = o + v * 7.8f + UP * 4, b = o + v * 5.1f + UP * 17;
        V3 c = core + v * 2 - UP * 8, e = core + v * 5.3f + UP * (i % 2 ? -.44f : 3.1f);
        pen(M_PANEL, metal);
        rcone(a, b, .85f, .57f);
        rcone(b, c, .57f, .34f);
        stripe(b + v * .54f, c + v * .34f, .094f, amber * 2);
        stripe(b + v * .54f, mix(a, b, .61f) + v * .62f, .094f, amber * 2);
        for (int j = 1; j <= 14; j++) {
            auto petal = [&](float t) { return mix(c, e, t) + v * (sinf(PI * t) * 1.2f); };
            V3 l = petal((j - 1) / 14.f), r = petal(j / 14.f);
            pen(M_PLAIN, brass);
            rcone(l, r, .34f - j * .02f, .32f - j * .02f);
            stripe(l + v * .19f, r + v * .19f, .065f, amber * 3.f);
        }
        pin(e, .18f, BYEL * 9.f);
        pin(o + v * 13 + UP * 2.9f, .24f, coral * 6);
    }
    for (float y : {4.f, 12.f, 14.f, 15.7f, 26.f, 37.f, 40.f, 42.4f, 45.f, 47.7f}) {
        float radius = y < 14 ? 8.5f : y < 16 ? 6.81f : y < 37 ? 4.95f : 3.86f - (y - 37) * .1f;
        pen(M_PANEL, brass);
        cyl(o + UP * (y - .58f), o + UP * y, radius);
        light(amber * 1.9f);
        ring(o + UP * y, UP, radius, .125f, 40);
    }
    pin(core, 1.36f, BYEL * 16);
    light(ORANGE * 3);
    ring(core, norm(v3(-.18f, 1, .22f)), 3.6f, .082f, 52);
    ring(core, norm(v3(.24f, 1, -.19f)), 3.3f, .073f, 52);
    lamp(core - UP * 1.7f, amber * 540, -UP, -2, -2, .57f);
    lamp(o + UP * 10 + Z * 9, coral * 40);
    lamp(o + UP * 5 + X * -9, amber * 55);
}

static void balcony() {
    V3 o = bank(724, 270);
    for (float h : {4.f, 12.f, 26.f, 40.f}) {
        float r = h < 20 ? 8.52f : h < 30 ? 5.48f : 4.22f;
        pen(M_PANEL, metal);
        cyl(o + UP * (h - .41f), o + UP * h, r);
        for (int i = 0; i < 48; i++) {
            V3 v = spoke(PI * i / 24);
            V3 q = o + UP * h + v * (r - .13f);
            pen(M_PLAIN, metal);
            penEmis = BLUE * .14f;
            cyl(q, q + UP * .94f, .058f);
            if (i % 4 == 0) {
                rcone(q - UP * .3f, q - v * 1.54f - UP * 1.74f, .13f, .11f);
                pin(q + UP * .95f, .085f, amber * 2.3f);
            }
        }
        light(amber * .97f);
        ring(o + UP * (h + .92f), UP, r - .13f, .048f, 48);
    }
}

// Wishbone pylons, catenary lights and a tram making its last crossing.
static void crossing() {
    V3 a = bank(72, 392), b = bank(650, 601);
    V3 dir = norm(b - a), front = cross(dir, UP);
    auto at = [&](float t, float y, float z = 0.f) {
        float rise = 2.54f * (1 - sq((t - .48f) * 2));
        y += rise * sm(2, 12, y) - 10 * sm(24, 61, y) * sm(.4f, .72f, t);
        return mix(a, b, t) + UP * y + front * z;
    };
    pen(M_PANEL, metal);
    for (int i = 0; i < 40; i++) {
        float t = i / 40.f, u = (i + 1) / 40.f;
        beam(at(t, 15), at(u, 15), .70f, 5);
        beam(at(t, 14), at(u, 14), .41f, 3.38f);
    }
    for (float t : {.24f, .72f}) {
        V3 o = at(t, 0);
        pen(M_STONE, slate);
        cyl(o - UP, o + UP * 2, 9);
        cyl(o + UP, o + UP * 6, 6);
        for (float s : {-1.f, 1.f}) {
            pen(M_PANEL, metal);
            beam(at(t, 2, 3 * s), at(t, 18, s * 6), 1.62f, 1.87f);
            beam(at(t, 18, s * 6), at(t, 43, s * 5.8f), .89f, 1.39f);
            beam(at(t, 43, s * 5.8f), at(t, 56, s * 2.5f), .93f, 1.36f);
            for (float side : {-1.f, 1.f}) {
                V3 shift = dir * (side * 1.28f) + front * (.86f * s);
                stripe(at(t, 19, s * 6) + shift, at(t, 43, s * 5.8f) + shift, .17f, amber * 1.75f);
                stripe(at(t, 43, s * 5.8f) + shift, at(t, 56, s * 2.5f) + shift, .17f, amber * 1.75f);
            }
        }
        pen(M_PANEL, slate);
        beam(at(t, 54, -3), at(t, 54, 3), 1.6f, 1.6f);
        beam(at(t, 42, -6), at(t, 42, 6), .8f, 1.1f);
        needle(at(t, 55), 4.5f, .49f, true);
        pin(at(t, 57), .72f, amber * 6);
        pin(at(t, 5, 6), .76f, RED * 4);
        lamp(at(t, 6, 6.8f), coral * 240);
    }
    auto cable = [&](float t, float s) {
        float u = t < .24f ? t : t > .72f ? .96f - t : t - .48f;
        float h = 21 + 35 * sq(u / .24f);
        return at(t, h, s * (5.7f - 3.2f * sm(34, 56, h)));
    };
    for (float s : {-1.f, 1.f}) {
        pen(M_PANEL, metal);
        for (int i = 0; i < 200; i++) {
            float t = i / 200.f;
            V3 q = cable(t, s), next = cable(t + .005f, s);
            pen(M_PLAIN, metal);
            rcone(q, next, .24f, .24f);
            if (s > 0)
                stripe(q + front * .24f, next + front * .24f, .08f, mix(BLUE, BCYA, .35f));
            if (i % 2 == 0) {
                rcone(q, at(t, 15, 4.7f * s), .071f, .071f);
                if (s > 0)
                    pin(q, .39f, mix(BCYA, BLUE, .5f) * 5.4f);
            }
            if (i % 5 == 2 && s > 0) {
                pen(M_PANEL, metal);
                cyl(at(t, 15, 4.8f), at(t, 18.7f, 4.8f), .095f);
                pin(at(t, 18.7f, 4.8f), .42f, BYEL * 5);
            }
        }
        for (int i = 0; i < 40; i++)
            stripe(at(i / 40.f, 15.2f, 5.1f * s), at((i + 1) / 40.f, 15.2f, 5.1f * s), .165f, coral * 1.4f);
        for (int i = 0; i < 100; i++) {
            auto arch = [&](float t) {
                float u = t < .24f ? t : t > .72f ? .96f - t : t - .48f;
                float h = 13.8f - 10.67f * powf(fabsf(u / .24f), 3.55f);
                return at(t, h, 3.42f * s);
            };
            V3 q = arch(i * .01f), r = arch((i + 1) * .01f);
            pen(M_PANEL, metal);
            rcone(q, r, .55f, .55f);
            rcone(q, at(i * .01f, 14, 3.42f * s), .16f, .16f);
            stripe(q - UP * .55f, r - UP * .55f, .145f, amber * 1.62f);
        }
    }
    for (int k = 0; k < 4; k++) {
        float t = .492f + .033f * k;
        pen(M_PANEL, coral * .48f);
        beam(at(t, 17.55f), at(t + .0315f, 17.55f), 1.36f, 1.54f);
        pen(M_PANEL, metal);
        penEmis = BLUE * .135f;
        beam(at(t, 18.95f), at(t + .0315f, 18.95f), .1f, 1.63f);
        beam(at(t + .005f, 19.18f), at(t + .015f, 19.18f), .19f, .87f);
        stripe(at(t, 16.57f, 1.57f), at(t + .0315f, 16.57f, 1.57f), .104f, RED * 1.52f);
        if (k == 3)
            pin(at(t + .0316f, 16.93f, 1.58f), .22f, BYEL * 9);
        for (int i = 0; i < 9; i++) {
            float u = t + .00346f * i + .00055f;
            light(amber * (.9f + h2(k, i) * 2));
            beam(at(u, 17.8f, 1.55f), at(u + .0027f, 17.8f, 1.55f), .62f, .04f);
        }
    }
}

// Small frontages break the sweep of the quays. Use a real pitch to
// catch the sky on wet roofs, with a family of warm eaves lights.
static void quay(V3 a, V3 b, int side, int seed) {
    V3 axis = norm(b - a), face = cross(axis, UP) * float(side);
    Rng rnd{hsh(seed)};
    float length = len(b - a);
    auto at = [&](float x, float y, float z) { return a + axis * x + UP * y + face * z; };
    pen(M_STONE, slate);
    beam(at(-1, .9f, -31), at(length + 1, .9f, -31), 1.7f, 31);
    pen(M_PANEL, metal);
    beam(at(-1, 2.74f, -1), at(length + 1, 2.74f, -1), .18f, 1.3f);
    for (float x = 3; x < length; x += 5) {
        V3 q = at(x, 0, 0);
        pen(M_PANEL, metal);
        cyl(q - UP, q + UP * 3.25f, .31f);
        cyl(q + UP * 3, q + UP * 3.4f, .38f);
        if (rnd.f() < .33f) {
            pen(M_PLAIN, metal);
            cyl(q + UP * 3, q + UP * 6.5f, .095f);
            V3 c = mix(ORANGE, BYEL, rnd.f() * .75f);
            pin(q + UP * 6.5f, .35f, c * 7);
            if (rnd.f() < .65f)
                lamp(q + UP * 6 - face * .86f, c * 143);
        }
    }
    for (float x = 2; x < length - 7;) {
        float w = 3 + 4 * rnd.f(), h = 5.9f + roundf(3 * rnd.f()) * 3.f;
        float rise = 1 + w * (.3f + .86f * rnd.f()), z = -7 - 3 * rnd.f();
        float m = x + w, yaw = atan2f(axis.z, axis.x);
        V3 wall = mix(slate, MAGENTA * .29f, rnd.f()) * (1 + rnd.f());
        V3 tint = mix(coral, amber, rnd.f());
        flats(at(m, 2.5f, z), w, h, yaw, wall, 1.6f, .29f, false);
        float ridge = 2.5f + h + rise, front = z + .79f * w;
        V3 top = at(m, ridge, front);
        pen(M_PANEL, mix(metal, RED * .26f, rnd.f()));
        cyl(top + face * (.24f * w), top - face * (1.63f * w), .263f);
        for (int s : {-1, 1}) {
            V3 eave = at(m + s * (w + .46f), h + 2.28f, front);
            beam(eave - face * (.73f * w), top - face * (.73f * w), .22f, w * .89f);
            beam(eave + face * (.16f * w), top + face * (.16f * w), .28f, .14f);
        }
        pen(M_STONE, wall);
        for (int i = 0; i < 10; i++) {
            float u = (i + .5f) * .1f, extent = (1 - u) * w;
            boxY(at(m, h + 2.5f + rise * u, z), v3(extent, rise * .054f, w * .79f), yaw);
        }
        pen(M_PANEL, metal);
        boxY(at(m - w * .56f, ridge - .34f, z), v3(.5f, rise * .79f, .55f), yaw);
        if (rnd.f() < .62f) {
            V3 q = top - UP * (rise * .61f);
            pin(q, .51f, tint * 2.7f);
        }
        if (rnd.f() < .45f) {
            pen(M_PANEL, metal);
            boxY(at(m, 5.8f, front + .55f), v3(w * .85f, .19f, .9f), yaw);
            stripe(at(m - w * .85f, 5.8f, front + 1.5f), at(m + w * .85f, 5.8f, front + 1.5f), .088f,
                   tint * 2.8f);
            light(tint * 1.08f);
            for (int i = -2; i <= 2; i++)
                boxY(at(m + i * .31f * w, 4.2f, front + .14f), v3(.12f * w, .86f, .06f), yaw);
        }
        if (x + w < length - 3 && a.z > -390 && rnd.f() < .68f) {
            float len = 3.3f + 6.1f * rnd.f();
            pen(M_PANEL, metal);
            beam(at(m, 1.42f, 0), at(m, 1.42f, len), .28f, 1.51f);
            for (int sign : {-1, 1}) {
                V3 q = at(m + sign * 1.32f, 0, len - .31f);
                cyl(q - UP, q + UP * 2.39f, .24f);
                pin(q + UP * 2.47f, .21f, sign < 0 ? RED * 4 : BBLU * 2);
                pen(M_PANEL, metal);
                swag(q + UP * 1.81f, at(m + sign * 1.32f, 2.68f, 0), .54f, .056f);
            }
        }
        x += 2 * w + .5f + 2.3f * rnd.f();
    }
    if (b.z < -175)
        return;
    // The stairs from the promenade open onto a lower boat landing.
    pen(M_STONE, slate);
    beam(at(length + 1.47f, .34f, 0), at(length + 1.47f, .34f, -32), .83f, 1.04f);
    pen(M_PANEL, metal);
    for (int i = 0; i < 5; i++) {
        float h = 2.84f - i * .32f;
        beam(at(length + .74f + i * .33f, h, -2), at(length + .74f + i * .33f, h, -5), .16f, .21f);
    }
    for (int i = 0; i < 13; i++) {
        V3 t = at(length + 1.11f, 0, -2.f * i);
        if (i == 1 || i == 2)
            continue;
        pen(M_PLAIN, metal);
        cyl(t - UP, t + UP * 3.84f, .124f);
        if (i == 0 || i == 7) {
            cyl(t + UP * 3, t + UP * 6.89f, .088f);
            light(ORANGE * 3.8f);
            ell(t + UP * 6.95f, v3(.31f, .58f, .31f));
            pen(M_PANEL, metal);
            dome(t + UP * 7.28f, v3(.49f, .42f, .49f));
            lamp(t + UP * 6.18f + axis * .31f, amber * 67);
        }
        if (i >= 3) {
            for (float h : {3.23f, 3.71f}) {
                pen(M_PANEL, metal);
                penEmis = ORANGE * .11f;
                cyl(t + UP * h, t + UP * h - face * 2, .065f);
            }
            pen(M_TANK, metal);
            ring(t + UP * 1.56f + axis * 1.49f, axis, .48f, .127f, 14);
        }
    }
    V3 end = at(length + 2.48f, 1.37f, -2);
    stripe(end + face * 2, end - face * 26, .048f, coral * 1.8f);
}

// A night ferry for scale. The curved cutwater grows out of horizontal
// strakes. A small wheelhouse perches above the saloon.
static void ferry() {
    V3 a = bank(391, 190.1f), b = bank(448, 202.1f);
    V3 along = norm(b - a), facing = cross(along, UP);
    auto p = [&](float x, float y, float z = 0.f) { return a + along * x + UP * y + facing * z; };
    for (int i = 0; i < 10; i++) {
        float t = .1f * i, y = 1.8f * t;
        pen(M_PANEL, (i == 2 || i == 3) ? coral * .46f : slate);
        beam(p(-.38f * t, y), p(15, y), .11f, 2.22f + t * .39f);
        for (int j = 0; j < 12; j++) {
            float u = j / 12.f;
            float len = 3.3f + t * 2.33f;
            beam(p(15 + len * u, y), p(15 + len * (u + 1.f / 12), y), .11f,
                 (2.22f + t * .39f) * (1 - powf(u, 1.7f)));
        }
    }
    pen(M_PLAIN, mix(MAGENTA, BLUE, .6f) * .63f);
    beam(p(.37f, 1.73f), p(16.86f, 1.73f), .11f, 2.62f);
    beam(p(2, 2.84f), p(15.58f, 2.84f), 1.15f, 2.12f);
    beam(p(.6f, 4.02f), p(16, 4.02f), .115f, 2.67f);
    beam(p(10, 4.87f), p(14.92f, 4.87f), .85f, 1.76f);
    beam(p(9.7f, 5.75f), p(15.3f, 5.75f), .09f, 1.97f);
    for (float s : {-1.f, 1.f}) {
        for (int i = 0; i < 11; i++) {
            float x = 2.28f + i * 1.19f;
            light(mix(ORANGE, YELLOW, h1(i)) * (.7f + sq(h1(i + 199)) * 3.8f));
            beam(p(x, 3.05f, 2.122f * s), p(x + 1.01f, 3.05f, 2.122f * s), .58f, .04f);
            pen(M_PANEL, metal);
            cyl(p(x, 1.7f, 2.51f * s), p(x, 4, 2.51f * s), .044f);
        }
        for (int i = 0; i < 4; i++) {
            float x = 10.2f + i * 1.18f;
            light(BCYA * .96f);
            beam(p(x, 5, 1.77f * s), p(x + 1, 5, 1.77f * s), .45f, .044f);
        }
        stripe(p(.36f, 4.08f, 2.68f * s), p(15.98f, 4.08f, 2.68f * s), .064f, amber * 4);
        stripe(p(.25f, 1.79f, 2.63f * s), p(16.92f, 1.79f, 2.63f * s), .047f, RED * 2.1f);
        pen(M_PLAIN, metal);
        for (float y : {2.29f, 2.66f})
            cyl(p(.21f, y, 2.51f * s), p(17.6f, y, 2.51f * s), .038f);
        for (float x : {2.52f, 6.1f, 10.f, 13.45f})
            ring(p(x, 1.19f, 2.62f * s), facing, .36f, .099f, 12);
    }
    pen(M_PANEL, metal);
    cyl(p(6, 4), p(5.4f, 6.8f), .79f);
    pen(M_PANEL, RED * .79f);
    cyl(p(5.6f, 5.89f), p(5.5f, 6.35f), .81f);
    // Navigation lights, the mast and aerials, coiled ropes on deck,
    // and the walkway around the pilothouse.
    V3 rail = mix(BYEL, BCYA, .51f);
    pen(M_PANEL, rail * .71f);
    penEmis = rail * .104f;
    rcone(p(12, 5.72f), p(12, 9.75f), .127f, .057f);
    rcone(p(10.9f, 7.7f), p(13.1f, 7.7f), .07f, .07f);
    rcone(p(12, 7.7f), p(10.22f, 5.77f), .035f, .035f);
    cyl(p(9.97f, 5.73f), p(9.97f, 7.31f), .054f);
    cyl(p(14.85f, 5.72f), p(14.91f, 7.79f), .033f);
    cyl(p(10.48f, 5.77f), p(10.48f, 6.22f), .18f);
    cyl(p(10.48f, 6.22f), p(10.48f, 6.56f), .54f);
    for (float y : {4.4f, 4.88f})
        cyl(p(.85f, y, 2.54f), p(15.71f, y, 2.54f), .036f);
    for (int i = 0; i < 18; ++i)
        cyl(p(.85f + i * .874f, 4, 2.54f), p(.85f + i * .874f, 4.89f, 2.54f), .031f);
    pin(p(12, 9.8f), .16f, RED * 8);
    pin(p(11, 7.7f), .095f, FG * 1.8f);
    stripe(p(9.7f, 5.76f, 1.97f), p(15.22f, 5.76f, 1.97f), .064f, FG * .84f);
    for (float x : {1.3f, 15.2f}) {
        pen(M_PLAIN, RED);
        penEmis = coral * .38f;
        ring(p(x, 2.56f, 2.62f), facing, .38f, .119f, 18);
        for (int i = 0; i < 4; ++i) {
            float a = i * PI * .5f;
            pin(p(x + .38f * cosf(a), 2.56f + .38f * sinf(a), 2.69f), .1f, BYEL * .85f);
        }
    }
    for (int i = 0; i < 7; ++i)
        pin(p(4 + i * 1.44f, 1.12f, 2.47f), .106f, amber * 1.3f);
    pin(p(.67f, 3.84f, 2.33f), .21f, RED * 6.f);
    pin(p(15.59f, 4.2f, 2.52f), .16f, BCYA * 6.f);
    lamp(p(5, 3.5f, 3.28f), amber * 12);
    lamp(p(9.66f, 6.38f, 3.47f), FG * 31);
    lamp(p(15, 2.58f, 3.38f), mix(BBLU, FG, .43f) * 12);
    lamp(p(-.47f, 2.52f, 2.94f), coral * 12);
}

// A little fleet of cutters lying alongside the wharf at low tide.
static void cutter(float x, float depth, float yaw, float scale, int id) {
    V3 axis = spoke(yaw), forward = cross(axis, UP), base = bank(x, depth);
    auto at = [&](float t, float y, float z = 0.f) { return base + (axis * t + UP * y + forward * z) * scale; };
    V3 colour = mix(slate, RED, .23f * h1(id));
    float yawShift = h1(id + 1);
    Rng random{hsh(id)};
    for (int i = 0; i <= 20; i++) {
        float u = i / 20.f;
        float t = u * 16 - 8;
        float y = 1.45f + sq(1 - u) * .58f, z = 1.99f * (1 - sq(sq(u - .99f))) * (1 - .67f * sq(sq(u))) + .03f;
        pen(M_PANEL, colour, .1f, .32f);
        boxY(at(t, .39f * y), v3(.45f, .6f * y, z) * scale, yaw);
        pen(M_PLAIN, metal);
        penEmis = mix(BCYA, ORANGE, id % 2) * .084f;
        for (float s : {-1.f, 1.f}) {
            boxY(at(t, y, z * s), v3(.49f, .095f, .051f) * scale, yaw);
            if (i % 2 == 0)
                cyl(at(t, y, z * s), at(t, y + .64f, z * s), scale * .029f);
            if (i == 20)
                continue;
            float u1 = (i + 1) / 20.f;
            float z1 = 1.99f * (1 - sq(sq(u1 - .99f))) * (1 - .67f * sq(sq(u1))) + .03f;
            float y1 = 1.45f + sq(1 - u1) * .58f;
            cyl(at(t, y + .64f, z * s), at(t + .8f, y1 + .64f, z1 * s), .036f * scale);
            V3 l = at(t, y - .31f, z * s), r = at(t + .8f, y1 - .31f, z1 * s);
            stripe(l, r, .049f * scale, mix(BLUE, amber, .73f) * .71f);
            pen(M_PLAIN, metal);
            penEmis = mix(BCYA, ORANGE, id % 2) * .084f;
        }
    }
    pen(M_PANEL, mix(CYAN, slate, .51f));
    beam(at(-1.66f, 1.99f), at(5.1f, 1.99f), .56f * scale, 1.42f * scale);
    pen(M_PANEL, metal);
    beam(at(-1.83f, 2.63f), at(5.3f, 2.63f), .12f * scale, 1.54f * scale);
    for (int i = 0; i < 5; i++) {
        float t = -1.1f + i * 1.26f;
        light(amber * (1 + random.f() * 1.7f));
        beam(at(t - .54f, 2.26f, 1.44f), at(t + .54f, 2.26f, 1.44f), .221f * scale, .032f * scale);
    }
    V3 top = at(-2.37f, 14.6f + 4.8f * yawShift);
    pen(M_PANEL, metal);
    penEmis = BBLU * .082f;
    rcone(at(-2.37f, 1), top, .146f * scale, .068f * scale);
    rcone(at(-2.37f, 3.7f), at(6.3f, 3.54f), .14f * scale, .138f * scale);
    for (float side : {-1.f, 1.f}) {
        for (float level : {.39f, .68f}) {
            V3 y = mix(at(-2.37f, 2), top, level);
            V3 tip = y + forward * ((1.97f - level) * scale * side);
            rcone(y, tip, .077f * scale, .038f * scale);
            rcone(top, tip, .022f * scale, .022f * scale);
            rcone(tip, at(-2, 1.71f, 1.93f * side), .026f * scale, .026f * scale);
        }
    }
    for (float t : {-8.f, 7.f}) {
        V3 q = at(t, 1.94f);
        pen(M_PLAIN, metal);
        swag(top, q, .51f * scale, .041f * scale);
        for (int i = 1; i < 11; i++) {
            float u = i / 11.f;
            V3 c = mix(top, q, u) - UP * (2.04f * scale * u * (1 - u));
            if (t > 0 && random.f() < .90f)
                pin(c, .088f * scale, mix(coral, BYEL, random.f()) * 3);
        }
    }
    pin(top, .151f * scale, RED * 7);
    pin(at(7, 2.11f, 1.25f), .137f * scale, BYEL * 7);
    lamp(at(3, 3.24f, 1.92f), amber * (10.f * scale * scale));
    lamp(at(-2, 4.f, 2.31f), BBLU * (14.f * scale * scale));
}

static void landing() {
    V3 a = bank(800, 142), b = bank(986, 110);
    V3 d = norm(b - a);
    V3 normal = cross(d, UP);
    pen(M_PANEL, metal);
    beam(a + UP, b + UP, .51f, 1.94f);
    for (int i = 0; i <= 32; i++) {
        V3 q = mix(a, b, i / 32.f);
        pen(M_PLAIN, mix(metal, brass, .11f));
        beam(q - normal * 1.98f + UP * 1.52f, q + normal * 1.98f + UP * 1.52f, .068f, .457f);
        if (i % 4)
            continue;
        for (float s : {-1.f, 1.f}) {
            V3 post = q + normal * (s * 1.84f);
            pen(M_TANK, metal);
            cyl(post - UP, post + UP * 2.37f, .23f);
            pen(M_PLAIN, brass);
            ring(post + UP * 2.19f, UP, .24f, .031f);
            if (i % 8 != 0 || s < 0)
                continue;
            pen(M_PLAIN, metal);
            cyl(post + UP * 2, post + UP * 4.46f, .087f);
            light(ORANGE * 3.2f);
            cyl(post + UP * 4.28f, post + UP * 4.98f, .24f);
            pen(M_PANEL, metal);
            dome(post + UP * 4.98f, v3(.32f, .23f, .32f));
            lamp(post + UP * 4.1f - normal * .34f, coral * 20);
        }
    }
    cutter(843, 141, -.54f, .71f, 47);
    cutter(927, 142, -.230f, .82f, 615);
    cutter(874, 117, -.46f, 1.24f, 85);
}

// Opal lamps and brass railings of the viewing gallery. The lamp
// supports use the same petal as the beacon on the opposite shore.
static void lookOut() {
    V3 a = bank(-45, 51), b = bank(216, 37);
    V3 axis = norm(b - a), f = cross(axis, UP);
    float length = len(b - a);
    auto at = [&](float x, float y, float z = 0.f) { return a + axis * x + UP * (19 + y) + f * z; };
    pen(M_STONE, slate);
    beam(at(-2, -.96f, 6), at(length, -.96f, 6), 1, 6.55f);
    pen(M_PANEL, metal);
    beam(at(0, .13f), at(length, .13f), .12f, .14f);
    for (float y : {.44f, 1.14f, 1.45f}) {
        float r = y > 1.2f ? .064f : .026f;
        cyl(at(0, y), at(length, y), r);
    }
    for (int i = 0; i < 9; i++) {
        float x = i * length / 9;
        pen(M_PANEL, metal);
        cyl(at(x, 0), at(x, 1.52f), .087f);
        cyl(at(x, .05f), at(x, .4f), .14f);
        for (int j = 1; j <= 7; j++) {
            float m = x + length / 72 * j;
            cyl(at(m, .2f), at(m, 1.44f), .017f);
        }
        pen(M_PLAIN, brass, .09f, .24f);
        ring(at(x, 1.42f), UP, .092f, .025f);
        sph(at(x, 1.54f), .088f);
    }
    for (float x : {length * 3 / 9, length * 7 / 9}) {
        V3 o = at(x, 0);
        float h = x < length * .5f ? 4.75f : 2.47f;
        V3 c = o + UP * h;
        pen(M_PANEL, metal);
        rcone(o, c - UP * .43f, .17f, .068f);
        for (float y : {.08f, .27f, 1.42f, h - .96f, h - .63f}) {
            V3 q = o + UP * y;
            pen(M_PANEL, metal);
            cyl(q - UP * .073f, q + UP * .073f, y < 1 ? .23f : .148f);
            pen(M_PLAIN, brass);
            ring(q, UP, y < 1 ? .24f : .15f, .018f);
        }
        pen(M_USER, BG);
        ell(c, v3(.295f, .53f, .295f));
        for (int i = 0; i < 8; i++) {
            V3 v = spoke(i * PI / 4);
            pen(M_PLAIN, brass);
            V3 last = c - UP * .63f;
            for (int k = 1; k < 19; k++) {
                float angle = (k / 18.f - .5f) * PI;
                V3 q = c + UP * (.63f * sinf(angle)) + v * (.34f * cosf(angle));
                rcone(last, q, .014f, .014f);
                last = q;
            }
        }
        for (float s : {-1.f, 1.f}) {
            pen(M_PANEL, metal);
            dome(c + UP * (s * .45f), v3(.26f, .19f, .26f));
            pen(M_PLAIN, brass);
            ring(c + UP * (s * .43f), UP, .276f, .023f);
        }
        needle(c + UP * .53f, .38f, .07f, false);
        lamp(c - UP * .61f + f * .42f, amber * 8, -UP, -2, -2, .09f);
        lamp(c - UP * 1.78f + f * .6f, ORANGE * 3.f, -UP, -2, -2, .16f);
    }
}
} // namespace port

static void harbour() {
    using namespace port;
    USER_SURF = glazing;
    city();
    hall(59, 350, 248, 23, mix(ORANGE, FG, .5f));
    hall(143, 477, 307, 33, coral);
    station(423, 1176, 306, 8);
    station(469, 987, 319, 11);
    station(886, 426, 272, 15);
    station(929, 402, 302, 12);
    crossing();
    quay(bank(306, 598), bank(212, 364), -1, 6);
    quay(bank(212, 364), bank(156, 235), -1, 48);
    quay(bank(156, 235), bank(53, 158), -1, 76);
    quay(bank(566, 634), bank(652, 448), 1, 239);
    quay(bank(652, 448), bank(801, 279), 1, 29);
    quay(bank(801, 279), bank(876, 164), 1, 87);
    receiver();
    ferry();
    landing();
    lookOut();
    balcony();
    lamp(bank(35, 150) + UP * 8, amber * 168);
    lamp(bank(890, 156) + UP * 8, coral * 117);
    lamp(bank(145, 219) + UP * 8, BBLU * 96);
}
