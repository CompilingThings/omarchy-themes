// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "ping_common.h"

// The two shore cameras look along +Z. Cache the swell at full resolution
// near shore. The outer sea falls away into haze beyond the last long wave.
static float surface(float x, float z);
static constexpr int side = 5120;
static constexpr float step = 1.f / 32, x0 = -80, z0 = -84;
static std::vector<float> heights;
static void tide() {
    heights.resize(side * side);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < side; ++j)
        for (int i = 0; i < side; ++i) {
            float x = x0 + i * step, z = z0 + j * step;
            heights[j * side + i] = surface(x, z) * sm(79, 64, fabsf(x)) * sm(75, 48, z);
        }
}
static inline float height(float x, float z) {
    float a = (x - x0) / step, b = (z - z0) / step;
    int i = int(a), j = int(b);
    if (unsigned(i) >= side - 1 || unsigned(j) >= side - 1)
        return 0;
    const float *row = heights.data() + j * side + i;
    return mixf(mixf(row[0], row[1], a - i), mixf(row[side], row[side + 1], a - i), b - j);
}
static float hitSea(V3 d, float top, float stride) {
    if (d.y >= 0)
        return 1e4f;
    float far = -cam.pos.y / d.y;
    float t = (top - cam.pos.y) / d.y;
    if (cam.pos.z + t * d.z > 75)
        return fminf(1e4f, far);
    float last = t;
    for (int i = 0; i < 360; i++) {
        V3 p = cam.pos + d * t;
        if (p.z > 75 || fabsf(p.x) > 79)
            return far;
        float diff = p.y - height(p.x, p.z);
        if (diff <= .0001f) {
            for (int j = 0; j < 8; j++) {
                float m = (last + t) * .5f;
                V3 u = cam.pos + d * m;
                if (u.y > height(u.x, u.z))
                    last = m;
                else
                    t = m;
            }
            return t;
        }
        last = t;
        t += fmaxf(.012f, diff * stride);
    }
    return far;
}
static float seaNoise(float x, float z) {
    float broad = fbm2(x * .21f, z * .36f, 4);
    float skew = fbm2(x * .56f + broad, z * .9f - broad, 4);
    float swell = sinf(1.1f * z + .44f * x + 4 * broad) + .53f * sinf(.81f * x - 2.17f * z + 3 * skew);
    return .095f * swell + .39f * (skew - .48f) + .7f * (broad - .48f) +
           .096f * (fbm2(2.4f * x - 5 * skew, 4.5f * z + 4 * broad, 4) - .48f);
}
struct Sea {
    float wide, flow, rough, dx, dz, fresnel;
    V3 normal, refl;
    Sea(V3 p, V3 d, float t, float strength) {
        float x = p.x, z = p.z;
        wide = fbm2(x * .51f, z * .87f, 5);
        flow = fbm2(x * 1.7f + 2 * wide, z * 4.3f - 3 * wide, 5);
        rough = fbm2(x * 4.6f + flow * 2, z * 13 + wide * 3 + flow * 1.4f, 4);
        constexpr float e = .044f;
        dx = (height(x - e, z) - height(x + e, z)) / (2 * e);
        dz = (height(x, z - e) - height(x, z + e)) / (2 * e);
        float k = strength * sm(302, 87, t);
        normal = norm(v3(dx + k * ((flow - .48f) * .31f + (rough - .46f) * .17f), 1,
                         dz + k * ((flow - .49f) * .5f + (rough - .48f) * .82f)));
        refl = d - normal * (2 * dot(d, normal));
        fresnel = .042f + .89f * powf(1 - sat(-dot(normal, d)), 4.4f);
    }
};

// Curves are swept as closed, overlapping capsules. Their endpoints also
// provide attachment points for the little spacers on the telescope.
template <class Curve> static void sweep(Curve point, float w, int n) {
    V3 last = point(0);
    for (int i = 1; i <= n; i++) {
        V3 p = point(i / float(n));
        rcone(last, p, w, w);
        last = p;
    }
}
static void cable(V3 a, V3 b, float sag, float w) {
    sweep([&](float t) { return mix(a, b, t) - up(sag * 4 * t * (1 - t)); }, w, 32);
}
static void basalt(V3 p, float x, float z, float h, float yaw, Rng &g) {
    pen(FACET, steel * (.23f + .73f * g.f()));
    int id = boxY(p + up(h * .5f - .82f), v3(x, h * .5f + .82f, z), yaw);
    auto &b = prims[id];
    b.cut = 1;
    b.cutA = 1.95f * (g.f() - .5f);
    b.cutB = 1.95f * (g.f() - .5f);
}
// Thin quartz seams follow the strata through the different fractured faces.
static V3 rock(V3 p, V3 n, V3 d, V3 light, V3 gloss) {
    float tilt = p.y + .22f * p.x - .33f * p.z;
    float grain = fbm3(p * v3(3, 6, 3), 5);
    float layer = tilt * 2.1f + grain * .24f + .85f * fbm3(p * .78f, 4);
    float vein = sm(.058f, .01f, fabsf(fr(layer) - .5f));
    float rock = fbm3(v3(p.x, layer * 2, p.z), 4);
    float wet = .19f + .81f * sm(2.3f, .04f, p.y);
    float edge = sq(1 - sat(-dot(d, n)));
    return light * (.14f + .7f * rock * grain + .19f * vein + .53f * sq(grain)) +
           gloss * ((.12f + edge) * wet * sm(.27f, .83f, grain) * (.33f + .67f * sat(n.y + .21f)));
}
static float rimLight(V3 d, V3 n) { return sq(1 - sat(-dot(n, d))); }
static float seam(const Prim &b, const Hit &h) {
    V3 g = b.h - v3(fabsf(h.lp.x), fabsf(h.lp.y), fabsf(h.lp.z));
    return h.face % 3 == 0 ? fminf(g.y, g.z) : h.face % 3 == 1 ? fminf(g.x, g.z) : fminf(g.x, g.y);
}
static V3 stars(float x, float y, float freq, float threshold, float power) {
    float a = x * freq, b = y * freq;
    int i = floorf(a), j = floorf(b);
    float f = h2(i, j);
    if (f < threshold)
        return {};
    float hot = powf((f - threshold) / (1 - threshold), 18);
    float u = (fr(a) - .17f - .66f * h3(i, j, 101)), v = (fr(b) - .17f - .66f * h3(i, j, 107));
    float r = sqrlen(u, v) / (.045f + .044f * hot);
    V3 c = mix(BRIGHT_BLUE, aqua, h3(i, j, 772) * .59f);
    return c * ((bell(r * 1.14f) + .047f * bell(r * .41f)) * power * (.13f + hot * 3.3f));
}
