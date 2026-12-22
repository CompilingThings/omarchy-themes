// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace alpine {
using namespace tide;

static const P disc = {520, 136, 0};
static const V3 lilac = mix(plum, BLUE, .46f) * v3(.69f, .51f, 1.25f);
static const V3 frost = mix(ice, FOREGROUND, .53f);
static const V3 gold = mix(sun, amber, .54f);

// A clear band beneath the high cirrus, with solar rays falling into the mist.
static V3 cirrus(float x, float y) {
    float dx = x - disc.x, dy = y - disc.y;
    float n = fbm2(x / 127, y / 48, 5) - .5f;
    float r = fbm2(x / 69 + 2 * n, y / 19 + 3 * n, 6) - .5f;
    float h = y + .00024f * sq(dx) + 31 * n + 11 * r;
    float m = fbm2(x / 41 + 3 * n, h / 8 + 1.42f * r, 5);
    float a = sm(-22, 137, h), warm = gauss(dx / 246);
    V3 c = mix(ink * .98f + sea * .041f + lilac * .096f, plum * .41f + poppy * .34f, sm(33, 131, h));
    c = mix(c, sun * .78f + poppy * .17f, sm(56, 139, h));
    float gap = (1 - sm(.48f, .69f, m + .2f * r)) * .63f + .37f;
    c = mix(c, mix(lilac * .16f, poppy * .18f + plum * .13f, a),
            sm(.06f, .24f, r + .26f * (m - .5f)) * sm(199, 89, y));
    c += (poppy * .39f + sun * .45f) * sm(.37f, .59f, m) * sm(.79f, .56f, m) * a;
    float d = len(pt(dx, dy));
    c += gold * gap * (warm * gauss(dy / 91) * .29f + gauss(d / 54) * 1.28f + .58f * bell(dx / 107, dy / 6));
    c += mix(amber, sun, sm(-17, 19, dy)) * (sm(18.5f, 18.1f, d) * (6.5f + 9 * gap));
    c += sun * (.72f * gauss(d / 93)) + gold * gauss(d / 28) * 1.48f;
    return c;
}

// A tapered opaque stroke, used for ropes and the branches of the firs.
static void stroke(P a, P b, float r, float s, V3 colour) {
    float reach = fmaxf(r, s) + .13f;
    int x0 = std::max(0, int((fminf(a.x, b.x) - reach) * scale)),
        x1 = std::min(plate.w - 1, int((fmaxf(a.x, b.x) + reach) * scale));
    int y0 = std::max(0, int((fminf(a.y, b.y) - reach) * scale)),
        y1 = std::min(plate.h - 1, int((fmaxf(a.y, b.y) + reach) * scale));
    P d = b - a;
    float m = 1 / (dot(d, d) + .00001f);
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++) {
            P dp = pt((i + .5f) / scale, (j + .5f) / scale) - a;
            float t = sat(dot(dp, d) * m);
            float radius = mixf(r, s, t);
            float edge = scale * (radius - len(dp - d * t));
            if (edge < -.5f)
                continue;
            auto &pixel = plate.p[j * plate.w + i];
            pixel = mix(pixel, colour, sat(edge + .5f) * sat(2 * radius * scale));
        }
}

static void spruce(Rng &g, P p, float h, V3 shade, V3 glow) {
    float width = .091f + .096f * g.f(), slant = .08f * dust(g), side = disc.x > p.x ? 1 : -1;
    P top = p + pt(slant, -1) * h;
    stroke(p, top, h * .014f, .03f, shade * .84f);
    int count = int(fminf(107, 19 + h * .85f));
    for (int i = 0; i < count; i++) {
        float t = (i + g.f()) / count, height = .05f + .92f * t;
        float u = 2 * g.f() - 1;
        float x = powf(height, .74f) * u * width;
        P root = mix(top, p, height);
        P tip = root + pt(x, .42f * fabsf(x) + .031f * dust(g) - .031f) * h;
        V3 c = shade * (.64f + .64f * g.f()) + glow * (sq(g.f()) * sat(side * u + .24f));
        float w = h * (.009f + height * .015f) * (.39f + g.f());
        stroke(root, tip, w, .025f, c);
        int twigs = 2 + int(fminf(9, h * .08f));
        for (int j = 0; j < twigs; j++) {
            float q = g.f();
            P a = mix(root, tip, q);
            P b = a + pt(x * .32f, -.014f + .051f * dust(g)) * h;
            stroke(a, b, w * .68f, .024f, c * (.66f + .5f * g.f()));
        }
    }
}

// Jagged profiles extruded downwards in fractured, folded stone.
// Relief is built in projected depth. Sample its gradient at two scales
// so the small flutes stay subordinate to the broad sunlit faces.
struct Range {
    std::vector<P> ridge;
    float seed, erosion = 1;
    float line(float x) const {
        for (int i = 1; i < (int)ridge.size(); i++) {
            P a = ridge[i - 1], b = ridge[i];
            if (x <= b.x)
                return mixf(a.y, b.y, sat((x - a.x) / (b.x - a.x)));
        }
        return ridge.back().y;
    }
    float crest(float x) const {
        float a = x + 16 * erosion * (fbm2(x / 22, seed + 7, 6) - .5f);
        float m = fbm2(a / 35, seed, 8) + .36f * fbm2(x / 9, seed + 9, 5) - .676f;
        return line(a) + 38 * m * erosion;
    }
    float relief(float x, float y) const {
        float a = fbm2(x / 37 + seed, y / 65, 5) - .5f;
        float b = fbm2(x / 12 + 1.3f * a, y / 17 + seed, 5) - .5f;
        float u = x + 19 * a + 5 * b;
        float v = y + 24 * a + 7 * b + 8 * sinf(.03f * x + seed);
        float h0 = line(u);
        float side = .26f * (line(u + 8) - line(u - 8));
        float k = sm(-1, 1, (x - 455) * .03f);
        float slope = mixf(-.31f, .34f, k) + .14f * side;
        u += (v - h0) * slope;
        float depth = -.1f * h0;
        float amp = 30;
        float s = u / 67, t = v / 144;
        for (int i = 0; i < 8; i++) {
            float r = .5f - n2(s, t + seed);
            depth -= amp * fabsf(r) * 1.75f;
            s = s * 2.06f + 15.41f + r * .63f;
            t = t * 2.17f - 7.81f;
            amp *= .504f;
        }
        return depth + 2 * b;
    }
    void lay(int layer, float roughness, int trees) {
        int W = plate.w, H = plate.h;
        std::vector<float> heights(W);
        std::vector<float> field(size_t(W) * H);
#pragma omp parallel for
        for (int i = 0; i < W; i++)
            heights[i] = crest((i + .5f) / scale);
#pragma omp parallel for schedule(dynamic, 4)
        for (int j = 0; j < H; j++)
            for (int i = 0; i < W; i++) {
                float x = (i + .5f) / scale, y = (j + .5f) / scale;
                if (y + 18 < heights[i])
                    continue;
                field[j * W + i] = relief(x, y);
            }
#pragma omp parallel for schedule(dynamic, 4)
        for (int j = 0; j < H; j++)
            for (int i = 0; i < W; i++) {
                float x = (i + .5f) / scale, y = (j + .5f) / scale;
                float h = heights[i];
                if (y < h)
                    continue;
                auto at = [&](int x, int y) {
                    return field[std::clamp(y, 0, H - 1) * W + std::clamp(x, 0, W - 1)];
                };
                float mound = field[j * W + i];
                int a = scale * 2;
                float dx = .18f * (at(i + a, j) - at(i - a, j)) + .17f * scale * (at(i + 1, j) - at(i - 1, j));
                float dy = .18f * (at(i, j + a) - at(i, j - a)) + .17f * scale * (at(i, j + 1) - at(i, j - 1));
                float slope = (heights[std::min(W - 1, i + a)] - heights[std::max(0, i - a)]) * .25f;
                float face = mixf(-.31f * slope, dx, sm(-6, 32, y - h));
                V3 normal = norm(v3(-dx - face * .93f, .55f + dy, 1));
                float dir = disc.x > x ? 1 : -1;
                float amb = sat(.33f + .52f * normal.y + .07f * normal.z);
                float occlusion = sm(-38, -5, mound + .1f * h);
                float lit = sat(.92f * normal.x * dir + .39f * normal.y - .33f * normal.z);
                float sunward = sm(74, 13, y - h + 10 * dy);
                float wisp = fbm2(x / 72 + 7, y / 19 + 3, 5);
                float grit = fbm2(x * .56f, y * .39f, 4);
                float cut = n2((x + 1.23f * mound) * .22f, (y + .8f * mound) * .14f);
                float texture = .32f + .67f * grit + .34f * cut + .14f * wisp;
                float snow = sm(162, 61, y + 37 * (grit - .5f) + 24 * (cut - .5f)) *
                             sm(.29f, .65f, amb + .21f * grit + .1f * cut);
                float atmospheric = sm(0, 1, wisp) * .5f + .64f;
                float sunlit = (.055f + .9f * sunward) * (.19f + .78f * sm(234, 49, y));
                V3 rock = ink * (.27f + amb) + mix(lilac, sea, .57f) * (.072f * sq(amb) * texture);
                float glow = sm(207, 355, y) * (.65f + amb) * occlusion;
                if (layer < 3) {
                    rock += mix(lilac, frost, .46f) * (.13f * snow * texture);
                    rock += mix(sun, gold, snow) *
                            (.87f * sunlit * lit * (.42f + 1.39f * snow) * texture * (.31f + occlusion));
                } else {
                    rock += sun * (.41f * lit * sunlit * texture) + gold * (.05f * sunward * sq(lit));
                    rock +=
                        jade * (.058f * glow * (.18f + .7f * sat(normal.x * dir + normal.y * .31f)) * texture);
                }
                float dxs = x - disc.x, dys = y - disc.y;
                float haze = (.29f + .57f * sm(h, h + 145, y)) * atmospheric;
                V3 air = mix(lilac * .38f, poppy * .31f, sm(383, 64, fabsf(dxs))) * (.55f + haze);
                air += gold * bell(dxs / 145, dys / 103) * .48f;
                rock = rock * roughness + air * sq(1 - layer * .21f);
                rock += sun * (.32f * gauss(dxs / 204) * haze * sm(8, 128, y) * (1 - layer * .22f));
                rock += ice * (.042f * gauss((y - 301) / 46) * atmospheric * sm(1, 3, layer));
                plate.p[j * W + i] = rock;
            }
        if (!trees)
            return;
        Rng g{unsigned(146 * seed + 211)};
        for (int i = 0; i < trees; i++) {
            float x = g.f() * 960;
            float y = crest(x);
            if (y < 125 || y > 484 || fabsf(line(x - 3) - line(x + 3)) > 5)
                continue;
            float h = (.15f + sq(g.f())) * (layer == 4 ? 47 : 16);
            spruce(g, pt(x, y + .13f * h + 1), h, ink * .65f + lilac * (layer == 4 ? .008f : .041f),
                   gold * (.043f + .017f * g.f()));
        }
    }
};
static void vista() {
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            plate.p[j * plate.w + i] = cirrus(x, y);
        }
    Range distant{{{0, 129},
                   {187, 87},
                   {347, 114},
                   {392, 78},
                   {414, 118},
                   {437, 102},
                   {493, 138},
                   {519, 160},
                   {555, 153},
                   {584, 126},
                   {615, 114},
                   {663, 88},
                   {870, 103},
                   {960, 67}},
                  27};
    distant.lay(0, .69f, 0);
    Range high{{{0, 82},    {114, 120}, {179, 96}, {220, 62},  {241, 86},  {266, 65},  {298, 31},
                {318, 62},  {331, 55},  {342, 85}, {388, 125}, {425, 136}, {454, 171}, {509, 195},
                {560, 167}, {608, 155}, {650, 87}, {679, 113}, {711, 69},  {754, 116}, {962, 91}},
               48};
    high.lay(1, 1.06f, 0);
    Range middle{{{0, 42},    {95, 86},   {168, 132}, {204, 98},  {244, 131}, {280, 118}, {311, 153},
                  {366, 149}, {422, 209}, {467, 221}, {555, 222}, {590, 197}, {641, 167}, {668, 123},
                  {713, 153}, {753, 89},  {766, 103}, {807, 45},  {824, 57},  {911, 133}, {962, 184}},
                 16};
    middle.lay(2, .98f, 0);
    Range wall{{{0, 42},    {58, 71},   {105, 141}, {124, 119}, {140, 146}, {187, 187}, {218, 203},
                {254, 218}, {281, 197}, {304, 210}, {313, 211}, {337, 245}, {423, 283}, {490, 285},
                {554, 263}, {599, 228}, {642, 213}, {678, 198}, {685, 195}, {712, 151}, {731, 163},
                {753, 150}, {784, 163}, {824, 102}, {858, 169}, {914, 132}, {960, 106}},
               79};
    wall.lay(3, .94f, 1727);
}

// Slender suspension spans. Lay the near cable over the planks so
// knots and lantern brackets occlude the further rail in perspective.
static void bridge(P a, P b, float dip, float width, int count) {
    Rng g{uint32_t(290 + a.x)};
    auto curve = [&](float t, float sag, float offset) {
        return mix(a, b, t) + pt(0, width * offset + 4 * sag * t * (1 - t));
    };
    auto wire = [&](float sag, float offset, float radius, V3 c) {
        P p = curve(0, sag, offset);
        for (int i = 1; i <= 180; i++) {
            P q = curve(i / 180.f, sag, offset);
            stroke(p, q, width * radius, width * radius, c);
            silk(p - pt(0, width * radius * .65f), q - pt(0, width * radius * .65f), width * radius * .21f,
                 gold * .61f);
            p = q;
        }
    };
    V3 rope = ink * .32f + sun * .009f;
    for (int side : {-1, 1}) {
        float y = 1.1f * side;
        wire(dip + 11 * width, y - 17, .67f, rope);
        wire(dip + 9 * width, y - 16, .39f, rope);
        wire(dip + 2 * width, y - 8, .4f, rope);
        wire(dip, y, .97f, rope);
        if (side < 0)
            wire(dip, y + 1.49f, 1.39f, rope);
        for (int j = 0; j < count; j++) {
            float t = (j + .5f) / count;
            P p = curve(t, dip, y);
            P high = curve(t, dip + 11 * width, y - 17);
            if (j % 2 == 0) {
                P next = curve(t + 1.f / count, dip + 11 * width, y - 17);
                stroke(p, next, .16f * width, .16f * width, rope);
                stroke(p, high, .34f * width, .28f * width, rope);
                stroke(high, high, .63f * width, .63f * width, rope);
            }
            if (side < 0) {
                P q = p + pt(-1.5f, 2.6f) * width;
                stroke(p, q, .84f * width, .93f * width, rope * (.54f + g.f()));
                silk(q - pt(.91f, 0) * width, q + pt(.91f, 0) * width, width * .13f, gold * .34f);
            }
            if (side > 0 && j % 12 == 4) {
                P hook = high - pt(.43f, 2) * width;
                stroke(p, hook, width * .64f, width * .44f, ink);
                float intensity = .29f + 1.12f * g.f();
                V3 tint = mix(amber, poppy, .59f * sq(g.f()));
                P q = hook - pt(0, 3) * width;
                stroke(q + pt(0, 1) * width, q - pt(0, 1) * width, width * 1.24f, width * 1.46f, sun * 5);
                stroke(q + pt(-1.64f, -1.86f) * width, q + pt(1.64f, -1.86f) * width, width * .42f,
                       width * .42f, rope);
                stroke(q - pt(0, 2) * width, q - pt(0, 3.4f) * width, width * 1.6f, width * .18f, rope);
                gem(q, width * 1.97f, tint * (4.3f * intensity), 1.3f);
                dotlight(q, 13 * width, sun * (.17f * intensity));
                dotlight(q, 6 * width, tint * (.51f * intensity));
            }
        }
    }
    for (P p : {a, b}) {
        P q = p - pt(0, 26) * width;
        for (int side : {-1, 1}) {
            P foot = p + pt(side * 3, 9) * width;
            P cap = q + pt(side * 3, 0) * width;
            stroke(foot, cap, width * 1.68f, width * 1.34f, rope);
            gem(cap - pt(0, 2) * width, 1.94f * width, sun * 11, 1.25f);
        }
        stroke(q - pt(6, 0) * width, q + pt(6, 0) * width, width * 1.23f, width * 1.23f, rope);
    }
}
} // namespace alpine
