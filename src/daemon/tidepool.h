// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"

namespace night {
// Each wing twists about the leading edge. Near the shoulder, the warm
// struts split into progressively finer strands feeding the new rays.
static void delta(const Veil &wing, int seed) {
    Rng r{unsigned(seed)};
    weave(wing, 533, 404, 1.46f, seed);
    stroke(wing.near, pearl, .49f, 442, 3.7f);
    stroke(wing.near, gold, 2.74f, 304, .12f);
    stroke(wing.far, coral, .39f, 339, 2.9f);
    for (int i = 0; i < 39; i++) {
        float u = (i + .61f * r.f()) / 39;
        auto rib = [&](float t) {
            float x = .07f + .91f * u;
            float f = sm(0, .38f, x) * sm(1, .57f, x);
            return wing(x + f * (-.127f * sinf(PI * t) + .105f * t), t);
        };
        V3 c = mix(ORANGE, pearl, sq(r.f()));
        stroke(rib, c, .108f + .09f * r.f(), 123, .14f + .66f * sq(r.f()));
        for (int j = 0; j < 63; j++) {
            float t = r.f();
            dotlight(rib(t) + pt(dust(r), dust(r)) * 1.1f, .064f + sq(r.f()) * .19f, c * (.15f + 2.8f * r.f()));
        }
    }
    for (int i = 0; i < 11; i++) {
        float v = (i + r.f() * .31f) / 11.f;
        auto stream = [&](float u) {
            float x = sin(PI * v) * (.086f * sinf(8 * u + v * 6) + .043f * sinf(16 * u + v));
            return wing(u, fold(v + x));
        };
        stroke(stream, mix(pearl, coral, v), .17f + .09f * r.f(), 328, 2.18f);
        for (int k = 0; k < 50; k++) {
            float u = (k + r.f() * .44f) / 50.f;
            float w = .87f + .71f * sq(sinf(4 * PI * u - 3 * v));
            V3 col = mix(BYEL, RED, v) * ((.67f + 3.9f * sq(r.f())) * w);
            P p = stream(u);
            if (k % 7 == 0)
                gem(p, w * (.36f + .39f * r.f()), col * 1.37f, 1.f);
            else
                silk(p, stream(u + .0015f + .006f * sq(r.f())), .16f + .32f * r.f(), col);
        }
    }
}
static void manta() {
    // A whip tail winding over the receding dorsal fins.
    Path tail = {{450, 112}, {471, 71}, {521, 47}, {632, 62}, {752, 21}, {892, 8}, {1002, 83}};
    plume(
        {tail, {{438, 121}, {472, 66}, {536, 28}, {644, 51}, {763, 69}, {890, 41}, {1026, 54}}, coral, ORANGE},
        81, .89f, 412, .68f);
    stroke(tail, gold, .46f, 495, 2.94f);
    stroke(tail, coral, 1.76f, 384, .23f);
    Veil spine = {{{419, 135}, {450, 95}, {461, 78}, {477, 62}, {500, 49}, {542, 47}},
                  {{500, 102}, {476, 87}, {477, 74}, {489, 60}, {511, 52}, {542, 47}},
                  coral,
                  pearl};
    weave(spine, 128, 132, 1.28f, 906);
    Veil port = {{{397, 265}, {331, 265}, {254, 238}, {172, 198}, {107, 188}, {48, 208}},
                 {{475, 103}, {378, 114}, {295, 104}, {197, 120}, {128, 157}, {48, 208}},
                 pearl,
                 coral,
                 .096f};
    Veil starboard = {{{499, 244}, {572, 226}, {652, 182}, {712, 126}, {796, 76}, {892, 91}},
                      {{428, 104}, {530, 107}, {615, 96}, {700, 67}, {800, 54}, {892, 91}},
                      gold,
                      coral,
                      -.12f};
    plume({{{392, 119}, {291, 69}, {162, 94}, {78, 192}, {-56, 230}},
           {{388, 118}, {280, 107}, {157, 60}, {54, 139}, {-26, 240}},
           coral,
           ORANGE},
          64, .97f, 671);
    plume({{{511, 106}, {643, 51}, {760, 55}, {902, 107}, {1012, 70}},
           {{516, 111}, {613, 108}, {754, 24}, {881, 82}, {1013, 170}},
           ORANGE,
           RED},
          51, 1.13f, 633);
    delta(port, 690);
    delta(starboard, 711);
    Veil centre = {{{465, 80}, {426, 101}, {390, 147}, {358, 217}, {356, 259}, {388, 276}, {437, 275}},
                   {{465, 80}, {483, 108}, {520, 147}, {531, 204}, {527, 235}, {501, 257}, {437, 275}},
                   coral,
                   gold,
                   -.036f};
    dab(pt(454, 172), 91, 87, iris * .061f, 1.14f);
    dab(pt(402, 193), 46, 73, iris * .008f, 1.04f);
    dab(pt(494, 176), 43, 65, iris * .009f, .99f);
    weave(centre, 492, 280, 1.35f, 921);
    Veil mantle = {{{452, 96}, {418, 127}, {376, 165}, {315, 196}, {243, 195}, {153, 178}, {55, 204}},
                   {{452, 158}, {420, 236}, {379, 264}, {299, 254}, {223, 220}, {147, 192}, {55, 204}},
                   gold,
                   pearl,
                   .13f};
    Veil mantleFar = {{{454, 91}, {512, 123}, {572, 141}, {634, 136}, {708, 91}, {798, 62}, {888, 91}},
                      {{456, 154}, {483, 233}, {562, 225}, {633, 187}, {706, 127}, {791, 77}, {888, 91}},
                      gold,
                      pearl,
                      -.09f};
    for (auto &veil : {mantle, mantleFar}) {
        weave(veil, 242, 314, 1.71f, 338);
        for (int lane = 0; lane < 8; lane++) {
            float k = (lane + .5f) / 8;
            auto vein = [&](float t) { return veil(t, fold(k + .094f * sinf(t * 13 + 4 * k))); };
            stroke(vein, mix(gold, pearl, k), .14f, 281, 1.61f);
            for (int j = 0; j < 31; j++) {
                float t = .035f + .94f * (j + h2(j, lane) * .46f) / 31;
                float size = .14f + .43f * sq(h2(lane, j));
                gem(vein(t), size, pearl * (1.4f + 3 * sq(h2(lane, 3 * j))), .66f);
            }
        }
    }
    dab(pt(450, 189), 59, 74, ORANGE * .057f);
    // Five gill slits to either side of the pale belly. Bound the
    // openings with pink filaments and scatter warm photophores.
    Rng rng{512};
    for (float d : {-1.f, 1.f}) {
        for (int i = 0; i < 5; i++) {
            float y = 162 + 13 * i + 2 * d;
            auto opening = [&](float t) {
                float x = d * (19 + 1.68f * i + (23 + 4 * i) * t);
                return pt(447 + x - .084f * (y - 170), y - .18f * x + 5 * sinf(t * PI) + 11 * t);
            };
            for (int j = 0; j < 71; j++) {
                float u = j / 70.f;
                dab(opening(u), 2.16f, 2.77f, iris * .002f, .69f * sm(0, .24f, u) * sm(1, .79f, u));
            }
            stroke([&](float u) { return opening(u) + pt(0, 3.7f); }, coral, .31f, 103, 2.48f);
            stroke([&](float u) { return opening(u) - pt(0, 3); }, gold, .22f, 105, 1.39f);
            for (int k = 0; k < 23; k++) {
                P p = opening(rng.f()) + pt(dust(rng), 3.9f + 1.33f * dust(rng));
                gem(p, .15f + .29f * rng.f(), mix(RED, pearl, rng.f()) * 3, .35f);
            }
        }
    }
    Veil keel = {{{470, 76}, {428, 124}, {378, 175}, {362, 227}, {378, 262}, {420, 271}},
                 {{470, 76}, {500, 110}, {526, 159}, {527, 206}, {516, 241}, {470, 260}},
                 pearl,
                 gold,
                 -.047f};
    weave(keel, 285, 230, 1.32f, 277);
    Path lip = {{381, 263}, {401, 264}, {419, 262}, {449, 256}, {473, 251}, {494, 244}};
    Path jaw = {{385, 265}, {402, 269}, {423, 269}, {456, 263}, {481, 255}, {491, 249}};
    for (int i = 0; i < 186; i++) {
        float t = i / 186.f;
        dab(mix(lip(t), jaw(t), .46f), 3, 3, iris * .008f, .49f);
    }
    stroke(lip, pearl, .69f, 215, 3.33f);
    stroke(jaw, gold, .46f, 205, 2.39f);
    // The rolled tips of the cephalic lobes guide the stream to the mouth.
    Veil left = {{{353, 239}, {347, 268}, {350, 286}, {361, 307}, {378, 321}, {386, 334}},
                 {{390, 244}, {383, 266}, {374, 283}, {375, 301}, {384, 316}, {386, 334}},
                 pearl,
                 coral,
                 -.22f};
    Veil right = {{{525, 209}, {541, 236}, {544, 254}, {538, 272}, {521, 292}, {520, 304}},
                  {{486, 229}, {494, 245}, {514, 258}, {521, 270}, {517, 287}, {520, 304}},
                  gold,
                  coral,
                  .17f};
    for (auto &lobe : {left, right}) {
        weave(lobe, 211, 138, 1.89f, 511);
        stroke(lobe.near, pearl, .44f, 165, 3.7f);
        stroke(lobe.far, ORANGE, .28f, 164, 2.31f);
    }
    for (P eye : {pt(350, 244), pt(529, 216)}) {
        dab(eye, 15, 9, iris * .015f, 1.18f);
        dab(eye, 7, 7, DBG, 1);
        auto orbit = [&](float t) { return eye + pt(4.31f * cosf(2 * PI * t), 3.89f * sinf(PI * 2 * t)); };
        for (int k = 0; k < 147; k++) {
            float t = k / 147.f;
            P p = orbit(t);
            silk(mix(eye, p, .51f), p, .19f, gold * (.18f + .63f * sq(rng.f())));
            dotlight(p, .39f, pearl * .64f);
        }
        gem(eye + pt(-1.7f, 1.9f), 1.18f, pearl * 8, .77f);
        gem(eye + pt(.8f, -1.7f), .54f, BCYA * 4);
    }
}
} // namespace night

namespace night {
// Juveniles are translucent. As they dive, their fins flex against
// the current while the long tails still follow the slipstream.
static void pup(P p, float roll, float size, float flex, int seed) {
    Rng rng{unsigned(seed)};
    V3 c = mix(gold, pearl, rng.f()), shade = mix(coral, ORANGE, rng.f());
    P across = pt(cosf(roll), sinf(roll)) * size, down = pt(-sinf(roll), cosf(roll)) * size;
    auto q = [&](float x, float y) { return p + across * x + down * y; };
    Path whip = {q(0, -.13f), q(0, -.58f), q(.14f * flex, -1.04f), q(.34f * flex, -1.67f)};
    stroke(whip, ORANGE, .22f, 83, 3.f);
    for (float d : {-1.f, 1.f}) {
        P tip = q(d, -.18f - .4f * flex + .22f * flex * d);
        Veil wing = {{q(.06f * d, .32f), q(.32f * d, .27f), q(.74f * d, -.14f * flex + .1f), tip},
                     {q(0, -.41f), q(.32f * d, -.17f), q(.77f * d, -.19f - .33f * flex), tip},
                     c,
                     shade,
                     .15f * d};
        weave(wing, 54, 35, 2.26f, seed + int(d * 65), .86f);
        stroke(wing.near, pearl, .24f, 52, 4.3f);
        stroke(wing.far, ORANGE, .19f, 43, 2.1f);
        Path lobe = {q(.17f * d, .22f), q(.14f * d, .41f), q(.22f * d, .52f), q(.31f * d, .49f)};
        stroke(lobe, c, .48f, 23, 3.76f);
        gem(q(.24f * d, .21f), .47f, c * 5, .61f);
    }
    dab(p, size * .16f, size * .26f, ORANGE * .53f);
    gem(p, .35f + .024f * size, pearl * 4.5f, .66f);
}
static void descent(const Path &path, const Path &companion, int n, float width, int seed) {
    Veil stream = {path, companion, ORANGE, coral};
    plume(stream, 39, 1.16f, seed, .54f);
    for (int i = 0; i < 4; i++) {
        float a = (i + .5f) / 4;
        stroke([&](float u) { return stream(u, a + .12f * sinf(9 * u + 2 * i)); }, mix(gold, RED, a), .11f, 221,
               1.58f);
    }
    Rng r{unsigned(seed)};
    for (int i = 0; i < n; i++) {
        float t = (i + .38f + .31f * r.f()) / n;
        float a = .5f + .64f * dust(r);
        P p = stream(t, a);
        P d = stream(t + .013f, a) - stream(t - .013f, a);
        float roll = .54f * atan2f(-d.x, d.y) + .51f * dust(r);
        float size = width * (.44f + .82f * r.f()) * (.71f + .46f * sinf(t * PI));
        pup(p, roll, size, 2 * r.f() - 1, seed + i * 14);
    }
    gem(path(1), 1.96f, gold * 8, .89f);
}
static void brood() {
    descent({{203, 208}, {176, 254}, {217, 302}, {267, 344}, {262, 416}},
            {{223, 219}, {256, 268}, {175, 298}, {231, 358}, {262, 416}}, 5, 18, 173);
    descent({{170, 191}, {111, 229}, {98, 291}, {63, 336}}, {{165, 205}, {99, 208}, {49, 246}, {63, 336}}, 4,
            12, 274);
    descent({{699, 138}, {730, 200}, {673, 249}, {607, 319}, {673, 380}, {727, 412}},
            {{672, 160}, {640, 204}, {684, 284}, {673, 312}, {728, 337}, {727, 412}}, 5, 25, 376);
    descent({{733, 105}, {790, 186}, {862, 255}, {833, 341}}, {{754, 88}, {845, 195}, {809, 265}, {833, 341}},
            5, 15, 499);
    descent({{600, 193}, {612, 257}, {561, 345}, {471, 387}, {440, 445}},
            {{616, 187}, {601, 310}, {542, 322}, {487, 420}, {440, 445}}, 5, 12, 578);
}
} // namespace night
