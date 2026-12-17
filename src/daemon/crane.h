// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"

namespace night {
// A flight feather. A dark furrow on the outer vane catches the warm
// barbs of the next primary. The shaft bends away under its own weight.
static void quill(P root, P elbow, P tip, float width, V3 base, V3 end, float power, Rng &r) {
    Path shaft = {root, elbow, tip};
    auto vane = [&](float u, float v) {
        P d = norm(shaft(u + .01f) - shaft(u - .01f));
        float w = width * sqrtf(sat(sinf(PI * u))) * sm(1.05f, .83f, u);
        return shaft(u) + pt(d.y, -d.x) * (w * v);
    };
    for (int i = 0; i < 54; ++i) {
        float v = (i + r.f()) / 27 - 1, offset = r.f();
        float hot = .054f + sq(r.f()) * .36f;
        for (int j = 0; j < 98; ++j) {
            float u = j / 98.f;
            auto w = [&](float t) { return vane(t, v + .057f * sinf(offset * 6 + 8 * t)); };
            silk(w(u), w(u + 1.f / 98), .113f,
                 mix(base, end, u) * (power * hot * sm(.0f, .46f, u) * (.33f + n2(10 * u, i))));
        }
    }
    for (int i = 0; i < 85; i++) {
        float t = r.f() * .79f;
        float v = (i % 2 ? -1 : 1) * (.83f + .19f * r.f());
        auto barb = [&](float u) { return vane(t + .21f * u, v * u * (2 - u)); };
        stroke(barb, mix(base, end, t), .093f, 25, power * (.11f + .43f * r.f()));
        if (i % 3 == 0)
            dotlight(barb(r.f()), .12f + .15f * r.f(), end * (power * 2 * r.f()));
    }
    stroke(shaft, end, .156f, 153, 1.24f * power);
    stroke([&](float t) { return vane(t, 1); }, end, .23f, 138, 1.7f * power);
    gem(vane(.44f + r.f() * .39f, .91f), .32f + .33f * r.f(), end * (4 * power), .7f);
}
static void pinion() {
    Rng r{889};
    // Flight feathers splay at the wrist. Shorter secondaries return to the hip.
    Path roots = {{319, 104}, {324, 135}, {349, 169}, {397, 192}, {440, 207}};
    Path tips = {{81, 86}, {127, 136}, {161, 184}, {201, 231}, {270, 265}, {339, 253}};
    Path middles = {{188, 112}, {210, 147}, {245, 178}, {286, 205}, {347, 219}, {397, 222}};
    for (int i = 0; i < 18; i++) {
        float t = i / 17.f;
        P tip = tips(t) + pt(dust(r) * 7, dust(r) * 4);
        quill(roots(t), middles(t), tip, 10 + 7 * r.f(), mix(RED, gold, t), mix(coral, pearl, sq(t)), 1.28f, r);
    }
    Veil wing = {
        {{460, 223}, {430, 177}, {395, 130}, {350, 101}, {294, 96}, {228, 106}, {156, 89}, {102, 56}},
        {{443, 236}, {393, 244}, {353, 230}, {317, 207}, {276, 182}, {211, 153}, {162, 113}, {102, 56}},
        pearl,
        gold,
        .08f};
    weave(wing, 364, 383, 1.57f, 529);
    stroke(wing.near, pearl, .48f, 332, 3.68f);
    stroke(wing.near, gold, 2.6f, 300, .14f);
    for (int row = 0; row < 3; row++) {
        float j = (row + 1) / 3.f;
        for (int i = 0; i < 12; i++) {
            float a = i / 13.f;
            float t = .05f + .66f * a;
            float b = t + .097f + .075f * sq(a);
            P head = wing(t, .58f * (1 - j));
            P tip = wing(b, .32f + .71f * j) + pt(-14 * r.f(), 7 * r.f());
            quill(head, wing(.5f * (b + t), .4f) + pt(3, 2), tip, 6 + 6 * j, ORANGE,
                  mix(coral, pearl, 1.12f - .8f * j), .67f, r);
        }
    }
    // Splitting arcs of light give the leading edge a sense of lift.
    for (int i = 0; i < 8; i++) {
        float a = i / 8.f;
        auto arch = [&](float u) { return wing(u, .28f * a + .065f * sinf(u * 9 + 3 * a)); };
        stroke(arch, gold, .16f, 283, 1.8f);
        for (int k = 0; k < 32; k++) {
            auto p = arch((k + r.f()) / 36.f);
            gem(p, .14f + .51f * sq(r.f()), pearl * (1 + 5 * r.f()), .66f);
        }
    }
    plume({{{-60, 79}, {58, 37}, {164, 72}, {286, 83}, {390, 124}},
           {{-52, 132}, {72, 90}, {170, 66}, {297, 112}, {378, 130}},
           coral,
           pearl},
          56, 1.1f, 61);
    plume({{{-38, 144}, {87, 185}, {143, 168}, {261, 201}, {351, 215}},
           {{-42, 227}, {64, 154}, {170, 215}, {216, 196}, {336, 207}},
           RED,
           ORANGE},
          72, 1.12f, 733);
}
static void stride() {
    Veil near = {{{384, 256}, {375, 293}, {362, 330}, {363, 341}, {366, 379}, {365, 424}},
                 {{415, 267}, {390, 298}, {373, 330}, {372, 341}, {371, 379}, {370, 423}},
                 gold,
                 coral};
    Veil far = {{{424, 267}, {447, 285}, {460, 319}, {470, 329}, {511, 361}, {543, 385}},
                {{453, 252}, {465, 282}, {471, 315}, {478, 323}, {516, 355}, {546, 381}},
                coral,
                gold};
    Rng r{382};
    for (auto &leg : {near, far}) {
        weave(leg, 128, 165, 1.49f, 823, .86f);
        stroke(leg.near, ORANGE, .53f, 200, 3);
        stroke(leg.far, pearl, .46f, 200, 2.8f);
        for (int i = 0; i < 35; i++) {
            float t = .31f + .67f * (i + .45f * r.f()) / 35;
            stroke([&](float u) { return leg(t + .005f * sinf(u * PI), u); }, coral, .162f, 18, .57f + r.f());
            if (i % 5 == 0)
                gem(leg(t, .22f), .44f, gold * 3);
        }
    }
    for (int i = -1; i < 3; i++) {
        float dx = i < 0 ? -13 : i == 0 ? 21 : i == 1 ? 33 : 25;
        Path toe = {{543, 380},
                    {546, 384},
                    {546 + .62f * dx, i < 0 ? 383.f : 383 + 5.f * i},
                    {546 + dx, i < 0 ? 388.f : 387 + 6.f * i},
                    {546 + dx - 1.3f, i < 0 ? 392.f : 390 + 6.f * i}};
        stroke(toe, gold, .68f, 63, 1.64f);
        stroke([&](float u) { return toe(u) + pt(0, 1.53f * (1 - u)); }, coral, .47f, 64, 1.56f);
        gem(toe(.23f), 1.02f, gold * 2);
        stroke(toe, pearl, .21f, 72, 2.3f);
        gem(toe(.67f), .64f, ORANGE * 2);
    }
    // Droplets suspended under the raised foot.
    for (int i = 0; i < 41; i++) {
        P p = pt(553 + dust(r) * 19, 397 + r.f() * 19);
        float u = .15f + .58f * sq(r.f());
        dab(p, u, 1.6f * u, gold * 3);
        if (i % 7 == 0)
            gem(p, u, pearl * 3, .68f);
    }
    for (int i = 0; i < 190; i++) {
        P p = pt(368 + dust(r) * 17, 421 - sq(r.f()) * 11);
        gem(p, .11f + .47f * r.f(), mix(gold, pearl, r.f()) * (.42f + 3 * r.f()));
    }
}
static void crane() {
    stride();
    Veil body = {{{242, 238}, {297, 212}, {359, 183}, {416, 179}, {456, 190}, {474, 193}},
                 {{242, 238}, {315, 233}, {372, 266}, {423, 276}, {470, 249}, {496, 215}},
                 ORANGE,
                 coral,
                 -.05f};
    weave(body, 435, 285, 1.54f, 372);
    stroke(body.far, gold, .39f, 215, 3.3f);
    Veil neck = {{{399, 195},
                  {439, 184},
                  {458, 145},
                  {444, 96},
                  {465, 58},
                  {523, 62},
                  {565, 100},
                  {585, 144},
                  {601, 161}},
                 {{445, 267},
                  {489, 230},
                  {495, 160},
                  {473, 105},
                  {481, 81},
                  {515, 84},
                  {544, 116},
                  {556, 157},
                  {572, 191}},
                 pearl,
                 gold,
                 .04f};
    weave(neck, 316, 312, 1.44f, 41);
    stroke(neck.near, pearl, .39f, 330, 2.78f);
    stroke(neck.far, gold, .48f, 330, 3.45f);
    for (int i = 0; i < 9; i++) {
        float v = (i + 1) / 10.f;
        auto line = [&](float u) { return neck(u, v + .08f * sinf(10 * u + 2 * v)); };
        stroke(line, mix(ORANGE, pearl, v), .18f, 283, 1.4f);
        for (int j = 0; j < 21; j++) {
            float t = (j + h2(i, j)) / 21;
            gem(line(t), .2f + .45f * sq(h2(j, i)), gold * 4, .78f);
        }
    }
    for (int j = 0; j < 7; j++) {
        float v = (j + .18f) / 7;
        auto line = [&](float t) { return body(t, .32f + .58f * v + .076f * sinf(t * 13)); };
        stroke(line, gold, .124f, 242, 1.1f);
        for (int k = 0; k < 21; k++) {
            P q = line(.27f + .63f * (k + h2(j, k)) / 21);
            gem(q, .16f + .47f * sq(h2(k, j)), gold * (1 + 4 * h2(j + 6, k)), .88f);
        }
    }
    dab(pt(392, 194), 57, 33, iris * .023f, .88f);
    pinion();
    // Red crown, swept black cheek stripe, and a narrow bill opening
    // just enough to pass the next flame into the glass.
    Veil face = {{{559, 126}, {579, 151}, {599, 153}, {613, 166}, {616, 181}, {621, 202}},
                 {{549, 129}, {558, 165}, {565, 192}, {578, 202}, {596, 202}, {610, 214}},
                 gold,
                 pearl,
                 .17f};
    weave(face, 231, 117, 1.55f, 966);
    Veil mask = {{{556, 136}, {572, 157}, {588, 167}, {603, 178}, {616, 200}},
                 {{552, 135}, {563, 163}, {578, 182}, {594, 193}, {616, 208}},
                 coral,
                 ORANGE};
    for (int i = 0; i < 110; i++)
        dab(mask(i / 110.f, .52f), 5, 4, iris * .006f, .47f);
    weave(mask, 40, 97, .56f, 862);
    Veil crest = {{{557, 145}, {579, 147}, {603, 151}, {615, 164}, {616, 186}},
                  {{558, 153}, {580, 159}, {598, 162}, {611, 172}, {616, 186}},
                  RED * RED,
                  coral};
    weave(crest, 122, 98, 2.6f, 240);
    stroke(crest.near, coral, .45f, 108, 3.45f);
    plume({{{472, 122}, {529, 124}, {567, 147}, {604, 154}},
           {{456, 139}, {527, 158}, {569, 154}, {609, 160}},
           RED,
           ORANGE},
          23, 1.16f, 37, .34f);
    stroke(face.far, pearl, .3f, 142, 2.77f);
    P eye = pt(595, 178);
    dab(eye, 8, 7, DBG, .99f);
    dab(eye, 5.2f, 4.6f, DBG, 1.3f);
    for (int i = 0; i < 150; i++) {
        float a = 2 * PI * i / 150;
        P n = pt(cosf(a), sinf(a));
        silk(eye + n * 2.1f, eye + n * 4, .14f, ORANGE * (.07f + .33f * h1(i)));
        dotlight(eye + n * 4.1f, .28f, gold * .67f);
    }
    gem(eye + pt(1.7f, 1.3f), .97f, pearl * 6, .53f);
    gem(eye - pt(1.1f, 1.5f), .45f, BCYA * 4);
    P tip = pt(685, 295);
    Veil bill = {{{602, 182}, {621, 198}, {647, 234}, {671, 271}, tip},
                 {{588, 196}, {611, 216}, {640, 246}, {669, 279}, tip},
                 ORANGE,
                 coral};
    weave(bill, 103, 135, 1.5f, 283);
    stroke(bill.near, gold, .42f, 106, 3);
    stroke(bill.far, coral, .47f, 106, 3);
    auto split = [&](float u) { return bill(u, .56f); };
    for (int i = 0; i < 155; i++)
        dab(split(i / 155.f), 1.23f, 1.47f, DBG, .89f);
    stroke([&](float u) { return bill(u, .46f); }, gold, .27f, 146, 2.45f);
    stroke([&](float u) { return bill(u, .71f); }, RED, .24f, 146, 3);
    plume({{{672, 276}, {691, 293}, {685, 311}}, {{665, 278}, {678, 299}, {685, 310}}, gold, RED}, 23, 1.66f,
          411, .35f);
    gem(tip, 2.6f, gold * 11, .8f);
}
} // namespace night
