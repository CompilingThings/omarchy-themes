// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace hall {
static constexpr float pitch = 6.65f, start = 4.45f, gate = start + 6 * pitch;
static const V3 sodium = unit(ORANGE * ORANGE * YELLOW * YELLOW);
static const V3 indigo = unit(abyss * MAGENTA * BLUE * BLUE);
static const V3 mint = unit(BRIGHT_CYAN * BRIGHT_CYAN * CYAN * CYAN * CYAN);
static const V3 rose = unit(RED * RED * ORANGE);

static void railing(V3 a, V3 b, int n, float h, float w) {
    V3 step = (b - a) / n;
    rod(a + Y * h, b + Y * h, w, COPPER);
    rod(a + Y * (h * .55f), b + Y * (h * .55f), w * .54f, PIPE);
    for (int i = 0; i <= n; i++) {
        V3 c = a + step * i;
        rod(c, c + Y * h, w);
        rod(c + Y * (h * .93f), c + Y * (h * 1.02f), 1.4f * w, IRON);
        rod(c, c + Y * (h * .13f), 2 * w, CAST);
    }
}
static void pendant(V3 p, float h, float s) {
    rod(p, p + Y * h, .013f * s, IRON);
    for (int i = 0; i < 5; i++) {
        float w = (.17f - .021f * i) * s;
        rod(p + Y * (.036f * i * s), p + Y * (.036f * (i + 1) * s), w, i == 1 ? COPPER : CAST);
    }
    rod(p - Y * (.028f * s), p, .124f * s, EMIT, gold * 12);
    rod(p - Y * (.08f * s), p, .071f * s, EMIT, gold * 6);
    rod(p - Y * (.09f * s), p - Y * (.078f * s), .084f * s, CAST);
    for (int i = 0; i < 6; i++) {
        V3 a = {.078f * s * cosf(i * PI / 3), 0, .078f * s * sinf(i * PI / 3)};
        rod(p + a - Y * (.086f * s), p + a, .008f * s, IRON);
    }
}
static void cables(V3 a, V3 b, float sag, float r, int count) {
    for (int j = 0; j < count; j++) {
        float k = h2(j * 13, int(a.z * 17));
        V3 last = a;
        for (int i = 1; i <= 28; i++) {
            float t = i / 28.f;
            V3 p =
                mix(a, b, t) - Y * (sag * (.82f + .34f * k) * 4 * t * (1 - t)) + X * (sin(t * PI) * .04f * j);
            rod(last, p, r * (.53f + .22f * (j % 3)), IRON);
            last = p;
        }
    }
}
static void colonnade(int side) {
    // Each bay carries a double gallery and a bank of tall pressure drums.
    float x = side * 11.2f;
    box({x, 5, 22}, {.3f, 11, 24}, WALL);
    for (int k = 0; k < 6; k++) {
        float z = .4f + pitch * k;
        box({side * 10.1f, 3.6f, z}, {.81f, 7, .69f}, CONCRETE);
        for (int i : {-1, 1}) {
            box({side * 9.37f, 3.6f, z + .62f * i}, {.4f, 7, .21f}, CAST);
            rod({side * 9.07f, -3, z + .62f * i}, {side * 9.07f, 8, z + .62f * i}, .093f, COPPER);
            box({side * 9.19f, 2, z + .86f * i}, {.12f, 5, .045f}, TRUSS);
        }
        for (int i = -1; i <= 1; i++) {
            float cx = side * (i == 0 ? 8.98f : 9.09f);
            float cz = z + i * .30f;
            float r = i == 0 ? .205f : .122f;
            rod({cx, -3, cz}, {cx, 6.6, cz}, r);
            V3 origin = {cx - side * r, 4.33f, cz};
            box(origin, {.061f, .49f, .093f}, TRUSS);
            for (int j = -5; j <= 5; j++) {
                V3 p = origin - X * (side * .065f) + Y * (.071f * j);
                box(p, {.016f, .019f, .069f}, IRON);
                if (h3(j, i, k) > .69f)
                    box(p - X * (side * .02f), {.006f, .016f, .05f}, EMIT, sodium * 1.02f);
            }
            for (int j = -2; j < 7; j++) {
                float cy = .4f + j * 1.28f;
                rod({cx, cy, cz}, {cx, cy + .086f, cz}, r * 1.12f, CAST);
                rod({cx, cy + .05f, cz}, {cx, cy + .082f, cz}, r * 1.16f, COPPER);
            }
        }
        for (float y : {-.37f, 2.77f, 6.63f}) {
            V3 p = {side * 9.65f, y, z};
            box(p, {1.2f, .25f, 1.03f}, CAST);
            box(p + Y * .25f, {1.29f, .066f, 1.09f}, TRUSS);
            box(p - Y * .14f, {1.22f, .023f, 1.07f}, COPPER);
            box({side * 8.42f, y - .04f, z}, {.05f, .072f, .44f}, EMIT, sodium * 2.7f);
        }
        for (int j = 0; j < 4; j++) {
            float cz = z + 1.23f + 1.37f * j;
            float r = .47f + .13f * h2(j, k);
            rod({side * 10.45f, -3, cz}, {side * 10.45f, 2.7f, cz}, r, PIPE);
            for (float y : {-1.61f, -.72f, .31f, 1.6f, 2.06f})
                rod({side * 10.45f, y, cz}, {side * 10.45f, y + .11f, cz}, r + .06f, j == 1 ? COPPER : CAST);
            V3 m = {side * 9.74f, 1.29f, cz};
            box(m, {.291f, .77f, .091f}, IRON);
            for (int l = -6; l <= 6; l++) {
                V3 strip = m - X * (side * .3f) + Y * (.084f * l);
                float t = h3(j, l, k);
                if (t < .71f)
                    box(strip, {.013f, .023f, .058f}, EMIT, (t < .11f ? ice : sodium) * (.76f + sq(t) * 4));
                else
                    box(strip, {.013f, .023f, .058f}, TRUSS);
            }
            rod(m - Y * .72f, m + Y * .72f, .14f, CAST);
            for (float dy : {-.76f, .76f})
                box(m + Y * dy, {.341f, .061f, .18f}, CAST);
        }
        // The narrow end of the arched window reaches between roof ribs.
        float mid = z + pitch * .5f;
        box({side * 10.84f, 6.6f, mid}, {.12f, 3.38f, 2.49f}, GLASS, {float(k), 0, 0});
        for (int j = -3; j <= 3; ++j)
            box({side * 10.51f, 5.8f, mid + .69f * j}, {.17f, 2.57f, .043f}, CAST);
        box({side * 10.5f, 3.2f, mid}, {.33f, .15f, 2.52f}, IRON);
        for (int j = -1; j <= 1; j++) {
            V3 p = {side * 9.f, 3.22f, mid + j * 1.87f};
            if (j) {
                V3 foot = p + X * (side * 1.38f) - Y * 1.46f;
                beam(p - X * (side * .73f), foot, .066f, .093f, TRUSS);
                box(foot, {.58f, .11f, .15f}, CAST);
                box(p, {1.34f, .097f, .13f}, CAST);
            }
        }
        for (float y : {-.58f, 3.23f}) {
            V3 p = {side * 9.57f, y, mid};
            box(p, {1.63f, .19f, pitch * .5f}, CAST);
            V3 girder = p - X * (side * .53f) - Y * .97f;
            box(girder, {.07f, .09f, pitch * .5f}, TRUSS);
            box(girder + Y * .079f, {.09f, .011f, pitch * .5f}, COPPER);
            for (float d : {-1.77f, 0.f, 1.77f}) {
                V3 joint = girder + Z * d;
                beam(joint, joint + X * (side * 1.93f), .046f, .077f, TRUSS);
            }
            box(p + Y * .2f, {1.69f, .023f, pitch * .5f}, TRUSS);
            rod(p - X * (side * 1.67f) + Y * .06f - Z * (pitch * .5f),
                p - X * (side * 1.67f) + Y * .06f + Z * (pitch * .5f), .032f, COPPER);
            rod(p - X * (side * 1.67f) - Y * .03f - Z * (pitch * .5f),
                p - X * (side * 1.67f) - Y * .03f + Z * (pitch * .5f), .037f, PIPE);
            for (int j = -5; j <= 5; j++) {
                V3 f = p - X * (side * 1.68f) + Z * (.58f * j);
                box(f, {.042f, .157f, .056f}, TRUSS);
                box(f - Y * .094f, {.05f, .022f, .031f}, (j + k) % 3 ? COPPER : EMIT, sodium * 1.94f);
            }
            box(p - Y * .2f, {1.67f, .029f, pitch * .5f}, IRON);
            box(p - X * (side * 1.63f), {.008f, .017f, pitch * .5f}, COPPER);
            railing({side * 7.94f, y + .21f, z}, {side * 7.94f, y + .21f, z + pitch}, 9, .51f, .019f);
            V3 a = {side * 7.98f, y - .2f, mid};
            for (float d : {-1.83f, 0.f, 1.83f})
                pendant(a + Z * d - Y * .38f, .39f, .85f);
        }
        for (int j = 0; j < 8; j++) {
            float dz = z + .83f + j * .71f;
            V3 a = {side * 8.38f, -.77f, dz};
            beam(a + X * (side * 2.59f) - Y * 1.24f, a, .049f, .069f, TRUSS);
            rod(a + X * (side * .07f) - Y * .09f, a + X * (side * .07f) - Y * .32f, .042f, COPPER);
            for (float y : {-.58f, 3.23f}) {
                V3 base = {side * 8.14f, y - .23f, dz};
                beam(base, base + X * (side * .9f) - Y * .74f, .036f, .037f, TRUSS);
                rod(base, base + Z * .49f, .026f, PIPE);
                box(base - Y * .38f + X * (side * .31f), {.32f, .069f, .118f}, CAST);
            }
        }
        for (int j = -2; j <= 2; j++) {
            float cx = side * (8.47f + .13f * j);
            rod({cx, -2.8f, z - .42f}, {cx, 2.54f, z - .42f}, .054f, j % 2 ? PIPE : COPPER);
            for (float y : {-1.7f, .34f, 1.62f}) {
                V3 p = {cx, y, z - .42f};
                rod(p, p + Y * .11f, .077f, CAST);
            }
        }
        cables({side * 8.43f, 6.55f, z}, {side * 8.43f, 6.55f, z + pitch}, 1 + .62f * h1(k), .025f, 4);
    }
}
static void vault() {
    box({0, 14.3f, 23}, {12, .11f, 24}, WALL);
    auto arc = [](float a, float z, float d) {
        return v3((9.3f + d) * sinf(a), 6.4f + (6.f + d) * cosf(a), z);
    };
    constexpr int n = 28;
    for (int i = 0; i < n; i++) {
        float a = PI * (i / float(n) - .5f), b = a + PI / n;
        beam(arc(a, 22, 1.2f), arc(b, 22, 1.2f), .12f, 22.8f, GLAZE);
        V3 p = arc(a, 22, 1.08f);
        box(p, {.08f, .11f, 22.9f}, CAST);
        if (i % 4 == 0) {
            V3 q = arc(a, 22, -.24f);
            box(q, {.14f, .16f, 22.9f}, TRUSS);
            box(q - Y * .135f, {.17f, .033f, 22.9f}, COPPER);
        }
        for (int j = 0; j < 7; j++) {
            float z = .4f + j * pitch;
            V3 p = arc(a, z, -.63f), q = arc(b, z, -.63f), u = arc(a, z, .41f), v = arc(b, z, .41f);
            beam(p, q, .136f, .23f, CAST);
            beam(p - .03f * (q - p), q + .03f * (q - p), .04f, .244f, COPPER);
            beam(u, v, .085f, .17f, TRUSS);
            for (float offset : {-.115f, .115f})
                beam((i % 2 ? p : q) + Z * offset, (i % 2 ? v : u) + Z * offset, .052f, .043f, TRUSS);
            rod(p, u, .037f, PIPE);
            if (i % 4 == 0) {
                beam(p, u, .13f, .29f, TRUSS);
                pendant(p - Y * 1.06f, 1.14f, 1.21f);
            }
        }
    }
}
static void overhead() {
    for (float z : {14.9f, 34.85f}) {
        float y = z < 24 ? 4.87f : 6.75f;
        box({0, y, z}, {9.1f, .17f, .49f}, TRUSS);
        for (float dz : {-.52f, .52f}) {
            railing({-8.1f, y + .18f, z + dz}, {8.1f, y + .18f, z + dz}, 27, .51f, .018f);
            box({0, y - .17f, z + dz}, {8.1f, .031f, .046f}, CAST);
            box({0, y - .77f, z + dz}, {8.1f, .045f, .041f}, TRUSS);
            for (int j = -12; j < 12; j++) {
                V3 p = {j * .67f, y - .19f, z + dz};
                beam(p, p - Y * .59f, .035f, .029f, TRUSS);
                beam(p, p - Y * .59f + X * .67f, .035f, .029f, IRON);
            }
        }
        for (int j = -2; j <= 2; j++) {
            V3 p = {j * 3.26f, y - .76f, z};
            for (float d : {-.49f, .49f})
                rod(p + Z * d, p + Z * d + Y * (11.9f - y), .021f, PIPE);
            pendant(p - Y * .3f, .32f, .87f);
        }
        cables({-7, y - .7f, z}, {2, y - .7f, z}, .91f, .028f, 3);
        cables({2, y - .7f, z}, {8, y - .7f, z}, .67f, .02f, 2);
    }
}
static void line() {
    for (int i = 0; i < 7; i++) {
        float z = start + pitch * i;
        box({0, 0, z}, {1, 1, 1}, CUBE, {float(i), 0, 0});
        for (int side : {-1, 1}) {
            float x = side * 1.09f;
            box({x, -2.36f, z}, {.25f, .85f, .43f}, CONCRETE);
            box({x, -1.73f, z}, {.31f, .19f, .64f}, CAST);
            box({x, -1.71f, z}, {.32f, .023f, .65f}, EMIT, sodium * .86f);
            for (float y : {-1.81f, -2.22f, -2.61f}) {
                box({x, y, z}, {.278f, .049f, .47f}, CAST);
                box({x, y + .044f, z}, {.281f, .008f, .479f}, COPPER);
            }
            for (float dz : {-.38f, .38f}) {
                rod({x + side * .24f, -2.9f, z + dz}, {x + side * .24f, -1.83f, z + dz}, .046f, PIPE);
                for (float y : {-2.06f, -2.4f})
                    rod({x + side * .24f, y, z + dz}, {x + side * .24f, y + .044f, z + dz}, .068f, COPPER);
            }
            for (int j = -2; j <= 2; j++)
                box({x + side * .256f, -2.03f, z + j * .081f}, {.03f, .082f, .021f}, TRUSS);
        }
    }
    for (int side : {-1, 1}) {
        float x = side * .82f;
        box({x, -1.34f, 24}, {.235f, .14f, 26}, TRACK);
        box({x, -1.19f, 24}, {.145f, .026f, 26}, CAST);
        box({x, -1.16f, 24}, {.092f, .015f, 26}, EMIT, ice * 1.14f);
        box({x + side * .048f, -1.141f, 24}, {.016f, .004f, 26}, RIM);
        box({x - side * .04f, -1.141f, 24}, {.009f, .004f, 26}, EMIT, mint * 2.74f);
        rod({x + side * .291f, -1.41f, -2}, {x + side * .291f, -1.41f, 50}, .032f, PIPE);
        box({x, -1.49f, 24}, {.26f, .023f, 26}, RIM);
        rod({x + side * .23f, -1.21f, -2}, {x + side * .23f, -1.21f, 50}, .028f, COPPER);
        rod({x + side * .16f, -1.53f, -2}, {x + side * .16f, -1.53f, 50}, .042f, PIPE);
    }
    for (int i = 0; i < 96; i++) {
        float z = -1 + i * .49f;
        box({0, -1.44f, z}, {1.17f, .086f, .084f}, CAST);
        box({0, -1.27f, z}, {.73f, .095f, .053f}, TRACK);
        box({0, -1.189f, z}, {.49f, .021f, .057f}, TRUSS);
        for (float x : {-.56f, .56f}) {
            rod({x, -1.18f, z}, {x, -1.16f, z}, .031f, IRON);
            box({x, -1.275f, z - .056f}, {.038f, .019f, .012f}, RIM);
        }
        for (float x : {-.38f, .38f}) {
            box({x, -1.276f, z - .052f}, {.073f, .02f, .009f}, IRON);
            if (i % 4 == 0)
                box({x, -1.276f, z - .063f}, {.061f, .014f, .007f}, EMIT, ice * 1.39f);
        }
        for (float x : {-1.21f, 1.21f}) {
            box({x, -1.37f, z}, {.123f, .17f, .116f}, CLAMP);
            box({x, -1.19f, z}, {.092f, .022f, .083f}, RIM);
            rod({x, -1.175f, z}, {x, -1.158f, z}, .054f, COPPER);
            rod({x, -1.16f, z}, {x, -1.138f, z}, .042f, CAST);
            box({x, -1.136f, z}, {.026f, .003f, .006f}, IRON);
            V3 p = {x, -1.334f, z};
            box(p + X * (.127f * x), {.038f, .097f, .091f}, IRON);
            box(p + X * (.134f * x), {.034f, .071f, .069f}, CAST);
            for (float dx : {-.061f, .061f}) {
                rod({x + dx, -1.18f, z + .059f}, {x + dx, -1.151f, z + .059f}, .009f, RIM);
                rod({x + dx, -1.18f, z - .059f}, {x + dx, -1.151f, z - .059f}, .009f, RIM);
            }
            if (i % 3) {
                for (int j = -2; j <= 2; j++)
                    box(p + X * (.159f * x) + Y * (.021f * j), {.008f, .006f, .052f}, IRON);
            }
            if (i % 4 == 2) {
                V3 f = p + Z * .147f;
                rod(f, f + Z * .18f, .043f, PIPE);
                for (int j = 0; j < 4; j++)
                    rod(f + Z * (.05f * j), f + Z * (.05f * j + .019f), .061f, CAST);
            }
            for (float off : {-.12f, .05f}) {
                V3 stud = p + X * (.09f * x) + Y * off;
                rod(stud, stud + X * (.055f * x), .017f, COPPER);
            }
            if (i % 3 == 0)
                box(p + X * (.167f * x), {.019f, .021f, .058f}, EMIT, gold * 4.5f);
        }
    }
}
static void balcony() {
    box({7, -1.51f, 5}, {2.5f, .31f, 7}, CAST);
    box({7, -1.175f, 5}, {2.5f, .025f, 7}, LANDING);
    railing({4.53f, -1.17f, -1}, {4.53f, -1.17f, 12}, 10, .72f, .028f);
    railing({4.53f, -1.17f, 12}, {8.4f, -1.17f, 12}, 3, .72f, .028f);
    for (int i = 0; i < 4; i++) {
        float z = 2.9f + i * 2.6f;
        V3 p = {4.55f, -.74f, z};
        box(p, {.098f, .44f, .088f}, PLATE);
        box(p + Y * .46f, {.12f, .045f, .109f}, IRON);
        box(p + Y * .55f, {.086f, .06f, .079f}, EMIT, sodium * 6.7f);
        box(p + Y * .56f, {.089f, .014f, .083f}, EMIT, gold * 13);
        for (int j : {-1, 1}) {
            for (int k : {-1, 1}) {
                V3 q = p + X * (j * .089f) + Z * (k * .081f);
                rod(q + Y * .46f, q + Y * .63f, .009f, CAST);
                rod(q + Y * .63f, q + Y * .66f, .013f, COPPER);
            }
            rod(p + X * (j * .056f) + Y * .45f, p + X * (j * .056f) - Y * .393f, .019f, COPPER);
        }
        for (float d : {-.396f, -.371f, .33f, .384f})
            box(p + Y * d, {.114f, .012f, .096f}, TRUSS);
        box(p + Y * .63f, {.12f, .023f, .109f}, COPPER);
        box(p + Y * .657f, {.092f, .008f, .084f}, CAST);
        for (int j = -3; j <= 3; j++)
            box(p + Y * .667f + Z * (j * .018f), {.064f, .002f, .005f}, IRON);
        for (float height : {.52f, .59f})
            box(p + Y * height, {.089f, .003f, .081f}, COPPER);
        for (float x : {-.052f, .052f})
            rod(p + Y * .45f + X * x + Z * .087f, p + Y * .65f + X * x + Z * .087f, .005f, CAST);
    }
}
// A segmented iris. Hinges sit in individual pockets in front of the
// shutter blades. Large hydraulic dogs hold the outside bands together.
static void wheel() {
    V3 centre = {0, .65f, gate};
    auto hoop = [&](float radius, float depth, float hw, float hz, Material m) {
        V3 a = centre + X * radius - Z * depth;
        for (int i = 1; i <= 128; i++) {
            float angle = 2 * PI * i / 128;
            V3 b = centre + v3(cosf(angle) * radius, sinf(angle) * radius, -depth);
            beam(a + (a - b) * .021f, b + (b - a) * .021f, hw, hz, m);
            a = b;
        }
    };
    hoop(3.52f, .14f, .083f, .153f, PIPE);
    hoop(3.68f, .29f, .11f, .14f, CAST);
    hoop(3.78f, .44f, .022f, .02f, COPPER);
    hoop(4.2f, .36f, .069f, .067f, PIPE);
    hoop(4.46f, .27f, .131f, .112f, MOTOR);
    hoop(4.62f, .36f, .027f, .021f, COPPER);
    hoop(5.65f, .32f, .12f, .093f, CAST);
    hoop(5.83f, .36f, .043f, .053f, COPPER);
    hoop(6.33f, .49f, .125f, .098f, MOTOR);
    hoop(6.41f, .62f, .026f, .033f, COPPER);
    hoop(6.82f, .26f, .074f, .21f, CAST);
    hoop(7.32f, .37f, .069f, .083f, COPPER);
    hoop(8.41f, .26f, .22f, .27f, MOTOR);
    hoop(8.85f, .11f, .065f, .081f, CAST);
    for (int i = 0; i < 64; i++) {
        float a = 2 * PI * i / 64;
        V3 u = {cosf(a), sinf(a), 0};
        V3 v = {-u.y, u.x, 0};
        auto polar = [&](float r, float w, float z) { return centre + u * r + v * w - Z * z; };
        V3 pivot = polar(6.26f, 0, .64f);
        rod(pivot, pivot - Z * .084f, .062f, PIPE);
        rod(pivot - Z * .073f, pivot - Z * .092f, .042f, COPPER);
        if (i % 8 == 0) {
            beam(polar(5.58f, 0, .71f), polar(8.8f, 0, .71f), .35f, .17f, IRON);
            for (float t : {-.3f, .3f}) {
                beam(polar(5.64f, t, .93f), polar(8.62f, t, .93f), .09f, .113f, MOTOR);
                rod(polar(6, t, .97f), polar(8.21f, t, .97f), .092f, COPPER);
                rod(polar(6, t, 1.09f), polar(7.78f, t, 1.09f), .046f, PIPE);
            }
            beam(polar(5.53f, 0, 1), polar(6.27f, 0, 1), .37f, .23f, MOTOR);
            beam(polar(5.69f, 0, 1.21f), polar(5.84f, 0, 1.21f), .36f, .04f, EMIT, sodium * 2.3f);
            beam(polar(7.8f, 0, 1.02f), polar(8.62f, 0, 1.02f), .45f, .32f, CAST);
            for (int j = 0; j < 4; j++) {
                float r = 7.94f + .163f * j;
                beam(polar(r, -.33f, 1.35f), polar(r, .33f, 1.35f), .047f, .029f, PIPE);
            }
            beam(polar(6.41f, 0, .941f), polar(7.64f, 0, .941f), .07f, .073f, EMIT, ice * 1.34f);
        } else if (i % 2 == 0) {
            beam(polar(6.75f, 0, .42f), polar(8.38f, 0, .42f), .19f, .17f, CAST);
            beam(polar(7.41f, 0, .56f), polar(8.09f, 0, .56f), .127f, .065f, MOTOR);
            for (float side : {-.22f, .22f}) {
                rod(polar(6.75f, side, .58f), polar(8.14f, side, .58f), .052f, PIPE);
                rod(polar(7.55f, side, .58f), polar(7.76f, side, .58f), .073f, COPPER);
            }
            if (h1(i) > .19f)
                beam(polar(6.91f, 0, .61f), polar(7.2f, 0, .61f), .09f, .026f, EMIT, gold * 2.6f);
        }
        V3 inner = polar(3.9f, 0, .44f);
        rod(inner - V3{0, 0, .03f}, inner + V3{0, 0, .15f}, .079f, CAST);
        if (h1(i + 8) > .18f)
            rod(inner - Z * .067f, inner - Z * .021f, .03f, EMIT, ice * 1.53f);
    }
}

static void station() {
    colonnade(-1);
    colonnade(1);
    vault();
    overhead();
    line();
    balcony();
    wheel();
    box({0, .65f, gate + .07f}, {12.1f, 15, .07f}, PORTAL);
    box({0, -2.96f, 22}, {11.5f, .23f, 24}, WET);
    split(0, scene.size());
}
} // namespace hall
