// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Parse. A suspended expression in the fitting shed.
#include "ship.h"

namespace parse {
static const V3 current = mix(GREEN * 4.4f, CYAN * 1.6f, .22f);
static const V3 enamel = mix(RED, YELLOW, .32f);
static const V3 iron = mix(steel, ink, .55f);
} // namespace parse

#include "parse_fitting.h"

namespace parse {
struct Pivot {
    V3 p, n;
    float r;
    char op;
};

// Both the load bearing collar and the inner clutch turn about n.
// The operator shows through the slots cut in the end of the axle.
static void bearing(Pivot h, int id) {
    V3 n = h.n, u = norm(cross(n, Y)), v = cross(u, n);
    float r = h.r;
    Rng rng{hsh(id)};
    bool hub = h.op != 0;
    auto D = [&](float a) { return u * cosf(a) + v * sinf(a); };
    auto B = [&](float e) { return h.p + n * (e * r); };
    auto shell = [&](float a, float b, float w, V3 c) {
        plate(c);
        cyl(B(a), B(b), r * w);
    };
    shell(-.55f, .4f, .918f, iron);
    shell(-.49f, -.32f, .953f, zinc);
    shell(.21f, .45f, .986f, steel);
    shell(.38f, .54f, .865f, ink);
    shell(.42f, .58f, .776f, zinc);
    shell(.5f, .65f, .677f, iron);
    shell(.58f, .73f, .527f, steel);
    shell(.69f, .748f, .472f, ink);
    auto race = [&](float height, float radius, float width, V3 c) {
        int count = hub ? 104 : 64;
        for (int i = 0; i < count; i++)
            line(B(height) + D(i * (2 * PI / count)) * (radius * r),
                 B(height) + D((i + 1) * (2 * PI / count)) * (radius * r), width * r, c);
    };
    race(.437f, .961f, .023f, current * 3.8f);
    race(.552f, .835f, .014f, current * 2.f);
    race(.6f, .687f, .037f, hub ? heat * 4.8f : current * 2.6f);
    race(.728f, .48f, .013f, hot * 3.9f);
    race(-.22f, .92f, .022f, current * 2);
    int count = hub ? 40 : 24;
    float step = 2 * PI / count;
    for (int i = 0; i < count; ++i) {
        float a = step * i;
        V3 d = D(a), t = D(a + PI * .5f);
        auto tooth = [&](float e, float radius, float x, float y, float z, V3 c) {
            plate(c);
            cube(B(e) + d * (radius * r), v3(x, y * step, z) * r, d, t, n);
        };
        // Casting lugs, retaining clips, studs and a row of running lamps.
        tooth(-.17f, .935f, .072f, .425f, .37f, i % 3 ? steel : enamel);
        tooth(.635f, .585f, .052f, .231f, .052f, i % 2 ? zinc : steel);
        if (i % 4 < 2) {
            tooth(.47f, .871f, .087f, .445f, .12f, i % 8 < 4 ? steel : zinc);
            tooth(.58f, .838f, .079f, .31f, .031f, iron);
            plate(zinc);
            cyl(B(.6f) + d * (.847f * r), B(.638f) + d * (.847f * r), .031f * r);
        } else {
            tooth(.396f, .917f, .049f, .417f, .054f, iron);
            dotlamp(B(.455f) + d * (.91f * r), .019f * r, hot * 3);
        }
        if (i % 4 == 0) {
            tooth(.673f, .572f, .067f, .5f, .04f, iron);
            V3 p = B(.714f) + d * (.57f * r);
            line(p - t * (.047f * r), p + t * (.047f * r), .009f * r, current * 1.96f);
        }
        if (i % 5 == 3) {
            float off = (1.04f + .081f * rng.f());
            tooth(-.08f, 1.02f, .069f, .861f, .255f, iron);
            tooth(.07f, off, .069f, .714f, .17f, enamel);
            for (int k = 0; k < 3; ++k) {
                V3 p = B(.12f) + (d * (off + .058f) + t * (.048f * (k - 1))) * r;
                plate(ink);
                cyl(p - n * (.29f * r), p + n * (.166f * r), .02f * r);
                dotlamp(p + n * (.165f * r), .014f * r, k == 0 ? hot * 3 : current * 2);
            }
        }
        if (hub && i % 5 == 1) {
            V3 p = B(.92f) + d * (.77f * r);
            lamp(p, hot * (.67f * sq(r)), -n, .04f, .73f, .12f * r);
        }
    }
    if (hub) {
        int bars = h.op == '*' ? 3 : h.op == '-' ? 1 : 2;
        for (int j = 0; j < bars; ++j) {
            float a = PI * j / bars + (bars == 3 ? PI / 6 : 0);
            V3 d = D(a), t = D(a + PI * .5f);
            plate(brass);
            cube(B(.751f), v3(.36f, .073f, .023f) * r, d, t, n);
            glow(hot * 4.6f);
            cube(B(.777f), v3(.32f, .046f, .014f) * r, d, t, n);
        }
        lamp(B(1.13f), heat * (1.4f * sq(r)), -n, .51f, .82f, .18f * r);
    } else {
        shell(.68f, .774f, .344f, steel);
        shell(.73f, .835f, .246f, iron);
        race(.782f, .283f, .037f, hot * 3);
        dotlamp(B(.823f), .166f * r, ORANGE * 8);
    }
}

// A spine of conductors inside two triangulated rails. Near each joint
// the rails run into boots, with a set of shorter pistons taking the load.
static void spar(V3 a, V3 b, float w, int seed) {
    V3 u = norm(b - a);
    V3 v = norm(cross(norm(a + b), u)), n = cross(v, u);
    float l = len(a - b);
    Rng rng{hsh(seed)};
    auto P = [&](float x, float y, float z) { return mix(a, b, x) + (v * y + n * z) * w; };
    auto bar = [&](float x, float y, float z, float r, float h, float f, V3 c) {
        plate(c);
        cube(P(x, y, z), {l * r, w * h, w * f}, u, v, n);
    };
    bar(.5f, 0, -.61f, .5f, .92f, .53f, iron);
    line(P(0, 0, .39f), P(1, 0, .39f), .24f * w, current * 1.86f);
    int count = std::max(7, int(l / (.94f * w)));
    for (float s : {-1.f, 1.f}) {
        bar(.5f, .87f * s, .31f, .5f, .28f, .65f, steel);
        bar(.5f, 1.08f * s, .64f, .49f, .16f, .24f, zinc);
        line(P(.02f, .495f * s, .71f), P(.98f, .495f * s, .71f), w * .078f, current * 2.52f);
        line(P(.02f, 1.18f * s, .85f), P(.98f, 1.18f * s, .85f), w * .052f, current * 1.72f);
        for (int i = 0; i < count; i++) {
            float x = (i + .5f) / count;
            plate(steel);
            V3 p = P(float(i) / count, .95f * s, (i % 2 ? -.68f : .71f));
            V3 q = P(float(i + 1) / count, .95f * s, (i % 2 ? .71f : -.68f));
            cyl(p + v * (s * .36f * w), q + v * (s * .36f * w), .083f * w);
            bar(x, .88f * s, .94f, .46f / count, .28f, .086f,
                i % 5 == 2 ? enamel : zinc * (.4f + rng.f() * .52f));
            if (i % 3 != 1) {
                bar(x, .94f * s, 1.054f, .362f / count, .136f, .042f, ink);
                line(P(x - .28f / count, .94f * s, 1.093f), P(x + .28f / count, .94f * s, 1.093f), .041f * w,
                     i % 5 ? current * 1.8f : ORANGE * 2);
            }
            if (i % 3 == 1) {
                bar(x, 1.48f * s, .038f, .18f / count, .23f, .91f, iron);
                bar(x, 1.48f * s, .94f, .18f / count, .24f, .082f, zinc);
                lamp(P(x, 1.52f * s, 1.59f), current * (.38f * sq(w)), -n, .29f, .74f, .05f * w);
                plate(zinc);
                cyl(P(x, 1.48f * s, 1.f), P(x + .58f / count, .74f * s, .77f), .056f * w);
                cyl(P(x, 1.48f * s, 1.f), P(x - .58f / count, .74f * s, .77f), .056f * w);
                if (i % 2) {
                    bar(x, .45f * s, .97f, .091f / count, .64f, .071f, iron);
                    line(P(x, .71f * s, 1.05f), P(x, .45f * s, 1.05f), .038f * w, hot * 3);
                }
            }
            if (i % 4 == 2) {
                bar(x, .17f * s, .93f, .043f / count, .54f, .058f, steel);
                bar(x, 1.26f * s, .73f, .13f / count, .138f, .39f, iron);
                dotlamp(P(x, 1.25f * s, 1.13f), .062f * w, hot * 3);
            }
        }
        for (int j = 0; j < 2; j++) {
            float y = (1.48f + j * .19f) * s;
            for (int k = 0; k < 2; k++) {
                float t = k ? 1 : 0, m = k ? -1 : 1;
                V3 p = P(t, y, -.34f), q = P(t + m * .36f, y, -.34f);
                plate(iron);
                cyl(p, q, w * .126f);
                plate(enamel);
                cyl(p, mix(p, q, .67f), w * .191f);
                cyl(q, P(t + m * .43f, 1.09f * s, -.34f), w * .119f);
                line(p + v * (s * .19f * w), mix(p, q, .62f) + v * (s * .19f * w), w * .041f, hot * 2.5f);
            }
            cable(P(.122f, y, -.27f), P(.81f, y, -.27f), v * (s * w * (1 + j)) - Y * w * .73f, w * .057f, ink);
        }
        for (int j = 0; j < 2; j++) {
            float x = j ? .844f : .156f;
            bar(x, 1.06f * s, .04f, .059f, .54f, 1.07f, iron);
            bar(x, 1.06f * s, 1.14f, .051f, .51f, .079f, enamel);
            for (int k = -2; k <= 2; ++k) {
                bar(x + k * .019f, 1.11f * s, 1.237f, .004f, .4f, .065f, steel);
            }
        }
    }
    lamp(P(.5f, 0, 1.86f), current * (5.1f * sq(w)), -n, .17f, .63f, .39f * w);
}

static void assembly() {
    Pivot stations[] = {{pixel(.415f, .268f, 94), norm({.44f, -.18f, -1}), 11.81f, '*'},
                        {pixel(.197f, .503f, 77), norm({.12f, -.18f, -1}), 7.12f, '+'},
                        {pixel(.686f, .445f, 163), norm({-.22f, -.14f, -1}), 9.43f, '-'},
                        {pixel(.069f, .777f, 54), norm({.16f, .04f, -1}), 3.36f, 0},
                        {pixel(.37f, .738f, 82), norm({.395f, -.1f, -1}), 3.91f, 0},
                        {pixel(.565f, .643f, 160), norm({-.2f, .12f, -1}), 5.69f, 0},
                        {pixel(.826f, .705f, 109), norm({-.64f, .06f, -1}), 5.01f, 0}};
    spar(stations[0].p - stations[0].n * 6.3f, pixel(.338f, -.11f, 88), 4.43f, 718);
    for (int i = 0; i < 7; ++i) {
        auto &h = stations[i];
        bearing(h, 502 + i);
        if (i > 2)
            clamp(h.p, h.n, h.r, i);
        if (i && i != 6) {
            auto &root = stations[(i - 1) / 2];
            spar(root.p - root.n * .51f * root.r, h.p - h.n * (i == 2 ? 1.f : .36f) * h.r,
                 h.r * (i < 3 ? .436f : .401f), i * 79);
        }
    }
    V3 a = pixel(.736f, .523f, 148);
    V3 b = stations[6].p;
    spar(a, b, 2.19f, 243);
    V3 joint = stations[2].p + norm(a - stations[2].p) * 13.41f;
    knuckle(joint, stations[2].n, 2.11f);
    spatter(joint + stations[2].n * 6.56f, -Y, 1.49f, 24);
    V3 hook = mix(a, b, .44f) + Y * 8;
    crane(pixel(1.16f, 1.15f, 65), pixel(.936f, .264f, 86), pixel(.788f, .317f, 103), hook, 2.26f);
    for (int i : {0, 1}) {
        V3 p = mix(a, b, i == 0 ? .09f : .83f);
        plate(iron);
        cyl(p - Z * 1.51f, hook, .16f);
        cyl(p + Z * 1.51f, hook, .16f);
        knuckle(p, -Z, .94f);
    }
    V3 q = stations[1].p + norm(stations[0].p - stations[1].p) * 9.42f;
    crane(pixel(-.12f, -.08f, 62), pixel(.042f, .266f, 63), pixel(.199f, .164f, 75), q + Y * 4, 1.49f);
    knuckle(q, -Z, 1.29f);
    spatter(q + norm(-q) * 6.19f, -Y * .46f + X * .66f, .79f, 771);
    tug(.449f, .556f, 80, 1.79f, 2.63f, .39f, 8.f);
    tug(.437f, .631f, 94, .94f, 2.44f, .42f, 11.f);
    tug(.567f, .82f, 145, 1.71f, .44f, -.41f, 9.61f);
}
} // namespace parse

#include "parse_shed.h"

static V3 sky(V3 d) {
    if (d.z < .001f)
        return DARK_BACKGROUND;
    return observatory::deepSky(d.x / d.z, d.y / d.z + .3f) * .52f;
}

static void build_scene() {
    set_camera({0, 0, 0}, {.23f, .21f, 1}, 54.f);
    float angle = -.08f;
    cam.right = cam.right * cosf(angle) - cam.up * sinf(angle);
    cam.up = cross(cam.fwd, cam.right);
    AMB_SKY = CYAN * .29f;
    AMB_GND = GREEN * .096f + BACKGROUND * .59f;
    SUN_ON = true;
    SUN_DIR = norm({.58f, 1, -.693f});
    SUN_COL = mix(FOREGROUND, LIGHT_FOREGROUND, .78f) * 5.96f;
    FOG_S = 0;
    AO_DIST = 3;
    TOP_CALM = .61f;
    FIREFLY = 14;
    BLOOM = 1.04f;
    VIGN = .45f;
    LIGHT_CUT = .14f;
    parse::assembly();
    parse::shed();
    EMIT = parse::mist;
}
