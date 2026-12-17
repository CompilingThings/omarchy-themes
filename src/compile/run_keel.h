// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The belly is in full view from the chase camera. Relief vents,
// coolant lines and a pair of armoured shutters run aft to the drives.
static void keel() {
    for (float side : {-1.f, 1.f}) {
        loft({{-97, -9, 6 * side, 2, 6},
              {-77, -13, 7 * side, 4, 6},
              {-26, -14, 6 * side, 3, 5},
              {9, -11, 5 * side, 4, 4},
              {52, -6, 4 * side, 3, 3},
              {83, 0, 3 * side, 2, 2}},
             {ink, BILGE});
        loft({{-88, -12, 6 * side, 2, 6},
              {-74, -16, 7 * side, 1.62f, 5},
              {-26, -16, 6 * side, 1.7f, 5},
              {12, -13, 6 * side, 2, 4},
              {57, -7, 5 * side, 1.23f, 3},
              {82, -1, 3 * side, .75f, 2}},
             {zinc, SKIN});
        V3 chine[] = {{-83, -15, 12 * side}, {-68, -16, 12 * side}, {-26, -16, 11 * side},
                      {12, -13, 10 * side},  {57, -7, 8 * side},    {82, -1, 5 * side}};
        for (int j = 1; j < 6; j++) {
            V3 p = chine[j - 1], q = chine[j], u = norm(q - p), v = norm(cross(u, Z));
            plate(ink);
            beam(p, q, .87f, .48f);
            for (int i = 0; i < 3; i++) {
                V3 dz = Z * (.52f * side) + v * (.38f * (i - 1));
                line(p + dz, q + dz, i == 1 ? .109f : .053f, i == 1 ? aqua * 2.7f : CYAN * 1.1f);
            }
            for (int i = 0; i < 9; i++) {
                V3 b = mix(p, q, (i + .5f) / 9) - Z * (side * 2.85f) + v * 1.71f;
                if (j == 2 || j == 3 || (j == 4 && i < 5)) {
                    V3 d = norm(u + .34f * v);
                    plate(i == 0 ? brass : steel);
                    cube(b, {.74f, .56f, 2.17f}, d, cross(d, Z), Z);
                    line(b + v * .59f - Z * 1.33f, b + v * .59f + Z * 1.33f, .084f,
                         (i % 5 ? hot : ORANGE) * 1.75f);
                }
            }
        }

        // Ceramic fins protecting the two outboard engines.
        loft({{-97, -6, 29 * side, 3, 5},
              {-82, -9, 28 * side, 4, 5},
              {-54, -9, 27 * side, 3, 4},
              {-27, -6, 25 * side, 2, 3},
              {-14, -5, 24 * side, 1, 2}},
             {steel, BILGE});
        loft({{-106, -8, 29 * side, 1, 3},
              {-81, -12, 28 * side, 2, 4},
              {-54, -11, 27 * side, 2, 3},
              {-27, -8, 25 * side, 1, 2},
              {-11, -5, 23 * side, 1, 1}},
             {frost, SKIN});
        line({-104, -8, 32 * side}, {-81, -12, 32 * side}, .23f, aqua * 3);
        line({-81, -12, 32 * side}, {-54, -11, 30 * side}, .19f, aqua * 3);
        line({-54, -11, 30 * side}, {-27, -8, 27 * side}, .104f, aqua * 1.6f);

        V3 rail[] = {{-78, 4, 34 * side}, {-52, 4, 33 * side}, {-21, 4, 30 * side}, {1, 5, 29 * side},
                     {15, 8, 28 * side},  {39, 8, 24 * side},  {52, 8, 20 * side}};
        for (int i = 1; i < 7; i++) {
            plate(ink);
            beam(rail[i - 1], rail[i], .22f, .46f);
            line(rail[i - 1] + Y * .24f, rail[i] + Y * .24f, .1f, aqua * 2);
        }
    }
    for (int j = 0; j < 3; j++) {
        V3 p = {50 + j * 6.f, -10.3f + j * 1.32f, 0};
        plate(steel);
        cyl(p, p + Y * 3, 2.83f);
        plate(brass);
        cyl(p - Y * .21f, p, 2.46f);
        plate(ink);
        cyl(p - Y * .29f, p, 1.84f);
        for (int i = 0; i < 22; i++) {
            V3 pos = p - Y * .35f + (X * cosf(PI * i / 11) + Z * sinf(PI * i / 11)) * 1.44f;
            dotlamp(pos, .148f, i % 4 ? heat * 2 : ORANGE * 3);
        }
        dotlamp(p, .97f, hot * 4);
        lamp(p - Y * 1.4f, heat * 6);
    }
}
