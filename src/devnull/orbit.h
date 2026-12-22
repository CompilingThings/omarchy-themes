// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace night {
constexpr float cx = CENTER_X, cy = CENTER_Y, shadow = SHADOW, slope = .15f, incl = .087f;
constexpr float impact = 2.59807621f; // critical impact parameter in Schwarzschild radii

// Trace in the radial plane of each ray. u is reciprocal radius, a the
// polar angle swept from the observer. Sample the solution at exactly the
// angles at which the ray cuts the disc, including its returning image.
struct Ray {
    float u = 0, v;
    void advance(float a, int n) {
        float h = a / n;
        auto acc = [](float x) { return x * (1.5f * x - 1); };
        for (int i = 0; i < n; i++) {
            float k1 = acc(u), k2 = acc(u + .5f * h * v), k3 = acc(u + h * (.5f * v + .25f * h * k1)),
                  k4 = acc(u + h * (v + .5f * h * k2));
            u += h * (v + (h / 6) * (k1 + k2 + k3));
            v += (h / 6) * (k1 + 2 * (k2 + k3) + k4);
            if (u < 0 || u > 1)
                break;
        }
    }
};

// Density of the shearing disc. Use log radius for finer structures as
// material spirals in. Angular coordinates live on a cylinder so no seam
// appears when the angle crosses pi.
static V3 plasma(float r, float a, float side) {
    if (r < 2.2f || r > 17)
        return {};
    float l = logf(r);
    auto swirls = [&](float t, float s, float h, int oct) {
        return fbm3({s * cosf(t), s * sinf(t), h}, oct) - .5f;
    };
    float a0 = a + 4.1f * l;
    float w = swirls(a0, 2.6f, 11 * l, 5);
    float m = l + .174f * w;
    m += .086f * swirls(a + 3 * m, 15, 36 * m, 5);
    float e = swirls(a + 7.1f * m, 5, 43 * m + 57, 5);
    float k = m + .042f * e;
    float f = swirls(a + 13 * k, 12, k * 123, 5);
    float grain = swirls(a + 15 * k, 25, k * 461, 3);
    float h = .95f * w + 1.06f * e + .57f * f + .28f * grain;
    float ribbons = gauss((e + f * .6f) / .033f);
    float M = sm(2.23f, 2.96f, r) * sm(16.9f, 7.1f, r);
    float amp = (.16f + 1.41f * gauss((r - 3.4f) / 1.65f) + .38f * gauss((r - 6) / 3.1f));
    float stripe =
        1 + 1.4f * gauss((k - 1.08f) * 98) + 1.8f * gauss((k - 1.45f) * 190) + 1.55f * gauss((k - 1.67f) * 310);
    float hot = M * amp * (expf(3.05f * h) + .14f + .46f * ribbons) * stripe * (1.f - .54f * side);
    V3 glow = mix(ruby, fire, sm(-.12f, 1.38f, hot));
    glow = mix(glow, YELLOW, sm(1.7f, 6.f, hot) * .65f);
    return glow * hot;
}

static V3 disc(float q, float X, float Y) {
    if (q < .002f)
        return {};
    float t = atan2f(incl, -Y);
    Ray ray{0, 1 / (q * impact)};
    ray.advance(t, 18);
    if (ray.u <= 0 || ray.u >= 1)
        return {};
    float a = atan2f(X * sinf(t) * sqrtf(1 + sq(incl)), cosf(t));
    V3 c = plasma(1 / ray.u, a, X);
    if (q < 3.4f) {
        ray.advance(PI, 24);
        if (ray.u > 0 && ray.u < 1)
            c += plasma(1 / ray.u, a + PI, -X) * .105f;
    }
    return c;
}
static V3 clouds(float x, float y, float q, float Y) {
    float warp = sm(3.5f, .9f, q);
    float u = (x - cx) * (.008f - .0035f * warp), v = (y - cy) * (.011f - .004f * warp);
    u += Y * warp;
    float w = fbm2(u, v, 6) - .5f;
    float k = fbm2(u + 1.74f * w + 14, v * 1.45f + 1.8f * w, 6) - .5f;
    float g = fbm2(u * 1.3f + 2 * w + 1.22f * k, v * 2.2f + 1.08f * w + 2 * k, 8);
    float fog = sm(164, 364, y);
    V3 c = (mix(midnight, cobalt, .33f) + azure * .19f) * (.018f + .13f * sq(fog));
    float arc = y - 298 - .00041f * sq(x - cx) + w * 98;
    float banks = gauss(arc / 78);
    c += mix(azure, rose, .07f + .63f * gauss((x - cx) / 282)) * banks * (.043f + .27f * sq(g));
    c += mix(ice, rose, .76f) * (.135f * gauss((g - .64f) / .055f) * banks);
    c += azure * (.15f * gauss((y - horizon - 13) / 27));
    c += mix(azure, rose, .098f) * (.22f * sq(sm(.32f, .8f, g)));
    return c * (.64f + .63f * g);
}
static V3 cosmos(float x, float y) {
    float dx = (x - cx), dy = (cy - y);
    float r = sqrtf(dx * dx + dy * dy) + 1.e-5f, q = r / shadow;
    float X = (dx + slope * dy) / r / sqrtf(1 + sq(slope));
    float Y = (dy - slope * dx) / r / sqrtf(1 + sq(slope));
    V3 c = {};
    if (q > 1) {
        c = clouds(x, y, q, Y) * sm(1, 1.6f, q);
        c += mix(RED, ORANGE, .25f) * (.16f * expf(-(q - 1) * 3.6f));
        c += mix(ruby, rose, .22f) * (.19f * expf(-fabsf(Y * q) * 3.8f) * sm(5, 1, q));
    }
    if (fabsf(Y * q) < .5f || (q > 1.02f && q < 1.24f)) {
        V3 sum = {};
        int n = scale >= 4 ? 12 : 5;
        for (int j = 0; j < n; j++) {
            float rx = dx + (fr(j * .618034f) - .45f) / scale, ry = dy + ((j + .5f) / n - .5f) / scale;
            float rr = sqrtf(rx * rx + ry * ry) + 1.e-5f;
            sum += disc(rr / shadow, (rx + slope * ry) / rr / sqrtf(1 + sq(slope)),
                        (ry - slope * rx) / rr / sqrtf(1 + sq(slope)));
        }
        c += sum / float(n);
    } else
        c += disc(q, X, Y);
    float edge = r - shadow;
    c += YELLOW * ((2.8f - 1.4f * X) * gauss(edge / .64f) + .4f * gauss(edge / 2.9f));
    return c;
}
static void heavens() {
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 420 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = cosmos((i + .5f) / scale, (j + .5f) / scale);
    Rng r{3197};
    for (int i = 0; i < 5600; i++) {
        P p = pt(r.f() * 960, r.f() * 346);
        float d = len(p - pt(cx, cy));
        if (d < shadow + 1)
            continue;
        float k = sm(310, 160, p.y) * sm(2, 48, p.y) * sm(shadow, 180, d);
        V3 c = mix(BRIGHT_BLUE, MAGENTA, r.f()) * (.12f + 3.7f * sq(sq(r.f()))) * k;
        if (i % 97 == 1)
            gem(p, .31f + .22f * r.f(), c * 2, 1.5f);
        else
            dotlight(p, .04f + .19f * sq(r.f()), c);
    }
}
} // namespace night
