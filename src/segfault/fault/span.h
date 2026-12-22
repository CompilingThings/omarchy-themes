// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// One fork of the access bus. Stations are measured from the tear and
// mirrored across it. Both trunks lead off the edges to the memory banks.
static void spanSide(int side, float z, Rng &rng) {
    const float S = side;
    const float neck = side > 0 ? 61 : 65;
    const float tip = side > 0 ? 14 : 21;
    const float end = 240;
    const float lean = side > 0 ? 4 : 8;
    const float rise = side > 0 ? 23 : 19;
    V3 c = {8, 7, z};
    auto P = [&](float x, float y, float dz) { return c + GRID.pt(x * S, y, dz); };
    auto drop = [&](float x) {
        float f = sat((neck - x) / (neck - tip));
        return -sq(f) * f * (side > 0 ? 9.f : 1.f);
    };
    auto D = [&](float x, float y, float dz) { return P(x, y + drop(x), dz); };
    auto bar = [&](V3 a, V3 b, float h, float w, V3 col) {
        pen(BUS, col, .083f, .35f);
        beam(a, b, h, w);
    };
    const V3 shell = DARK_FOREGROUND * .75f;
    // Porcelain and graphite suspension spire.
    for (int d : {1, -1}) {
        auto T = [&](float t, float da, float db) {
            return P(neck + lean * t + da, rise * t, d * (1.4f + 2.5f * sq(1 - t)) + db);
        };
        for (int i = 0; i < 10; i++) {
            float a = i * .1f, b = a + .1f, h = 1.1f - .55f * a;
            bar(T(a, 0, 0), T(b, 0, 0), h, .55f, shell);
            bar(T(a, 0, -.52f), T(b, 0, -.52f), h * .78f, .15f, FOREGROUND);
            for (int k : {1, -1}) {
                ray(T(a, h * k * .62f, -.69f), T(b, h * k * .62f, -.69f), .048f, ice * 1.88f);
                bar(T(a, h * k, -.34f), T(b, h * k, -.34f), .095f, .28f, ink);
            }
            if (i % 2 == 0)
                ray(T(a + .02f, .12f, -.68f), T(b - .02f, .12f, -.68f), .076f, alarm * 2);
            bar(T(a, 0, .13f), T(a + .013f, 0, .13f), h + .12f, .7f, ink);
        }
        bar(T(1, 0, 0), T(1.08f, 0, 0), .075f, .085f, DARK_FOREGROUND);
        light(T(1.08f, 0, 0), .18f, alarm * 14);
        light(T(1.11f, 0, 0), .076f, ice * 8);
        lamp(T(1.083f, 0, 0) + Z * (-.18f), alarm * 2);
        bar(P(neck, -14, d * 3.35f), P(neck, .6f, d * 3.35f), 1.5f, 1.56f, shell);
        ray(P(neck, -13, d * 3.35f - 1.6f), P(neck, .6f, d * 3.35f - 1.6f), .083f, alarm * 1.5f);
        bar(P(neck, -6, d * 3.35f), D(neck - 9, -1, d * 3.35f), .6f, .49f, ink);
        for (int i = 0; i < 12; i++)
            for (int k : {1, -1}) {
                float t = .96f - .039f * i;
                float x = neck + (1 - .07f * i) * (k > 0 ? 37.f : neck - tip - 6) * k;
                V3 a = T(t, 0, 0), b = D(x, .3f, d * 3.2f);
                ray(a, b, .034f, ice * (d > 0 ? .66f : 1.82f));
                if (i % 2 == 0)
                    ray(mix(a, b, .38f), mix(a, b, .51f), .052f, ice * 3.7f);
                light(b, .087f, ice * 3);
            }
    }
    bar(P(neck + lean * .78f, .78f * rise, -1.6f), P(neck + lean * .78f, .78f * rise, 1.6f), .33f, .71f,
        shell);
    // Articulated carbon underside and lit shoulder.
    for (float x = tip; x < end; x += 2.8f) {
        float next = x + 2.8f;
        bar(D(x, -.51f, 0), D(next, -.51f, 0), .41f, 3.45f, shell * .43f);
        bar(D(x, -1.35f, 0), D(x, -.12f, 0), .31f, 3.53f, ink);
        for (int d : {1, -1}) {
            bar(D(x, -1.28f, 2.88f * d), D(next, -1.28f, 2.88f * d), .24f, .4f, shell);
            bar(D(x, -.8f, 3.39f * d), D(next, -.15f, 3.39f * d), .095f, .086f, FOREGROUND);
            ray(D(x, -.11f, 3.45f * d), D(next, -.11f, 3.45f * d), .099f, ice * 2.4f);
            ray(D(x, .38f, 3.35f * d), D(next, .38f, 3.35f * d), .075f, ice * 1.2f);
            ray(D(x, -.73f, 3.51f * d), D(next - .87f, -.73f, 3.51f * d), .072f, alarm * 4);
        }
    }
    // Each data line has its own failure point, arc and trail of bits.
    for (int lane = -10; lane <= 10; lane++) {
        float dz = lane * .296f;
        V3 col = lane % 5 == 0 ? ice * 2 : ice * (.13f + .81f * rng.f());
        for (float x = tip; x < end; x += 2.8f) {
            float next = x + 2.8f;
            ray(D(x, 0, dz), D(next, .0f, dz), .074f, col);
            if (rng.f() > .72f)
                ray(D(x, .055f, dz), D(next - .54f, .055f, dz), .094f, col * 2.3f);
        }
        float width = 2 + 6 * rng.f();
        float lift = 1 + 5 * rng.f();
        if (rng.f() < .66f)
            lift = -4 - 10 * rng.f();
        float w = 4 * rng.f() - 2;
        auto F = [&](float t) { return D(tip - t * width, lift * t * t, dz + w * t * t); };
        V3 a = F(0);
        for (int i = 1; i <= 12; i++) {
            V3 b = F(i / 12.f);
            ray(a, b, .092f - .043f * i / 12, col);
            a = b;
        }
        light(a, .113f, col * 2.3f);
        for (int i = 0; i < 26; i++) {
            float t = 1 + rng.f();
            V3 q = F(t) + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (t - 1) * 4;
            light(q, sq(2 - t) * .08f + .04f, col * 2);
        }
    }
    for (int i = 0; i < 22; i++) {
        float w = (rng.f() - .5f) * 6;
        V3 a = D(tip + 1, -.65f, w), b = a + GRID.pt(-S * (1 + rng.f() * 6), -rng.f() * 6, w * .26f);
        bar(a, b, .06f + rng.f() * .21f, .16f, shell);
        if (i % 3 == 0)
            light(b, .16f, flame * 3);
    }
    lamp(D(tip, -.2f, 0), silver * 71);
}
static void span() {
    Rng rng{74839};
    spanSide(1, 121, rng);
    spanSide(-1, 121, rng);
}
