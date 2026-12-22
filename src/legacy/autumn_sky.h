// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"

static const V3 toSun = norm({-.65f, 1, .55f}), SUN = CYAN * v3(1.72f, 1.45f, 1.22f);
// The low, curved card in the shaft of sunlight.
static const V3 sheet = {-6.85, 5.2, 16.4}, sheetN = norm(v3(-.14, .64, 1)),
                sheetU = norm(cross(v3(-.33, 1, 0), sheetN)), sheetV = cross(sheetN, sheetU);
static constexpr float sheetR = 2.65;
static inline float curl(float x, float y) {
    return x * (.3f * x + .105f * y) + .08f * sinf(3.1f * x);
}
// Directional projection to the tangent plane, then a correction for the lifted corners.
static inline V3 sheet_local(V3 p) {
    V3 a = (p - sheet) / sheetR;
    return {dot(a, sheetU), dot(a, sheetV) / .46f, dot(a, sheetN)};
}
static inline V3 sheet_project(V3 p, V3 d) {
    V3 a = sheet_local(p), v = sheet_local(sheet + d);
    V3 q = a - v * (a.z / v.z);
    V3 r = q + v * (curl(q.x, q.y) / v.z);
    return q + v * (curl(r.x, r.y) / v.z);
}
// Project down to the path in the clearing, parallel to the noon sun.
static inline float card_pool(float x, float z) {
    return sq((x + 3.47f) * .40f) + sq((z - 13.54f) * .80f);
}
static inline V3 sunlight(V3 p) {
    float x = p.x + .65f * p.y, z = p.z - .55f * p.y;
    float pool = 0;
    if (p.y < 4 && card_pool(x, z) < 4) {
        V3 q = sheet_project(p, toSun);
        float k = fmaxf(fabsf(q.x), fabsf(q.y));
        pool = 78 * (sm(1.f, .75f, k) + .007f * sm(4, 2, card_pool(x, z))) * sm(4, 1, p.y);
    }
    float crown = 6.f * expf(-sq((x - 3) / 12) - sq((z - 17) / 6)) * sm(2, 9, p.y);
    return SUN * (.27f + crown + pool);
}

static const int res = 2112;
static float canopy[res][res];
static const float dx = 48.f / res;
static void build_shadows() {
#pragma omp parallel for schedule(dynamic, 4)
    for (int i = 0; i < res; i++) {
        for (int j = 0; j < res; j++) {
            V3 p = v3(j * dx - 20, 0, i * dx + 4) + toSun * 55;
            Hit h;
            canopy[i][j] = trace_prims(p, -toSun, .01, 60, &h, false) ? p.y - h.t * toSun.y : -4;
        }
    }
}

static inline V3 mist(V3 o, V3 d, float T, float jitter, int N) {
    float step = fminf(T, 54) / N, light = 0;
    for (int i = 0; i < N; ++i) {
        float t = step * (i + jitter);
        V3 p = o + d * t;
        float x = p.x + .65f * p.y, z = p.z - .55f * p.y;
        int u = (x + 20) / dx, v = (z - 4) / dx;
        if (u < 0 || u >= res || v < 0 || v >= res || p.y < canopy[v][u]) continue;
        float sunbeam = expf(-1.28f * card_pool(x, z));
        if (sunbeam > .0001f && p.y < 7.6f) {
            V3 q = sheet_project(p, toSun);
            float aperture = sm(1.06f, .78f, fmaxf(fabsf(q.x), fabsf(q.y)));
            sunbeam *= mixf(.15f + .85f * aperture, 1.f, sm(4.4f, 7.6f, p.y));
        }
        float break1 = expf(-sq((x + 3) / 5) - sq((z - 23) / 4));
        float break2 = expf(-sq((x - 8) / 10) - sq((z - 19) / 3));
        light += (.002f + (.64f - .32f * sm(4.5, 7, p.y)) * sunbeam + .22f * break1 + .012f * break2) *
                 sm(5, 12, t);
    }
    float dist = fmaxf(0, T - 17);
    V3 far = GREEN * v3(.086, .51, 1.63) * (1 - expf(-dist * .039f));
    // Sunlit dust caught just behind the card. The sheet itself cuts off this glow.
    float scatter = 0;
    if (d.x < -.08f && d.z > .65f && T > 14) {
        V3 q = sheet_project(o, d);
        if (fabsf(q.x) < .995f && fabsf(q.y) < .99f) {
            // At the curled tip the viewing ray is nearly tangent. Solve against the
            // bend before masking the scattering, or the light spills around the tip.
            V3 v = sheet_local(sheet + d);
            for (int i = 0; i < 3; ++i) {
                float slope = .6f * q.x + .105f * q.y + .248f * cosf(3.1f * q.x);
                float derivative = v.z - slope * v.x - .105f * q.x * v.y;
                q += v * ((curl(q.x, q.y) - q.z) / fmaxf(.05f, derivative));
            }
            V3 back = sheet_local(o + d * T);
            float gap = back.z - curl(back.x, back.y) * sm(1.1f, .7f, back.z);
            float mask = sm(.98f, .86f, fabsf(q.x)) * sm(.97f, .72f, fabsf(q.y)) *
                         sm(.006f, .13f, 1.29f + q.x - .46f * q.y);
            scatter = sm(.01f, .16f, gap) * mask * (5.5f - 1.65f * q.x + 1.23f * q.y);
        }
    }
    return far + SUN * (light * step + scatter);
}
