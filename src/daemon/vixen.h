// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"

namespace night {
// The last stars are still out. Low ribbons of altocumulus pick up the
// light over the pass, then lose it in the shadow of the coastal range.
static V3 morning(float x, float y) {
    float glow = gauss((x - 112) / 342);
    float bend = 8 * n2(x * .009f, 4) + .00021f * sq(x - 273);
    float v = y - bend;
    float halo = gauss((v - 163) / 82);
    float veil = fbm2(.005f * x, v * .017f, 6);
    float wisps = fbm2(.012f * x + 1.4f * veil, v * .074f + veil * 5, 6);
    float strand = fbm2(x * .005f - .47f * wisps, v * .04f + veil * 2.8f + wisps * .7f, 7);
    V3 c = mix(BG * .38f, iris * .139f, sm(-30, 194, y));
    c += BLUE * (.012f + .027f * sm(12, 170, y));
    c += mix(MAGENTA * .16f, coral * .57f, glow) * halo;
    c += YELLOW * (.67f * glow * gauss((v - 166) / 37));
    float ridge = sm(.46f, .68f, strand);
    c = mix(c, iris * (.08f + .08f * wisps), ridge * sm(10, 155, y) * .84f);
    c += mix(MAGENTA, RED, glow) * (gauss((strand - .537f) / .042f) * halo * (.093f + .24f * glow));
    for (int i = 0; i < 4; i++) {
        float u = x * (.005f + .001f * i);
        float line = 248 + 26 * i - (111 - 9 * i) * fbm2(u + 4.2f, i * 7.11f + 7.3f, 8) -
                     18 * fbm2(x * .081f, 11 * i, 4) - 34 * gauss((x - (802 + 52 * i)) / 66);
        if (y < line)
            continue;
        float haze = sm(176 + 24 * i, 212 + 26 * i, y + 11 * veil);
        c = mix(iris * (.16f - i * .037f), LBG * .63f, i / 4.f);
        c += mix(MAGENTA, RED, glow) * ((.145f + .22f * glow) * powf(.49f, i) * (.64f + haze));
        c += BLUE * ((.012f + .023f * veil) * haze);
        float gullies = fbm2(.029f * x + .023f * y + veil, y * .013f + i, 6);
        c *= .86f + .27f * gullies;
        c += MAGENTA * (.023f * gauss((y - 218 - 24 * i + 12 * wisps) / 9));
    }
    return c;
}
static void ridges() {
    scale = std::clamp(image_width / 800 + 1, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = morning((i + .5f) / scale, (j + .5f) / scale);
    Rng r{7437};
    for (int i = 0; i < 2370; i++) {
        P p = pt(r.f() * 960, r.f() * 207);
        V3 c = mix(BBLU, FG, r.f()) * (sm(162, 27, p.y) * sm(9, 48, p.y) * (.14f + 2.02f * sq(r.f())));
        gem(p, (i % 52 ? .052f + .14f * r.f() : .38f), c, .8f);
    }
    for (int i = 0; i < 1480; i++) {
        float x = r.f() * 960;
        float y = 303 + 33 * r.f() + 22 * (n2(x * .024f, 111) - .7f);
        float z = r.f();
        dotlight(pt(x, y), .09f + .27f * z, mix(RED, BYEL, r.f()) * (.97f * z * z));
    }
}

// Soft ink under groups of filaments keeps the directions distinct where
// they overlap. The same paths trace the brightest hairs along the edge.
static void ink(const Path &outline, V3 pigment, float opacity, int feather = 4) {
    // Integrate the outline horizontally in a small coverage map. Two
    // separable box passes soften the ink without softening any strands.
    int w = 960, h = 540;
    std::vector<std::vector<float>> rows(h);
    std::vector<float> mask(w * h), scratch(w * h);
    P a = outline(0);
    int n = int(outline.v.size()) * 48;
    int minY = h, maxY = 0, minX = w, maxX = 0;
    for (int i = 1; i <= n; i++) {
        P b = outline(i / float(n));
        int j0 = int(ceilf(fminf(a.y, b.y) - .5f)), j1 = int(ceilf(fmaxf(a.y, b.y) - .5f));
        for (int j = std::max(0, j0); j < std::min(h, j1); j++)
            rows[j].push_back(mixf(a.x, b.x, (j + .5f - a.y) / (b.y - a.y)));
        minX = std::min(minX, int(b.x));
        maxX = std::max(maxX, int(b.x) + 1);
        minY = std::min(minY, j0);
        maxY = std::max(maxY, j1);
        a = b;
    }
    minX = std::max(1, minX - 2 * feather - 3);
    maxX = std::min(w - 1, maxX + 2 * feather + 3);
    minY = std::max(1, minY - 2 * feather - 3);
    maxY = std::min(h - 1, maxY + 2 * feather + 3);
    for (int j = minY; j < maxY; j++) {
        auto &row = rows[j];
        std::sort(row.begin(), row.end());
        for (size_t k = 1; k < row.size(); k += 2) {
            float l = row[k - 1], r = row[k];
            for (int i = std::max(0, int(l)); i < std::min(w, int(r) + 1); i++)
                mask[j * w + i] = opacity * sat(fminf(i + 1 - l, r - i));
        }
    }
    for (int stride : {w, 1, w, 1}) {
        for (int j = minY; j < maxY; j++)
            for (int i = minX; i < maxX; i++) {
                float a = 0;
                for (int k = -feather; k <= feather; k++)
                    a += mask[j * w + i + k * stride];
                scratch[j * w + i] = a / (2 * feather + 1);
            }
        scratch.swap(mask);
    }
    for (int j = minY * scale; j < maxY * scale; j++) {
        float y = (j + .5f) / scale - .5f;
        for (int i = minX * scale; i < maxX * scale; i++) {
            float x = (i + .5f) / scale - .5f;
            int k = int(y) * w + int(x);
            float alpha =
                mixf(mixf(mask[k], mask[k + 1], fr(x)), mixf(mask[k + w], mask[k + w + 1], fr(x)), fr(y));
            auto &c = plate.p[j * plate.w + i];
            c = mix(c, pigment, alpha);
        }
    }
}

// Longer guard hairs rise out of a fine undercoat. Coherent tufts pick
// up warm pulses in succession, overlaid by a few bright individual tips.
static void pelage(Veil panel, int n, int steps, float power, int seed, float lift = 1) {
    weave(panel, n, steps, power * .66f, seed);
    Rng r{(unsigned)seed + 120};
    for (int i = 0; i < n * 2; i++) {
        float v = r.f(), u = r.f(), v0 = fold(v);
        float s = std::max(0.f, u - .36f * r.f()), end = std::min(1.f, u + .025f + .14f * r.f());
        float l = r.f(), phase = 6.283f * r.f(), h = lift * (dust(r) * .07f + .006f);
        float radius = .049f + .116f * r.f();
        V3 colour = mix(panel.light, panel.dark, sat(v0 + dust(r) * .23f));
        auto hair = [&](float a) {
            float t = mixf(s, end, a);
            float f = .034f * sinf(15 * t + v * 13) + .014f * sinf(t * 25 + v * 18);
            float d = f * sinf(PI * v) + h * (sq(a) - .18f) + .006f * sinf(7 * a + phase);
            return panel(t, v0 + d);
        };
        P prev = hair(0);
        int count = int((end - s) * steps) + 17;
        float hot = power * (.032f + .85f * sq(sq(l)));
        for (int j = 1; j <= count; j++) {
            float t = j / float(count);
            P p = hair(t);
            float k = hot * sm(0, .41f, t) * sm(1, .68f, t);
            silk(prev, p, radius * (1.18f - .61f * t), colour * k);
            prev = p;
        }
        if (i % 7 == 0)
            gem(hair(.72f), .12f + .24f * r.f(), colour * (3.32f * hot), r.f());
    }
}
static void filament(const Path &p, V3 c, float power = 1) {
    stroke(p, c, 2.1f, 210, .137f * power);
    stroke(p, c, .35f, 333, 2.4f * power);
}
static void pulse(const Veil &p, int seed, int lanes) {
    Rng r{(unsigned)seed};
    for (int i = 0; i < lanes; i++) {
        float v0 = fold((i + r.f()) / lanes);
        auto lane = [&](float t) {
            return p(t, v0 + .044f * sinf(14 * t + v0 * 15) + .026f * sinf(t * 8 - 1));
        };
        float t0 = .08f + r.f() * .67f;
        float hot = .81f + 1.23f * sq(r.f());
        V3 c = mix(gold, pearl, r.f());
        stroke(lane, c, .13f, 395, hot * .89f);
        for (int j = 0; j < 14; j++) {
            float t = t0 + j * .0111f;
            float a = sm(.91f, .72f, t) * sm(.04f, .19f, t) * gauss((t - t0 - .085f) / .045f);
            silk(lane(t), lane(t + .0028f), .19f + .12f * r.f(), c * (4.8f * a * hot));
            if (j % 3 == 0) {
                gem(lane(t), .37f + .57f * r.f(), c * (9.3f * a * hot), 1.39f);
                for (int k = 0; k < 11; k++)
                    dotlight(lane(t) + pt(dust(r), dust(r)) * 2.88f, .11f + .19f * r.f(),
                             c * (4.26f * a * hot));
            }
        }
    }
}

static void sleeping() {
    Path back = {{110, 271}, {115, 221}, {147, 169}, {205, 129}, {278, 105},
                 {365, 99},  {459, 111}, {549, 133}, {669, 170}, {760, 230}};
    Path belly = {{226, 339}, {212, 278}, {251, 257}, {331, 250}, {402, 262},
                  {460, 247}, {520, 254}, {580, 284}, {670, 298}, {760, 276}};
    ink({{110, 271},
         {115, 221},
         {147, 169},
         {205, 129},
         {278, 105},
         {365, 99},
         {459, 111},
         {549, 133},
         {669, 170},
         {760, 230},
         {776, 313},
         {596, 366},
         {236, 362},
         {164, 334},
         {110, 271}},
        BG + iris * .012f, .966f);
    dab(pt(267, 142), 146, 63, coral * .04f);
    Veil coat = {back, belly, mix(gold, ORANGE, .45f), coral, .07f};
    pelage(coat, 729, 450, 1.21f, 356);
    pulse(coat, 326, 16);
    signals(coat);
    filament(back, pearl, 1.3f);
    plume({{{20, 173}, {126, 168}, {228, 105}, {359, 101}, {532, 137}},
           {{23, 222}, {128, 144}, {227, 121}, {371, 74}, {538, 143}},
           ORANGE,
           RED},
          47, .72f, 1023);
    // Haunch curling into the root of the brush.
    pelage({{{126, 302}, {114, 243}, {140, 185}, {209, 145}, {290, 150}, {344, 222}},
            {{197, 298}, {194, 266}, {212, 250}, {244, 234}, {285, 239}, {305, 247}},
            ORANGE,
            RED,
            .09f},
           343, 280, .96f, 928);
    plume({{{29, 375}, {97, 339}, {102, 247}, {151, 167}, {262, 130}},
           {{19, 294}, {85, 323}, {132, 241}, {162, 154}, {255, 162}},
           RED,
           gold},
          47, .71f, 304);
}

static void ears() {
    Path distant = {{530, 110}, {549, 111}, {586, 124}, {621, 147},
                    {629, 192}, {556, 227}, {536, 173}, {530, 110}};
    ink(distant, iris * .024f + BG, .96f);
    pelage({{{529, 102}, {537, 146}, {543, 186}, {565, 226}},
            {{529, 102}, {570, 111}, {606, 134}, {636, 171}},
            ORANGE,
            coral,
            .11f},
           243, 132, .92f, 735, .71f);
    filament({{540, 179}, {535, 147}, {530, 105}, {547, 108}, {588, 119}, {626, 152}}, gold);
    ink({{537, 111}, {554, 118}, {586, 141}, {598, 178}, {558, 207}, {543, 168}, {537, 111}}, BG, .89f);
    pelage({{{541, 119}, {553, 140}, {562, 166}, {562, 198}},
            {{541, 119}, {548, 144}, {549, 175}, {557, 204}},
            RED,
            pearl},
           104, 90, .73f, 863);

    // The nearer pinna is angled outwards, the long white tufts lit from below.
    Path tip = {{649, 167}, {689, 122}, {739, 93}, {791, 78}, {784, 136}, {765, 190}, {724, 227}};
    ink({{649, 167},
         {689, 122},
         {739, 93},
         {791, 78},
         {784, 136},
         {765, 190},
         {724, 227},
         {669, 221},
         {649, 167}},
        BG, .981f);
    pelage({{{793, 73}, {751, 87}, {697, 112}, {660, 144}, {638, 175}},
            {{793, 73}, {789, 122}, {776, 170}, {757, 207}, {719, 244}},
            ORANGE,
            RED,
            .08f},
           335, 186, 1.14f, 490, .46f);
    ink({{678, 176}, {720, 127}, {782, 86}, {763, 150}, {740, 190}, {691, 202}, {678, 176}}, LBG * .58f,
        .934f);
    filament(tip, pearl, 1.34f);
    pelage({{{771, 102}, {746, 118}, {714, 140}, {682, 175}, {668, 193}},
            {{771, 102}, {750, 133}, {717, 184}, {714, 205}, {713, 213}},
            RED,
            FG,
            .22f},
           148, 115, .88f, 229);
    pelage({{{772, 117}, {756, 163}, {727, 202}, {691, 211}},
            {{761, 147}, {732, 176}, {708, 177}, {684, 185}},
            pearl,
            coral,
            .12f},
           120, 103, 1.03f, 378);
    dab(pt(733, 148), 28, 26, iris * .011f, .63f);
    filament({{662, 160}, {697, 125}, {733, 101}, {773, 88}}, gold, .79f);
    plume({{{917, 61}, {843, 55}, {775, 82}, {692, 156}},
           {{956, 22}, {864, 86}, {794, 81}, {699, 151}},
           RED,
           ORANGE},
          19, .52f, 782);
}
static void eye(Path lid, Path arch, float width) {
    for (int j = 0; j < 120; j++) {
        float t = j / 120.f, k = sm(0, .27f, t) * sm(1, .72f, t);
        dab(lid(t), 4 * width, 7.4f * width, iris * .0025f * k, .46f * k);
    }
    stroke(lid, coral, 2.3f * width, 180, .17f);
    stroke(lid, gold, .56f * width, 185, 2.71f);
    stroke(arch, pearl, .26f * width, 174, 1.65f);
    stroke([&](float t) { return lid(t) - pt(0, 2.3f * width); }, RED, .19f * width, 144, 1.44f);
    Rng glint{138};
    for (int i = 0; i < 76; i++) {
        float t = glint.f();
        float a = sm(.03f, .32f, t) * sm(.97f, .81f, t);
        dotlight(lid(t) + pt(dust(glint), 1.76f + dust(glint)) * width, .105f + .14f * glint.f(),
                 gold * (a * .98f));
    }
    gem(lid(.19f), .66f * width, ORANGE * 5, .35f);
}
static void muzzle() {
    ink({{517, 293},
         {550, 248},
         {557, 203},
         {586, 164},
         {632, 146},
         {679, 159},
         {719, 209},
         {769, 253},
         {760, 298},
         {704, 325},
         {601, 337},
         {560, 326},
         {526, 314},
         {517, 293}},
        BG + iris * .013f, .952f);
    dab(pt(619, 240), 68, 81, coral * .046f);
    Path nape = {{638, 154}, {676, 153}, {717, 175}, {754, 213}, {789, 256}, {822, 273}};
    Path chest = {{650, 156}, {700, 194}, {735, 242}, {757, 281}, {789, 291}, {821, 272}};
    Veil mantle = {nape, chest, ORANGE, coral, -.038f};
    pelage(mantle, 239, 215, 1.23f, 434, 1.45f);
    pulse(mantle, 1227, 6);
    filament(nape, gold, .72f);
    // Sweep the fibres from the bridge of the nose to the brow.
    Veil forehead = {{{519, 296}, {537, 264}, {548, 238}, {555, 201}, {578, 165}, {616, 145}, {654, 155}},
                     {{557, 308}, {574, 285}, {601, 256}, {629, 232}, {660, 209}, {677, 177}, {668, 156}},
                     gold,
                     RED,
                     .013f};
    pelage(forehead, 379, 205, 1.02f, 727, .45f);
    filament(forehead.near, pearl);
    filament({{523, 291}, {560, 262}, {583, 219}, {612, 186}, {642, 166}}, gold, .76f);
    pelage({{{553, 243}, {565, 207}, {592, 172}, {626, 153}, {655, 159}},
            {{533, 276}, {532, 229}, {543, 188}, {605, 150}, {657, 167}},
            coral,
            FG},
           126, 169, .8f, 632, .6f);
    // Cheek tufts swept back over the ruff.
    Veil cheek = {{{566, 285}, {600, 247}, {631, 216}, {666, 191}, {706, 185}, {754, 218}},
                  {{572, 308}, {605, 301}, {640, 291}, {677, 267}, {719, 245}, {755, 237}},
                  RED,
                  gold,
                  .23f};
    pelage(cheek, 253, 142, 1.13f, 358);
    pelage({{{565, 292}, {616, 278}, {658, 260}, {704, 229}, {742, 220}, {778, 244}},
            {{596, 331}, {634, 325}, {679, 323}, {737, 315}, {775, 303}, {814, 271}},
            pearl,
            ORANGE,
            .131f},
           303, 189, 1.06f, 491, 1.94f);
    plume({{{664, 310}, {724, 286}, {795, 283}, {844, 243}},
           {{632, 292}, {732, 327}, {789, 318}, {844, 260}},
           pearl,
           RED},
          57, .88f, 411, .37f);
    pelage({{{620, 304}, {687, 294}, {761, 259}, {822, 274}},
            {{654, 320}, {717, 318}, {793, 318}, {830, 262}},
            gold,
            coral,
            .17f},
           157, 103, .91f, 336, 1.89f);
    for (int i = 0; i < 4; i++) {
        float t = float(i);
        filament({{606, 294},
                  {667, 259 + 8 * t},
                  {714, 240 + 13 * t},
                  {747, 236 + 15 * t},
                  {776 + 4 * t, 250 + 7 * t}},
                 pearl, .43f);
    }
    pelage({{{525, 298}, {562, 282}, {603, 281}, {652, 271}, {702, 266}},
            {{522, 305}, {557, 322}, {592, 331}, {652, 328}, {708, 311}},
            FG,
            pearl,
            .02f},
           180, 134, 1.16f, 559);
    eye({{590, 260}, {606, 247}, {625, 247}, {643, 241}, {661, 228}, {682, 224}},
        {{592, 237}, {617, 221}, {635, 218}, {660, 222}}, 1);
    eye({{538, 237}, {544, 242}, {553, 244}, {560, 258}}, {{539, 227}, {547, 225}, {556, 232}, {561, 240}},
        .69f);
    // Satin nose and the two reflected crescents on the nostrils.
    Path nose = {{511, 291}, {515, 285}, {527, 283}, {540, 287}, {546, 295},
                 {536, 306}, {523, 312}, {512, 306}, {511, 291}};
    dab(pt(528, 299), 24, 15, BG * .4f, 1.43f);
    ink(nose, BG, .99f, 1);
    filament(nose, ORANGE, .76f);
    filament({{513, 294}, {517, 288}, {530, 288}, {536, 291}}, pearl, .83f);
    filament({{542, 291}, {530, 296}, {531, 302}, {527, 304}}, coral, .52f);
    filament({{518, 304}, {517, 297}, {511, 294}}, coral, .63f);
    Rng r{742};
    for (int i = 0; i < 96; i++) {
        float x = dust(r) * 9, y = dust(r) * 3 - 4;
        dotlight(pt(526 + x, 296 + y), .09f + .17f * r.f(),
                 mix(RED, BCYA, r.f()) * (.08f + .61f * sq(r.f())));
    }
    pelage({{{513, 292}, {522, 286}, {532, 286}, {542, 292}},
            {{515, 294}, {523, 293}, {531, 293}, {537, 297}},
            gold,
            coral},
           35, 52, .49f, 418, .6f);
    gem(pt(519, 287), .87f, pearl * 5, .6f);
    // Long, isolated whiskers bridge the darker space at the muzzle.
    for (int i = 0; i < 23; i++) {
        P start = pt(549 + 28 * r.f(), 290 + 24 * r.f());
        float reach = 43 + 80 * r.f(), k = dust(r) * 47;
        if (i % 3 == 0) {
            start = pt(544, 280 + 9 * r.f());
            reach = -reach * .69f;
        }
        Path whisker = {start, start + pt(reach * .28f, k * .3f - 9), start + pt(reach * .64f, k * .62f - 9),
                        start + pt(reach, k)};
        stroke(whisker, pearl, .069f + .073f * r.f(), 130, 1.26f);
        gem(start, .3f + .24f * r.f(), pearl * 4);
    }
}

static void brush() {
    Path upper = {{143, 164}, {139, 216}, {205, 261}, {301, 295}, {417, 293},
                  {518, 309}, {627, 323}, {727, 329}, {816, 311}, {870, 267}};
    Path lower = {{145, 158}, {107, 233}, {126, 315}, {215, 375}, {359, 404},
                  {496, 394}, {664, 393}, {782, 371}, {849, 323}, {870, 267}};
    ink({{138, 208},
         {205, 261},
         {301, 295},
         {417, 293},
         {518, 309},
         {627, 323},
         {727, 329},
         {816, 311},
         {870, 267},
         {849, 323},
         {782, 371},
         {664, 393},
         {496, 394},
         {359, 404},
         {215, 375},
         {126, 315},
         {107, 233},
         {112, 222},
         {138, 208}},
        BG + iris * .014f, .948f);
    Veil tail = {upper, lower, gold, coral, .056f};
    pelage(tail, 631, 581, 1.38f, 669, 1.42f);
    pulse(tail, 536, 21);
    plume({{{119, 225}, {159, 319}, {297, 380}, {497, 327}, {666, 350}, {802, 353}},
           {{89, 266}, {142, 352}, {291, 415}, {504, 353}, {656, 384}, {796, 352}},
           RED,
           gold},
          48, .85f, 329, .92f);
    plume({{{115, 253}, {201, 271}, {263, 316}, {456, 318}, {562, 361}, {718, 356}},
           {{118, 232}, {174, 305}, {288, 347}, {451, 298}, {595, 389}, {785, 343}},
           gold,
           ORANGE},
          67, .83f, 317, .93f);
    filament(lower, ORANGE);
    filament(upper, pearl, .91f);
    Veil blaze = {{{578, 316}, {679, 327}, {760, 325}, {838, 297}, {877, 259}},
                  {{686, 394}, {752, 382}, {824, 348}, {862, 305}, {877, 259}},
                  pearl,
                  mix(BCYA, FG, .48f),
                  .12f};
    pelage(blaze, 378, 232, 1.62f, 832, 1.71f);
    pulse(blaze, 345, 6);
    plume({{{664, 363}, {761, 336}, {836, 303}, {873, 223}, {934, 219}},
           {{630, 348}, {747, 396}, {849, 344}, {884, 256}, {938, 265}},
           pearl,
           gold},
          82, .98f, 842, .59f);
    filament(blaze.near, FG, 1.37f);
    plume({{{977, 228}, {911, 238}, {839, 287}, {753, 362}, {607, 355}},
           {{1010, 115}, {925, 238}, {863, 274}, {711, 336}, {614, 335}},
           gold,
           coral},
          54, .9f, 515);
    plume({{{950, 180}, {876, 240}, {887, 330}, {757, 390}, {561, 364}},
           {{983, 281}, {903, 238}, {863, 329}, {745, 356}, {641, 379}},
           pearl,
           ORANGE},
          42, .84f, 912);
}
} // namespace night
