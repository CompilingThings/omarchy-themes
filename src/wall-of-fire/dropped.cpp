// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 2 dropped. A stream breaks against the wall above port 23.
#include "city.h"

static const V3 impact = {18, 107, 17};
static const V3 incoming = norm(v3(320, 204, 623)); // points back toward the source
static const V3 plasma = deep(MAGENTA);
static const float pulses[] = {29, 77, 126, 168};

// Halo around the stream, measured at the closest approach of each camera ray.
// It narrows as the energy piles up against the wall.
static V3 drop_light(V3 d, float dist) {
    V3 glow = impact_light(d, dist);
    V3 o = cam.pos - impact;
    // Scatter a fraction of the flash in front of the nearest fragments,
    // so the incandescent core shines through the returning sparks.
    V3 miss = o - d * dot(o, d);
    float radius2 = dot(miss, miss);
    if (radius2 < 169 && dist < 320)
        glow = mix(glow, impact_light(d, 1000.f), sm(169, 36, radius2));
    glow += mix(FG, BMAG, .36f) * (10 * expf(-radius2 / 13) + .83f * expf(-radius2 / 96));
    float c = dot(d, incoming);
    float t = (dot(o, incoming) * c - dot(o, d)) / fmaxf(1 - c * c, .0001f);
    if (t <= 0 || t > dist + 10)
        return glow;
    V3 q = o + d * t;
    float s = dot(q, incoming);
    if (s < 0 || s > 240)
        return glow;
    float r = len(q - incoming * s) / (1 + .007f * s);
    if (r > 23)
        return glow;
    float gain = 1;
    for (float at : pulses) {
        gain += 1.3f * expf(-sq((s - at) / 5));
        V3 tip = o - incoming * (at + 1.f);
        V3 offset = tip - d * dot(d, tip);
        glow += mix(BMAG, FG, .54f) * (2.3f * expf(-.39f * dot(offset, offset)));
    }
    float profile = .47f / (1 + sq(r / 1.5f)) + .1f * expf(-sq(r / 6));
    return glow + plasma * (profile * gain * sm(23, 15, r) * sm(10, 3, t - dist));
}

static void packet_train() {
    V3 x = perp(incoming), y = cross(incoming, x);
    auto point = [](float s) { return impact + incoming * s; };
    // Luminous strands wind about the fast central channel in two loose bands.
    Rng rng{5};
    for (int k = 0; k < 12; k++) {
        float phase = (k % 2) * PI + rng.f() * .57f;
        float speed = .043f + .014f * rng.f();
        float span = 1.1f + 2.1f * rng.f();
        float width = k < 2 ? .2f : .045f + .09f * rng.f();
        V3 last = impact;
        for (int j = 1; j <= 210; j++) {
            float a = phase + speed * j;
            float r = span * (1 + j * .008f) * sm(0, 18, j);
            V3 next = point(j) + (x * cosf(a) + y * sinf(a)) * r;
            V3 c = mix(plasma, BMAG, .14f + .58f * sq(cosf(a * .6f)));
            gline(last, next, width, c * (k < 2 ? 3.8f : 1.5f));
            last = next;
        }
    }
    gline(impact, point(210), .54f, BMAG * 1.4f);
    for (float s : pulses) {
        // Short bright nose, segmented payload and a diminishing wake.
        gl(FG * 11);
        rcone(point(s), point(s + 2.2f), 1.02f, 1.22f);
        gl(BMAG * 3.8f);
        rcone(point(s + 4.6f), point(s + 11.f), .92f, .83f);
        rcone(point(s + 13.2f), point(s + 15), .84f, .79f);
        gl(plasma * 3.7f);
        rcone(point(s + 17.2f), point(s + 24), .79f, .39f);
        for (int j = 0; j < 18; j++) {
            float a = rng.f() * 2 * PI;
            V3 p = point(s + rng.f() * 28) + (x * cosf(a) + y * sinf(a)) * (2 + 5 * rng.f());
            gl(mix(plasma, BMAG, rng.f()) * 3);
            rcone(p, p + incoming * (1 + 6 * rng.f()), .06f + .12f * rng.f(), .02f);
        }
    }
}

// The large pieces of the train still carry hot chips in their wake. Give the
// fastest fragments room to clear both shock fronts before falling away.
static void fragments() {
    const V3 flights[] = {{-112, 20, 32}, {-130, -22, 54}, {-40, 58, 29},  {76, 37, 31},
                          {3, 69, 39},    {48, -8, 56},    {-17, -45, 32}, {-80, -22, 17}};
    Rng rng{81};
    for (V3 delta : flights) {
        V3 drift = v3((rng.f() - .5f) * 59, 29 + 63 * rng.f(), (rng.f() - .5f) * 39);
        for (int k = 0; k < 8; k++) {
            V3 scatter = v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * k;
            V3 arc = drift + scatter * 3.5f;
            V3 flight = k == 0 ? delta : delta * (.53f + .53f * rng.f()) + scatter * 5;
            auto path = [&](float t) { return impact + flight * t + arc * (t * (1 - t)); };
            float begin = k == 0 ? .07f : .25f + .66f * rng.f();
            float scale = k == 0 ? 1.f : .17f + .51f * rng.f();
            int steps = 4 + int(33 * (1 - begin));
            float width = .23f * scale;
            V3 prev = path(begin);
            for (int j = 1; j <= steps; j++) {
                float f = j / float(steps);
                V3 next = path(mixf(begin, 1, f));
                gl(mix(F_MID, YELLOW, f * f) * (1.2f + 4 * f * f));
                rcone(prev, next, .005f + width * (j - 1) / steps, .005f + width * f);
                prev = next;
            }
            V3 axis = norm(flight - arc);
            V3 a = perp(axis), b = cross(axis, a);
            gl(mix(BYEL, FG, .5f) * 11);
            rcone(prev - axis * scale * 2.4f, prev, .25f * scale, .7f * scale);
            for (int j = 0; j < 13; j++) {
                float t = 1 - .34f * rng.f();
                V3 offset = a * (rng.f() - .5f) + b * (rng.f() - .5f);
                V3 chip = path(t) + offset * (scale * (4 + 38 * (1 - t)));
                float w = scale * (.07f + .31f * rng.f());
                V3 u = norm(axis + offset);
                V3 v = perp(u);
                gl(mix(YELLOW, FG, rng.f()) * (2 + 6 * rng.f()));
                boxF(chip, v3(w * 1.9f, w, w * .61f), u, v, cross(u, v));
            }
        }
    }
}

static void build_scene() {
    city_init();
    cview(v3(-164, 42, 247), v3(-19, 104, 9), 41);
    VOL_LAMP_MIN = 1e9f;
    EXPOSURE = .8f;
    BLOOM = .38f;
    STARS = .25f;
    FH = 215;
    FIRE_EDGE = .04f;
    FIRE_BASE = .38f;
    FIRE_SCALE = 1.8f;
    FIRE_THICK = .45f;
    FIRE_BOUNCE = 2.2e4f;
    FIRE_I = .42f;
    FIRE_COOL = .3f;
    FIRE_FINE = .3f;
    SKYFIRE = .5f;
    AVE_HW = 0;
    BURNER_Z = 34;
    BURNER_FINE = 475;
    PORT0 = 23;
    PORT_H = 4.8f;
    BURST_I = .76f;
    BURST_LAMP = 2e4f;
    fire_wall(5e4f, 125, 1500);

    // A glimpse of the protected city through the flame.
    Rng rng{8};
    Tw city;
    city.win = mix(GATEC, GREEN, .4f) * 3;
    city.lit = .22f;
    city.alt = 0;
    city.detail = 0;
    city.beacon = GATEC * 16;
    for (int i = 0; i < 160; i++) {
        float x = -300 + rng.f() * 1900, z = -110 - rng.f() * 700;
        float h = 50 + 190 * rng.f() * rng.f();
        tower(v3(x, 0, z), 14 + 10 * rng.f(), 14 + 10 * rng.f(), h, 700 + i, city);
    }
    packet_train();
    burst(impact, WN, DENYC, 3, 1.55f, 0, 306, true, .36f, 1.29f, true);
    fragments();
    AIR_LIGHT = drop_light;
    lamp(impact + WN * 35, DENYC * 4e4f, -UP, -2, -2, 6);
    embers(1650, 830, 62, 55, .38f);
}
