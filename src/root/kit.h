// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Colour palette and geometric helpers used across the six scenes.
#pragma once
#include "mats.h"
#include "palette.h"

static const V3 BG = BACKGROUND, DBG = DARK_BACKGROUND, FG = FOREGROUND;
static const V3 DARK = mix(BACKGROUND, MUTED, .3f) * .3f, INK = DARKER_BACKGROUND * .3f;
static const float HPI = PI * .5f;
static const V3 UP = {0, 1, 0}, X = {1, 0, 0}, Z = {0, 0, 1};

static void (*GROUND_USER)(V3, float, Surf &) = nullptr;
static void (*USER_SURF)(const Prim &, const Hit &, V3, V3, float, Surf &) = nullptr;

static V3 sky(V3) {
    return BG * .01f;
}
static void ground_surf(V3 p, float dist, Surf &s) {
    GROUND_USER(p, dist, s);
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        std_surface(pr, h, dist, s);
    else
        USER_SURF(pr, h, p, rd, dist, s);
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
static inline float yaw_to(V3 f) {
    return atan2f(-f.x, f.z);
}
static inline V3 fwd_of(float yaw) {
    return v3(-sinf(yaw), 0, cosf(yaw));
}
// turn everything built since i0 / l0 about the vertical and move it to pos
static void place(size_t i0, size_t l0, V3 pos, float yaw) {
    rotY(i0, v3(0, 0, 0), yaw);
    move(i0, pos);
    rotY_lights(l0, v3(0, 0, 0), yaw);
    for (size_t i = l0; i < lights.size(); i++)
        lights[i].pos += pos;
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
