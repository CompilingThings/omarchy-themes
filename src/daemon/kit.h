// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
// Shift the lens up, keeping the quay buildings vertical.
#ifndef DAEMON_GROUND
#define DAEMON_GROUND true
#endif
#ifndef DAEMON_SHIFT
#define DAEMON_SHIFT (95.f / 540)
#endif
static constexpr bool GROUND_PLANE = DAEMON_GROUND;
static constexpr float LENS_SHIFT = DAEMON_SHIFT;
static constexpr float BLOOM_PROFILE[] = {.10f, .085f, .07f, .085f, .073f, .064f, .056f, .045f, .135f};
#include "mats.h"
#include "palette.h"

static const V3 BG = BACKGROUND, DBG = DARK_BACKGROUND, LBG = LIGHTER_BACKGROUND, FG = FOREGROUND;
static const V3 BYEL = BRIGHT_YELLOW, BBLU = BRIGHT_BLUE, BCYA = BRIGHT_CYAN;
static const V3 UP = {0, 1, 0}, X = {1, 0, 0}, Z = {0, 0, 1};

// ---------- hooks the renderer asks for
static void (*GROUND_USER)(V3, float, Surf &) = nullptr; // a scene's own ground surface
static void (*USER_SURF)(const Prim &, const Hit &, V3, V3, float, Surf &) = nullptr;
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
