// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/brush.h"

static Layer skyLight, hoists, bridge, weather, foam;
static float rim(float x) {
    float q = x - 196;
    return 232 + .00049f * (q > 440 ? 880 * q - 440 * 440 : q * q);
}
static float scale(float x) { return .36f + .001f * x; }
static const V3 warning = unit(RED * RED * RED * RED * ORANGE + rose * .009f);
static const V3 enamel = unit(ORANGE * YELLOW * YELLOW * YELLOW);
static const V3 gleam = unit(CYAN * BLUE);
static void flash(P a, P b, float w, Rng &r, int depth) {
    P d = b - a;
    if (d.length() < 1.7f) {
        skyLight.line(a - d * .25f, b + d * .25f, w, FOREGROUND * (depth == 0 ? 5 : 1.7f));
        skyLight.glow(a, w * 13, w * 11, steel * (depth == 0 ? .18f : .068f));
        return;
    }
    P mid = a + d * (.35f + .3f * r.f()) + d.normal() * (d.length() * (r.f() - .5f) * .51f);
    flash(a, mid, w, r, depth);
    flash(mid, b, w * .94f, r, depth);
    if (depth < 2 && d.length() > 10 && r.f() < .34f)
        flash(mid, mid + d * (.3f + .65f * r.f()) + d.normal() * (d.length() * (r.f() - .5f) * 1.55f),
              w * .54f, r, depth + 1);
}

static V3 storm(float x, float y) {
    float n = cloud(x * .007f + y * .009f, y * .021f, 7), q = cloud(.014f * x + n * 3, .029f * y + n * 2, 8);
    float l = cloud(x * .081f + q * 3, y * .13f + n + q, 5);
    float t = .7f * q + .3f * l;
    float bolt = gauss((x - 146) / 138) * gauss((y - 104) / 87);
    float storm = gauss((x - 730) / 245) * gauss((y - 169) / 89);
    V3 light = steel * (.024f + .18f * sm(6, 230, y) + .8f * bolt) + MAGENTA * (.13f * bolt + .38f * storm);
    V3 c = night + light * (.13f + sq(sm(.24f, .76f, t)) * (.42f + 1.7f * n));
    c += ice * (.12f * gauss((x - 435) / 269) * gauss((y - 150) / 74) * (.45f + q));
    c = mix(c, skyLight.paint(x, y, c), sm(29, 75, y));
    for (int i = 0; i < 3; i++) {
        float u = x + i * 673;
        float rock = fbm2(u * .024f, 12 + i, 8);
        float h = 195 + 24 * i - 74 * gauss((x - 69 - 17 * i) / 74) - 69 * gauss((x - 889 - 14 * i) / 105) +
                  119 * (rock - .5f) + 27 * (fbm2(u * .12f, 3, 5) - .5f);
        if (y < h)
            continue;
        float fold = cloud(u * .11f + y * .056f + rock, y * .035f, 6);
        float ridge = sm(.45f, .8f, fold) * gauss((y - h) / 32);
        c = night + light * ((.046f + .27f * ridge + .12f * sq(fold)) / (1 + 2 * i));
        c += ice * ((.006f + .03f * ridge) * gauss((y - 195) / 44));
        c += mix(steel, ice, bolt) * (.18f * sq(n) * sm(h, h + 48, y));
    }
    float haze = gauss((y - 221 + 34 * (n - .5f)) / 49);
    return c + ice * (.18f * haze * (.33f + t));
}

// Tall signal piers. A local vertical follows the failed foundation.
static void tower(float cx, float foot, float s, float tilt, bool near) {
    auto &g = hoists;
    auto p = [&](float x, float z) { return P{cx + s * (x + tilt * z), foot - s * z}; };
    auto box = [&](float x, float z, float w, float h, V3 c) {
        g.mark(p(x, z), {s * w, 0}, {s * tilt * h, -s * h}, c);
    };
    auto line = [&](float x, float y, float a, float b, float w, V3 c) {
        g.line(p(x, y), p(a, b), s * w, c);
    };
    Rng r{unsigned(cx * 109)};
    V3 base = near ? soot * .019f : steel * .052f;
    V3 side = steel * .136f, trim = ice * .52f;
    for (int i : {-1, 1}) {
        line(12 * i, 114, 14 * i, 175, .85f, base);
        line(12 * i, 134, 14 * i, 159, 2, base);
        line(0, 128, 14 * i, 144, 1, side);
    }
    for (int i = 0; i < 2; i++) {
        float z = 176 + 12 * i;
        box(-1.7f, z - 43, 3, 43, base);
        box(-.85f, z - 7, 1.6f, 15, side);
    }
    for (int j = 0; j < 3; ++j) {
        float z = 137 + 7 * j;
        box(-14 + j * 3, z, 28 - j * 6, 7, base);
        box(-14 + j * 3, z + 6, 28 - j * 6, 1, side);
        box(-12 + j * 3, z + 2, 24 - j * 6, 2.4f, j == 0 ? warning * 3 : side * .55f);
    }
    g.quad(p(-21, 130), p(19, 130), p(36, -78), p(-45, -78), base);
    g.quad(p(11, 120), p(19, 120), p(36, -78), p(23, -78), side);
    for (int i = -2; i <= 2; ++i) {
        float u = 7 * i;
        line(u, 110, u * 2, -66, 4.9f, mix(base, side, r.f() * .66f));
        line(u + 1, 110, u * 2 + 1, -66, .55f, i == 2 ? trim : side);
        for (int j = 0; j < 16; j++) {
            float t = j / 16.f, z = 102 - t * 153;
            float x = u * (1 + t);
            if (i == 0 || i == -1)
                box(x - 1.4f, z, 3.8f, 6, r.f() < .65f ? warning * (.4f + 2 * r.f()) : night);
            else
                box(x, z, 2.8f, 6, base);
        }
    }
    for (int j : {13, 45, 87, 100, 123, 133}) {
        float w = 27 + (110 - j) * .091f;
        box(-w, j, 2 * w, 4, base);
        box(-w, j + 3, 2 * w, 1, j == 100 ? warning * 3 : side * 1.6f);
        for (float a = -w; a <= w; a += 3.3f)
            box(a, j + 4, .44f, 4, base);
        box(-w, j + 7, 2 * w, .6f, base);
    }
    box(-23, 105, 46, 20, base);
    box(-24, 123, 48, 2, side);
    for (int j = 0; j < 2; j++)
        for (int i = 0; i < 14; i++)
            box(i * 3 - 21, 108 + j * 7, 2.52f, 4,
                r.f() < .7f ? mix(warning, gold, r.f()) * (1 + 2 * r.f()) : side);
    for (float i : {-1.f, 1.f}) {
        line(i * 27, 97, i * 21, 119, 3, base);
        line(i * 27, 98, i * 23, 116, .7f, trim);
        g.lamp(p(24 * i, 101), 1.12f, warning * 2);
    }
    g.lamp(p(0, 196), 2, warning * 3.1f);
    g.glow(p(0, 194), 68 * s, 46 * s, warning * .71f);
    g.glow(p(0, 104), 47 * s, 33 * s, warning * .38f);
}

// Falling backlit filaments, seen through their own spray.
static V3 deluge(float x, float y) {
    float crest = rim(x) - scale(x) * 9, v = y - crest;
    float n = cloud(x * .028f, y * .035f, 7) - .5f;
    float q = cloud(x * .118f + 3 * n, y * .113f + 3 * n, 6) - .5f;
    float r = cloud(x * .5f + q, y * .55f + q, 4) - .5f;
    float water = v + 22 * n + 9 * q + 4 * r + 10 * gauss((x - 330) / 142);
    V3 c = water < 16 ? mix(storm(x, y), night, sm(7, 16, water)) : night;
    c = hoists.paint(x, y, c);
    if (water < -55)
        return c;
    float breach = gauss((x - 445) / 104);
    float z = fmaxf(v, 0);
    float u =
        x + (.018f * z + 1) * n * 4 + q * 2 + r * .78f + .043f * z + 4 * sm(0, 139, z) * sinf(x * .022f);
    float solid = sm(.26f, .62f, fbm2(.031f * u, 11, 6)) * (1 - .81f * breach);
    float sheet = fbm2(u * .072f, 23 + sqrtf(z) * .16f, 6);
    float lines = fbm2(.36f * u + sheet * 1.3f, 33 + sqrtf(z) * .71f, 5);
    float strand = gauss(17 * center(u * .28f + sheet * 2 + lines * .45f));
    float co = sm(.28f, .72f, sheet + lines * .17f + n * .42f);
    float a = gauss(water / 58), b = gauss((x - 385) / 208);
    float shade = .063f + 1.53f * breach + .56f * a + .12f * b;
    V3 fall = mix(abyss, ice, co) * ((.28f + 1.9f * sq(sheet) + 1.16f * sq(lines) + .61f * strand) * shade);
    fall += mist * (gauss((lines + .27f * sheet - .79f) * 20) * .44f * shade);
    fall += ice * (gauss(water / 20) * (.12f + sq(.75f + n + q) * 1.43f));
    float veil = sm(-3, 2, water) * (.98f - .81f * solid * sm(18, 91, v) * sm(.79f, .34f, sheet + q * .26f));
    if (v > 9 && (x < 365 || x > 510)) {
        float k = scale(x), t = (x - 200 - .1f * z) / (55 * k);
        float web = center(t) * 2;
        float panel = fr((v - 8) / k / 9);
        V3 wall = steel * (.021f + .09f * web + .04f * q);
        if (web < .24f)
            wall *= .22f;
        if (web < .042f && panel > .23f)
            wall += warning * (.38f + .82f * sq(sheet));
        if (panel < .13f)
            wall *= .35f;
        c = mix(c, wall, sm(9, 24, v));
    }
    c = mix(c, fall, veil);
    float smoke = gauss((v - 128 + 155 * n + 37 * q) / 75) * (.3f + 1.18f * sq(q + .51f));
    c += ice * (sm(-5, 65, v) * smoke * (.031f + .35f * breach + .089f * co));
    c += frost * (gauss(water / 12) * sq(.55f + q + r) * sm(.29f, .79f, .51f + n + r + q) * 3.4f);
    return c;
}

// Breaker rolling over the parapet. The inside streamlines are in polar
// coordinates. Outside the curl the current winds back towards the lake.
static V3 breaker(float x, float y, V3 c) {
    if (x < 250 || y > 405)
        return c;
    V3 behind = c;
    float n = cloud(.024f * x, .024f * y, 6) - .5f;
    float q = cloud(.067f * x + n * 4, .081f * y + n * 4, 6) - .5f;
    float s = cloud(.268f * x + 1.73f * q, .31f * y + 1.2f * q, 5) - .5f;
    float h = cloud(x * .88f + q, y * .74f + n, 4) - .5f;
    float dx = x - 514 + 12 * n + 4 * q, dy = 190 - y + 8 * n + 3 * q;
    float d = sqrtf(dx * dx + dy * dy);
    float t = atan2f(dx, dy);
    float chop = 35 * n + 17 * q + 8 * s + 3 * h;
    float ridge = 111 + 8 * t;
    float edge = d - ridge;
    float lip = d - 53 - 10 * t;
    float tip = 68 * (t + 1.21f);
    float outer = std::max(edge, -tip);
    float tail = y - 86 - 96 * sm(565, 823, x) + 19 * sinf((x - 540) * .026f) * sm(606, 902, x);
    float wind = sm(584, 772, x);
    float over = sm(544, 619, x);
    outer = mixf(outer, -tail, over);
    float lower = sm(144, 242, y);
    lip = mixf(lip, dx - 68 + sm(161, 260, y) * 40, lower * sm(-25, 43, dx));
    float breaker = sm(-9, 9, lip - .53f * chop) * sm(7, -7, outer - chop);
    float cover = breaker * sm(-10, 36, dx + 180 * sm(201, 135, y));
    float crest = gauss((outer - chop * .84f) / 20) * sm(-24, 22, lip) * sm(221, 155, y - 66 * wind);
    float spindrift = gauss((outer - chop * .5f) / 48) * sm(-17, 16, lip) * sm(211, 168, y - 68 * wind);
    crest *= sm(188, 141, y - 86 * sm(495, 671, x));
    float backwash = sm(188, 244, y + chop) * sm(454, 591, x) * sm(680, 586, x);
    c += ice * (backwash * sq(.61f + n + q) * 2.7f * sm(329, 240, y));
    float impact = gauss((x - 531 + chop) / 76) * gauss((y - 226 - 26 * n) / 37);
    c += ice * (impact * sq(.73f + q + s) * 1.84f);
    cover *= sm(rim(x) + 15, rim(x) - 49, y) * sm(390, 355, y);
    if (cover > 0) {
        float radial = sqrtf(sq(dx) + sq(fmaxf(0, dy))) - 10 * t + 1.5f * sinf(t * 3.1f);
        radial += wind * (.0016f * sq(250 - y) + .35f * (530 - x));
        float u = radial - 0.0029f * sq(fmaxf(0, y - 166)) + 11 * n + 4.5f * q + 1.19f * s + .48f * h;
        float v = t * 101 + wind * y * .78f;
        float veins = fbm2(.074f * u, v * .009f, 6);
        float thread = fbm2(.41f * u + veins, v * .021f + q * .37f, 5);
        float f = gauss(center(u * .18f + veins * .87f + thread * .28f) * 17);
        float nodes = sm(.68f, .87f, n2(floorf(u * .18f + veins * .87f + thread * .28f + .5f), v * .092f));
        float flow = sm(.2f, .79f, veins + .13f * thread + n * .31f);
        float luminance = (.33f + 1.5f * sq(veins) + .68f * sq(thread) + f * (.21f + 2.54f * nodes));
        V3 col = mix(lapis, mist, flow) * luminance *
                 (.24f + .96f * gauss((x - 512) / 114) + .33f * gauss((y - 128) / 56));
        col += ice * ((.54f + q) * gauss(lip / 19) + sm(.7f, .93f, veins + s * .3f));
        col += frost * (gauss((veins + .3f * thread - .83f) * 32) * (.24f + .37f * thread));
        col += ice * (.53f * sq(.56f + q + s) * gauss((x - 701) / 115));
        c = mix(c, col, cover);
    }
    float lace = sm(.26f, .79f, .48f + q + s + .62f * h);
    float froth = sm(.23f, .66f, .49f + n + q + h * .3f);
    c += ice * (spindrift * (.23f + .69f * sq(froth) + .39f * lace));
    float blow = gauss((x - 424 + chop) / 61) * gauss((y - 125 + chop * .72f) / 34);
    c += frost * (blow * sq(.44f + q + s + h) * 2.31f * lace);
    c += frost * (crest * (.21f + lace * 2.9f + froth * .74f));
    return mix(behind, c, sm(400, 356, y) * sm(250, 348, x));
}

static void viaduct() {
    auto &g = bridge;
    Rng r{74123};
    auto pt = [](float x, float y) { return P{x, rim(x) + scale(x) * y}; };
    V3 shadow = soot * .012f, metal = steel * .075f, rail = gleam * .65f;
    for (int bank = 0; bank <= 1; ++bank) {
        float start = bank ? 523 : -18, end = bank ? 1006 : 376;
        for (float x = start + 10; x < end; x += scale(x) * 92) {
            float w = scale(x);
            P p = pt(x, 30), q = p + P{w * 65, 900 * w};
            g.line(p, q, w * 24, shadow);
            g.line(p + P{w * 10, 0}, q + P{w * 10, 0}, w * 3, metal);
            g.line(p - P{w * 10, 0}, q - P{w * 10, 0}, w * 2, ice * .45f);
            for (int a : {-1, 1}) {
                g.line(p + P{w * 3, w * 54}, pt(x + w * 46 * a, 31), w * 8, shadow);
                g.line(p + P{w * 5, w * 54}, pt(x + w * 46 * a + 2, 31), w, metal);
                for (int j = 0; j < 14; j++) {
                    P b = lerp(p, q, .081f + j * .014f) + P{w * 5 * a, 0};
                    g.line(b, b + P{w, w * 7}, w * 3, j < 9 ? warning * (.09f + .55f * r.f()) : metal);
                }
            }
        }
        for (float x = start; x < end;) {
            float w = scale(x), u = std::min(end, x + w * 26);
            auto beam = [&](float a, float b, float width, V3 c) {
                P p = pt(x, a), q = pt(u, b);
                g.line(p + (p - q) * .033f, q + (q - p) * .033f, w * width, c);
            };
            beam(12, 31, 4, shadow);
            beam(31, 12, 3, shadow);
            beam(31, 12, .57f, metal * 2);
            beam(32, 32, 5.5f, shadow);
            beam(30, 30, 1, metal);
            beam(35, 35, .73f, rose * .85f);
            g.line(pt(x, 12), pt(x, 32), w * 4, shadow);
            beam(8, 8, 16, shadow);
            beam(4, 4, 2.2f, metal);
            beam(13, 13, 1, rail * .32f);
            for (int k = 0; k < 4; ++k) {
                float a = mixf(x, u, k * .25f);
                g.line(pt(a, 7.5f), pt(mixf(a, u, .18f), 7.5f), w * 2.7f,
                       r.f() > .16f ? warning * (1 + 2 * r.f()) : metal);
                g.line(pt(a - 2, -6), pt(a + 2, 2), w * 1.4f, shadow);
                g.line(pt(a, 10), pt(a, 12), w * .54f, metal * 2);
            }
            beam(-6, -6, 2.4f, shadow);
            beam(-7, -7, .63f, rail);
            beam(0, 0, 2, metal);
            beam(-1, -1, .63f, rail);
            if (x + 10 < end) {
                beam(-12, -12, 1, shadow);
                beam(-9, -9, .55f, shadow);
                g.line(pt(x, -12), pt(x, 2), w * 1.28f, shadow);
                g.line(pt(x + w * 13, -12), pt(x + w * 13, 2), w, shadow);
            }
            x = u;
        }
        for (int i = 0; i < 19; i++) {
            float x = bank ? start : end, dx = (bank ? -1 : 1) * (9 + r.f() * 32), z = r.f() * 32;
            P a = pt(x, z), b = pt(x + dx, z + r.f() * 33);
            if (i < 2) {
                a = pt(x, -i * 6);
                b = pt(x + dx * 1.6f, 5 + 22 * r.f());
            }
            g.line(a, b, i < 2 ? 1.8f : .42f + r.f(), shadow);
            if (i > 7)
                g.line(lerp(a, b, .78f), b, .44f, gleam * .57f);
            if (i < 2)
                g.line(a - P{0, .72f}, b - P{0, .72f}, .36f, rail);
        }
    }
    for (float x : {20, 65, 129, 187, 243, 320, 365, 541, 772, 931}) {
        float k = scale(x), z = 25 + r.f() * 26;
        P a = pt(x, 4), b = pt(x + (r.f() - .6f) * 11, -z);
        g.line(a, b, k * 2, shadow);
        g.line(a, lerp(a, b, .54f), k * 4, metal);
        g.line(b - P{3 * k, 0}, b + P{3 * k, 0}, 2 * k, shadow);
        g.line(b, b - P{0, 4 * k}, 4 * k, metal);
        g.lamp(b - P{0, 4 * k}, 2.27f * k, warning * 3);
        g.glow(b, 61 * k, 55 * k, warning * .42f);
    }
    for (int j = 0; j < 4; j++) {
        float sag = 34 + 40 * r.f();
        P a = pt(351 + j * 5, 6 + j * 5), b = pt(558 - j * 7, 23 - j * 3);
        for (int i = 0; i < 64; i++) {
            auto wire = [&](float t) {
                if (j == 3)
                    return a + P{70 * (1 - expf(-6 * t)), t * 165};
                return lerp(a, b, t) + P{0, sag * t * 4 * (1 - t) + 3 * sinf(5 * t)};
            };
            if (j == 3 && i > 34)
                break;
            g.line(wire(i / 64.f), wire((i + 1.08f) / 64.f), .56f + .19f * j, shadow);
        }
    }
}

static void train() {
    auto &g = bridge;
    Rng r{3091};
    V3 ink = night * .6f, deck = steel * .065f, rimLight = mist * .52f;
    V3 paint = enamel * .76f;
    // Cars along the tangent of the near track. A second vanishing point
    // locates the windscreen, headlights and bull bar across the cab.
    for (int car = 0; car < 2; car++) {
        float start = 638 + car * 189;
        auto p = [&](float x, float y) {
            float u = start + x;
            return P{u, rim(u) - 7 - y * (1 + .00125f * (u - 638))};
        };
        auto body = [&](float x, float y, float w, float h, V3 c) {
            g.quad(p(x, y), p(x + w, y), p(x + w, y + h), p(x, y + h), c);
        };
        for (int j : {15, 39, 138, 162}) {
            P b = p(j, 6);
            float s = 10 + car * 2;
            g.disk(b, s * .87f, s, ink);
            g.disk(b, s * .56f, s * .67f, deck);
            g.disk(b, s * .32f, s * .44f, ink);
            g.line(p(j - 12, 9), p(j + 12, 9), 3, ink);
        }
        body(-3, 10, 191, 58, ink);
        body(0, 6, 181, 7, ink);
        for (int i = 0; i < 16; ++i)
            body(9 + i * 10, 8, 9, 1.2f, deck);
        for (int i = 0; i < 4; ++i) {
            body(57 + i * 18, 3, 16, 8, ink);
            body(58 + i * 18, 5, 14, 1, deck);
            body(59 + i * 18, 8, 10, 1.4f, steel * .17f);
        }
        body(0, 20, 182, 57, deck);
        body(0, 23, 182, 49, paint * .73f);
        for (int i = 0; i < 65; ++i)
            body(i * 2.8f, 23, 2.8f, 48, paint * (.42f + .34f * gauss((i - 6) / 14.f) + .11f * r.f()));

        body(0, 44, 182, 24, ink);
        body(0, 31, 182, 5, ink);
        body(0, 30, 182, 1, enamel * 1.75f);
        body(0, 15, 182, 3, deck * 2);
        body(0, 72, 182, 6, steel * .21f);
        for (int i = 0; i < 45; ++i) {
            float x = 1 + i * 4;
            body(x, 71, 3, .46f, steel * (.21f + .48f * r.f()));
            body(x, 15, .55f, 1.3f, ink);
        }
        body(0, 77, 182, 1, rimLight);
        body(0, 68, 182, 1, enamel * 1.45f);
        for (int k = 0; k < 9; k++) {
            float x = k * 20 + 2;
            body(x, 45, 19, 22, deck * .46f);
            body(x, 47, 16, 18, ink);
            if ((!car && k > 4) || k == 3) {
                for (int j = 0; j < 10; j++)
                    body(x + 1, 48 + j * 1.67f, 14, .64f, steel * (.08f + .16f * r.f()));
            } else {
                body(x + 1, 49, 14, 15, gold * (1.12f + 1.7f * r.f()));
                body(x + 1, 49, 14, 4, copper * 1.33f);
                for (int i = 0; i < 4; i++)
                    if (r.f() > .5f)
                        body(x + 1 + r.f() * 12, 49, 2, 4 + r.f() * 9, copper * .29f);
                body(x + 2, 62, 12, .9f, YELLOW * 4);
                body(x + 10, 49, 1, 15, deck);
            }
            if (k == 1 || k == 7) {
                body(x - 2, 18, 1, 51, ink);
                body(x + 17, 18, 1, 51, ink);
                body(x + 1, 35, 3, 2, deck);
                body(x + 1, 24, 14, 1, ink);
                for (int i = 0; i < 3; i++)
                    body(x, 13 + i * 2.8f, 17, 1, steel * .36f);
            }
            body(x + 4, 39, 7, 1.5f, enamel * .96f);
            for (int i = 0; i < 3; i++)
                body(x + 1 + 5 * i, 26, .7f, .9f, ink);
        }
        for (int i = 0; i < 12; i++) {
            float x = 8 + 13 * i;
            body(x, 78, 8, 3 + r.f() * 4, deck);
            body(x, 80, 7, .72f, rimLight);
        }
        body(18, 78, 39, 9, ink);
        body(18, 86, 39, 1, steel * .62f);
        for (int i = 0; i < 11; i++)
            body(20 + i * 3, 80, 1.4f, 5, deck * 1.7f);
        g.line(p(18, 85), p(18, 90), 2.4f, deck);
        g.lamp(p(18, 90), 2.3f, warning * 3);
        g.glow(p(18, 90), 55, 40, warning * .67f);
    }
    auto f = [](float x, float y) { return P{576 + x + std::max(y - 44, 0.f) * .19f, 330 - .17f * x - y}; };
    auto face = [&](float x, float y, float w, float h, V3 c) {
        g.quad(f(x, y), f(x + w, y), f(x + w, y + h), f(x, y + h), c);
    };
    face(0, 6, 62, 38, ink);
    face(0, 44, 62, 29, ink);
    face(3, 73, 56, 5, deck);
    face(6, 77, 50, 2, gleam * .61f);
    face(0, 22, 62, 22, enamel * .82f);

    face(0, 22, 6, 22, enamel * .39f);
    face(58, 22, 4, 22, enamel * .52f);
    face(58, 44, 5, 28, deck);
    face(1, 46, 58, .9f, gleam);
    face(0, 2, 62, 6, ink);
    face(0, 7, 62, 1, steel * .24f);
    face(0, 3, 62, 1, steel * .26f);
    for (int i = 0; i < 6; ++i)
        face(i * 10 + 2, 9, 1, 8, steel * .28f);
    face(0, 42, 62, 2, enamel * 1.69f);
    face(1, 44, 59, 1, steel * .59f);
    face(0, 45, 1.7f, 26, rimLight);
    face(0, 23, 1.7f, 19, gold * 2);
    face(0, 18, 62, 4, copper * .88f);
    face(0, 17.55f, 62, .45f, steel * .46f);
    g.line(f(0, 23), f(0, 44), .66f, mist * .88f);
    g.line(f(61, 43), f(61, 73), .66f, ice * .87f);
    for (int i : {0, 1}) {
        float x = 4 + 28 * i;
        face(x, 48, 25, 21, steel * .42f);
        face(x + 1, 49, 23, 19, lapis * .23f);
        face(x + 1, 61, 23, 7, ice * .29f);
        face(x + 1, 49, 3, 19, ice * .48f);
        face(x + 18, 50, 1.3f, 18, deck);
        for (int j = 0; j < 35; ++j) {
            P q = f(x + 2 + 20 * r.f(), 51 + 15 * r.f());
            g.line(q, q + P{-.14f, .2f + 1.23f * r.f()}, .16f, mist, .22f);
        }
        g.line(f(x + 2, 68), f(x + 24, 68), .4f, ice * .58f);
        g.line(f(x + 1, 48), f(x + 23, 48), .48f, enamel * .34f);
        g.line(f(x + 4, 47), f(x + 18, 59), .85f, ink);
        g.line(f(x + 11, 60), f(x + 23, 58), 1, ink);
        face(5 + 36 * i, 31, 17, 8, ink);
        face(5 + 36 * i, 39, 17, 1, deck);
        face(26 + 9 * i, 37, 2, 3, ink);
        g.lamp(f(9 + 42 * i, 35), 2.65f, YELLOW * 3);
        g.lamp(f(14 + 32 * i, 35), 1.42f, YELLOW * 3);
        face(5 + 45 * i, 26, 6, 2, rose * 2.4f);
        face(3 + 40 * i, 10, 17, 4, deck * 2);
        face(4 + 40 * i, 11, 14, 4, ink);
    }
    face(23, 25, 16, 11, deck);
    for (int i = 0; i < 4; i++)
        face(24, 26 + 2.4f * i, 14, 1, ink);
    for (int i = 0; i < 9; i++)
        g.quad(f(6.5f * i, 18), f(6.5f * i + 3, 18), f(6.5f * i + 7, 22), f(6.5f * i + 4, 22), ink);
    face(23, 5, 15, 10, deck);
    face(25, 4, 11, 7, ink);
    face(24, 72, 13, 4, ink);
    g.lamp(f(30, 74), 1.6f, YELLOW * 3);
    for (int i : {0, 1}) {
        P a = f(9 + 42 * i, 35);
        for (int j = 0; j < 18; j++) {
            float t = j / 18.f;
            P b = a - P{t * 225, t * 37};
            g.glow(b, 37 + 56 * t, 6 + 31 * t, YELLOW * (1.08f * sq(1 - t)));
        }
    }
}

static void build_scene() {
    EXPOSURE = .546f;
    BLOOM = .62f;
    TOP_CALM = .72f;
    Rng r{1347};
    flash({178, 26}, {93, 164}, .91f, r, 0);
    tower(273, 232, .91f, -.34f, true);
    tower(362, 242, .71f, .22f, false);
    viaduct();
    train();
    // Ballistic spray is short at the lip, pulled into streaks by the gusts.
    for (int i = 0; i < 25400; i++) {
        float age = sq(r.f()), energy = r.f(), x, y;
        if (i < 14600) {
            float t = -1.28f + 1.87f * r.f();
            float d = 111 + 8 * t + (r.f() + r.f() - 1) * 24;
            x = 520 + d * sinf(t);
            y = 196 - d * cosf(t);
            if (x > 561) {
                x = 561 + 400 * r.f();
                y = 88 + 98 * sm(527, 819, x) - 19 * sinf((x - 540) * .026f) * sm(606, 902, x) +
                    29 * (r.f() - .5f);
            }
            x -= age * (14 + 74 * r.f());
            y += age * (83 * age - 115 * energy);
        } else {
            x = 960 * r.f();
            y = rim(x) - 6 + 20 * (r.f() - .5f);
            x -= age * (11 + 44 * r.f());
            y += age * (105 * age - 95 * energy);
        }
        if (y < 18)
            continue;
        float a = .068f + .39f * sq(r.f());
        foam.drop({x, y}, P{-.56f, age - .52f} * (a * (2 + age * 3)), a,
                  mix(mist, frost, energy) * ((.44f + 4.5f * sq(r.f())) * sm(15, 48, y)));
    }
    for (int i = 0; i < 11500; i++) {
        float a = sq(r.f()), x = 965 * r.f(), y = 550 * r.f();
        P d = {-.68f - .2f * r.f(), 1};
        weather.drop({x, y}, d * (.76f + 4.74f * a), .065f + .134f * a,
                     mix(steel, ice, r.f()) * (.021f + .36f * sq(r.f()) * sm(0, 53, y)));
    }
}
static V3 valley(float x, float y) {
    V3 c = deluge(x, y);
    c = breaker(x, y, c);
    c = foam.paint(x, y, c);
    c = bridge.paint(x, y, c);
    float n = cloud(.021f * x + .042f * y, y * .039f, 6);
    float beam =
        gauss((y - 295 - .16f * (x - 585)) / (5 + .11f * fabsf(x - 585))) * sm(350, 568, x) * sm(590, 576, x);
    c += YELLOW * (beam * .81f);
    c += warning * (.17f * gauss((x - 665) / 56) * gauss((y - 259) / 36));
    c += ice * (.21f * sq(n) * gauss((y - rim(x) - 101) / 69) * gauss((x - 438) / 193));
    float vapor = sm(9, 73, y - rim(x)) * (.54f + .46f * n);
    float rain = cloud(.049f * x + .11f * y, .092f * y + n, 5);
    c += ice * (sm(40, 93, y - rim(x)) * sm(.38f, .86f, n + .39f * rain) * .29f * gauss((x - 396) / 114));
    c += warning * (sq(rain) * .17f * gauss((y - rim(x) - 38) / 71) * gauss((x - 139) / 147));
    float wash = gauss((x - 331) / 172) * .46f + .12f * gauss(x / 233);
    c = mix(c, ice * (.12f + .35f * sq(n)), vapor * wash * .81f);
    c += gleam * (sq(n) * sm(350, 499, y) * gauss((x - 312) / 232) * .31f);
    if (x > 568 && y > 218 && y < rim(x) + 9) {
        float skin = sm(218, 254, y) * sm(568, 595, x) * sm(9, 0, y - rim(x));
        float patina = fbm2(.79f * x, .82f * y, 4);
        c *= 1 + skin * ((patina - .46f) * .29f + .21f * (rain - .48f));
    }
    return weather.paint(x, y, c);
}
