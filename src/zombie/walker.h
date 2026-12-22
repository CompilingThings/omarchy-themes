// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "kit.h"

// The night collector. The dome is a lookout on a walking substation.
// The optics hang on a sprung arm so that they can follow the swinging lamp.
namespace walker {
enum { METAL = M_USER + 100, GLASS, PLATE };
static const V3 ink = CYAN * v3(.060f, .072f, .132f), iron = CYAN * v3(.22f, .24f, .34f);
static const V3 copper = RED * v3(1.12f, .54f, .39f), brass = RED * v3(1.46f, 1.14f, .80f);
static const V3 ember = RED * v3(1.82f, .78f, .29f), rose = RED * v3(1.82f, .45f, .70f);
static const V3 pearl = RED * v3(1.82f, 1.75f, 1.f), blue = MAGENTA * v3(.51f, .97f, 1.32f);
static const V3 bulb = {-38, 81, -680};
static V3 at(float x, float y, float near = 0) {
    return cam.pos + (v3(x - 480, 255 - y, -680)) * (1 - near / 680);
}
static void metal(V3 c) {
    pen(METAL, c, .077f, .37f);
}
static void plate(V3 c) {
    pen(PLATE, c, .082f, .34f);
}
static void lit(V3 c) {
    pen(M_GLOW, {}, 0);
    penEmis = c;
}
static void shade(const Prim &pr, const Hit &h, V3 p, V3 rd, Surf &s) {
    if (pr.mat == GLASS) {
        // A hot inner mantle behind a fluted rose-coloured lens.
        float v = h.lp.y;
        float a = atan2f(h.lp.x, h.lp.z);
        float groove = powf(.5f + .5f * cosf(a * 34), 4);
        float centre = sat(-dot(h.n, rd));
        float wick = powf(centre, 5) * expf(-2 * v * v);
        float ribs = .86f + .14f * groove + .08f * cosf(66 * v);
        s.emis = (rose * .92f + ember * (1.95f * centre) + pearl * (7.5f * wick)) * ribs;
        return;
    }
    // Small catches of the lantern and of the cold light on the far side of
    // the hill. Hull seams are cut along the local meridians of each plate.
    float wear = fbm3(p * v3(.59f, .10f, .5f), 3);
    float k = .67f + .55f * wear;
    if (pr.mat == PLATE && pr.type == ELL) {
        float u = atan2f(h.lp.x, h.lp.z) / PI;
        float v = asinf(std::clamp(h.lp.y, -1.f, 1.f)) / PI;
        float x = u * 18, y = v * 12;
        int i = int(floorf(x)), j = int(floorf(y));
        float d = fminf(fabsf(fr(x + .5f) - .5f), fabsf(fr(y + .5f) - .5f));
        k *= (.78f + .43f * h3(i, j, pr.seed)) * (.44f + .56f * sm(.008f, .036f, d));
        if (d > .026f && d < .055f)
            k += .35f;
        if (h3(i, j, pr.seed + 31) < .15f && d > .2f && fr(8 * x) < .53f)
            k *= .31f;
        if (sq(fr(x) - .11f) + sq(fr(y) - .12f) < .0019f)
            k += 1.8f;
    }
    s.alb *= k;
    V3 ray = bulb - p;
    V3 L = norm(ray);
    // Broad, low reflections on the bowed arm and the lifted leg. The
    // shroud itself blocks some of the light from the metal cage.
    float diffuse = sat(dot(L, h.n)), fall = 20600 / (1550 + dot(ray, ray));
    float glint = powf(sat(dot(h.n, norm(L - rd))), 22);
    float rim = sq(1 - sat(-dot(rd, h.n)));
    s.emis += ember * (s.alb * (diffuse * 1.08f) + FG * (glint * .23f)) * fall;
    float copperSky = sat(dot(h.n, v3(-.70f, .54f, .46f)));
    s.emis += pearl * (s.alb * (.74f * sq(copperSky)) + FG * (.16f * powf(copperSky, 34)));
    float edge = sat(dot(h.n, v3(.94f, .27f, -.16f)));
    s.emis += (s.alb + FG * .08f) * blue * (edge * rim * .83f);
    s.emis += mix(rose, ember, diffuse) * ((.11f + .95f * diffuse) * rim * k);
}

// A short stack of turned parts, with all dimensions measured along its axis.
static void disc(V3 p, V3 n, float r, float a, float b) {
    cyl(p + n * a, p + n * b, r);
}
static void pin(V3 p, V3 n, float r) {
    metal(ink);
    disc(p, n, r, -.55f * r, .64f * r);
    metal(copper);
    disc(p, n, r * .91f, .62f * r, .77f * r);
    lit(ember * 3.8f);
    disc(p, n, r * .77f, .76f * r, .80f * r);
    metal(ink);
    disc(p, n, r * .66f, .795f * r, .89f * r);
    metal(brass);
    disc(p, n, r * .46f, .88f * r, .95f * r);
    metal(iron);
    disc(p, n, r * .36f, .94f * r, 1.01f * r);
    V3 x = perp(n), y = cross(n, x);
    for (int j = 0; j < 8; j++) {
        float a = PI * .25f * j;
        V3 q = p + (x * cosf(a) + y * sinf(a)) * (.575f * r);
        metal(brass);
        disc(q, n, .05f * r, .885f * r, .92f * r);
    }
}
static void cable(V3 a, V3 b, float sag, float r, int lights = 0) {
    metal(ink);
    swag(a, b, sag, r, 20);
    for (int j = 0; j < lights; j++) {
        float t = (j + .5f) / lights;
        V3 c = mix(a, b, t) - UP * (4 * sag * t * (1 - t));
        lit(j % 3 == 0 ? pearl * 3.8f : rose * 2.6f);
        sph(c, r * 2.35f);
    }
}
static void lantern() {
    V3 c = bulb;
    for (int side : {-1, 1}) {
        V3 q = c + UP * 29;
        metal(brass);
        rcone(c + UP * 72 + X * (side * 1.18f), q, .49f, .49f);
        for (int j = 0; j < 16; j++) {
            float a = PI * j / 16, b = PI * (j + 1) / 16;
            auto handle = [=](float t) { return c + UP * (21 + 8 * cosf(t)) + X * (side * 11 * sinf(t)); };
            rcone(handle(a), handle(b), .68f, .68f);
        }
    }
    metal(ink);
    disc(c, UP, 2.1f, 28, 32);
    lit(ember * 3.5f);
    disc(c, UP, 2.25f, 29, 30);
    metal(copper);
    disc(c, UP, 1.22f, 32, 35);
    pen(GLASS, {}, 0);
    ell(c, {14, 22, 14});
    for (int side : {-1, 1}) {
        V3 n = UP * side;
        metal(ink);
        disc(c, n, 13.7f, 14, 16);
        metal(brass);
        disc(c, n, 14.1f, 15, 15.5f);
        lit(ember * 3);
        disc(c, n, 12.6f, 16, 17.2f);
        metal(copper);
        disc(c, n, 12, 17.2f, 19);
        metal(ink);
        disc(c, n, 9, 18, 21);
        lit(rose * 3);
        disc(c, n, 8.6f, 20.5f, 21.5f);
        metal(brass);
        disc(c, n, 6.9f, 21, 22);
    }
    plate(copper);
    dome(c + UP * 18, {17, 5, 17});
    metal(ink);
    disc(c, UP, 17, 17.5f, 18);
    metal(brass);
    disc(c, UP, 4.5f, 22, 23.2f);
    metal(iron);
    disc(c, UP, 3, 23, 25);
    for (int i = 0; i < 10; i++) {
        float a = (i + .37f) * PI * .2f;
        V3 out = X * cosf(a) + Z * sinf(a);
        V3 prev{};
        for (int j = 0; j <= 18; j++) {
            float t = j / 9.f - 1;
            V3 q = c + UP * (t * 14.5f) + out * (15.4f - 3.4f * sq(t));
            metal(ink);
            if (j)
                rcone(prev, q, .55f, .55f);
            prev = q;
        }
        metal(brass);
        sph(c + out * 15.4f, .74f);
        rcone(c + out * 16.8f + UP * 18, c + out * 3 + UP * 23, .34f, .32f);
    }
    metal(ink);
    disc(c, -UP, 4, 22, 24);
    lit(pearl * 3);
    ell(c - UP * 24, {3.55f, 1.9f, 3.55f});
}

// Three independent links between the revolving shoulder and a broad
// split shoe. The piston and return lines are outside the main load path.
static void link(V3 a, V3 b, float r, float end, bool near, bool close) {
    V3 n = norm(b - a), side = norm(cross(n, Z)), face = cross(side, n);
    auto pos = [&](float t, float s, float f) { return mix(a, b, t) + side * (s * r) + face * (f * r); };
    metal(ink);
    cyl(a, b, r * .60f);
    metal(near ? copper : iron);
    rcone(pos(.17f, 0, 0), pos(.59f, 0, 0), r, r * end);
    metal(ink);
    cyl(pos(.53f, 0, 0), pos(.64f, 0, 0), r * (end + .075f));
    metal(near ? brass : copper);
    cyl(pos(.63f, 0, 0), pos(.72f, 0, 0), r * end);
    lit(near ? ember * 2 : rose);
    cyl(pos(.61f, 0, 0), pos(.635f, 0, 0), r * (end + .11f));
    metal(iron);
    cyl(pos(.11f, -1, 0), pos(.91f, -.65f, 0), r * .26f);
    metal(brass);
    cyl(pos(.11f, -1, 0), pos(.57f, -.80f, 0), r * .33f);
    metal(ink);
    rcone(a, pos(.11f, -1, 0), r * .29f, r * .47f);
    rcone(pos(.91f, -.65f, 0), b, r * .38f, r * .29f);
    metal(ink);
    beam(pos(.1f, 0, 1), pos(.45f, 0, .91f), r * .21f, r * .11f);
    lit((near ? pearl : rose) * 2.35f);
    cyl(pos(.19f, 0, 1.15f), pos(.36f, 0, 1.04f), r * .10f);
    if (near) {
        // From below, the mounting block behind the four cooling fins
        // is visible in the gap between the fins and the cylinder.
        if (close) {
            metal(iron);
            boxF(pos(.417f, 0, .807f), v3(len(b-a)*.110f, r*.245f, r*.167f), n, side, face);
            metal(copper);
            boxF(pos(.435f, 0, .931f), v3(len(b-a)*.084f, r*.268f, r*.034f), n, side, face);
        }
        for (int i = 0; i < 4; i++) {
            V3 q = pos(.396f + .032f * i, 0, .98f);
            metal(ink);
            cyl(q - side * r * .40f, q + side * r * .40f, r * .075f);
        }
        cable(pos(.02f, .5f, .24f), pos(.96f, .4f, .4f), r * 2.12f, r * .066f);
    }
}
static void leg(V3 a, V3 b, V3 c, V3 d, bool near, bool up = false, bool close = false) {
    V3 axis = norm(v3(-.33f, .09f, 1));
    float f = near ? 1.f : .84f;
    link(a, b, f * 7.4f, .75f, near, close);
    link(b, c, f * 5.35f, .61f, near, close);
    link(c, d, f * 3.6f, .65f, near, close);
    if (near) {
        pin(a, axis, 11.7f);
        pin(b, axis, 7.8f);
        pin(c, axis, 5.3f);
        for (int i = 0; i < 3; i++)
            cable(a + Z * (i * 2 - 2), b + Z * (i * 2 - 2), 16 + i * 3, .38f, i == 1 ? 5 : 0);
    } else {
        metal(ink);
        sph(a, 10);
        sph(b, 6);
        sph(c, 4);
        lit(rose * 1.4f);
        disc(b, Z, 2.7f, 5.3f, 5.81f);
    }
    metal(iron);
    sph(d, 4.1f);
    V3 toe = up ? norm(X * -.94f - UP * .34f) : -X;
    metal(ink);
    rcone(d - toe * 3, d + toe * 8, 3.7f, 2.6f);
    for (int j : {-1, 1}) {
        V3 tip = d + toe * 13 - UP * 2 + Z * (j * 3);
        metal(copper);
        rcone(d + toe * 4, tip, 1.88f, 1.4f);
        metal(ink);
        rcone(tip, tip + toe * 4 - UP * .77f, 1.62f, .7f);
    }
}

// Short horizontal runs of windows wrap the viewing deck. A walkway
// projects clear of the shell and hides the joints between the panels.
static void gallery(V3 c, float rx, float rz, float h, int bays, int seed) {
    auto wall = [&](float a, float y, float d) {
        return c + X * ((rx + d) * cosf(a)) + Z * ((rz + d) * sinf(a)) + UP * y;
    };
    Rng rng{hsh(seed)};
    for (int i = 0; i < bays; i++) {
        float t = (i - .5f) * 2 * PI / bays, u = (i + .5f) * 2 * PI / bays;
        auto strip = [&](float dy, float depth, float a, float b, float height, float thickness) {
            beam(wall(mixf(t, u, a), dy, depth), wall(mixf(t, u, b), dy, depth), height, thickness);
        };
        metal(ink);
        strip(0, 0, -.03f, 1.03f, .55f * h, 1.26f);
        metal(iron);
        strip(-.46f * h, 1.47f, -.03f, 1.03f, .13f * h, 1.95f);
        metal(brass);
        strip(.47f * h, 1.14f, -.03f, 1.03f, .09f * h, 1.7f);
        if (i % 6 != 0) {
            float power = rng.f() < .13f ? .09f : .7f + 1.85f * rng.f();
            V3 hue = i % 13 == 0 ? blue * .72f : mix(ember, pearl, rng.f() * .74f);
            lit(hue * power * 1.48f);
            strip(.03f * h, 1.46f, .11f, .89f, .31f * h, .16f);
            metal(ink);
            if (i % 4 != 0)
                strip(.04f * h, 1.64f, .47f, .535f, .36f * h, .15f);
            strip(.13f * h, 1.64f, .08f, .92f, .024f * h, .17f);
        } else {
            metal(copper);
            for (int j = -1; j <= 1; j++)
                strip(.21f * h * j, 1.53f, .09f, .91f, .043f * h, .22f);
        }
        metal(copper);
        cyl(wall(t, -h * .52f, 3.1f), wall(t, -h * .19f, 3.1f), .145f);
        rcone(wall(t, -h * .19f, 3.1f), wall(u, -h * .19f, 3.1f), .118f, .118f);
        if (i % 3 != 2) {
            lit(rose * 1.6f);
            strip(-.59f * h, 3.18f, .06f, .91f, .12f, .13f);
        }
    }
}

// Single radial shell above the gallery with raised copper seams.
static void cupola(V3 p, V3 r, V3 colour, int sectors) {
    plate(colour);
    dome(p, r);
    V3 prev{};
    for (int i = 0; i < sectors; i++) {
        float a = i * 2 * PI / sectors;
        V3 out = v3(cosf(a), 0, sinf(a));
        for (int j = 0; j <= 16; j++) {
            float b = j * .5f * PI / 16;
            V3 pt = p + (out * cosf(b) + UP * sinf(b)) * r;
            metal(ink);
            if (j)
                rcone(prev, pt, .36f, .36f);
            if (i % 5 == 2 && j > 0 && j < 14) {
                V3 offset = cross(out, UP) * .52f;
                lit(ember * 2.4f);
                rcone(prev + offset, pt + offset, .28f, .28f);
            }
            if (j % 2 == 1) {
                metal(brass);
                sph(pt, .42f);
            }
            prev = pt;
        }
    }
}
static V3 aerial(V3 p, V3 dir, V3 colour) {
    float h = len(dir);
    V3 n = dir / h;
    metal(ink);
    disc(p, n, 1.05f, 0, h * .4f);
    disc(p, n, .39f, h * .4f, h);
    metal(brass);
    disc(p, n, 1.62f, 0, h * .15f);
    disc(p, n, .86f, h * .57f, h * .68f);
    disc(p, n, .85f, h * .92f, h * .97f);
    lit(colour * 4.3f);
    disc(p, n, 1.13f, h * .32f, h * .365f);
    sph(p + dir, 1.1f);
    return p + dir;
}
static void roof(V3 q) {
    V3 c = q + UP * 37 - X * 1;
    metal(ink);
    disc(c, UP, 29, -8, 5);
    metal(iron);
    disc(c, UP, 32, -3, -1);
    gallery(c + UP * 2, 30, 30, 6, 37, 65);
    cupola(c + UP * 5, {32, 23, 32}, copper, 24);
    metal(ink);
    disc(c, UP, 9, 26.8f, 29);
    lit(ember * 2);
    disc(c, UP, 8.5f, 29, 29.7f);
    metal(brass);
    disc(c, UP, 5, 29.7f, 31);
    V3 tip = aerial(c + UP * 31, UP * 30, rose);
    V3 rear = aerial(c + X * 48 - UP * 9, UP * 42, blue);
    aerial(c + X * 52 - UP * 11, UP * 32, rose);
    aerial(c + X * 43 - UP * 13, UP * 25, pearl);
    cable(tip - UP * 4, rear - UP * 6, 11, .21f, 6);
    cable(tip - UP * 5, rear - UP * 9, 15, .14f);
    cable(tip - UP * 3, c - X * 45 - UP * 12, 3, .17f);
    cable(rear - UP * 3, c + X * 69 - UP * 20, 5, .22f);
    // A leaning receiver scans the wake from behind the dome.
    V3 pivot = c + X * 35 + UP * 6 + Z * 9;
    metal(ink);
    cyl(pivot - UP * 16, pivot, 1.15f);
    metal(copper);
    sph(pivot, 2);
    V3 n = norm(v3(.74f, .66f, -.15f));
    plate(iron);
    int k = dome(pivot, {9, 3.5f, 9});
    prims[k].Vv = -n;
    prims[k].U = perp(n);
    prims[k].Wv = cross(prims[k].U, -n);
    metal(brass);
    ring(pivot, n, 9, .42f, 28);
    for (int i = 0; i < 3; i++) {
        float t = 2 * PI * i / 3;
        V3 rim = pivot + (prims[k].U * cosf(t) + prims[k].Wv * sinf(t)) * 8.85f;
        metal(iron);
        cyl(rim, pivot + n * 6, .15f);
    }
    lit(blue * 2);
    sph(pivot + n * 6, .72f);
}
static void hull() {
    V3 q = at(611, 138);
    plate(ink);
    ell(q, {69, 34, 35});
    plate(iron);
    ell(q - UP * 13, {65, 18.5f, 36});
    cupola(q + UP * 14, {72, 27, 38}, copper, 32);
    gallery(q + UP * 9, 70, 36, 9.8f, 68, 110);
    roof(q);
    // A deep plated belly and rows of status lamps under the walkway.
    Rng r{1273};
    for (int i = 0; i < 45; i++) {
        float t = (i - .5f) * PI / 43;
        V3 out = X * cosf(t) + Z * sinf(t);
        V3 l = q + out * v3(69, 0, 36) - UP * 4;
        V3 n = norm(out * v3(.525f, 0, 1));
        V3 u = cross(UP, n);
        auto slab = [&](float x, float y, float z, float w, float h, float d) {
            boxF(l + u * x + UP * y + n * z, {w, h, d}, u, UP, n);
        };
        float sz = 1.2f + 1.03f * sinf(t);
        float ht = 4 + r.f() * 2;
        metal(mix(ink, iron, .8f * r.f()));
        slab(0, 0, -1.1f, sz, ht, 1.7f);
        metal(brass);
        slab(0, ht * .58f, .72f, sz, .2f, .17f);
        for (int j = 0; j < 5; j++) {
            if (r.f() < .45f)
                lit(mix(rose, pearl, r.f()) * (.4f + r.f()));
            else
                metal(ink);
            slab(sz * .31f, -j * .97f + .75f, .68f, sz * .41f, .20f, .16f);
        }
        metal(copper);
        slab(-sz * .57f, -.9f, .81f, sz * .16f, ht * .61f, .18f);
    }
    // Tensioned cables under the gantry, a hanging charger and cooling fins.
    V3 a = at(579, 150, 32), b = at(656, 150, 32);
    for (int i = 0; i < 6; i++)
        cable(a - Z * 3 * i, b - Z * 2 * i, 25 + 11 * sinf(1.46f * i), .23f + .09f * i, i % 3 == 0 ? 14 : 0);
    V3 c = q - UP * 30;
    metal(ink);
    disc(c, -UP, 16, -7, 5);
    lit(rose * 2.3f);
    disc(c, -UP, 15, 5, 6);
    metal(copper);
    disc(c, -UP, 13, 6, 8);
    lit(ember * 4.f);
    ell(c - UP * 8, {9, 2.75f, 9});
    for (int i = 0; i < 4; i++) {
        V3 f = q + X * (58 + 3 * i) + UP * (18 - 7 * i) - Z * 7;
        V3 e = f + X * (24 - 2 * i) + UP * (8 - 1.7f * i);
        metal(iron);
        beam(f, e, 2.5f, 6);
        metal(brass);
        beam(f + Z * 6, e + Z * 6, .53f, .43f);
        lit(rose * 2.5f);
        beam(e, e + X * 1.15f, 1.55f, 4);
    }
}

// The weight of the lamp puts the lower side of the arch in tension.
// Alternating sections of articulated plating expose its lit return lines.
static V3 arc(float t) {
    float u = 1 - t;
    return at(565, 132, 16) * (u * u * u) + at(522, 41, 14) * (3 * u * u * t) +
           at(487, 66, 3) * (3 * u * t * t) + at(452, 117) * (t * t * t);
}
static void crane() {
    metal(ink);
    for (int i = 0; i < 30; i++) {
        float t = i / 30.f;
        rcone(arc(t), arc((i + 1) / 30.f), 10 - 4 * t, 10 - 4 * (t + 1 / 30.f));
    }
    for (int i = 0; i < 13; i++) {
        float t = i / 13.f;
        V3 a = arc(t), b = arc((i + .94f) / 13.f);
        V3 line = norm(b - a), out = norm(cross(line, Z)), side = cross(out, line);
        float r = 13 - 5 * t;
        metal(i % 3 == 0 ? iron : copper);
        cyl(a, b, r);
        lit(ember * (i % 4 == 1 ? 2.85f : 1.15f));
        disc(a, line, r + .17f, .6f, 1.31f);
        metal(ink);
        disc(a, line, r + .53f, 1.25f, 1.94f);
        V3 c = mix(a, b, .5f);
        boxF(c + side * r, {len(b - a) * .42f, r * .37f, .84f}, line, out, side);
        lit(i % 4 == 2 ? blue * 1.45f : pearl * 1.83f);
        boxF(c + side * (r + .85f), {len(b - a) * .26f, .57f, .17f}, line, out, side);
        metal(iron);
        cyl(c + out * (r * .85f), c + out * (r + 2.4f), 1.84f);
        if (i % 3 == 0) {
            lit(rose * 2);
            sph(c + out * (r + 2.4f), 1);
        }
    }
    for (int j = 0; j < 4; j++) {
        V3 prev{};
        for (int i = 0; i <= 39; i++) {
            float t = i / 39.f;
            V3 d = norm(arc(t + .001f) - arc(t - .001f));
            V3 out = norm(cross(d, Z));
            float shift = j == 0 ? 15.4f : j == 1 ? -12.2f : j == 2 ? 8.f : -6.5f;
            float near = j == 0 ? 0 : j == 1 ? 4 : 11;
            V3 p = arc(t) + (out * shift + Z * near) * (1 - .4f * t);
            if (i > 0) {
                if (j == 0)
                    lit(ember * 2.28f);
                else
                    metal(j == 2 ? brass : ink);
                rcone(prev, p, .67f, .67f);
            }
            prev = p;
        }
    }
    for (int i = 0; i < 5; i++) {
        V3 a = arc(.1f) + Z * (3 * i - 5), b = arc(.89f) + Z * (2 * i - 3);
        cable(a, b, 29 - 3.2f * i, i % 2 == 1 ? .28f : .68f, i == 0 ? 9 : 0);
    }
    cable(arc(.46f), arc(.83f), 19, .41f);
    cable(arc(.46f), arc(.26f), 15, .49f);
    pin(arc(0) + Z * 8, norm(Z - X * .31f), 16);
}

static void optics(float elevation, bool lookDown) {
    size_t first = prims.size();
    V3 c = arc(1);
    V3 view = norm(v3(-.67f, -.74f, .4f));
    V3 up = norm(cross(view, -Z)) * -1;
    V3 side = cross(view, up);
    // Shield the optics with a sloping copper hood.
    metal(ink);
    sph(c, 20);
    plate(copper);
    int i = dome(c + up * .8f, {26, 20, 22});
    prims[i].U = view;
    prims[i].Vv = up;
    prims[i].Wv = side;
    metal(brass);
    disc(c, up, 23, .08f, 1.55f);
    lit(ember * 2.5f);
    disc(c, up, 22, -.95f, .08f);
    metal(ink);
    disc(c, up, 21, -2, -.95f);
    V3 axis = norm(v3(-.58f, -.58f, .89f));
    if (lookDown) {
        // Swing the lens below the rim of the hood to follow the lamp.
        axis = norm(axis - up * .47f - side * .115f);
    }
    V3 eye = c + axis * 13;
    metal(ink);
    disc(eye, axis, 10, 0, 6);
    metal(copper);
    disc(eye, axis, 8.9f, 6, 7.9f);
    lit(pearl * 3);
    disc(eye, axis, 7.4f, 7.9f, 8.6f);
    metal(ink);
    disc(eye, axis, 6.21f, 8.6f, 9.3f);
    lit(blue * 2.2f);
    disc(eye, axis, 4.9f, 9.3f, 10);
    metal(ink);
    disc(eye - UP * .45f, axis, 2.8f, 10, 10.45f);
    lit(FG * 5.4f);
    V3 glint = UP * 1.4f + X * .68f;
    if (lookDown)
        glint = norm(up - axis * dot(up, axis)) * 1.41f + axis * .23f;
    sph(eye + axis * 10.55f + glint, 1.07f);
    pin(c + v3(11, 0, 16), norm(v3(.45f, 0, 1)), 6.74f);
    // The gimbal can look down at the incoming lights or turn up to
    // follow the flock. The hanging line stays plumb in both poses.
    auto turn = [=](V3 v) {
        if (lookDown) {
            V3 neutral = norm(v3(-.58f, -.58f, .89f));
            V3 target = norm(v3(-.22f, -1, .65f));
            V3 a = norm(cross(neutral, up)), b = norm(cross(target, v3(-.27f, .72f, .91f)));
            return target * dot(v, neutral) + b * dot(v, a) + cross(b, target) * dot(v, cross(a, neutral));
        }
        float co = cosf(elevation), si = sinf(elevation);
        return v3(v.x * co + v.y * si, v.y * co - v.x * si, v.z);
    };
    if (elevation != 0 || lookDown) {
        for (size_t i = first; i < prims.size(); ++i) {
            Prim &pr = prims[i];
            pr.c = c + turn(pr.c - c);
            pr.U = turn(pr.U);
            pr.Vv = turn(pr.Vv);
            pr.Wv = turn(pr.Wv);
        }
        up = turn(up);
        view = turn(view);
    }
    for (int i = 0; i < 3; i++)
        cable(c + X * 9 + Z * (i * 2), arc(.71f) + Z * (i * 2), 25 + i * 3, .43f);
    aerial(c + up * 17, up * 16, pearl);
    aerial(c + up * 18 - view * 6, norm(up - view * .55f) * 10, rose);
    V3 winch = bulb + UP * 71;
    metal(iron);
    rcone(c, winch, 6, 4);
    pin(winch, Z, 3.6f);
}

static void build(float elevation = 0, bool lookDown = false, bool close = false) {
    leg(at(577, 154, -24), at(562, 197, -36), at(588, 233, -42), at(575, 282, -42), false);
    leg(at(627, 157, -25), at(665, 194, -37), at(638, 228, -34), at(640, 283, -34), false);
    hull();
    leg(at(578, 151, 31), at(530, 180, 43), at(547, 222, 45), at(521, 250, 48), true, true, close);
    leg(at(655, 150, 35), at(701, 192, 47), at(694, 236, 48), at(724, 287, 47), true, false, close);
    crane();
    optics(elevation, lookDown);
    lantern();
    pen(M_PLAIN, ink);
}
} // namespace walker
