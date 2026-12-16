// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "mats.h"
#include "palette.h"

static const V3 BG = BACKGROUND, DBG = DARK_BACKGROUND, LBG = LIGHTER_BACKGROUND, FG = FOREGROUND;
static const V3 BYEL = BRIGHT_YELLOW, BGRN = BRIGHT_GREEN, BBLU = BRIGHT_BLUE, BMAG = BRIGHT_MAGENTA,
                BCYA = BRIGHT_CYAN;
static const V3 UP = {0, 1, 0}, X = {1, 0, 0}, Z = {0, 0, 1};

// ---------- hooks the renderer asks for
static void (*GROUND_USER)(V3, float, Surf &) = nullptr; // a scene's own ground surface
static void (*USER_SURF)(const Prim &, const Hit &, V3, V3, float, Surf &) = nullptr;
static V3 (*SKY_USER)(V3, V3) = nullptr; // a scene may add to the sky (direction, colour so far)
static V3 GLOW_DIR = {0, 0, -1};         // where on the horizon the light sits
static float CLOUDS = 1, STARS = 1, CITY_GLOW = .3f;
static V3 sky(V3 d) {
    float y = fmaxf(d.y, -.02f);
    float hl = sqrtf(d.x * d.x + d.z * d.z) + 1e-6f;
    float az = sat(.5f + .5f * (d.x * GLOW_DIR.x + d.z * GLOW_DIR.z) / hl);
    float a2 = az * az, a4 = a2 * a2, a6 = a4 * a2;
    // night colours: deep blue, a faint violet band low down
    V3 horN = mix(mix(LBG, BLUE, .3f) * .40f, mix(MAGENTA, BLUE, .4f) * .5f, a6 * CITY_GLOW);
    V3 midN = mix(LBG, BLUE, .16f) * .28f, hiN = mix(BG, LBG, .6f) * .16f, topN = mix(DBG, LBG, .3f) * .075f;
    V3 hor = horN, mid = midN, hi = hiN, top = topN;
    V3 c = mix(hor, mid, sm(0, .07f, y));
    c = mix(c, hi, sm(.05f, .22f, y));
    c = mix(c, top, sm(.18f, .6f, y));
    // two sizes of stars
    if (STARS > 0 && y > .04f) {
        for (int L = 0; L < 2; L++) {
            V3 s = d * (L ? 310.f : 560.f);
            int i = floorf(s.x), j = floorf(s.y), k = floorf(s.z);
            float hh = h3(i, j, k + L * 71);
            float thr = L ? .9985f : .9968f;
            if (hh > thr) {
                V3 f = {fr(s.x) - .5f, fr(s.y) - .5f, fr(s.z) - .5f};
                float b = h3(k, i, j);
                float rr = L ? .36f : .3f;
                c += mix(mix(FG, BBLU, h3(j, k, i)), BYEL, h3(i, k, j) > .85f ? .5f : 0.f) *
                     (STARS * (L ? 1.3f : .22f + 1.2f * b * b * b) * sm(rr, 0, len(f)) * sm(.04f, .3f, y));
            }
        }
    }
    // clouds in two layers, lit from the glow side
    if (CLOUDS > 0) {
        float q = 1 / (y + .06f);
        float u = d.x * q, v = d.z * q;
        float c1 = fbm2(u * .5f + 4.f, v * .13f + 2.3f, 6);
        float m1 = sm(.5f, .74f, c1) * sm(.015f, .07f, y) * (1 - sm(.3f, .6f, y)) * CLOUDS;
        float edge = sm(.5f, .57f, c1) * (1 - sm(.57f, .72f, c1));
        V3 litN = mix(LBG, MAGENTA, .35f) * (.30f + .3f * a4 * CITY_GLOW), darkN = mix(BG, LBG, .5f) * .14f;
        V3 lit = litN, dark = darkN;
        c = mix(c, mix(dark, lit, sat(edge * 1.5f * (.25f + .75f * az))), m1 * .9f);
        float c2 = fbm2(u * 1.5f + 13.f, v * .4f + 7.f, 5);
        float m2 = sm(.55f, .68f, c2) * sm(.0f, .03f, y) * (1 - sm(.1f, .2f, y)) * CLOUDS;
        V3 low = mix(mix(MAGENTA, BG, .5f) * .5f, mix(MAGENTA, BLUE, .4f) * .5f, a6 * a4);
        c = mix(c, low, m2 * .75f);
    }
    if (SKY_USER)
        c = SKY_USER(d, c);
    return c;
}
static void ground_surf(V3 p, float dist, Surf &s) {
    GROUND_USER(p, dist, s);
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        std_surface(pr, h, p, rd, dist, s);
    else if (USER_SURF)
        USER_SURF(pr, h, p, rd, dist, s);
}
static void kit_init() {
    FIREFLY = 9;
    SHIN_MAX = 60;
}

// ---------- small parts
static int boxF(V3 c, V3 h, V3 U, V3 V, V3 W) {
    Prim p = base();
    p.type = BOX;
    p.c = c;
    p.h = h;
    p.U = U;
    p.Vv = V;
    p.Wv = W;
    prims.push_back(p);
    return prims.size() - 1;
}
static inline V3 perp(V3 a) {
    return norm(cross(a, fabsf(a.y) > .9f ? v3(1, 0, 0) : UP));
}
static void ring(V3 c, V3 ax, float r, float tr, int n = 20) {
    ax = norm(ax);
    V3 e1 = perp(ax), e2 = cross(ax, e1);
    V3 prev = c + e1 * r;
    for (int i = 1; i <= n; i++) {
        float a = i * 2 * PI / n;
        V3 q = c + e1 * (cosf(a) * r) + e2 * (sinf(a) * r);
        rcone(prev, q, tr, tr);
        prev = q;
    }
}
// a chain of capsules through points
static void strand(std::initializer_list<V3> pts, float r) {
    const V3 *p = pts.begin();
    for (size_t i = 0; i + 1 < pts.size(); i++)
        rcone(p[i], p[i + 1], r, r);
}
// a hanging curve from a to b with a sag
static void swag(V3 a, V3 b, float sag, float r, int n = 10) {
    V3 prev = a;
    for (int i = 1; i <= n; i++) {
        float t = i / float(n);
        V3 q = mix(a, b, t) - v3(0, sag * 4 * t * (1 - t), 0);
        rcone(prev, q, r, r);
        prev = q;
    }
}
