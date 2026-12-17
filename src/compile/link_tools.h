// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Components around the frame have their own local tangent and normal.
// Slotted inspection panels mask the exposed cables and luminous strips.
static void galleries() {
    Section inner = section({-39, 1, 0, 14 * .945f, 23 * .945f});
    Section outer = section({-39, 1, 0, 14 * 1.207f, 23 * 1.207f});
    Rng g{546};
    for (int i = 0; i < 8; i++) {
        int j = (i + 1) % 8;
        V3 p = inner[i], q = inner[j], a = outer[i], b = outer[j];
        float span = len(q - p);
        V3 u = norm(q - p), n = cross(X, u);
        if (dot(n, a - p) < 0)
            n = -n;
        for (int k = 0; k < 4; k++) {
            float y = .18f + .211f * k;
            V3 left = mix(p, a, y), right = mix(q, b, y);
            plate(k == 1 ? brass : ink);
            cyl(left, right, .19f);
            if (k == 2)
                line(left - X * .19f, right - X * .19f, .051f, ORANGE * 2);
        }
        int total = int(span / 2);
        for (int k = 0; k < total; k++) {
            float v = (k + .5f) / total;
            V3 z = mix(p, q, v), m = mix(a, b, v), c = mix(z, m, .52f);
            float width = .485f * span / total;
            bool brace = (k % 4 == 0);
            plate(brace ? zinc * .78f : steel * .52f);
            cube(c - X * .28f, {.28f, width * 1.019f, brace ? 1.61f : 1.13f}, X, u, n);
            plate(ink);
            cube(c - X * .59f, {.18f, width, .81f}, X, u, n);
            if (brace) {
                plate(brass);
                cube(c - X * .7f, {.49f, .37f, 1.94f}, X, u, n);
                for (float h : {-1.f, 1.f}) {
                    V3 f = c - X * 1.19f + n * (1.53f * h);
                    plate(steel);
                    cyl(f, f - X * .14f, .24f);
                    dotlamp(f - X * .17f, .074f, heat * 4);
                }
            } else {
                V3 f = c - X * .82f;
                bool on = g.f() > .31f;
                for (int l = 0; l < 6; l++) {
                    V3 r = f + u * ((l - 2.5f) * width * .31f);
                    plate(steel);
                    cube(r, {.127f, .067f, .87f}, X, u, n);
                    if (on)
                        line(r - X * .13f - n * .36f, r - X * .13f + n * .55f, .036f,
                             (k % 5 ? aqua : hot) * 1.6f);
                }
            }
            for (int bay = 0; bay < 4; bay++) {
                V3 r = z + X * (bay * 6.93f + 4.98f);
                bool warm = g.f() > .69f;
                plate(warm ? brass * .61f : steel * .51f);
                cube(r + n * .16f, {3.19f, width, .25f}, X, u, n);
                plate(ink);
                cube(r, {2.79f, width * .69f, .18f}, X, u, n);
                for (int h = 0; h < 5; h++) {
                    V3 d = r + X * (h - 2) - n * .196f;
                    if (g.f() > .5f)
                        line(d - u * .28f, d + u * .28f, .048f, (warm ? ORANGE : CYAN) * 2.2f);
                }
                if (k % 4 == 1)
                    line(r - X * 2.87f - n * .234f, r + X * 2.87f - n * .234f, .072f, ORANGE * 2);
            }
        }
        for (int k = 0; k < total + 1; k++) {
            V3 center = mix(a, b, k / float(total));
            int count = 3 + int(g.f() * 4);
            float height = .37f + g.f() * 1.25f;
            for (int j = 0; j < count; j++) {
                float width = .46f + g.f();
                V3 base = center + X * (j * 3.45f + 4.64f);
                float h = (.8f + g.f()) * height;
                plate(j % 2 ? zinc : steel);
                cube(base, {1.58f, width, h}, X, u, n);
                plate(ink);
                cube(base + n * h, {1.51f, .58f * width, .16f}, X, u, n);
                if (j == 0 && k % 3)
                    line(base + n * h - X * 1.54f - u * .37f, base + n * h - X * 1.54f + u * .37f, .063f,
                         ORANGE * 3);
            }
        }
    }
}

static void pontoons() {
    for (float s : {-1.f, 1.f}) {
        V3 p = {-39, 0, s * 33};
        plate(steel);
        box(p + X * 3, {3, 8.82f, 2});
        for (float h : {-1.f, 1.f}) {
            for (int j = 0; j < 12; j++) {
                float k = j * .65f;
                V3 d = p - X * .53f + Y * (h * (k + .69f));
                plate(j % 7 == 0 ? brass : zinc * .57f);
                box(d, {.52f, .27f, 1.4f});
                plate(ink);
                box(d - X * .29f, {.32f, .13f, 1.33f});
                if (j % 4 > 0)
                    line(d - X * .62f - Z * .84f, d - X * .62f + Z * .84f, .064f, j % 6 ? aqua : hot * 3);
            }
            V3 g = p + Y * (h * 7) + Z * (s * 2);
            plate(ink);
            cyl(g + X * .13f, g + X * 28, 1.03f);
            plate(ink);
            cyl(g - X * .18f, g + X * .08f, .96f);
            plate(zinc);
            cyl(g - X * .29f, g - X * .15f, .74f);
            dotlamp(g - X * .30f, .31f, hot * 3.52f);
            for (int k = 0; k < 19; k++) {
                V3 a = g + X * (1.31f * k);
                plate(k % 4 ? steel : brass);
                cyl(a, a + X * .61f, 1.29f);
                dotlamp(a + Z * (s * 1.27f), .12f, ORANGE * 2.33f);
            }
            V3 top = {-30, 10 * h, 26 * s};
            if (h > 0) {
                mast(top, 6, .35f, hot * 4);
                mast(top + Z * (s * 1.69f), 3.23f, .28f, aqua * 3);
                cable(top + Y * 5, top + X * 17, -Y * 6, .074f, ink);
            }
        }
        plate(zinc);
        box(p - X, {1.48f, .67f, 3.02f});
        line(p - X * 2.51f - Z * 2.36f, p - X * 2.51f + Z * 2.36f, .114f, ORANGE * 4.5f);
    }
}

// Longitudinal plumbing on the inside of each engine pod. Saddles span
// the half-round channels carrying power to the guide lights.
static void manifold(V3 p, float s, float scale) {
    V3 outward = Z * s;
    auto P = [&](float x, float y, float z) { return p + (X * x + Y * y + outward * z) * scale; };
    plate(ink);
    box(P(10, 0, -7), v3(9, 3.15f, .6f) * scale);
    for (int i = 0; i < 10; i++) {
        float h = (i - 4.5f) * .54f;
        V3 a = P(1, h, -7.9f), b = P(19, h, -7.92f);
        plate(i % 3 ? steel : brass);
        cyl(a, b, .238f * scale);
        cyl(P(-.6f, h, -4.64f), a, .235f * scale);
        cyl(P(22, h, -5), b, .232f * scale);
        if (i % 3 == 0)
            line(a - outward * .24f * scale, b - outward * .24f * scale, .08f * scale,
                 (i == 0 ? hot : aqua) * 1.85f);
    }
    for (int k = 0; k < 6; k++) {
        V3 b = P(2.32f + k * 3.16f, 0, -7.92f);
        plate(k == 2 || k == 4 ? brass : zinc);
        box(b, v3(.4f, 3.33f, .47f) * scale);
        for (float h : {-1.f, 1.f}) {
            V3 d = b + Y * (2.9f * h * scale);
            plate(ink);
            cyl(d, d - outward * .61f * scale, .226f * scale);
            dotlamp(d - outward * .61f * scale, .084f * scale, hot * 2);
        }
    }
    for (float h : {-1.f, 1.f}) {
        V3 b = P(2, 6.28f * h, -6);
        plate(ink);
        box(b + X * (8 * scale), v3(9, 1.15f, 1.41f) * scale);
        for (int i = 0; i < 13; i++) {
            V3 a = b + X * ((1.27f * i - .65f) * scale);
            plate(i < 3 ? brass : steel);
            box(a, v3(.49f, 1.43f, 1.58f) * scale);
            if (i % 3)
                line(a - outward * 1.59f * scale - Y * .65f * scale,
                     a - outward * 1.59f * scale + Y * .65f * scale, .066f * scale, aqua * 2);
        }
        for (int i = 0; i < 5; i++) {
            V3 a = P(4 * i + .28f, h * 8.12f, -5.2f);
            plate(zinc);
            box(a, v3(1.86f, .61f, .51f) * scale);
            plate(ink);
            box(a - outward * .41f * scale, v3(1.65f, .42f, .22f) * scale);
            for (int j = 0; j < 5; j++) {
                V3 z = a - outward * .67f * scale + X * ((j - 2) * .64f * scale);
                line(z - Y * .14f * scale, z + Y * .14f * scale, .074f * scale, (i % 2 ? CYAN : ORANGE) * 1.21f);
            }
        }
    }
}

static void bridgework() {
    lamp({73, 20, 9}, CYAN * 1482);
    // A steel collar along the far joining face.
    for (int i = 0; i < 32; i++) {
        float a = PI * i / 16;
        V3 u = arc(a), v = cross(X, u), p = {83, 1, 0};
        V3 b = p + u * 9.47f;
        plate(i % 6 ? steel : zinc);
        cube(b, {.72f, .84f, .69f}, X, u, v);
        line(b - X * .74f + u * .51f, b - X * .74f - u * .53f, .089f, i % 3 ? aqua : hot * 3);
    }
    for (float s : {-1.f, 1.f}) {
        for (int k = 0; k < 6; k++) {
            V3 p = {82.4f, 5.42f - 1.96f * k, 14 * s};
            plate(k == 0 ? brass : steel);
            box(p, {.6f, .85f, 3.18f});
            plate(ink);
            box(p - X * .47f, {.37f, .47f, 2.81f});
            for (int i = 0; i < 7; i++) {
                V3 z = p - X * .86f + Z * (.72f * (i - 3));
                line(z - Y * .17f, z + Y * .17f, .108f, k % 4 ? CYAN * 2.23f : ORANGE * 2);
            }
        }
        // The header overlaps the deck and the adjacent side gallery.
        V3 joint = {83.69f, 5.46f, 18.8f * s};
        plate(steel);
        box(joint, {.45f, 4.69f, 2.76f});
        plate(ink);
        box(joint - X * .48f, {.24f, 4.33f, 2.21f});
        for (int k = 0; k < 9; k++) {
            V3 rib = joint - X * .83f + Y * ((k - 4) * .91f);
            plate(k > 6 ? brass : zinc * .67f);
            box(rib, {.34f, .39f, 1.75f});
            if (k % 3)
                line(rib - X * .35f - Z * 1.37f, rib - X * .35f + Z * 1.37f, .085f, CYAN * 1.63f);
        }
        V3 p = {83, 14, 6 * s};
        plate(steel);
        box(p, {1.33f, 1.62f, 2});
        line(p - X * 1.39f + Z * 1.61f, p - X * 1.39f - Z * 1.61f, .14f, aqua * 2);
    }
}
