// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Connect the sky, terrain and river lighting to the renderer.
#pragma once
#include "kit.h"

static float (*GROUND_Y)(float, float) = nullptr;
static void (*GROUND_USER)(V3, float, Surf &) = nullptr;
static void (*USER_SURF)(const Prim &, const Hit &, V3, V3, float, Surf &) = nullptr;
static float PXK = .0005f;

static void view(V3 pos, V3 target, float fov) {
    set_camera(pos, target, fov);
    PXK = 1.f / (cam.focal * 2160.f);
}
static void pass_init() {
    FIREFLY = 9;
    SHIN_MAX = 60;
}
static float ground_y(float x, float z) { return GROUND_Y(x, z); }
static void ground_surf(V3 p, float dist, Surf &s) { GROUND_USER(p, dist, s); }

static void pass_surf(const Prim &pr, const Hit &, V3 p, V3, float dist, Surf &s) {
    if (pr.mat == M_PINE) needles(pr, p, s);
    if (pr.mat == M_BLOCK) stone(pr, p, dist * PXK, s);
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == M_GLOW) {
        s.alb = {0, 0, 0};
        s.refl = 0;
        return;
    }
    USER_SURF(pr, h, p, rd, dist, s);
}
