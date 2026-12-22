// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
// Quayside express, from the traffic decks to the exchange.
namespace m {
void crossing(float x1, float x2, float near, float far, float h, int side) {
    auto path = [=](float t) {
        float z = mixf(near, far, t), x = mixf(x1, x2, t);
        return at(x, h + 3 * t * t, z);
    };
    for (int i = 0; i < 96; i++) {
        float t = i / 96.f;
        V3 a = path(t), b = path(t + 1 / 96.f), f = norm(b - a), right = norm(cross(f, UP));
        V3 edge = right * (side * 3.46);
        pen(WALL, ink * .62);
        beam(a - 1.07 * UP - f * .05, b - 1.07 * UP + f * .05, 1.0, 3.43);
        pen(M_PANEL, steel * .4);
        beam(a - .26 * UP - f * .07, b - .26 * UP + f * .07, .32, 3.65);
        for (int k = 0; k < 2; k++) {
            V3 q = edge * (k == 0 ? 1 : -1);
            neon((k == 0 ? jade : ice) * 1.27);
            beam(a + q * 1.014 - UP * .73, b + q * 1.014 - UP * .73, .115, .105);
            pen(M_PLAIN, steel * .47);
            for (float s : {.54f, 1.05f})
                beam(a + q + UP * s, b + q + UP * s, .047, .047);
            cyl(a + q, a + q + UP * 1.07, .09);
            if (i % 4 == 0) {
                cyl(a + q, a + q + UP * 2, .13);
                neon(gilt * 5.7);
                cyl(a + q + UP * 1.92, a + q + UP * 2.38, .22);
            }
        }
        if (i % 12 == 5) {
            pen(WALL, ink * .77);
            cyl(a - UP * a.y, a, 1.49);
            cyl(a - UP * a.y, a - UP * (a.y - 2), 2.55);
            for (int j : {-1, 1})
                beam(a - UP * 8, a + f * (j * 6) - UP * 1.6, .68f, .71f);
            neon(gilt * .86);
            cyl(a - UP * 5, a - UP * 4.67, 1.61);
        }
        if (i > 23 && i < 44) {
            pen(M_PANEL, steel * .42f);
            beam(a, b, 2.56, 1.86);
            pen(LINE, ink);
            beam(a + UP * 1.55, b + UP * 1.55, .55, 1.885);
            neon(gilt * 3);
            beam(a + UP * .57, b + UP * .57, .087, 1.91);
            if (i == 24) {
                for (int k : {-1, 1})
                    sph(a - f * .12 + UP + right * (1.2 * k), .34);
            }
        }
        for (int k : {-1, 1}) {
            V3 d = right * (k * 2.45f) + UP * .78;
            neon((k == 1 ? gilt : ice) * (1.1f + 2.0f * sq(sinf(t * 11))));
            beam(a + d, b + d, .11, .09);
        }
    }
    // A pair of leaning masts and two planes of fan stays.
    float t = .439f;
    V3 b = path(t), f = norm(path(t + .01) - b), right = norm(cross(f, UP)),
       p = b + UP * (side == 1 ? 39 : 56) + f * 8;
    for (int k : {-1, 1}) {
        V3 q = b + right * (4.4 * k);
        pen(WALL, ink * .57);
        cyl(q - UP * (b.y), q + UP * 4, 1.45);
        beam(q, p, 1.14, 1.0);
        neon(jade * .77);
        beam(q + Z * .94, p + Z * .94, .16, .18);
        for (int i = 0; i < 15; i++)
            for (int j : {-1, 1}) {
                float v = t + j * (.06 + i * .022f);
                V3 r = path(v) + right * (k * 3.53);
                V3 a = mix(q, p, .42 + i * .039);
                pen(M_PLAIN, steel * .49);
                penEmis = ice * .04;
                cyl(a, r, .137);
                if (i % 3 == 2) {
                    neon((i % 2 ? gilt : jade) * 1.17);
                    for (int l = 0; l < 18; l++)
                        sph(mix(a, r, l / 18.f), .186);
                }
            }
    }
    pen(M_PANEL, ink);
    cyl(p - UP * 4, p + UP * 4, 1.63);
    neon(gilt * 5);
    cyl(p + UP * 4, p + UP * 5.3, 1.12);
    // Bring the line into a terminal on piles, with a covered walkway
    // continuing towards shore.
    V3 end = path(1), land = at(x2 + side * 42, h + 2, side > 0 ? 606 : 795);
    V3 shore = norm(land - end), rail = norm(cross(shore, UP));
    pen(WALL, ink);
    beam(end - UP, land - UP, 1.16, 3.25);
    pen(LINE, steel * .33);
    beam(end + UP * 1.43, land + UP * 1.43, 1.31, 2.87);
    pen(M_PANEL, ink);
    beam(end + UP * 3, land + UP * 3, .45, 3.12);
    for (int i = 0; i <= 4; i++) {
        V3 b = mix(end, land, i * .25f);
        pen(WALL, steel * .38);
        cyl(b - UP * b.y, b, 1.64);
        neon(gilt * 1.74);
        cyl(b - UP * 3.52, b - UP * 3, 1.72);
        for (int k : {-1, 1}) {
            pen(WALL, ink);
            beam(b, b + rail * (3.22 * k) + UP * 3, .36, .6);
        }
    }
    pen(SLATS, ink);
    penPar = 2.6;
    cyl(end - UP * end.y, end, 10.9);
    pen(M_PANEL, steel * .29);
    cyl(end - UP * end.y, end - UP * (end.y - 3.25f), 11.68f);
    neon(gilt * .71f);
    cyl(end - UP * (end.y - 2.64f), end - UP * (end.y - 2.86f), 11.73f);
    pen(M_PANEL, steel * .36);
    cyl(end - UP * 2, end, 15.7);
    pen(PIN, ink);
    penPar = .53;
    cyl(end, end + UP * 6, 12.66);
    pen(M_PANEL, ink);
    cyl(end + UP * 6, end + UP * 7, 16.1);
    dome(end + UP * 7, v3(11.9, 6.8, 11.9));
    neon(gilt * 2.33);
    cyl(end + UP * 6.48, end + UP * 6.81, 16.26);
    cyl(end - UP * 1.66, end - UP * 1.38, 15.79);
    for (int i = 0; i < 24; i++) {
        float a = i * PI / 12;
        V3 b = end + v3(sinf(a), 0, cosf(a)) * 13.54;
        pen(WALL, ink);
        cyl(b, b + UP * 6, .28);
    }
}
} // namespace m
