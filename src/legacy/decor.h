// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
static void details() {
    seeds.s = 621;
    // Fluted iron at the base, seams and fasteners on the cheeks.
    for (int n = 0; n < 52; n++) {
        paint(STEEL * .64f);
        box({-5.42f + n * .211f, .4f, -1.21f}, {.047, .36, .064});
    }
    for (int i : {-1, 1}) {
        for (int j = 0; j < 21; j++) {
            float z = .32f + j * .153f;
            paint(STEEL);
            box({i * 4.36f, 7.01f, z}, {.032, .88, .036});
            if (j % 4 == 2) {
                lit(AMBER, 1.8);
                box({i * 4.4f, 6.34f, z}, {.022, .15, .016});
            }
            if (j % 5 == 0) {
                paint(DARK);
                box({i * 4.364f, 7, z}, {.019, 1.31, .023});
                for (float y : {5.9f, 8.14f}) {
                    paint(BRASS);
                    sph({i * 4.394f, y, z}, .038);
                }
            }
        }
        for (int k = 0; k < 6; k++) {
            paint(k % 2 ? DARK : BROWN);
            float y = 2.7f + k * .34f;
            wire({i * 5.32f, y, 2}, {i * 6.4f, y, 2}, {i * 6.1f, y, 3.4}, {i * 5.f, .2f, 4}, roll(.04, .09));
        }
        for (int j = 0; j < 7; j++) {
            paint(STEEL);
            box({i * 4.48f, 8.56f, -.4f + j * .48f}, {.097, .217, .062});
            for (float y : {8.44f, 8.68f}) {
                paint(BRASS);
                sph({i * 4.59f, y, -.42f + j * .48f}, .043);
            }
        }
        paint(DARK * .4f);
        box({i * 3.75f, 8.56f, -.411f}, {.54, .145, .046});
        for (int k = 0; k < 11; k++) {
            if (k % 4 == 0)
                lit(HOT, 1.4);
            else
                paint(BRASS);
            box({i * (3.28f + k * .095f), 8.56f, -.466f}, {.021, .119, .028});
        }
    }
    for (int x = 0; x < 56; x++) {
        paint(BRASS);
        box({-3.93f + x * .144f, 3.47f, -.64f}, {.032, .044, .019});
    }
    // Pilot lamps and read speed ticks
    for (int i = 0; i < 27; i++) {
        V3 q = {-3.82f + i * .291f, 1.32, -.24};
        paint(DARK);
        cyl(q, q + FRONT * .15f, .087);
        if (roll() < .44)
            lit(HOT, 1.6);
        else
            paint(IVORY);
        cyl(q + FRONT * .15f, q + FRONT * .16f, .05f);
    }
}
// An enamel pilot window beneath the tape head, 5 by 7 punched dots.
static void run_state() {
    static const unsigned char run[7][3] = {{30, 17, 17}, {17, 17, 17}, {17, 17, 25}, {30, 17, 21},
                                            {20, 17, 19}, {18, 17, 17}, {17, 14, 17}};
    paint(BRASS);
    box({0, 4, -.845}, {.555, .33, .056});
    paint(DARK * .2f);
    box({0, 4, -.9}, {.528, .295, .032});
    for (int k = 0; k < 3; k++)
        for (int j = 0; j < 7; j++)
            for (int i = 0; i < 5; i++) {
                V3 p = {.33f * (k - 1) + .054f * (i - 2), 4 + .061f * (3 - j), -.934f};
                if (run[j][k] & (16 >> i))
                    lit(AMBER, 5.7);
                else
                    paint(BROWN * .39f);
                box(p, {.021, .024, .01});
            }
}
