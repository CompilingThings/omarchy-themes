// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
static void bank(float side) {
    for (int n = 0; n < 67; n++) {
        float z = roll(5, 27);
        float bend = .75f * sinf(z * .5f + .46f) + .28f;
        float width = 2.57f + z * .19f + roll(0, 3);
        V3 p = {bend + side * width, -.14f, z};
        float size = roll(.55, 1.7);
        pen(STONE, DARK);
        ell(p, v3(1, .63, 1.25) * size, roll(-1, 1));
        for (int i = 0; i < 17; i++) {
            float a = roll(0, 7);
            V3 t = p + (radial(a) * roll(.13, 1.4) + UP * roll(.08, .44)) * size;
            pen(STONE, DARK);
            ell(t, v3(1, .84, 1) * roll(.17, .39));
            shrub(t, roll(.18, .66), 13);
            if (i == 0 && z < 20) fern(t, roll(.35, 1.32));
        }
    }
}
static void grove() {
    seeds.s = 53014;
    // A split oak reaching over from the left, two trunks on the opposite bank
    wood({{-9, 0, 17}, {-9, 2, 17}, {-9.24, 5, 16}, {-8.1, 9, 17}, {-10, 14, 18}, {-9, 19, 20}, {-8, 24, 20}},
         {2.1, 1.42, 1.23, 1.17, .84, .73, .36});
    wood({{-8.6, 7.5, 17}, {-8.1, 9, 17}, {-6, 10.8, 17.5}, {-3.9, 11, 18.7}, {-2.1, 12, 20}, {1.8, 12, 22}},
         {1, .85, .68, .53, .31, .118});
    wood({{7, -.3, 13}, {7.25, 1.7, 13}, {7.64, 5, 14}, {8.2, 7, 14.2}, {7, 10, 15}, {9, 14, 14}},
         {1.42, 1, .88, .65, .62, .34});
    wood({{7.86, 5.74, 14}, {7, 7.3, 14}, {4.71, 8.74, 15.26}, {5, 11.8, 17}, {2.63, 13, 18}},
         {.73, .52, .38, .31, .147});
    for (auto q : std::vector<V3>{
             {-4, 11, 18}, {-9, 10, 17}, {-8, 14, 20}, {-12, 8, 16}, {7, 7, 14}, {5, 11, 16}, {9, 8, 15}})
        for (int k = 0; k < 2; k++)
            crown(q, radial(roll(0, 7)) * 2.3f + UP * 1.5f, .3, 3);
    for (int i = 0; i < 27; i++) {
        float x = roll(-21, 21), z = roll(24, 59);
        if (z < 34 && x > -6 && x < 12) continue;
        V3 a = {x, -1, z}, b = a + UP * roll(5, 11) + jitter(2), c = b + UP * 8 + jitter(3);
        float r = roll(.4, 1.3);
        wood({a, b, c, c + UP * 10 + jitter(3)}, {r, r * .7f, r * .46f, r * .24f});
        crown(b, radial(roll(0, 7)) * 2.5f + UP * 1.87f, r * .46, 2);
        crown(c, radial(roll(0, 7)) * 2.7f + UP * 2, r * .48, 2);
    }
    // Roots follow the banks, carrying current away from the drives
    for (int side : {-1, 1}) {
        bank(side);
        V3 a = side == 1 ? v3(7, 1.35, 13) : v3(-9, 1.38, 17);
        for (int k = 0; k < 14; k++) {
            V3 u = radial(roll(0, 7)) * roll(3.4, 5.1);
            V3 b = a + u * .23f + jitter(.4f), c = a + u * .6f + jitter(.5f) - UP * .74f;
            wood({a + UP * 1.5f + v3(side * .28f, 0, .18f), b, c, a + u - UP * 2}, {.46, .44, .29, .06},
                 k % 3 == 1 ? 2 : 0);
        }
    }
    for (int i = 0; i < 8; i++) {
        float y = roll(.31, 1.07);
        float o = i * .21f;
        wood({{1.42f, 1.29f + o, 26.74},
              {2.25f + o, 1.86f + y, 24},
              {4.1f + o, y * 1.5f, 22},
              {4.65f + o, y * 1.08f, 17},
              {5.0f + o, y + .31f, 13},
              {3.9f + o, y, 11},
              {4.16f + o, y, 9},
              {2.64f + o, .25f, 6},
              {1.7f + o, -.6f, 3}},
             {.37, .28, .32, .3, .24, .19, .15, .16, .11}, 2, i % 3 ? JADE : AMBER);
        wood({{-7.2f, 2.4f - o * .42f, 22.57f},
              {-7.91f, 1.71f + o * .48f, 20.23f},
              {-7.26f, 1.3f + o * .4f, 18},
              {-6.3f + o, y, 16},
              {-4.68f + o, .5f, 14},
              {-5.2f + o, y * 1.3f, 11},
              {-4.23f + o, .48f, 9.1f},
              {-2.9f + o, y * 1.05f, 6.8f},
              {-5.52f + o, -.25f, 4.36f}},
             {.47, .44, .42, .31, .25, .21, .18, .18, .084}, 2, i % 2 ? AMBER : JADE);
    }
    for (int i = 0; i < 2300; i++) {
        float r = roll(.004, .019);
        V3 p = {roll(-15, 15), roll(.12, 12), roll(5, 28)};
        lit(roll() < .54f ? SUN : JADE, roll(.4, 5));
        sph(p, r);
    }
}
static void undergrowth() {
    seeds.s = 42;
    // hanging vines and ivy above the machine
    for (int i = 0; i < 65; i++) {
        float x = roll(-8.5, -2.1);
        V3 c = {x, 12.23f + x * .23f, 19.66f + x * .37f};
        garland(c + v3(0, 0, roll(-.1, .4)), roll(.4, 2.3) * (.9f - .32f * sinf(x * 2)), .1);
        shrub(c, roll(.21, .6));
    }
    for (int i = 0; i < 34; i++) {
        float x = roll(5.3, 7.8);
        V3 c = {x, 12.4f - x * .76f, 15.2f - .48f * (x - 5.3f)};
        garland(c, roll(.39, 3.6), .1);
        shrub(c, roll(.21, .6));
    }
    // Clumps of moss cover the fluted roots
    for (int i = 0; i < 2; i++) {
        V3 c = i ? v3(7, 0, 13) : v3(-8.9, 0, 17);
        for (int k = 0; k < 120; k++) {
            V3 q = c + radial(roll(0, 6.3)) * roll(.9, 1.8) + UP * roll(.12, 1.1);
            pen(STONE, MOSS);
            ell(q, v3(1, .68, 1) * roll(.2, .65));
            shrub(q + UP * .26f, roll(.25, .71), 17);
            if (k % 7 == 2) fern(q, roll(.57, 1.25));
        }
    }
    for (int k = 0; k < 66; k++) {
        V3 q = v3(roll(-8, 2), .05f, roll(19.3, 22.6));
        pen(STONE, MOSS);
        ell(q, v3(1, .68, 1) * roll(.21, .81));
        shrub(q + UP * .26f, roll(.12, .54), 17);
        if (k % 7 == 2) fern(q, roll(.57, 1.25));
    }
    for (int i = 0; i < 21; i++) {
        float z = roll(6, 19), s = i % 2 ? 1 : -1;
        V3 q = {s * (2.9f + .16f * z), .4f, z};
        fern(q, roll(.93, 1.54));
    }
}

// Small pockets of leaf mould collect in the fork and where the roots flare.
static void epiphytes() {
    seeds.s = 455;
    for (V3 c :
         {v3(7.16, 6.48, 13.65), v3(6.46, 2.13, 12.29), v3(7.47, 1.82, 12.0), v3(-7.77, 7.65, 16.72)}) {
        for (int j = 0; j < 8; j++) {
            V3 q = c + jitter(.26);
            shrub(q, roll(.13, .39), 12);
            if (j % 3 == 1) garland(q, roll(.42, 1.27), .089f);
        }
        fern(c, .58);
    }
}
