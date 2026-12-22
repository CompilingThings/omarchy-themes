// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// The last light on the hill.
#define SCENE_SKY "dusk.h"
#include "forest.h"

enum { SNOW = 20, BOARD, GLASSHOUSE, FIR, SEDGE };
static const V3 PAINT = GREEN * v3(.47, .67, .71), PATINA = GREEN * v3(.53, .71, .8);
#include "winter.h"
#include "shed.h"

static void ground_surf(V3 p, float dist, Surf &s) {
    s.alb = INK;
    s.refl = 0;
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == GLASSHOUSE) {
        if (fabsf(h.n.y) > .1) return;
        float x = fabsf(h.n.z) > .5 ? h.lp.x : h.lp.z;
        float u = (x + 17) * 2.5f, v = p.y * 1.28f;
        int i = floorf(u), j = floorf(v);
        bool litFloor = h2(pr.seed, j) > .38;
        float n = h3(i, j, pr.seed);
        float glint = .28f + .83f * h2(i, pr.seed);
        float mullion = sm(.05, .16, fr(u)) * sm(.94, .78, fr(u));
        s.alb *= glint * (.41f + .59f * mullion);
        float reflected = n2(p.x * .34f + p.z * .27f, p.y * .041f);
        s.emis = mix(INK, SUN, .26f) * (mullion * sq(reflected) * sm(.73, .43, fr(v)) * .33f);
        if (fr(u) < .67 && fr(v) < .51 && litFloor && n > .47)
            s.emis = (pr.seed % 3 == 0 ? JADE : mix(SUN, AMBER, h1(pr.seed))) * glint * (.18 + 1.49 * n * n);
        return;
    }
    if (pr.mat == SEDGE) {
        s.emis += s.alb * (.035f + .052f * n3(p * 14)) + under_snow(p, .36f) * .12f;
        s.refl = .006;
        return;
    }
    if (pr.mat == FIR) {
        s.alb *= .51f + .91f * n3(p * 2.77);
        return;
    }
    if (pr.mat == SNOW) {
        float n = fbm3(p * (dist < 50 ? 2.6f : .31f), 4);
        float m = fbm3(p * (dist < 50 ? 16.f : 1.46f), 3);
        if (pr.type == PATCH) s.emis = under_snow(p, n);
        s.alb *= .55 + .57 * n + .26 * m;
        s.n = norm(s.n + v3(n - .46, 0, m - .46) * .27);
        s.refl = .011;
        s.rough = .67;
        return;
    }
    if (pr.mat == BOARD) {
        V3 a = h.lp;
        float s1 = fbm2(a.y * 37 + 1.7f * n3(p * 6), a.x * 2.7f, 5);
        s.refl = .001;
        s.alb *= .18f + .89f * s1 + .47f * fbm3(p * 6, 4);
        s.n = norm(s.n + pr.Vv * (s1 - .5f) * .39);
        return;
    }
    common_surface(pr, h, p, rd, dist, s);
    if (pr.mat == LEAF) s.alb *= .59;
    if (pr.mat == ENAMEL) {
        s.refl = .002f;
        s.rough = .64f;
    }
}

static void tower(float x, float z, float h, float w) {
    float y = 0;
    V3 light = h > 40 ? JADE : AMBER;
    if (h == 44 || h == 35) {
        pen(GLASSHOUSE, DARK);
        box({x, h * .5f, z}, {w, h * .5f, w * .75f});
        for (int j = -1; j <= 1; j++) {
            lit(light, .93);
            box({x + j * w * .62f, h * .7f, z - .75f * w}, {.076, h * .29f, .068});
        }
        for (float f : {.93f, .96f, .99f})
            box({x, h * f, z}, {w * 1.03f, .159, w * .76f});
        return;
    }
    for (int k = 0; k < 3; k++) {
        float t = (k == 0 ? .72f : k == 1 ? .19f : .09f) * h;
        pen(GLASSHOUSE, DARK);
        box({x, y + t * .5f, z}, {w, t * .5f, w * .85f});
        lit(k == 2 ? SUN : light, k == 2 ? 1.53f : .78f);
        for (int sign : {-1, 1}) {
            box({x + sign * w, y + t * .5f, z - .84f * w}, {.113, t * .5f, .126});
        }
        y += t;
        box({x, y, z}, {w + .09f, .15f, w * .86f});
        w *= .72;
    }
    paint(STEEL);
    cyl({x, y, z}, {x, y + h * .17f, z}, .134);
    lit(HOT, 4);
    sph({x, y + h * .17f, z}, .29);
}
static void city() {
    seeds.s = 209;
    tower(85, 268, 48, 5.3);
    tower(121, 278, 57, 5.5);
    tower(132, 278, 44, 3.8);
    tower(53, 242, 35, 3);
    tower(156, 270, 37, 4.2);
    for (int i = 0; i < 510; i++) {
        float x = roll(-19, 199), z = roll(207, 347), dx = x - .39f * z;
        float downtown = expf(-sq(dx / 43) - sq((z - 282) / 45));
        float h = roll(4, 12) + downtown * roll(6, 30);
        if (i % 7 == 0 && downtown > .52) h += 6;
        float w = roll(1.55, 4.24);
        V3 a = {x, 0, z};
        pen(GLASSHOUSE, mix(STEEL, DARK, roll()));
        box(a + UP * h * .5, {w, h * .5f, w * .87f});
        if (i % 2) {
            float b = roll(.6, 3);
            box(a + UP * (h + b * .5f), {w * .67f, b * .5f, w * .65f});
            h += b;
        }
        if (i % 3 == 1) {
            lit(i % 4 ? JADE : AMBER, roll(.84, 3.1));
            box(a + UP * h, {w * .71f, .105, w * .74f});
        }
        if (i % 4 == 2) {
            float L = roll(1, 6);
            paint(STEEL);
            cyl(a + UP * h, a + UP * (h + L), .087);
            lit(HOT, 2.7);
            sph(a + UP * (h + L), .164);
        }
    }
}
static void pine(V3 p, float h, bool full) {
    pen(FIR, DARK);
    rcone(p - UP * .32, p + UP * h, h * .027, .021);
    int N = full ? 56 : 21;
    V3 c = mix(MOSS * .24, DARK, roll());
    for (int j = 0; j < N; j++) {
        V3 side = radial(j * 2.397f + roll(-.48, .48)), t = cross(side, UP);
        float f = .22f + .76f * j / N;
        float r = h * (1.19f - f) * roll(.13, .28);
        V3 a = p + UP * h * f, b = a + side * r - UP * roll(.04, .32) * r;
        pen(FIR, c);
        rcone(a, b, (full ? .025 : .047) * h * (1.18f - f), .008);
        if (!full && p.z < 126) {
            Rng hold = seeds;
            int count = p.z < 61 ? 10 : 4;
            for (int k = 0; k < count; k++) {
                V3 q = mix(a, b, roll(.16, .92));
                float l = r * roll(.27, .47);
                V3 v =
                    q +
                    (side * roll(.3, .91) + t * (k % 2 ? 1 : -1) * roll(.4, .92) - UP * roll(.09, .57)) * l;
                pen(FIR, c * roll(.66, 1.14));
                rcone(q, v, l * .18, .008);
                if (k % 4 == 1) {
                    pen(SNOW, ICE * .38f);
                    rcone(q + UP * l * .158, mix(q, v, .78) + UP * l * .088, l * .089, .004);
                }
            }
            seeds = hold;
        }
        if (full) {
            for (int k = 0; k < 12; k++) {
                V3 q = mix(a, b, k / 13.f);
                float l = (1 - k / 15.f) * r * .51f;
                V3 v = q +
                       (side * roll(.3, .91) + t * (k % 2 ? 1 : -1) * roll(.4, .95) - UP * roll(.1, .58)) * l;
                pen(FIR, c);
                rcone(q, v, l * .195, .018);
                if (roll() < .65) {
                    pen(SNOW, ICE * .78);
                    rcone(q + UP * l * .19, mix(q, v, .78) + UP * l * .162, l * .147, .01);
                }
                for (int i = 0; i < 6; i++) {
                    V3 head = mix(q, v, roll(.4, 1));
                    pen(FIR, c * roll(.82, 1.57));
                    rcone(head, head + (side + jitter(1) - UP * .75) * l * .23, l * .065, .005);
                }
            }
        }
    }
}
static void treeline() {
    seeds.s = 76;
    for (int i = 0; i < 6400; i++) {
        float z = roll(25, 219), x = roll(-.81, .83) * z;
        if (fbm2(x * .064, z * .061, 4) < .45f || (z < 61 && x < 17 && x > -10)) continue;
        float h = roll(1.27, 5.76);
        pine({x, drift(x, z) - .32f, z}, h, false);
    }
    for (V3 c : {v3(-10, 0, 13), v3(-12, 0, 18), v3(-8, 0, 22), v3(-6, 0, 27), v3(-1, 0, 26), v3(13.4, 0, 17),
                 v3(17, 0, 23)})
        pine({c.x, drift(c.x, c.z), c.z}, roll(5.4, 10.1), true);
    for (int i = 0; i < 230; i++) {
        float z = roll(8, 23), x = z * roll(-.76, .76);
        V3 p = {x, drift(x, z) - .12f, z};
        if (x > -7 && x < -3 && z > 12 && z < 20) continue;
        if (i % 7 == 0) {
            float r = roll(.15, .55);
            pen(STONE, DARK);
            ell(p, v3(.8, .61, 1.15) * r, roll(-.48, .48));
            snow(p + UP * r * .414, v3(.78, .31, 1.12) * r);
        } else {
            for (int j = 0; j < 15; j++) {
                V3 a = p + jitter(.11);
                a.y = drift(a.x, a.z) - .107f;
                V3 b = a + UP * roll(.25, .46) + jitter(.15);
                V3 offset = (b - a) * v3(1, 0, 1);
                b.y = fmaxf(b.y, drift(b.x, b.z) + .085f);
                b += offset * .57;
                V3 stem = mix(a, b, .7) - offset * .91 + UP * (.064f + .053f * (j % 3));
                auto curve = [&](float t) { return mix(mix(a, stem, t), mix(stem, b, t), t); };
                V3 colour = mix(MOSS, CYAN * .44f, roll());
                for (int k = 0; k < 7; k++) {
                    float t = k / 7.f, u = (k + 1) / 7.f;
                    pen(SEDGE, colour * (.75f + t));
                    rcone(curve(t), curve(u), .011f - .009f * t * t, .011f - .009f * u * u);
                    if (j % 3 == 0 && k >= 4) {
                        pen(SNOW, ICE * 1.2);
                        rcone(curve(t) + UP * .006, curve(u) + UP * .004, .008, .005);
                    }
                }
                if (j % 5 == 2) {
                    pen(SEDGE, CYAN * .65f);
                    V3 t = norm(b - stem);
                    rcone(curve(.81f), b, .008, .011);
                    rcone(b, b + t * .034, .011, .001);
                }
            }
        }
    }
}

static void build_scene() {
    set_camera({0, 30, 0}, {0, 25.9, 20}, 48);
    AMB_SKY = GREEN * v3(.56, .59, 1.91);
    AMB_GND = GREEN * v3(.2, .23, .68);
    FOG_AMB = GREEN * v3(.077, .14, .42);
    FOG_H = 41;
    FOG_S = .0039;
    T_FAR = 495;
    VIGN = .46;
    BLOOM = 1.31;
    AO_DIST = 3.4;
    DENOISE = 1.4;
    EXPOSURE = .92;
    valley();
    city();
    shed();
    treeline();
    for (int i = 0; i < 32; i++) {
        V3 a = {roll(-12, 2), 0, roll(22, 39)};
        a.y = drift(a.x, a.z);
        pine(a, roll(2, 6.4), i % 5 == 0);
    }
}
