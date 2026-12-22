// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static void aerial(V3 p, float h) {
    auto A = [&](float u, float v, float w) { return p + v3(u, v, w); };
    pen(INSULATOR, ink);
    box(A(0, .31f, 0), {.59f, .41f, .59f});
    box(A(0, .58f, 0), {.62f, .048f, .62f});
    box(A(0, 1.24f, 0), {.32f, .59f, .32f});
    pen(ENAMEL, DARK_FOREGROUND, .086f, .38f);
    rcone(A(0, 1, 0), A(0, h, 0), .18f, .026f);
    for (int i = 0; i < 9; i++) {
        float y = h * (.25f + i * .079f), w = .24f - .019f * i;
        pen(INSULATOR, ink);
        box(A(0, y, 0), {w, .065f, w});
        if (i == 1 || i == 6) {
            pen(ENAMEL, FOREGROUND * .38f);
            cyl(A(-.52f, y, 0), A(.24f, y, 0), .043f);
            box(A(-.48f, y, 0), {.11f, .48f, .063f});
            ray(A(-.48f, y + .35f, -.064f), A(-.48f, y + .44f, -.064f), .029f, ice * 3);
        }
    }
    for (int side : {-1, 1}) {
        V3 a = A(0, h * .73f, 0), b = A(3.4f * side, 0, 0);
        pen(INSULATOR, DARK_FOREGROUND);
        box(b, {.26f, .16f, .26f});
        box(b + Y * .17f, {.11f, .09f, .11f});
        pen(ENAMEL, ink * .37f);
        for (int i = 0; i < 24; i++) {
            auto curve = [&](float t) { return mix(a, b, t) - Y * (.35f * t * (1 - t)); };
            cyl(curve(i / 24.f), curve((i + 1) / 24.f), .015f);
        }
    }
    light(A(0, h, 0), .098f, alarm * 13);
    ray(A(0, h - .32f, 0), A(0, h, 0), .052f, alarm * 4);
    lamp(A(0, h - .22f, -.19f), alarm * 2.18f);
}
// Blade arrays rise out of the lower cloud deck on the other roofs.
static void distantRoofs() {
    Rng r{76100};
    Axes axes = world;
    axes.turn(-.49f);
    auto row = [&](float x0, float z, float top, float spread) {
        for (int j = 0; j < 47; j++) {
            float u = r.f() * 2 - 1;
            float height = top * (.29f + .71f * sq(1 - fabsf(u))) * (.41f + .68f * r.f());
            float w = 1.3f + 2.76f * sq(r.f());
            V3 base = v3(x0 + u * spread, height, z + 47 * r.f());
            pen(REMOTE, ink * .26f);
            axes.add(base - Y * 68, {w, 68, w});
            axes.add(base + Y * 1.52f, {w * .71f, 1.6f, w * .71f});
            if (r.f() < .47f) {
                cyl(base, base + Y * 8, .17f);
                light(base + Y * 8, .27f, alarm * 4);
                ray(base + axes.pt(.42f * w, -3, -w), base + axes.pt(.42f * w, -14, -w), .086f,
                    alarm * 1.35f);
                if (j % 3 != 0) {
                    pen(REMOTE, ink * .48f);
                    axes.add(base + axes.pt(.47f * w, 1.1f, -.32f * w), {.17f * w, 5.2f, .19f * w});
                    ray(base + axes.pt(.47f * w, 4.2f, -.526f * w),
                        base + axes.pt(.47f * w, 6.3f, -.526f * w), .095f, ice * .86f);
                }
            }
        }
    };
    row(103, 319, 83, 51);
    row(146, 286, 49, 59);
    row(236, 321, 86, 93);
    row(-172, 299, 68, 62);
    row(-248, 323, 86, 86);
}
static void roof() {
    distantRoofs();
    Axes axis = world;
    axis.turn(.215f);
    V3 p = {0, -2.3f, 26};
    auto P = [&](float x, float y, float z) { return p + axis.pt(x, y, z); };
    for (int i = -14; i <= 14; i++) {
        float x = 4 * i;
        pen(DECK, ink * .62f, .093f, .31f);
        for (int j = -5; j <= 0; j++)
            axis.add(P(x, -.27f, j * 5), {1.986f, .27f, 2.484f});
        pen(ENAMEL, ink);
        axis.add(P(x, .072f, 1.53f), {1.985f, .106f, .35f});
        for (int k = 0; k < 2; k++) {
            float u = x + 2 * k;
            pen(INSULATOR, DARK_FOREGROUND * .54f);
            axis.add(P(u, .42f, 1.53f), {.048f, .76f, .061f});
            axis.add(P(u, .25f, 1.53f), {.14f, .18f, .14f});
            if (k == 0) {
                luminous(i % 3 ? ice * 1.57f : alarm * 4);
                axis.add(P(u, .41f, 1.37f), {.104f, .036f, .063f});
            }
        }
    }
    pen(ENAMEL, DARK_FOREGROUND * .46f, .15f, .33f);
    for (float y : {.58f, .79f, 1.16f})
        cyl(P(-46, y, 1.53f), P(46, y, 1.53f), y > 1 ? .049f : .023f);
    aerial(P(15, 0, -.86f), 9.5f);
    V3 rack = P(-11.6f, .32f, -5.8f);
    for (int i = 0; i < 5; i++) {
        float z = 1.23f * i;
        V3 q = rack + axis.z * z;
        pen(ENAMEL, ink * .75f, .12f, .36f);
        cyl(q - axis.x * 9, q + axis.x * 2.1f, .26f);
        for (int j = -7; j <= 1; ++j) {
            pen(INSULATOR, j % 2 ? ink : DARK_FOREGROUND * .66f);
            axis.add(q + axis.x * (j * 1.3f), {.073f, .32f, .34f});
            if (j % 3 != 0)
                continue;
            ray(q + axis.x * (j * 1.3f) - axis.z * .35f, q + axis.x * (j * 1.3f) - axis.z * .35f + Y * .23f,
                .019f, ice * 1.3f);
        }
        pen(ENAMEL, ink * .38f);
        for (int k = 0; k < 18; k++) {
            auto turn = [&](float t) {
                return q + axis.pt(2.1f + .47f * sinf(PI * .5f * t), -.47f * (1 - cosf(PI * .5f * t)), 0);
            };
            rcone(turn(k / 18.f), turn((k + 1) / 18.f), .26f, .26f);
        }
    }
    for (int i = 0; i < 3; ++i) {
        V3 q = P(12.6f + i * 2.8f, .75f, -3.15f);
        pen(VENT, ink * .88f);
        axis.add(q, {1.31f, .82f, 1.34f});
        pen(ENAMEL, DARK_FOREGROUND);
        axis.add(q + Y * .81f, {1.33f, .07f, 1.36f});
        ray(q + axis.pt(-1.32f, .65f, -1), q + axis.pt(-1.32f, .65f, 1), .029f, alarm * 3);
        for (int k = 0; k < 6; k++) {
            float x = .38f * (k - 2.5f);
            pen(VENT, DARK_FOREGROUND * .51f);
            axis.add(q + axis.pt(x, .012f, -1.36f), {.163f, .64f, .026f});
            if (k == 0 || k == 4) {
                luminous((i == 1 ? alarm : ice) * 1.42f);
                axis.add(q + axis.pt(x, .57f, -1.39f), {.13f, .018f, .011f});
            }
        }
        for (int side : {-1, 1}) {
            for (int k = 0; k < 7; k++) {
                pen(ENAMEL, DARK_FOREGROUND * .65f);
                axis.add(q + axis.pt(side * 1.218f, (k - 3) * .173f, -1.38f), {.033f, .068f, .052f});
            }
        }
        if (i == 0)
            lamp(q + axis.pt(-1.66f, .4f, -.7f), alarm * 3.42f);
        if (i == 1)
            lamp(q + axis.pt(-.48f, .03f, -1.84f), alarm * .86f);
        for (int j = 0; j < 3; j++) {
            V3 r = q + axis.pt(-1.35f, .93f, -.72f + .72f * j);
            pen(ENAMEL, DARK_FOREGROUND, .096f, .41f);
            cyl(r, r + axis.x * 2.7f, .114f);
            for (int k = 0; k < 6; k++) {
                pen(ENAMEL, ink * .5f);
                cyl(r + axis.x * (k * .504f), r + axis.x * (k * .504f + .092f), .14f);
            }
            pen(VENT, DARK_FOREGROUND);
            axis.add(r + axis.pt(.05f, -.03f, 0), {.12f, .21f, .21f});
        }
    }
}
