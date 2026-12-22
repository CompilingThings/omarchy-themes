// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"

// Miasma's cyan is a soft gold. Shift from the yellow of the leaves
// to the white core of a sunbeam, retaining the hue.
static const V3 SUN = CYAN * v3(1.7, 1.65, 1.8);
static const V3 toSun = norm({.84, 1, .86});
static const V3 sx = norm(cross(v3(0, 1, 0), toSun)), sy = cross(toSun, sx), focus = {0, 6, 24};
static const int resolution = 2048;
static float shadowMap[resolution * resolution];
static constexpr float texel = 48.f / resolution;

// A parallel projection through the canopy, to integrate shafts of
// dusty light. Surfaces still trace a full-resolution shadow ray.
static void build_shadows() {
#pragma omp parallel for schedule(dynamic, 4)
    for (int i = 0; i < resolution; i++)
        for (int j = 0; j < resolution; j++) {
            V3 p = focus + toSun * 56 + sx * ((j - resolution * .5f) * texel) +
                   sy * ((i - resolution * .5f) * texel);
            Hit h;
            shadowMap[resolution * i + j] = trace_prims(p, -toSun, .01, 140, &h, false) ? 56 - h.t : -90;
        }
}
static inline V3 sunlight(V3 p) {
    float zen = p.z + (18 - p.y) * toSun.z / toSun.y;
    float pos = p.x + (18 - p.y) * toSun.x / toSun.y;
    float dist = sq((zen - 36) / 11) + sq((pos - 8) / 10);
    return SUN * (2 + 14 * expf(-dist) + 8 * expf(-sq((zen - 21) / 5)));
}
static inline V3 mist(V3 o, V3 d, float T, float jitter, int N) {
    constexpr float rx = 1 / texel;
    float dt = fminf(62, T) / N;
    V3 u = o - focus + d * dt * jitter;
    float x = dot(u, sx) * rx + resolution * .5f, y = dot(u, sy) * rx + resolution * .5f, h = dot(u, toSun),
          dx = dot(d, sx) * rx * dt, dy = dot(d, sy) * rx * dt, dh = dot(d, toSun) * dt;
    float mu = dot(d, toSun);
    float scatter = .004f + .014f * sq(sat(mu));
    float L = 0;
    for (int i = 0; i < N; i++, x += dx, y += dy, h += dh) {
        if (x <= 0 || x >= resolution - 1 || y <= 0 || y >= resolution - 1) continue;
        int k = int(y) * resolution + int(x);
        if (h < shadowMap[k]) continue;
        float t = dt * (i + jitter);
        V3 p = o + d * t;
        if (p.y >= 18) continue;
        float along = p.z + (18 - p.y) * .86f;
        float across = p.x + (18 - p.y) * .84f;
        float q = sq((along - 40) / 6.f) + sq((across - 14.8f) / 3.11f);
        L += expf(-q - t * .034f) * sm(0, 7, t) + .006f * sm(26, 18, along);
    }
    float veil = sm(23, 55, T) * (.57f + sat(d.y));
    return SUN * (L * dt * scatter * 39) + GREEN * v3(.12, .78, 1.63) * veil;
}
