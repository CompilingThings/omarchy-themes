// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"
static const V3 SUN = CYAN * v3(1.65, 1.88, 2.35);
static const V3 toSun = norm({.62, 1, -.53});
static void build_shadows() {}
static inline V3 sunlight(V3 p) {
    // Filter the afternoon sun through trees on the rim.
    V3 q = p - toSun * ((p.y - 43) / toSun.y);
    float d = fbm2(.25f * q.x, .23f * q.z, 4);
    return SUN * ((.14f + 4.5f * sm(.38, .69, d)) * sm(9, 36, p.y));
}
static inline V3 mist(V3 o, V3 d, float T, float jitter, int N) {
    float dt = fminf(94, T) / N;
    float spray = 0, fog = 0;
    for (int i = 0; i < N; i++) {
        float t = dt * (i + jitter);
        V3 p = o + d * t;
        float b = (p.x + 15) * .065f;
        float q = (p.z - 47) * .096f;
        spray += expf(-b * b - q * q - .055f * p.y);
        float x = p.x + .82f * (p.y - 37);
        float z = p.z - .19f * (p.y - 37);
        float r = sq((x + 10) * .134f) + sq((z - 32) * .056f);
        if (r < 5) fog += expf(-r) * sm(.27, .8, n2(x * 1.2f, z * .22f)) * sm(5, 32, p.y);
    }
    return FOREGROUND * v3(.59, .94, 1.24) * (spray * dt * .046f) + SUN * (fog * dt * .014f) +
           GREEN * v3(.074, .35, .78) * sm(24, 68, T);
}
