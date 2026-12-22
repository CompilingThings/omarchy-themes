// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Overflow — the load shifts towards the roof we're standing on.
static constexpr float BLOOM_PROFILE[] = {.015f, .032f, .072f, .125f, .165f, .18f, .152f, .107f, .061f};
#include "fault/common.h"

static const V3 moonlight = mix(ice, BRIGHT_CYAN, .38f);
static const V3 gold = mix(brass, BRIGHT_GREEN, .35f);
static const V3 copper = mix(fire, brass, .21f);
static constexpr V3 X{1, 0, 0};
static const Axes world{X, Y, Z};
enum { SHELL = M_USER, EDGE, SLAT, SOCKET, CONTACT, TRACE, ENAMEL, DECK, INSULATOR, REMOTE, CORE, VENT };

static V3 flash[3];
#include "fault/overflow-sky.h"
#include "fault/overflow-metal.h"

struct Storey {
    V3 c;
    Axes a;
    float heat;

    V3 at(float x, float y, float z) const { return c + a.pt(x, y, z); }
    void block(float x, float y, float z, float u, float v, float w) const { a.add(at(x, y, z), {u, v, w}); }
    void finish(int mat, V3 col, float gloss = .043f, float rough = .4f) const {
        pen(mat, col, gloss, rough);
        penPar = heat;
    }
    // Recesses along the faces carry strips of black ceramic. The contacts
    // wrap the corners and release in succession as the stack tears loose.
    void side(Rng &r) const {
        finish(SLAT, ink * .34f);
        block(0, 0, -20, 19.88f, 1.32f, .046f);
        for (int s : {-1, 1}) {
            finish(EDGE, DARK_FOREGROUND * .64f);
            block(0, 1.62f * s, -19.91f, 20.02f, .071f, .19f);
            finish(EDGE, DARK_FOREGROUND * .33f);
            block(s * 18.86f, 0, -20.06f, 1.05f, 1.51f, .18f);
            finish(EDGE, FOREGROUND * .45f);
            block(s * 19.78f, 0, -20.13f, .086f, 1.68f, .146f);
            luminous((s > 0 ? ice : alarm) * (.32f + 1.22f * r.f()));
            block(s * 19.2f, .34f, -20.25f, .074f, .72f, .044f);
            finish(EDGE, DARK_FOREGROUND);
            for (int k = 0; k < 3; k++) {
                block(s * 18.47f, .95f - k * .97f, -20.26f, .32f, .23f, .058f);
                finish(EDGE, FOREGROUND * .62f);
                cyl(at(s * 18.47f, .95f - k * .97f, -20.31f), at(s * 18.47f, .95f - k * .97f, -20.41f),
                    .109f);
            }
        }
        float u = -17.7f;
        for (int j = 0; j < 16 && u < 17.695f; ++j) {
            float w = 1.15f + 2.39f * r.f();
            if (u + 2 * w > 15.4f)
                w = (17.7f - u) * .5f;
            float depth = .13f + .26f * r.f();
            finish(SHELL, ink * (.46f + 1.6f * r.f()));
            block(u + w, 0, -20.02f, w - .09f, 1.436f, depth);
            if (r.f() < .59f) {
                finish(SLAT, ink * .54f);
                block(u + w, 0, -20.04f - depth, w - .38f, .79f, .049f);
            }
            if (r.f() < .28f) {
                luminous((r.f() < .67f ? alarm : moonlight) * (.28f + .72f * r.f()));
                block(u + w, -1.21f, -20.04f - depth, w * .62f, .033f, .029f);
            }
            u += w * 2;
        }
        finish(EDGE, FOREGROUND * .12f);
        block(0, 1.72f, -19.56f, 19.82f, .048f, .39f);
        for (int j = 0; j < 30; j++) {
            float u = j * 1.18f - 17.1f;
            finish(CONTACT, brass * .34f);
            float lift = .14f + .25f * r.f();
            block(u, -1.73f, -19.34f, .43f, lift, .45f);
        }
        if (heat > .023f) {
            for (int j = 0; j < 8; ++j) {
                luminous(mix(copper, gold, r.f()) * (heat * (.33f + 2.48f * sq(r.f()))));
                block((j - 3.5f) * 4.7f, -1.788f, -19.39f, 2.346f, .067f, .53f);
            }
        }
    }
    void draw(Rng &r) const {
        finish(EDGE, ink * .59f);
        block(0, 0, 0, 20, 1.7f, 20);
        finish(SOCKET, ink * .41f);
        block(0, -1.83f, 0, 18.9f, .18f, 18.9f);
        finish(TRACE, DARK_FOREGROUND * .65f);
        block(0, -2.03f, 0, 17.95f, .084f, 17.95f);
        finish(SOCKET, ink * .75f);
        block(0, 1.82f, 0, 18.9f, .16f, 18.9f);
        {
            finish(CORE, brass * .39f);
            block(0, -2.09f, 0, 16.8f, .19f, 16.8f);
            block(0, 2.f, 0, 17.89f, .13f, 17.89f);
            finish(SOCKET, ink * .37f);
            block(0, -2.32f, 0, 16.28f, .065f, 16.28f);
        }
        Storey f = *this;
        for (int i = 0; i < 4; i++) {
            f.side(r);
            f.a.turn(PI * .5f);
        }
    }
};

// Failing fibre bundles between plates, stretched tight at first, then
// in free fall with little pieces of conductor still attached.
static void strands(Storey lower, Storey upper, Rng &rng) {
    // A broken connector still crosses the hinge on the loaded side.
    for (int j = 0; j < 10; j++) {
        float z = (j - 4.5f) * 3.2f;
        V3 a = lower.at(18, 1.88f, z), b = upper.at(12, -1.88f, z);
        pen(ENAMEL, DARK_FOREGROUND * .43f);
        cyl(a, b, .59f);
        for (int k = 0; k < 4; k++) {
            float t = .125f + .25f * k;
            pen(ENAMEL, DARK_FOREGROUND * .87f);
            cyl(mix(a, b, t - .046f), mix(a, b, t + .046f), .71f);
            luminous(copper * (.12f + 1.04f * upper.heat));
            cyl(mix(a, b, t + .05f), mix(a, b, t + .11f), .62f);
        }
    }
    float gap = len(upper.at(-17, -2, -17) - lower.at(-17, 2, -17));
    for (int side = 0; side < 3; ++side) {
        float u = side == 1 ? 17 : -17, v = side == 2 ? 17 : -17;
        for (int j = 0; j < 14; ++j) {
            V3 a = lower.at(u - .21f * j, 2, v - .14f * j);
            V3 b = upper.at(u - .21f * j, -2, v - .14f * j);
            V3 sideway = lower.a.pt(u, 0, v) * (.064f * rng.f() * gap * .31f);
            float frac = rng.f();
            float missing = frac < .17f ? 0 : .6f * rng.f() * sm(4, 16, gap);
            float end = .5f + (.49f - missing) * (rng.f() * 2 - 1);
            bool hot = rng.f() < .37f;
            auto path = [&](float t) {
                return mix(a, b, t) + sideway * (4 * t * (1 - t)) +
                       Y * (missing * gap * sinf(PI * t) * (.4f + 1.26f * (.5f - t)));
            };
            float w = .028f + .034f * rng.f();
            if (hot)
                luminous(mix(gold, copper, rng.f()) * (.62f + 2.7f * rng.f()));
            else
                pen(ENAMEL, DARKER_BACKGROUND);
            for (int k = 0; k < 36; ++k) {
                float t = (k + .5f) / 36;
                if (fabsf(t - end) < missing)
                    continue;
                rcone(path(k / 36.f), path((k + 1) / 36.f), w, w);
            }
        }
    }
}
static void debris(Storey a, Rng &r) {
    for (int j = 0; j < 204; ++j) {
        int side = (j % 3 == 0) ? 1 : -1;
        V3 start = a.at(side * 19.8f, -1.9f, r.f() * 40 - 20);
        float t = .15f + 2.9f * sq(r.f());
        V3 vel = a.a.x * (side * (1.3f + 7 * r.f())) + Z * (-7.3f * r.f());
        V3 q = start + vel * t - Y * (t * t * 4.9f);
        float u = r.f(), size = .029f + .086f * sq(r.f());
        if (u < .72f) {
            V3 c = mix(gold, alarm, sat(.26f * t + .27f * r.f())) * (.82f + 8 * sq(r.f()));
            if (j % 5 == 0) {
                luminous(c);
                rcone(q, q + (vel - Y * (9.8f * t)) * (.016f + .13f * sq(r.f())), size * .11f, size);
            } else
                light(q, size, c);
        } else {
            Axes axes = a.a;
            axes.tilt(r.f() * 3, r.f() * 4);
            float s = .049f + .55f * sq(sq(r.f()));
            pen(ENAMEL, ink);
            axes.add(q, {s, s * .47f, s * .61f});
            if (j % 4 == 0) {
                luminous(copper * (.9f + 1.4f * r.f()));
                axes.add(q + axes.z * (s * .62f), {s * .86f, s * .39f, s * .05f});
            }
        }
    }
}
// Keep the three brightest ruptures as sources for the scattered light.
static void sparks(const Storey &storey, int i) {
    Rng r{hsh(i)};
    V3 origin = storey.at(-17, -2, -17);
    for (int j = 0; j < 138; j++) {
        float t = 1.72f * sq(r.f());
        V3 v = v3(-12 * r.f(), 9 * (r.f() - .36f), 7 * (r.f() - .61f));
        V3 q = origin + v * t - Y * (t * t * 4.9f);
        float size = .02f + .059f * sq(r.f());
        V3 c = mix(gold, copper, .53f * t) * (1.38f + 7.6f * sq(r.f()));
        luminous(c);
        rcone(q, q + (v - Y * (9.8f * t)) * (.008f + .064f * sq(r.f())), size * .13f, size);
    }
    flash[i == 13 ? 0 : i == 16 ? 1 : 2] = origin;
    light(origin, .32f, gold * 11);
    lamp(origin - Y * .91f - Z * .83f, copper * 103, Y, -2, -2, .6f);
}

static void tower() {
    Rng r{61917};
    V3 c = {-30, -16.f, 123};
    Axes base = world;
    base.turn(-.535f);
    Storey prev{};
    float angle = 0;
    for (int i = 0; i < 18; ++i) {
        float a = .825f * sq(fmaxf(i - 10, 0) / 7);
        if (i) {
            float step = 5.02f + 19.93f * (a - angle), middle = .5f * (angle + a);
            float slip = fmaxf(0, i - 9) * 1.048f;
            c += base.pt(step * sinf(middle) + slip * cosf(middle), step * cosf(middle) - slip * sinf(middle),
                         0);
        }
        Axes axes = base;
        axes.tilt(-a, 0);
        float heat = (i < 8 ? .005f + .011f * r.f() : sq(sm(7, 17, i)) * (.59f + .62f * r.f()) + .016f);
        Storey next{c, axes, heat};
        next.draw(r);
        if (i >= 11)
            strands(prev, next, r);
        if (i >= 13)
            debris(next, r);
        if (i == 13 || i == 16 || i == 17)
            sparks(next, i);
        angle = a;
        prev = next;
    }
}

#include "fault/overflow-roof.h"

static void build_scene() {
    set_camera({}, {0, .36397f, 1}, 58);
    AMB_SKY = silver * .38f;
    AMB_GND = DARK_BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({.85f, .7f, .45f});
    SUN_COL = moonlight * 3.8f;
    SUN_SOFT = .073f;
    AO_DIST = 4.1f;
    EMIT = vapour;
    T_FAR = 2900;
    TOP_CALM = .42f;
    BLOOM = .82f;
    FIREFLY = 13;
    WHITE_TINT = mix(BRIGHT_CYAN * 1.18f, BRIGHT_GREEN, .26f);
    VIGN = .47f;
    tower();
    roof();
}
