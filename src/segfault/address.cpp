// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Address — a single memory cell selected in the avenue of banks.
static constexpr float BLOOM_PROFILE[] = {.01f, .024f, .049f, .086f, .126f, .14f, .15f, .118f, .091f};
#include "fault/common.h"
#include "fault/night.h"

static const V3 pearl = BRIGHT_CYAN * v3(.76f, .88f, 1.12f);
static const V3 steel = CYAN * v3(.54f, .76f, 1.16f);
static const V3 amber = mix(ACCENT, ORANGE, .24f);
static const V3 gold = mix(BRIGHT_GREEN, BRIGHT_CYAN, .145f);
static constexpr float nearEdge = 23.8f, side = 8.4f, pitch = 11.7f;

static float bell(float x) { return expf(-x * x); }
static V3 horizon(V3 d) {
    return steel * (.048f + .33f * bell(d.x * 4.2f) * bell(d.y * 5.3f)) +
           pearl * (.21f * bell(d.x * 17) * bell(d.y * 29));
}
static V3 sky(V3 d) {
    // Perspective projection on the plane facing down the avenue.
    float x = 603 * d.x / d.z, y = 603 * d.y / d.z;
    float u = (x - 2) / 77, v = (y - 94) / 77, r = sqrtf(sq(u) + sq(v));
    float glow = .078f * bell(r * .51f) + .17f * expf(-r * 1.18f);
    V3 c = steel * (.008f + .12f * expf(-y / 91) + glow);
    c += pearl * (.16f * bell(y / 25) * bell(x / 140));
    if (r < 1) {
        float z = sqrtf(1 - r * r);
        float maria = nightCloud(2.8f * u + .8f * z, 3.1f * v + 5, 8);
        float rock = nightCloud(18 * u + 2 * z, 18 * v, 6);
        float craters = nightRelief(u * 4 - z, v * 4) + nightRelief(u * 11, v * 11 - z) * .65f +
                        nightRelief(u * 35, v * 35 + z) * .51f + nightRelief(u * 83, v * 83) * .27f;
        float basalt = sm(.042f, .185f, maria + .41f * rock - .117f * u);
        float a = .71f * z + .62f * u + .34f * v;
        float light = (1.61f - 1.04f * basalt - .87f * rock + craters * .97f) * sm(-.1f, .56f, a);
        c += pearl * (.066f + fmaxf(0, light) * (.33f + .65f * a));
    } else {
        float sx = x / 18, sy = y / 18;
        int i = floorf(sx), j = floorf(sy);
        float distance = sq(fr(sx) - .13f - .74f * h2(i - 16, j)) + sq(fr(sy) - .13f - .74f * h2(i, j + 13));
        float strength = sq(sq(h2(i + 52, j)));
        c += pearl *
             (strength * (.72f * expf(-4100 * distance) + .024f * expf(-563 * distance)) * sm(253, 122, y));
    }
    // Two wind-sheared banks with a bright silver lining towards the moon.
    float a = x / 137, b = y / 44 + .24f * sinf(a * 1.7f);
    float n = nightCloud(a + 17, b, 5), m = nightCloud(a * 1.84f, 2 * b + 1.23f * n, 6);
    float w = nightCloud(3 * a + m, b * 3.7f + n * 2.5f + m * 1.6f, 7);
    float q = nightCloud(a + 3 * n + 3.5f, 6 * b + m + 2.4f * w, 6);
    float layer = 1.7f * n + 1.13f * m + .5f * w + .14f * q;
    float bank = layer + .4f * bell((y - 68) / 39) - .0039f * fabsf(y - 97) - .57f * bell(r);
    float lining = bell((bank - .05f) * 4.1f);
    V3 slate = steel * (.019f + .05f * glow + (.014f + glow * .62f) * (.8f + w + q));
    slate += pearl * (lining * (.025f + 1.02f * glow) * (.83f + q * .39f));
    c = mix(c, slate, .95f * sm(-.14f, .46f, bank));
    float veil = sm(-.01f, .54f, q + .52f * m) * bell((y - 49) / 52);
    c = mix(c, steel * (.045f + .83f * glow), .65f * veil);
    return mix(horizon(d), c + pearl * ((.038f + .34f * glow) * bell(y / 33)), sm(6, 24, y));
}

static V3 mist(V3 d, float t, float &tr) {
    float a = (.8f + .3f * nightCloud(d.x * 12, d.y * 39, 4));
    tr = expf(-a * t * .0092f);
    return horizon(d) * (1 - tr);
}
static V3 air(V3 o, V3 d, float t, float &tr) {
    if (t >= T_FAR)
        return {};
    V3 fog = mist(d, t, tr);
    V3 closest = o + d * std::min(t, dot(d, v3(12, 3, 27) - o));
    float warm = bell((closest.x - 12) / 6) * bell((closest.y - 3) / 5) * bell((closest.z - 27) / 6);
    return fog + amber * (.066f * warm);
}

enum { WELL = BUS + 1, SHELL, COLLAR, COVER, CAP, VENT };
static V3 block(V3 p, V3 d, const Hit &h, Surf &s) {
    const Prim &pr = prims[h.id];
    bool on = pr.par > 0;
    float seed = h1(pr.seed);

    int face = h.face % 3;
    float u = face == 0 ? h.lp.z : h.lp.x, v = face == 1 ? h.lp.z : h.lp.y;
    float w = face == 0 ? pr.h.z : pr.h.x, l = face == 1 ? pr.h.z : pr.h.y;
    float dx = w - fabsf(u), dy = l - fabsf(v), edge = fminf(dx, dy);
    float wear = nightCloud(3 * u, v * 35, 4);
    V3 c = {};
    if (edge < .047f) {
        V3 axis = dx < dy ? (face == 0 ? Z : v3(1, 0, 0)) : (face == 1 ? Z : Y);
        float b = 1 - edge / .047f;
        s.n = norm(h.n + axis * (b * ((dx < dy ? u : v) < 0 ? -1 : 1)));
        c += (on ? gold : ice) * (.013f + .28f * b * sq(.64f + .31f * s.n.y + .38f * s.n.z));
        s.alb = FOREGROUND * .62f;
    }
    float grazing = sq(1 + dot(h.n, d));
    if (face == 0 && p.x < 0 && d.x < -.01f) {
        // The opposite bank seen in the polished dark glass.
        V3 q = p + v3(-d.x, d.y, d.z) * ((p.x - side) / d.x);
        float panel =
            sm(4.89f, 3.76f, fabsf(q.z - nearEdge - side * .5f)) * sm(4.42f, 3.7f, fabsf(q.y - 4.2f));
        c += amber * (.055f * panel);
    }
    float lift = sm(.08f, 2, p.y);
    float wash = bell((p.x - 9.7f) / 5.6f) * bell((p.z - 25.4f) / 6.8f);
    c += steel * (grazing * .083f * lift + bell((p.y - 8.27f) / 1.81f) * (.019f + .045f * grazing));
    c += amber * (wash * .17f);
    s.alb *= .84f + .34f * wear;
    if (pr.mat == COVER && face != 1 && w > 1) {
        // Inset interposer. Data lines bend out to land on wider contacts.
        float x = fabsf(u), y = fabsf(v);
        float corner = sqrtf(sq(dx - .45f) + sq(dy - .45f));
        if (corner < .105f) {
            float bevel = sat(.48f + 4 * (dx + dy - .9f));
            if (corner < .069f)
                bevel = fabsf(dx - dy) < .021f ? .012f : .14f * (1 - bevel);
            return (on ? gold : ice) * (bevel * (on ? 1.94f : .18f));
        }
        // Light skimming the cover and a second reflection at the far
        // surface of the glass. The channels below remain in shadow.
        float angle = u - .47f * v + d.x * 3.2f;
        float sweep = bell((angle + 2.45f) / 1.11f) + .52f * bell((angle - 2.1f) / .37f);
        c += pearl * ((.66f + wear * .53f) * sweep * (on ? .142f : .019f) * sm(-3, 2.7f, v));
        if (on && face == 0 && edge > .23f) {
            // Alternating glass fins and living channels down the side.
            float fin = fr((u + 3.4f) * 2.65f);
            float level = fr((v + 2.76f) * 5.72f);
            float k = h2(floorf((u + 3.4f) * 2.65f), floorf((v + 2.76f) * 5.72f));
            float energy = .11f + .35f * bell((x - 2) / 1.38f) + .51f * bell((y - 2.67f) / .65f);
            if (fin < .23f)
                energy *= .28f;
            if (fin > .36f && fin < .71f && level > .24f)
                energy += .5f * sq(k);
            c += brass * (energy + .064f * wear);
            if (fin > .82f && fin < .91f)
                c += gold * (.31f + 2.6f * sq(k));
            if (y > 2.82f || (fin > .14f && fin < .19f))
                c += gold * .79f;
            return c;
        }
        float X = fmaxf(x, y), T = fminf(x, y);
        float drop = .073f * sm(1.05f, 2.28f, X);
        float row = T / (.083f + drop), lane = fabsf(fr(row) - .5f);
        float hash = h2(floorf(row), pr.seed + (u < 0 ? 2 : 0) + (v < 0 ? 7 : 0) + (x < y ? 17 : 0));
        float trace = 0;
        float e = fmaxf(x, y) + .5f * fmaxf(0.f, .71f - fabsf(x - y));
        if (e < 2.84f && X > 1 && row < 12) {
            float via = sqrtf(sq(X - 2.21f) + sq(lane * .15f));
            if (X < 2.22f && lane < .104f)
                trace = .13f + .37f * bell((lane - .036f) * 24);
            else if (lane < .32f && X >= 2.22f && X < 2.57f) {
                trace = .18f + .41f * bell((X - 2.36f) / .085f) + .49f * bell((lane - .24f) * 19);
                if (X > 2.487f && X < 2.53f)
                    trace *= .4f;
            }
            if (via < .054f)
                trace = via < .022f ? .011f : .31f + .89f * bell((via - .036f) * 101);
            if (on) {
                float strip = bell((X - 1.49f - .56f * hash) * 23);
                trace *= .75f + .54f * sq(sinf(3 * X + 2 * hash)) + 2.1f * strip;
                c += brass * (.17f * strip * bell(lane * 6));
            }
        }
        if (X < 1.048f) {
            float a = u * 4, b = v * 4;
            float die = h2(floorf(a) + 133, floorf(b));
            if (X > .995f)
                trace = .95f;
            else if (X > .922f)
                trace = .024f;
            else if (X < .46f) {
                trace = X > .39f ? .77f : .015f;
                if (X < .32f && fr(a * 6) > .28f && fr(b * 6) > .28f)
                    trace = .3f + 1.73f * h2(floorf(a * 6), floorf(b * 6));
            } else if (fr(a) > .12f && fr(b) > .09f)
                trace = (.042f + .35f * sq(die)) * (fr(b * 6) > .3f ? .88f : .37f);
        }
        if (edge < .115f || (edge > .26f && edge < .282f))
            trace = .46f;
        if (edge > .158f && edge < .205f && fr((u + v) * 4.1f) > .32f)
            trace = .29f;
        if (on) {
            float low = bell((v + 3.35f) / 2.5f);
            float hot = .066f + .39f * sq(X / 3.6f) + .30f * low + .064f * wear;
            if (X < 1.07f)
                hot *= .21f;
            if (X > 1.23f && X < 2.17f && lane > .34f && row < 12)
                hot *= .48f;
            if (edge > .55f && X > 2.62f && fr(14 * T) > .62f)
                trace += .076f;
            if (X > 1.09f && X < 2.72f) {
                hot *= .42f + .61f * bell((X - 1.77f) * 3.73f);
                c *= .58f + .4f * sm(1.13f, 1.6f, X);
                if (lane < .2f && row < 12)
                    hot *= .18f;
            }
            if (X < .21f)
                c += pearl * (.48f * bell(X * 8));
            float inset = sm(2.86f, 2.89f, e);
            if (e > 2.83f && e < 2.92f)
                hot *= .21f;
            float light = hot * (.81f + .52f * inset + .28f * sm(2, 3.7f, y));
            c += mix(fire, brass, .67f) * (light * (face == 0 ? 1.47f : .74f));
            c += gold * (trace * (1.16f + 3.9f * hash) + .72f * expf(-edge * 10));
        } else {
            s.alb *= .81f + trace;
            c += ice * (.009f * trace * (.6f + hash));
            if (edge < .035f)
                c += steel * .066f;
            if (v < -2.77f && v > -2.84f && x < 2.71f && fr(5 * u) > .34f && hash > .6f)
                c += ice * .31f;
            if (dx > .32f && dx < .6f && y < 2.28f && fr(5.26f * v) > .43f)
                s.alb *= .22f;
            if (dx < .097f && v > l - 1.25f && v < l - .41f)
                c += ice * (.16f + .38f * seed);
        }
    } else if (pr.mat == COLLAR) {
        float q = fr(u * 3.9f);
        if (q > .69f)
            s.alb *= .19f;
        if (q < .53f && v > 0)
            c += (on ? gold : ice) * (on ? 1.8f : .053f);
    } else if (pr.mat == CAP) {
        float g = fr(u * 2.38f);
        if (g > .25f)
            s.alb *= .3f;
        if (g < .7f && v > 0 && v < .083f)
            c += (on ? gold : ice) * (on ? 1.6f : .15f);
    } else if (pr.mat == VENT) {
        if (fr(v * 6.8f) > .5f)
            s.alb *= .082f;
        if (v > 0 && fr(v * 6.8f) > .91f)
            c += (on ? brass : ice) * (on ? 1.3f : .09f);
    } else if (on && pr.mat == WELL)
        c += gold * 2.7f;
    return c;
}

static V3 mirror(V3 p, V3 d) {
    Hit h;
    if (!trace(p, d, .001f, T_FAR, h))
        return sky(d);
    const Prim &pr = prims[h.id];
    Surf s = {pr.col, {}, h.n, pr.refl, pr.rough};
    V3 c = block(p + d * h.t, d, h, s);
    c += s.alb * ambient(h.n);
    float tr;
    V3 fog = mist(d, h.t, tr);
    return c * tr + fog;
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 d, float t, Surf &s) {
    if (pr.mat != FLOOR) {
        s.emis = block(p, d, h, s);
        return;
    }
    // Black glass underfoot. Reflected detail breaks into streaks on
    // the brushed walking surface, with smoother pools in the troughs.
    float x = p.x, z = p.z;
    float puddle = sm(-.23f, .26f, nightCloud(x * 1.13f, z * .72f, 5));
    float spec = nightCloud(x * 4.4f, z * 25, 5), groove = nightCloud(x * 1.4f, z * 7.5f, 4);
    float scale = .016f + .069f * puddle;
    V3 n = norm(v3(scale * nightCloud(x * 5.4f, z * 6.8f, 4), 1, scale * (groove + spec * 1.24f)));
    V3 bounce = d - n * (2 * dot(n, d));
    bounce.y = fabsf(bounce.y) + .001f;
    float across = fabsf(x);
    float joint = fminf(fabsf(fr(x / 2.8f + .5f) - .5f) * 2.8f, fabsf(fr(z / 3.83f) - .5f) * 3.83f);
    float level = .18f + .26f * sq(1 + d.y) - .146f * puddle;
    if (joint < .016f)
        level *= .21f;
    else if (joint < .036f)
        level *= 1.42f;
    V3 c = mirror(p, bounce) * level;
    float curb = fabsf(across - 6.2f);
    if (curb < .47f || fabsf(across - 2.83f) < .11f) {
        c *= .4f;
        if (curb < .037f)
            c += ice * (.76f + .19f * spec);
        if (curb > .16f && curb < .235f && fr(z * 1.25f) > .24f)
            c += ice * .18f;
        if (curb > .41f || fabsf(across - 2.83f) < .018f)
            c += ice * .025f;
    }
    float glow = bell((x - 10) / 5) * bell((z - 25) / 7);
    s.emis = c + amber * (.27f * glow * (1 + .32f * spec));
    s.refl = .001f;
    s.alb *= .36f + 1.28f * puddle;
}

static void bank(float x, float z, bool on) {
    auto plate = [&](int mat, V3 p, V3 r, V3 col) {
        pen(mat, col, .036f, .38f);
        penPar = on;
        box(v3(x, 0, z) + p, r);
    };
    plate(SHELL, {0, 4.2f, 0}, {4.06f, 3.64f, 4.06f}, ink * .66f);
    plate(SHELL, {0, .28f, 0}, {4.27f, .28f, 4.27f}, ink);
    plate(CAP, {0, .46f, 0}, {4.31f, .13f, 4.31f}, DARK_FOREGROUND);
    plate(CAP, {0, 7.99f, 0}, {4.14f, .21f, 4.14f}, ink);
    plate(COLLAR, {0, 8.27f, 0}, {4.04f, .13f, 4.04f}, DARK_FOREGROUND);
    for (float y : {.71f, 7.68f}) {
        plate(WELL, {0, y, 0}, {4.15f, .096f, 4.15f}, DARK_BACKGROUND);
        plate(COLLAR, {0, y + .087f, 0}, {4.2f, .044f, 4.2f}, DARK_FOREGROUND);
    }
    for (int i : {-1, 1}) {
        for (int j : {-1, 1}) {
            plate(VENT, {i * 3.87f, 4.21f, j * 3.87f}, {.306f, 3.47f, .306f}, DARK_FOREGROUND * .71f);
        }
        auto face = [&](int mat, float r, float w, float height, V3 c) {
            plate(mat, {i * r, 4.25f, 0}, {.086f, height, w}, c);
            plate(mat, {0, 4.25f, i * r}, {w, height, .086f}, c);
        };
        face(WELL, 4.122f, 3.527f, 3.364f, DARK_BACKGROUND);
        face(COVER, 4.183f, 3.44f, 3.28f, ink * .7f);
    }
}
static void build_scene() {
    set_camera({-2, 4, 0}, {13, 6.4f, 100}, 48);
    AMB_SKY = steel * .42f;
    AMB_GND = BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({.012f, .16f, 1});
    SUN_COL = pearl * 1.85f;
    SUN_SOFT = .041f;
    EMIT = air;
    T_FAR = 1680;
    AO_DIST = 3;
    TOP_CALM = .32f;
    BLOOM = .86f;
    EXPOSURE = 1.11f;
    FIREFLY = 9;
    WHITE_TINT = mix(pearl, BRIGHT_GREEN, .18f);
    VIGN = .47f;
    pen(FLOOR, ink, .001f, .51f);
    box({0, -1, 600}, {360, 1, 742});
    for (int sign : {1, -1})
        for (int z = -1; z < 48; z++)
            for (int x = 0; x < 5; x++) {
                float depth = nearEdge + side * .5f + pitch * z + floorf(z / 5.f) * 9.8f;
                bank(sign * (side * 1.5f + pitch * x), depth, sign > 0 && z == 0 && x == 0);
            }
}
