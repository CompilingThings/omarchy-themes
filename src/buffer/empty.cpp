// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/brush.h"
#include "buffer/range.h"

static const V3 honey = unit(YELLOW * YELLOW);
static const V3 shale = unit(BACKGROUND * BLUE * MAGENTA);
static const V3 rust = unit(ORANGE * MAGENTA * BACKGROUND);
static const V3 skyBlue = unit(CYAN * BLUE * BLUE);
static Layer works, oldTown, bank, shadows;
#include "buffer/basilica.h"
static constexpr float sunX = 262, sunY = 119;
static float crest(float x) { return 143 - .000304f * sq(x - 510); }
static float bottom(float x) { return 300 + .000168f * sq(x - 510); }
static float warmth(float x) { return gauss((x - sunX) / 193); }

static V3 morning(float x, float y) {
    float glow = warmth(x);
    float n = cloud(.013f * x, .072f * y + 1, 7);
    float a = cloud(.009f * x + 1.5f * n, .047f * y + x * .003f, 6);
    float thin = sm(.39f, .79f, .74f * a + .26f * n);
    float bright = sm(-18, 146, y);
    V3 sky = mix(steel * .091f, MAGENTA * .81f, bright) + copper * (.21f * glow);
    sky += mix(copper, honey, glow) * ((.06f + 2.18f * glow) * sq(bright));
    sky = mix(sky, shale * .12f + RED * (.64f * bright * glow), .85f * thin);
    sky += gold * (sm(.22f, .47f, a) * sm(.58f, .42f, a) * .67f * bright * glow);
    return sky;
}

// Reverse view along the reservoir. Reuse the relief model for the two
// ridges behind the dam but light their east faces from the new pass.
static void skyline() {
    using namespace alps;
    paint = {W, H, std::vector<V3>(W * H)};
#pragma omp parallel for
    for (int j = 0; j < 148 * S; ++j)
        for (int i = 0; i < W; ++i)
            paint.p[j * W + i] = morning(float(i) / S, float(j) / S);
    static const Knot peaks[] = {
        {0, 71},    {58, 21},  {90, 66},  {117, 54}, {155, 78}, {169, 68}, {198, 100}, {231, 119}, {260, 130},
        {298, 123}, {335, 93}, {354, 99}, {392, 61}, {409, 69}, {427, 46}, {448, 57},  {456, 52},  {486, 91},
        {550, 61},  {588, 30}, {605, 56}, {617, 51}, {649, 84}, {698, 91}, {755, 47},  {768, 54},  {790, 25},
        {811, 52},  {820, 45}, {873, 81}, {914, 42}, {933, 64}, {960, 38}};
    static const Knot foothills[] = {{0, 38},    {38, 73},   {60, 68},   {105, 92}, {171, 103}, {238, 141},
                                     {301, 146}, {371, 115}, {405, 114}, {459, 93}, {467, 102}, {522, 72},
                                     {548, 98},  {570, 87},  {637, 122}, {705, 98}, {731, 108}, {805, 78},
                                     {828, 88},  {886, 37},  {908, 48},  {954, 19}, {960, 34}};
    for (int k = 1; k <= 2; k++) {
        constexpr int rows = 134 * S;
        std::vector<float> line(W), map(rows * W);
        for (int i = 0; i < W; i++)
            line[i] = k == 1 ? through(peaks, float(i) / S) : through(foothills, float(i) / S);
#pragma omp parallel for
        for (int j = 0; j < rows; j++)
            for (int i = 0; i < W; i++)
                map[j * W + i] = alps::height(line.data(), k, float(i) / S, float(j) / S - 10);
#pragma omp parallel for schedule(static, 48)
        for (int i = 0; i < W; ++i) {
            float x = float(i) / S, side = x < sunX ? 1 : -1, w = warmth(x);
            int top = 147 * S;
            V3 prior = {};
            float prev = top;
            for (int j = rows - 4; j >= 3; --j) {
                const auto *m = &map[j * W + i];
                float y = *m;
                if (y * S > top + 2)
                    continue;
                float dx = i > 0 && i < W - 1 ? (m[1] - m[-1]) * .5f * S : 0,
                      dz = (m[W] - m[-W]) * .5f * S - .26f;
                V3 normal = norm(v3(dx, 1, dz));
                float lit = sat(side * normal.x + .37f * normal.y - .21f * normal.z);
                float snow =
                    sm(88, 37, y + 17 * (n2(.15f * x, .12f * j / S) - .5f)) * sm(.32f, .76f, normal.y);
                float rim = sat(.61f + .82f * (m[3 * W] + m[-3 * W] - 2 * y));
                V3 c = shale * (.034f + .051f * normal.y + .16f * snow);
                c += gold * ((.11f + 1.31f * snow) * lit * (.39f + .61f * rim));
                c += mix(MAGENTA, copper, w) * ((.11f + .54f * sm(28, 148, y)) * (.55f + w));
                if (k == 2)
                    c *= .29f;
                int row = std::max(0, (int)ceilf(y * S));
                while (top > row) {
                    --top;
                    paint.p[top * W + i] = mix(c, prior, sat((top - y * S) / fmaxf(.01f, prev - y * S)));
                }
                prior = c;
                prev = y * S;
            }
        }
    }
}

static float zero(float x, float y) {
    float u = fabsf(x), v = fabsf(y);
    float outline = std::max({u - 4.8f, v - 7.9f, (u + v - 10.1f) * .707f});
    return fminf(fabsf(outline) - 1.03f, fmaxf(v - 5.92f, fabsf(x + .67f * y) - 1.03f));
}
static float reading(float x, float y) {
    if (x < -15)
        return zero(x + 22.5f, y);
    if (x >= 0)
        return zero(x - (x < 15 ? 7.5f : 22.5f), y);
    return fmaxf(fabsf(y - 2) - 6, fabsf(fabsf(x + 7.5f) - .75f * fabsf(y - 2)) - 1.12f);
}

// Recessed upstream bays. Pale mineral lines mark the successive drawdowns.
static V3 concrete(float x, float y) {
    float top = crest(x), height = bottom(x) - top;
    if (y < top)
        return alps::sky(x, y);
    float t = (y - top) / height;
    float z = y - top, u = (x - 506) * (1 - .055f * t * t);
    float phase = asinhf(u / 397) * 397 / 43;
    float s = fr(phase + .5f) - .5f, id = floorf(phase + .5f);
    float wet = fbm2(.36f * u, .026f * y, 5), grit = cloud(.65f * x, .5f * y, 4);
    float salt = sm(.45f, .83f, wet + .36f * grit);
    float scale = 1 + .47f * sq(u / 451);
    float v = z / scale, r = fabsf(s), p = r - .058f - .097f * t * t;
    float j = h1(41 + int(id));
    float blocks = fr((phase + .5f) * 4);
    float joints = fr(v * .108f);
    float facing = h2(floorf((phase + .5f) * 4), floorf(v * .108f));
    V3 c = shale * (.038f + .053f * grit + .055f * facing + .052f * j);
    if (blocks < .021f || joints < .024f)
        c *= .31f;
    if (blocks > .982f || joints > .977f)
        c *= 1.4f;
    c *= .36f + .94f * wet;
    if (p < 0) {
        c *= 1.43f;
        if (p > -.024f)
            c *= s < 0 ? 1.6f : .37f;
        if (r < .027f)
            c *= .3f;
        if (r < .007f && v < 65)
            c += brass * .19f;
    } else
        c *= .36f + .54f * sm(0, .12f, p);
    if (v < 19)
        c *= .38f;
    if (v < 2)
        c = steel * .29f + gold * .39f;
    if (v > 3 && v < 6 && fr(phase * 7) > .076f)
        c = shale * .096f;
    if (v > 3 && v < 6 && fr(phase * 7) > .076f && id == -8)
        c = gold * 1.68f;
    if (v > 7 && v < 8)
        c = brass * .41f;
    if (v > 11 && v < 16 && fr(phase * 26) > .22f && fr(v * .641f) > .49f &&
        h2(floorf(phase * 26), floorf(v * .641f)) > .48f)
        c = gold * (.24f + j);
    if (v > 19 && v < 20)
        c = steel * .06f;
    if (t > .21f) {
        float strata = t * 7 + wet * .042f + grit * .024f;
        c += mix(MAGENTA, ice, .48f) * ((.042f * sm(.71f, 1, fr(strata)) + .062f * sm(.85f, 1, t)) * salt);
        c *= .79f + .41f * sm(.09f, .59f, fr(strata));
    }
    if (t > .69f && t < .721f)
        c *= .18f;
    if (fabsf(t - .69f) < .003f)
        c = steel * .36f;
    if (fabsf(t - .708f) < .005f && center(phase * 4) < .06f)
        c = gold * (.41f + j);
    // Closed gates below the service line.
    if (t > .72f && fabsf(u) < 58) {
        float k = center(u / 34);
        if (k < .44f) {
            c = soot * (.014f + .058f * fr(z * .58f));
            if (k > .395f || k < .027f)
                c = steel * .142f;
            if (t < .758f)
                c = steel * .062f;
            if (t > .947f)
                c += ice * (.17f * salt);
        }
    }
    float tx = (u + 137) * 1.1f, ty = v - 58;
    float border = fmaxf(fabsf(tx) - 38, fabsf(ty) - 17);
    if (border < 2.6f) {
        c = soot * .022f;
        if (border < 1.5f)
            c = steel * .13f;
        if (border < .5f)
            c = soot * (.018f + .021f * wet);
        if (fabsf(border + 1) < .21f)
            c = gold * .31f;
        if (fr(ty * .84f) < .34f)
            c *= .41f;
        if (ty > 12 && ty < 13.6f && fabsf(tx) < 30 && fr(tx * .5f) > .26f)
            c = tx < -28 ? gold : steel * .16f;
        if (fabsf(tx) < 32) {
            float d = reading(tx, ty);
            c += honey * (sm(.15f, -.09f, d) * 2.82f + .19f * gauss(d / 3));
        }
    }
    float drop = sm(.51f, 1, t);
    c += steel * (.054f * drop);
    return c;
}

static void machinery() {
    auto &g = works;
    for (float x = 1; x < 959; x += 2.8f) {
        float y = crest(x);
        g.line({x, y + .2f}, {x, y - 2.34f}, .23f, night);
        g.line({x, y - 2.1f}, {x + 2.92f, crest(x + 2.92f) - 2.1f}, .28f, night);
        if (center((x - 12) / 49) < .029f) {
            g.box(x - 3, y - 4, 6, 5, night);
            g.box(x - 1.5f, y - 6, 3, 2, night);
            g.line({x, y - 5}, {x, y - 10}, .34f, night);
            g.lamp({x, y - 10}, .52f, signal);
        }
    }
    for (float x : {438, 574}) {
        float y = crest(x);
        g.quad({x - 12, y - 21}, {x + 12, y - 21}, {x + 22, 301}, {x - 22, 301}, soot * .026f);
        for (int i = -1; i <= 1; i++) {
            g.line({x + 8 * i, y - 21}, {x + 16 * i, 301}, 5, shale * .101f);
            g.line({x + 8 * i - 2, y - 21}, {x + 16 * i - 2, 301}, .67f, steel * .24f);
        }
        for (int j = 0; j < 31; j++)
            g.box(x - 1.5f, y + 4.7f * j, 3, 3.1f, j > 27 ? brass * .87f : night);
        g.box(x - 13, y - 33, 26, 19, night);
        g.box(x - 6, y - 39, 12, 6, night);
        g.box(x - 4, y - 43, 8, 4, shale * .082f);
        g.box(x - 13, y - 33, 26, .8f, copper * .56f);
        for (int i = -6; i <= 6; i++)
            g.box(x - 1 + 1.81f * i, y - 29, 1.56f, 3, h1(i + 23) > .29f ? gold * .92f : steel * .18f);
        for (int i : {-4, 1, 3}) {
            float z = i == 1 ? 57 : 49;
            g.line({x + i, y - 38}, {x + i, y - z}, .4f, night);
            if (i == 1)
                g.lamp({x + i, y - z}, .78f, signal * 2);
        }
        g.box(x - 12, y - 17, 24, 1.14f, brass * .64f);
        g.box(x - 16, y + 91, 32, 5, night);
        g.box(x - 16, y + 91, 32, .74f, steel * .28f);
        g.box(x - 19, y + 111, 38, 4, steel * .065f);
    }
}

// A ruined hamlet on the terraces. The two wall planes share a plinth
// but catch quite different light. Missing tiles expose the rafters.
static void house(Layer &g, Rng &r, float x, float y, float s, int depth) {
    bool lit = x > sunX;
    float w = 12 + 13 * r.f(), h = 12 + 27 * r.f(), b = 11 + 19 * r.f(), z = 5 + 14 * r.f();
    float k = lit ? -1 : 1;
    V3 dark = night * .78f, base = mix(shale, rust, r.f() * .48f) * (.057f + .075f * r.f());
    V3 light = mix(gold, copper, r.f()) * (.21f + .36f * r.f());
    V3 fog = mix(shale, copper, .7f * warmth(x)) * (depth == 0   ? .16f
                                                    : depth == 1 ? .061f
                                                    : depth == 2 ? .018f
                                                                 : 0);
    dark += fog;
    base += fog;
    V3 side = mix(base, light, .47f);
    V3 roof = shale * (.014f + .06f * r.f()) + fog;
    float slope = (r.f() - .5f) * (.12f + .14f * sq(r.f()));
    float direction = (x - sunX) * .0038f;
    if (depth > 0) {
        P a = {x - s * w * .48f, y}, b = {x + s * w * .56f, y};
        P shadow = P{direction, .47f} * (s * (h + z));
        shadows.quad(a, b, b + shadow, a + shadow, night, .42f);
    }
    auto p = [&](float a, float v) { return P{x + s * k * (a + slope * v), y + s * v}; };
    P a = p(-.5f * w, -h), c = p(.5f * w, -h), d = p(0, -h - z);
    P e = {s * k * b, -s * b * .24f}, down = {0, s};
    auto block = [&](float u, float v, float dx, float dy, V3 color) {
        g.mark(p(u, v), {s * k * dx, 0}, P{s * k * slope * dy, s * dy}, color);
    };
    P t = p(0, h) - p(0, 0);
    g.mark(c, e, t, side, 1, Layer::Flat, (dark - side) * .78f);
    g.mark(a, c - a, t, base, 1, Layer::Flat, (dark - base) * .79f);
    g.tri(a, c, d, base);
    int rows = h > 25 ? 3 : h > 16 ? 2 : 1;
    for (int j = 0; j < rows; j++) {
        for (int i = 0; i < 3; i++) {
            float u = -w * .33f + i * w * .33f - 1.5f, v = -h + 2.23f + j * h / rows;
            block(u - .29f, v - .32f, 3.58f, 5.3f, base * 1.22f);
            block(u, v, 3, 4.7f, dark);
            block(u, v, 2.8f, .47f, roof);
            if (r.f() < .22f)
                block(u + .17f, v + .4f, .84f, 3.51f, light * .94f);
            if (r.f() > .32f)
                block(u + 1.32f, v, .33f, 4.75f, base);
            if (r.f() > .51f)
                block(u, v + 2.2f, 3, .48f, base);
            P start = c + e * (i * .31f + .094f) + t * ((2.3f + j * h / rows) / h);
            g.mark(start, e * .154f, t * (4.8f / h), dark);
            g.line(start + t * (5.1f / h), start + t * (5.1f / h) + e * .177f, .47f * s, light);
        }
    }
    block(-2, -7, 4, 7.3f, dark);
    block(-1.6f, -h - 4.87f, 3.2f, 3.45f, dark);
    for (int i = 0; i < 15; i++) {
        float m = r.f();
        g.line(a + t * m, a + t * m + (c - a) * r.f(), s * (.17f + r.f() * .57f), dark, .36f);
    }
    bool broken = r.f() < .43f;
    float gap = r.f() * .62f + .17f;
    g.tri(d, c, c + e, roof);
    g.tri(d + e, c + e, d, roof);
    for (int j = 0; j < 13; j++) {
        float m = j / 13.f;
        P left = d + e * m, delta = (c - d) * 1.14f;
        g.line(left, left + delta, s * .62f, dark);
        if (broken && fabsf(m - gap) < .16f)
            continue;
        g.mark(left, e * .079f, delta, roof * (.61f + .52f * r.f()));
        for (int i = 0; i < 7; i++) {
            P shingle = left + delta * (i / 7.f);
            g.mark(shingle, e * .076f, delta * .106f, (r.f() > .25f ? roof : base) * (.55f + .77f * r.f()));
            g.line(shingle, shingle + e * .076f, .19f * s, side * .6f);
        }
    }
    g.line(d, d + e, .93f * s, light);
    g.line(d, c + down, .91f * s, dark);
    g.line(d, a + down, s * .94f, dark);
    g.line(d + P{0, -s * .54f}, a, s * .38f, light);
    g.line(c, c + e, s * .79f, dark);
    if (r.f() > .18f) {
        P chimney = d + e * .71f + P{s * k * 3, s * 2};
        g.mark(chimney, {2.7f * s, 0}, {0, -s * 8}, dark);
        g.line(chimney, chimney - down * 8, .46f * s, light);
        g.line(chimney - down * 8 - P{s * .68f, 0}, chimney - down * 8 + P{s * 3.4f, 0}, s, dark);
    }
    for (int i = 0; i < 8; ++i) {
        float u = -w * .5f + w * h2(i, int(x));
        block(u, -3.1f, .51f, 3.5f, dark);
    }
    g.line(p(-w * .5f, 0), p(.5f * w, 0), s * .87f, dark);
    g.glow({x, y}, w * s * 1.57f, 4 * s, ice * (depth == 2 ? .083f : .026f));
}

static void bellTower() {
    auto &g = oldTown;
    V3 ash = shale * .057f, face = shale * .115f, sill = rust * .36f, warm = gold * .68f,
       edge = honey * 1.59f;
    float origin = 669;
    auto p = [&](float x, float y) { return P{origin + x, y}; };
    auto rect = [&](float x, float y, float w, float h, V3 c) { g.box(origin + x, y, w, h, c); };
    auto line = [&](float a, float b, float c, float d, float w, V3 color) {
        g.line(p(a, b), p(c, d), w, color);
    };
    // Mortar courses and the narrow sunlit return wall.
    g.mark(p(-31, 155), {62, 0}, {0, 219}, face, 1, Layer::Flat, night - face);
    g.mark(p(-53, 151), {22, 4}, {0, 217}, sill, 1, Layer::Flat, ash - sill);
    Rng r{352};
    for (int j = 0; j < 56; j++) {
        float y = 156 + j * 3.85f;
        for (int i = 0; i < 9; i++) {
            float x = -30 + 6.6f * i + 3 * (j % 2);
            rect(x, y, 6.45f, 3.59f, mix(night, face, r.f()) * (1 - .69f * j / 56));
        }
    }
    for (int j = 0; j < 54; j++) {
        float y = 156 + j * 3.85f;
        for (int i = 0; i < 3; i++) {
            float x = -51 + i * 6.3f + 1.42f * (j % 2);
            g.mark(p(x, y), {6.17f, 1.17f}, {0, 3.66f}, rust * (.28f + .31f * r.f()), .31f);
        }
        g.mark(p(-50, y), {19, 3.41f}, {0, .23f}, ash, .52f);
    }
    for (float x : {-52, -31, 25}) {
        rect(x, 156, 5, 215, ash);
        rect(x, 160, 1.1f, 198, x == 25 ? sill : warm);
        for (int i = 0; i < 21; i++)
            rect(x, 165 + 9 * i, 5, 4.23f, face);
    }
    for (float y : {164, 229, 236, 297, 341}) {
        rect(-33, y, 66, 5, night);
        rect(-34, y, 68, 1.57f, sill);
        rect(-33, y + 2, 65, .48f, warm);
        g.mark(p(-55, y - 4), {22, 4}, {0, 5}, sill);
        line(-55, y - 4, -33, y, 1.1f, warm);
        for (int i = 0; i < 14; i++)
            rect(-30 + 4.5f * i, y + 3, 2.24f, 3, ash);
        g.quad(p(-53, y + .66f), p(-32, y + 4.65f), p(-32, y + 12), p(-53, y + 5.69f), night, .56f);
        g.box(origin - 31, y + 4, 62, 4, night, .62f);
    }
    auto arch = [&](float x, float y, float w, float h, V3 c) {
        g.disk(p(x, y), w, w, c);
        rect(x - w, y, 2 * w, h, c);
    };
    for (int i = -1; i <= 1; i++) {
        float x = i * 15.f;
        arch(x, 257, 6.7f, 29, face);
        arch(x, 257, 5.8f, 28, night);
        arch(x, 258, 4.2f, 26, shale * .023f);
        rect(x - 4.7f, 259, .69f, 25, sill);
        for (int j = 0; j < 12; j++)
            rect(x - 4.25f, 258 + 2.1f * j, 8.64f, 1.1f, night);
        arch(x, 312, 4, 20, night);
        rect(x - 3.7f, 311, .63f, 20, sill);
    }
    for (int i = 0; i < 3; i++) {
        float x = -46 + i * 5.f;
        arch(x, 189 + i, 1.76f, 22, ash);
        rect(x + .96f, 190 + i, .49f, 22, gold * .56f);
        for (int j = 0; j < 4; j++)
            rect(x - 1.6f, 192 + i + j * 5, 3, .72f, sill);
        arch(x, 255, 1.68f, 29, night);
        rect(x + 2, 256, .51f, 28, warm);
    }
    arch(0, 359, 11, 16, night);
    for (int i = 0; i < 14; i++)
        rect(-26 + i * 3.7f, 344, .97f, 22, ash);
    // Gabled lantern, open belfry and steep weathered copper spire.
    rect(-53, 139, 84, 22, ash);
    for (int i = 0; i < 7; i++) {
        float x = -26 + i * 8.7f;
        arch(x, 148, 3, 11, night);
        rect(x - 3.6f, 147, .62f, 10, sill);
        rect(x - 3.2f, 146, .4f, 8, warm);
    }
    for (float y : {137, 159}) {
        rect(-57, y, 93, 3.8f, night);
        rect(-58, y, 95, .73f, warm);
        rect(-57, y + 2, 92, .48f, face);
    }
    for (int i = 0; i < 4; i++) {
        float x = -51 + i * 5;
        arch(x, 148, 1.63f, 8, sill);
    }
    for (float x : {-53, -29, 29}) {
        g.tri(p(x - 4, 139), p(x, 111), p(x + 4, 139), night);
        line(x - 4, 137, x, 111, .93f, warm);
        rect(x - 1.2f, 123, 3, 10, ash);
        g.disk(p(x, 111), 1.32f, 1.32f, brass);
    }
    P apex = p(-10, 57);
    auto roof = [&](float u) {
        float a = 1 - std::pow(u, 1.27f);
        return P{apex.x + a * 10, apex.y + a * 80};
    };
    for (int i = 0; i < 46; i++) {
        float a = i / 46.f, b = (i + 1) / 46.f;
        P m = roof(a), n = roof(b);
        float w = 38 * sq(1 - a) + 2 * (1 - a), v = 38 * sq(1 - b) + 2 * (1 - b);
        P left = m - P{1.31f * w, 0}, right = m + P{w, 0}, l = n - P{1.31f * v, 0}, rr = n + P{v, 0};
        g.quad(left, m, n, l, mix(shale * .17f, rust * .43f, r.f()));
        g.quad(m, right, rr, n, shale * (.033f + .031f * r.f()));

        g.line(left, l, 1.24f, edge);
        g.line(m, n, .64f, sill);
        g.line(lerp(left, m, .56f), lerp(l, n, .56f), .9f, ash);
        g.line(right, rr, 1, night);
        if (i % 4 == 0)
            g.line(l, rr, .43f, night);
    }
    line(-10, 84, -10, 34, .93f, night);
    g.disk(p(-10, 54), 3, 3, gold * .54f);
    g.disk(p(-10.76f, 53), 1.17f, 1.17f, edge);
    line(-23, 42, 3, 42, .86f, night);
    g.tri(p(-24, 42), p(-17, 39), p(-17, 45), night);
    g.quad(p(-4, 42), p(5, 39), p(4, 42), p(6, 45), night);
    // The stopped clock has no numerals. Its metal hands catch the dawn.
    P o = p(0, 199);
    auto dial = [&](float a, float r) { return o + P{sinf(a), -cosf(a)} * r; };
    auto disc = [&](float r, V3 c) { g.disk(o, r, r, c); };
    for (float a : {.25f, .75f, 1.25f, 1.75f}) {
        P q = dial(a * PI, 32.85f);
        g.disk(q, 2.13f, 2.13f, brass * .61f);
        g.disk(q, 1.6f, 1.6f, ash);
        g.disk(q, .74f, .74f, gold);
    }
    g.disk(o + P{2.2f, 1.8f}, 28.74f, 28.74f, night, .6f);
    disc(28.3f, night);
    disc(27.2f, sill);
    disc(26.6f, ash);
    disc(24.6f, brass);
    disc(23.8f, night);
    disc(22.4f, honey * 1.16f);
    disc(21.6f, honey * .94f);
    disc(17.5f, ash);
    disc(16.8f, gold * 1.25f);
    disc(14.5f, honey * 1.19f);
    for (int i = 0; i < 60; i++) {
        float a = i * PI / 30;
        g.line(dial(a, i % 5 == 0 ? 16.6f : 19.7f), dial(a, 21.6f), i % 5 == 0 ? 1.39f : .47f, night);
        if (i % 5 == 0)
            g.disk(dial(a, 25.78f), .71f, .71f, edge);
    }
    for (float a : {1.07f, -1.25f}) {
        g.line(o, dial(a, a > 0 ? 19 : 14), 1.31f, night);
        g.quad(o, dial(a - .17f, 10), dial(a, a > 0 ? 20 : 15), dial(a + .17f, 10), night);
    }
    for (int i = 0; i < 24; ++i) {
        float a = i * PI / 12;
        g.line(dial(a, 2.56f), dial(a, 14.5f), .21f, copper, .55f);
    }
    disc(2.53f, night);
    disc(.96f, honey);
    g.glow(o, 47, 48, brass * .38f);
}

// Clusters of dead alder along the former shore.
static void branch(Layer &g, P a, P d, float w, Rng &r, int level, V3 col) {
    P b = a + d;
    P shoulder = lerp(a, b, .54f) + d.normal() * (.065f * d.length() * sinf(a.x * 1.55f + a.y));
    P normal = d.normal();
    g.quad(a - normal * w * .51f, a + normal * w * .51f, shoulder + normal * w * .46f,
           shoulder - normal * w * .46f, col);
    g.quad(shoulder - normal * w * .46f, shoulder + normal * w * .46f, b + normal * w * .27f,
           b - normal * w * .27f, col);
    g.disk(shoulder, .45f * w, .45f * w, col);
    g.disk(a, .45f * w, .45f * w, col);
    if (w > .65f) {
        g.line(a - normal * (w * .47f), shoulder - normal * (w * .43f), w * .095f, brass * .32f);
        g.line(shoulder - normal * (w * .43f), b - normal * (w * .25f), w * .078f, brass * .27f);
    }
    if (level == 0)
        return;
    for (int i = -1; i <= 1; i++) {
        float angle = i * (.28f + .74f * r.f()) + .19f * (r.f() - .5f);
        float length = .47f + r.f() * .32f;
        P step = {d.x * cosf(angle) + d.y * sinf(angle), -d.x * sinf(angle) + d.y * cosf(angle)};
        branch(g, i ? lerp(a, b, .61f + .38f * r.f()) : b, step * length, w * (i ? .52f : .71f), r, level - 1,
               col);
    }
}

static void ruins() {
    Rng r{441};
    for (int j = 0; j < 3; j++)
        for (float x = 36; x < 928;) {
            float y = 309 + 22 * j + sq((x - 501) / 106) * 1.28f + 9 * r.f();
            float s = .25f + j * .21f + .14f * r.f();
            if ((x < 361 || x > 525 || j == 0) && r.f() > .11f)
                house(oldTown, r, x, y, s, j);
            x += s * (21 + 23 * r.f());
        }
    church();
    bellTower();
    masonry();
    for (float x : {131, 175, 209, 241, 273, 336, 524, 775, 822, 863, 917}) {
        float y = 374 + 12 * r.f() + 12 * gauss((x - 317) / 39) + 4 * gauss((x - 737) / 124);
        house(oldTown, r, x, y, (.78f + .49f * r.f()), 2);
    }
    for (P p : {P{348, 384}, P{722, 386}, P{796, 396}, P{110, 406}, P{857, 380}})
        branch(oldTown, p, {2 + r.f() * 4, -9 - r.f() * 17}, 1.92f, r, 4, soot * .019f);
    for (int j = 0; j < 11; ++j) {
        float x = 185 + 165 * r.f(), y = 42 + 35 * r.f() + sq((x - 257) / 27);
        float w = 1.5f + r.f() * 3.7f;
        for (float l : {-1.f, 1.f}) {
            P m = {x + w * l * .55f, y - w * (.23f + .31f * r.f())};
            oldTown.tri({x, y}, m, {x + w * l * .2f, y + .12f * w}, night);
            oldTown.line(m, {x + w * l, y - .2f * w}, w * .11f, night);
        }
    }

    for (int i = 0; i < 10100; i++) {
        float x = 960 * r.f(), y = 381 + 165 * r.f();
        float edge = sm(342, 491, fabsf(x - 472) + 72 * cloud(.023f * x, y * .067f) + 1.37f * (y - 434));
        if (r.f() > edge || y < 419)
            continue;
        float s = .17f + 2.43f * sq(sq(r.f()));
        V3 mid = shale * (.018f + .039f * r.f());
        P a = {x - s, y}, b = {x - r.f() * s, y - s * .63f}, c = {x + .59f * s, y - s * .43f};
        bank.disk({x + s * .2f, y + s * .19f}, s * 1.65f, s * .38f, night, .65f);
        bank.quad(a, b, c, {x + 1.34f * s, y + .26f * s}, mid);
        bank.line(b, c, .27f * s, x > 700 ? ice * .15f : rust * .26f);
    }
    Rng trees{119};
    branch(bank, {61, 467}, {6, -49}, 6.9f, trees, 6, night);
    branch(bank, {900, 507}, {-9, -41}, 6.2f, trees, 6, night);
    for (int i = 0; i < 126; i++) {
        float x = i < 67 ? r.f() * 86 : 868 + 92 * r.f(), y = 483 + 69 * r.f();
        for (int j = 0; j < 11; j++) {
            float dx = 9 * (r.f() - .5f), dy = -4 - 19 * sq(r.f());
            P a = {x + dx, y}, b = a + P{dx * .67f, dy * .64f}, c = b + P{dx, dy * .36f};
            bank.line(a, b, .73f, night);
            bank.line(b, c, .49f, night);
            if (r.f() < .36f)
                bank.line(b, c, .19f, rust * .26f);
        }
    }
    for (int i = 0; i < 260; i++) {
        float x = 960 * r.f(), y = 411 + 146 * r.f();
        float edge = sm(350, 485, fabsf(x - 474) + 76 * cloud(.023f * x, y * .067f));
        if (r.f() > edge || y < 437)
            continue;
        float s = .39f + 1.84f * sq(r.f());
        bank.disk({x, y}, s * 1.8f, s * .82f, night, .68f);
        bank.line({x - s, y - .57f * s}, {x + s, y - s * .74f}, .28f, shale * .16f);
    }
}
static float crack(float x, float y) {
    float d0 = 4, d1 = 4;
    int i = floorf(x), j = floorf(y);
    for (int a = i - 1; a <= i + 1; a++)
        for (int b = j - 1; b <= j + 1; b++) {
            float d = sq(x - a - .11f - .78f * h2(a, b)) + sq(y - b - .11f - .78f * h2(b, a + 143));
            if (d < d0) {
                d1 = d0;
                d0 = d;
            } else
                d1 = fminf(d, d1);
        }
    return sqrtf(d1) - sqrtf(d0);
}
static float pool(float x, float y, float cx, float cy, float w, float h) {
    return (sqrtf(sq((x - cx) / w) + sq((y - cy) / h)) - 1) * h;
}
static V3 basin(float x, float y) {
    float k = 188 / (y - 189);
    float u = (x - 492) * k, v = k * 530;
    float land = fbm2(.019f * u, .013f * v, 6) - .5f;
    float rough = cloud(.17f * u + land * 4, v * .14f, 5) - .5f;
    float grit = cloud(u * 1.23f, v * .79f, 4);
    float a = land + rough * .37f + .17f * (grit - .5f);
    float rev = fbm2(x * .043f + land, y * .18f, 5);
    float z = y + 24 * land + 3 * rough;
    float off = x + 82 * land;
    float d = pool(off, z, 463, 444, 208, 37);
    d = fminf(d, pool(off, z, 605, 426, 111, 21));
    d = fminf(d, pool(off, z, 241, 419, 122, 13));
    d = fminf(d, pool(off, z, 724, 461, 96, 13));
    d = fminf(d, pool(off, z, 425, 365, 89, 9));
    d = fminf(d, pool(off, z, 518, 339, 66, 7));
    d = fminf(d, pool(off, z, 637, 509, 103, 12));
    d = fminf(d, pool(off, z, 355, 398, 58, 6));
    d = fminf(d, pool(off, z, 169, 498, 59, 6));
    d += 12 * rough + 3 * (grit - .5f);
    float minerals = fbm2(u * .063f, v * .105f, 4);
    float edge = fabsf(x - 471) / 477;
    float bed = y + 58 * sq(edge) + 16 * land + 4 * rough + 9 * sinf(.012f * x);
    float face = fr((bed - 298) / (19 + sm(356, 479, y) * 4));
    float step = sm(.63f, .68f, face) * sm(1, .97f, face);
    float dust = .23f + .76f * grit + .56f * rough;
    V3 c = mix(shale, rust, .26f + .54f * minerals) * (.057f + .083f * dust);
    c *= .47f + .72f * rev + .46f * land;
    float sun = gauss((x - 218 + 36 * rough) / 142);
    c += gold * ((.032f + .18f * sun) * (.27f + sq(rev + rough)) * (.39f + grit));
    if (y > 371) {
        float fissure = crack(.069f * u + land * .75f + rough * .1f, .09f * v + land * .66f + .14f * rough);
        float scale = sm(370, 491, y);
        c *= 1 - .83f * sm(.055f, .012f, fissure) * scale;
        c += rust * (scale * gauss((fissure - .066f) * 41) * .054f);
    }
    c *= 1 - step * (.89f - .17f * grit);
    c *= .73f + .17f * rev;
    if (step > 0)
        c += shale * (.09f * step * sq(grit) * fr(face * 14 + rough * .27f));
    c += copper * (gauss((face - .638f) * 47) * (.13f + .38f * sun) * rev);
    c += ice * ((.088f + .44f * sq(rev)) * gauss(d / 11));
    if (d < 3) {
        float ripple = fbm2(x * .075f, y * .69f, 5) - .48f;
        float grain = fbm2(.39f * x, y * 1.72f, 3) - .45f;
        float whirl = a * .42f + cloud(.013f * x + 2 * land, y * .063f, 6);
        float lane = y * .18f + whirl * 1.7f + 3.8f * sinf(.017f * x) + ripple * .44f;
        float pattern = gauss(center(.37f * lane) * 24) + .44f * gauss(center(lane) * 18);
        float stream = sm(.33f, .76f, whirl + .38f * ripple);
        float sparkle = sm(.24f, .48f, ripple + .63f * grain + .32f * rough);
        V3 blue = mix(lapis, mist, stream) * (.17f + sq(whirl) * 1.16f + pattern * 1.52f + grain * .41f);
        blue += frost * (sparkle * 3.2f + gauss((whirl - .66f + .34f * ripple) * 35) * .47f);
        blue += ice * (gauss((d + 3) / 3) * .46f + gauss(d / 1.3f) * .95f);
        float glint =
            gauss((x - 262 + 62 * ripple) / 53) * (.48f + sm(.08f, .31f, ripple + grain * .42f) * 4);
        V3 reflected = oldTown.paint(std::clamp(x + 9 * ripple, 0.f, 959.f),
                                     std::clamp(766 - y * 1.055f + 21 * ripple, 4.f, 539.f), steel * .067f);
        float shade = .29f + .68f * gauss((x - 654 + 13 * ripple) / 67) + .35f * gauss((x - 251) / 72);
        blue = mix(blue, reflected, shade * sm(1.1f, .16f, whirl + ripple) * sm(1, -8, d));
        c = mix(c, blue + honey * glint, sm(1, -1, d));
    }
    float fade = sm(409, 315, y);
    c = shadows.paint(x, y, c);
    float near = sm(393, 545, y + sq(edge) * 98 + land * 26);
    return c * (1 - .49f * fade) * (1 - .81f * near * sm(-2, 11, d)) +
           mix(steel, copper, warmth(x)) * (fade * .094f);
}

static void build_scene() {
    EXPOSURE = .69f;
    BLOOM = .66f;
    TOP_CALM = .63f;
    skyline();
    machinery();
    ruins();
}
static V3 valley(float x, float y) {
    float h = bottom(x);
    float n = cloud(.021f * x, y * .083f, 5);
    V3 c;
    if (y < h)
        c = works.paint(x, y, concrete(x, y));
    else
        c = basin(x, y);
    float u = x - sunX, v = y - sunY;
    float radial = gauss(u / 108) * gauss(v / 94);
    float sundisc = sm(13.4f, 12.8f, sqrtf(u * u + v * v)) * sm(crest(x) + .6f, crest(x), y);
    c += honey * (sundisc * 15 + radial * .71f + gauss(u / 31) * gauss(v / 30) * 2.5f);
    float fog = gauss((y - h + 21 * n) / 47) * (.64f + .67f * n);
    c += mix(steel, copper, warmth(x)) * (.22f * fog);
    float beams = fbm2(u / (v + 138) * 46, 18, 6);
    c += gold * ((.34f + sq(beams)) * (.45f * gauss((u + 4) / 138) + .055f * gauss((u - 174) / 268)) *
                 sm(85, 124, y) * sm(421, 154, y));
    c = oldTown.paint(x, y, c);
    float wet = cloud(x * .31f, y * .069f, 5);
    c *= 1 + .52f * (wet - .51f) * sm(122, 186, y) * sm(414, 351, y);
    c += ice * (gauss((y - 384) / 14) * .17f * sq(wet) * gauss((x - 557) / 315));
    c += gold * (.21f * gauss((x - 443) / 108) * gauss((y - 313) / 39) * (.43f + n));
    float surface = cloud(.44f * x, .42f * y, 4);
    float grunge = fbm2(.96f * x, .19f * y, 5);
    c *= .91f + .19f * surface + .4f * (grunge - .48f) * sm(100, 254, y);
    c *= 1 - .46f * sm(.6f, .85f, grunge + .23f * wet) * sm(310, 379, y) * sm(418, 388, y);
    float dust = gauss((y - 357 + 24 * (n - .5f)) / 36);
    c += mix(ice, brass, warmth(x)) * (.095f * dust * (.56f + sq(n)));
    c += gold * (.25f * gauss((u - v * .29f) / 116) * sm(80, 154, y) * sm(466, 230, y));
    return bank.paint(x, y, c);
}
