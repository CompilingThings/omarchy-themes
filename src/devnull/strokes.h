// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "engine.h"
#include "palette.h"

// The distant sky is a field of radiance on the camera's tangent plane.
// The fibres and air glow occupy a second plane to keep even the
// narrowest strands visible above the roofs. All distances below use a 960 by 540 viewfinder.
namespace night {
using P = V3;
static P pt(float x, float y) {
    return {x, y, 0};
}

struct Path {
    std::vector<P> v;
    Path(std::initializer_list<P> ctl) : v(ctl) {}
    P operator()(float t) const {
        int last = int(v.size()) - 1;
        float f = last * sat(t);
        int i = std::min(last - 1, int(f));
        float a = f - i, b = 1 - a;
        P p = v[i], q = v[i + 1];
        P m = i ? (q - v[i - 1]) * .5f : q - p;
        P n = i + 1 == last ? q - p : (v[i + 2] - p) * .5f;
        return mix(p, q, a * a * (3 - 2 * a)) + (m * b - n * a) * (a * b);
    }
};
static float gauss(float x) {
    return expf(-x * x);
}
static float dust(Rng &r) {
    return r.f() + r.f() + r.f() + r.f() - 2;
}
static Img plate;
static int scale;
static V3 sample(const Img &image, float x, float y) {
    float u = x * scale - .5f, v = y * scale - .5f;
    int i = int(floorf(u)), j = int(floorf(v));
    return mix(mix(image.get(i, j), image.get(i + 1, j), u - i),
               mix(image.get(i, j + 1), image.get(i + 1, j + 1), u - i), v - j);
}

static V3 read(float x, float y) {
    return sample(plate, x, y);
}

// Area-normalised reconstruction. A point much smaller than a pixel still
// contributes the right amount of light. Negative opacity is additive.
static void dab(P p, float rx, float ry, V3 light, float opacity = -1) {
    float x = p.x * scale - .5f, y = p.y * scale - .5f;
    float a = rx * scale, b = ry * scale;
    float ra = sqrtf(a * a + .4f), rb = sqrtf(b * b + .4f);
    float intensity = a * b / (ra * rb);
    int left = std::max(0, int(x - 2.5f * ra)), right = std::min(plate.w - 1, int(x + 2.5f * ra));
    int top = std::max(0, int(y - 2.5f * rb)), bottom = std::min(plate.h - 1, int(y + 2.5f * rb));
    for (int j = top; j <= bottom; j++) {
        float w = intensity * gauss((y - j) / rb);
        for (int i = left; i <= right; i++) {
            float k = w * gauss((i - x) / ra);
            V3 &s = plate.p[j * plate.w + i];
            if (opacity > 0)
                s *= 1 - sat(k * opacity);
            s += light * k;
        }
    }
}
static void dotlight(P p, float r, V3 col) {
    dab(p, r, r, col);
}
static void gem(P p, float r, V3 col, float spikes = 0) {
    dotlight(p, r, col);
    dotlight(p, 2.6f * r, col * .097f);
    dotlight(p, 7 * r, col * .012f);
    if (spikes > 0) {
        dab(p, 8 * r, .23f * r, col * (.23f * spikes));
        dab(p, .23f * r, 5 * r, col * (.18f * spikes));
    }
}
// Deposit a continuously varying thread of light, sampling by arc length.
static void silk(P a, P b, float r, V3 col) {
    float d = len(b - a);
    int n = std::max(1, int(ceilf(d / (.94f * sqrtf(r * r + .4f / sq(scale))))));
    for (int i = 0; i < n; i++)
        dotlight(mix(a, b, (i + .5f) / n), r, col * (d / (1.77245f * r * n)));
}
} // namespace night
