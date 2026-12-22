// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace dawn {
// Disused landing on the near side of the harbour. The anchor chain
// slackens between posts. Brass and glass look back into the dawn.
void landing() {
    V3 foot = quay(733, 94), along = norm(v3(.74, 0, 1)), across = cross(along, UP);
    auto at = [&](float a, float h, float b = 0.f) { return foot + a * along + h * UP + b * across; };
    auto plate = [&](float a, float h, float b, float x, float y, float z) {
        boxF(at(a, h, b), v3(x, y, z), along, UP, across);
    };
    const V3 copper = ORANGE * v3(.67, .5, .33);
    pen(M_STONE, slate * .47);
    plate(28, .6, -5.6, 28, 1.75, 5.6);
    pen(M_PANEL, slate * .82, .16, .21);
    penEmis = mix(rose, teal, .42f) * .014f;
    plate(28, 2.47, -5.5, 28.24, .26, 5.91);
    for (float h : {.75f, 1.5f, 2.13f}) {
        pen(M_PLAIN, h > 2 ? copper : slate, .17, .31);
        penEmis = mix(rose, peach, .75f) * (h > 2 ? .15f : .032f);
        plate(28, h, .064, 28.04, .05, .08);
    }
    for (int j = 0; j < 15; j++) {
        float a = j * 3.85f;
        V3 root = at(a, 0, .16);
        pen(M_PLAIN, glass * .6f);
        cyl(root, root + UP * 2.57, .38);
        for (float h : {.46f, 1.76f}) {
            pen(M_PANEL, slate * .86f, .12f, .24f);
            cyl(root + UP * h, root + UP * (h + .19f), .407f);
            penEmis = mix(teal, peach, .41f) * .081f;
            cyl(root + UP * (h + .16f), root + UP * (h + .21f), .411f);
        }
        pen(M_TANK, slate * .92, .21);
        cyl(root + UP * 1.9, root + UP * 2.76, .42);
        cyl(root + UP * 2.74, root + UP * 3.99, .103);
        pen(M_PANEL, copper, .26);
        penEmis = peach * .13f;
        for (float h : {2.79f, 3.36f, 3.95f})
            cyl(root + UP * h, root + UP * (h + .107), .156);
        if (j < 14) {
            penEmis = peach * (.031f + .057f * h1(j * 7));
            swag(root + UP * 3.98, root + UP * 3.98 + along * 3.85, .35, .036, 25);
            swag(root + UP * 3.41, root + UP * 3.41 + along * 3.85, .41, .025, 24);
        }
        if (j % 3 == 1) {
            pen(M_PANEL, slate * .71f);
            V3 p = at(a, 2.57, -2.3);
            cyl(p, p + UP * .81, .29);
            cyl(p + UP * .76, p + UP * .85, .41);
            penEmis = peach * .15f;
            ring(p + UP * .84, UP, .41, .023f, 44);
            pen(M_PLAIN, copper * .39f);
            for (float h : {.31f, .39f, .47f})
                ring(p + UP * h, UP, .32, .046f, 32);
        }
        if (j % 6 == 0) {
            // One light is burning again.
            V3 p = at(a + .39f, 2.72f, -.68f);
            pen(M_TANK, slate * .74f, .08f);
            cyl(p, p + UP * 2.74, .19);
            for (float y : {0.f, .38f, 1.94f, 2.32f})
                cyl(p + UP * y, p + UP * (y + .13f), .26);
            pen(M_PANEL, copper, .19);
            penEmis = peach * .067f;
            cyl(p, p + UP * .17, .44);
            cyl(p + UP * 2.4, p + UP * 2.62, .4);
            cyl(p + UP * 3.47, p + UP * 3.62, .49);
            dome(p + UP * 3.6f, v3(.44f, .31f, .44f));
            sph(p + UP * 3.95f, .082f);
            pen(M_PLAIN, glass * .57);
            for (int k = 0; k < 6; ++k) {
                V3 q = p + v3(cosf(k * PI / 3), 0, sinf(k * PI / 3)) * .365f;
                cyl(q + UP * 2.53f, q + UP * 3.55f, .025f);
            }
            if (!j)
                glow(mix(peach, FG, .21) * 8.7f);
            else
                pen(M_PLAIN, glass * 1.43f, .21f, .059f);
            cyl(p + UP * 2.6f, p + UP * 3.51f, .321f);
            if (!j)
                lamp(p + UP * 2.95f + across * .51f, peach * 14.5f);
        }
    }
}
void gulls() {
    Rng r{1794};
    auto wing = [&](V3 a, V3 b, V3 c) {
        Prim p = ::base();
        p.type = TRI;
        p.c = a;
        p.U = b - a;
        p.Vv = c - a;
        p.Wv = norm(cross(p.U, p.Vv));
        prims.push_back(p);
    };
    pen(M_PLAIN, slate);
    for (int i = 0; i < 17; ++i) {
        float t = r.f(), x = 69 + 241 * t;
        V3 p = at(x, 182 + sinf(5 * t) * 24 + 31 * dust(r), 239);
        float roll = dust(r) * .49f, rise = .38f * dust(r), w = .78f + 2.14f * sq(r.f());
        V3 axis = norm(X + UP * roll);
        ell(p, v3(.14, .084, .29) * w);
        for (int k : {-1, 1}) {
            V3 knuckle = p + axis * (w * .56 * k) + UP * (w * (rise + .19));
            V3 tip = p + axis * (w * k) + UP * (w * (rise + .02f));
            V3 quill = UP * (.105f * w);
            wing(p, knuckle, knuckle - quill);
            wing(p, p - quill, knuckle - quill);
            wing(knuckle, knuckle - quill, tip);
        }
    }
}
} // namespace dawn
