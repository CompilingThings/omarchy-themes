// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "engine.h"
#include "palette.h"

static const V3 silver = BRIGHT_CYAN * v3(.32f, .67f, 1.27f);
static const V3 ice = BRIGHT_CYAN * v3(.47f, .81f, 1.47f);
static const V3 brass = ACCENT;
static const V3 fire = ORANGE * v3(1.74f, 1.63f, .29f);
static const V3 flame = mix(ACCENT, BRIGHT_GREEN, .42f);
static const V3 alarm = BRIGHT_RED * v3(2.12f, .55f, 1.25f);
static const V3 ink = MUTED;
static constexpr V3 Y = {0, 1, 0}, Z = {0, 0, 1};
enum { MEMORY = M_USER, PLATE, UNDER, CHIP, LAND, STAR, FLOOR, BUS };
static void luminous(V3 color) {
    pen(M_GLOW, {});
    penEmis = color;
}
static void ray(V3 a, V3 b, float r, V3 col) {
    luminous(col);
    cyl(a, b, r);
}
static void light(V3 a, float r, V3 col) {
    luminous(col);
    sph(a, r);
}
static void cube(V3 c, V3 h, V3 u, V3 v, V3 w) {
    Prim &p = prims[box(c, h)];
    p.U = u;
    p.Vv = v;
    p.Wv = w;
}
struct Axes {
    V3 x, y, z;
    V3 pt(float a, float b, float c) const { return x * a + y * b + z * c; }
    void tilt(float a, float b) {
        V3 u = x * cosf(a) + y * sinf(a);
        y = y * cosf(a) - x * sinf(a);
        x = u;
        u = z * cosf(b) + y * sinf(b);
        y = y * cosf(b) - z * sinf(b);
        z = u;
    }
    void turn(float a) {
        V3 u = x * cosf(a) + z * sinf(a);
        z = z * cosf(a) - x * sinf(a);
        x = u;
    }
    void add(V3 c, V3 h) const { cube(c, h, x, y, z); }
};
