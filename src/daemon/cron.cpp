// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define CUSTOM_SKY
#define DAEMON_SHIFT (65.f / 540)
#include "crane.h"
#include "harbour.h"

namespace canal {
using namespace port;
const float focal = 560, eyeHeight = 9.5f;
const V3 foot = {-12.4f, 0, -62};
const V3 zinc = mix(BLUE, BG, .77f), brick = mix(RED, BLUE, .53f) * .48f;
static V3 reflection(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.15f)
        return {};
    float t = (-62 - o.z) / d.z;
    if (t < 0 || t > dist)
        return {};
    V3 p = o + d * t;
    float x = 480 + p.x * focal / 62, y = 335 - (p.y - eyeHeight) * focal / 62;
    if (x < 0 || x >= 960 || y < 0 || y > 423)
        return {};
    V3 c = night::read(x, y);
    float mantle = sq((x - 408) / 79) + sq((y - 224) / 52);
    float shade = .91f * sm(1.31f, .38f, mantle);
    tr = (1 - shade) * (1 - .76f * sm(.008f, .28f, lum(c)));
    c += night::iris * (.041f * shade);
    return c;
}
static void waves(V3 p, float dist, Surf &s) {
    float x = p.x, z = p.z;
    float warp = 2.1f * fbm2(x * .33f, z * .44f, 4);
    float slope = (fbm2(.47f * x, z * 2.28f + warp, 5) - .5f) * .048f;
    float lean = (fbm2(x * 1.02f - .33f * z, z * 1.97f, 4) - .5f) * .027f;
    V3 n = {lean, 1, slope};
    // Nested rings from the planted foot and the last two falling drops.
    for (int k = 0; k < 3; k++) {
        V3 q = p - (k == 0 ? foot : k == 1 ? v3(7, 0, -61) : v3(5.1f, 0, -63.4f));
        float r = len(q), reach = k ? 3 : 13;
        if (r >= reach)
            continue;
        float u = r * (k ? 12 : 4.5f) + .49f * warp;
        float fade = sm(reach, 0, r);
        n += q * (sinf(u) * .038f * fade / (r + .005f));
        s.emis += mix(RED, YELLOW, .62f) *
                  ((k ? .44f : 1.56f) * sq(fade) * powf(sat(cosf(u)), 9) * (.52f + .57f * lean));
    }
    s.n = norm(n);
    s.alb = LBG * .5f;
    s.refl = .17f;
    s.rough = .023f;
}
static void finish(const Prim &pr, const Hit &hit, V3 p, V3 d, float depth, Surf &s) {
    if (pr.mat != M_USER + 2) {
        glazing(pr, hit, p, d, depth, s);
        return;
    }
    // The outer glass carries a faint horizontal fluting, with the
    // hottest spot on the inner mantle and an amber roll-off to the rim.
    float v = (p.y - pr.c.y) / 1.18f, u = fabsf(dot(d, hit.n));
    float hot = powf(u, 3) * (1 - .65f * sq(v));
    float band = .94f + .06f * cosf(37 * v);
    s.emis = mix(ORANGE, BYEL, .58f * hot) * ((.57f + 2.54f * hot) * band * pr.par);
}
static void lampPost(V3 q, bool lit, bool strike) {
    V3 a = q + UP * 9.53f;
    pen(M_PANEL, metal);
    rcone(q, a - UP * 1.3f, .235f, .109f);
    for (float h : {.28f, .98f, 1.19f, 1.48f, 6.8f, 7.9f, 8.56f}) {
        float r = h < 2 ? .44f : .27f;
        cyl(q + UP * (h - .11f), q + UP * h, r);
        pen(M_PLAIN, brass);
        ring(q + UP * h, UP, r, .047f);
        pen(M_PANEL, metal);
    }
    cyl(q, q + UP, .363f);
    for (int i = 0; i < 6; i++) {
        V3 v = spoke(i * PI / 3);
        pen(M_PLAIN, brass * .69f);
        if (lit)
            penEmis = amber * .31f;
        strand({a - UP * 2.18f + v * .12f, a - UP * 1.66f + v * .53f, a - UP + v * .74f, a + v * .81f,
                a + UP + v * .56f, a + UP * 1.47f + v * .09f},
               .05f);
        rcone(a - UP * 1.67f + v * .53f, a - UP * 1.27f + v * .97f, .086f, .027f);
    }
    pen(M_PANEL, metal);
    dome(a + UP * .92f, v3(.89f, .61f, .89f));
    rcone(a + UP * 1.52f, a + UP * 1.99f, .147f, .028f);
    for (float h : {-.99f, .89f}) {
        pen(M_PLAIN, brass);
        ring(a + UP * h, UP, .76f, .085f);
        if (lit) {
            light(amber * .96f);
            ring(a + UP * (h * .91f), UP, .71f, .047f);
        }
    }
    if (lit) {
        pen(M_USER + 2, metal);
        penPar = strike ? 4.84f : 1.26f;
        lamp(a - UP * 2.19f + Z * 1.29f, amber * (strike ? 214 : 46), -UP, -.11f, .57f, .34f);
    } else
        pen(M_PLAIN, zinc, .23f, .12f);
    ell(a, v3(.68f, 1.18f, .68f));
}
// Upper storeys, slate dormers, roof combs and iron balconies.
static void house(V3 o, V3 along, V3 face, float w, float h, int seed, bool lit) {
    Rng r{hsh(seed)};
    auto at = [&](float x, float y, float z = 0) { return o + along * x + UP * y + face * z; };
    float yaw = atan2f(along.z, along.x);
    float pitch = w * (.43f + .8f * r.f());
    V3 wall = mix(zinc, brick, r.f()) * (.6f + .96f * r.f());
    V3 roof = mix(metal, RED * .13f, r.f());
    flats(o - face * (w * .79f), w, h, yaw, wall, lit ? 1.34f : .77f, lit ? .26f : .109f, false);
    pen(M_PANEL, roof);
    V3 top = at(0, h + pitch, -.78f * w);
    for (int sign : {-1, 1}) {
        V3 eave = at(sign * (w + .35f), h, -.78f * w);
        beam(eave, top, .175f, .78f * w + .43f);
        beam(eave + face * (.78f * w + .42f), top + face * (.78f * w + .42f), .19f, .083f);
        for (int k = 0; k < 6; k++) {
            float z = .18f - k * .285f * w;
            rcone(at(sign * (w + .35f), h + .18f, z), at(0, h + pitch + .18f, z), .065f, .065f);
        }
    }
    pen(M_STONE, wall);
    for (float z : {0.f, -1.58f * w}) {
        Prim g = base();
        g.type = TRI;
        g.c = at(-w, h, z);
        g.U = along * (2 * w);
        g.Vv = along * w + UP * pitch;
        g.Wv = face;
        prims.push_back(g);
    }
    pen(M_PANEL, metal);
    beam(at(-w, h - .2f), at(w, h - .2f), .14f, .26f);
    for (int s : {-1, 1})
        cyl(at(s * (w - .18f), 0, .12f), at(s * (w - .18f), h, .12f), .087f);
    V3 vent = at(w * .53f, h + pitch * .91f, -w);
    boxY(vent, v3(.51f, pitch * .69f, .58f), yaw);
    boxY(vent + UP * (pitch * .67f), v3(.63f, .19f, .69f), yaw);
    for (int s : {-1, 1}) {
        V3 p = vent + along * (s * .26f) + UP * (pitch * .68f);
        cyl(p, p + UP * .96f, .19f);
    }
    V3 eye = at(0, h + .37f * pitch, .075f);
    float rad = .12f * w;
    pen(M_PLAIN, brass);
    ring(eye, face, rad, .094f, 30);
    if (lit && r.f() < .48f)
        light(ORANGE * 1.43f);
    else
        pen(M_PLAIN, metal);
    cyl(eye - face * .17f, eye, rad);
    pen(M_PLAIN, metal);
    for (auto ax : {along, UP})
        cyl(eye - ax * rad + face * .02f, eye + ax * rad + face * .02f, .047f);
    for (float y = 3.3f; y < h - 2; y += 3.37f) {
        if (r.f() < .44f)
            continue;
        float width = w * (.6f + .38f * r.f());
        pen(M_PANEL, metal);
        beam(at(-width, y, .56f), at(width, y, .56f), .116f, .69f);
        for (float x = -width; x < width; x += .44f)
            cyl(at(x, y, 1.14f), at(x, y + 1.27f, 1.14f), .039f);
        for (float m : {.49f, 1.23f})
            cyl(at(-width, y + m, 1.14f), at(width, y + m, 1.14f), .056f);
        for (int sign : {-1, 1}) {
            cyl(at(sign * width, y + 1.23f), at(sign * width, y + 1.23f, 1.14f), .049f);
            beam(at(sign * width * .87f, y - 1), at(sign * width * .87f, y, 1.15f), .093f, .07f);
        }
    }
    if (lit) {
        float end = w * .84f;
        light(mix(RED, YELLOW, r.f()) * (.28f + .59f * r.f()));
        V3 tint = penEmis;
        for (float x = -end; x < end - .6f; x += 1.25f) {
            light(tint * (.46f + .6f * r.f()));
            beam(at(x, 1.13f, .07f), at(x + .97f, 1.13f, .07f), .81f, .086f);
            pen(M_PANEL, metal);
            beam(at(x, 1.65f, .17f), at(x + .99f, 1.65f, .17f), .034f, .044f);
            cyl(at(x + .5f, .32f, .17f), at(x + .5f, 1.95f, .17f), .029f);
            beam(at(x - .07f, .36f, .19f), at(x + 1.04f, .36f, .19f), .068f, .18f);
            for (int j = 0; j < 6; j++) {
                float h = .1f + sq(r.f()) * .54f;
                cyl(at(x + .12f + j * .138f, .4f, .21f), at(x + .12f + j * .138f, .4f + h, .21f), .044f);
            }
        }
        pen(M_PANEL, brick);
        beam(at(-end, 2.3f, .56f), at(end, 2.3f, .56f), .13f, .98f);
        stripe(at(-end, 2.21f, 1.52f), at(end, 2.21f, 1.52f), .049f, ORANGE * 3);
        for (int i = -1; i <= 1; i += 2) {
            V3 q = at(i * end, 1.86f, 1.29f);
            pen(M_PLAIN, metal);
            cyl(q, q + UP * .52f, .045f);
            pin(q, .14f, YELLOW * 4);
        }
        lamp(at(0, 1.82f, 2.1f), amber * 12);
    }
}
static void street(V3 a, V3 b, int seed, int side) {
    V3 along = norm(b - a), face = cross(along, UP);
    Rng r{hsh(seed)};
    float l = len(b - a);
    pen(M_STONE, zinc);
    penPar = 1.16f;
    beam(a - face * 14 - UP * 1.73f, b - face * 14 - UP * 1.73f, 1.65f, 14);
    pen(M_PANEL, metal, .11f, .14f);
    beam(a - face * 2.7f, b - face * 2.7f, .14f, 2.89f);
    for (float j = 0; j < l; j += 3.5f) {
        V3 p = a + along * j;
        pen(M_PLAIN, metal);
        cyl(p - UP * 2.8f, p + UP * .63f, .21f);
        cyl(p + UP * .38f, p + UP * .71f, .27f);
        if (j + 3.5f < l)
            swag(p + UP * .47f, p + UP * .47f + along * 3.5f, .41f, .047f);
        if (r.f() < .26f)
            ring(p - UP * .51f + face * .41f, face, .52f, .184f);
    }
    for (float j = side == 1 ? 0 : 4; j < l; j += side == 0 ? 13 : 11.5f) {
        if (seed == 432 || (seed == 23 && (j < 60 || j > 99)) || (seed == 321 && (j < 19 || j > 65)))
            continue;
        V3 p = a + along * j;
        if (seed == 23 && p.x < 0)
            p.x -= 4.7f;
        lampPost(p, side < 1 || j == 0, side == 1 && j == 0);
    }
    for (float j = 0; j < l;) {
        float w = 3.44f + 3.56f * r.f(), h = (3 + roundf(3 * r.f())) * 3.36f;
        V3 o = a + along * (j + w) - face * (6.1f + r.f());
        if (seed == 321 && j > 38)
            h *= .73f;
        house(o, along, face, w, h, seed + int(j), side < 1 && r.f() > .33f);
        j += 2 * w + .41f + r.f() * .71f;
    }
}
static void tower() {
    V3 origin = {55, 5, -119};
    auto c = [&](float y) { return origin + UP * y; };
    flats(c(0), 7, 41, 0, zinc, 1.2f, .28f, false);
    pen(M_STONE, zinc);
    box(c(43), v3(7, 8, 6));
    for (float y : {32.f, 35.f, 49.f, 50.f, 51.8f}) {
        pen(M_PANEL, metal);
        box(c(y), v3(7.81f, .39f, 6.81f));
        light(amber * .93f);
        box(c(y - .4f), v3(7.82f, .038f, 6.82f));
    }
    for (int side : {-1, 1}) {
        pen(M_PANEL, brass * .37f);
        penEmis = ORANGE * .044f;
        V3 v = X * (side * 6.48f) + Z * 6;
        cyl(c(0) + v, c(53) + v, .48f);
        rcone(c(51) + v, c(57) + v, .79f, .053f);
        pin(c(57) + v, .18f, ORANGE * 3);
    }
    V3 dial = c(42) + Z * 6.53f;
    light(mix(ORANGE, FG, .58f) * 2.4f);
    cyl(dial - Z * .64f, dial, 5.27f);
    pen(M_PANEL, brass * .56f);
    penEmis = amber * .16f;
    for (float rad : {3.92f, 4.89f, 5.36f})
        ring(dial, Z, rad, rad > 5 ? .34f : .084f, 76);
    for (int i = 0; i < 60; i++) {
        float a = i * PI / 30;
        V3 v = UP * cosf(a) + X * sinf(a);
        pen(M_PLAIN, metal);
        cyl(dial + v * (i % 5 ? 4.51f : 3.65f), dial + v * 4.86f, i % 5 ? .054f : .146f);
        if (i % 5 == 0)
            pin(dial + v * 5.39f + Z * .35f, .154f, BYEL * 4);
    }
    pen(M_PLAIN, metal);
    V3 ax = dial + Z * .19f;
    rcone(ax - UP * .75f, ax + UP * 4.14f, .18f, .083f);
    rcone(ax + X * .72f, ax - X * 3.13f, .27f, .15f);
    sph(ax, .45f);
    for (int i = 0; i < 12; i++) {
        V3 v = spoke(i * PI / 6) * 5.76f;
        V3 last = c(59) + v * 1.13f;
        for (int j = 1; j <= 17; j++) {
            float u = PI * .5f * j / 17;
            V3 cur = c(59 + 7.43f * sinf(u)) + v * (1.13f * cosf(u));
            stripe(last, cur, .062f, ORANGE * .97f);
            last = cur;
        }
        stripe(c(52) + v * .87f, c(58) + v * .87f, .14f, ORANGE * .45f);
        pen(M_PANEL, brass * .44f);
        cyl(c(52) + v, c(59) + v, .33f);
        pen(M_PLAIN, zinc);
        rcone(c(59) + v, c(70), .27f, .067f);
    }
    pen(M_PANEL, metal);
    cyl(c(52), c(59), 4.3f);
    dome(c(59), v3(6.5f, 7.41f, 6.5f));
    for (float h : {53.f, 58.f, 59.f}) {
        light(amber * 1.93f);
        ring(c(h), UP, 6.23f, .122f, 56);
    }
    pen(M_PANEL, brass);
    rcone(c(64), c(70), 1.06f, .066f);
    pin(c(70), .26f, RED * 6);
}
static void town() {
    Rng r{444};
    for (int i = 0; i < 280; i++) {
        float z = 149 + 435 * r.f(), x = (r.f() - .5f) * z * 1.84f;
        float h = z * (.068f + .16f * sq(r.f()) + .062f * cosf(x * .028f));
        h *= 1 - .52f * night::gauss((x / z + .162f) * 5);
        V3 o = {x, 0, -z};
        float w = 5 + 8 * r.f();
        flats(o, w, h, .21f * r.f(), slate, .84f, .19f, r.f() < .31f);
        if (i % 3 == 0)
            needle(o + UP * h, 9 + 12 * r.f(), .4f, i % 6 == 0);
    }
    tower();
    street({-71, 2.5f, -98}, {46, 2.5f, -98}, 23, 0);
    street({-26, 2.5f, -22}, {-21, 2.5f, -98}, 321, -1);
    street({20.866f, 2.5f, -57}, {19.6f, 2.5f, -12}, 77, 1);
    street({39, 2.5f, -98}, {20.866f, 2.5f, -57}, 432, 0);
    // Near bank, cast balusters and a short flight of steps to the water.
    pen(M_PANEL, zinc, .29f, .059f);
    beam({-21, 1, -23}, {-9, 1, -23}, 1.44f, 6);
    for (int j = 0; j < 9; j++)
        box({-9 + .38f * j, 1.06f - .24f * j, -23}, v3(.214f, 1.38f, 5.9f));
    for (int j = 0; j < 15; j++) {
        V3 q = {-20 + j * .79f, 2.41f, -28.8f};
        pen(M_PANEL, metal);
        cyl(q, q + UP * 1.44f, .062f);
        sph(q + UP * 1.17f, .104f);
        if (j < 14)
            for (float y : {.42f, 1.41f})
                cyl(q + UP * y, q + UP * y + X * .791f, .061f);
    }
    for (int j = 0; j < 9; j++) {
        V3 q = {-9.1f + .38f * j, 2.44f - .24f * j, -28.8f};
        pen(M_PANEL, metal);
        cyl(q, q + UP * 1.41f, .061f);
        if (j != 8)
            for (float y : {.42f, 1.41f})
                cyl(q + UP * y, q + UP * (y - .24f) + X * .382f, .061f);
        if (j == 0 || j == 8) {
            cyl(q, q + UP * 1.51f, .17f);
            ring(q + UP * 1.43f, UP, .18f, .058f);
            pin(q + UP * 1.65f, .22f, amber * 3);
            lamp(q + UP * 1.37f + Z * .36f, ORANGE * 7);
        }
    }
    lampPost({-20.7f, 2.44f, -28.8f}, true, false);
    lamp({-16, 5, -27}, ORANGE * 22);
    lamp({-12, 14, -60}, ORANGE * 243, -UP, -2, -2, 2);
}
} // namespace canal
static V3 sky(V3 d) {
    using namespace night;
    if (d.z >= -.15f)
        return BLUE * .11f;
    float x = 480 - 560 * d.x / d.z, y = 335 + 560 * d.y / d.z;
    return vault(x, y + 81) * 1.17f + BLUE * .015f + MAGENTA * (.036f * gauss((y - 248) / 97));
}
static void build_scene() {
    kit_init();
    cam = {v3(0, 9.5f, 0), -Z, X, UP, 560.f / 540};
    FOG_S = .0029f;
    FOG_H = 69;
    FOG_AMB = mix(BLUE, MAGENTA, .07f) * .201f;
    T_FAR = 1300;
    AMB_SKY = BLUE * .45f;
    AMB_GND = MAGENTA * .061f;
    SUN_ON = true;
    SUN_COL = mix(BYEL, BLUE, .65f) * .56f;
    SUN_DIR = norm(v3(-.68f, .78f, -.32f));
    FOG_ALB = mix(BLUE, BCYA, .43f);
    SUN_SOFT = .14f;
    VOL_LAMP_MIN = 3;
    BLOOM = 1.22f;
    FIREFLY = 19;
    GROUND_USER = canal::waves;
    USER_SURF = canal::finish;
    EMIT = canal::reflection;
    night::scale = std::clamp(2 * image_width / 960, 3, 5);
    night::plate.w = 960 * night::scale;
    night::plate.h = 432 * night::scale;
    night::plate.p.resize(night::plate.w * night::plate.h);
    night::crane();
    canal::town();
}
