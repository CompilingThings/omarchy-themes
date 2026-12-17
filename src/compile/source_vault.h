// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Trussed servicing tracks below the flight path. Carriages use a row of
// pickups on the upper rail, leaving the lower beam free for the galleries.
static void track(V3 a, V3 b, float size, int n, int cabins) {
    Rng r{hsh(n)};
    V3 u = norm(b - a), w = norm(cross(u, Y)), v = cross(w, u);
    float step = len(b - a) / (n * size);
    auto P = [&](float x, float y, float z = 0) { return a + (u * x + v * y + w * z) * size; };
    auto B = [&](float x, float y, float z, float l, float h, float r, V3 c) {
        plate(c);
        cube(P(x, y, z), v3(l, h, r) * size, u, v, w);
    };
    float span = n * step;
    B(.5f * span, -1.1f, 0, .5f * span, .41f, 1.4f, ink);
    B(.5f * span, 1.3f, 0, .5f * span, .28f, 1.7f, steel * .57f);
    for (float s : {-1.f, 1.f}) {
        plate(steel);
        cyl(P(0, 1.84f, s), P(span, 1.84f, s), .2f * size);
        cyl(P(0, -1.51f, s), P(span, -1.51f, s), .31f * size);
        line(P(0, 1.53f, s * 1.74f), P(span, 1.53f, s * 1.74f), .035f * size, heat * 1.13f);
        for (int i = 0; i < n; ++i) {
            float x = i * step;
            B(x, 0, s, .22f, 1.27f, .21f, steel * .65f);
            plate(steel * .34f);
            beam(P(x, -1, s), P(x + step * .5f, 1, s), .14f * size, .14f * size);
            beam(P(x + step * .5f, 1, s), P(x + step, -1, s), .14f * size, .14f * size);
            if (i % 4 != 2) {
                B(x, 1.01f, s * 1.13f, .74f, .52f, .64f, i % 4 == 0 ? brass * .52f : steel);
                line(P(x - .44f, 1.16f, s * 1.83f), P(x + .44f, 1.16f, s * 1.83f), .08f * size, aqua * 1.66f);
            }
        }
    }
    for (int i = 0; i < n; i++) {
        float x = i * step;
        B(x, -1.21f, 0, .52f, .6f, 1.58f, steel * .56f);
        B(x, 1.32f, 0, .29f, .48f, 1.8f, zinc * .53f);
        B(x, -.66f, 0, .33f, .81f, 1.45f, ink);
        if (i % 5 == 1) {
            for (int k = 0; k < 3; k++) {
                cable(P(x, -1.5f), P(x + step * 5, -1.5f), -v * ((6 + 4 * r.f() + k * 5) * size), .073f * size,
                      steel * .53f);
            }
            dotlamp(P(x, -1.71f, -1.44f), .16f * size, RED * 4);
        }
    }
    for (int i = 0; i < cabins; i++) {
        float x = span * .488f + i * 11.34f;
        B(x, 2.6f, 0, 5.2f, .64f, 1.41f, steel);
        B(x, 3.9f, 0, 5.1f, .74f, 1.16f, ink);
        B(x, 4.82f, 0, 5.3f, .31f, 1.31f, zinc);
        for (int k = 0; k < 11; k++) {
            float u = x - 4.58f + .91f * k;
            B(u, 4.02f, 0, .16f, .87f, 1.31f, steel);
            if (r.f() > .12f) {
                glow(mix(ORANGE, CYAN, r.f()) * (.22f + r.f() * 1.82f));
                cube(P(u + .38f, 3.91f, -1.17f), v3(.26f, .36f, .095f) * size, norm(b - a), v, w);
            }
            B(u, 5.1f, .47f, .22f, .16f + r.f() * .44f, .45f, steel);
        }
        line(P(x + 4.6f, 2.4f, -1.48f), P(x - 4.6f, 2.4f, -1.48f), .061f * size, heat * 2);
        dotlamp(P(x + 5.13f, 3.8f, -.96f), .18f * size, heat * 3);
    }
}
static void galleries() {
    track(pixel(.427f, .737f, 194), pixel(.904f, .915f, 194), 1.34f, 31, 4);
    track(pixel(.475f, .642f, 291), pixel(.893f, .774f, 291), 1.16f, 43, 3);
    track(pixel(.436f, .974f, 152), pixel(.918f, 1.063f, 152), 1.18f, 26, 0);
    // Small traveller platforms jut out beyond the lettering at intervals.
    for (size_t i = 0; i < walls.size(); ++i) {
        auto &s = walls[i];
        float k = i < 4 ? 1.f : -1.f;
        Rng r{hsh(i * 11 + 650)};
        for (float y = -s.h + 5; y < s.h; y += 16 + r.f() * 20) {
            V3 p = s.point(k * s.w, y, 2);
            auto P = [&](float x, float h, float z) { return p + s.u * x + s.v * h + s.n * z; };
            float l = 1.84f + r.f() * 3.81f;
            plate(steel);
            cube(P(0, 0, l * .5f), {2, .54f, l * .5f}, s.u, s.v, s.n);
            for (float x : {-1.46f, 1.46f}) {
                plate(steel * .54f);
                beam(P(x, -3.9f, 0), P(x, 0, l), .21f, .28f);
                beam(P(x, -.44f, 0), P(x, -.44f, l), .19f, .19f);
                plate(zinc * .71f);
                cyl(P(x, 1.42f, 0), P(x, 1.42f, l), .058f);
                cyl(P(x, 2, 0), P(x, 2, l), .068f);
                for (int j = 0; j <= 6; j++) {
                    float f = l * j / 6;
                    cyl(P(x, .43f, f), P(x, 2, f), .049f);
                }
                dotlamp(P(x, 2, l), .14f, RED * 2);
            }
            for (int j = 0; j < 4; j++) {
                plate(j == 1 ? brass : steel * .53f);
                cube(P(j - .5f, .08f, l), {.42f, .48f, .32f}, s.u, s.v, s.n);
            }
            line(P(-1.47f, .61f, l + .11f), P(1.47f, .61f, l + .11f), .066f, aqua * 1.54f);
            lamp(P(0, 1.14f, l), ORANGE * 11, -s.v, -.3f, .69f);
            if (r.f() < .5f) {
                for (int j = 0; j < 3; j++)
                    cable(P(.21f * j, -.4f, l), P(.25f * j, -9.1f, .64f), s.n * (2 + r.f() * 3), .073f, ink);
            }
        }
    }
}

// Counterweights, cable drums and a narrow strip of work lights punctuate
// the nearer rack uprights.
static void lift(const Sheet &s, float side, float y) {
    V3 u = s.u * side, v = s.v, n = s.n;
    V3 o = s.point(s.w * side, y, 3.3f);
    auto P = [&](float x, float y, float z) { return o + u * x + v * y + n * z; };
    auto B = [&](float x, float y, float z, float l, float h, float w, V3 col) {
        plate(col);
        cube(P(x, y, z), {l, h, w}, u, v, n);
    };
    B(0, 0, .64f, 2.1f, 5.8f, 1.45f, ink);
    B(.2f, .5f, 2.05f, 1.92f, 2.94f, .48f, steel);
    B(-.1f, 3.09f, 1.2f, 2.14f, .84f, 1.66f, brass);
    for (int i = 0; i < 8; ++i) {
        float h = i * .46f - 1.72f;
        B(.3f, h, 2.62f, 1.29f, .18f, .43f, steel * .58f);
        if (i % 5)
            line(P(-1, h, 3.05f), P(.21f, h, 3.05f), .052f, aqua * 1.8f);
    }
    for (float k : {-1.f, 1.f}) {
        B(0, 4.91f * k, 1.44f, 2.6f, .64f, 1.68f, steel);
        B(-.36f, 5.68f * k, 1.33f, 1.33f, .34f, 1.31f, zinc);
        plate(brass);
        cyl(P(-2.52f, k * 4.91f, 1.34f), P(2.52f, k * 4.91f, 1.34f), 1.3f);
        plate(ink);
        cyl(P(-2.73f, k * 4.91f, 1.34f), P(2.73f, k * 4.91f, 1.34f), .91f);
        for (float m : {-1.f, 1.f}) {
            dotlamp(P(m * 2.8f, k * 4.91f, 1.34f), .23f, hot * 3);
            plate(steel);
            for (int j = 0; j < 13; j++) {
                float t = j * PI * 2 / 13;
                V3 d = (v * sinf(t) + n * cosf(t)) * .72f;
                cyl(P(m * 2.73f, k * 4.91f, 1.34f) + d, P(m * 2.85f, k * 4.91f, 1.34f) + d, .069f);
            }
        }
        plate(zinc * .81f);
        cyl(P(k * 1.71f, -93, 2.81f), P(k * 1.71f, 93, 2.81f), .18f);
        for (int j = 0; j < 3; j++) {
            plate(steel * .51f);
            float h = 1.89f + j * .21f;
            cyl(P(k * h, -93, 2.92f), P(k * h, 93, 2.92f), .082f);
            cable(P(k * h, 4, 3.14f), P(k * h, 11, 1.31f), n * (3.f + 3.34f * j), .063f, steel);
        }
        line(P(k * 1.37f, 2.75f, 2.78f), P(k * 1.37f, -2.38f, 2.78f), .091f, heat * 2);
        lamp(P(k * 1.95f, 1.22f, 4.36f), heat * 15);
    }
}
