// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "kit.h"

namespace ferry {
// Ship coordinates in metres. The origin is amidships at the waterline.
static void boat(V3 c, float yaw, float scale) {
    const V3 fore = v3(cosf(yaw), 0, sinf(yaw)), across = cross(fore, UP);
    const V3 navy = LBG * v3(.82f, 1.3f, 3.6f), glass = CYAN * v3(.14f, 1.39f, 1.35f),
             mint = GREEN * v3(.32f, 1.58f, .91f), steel = BLUE * v3(.35f, .54f, .73f),
             amber = ORANGE * v3(1.72f, .96f, .29f), ruby = RED * v3(1.4f, .36f, .2f);
    const V3 up = UP * scale;
    auto point = [&](float x, float y, float z = 0) { return c + (fore * x + UP * y + across * z) * scale; };
    auto block = [&](float x, float y, float z, float dx, float dy, float dz) {
        boxF(point(x, y, z), v3(dx, dy, dz) * (.5f * scale), fore, UP, across);
    };
    auto rod = [&](V3 a, V3 b, float r) { rcone(a, b, scale * r, scale * r); };
    auto shine = [](V3 col) {
        pen(M_GLOW, {});
        penEmis = col;
    };
    auto plate = [](V3 a, V3 b, V3 d, V3 e) {
        auto facet = [](V3 a, V3 b, V3 d) {
            Prim p = base();
            p.type = TRI;
            p.c = a;
            p.U = b - a;
            p.Vv = d - a;
            V3 n = cross(p.U, p.Vv);
            if (dot(n, n) < 1.e-12f)
                return;
            p.Wv = norm(n);
            p.seed = 491;
            prims.push_back(p);
        };
        facet(a, b, d);
        facet(a, d, e);
    };

    // Flared bow, a low cargo deck, and a nearly square transom.
    auto chine = [&](float u, float v, float side) {
        float aft = sq(sat((.18f - u) / .18f)), bow = sq(sat((u - .735f) / .265f));
        float x = u * 25 - 12.5f + (1 - v) * (.36f * aft - 2.05f * bow);
        float y = v * (2.2f + .21f * aft + .82f * bow) - .5f;
        float z = (3.45f - 1.15f * aft - 3.45f * bow) * (.84f + .16f * v);
        return point(x, y, side * z);
    };
    constexpr int n = 40;
    for (int i = 0; i < n; ++i) {
        float a = float(i) / n, b = float(i + 1) / n;
        pen(M_PLAIN, steel * .66f);
        plate(chine(a, 1, -1), chine(a, 1, 1), chine(b, 1, 1), chine(b, 1, -1));
        for (float side : {-1.f, 1.f}) {
            float cuts[] = {0, .37f, .75f, .84f, 1};
            for (int j = 0; j < 4; ++j) {
                float lo = cuts[j], hi = cuts[j + 1];
                pen(M_PLAIN, j == 0 ? ruby * .45f : j == 2 ? steel : navy);
                if (j == 2 && (i < 4 || i >= 29))
                    penEmis = glass * .7f;
                plate(chine(a, lo, side), chine(b, lo, side), chine(b, hi, side), chine(a, hi, side));
                if (i == 0 && side > 0)
                    plate(chine(0, lo, 1), chine(0, lo, -1), chine(0, hi, -1), chine(0, hi, 1));
            }
            V3 p = chine(a, 1, side), q = chine(b, 1, side);
            pen(M_PLAIN, navy * .38f);
            rod(p, q, .102f);
            pen(M_PLAIN, steel);
            if (i % 2 == 0)
                rod(p, p + up * .81f, .035f);
            for (float h : {.43f, .81f})
                rod(p + up * h, q + up * h, .025f);
            if (i % 4 == 0) {
                shine(i == 0 ? ruby * 3.7f : glass * 1.3f);
                sph(p + across * (side * scale * .084f), .099f * scale);
            }
        }
    }
    pen(M_PLAIN, steel);
    for (float h : {.43f, .81f})
        rod(chine(0, 1, -1) + up * h, chine(0, 1, 1) + up * h, .025f);
    rod(chine(1, 1, 0), chine(1, 1, 0) + up * .94f, .06f);
    shine(FG * 5);
    sph(chine(1, 1, 0) + up * .96f, .13f * scale);
    for (float side : {-1.f, 1.f}) {
        for (float x : {-9.f, -4.2f, 1.2f, 6.45f}) {
            V3 p = point(x, 1.81f, 3.49f * side);
            pen(M_PLAIN, navy * .24f);
            rod(p, p - up * 1.18f, .185f);
            pen(M_PLAIN, amber);
            rod(p - up * .30f, p - up * .36f, .20f);
        }
        pen(M_PLAIN, steel);
        for (float x : {-11.f, 9.45f}) {
            V3 p = point(x, 1.67f, 1.57f * side);
            cyl(p, p + up * .68f, .18f * scale);
            cyl(p + up * .67f, p + up * .74f, .25f * scale);
        }
    }

    // The platters mirror the skyline. Four uprights lock each stack in
    // its cradle. The hollow lids leave a bright rim around a dark inset.
    pen(M_PANEL, steel * .67f);
    block(2.3f, 1.82f, 0, 11.2f, .35f, 4.21f);
    for (int i = 0; i < 3; ++i) {
        float x = -1.32f + 3.63f * i;
        V3 light = mix(glass, mint, i == 1 ? .92f : .31f);
        auto disc = [&](float bot, float height, float r) {
            cyl(point(x, bot), point(x, bot + height), scale * r);
        };
        pen(M_PANEL, navy);
        disc(1.94f, .42f, 1.66f);
        disc(2.25f, 2.23f, 1.18f);
        for (int k = 0; k < 5; ++k) {
            float h = 2.35f + k * .42f;
            pen(M_PLAIN, steel * .38f);
            penEmis = light * .058f;
            disc(h, .22f, 1.51f);
            shine(light * (.93f + .39f * h2(i, k)));
            disc(h + .21f, .22f, 1.38f);
        }
        pen(M_PANEL, steel);
        disc(4.45f, .19f, 1.59f);
        pen(M_PLAIN, navy);
        disc(4.63f, .08f, 1.08f);
        shine(light * 1.63f);
        ring(point(x, 4.64f), UP, 1.29f * scale, .059f * scale, 24);
        for (float s : {-1.f, 1.f})
            for (float t : {-1.f, 1.f}) {
                pen(M_PLAIN, steel * .48f);
                block(x + s, 3.31f, t * 1.20f, .23f, 2.79f, .29f);
                shine(amber * 2.1f);
                block(x + s, 4.51f, t * 1.35f, .12f, .12f, .04f);
            }
    }

    // Pilot house with a wraparound gallery and amber-lit bridge.
    pen(M_PANEL, steel);
    block(-6.61f, 2.54f, 0, 5.94f, 1.84f, 4.68f);
    pen(M_PLAIN, navy);
    block(-6.58f, 3.53f, 0, 6.55f, .25f, 5.57f);
    block(-6.15f, 4.49f, 0, 4.74f, 1.79f, 4.28f);
    block(-6.15f, 5.43f, 0, 5.39f, .26f, 4.86f);
    for (float side : {-1.f, 1.f}) {
        for (int k = 0; k < 5; ++k) {
            shine(amber * (.67f + 1.37f * h2(17, k)));
            block(-7.91f + .88f * k, 4.72f, side * 2.14f, .73f, .89f, .09f);
            shine(amber * (.72f + .51f * h2(42, k)));
            block(-6.15f + 2.37f * side, 4.72f, .8f * (k - 2), .09f, .89f, .65f);
            pen(M_PLAIN, steel);
            rod(point(-9.63f + k * 1.51f, 3.59f, side * 2.69f),
                point(-9.63f + k * 1.51f, 4.25f, side * 2.69f), .035f);
            pen(M_PLAIN, navy);
            block(-8.88f, 2.29f + .17f * k, side * 2.34f, .83f, .10f, .07f);
        }
        pen(M_PLAIN, steel);
        rod(point(-9.63f, 4.25f, side * 2.69f), point(-3.59f, 4.25f, side * 2.69f), .035f);
        shine(amber * 1.61f);
        block(-6.58f, 3.51f, side * 2.80f, 6.34f, .072f, .07f);
        for (int k = 0; k < 3; ++k) {
            V3 p = point(-6.83f + 1.17f * k, 2.73f, side * 2.37f);
            pen(M_PLAIN, navy);
            ring(p, across, .26f * scale, .063f * scale, 12);
            shine(amber * 1.33f);
            cyl(p - across * (.05f * scale), p + across * (.05f * scale), .21f * scale);
        }
    }

    // Exhaust, radar, whip aerials and the short navigation mast.
    pen(M_PANEL, navy);
    rod(point(-9.05f, 3.69f), point(-9.66f, 5.37f), .41f);
    pen(M_PLAIN, amber);
    rod(point(-9.47f, 4.85f), point(-9.50f, 4.94f), .42f);
    pen(M_PLAIN, steel);
    cyl(point(-5.16f, 5.42f), point(-5.16f, 5.96f), .31f * scale);
    dome(point(-5.16f, 5.89f), v3(.44f, .54f, .44f) * scale);
    rcone(point(-7.21f, 5.51f), point(-7.21f, 9.14f), .13f * scale, .054f * scale);
    block(-7.21f, 7.75f, 0, .22f, .14f, 2.59f);
    block(-7.21f, 8.48f, 0, 1.91f, .13f, .21f);
    for (float s : {-1.f, 1.f}) {
        pen(M_PLAIN, steel);
        rod(point(-7.8f, 5.47f, s * 1.66f), point(-7.95f, 7.65f, s * 1.66f), .032f);
        swag(point(-7.21f, 8.42f), point(-11.91f, 1.9f, s * 1.45f), .28f * scale, .018f * scale);
        shine((s > 0 ? mint : ruby) * 3);
        sph(point(-7.21f, 7.86f, s * 1.19f), .113f * scale);
    }
    shine(ruby * 6);
    sph(point(-7.21f, 9.20f), .145f * scale);
}
} // namespace ferry
