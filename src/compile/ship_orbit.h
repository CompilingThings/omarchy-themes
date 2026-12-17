// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

namespace observatory {
// Rotating each octave breaks up the grid underlying the atmosphere.
static inline float vapour(float u, float v, int n, float persistence = .565f) {
    float s = 0, a = 1.f - persistence;
    for (int i = 0; i < n; i++) {
        s += a * (n2(u, v) - .5f);
        float t = 1.717f * u - 1.09f * v;
        v = 1.09f * u + 1.717f * v + 4.23f;
        u = t - 16.43f;
        a *= persistence;
    }
    return s;
}

// Vary the point spread as well as the colour. The brightest stars throw
// short diffraction spikes, with smaller dusted pinpricks between them.
static inline V3 stars(float u, float v, float density) {
    V3 c = {};
    for (int k = 0; k < 3; k++) {
        float step = k == 0 ? 178.f : k == 1 ? 61.f : 16.f;
        float f = u * step + 7.21f * k, g = v * step - 11.f * k;
        int i = floorf(f), j = floorf(g);
        float limit = (k == 0 ? .092f : k == 1 ? .117f : .073f) * density;
        float rank = h2(i, j);
        if (rank >= limit)
            continue;
        float x = (fr(f) - .15f - .7f * h2(j, i + 431)) / step;
        float y = (fr(g) - .15f - .7f * h2(i, j - 127)) / step;
        float b = h2(i + 29, j - 7);
        float d2 = (sq(x) + sq(y)) / sq((.00028f + k * .000225f) * (.66f + b * .64f));
        if (d2 > 560.f)
            continue;
        float intensity = (.086f + sq(b) * b) * (k == 0 ? 1.21f : k == 1 ? 2.85f : 8.7f);
        float m = expf(-d2) + .025f / (1.f + d2 * .32f);
        if (k == 2) {
            m += .052f / (1.f + .05f * d2 + sq(fminf(fabsf(x), fabsf(y)) / .00023f));
        }
        m *= sm(limit, .77f * limit, rank);
        m *= sm(.15f, .067f, step * sqrtf(sq(x) + sq(y)));
        c += mix(CYAN, FOREGROUND, h2(i + 101, j)) * (intensity * m);
    }
    return c;
}

static inline V3 deepSky(float u, float v) {
    // A thin sheet of interstellar dust folded in front of the stars.
    float s = 1.7f * u - .78f * v;
    float t = 5.f * (v + .24f * u - .553f);
    float twist = vapour(1.4f * s, .6f * t, 6);
    t += 1.9f * twist;
    s -= twist;
    float clouds = vapour(2.5f * s, t * 1.5f, 8, .61f);
    float veil = vapour(3.2f * s + 8.1f, t * 1.7f + 1.3f * clouds, 8, .61f);
    float strength = sm(.02f, .155f, v) * (1.f / (1.f + sq(.93f * t)));
    float threads = sm(.19f, -.025f, fabsf(veil + clouds * .52f - .065f));
    float light = strength * (.3f + .7f * threads) * sm(-.27f, .32f, clouds - veil * .4f);
    float bow = sm(.81f, 1.41f, u);
    float haze = .36f + .75f * sm(0.f, .88f, v);
    V3 colour = mix(DARK_BACKGROUND, LIGHTER_BACKGROUND, sat(haze * .42f + clouds * .5f));
    colour *= haze * .81f;
    colour += mix(GREEN, CYAN, .19f * threads) * ((.16f + .49f * bow) * light);
    colour += LIGHTER_BACKGROUND * (light * 1.51f);
    colour += stars(u, v, .93f + bow * .37f + 3.8f * light) * sm(.03f, .13f, v);
    return colour;
}

static inline V3 settlements(float u, float v, float coast) {
    float belt = sm(.01f, .19f, vapour(u * 18.f, v * 18.f, 6, .63f) + .14f - fabsf(coast));
    if (belt == 0.f)
        return {};
    float streets = vapour(u * 154.f, v * 154.f, 4, .63f);
    float lights = sm(.069f, .26f, streets) * n2(841.f * u, 841.f * v);
    float hubs = sm(.04f, .27f, vapour(63.f * u + 4.f, 63.f * v, 5));
    float roads = sm(.045f, 0.f, fabsf(streets)) * sm(.31f, .89f, n2(u * 322.f, v * 322.f));
    float hot = lights * (.17f + 3.6f * hubs) + roads * .54f * hubs;
    return mix(YELLOW, FOREGROUND, sat(hot * .68f)) * (sq(belt) * (.022f * hubs + hot));
}

static inline V3 surface(float u, float v, float depth, float light) {
    // Plateaus and coastal light, viewed through the gaps in the cloud deck.
    float coast = vapour(7.3f * u, 7.3f * v + 1.f, 7, .63f);
    V3 ground = mix(DARK_BACKGROUND, BACKGROUND, sm(-.02f, .01f, coast));
    ground *= 1.42f + coast;
    ground += settlements(u, v, coast);

    // Wrap broken cloud bands around a low-pressure centre.
    float x = u + .264f, y = v - 1.235f;
    float broken = vapour(x * 61.f, y * 62.f, 5, .69f);
    float rough = vapour(x * 15.f, y * 15.f, 6, .62f);
    float distortion = .087f * sm(.014f, .18f, sqrtf(sq(x) + sq(y)));
    x += distortion * rough;
    y += distortion * vapour(x * 10.f + 7.f, y * 11.f - 2.f, 6, .62f);
    float r = sqrtf(sq(x) + sq(y));
    float curl = 5.23f * expf(-r / .145f);
    float a = cosf(curl), b = sinf(curl);
    float p = x * a - y * b, q = x * b + y * a;
    float shear = vapour(p * 5.f, q * 6.7f, 6);
    float w = vapour(p * 7.2f + 5.f, q * 9.5f - 2.f, 6);
    p += w * .094f;
    q += shear * .066f;
    float bands = vapour(p * 8.6f - 23.f, q * 16.f + 3.f, 7, .64f);
    float clouds = bands + .69f * broken + .35f * shear + .35f * w;
    float eye = r + .017f * broken;
    float storm = sm(.31f, .036f, eye + .064f * rough);
    float spiral = (p - .34f * q) / (r + .017f);
    clouds += storm * (.073f + .25f * spiral * spiral + .42f * rough);
    clouds += .31f * sm(.079f, .022f, eye) - 1.08f * sm(.026f, .012f, eye);
    float covering = sm(-.049f, .166f, clouds);
    float shadow = vapour(p * 8.6f - 23.f + .017f, q * 16.f + 2.93f, 6, .64f);
    float facets = sat(.45f + (bands - shadow) * 4.f + broken * 1.47f);
    V3 vapourLight = mix(GREEN, CYAN, .64f * facets) * (.132f + .23f * storm + .4f * light);
    vapourLight *= .35f + facets * .59f + sm(.05f, .28f, clouds) * .88f;
    vapourLight += ORANGE * (light * .44f * facets);
    V3 colour = mix(ground, vapourLight, covering * .95f);
    float edge = expf(-depth * 14.f);
    return mix(colour, mix(GREEN, CYAN, .19f) * (.64f + .25f * covering), edge * .68f);
}
} // namespace observatory

static V3 orbit(float x, float y) {
    constexpr float aspect = 16.f / 9.f;
    constexpr float radius = 4.35f, top = .693f;
    constexpr float dawn = (.87f - .78f) * aspect;
    float u = (x - .78f) * aspect;
    float v = radius + top - y;
    float depth = radius - sqrtf(sq(u) + sq(v));
    float dx = u - dawn, dy = y - (top + sq(dawn) / (2 * radius));
    float glow = expf(-sq(dx / .245f));
    float warm = glow * expf(-fabsf(depth) * 17.f);
    V3 c;
    if (depth < 0.f) {
        c = observatory::deepSky(x * aspect, y);
    } else {
        float z = sqrtf(depth * (2.f * radius - depth));
        float s = u * (1.f + depth / radius);
        c = observatory::surface(s, z, depth, warm);
    }
    // Atmospheric scattering falls off faster on the spaceward side.
    float aerosol = expf(-fabsf(depth) * (depth < 0.f ? 74.f : 33.f));
    float rim = expf(-fabsf(depth) * 272.f);
    float cap = expf(-sq((depth + .0011f) * 930.f));
    V3 air = GREEN * .65f + CYAN * .069f;
    c += mix(air, YELLOW * .83f, glow) * (aerosol * (.69f + x));
    c += mix(CYAN, FOREGROUND, glow) * ((.38f + .72f * x) * (.83f * rim + .46f * cap));
    // First light and a thin amber streak reflected in the lens.
    float h = sq(dx) + sq(dy);
    float sun = sm(.014f, .0135f, sqrtf(h)) * sm(.0025f, -.003f, depth);
    c += FOREGROUND * (sun * 11.f + 2.6f / (1.f + h * 3200.f));
    c += YELLOW * (.50f / sq(1.f + h * 185.f) + .44f * warm);
    c += ORANGE * (1.05f / (1.f + sq(dx * 9.f) + sq(dy * 792.f)));
    return c;
}
