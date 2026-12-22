// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
static void cabinet(V3 p, float h, float yaw, float lean) {
    auto start = prims.size();
    paint(DARK);
    box({0, h * .5f, .97}, {1.42f, h * .5f, 1});
    for (int i : {-1, 1}) {
        paint(STEEL);
        box({i * 1.31f, h * .5f, 0}, {.086, h * .5f, .19});
        paint(IVORY * .33);
        box({i * 1.396f, h * .5f, -.137f}, {.027, h * .5f, .04});
    }
    for (float y = .18; y < h - .2; y += .35f) {
        if (roll() < .12) continue;
        float depth = roll() < .06f ? .28f : .08f;
        paint(roll() < .73 ? STEEL : DARK);
        box({0, y, -depth}, {1.19, .158, depth});
        paint(DARK * .14f);
        box({-.1, y, -depth * 2}, {.73, .101, .042});
        for (int i = 0; i < 3; i++) {
            paint(BRASS * .34f);
            if (roll() < .48) lit(roll() < .64f ? JADE : HOT, roll(.53, 3));
            box({.79f + i * .108f, y, -depth * 2}, {.027, .036, .03});
        }
        paint(BROWN);
        box({-1.04f, y, -depth * 2}, {.061, .093, .05});
        if (p.z < 19) {
            for (int j = 0; j < 25; j++) {
                paint(STEEL * .64f);
                box({-.8f + j * .058f, y, -depth * 2 - .041f}, {.011, .092, .009});
            }
            for (int j : {-1, 1}) {
                paint(BRASS);
                V3 q = {j * 1.14f, y, -depth * 2};
                cyl(q, q + FRONT * .024f, .022);
            }
        }
    }
    paint(STEEL);
    box({0, h, 1}, {1.5, .14, 1.26});
    for (int i = 0; i < 27; i++) {
        V3 q = {roll(-1.53, 1.53), h + .1f, roll(-.22, 2)};
        shrub(q, roll(.28, .83));
        if (i % 3 == 0) garland({q.x, h + .2f, -.28f}, roll(.4, 4));
    }
    if (p.z < 17) {
        Rng save = seeds;
        for (int k = 0; k < 16; k++) {
            float x = roll(-.2, 1.14), t = roll(.54, h - .5f), dx = roll(-1, 1);
            paint(k % 4 ? DARK : BROWN);
            wire({x, t, -.19f}, {x + dx * .6f, t, -1.78f}, {x + dx - 1.3f, t - roll(.74, 2.5), -.56f},
                 {-1.62f, t - roll(.4, 1.2), 1}, roll(.016, .05));
            if (k % 2 == 0) shrub({x, t, -.28f}, roll(.3, .71));
        }
        seeds = save;
    }
    rotA(start, {}, {0, 0, 1}, lean);
    rotY(start, {}, yaw);
    move(start, p);
}
static void truss(V3 a, V3 b, float height) {
    paint(STEEL);
    beam(a, b, .12, .14);
    beam(a + UP * height, b + UP * height, .15, .16);
    int n = int(len(a - b) / height);
    for (int i = 0; i < n; i++) {
        V3 p = mix(a, b, float(i) / n), q = mix(a, b, float(i + 1) / n);
        beam(p + UP * ((i % 2) * height), q + UP * ((1 - i % 2) * height), .065, .081);
    }
}
static void hall() {
    seeds.s = 312;
    for (int i : {-1, 1}) {
        cabinet({i == -1 ? -9.3f : 9.65f, 0, i == -1 ? 9.5f : 10.6f}, i == -1 ? 6.35f : 11.1f, i * -.91f,
                i * -.055f);
        cabinet({i * 11.6f, 0, 12.3f}, 10.54f, -i * .45f, i * .12f);
        for (int j = 0; j < 7; j++) {
            float z = j * 5 + 18, x = i * roll(9, 14);
            cabinet({x, 0, z}, roll(5, 14), -i * .72f, roll(-.16, .16));
            cabinet({x + 4 * i, 0, z + 2}, roll(10, 17), -i * 1.25f, .04);
        }
        float x = i * 17;
        for (int j = 0; j < 7; j++) {
            float z = j * 7 + 8;
            paint(STEEL);
            box({x, 9, z}, {.48, 9, .56});
            truss({x, 17, z}, {x * i * -.42f, 17, z}, .92f);
            if (j > 2 && j < 6) continue;
            truss({x, 11, z}, {x, 11, z + 7}, 1);
        }
    }
    // Roof glazing is gone over several bays. Spars still cross the breach.
    for (int j = 0; j < 18; j++) {
        float z = 7 + j * 3.2f;
        paint(DARK);
        if (z > 26 && z < 46) {
            float x = roll(-7.5, -5);
            box({x - 10, 18.06f, z}, {10, .11, 1.6});
            box({27, 18.1f, z}, {10, .14f, 1.6});
            if (j % 2 == 0) beam({x, 18, z}, {18, 18, z}, .081, .09);
        } else if (j == 4 || j == 5) {
            box({-4, 18.1f, z}, {13, .15, 1.6});
            box({14, 18.1f, z}, {2.24, .15, 1.6});
            box({20, 18.1f, z}, {1.5, .15, 1.6});
            for (float k : {9.6f, 10.4f, 16.87f, 17.66f})
                box({k, 18, z}, {.14, .1, 1.6});
        } else
            box({0, 18.1f, z}, {21, .15, 1.6});
    }
    for (int i = 0; i < 9; i++) {
        float x = i * 4.78f - 18.4f;
        paint(STEEL);
        box({x, 17.9, 32}, {.21, .26, 27});
    }
    for (int i = 0; i < 12; i++)
        cabinet({i * 3.2f - 18, 0, 53}, roll(9, 17), .1, 0);
    truss({-17, 9, 41}, {17, 9, 41}, 1.5);
    for (int i = 0; i < 16; i++) {
        float x = roll(-15, 15);
        V3 p = {x, 17.1f, 39.4f};
        garland(p, roll(3, 6));
        paint(DARK);
        wire({x - 6, 17, 36}, {x, 9, 37}, {x + 4, 11, 38}, {x + 13, 17, 41}, roll(.018, .087));
    }
}
