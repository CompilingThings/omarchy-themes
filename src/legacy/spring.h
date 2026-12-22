// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// A glint in the wake of every drop falling from the canopy.
static V3 eddies[] = {{.87, 0, 7.6f}, {-.7f, 0, 8.9f}, {1.84f, 0, 10.8f}, {.5, 0, 14}};
static void ground_surf(V3 p, float dist, Surf &s) {
    float u = p.x * 2.4f, v = p.z * 6.f;
    float k = fbm2(u * .31f, v * .14f, 4);
    float h = fbm2(u + k * 4, v, 4) - .47f, g = fbm2(10 + u * 1.35, v * 1.02, 3) - .43f;
    V3 n = {h * .03f, 1, g * .035f + .003f * sinf(v + 9 * k)};
    for (auto c : eddies) {
        V3 d = p - c;
        float r = len(d) + .005f;
        float phi = (r + .018f * k) * 36;
        float a = .018f * sm(1.16, .44, r) * sm(.05, .28, r) * (sinf(phi) + .5f * sinf(phi * .58f));
        n += d * (a / r);
    }
    s.n = norm(n);
    s.alb = GREEN * v3(.06, .24, .41);
    s.refl = .52;
    s.rough = .017;
}

static void stream() {
    seeds.s = 803;
    for (int i = 0; i < 45; i++) {
        float z = roll(5.9, 20);
        float x = roll(-2.4, 2.4);
        if (fabsf(x) < .94 && i % 3 != 0) continue;
        float size = roll(.07, .23);
        V3 c = {x, .006, z}, u = radial(roll(0, 7));
        V3 clr = roll() < .54 ? ORANGE : CYAN;
        leaf(c, c + u * size, size * .24, clr * .95);
        prims.back().emis = clr * .27;
        paint(BRASS);
        rcone(c, c + u * (size * .83f), .004, .002);
    }
    for (int side : {-1, 1}) {
        for (int i = 0; i < 40; i++) {
            V3 q = {side * roll(2.25, 3.54), -.11f, roll(6, 17)};
            pen(STONE, DARK);
            ell(q, v3(1, .62, 1.17) * roll(.18, .55), roll(0, 6.3));
        }
    }
}
static void flower(V3 root, float size) {
    V3 b = root + UP * size + radial(roll(0, 6.3)) * size * .35f;
    pen(LEAF, MOSS);
    wire(root, root + UP * size * .5f, b - UP * size * .35f, b, .006);
    for (int j = 0; j < 6; j++) {
        V3 u = radial(PI * j / 3);
        V3 c = b + (u * roll(.061, .086) + UP * roll(.043, .084) + jitter(.018f)) * size;
        leaf(b, c, .026f * size, SUN);
        prims.back().emis = AMBER * roll(.24, 1.4);
    }
    lit(SUN, 4);
    sph(b + UP * .024f, .026f * size);
}
static void grasses() {
    seeds.s = 606;
    for (int i = 0; i < 61; i++) {
        V3 p = {float(i % 2 ? 1 : -1) * roll(2.8, 5.6), .22f, roll(5.45, 14)};
        for (int j = 0; j < 29; j++) {
            V3 q = p + jitter(.19f);
            V3 v = radial(roll(0, 7)) * roll(.23, .78) + UP * roll(.49, 1.12);
            leaf(q, q + v, roll(.015, .05), MOSS * roll(.78, 1.82), radial(roll(0, 7)));
        }
        if (i % 3 != 1 || p.x < 0) continue;
        for (int k = 0; k < 6; k++) {
            V3 q = p + jitter(.13);
            flower(q, roll(.66, 1.28));
        }
    }
}

// Optical fibres threaded through the roots, running on under the catwalks.
static void lines() {
    seeds.s = 188;
    for (int j = 0; j < 19; j++) {
        float h = roll(3.7, 6.2), cz = roll(26.3, 28.2);
        V3 p0 = {1.55, h, cz}, p1 = {4, roll(1.48, 5.11), cz}, p2 = {9, roll(1.74, 4.6), cz + 1},
           p3 = {12, roll(6, 10), cz};
        if (j % 5 == 0)
            lit(j % 2 ? JADE : AMBER, 1.8);
        else
            paint(DARK);
        wire(p0, p1, p2, p3, roll(.022, .049), 40);
    }
    for (int k = 0; k < 5; k++) {
        float t = k * .16f;
        wood({{-6.55f, 1.6f + t, 22},
              {-7.14f + t, 2.29f, 20},
              {-8.15f, 2.15f, 15},
              {-9.06f - t, 3.6f + t, 14.26f},
              {-10.27f, 5.2f + t, 15.5f},
              {-9.8f, 6.61f + t, 16.68f},
              {-8.72f, 7.46f, 17.3f}},
             {.22, .25, .21, .17, .13, .102, .05}, 2, k % 3 ? AMBER : JADE);
    }
    for (int j = 0; j < 8; j++) {
        float t = j * .071f;
        V3 p0 = {14, 7 + t, 23}, p1 = {9, 6.2f + t, 23}, p2 = {7.34f, 1.3f + t, 15},
           p3 = {6.78f, 1.7f + t, 13};
        if (j % 3 == 0)
            lit(AMBER, 2.2);
        else
            paint(DARK);
        wire(p0, p1, p2, p3, .038, 22);
    }
}
