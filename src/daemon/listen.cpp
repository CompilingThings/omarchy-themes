// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define CUSTOM_SKY
#define DAEMON_SHIFT (158.f / 540)
#include "pilot.h"
#include "sentinel.h"

namespace sentinel {
static V3 clouds(float x, float y) {
    float drift = fbm2(.004f * x + .2f, .008f * y, 5) - .5f;
    float q = y + .00028f * sq(x - 526) - 35 * drift;
    float a = fbm2(x * .009f + drift * .21f, q * .033f + 53, 6) - .5f;
    float b = fbm2(.016f * x + 1.22f * a, q * .041f + 2 * a, 5) - .5f;
    float f = fbm2(.011f * x + drift + b * 1.7f, q * .035f + b * 1.3f + .87f * a + 6.1f, 7);
    float cloud = sm(.42f, .72f, f) * sm(119, 282, q) * sm(386, 312, y);
    float glow = gauss((x - 356) / 195);
    V3 mist = mix(BLUE, BBLU, .21f);
    V3 c = mix(BG * .31f, iris * .164f, sm(-30, 300, y));
    c += BLUE * ((.02f + .034f * sm(21, 354, y)) * sq(1 + drift));
    c += mist * (.49f * gauss((y - 356 + 31 * drift) / 105) * (.32f + .68f * glow));
    c = mix(c, iris * (.02f + .11f * f), cloud);
    c += mix(BLUE, MAGENTA, .29f) * (.135f * gauss((f - .58f) / .066f) * sm(80, 280, q));
    c = mix(c, BLUE * .28f, sm(324, 400, y));
    // The channel disappears between low islands beyond the gate.
    float reef = 371 + 19 * (fbm2(x * .031f, 8, 6) - .59f) + 6 * gauss((x - 426) / 65);
    c = mix(c, BLUE * .103f, sm(reef - .39f, reef + .57f, y) * .78f);
    float haze = gauss((y - 378 + 21 * b) / 13) + .63f * gauss((y - 359 + 14 * a) / 11);
    c += mix(BLUE, MAGENTA, .32f) * (haze * .071f);
    return c;
}
static Img dark;
static void skyPlate() {
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 404 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
#pragma omp parallel for
    for (int j = 0; j < plate.h; ++j)
        for (int i = 0; i < plate.w; ++i)
            plate.p[j * plate.w + i] = clouds((i + .5f) / scale, (j + .5f) / scale);
    Rng r{1362};
    for (int i = 0; i < 2800; ++i) {
        P p = pt(r.f() * 960, r.f() * 290);
        float z = r.f(), k = sm(255, 65, p.y) * sm(8, 61, p.y);
        V3 c = mix(BBLU, FG, r.f()) * (.12f + 2.6f * sq(sq(z))) * k;
        if (i % 83 == 0)
            gem(p, .31f + .24f * r.f(), c * 1.93f, 1.32f);
        else
            dotlight(p, .073f + .17f * sq(r.f()), c);
    }
    // A cold crescent above the sea mist.
    P moon = pt(225, 129);
    dab(moon, 88, 83, BLUE * .121f);
    dab(moon, 34, 36, BBLU * .114f);
    for (int j = -26 * scale; j <= 26 * scale; ++j)
        for (int i = -26 * scale; i <= 26 * scale; ++i) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            float d = sqrtf(x * x + y * y), e = sqrtf(sq(x - 5.7f) + sq(y + 5.1f));
            float f = fbm2(.57f * x + .1f, .53f * y, 5);
            float g = sm(22.14f, 21.8f, d);
            auto &c = plate.p[(j + 129 * scale) * plate.w + i + 225 * scale];
            c = mix(c, c * (.79f + .09f * f), g);
            c += BCYA * (g * sm(22.28f, 23.9f, e) * (.42f + .73f * f));
        }
    // A handful of distant houses along the reef.
    for (int i = 0; i < 42; ++i) {
        P p = pt(336 + r.f() * 219, 379 - 2 * r.f());
        float k = .21f + .82f * sq(r.f());
        if (i % 4 != 0) {
            for (int j = 0; j < 4; ++j)
                dotlight(p + pt(4 * dust(r), .46f * dust(r)), .11f + r.f() * .23f, ORANGE * (k * r.f()));
        } else
            gem(p, .28f, gold * k);
    }
    std::swap(dark, plate);
    plate.w = dark.w;
    plate.h = dark.h;
    plate.p.resize(dark.p.size());
    mantle();
    head();
    for (int i = 0; i < 2; ++i) {
        float x = 590 + i * 43.f, y = 283 - i * 2.f;
        for (int j = 0; j < 3; ++j) {
            float z = (j - 1) * 8;
            Veil toe = {{{x + z - 3, y - 11}, {x + z * 1.1f - 7, y}, {x + z - 6, y + 6}, {x + z - 1, y + 11}},
                        {{x + z + 3, y - 10}, {x + z * 1.1f - 1, y}, {x + z - 2, y + 4}, {x + z - 1, y + 11}},
                        pearl,
                        ORANGE,
                        -.16f};
            weave(toe, 49, 52, 1.46f, 878 + i * 3 + j);
            rim(toe.near, pearl);
            rim(toe.far, gold, .18f);
        }
    }
    // Composite with the sky, leaving the owl in a separate layer so its
    // claws can overlap the stone and the tail can sweep past the parapet.
    for (int j = 0; j < plate.h; ++j)
        for (int i = 0; i < plate.w; ++i) {
            int k = j * plate.w + i;
            float dx = (i / float(scale) - 546) / 81, dy = (j / float(scale) - 121) / 66;
            float x = i / float(scale) - 592, y = j / float(scale) - 198;
            float body = sm(.26f, 1.12f, sq(x / 101) + sq(y / 80));
            dark.p[k] = dark.p[k] * sm(.24f, 1.15f, dx * dx + dy * dy) * (.1f + .9f * body) + plate.p[k];
        }
    std::swap(plate, dark);
}
// The gate is seen from just above the swell. Register the distant
// light with its perch along the front rim of the lantern platform.
static P direction(V3 d) {
    float z = -640 / d.z;
    return pt(615 + (480 - 615 + z * d.x) / 1.125f, 282 + (395 - 282 - z * d.y) / 1.125f);
}
static V3 overhang(V3, V3 d, float t, float &transmission) {
    transmission = 1;
    if (d.z >= -.08f || t >= T_FAR || t < 188)
        return {};
    P p = direction(d);
    float u = p.x * scale - .5f, v = p.y * scale - .5f;
    if (u < 431 * scale || v < 200 * scale || v > 382 * scale || u >= 960 * scale)
        return {};
    int i = int(u), j = int(v);
    return mix(mix(dark.get(i, j), dark.get(i + 1, j), u - i),
               mix(dark.get(i, j + 1), dark.get(i + 1, j + 1), u - i), v - j);
}
} // namespace sentinel

static V3 sky(V3 d) {
    if (d.z > -.08f)
        return BLUE * .096f;
    auto p = sentinel::direction(d);
    return night::read(p.x, p.y);
}

namespace gates {
using namespace port;
static const V3 stone = mix(BLUE, MAGENTA, .27f) * .31f;
static const V3 copper = mix(slate, ORANGE, .37f);
static const V3 enamel = mix(BLUE, CYAN, .36f);
static const float yaw = .37f;
static const V3 axis = spoke(yaw), front = cross(axis, UP);
static V3 at(float x, float y, float w = 0.f) { return v3(-27, y, -324) + axis * x + front * w; }

static void arch(float center, float span, float rise, float depth, float base, int bays, int seed) {
    auto p = [&](float t, float y, float z) {
        return at(center + span * sinf(t), base + y + rise * cosf(t), z);
    };
    if (center == 0) {
        V3 crown = p(0, 2.57f, depth + 1.39f);
        pen(M_PANEL, brass);
        cyl(crown - front * 3, crown, 3.36f);
        pen(M_PANEL, slate);
        cyl(crown, crown + front * .26f, 2.91f);
        light(amber * 2);
        ring(crown + front * .37f, front, 2.7f, .12f, 56);
        for (int j = 0; j < 8; ++j) {
            float a = j * PI / 4;
            V3 tip = (axis * cosf(a) + UP * sinf(a)) * (j % 2 ? 1.42f : 2.27f);
            pen(M_PANEL, brass);
            penEmis = amber * 2;
            rcone(crown + front * .42f, crown + front * .42f + tip, .42f, .04f);
        }
        pin(crown + front * .84f, .53f, BYEL * 3.61f);
        lamp(crown + front * 2.2f, amber * 12);
    }
    for (int i = 0; i < bays; ++i) {
        float u = PI * (i / float(bays) - .5f), v = u + PI / bays;
        pen(M_STONE, stone * (.77f + .31f * h2(i, seed)));
        beam(p(u - .001f, 2.5f, 0), p(v + .001f, 2.5f, 0), 2.65f, depth);
        for (float sign : {-1.f, 1.f}) {
            float z = sign * (depth + .12f);
            pen(M_PANEL, copper);
            beam(p(u, 4, z), p(v, 4, z), .66f, .25f);
            beam(p(u, .58f, z), p(v, .58f, z), .43f, .23f);
            stripe(p(u, 1.32f, z * 1.04f), p(v, 1.32f, z * 1.04f), .083f, enamel * 2.1f);
            if (center == 0)
                stripe(p(u, 3.72f, z * 1.072f), p(v, 3.72f, z * 1.072f), .091f, amber * 2.64f);
            if (i % 4 == 0) {
                pin(p(u, -.11f, z), .23f, amber * 3.2f);
                pen(M_PANEL, brass);
                beam(p(u, .11f, z), p(u, 5.7f, z), .26f, .55f);
            }
        }
    }
    float top = rise + base + 7;
    pen(M_PANEL, slate);
    boxY(at(center, top, 0), {span, 1.48f, depth + .73f}, yaw);
    pen(M_PLAIN, metal);
    for (float z : {depth, -depth})
        for (float y : {top + 2.88f, top + 2.22f}) {
            cyl(at(center - span, y, z), at(center + span, y, z), .073f);
            for (float x = -span; x <= span; x += 1.68f)
                cyl(at(center + x, top + 1.44f, z), at(center + x, y, z), .058f);
        }
    // Slim uprights under the pedestrian deck.
    int count = int(span / 3.8f);
    for (int i = -count; i <= count; ++i) {
        float x = i * span / count;
        float b = base + rise * sqrtf(sat(1 - sq(x / span))) + 3.7f;
        pen(M_PANEL, copper);
        boxY(at(center + x, .5f * (b + top)), {.56f, .5f * (top - b), depth - .35f}, yaw);
        if (center == 0) {
            if (b + 4 < top)
                stripe(at(x, b + .48f, depth), at(x, top - 1.74f, depth), .114f, enamel * .94f);
            if (i % 4 == 0)
                lamp(at(x, top + 1, depth + 3), amber * 42);
            if (i < count)
                stripe(at(x, top + 1.58f, depth + .72f), at(x + span / count, top + 1.58f, depth + .72f),
                       .085f, amber * 1.44f);
        }
        if (i % 3 == 0 && fabsf(x) < span - 3) {
            V3 q = at(center + x, top + 1.55f, depth);
            cyl(q, q + UP * 2.38f, .116f);
            pin(q + UP * 2.39f, .36f, mix(BCYA, ORANGE, h2(i, seed)) * 2.2f);
        }
    }
}

static void gatehouse(int s) {
    float x = 98 * s;
    auto p = [&](float y, float r, float a) { return at(x, y) + spoke(a + yaw) * r; };
    auto drum = [&](float bottom, float height, float radius, V3 material) {
        pen(M_STONE, material);
        cyl(at(x, bottom), at(x, bottom + height), radius);
    };
    drum(-2, 10, 25, stone);
    drum(7.8f, 3.9f, 23, copper);
    drum(11.6f, 4, 20.8f, stone);
    flats(at(x, 14), 18.75f, 32.7f, 0, slate, .61f, .39f, true);
    drum(46, 2, 20, copper);
    drum(48, 3.8f, 22.5f, stone);
    for (float level : {4.3f, 7.9f, 10.8f, 15.6f, 45.7f, 48.3f, 51.49f}) {
        float radius = level < 8 ? 25 : level < 11 ? 23 : level < 46 ? 21 : 22.6f;
        pen(M_PANEL, copper);
        ring(at(x, level), UP, radius, .39f, 112);
        light(level > 46 ? amber * 1.17f : BLUE * .65f);
        ring(at(x, level + .34f), UP, radius + .12f, .061f, 112);
    }
    for (int j = 0; j < 24; ++j) {
        float a = 2 * PI * j / 24;
        pen(M_STONE, stone);
        boxY(p(30, 19.77f, a), {1.88f, 15.7f, .64f}, yaw + a);
        pen(M_PANEL, copper);
        beam(p(3.4f, 26.1f, a), p(18, 20.3f, a), .98f, .97f);
        rcone(p(16, 21.6f, a), p(48, 21.6f, a), .45f, .24f);
        beam(p(40, 21.6f, a), p(48, 22.5f, a), .61f, .95f);
        stripe(p(19, 22.09f, a), p(42, 22.09f, a), .086f, (s > 0 ? ORANGE : enamel) * 1.41f);
        cyl(p(12, 20, a), p(12, 24, a), .176f);
        cyl(p(11.66f, 24, a), p(12.34f, 24, a), .34f);
        pin(p(12, 24.25f, a), .42f, amber * 3.2f);
        if (j % 2)
            lamp(p(13, 24.5f, a), amber * 23);
    }
    // Projecting brackets with pilot lamps and a colonnaded balcony.
    for (int i = 0; i < 15; ++i) {
        float a = .046f + .219f * i;
        pen(M_PANEL, brass);
        cyl(p(3.1f, 25, a), p(3.1f, 26.9f, a), .146f);
        cyl(p(3.1f, 26.8f, a), p(4.7f, 26.8f, a), .092f);
        pin(p(4.86f, 26.8f, a), .29f, mix(YELLOW, ORANGE, h1(i)) * 4.1f);
        if (i % 3 == 0)
            lamp(p(4.86f, 27.2f, a), amber * 18);
    }
    for (int j = 0; j < 5; ++j) {
        float r = 22.78f, y = 49.02f + .4f * j;
        pen(M_PANEL, brass);
        ring(at(x, y), UP, r, .063f, 102);
    }
    if (s > 0) {
        lamp(p(56, 25.1f, 1.56f), amber * 313, -UP, .24f, .73f, 2.35f);
        return;
    }
    // Round lantern room under a steep ribbed copper cap.
    drum(51, 2, 15, copper);
    flats(at(x, 53), 12.4f, 17, 0, stone, .93f, .53f, true);
    drum(69.7f, 2.2f, 14, copper);
    drum(71.8f, 1.8f, 11, stone);
    light(mix(BCYA, BLUE, .39f) * 2.4f);
    cyl(at(x, 73.3f), at(x, 81), 8.3f);
    drum(80.9f, 1.6f, 11, copper);
    pen(M_PANEL, slate);
    dome(at(x, 82), {10.1f, 13, 10.1f});
    for (int j = 0; j < 20; ++j) {
        float a = j * PI * .1f;
        pen(M_PANEL, copper);
        beam(p(51, 13.8f, a), p(70, 13.1f, a), .51f, .43f);
        cyl(p(72, 9, a), p(82, 9, a), .46f);
        auto roof = [&](float t) { return p(82 + 13.3f * sinf(t), 10.3f * cosf(t), a); };
        for (int k = 0; k < 20; ++k)
            rcone(roof(k * PI / 40), roof((k + 1) * PI / 40), .13f, .13f);
        if (j % 4 == 0) {
            auto glow = [&](float t) { return p(82 + 13.6f * sinf(t), 10.55f * cosf(t), a); };
            for (int i = 0; i < 19; ++i)
                stripe(glow(i * PI / 40), glow((i + 1) * PI / 40), .081f, enamel * 1.71f);
        }
        if (j % 2 == 0)
            stripe(p(55, 14.4f, a), p(68, 14.4f, a), .086f, enamel * 2);
    }
    for (float y : {51.9f, 72.7f, 81.58f}) {
        light(BBLU * 1.02f);
        ring(at(x, y), UP, y < 60 ? 15.1f : 11.1f, .12f, 78);
    }
    lamp(p(77, 11, 1.7f), BLUE * 256);
    needle(at(x, 94), 19, 1.2f, true);
}

static void coast() {
    Rng r{779};
    for (float d : {1920.f, 1410.f, 955.f, 754.f, 602.f, 492.f}) {
        for (float x = -40; x < 1080;) {
            float width = 7 + r.f() * 19;
            float slope = sm(311, -6, x) + sm(680, 920, x);
            float h = (23 + sq(r.f()) * 87) * (.59f + slope);
            h *= .091f + .75f * sm(.02f, .92f, slope);
            if (x > 654)
                h *= .68f;
            if (x > 286 && x < 512) {
                x += 1040 * width / d;
                continue;
            }
            V3 q = bank(x, d + r.f() * 56);
            bool round = r.f() < .36f;
            flats(q, width, h, r.f() * PI, stone, .84f, .131f, round);
            if (r.f() < .62f && h > 26) {
                pen(M_PANEL, slate);
                if (round)
                    dome(q + UP * h, {width, width * .72f, width});
                else
                    boxY(q + UP * h, {width, 1, width}, .12f);
                flats(q + UP * h, width * .71f, 9, .11f, copper, .73f, .31f, round);
                needle(q + UP * h, 13 + r.f() * 17, .71f, r.f() < .26f);
            }
            x += 1040 * width / d;
        }
    }
}
static V3 mist(V3 d, float dist) {
    float z = -640 / d.z;
    float x = 480 + z * d.x, y = 428 - z * d.y;
    float k = sm(116, 448, dist) * sm(300, 381, y) * sm(456, 432, y);
    if (k < .001f)
        return {};
    float h = fbm2(.012f * x, .064f * y, 5) - .5f;
    float a = fbm2(.016f * x + 2 * h, .09f * y + .81f * h, 5);
    float haze = night::gauss((y - 423 + 7 * h) / 22) * (.53f + 1.2f * a);
    haze += .4f * night::gauss((y - 397 + 17 * h) / 12) * sm(.47f, .71f, a);
    return mix(BLUE, MAGENTA, .16f) * (.099f * k * haze);
}
static void water(V3 p, float, Surf &s) {
    float x = p.x + .19f * p.z, z = p.z - .19f * p.x;
    float swell = fbm2(.07f * x, .12f * z + 6, 4) - .5f;
    float u = .12f * x + .33f * swell, v = .56f * (z + 3.2f * swell);
    float a = (fbm2(u, v, 5) - .5f) * .171f;
    float b = (fbm2(v + 5, -.162f * x, 4) - .5f) * .049f;
    float t = dot(p - stern, course), side = dot(p - stern, across);
    if (t < 12 && t > -92 && fabsf(side) < 44) {
        float k = sm(11, 7, t) * sm(-88, -5, t);
        float plume = night::gauss((side + 1.28f * swell) / (1.09f - .037f * t));
        float h = fabsf(side) - .31f * (10 - t) + swell;
        float crest = night::gauss(h / (.71f - .039f * t));
        float chop = fbm2(2.1f * t, side * 1.3f, 4);
        a += k * (.063f * crest * sinf(h * 5) + .095f * plume * (chop - .5f));
        b += k * crest * .04f * sinf(h * 4);
        s.emis += mix(BBLU, FG, .41f) * (sq(chop) * k * (7.71f * plume * sm(1, -2, t) + 3.41f * crest));
    }
    s.n = norm(v3(b - .19f * a, 1, a + .19f * b));
    s.alb = BG * .42f;
    s.refl = .07f;
    s.rough = .012f;
}
} // namespace gates

static void build_scene() {
    kit_init();
    cam = {v3(0, 4.5f, 0), -Z, X, UP, 640.f / 540};
    T_FAR = 3800;
    FOG_S = .0027f;
    FOG_H = 48;
    FOG_AMB = BLUE * .133f;
    AMB_SKY = BLUE * .43f;
    AMB_GND = MAGENTA * .064f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.57f, .71f, -.29f));
    SUN_COL = mix(BLUE, BCYA, .28f) * .64f;
    SUN_SOFT = .085f;
    DET_MAX = 48;
    VOL_LAMP_MIN = 2;
    EXPOSURE = 1.f;
    BLOOM = 1.61f;
    FIREFLY = 17;
    GROUND_USER = gates::water;
    USER_SURF = port::glazing;
    EMIT = sentinel::overhang;
    AIR_LIGHT = gates::mist;
    sentinel::skyPlate();
    gates::coast();
    gates::arch(0, 84, 31, 6.8f, 9, 86, 133);
    for (int s : {-1, 1}) {
        gates::gatehouse(s);
        for (int j = 0; j < 4; ++j) {
            float x = s * (167 + j * 104);
            gates::arch(x, 55, 13, 4.2f, 7, 52, 237 + j);
            V3 a = gates::at(x + 52 * s, -2);
            pen(M_STONE, gates::stone);
            cyl(a, a + UP * 30, 8);
            pen(M_PANEL, gates::copper);
            cyl(a, a + UP * 8, 11);
            port::needle(a + UP * 30, 11, .82f, true);
        }
    }
    gates::pilot();
}
