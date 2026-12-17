// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "ping_engine.h"
#include "palette.h"

static const float tau = 2 * PI;
static inline float sqrlen(float x, float z) { return sqrtf(x * x + z * z); }
static inline float bell(float x) { return expf(-x * x); }
static inline float spike(float x) { return 1 / (1 + x * x); }
static inline V3 up(float v) { return v3(0, v, 0); }
static inline V3 spoke(float a, float r) { return v3(cosf(a) * r, 0, sinf(a) * r); }
static const V3 emerald = RED * RED * v3(1.48f, 1, 7.3f), mint = ACCENT * GREEN,
                aqua = CYAN * CYAN * v3(.45f, .62f, 1.85f), ice = BRIGHT_CYAN,
                dusk = BLUE * BLUE * v3(.8f, .56f, 1.79f), violet = MAGENTA * MAGENTA * v3(3.92f, .52f, 1.84f),
                steel = BLUE * DARK_FOREGROUND, ink = BACKGROUND * DARK_FOREGROUND;

enum { METAL, FACET, CITY, LAMP };
static void glow(V3 v) {
    pen(LAMP, {});
    penEmis = v;
}

struct Beacon {
    V3 center, hue;
    float spread, power;
};
static std::vector<Beacon> beacons;
static void flare(V3 p, V3 hue, float spread, float power) { beacons.push_back({p, hue, spread, power}); }

// Light scattered by suspended salt, with diffraction along the frame's axes.
static V3 scatter(V3 rd, float t) {
    V3 v{};
    for (auto &b : beacons) {
        V3 pc = b.center - cam.pos;
        float z = dot(pc, rd);
        if (t < z - b.spread * 4)
            continue;
        V3 dp = (pc - rd * z) / b.spread;
        float a = dot(dp, cam.right), h = dot(dp, cam.up), r2 = a * a + h * h;
        if (r2 > 625)
            continue;
        float f = 1 / (1 + r2), l = sqrtf(r2);
        float pond = 2.5f * f + .094f * bell(l * .184f);
        float streak = spike(h * 29) * (1.25f * expf(-fabsf(a) * .26f) + .32f * expf(-fabsf(a) * .085f));
        float shaft = spike(a * 35) * bell(h * .20f) + .13f * spike(a * 5) * bell(h * .18f);
        float stars = (spike(16 * (a + h * 1.54f)) + spike(16 * (a - h * 1.54f))) * bell(.37f * l) * 1.4f;
        v += b.hue * ((pond + streak + shaft + stars) * b.power * sm(25, 14, l) *
                      sm(z - 4 * b.spread, z - b.spread, t));
    }
    return v;
}

static void band(V3 p, float radius, float thickness, float start = 0, float sweep = 1) {
    int steps = ceilf(24 * sqrtf(radius) * sweep);
    V3 last = p + spoke(start, radius);
    for (int i = 1; i <= steps; i++) {
        V3 next = p + spoke(start + sweep * tau * i / steps, radius);
        rcone(last, next, thickness, thickness);
        last = next;
    }
}

