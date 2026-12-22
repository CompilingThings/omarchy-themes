// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"

static const V3 SUN = CYAN * v3(1.8, 1.85, 2.9);
static const V3 NIGHT = GREEN * v3(.16, .47, 1.44);
static const V3 EMBER = YELLOW * v3(2.18, 1.18, .26);
static const V3 toSun = norm(v3(-.23, .39, 1));

static void build_shadows() {}
static inline V3 sunlight(V3) {
    return {};
}

// Scattering in the steam around each heater. Integrate the part of a
// Gaussian ellipsoid on the visible side of the first solid surface.
struct Valve {
    V3 socket;
    float r, power;
};
static std::vector<Valve> valves;
static inline V3 mist(V3 o, V3 d, float dist, float, int) {
    float total = 0;
    V3 ray = d * v3(1, .72, 1);
    float inv = 1 / dot(ray, ray);
    for (const auto &v : valves) {
        V3 p = (v.socket + v3(0, 1.54f * v.r, 0) - o) * v3(1, .72, 1);
        float t = dot(ray, p) * inv;
        if (t < 0 || t > dist + v.r * 2.2f) continue;
        p = p - ray * t;
        float r2 = dot(p, p) / sq(v.r);
        if (r2 > 10) continue;
        float a = sm(-2.2, 2.2, (dist - t) / v.r);
        total += v.power * a * (.061f * expf(-.76f * r2) + .19f * expf(-3.45f * r2));
    }
    // Rain light enters through the tall centre panels and illuminates
    // a column of spray. Integrate each shaft along the viewing ray.
    float scatter = 0;
    auto beam = [&](float x, float z, float width, float brightness) {
        V3 u = {(o.x + o.y * .89f - x) / width, o.y * .195f - 1.55f, (o.z - o.y * 1.63f - z) * .47f};
        V3 v = {(d.x + d.y * .89f) / width, d.y * .195f, (d.z - d.y * 1.63f) * .47f};
        float k = 1 / dot(v, v);
        float t = -dot(u, v) * k;
        if (t <= 0 || t > dist + 6) return;
        V3 l = u + v * t;
        float weight = dot(l, l);
        if (weight < 11) {
            float length = sqrtf(k);
            scatter += brightness * expf(-weight) * sm(-length, length, dist - t);
        }
    };
    beam(5.15f, 5.16f, 3.36f, .52f);
    beam(5.15f, 5.16f, .68f, .46f);
    beam(3.63f, 5.16f, .21f, .275f);
    beam(2.96f, 5.16f, .42f, .19f);
    beam(5.92f, 5.16f, .18f, .33f);
    return EMBER * total + NIGHT * v3(.95f, 1.15f, .73f) * scatter;
}
