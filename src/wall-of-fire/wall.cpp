// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 1 wall: the fire across the whole city at night. The avenue runs to the open
// gate 443; streams of light fly at the wall and burst on it, the allowed ones
// pass through the gate.
#include "city.h"

static void build_scene() {
    city_init();
    cview(v3(-26, 118, 670), v3(60, 140, 0), 42);
    FH = 370;
    FIRE_LY = 300;
    AMB_SKY = mix(LBG, MAGENTA, .3f) * .10f;
    EXPOSURE = .8f;
    FIRE_I = .73f;
    FIRE_COOL = .2f;
    FIRE_SCALE = 1.35f;
    FIRE_THICK = .7f;
    FIRE_EDGE = .07f;
    FIRE_FINE = .3f;
    SKYFIRE = .4f;
    FOG_S = .00003f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.45f, .5f, .7f));
    SUN_COL = mix(MAGENTA, LBG, .35f) * .9f;
    SUN_SOFT = .03f; // a cold fill from behind the camera, so that the towers have form
    VOL_LAMP_MIN = 1e9f;
    GATE_LAMP = 1.5e4f;
    GATE_WASH = 2.8e4f;
    BLOOM = .48f;
    gate("443");
    fire_wall(1.5e5f);
    // ---------- beyond the gate: the avenue runs on to the tower it protects
    {
        V3 gc = GATEC;
        Tw hub;
        hub.win = gc * 5;
        hub.lit = .28f;
        hub.alt = .1f;
        hub.detail = 1;
        hub.beacon = gc * 12;
        hub.mast = 0;
        WIN_ALT = mix(RED, MAGENTA, .5f);
        V3 anchor = v3(-9, 0, -683);
        tower(anchor, 29, 27, 30, 903, hub);
        // The distant beacon echoes the orbital relay on the other side.
        V3 core = anchor + UP * 47;
        gl(gc * 2.6f);
        sph(core, 8.8f);
        gl(mix(gc, GREEN, .35f) * 6);
        ring(core, norm(v3(.37f, 1, -.32f)), 21, .78f, 80);
        for (int s : {-1, 1}) {
            V3 q = anchor + X * (17 * s) + Z * 3;
            pen(M_TANK, CONC);
            penPar = 3;
            cyl(q, q + UP * (49 + 7 * s), 2.3f);
            gline(q + Z * 2.5f + UP * 9, q + UP * (49 + 7 * s) + Z * 2.5f, .68f, gc * 3);
        }
        lamp(core + Z * 12, gc * 1.4e4f, -UP, -2, -2, 14);
        Rng R{8};
        Tw in;
        in.win = mix(gc, GREEN, .3f) * 3.5f;
        in.lit = .22f;
        in.alt = 0;
        in.detail = 0;
        in.beacon = gc * 20;
        for (int i = 0; i < 60; i++) {
            float x = (R.f() < .5f ? -1 : 1) * (130 + R.f() * 420), z = -160 - R.f() * 900;
            float h = 40 + 150 * R.f() * R.f();
            tower(v3(x, 0, z), 14 + 10 * R.f(), 14 + 10 * R.f(), h, 700 + i, in);
        }
    }
    // ---------- the city on this side: data towers in blocks, the avenue down the middle
    {
        Rng R{21};
        for (int iz = -2; iz < 26; iz++)
            for (int ix = -34; ix <= 34; ix++) {
                float x = ix * 46.f + (R.f() - .5f) * 8, z = 750 - iz * 46.f + (R.f() - .5f) * 8;
                float r1 = R.f(), r2 = R.f(), r3 = R.f(), r4 = R.f(), r5 = R.f();
                if (z < 58 || fabsf(x) < 58)
                    continue;
                float av = sm(260, 60, fabsf(x));
                float h = 22 + 95 * r1 * r1 * (.6f + .6f * av) + 22 * av;
                if (z < 160)
                    h = fminf(h, 40 + z * .3f);
                if (z > 260)
                    h = fminf(h, 46 + .7f * fmaxf(fabsf(x) - 70, 0) + .12f * (630 - z));
                if (len(v3(x - cam.pos.x, 0, z - cam.pos.z)) < 40)
                    continue;
                Tw t;
                t.col = CONC * (.8f + .4f * r3);
                t.win = (r4 < .7f ? MAGENTA : mix(MAGENTA, RED, .5f)) * (1.0f + 1.6f * r5);
                t.lit = .09f + .18f * r5;
                t.alt = .2f;
                t.detail = lod(v3(x, 0, z), 300, 800);
                if (t.detail >= 1 && r5 > .84f && h > 34) {
                    t.sign = SIGNS[(iz * 7 + ix * 3 + 100) % 20];
                    if (t.sign[0] == 's')
                        t.sign = nullptr;
                    t.signC = (r4 < .5f ? BMAG : mix(RED, BMAG, .4f)) * 7;
                }
                tower(v3(x, 0, z), 12 + 7 * r2, 12 + 7 * r3, h * 1.15f, iz * 100 + ix + 5000, t);
                if (t.detail > 0 && h > 40) {
                    // Curtain-wall trim picks up reflected colour in the night.
                    V3 b = v3(x, 0, z);
                    V3 gloss = mix(t.win, RED, .35f);
                    float side = x > 0 ? -1 : 1;
                    V3 q = b + v3(side * (12.84f + 7 * r2), 0, 12 + 7 * r3);
                    float high = h * 1.15f * (.31f + .14f * r5);
                    if (r3 > .42f && t.detail == 2)
                        gline(q + UP * 7, q + UP * high, .135f, gloss * .6f);
                    if (h > 65 && r1 > .47f && !t.sign) {
                        V3 c = TOP + UP * 2.75f + Z * 3;
                        pen(M_PANEL, t.col * .6f);
                        penPar = 1.65f;
                        box(c, v3(4, 2.4f, 2.2f));
                        for (int a = -3; a <= 3; a++) {
                            gl(mix(ORANGE, gloss, r4) * (.2f + h2(iz, a) * 2));
                            box(c + v3(a, 1, 2.24f), v3(.29f, .67f, .07f));
                        }
                        if (r3 < .5f)
                            lamp(c + UP * 3, gloss * 340, -UP, .2f, .68f, 1);
                    }
                }
            }
        // lamps along the avenue
        const V3 TC = mix(BG, BROWN, .3f) * .2f;
        for (int k = 0; k < 12; k++)
            for (int s = -1; s <= 1; s += 2) {
                V3 q = v3(s * 38.5f, 0, 590 - k * 48.f);
                if (q.z < 50)
                    continue;
                pen(M_PLAIN, TC, .05f, .5f);
                rcone(q, q + v3(0, 15, 0), .35f, .2f);
                rcone(q + v3(0, 15, 0), q + v3(-s * 5.f, 15.8f, 0), .18f, .14f);
                gline(q + v3(-s * 2.5f, 15.3f, 0), q + v3(-s * 5.f, 15.7f, 0), .2f, BMAG * 12);
                lamp(q + v3(-s * 4.f, 14.5f, 0), mix(MAGENTA, FG, .3f) * 700, v3(0, -1, 0), -2, -2, .5f);
            }
    }
    // ---------- the traffic
    {
        Rng R{33};
        for (int i = 0; i < 3; i++) {
            float x = -20 + 20 * i + 4 * R.f(), y = 34 + 10 * R.f();
            V3 a = v3(x, y, cam.pos.z - 30), b = wpt(x, y, 0);
            V3 c = v3(x * .6f, y, -1300);
            stream(a, b, OKC, 11, i + 1, 0, .56f, .6f);
            stream(b, c, OKC, 11, i + 50, 0, .56f, .6f);
        }
        const float bx[] = {-930, -700, -400, -255, -125, 165,   285, 395,
                            620,  760,  960,  -480, 520,  -1150, 1180};
        const float by[] = {150, 230, 290, 215, 160, 245, 150, 300, 210, 120, 190, 110, 115, 130, 160};
        const float bs[] = {1, .8f, 1.1f, .9f, .75f, 1.05f, .8f, .9f, 1, .8f, 1, .6f, .6f, 1, .9f};
        for (int i = 0; i < 15; i++) {
            V3 P = wpt(bx[i], by[i], 17);
            burst(P, WN, DENYC, i + 3, bs[i] * 1.1f, .05f, 110, true, 1.0f, 1.14f);
            int ns = 1 + int(R.f() * 2);
            for (int k = 0; k < ns; k++) {
                V3 a = v3(P.x * .78f + (R.f() - .5f) * 90, P.y * .85f + 20 + 90 * R.f(),
                          cam.pos.z + 40 + R.f() * 260);
                stream(a, P + v3((R.f() - .5f) * 6, (R.f() - .5f) * 6, 0), DENYC, 13, i * 7 + k + 200, 0,
                       .38f);
            }
        }
    }
    AIR_LIGHT = [](V3 d, float dist) {
        V3 c = impact_light(d, dist);
        if (d.z >= 0)
            return c;
        float t = -cam.pos.z / d.z;
        V3 p = cam.pos + d * t;
        float dx = fabsf(p.x) - 47.f;
        float dy = p.y - 100.f;
        float side = expf(-fabsf(dx) * .115f) * sm(130, 90, p.y);
        float head = expf(-fabsf(dy) * .09f) * sm(70, 44, fabsf(p.x));
        float mist = expf(-sq(p.x / 66) - sq((p.y - 50) / 76));
        return c + deep(GATEC) * ((.092f * (side + head) + .034f * mist) * sm(98, 12, t - dist));
    };
    embers(2950, 950, 49, 55, .63f);
}
