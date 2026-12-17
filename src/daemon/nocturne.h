// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "kit.h"

// The distant sky is a field of radiance on the camera's tangent plane.
// Trace the bay against the same sky as the direct view, including the
// narrowest strands. All distances below use a 960 by 540 viewfinder.
namespace night {
using P = V3;
static P pt(float x, float y) { return {x, y, 0}; }
const V3 iris = BLUE * BLUE * mix(BLUE, BBLU, .35f) * 2, coral = RED * mix(RED, FG, .62f) * 1.3f;
const V3 gold = mix(YELLOW, ORANGE, .32f), pearl = mix(BYEL, FG, .4f);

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
static float gauss(float x) { return expf(-x * x); }
static float dust(Rng &r) { return r.f() + r.f() + r.f() + r.f() - 2; }
static Img plate;
static int scale;
static V3 sample(const Img &image, float x, float y) {
    float u = x * scale - .5f, v = y * scale - .5f;
    int i = int(floorf(u)), j = int(floorf(v));
    return mix(mix(image.get(i, j), image.get(i + 1, j), u - i),
               mix(image.get(i, j + 1), image.get(i + 1, j + 1), u - i), v - j);
}

static V3 read(float x, float y) { return sample(plate, x, y); }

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
static void dotlight(P p, float r, V3 col) { dab(p, r, r, col); }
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
template <class F> static void stroke(const F &curve, V3 c, float width, int steps = 300, float strength = 1) {
    P prev = curve(0);
    for (int i = 1; i <= steps; i++) {
        float t = float(i) / steps;
        P p = curve(t);
        float taper = sm(0, .13f, t) * sm(1, .84f, t);
        silk(prev, p, width, c * ((.04f + .96f * taper) * strength));
        prev = p;
    }
}
static V3 vault(float x, float y) {
    float drift = fbm2(.005f * x, y * .009f + 51, 5) - .5f;
    float arc = y - 334 + .00037f * sq(x - 444) + drift * 57;
    float a = fbm2(.0075f * x + drift, arc * .026f + 41, 6) - .5f;
    float b = fbm2(.018f * x + a, arc * .033f + 3 * a, 6) - .5f;
    float f = fbm2(x * .008f + drift + 1.8f * b, arc * .029f + 1.2f * a + .83f * b + 6.7f, 8);
    float cloud = sm(.4f, .77f, f);
    float glow = gauss((x - 706) / 160);
    V3 c = mix(BG * .36f, iris * .194f, sm(-34, 353, y));
    c += BLUE * (.026f + .049f * sm(135, 360, y)) * sq(1 + drift);
    float fog = gauss((arc - 22) / 67);
    c += mix(iris, MAGENTA, .095f) * (.18f * fog);
    // The underside of the thin cloud layer catches city light.
    c = mix(c, iris * (.013f + f * .048f), cloud * gauss(arc / 89));
    c += (MAGENTA * .12f + coral * (glow * .24f + .016f)) * ((.06f + gauss((f - .575f) / .093f)) * fog);
    c = mix(c, BLUE * .16f, sm(327, 378, y));
    return c;
}
static void heavens() {
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 390 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
#pragma omp parallel for
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = vault((i + .5f) / scale, (j + .5f) / scale);
    Rng r{3475};
    for (int i = 0; i < 3800; i++) {
        P p = pt(r.f() * 960, r.f() * 348);
        float z = r.f(), k = sm(300, 95, p.y) * sm(8, 64, p.y);
        V3 col = mix(BBLU, FG, r.f()) * (.09f + 3.6f * sq(sq(z))) * k;
        if (i % 78 == 0)
            gem(p, .36f + .16f * r.f(), col * 1.65f, 1.4f);
        else
            dotlight(p, .05f + .18f * sq(r.f()), col);
    }
}
} // namespace night
#ifndef CUSTOM_SKY
static V3 sky(V3 d) {
    if (d.z > -.08f)
        return BLUE * .058f;
    float z = -640 / d.z;
    return night::read(480 + d.x * z, 365 - d.y * z);
}
#endif
