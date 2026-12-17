// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"
namespace night {
static void flukes() {
    // The two lobes are banked, the further one turning up into the sky.
    Veil left = {{{208, 145}, {164, 134}, {127, 137}, {87, 160}, {37, 170}},
                 {{205, 160}, {165, 170}, {120, 182}, {78, 183}, {37, 170}},
                 gold,
                 coral,
                 .18f};
    Veil right = {{{186, 154}, {163, 113}, {157, 83}, {160, 57}, {151, 26}},
                  {{210, 153}, {214, 117}, {193, 81}, {177, 56}, {151, 26}},
                  coral,
                  gold,
                  -.20f};
    weave(left, 278, 140, 1.67f, 423);
    weave(right, 258, 150, 1.64f, 322);
    stroke(left.near, pearl, .33f, 140, 1.8f);
    stroke(right.far, gold, .4f, 170, 2.35f);
    for (int i = 0; i < 14; i++) {
        float t = i / 14.f;
        auto &fin = (i % 2 ? left : right);
        stroke([&](float u) { return fin(u, t + .05f * sinf(7 * u + i)); }, gold, .104f, 105, 1.67f);
    }
    // Loose strands still disclose the last few beats of the tail.
    plume({{{-60, 82}, {64, 96}, {135, 115}, {197, 161}, {324, 158}},
           {{-38, 182}, {42, 114}, {112, 109}, {182, 144}, {324, 133}},
           coral,
           gold},
          100, 1.1f, 311);
    plume({{{-95, 246}, {63, 204}, {104, 210}, {181, 184}, {268, 134}},
           {{-62, 182}, {50, 234}, {104, 224}, {190, 173}, {290, 139}},
           RED,
           BLUE},
          61, 1.04f, 912);
    plume({{{-30, 57}, {60, 82}, {106, 81}, {159, 36}}, {{-30, 70}, {67, 46}, {143, 68}, {159, 36}}, BYEL, coral},
          31, .69f, 512);
}

static const Path spine = {{175, 141}, {230, 137}, {279, 119}, {336, 103}, {407, 91}, {485, 96},
                           {551, 111}, {615, 147}, {671, 195}, {700, 233}, {699, 245}};
static const Path keel = {{179, 164}, {233, 165}, {292, 173}, {341, 191}, {391, 219}, {448, 241},
                          {516, 253}, {592, 265}, {661, 266}, {691, 260}, {699, 245}};
static const Path flank = {{178, 154}, {232, 151}, {284, 146}, {339, 142}, {412, 142}, {479, 151},
                           {546, 174}, {601, 201}, {662, 228}, {686, 240}, {699, 245}};
static const Path lip = {{576, 190}, {592, 194}, {612, 201}, {638, 213}, {660, 223}, {683, 234}, {699, 239}};
constexpr P eye = {571, 183, 0};
static void song() {
    // Dorsal and far pectoral fins.
    weave({{{297, 119}, {316, 109}, {323, 95}, {320, 79}},
           {{401, 93}, {372, 92}, {344, 86}, {320, 79}},
           coral,
           gold},
          157, 96, .95f, 494);
    weave({{{516, 239}, {529, 269}, {550, 288}, {575, 297}, {612, 299}},
           {{566, 248}, {565, 275}, {584, 290}, {603, 294}, {612, 299}},
           BLUE,
           ORANGE},
          179, 120, 1.6f, 328);
    // A corona gathered above the arched back.
    plume({{{58, 244}, {176, 198}, {244, 138}, {337, 69}, {453, 60}, {612, 157}},
           {{36, 211}, {176, 208}, {259, 149}, {335, 104}, {444, 102}, {627, 151}},
           ORANGE,
           RED},
          44, .68f, 501);
    flukes();
    streamers();
    Veil shell = {spine, keel, gold, coral, .046f};
    // Heat at the breathing holes, cooler and almost transparent at depth.
    dab(pt(442, 130), 174, 70, coral * .024f);
    dab(pt(571, 224), 117, 42, ORANGE * .026f);
    dab(pt(437, 177), 114, 48, iris * .013f, .94f);
    weave(shell, 640, 510, 1.51f, 210);
    signals(shell);
    weave({spine, flank, pearl, gold, .095f}, 389, 452, 1.16f, 219);
    // Isolated knots in the signal and short relays between the long lines.
    Rng r{477};
    for (int i = 0; i < 182; i++) {
        float a = r.f(), b = r.f(), f = r.f(), g = r.f();
        float t0 = a * .70f + .057f, t1 = std::min(.99f, t0 + f * .32f + .021f);
        auto arc = [&](float h) {
            float t = mixf(t0, t1, h);
            return shell(t, fold(b + .075f * sinf(6 * t + b * 12) + .008f * sinf(h * 12)));
        };
        V3 color = mix(pearl, coral, r.f());
        stroke(arc, color, .064f + .107f * r.f(), 142, 2 * sq(g));
        if (g > .39f)
            gem(arc(.54f), .23f + .37f * sq(r.f()), color * (2 + 7 * g), .89f);
    }
    // Throat pleats run from the chin along the warm underside.
    const Path throat = {{362, 204}, {440, 207}, {528, 197}, {591, 200}, {629, 213}, {676, 235}, {698, 242}};
    const Path chin = {{359, 201}, {431, 235}, {502, 251}, {574, 264}, {658, 266}, {690, 261}, {699, 245}};
    Veil belly = {throat, chin, coral, pearl, -.3f};
    for (int i = 0; i < 26; i++) {
        float v = fold((i + .5f) / 26);
        auto line = [&](float t) {
            float u = v + (.165f + .022f * v) * sinf(4 * t + v * 2) * sinf(PI * v) + .014f * n2(32 * t, 14 * v);
            return belly(t, u);
        };
        stroke(line, mix(coral, pearl, v), .124f + .096f * r.f(), 376, .3f + 3.f * sq(r.f()));
        for (int j = 0; j < 36; j++) {
            float t = .16f + r.f() * .81f;
            dotlight(line(t) + pt(dust(r), dust(r)), .12f + r.f() * .2f, pearl * (.45f + 2 * r.f()));
        }
    }
    stroke(keel, pearl, .35f, 465, 2.4f);
    stroke(keel, coral, 1.5f, 425, .18f);
    stroke(spine, pearl, .49f, 515, 2.56f);
    stroke(spine, gold, 3.6f, 390, .099f);
    // The jaw projects very slightly, with a raised row of sensory knots.
    for (int i = 0; i <= 220; i++)
        dab(lip(i / 220.f), 1.32f, 1.15f, BG * .28f, .51f);
    stroke([&](float t) { return lip(t) + pt(0, 1.66f); }, gold, .39f, 260, 3.1f);
    stroke([&](float t) { return lip(t) + pt(0, -1.4f); }, coral, .24f, 260, 1.6f);
    for (int i = 0; i < 19; i++) {
        P p = spine(.702f + .214f * (i + r.f() * .6f) / 19);
        float rad = .5f + .91f * r.f();
        gem(p, rad, mix(ORANGE, BYEL, r.f()) * (1.6f + 2 * r.f()));
    }
    // Calm eye, curved lids and the reflected fire of the beacon.
    dab(eye, 18, 10, iris * .01f, 1.08f);
    dab(eye, 10, 7, iris * .012f, 2.25f);
    const Path lid = {{535, 167}, {550, 169}, {564, 174}, {575, 179}, {585, 191}, {600, 194}};
    const Path rim = {{549, 183}, {560, 183}, {570, 189}, {584, 192}, {592, 196}};
    stroke(lid, ORANGE, .38f, 130, 2.8f);
    stroke(rim, gold, .31f, 130, 1.6f);
    for (int i = 0; i < 410; i++) {
        float a = i * 2.f * PI / 410;
        P n = pt(4.3f * cosf(a), 3.64f * sinf(a) + .7f * cosf(a));
        dotlight(eye + n, .31f, ORANGE * (.19f + .25f * sinf(a + 1)));
        silk(eye + n * .59f, eye + n * .99f, .11f, gold * (.04f + sq(r.f()) * .23f));
    }
    dab(eye, 2.8f, 2.27f, iris * .1f, 1.64f);
    gem(eye + pt(2.4f, 1.4f), .95f, FG * 5, .36f);
    gem(eye - pt(2, 1), .56f, BBLU * 3);
}
static void paddle() {
    const Path front = {{511, 187}, {503, 220}, {482, 247}, {455, 268}, {415, 284}, {361, 293}, {316, 304}};
    const Path back = {{417, 173}, {445, 195}, {425, 226}, {406, 246}, {384, 266}, {354, 279}, {316, 304}};
    Veil fan = {front, back, pearl, coral, .18f};
    for (int i = 0; i < 120; i++) {
        float t = i / 120.f;
        P a = front(t), b = back(t);
        dab(mix(a, b, .46f), len(b - a) * .36f, len(b - a) * .24f, iris * .007f, .38f * sm(.05f, .39f, t));
    }
    weave(fan, 330, 271, 1.66f, 453);
    stroke(front, pearl, .54f, 221, 3.7f);
    // The fin root blossoms into swept tresses along the shoulder.
    plume({{{366, 174}, {424, 165}, {472, 189}, {463, 216}, {401, 268}},
           {{354, 189}, {432, 194}, {448, 199}, {440, 224}, {396, 267}},
           coral,
           gold},
          48, .88f, 118, .36f);
    Rng r{2312};
    for (int i = 0; i < 13; i++) {
        float v = (i + r.f() * .4f) / 13.f;
        stroke([&](float t) { return fan(t, v + .128f * sinf(7 * t + .2f * i) * sinf(v * PI)); }, gold, .149f,
               211, 1.55f);
        float t = (.088f + .84f * (i + r.f() * .3f) / 13);
        gem(front(t), (.88f + .45f * r.f()) * (1.63f - t), gold * 3, .9f);
        for (int j = 0; j < 31; j++) {
            float u = .1f + r.f() * .67f;
            dotlight(fan(u, v + (.08f * sinf(7 * u + i * .2f) + dust(r) * .028f) * sinf(v * PI)),
                     .14f + .34f * sq(r.f()), pearl * (r.f() * 4.3f));
        }
    }
    plume({{{227, 301}, {289, 305}, {361, 286}, {442, 264}},
           {{220, 281}, {312, 307}, {363, 295}, {435, 257}},
           ORANGE,
           RED},
          56, 1.22f, 81, .63f);
}
static void kindle() {
    P end = pt(724, 310);
    Veil s = {{{683, 249}, {713, 253}, {733, 272}, {724, 291}, end},
              {{676, 256}, {706, 275}, {714, 283}, {726, 297}, end},
              BYEL,
              ORANGE};
    plume(s, 53, 1.7f, 906, .36f);
    for (int i = 0; i < 3; i++) {
        float v = .2f + i * .27f;
        stroke([&](float t) { return s(t, v + .09f * sinf(11 * t)); }, pearl, .25f, 112, 2.8f);
    }
    gem(pt(699, 245), 2.65f, gold * 7.4f, .62f);
    gem(s(.64f, .56f), 2.4f, BYEL * 8, 1);
    dab(end, 46, 48, coral * .21f);
    dab(end, 15, 15, gold * .43f);
}
static void guardians() {
    song();
    paddle();
    kindle();
}
} // namespace night
