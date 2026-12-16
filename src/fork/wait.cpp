// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Wait. The tributaries drop into a common basin and stir its luminous centre.
#include "river.h"

static const float CX = -58, CZ = -260, PR = 238;
static const int NIN = 9;
static float angle[NIN];
static V3 colour[NIN];
static float sector = 2 * PI / NIN;
static float radius(float x, float z) { return hypotf(x - CX, z - CZ); }
static float bank(float x, float z) {
    return PR + 59 * (fbm2(x * .011f + 1, z * .011f, 4) - .46f) + 22 * (fbm2(x * .043f, z * .043f, 4) - .44f);
}
static float height(float x, float z) {
    float r = fmaxf(0, radius(x, z) - PR - 26);
    return r * (.009f + sm(320, 4800, r) * .021f);
}
static float extent(float x, float z) {
    float r = radius(x, z);
    float a = atan2f(x - CX, CZ - z);
    float reach = 3910 + 760 * sinf(5 * a) + 510 * sinf(12 * a);
    return sm(reach + 490, reach - 1630, r);
}
static float mtn(float x, float z) {
    float r = radius(x, z);
    return sm(5540, 8250, r) * (.61f + .72f * fbm2(x * .00031f, z * .00031f, 4));
}
// Split each catchment in angular order. The same twist moves all of the
// channels at a given radius, preserving their order around the basin.
static float twist(float r) {
    return .42f * expf(-r * .003f) + .052f * sinf(r * .0021f) + .037f * (fbm2(r * .002f, 3, 4) - .47f);
}
static void stream(float a0, float a1, float r0, float a, float w, int gen, V3 col, Rng &R) {
    float r1 = gen == 2 ? 7000 : r0 + (gen == 0 ? 470 : 710) * (.72f + .60f * R.f());
    float w1 = w * (gen == 2 ? .53f : .84f);
    float target = mixf(a0, a1, .38f + .24f * R.f());
    float ph = R.f() * 8;
    std::vector<SPt> pts;
    for (float r = r0;; r = fminf(r1, r + 2.5f)) {
        float t = (r - r0) / (r1 - r0);
        float k = sm(0, gen == 2 ? .20f : .93f, t);
        float b = mixf(a, target, k) + twist(r);
        b +=
            (a1 - a0) * .61f * (fbm2(r * .0024f + ph, ph, 3) - .46f) * sm(0, 85, r - r0) * sm(r1, r1 - 110, r);
        float hw = mixf(w, w1, t) * (.5f + .13f * (fbm2(r * .012f + 3, ph, 3) - .46f));
        pts.push_back({CX + sinf(b) * r, CZ - cosf(b) * r, hw, col, 1});
        if (r == r1) break;
    }
    add_line(pts, r0);
    if (gen == 2) return;
    forks.push_back({pts.back().x, pts.back().z, w1 * .59f, col});
    stream(a0, target, r1, target, w1 * .79f, gen + 1, col, R);
    stream(target, a1, r1, target, w1 * .79f, gen + 1, col, R);
}
// Sample dye at the mouths and carry it inwards on a loose spiral.
// Use projected world coordinates for the waves so there is no polar seam.
static void pool(float x, float z, Cell &c) {
    float r = radius(x, z);
    if (r > PR + RS + 55) return;
    float edge = r - bank(x, z);
    // A smooth union rounds the two spits of land at every river mouth.
    float h = sat(.5f + .5f * (c.d - edge) / 38);
    if (h <= 0) return;
    float f = 4 * h * (1 - h);
    c.d = mixf(c.d, edge, h) - 9.5f * f;
    float a = atan2f(x - CX, CZ - z);
    float t = sat(1 - r / PR);
    float curl = 2.35f * t * t + .41f * t;
    V3 sum = {};
    float wt = 0;
    for (int i = 0; i < NIN; i++) {
        float w = expf(12 * (cosf(a - angle[i] - curl) - 1));
        sum += colour[i] * w;
        wt += w;
    }
    c.col = mix(c.col, mix(sum / fmaxf(wt, .0001f), WHITEW, sm(.15f, .8f, t)), h);
    c.hw = mixf(c.hw, 16, h);
    c.s = mixf(c.s, r, h);
    c.lat *= 1 - h;
    c.spray += .58f * f * expf(-fabsf(edge) / 21);

    if (edge > 0) {
        c.en += c.col * (h * 1.14f * expf(-edge / 24));
        c.ex = mixf(c.ex, (CX - x) / r, h);
        c.ez = mixf(c.ez, (CZ - z) / r, h);
    }
}
static V3 swirl(V3 p, const Cell &c, float) {
    float x = p.x - CX, z = p.z - CZ, r = hypotf(x, z);
    float t = sat(1 - r / PR);
    float chop = fbm2(p.x * .33f, p.z * .37f, 4) - .46f;
    V3 base = current(c.col, c.lat * .52f + 1.5f * chop, c.s * .53f, sm(.2f, -6, c.d), p, c.spray);
    if (r > PR + 48) return base;
    float bend = t * t * 3.6f + t * .56f;
    float u = x * cosf(bend) + z * sinf(bend), v = z * cosf(bend) - x * sinf(bend);
    float m = fbm2(u * .031f + 5, v * .036f, 5);
    float wave = fbm2(u * .13f + 2 * m, v * .137f + 2 * m, 4);
    float shine = sm(.41f, .72f, m * .62f + wave * .51f);
    float glint = sm(.52f, .79f, fbm2(x * .41f, z * .81f, 3) + .3f * (m - .4f));
    V3 dye = c.col * (.33f + 2.21f * shine + .45f * wave);
    dye += mix(c.col, BRIGHT_FOREGROUND, .5f) * (glint * 1.5f + 2.8f * sm(.58f, .97f, t));
    float shoal = sm(-17, 0, c.d);
    V3 inflow = mix(base, dye, sm(PR + 48, PR - 29, r + 20 * chop));
    return inflow * (1 - .38f * shoal) +
           mix(c.col, BRIGHT_FOREGROUND, .48f) * ((shoal + c.spray) * sm(.02f, .26f, chop));
}
static void build_scene() {
    river_init();
    L_SCALE = .72f;
    L_FLOOR = 3;
    RS = 145;
    OPEN_R = 84;
    BANK_K = 1.25f;
    MESA_H = 25;
    MESA_C = .53f;
    CRAG = 4;
    LIGHT_E = 60;
    KL = 7;
    DOT_CELL = 7;
    DOTS = 1.4f;
    DOT_NEAR = 200;
    view(v3(0, 481, 900), v3(0, 0, -643), 44);
    Rng R{23};
    for (int i = 0; i < NIN; i++) {
        float a = (i + .36f + .22f * (R.f() - .5f)) * sector;
        angle[i] = a + twist(PR);
        colour[i] = ramp(fr(.91f - i / float(NIN)));
        stream(i * sector, (i + 1) * sector, PR - 28, a, 30 + 7 * R.f(), 0, colour[i], R);
    }
    forks.push_back({CX, CZ, 84, WHITEW});
    CELL_FIX = pool;
    CURRENT = swirl;
    MTN = mtn;
    EXTENT = extent;
    LEVEL = height;
    L_MTN = 560;
    L_MBASE = 60;
    DET_M = 28;
    map_view(170, 12500, MAPRES);
    river_bake();
    forest(943, 14600, 330, 2900, 12, .44f);
    EXPOSURE = 1.04f;
    moon(v3(-.6f, .32f, -.7f), .013f, 5.5f);
    FOG_S = .000065f;
    MIST_K = .0013f;
    W_CLOSE0 = 1750;
    W_CLOSE1 = 3200;
    W_CLOSEG = .99f;
    SPRAY_K = .0038f;
    MIST_FAR = 3900;
    MIST_TOP = 90;
    T_FAR = 15000;
    WL_LO = -18;
    WL_HI = 55;
    BLOOM = .58f;
}
