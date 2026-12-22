// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"

// The sun sits just above the mist. A second, low layer of spray
// catches light close to the wheel even under the forest canopy.
static const V3 SUN = CYAN * v3(1.77, 1.56, 1.39);
static const V3 toSun = norm({-.24, .087, 1});
static const V3 sx = norm(cross(v3(0, 1, 0), toSun)), sy = cross(toSun, sx), focus = {0, 5, 24};
static constexpr int resolution = 2048;
static constexpr float texel = 55.f / resolution;
static float shadowMap[resolution * resolution];
static void build_shadows() {
#pragma omp parallel for schedule(dynamic, 4)
    for (int i = 0; i < resolution; i++)
        for (int j = 0; j < resolution; j++) {
            V3 p = focus + toSun * 53 + sx * ((j - resolution * .5f) * texel) +
                   sy * ((i - resolution * .5f) * texel);
            Hit h;
            shadowMap[resolution * i + j] = trace_prims(p, -toSun, .01, 100, &h, false) ? 53 - h.t : -90;
        }
}
static inline V3 sunlight(V3 p) {
    float k = sq((p.x + .24f * p.z) * .082f) + sq((p.y - 5) * .104f);
    return SUN * (1.8f + 7 * expf(-k));
}
static inline V3 mist(V3 o, V3 d, float T, float jitter, int N) {
    constexpr float rx = 1 / texel;
    float dt = fminf(61, T) / N;
    V3 u = o - focus + d * dt * jitter;
    float x = dot(u, sx) * rx + resolution * .5f, y = dot(u, sy) * rx + resolution * .5f, h = dot(u, toSun),
          dx = dot(d, sx) * rx * dt, dy = dot(d, sy) * rx * dt, dh = dot(d, toSun) * dt;
    float mu = dot(d, toSun);
    float scatter = .001f + .016f * expf((mu - 1) * 15) + .14f * expf((mu - 1) * 235);
    float L = 0;
    for (int i = 0; i < N; i++, x += dx, y += dy, h += dh) {
        if (x <= 0 || x >= resolution - 1 || y <= 0 || y >= resolution - 1) continue;
        int k = int(y) * resolution + int(x);
        if (h < shadowMap[k]) continue;
        float t = dt * (i + jitter);
        V3 p = o + d * t;
        float col = sq((p.x + .24f * p.z) * .105f) + sq((p.y - 5) * .136f);
        L += (expf(-col) + .022f) * expf(-t * .032f) * sm(6, 21, p.z);
    }
    float veil = sm(15, 54, T) * (.46f + sm(.19, -.22, d.y));
    V3 cool = GREEN * v3(.14, .44, .89);
    V3 haze = mix(cool, SUN * .22, expf((mu - 1) * 14));
    return SUN * (L * dt * scatter * 2.95f) + haze * veil;
}
