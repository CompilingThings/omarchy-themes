// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static void enamel(V3 c) {
    pen(LACQUER, c, .08f, .39f);
}
static void screw(V3 p, float r) {
    paint(BRASS);
    cyl(p + FRONT * .006f, p + FRONT * .04f, r);
    paint(DARK);
    auto k = box(p + FRONT * .04f, {r * .82f, r * .14f, .005f});
    rotA(k, p, FRONT, roll(0, 3));
}

static void meter(V3 c, float r) {
    paint(BRASS);
    cyl(c, c + FRONT * .11f, r);
    paint(DARK);
    cyl(c + FRONT * .11f, c + FRONT * .14f, r * .87f);
    lit(AMBER, 1.5f);
    cyl(c + FRONT * .14f, c + FRONT * .15f, r * .76f);
    for (int i = -9; i <= 9; i++) {
        float a = i * .14f;
        V3 dir = v3(sinf(a), cosf(a), 0), p = c + FRONT * .155f;
        paint(i < 7 ? BROWN : copper);
        beam(p + dir * (.69f * r), p + dir * (r * (i % 3 == 0 ? .48f : .58f)), .009, .006);
    }
    V3 axis = c + FRONT * .172f - UP * (.13f * r);
    paint(DARK);
    rcone(axis, axis + v3(.27, .68, 0) * r, r * .071f, .009f);
    cyl(axis, axis + FRONT * .037f, r * .13f);
}

static void reader() {
    seeds.s = 27191;
    size_t k = prims.size(), l = lights.size();
    // Stepped base, corner rails and deep air intakes.
    enamel(DARK);
    box({0, .47, 3}, {5.3, .68, 2.8});
    enamel(petrol);
    box({0, 2.8, 3}, {5.41, 2.06, 2.91});
    for (float y : {.8f, 4.98f}) {
        enamel(IVORY * .64f);
        box({0, y, 3}, {5.54, .115, 3.1});
        paint(STEEL);
        box({0, y + .145f, 3}, {5.53, .037, 3.08});
        for (int i = 0; i < 10; i++)
            screw({-5.3f + i * 1.17f, y, -.1}, .043);
    }
    for (int i : {-1, 1}) {
        float x = i * 5.42f;
        enamel(IVORY * .74f);
        box({x, 2.87, 3}, {.14, 1.96, 3.1});
        box({x, 3, 0}, {.17, 2, .15});
        paint(DARK);
        box({x, 3, -.16}, {.11, 1.84, .023});
        for (int j = 0; j < 13; j++) {
            float y = 1.44f + .255f * j;
            if (j % 7 == 3)
                lit(AMBER, 1.4);
            else
                paint(STEEL);
            box({x, y, -.186}, {.073, .085, .008});
        }
        paint(petrol);
        box({x + i * .18f, 2.86, 2.71}, {.083, 1.74, 2.37});
        for (int j = 0; j < 26; j++) {
            float y = 1.26f + j * .125f;
            paint(DARK);
            box({x + i * .27f, y, 2.69}, {.015, .039, 1.83});
            paint(STEEL);
            box({x + i * .285f, y + .046f, 2.69}, {.045, .012, 1.83});
        }
        for (int j = 0; j < 8; j++) {
            float z = .66f + j * .14f;
            paint(j % 3 ? DARK : BROWN);
            wire({x, 2.2f, z}, {x * 1.43f, 2.22f, z}, {x * 1.18f, .28f, z}, {x * 1.62f, -.3f, z - roll(2, 7)},
                 .05, 28);
        }
    }
    // Deck held between spring-loaded rails at the right of the reader.
    enamel(petrol);
    box({3.96, 3.45, 1.92}, {1.2, 2.34, 2.32});
    enamel(IVORY * .65f);
    box({3.96, 5.82, 1.92}, {1.28, .107, 2.4});
    for (int i = 0; i < 52; i++) {
        float y = 5.94f + i * .023f;
        pen(ENAMEL, cream * roll(.41f, 1.14f));
        boxY({3.93f, y, .93f + roll(-.04, .04)}, {.91, .009, .95}, roll(-.02, .02));
    }
    for (int sign : {-1, 1}) {
        float x = 3.93f + sign * .99f;
        paint(BRASS);
        box({x, 6.84, .96}, {.065, .91, .76});
        paint(STEEL);
        box({x, 6.9, .09}, {.112, 1, .16});
        screw({x, 7.76, -.068f}, .074);
    }
    paint(DARK);
    box({3.96, 3.51, -.416}, {1.03, 1.98, .06});
    for (int i = 0; i < 5; i++) {
        float y = 1.9f + i * .43f;
        for (int j = 0; j < 4; j++) {
            float x = 3.285f + j * .455f;
            paint(STEEL);
            box({x, y, -.48}, {.195, .17, .066});
            if (roll() > .46f)
                lit(j % 3 ? HOT : JADE, roll(3, 12));
            else
                paint(IVORY * .44f);
            box({x, y, -.586f}, {.146, .129, .121});
        }
    }
    meter({3.96, 4.69, -.48}, .65f);
    for (int j = -2; j <= 2; j++) {
        paint(BRASS);
        box({3.96f + .394f * j, 1.23, -.445}, {.13, .07, .09});
    }

    // Upper hood and sensing comb.
    enamel(IVORY);
    box({-1.25, 4.89, 1.6}, {3.96, .65, 2.13});
    enamel(petrol * .78f);
    box({-1.26, 4.93, -.542}, {3.74, .403, .072});
    for (int j = 0; j < 24; j++) {
        float x = -4.77f + j * .303f;
        paint(DARK);
        box({x, 4.99, -.63}, {.124, .212, .037});
        for (int i : {-1, 1}) {
            if (roll() < .53f)
                lit(i > 0 ? AMBER : JADE, roll(2.5, 7));
            else
                paint(BROWN);
            box({x, 4.99f + i * .093f, -.676f}, {.075, .062, .015});
        }
        paint(BRASS);
        box({x, 4.66, -.621f}, {.1, .026, .015});
    }
    enamel(DARK * .35f);
    box({-1.2, 3.39, -.084}, {3.86, .83, .29});
    enamel(petrol * .61f);
    box({-1.2, 1.75, -.14}, {3.87, .81, .25});
    for (int i = 0; i < 6; i++) {
        paint(DARK);
        box({-1.2, 1.11f + .096f * i, -.395f}, {3.71, .027, .018});
    }
    for (int i : {-1, 1}) {
        float x = -1.23f + i * 3.51f;
        enamel(IVORY * .84f);
        box({x, 3.32, -.396}, {.224, .925, .41});
        for (float y : {2.6f, 3.33f, 4.06f})
            screw({x, y, -.82f}, .079);
        paint(STEEL);
        beam({x, 3.44f, -.64f}, {x, 1.99f, -2.27f}, .13f, .174f);
        beam({x, 1.86f, -.34f}, {x, 1.99f, -2.27f}, .093f, .13f);
        screw({x, 1.99f, -2.31f}, .096);
    }
    for (float y : {3.07f, 4.03f}) {
        paint(BRASS);
        cyl({-4.64f, y, -.691}, {2.25f, y, -.691}, .09f);
        for (int i = 0; i < 11; i++) {
            float x = -4.25f + i * .6f;
            paint(DARK);
            cyl({x - .182f, y, -.691}, {x + .182f, y, -.691}, .223f);
            for (int j : {-1, 1}) {
                paint(STEEL);
                cyl({x + j * .156f, y, -.691}, {x + j * .176f, y, -.691}, .236f);
            }
        }
    }
    lit(HOT, 8);
    box({-1.2, 3.593, -.41}, {3.23, .206, .029});
    box({-1.2, 4.233, -.521}, {3.14, .036, .03});
    V3 tray = {-1.2, 2.85, -1.64};
    card(tray, 3, 0, .901f, 0, cream * .83f, .094);
    // Scan bed. The lamps can only be seen through the cut-outs in the card.
    size_t start = prims.size();
    paint(BRASS);
    box(tray + v3(0, .15, .091), {2.98, 1.19, .034});
    for (int i = 0; i < 7; i++) {
        lit(i == 3 ? SUN : HOT, i == 3 ? 13 : 2.3);
        box(tray + v3(0, (i - 3.6f) * .2875f, .042), {2.8, .123, .012});
    }
    rotA(start, tray, RIGHT, .901f);
    for (float x : {-3.54f, -1.2f, 1.14f})
        lamp({x, 3.82f, -1.36f}, HOT * 3.7f, .18f);
    for (int j = 0; j < 15; j++) {
        float x = roll(-4.83, 1.6);
        shrub({x, 5.54f, roll(-.25, .27)}, roll(.25, .69));
        if (j % 3 == 0) garland({x, 5.5f, -.58f}, roll(.31, 1.3), .094f);
    }
    V3 origin = {4.6, 0, 20.3};
    rotY(k, {}, -.43f);
    rotY_lights(l, {}, -.43f);
    move(k, origin);
    for (size_t i = l; i < lights.size(); i++)
        lights[i].pos += origin;
}
