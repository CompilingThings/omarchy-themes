// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define CUSTOM_SKY
#define DAEMON_SHIFT 0.f
#define DAEMON_GROUND false
#include "tidepool.h"
#include "harbour.h"

namespace roofs {
using namespace port;
const float focal = 462;
static V3 at(float x, float y, float depth) {
    return cam.pos + (cam.fwd * focal + cam.right * (x - 480) + cam.up * (270 - y)) * (depth / focal);
}
static V3 midnight(float x, float y) {
    using night::gauss;
    float a = fbm2(x * .006f, y * .009f, 6);
    float h = (y - 321) + .00083f * sq(x - 570) + a * 47;
    float b = fbm2(x * .013f + 1.8f * a, h * .031f, 6);
    float n = fbm2(x * .014f + 2.5f * b, h * .019f + 2.38f * a + 1.3f * b, 8);
    V3 c = mix(BG * .65f, BLUE * .138f, sm(0, 453, y));
    c += night::iris * (.045f + .24f * gauss((h - 35) / 117) * b);
    float spiral = gauss((h - 107 * b) / 68);
    c += mix(MAGENTA, RED, .27f) * (.38f * sq(n) * spiral);
    c = mix(c, night::iris * .081f, sm(.48f, .72f, n) * spiral);
    c += mix(RED, BLUE, .46f) * (.27f * sm(355, 492, y));
    return c;
}
// The parent flies far above the city. The young pass in front of
// the buildings and take their light all the way to glass or metal.
static Img firmament;
static void nightfall() {
    using namespace night;
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = midnight((i + .5f) / scale, (j + .5f) / scale);
    Rng r{828};
    for (int i = 0; i < 5400; i++) {
        P p = pt(960 * r.f(), 480 * r.f());
        V3 tint = mix(BCYA, FG, r.f()) * ((.14f + 3.7f * sq(sq(r.f()))) * sm(4, 52, p.y));
        if (i % 104 == 0)
            gem(p, .25f + .38f * r.f(), tint * 2.7f, 1.64f);
        else
            dotlight(p, .045f + .16f * sq(r.f()), tint);
    }
    manta();
    firmament = std::move(plate);
    plate.w = firmament.w;
    plate.h = firmament.h;
    plate.p.assign(size_t(plate.w) * plate.h, V3{});

    brood();
}
// Striped chimney pots on tall masonry blocks.
static void stack(V3 q, float height, float w, bool on) {
    pen(M_STONE, mix(RED * .22f, slate, .76f));
    penPar = .47f;
    box(q - UP * (height * .5f + .31f), v3(w * .79f, height * .5f, w * .69f));
    for (float y : {.51f, .69f, 1.51f}) {
        pen(M_PANEL, metal);
        box(q - UP * y, v3(w, .084f, w * .87f));
    }
    for (int i = 0; i < 13; i++) {
        float y = .96f + i * .46f;
        if (y > height)
            break;
        pen(M_PANEL, slate);
        box(q - UP * y, {.798f * w, .018f, .705f * w});
        for (int j = -1; j <= 1; j++) {
            V3 m = q - UP * (y + .24f) + X * ((j * .52f + (i % 2 ? .21f : 0)) * w);
            box(m + Z * (.689f * w), {.018f, .23f, .017f});
        }
    }
    for (int i : {-1, 0, 1}) {
        V3 a = q + X * (i * .59f * w);
        pen(M_TANK, brass * .57f);
        cyl(a - UP * .62f, a, .18f * w);
        for (float y : {.046f, .19f, .51f})
            ring(a - UP * y, UP, .19f * w, .045f, 18);
        if (on && i == 0) {
            light(ORANGE * 5);
            cyl(a - UP * .041f, a + UP * .042f, .2f * w);
            lamp(a + UP * .51f, BYEL * 41);
            lamp(a + Z * (w * .9f) - UP * .26f, ORANGE * 5);
            lamp(a + Z * (w * 1.82f) - UP * 1.91f + X, ORANGE * 16);
            light(ORANGE * 1.28f);
            box(a - UP * .615f, v3(w * 1.01f, .025f, w * .88f));
            for (int j = 0; j < 43; j++) {
                float h = h1(23 + j) * 2.86f;
                V3 p = a + UP * h + X * ((h1(j) - .5f) * (.48f + h * .28f)) + Z * ((h1(j * 17) - .5f) * .75f);
                pin(p, .007f + .023f * h1(j * 7), mix(ORANGE, FG, h1(j * 4)) * (3.3f - h));
            }
        }
    }
}
static void aerial(V3 top, float h, bool lit) {
    pen(M_TANK, slate);
    rcone(top - UP * h, top, .16f, .041f);
    for (float u : {.19f, .35f, .71f}) {
        V3 a = top - UP * (u * h);
        pen(M_PANEL, brass * .72f);
        cyl(a - X * (u * h * .51f), a + X * (u * h * .51f), .057f);
        for (int j = -3; j <= 3; j++) {
            V3 b = a + X * (u * h * .16f * j);
            cyl(b - Z * .52f, b + Z * .52f, .025f);
            if (j % 3 == 0 && lit)
                pin(b, .078f, RED * 3.4f);
        }
    }
    if (lit) {
        pin(top, .157f, YELLOW * 9);
        lamp(top + Z * .58f, ORANGE * 36);
    }
}
static void rooftop(V3 o, float w, int seed) {
    Rng r{unsigned(seed)};
    float y = seed == 29 ? 5 : 2.51f + 3.4f * r.f();
    V3 tint = mix(slate, RED * .29f, r.f());

    flats(o - UP * 47, w, 47, 0, tint, 1.8f, .21f, false);
    pen(M_PANEL, mix(RED * .18f, metal, r.f()), .11f, .23f);
    for (float side : {-1.f, 1.f}) {
        V3 e = o + X * ((w + .52f) * side);
        V3 a = o + UP * y;
        beam(e, a, .12f, w * .91f);
        for (int k = 0; k < 13; k++) {
            V3 v = Z * (w * (.91f - k * .15f));
            cyl(a + v + UP * .128f, e + v + UP * .128f, .048f);
        }
        beam(e + Z * (w * .9f), a + Z * (w * .9f), .21f, .17f);
        pen(M_STONE, tint);
        Prim g = base();
        g.type = TRI;
        g.c = o - X * w + Z * (.79f * w * side);
        g.U = X * (2 * w);
        g.Vv = X * w + UP * y;
        g.Wv = Z;
        prims.push_back(g);
        V3 q = o + X * (side * (w - .21f)) + Z * (w * .79f);
        pen(M_PANEL, metal);
        cyl(q - UP * 29, q, .105f);
        cyl(q - Z * (1.66f * w), q + Z * (w * .093f), .148f);
        for (float v : {.21f, .5f}) {
            beam(q - UP * v - X * (w * 2) * side, q - UP * v, .096f, .21f);
        }
    }
    V3 window = o + UP * (y * .37f) + Z * (.79f * w + .047f);
    if ((seed % 4 == 1 && seed != 29) || seed == 115) {
        for (int i : {-1, 1}) {
            V3 p = window + X * (i * y * .17f);
            pen(M_PANEL, slate);
            box(p, v3(.137f * y, .28f * y, .16f));
            light(ORANGE * (.87f + .52f * h1(i + seed)));
            box(p + Z * .168f, v3(y * .111f, y * .23f, .013f));
            pen(M_PLAIN, metal);
            box(p + Z * .2f, v3(y * .114f, .042f, .026f));
            box(p + Z * .2f, v3(.032f, y * .23f, .025f));
        }
    } else if (seed % 2 == 0 || seed == 11) {
        pen(M_PANEL, slate);
        penPar = .49f;
        if (seed == 11) {
            light(ORANGE * 1.58f);
            box(window + Z * .185f, {.67f, .72f, .01f});
            pen(M_PANEL, metal);
        }
        box(window, {.77f, .85f, .182f});
        for (int i = -5; i <= 5; i++)
            box(window + UP * (i * .13f) + Z * .19f, {.68f, .039f, .083f});
    } else {
        pen(M_PANEL, brass);
        ring(window, Z, .268f * y, .121f, 38);
        light(mix(ORANGE, RED, r.f()) * (.29f + 2.31f * sq(r.f())));
        cyl(window - Z * .082f, window, .257f * y);
        pen(M_PANEL, metal);
        for (int i = 0; i < 5; i++) {
            float a = i * PI / 5;
            V3 b = (UP * cosf(a) + X * sinf(a)) * (.26f * y);
            cyl(window - b, window + b, .039f);
        }
    }
    if (seed == 115 || seed == 11 || seed == 29) {
        // Brass finials, recessed soffits and little corbels below the overhang.
        V3 e = o + Z * (.91f * w);
        pen(M_TANK, brass);
        cyl(e + UP * (y - .12f), e + UP * (y + .84f), .067f);
        sph(e + UP * (y + .7f), .132f);
        for (float d : {-1.f, 1.f}) {
            V3 a = e + X * (d * (w + .44f)), b = e + UP * y;
            pen(M_PANEL, brass * .47f);
            for (int j = 0; j < 17; j++) {
                float u = (j + .13f) / 17;
                V3 c = mix(a, b, u);
                beam(c - UP * .27f + Z * .042f, c - UP * .27f - Z * (.18f * w), .14f, .087f);
            }
            stripe(a + Z * .161f, b + Z * .161f, .026f, ORANGE * .57f);
        }
        lamp(e + UP * .66f + Z * 1.8f, amber * 8);
    }
    if (seed != 29 && r.f() < .51f)
        stack(o + X * (.66f * w) + UP * (y * .61f + 1.8f), 4, 1.28f, false);
}
static void town() {
    Rng r{348};
    for (int i = 0; i < 225; i++) {
        float x = 960 * r.f(), z = 120 + 496 * r.f();
        V3 a = at(x, 494 - 76 * sq(r.f()), z);
        float w = 4.4f + r.f() * 11;
        flats(a - UP * 166, w, 166, .68f * r.f(), slate, 1.7f, .27f, i % 6 == 0);
        pen(M_PANEL, metal);
        if (i % 5 == 0)
            dome(a, v3(w * .71f, w * .49f, w * .71f));
        if (i % 3 == 0)
            needle(a, 9 + 22 * r.f(), .51f, i % 9 == 0);
    }
    for (int i = 0; i < 23; i++) {
        float x = r.f() * 1060 - 50;
        float z = 53 + 55 * r.f();
        V3 a = at(x, 489 + r.f() * 51 - sq((x - 480) / 480) * 68, z);
        rooftop(a, 4.3f + 5 * r.f(), i + 431);
    }
    V3 left = at(63, 336, 26), right = at(833, 341, 34);
    rooftop(left - UP * 9.6f - X * 2.2f, 7, 78);
    rooftop(right - UP * 8.4f + X * 1.9f, 6.2f, 17);
    rooftop(at(277, 510, 32), 5.9f, 11);
    rooftop(at(695, 528, 29), 6.1f, 115);
    V3 window = at(440, 446, 44);
    rooftop(window - UP * 1.85f - Z * (.79f * 5.68f), 5.68f, 29);
    lamp(window + Z * .93f, amber * 13);
    stack(left, 9.8f, 1.23f, true);
    stack(at(262, 416, 32), 7.3f, 1.26f, true);

    aerial(right, 11, true);
    aerial(at(727, 412, 29), 8.7f, true);
    aerial(at(955, 246, 31), 22, false);
    aerial(at(157, 371, 38), 18, false);
    // A high tension span with oblique droppers on the near gable.
    V3 anchor = at(945, 273, 31);
    pen(M_PANEL, metal);
    for (int j = 0; j < 3; j++) {
        V3 tip = at(955, 246, 31) - UP * (j * .49f + 1.1f);
        swag(tip, right - UP * (.44f * j + 1.27f), .86f + .28f * j, .031f, 28);
        swag(tip, anchor + X * 7 - UP * (j * .23f), .86f, .043f);
        cyl(tip - Z * .14f, tip + Z * .14f, .108f);
    }
    pen(M_PLAIN, metal);
    swag(right - UP * 5, at(727, 412, 29) - UP * 4.1f, 1.83f, .034f, 28);
    swag(left - UP * 3, at(157, 371, 38) - UP * 4, 2.3f, .034f, 28);
}
} // namespace roofs
static V3 sky(V3 d) {
    float z = dot(d, cam.fwd);
    if (z <= .08f)
        return BLUE * .048f;
    return night::sample(roofs::firmament, 480 + roofs::focal * dot(d, X) / z,
                         270 - roofs::focal * dot(d, cam.up) / z);
}
static V3 diving(V3 d, float) {
    float z = dot(d, cam.fwd);
    return night::read(480 + roofs::focal * dot(d, X) / z, 270 - roofs::focal * dot(d, cam.up) / z);
}
static void build_scene() {
    kit_init();
    V3 view = norm(v3(0, .52f, -1));
    cam = {v3(0, 18, 0), view, X, cross(X, view), roofs::focal / 540};
    T_FAR = 1200;
    FOG_S = .0041f;
    FOG_H = 132;
    FOG_AMB = BLUE * .121f;
    AMB_SKY = BLUE * .43f;
    AMB_GND = MAGENTA * .072f;
    SUN_ON = true;
    SUN_COL = mix(ORANGE, FG, .24f) * .87f;
    SUN_DIR = norm(v3(-.34f, .91f, -.3f));
    SUN_SOFT = .12f;
    BLOOM = 1.53f;
    FIREFLY = 18;
    USER_SURF = port::glazing;
    AIR_LIGHT = diving;
    roofs::nightfall();
    roofs::town();
}
