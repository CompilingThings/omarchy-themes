// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Bomb. Each branch inherits an interval of the plain and divides it again.
// The projected channel width shrinks as the number of neighbours increases.
#include "river.h"

static const int LAST = 9;
static const float ROOT = 1060;
static V3 hot(float u) {
    const V3 colours[] = {BBLU, BMAG, BRED, BYEL, YELLOW, BYEL, BRED, BMAG};
    float v = sat(u) * 7;
    int i = std::min(6, int(v));
    return mix(colours[i], colours[i + 1], v - i);
}
static float edge(float x, float z) {
    float r = 12900 + 10600 * (fbm2(x * .00046f, 4.2f, 4) - .47f) + 2100 * sinf(x * .00083f);
    return sm(fminf(15800, r + 3200), r - 4800, cam.pos.z - z);
}
static float mtn(float x, float z) {
    float r = cam.pos.z - z;
    return sm(15900, 23000, r) * (.66f + .68f * fbm2(x * .00023f, 9, 3));
}
static float halfspan(float d) { return d * 1.04f * sm(ROOT - 390, 3530, d); }
static float warp(float x, float d) {
    // Long folds dominate the distance. Rotate successive scales so that
    // neighbouring rivers do not all bend at the same depth.
    float f = fbm2(x * .00077f + d * .00028f + 6, d * .00058f - x * .00031f, 3);
    float g = fbm2(x * .00144f - d * .00065f + 4, d * .00175f + x * .00127f, 3);
    float near =
        166 * (fbm2(x * .00053f + 6, d * .00136f, 4) - .46f) + 90 * (fbm2(x * .0023f, d * .0037f, 4) - .46f);
    return mixf(near, 161 * (f - .44f) + 58 * (g - .44f), sm(1400, 4000, d));
}
static void branch(float u, float d0, float s0, float lo, float hi, float hw, V3 from, int gen, Rng &R) {
    float mid = (lo + hi) * .5f;
    float u1 = mixf(lo, hi, .36f + .28f * R.f());
    float split = mixf(lo, hi, .39f + .22f * R.f());
    V3 col = mix(hot(mid + .042f * (R.f() - .5f)), WHITEW, .49f * sm(3, 0, gen));
    float len = (368 + 144 * gen) * (.54f + .92f * R.f());
    float d1 = gen == LAST ? 22600 : d0 + len, ph = R.f() * 12;
    float step = gen < 5 ? 3 : gen < LAST ? 7 : 13;
    std::vector<SPt> pts;
    for (float d = d0;; d = fminf(d + step, d1)) {
        float t = sat((d - d0) / len);
        float k = t * (1.04f - .04f * t);
        if (gen < 4) k = mixf(k, sm(0, 1, t), .5f);
        float b = mixf(u, u1, k);
        float freq = mixf(.003f, .00068f + .00092f * fr(ph), sm(2, 7, gen));
        float n = fbm2(d * freq + ph, ph, 4) - .46f;
        b += n * (hi - lo) * .38f * sm(0, .42f, t) * (gen == LAST ? 1 : sm(1, .75f, t));
        float x = halfspan(d) * (2 * b - 1);
        x += warp(x, d);
        float width = (hi - lo) * halfspan(d) * 2;
        float thin = gen == LAST ? .127f : .115f;
        float h = fminf(hw * .84f, width * thin);
        if (gen == LAST) h = fminf(width * thin, 5.8f);
        h = mixf(hw, h, sm(0, .53f, t)) * (1 + .25f * n);
        pts.push_back({x, cam.pos.z - d, h, mix(from, col, sm(0, .71f, t)), 1});
        if (d == d1) break;
    }
    float s = add_line(pts, s0);
    if (gen == LAST) return;
    SPt p = pts.back();
    if (gen < 5) forks.push_back({p.x, p.z, p.hw, col});
    branch(u1, d1, s, lo, split, p.hw, col, gen + 1, R);
    branch(u1, d1, s, split, hi, p.hw, col, gen + 1, R);
}
static void build_scene() {
    river_init();
    L_FLOOR = 1;
    WATER_LEVEL = -2.6f;
    RS = 66;
    OPEN_R = 47;
    KL = 6.4f;
    LIGHT_E = 50;
    W_CORE = .48f;
    L_SCALE = .68f;
    MESA_C = .57f;
    MESA_H = 17;
    DOTS = 1.35f;
    SEG_MIN = 3;
    view(v3(91, 631, 700), v3(-14, 0, -1360), 46);
    std::vector<SPt> parent;
    for (float d = 200; d <= ROOT; d += 2)
        parent.push_back({warp(0, d), cam.pos.z - d, 22, WHITEW, 1});
    float s = add_line(parent);
    forks.push_back({parent.back().x, parent.back().z, 34, WHITEW});
    Rng R{955};
    branch(.5f, ROOT, s, 0, .55f, 16, WHITEW, 1, R);
    branch(.5f, ROOT, s, .55f, 1, 16, WHITEW, 1, R);
    MTN = mtn;
    EXTENT = edge;
    L_MTN = 950;
    L_MBASE = 130;
    DET_M = 23;
    map_view(275, 25200, MAPRES);
    river_bake();
    forest(413, 5800, 570, 1900, 12, .5f);
    EXPOSURE = .98f;
    moon(v3(-.77f, .25f, -.45f), .013f, 6.4f);
    FOG_S = .000052f;
    MIST_K = .00072f;
    W_CLOSE0 = 700;
    W_CLOSE1 = 2000;
    CURRENT = [](V3 p, const Cell &c, float) {
        float swell = fbm2(p.x * .27f, p.z * .25f, 4) - .46f;
        return current(c.col, c.lat * .53f + 1.31f * swell, c.s * .61f, sm(.4f, -6, c.d), p, c.spray);
    };
    W_CLOSEG = 1.05f;
    SPRAY_K = .006f;
    T_FAR = 25800;
    BLOOM = .71f;
    CLOUDS = .77f;
    HILLS = 1.54f;
    DUSK = .04f;
    CITY_GLOW = .53f;
    SKY_USER = [](V3 d, V3 c) {
        float y = fmaxf(d.y, 0);
        return c + mix(BRED, BYEL, .41f) * (.17f * expf(-y * 31.f)) +
               mix(BMAG, BRED, .45f) * (.07f * expf(-y * 11.f));
    };
}
