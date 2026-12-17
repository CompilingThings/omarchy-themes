// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "harbour.h"

namespace gates {
using namespace port;

// A low wooden pilot boat, riding high at the bow. Local x runs forward
// along the keel, local z from port to starboard.
static const V3 stern = bank(351, 103), course = norm(v3(1, 0, -.41f)), across = cross(course, UP);
static V3 boat(float x, float y, float z = 0) { return stern + course * x + UP * y + across * z; }
static void plank(V3 a, V3 b, V3 c, V3 d) {
    auto tri = [](V3 origin, V3 q, V3 r) {
        Prim t = base();
        t.type = TRI;
        t.c = origin;
        t.U = q - origin;
        t.Vv = r - origin;
        V3 n = cross(t.U, t.Vv);
        if (len(n) < .00001f)
            return;
        t.Wv = norm(n);
        t.seed = 168;
        prims.push_back(t);
    };
    tri(a, b, c);
    tri(a, c, d);
}
static void pilot() {
    auto bow = [&](float t) { return 1.27f + .59f * sq(t) + .25f * sq(1 - t); };
    auto hull = [&](float u, float v, float side = 1.f) {
        float w = 1.52f * (1 - .61f * sq(sq(1 - u)) - powf(u, 4.8f));
        return boat(-.21f * v + (9 + 1.28f * v) * u, bow(u) * v - .19f, w * side * (.72f + .28f * v));
    };
    for (int i = 0; i < 48; ++i) {
        float u = i / 48.f, v = (i + 1) / 48.f;
        pen(M_PANEL, brass);
        plank(hull(u, 1), hull(v, 1), hull(v, 1, -1), hull(u, 1, -1));
        for (float side : {-1.f, 1.f}) {
            for (int j = 0; j < 8; ++j) {
                float a = j / 8.f, b = (j + 1) / 8.f;
                pen(M_PLAIN, j < 2 ? coral * .44f : slate * (j % 2 ? 1.55f : 1.29f));
                plank(hull(u, a, side), hull(v, a, side), hull(v, b, side), hull(u, b, side));
                if (i == 0 && side > 0)
                    plank(hull(u, a, 1), hull(u, a, -1), hull(u, b, -1), hull(u, b, 1));
            }
            V3 a = hull(u, 1, side), b = hull(v, 1, side);
            stripe(a, b, .042f, amber * 2.74f);
            pen(M_PLAIN, brass);
            cyl(a + UP * .62f, b + UP * .62f, .024f);
            if (i % 4 == 0)
                cyl(a, a + UP * .63f, .028f);
        }
    }
    pen(M_PLAIN, mix(MAGENTA, YELLOW, .26f));
    beam(boat(1.5f, 1.74f), boat(7.01f, 1.74f), .61f, 1.12f);
    beam(boat(3.93f, 2.85f), boat(6.94f, 2.85f), .78f, .99f);
    pen(M_PANEL, slate);
    beam(boat(1.15f, 2.34f), boat(7.16f, 2.34f), .088f, 1.29f);
    beam(boat(3.53f, 3.68f), boat(7.33f, 3.68f), .12f, 1.3f);
    for (int j = 0; j < 2; ++j) {
        for (int i = 0; i < (j ? 4 : 7); ++i) {
            float x = 1.75f + 2.32f * j + i * .71f, z = 1.133f - .136f * j;
            light(mix(ORANGE, YELLOW, h2(i, j)) * (2.53f + 3 * h2(j, i)));
            beam(boat(x, j ? 3.06f : 1.9f, z), boat(x + .59f, j ? 3.06f : 1.9f, z), j ? .43f : .29f, .033f);
        }
    }
    light(FG * 2.1f);
    for (float z : {-.53f, .36f})
        beam(boat(6.99f, 3.06f, z), boat(7.07f, 3.06f, z), .41f, .35f);
    pen(M_PANEL, metal);
    cyl(boat(2.5f, 2.42f), boat(2.1f, 4.32f), .46f);
    pen(M_PANEL, RED);
    cyl(boat(2.18f, 3.88f), boat(2.16f, 4.06f), .47f);
    pen(M_PLAIN, brass);
    rcone(boat(5, 3.75f), boat(5, 8.66f), .089f, .035f);
    for (float x : {4.13f, 6.58f})
        rcone(boat(x, 3.76f), boat(x, 5.55f), .043f, .019f);
    cyl(boat(3.39f, 6.83f), boat(6.68f, 6.83f), .045f);
    for (float x : {.24f, 9.87f}) {
        V3 a = boat(5, 8.35f), b = boat(x, 1.64f);
        pen(M_PLAIN, brass);
        swag(a, b, .73f, .019f);
        if (x < 1)
            for (int i = 1; i < 9; ++i) {
                float t = i / 9.f;
                pin(mix(a, b, t) - UP * (2.92f * t * (1 - t)), .056f, BYEL * 6);
            }
    }
    for (float x : {2.05f, 5.92f}) {
        pen(M_PLAIN, coral);
        ring(boat(x, 1.22f, 1.59f), across, .28f, .081f, 15);
    }
    // A pair of handrails and the bell on the wheelhouse roof.
    pen(M_PLAIN, brass);
    for (float x : {3.97f, 5.37f, 6.94f})
        cyl(boat(x, 2.44f, 1.17f), boat(x, 3.62f, 1.17f), .031f);
    cyl(boat(3.97f, 2.7f, 1.17f), boat(6.94f, 2.7f, 1.17f), .021f);
    cyl(boat(4, 3.78f), boat(4, 4.18f), .082f);
    dome(boat(4, 4.19f), {.23f, .27f, .23f});
    stripe(boat(3.57f, 3.72f, 1.32f), boat(7.33f, 3.72f, 1.32f), .053f, YELLOW * 4);
    pin(boat(5, 8.72f), .13f, RED * 9);
    pin(boat(6.67f, 6.83f), .18f, FG * 11);
    pin(boat(9.91f, 1.76f), .22f, BYEL * 11);
    pin(boat(.17f, 1.64f, 1.11f), .13f, coral * 8);
    lamp(boat(9.88f, 1.9f, .61f), amber * 23);
    lamp(boat(5.61f, 3.16f, 1.58f), amber * 17);
    lamp(boat(3.66f, 1.64f, 1.89f), amber * 13);
    lamp(boat(.16f, 1.64f, 1.46f), coral * 8);
}
} // namespace gates
