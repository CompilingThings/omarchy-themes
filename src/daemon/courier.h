// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "guardians.h"

namespace night {
static void courier() {
    // A ray banks in with the next bead of light in its mouth.
    Veil wing = {{{731, 145}, {741, 120}, {756, 98}, {782, 82}, {813, 69}, {838, 47}},
                 {{838, 130}, {823, 107}, {798, 92}, {807, 77}, {826, 64}, {838, 47}},
                 BYEL,
                 coral,
                 -.09f};
    Veil lower = {{{732, 148}, {752, 174}, {788, 186}, {826, 188}, {851, 201}},
                  {{840, 127}, {818, 151}, {810, 167}, {835, 185}, {851, 201}},
                  coral,
                  FG,
                  -.12f};
    Veil sail = {{{727, 150}, {733, 132}, {761, 115}, {794, 113}, {831, 124}, {849, 123}},
                 {{727, 150}, {746, 158}, {767, 163}, {795, 155}, {825, 137}, {849, 123}},
                 ORANGE,
                 BYEL,
                 .13f};
    const Path tail = {{805, 140}, {855, 120}, {893, 113}, {922, 93}, {960, 81}, {1013, 108}};
    stroke(tail, ORANGE, .45f, 244, 2);
    plume({tail, {{810, 153}, {864, 117}, {905, 144}, {945, 131}, {979, 113}, {1013, 121}}, coral, BYEL}, 54, .7f,
          326, .5f);
    plume({{{815, 69}, {869, 45}, {931, 69}, {1004, 47}},
           {{813, 68}, {871, 78}, {939, 54}, {1026, 50}},
           ORANGE,
           RED},
          16, .55f, 371);
    weave(lower, 189, 144, 1.24f, 46, .84f);
    weave(wing, 195, 180, 1.35f, 871, .89f);
    weave(sail, 244, 158, 1.22f, 781, .86f);
    stroke(lower.near, ORANGE, .26f, 140, 2.4f);
    stroke(wing.near, BYEL, .34f, 140, 2.8f);
    stroke(sail.far, FG, .21f, 119, 1.6f);
    Rng r{4164};
    for (int i = 0; i < 6; i++) {
        float u = .248f + i * .035f;
        auto gill = [&](float t) {
            return sail(u + (.032f + .034f * sin(i * .55f)) * sinf(t * PI), .28f + .62f * t);
        };
        stroke(gill, coral, .19f, 58, 1.86f);
        for (int j = 0; j < 10; j++) {
            float v = r.f();
            dotlight(gill(v), .28f, ORANGE * (1.2f * r.f()));
        }
    }
    // Long tapered fans of tiny lights on the swept wings.
    for (int side = 0; side < 2; side++) {
        Veil &fin = side ? wing : lower;
        for (int i = 0; i < 5; i++) {
            float v = (i + .63f) / 5;
            auto arc = [&](float t) { return fin(.07f + t * .87f, v + .062f * sinf(t * 8 + v * 3)); };
            stroke(arc, mix(ORANGE, coral, v), .108f, 127, 1.33f);
            for (int j = 0; j < 18; j++) {
                float u = (j + r.f() * .8f) / 18;
                gem(arc(u), (.17f + .24f * r.f()) * (1.31f - .65f * u),
                    mix(gold, pearl, r.f()) * (.59f + 3.35f * r.f()));
            }
        }
    }
    dab(pt(758, 143), 31, 19, coral * .071f);
    dab(pt(744, 139), 5, 3, BG, 1.3f);
    gem(pt(744, 139), 1.2f, BYEL * 6);
    // The bead is wrapped in the same ellipses as the receiver below.
    P bead = pt(719, 153);
    for (int i = 0; i < 3; i++) {
        float a = .29f + .51f * i;
        auto orbit = [&](float t) {
            float b = 2 * PI * t + a;
            return bead + pt(11 * cosf(b) * sinf(a) + 3 * sinf(b) * cosf(a),
                             -11 * cosf(b) * cosf(a) + 3 * sinf(b) * sinf(a));
        };
        stroke(orbit, gold, .116f, 97, 1.51f);
        gem(orbit(r.f()), .51f, FG * 4.f);
    }
    stroke(Path{{756, 141}, {744, 148}, {731, 151}, bead}, ORANGE, .44f, 66, 2);
    gem(bead, 3.4f, ORANGE * 8, .53f);
    dab(bead, 27, 27, coral * .21f);
}
} // namespace night
