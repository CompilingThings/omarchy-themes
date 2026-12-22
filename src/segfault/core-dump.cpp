// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Core dump. Three planes of the register hang between its empty cheeks.
static constexpr float BLOOM_PROFILE[] = {.022f, .045f, .092f, .143f, .164f, .192f, .167f, .101f, .061f};
#include "fault/common.h"
#include "fault/night.h"

namespace core {
enum { CASE = BUS + 1, FLANGE, BOARD, DIE, IRIS, POST, PLAIN, ROCK };
static const V3 sunGold = mix(BRIGHT_GREEN, BRIGHT_CYAN, .226f);
static const V3 copper = mix(ACCENT, fire, .63f);
static const V3 steel = mix(silver, BRIGHT_CYAN, .41f);
static const V3 C = {2, 32, 0};
static Axes A = {{1, 0, 0}, Y, Z};
static V3 at(float x, float y, float z) { return C + A.pt(x, y, z); }
static V3 local(V3 p) { return {dot(p - C, A.x), dot(p - C, A.y), dot(p - C, A.z)}; }
static float gauss(float r) { return expf(-sq(r)); }

#include "fault/core-plain.h"

// The shell is cut in two. The large faces are deliberately left mostly
// bare to catch the luminous edges of the clouds.
static void cheek(int side, Rng &rng) {
    const float k = side;
    auto slab = [&](float x, float h, float w, int m, V3 c) {
        pen(m, c, .08f, .33f);
        A.add(at(k * x, 0, 0), {h, w, w});
    };
    slab(43.6f, 5.72f, 16.f, CASE, ink * .44f);
    slab(49.285f, .21f, 15.34f, FLANGE, ink * .29f);
    slab(49.52f, .09f, 14.31f, CASE, ink * .37f);
    slab(37.74f, .24f, 15.74f, FLANGE, LIGHT_FOREGROUND * .4f);
    slab(37.21f, .31f, 15.3f, FLANGE, ink * .45f);
    slab(36.71f, .2f, 15.38f, FLANGE, brass * .46f);
    slab(36.15f, .38f, 14.86f, CASE, ink);
    slab(35.5f, .29f, 13.28f, CASE, ink * .24f);
    for (int i = -1; i <= 1; ++i)
        for (int j = -1; j <= 1; ++j) {
            pen(FLANGE, ink * .29f, .08f, .41f);
            A.add(at(34.95f * k, i * 7.8f, j * 7.8f), {.29f, 3.8f, 3.8f});
            pen(BOARD, ink * .23f, .04f, .39f);
            A.add(at(34.64f * k, i * 7.8f, j * 7.8f), {.07f, 3.21f, 3.23f});
            for (int side : {-1, 1})
                for (int l = -5; l <= 5; ++l) {
                    float y = i * 7.8f + 2.67f * side, z = j * 7.8f + l * .44f;
                    pen(POST, brass * .32f, .091f, .23f);
                    A.add(at(34.56f * k, y, z), {.031f, .32f, .105f});
                    if ((l + 5 + side * (j + i)) % 5 == 0) {
                        luminous(l == -5 ? fire * .79f : brass * .45f);
                        A.add(at(34.5f * k, y, z), {.045f, .127f, .063f});
                    }
                }
        }
    // Inlaid glass window and three separated status bands.
    for (int j = -1; j <= 1; ++j) {
        float z = j * 7.41f;
        pen(FLANGE, ink * .33f, .06f, .32f);
        A.add(at(49.76f * k, 0, z), {.21f, 10.42f, 3.59f});
        pen(BOARD, ink * .32f, .077f, .41f);
        A.add(at(50 * k, 0, z), {.12f, 9.67f, 2.84f});
        for (int i = 0; i < 8; ++i) {
            luminous(i == 2 ? alarm * .53f : steel * .072f);
            A.add(at(50.16f * k, -8.28f + i * .53f, z), {.028f, .079f, .76f + .87f * rng.f()});
        }
    }
    // Spring fingers and the latch on each side of the rim.
    for (int i = 0; i < 4; ++i) {
        Axes B = A;
        B.tilt(0, i * PI * .5f);
        auto pos = [&](float x, float y, float z) { return C + B.pt(k * x, y, z); };
        for (int j = 0; j < 8; ++j) {
            float z = (j - 3.5f) * 3.46f;
            pen(POST, ink * (.6f + .4f * rng.f()), .12f, .36f);
            B.add(pos(36.4f, 14.27f, z), {1.1f, .49f, 1.67f});
            pen(POST, copper * .46f, .13f, .28f);
            for (int l = -3; l <= 3; ++l) {
                float u = z + .43f * l;
                B.add(pos(35.34f, 14.27f, u), {.11f, .38f, .136f});
                if (rng.f() > .36f) {
                    luminous(flame * (.28f + .92f * sq(rng.f())));
                    B.add(pos(35.21f, 14.27f, u), {.028f, .31f, .059f});
                }
                pen(POST, copper * .46f, .13f, .28f);
            }
            pen(POST, ink * 2, .12f, .3f);
            B.add(pos(38.4f, 15.99f, z), {.38f, .12f, 1.45f});
            luminous((j == 1 || j == 6 ? alarm * 2 : brass * .31f));
            B.add(pos(38.34f, 16.12f, z), {.041f, .015f, 1.32f});
        }
        for (int j : {-1, 1}) {
            float z = j * 13.99f;
            pen(FLANGE, ink * 1.16f, .11f, .27f);
            B.add(pos(43.48f, 16, z), {3.88f, .27f, 1.04f});
            pen(POST, DARK_FOREGROUND, .09f, .36f);
            B.add(pos(43.42f, 16.27f, z), {3.17f, .09f, .91f});
            pen(POST, ink * .3f, .08f, .36f);
            B.add(pos(43.42f, 16.36f, z), {2.78f, .035f, .46f});
            for (int l = -5; l <= 5; ++l) {
                pen(POST, ink * (1.4f + .85f * rng.f()), .12f, .42f);
                B.add(pos(43.42f + l * .48f, 16.42f, z), {.099f, .038f, .393f});
            }
        }
        for (int j = -1; j <= 1; ++j) {
            pen(FLANGE, ink * .23f, .071f, .27f);
            B.add(pos(44.41f, 16.016f, 6.8f * j), {2.96f, .079f, 3.29f});
            for (int l = -4; l <= 4; ++l) {
                pen(POST, ink * (.31f + .54f * rng.f()), .052f, .31f);
                B.add(pos(42.69f, 16.11f, 6.8f * j + l * .53f), {.57f, .051f, .162f});
                if (l == 2 || l == -3) {
                    luminous(j == 0 ? fire * .48f : steel * .21f);
                    B.add(pos(43.61f, 16.12f, 6.8f * j + l * .53f), {.22f, .023f, .061f});
                }
            }
            pen(POST, ink * 1.3f, .078f, .46f);
            B.add(pos(46.17f, 16.101f, 6.8f * j), {.32f, .066f, 2.65f});
        }
        for (float x : {37.37f, 36.84f, 35.93f}) {
            luminous(x > 37 ? flame * .78f : copper * .37f);
            B.add(pos(x, 15.48f, 0), {.042f, .046f, 15.5f});
        }
        for (int j = 0; j < 4; ++j) {
            float z = -9.3f + j * 6.2f;
            pen(FLANGE, ink * .76f, .09f, .26f);
            B.add(pos(35.01f, 12.57f, z), {.41f, .42f, 2.98f});
            for (int l = -5; l <= 5; ++l) {
                pen(POST, brass * .81f, .1f, .26f);
                B.add(pos(34.16f, 12.58f, z + l * .51f), {.52f, .19f, .139f});
            }
        }
    }
}

// A circuit is routed in four sectors, from each of the edges of the die
// to a rank of contacts. A second network returns to the outer rim.
static void wafer(float x, float size, int layer, Rng &rng) {
    const bool optical = layer == 2;
    const float scale = size / 13;
    const float die = optical ? 5.32f : 4.83f;
    const float depth = optical ? .33f : .21f;
    pen(BOARD, ink * .63f, .07f, .49f);
    if (layer != 1)
        A.add(at(x, 0, 0), {depth, size, size});
    // Two columns of memory beside the address bus.
    if (layer == 0) {
        for (int k : {-1, 1}) {
            for (int j = -2; j <= 2; ++j) {
                V3 p = at(x - depth, 4.15f * j, 5.91f * k);
                pen(FLANGE, ink * .38f, .087f, .33f);
                A.add(p, {.42f, 1.95f, 3.61f});
                pen(DIE, ink * .21f, .06f, .31f);
                A.add(p - A.x * .44f, {.13f, 1.49f, 3.16f});
                for (int l = -4; l <= 4; ++l) {
                    pen(POST, brass, .11f, .36f);
                    A.add(p + A.pt(-.13f, l * .37f, -3.62f * k), {.17f, .084f, .45f});
                    float y = 4.15f * j + l * .37f;
                    V3 c = mix(copper, flame, rng.f()) * (.31f + sq(rng.f()));
                    ray(at(x - depth - .1f, y, 1.94f * k), at(x - depth - .1f, y, 1.16f * k), .052f, c);
                    luminous(c * (.57f + sq(rng.f()) * 2));
                    A.add(p + A.pt(-.58f, l * .3f, -2.49f * k), {.017f, .079f, .33f});
                }
            }
            for (int j = -6; j <= 6; ++j) {
                float z = j * .23f;
                float y = 10.34f;
                V3 c = (j == 0 ? sunGold * 1.4f : brass * (.18f + .79f * sq(rng.f())));
                if (k > 0)
                    ray(at(x - depth - .13f, -y, z), at(x - depth - .13f, y, z), .038f, c);
                z = 10.53f * k + j * .123f;
                ray(at(x - depth - .1f, -y, z), at(x - depth - .1f, y, z), .029f, c);
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        Axes B = A;
        B.tilt(0, i * PI * .5f);
        auto pos = [&](float h, float u, float v) { return C + B.pt(x - depth - h, u * scale, v * scale); };
        auto block = [&](float h, float u, float v, float w, float l, float b) {
            B.add(pos(h, u, v), {w, l * scale, b * scale});
        };
        // Armoured edge. Leave windows between the banks of pins.
        pen(POST, copper * .74f, .12f, .29f);
        block(-depth, 12.98f, 0, depth + .091f, .168f, 13.13f);
        luminous((layer == 0 ? copper * .79f : optical ? flame * 2.1f : sunGold * .86f));
        block(-depth, 13.152f, 0, .079f, .021f, 13.08f);
        block(.099f, 12.863f, 0, .033f, .051f, 12.81f);
        for (int j = -4; j <= 4; ++j) {
            pen(POST, ink * 1.5f, .1f, .29f);
            block(-depth, 13.04f, j * 2.57f, depth + .17f, .26f, 1.12f);
            for (int k = -3; k <= 3; ++k) {
                luminous((j % 3 == 0 ? sunGold : brass) * (.32f + 1.56f * sq(rng.f())));
                block(-depth, 13.31f, j * 2.57f + k * .28f, .19f, .034f, .072f);
            }
        }
        for (int j = 0; j < 6; ++j) {
            float v = (j - 2.5f) * 3.94f;
            pen(POST, ink * 2.2f, .075f, .34f);
            block(.056f, 11.92f, v, .12f, .48f, 1.86f);
            for (int k = -4; k <= 4; ++k) {
                float w = v + k * .39f;
                luminous(mix(brass, sunGold, rng.f()) * (.22f + 1.62f * sq(rng.f())));
                block(.184f, 11.97f, w, .036f, .31f, .101f);
            }
        }
        // Fan-out, with plated bends and isolated signal peaks.
        int m = layer == 0 ? 0 : optical ? 22 : 15;
        for (int j = -m; j < m; ++j) {
            float r = (j + .5f) / m, u = r * die, v = r * 10.26f;
            float a = die + .44f + (1 - fabsf(r)) * .81f + h2((j + 24) / 6, i + layer) * .38f;
            float b = a + fabsf(v - u);
            float end = 11.28f;
            float w = .043f + sq(rng.f()) * .026f;
            V3 tint = mix(copper, flame, rng.f());
            float power = .21f + 1.43f * sq(rng.f());
            if ((j + 2 * m) % 6 == 2) {
                power = 3.66f;
                tint = sunGold;
            }
            V3 p[] = {pos(.034f, die, u), pos(.034f, a, u), pos(.034f, b, v), pos(.034f, end, v)};
            for (int k = 1; k < 4; ++k) {
                ray(p[k - 1], p[k], w, tint * power);
                if (k == 2 && j % 5 == 0) {
                    float t = h2(i, j) * .58f;
                    ray(mix(p[1], p[2], t), mix(p[1], p[2], t + .22f), w * 1.28f, sunGold * 4.7f);
                }
                light(p[k], w, tint * power);
            }
            float q = mixf(b, end, .37f + .61f * rng.f());
            if (rng.f() > .38f) {
                pen(POST, ink * 2, .12f, .34f);
                block(.09f, q, v, .072f, .29f, .15f);
                luminous(tint * power * 1.18f);
                block(.165f, q, v, .016f, .161f, .089f);
            }
            if (rng.f() > .71f)
                light(pos(.104f, b, v), w * 1.6f, sunGold * 4.3f);
        }
        // Corner keepers, screws, and heat spreaders on the return path.
        pen(FLANGE, ink * .46f, .085f, .41f);
        block(.21f, 11.86f, 11.86f, .36f, .92f, .92f);
        pen(POST, brass * .9f, .079f, .32f);
        cyl(pos(.49f, 11.86f, 11.86f), pos(.65f, 11.86f, 11.86f), .53f);
        pen(POST, ink * .24f, .081f, .31f);
        cyl(pos(.65f, 11.86f, 11.86f), pos(.69f, 11.86f, 11.86f), .32f);
        light(pos(.69f, 11.86f, 11.86f), .187f, brass * 3);
        if (layer == 0)
            continue;
        if (optical)
            for (int j = -1; j <= 1; ++j) {
                pen(FLANGE, ink * .81f, .11f, .32f);
                block(.096f, 9.58f, j * 4.76f, .27f, .87f, 1.74f);
                pen(DIE, brass * .4f, .085f, .3f);
                block(.391f, 9.58f, j * 4.76f, .04f, .71f, 1.49f);
            }
        pen(POST, brass * .91f, .091f, .31f);
        for (int j = -10; j <= 10; ++j)
            block(.27f, die - .14f, j * die * .091f, .126f, .42f, .08f);
    }
    if (layer == 0)
        return;
    float w = die * scale;
    pen(FLANGE, ink * .8f, .12f, .25f);
    A.add(at(x - depth - .45f, 0, 0), {.51f, w, w});
    pen(POST, brass * .76f, .084f, .3f);
    A.add(at(x - depth - 1, 0, 0), {.073f, w * .944f, w * .944f});
    pen(DIE, ink * .63f, .1f, .36f);
    A.add(at(x - depth - 1.11f, 0, 0), {.074f, w * .86f, w * .86f});
    if (optical) {
        pen(IRIS, ink * .32f, .12f, .31f);
        cyl(at(x - depth - 1.17f, 0, 0), at(x - depth - 1.49f, 0, 0), w * .84f);
        for (int j = 0; j < 24; ++j) {
            float t = j * PI / 12;
            V3 p = at(x - depth - 1.47f, w * .798f * sinf(t), w * .798f * cosf(t));
            pen(POST, ink, .071f, .31f);
            cyl(p, p - A.x * .073f, .17f);
            light(p - A.x * .079f, .099f, (j % 3 == 0 ? sunGold * 3.8f : brass * .52f));
        }
        light(at(x - depth - 1.53f, 0, 0), w * .105f, sunGold * 12);
    }
}

static void assembly() {
    Rng rng{6201};
    for (int k : {-1, 1})
        cheek(k, rng);
    wafer(-22, 12.64f, 0, rng);
    wafer(-7.85f, 10.13f, 1, rng);
    wafer(10.91f, 13.12f, 2, rng);
    // Align the bores across the exploded view.
    for (int i : {-1, 1})
        for (int j : {-1, 1}) {
            for (int k : {-1, 1}) {
                V3 p = at(35 * k, 11.45f * i, 11.45f * j);
                auto peg = [&](float t) { return p - A.x * (t * k); };
                pen(POST, brass * .81f, .11f, .27f);
                cyl(p, peg(2.9f), .31f);
                pen(POST, ink, .11f, .27f);
                cyl(peg(.2f), peg(1.09f), .58f);
                cyl(peg(2.88f), peg(3.72f), .24f);
                for (int l = 0; l < 5; ++l) {
                    float t = 1.24f + .32f * l;
                    pen(POST, LIGHT_FOREGROUND, .28f, .21f);
                    cyl(peg(t), peg(t + .094f), .34f);
                }
                luminous(flame * 2.8f);
                cyl(peg(3.29f), peg(3.39f), .26f);
                light(peg(3.74f), .167f, sunGold * 5.1f);
            }
            for (int l = 0; l < 26; ++l) {
                float x = -30.36f + l * 2.39f;
                ray(at(x, 11.45f * i, 11.45f * j), at(x + .56f, 11.45f * i, 11.45f * j), .027f,
                    flame * 1.73f);
            }
        }
    // Amber hanging in the air picks out the inside corners of the opened box.
    lamp(at(25, 3, -9), flame * 578, Y, -2, -2, .34f);
    lamp(at(-29, -4, -6), copper * 411, Y, -2, -2, .37f);
    lamp(at(5, 1, 1), brass * 177, Y, -2, -2, .41f);
    for (int i = 0; i < 560; ++i) {
        float x = (rng.f() - .5f) * 68.f;
        float y = (rng.f() - .5f) * 32.f, z = (rng.f() - .66f) * 32.f;
        float r = .024f + .071f * sq(rng.f());
        V3 c = mix(brass, fire, rng.f()) * (.21f + sq(rng.f()) * 4);
        if (i % 11 == 1)
            ray(at(x, y, z), at(x + 2.5f * rng.f(), y, z), r * .52f, c);
        else
            light(at(x, y, z), r, c);
    }
}
} // namespace core

#include "fault/core-shade.h"

static void build_scene() {
    using namespace core;
    set_camera({0, 21, -165}, {0, 28.5f, 0}, 26.21f);
    A.turn(.505f);
    A.tilt(.19f, -.235f);
    AMB_SKY = steel * .46f;
    AMB_GND = copper * .081f;
    SUN_ON = true;
    SUN_DIR = norm({-.56f, .53f, 1});
    SUN_COL = steel * 3.45f;
    SUN_SOFT = .08f;
    AO_DIST = 5;
    BLOOM = .63f;
    T_FAR = 3800;
    VIGN = .42f;
    WHITE_TINT = mix(BRIGHT_CYAN * 1.15f, BRIGHT_GREEN, .32f);
    FIREFLY = 12;
    EMIT = air;
    assembly();
    plain();
}
