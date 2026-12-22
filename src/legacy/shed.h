// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
static void snow(V3 center, V3 size) {
    pen(SNOW, ICE);
    ell(center, size, roll(-.11, .11));
}
static void shed() {
    size_t first = prims.size(), lamps = lights.size();
    V3 door = {-5.27, 23.44, 15.7};
    seeds.s = 345;
    pen(STONE, BROWN);
    box({0, -.57, 2.54}, {2.97, .83, 2.79});
    pen(BOARD, DARK);
    box({0, 1.65, 2.45}, {2.82, 1.64, 2.45});
    for (int i = -15; i <= 15; i++) {
        float x = i * .18f, y = 5.23f - fabsf(x) * .71f;
        pen(BOARD, mix(BROWN, ORANGE, roll(0, .53)));
        beam({x, 0, -.02}, {x, y, -.02}, .086, roll(.061, .091));
    }
    for (int sign : {-1, 1}) {
        for (int i = 0; i < 21; i++) {
            float y = .2 + i * .148f;
            pen(BOARD, mix(BROWN, ORANGE, roll(0, .44)));
            beam({sign * 2.8f, y, 0}, {sign * 2.8f, y, 5}, .07, .06);
        }
        for (float z : {0.f, 2.41f, 4.95f}) {
            pen(BOARD, BROWN * .83);
            box({sign * 2.83f, 1.66, z}, {.14, 1.66, .14});
        }
        pen(BOARD, BROWN * .7);
        beam({sign * 2.81f, .12, -.105}, {0, 3.22, -.105}, .09, .079);
        // Weatherboards under a thick cap of snow and a line of icicles.
        V3 a = {0, 5.35, 0}, b = {3.39f * sign, 2.99, 0};
        V3 n = norm(v3(sign * .696, 1, 0));
        pen(BOARD, BROWN);
        beam(a - FRONT * 2.45, b - FRONT * 2.45, .134, 3.12);
        for (int j = 0; j < 18; j++) {
            V3 p = mix(a, b, (j + .43f) / 18);
            paint(DARK);
            beam(p + FRONT * .74, p - FRONT * 5.68, .15, .108);
            pen(SNOW, ICE);
            beam(p + n * .23 + FRONT * .7, p + n * .23 - FRONT * 5.65, .118, .138);
            V3 lip = p + UP * (.457 + .041 * sinf(j * .78)) + FRONT * .68;
            auto cap = prims.size();
            snow(lip, {.322, .278, .18f + .042f * cosf(j * 1.67f)});
            rotA(cap, lip, FRONT, sign * .609f);
            if (roll() < .5) {
                pen(SNOW, ICE);
                V3 c = p + FRONT * .67;
                rcone(c, c - UP * roll(.17, .53), .026, .003);
            }
        }
        pen(BOARD, ORANGE * .88);
        beam(a + FRONT * .736, b + FRONT * .736, .144, .083);
        pen(SNOW, ICE);
        beam(a + UP * .58 - FRONT * 2.45, b + UP * .58 - FRONT * 2.45, .137, 3.19);
        for (int i = 0; i < 170; i++) {
            V3 p = mix(a, b, roll(.065, .98)) - FRONT * roll(-.35, 5.19);
            float size = roll(.09, .52);
            size_t start = prims.size();
            snow(p + UP * .706f, {size * 1.28f, size * .22f, size * 1.18f});
            rotA(start, p + UP * .706f, FRONT, sign * .609f);
        }
        // Join both slopes under a wind-smoothed ridge.
        pen(SNOW, ICE);
        if (sign == 1) rcone(a + UP * .58f + FRONT * .7f, a + UP * .58f - FRONT * 5.43f, .18, .205);
        for (int k = 0; k < 40; k++) {
            V3 q = b - FRONT * roll(-.7, 5.56);
            if (k % 2 == 1) garland(q, roll(.39, 1.81), .11);
            shrub(q, roll(.28, .64));
            snow(q + UP * .3, {.39, .12, .27});
        }
        for (int j = 0; j < 26; j++) {
            V3 p = {sign * (2.84f - .047f * j + .13f * sinf(j * .41f)), j * .16f, -.22};
            p += jitter(.116);
            shrub(p, roll(.19, .56));
            if (roll() < .57) snow(p + UP * .19f, {.21, .054, .156});
            if (j % 5 == 0) garland(p, roll(.33, 1.18), .097);
        }
    }
    pen(BOARD, BROWN * .88);
    box({0, 3.17, -.17}, {2.91, .13, .115});
    paint(DARK);
    box({0, 1.48, -.181}, {1.09, 1.43, .16});
    for (int i : {-1, 1}) {
        paint(PAINT);
        box({i * .493f, 1.51, -.343}, {.473, 1.247, .04});
        paint(STEEL);
        box({i * 1.09f, 1.48, -.32}, {.081, 1.43, .12});
        paint(BRASS);
        box({i * .116f, 1.21, -.49}, {.026, .174, .02});
        for (int k = 0; k < 12; k++) {
            float y = .48f + k * .042f;
            paint(DARK);
            box({i * .51f, y, -.397}, {.307, .013, .035});
        }
        // A pair of inspection windows on the live racks.
        paint(BRASS);
        box({i * .48f, 1.96, -.39}, {.348, .559, .038});
        paint(DARK * .29);
        box({i * .48f, 1.96, -.437}, {.31, .502, .017});
        for (int j = 0; j < 8; j++) {
            float y = 1.53f + j * .121f;
            paint(STEEL);
            box({i * .48f, y, -.454}, {.298, .047, .018});
            paint(DARK);
            box({i * .48f, y, -.473}, {.259, .028, .013});
            for (int k = 0; k < 7; k++) {
                if (roll() < .48) continue;
                lit(j % 3 ? JADE : HOT, roll(.49, 2.15));
                box({i * .48f + .06f * (k - 3), y, -.489}, {.018, .012, .005});
            }
        }
        for (int j = 0; j < 4; j++) {
            V3 q = {i * (1.45f + j * .114f), 2.38f, -.16};
            paint(j % 3 ? DARK : BRASS);
            wire(q, q - UP * 2, q + v3(0, -1.95, -.75), q + v3(.17 * i, -2.83, -1.01), .048, 24);
        }
        for (int j = 0; j < 3; ++j) {
            float t = .31f + j * .164f;
            V3 q = {i * (1.62f + .17f * t * t * t),
                    2.38f - 6 * t * sq(1 - t) - 5.85f * t * t * (1 - t) - 2.83f * t * t * t,
                    -.16f - 2.25f * t * t * (1 - t) - 1.01f * t * t * t};
            paint(BRASS);
            rcone(q - RIGHT * .185, q + RIGHT * .185, .064, .064);
            paint(STEEL);
            cyl(q + FRONT * .052, q + FRONT * .074, .043);
        }
        paint(PAINT);
        box({i * 1.62f, 2.11, -.24}, {.33, .41, .166});
        for (int j = 0; j < 7; j++) {
            paint(DARK);
            box({i * 1.62f, 1.92f + j * .063f, -.423}, {.226, .018, .02});
        }
        snow({i * 1.62f, 2.51, -.29}, {.34, .09, .19});
    }
    for (int j = 0; j < 3; j++) {
        pen(BOARD, BROWN);
        box({0, .17f - .108f * j, -.51f - .41f * j}, {1.31f + j * .09f, .092, .244});
        snow({1.15f + j * .09f, .26f - .108f * j, -.51f - .41f * j}, {.46, .081, .27});
    }
    // Louvered intake on the side, chimney and a thin aerial above.
    paint(DARK);
    box({2.87, 1.54, 1.24}, {.16, 1.06, .93});
    for (int k = 0; k < 19; k++) {
        paint(STEEL);
        box({3.05f, .6f + .101f * k, 1.24}, {.059, .028, .86});
    }
    snow({3, 2.6, 1.24}, {.23, .12, .99});
    V3 flue = {1.41, 3.82, 3.4};
    paint(STEEL);
    cyl(flue, flue + UP * 2.86, .196);
    for (float h : {.81f, 1.28f, 2.42f, 2.76f}) {
        paint(DARK);
        cyl(flue + UP * h, flue + UP * (h + .11), .224);
    }
    cyl(flue + UP * 2.86, flue + UP * 2.95, .35);
    snow(flue + UP * 2.96, {.356, .12, .356});
    V3 mast = {-1.37, 4, 2.78};
    paint(STEEL);
    cyl(mast, mast + UP * 3.86, .032);
    for (int j = 0; j < 4; j++) {
        V3 q = mast + UP * (3 + j * .244);
        cyl(q - RIGHT * .54, q + RIGHT * .54, .018);
    }
    wire(mast + UP * 3, mast - UP * .3 + FRONT, mast + UP * 1.57 + FRONT * 2.63, {-2, 3.24, -.21}, .016);
    // Creepers push out from the snow on the eaves.
    for (int k = 0; k < 32; k++) {
        float x = roll(-2.95, 3.1);
        if (fabsf(x) < 1.12) continue;
        V3 a = {x, 5.49f - fabsf(x) * .696f, roll(-.76, -.62)};
        garland(a, roll(.16, .92), .074);
        shrub(a, roll(.16, .31), 17);
        snow(a + UP * .14, {.18, .084, .165});
    }
    // A single enamel lamp with a wire guard.
    V3 light = {0, 3.13, -.89};
    paint(DARK);
    wire({0, 3.41, -.12}, {0, 3.75, -1}, {0, 3.66, -.89}, light, .06);
    for (int j = 0; j < 9; j++) {
        paint(j == 0 ? BRASS : PATINA);
        cyl(light + UP * (.2 + j * .024), light + UP * (.23 + j * .024), .403 - j * .039);
    }
    lit(SUN, 18);
    ell(light, {.18, .25, .18});
    for (int j = 0; j < 7; j++) {
        V3 d = radial(j * 2 * PI / 7);
        paint(DARK);
        wire(light + UP * .22 + d * .21, light + d * .27, light - UP * .32 + d * .18, light - UP * .27, .011);
    }
    paint(BRASS);
    cyl(light - UP * .28, light - UP * .23, .13);
    lamp(light + FRONT * .28, HOT * 14, .17);
    lamp(light - UP * .4, SUN * 13, .13);
    float yaw = -.227;
    rotY(first, {}, yaw);
    rotY_lights(lamps, {}, yaw);
    move(first, door);
    for (size_t j = lamps; j < lights.size(); j++)
        lights[j].pos += door;
}
