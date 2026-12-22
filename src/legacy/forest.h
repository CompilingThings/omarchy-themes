// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "engine.h"

enum { M_BARK = 1, ENAMEL, LEAF, STONE, GLOW, REEL };
static const V3 UP = {0, 1, 0}, RIGHT = {1, 0, 0}, FRONT = {0, 0, -1};
static const V3 BARK = BROWN * v3(1.3, 2.2, 2.4), MOSS = GREEN * v3(.44, .9, .28),
                DARK = BACKGROUND * v3(1, 1.7, 1.5), STEEL = FOREGROUND * v3(.14, .19, .16),
                BRASS = CYAN * .54f, IVORY = FOREGROUND * .87f, AMBER = MAGENTA * v3(2.1, 1.55, .22),
                HOT = YELLOW * v3(2.3, .94, .12), JADE = GREEN * v3(1.6, 4.2, 2.45);
static V3 perp(V3 a) {
    return norm(cross(a, fabsf(a.y) > .9f ? RIGHT : UP));
}
#include "wood.h"
#include "bark.h"

static Rng seeds{7133};
static float roll(float lo = 0, float hi = 1) {
    return mixf(lo, hi, seeds.f());
}
static V3 radial(float a) {
    return {cosf(a), 0, sinf(a)};
}
static V3 jitter(float w = 1) {
    return v3(roll(-1, 1), roll(-1, 1), roll(-1, 1)) * w;
}
static void paint(V3 c) {
    pen(ENAMEL, c, .08, .42);
}
static void lit(V3 c, float e = 1) {
    pen(GLOW, {}, 0, .7);
    penEmis = c * e;
}
static void wire(V3 a, V3 b, V3 c, V3 d, float r, int steps = 16) {
    V3 p = a;
    for (int i = 1; i <= steps; i++) {
        float t = float(i) / steps;
        V3 q =
            a * ((1 - t) * sq(1 - t)) + b * (3 * t * sq(1 - t)) + c * (3 * sq(t) * (1 - t)) + d * (t * sq(t));
        rcone(p, q, r, r);
        p = q;
    }
}
static void common_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == GLOW) return;
    if (pr.mat == REEL) {
        float angle = atan2f(h.lp.x, h.lp.z), r = len(v3(h.lp.x, 0, h.lp.z));
        float brushed = .75f + .38f * sq(cosf(angle * 2)) + .066f * sinf(167 * r) + .05f * n2(r * 331, angle);
        float tick = sm(1.38, 1.46, r) * sm(.65, .93, sinf(72 * angle));
        s.emis *= brushed - .4f * tick;
        return;
    }
    float wear = fbm3(p * 4, 3);
    if (pr.mat == M_BARK) {
        s.emis = {};
        if (pr.type == PATCH) bark(pr, h.lp, p, wear, s);
    } else if (pr.mat == LEAF) {
        float lateral = fabsf(h.lp.x), vein = sm(.06, .011, lateral), back = sm(-.7, .9, h.lp.y);
        float ridge = fabsf(fr(h.lp.y * 6 - lateral * 2.8f) - .5f);
        s.alb *= (.22f + wear * .82f + .48f * back) * (1 + vein * 1.44f + .24f * sm(.075, .015, ridge));
        if (pr.type == ELL) s.n = norm(s.n + pr.U * (.13f * sinf(h.lp.y * 13) + .19f * h.lp.x));
        s.emis += s.alb * .022f;
    } else if (pr.mat == STONE) {
        float k = sm(.43, .6, wear * .65f + .4f * n3(p * 1.6f) + s.n.y * .13f);
        s.alb = mix(s.alb, MOSS, k) * (.28 + wear) * (.48f + fbm3(p * 26, 4));
        s.n = norm(s.n + v3(n3(p * 22) - .5f, n3(p * 32) - .5f, n3(p * 24) - .5f) * .38f);
    } else {
        float oxide = sm(.53, .66, wear * .62f + .33f * fbm3(p * v3(10, 2, 10), 4) + .16f * n3(p * 80));
        s.alb = mix(s.alb, BROWN * .4f, oxide * .81f) * (.8 + wear * .4f);
        if (pr.type == BOX) {
            V3 v = pr.h - v3(fabsf(h.lp.x), fabsf(h.lp.y), fabsf(h.lp.z));
            float bevel = sm(.025, 0, fminf(v.x + v.y, fminf(v.x + v.z, v.y + v.z)));
            s.alb *= 1 + bevel * .86f;
        }
    }
}
#include "growth.h"
