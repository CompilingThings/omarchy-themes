// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Waterlines of the interstellar ferry. The very same stations feed the die
// that makes the solid plates, and the luminous instructions astern of it.
struct Station {
    float x, y, z, h, w;
};
using Section = std::array<V3, 8>;
static Section section(Station a) {
    Section v;
    for (int i = 0; i < 8; ++i) {
        float s = i < 4 ? -1 : 1;
        int j = i < 4 ? i : 7 - i;
        v[i] = {a.x,
                a.y + a.h * (j == 0   ? 1.f
                             : j == 1 ? .43f
                             : j == 2 ? -.5f
                                      : -1.f),
                a.z + s * a.w *
                          (j == 0   ? .57f
                           : j == 3 ? .71f
                                    : 1.f)};
    }
    return v;
}
struct Coating {
    V3 paint;
    int mat = SKIN;
    float strength = 1;
};
static void lastPanel(V3 b, V3 c, V3 d, int k, Coating coat) {
    // The plate press is still feeding strips over exposed box girders.
    int strips = std::max(1, (int)(len(d - c) / 1.56f));
    V3 u = norm(c - b), v = norm(d - c);
    V3 n = norm(cross(v, u));
    int key = 500 + k * 173 + int(21 * d.y + d.z * 11);
    for (int i = 0; i < strips; i++) {
        V3 p = mix(c, d, float(i) / strips), q = mix(c, d, float(i + 1) / strips);
        float l = .34f + 14.f * sq(h2(i, key));
        float rise = .03f + .42f * h2(i, key + 16);
        V3 m = p - u * l + n * rise, t = q - u * l + n * rise;
        plate(coat.paint * (.38f + .56f * h2(i, key + 7)), coat.mat);
        quad(p + .03f * v, q - .03f * v, t - .03f * v, m + .03f * v);
        line(m, t, .16f, hot * 4);
        line(p, m, .09f, heat * 2.1f);
        if (i % 2 == 1) {
            plate(steel * .3f);
            V3 r = m - u * 4;
            beam(p, r, .18f, .22f);
            line(r, r + u * 2, .19f, ORANGE * 1.6f);
        }
    }
}
static bool finished = false, bowOnly = false;
static void loft(const std::vector<Station> &st, Coating coat) {
    auto rim = [&](Section a, float strength) {
        for (int k = 0; k < 8; k++) {
            int l = (k + 1) % 8;
            float w = .078f * strength;
            line(a[k], a[l], w, aqua * (1.56f * coat.strength * (k <= 3 || k == 7 ? 1 : .17f)));
        }
    };
    for (size_t i = 1; i < st.size(); i++) {
        if (bowOnly && st[i].x <= 0) continue;
        Section a = section(st[i - 1]), b = section(st[i]);
        if (!finished && st[i].x <= 0) {
            int n = std::max(1, int(roundf((st[i].x - st[i - 1].x) / 4.7f)));
            for (int j = 0; j < n; j++) {
                Section v;
                for (int k = 0; k < 8; k++)
                    v[k] = mix(a[k], b[k], float(j) / n);
                rim(v, j ? .79f : 2.44f);
            }
            for (int k = 0; k < 8; k++) {
                int l = (k + 1) % 8;
                float f = coat.strength * (k <= 3 ? 1 : .19f);
                line(a[k], b[k], .14f, aqua * (3.31f * f));
                int m = std::max(1, int(ceilf(len(a[k] - a[l]) / 3.9f)));
                for (int j = 1; j < m; j++)
                    line(mix(a[k], a[l], float(j) / m), mix(b[k], b[l], float(j) / m), .044f, aqua * (.41f * f));
                if (k == 1 && len(a[k] - a[l]) > 4)
                    for (int j = 0; j < n; j++)
                        line(mix(a[k], b[k], float(j) / n), mix(a[l], b[l], float(j + 1) / n), .033f,
                             aqua * (.38f * f));
                if (st[i].x == 0 && (k < 4 || k == 7))
                    lastPanel(a[l], b[l], b[k], k, coat);
            }
            if (i + 1 == st.size())
                rim(b, 1);
        } else {
            for (int k = 0; k < 8; k++) {
                int l = (k + 1) % 8;
                float shade = k == 7 ? 1.f : k == 1 || k == 5 ? .55f : k == 3 ? .33f : .79f;
                plate(coat.paint * shade, coat.mat);
                quad(a[k], a[l], b[l], b[k]);
            }
            plate(coat.paint * .66f, coat.mat);
            for (int k = 1; k < 7; k++) {
                if (i == 1 || (!finished && st[i - 1].x == 0))
                    face(a[0], a[k], a[k + 1]);
                if (i + 1 == st.size())
                    face(b[0], b[k], b[k + 1]);
            }
        }
    }
}

static void ship() {
    // Upper and lower decks separated by a recessed band of portlights.
    loft({{-98, 1, 0, 9, 18},
          {-82, 0, 0, 11, 22},
          {-49, -1, 0, 10, 23},
          {-22, 0, 0, 11, 21},
          {0, 0, 0, 10, 20},
          {24, 0, 0, 9, 18},
          {51, 1, 0, 8, 14},
          {77, 2, 0, 5, 10},
          {92, 3, 0, 3, 6},
          {96, 4, 0, 1, 4}},
         {steel, BILGE, .23f});
    loft({{-94, 6, 0, 4, 19},
          {-67, 6, 0, 7, 22},
          {-30, 6, 0, 8, 23},
          {0, 6, 0, 7, 22},
          {21, 6, 0, 6, 20},
          {47, 6, 0, 5, 17},
          {73, 6, 0, 4, 12},
          {88, 6, 0, 3, 9},
          {98, 5, 0, 2, 6},
          {102, 6, 0, .6f, 4}},
         {frost, DECK, .94f});
    loft({{-97, -6, 0, 4, 18},
          {-70, -6, 0, 7, 21},
          {-25, -7, 0, 7, 21},
          {0, -6, 0, 6, 20},
          {27, -5, 0, 6, 18},
          {51, -4, 0, 5, 15},
          {73, -2, 0, 4, 11},
          {85, 0, 0, 2, 8},
          {96, 3, 0, 1, 5}},
         {zinc, SKIN, .51f});
    loft({{-80, 8, 0, 4, 11},
          {-54, 12, 0, 5, 10},
          {-24, 14, 0, 6, 9},
          {0, 14, 0, 5, 8},
          {19, 13, 0, 4, 8},
          {32, 13, 0, 2, 6},
          {39, 11, 0, 1, 4}},
         {zinc, SKIN, .51f});
    for (int s : {-1, 1}) {
        float m = float(s);
        loft({{-104, -1, 29 * m, 6, 6},
              {-96, -1, 29 * m, 8, 7},
              {-79, -1, 29 * m, 9, 7},
              {-55, -1, 28 * m, 8, 7},
              {-33, -1, 26 * m, 7, 6},
              {0, -1, 23 * m, 6, 6},
              {27, -1, 21 * m, 6, 5},
              {49, 0, 17 * m, 5, 4},
              {64, 1, 14 * m, 4, 4},
              {71, 2, 12 * m, 2, 3},
              {73, 3, 11 * m, 1, 2}},
             {zinc, SKIN, 1.27f});
        loft({{0, -1, 29 * m, 2, 1}, {26, -1, 26 * m, 2, 1}, {49, 0, 21 * m, 2, 1}, {62, 1, 18 * m, 1, .5f}},
             {ink, BILGE});
        loft({{0, 2, 28 * m, 1, 1}, {26, 2, 25 * m, 1, 1}, {49, 3, 20 * m, 1, 1}, {62, 3, 17 * m, .6f, .7f}},
             {brass});
        for (int i = 0; i < 3; i++) {
            V3 p[4] = {{0, -1, 30 * m}, {26, -1, 27 * m}, {49, 0, 22 * m}, {62, 1, 18.56f * m}};
            for (int k = 0; k < 3; k++)
                line(p[k] + Y * (i * .32f), p[k + 1] + Y * (i * .32f), i == 0 ? .134f : .05f,
                     aqua * (i == 0 ? 4.f : 1.7f));
        }
        loft({{0, 7, 19 * m, 2, 3},
              {15, 7, 17 * m, 2.4f, 3},
              {52, 7, 13 * m, 2, 3},
              {76, 7, 10 * m, 1, 2},
              {84, 7, 8 * m, .5f, .4f}},
             {steel, BILGE, .23f});
        for (int k = 0; k < 3; k++)
            line({18.f + k * .4f, 7 + k * .24f, 20.05f * m}, {51.f + k, 7 + k * .24f, 16.07f * m}, .07f,
                 k ? CYAN * 1.4f : ORANGE * 1.5f);
    }
}

// Recessed sun decks, bridge wings and communications fins.
static void mast(V3 p, float h, float w, V3 color) {
    V3 end = p + Y * h;
    plate(steel);
    cyl(p, end, w * .23f);
    cyl(p, p + Y * (.49f * h), w);
    plate(frost);
    cyl(p + Y * (.39f * h), p + Y * (.66f * h), w * .59f);
    dotlamp(end, .13f, color);
}
static void command() {
    loft({{4, 18, 0, 5, 5}, {21, 17, 0, 4, 5}, {29, 16, 0, 3, 3}, {35, 14, 0, 1, 3}}, {steel, BILGE});
    loft({{5, 22, 0, 2, 5}, {15, 22, 0, 1.7f, 5}, {24, 21, 0, 1.4f, 4}, {27, 20, 0, 1, 3}}, {zinc});
    loft({{8, 24, 0, 2, 5}, {16, 24, 0, 2, 4}, {21, 23, 0, 1, 3}}, {ink, BILGE});
    loft({{3, 26, 0, 2, 5}, {9, 26, 0, 2, 8}, {18, 26, 0, 1, 7}, {20, 25, 0, .5f, 5}}, {steel});
    loft({{4, 27, 0, 1, 6}, {10, 27, 0, 1, 9}, {18, 27, 0, 1, 7}, {22, 26, 0, .36f, 5}}, {ink, GLASS});
    loft({{4, 28, 0, .5f, 6}, {10, 28, 0, .5f, 9}, {19, 28, 0, .4f, 7}, {22, 27, 0, .17f, 4}}, {frost});
    for (int j = 0; j < 8; j++) {
        float x = 6 + j * .72f;
        mast({x, 28, 1.5f - h1(j) * 3}, h1(700 + j) * 6 + 1.4f, .24f, j % 2 ? heat * 4 : CYAN * 3);
    }
    plate(steel);
    box({6, 29, 0}, {.82f, 2, 1.5f});
    mast({6, 30, 0}, 10, .35f, heat * 4);
    plate(steel);
    box({12, 28.8f, 0}, {1.53f, .63f, 2.45f});
    mast({12, 29, 0}, 6.7f, .37f, hot * 4);
    mast({14, 28, -1}, 5.4f, .16f, aqua * 3);
    for (int i = 0; i < 3; i++) {
        plate(zinc * .71f);
        box({12, 30.0f + i * .51f, 0}, {.73f, .082f, 1.9f - .25f * i});
    }
    for (int i = 0; i < 4; i++) {
        float x = 5.f + i * 2.4f;
        plate(steel * .76f);
        box({x, 19.55f, -5.19f}, {.32f, 1.98f, .52f});
        line({x, 18, -5.72f}, {x, 19.68f, -5.72f}, .054f, ORANGE * 2.5f);
    }
    for (int sign : {-1, 1}) {
        float m = sign;
        // Outboard supports, gallery bands and service bays on the upper deck.
        loft({{3, 11, 10 * m, 2, 3}, {22, 11, 9 * m, 3, 3}, {31, 10, 8 * m, 2, 2}, {43, 9, 8 * m, 1, 1}},
             {ink, BILGE});
        loft({{3, 13, 10 * m, 1, 4}, {22, 13, 9 * m, .8f, 3}, {32, 11, 8 * m, .3f, 2}}, {zinc});
        for (int i = 0; i < 7; i++) {
            plate(i == 0 ? brass : steel);
            box({4 + i * 2.f, 10.7f, (12.7f - .1f * i) * m}, {.51f, 2.6f, .74f});
        }
        // Long array in two outboard prongs above the nose.
        loft({{38, 10, 2 * m, 2, 2}, {57, 11, 2 * m, 2, 2}, {67, 10, 2 * m, 1, 2}, {83, 9, 2 * m, 1, 1}},
             {steel, BILGE});
        loft({{40, 12, 2 * m, .48f, 2}, {53, 13, 2 * m, .45f, 2}, {63, 12, 2 * m, .5f, 2}}, {zinc});
        mast({40, 12, 2 * m}, 3.5f, .21f, aqua * 4);
        loft({{83, 5, 6 * m, 3, 2}, {94, 6, 5 * m, 3, 2}, {100, 7, 4 * m, 1, 2}, {105, 8, 4 * m, .5f, 1}},
             {steel, BILGE});
        loft({{85, 8, 6 * m, .4f, 2}, {95, 9, 5 * m, .64f, 2}, {105, 8, 4 * m, .7f, 1}}, {zinc});
        line({88, 6, 8.02f * m}, {99, 7, 6.25f * m}, .13f, aqua * 4);
        for (int k = 0; k < 4; k++) {
            V3 p = {103, 7.6f + .3f * k, 4 * m};
            float l = 3 + h1(k + sign * 22) * 5;
            plate(frost);
            cyl(p, p + X * l, .061f);
            cyl(p, p + X * (l * .56f), .14f);
            dotlamp(p + X * l, .1f, k == 1 ? hot * 3 : CYAN);
        }
        // Thickness of the outer superstructure.
        loft({{6, 1, 28 * m, 5, 2},
              {16, 1, 28 * m, 7, 3},
              {39, 2, 24 * m, 6, 3},
              {52, 3, 20 * m, 5, 3},
              {59, 3, 19 * m, 2, 2}},
             {frost, DECK});
        loft({{3, -4, 26 * m, 3, 3}, {17, -6, 26 * m, 2, 4}, {41, -4, 22 * m, 2, 4}, {60, -2, 17 * m, 1, 2}},
             {steel, BILGE});
        for (int i = 0; i < 3; i++) {
            V3 a = {16, -2.4f + i * .29f, 31.09f * m}, b = {39, -1.12f + i * .29f, 27.1f * m};
            line(a, b, .08f, i ? aqua * 2.2f : aqua);
            line(b, {52, .1f + i * .29f, 23.06f * m}, .075f, aqua * 2);
        }
    }
}
