// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Sparks leave the junctions tangentially and fall into the canyon.
// Each trajectory breaks into bright pulses and cooling debris.
static void corona(V3 p, V3 axis, int n, V3 color, float scale, Rng &rng) {
    for (int i = 0; i < n; i++) {
        V3 velocity = axis + v3((rng.f() - .5f) * 15, 22 * rng.f() - 4, 16 * rng.f() - 8);
        float length = .39f + 1.1f * rng.f();
        auto point = [&](float t) { return p + scale * (velocity * t - Y * (t * t * 15)); };
        if (i % 9 == 0) {
            V3 a = point(0);
            for (int k = 1; k < 19; k++) {
                float t = length * k / 18;
                V3 b = point(t);
                float w = 1 - k / 22.f;
                ray(a, b, (.008f + .021f * w) * scale, color * (1.67f * w));
                a = b;
            }
        }
        for (int k = 0; k < 9; k++) {
            float t = rng.f() * length;
            float r = (.018f + .08f * sq(rng.f())) * scale;
            V3 pos = point(t) + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * scale * .65f;
            float glow = .76f + 5 * sq(rng.f());
            if (k == 0)
                ray(pos, pos + point(t + .057f) - point(t), r, color * glow);
            else
                light(pos, r, color * glow);
        }
    }
    light(p, .34f * scale, color * 12);
}
static void discharge() {
    Rng rng{1962};
    corona({-12, 6, 128}, {10, 1, 0}, 92, ice, .95f, rng);
    corona({21, -2, 116}, {-9, 4, 0}, 72, flame, .84f, rng);
    corona({-29, 1, 75}, {5, 4, 0}, 44, brass, .94f, rng);
    corona({45, -1, 90}, {-9, 3, -4}, 68, flame, .71f, rng);
    corona({-53, 1, 146}, {9, 1, 0}, 41, fire, .85f, rng);
    corona({23, 1, 204}, {-9, 2, 0}, 56, brass, 1.43f, rng);
    for (int i = 0; i < 10000; i++) {
        float z = 59 + 340 * sq(rng.f());
        Cut r = divide(z);
        float x = r.x + r.r * (rng.f() > .5f ? 1 : -1) * (.21f + .78f * sqrtf(rng.f()));
        float y = -38 + rng.f() * 57;
        V3 a = {x, y, z};
        V3 c = mix(flame, alarm, rng.f()) * (2 + 11 * sq(rng.f()));
        float size = .023f + .071f * sq(rng.f());
        if (i % 7)
            light(a, size, c);
        else
            ray(a, a + v3(.12f, .59f + 1.02f * sq(rng.f()), .06f), size * .51f, c);
    }
}
