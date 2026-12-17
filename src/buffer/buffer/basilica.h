// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

// The nave sits behind the tower. Several bays have lost their roof.
static void church() {
    auto &g = oldTown;
    V3 stone = shale * .096f, dark = soot * .017f, lit = rust * .44f;
    Rng r{4434};
    for (int side : {-1, 1}) {
        float start = side < 0 ? 655 : 693;
        int bays = side < 0 ? 5 : 3;
        auto pt = [&](float x, float z) { return P{start + side * x, 375 - x * .138f - z}; };
        auto panel = [&](float x, float z, float w, float h, V3 c) {
            g.mark(pt(x, z), {w * side, -w * .138f}, {0, -h}, c);
        };
        panel(0, 0, 23 * bays, 59, stone);
        panel(0, 0, 23 * bays, 17, dark);
        for (int i = 0; i < bays; i++) {
            float x = i * 23;
            panel(x, 17, 23, 2, lit);
            panel(x, 53, 23, 3, dark);
            panel(x, 56, 23, 3, lit);
            float z = 87 + (i == bays - 1 ? -3 : 0);
            P a = pt(x, 59), b = pt(x + 23, 59), p = pt(x - 14, z), q = pt(x + 9, z - 3 * r.f());
            g.quad(a, b, q, p, dark);
            if (i != bays - 2 || (side > 0 && i == 1)) {
                for (int k = 0; k < 15; ++k) {
                    float f = k / 15.f;
                    P l = lerp(a, p, f), right = lerp(b, q, f);
                    g.line(l, right, 1.4f, shale * (.065f + r.f() * .102f));
                }
                g.line(p, q, 1.31f, gold * .78f);
            } else {
                for (int k = 0; k < 5; k++) {
                    float f = k * .226f;
                    g.line(lerp(a, b, f), lerp(lerp(a, b, f), lerp(p, q, f), r.f()), 1.26f, lit);
                    if (k % 2 == 0)
                        g.line(lerp(p, q, f), lerp(lerp(a, b, f), lerp(p, q, f), .62f), .94f, stone);
                }
            }
            for (int j = 0; j < 3; j++) {
                float u = x + j * 5 + 5.5f;
                panel(u, 24, 4, 18, dark);
                g.tri(pt(u, 42), pt(u + 4, 42), pt(u + 2, 47), dark);
                panel(u + .35f, 25, .52f, 17, lit);
                panel(u + 2, 25, .37f, 17, stone);
                for (int h = 0; h < 4; h++)
                    panel(u, 26 + h * 3.6f, 4, .44f, stone);
            }
            panel(x, 6, 4, 46, dark);
            panel(x, 4, 1, 48, lit);
            panel(x, 52, 4, 1, gold * .54f);
            g.quad(pt(x - 2, 0), pt(x + 5, 0), pt(x + 3, 36), pt(x, 37), shale * .047f);
            g.line(pt(x - 2, 0), pt(x, 37), .84f, lit);
            if (i == bays - 1) {
                float u = x + 21;
                panel(u - 1, -2, 6, 69, stone);
                panel(u - 1, 0, 1, 66, lit);
                panel(u + 3, 0, 2, 66, dark);
                panel(u - 1, 62, 6, 2, brass * .44f);
                g.tri(pt(u - 2, 66), pt(u + 6, 66), pt(u + 2, 83), dark);
                g.line(pt(u - 2, 66), pt(u + 2, 83), 1.13f, gold * .48f);
            }
        }
    }
}

static void masonry() {
    auto &g = oldTown;
    Rng r{81};
    for (int i = 0; i < 2; i++) {
        float x = 623 + i * 65;
        g.quad({x - 9, 382}, {x + 9, 382}, {x + 6, 323}, {x, 323}, shale * .064f);
        g.line({x - 9, 382}, {x, 323}, 1.6f, rust * .39f);
        for (int j = 0; j < 4; j++) {
            float a = x - 9 + j * 2.23f, y = 378 - j * 14;
            g.box(a - 1, y, 18 - 2 * j, 3, night);
            g.box(a - 1, y, 18 - 2 * j, 1, rust * .35f);
        }
    }
    for (int j = 0; j < 5; j++) {
        g.box(628 - 5 * j, 373 + j * 2, 54 + 10 * j, 2.3f, shale * (.078f - .011f * j));
        g.box(628 - 5 * j, 373 + j * 2, 54 + 10 * j, .44f, ice * (.19f + .25f * r.f()));
    }
    for (int i = 0; i < 220; i++) {
        float x = 520 + 258 * r.f(), y = 386 - .36f * std::max(0.f, fabsf(x - 654) - 78) + 9 * r.f();
        float b = .3f + 2.8f * sq(r.f());
        if (x > 623 && x < 702 && r.f() > .16f)
            continue;
        g.quad({x - b, y}, {x - .56f * b, y - 1.42f * b}, {x + b, y - b}, {x + 1.3f * b, y},
               shale * (.018f + .081f * r.f()));
        g.line({x - .56f * b, y - 1.42f * b}, {x + b, y - b}, .38f, ice * .26f);
    }
    g.glow({669, 381}, 112, 39, ice * .22f);
}
