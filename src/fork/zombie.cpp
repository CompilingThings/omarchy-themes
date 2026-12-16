// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 4 zombie: one branch of the river has gone dark. Its bed is still there, pale and cracked, with a
// few last dim red pools; the lamps along it are out; the living streams shine on either side of it.
#include "river.h"

static void grow(float x, float z, float s0, float a0, float a1, float L, float w, int gen, float t0, float t1,
                 V3 pcol, float live, Rng &R) {
    const int LAST = 5;
    float ang = (a0 + a1) * .5f;
    V3 col = mix(ramp((t0 + t1) * .5f), WHITEW, sat((t1 - t0) * 1.1f));
    if (gen == 1 && ang < .1f && ang > -.3f)
        live = 0; // the middle branch of the first split is the dead one, and everything below it
    std::vector<SPt> pts;
    float len = gen == LAST ? 6600 + 500 * R.f() : gen == 0 ? L : L * (.8f + .4f * R.f());
    run(pts, x, z, gen == 0 ? 0 : ang, len, w, gen == LAST ? fmaxf(w * .8f, 7) : w * .9f, pcol, col,
        fminf(len, 700) * .5f, gen == LAST ? .5f : 1.0f - .1f * gen, .0045f, R.f() * 6, live, 60, 2);
    float s1 = add_line(pts, s0);
    if (gen == LAST) return;
    if (live > 0) forks.push_back({x, z, w, col});
    float sh = .36f + .28f * R.f();
    float am = a0 + (a1 - a0) * sh, tm = t0 + (t1 - t0) * sh;
    float Ln = gen == 0 ? 420 : L * .9f;
    grow(x, z, s1, a0, am, Ln, w * sqrtf(sh) * 1.05f, gen + 1, t0, tm, col, live, R);
    grow(x, z, s1, am, a1, Ln, w * sqrtf(1 - sh) * 1.05f, gen + 1, tm, t1, col, live, R);
}
static float extent(float x, float z) {
    float a = x * 3800 / fmaxf(1300, cam.pos.z - z);
    float r = 4300 + 4200 * (fbm2(a * .00158f + 5, 4.17f, 4) - .47f) + 1080 * sinf(a * .0035f);
    return sm(r + 1570, fmaxf(1650, r - 1750), cam.pos.z - z);
}
static float mtn(float x, float z) {
    float dp = cam.pos.z - z;
    return fmaxf(sm(6800, 9500, dp) * (.7f + .6f * fbm2(x * .0003f, z * .0003f, 3)),
                 .8f * sm(.78f, 1.3f, fabsf(atan2f(x, 900 - z))));
}
// Dry clay plates. Break the fractures with small displacements and
// vary the tone of adjacent pieces and the sediment between them.
static float clay(float x, float z) {
    float u = .85f * x + .21f * z + .38f * fbm2(x * 1.13f, z * .94f, 4);
    float v = .75f * z - .21f * x + .4f * fbm2(x * .91f + 8, z * 1.13f, 4);
    int i = int(floorf(u)), j = int(floorf(v));
    float first = 10, second = 10, tint = 0;
    for (int a = i - 1; a <= i + 1; a++)
        for (int b = j - 1; b <= j + 1; b++) {
            float d = sq(u - a - .14f - .72f * h2(a, b)) + sq(v - b - .14f - .72f * h2(a + 18, b));
            if (d < first) {
                second = first;
                first = d;
                tint = h2(a, b + 4);
            } else if (d < second)
                second = d;
        }
    float fissure = sm(.112f, .007f, sqrtf(second) - sqrtf(first));
    return (.84f + .33f * tint) * (1 - fissure * .52f);
}

static void build_scene() {
    river_init();
    L_SCALE = .6f;
    L_FLOOR = 5;
    DEPTH_K = 1.5f;
    RS = 100;
    OPEN_R = 40;
    MESA_H = 30;
    MESA_C = .52f;
    CRAG = 4;
    LIGHT_E = 55;
    KL = 9;
    DOT_CELL = 6;
    DOTS = 1.1f;
    DOT_NEAR = 120;
    BED_PALE = 1.03f;
    view(v3(-30, 210, 330), v3(22, 0, -420), 44);
    // three first branches: left alive, middle dead, right alive
    {
        Rng R{41};
        std::vector<SPt> pts;
        float x = 0, z = 560;
        run(pts, x, z, 0, 300, 40, 38, WHITEW, WHITEW, 10, .4f, .004f, .9f, 1, 80);
        float s1 = add_line(pts, 0);
        forks.push_back({x, z, 38, WHITEW});
        grow(x, z, s1, -.66f, -.20f, 330, 24, 1, 0, .36f, WHITEW, 1, R);
        grow(x, z, s1, -.20f, .13f, 300, 29, 1, .4f, .6f, WHITEW, 0, R);
        grow(x, z, s1, .13f, .66f, 330, 24, 1, .64f, 1, WHITEW, 1, R);
    }
    EXTENT = extent;
    WAVES = [](float x, float z, const Cell &c) {
        if (c.live > .5f) return 0.f;
        float bars = sm(.34f, .62f, fbm2(c.lat * .21f, c.s * .022f, 4));
        return (.92f * bars + .92f * ridged(x * .39f + 3, z * .27f, 4)) * sm(0, -1.5f, c.d);
    };
    CURRENT = [](V3 p, const Cell &c, float) {
        float eddy = fbm2(p.x * .44f, p.z * .35f, 4);
        float chop = fbm2(p.x * 1.1f + 3, p.z * .85f, 4);
        float q = (eddy - .46f) * 1.28f + (chop - .46f) * .48f;
        float hit = sm(.29f, .9f, c.spray);
        V3 flow = current(c.col, c.lat * .7f + q, c.s * .72f, sm(.4f, -5, c.d), p, .22f * c.spray);
        V3 rapids = c.col * (.52f + 2.65f * sq(eddy) + 1.1f * chop) +
                    BRIGHT_FOREGROUND * (.57f * sm(.56f, .84f, chop + .22f * eddy));
        return mix(flow, rapids, .85f * hit);
    };
    // Diffuse light from the opposite canyon wall reaches into the shadow
    // on the silt. Incandescent pockets collect between the dry bars.
    GROUND_EXTRA = [](V3 p, float dist, const Cell &c, Surf &s) {
        if (c.live > .5f || c.d > 40 || dist > 3600) return;
        float k = sm(3600, 1500, dist) * sm(40, 2, c.d);
        float bed = sm(2, -1, c.d);
        float ripple = fbm2(c.lat * .21f, c.s * .022f, 4);
        if (dist < 870 && bed > 0) {
            float bars = fbm2(p.x * .079f, p.z * .038f, 4);
            float grit = fbm2(p.x * 2.6f, p.z * 2.1f, 3);
            float dry = clay(p.x, p.z);
            V3 silt = mix(DFG, FG, .52f) * ((.44f + .44f * ripple) * dry * (.66f + .74f * grit));
            float amount = sm(870, 495, dist) * bed;
            s.alb = mix(s.alb, silt, amount);
            s.emis = mix(s.emis, silt * (.066f + .092f * bars), amount);
        }
        float shade = .32f + .68f * sm(.12f, .78f, ripple);
        s.emis += s.alb * mix(DFG, BLUE, .41f) * (.46f * k * (.63f + bed * shade));
        s.alb *= 1 - .63f * k * bed;
        float pockets =
            sm(.63f, .715f, fbm2(c.lat * .17f + 21 + .019f * p.x, c.s * .038f, 4) - .3f * (ripple - .48f));
        s.emis += RED * RED *
                  (.29f * sm(850, 490, dist) * k * bed * pockets * (.5f + .6f * n2(p.x * .87f, p.z * .7f)));
    };
    MTN = mtn;
    L_MTN = 800;
    L_MBASE = 100;
    DET_M = 30;
    map_view(70, 12500, MAPRES);
    river_bake();
    {
        Rng Q{19};
        int made = 0;
        for (int k = 0; k < 300000 && made < 9000; k++) {
            float a = 120 + 2200 * sq(Q.f()), b = (Q.f() * 2 - 1) * (a * .95f);
            float x = cam.pos.x + b, z = cam.pos.z - a;
            Cell c;
            cell_at(x, z, c);
            if (c.d < 4) continue;
            float clump = fbm2(x * .007f + 4, z * .007f, 4);
            if (clump < .55f) continue;
            float y = terr(x, z);
            float sl = fabsf(terr(x + 2, z) - y) + fabsf(terr(x, z + 2) - y);
            if (sl > 1.6f) continue;
            pine(v3(x, y - .3f, z), 6 + 8 * Q.f(), k, 0, a < 420);
            made++;
        }
    }
    EXPOSURE = 1.02f;
    SUN_SOFT = .024f;
    moon(v3(.55f, .34f, -.75f), .013f, 6.f);
    FOG_S = .000052f;
    MIST_K = .0008f;
    W_CLOSE0 = 500;
    W_CLOSE1 = 1800;
    W_TS = .45f;
    W_CLOSEG = .83f;
    SPRAY_K = .006f;
    MIST_FAR = 2500;
    T_FAR = 15000;
    WL_LO = -25;
    WL_HI = 10;
    BLOOM = .62f;
}
