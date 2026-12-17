// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Pen drawings on a ten-unit advance. Baseline at ten, ascenders at zero.
// A 'q' introduces a control point and the end of a quadratic curve.
namespace type {
struct Stroke {
    char ch;
    const char *path;
};
// clang-format off
static const Stroke glyphs[] = {
    {'a', "24q3363q83757a 76q4418q1a4aq7a78"},
    {'b', "101a 15q2353q8386q8a5aq2a18"},
    {'c', "84q8363q1316q1a6aq8a89"},
    {'e', "1686q8353q1316q1a5aq7a89"},
    {'f', "80q40434a 1474"},
    {'h', "101a 16q2353q83858a"},
    {'i', "24444a 1a7a 4041"},
    {'k', "101a 8318 468a"},
    {'l', "204048q4a7a"},
    {'m', "131a 15q13434a 45q63848a"},
    {'n', "131a 16q2353q83858a"},
    {'o', "53q8386q8a5aq1a16q1353"},
    {'r', "131a 16q2363q8384"},
    {'s', "84q8363q1315q1636 36q8688q8a4aq2a19"},
    {'t', "3038q3a7a 1484"},
    {'u', "1318q1a4aq7a87 838a"},
    {'w', "132a467a83"},
    {'x', "138a 831a"},
    {'y', "134a 83q4d2d"},
    {'0', "50q8085q8a5aq1a15q1050 2872"},
    {'1', "22404a 2a7a"},
    {'2', "12q1050q8083q85751a8a"},
    {'(', "60q3535q396a"},
    {')', "20q6565q692a"},
    {'{', "70q404244q4515q464648q4a7a"},
    {'}', "20q505254q5585q565658q5a2a"},
    {';', "4445 494b3c"},
    {',', "494b3c"},
    {'=', "1484 1787"},
    {'>', "128619"},
    {'<', "821689"},
    {'+', "1686 424a"},
    {'-', "1686"},
    {'&', "8aq3242q4050q8082q8465q1818q1a4aq7a86"},
    {'*', "1488 8418 414a"},
    {'[', "70303a7a"},
    {']', "20606a2a"},
    {'d', "808a 86q8353q1316q1a4aq7a88"},
    {'p', "131d 15q2353q8386q8a5aq2a18"},
    {'g', "838aq8d5dq3d2c 85q7353q1316q1a4aq7a88"},
    {'v', "134a83"},
    {'^', "184388"}
};
// clang-format on

constexpr int K = 6, width = 10 * K, height = 16 * K;
static float distance[128][height][width];
static void prepare() {
    for (auto &g : glyphs) {
        auto &map = distance[int(g.ch)];
        for (auto &row : map)
            for (float &d : row)
                d = 100.f;
        auto line = [&](V3 a, V3 b) {
            V3 d = b - a;
            float inv = 1 / (dot(d, d) + .0001f);
            for (int j = 0; j < height; ++j)
                for (int i = 0; i < width; ++i) {
                    V3 p = v3((i + .5f) / K - .5f, (j + .5f) / K - 1.5f, 0) - a;
                    p = p - d * sat(dot(p, d) * inv);
                    map[j][i] = fminf(map[j][i], len(p));
                }
        };
        const char *s = g.path;
        auto point = [&]() {
            auto unit = [](char c) -> float { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
            s += 2;
            return v3(unit(s[-2]), unit(s[-1]), 0);
        };
        while (*s) {
            V3 a = point();
            while (*s && *s != ' ') {
                if (*s == 'q') {
                    ++s;
                    V3 control = point(), b = point(), last = a;
                    for (int k = 1; k <= 12; ++k) {
                        float t = k / 12.f;
                        V3 next = mix(mix(a, control, t), mix(control, b, t), t);
                        line(last, next);
                        last = next;
                    }
                    a = b;
                } else {
                    V3 b = point();
                    line(a, b);
                    a = b;
                }
            }
            if (*s)
                ++s;
        }
    }
}

static float sample(char ch, float x, float y, float blur) {
    float a = x * width - .5f, b = y * height - .5f;
    int i = std::clamp(int(a), 0, width - 2), j = std::clamp(int(b), 0, height - 2);
    auto &g = distance[int(ch)];
    float d = mixf(mixf(g[j][i], g[j][i + 1], sat(a - i)), mixf(g[j + 1][i], g[j + 1][i + 1], sat(a - i)), sat(b - j));
    return sm(.54f + blur, .54f - blur, d) * (.37f + .63f / (1 + sq(blur))) +
           .08f * expf(-sq(d / (1.2f + blur))) * sm(.48f, .32f, fabsf(x - .5f));
}

// Upper case here selects the amber phosphor bank. The glyph is lower case.
static const std::vector<std::string> listing = {
    "INT f(INT n) {",
    "  IF (n < 2)",
    "    RETURN n;",
    "  INT a = 0;",
    "  INT b = 1;",
    "  FOR (INT i = 1;",
    "       i < n;",
    "       i++) {",
    "    INT c = a+b;",
    "    a = b;",
    "    b = c;",
    "  }",
    "  RETURN b;",
    "}",
    "",
    "INT sum(INT x) {",
    "  INT y = 0;",
    "  WHILE (x > 0) {",
    "    y += x & 1;",
    "    x >>= 1;",
    "  }",
    "  RETURN y;",
    "}",
    "",
    "INT mix(INT n,",
    "        INT x) {",
    "  INT k = n ^ x;",
    "  IF (k < 0)",
    "    RETURN 0;",
    "  RETURN k >> 2;",
    "}",
    "",
    "INT arc(INT n) {",
    "  INT s = 0;",
    "  WHILE (n > 0) {",
    "    n -= 1;",
    "    s += f(n);",
    "  }",
    "  RETURN s;",
    "}",
    "",
    "INT dot(INT *a,",
    "        INT *b,",
    "        INT n) {",
    "  INT k = 0;",
    "  FOR (INT i = 0;",
    "       i < n;",
    "       i++) {",
    "    k += a[i]",
    "       * b[i];",
    "  }",
    "  RETURN k;",
    "}",
    "",
    "INT min(INT x,",
    "        INT y) {",
    "  IF (x < y)",
    "    RETURN x;",
    "  RETURN y;",
    "}",
    "",
    "INT abs(INT x) {",
    "  IF (x < 0)",
    "    RETURN -x;",
    "  RETURN x;",
    "}",
    "",
    "INT ev(INT n) {",
    "  RETURN n & 1;",
    "}",
    "",
    "INT step(INT n,",
    "         INT x) {",
    "  WHILE (x > n)",
    "    x -= n;",
    "  RETURN x;",
    "}",
    "",
    "INT read(INT *a,",
    "         INT i) {",
    "  IF (i < 0)",
    "    RETURN 0;",
    "  RETURN a[i];",
    "}",
    "",
    "INT max(INT x,",
    "        INT y) {",
    "  IF (x > y)",
    "    RETURN x;",
    "  RETURN y;",
    "}",
    "",
    "INT lens(INT *a,",
    "         INT n) {",
    "  INT v = 0;",
    "  INT u = 0;",
    "  WHILE (n > 0) {",
    "    n -= 1;",
    "    v += a[n];",
    "    u += 1;",
    "  }",
    "  RETURN v - u;",
    "}",
    "",
    "INT line(INT a,",
    "         INT b) {",
    "  INT m = a + b;",
    "  RETURN m >> 1;",
    "}",
    "",
    "INT grid(INT x,",
    "         INT y) {",
    "  RETURN x ^ y;",
    "}",
    "",
    "INT fuse(INT *a,",
    "         INT n) {",
    "  INT v = 0;",
    "  WHILE (n > 0) {",
    "    n -= 1;",
    "    v ^= a[n];",
    "  }",
    "  RETURN v;",
    "}",
    "",
    "INT mass(INT n) {",
    "  IF (n < 1)",
    "    RETURN 1;",
    "  INT s = n;",
    "  WHILE (n > 1) {",
    "    n -= 1;",
    "    s *= n;",
    "  }",
    "  RETURN s;",
    "}",
    "",
    "INT net(INT a,",
    "        INT b) {",
    "  INT t = a;",
    "  WHILE (t > 0) {",
    "    b += 1;",
    "    t -= 1;",
    "  }",
    "  RETURN b;",
    "}",
    "",
    "INT speed(INT x,",
    "          INT a,",
    "          INT t) {",
    "  RETURN x + a*t;",
    "}",
    "",
};
} // namespace type
