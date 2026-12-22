// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
static constexpr float LENS_SHIFT = 0.f;
static constexpr bool GROUND_PLANE = false;
#include "kit.h"
#include "radiance.h"

// The camera is below both cranes. The portal, the medallion and
// the two search lenses turn together to meet the arriving lights.
namespace ridge {
const V3 nightBlue = YELLOW * v3(.25f, .34f, .70f), midnight = CYAN * v3(.038f, .056f, .125f);
const V3 lavender = CYAN * v3(.99f, 1.08f, 2.1f), blue = MAGENTA * v3(.25f, .67f, 1.38f);
const V3 ice = GREEN * v3(.75f, 1.94f, 2.45f), rose = RED * v3(1.65f, .52f, .85f);
const V3 ember = RED * v3(1.82f, .72f, .31f), pearl = RED * v3(1.85f, 2.07f, 1.48f);
const V3 copper = RED * v3(.74f, .41f, .47f), brass = RED * v3(1.14f, 1.09f, .86f);
const V3 hub = {-78, 0, -335};
constexpr float F = 645;
V3 view(V3 d) {
    float k = F / dot(d, cam.fwd);
    return v3(480 + k * dot(d, cam.right), 270 - k * dot(d, cam.up), dot(d, cam.fwd));
}
float g(float x) {
    return expf(-x * x);
}
enum { ALLOY = M_USER, GLASS, GATE, ROCK, REED, SIGNAL };
void metal(V3 c) {
    pen(ALLOY, c, .085f, .39f);
}
void lit(V3 c) {
    pen(M_GLOW, {}, 0);
    penEmis = c;
}
void disc(V3 p, V3 n, float r, float a, float b) {
    cyl(p + n * a, p + n * b, r);
}
void wire(V3 a, V3 b, float sag, float r, int dots = 0) {
    metal(midnight);
    swag(a, b, sag, r, 32);
    for (int i = 0; i < dots; i++) {
        float t = (i + .5f) / dots;
        lit(i % 3 == 0 ? pearl * 2.8f : rose * 2.2f);
        sph(mix(a, b, t) - UP * (4 * sag * t * (1 - t)), r * 2.4f);
    }
}
V3 out(float a) {
    return X * sinf(a) + Z * cosf(a);
}
V3 level(float h) {
    return hub + UP * h;
}

// Two rings of inhabited rooms, with a service gallery below the lantern.
void gallery(float y, float r, float h, int bays) {
    V3 p = level(y);
    Rng rng{hsh(bays)};
    metal(midnight);
    disc(p, UP, r - .16f, -h * .5f, .5f * h);
    for (float k : {-.56f, .55f}) {
        metal(copper);
        disc(p, UP, r + 1.9f, k * h - .62f, k * h + .62f);
        metal(brass);
        disc(p, UP, r + 2.f, k * h - .14f, k * h + .14f);
    }
    metal(midnight);
    disc(p, UP, r + 3.6f, -h * .52f - 1.1f, -h * .52f);
    for (int i = 0; i < bays; i++) {
        float a = i * 2 * PI / bays;
        V3 front = out(a), across = cross(UP, front);
        float w = r * sinf(PI / bays);
        auto part = [&](float u, float v, float z, float hw, float hh, float hz) {
            boxF(p + across * (u * w) + UP * (v * h) + front * (r + z), v3(w * hw, h * hh, hz), across, UP,
                 front);
        };
        metal(i % 4 == 2 ? copper : nightBlue);
        part(0, 0, 0, 1, .51f, .27f);
        if (i % 9 && rng.f() < .86f) {
            V3 tone = rng.f() < .11f ? ice : mix(ember, pearl, rng.f() * .82f);
            lit(tone * (.5f + 3.6f * sq(rng.f())));
            part(0, 0, .29f, .86f, .34f, .12f);
            metal(midnight);
            part(0, .06f, .43f, .91f, .023f, .14f);
            part(0, 0, .45f, .054f, .41f, .14f);
            if (i % 3 != 1) {
                part(-.56f, 0, .45f, .049f, .41f, .14f);
                part(.56f, 0, .45f, .049f, .41f, .14f);
            }
            float curtain = rng.f() * .33f;
            metal(mix(midnight, copper, .24f));
            part(0, .36f - curtain * .5f, .58f, .89f, curtain * .5f, .11f);
        } else {
            metal(midnight);
            for (int j = 0; j < 5; j++)
                part(0, j * .156f - .31f, .36f, .74f, .038f, .11f);
        }
        metal(brass);
        part(.96f, 0, .45f, .067f, .49f, .32f);
        part(.97f, -.36f, 3.4f, .05f, .19f, .09f);
        metal(midnight);
        part(0, -.17f, 3.4f, 1.15f, .014f, .09f);
        part(.95f, -.53f, 3.f, .07f, .04f, .63f);
        if (i % 6 == 1) {
            lit(ember * 2);
            part(0, -.59f, 3.59f, .84f, .019f, .12f);
        }
    }
}
// Hemispherical plate roofs have standing seams and a copper rolled edge.
void roof(V3 p, float r, float h, int n) {
    metal(copper);
    dome(p, v3(r, h, r));
    for (int i = 0; i < n; i++) {
        float a = i * 2 * PI / n;
        V3 dir = out(a), side = cross(UP, dir);
        V3 prev{};
        for (int j = 0; j <= 28; j++) {
            float t = j * PI / 56;
            V3 q = p + dir * (r * cosf(t)) + UP * (h * sinf(t));
            if (j > 0) {
                metal(i % 3 ? midnight : brass);
                rcone(prev, q, .39f, .39f);
                if (i % 6 == 2 && j < 18) {
                    lit(ember * 2.8f);
                    rcone(prev + side * .65f, q + side * .65f, .26f, .26f);
                }
            }
            if (j % 3 == 0) {
                metal(brass);
                sph(q, .51f);
            }
            prev = q;
        }
    }
    metal(midnight);
    disc(p, UP, r, -1.34f, .21f);
    metal(brass);
    disc(p, UP, r + .1f, -.33f, .11f);
}
void mast(V3 p, float h, V3 hue) {
    metal(midnight);
    disc(p, UP, 1.32f, 0, h * .53f);
    disc(p, UP, .55f, h * .5f, h);
    metal(brass);
    disc(p, UP, 2.11f, 0, h * .22f);
    disc(p, UP, 1.34f, h * .81f, h * .86f);
    lit(hue);
    disc(p, UP, 1.48f, h * .46f, h * .5f);
    sph(p + UP * h, 1.35f);
}
// Paired search lenses under a broad hood. Both look down the road.
V3 beamSource;
void beacon() {
    gallery(124, 52, 8, 60);
    metal(midnight);
    disc(hub, UP, 44, 127, 161);
    metal(copper);
    disc(hub, UP, 46, 132, 159);
    pen(M_PANEL, nightBlue * .72f);
    penPar = 6;
    disc(hub, UP, 46.45f, 134, 156);
    metal(brass);
    for (int j = 0; j < 64; j++) {
        float a = j * 2 * PI / 64;
        V3 n = out(a);
        V3 p = level(131) + n * 46.6f;
        if (cosf(a - .38f) < .7f) {
            metal(brass);
            disc(p, UP, .52f, 0, 25);
            if (j % 4) {
                lit(mix(rose, pearl, h1(j)) * 2);
                disc(p + out(a + .045f) * 1.2f, UP, .48f, 4, 22);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        V3 n = out(.39f + (i - .5f) * .78f);
        V3 p = level(144) + n * 42.f;
        V3 gaze = norm(n - UP * .27f);
        V3 side = cross(UP, n), up = cross(gaze, side);
        metal(midnight);
        sph(p, 16.7f);
        disc(p, gaze, 16.65f, 2, 9);
        metal(copper);
        disc(p, gaze, 16.12f, 8.8f, 11);
        lit(rose * 2.4f);
        disc(p, gaze, 15.25f, 10.9f, 11.4f);
        metal(midnight);
        disc(p, gaze, 14.54f, 11, 12.36f);
        metal(brass);
        disc(p, gaze, 13.2f, 12, 13.2f);
        metal(midnight);
        disc(p, gaze, 12.59f, 13, 13.5f);
        for (int k = 0; k < 24; k++) {
            float a = k * PI / 12;
            V3 q = p + (side * cosf(a) + up * sinf(a)) * 13.86f;
            metal(brass);
            disc(q, gaze, .36f, 12.22f, 12.75f);
        }
        lit(pearl * 4);
        disc(p, gaze, 11.81f, 13, 13.7f);
        metal(nightBlue * .3f);
        disc(p, gaze, 10.64f, 13.68f, 14);
        pen(GLASS, {}, 0);
        V3 centre = p + gaze * 14;
        int id = ell(centre, {10, 10, 3});
        prims[id].U = side;
        prims[id].Vv = up;
        prims[id].Wv = gaze;
        V3 pupil = centre + side * 1.59f - up * 1.32f;
        metal(midnight * .39f);
        disc(pupil, gaze, 6.4f, 2.1f, 3.17f);
        lit(FG * 7);
        sph(pupil + up * 2.52f - side * 1.92f + gaze * 3, 1.76f);
        sph(pupil - up * 2.48f + side * 2.4f + gaze * 3, .75f);
    }
    metal(midnight);
    disc(hub, UP, 56, 155, 159);
    lit(ember * 2.2f);
    disc(hub, UP, 56.2f, 158.3f, 159);
    roof(level(160), 58, 15, 38);
    // A bank of prismatic panels turns behind the fixed bronze cage.
    metal(midnight);
    disc(hub, UP, 22, 164, 183);
    gallery(178, 24, 6.4f, 29);
    metal(brass);
    disc(hub, UP, 26, 181, 183);
    metal(midnight);
    disc(hub, UP, 24, 183, 185);
    for (int i = 0; i < 12; i++) {
        float a = PI * i / 6;
        V3 n = out(a);
        metal(midnight);
        V3 p = level(184) + n * 22;
        disc(p, UP, 1.18f, 0, 20);
        metal(brass);
        disc(p, UP, 1.64f, 0, 3);
        disc(p, UP, 1.64f, 17, 20);
        lit(mix(rose, pearl, .51f) * 2.1f);
        disc(p + n * 1.24f, UP, .32f, 4, 16);
        for (int j = 0; j < 3; j++) {
            metal(midnight);
            V3 u = out(a + PI / 6);
            rcone(p + UP * (5 + j * 5), level(189 + j * 5) + u * 22, .27f, .27f);
        }
    }
    lit(rose * 2.1f);
    disc(hub, UP, 18, 184, 204);
    for (int j = 0; j < 11; j++) {
        float t = j - 5.f;
        lit(mix(ember * 3, pearl * 8, g(t / 3.f)));
        disc(hub, UP, 20 - .064f * t * t, 193.14f + t * 1.74f, 194.74f + t * 1.74f);
    }
    beamSource = view(level(194) + out(1.09f) * 17);
    roof(level(204), 26, 10, 24);
    mast(level(211), 21, rose * 4);
    for (int s : {-1, 1}) {
        V3 p = level(168) + X * (s * 44) + Z * 6;
        mast(p, 38, ice * 2);
        mast(p + X * (s * 5) - UP * 5, 23, rose * 2);
        wire(p + UP * 35, level(229), 13, .19f, 7);
        wire(p + UP * 34, level(224), 16, .14f);
        wire(p + UP * 34, level(161) + X * (s * 54), 4, .17f);
    }
}
const V3 forward = out(.38f), across = cross(UP, forward);
const V3 badge = level(102) + forward * 38;
void badgeOne() {
    V3 p = badge, n = forward;
    metal(midnight);
    disc(p, n, 16.7f, -8, 3.5f);
    metal(brass);
    disc(p, n, 16.1f, 3.4f, 4.1f);
    lit(ember * 2.9f);
    disc(p, n, 15.3f, 4, 4.45f);
    metal(copper);
    disc(p, n, 14.92f, 4.4f, 5);
    metal(midnight * .63f);
    disc(p, n, 13.84f, 4.98f, 5.4f);
    for (int j = 0; j < 36; j++) {
        float a = PI * j / 18;
        metal(brass);
        sph(p + (UP * sinf(a) + across * cosf(a)) * 14.42f + n * 5, .34f);
    }
    auto at = [&](float u, float v) { return p + UP * v + across * u + n * 5.65f; };
    lit(pearl * 5.1f);
    rcone(at(-4, 5), at(.68f, 8.4f), 1.68f, 1.68f);
    rcone(at(.68f, 8.4f), at(.68f, -7.93f), 1.68f, 1.68f);
    rcone(at(-4.6f, -7.93f), at(5.96f, -7.93f), 1.48f, 1.48f);
}
const V3 entrance = level(56) + forward * 51;
void portal() {
    auto point = [](float x, float y, float z) { return entrance + across * x + UP * y + forward * z; };
    V3 p = point(0, 11, 0);
    pen(GATE, {}, 0);
    disc(p, forward, 13.9f, 0, 1);
    boxF(point(0, 5, .47f), {13.9f, 6, .5f}, across, UP, forward);
    for (int j = 0; j < 7; j++) {
        float dz = 2.4f + j * .94f, r = 13.4f + j * .56f;
        if (j == 0 || j == 5)
            lit(ember * 1.9f);
        else
            metal(j % 3 == 0 ? brass : nightBlue);
        V3 q;
        for (int i = 0; i <= 44; i++) {
            float a = i * PI / 44;
            V3 t = point(cosf(a) * r, 11 + sinf(a) * r, dz);
            if (i)
                rcone(q, t, .97f, .97f);
            q = t;
            if (j == 6 && i % 3 == 0) {
                metal(brass);
                sph(q + forward * .8f, .52f);
            }
        }
        for (int s : {-1, 1})
            cyl(point(r * s, -2, dz), point(r * s, 11, dz), .97f);
    }
    for (int s : {-1, 1}) {
        V3 hinge = point(15.52f * s, -1, 8);
        V3 u = norm(forward + across * (s * .66f));
        V3 n = norm(forward * .66f - across * s);
        auto leaf = [&](float x, float y, float z, float w, float h, float d) {
            boxF(hinge + u * x + UP * y + n * z, v3(w, h, d), u, UP, n);
        };
        metal(midnight);
        leaf(6.7f, 10, 0, 6.7f, 10, .99f);
        metal(copper);
        leaf(6.7f, 10, .95f, 6.1f, 9.5f, .52f);
        metal(brass);
        leaf(6.7f, 10, 1.5f, 4.83f, 7.8f, .21f);
        metal(midnight);
        leaf(6.7f, 10, 1.72f, 4.3f, 7.2f, .16f);
        for (int i = 0; i < 6; i++) {
            lit(ember * (.96f + 1.2f * h2(i, s)));
            leaf(6.7f, 5 + i * 2, 1.9f, 3.84f, .47f, .09f);
        }
        lit(pearl * 3);
        leaf(13.28f, 10, .83f, .32f, 9.8f, .38f);
        metal(brass);
        cyl(hinge, hinge + UP * 22, 1.14f);
        lit(ember * 3);
        sph(hinge + UP * 22, 1.28f);
    }
    lamp(point(0, 12, 12), pearl * 1090, -UP, -2, -2, 3);
}
void body() {
    pen(M_TANK, midnight);
    penPar = 4;
    disc(hub, UP, 48, 31, 77);
    metal(copper);
    disc(hub, UP, 49, 54, 57);
    pen(M_TANK, copper);
    penPar = 7;
    disc(hub, UP, 36, 73, 126);
    gallery(77, 45, 8, 51);
    for (int i = 0; i < 36; i++) {
        float a = 2 * PI * i / 36;
        if (cosf(a - .38f) > .84f)
            continue;
        V3 dir = out(a), t = cross(UP, dir);
        metal(i % 2 == 0 ? brass : midnight);
        disc(level(81) + dir * 37, UP, 1.34f, 0, 39);
        metal(midnight);
        rcone(level(84) + dir * 38, level(119) + dir * 48, 1.09f, 2.71f);
        rcone(level(116) + dir * 39, level(118) + dir * 53, 1.58f, 1.28f);
        for (int j = 0; j < 5; j++) {
            if (h2(i, j) < .77f)
                lit((i % 4 ? ember : ice) * 2.5f);
            else
                metal(midnight);
            boxF(level(85 + 6 * j) + dir * 36 + t * 3.f, {1.36f, 1.94f, .31f}, t, UP, dir);
        }
        metal(copper);
        rcone(level(71) + dir * 48, level(42) + dir * 57, 3, 4);
        metal(midnight);
        rcone(level(72) + dir * 50, level(48) + dir * 58, .87f, 1.24f);
        lit(ember * 1.83f);
        rcone(level(68) + dir * 51.9f, level(60) + dir * 54.58f, .36f, .36f);
    }
    badgeOne();
    portal();
    beacon();
}
// Hinged derricks carry the landing lights out beyond the eaves.
V3 guide[2];
void arm(int side) {
    V3 a = level(111) + X * (side * 39) + Z * 14;
    V3 b = a + X * (side == 1 ? 49 : -34) + UP * (side == 1 ? 26 : 28) + Z * 6;
    V3 c = b + X * (side == 1 ? 51 : -29) - UP * (side == 1 ? 22 : 18) + Z * (side == 1 ? 15 : -10);
    for (auto pair : {std::make_pair(a, b), std::make_pair(b, c)}) {
        V3 u = pair.first, v = pair.second;
        V3 n = norm(v - u), w = norm(cross(Z, n)) * side;
        metal(midnight);
        cyl(u, v, 4.36f);
        metal(copper);
        cyl(mix(u, v, .19f), mix(u, v, .58f), 5.25f);
        metal(brass);
        cyl(mix(u, v, .67f), mix(u, v, .89f), 4.37f);
        lit(ember * 3);
        cyl(mix(u, v, .55f), mix(u, v, .58f), 5.68f);
        metal(midnight);
        beam(u + w * 6, v + w * 6, 1.44f, 2.8f);
        metal(brass);
        cyl(u + w * 6 + Z * 3, v + w * 6 + Z * 3, .72f);
        lit(rose * 2);
        rcone(mix(u, v, .22f) + w * 7, mix(u, v, .64f) + w * 7, .86f, .86f);
        // Two external hydraulic lines, three clamps and an access ladder.
        auto q = [&](float t, float lift, float z) { return mix(u, v, t) + w * lift + Z * z; };
        for (float a : {-1.f, 1.f}) {
            metal(midnight);
            cyl(q(.12f, 2 * a, 5), q(.51f, 2 * a, 5), .93f);
            metal(brass);
            cyl(q(.39f, 2 * a, 5), q(.89f, 2 * a, 5), .59f);
            rcone(q(.89f, 2 * a, 5), q(.96f, 0, 4), .61f, .86f);
            metal(copper);
            cyl(q(.12f, 9 + a * 1.64f, 0), q(.88f, 9 + a * 1.64f, 0), .28f);
        }
        metal(brass);
        for (int m = 1; m <= 16; m++) {
            float t = .13f + .74f * m / 17;
            cyl(q(t, 6.14f, 0), q(t, 10.7f, 0), .16f);
            if (m % 4 == 1) {
                cyl(q(t, 5.1f, 0), q(t, 10.7f, 0), .35f);
                rcone(q(t + .066f, 5.2f, 1), q(t, 9, 0), .26f, .26f);
            }
        }
        for (float t : {.22f, .49f, .81f}) {
            V3 p = mix(u, v, t);
            metal(midnight);
            disc(p, n, 5.83f, -.96f, .96f);
            metal(brass);
            disc(p, n, 6, -.24f, .24f);
            lit(rose * 1.5f);
            sph(q(t, 10.71f, 0), .42f);
        }
        wire(u, v, 14, .39f, 7);
        wire(u + Z * 2, v + Z * 2, 17, .26f);
    }
    wire(a, c, 16, .59f);
    wire(a, c, 13, .42f, 13);
    int k = 0;
    for (V3 p : {a, b, c}) {
        float r = 12.2f - k++ * 2.56f;
        metal(midnight);
        disc(p, Z, r, -8, 7);
        metal(copper);
        disc(p, Z, r * .9f, 6.91f, 7.4f);
        lit(ember * 3);
        disc(p, Z, r * .81f, 7.34f, 7.75f);
        metal(midnight);
        disc(p, Z, r * .691f, 7.7f, 8.1f);
        metal(brass);
        disc(p, Z, r * .45f, 8, 8.3f);
        metal(nightBlue);
        disc(p, Z, r * .37f, 8.3f, 8.74f);
        for (int j = 0; j < 12; j++) {
            V3 q = p + (UP * sinf(j * PI / 6) + X * cosf(j * PI / 6)) * (r * .58f);
            metal(brass);
            disc(q, Z, r * .048f, 8, 8.32f);
        }
    }
    V3 p = c - UP * 28;
    guide[(side + 1) / 2] = view(p);
    metal(midnight);
    rcone(c, p, .81f, .81f);
    lit(pearl * 4);
    ell(p, {8, 12, 8});
    metal(copper);
    dome(p + UP * 8, {11, 5, 11});
    metal(midnight);
    disc(p, UP, 11, 7, 8);
    disc(p, UP, 8, -10, -7);
    lit(rose * 2.1f);
    disc(p, UP, 6, -11, -10);
    metal(brass);
    disc(p, UP, 4, -12, -10.8f);
    for (int i = 0; i < 9; i++) {
        V3 n = out(2 * PI * i / 9);
        for (int j = -7; j < 7; j++) {
            auto q = [&](int y) { return p + n * (8.91f - .035f * y * y) + UP * y; };
            metal(midnight);
            rcone(q(j), q(j + 1), .39f, .39f);
        }
        metal(copper);
        rcone(p + n * 10.81f + UP * 7.8f, p + UP * 13, .34f, .34f);
    }
    lamp(p - UP * 15, ember * 4590, -UP, .25f, .7f, 3);
}

} // namespace ridge

#include "approach.h"

namespace ridge {
// Wind tears the underside of the last clouds, exposing a copper sky.
V3 backdrop(float x, float y) {
    float a = fbm2(.0041f * x, .016f * y, 6);
    float b = fbm2(.009f * x + 1.9f * a, .026f * y + 2.2f * a, 7);
    float puff = fbm2(.016f * x + 1.74f * b, .045f * y + 1.81f * b, 6);
    float cover = sm(.35f, .71f, b * .66f + puff * .34f);
    float k = sm(16, 338, y + 51 * (a - .5f));
    float ray = g((x - 796) / 226) * g((y - 298) / 131);
    V3 sky = mix(nightBlue * .093f, lavender * .45f, k);
    sky += blue * (.038f + .12f * k) * puff;
    sky += rose * (.55f * g((y - 285) / 75) + ray * .4f);
    sky += pearl * (ray * .91f);
    V3 shade = mix(nightBlue * .22f, lavender * .42f, k) * (.53f + 1.18f * puff);
    shade += rose * ((.3f + .5f * ray) * k * sm(.51f, .31f, b)) + pearl * (.71f * ray * sm(.71f, .41f, b));
    sky = mix(sky, shade, cover);
    // Windswept strips at the top of the inversion.
    float thread = fbm2(.0061f * x + .81f * a, .17f * y + 3.8f * puff + 4.44f * b, 6);
    float streak = sm(.46f, .72f, thread) * sm(.42f, .75f, a);
    sky = mix(sky, lavender * (.14f + .53f * b) + rose * (.11f + .68f * ray), streak * .56f * k);
    sky += pearl * ((1 - .88f * cover) * g((x - 795) / 73) * g((y - 304) / 18));
    for (float f : {.083f, .193f}) {
        float u = x * f, v = y * f;
        int i = floorf(u), j = floorf(v);
        float r = h2(i, j);
        if (r > .9f) {
            float dx = fr(u) - .17f - .65f * h2(j, i + 264), dy = fr(v) - .21f - .64f * h2(i, j + 341);
            float size = .024f + .055f * sq(h2(i * 5, j));
            sky += mix(blue, pearl, r) * ((.14f + 2.3f * h2(i, j - 543)) * sm(168, 12, y) * sm(1, .14f, cover) *
                                          expf(-(dx * dx + dy * dy) / (size * size)));
        }
    }
    for (int i = 0; i < 4; i++) {
        float u = x * .0085f + i * 37;
        float n = fbm2(u, 23.7f, 8) - .5f;
        float crest =
            264 + i * 28 + 122 * n + 60 * g((x - 775) / 156) - 53 * g((x - 951) / 69) - 81 * g((x - 22) / 136);
        crest += 21 * (fbm2(x * .07f, 8 + i, 6) - .54f);
        float dy = y - crest;
        if (dy < -6)
            continue;
        float tree = fr(x * (.84f - .13f * i) + i * 11.8f);
        if (dy < -(i + 1) * 1.45f * sq(sat(1 - 2 * fabsf(tree - .48f))) * n2(x * .91f, i + y * 2))
            continue;
        float cut = fbm2((x + y * .57f) * .027f + i * 7, .013f * y, 6);
        float fold = fbm2(x * .052f + 1.9f * cut - y * .036f, .027f * y, 6);
        float rock = fbm2(.31f * x + 1.83f * fold, .18f * y, 5);
        V3 stone = mix(nightBlue, lavender, .12f) * (.33f + .72f * cut) * (.62f + .52f * fold + .61f * rock) *
                   (1 - .17f * i);
        float rim = sm(.42f, .71f, .56f * cut + .44f * fold) * g(dy / 34);
        stone += rose * (rim * (.16f + .21f * ray));
        V3 fog = lavender * .25f + rose * ((.26f + .59f * ray) * (1 - .17f * i)) + pearl * (.26f * ray);
        sky = mix(stone, fog, (.48f - .147f * i) + sm(0, 71, dy) * (.11f + .28f * fold));
    }
    return sky;
}
V3 atmosphere(V3, V3 d, float dist, float &tr) {
    tr = 1;
    V3 q = view(d);
    float x = q.x, y = q.y;
    V3 c{};
    if (y > 230)
        c += night::read(x, y);
    float s = x - beamSource.x, t = y - beamSource.y;
    float aura = g(s / 44) * g(t / 37);
    c += pearl * (.61f * aura + .31f * g(s / 96) * g(t / 1.2f));
    if (s > 0) {
        float u = (t - .17f * s) / (9 + .105f * s);
        float beam = sm(0, 19, s) * sm(627, 115, s) * sm(275, 342, dist);
        float veil = fbm2(.009f * x, .019f * y, 5);
        float threads = fbm2(.014f * x, u * 7, 4);
        c += mix(rose, pearl, .71f) * (beam * g(u) * (.26f + .59f * veil) * (.51f + .94f * threads));
        c += pearl * (.27f * beam * g((u + .55f) / .24f));
    }
    for (V3 p : guide) {
        float dx = x - p.x, dy = y - p.y;
        float z = sm(.81f * p.z, p.z, dist);
        c += rose * (z * (.47f * g(dx / 49) * g(dy / 51) + 1.14f * g(dx / 22) * g(dy / 25)));
        c += pearl * (z * .43f * g(dx / 66) * g(dy / 1.2f));
        if (dy > 13 && dy < 124) {
            float r = dx / (7 + dy * .37f);
            c += pearl *
                 (z * g(r) * sm(14, 32, dy) * sm(122, 42, dy) * (.13f + .51f * fbm2(r * 5, .017f * y, 4)));
        }
    }
    V3 p = view(entrance + UP * 11);
    float dx = x - p.x, dy = y - p.y;
    c += rose * (sm(200, 280, dist) * (.28f * g(dx / 76) * g(dy / 56) + .55f * g(dx / 41) * g(dy / 37)));
    if (y > 275) {
        float n = fbm2(.011f * x, .053f * y, 4);
        float m = fbm2(.021f * x + n * 1.9f, .071f * y + 2.1f * n, 5);
        float low = sm(281, 411, y) * sm(89, 279, dist) * (.06f + .63f * sm(.28f, .82f, m));
        tr = expf(-low);
        c += mix(blue * .53f, rose * .34f, sm(274, 420, dist)) * (1 - tr);
    }
    return c;
}
void material(const Prim &pr, const Hit &hit, V3 p, V3 d, float, Surf &s) {
    if (pr.mat == ROCK || pr.mat == REED) {
        earth(pr, hit, p, s);
        return;
    }
    if (pr.mat == GLASS) {
        float r = sqrtf(sq(hit.lp.x) + sq(hit.lp.y));
        float rings = .75f + .25f * cosf(r * 67);
        float iris = atan2f(hit.lp.y, hit.lp.x);
        s.emis = ice * (rings * (1.3f + 1.4f * n2(iris * 18, r * 4)));
        return;
    }
    if (pr.mat == GATE) {
        float x = dot(p - entrance, across);
        float y = p.y - entrance.y;
        float arch = sqrtf(x * x + sq(fmaxf(y - 10, 0)));
        float rim = sm(7, 10, arch);
        float slats = sm(.35f, .71f, fbm2(x * .73f, y * .041f, 4));
        s.emis = mix(ember * .8f, pearl * 4.7f, g(x / 8) * g((y - 7) / 12) * (.68f + .52f * slats));
        s.emis *= 1 - .82f * rim;
        if (arch > 8.5f && arch < 8.94f)
            s.emis += pearl * 1.61f;
        if (arch > 10.8f && arch < 11.7f)
            s.emis += ember;
        return;
    }
    if (pr.mat == SIGNAL) {
        float r = sat(-dot(d, hit.n));
        s.emis = pr.emis * (.11f + 1.42f * sq(r));
        return;
    }
    float wear = fbm3(p * v3(.71f, .19f, .69f), 4);
    float k = .57f + .86f * wear;
    if (pr.type == ELL) {
        float u = atan2f(hit.lp.x, hit.lp.z) / PI * 24;
        float v = asinf(std::clamp(hit.lp.y, -1.f, 1.f)) / PI * 23;
        float d = fminf(fabsf(fr(u + .5f) - .5f), fabsf(fr(v + .5f) - .5f));
        k *= (.73f + .49f * h3(floorf(u), floorf(v), pr.seed)) * (.39f + .61f * sm(.007f, .027f, d));
        if (d > .031f && d < .052f)
            k += .38f;
        if (sq(fr(u) - .1f) + sq(fr(v) - .1f) < .0018f)
            k += 1.1f;
    }
    s.alb *= k;
    float rim = sq(1 - sat(-dot(hit.n, d)));
    V3 l = norm(v3(.92f, .22f, -.31f));
    float horizon = sat(dot(hit.n, l));
    float shine = powf(sat(dot(hit.n, norm(l - d))), 24);
    s.emis += rose * (s.alb * (1.34f * sq(horizon)) + FG * (.25f * shine + .46f * horizon * rim));
    s.emis += blue * ((s.alb + FG * .049f) * (.17f + .31f * rim) * sat(-hit.n.x));
    s.emis += ember * (.19f * rim * k);
    float glow = g((p.y - 69) / 28) * g(dot(p - entrance, across) / 26);
    s.emis += ember * (s.alb + .09f * FG) * (glow * 1.8f);
}
V3 grade(V3 c, float, float) {
    return c * mix(v3(.31f, .44f, .74f), v3(1.24f, 1.08f, 1.11f), sm(.018f, .31f, lum(c)));
}
} // namespace ridge

static V3 sky(V3 d) {
    V3 p = ridge::view(d);
    return ridge::backdrop(p.x, p.y);
}
static void build_scene() {
    using namespace ridge;
    V3 forwardRay = norm(v3(0, .275f, -1));
    cam = {{}, forwardRay, X, cross(X, forwardRay), F / 540};
    T_FAR = 1800;
    FOG_S = .0013f;
    FOG_H = 83;
    FOG_AMB = lavender * .075f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.81f, .27f, -.7f));
    SUN_COL = pearl * 3.8f;
    SUN_SOFT = .051f;
    AMB_SKY = {.24f, .32f, .51f};
    AMB_GND = {.12f, .071f, .11f};
    AO_DIST = 4;
    FIREFLY = 14;
    BLOOM = 1.51f;
    EXPOSURE = .89f;
    VOL_LAMP_MIN = 1e8;
    PXK = 960.f / image_width / F * .47f;
    EMIT = atmosphere;
    FILTER = grade;
    USER_SURF = material;
    body();
    arm(-1);
    arm(1);
    approach();
}
