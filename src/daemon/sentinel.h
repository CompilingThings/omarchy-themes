// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"

namespace sentinel {
using namespace night;

static void rim(const Path &p, V3 hue, float w = .32f, float k = 2.f) {
    stroke(p, hue, w, 180, k);
    stroke(p, hue, w * 6, 100, k * .039f);
}

// Each feather has its own asymmetric vanes. The barbs sweep out from
// the curved shaft, then back in towards it near the top of each flight.
static void feather(P root, P tip, float w, float bend, V3 a, V3 b, int seed, float gain) {
    Rng rng{hsh(seed)};
    P x = tip - root, y = norm(pt(x.y, -x.x));
    float length = len(x);
    auto quill = [&](float t) { return mix(root, tip, t) + y * (4 * bend * t * (1 - t)); };
    auto penna = [&](float t, float side) {
        float z = sm(-.08f, .57f, t) * sm(1.05f, .88f, t);
        float shape = sqrtf(sat(1 - sq((t - .58f) / .42f)));
        return quill(t) + y * (w * (.50f * z + .5f * shape) * side);
    };
    bool primary = length > 100;
    if (length > 31 && w > 4) {
        int n = 3 + int(length / (w * .44f));
        for (int i = 0; i < n; ++i) {
            float t = (i + .5f) / n;
            float r = w * (.43f + .54f * sinf(PI * t));
            dab(quill(t), r, r, iris * .002f, .39f * sm(.01f, .4f, t));
        }
    }
    for (int j = 0; j < 2; ++j) {
        float side = j ? 1.f : -.72f;
        auto border = [&](float t) { return penna(.14f + .86f * t, side); };
        stroke(border, j ? a : b, .16f, 114, gain * (primary ? 1.49f : 1.1f));
        int n = 7 + int(length * .68f);
        for (int i = 0; i < n; ++i) {
            float t = .12f + .858f * (i + rng.f()) / n;
            float t0 = t * (.44f + .37f * t + rng.f() * .08f);
            float end = side * (.82f + .2f * rng.f());
            float k = gain * (.092f + sq(rng.f()) * .73f);
            V3 c = mix(a, b, rng.f()) * k;
            auto barb = [&](float u) {
                float v = mixf(t0, t, u);
                return penna(v, end * (u + .21f * sinf(PI * u)));
            };
            stroke(barb, c, .085f, 15);
            if (rng.f() < .35f)
                dotlight(barb(rng.f()), .11f + .17f * rng.f(), c * 7);
        }
        // Interrupted bands of pale spangles at the tips.
        if (primary || rng.f() > .4f) {
            float t = .81f + .11f * rng.f();
            for (int i = 0; i < 6; ++i)
                dotlight(penna(t + i * .012f, side * (.16f + i * .145f)), .17f + .16f * rng.f(), a * gain);
            gem(penna(t + .064f, side * .91f), .24f + .32f * rng.f(), a * (gain * 2), .45f);
        }
    }
    stroke(quill, a, .168f, 120, gain * 1.57f);
}

static void mantle() {
    // The very longest filaments stream on beyond the last primary.
    plume({{{685, 173}, {787, 255}, {857, 256}, {927, 221}, {1017, 237}},
           {{685, 179}, {767, 274}, {849, 232}, {942, 280}, {1011, 211}},
           coral,
           gold},
          104, 1.44f, 4881, .84f);
    plume({{{588, 51}, {706, 86}, {787, 174}, {855, 195}, {949, 175}},
           {{601, 99}, {689, 133}, {767, 107}, {834, 183}, {949, 154}},
           ORANGE,
           RED},
          101, 1.04f, 5787, .93f);
    plume({{{717, 247}, {833, 316}, {909, 277}, {1004, 349}},
           {{680, 195}, {812, 345}, {920, 308}, {1021, 302}},
           RED,
           BBLU},
          82, 1.03f, 1452);
    plume({{{588, 77}, {654, 43}, {725, 65}, {782, 67}, {861, 40}},
           {{571, 79}, {634, 88}, {704, 35}, {788, 69}, {891, 54}},
           gold,
           ORANGE},
          49, .74f, 389, .83f);
    // The tail turns down far below the folded wing.
    Veil tail = {{{585, 218}, {631, 245}, {678, 278}, {721, 308}, {781, 342}},
                 {{640, 186}, {695, 237}, {738, 265}, {772, 299}, {797, 331}},
                 coral,
                 gold,
                 -.08f};
    weave(tail, 167, 170, .88f, 177);
    for (int i = 0; i < 6; ++i) {
        float f = i / 5.f;
        feather(tail(0, f), tail(1, f) + pt(f * 22 - 9, sinf(i) * 4), 9, -6, gold, RED, i * 117, .96f);
    }

    Veil body = {{{538, 111}, {509, 159}, {496, 203}, {514, 243}, {555, 270}, {602, 278}, {662, 260}},
                 {{589, 85}, {631, 111}, {666, 141}, {681, 178}, {690, 208}, {700, 245}, {714, 268}},
                 pearl,
                 coral,
                 .06f};
    dab(pt(596, 193), 84, 86, coral * .029f, .76f);
    weave(body, 520, 250, 1.22f, 233);
    rim(body.near, gold, .49f, 2.95f);
    Rng rng{4427};
    for (int i = 0; i < 390; ++i) {
        float v = rng.f() * .52f;
        float t = .19f + .55f * rng.f();
        P a = body(t, v), b = body(t + .21f, v) + pt(-3, 6);
        P m = mix(a, b, .57f) + pt(-7 * rng.f(), 6 * rng.f());
        float h = .54f + 2.4f * sq(rng.f());
        stroke(Path{a, m, b}, pearl, .14f, 34, h);
        if (i % 5 == 0)
            gem(m, .35f + rng.f() * .23f, gold * (h * 3), .76f);
    }
    for (int j = 0; j < 5; ++j)
        for (int i = 0; i < 19; ++i) {
            float t = .21f + .115f * j + .025f * dust(rng);
            float u = (i + rng.f()) / 23;
            P a = body(t, u), b = body(t + .18f + .041f * rng.f(), u) + pt(-2, 4);
            feather(a, b, 4.5f + 4 * rng.f(), -2, BYEL, ORANGE, j * 233 + i, .43f + .81f * rng.f());
        }
    // Soft bloomers overhanging the feet.
    for (int i = 0; i < 2; ++i) {
        float x = 572 + i * 43;
        Veil leg = {{{x - 11, 235}, {x - 7, 262}, {x + 6, 276}, {x + 18, 284}},
                    {{x + 35, 222}, {x + 42, 247}, {x + 32, 278}, {x + 25, 286}},
                    pearl,
                    coral,
                    .13f};
        weave(leg, 185, 89, 1.4f, 467 + i);
        rim(leg.far, ORANGE);
    }

    Veil wing = {{{590, 136}, {615, 104}, {662, 127}, {709, 173}, {744, 219}, {792, 259}, {834, 287}},
                 {{586, 139}, {577, 182}, {613, 226}, {669, 263}, {729, 280}, {777, 285}, {824, 295}},
                 pearl,
                 coral,
                 -.079f};
    for (int i = 0; i <= 36; ++i) {
        float t = i / 36.f;
        P a = wing.near(t), b = wing.far(t);
        dab(mix(a, b, .5f), len(b - a) * .25f, len(b - a) * .29f, iris * .007f, .66f);
    }
    weave(wing, 380, 260, .97f, 712);
    rim(wing.near, pearl, .51f, 3.05f);
    rim(wing.far, coral, .37f);
    for (int j = 0; j < 4; ++j) {
        int count = 7 + j;
        for (int i = 0; i < count; ++i) {
            float v = (i + .46f + .173f * dust(rng)) / count;
            P a = wing(.42f - .112f * j, v), b = wing(.98f - j * .194f - v * (.20f - .047f * j), v);
            b += pt(10 * dust(rng), 4 * dust(rng));
            feather(a, b, 9 + rng.f() * 3, -5 - rng.f() * 6, mix(pearl, ORANGE, v * .72f), coral, j * 96 + i,
                    1.26f);
        }
    }
    for (int i = 0; i < 11; ++i) {
        auto path = [&](float t) {
            float u = mixf(.32f, .979f - i * .018f, t);
            float v = .012f + .091f * i + sinf(t * 6 + i * .31f) * .052f;
            return wing(u, v);
        };
        stroke(path, mix(gold, coral, i * .082f), .13f, 140, .96f);
        for (int j = 0; j < 19; ++j) {
            float t = (j + rng.f() * .87f) / 19;
            float k = .36f + .73f * sq(rng.f());
            gem(path(t), k * .64f, pearl * (k * 4), 1.42f);
        }
    }
    signals(wing);
}

// A slight cant of the head, the far side foreshortened.
static P face(float x, float y) { return pt(539 + x + .17f * y, 129 + y - .17f * x); }
static void eye(int side) {
    Rng r{hsh(7581 + side)};
    float dx = side < 0 ? .75f : 1, x = side < 0 ? -22 : 26;
    P center = face(x, 1);
    dab(center, dx * 35, 35, iris * .009f, 2.01f);
    auto spoke = [&](float angle, float radius) {
        return face(x + dx * radius * cosf(angle), 1 + radius * sinf(angle));
    };
    // The facial disc is a parabolic fan of short, stiff feathers
    // pointing inwards. The outer and inner margins are swept inwards
    // towards the bill and upwards towards the ear tufts.
    auto mask = [&](float angle, float u) {
        float a = cosf(angle) * side, b = sinf(angle);
        float k = (1.2f + .32f * a + .066f * b) * (1 - .23f * sm(.57f, 1, -a));
        float rad = mixf(15.5f, 34 * k, u);
        return spoke(angle + .112f * side * b * u, rad);
    };
    for (int j = 0; j < 1030; ++j) {
        float a = 2 * PI * (j + r.f()) / 1030;
        float heat = .34f + sq(sinf(a)) * .56f + .28f * cosf(a) * side;
        V3 hue = mix(FG, ORANGE, r.f()) * (heat * (.24f + .91f * sq(r.f())));
        float end = 1.f + .08f * dust(r);
        float start = -.15f + .54f * r.f();
        auto barb = [&](float t) { return mask(a - .071f * side * sinf(t * PI), mixf(start, end, t)); };
        stroke(barb, hue, .078f + r.f() * .046f, 32);
        for (int i = 0; i < 2; ++i)
            dotlight(barb(r.f()), .08f + .165f * r.f(), hue * (1.4f + 5 * r.f()));
    }
    for (int j = 0; j < 26; ++j) {
        float u = .93f + .23f * r.f();
        auto ring = [&](float t) {
            float a = t * PI * 2;
            return mask(a, u + .014f * sinf(a * 12 + j) + .036f * sinf(a * 5));
        };
        stroke(ring, mix(gold, coral, r.f()), .106f, 218, .09f + .31f * sq(r.f()));
        for (int i = 0; i < 24; ++i)
            dotlight(ring(r.f()), .12f + .19f * r.f(), gold * (r.f() * 3));
    }
    dab(center, 14.3f * dx, 14.2f, BG * .23f, 2.25f);
    dab(center, 10 * dx, 10, DBG * .17f, 1.45f);
    P offset = pt(-2.7f * dx, 3.09f);
    for (int i = 0; i < 640; ++i) {
        float a = 2 * PI * i / 640;
        float bright = .28f + .87f * (.5f + .5f * sinf(a - .6f)) + .2f * n2(20 * cosf(a), 20 * sinf(a));
        P p = spoke(a, 7.26f + r.f() * .49f) + offset;
        P q = spoke(a, 12.2f + .68f * r.f());
        V3 hue = mix(coral, gold, r.f()) * bright;
        silk(p, q, .106f, hue * (.06f + .83f * sq(r.f())));
        dotlight(p, .32f, gold * (.15f * bright));
        dotlight(q, .26f, coral * .172f);
        dotlight(mix(p, q, .21f * r.f()), .14f, BYEL * bright);
    }
    auto crescent = [&](float t) {
        float a = 2.7f + 2 * t;
        return center + offset + pt(6.21f * dx * cosf(a), 6.33f * sinf(a));
    };
    stroke(crescent, BBLU, .48f, 34, .23f);
    // The pilot light below is reflected in the pupil, a colder moon
    // above it. A barely lit curved upper eyelid catches the sky.
    gem(center + offset + pt(-4 * dx, 2), .95f, FG * 6, .49f);
    dotlight(center + offset + pt(-2 * dx, 3.35f), .51f, BYEL * 3);
    gem(center + pt(-1, -3), .67f, BBLU * 2.1f);
    auto lid = [&](float t) { return spoke(3.04f + 3.4f * t, 15 - sinf(t * PI)); };
    stroke(lid, ORANGE, .31f, 82, .94f);
    for (int i = 0; i < 4; ++i) {
        auto lower = [&](float t) { return spoke(.05f + t * 2.8f, 14.2f + i * .81f + 1 * sinf(PI * t)); };
        stroke(lower, gold, .13f, 59, .72f);
    }
}
static void head() {
    // Ruffed crown and long swept ear tufts.
    dab(face(8, -1), 85, 67, iris * .017f, 1.43f);
    Veil hood = {{{480, 114},
                  {490, 87},
                  {516, 66},
                  {555, 55},
                  {599, 62},
                  {629, 91},
                  {639, 125},
                  {631, 155},
                  {604, 180}},
                 {{495, 154},
                  {511, 176},
                  {533, 189},
                  {556, 194},
                  {582, 192},
                  {607, 181},
                  {624, 164},
                  {616, 170},
                  {604, 180}},
                 gold,
                 coral,
                 .06f};
    weave(hood, 420, 233, 1.27f, 702);
    rim(Path{{488, 94}, {513, 77}, {531, 66}, {562, 59}, {588, 61}, {611, 67}}, pearl, .39f, 2.3f);
    rim(Path{{523, 183}, {553, 191}, {592, 186}, {621, 166}, {636, 136}, {628, 95}}, gold, .33f, 1.42f);
    Rng rng{88273};
    for (int i = 0; i < 166; ++i) {
        float t = rng.f();
        auto facePlume = [&](float u) {
            P p = hood.near(.088f + .65f * t), q = hood.far(.042f + .57f * t);
            return mix(p, q, u) + pt((t - .45f) * 45 * sinf(u * PI), 3 * sinf(7 * u + t * 7) * sinf(PI * u));
        };
        stroke(facePlume, mix(pearl, gold, t), .098f, 92, .67f);
        for (int j = 0; j < 4; ++j)
            dotlight(facePlume(rng.f()), .14f + .18f * rng.f(), pearl * (rng.f() * 4));
    }
    for (int i = 0; i < 2; ++i) {
        Veil tuft = i ? Veil{{{570, 87}, {593, 64}, {608, 45}, {616, 22}},
                             {{608, 102}, {616, 78}, {619, 52}, {616, 22}},
                             pearl,
                             ORANGE,
                             -.17f}
                      : Veil{{{488, 108}, {480, 89}, {473, 62}, {471, 33}},
                             {{511, 93}, {500, 79}, {481, 58}, {471, 33}},
                             ORANGE,
                             pearl,
                             -.13f};
        dab(tuft(.43f, .54f), 15, 18, BG * .34f, 1.62f);
        weave(tuft, 158, 118, 1.86f, 1170 + i);
        rim(tuft.near, pearl);
        rim(tuft.far, gold);
        Rng r{hsh(i + 323)};
        for (int j = 0; j < 22; ++j) {
            float u = r.f();
            P p = tuft(0, u), q = tuft(.64f + .35f * r.f(), u) + pt(8 * dust(r), -7 * r.f());
            feather(p, q, 2, i ? 7 : -4, gold, coral, 221 + j, .57f);
        }
    }
    // The chin drifts into the fine feathers of the throat.
    Veil chin = {{{491, 138}, {505, 159}, {537, 172}, {577, 167}, {611, 143}},
                 {{490, 139}, {504, 171}, {535, 189}, {588, 178}, {621, 133}},
                 pearl,
                 ORANGE,
                 -.25f};
    weave(chin, 133, 162, 1.46f, 933);
    rim(chin.far, BYEL, .29f, 2.02f);
    eye(-1);
    eye(1);
    // White arcs above the eyes rise in two levels to the tufts.
    Veil browR = {{{535, 108}, {547, 88}, {565, 78}, {592, 65}, {615, 32}},
                  {{542, 121}, {553, 101}, {581, 91}, {599, 83}, {615, 32}},
                  pearl,
                  gold,
                  .09f};
    Veil browL = {{{536, 108}, {522, 95}, {501, 84}, {485, 68}, {472, 41}},
                  {{535, 125}, {523, 111}, {503, 106}, {486, 91}, {472, 41}},
                  pearl,
                  gold,
                  -.09f};
    for (const Veil &brow : {browL, browR}) {
        weave(brow, 125, 127, 1.32f, 701);
        rim(brow.far, FG, .28f, 1.61f);
    }
    // Small hooked bill seen from below.
    P center = face(-4, 19);
    dab(center, 12, 19, BG * .29f, 1.41f);
    Veil bill = {{{537, 128}, {533, 138}, {531, 145}, {531, 156}, {535, 166}},
                 {{541, 130}, {547, 138}, {549, 145}, {544, 154}, {535, 166}},
                 gold,
                 coral,
                 .28f};
    weave(bill, 74, 103, .82f, 8922);
    rim(bill.near, FG, .39f, 2.37f);
    rim(bill.far, ORANGE, .3f, 1.53f);
}
} // namespace sentinel
