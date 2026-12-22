// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Sparse clusters of parallel memory fins along the skyline.
static void fin(V3 p, float radius, float height, Rng &rng) {
    auto P = [&](float a, float b, float c) { return p + GRID.pt(a * radius, b * height, c * radius); };
    pen(LAND, ink * (.32f + .85f * rng.f()), .031f, .6f);
    GRID.add(P(0, .5f, 0), {radius, height * .5f, radius});
    pen(CHIP, ink * .63f, .04f, .4f);
    GRID.add(P(.08f, 1, 0), {radius * .75f, height * .046f, radius * .82f});
    bool signal = rng.f() < .53f;
    if (signal) {
        GRID.add(P(.21f, 1.107f, -.1f), {radius * .19f, height * .083f, radius * .27f});
        cyl(P(.21f, 1.14f, -.1f), P(.21f, 1.28f, -.1f), radius * .036f);
        light(P(.21f, 1.28f, -.1f), radius * .122f, alarm * 6);
    }
    for (int i : {-1, 1}) {
        pen(CHIP, ink * 1.6f, .045f, .7f);
        GRID.add(P(i * .96f, .55f, -.93f), {radius * .18f, height * .44f, radius * .26f});
        if (signal)
            ray(P(i * .96f, .86f, -1.2f), P(i * .96f, .98f, -1.2f), radius * .039f, alarm * 2);
    }
    if (rng.f() < .51f)
        ray(P(-1, .97f, -1), P(1, .97f, -1), .187f, ice * .96f);
}
static void skyline() {
    Rng rng{9317814};
    auto arrays = [&](float x, float z, float w, float h) {
        for (int i = 0; i < 72; i++) {
            float t = rng.f() * 2 - 1;
            float radius = 1.2f + 3 * rng.f();
            float y = h * (.3f + .64f * sq(1 - fabsf(t))) * (.11f + .83f * rng.f());
            V3 p = {x + t * w, 0, z + (rng.f() - .5f) * w * 1.85f};
            if (gap(p) > -14)
                continue;
            fin(p, radius, y, rng);
        }
    };
    arrays(-540, 674, 245, 128);
    arrays(-275, 595, 119, 104);
    arrays(-231, 1040, 202, 94);
    arrays(-125, 492, 62, 52);
    arrays(292, 810, 133, 107);
    arrays(427, 547, 119, 97);
    arrays(461, 670, 116, 65);
    arrays(715, 961, 240, 119);
    arrays(234, 355, 70, 43);
    arrays(-146, 302, 62, 37);
}

static void rails() {
    Rng rng{54};
    for (int side : {-1, 1}) {
        float z = 322;
        V3 mid = {46, 10, z};
        auto P = [&](float x, float y, float dz) {
            float drop = -sq(sm(29, 0, x)) * (side < 0 ? 11 : 3);
            return mid + GRID.pt(side * x, y + drop, dz);
        };
        V3 col = side < 0 ? mix(ice, brass, .4f) : ice;
        for (int q : {-1, 1}) {
            pen(PLATE, ink);
            beam(P(66, -18, q), P(66, 12, q), .73f, .73f);
            ray(P(66, 7, q), P(66, 12, q), .14f, ice * .46f);
            light(P(66, 13, q), .33f, alarm * 12);
            for (int k = 0; k < 11; k++) {
                ray(P(66, 11 - k * .58f, q), P(25 + k * 8, 0, q * 1.51f), .063f, col * 1.5f);
            }
        }
        float tip = side > 0 ? 13 : 7;
        for (float x = tip; x < 680; x += 4) {
            pen(BUS, ink * .44f);
            beam(P(x, 0, 0), P(x + 4, 0, 0), .61f, 1.6f);
            for (int k = -2; k <= 2; k++)
                ray(P(x, .61f, k * .75f), P(x + 4, .61f, k * .75f), .159f, col * (.57f + rng.f()));
            ray(P(x, 0, -1.6f), P(x + 4, 0, -1.6f), .21f, col * 1.89f);
            light(P(x, -.5f, -1.8f), .128f, alarm * 3);
        }
        for (int i = 0; i < 42; i++) {
            float t = rng.f();
            light(P(tip - t * 7, rng.f() * 5 - 3, rng.f() * 6 - 3), rng.f() * .31f, col * 4);
        }
    }
}

// Long adjacent runs of signal tracks end in a shower of charge.
static void tracks() {
    Rng rng{33752};
    for (int side : {-1, 1}) {
        for (int iz : {8, 9, 13, 19, 20, 25, 37, 49, 52, 64, 85, 103}) {
            V3 pt = GRID.pt(0, 2.8f, 8.f * iz - 4);
            int boundary = -145;
            while (boundary < 160 && gap(pt + GRID.x * (boundary * side)) < 3)
                boundary++;
            if (boundary >= 160)
                continue;
            while (boundary < 160 && gap(pt + GRID.x * (boundary * side)) > 1)
                boundary++;
            if (boundary > 155)
                continue;
            V3 start = pt + GRID.x * (boundary * side);
            if (start.z < 52)
                continue;
            V3 c = side > 0 ? silver : mix(alarm, brass, .29f);
            int n = iz % 2 ? 5 : 3;
            auto P = [&](float x, float y, float dz) { return start + GRID.pt(x * side, y, dz); };
            for (int l = 0; l < n; l++) {
                float dz = .186f * (l - (n - 1) * .5f);
                float end = -1 - rng.f() * 5;
                float y = .51f + .17f * rng.f();
                V3 beam = side > 0 && l == 0 ? alarm : c;
                ray(P(end, y, dz), P(680, y, dz), .058f, beam * .70f);
                for (int i = 0; i < 11; i++) {
                    float x = 160 * sq(rng.f());
                    ray(P(x, y + .043f, dz), P(x + 3 + rng.f() * 4, y + .043f, dz), .062f, beam * 1.44f);
                }
                float fall = 3 + 16 * rng.f(), reach = 2 + rng.f() * 5;
                V3 a = P(end, y, dz);
                for (int i = 1; i <= 14; i++) {
                    float t = i / 14.f;
                    V3 b = P(end - reach * t, y - fall * t * t, dz);
                    ray(a, b, .061f, beam * (.31f + .9f * sq(1 - t)));
                    a = b;
                }
                for (int i = 0; i < 11; i++) {
                    float t = rng.f() * .6f + .83f;
                    light(P(end - reach * t, y - fall * t * t, dz + rng.f() - .5f), .11f * rng.f() + .02f,
                          flame * 3);
                }
            }
        }
    }
}
