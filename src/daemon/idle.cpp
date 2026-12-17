// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define CUSTOM_SKY
#define DAEMON_GROUND false
#define DAEMON_SHIFT (-46.f / 540)
#include "vixen.h"
#include "harbour.h"

static V3 sky(V3 d) {
    if (d.z > -.1f)
        return BLUE * .07f;
    return night::read(480 - 700 * d.x / d.z, 224 + 700 * d.y / d.z);
}

namespace hill {
using namespace port;
static const V3 bronze = mix(ORANGE, BROWN, .76f);
static const V3 copper = mix(BLUE, BROWN, .48f);
static const V3 wall = mix(MAGENTA, BLUE, .49f) * .56f;
static const V3 graphite = mix(BLUE, BG, .19f);
static V3 place(float x, float y, float d) { return v3((x - 480) * d / 700, (224 - y) * d / 700, -d); }
// The telescope and summit sit inside the loop. Only the brush lies
// between them and the camera. The nearer trees occlude everything.
static V3 brushLight(V3, V3 d, float dist, float &through) {
    through = 1;
    if (dist >= T_FAR || -d.z * dist < 301)
        return {};
    float x = 480 - 700 * d.x / d.z, y = 224 + 700 * d.y / d.z;
    if (x < 161 || x > 596 || y < 243 || y > 450)
        return {};
    float edge = 293 - 42 * night::gauss((x - 178) / 78) + 18 * night::gauss((x - 536) / 81);
    float f = sm(edge - 14, edge + 2, y) * sm(161, 193, x) * sm(596, 503, x) * sm(450, 402, y);
    through = 1 - f;
    return night::read(x, y) * f;
}
static void finish(const Prim &pr, const Hit &h, V3 p, V3 rd, float d, Surf &s) {
    if (pr.mat == M_USER + 3) {
        V3 rel = p - pr.c;
        float angle = atan2f(rel.z, rel.x);
        float k = fr((angle / PI + 1) * 23);
        float y = rel.y / pr.h.y;
        float seam = sm(.012f, .04f, fabsf(fr(y * 9) - .5f));
        float w = fbm3(p * .79f, 4);
        float colour = fbm2(2.3f * angle * pr.h.x, 5 * y, 4);
        float reflection = powf(sat(-.74f * s.n.x + .41f * s.n.y + .51f * s.n.z), 11);
        s.alb *= seam * (.43f + w + .28f * colour);
        s.emis += mix(MAGENTA, ORANGE, colour) * (.023f + .37f * reflection) * (.43f + .58f * w) * seam;
        s.emis += ORANGE * (.11f * sm(.032f, .01f, fabsf(k - .5f)));
        s.n = norm(s.n + v3(.02f * (w - .5f), .012f * colour, .008f * (k - .5f)));
        return;
    }
    if (pr.mat == M_USER + 4) {
        float a = fbm3(p * v3(1.8f, 1.19f, 2), 4);
        float b = n3(p * 6);
        float rim = sat(dot(s.n, norm(v3(-.7f, .4f, -.2f))));
        float factor = sm(-133, -33, p.y);
        s.alb *= (.31f + .69f * b) * (.37f + a);
        s.emis += BLUE * (.016f * sq(a) * (.55f + factor));
        s.emis += ORANGE * (.088f * sq(rim) * sq(a) * b * factor);
        s.n = norm(s.n + v3(a - .5f, b - .5f, a * b - .2f));
        return;
    }
    glazing(pr, h, p, rd, d, s);
}
static void railing(V3 base, float r, float height, int n) {
    pen(M_PLAIN, bronze, .1f);
    for (int i = 0; i < n; i++) {
        V3 p = base + spoke(i * 2 * PI / n) * r;
        cyl(p, p + UP * height, .049f);
    }
    for (float f : {.35f, 1.f})
        ring(base + UP * (height * f), UP, r, .067f, n);
}
static void telescope(V3 o) {
    V3 axis = norm(v3(-.84f, .63f, .56f)), side = norm(cross(axis, UP)), out = cross(side, axis);
    auto barrel = [&](float a, float b, float r, V3 col) {
        pen(M_PANEL, col, .1f, .25f);
        cyl(o + axis * a, o + axis * b, r);
    };
    barrel(13, 31, 4.81f, graphite);
    barrel(26, 42, 4.38f, wall);
    barrel(42, 51, 4.64f, graphite);
    barrel(50, 52, 4.89f, bronze);
    barrel(51, 52.2f, 4.36f, BG);
    V3 opt = o + axis * 52.23f;
    pen(M_PLAIN, mix(BG, BLUE, .52f), .28f, .052f);
    cyl(opt - axis, opt, 3.87f);
    for (float t : {22.f, 25.f, 29.f, 37.f, 41.f, 44.f, 48.f, 51.f}) {
        V3 a = o + axis * t;
        float r = t < 26 ? 4.97f : (t < 42 ? 4.54f : 4.84f);
        pen(M_PLAIN, bronze, .13f, .21f);
        cyl(a - axis * .39f, a + axis * .39f, r);
        light(ORANGE * .89f);
        ring(a + axis * .24f, axis, r, .064f, 48);
    }
    for (int i = 0; i < 16; i++) {
        V3 dir = side * cosf(i * PI / 8) + out * sinf(i * PI / 8);
        pen(M_PLAIN, bronze);
        rcone(o + axis * 26 + dir * 4.38f, o + axis * 41 + dir * 4.38f, .073f, .073f);
        pin(o + axis * 52.065f + dir * 4.55f, .096f, ORANGE * 2);
    }
    pen(M_PLAIN, metal);
    for (float t : {24.f, 33.f})
        beam(o + axis * t + out * 3, o + axis * t + out * 6.1f, .27f, .47f);
    V3 guide = o + out * 6.18f;
    cyl(guide + axis * 21, guide + axis * 39, .62f);
    pen(M_PLAIN, bronze);
    for (float t : {21.f, 28.f, 38.f})
        cyl(guide + axis * t, guide + axis * (t + .9f), .78f);
    pin(guide + axis * 39, .31f, BCYA * 2.4f);
}
static void observatory(V3 o, float r, bool main) {
    float top = main ? 23 : 12;
    pen(M_STONE, wall);
    cyl(o - UP * (top + 18), o, r * .96f);
    pen(M_USER + 3, copper, .21f, .23f);
    dome(o, v3(r, r, r));
    // Meridians of the rotating roof and a black slot for the refractor.
    V3 face = norm(v3(-.84f, 0, .56f)), side = norm(cross(face, UP));
    for (int i = 0; i < 36; i++) {
        V3 dir = spoke(i * PI / 18);
        if (main && fabsf(dot(side, dir)) < .3f && dot(face, dir) > 0)
            continue;
        V3 last = o + dir * r;
        for (int j = 1; j <= 24; j++) {
            float a = j * PI / 48;
            V3 u = dir * cosf(a) + UP * sinf(a);
            if (main && fabsf(dot(u, side)) < .27f && dot(face, u) > 0)
                break;
            V3 p = o + u * r;
            pen(M_PLAIN, bronze, .19f, .18f);
            rcone(last, p, .112f, .112f);
            last = p;
        }
    }
    if (main) {
        auto arch = [&](float a) { return face * cosf(a) + UP * sinf(a); };
        for (int i = 0; i < 50; i++) {
            V3 a = arch(.012f + i * .035f), b = arch(.012f + (i + 1) * .035f);
            V3 p = o + a * r, q = o + b * r;
            pen(M_PLAIN, BG, 0);
            beam(p, q, .138f, 5.56f);
            for (int s : {-1, 1}) {
                V3 left = p + side * (5.54f * s), right = q + side * (5.54f * s);
                pen(M_PANEL, bronze, .1f, .31f);
                beam(left, right, .47f, .33f);
                stripe(left + a * .49f, right + b * .49f, .061f, amber * 1.54f);
            }
        }
        telescope(o);
    }
    for (float y : {0.f, 1.4f, 6.5f, 8.f, top - 2, top}) {
        float w = (y == 8 ? 1.12f : 1.025f) * r;
        V3 c = o - UP * y;
        pen(M_PANEL, metal, .16f, .32f);
        cyl(c - UP * .37f, c + UP * .21f, w);
        light(amber * (y == 8 ? 2.03f : .83f));
        ring(c, UP, w, .082f, 96);
    }
    railing(o - UP * 7.8f, r * 1.104f, 1.27f, 64);
    for (int i = 0; i < 40; i++) {
        V3 n = spoke(i * PI / 20), left = cross(n, UP);
        V3 p = o + n * (r * .961f) - UP * 4;
        V3 col = mix(RED, YELLOW, .36f + .58f * h1(i));
        light(i % 13 == 1 ? BLUE * .77f : col * (.31f + 2.86f * sq(h1(i + 53))));
        boxF(p, v3(r * .054f, 1.91f, .13f), left, UP, n);
        pen(M_PLAIN, metal);
        boxF(p + n * .151f, v3(r * .056f, .093f, .068f), left, UP, n);
        boxF(p + n * .151f, v3(.076f, 1.95f, .068f), left, UP, n);
        if (i % 5 == 1 || i % 8 == 3) {
            int nslats = 2 + int(6 * h1(i + 137));
            for (int j = 0; j < nslats; j++) {
                V3 blind = p + n * .142f + UP * (1.78f - .275f * j);
                boxF(blind, v3(r * .054f, .055f, .04f), left, UP, n);
            }
        }
        if (!main || i % 2)
            continue;
        V3 low = p - UP * 11;
        pen(M_STONE, wall);
        boxF(low, v3(.72f, 6.94f, .62f), left, UP, n);
        stripe(low + UP * 5 + n * .67f, low - UP * 5 + n * .67f, .098f, amber * .87f);
        light(col * (.2f + 2.16f * sq(h1(i + 79))));
        V3 glass = low + left * 1.66f;
        boxF(glass, v3(.51f, 3.65f, .15f), left, UP, n);
        pen(M_PLAIN, metal);
        for (int j = -1; j <= 1; j++)
            boxF(glass + n * .173f + UP * (j * 1.87f), v3(.55f, .066f, .051f), left, UP, n);
    }
}
static void pine(V3 c, float h, Rng &r) {
    float rad = h * (.141f + .103f * r.f());
    V3 crown = c + UP * h + X * ((r.f() - .5f) * h * .16f);
    pen(M_PLAIN, BROWN * .15f);
    rcone(c - UP * 11, crown, h * .021f, h * .0023f);
    V3 leaves = mix(BG, BLUE, .04f + .12f * r.f());
    int count = 18 + int(h * 2.1f);
    for (int i = 0; i < count; i++) {
        float t = .19f + .8f * i / count;
        float phi = i * 2.39996f + .53f * r.f();
        float w = rad * (1.13f - t) * (.58f + .69f * r.f());
        V3 a = mix(c, crown, t), b = a + spoke(phi) * w - UP * (h * (.033f + .084f * r.f()));
        pen(M_USER + 4, leaves, 0);
        rcone(a, b, w * .37f, w * .025f);
        if (h < 7)
            continue;
        for (int s : {-1, 1}) {
            V3 f = mix(a, b, .52f) + spoke(phi + .74f * s) * (w * .49f);
            rcone(mix(a, b, .23f), f, w * .187f, .016f);
            rcone(mix(a, b, .72f), b + spoke(phi + .52f * s) * (w * .17f) - UP * (h * .032f * r.f()),
                  w * .079f, .009f);
        }
    }
}
static void lodge(V3 o, float w, float h, float a, Rng &r) {
    V3 dir = spoke(a), out = cross(dir, UP);
    V3 eave = o + UP * h;
    pen(M_STONE, graphite);
    boxY(o - UP * 7, v3(w * 1.03f, 7.05f, w * .77f), a);
    pen(M_USER, wall * (.13f + .26f * r.f()));
    int k = boxY(o + UP * (h * .5f), v3(w, h * .5f, w * .73f), a);
    auto &b = prims[k];
    b.par = .25f + .38f * r.f();
    b.cutA = 1.24f;
    b.cutB = 2.46f;
    b.cutC = .25f;
    b.cutD = .28f;
    float steep = .29f + .41f * r.f();
    V3 peak = eave + UP * (w * steep);
    pen(M_STONE, wall * .17f);
    for (int j = 0; j < 21; j++) {
        float t = j / 21.f;
        boxY(eave + UP * (w * steep * t), v3(w * (1 - t), w * steep / 41, w * .71f), a);
    }
    for (int i : {-1, 1}) {
        pen(M_PANEL, graphite, .086f, .29f);
        penPar = .79f;
        V3 p = eave + dir * (i * w * 1.09f);
        beam(p, peak, .11f, w * .83f);
        pen(M_PLAIN, bronze, .19f);
        beam(p - out * (w * .84f), p + out * (w * .84f), .095f, .086f);
        stripe(p + out * (w * .84f), peak + out * (w * .84f), .044f, mix(ORANGE, RED, r.f()) * .34f);
        V3 corner = eave + dir * (i * w * .977f) + out * (.733f * w);
        pen(M_PLAIN, metal, .18f);
        cyl(corner - UP * h, corner, .083f);
        for (int j = 1; j < 5; j++) {
            V3 m = corner - UP * (h * j / 5);
            pen(M_PLAIN, bronze);
            cyl(m, m + UP * .12f, .135f);
        }
        // Recessed triangular attic.
        V3 v = dir * (i * w * .46f);
        V3 q = eave + out * (w * .72f) + v * .69f + UP * (w * steep * .356f);
        light(r.f() > .41f ? BLUE * .068f : ORANGE * (.41f + 2.9f * r.f()));
        boxY(q, v3(.3f, w * steep * .238f, .06f), a);
        pen(M_PLAIN, metal);
        boxY(q + out * .068f, v3(.028f, w * steep * .238f, .023f), a);
    }
    pen(M_PLAIN, bronze, .11f);
    beam(eave + dir * w + out * (.75f * w), eave - dir * w + out * (.75f * w), .14f, .076f);
    beam(peak - out * (w * .86f), peak + out * (w * .86f), .146f, .154f);
    V3 bulb = eave + out * (.82f * w) - UP * .48f;
    pen(M_PLAIN, bronze);
    beam(bulb + UP * .16f - out * (w * .12f), bulb + UP * .16f, .036f, .051f);
    cyl(bulb + UP * .11f, bulb + UP * .24f, .177f);
    pin(bulb, .143f, ORANGE * 6.7f);
    lamp(bulb + out * .38f, ORANGE * 6.8f, norm(out * .04f - UP), .11f, .81f, .35f);
    V3 chimney = peak + dir * (w * .63f) - out * 1.5f;
    pen(M_STONE, wall * .46f);
    boxY(chimney - UP * .86f, v3(.45f, 1.89f, .54f), a);
    pen(M_PANEL, metal);
    boxY(chimney + UP * 1.06f, v3(.63f, .14f, .68f), a);
    for (int sign : {-1, 1}) {
        V3 foot = chimney + UP * 1.2f + out * (.32f * sign);
        cyl(foot, foot + UP * .56f, .193f);
        pen(M_PLAIN, bronze);
        cyl(foot + UP * .48f, foot + UP * .61f, .224f);
    }
}
static void district() {
    Rng r{690};
    for (int i = 0; i < 190; i++) {
        float x = r.f() * 960, y = 296 + 85 * r.f() + 34 * night::gauss((x - 540) / 243);
        if (x > 130 && x < 840)
            continue;
        float d = 670 + r.f() * 650;
        V3 base = place(x, y, d);
        flats(base - UP * 210, 6 + 11 * r.f(), 210, .69f * r.f(), graphite, .54f, .16f, false);
    }
    V3 rotunda = place(364, 197, 397);
    observatory(rotunda, 21, true);
    observatory(place(440, 234, 377), 8, false);
    pen(M_STONE, graphite);
    cyl(rotunda - UP * 141, rotunda - UP * 23, 32);
    railing(rotunda - UP * 23, 31, 1.4f, 90);
    V3 hill = place(357, 346, 405);
    pen(M_USER + 4, graphite, 0);
    ell(hill, v3(73, 57, 72));
    for (float t : {.13f, .63f, 1.03f, 1.74f, 2.33f, 2.71f}) {
        V3 p = rotunda + spoke(t) * 23.f;
        lamp(p - UP * 10.29f, amber * 31.f);
        pen(M_PLAIN, bronze, .15f);
        cyl(p - UP * 9.66f, p - UP * 8.1f, .12f);
        cyl(p - UP * 9.46f, p - UP * 9.16f, .53f);
        pin(p - UP * 9.66f, .46f, ORANGE * 5);
    }
    lamp(rotunda + v3(-36, 26, 16), mix(ORANGE, BRIGHT_RED, .5f) * 654);
    lamp(rotunda + v3(-23, 15, 21), ORANGE * 145);
    lamp(rotunda + v3(0, -17, 39), ORANGE * 153);
    lamp(rotunda + v3(0, -33, 58), ORANGE * 78);
    lamp(rotunda + v3(9, 17, 27), BBLU * 83);
    for (int i = 0; i < 37; i++) {
        V3 q = rotunda + spoke(i * PI / 36) * 32;
        pen(M_PLAIN, bronze);
        cyl(q - UP * 23.46f, q - UP * 21.8f, .097f);
        pin(q - UP * 21.8f, .235f, ORANGE * 6.1f);
    }
    for (int i = 0; i < 150; i++) {
        float x = 227 + 252 * r.f();
        float y = 252 + .0014f * sq(x - 357) + 40 * r.f();
        float d = 328 + 43 * r.f();
        float h = 6 + 13 * r.f();
        if (x > 275 && x < 322 && d < 354)
            d += 33;
        if (x > 400 && x < 446 && d < 349)
            d += 24;
        if (x > 305 && x < 418)
            h *= .71f;
        pine(place(x, y, d), h, r);
    }
    lodge(place(298, 297, 340), 11, 17, .53f, r);
    lodge(place(423, 296, 336), 8, 12, -.27f, r);
    lodge(place(385, 303, 322), 7, 9, .82f, r);
    pen(M_USER + 4, graphite * .19f, 0);
    // The bottom of the valley and a belt of small, more distant firs.
    box(place(480, 553, 290), v3(238, 52, 4));
    Rng wood{234};
    for (int i = 0; i < 126; i++) {
        float x = i * 7.7f + wood.f() * 4;
        float y = 438 + wood.f() * 23;
        float d = 288 + wood.f() * 8;
        pine(place(x, y, d), 10 + wood.f() * 14, wood);
    }
    for (int i = 0; i < 5; i++) {
        float d = 253 - i * 37;
        for (float x = -29; x < 1012; x += 24 + r.f() * 46) {
            float y = 404 + 41 * i + 44 * r.f() - 49 * night::gauss((x - 78) / 147) -
                      42 * night::gauss((x - 869) / 161);
            V3 ground = place(x, y, d);
            pen(M_USER + 4, graphite, 0);
            ell(ground - UP * 30, v3(21, 23, 15));
            float exclusion = 0;
            if (i < 3 && r.f() < .47f) {
                float a = 1.71f * r.f() - .38f, h = 15 + 7 * r.f(), w = 3.6f + 4 * r.f();
                lodge(ground - UP * 16, w, h, a, r);
                exclusion = w * 1.23f;
            }
            for (int j = 0; j < 11; j++) {
                V3 p = ground + X * (r.f() * 22 - 11) + Z * (4 * r.f() - 2) - UP * (r.f() * 8);
                float h = (29 + r.f() * 49) * d / 700;
                if (exclusion > 0 && fabsf(p.x - ground.x) < exclusion + 1.4f) {
                    if (j % 4) {
                        p = p - Z * (exclusion + 4);
                    } else {
                        p = p + Z * (exclusion + 5) - UP * 7;
                        h *= .62f;
                    }
                }
                pine(p, h, r);
            }
        }
    }
    for (float x : {92.f, 194.f, 639.f, 857.f}) {
        float y = 478 + 46 * r.f() - 39 * night::gauss((x - 945) / 138);
        lodge(place(x, y, 91) - UP * 17, 3.68f + 1.72f * r.f(), 17, r.f() - .86f, r);
        V3 p = place(x + 29, y + 17, 83);
        lamp(p, ORANGE * 25);
    }
    for (int i = 0; i < 68; i++) {
        float x = r.f() * 960;
        float h = 34 + r.f() * 58 + 138 * powf(fabsf(x - 480) / 480, 5);
        pine(place(x, 563, 77), h * .11f, r);
    }
}
} // namespace hill
static void build_scene() {
    kit_init();
    cam = {v3(0, 0, 0), -Z, X, UP, 700.f / 540};
    T_FAR = 2200;
    FOG_S = .00075f;
    FOG_H = 211;
    FOG_AMB = mix(BLUE, RED, .22f) * .123f;
    VOL_LAMP_MIN = 7;
    AMB_SKY = BLUE * .31f;
    AMB_GND = MAGENTA * .058f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.92f, .33f, -.45f));
    SUN_COL = mix(ORANGE, FG, .3f) * .79f;
    SUN_SOFT = .091f;
    FIREFLY = 16;
    BLOOM = 1.45f;
    USER_SURF = hill::finish;
    EMIT = hill::brushLight;
    night::ridges();
    night::sleeping();
    night::ears();
    night::muzzle();
    night::brush();
    hill::district();
}
