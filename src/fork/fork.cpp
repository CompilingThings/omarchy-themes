// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 1 fork: one white river that splits seven times into 128 streams across a dark valley, seen from high
// above. Every split hands each child a narrower slice of the colours, so the white parent fans out into
// a whole spectrum that runs to the foot of the far mountains.
#include "river.h"

static const int LAST = 7;
static const float RZ = 760, FAR_END = 19300;
static void grow(float x, float z, float s0, float a0, float a1, float L, float w, int gen, float t0, float t1,
                 V3 pcol, Rng &R) {
    float ang = (a0 + a1) * .5f;
    V3 col = mix(ramp((t0 + t1) * .5f), WHITEW, sat((t1 - t0) * 1.15f));
    float ph = R.f() * 6.28f, ph2 = R.f() * 6.28f, mf = .009f + .008f * R.f(),
          ma = (gen == LAST ? .067f
                : gen >= 4  ? .117f
                            : .34f - .02f * gen) *
               (R.f() < .5f ? 1 : -1);
    float s = 0;
    float Lr = gen == LAST ? 1e9f : gen == 0 ? L : L * (.8f + .4f * R.f());
    float cur = (gen == 0 ? 0 : ang);
    float stop = FAR_END + 500 * R.f();
    std::vector<SPt> pts;
    pts.push_back({x, z, w * .5f, pcol, 1});
    while (s < Lr) {
        float a = cur + ma * 3.2f * (fbm2(s * mf * .35f + ph * 9, ph2 * 3, 3) - .5f) * sm(0, 80, s) *
                            (gen == LAST ? 1.f : sm(Lr, Lr - 80, s));
        x += sinf(a) * 3;
        z -= cosf(a) * 3;
        s += 3;
        float ww = gen == LAST ? fmaxf(w, 8.5f + .00036f * s) * (1 + .25f * (fbm2(s * .002f, ph, 2) - .5f))
                               : w * (1 - .12f * s / Lr);
        pts.push_back({x, z, ww * .5f, mix(pcol, col, sm(0, fminf(Lr, 900) * .5f, s)), 1});
        if (gen == LAST && cam.pos.z - z > stop) break;
    }
    float s1 = add_line(pts, s0);
    if (gen == LAST) return;
    forks.push_back({x, z, w, col});
    float sh = .34f + .32f * R.f();
    float am = a0 + (a1 - a0) * sh, tm = t0 + (t1 - t0) * sh;
    float Ln = gen == 0 ? 400 : L * .86f;
    grow(x, z, s1, a0, am, Ln, w * sqrtf(sh) * 1.04f, gen + 1, t0, tm, col, R);
    grow(x, z, s1, am, a1, Ln, w * sqrtf(1 - sh) * 1.04f, gen + 1, tm, t1, col, R);
}
// Channels disappear behind interlocking foothills at different distances.
// The snow range is outside the river basin, so the water cannot climb it.
static float reach(float x) {
    return 9500 + 2600 * sinf(x * .00183f + 3) + 7200 * (fbm2(x * .00081f + 7, 2.6f, 4) - .46f);
}
static float extent(float x, float z) {
    float d = cam.pos.z - z;
    float a = x * 8700.f / fmaxf(2400.f, d);
    float r = reach(a);
    return sm(fminf(13900, r + 3400), fmaxf(3120, r - 3200), d);
}
static float mtn(float x, float z) {
    float th = fabsf(atan2f(x, RZ + 500 - z));
    float side = sm(.66f, 1.1f, th);
    float dp = cam.pos.z - z;
    float far = sm(13900 + 2700 * (fbm2(x * .00024f + 2, 3, 4) - .44f), 19300, dp) *
                (.75f + .5f * fbm2(x * .0002f, 3, 3));
    return fmaxf(side, far);
}
static void build_scene() {
    river_init();
    view(v3(0, 585, 1120), v3(0, 0, -1250), 40);
    {
        Rng R{12};
        grow(0, RZ, 0, -.62f, .62f, 800, 50, 0, 0, 1, WHITEW, R);
    }
    // A broad current bends the whole delta. Neighbouring channels turn
    // together at the foot of a ridge instead of running through each other.
    auto bend = [](float &x, float z) {
        float d = cam.pos.z - z;
        float w = sm(1890, 2870, d);
        float a = fbm2(x * .0011f + 3, d * .0019f, 3) - .44f;
        float b = fbm2(x * .0033f - 1, d * .0034f, 2) - .375f;
        x += w * (54 * a + 12 * b);
    };
    for (auto &s : segs) {
        bend(s.ax, s.az);
        bend(s.bx, s.bz);
    }
    for (auto &f : forks)
        bend(f.x, f.z);
    EXTENT = extent;
    MTN = mtn;
    L_FLOOR = 5;
    MESA_H = 34;
    L_MTN = 720;
    L_MBASE = 110;
    DET_M = 34;
    RS = 150;
    KL = 8.6f;
    FOG_S = .00004f;
    MIST_K = .0006f;
    W_CLOSE0 = 1000;
    W_CLOSE1 = 2800;
    W_TS = .33f;
    W_CLOSEG = 1.03f;
    BLOOM = .61f;
    SPRAY_K = .0075f;
    DOTS = 1.3f;
    DOT_CELL = 8;
    CURRENT = [](V3 p, const Cell &c, float) {
        float roll = fbm2(p.x * .19f, p.z * .21f, 4);
        float hit = sm(.28f, .97f, c.spray);
        float u = c.lat * W_TS + (roll - .46f) * 1.3f;
        V3 ribbon = current(c.col, u, c.s * .46f, sm(.2f, -5, c.d), p, c.spray * .35f);
        V3 churn = c.col * (.61f + 3.4f * sq(roll) + .76f * fbm2(p.x * .71f + 3, p.z * .61f, 4));
        return mix(ribbon, churn, hit * .62f);
    };
    map_view(260, 22500, MAPRES);
    river_bake();
    forest(513, 7200, 740, 2350, 13, .48f);
    EXPOSURE = 1.08f;
    moon(v3(.8f, .26f, -.5f), .013f, 9.f);
    CLOUDS = .77f;
}
