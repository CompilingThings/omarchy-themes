// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The distant sky is a field of radiance on the camera's tangent plane.
// Trace the bay against the same sky as the direct view, including the
// narrowest strands. All distances below use a 960 by 540 viewfinder.
namespace tide {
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
static constexpr int plane = 720, horizon = 350;
static const V3 ink = DARKER_BACKGROUND * v3(.32f, .48f, .8f);
static const V3 jade = CYAN * v3(.38f, 1.95f, 1.45f);
static const V3 sea = BLUE * v3(.06f, .98f, 1.56f);
static const V3 ice = BLUE * v3(1.6f, 1.95f, 2.25f);
static const V3 lime = GREEN * v3(.96f, 1.85f, .63f);
static const V3 amber = YELLOW * v3(1.4f, 1, .6f);
static const V3 sun = ORANGE * v3(1.56f, .59f, .23f);
static const V3 poppy = RED * v3(1.53f, .23f, .36f);
static const V3 plum = MAGENTA * v3(.54f, .35f, .69f);
static float bell(float x, float y) {
    return gauss(x) * gauss(y);
}
static void flare(P p, V3 a, float r) {
    gem(p, r, a * 11, 1.6f);
    dab(p, r * 22, r * .23f, a * 1.7f);
    dab(p, r * 51, r * .39f, a * .29f);
    dotlight(p, r * 14, a * .11f);
}
static void init(int height) {
    plate = {960 * scale, height * scale, {}};
    plate.p.resize(size_t(plate.w) * plate.h);
}
} // namespace tide
