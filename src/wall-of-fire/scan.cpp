// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 5 scan: a port scan. From one far tower a fan of streams tries the wall one
// port after another; each ends in a burst over the burner that carries the
// port's number, the oldest bursts already fading down the length of the fire.
#include "city.h"

// Fit the large foreground units to the actual vent and tank footprints.
// On a stepped roof those can be much smaller than the building below.
static void roof_detail(size_t begin, V3 steel, V3 light, float variant, float tint) {
    size_t end = prims.size();
    for (size_t i = begin; i < end; ++i) {
        const Prim p = prims[i];
        if (p.mat == M_TANK && p.type == CYL) {
            float r = p.h.x, h = p.h.y;
            V3 rail = p.c - X * (r + .18f);
            pen(M_PLAIN, steel * 2.f, .21f, .37f);
            for (float level : {.12f, .82f})
                ring(p.c + UP * (h * level), UP, r + .04f, .089f, 42);
            for (int j : {-1, 1}) {
                V3 a = rail + Z * (.54f * j);
                cyl(a, a + UP * (h + .5f), .077f);
                cyl(a + UP * h, a + UP * h + X * .59f, .075f);
            }
            for (float y = .36f; y < h; y += .56f)
                cyl(rail + UP * y - Z * .54f, rail + UP * y + Z * .54f, .06f);
            if (tint > .5f) {
                gl(light * .52f);
                ring(p.c + UP * (h * .76f), UP, r + .045f, .068f, 44);
            }
        }
        if (p.mat != M_LOUVRE || p.type != BOX)
            continue;
        V3 base = p.c + UP * p.h.y;
        float w = p.h.x, d = p.h.z;
        if (variant < .51f) {
            // Fans recessed inside a steel lip, with guards over the blades.
            V3 along = w > d ? X : Z;
            float span = fmaxf(w, d);
            float r = fminf(fminf(w, d) * .89f, span * .454f);
            for (int s : {-1, 1}) {
                V3 a = base + along * (.5f * span * s);
                pen(M_TANK, steel, .15f, .36f);
                cyl(a, a + UP * .63f, r);
                pen(M_PLAIN, steel * .12f);
                a += UP * .63f;
                cyl(a, a + UP * .06f, r * .89f);
                pen(M_PLAIN, steel * 2.2f, .17f, .28f);
                cyl(a, a + UP * .32f, r * .18f);
                for (int k = 0; k < 9; k++) {
                    float b = 2 * PI * k / 9;
                    V3 arm = v3(cosf(b), 0, sinf(b)) * r;
                    beam(a + UP * .17f, a + UP * .17f + arm * .87f, .045f, .081f * r);
                }
                ring(a + UP * .28f, UP, r * .66f, .047f, 30);
                gl(light * (.42f + .72f * tint));
                ring(a + UP * .063f, UP, r * .897f, .069f, 34);
            }
        } else if (variant < .68f) {
            // A glazed section of a rooftop service floor, under a projecting eave.
            float h = 2.1f + tint;
            pen(M_PANEL, steel * .65f, .1f, .32f);
            box(base + UP * (h * .5f), v3(w, h * .5f, d));
            box(base + UP * h, v3(w + .48f, .19f, d + .48f));
            for (int k = -3; k <= 3; ++k) {
                gl(light * (.08f + .86f * sq(h2(k, p.seed))));
                box(base + v3(-w, .55f * h, d * k * .26f), v3(.06f, .23f * h, d * .105f));
                box(base + v3(w * k * .26f, .55f * h, d), v3(w * .105f, .23f * h, .06f));
            }
            V3 tip = base + UP * (h + 3.f + 4.f * tint);
            pen(M_PLAIN, steel);
            cyl(base + UP * h, tip, .112f);
            cyl(tip - UP - Z, tip - UP + Z, .078f);
            gl(mix(light, RED, .6f) * 5);
            sph(tip, .23f);
        } else {
            // A run of ceramic bushings feeding horizontal copper bars.
            for (int j : {-1, 0, 1}) {
                V3 a = base + X * (j * .59f * w);
                float h = 1.5f + .56f * j;
                pen(M_TANK, mix(steel, BROWN, .21f), .15f, .34f);
                for (int s : {-1, 1}) {
                    V3 pin = a + Z * (.72f * d * s);
                    cyl(pin, pin + UP * h, .19f);
                    for (int k = 1; k < 5; ++k)
                        cyl(pin + UP * (k * h / 5), pin + UP * (k * h / 5 + .095f), .36f);
                }
                cyl(a + UP * h - Z * (.78f * d), a + UP * h + Z * (.78f * d), .14f);
            }
        }
    }
}

static void build_scene() {
    city_init();
    CLOUDS = 0;
    // Backlit banks of smoke between the skyline and the scanner.
    SKY_USER = [](V3 d, V3 night) {
        V3 c = fire_sky(d, night);
        float x = 5 * atan2f(d.z, d.x), y = d.y * 12;
        float plume = eddies(x + 5.7f, y * .7f, 4);
        float bank = eddies(3 * x + plume, 2 * y + 2 * plume, 6);
        float thickness = sm(-.14f, .27f, bank * .65f + plume) * sm(.5f, .1f, d.y);
        float copper = sm(.36f, .04f, d.y + plume * .09f);
        return mix(c, mix(deep(MAGENTA) * .027f, F_MID * .18f, copper), thickness * .75f);
    };
    cview(v3(-230, 70, 300), v3(300, 84, 0), 50);
    BURNER_STEP = 124;
    EXPOSURE = .8f;
    FIRE_I = .5f;
    FIRE_COOL = .1f;
    FIRE_SCALE = 2.2f;
    FIRE_EDGE = .04f;
    FIRE_THICK = .45f;
    FIRE_FINE = .3f;
    FIRE_BASE = .4f;
    FH = 230;
    SKYFIRE_DIR = v3(.6f, 0, -1);
    SKYFIRE = .6f;
    VOL_LAMP_MIN = 1e9f;
    BLOOM = .43f;
    AVE_HW = 0;
    BURNER_FINE = 1100;
    PORT0 = 40;
    PORT_H = 5.2f;
    BURNER_Z = 30;
    FIRE_BOUNCE = 1.6e4f;
    BURST_LAMP = 2.5e4f;
    BURST_I = 1.35f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.6f, .5f, .6f));
    SUN_COL = mix(MAGENTA, LBG, .35f) * .5f;
    SUN_SOFT = .03f;
    fire_wall(6e4f, 125, 1700);
    // ---------- the scanner: one tall dark tower far out in the city, a cold eye at its top
    static const V3 SRC = v3(1065, 350, 404);
    static const V3 axis = norm(v3(-.85f, -.27f, -.56f));
    {
        Tw t;
        t.col = CONC * .8f;
        t.win = MAGENTA * 2.5f;
        t.lit = .1f;
        t.detail = 1;
        t.mast = 0;
        tower(v3(1065, 0, 414), 36, 36, 338, 77, t);
        V3 ax = axis;
        pen(M_PANEL, CONC, .13f, .36f);
        cyl(SRC - ax * 25, SRC, 33);
        for (int k = 0; k < 4; k++) {
            float radius = 36 - 5 * k;
            V3 c = SRC + ax * (k * 5.f);
            pen(M_TANK, CONC, .14f, .37f);
            cyl(c, c + ax * 3, radius);
            gl(DENYC * (2 + k));
            ring(c + ax * 3, ax, radius - .6f, 1.15f, 80);
        }
        // Stepped collars on the emitter, framed by two maintenance booms.
        V3 side = perp(ax), up = cross(ax, side);
        for (int k = 0; k < 42; k++) {
            float a = k * PI / 21;
            V3 radial = side * cosf(a) + up * sinf(a);
            V3 p = SRC + radial * 37;
            pen(M_PANEL, CONC);
            penPar = 2;
            beam(p - ax * 21, p + ax * 2, 1.3f, 1.8f);
            if (k % 3 == 0)
                gline(p, p + radial * 3, .66f, BMAG * 4);
        }
        for (int k : {-1, 1}) {
            V3 p = SRC + side * (32 * k);
            pen(M_TANK, CONC);
            penPar = 4;
            cyl(p - UP * 53, p + UP * 28, 2.7f);
            gline(p + UP * 28, p + UP * 34, 1.5f, RED * 9);
            gl(BMAG * 2.6f);
            ring(p - UP * 31, UP, 4, .75f, 24);
        }
        gl(DENYC * 9);
        sph(SRC + ax * 21, 11);
        lamp(SRC + ax * 27, DENYC * 3e5f, -UP, -2, -2, 6);
    }
    V3 origin = SRC + axis * 30;
    // ---------- the scan: port after port along the wall, the newest nearest
    {
        Rng R{9};
        for (int i = 0; i < 8; i++) {
            float xw = i * 124.f;
            float y = 107 + 6 * sinf(i * 1.7f) - i * 2;
            V3 P = v3(xw, y, 17);
            float age = sat(i / 7.f);
            burst(P, WN, DENYC, i + 3, 1.48f / (1 + 2.0f * age), age * .54f, i < 3 ? 160 : 85, true, .92f,
                  .95f - .27f * age);
            stream(origin + v3((R.f() - .5f) * 4, (R.f() - .5f) * 4, 0), P, DENYC,
                   (i == 0 ? 18.f : 13.f) * (1 - .5f * age), i + 200, 0, .53f, 1.3f);
        }
        // the next port, not yet tried: only the thread, still on its way
        {
            V3 P = v3(-124, 95, 17);
            V3 mid = mix(origin, P, .81f);
            stream(origin, mid, DENYC, 16, 555, 0, .48f, 1.4f);
            gl(mix(FG, DENYC, .2f) * 40);
            sph(mid, 1.2f);
        }
    }
    // ---------- the dark city on this side
    {
        Rng R{21};
        WIN_ALT = mix(RED, MAGENTA, .5f);
        for (int iz = 0; iz < 30; iz++)
            for (int ix = -14; ix <= 44; ix++) {
                float x = ix * 46.f + (R.f() - .5f) * 8, z = 110 + iz * 46.f + (R.f() - .5f) * 8;
                float r1 = R.f(), r2 = R.f(), r3 = R.f(), r4 = R.f(), r5 = R.f();
                V3 q = v3(x, 0, z);
                float h = 20 + 95 * r1 * r1;
                if (z < 260)
                    h = fminf(h, 14 + (z - 100) * .25f);
                {
                    float dc = len(q - v3(cam.pos.x, 0, cam.pos.z));
                    if (dc < 700)
                        h = fminf(h, 34 + dc * .07f);
                }
                {
                    V3 c0 = v3(cam.pos.x, 0, cam.pos.z);
                    if (len(q - c0) < 60)
                        continue;
                }
                if (len(q - v3(1065, 0, 414)) < 70)
                    continue;
                Tw t;
                t.col = CONC * (.8f + .4f * r3);
                t.win = (r4 < .7f ? MAGENTA : mix(MAGENTA, RED, .5f)) * (1.4f + 2 * r5);
                t.lit = .08f + .16f * r5;
                t.detail = lod(q, 310, 700);
                if (t.detail >= 1 && r5 > .9f && h > 30 && z > 220) {
                    t.sign = SIGNS[(iz * 7 + ix * 3 + 100) % 20];
                    t.signN = v3(-1, 0, 0);
                    t.signC = (r4 < .5f ? BMAG : mix(RED, BMAG, .4f)) * 7;
                }
                size_t first = prims.size();
                tower(q, 12 + 7 * r2, 12 + 7 * r3, h, iz * 100 + ix + 5000, t);
                if (t.detail == 2) {
                    V3 cold = mix(deep(MAGENTA), BCYA, .2f + .62f * r3);
                    if (!t.sign)
                        roof_detail(first, t.col, cold, h2(ix, iz + 735), r4);
                    if (r5 < .66f)
                        lamp(TOP + UP * 11, cold * (810 + 960 * r2), -UP, .24f, .85f, 2);
                    // Service gantries carry a steel cable trunk and three
                    // copper coolant lines back into the building.
                    V3 start = TOP + v3(-6, 1.1f, -6.4f);
                    if (r2 > .38f) {
                        pen(M_PANEL, t.col * .5f, .06f, .51f);
                        box(start + v3(6, 0, 1), v3(6, .43f, 1.5f));
                        for (int j = 0; j < 3; j++) {
                            V3 f = start + v3(0, .82f, .86f * j);
                            pen(M_TANK, mix(t.col, BROWN, .28f), .16f, .28f);
                            penPar = 1.6f;
                            cyl(f, f + X * 11, .31f);
                            cyl(f, f - UP * 2, .31f);
                            cyl(f + X * 11, f + X * 11 - UP * 2, .31f);
                            for (float t : {0.f, 3.f, 7.5f, 11.f}) {
                                V3 pin = f + X * t;
                                cyl(pin - X * .15f, pin + X * .15f, .41f);
                            }
                        }
                    }
                    if (r4 < .56f && r2 <= .38f) {
                        V3 f = TOP + v3(-4, 0, -4);
                        pen(M_PANEL, CONC, .1f, .36f);
                        box(f + UP * .9f, v3(3, .9f, 2.6f));
                        for (int a = -2; a < 3; a++)
                            gline(f + v3(a, 1.8f, -2), f + v3(a, 1.8f, 2), .16f, cold * (1.2f + r1));
                    }
                }
            }
    }
    AIR_LIGHT = [](V3 d, float dist) {
        V3 q = SRC + axis * 27 - cam.pos;
        float t = dot(d, q);
        float r2 = dot(q - d * t, q - d * t);
        V3 halo = deep(MAGENTA) * ((.6f / (1 + r2 / 325) + .09f * expf(-r2 / 4800)) * sm(170, 20, t - dist));
        return halo + impact_light(d, dist);
    };
    embers(2600, 1500, 54, 55, .44f);
}
