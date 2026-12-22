// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/packages.h"
#include "tide/alpine.h"

namespace alpine {
// Shingles and taller slabs of wet slate on the banks. Local coordinates
// follow the tilt of the cleavage. Separate the sky and river reflections.
static void crag(P centre, float width, float height, float slope, float seed) {
    int left = std::max(0, int((centre.x - width * 1.65f) * scale));
    int top = std::max(0, int((centre.y - height * 1.43f) * scale));
    int right = std::min(plate.w, int((centre.x + width * 1.65f) * scale));
    int bottom = std::min(plate.h, int((centre.y + height * .31f) * scale));
    float side = centre.x < 460 ? 1 : -1;
    for (int j = top; j < bottom; j++)
        for (int i = left; i < right; i++) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            float a = fbm2(x * .087f + seed, y * .061f, 4) - .5f;
            float b = fbm2(x * .23f + a, y * .16f - 2 * a + seed, 4) - .5f;
            float u = (x - centre.x) / width + .126f * a + .061f * b;
            float v = (centre.y - y) / height + .16f * b + .16f * a;
            float z = u + slope * v;
            float r = fabsf(z);
            float grain = fbm2(x * .37f + seed, y * .91f + .4f * a, 4) - .5f;
            float edge = 1 - fmaxf(r + .09f * v, v - .24f * z);
            float rounded = 1 - sqrtf(.79f * sq(r) + 2.07f * sq(v - .49f));
            edge = fminf(edge, rounded + .049f * grain);
            float cap = 1.39f - r * .95f - v;
            if (edge < 0 || cap < 0 || v < -.11f)
                continue;
            float tint = fbm2(2 * z + seed, 1.5f * v + 1.42f * a, 4) + .33f * grain;
            float seam = sm(.31f, .57f, n2(3.21f * z + seed, 11 * v + 1.3f * b));
            float occlusion = sm(.15f, .77f, v);
            float lit = sm(.06f, .82f, side * z + tint - .44f);
            float upward = sm(.78f, .86f, v - .24f * z + .16f * a);
            float wet = sm(.31f, .77f, tint + .17f * b + .26f * a);
            V3 c = ink * (.33f + .82f * wet) +
                   sea * ((.022f + .12f * wet) * lit * (.45f - seam * .34f + .51f * tint));
            c += mix(lilac, gold, .45f) * (upward * (.025f + .22f * sq(wet)));
            c += jade * ((.03f + lit * .19f) * sm(.27f, .041f, cap) * wet);
            c *= (.36f + .64f * occlusion) * (.89f + .61f * grain);
            c += ice * ((.013f + .28f * wet) * sm(.056f, 0, edge) * (.17f + .74f * lit));
            c += sea * (sm(.56f, .19f, v) * .021f * wet * lit);
            auto &p = plate.p[j * plate.w + i];
            p = mix(p, c, sm(.043f, .49f, v - .045f * u + .14f * grain) * sm(0, .054f, edge));
        }
}
static void talus(P a, P b, float radius, int count, int seed) {
    Rng g{uint32_t(seed)};
    for (int i = 0; i < count; i++) {
        float t = (i + g.f()) / count;
        float w = (.098f + .84f * sq(g.f())) * radius;
        float h = .34f + 1.15f * g.f();
        crag(mix(a, b, t) + pt(dust(g), dust(g)) * (.27f * radius), w, w * h, .34f * dust(g), g.f() * 313);
    }
}
// Successive pine-covered ledges. Place each trunk before its ledge
// so the roots and the lower boughs disappear among the outcrops.
static void hillside(const Path &path, int count, float size, int seed, bool amberLight) {
    Rng g{uint32_t(seed)};
    V3 side = amberLight ? gold : sea;
    for (int i = 0; i < count; i++) {
        float t = (i + g.f()) / count;
        P base = path(t);
        float h = (.17f + .98f * sq(g.f())) * size;
        spruce(g, base, h, ink * (.22f + .19f * g.f()), side * (.022f + .058f * g.f()));
    }
    int n = 2 * count;
    for (int i = 0; i < n; i++) {
        float t = g.f();
        P o = path(t);
        float r = size * (.057f + .32f * sq(g.f()));
        float ang = .17f * dust(g);
        float h = .69f + g.f();
        crag(o + pt(0, r * h * .49f), r, r * h, ang, seed + t * 59);
    }
}
// A flight of swifts in the updraught.
static void swifts() {
    Rng g{54167};
    for (int i = 0; i < 13; i++) {
        float t = i / 12.f;
        P p = pt(407 + 96 * t + 4 * dust(g), 116 - 16 * t + 16 * dust(g));
        float size = 1.31f + 2.89f * sq(g.f());
        float angle = .31f * dust(g);
        float lift = .52f * dust(g);
        V3 colour = mix(ink, sun, .051f + .29f * t);
        stroke(p, p + pt(.06f, .16f) * size, .071f * size, .04f * size, colour);
        for (int s : {-1, 1}) {
            P elbow = p + pt(s * .39f, angle * s * .51f - .22f - lift * .46f) * size;
            P tip = p + pt(s, angle * s - .34f - lift) * size;
            stroke(p, elbow, .074f * size, .068f * size, colour);
            stroke(elbow, tip, .071f * size, .019f, colour);
        }
    }
}
struct Stream {
    Path path; // abscissa, elevation and half-width of each bend
    int seed;
    V3 hue;
    bool main = false;
    float amplitude(float t) const { return main ? .93f - .76f * sm(.18f, .79f, t) : .47f; }
    float range(float t) const { return main ? 1.52f + 12 * t * t * t : 1.21f + 2 * t; }
    P water(float t, float a) const {
        P p = path(t);
        float eddy = fbm2(a * 4 + seed, t * 6, 4) - .5f;
        float swell = fbm2(a * 11 + eddy * 6, t * 14 + seed, 4) - .5f;
        float shift = main ? (.19f + .58f * sm(.17f, .74f, t)) : .43f;
        float r = (eddy + .27f * swell) * p.z;
        float x = p.x + a * p.z + r * (main ? .084f : .31f);
        float y = p.y + (main ? shift * (eddy * 48 + swell * 19) : eddy * p.z * .64f);
        if (main)
            y += shift * (7 * sinf(t * 22 + a * 7) + 5 * sinf(t * 13 - a * 8));
        return pt(x, y);
    }
    V3 colour(float a, float t) const {
        float blend = .5f + .4f * sinf(8 * a + 3 * t) + .1f * sinf(27 * a - 5 * t);
        return mix(hue, sea, blend * (main ? .95f : .43f));
    }
    V3 fluid(float a, float t) const {
        float pace = main ? 1 : .39f;
        float seedA = seed + a * pace;
        float n = fbm2(seedA * 11, t * 9, 5) - .5f;
        float m = fbm2(seedA * 41 + n * 2, t * 13, 5) - .5f;
        float u = (a + .064f * n + .023f * m) * pace;
        float ripple = fbm2(86 * u + seed, t * 28, 6);
        float lobe = fbm2(16 * u, t * 8 + seed, 5);
        float f = fbm2(124 * u + 7 * ripple, t * 149 + 3 * lobe, 5);
        float sheen = sm(.48f, .82f, ripple + .37f * (f - .5f));
        float dense = sq(sm(.31f, .81f, lobe));
        float filament = sm(.45f, .87f, f + .2f * ripple);
        V3 c = colour(a, t);
        float power = .041f + .38f * sq(ripple) + dense * (.65f + .56f * filament) + .29f * sheen;
        V3 rapids = mix(c, ice, .52f) * ((.12f + dense) * (.34f + sheen) * filament * 2.46f);
        return (c * power + rapids) * amplitude(t);
    }
    struct Particle {
        P p;
        float t, a;
    };
    void project(Particle a, Particle b, Particle c) const {
        P d = b.p - a.p, e = c.p - a.p;
        float det = d.x * e.y - d.y * e.x;
        if (fabsf(det) < .00001f)
            return;
        int lo = std::max(0, int(scale * std::min({a.p.x, b.p.x, c.p.x})));
        int hi = std::min(plate.w - 1, int(scale * std::max({a.p.x, b.p.x, c.p.x})));
        int top = std::max(0, int(scale * std::min({a.p.y, b.p.y, c.p.y})));
        int bot = std::min(plate.h - 1, int(scale * std::max({a.p.y, b.p.y, c.p.y})));
        for (int j = top; j <= bot; j++)
            for (int i = lo; i <= hi; i++) {
                float x = (i + .5f) / scale - a.p.x, y = (j + .5f) / scale - a.p.y;
                float u = (x * e.y - y * e.x) / det, v = (d.x * y - d.y * x) / det;
                if (u < 0 || v < 0 || u + v > 1)
                    continue;
                float t = a.t + (b.t - a.t) * u + (c.t - a.t) * v;
                float side = a.a + (b.a - a.a) * u + (c.a - a.a) * v;
                float alpha = sm(1, .73f, fabsf(side)) * sm(0, .073f, t) * (main ? 1 : sm(1, .81f, t));
                auto &pixel = plate.p[j * plate.w + i];
                pixel = mix(pixel, ink + fluid(side, t) + pixel * (main ? .11f : .57f), alpha);
            }
    }
    void flood() const {
        int size = main ? 570 : 84, count = main ? 470 : 165;
        std::vector<Particle> old(size + 1), row(size + 1);
        for (int j = 0; j <= count; j++) {
            float t = float(j) / count;
            for (int i = 0; i <= size; i++) {
                float a = i * 2.f / size - 1;
                row[i] = {water(t, a), t, a};
                if (i && j) {
                    project(old[i - 1], old[i], row[i - 1]);
                    project(row[i - 1], old[i], row[i]);
                }
            }
            std::swap(row, old);
        }
    }
    void traces() const {
        Rng g{uint32_t(seed + 751)};
        int runs = main ? 401 : 44;
        for (int i = 0; i < runs; i++) {
            float a = 2 * g.f() - 1;
            float begin = g.f() * (main ? .87f : .62f);
            float end = std::min(1.f, begin + (main ? .07f : .28f) + .34f * g.f());
            V3 light = colour(a, begin);
            if (g.f() < .08f)
                light = gold;
            else if (g.f() < .14f)
                light = lime;
            else
                light = mix(light, ice, g.f() * .4f);
            float pulse = g.f() * 75, strength = (.08f + sq(sq(g.f())) * 1.41f) * (main ? 1.52f : 1);
            int lines = 1 + int(g.f() * 5);
            for (int k = 0; k < lines; k++) {
                float side = a + (main ? .01f : .069f) * dust(g),
                      width = .067f + sq(g.f()) * (main ? .39f : .16f);
                P last{};
                for (int j = 0; j < 124; j++) {
                    float u = j / 123.f, t = mixf(begin, end, u);
                    float n = n2(pulse, 5 * u) - .5f;
                    P p = water(t, side + n * (main ? .019f : .096f));
                    float w = sm(0, .26f, u) * sm(1, .84f, u);
                    V3 col = light * (strength * w * (.7f + n) * (main ? .76f : 1));
                    if (j)
                        silk(last, p, width, col);
                    if (g.f() < .053f) {
                        P q = p + pt(dust(g), dust(g)) * 2.35f;
                        dotlight(q, .124f + .69f * sq(g.f()), col * 3.74f);
                    }
                    last = p;
                }
            }
        }
    }
    void freight() const {
        Rng g{uint32_t(2828 + seed)};
        int n = main ? 6270 : 323;
        for (int i = 0; i < n; i++) {
            float t = g.f(), a = 2 * g.f() - 1;
            P p = water(t, a);
            float f = g.f();
            float r = (.29f + 1.15f * sq(f) * f) * range(t);
            float power = (.078f + sq(g.f()) * 1.94f) * (.42f + amplitude(t));
            V3 light = colour(a, t);
            if (g.f() < .14f)
                light = lime;
            if (g.f() < .12f)
                light = mix(sun, amber, g.f());
            p += pt(.31f * dust(g), -.89f * sq(g.f())) * r;
            if (r < 1)
                dotlight(p, r * .49f, light * power * 1.51f);
            else
                cargo(p, r, dust(g) * .58f, light, .74f + .25f * g.f(), power, g);
        }
    }
    void draw() const {
        // Subsurface light in the mist facing each cascade.
        for (int i = 1; i <= 80; i++) {
            float t = i / 81.f;
            P p = path(t);
            float strength = (.77f + n2(t * 14, seed)) * sm(0, .11f, t) * sm(1, .64f, t);
            float r = fminf(47, 4 + p.z * 1.68f);
            if (!main) {
                dotlight(pt(p.x, p.y), r, hue * (.0084f * strength));
                dotlight(pt(p.x, p.y), r * .53f, hue * (.0091f * strength));
            }
        }
        flood();
        traces();
        freight();
        if (!main) {
            P p = water(.044f, 0);
            gem(p, .79f, hue * 8, 1.49f);
            dotlight(water(.84f, 0), 14, hue * .11f);
        }
    }
};

// Each plume leaves a short, frothy ridge and breaks into droplets in flight.
static void plume(const Path &bank, int quantity, V3 inkling, float force, int seed) {
    Rng g{uint32_t(seed)};
    for (int i = 0; i < quantity; i++) {
        float a = g.f();
        P takeoff = bank(a) + pt(dust(g), dust(g)) * (.096f * force);
        float f = fbm2(a * 9, seed * .19f, 4);
        float speed = (.31f + f) * force;
        float w = (.34f + g.f()) * speed;
        float h = (.34f + sq(g.f()) * 1.58f) * speed;
        V3 dye = mix(inkling, ice, g.f() * .76f);
        if (g.f() < .16f)
            dye = mix(amber, ice, g.f());
        float k = (.12f + 1.71f * sq(g.f())) * (.29f + f);
        dotlight(takeoff, speed * .37f, dye * (.028f * k));
        float angle = 1.6f * dust(g);
        for (int q = 0; q < 3; q++) {
            P prev = takeoff;
            float lateral = angle + .16f * dust(g);
            float drag = .44f + .53f * g.f();
            float blur = .3f + 1.08f * g.f();
            float seedA = g.f() * 100;
            for (int j = 0; j < 47; j++) {
                float t = (j + .51f * g.f()) / 47;
                float u = t * drag;
                float n = n2(seedA, 5 * u) - .5f;
                float shift = u * w + .27f * w * n;
                P p = takeoff + pt(lateral * shift, h * (2.87f * u - 1.96f) * u + .15f * h * n);
                float light = k * sm(1, .13f, t) * (.74f + .61f * n);
                if (q == 0 && i % 2 == 0 && j)
                    silk(prev, p, .127f, dye * (light * .83f));
                prev = p;
                P drop = p + pt(dust(g), dust(g)) * (1.25f + (.061f + .22f * t) * w);
                float z = g.f(), size = blur * sq(g.f()) + .066f;
                if (z > .996f)
                    gem(drop, .45f, dye * (7 * light), 1.1f);
                else if (z < .013f)
                    cargo(drop, (.82f + .09f * h) * (.25f + g.f()), 3 * t, dye, .89f, light, g);
                else if (z > .18f)
                    dotlight(drop, size * .67f, dye * (light * 2.48f));
            }
        }
    }
}

// Step the landings back into the cliff. Guy ropes disappear into
// the rock upslope, and the lower lip hides the ends of the main posts.
static void crossing(P a, P b, float dip, float width, int count) {
    for (P p : {a, b}) {
        float direction = p.x < 480 ? -1 : 1;
        P bank = p + pt(direction * 18, 1) * width;
        if (width > 1) {
            crag(bank + pt(0, 43) * width, 25 * width, 46 * width, .1f * direction, 67 + p.x);
            crag(p + pt(direction * 2, 32) * width, 15 * width, 32 * width, .28f * direction, 41 + p.y);
        }
        for (int s : {-1, 1}) {
            P cap = p + pt(s * 3, -22) * width;
            P tie = p + pt(direction * (13 + 2 * s), 2.6f) * width;
            stroke(cap, tie, .51f * width, .52f * width, ink * .55f);
            silk(cap, tie, .12f * width, gold * .54f);
        }
    }
    bridge(a, b, dip, width, count);
    for (P p : {a, b}) {
        float direction = p.x < 480 ? -1 : 1;
        P low = p + pt(direction * 4, 7) * width;
        for (int j = 0; j < 4; j++) {
            P q = low - pt(0, j * 1.57f) * width;
            P u = q + pt(direction * 13, 0) * width, v = q - pt(direction * (4 + j), 0) * width;
            stroke(u, v, 1.32f * width, 1.26f * width, ink + gold * (.018f + .014f * (j % 2)));
            silk(u - pt(0, width), v - pt(0, width), .25f * width, gold * (j == 3 ? .72f : .12f));
        }
        crag(p + pt(direction * 4, 25) * width, 12 * width, 19 * width, -.07f, 32 + p.y);
        talus(p + pt(direction * 19, 12) * width, p + pt(-direction * 6, 16) * width, width * 9, 22,
              int(p.x));
        dotlight(p, 13 * width, gold * .045f);
    }
}
static void rush() {
    Stream{{{316, 98, 1},
            {328, 112, 6},
            {331, 149, 9},
            {352, 169, 9},
            {370, 209, 14},
            {429, 246, 26},
            {459, 267, 31}},
           222,
           sea}
        .draw();
    Stream{{{390, 170, 1}, {406, 183, 5}, {413, 210, 6}, {455, 227, 19}, {470, 259, 29}}, 173, lime}.draw();
    Stream{{{570, 194, 2}, {566, 205, 9}, {542, 219, 13}, {509, 225, 18}, {474, 254, 23}}, 261, jade}.draw();
    Stream{{{643, 121, 2},
            {632, 141, 6},
            {628, 175, 9},
            {608, 193, 9},
            {602, 216, 14},
            {548, 253, 24},
            {483, 267, 31}},
           247,
           sea}
        .draw();
    // Bare ledges projecting out of the two canyon walls. Run their
    // profile down beneath the confluence before laying in the light.
    Range spurs{{{230, 610}, {251, 236}, {269, 189}, {289, 196}, {298, 210}, {309, 210},
                 {313, 222}, {321, 224}, {330, 243}, {364, 259}, {382, 276}, {393, 592},
                 {514, 609}, {550, 287}, {582, 266}, {619, 249}, {631, 215}, {649, 213},
                 {664, 203}, {682, 202}, {701, 187}, {726, 194}, {763, 280}, {804, 625}},
                46,
                .39f};
    spurs.lay(4, 1.11f, 0);
    Rng forest{337};
    for (int i = 0; i < 312; i++) {
        float x = i % 2 ? 264 + 82 * forest.f() : 606 + 128 * forest.f();
        if (fabsf(x - 301) < 5 || fabsf(x - 679) < 5)
            continue;
        float h = 2 + 10 * sq(forest.f());
        spruce(forest, pt(x, spurs.crest(x) + 1.4f), h, ink * .51f, gold * .091f);
    }
    // Shade the entire buttress before the tributaries. Spray then
    // catches the lower courses along with the rest of the hillside.
    for (float x : {301.f, 679.f}) {
        float dir = x < 480 ? -1 : 1;
        P top = pt(x, spurs.crest(x));
        crag(top + pt(3 * dir, 93), 17, 94, -.12f * dir, 336 + x);
        crag(top + pt(-5 * dir, 78), 9, 71, -.33f * dir, 89 + x);
        crag(top + pt(12 * dir, 74), 13, 77, .18f * dir, 156 + x);
        talus(top + pt(-5 * dir, 12), top + pt(-16 * dir, 63), 9, 46, int(x + 5));
        dotlight(top + pt(0, 22), 26, gold * .025f);
    }
    Stream{{{720, 164, 2},
            {710, 185, 6},
            {704, 221, 9},
            {661, 241, 11},
            {642, 274, 12},
            {551, 294, 23},
            {467, 298, 26}},
           194,
           lime}
        .draw();

    Stream{{{236, 145, 2},
            {248, 156, 8},
            {254, 189, 15},
            {263, 219, 14},
            {279, 228, 17},
            {283, 262, 19},
            {328, 292, 42},
            {404, 301, 47}},
           158,
           jade}
        .draw();
    Stream{{{190, 189, 2},
            {204, 201, 10},
            {207, 238, 11},
            {211, 261, 16},
            {242, 279, 17},
            {247, 303, 29},
            {273, 320, 31},
            {356, 347, 54}},
           196,
           sea}
        .draw();
    Stream{{{797, 178, 2},
            {781, 190, 15},
            {774, 236, 17},
            {761, 265, 19},
            {715, 277, 19},
            {692, 313, 33},
            {656, 347, 35},
            {564, 376, 44}},
           641,
           jade}
        .draw();
    Stream{{{853, 221, 1},
            {841, 236, 6},
            {831, 265, 9},
            {804, 276, 11},
            {786, 316, 16},
            {704, 351, 29},
            {613, 376, 39}},
           519,
           lime}
        .draw();

    plume({{249, 208}, {258, 218}, {272, 224}, {284, 235}}, 38, jade, 12, 881);
    plume({{647, 260}, {665, 243}, {694, 231}}, 25, lime, 9, 322);
    plume({{741, 276}, {759, 268}, {771, 259}}, 31, jade, 12, 487);
    plume({{789, 300}, {801, 277}, {818, 274}}, 23, lime, 8, 512);
    Stream river{{{489, 217, 27},
                  {463, 246, 87},
                  {365, 276, 151},
                  {348, 307, 193},
                  {463, 335, 259},
                  {551, 363, 285},
                  {579, 397, 311},
                  {509, 443, 376},
                  {386, 504, 512},
                  {253, 598, 636}},
                 741,
                 jade,
                 true};
    river.draw();
    crossing({301, spurs.crest(301) + 1.2f}, {679, spurs.crest(679) + 1.2f}, 33, .56f, 159);
    talus({151, 303}, {221, 315}, 23, 41, 23);
    talus({222, 317}, {302, 349}, 22, 35, 296);
    plume({{666, 310}, {700, 319}, {744, 342}, {801, 374}}, 66, jade, 24, 386);
    plume({{441, 255}, {481, 248}, {539, 254}}, 99, jade, 17, 513);
    plume({{499, 274}, {548, 288}, {617, 295}}, 64, sea, 16, 827);
    plume({{614, 282}, {642, 278}, {664, 273}}, 42, lime, 18, 919);
    plume({{191, 291}, {229, 282}, {254, 289}}, 74, sea, 21, 603);
    plume({{188, 322}, {247, 323}, {302, 344}}, 93, jade, 26, 293);
    plume({{250, 267}, {283, 258}, {320, 272}, {344, 299}}, 96, jade, 23, 515);
    plume({{303, 299}, {348, 277}, {406, 277}, {456, 294}}, 135, sea, 27, 392);
    plume({{727, 307}, {676, 330}, {642, 349}, {613, 358}}, 83, jade, 34, 966);
    plume({{334, 358}, {418, 365}, {481, 352}, {548, 334}, {592, 347}}, 157, jade, 52, 383);
    plume({{588, 393}, {657, 366}, {711, 361}, {771, 379}}, 162, sea, 49, 299);
    plume({{383, 464}, {438, 451}, {486, 423}, {537, 389}, {575, 394}}, 118, sea, 57, 148);
}
static void trail(const Path &route, V3 hue, float energy, int seed) {
    Rng g{uint32_t(seed)};
    for (int i = 0; i < 39; i++) {
        float a = 11 * dust(g);
        float phase = 7 * g.f();
        float start = .54f * g.f(), end = .67f + .32f * g.f();
        float width = .08f + .39f * sq(g.f());
        float power = (.09f + 1.44f * sq(g.f())) * energy;
        float peak = g.f();
        V3 light = mix(hue, ice, .27f * g.f());
        P last{};
        for (int j = 0; j <= 248; j++) {
            float t = j / 248.f, u = mixf(start, end, t);
            P q = route(u);
            P d = norm(route(u + .001f) - route(u - .001f));
            float push = a * (1 + .53f * cosf(phase + 9 * u));
            q += pt(d.y, -d.x) * (push + 8 * (fbm2(u * 9, phase, 4) - .5f));
            float pulse = .38f + .57f * gauss((peak - u) / .16f);
            V3 c = light * (power * sm(0, .24f, t) * sm(1, .82f, t) * pulse);
            if (j)
                silk(last, q, width, c);
            if (g.f() < .124f)
                dotlight(q + pt(dust(g), dust(g)) * .81f, .2f + .64f * g.f(), c * (1 + g.f()));
            last = q;
        }
    }
}
static void near() {
    Range shoulder{{{0, -50},   {36, 19},   {84, 95},   {114, 114}, {133, 110}, {144, 123}, {149, 173},
                    {166, 286}, {204, 319}, {230, 356}, {255, 390}, {265, 440}, {276, 554}, {824, 629},
                    {847, 415}, {850, 351}, {861, 309}, {867, 156}, {891, 109}, {927, 74},  {968, 27}},
                   116};
    shoulder.lay(4, .63f, 336);
    crossing({120, 116}, {880, 170}, 55, 1.27f, 211);
    hillside({{0, 249}, {66, 233}, {118, 209}, {154, 253}}, 89, 82, 617, true);
    hillside({{0, 313}, {93, 306}, {159, 323}, {201, 362}}, 92, 69, 711, false);
    hillside({{927, 214}, {911, 200}, {871, 217}}, 44, 51, 228, true);
    hillside({{0, 404}, {77, 385}, {159, 412}, {209, 419}, {244, 470}}, 87, 104, 192, false);
    hillside({{0, 523}, {88, 492}, {183, 546}}, 44, 131, 604, false);
    hillside({{962, 391}, {911, 327}, {868, 351}}, 62, 101, 80, false);
    hillside({{971, 514}, {913, 436}, {868, 474}}, 40, 121, 382, false);
    talus({151, 330}, {263, 379}, 49, 35, 31);
    talus({200, 364}, {343, 381}, 31, 66, 11);
    talus({238, 382}, {271, 487}, 34, 46, 346);
    talus({254, 470}, {262, 543}, 54, 27, 97);
    talus({886, 330}, {827, 435}, 49, 36, 853);
    talus({856, 434}, {821, 533}, 34, 29, 94);
    // Long trains entering the foreground from successive bends.
    trail({{313, 312}, {428, 336}, {518, 358}, {550, 379}, {535, 417}, {414, 468}, {261, 552}}, jade, 1.7f,
          114);
    trail({{387, 263}, {317, 287}, {352, 311}, {503, 325}, {680, 368}, {709, 403}, {679, 463}, {543, 571}},
          sea, 1.32f, 141);
    trail({{284, 321}, {347, 352}, {431, 379}, {438, 421}, {399, 461}, {335, 553}}, lime, 1.16f, 567);
    trail({{461, 289}, {532, 321}, {679, 346}, {774, 385}, {803, 424}, {792, 479}, {718, 555}}, jade, 1.23f,
          789);
    trail({{448, 316}, {524, 336}, {595, 367}, {586, 417}, {509, 479}, {396, 572}}, gold, .74f, 385);
    plume({{218, 542}, {252, 466}, {269, 430}, {287, 401}, {353, 428}}, 132, jade, 48, 159);
    plume({{659, 523}, {735, 462}, {797, 430}, {833, 455}, {847, 534}}, 173, jade, 57, 489);
    auto casework = [](int x, int y, float radius, float tilt, float yaw, float pitch, V3 col, float power) {
        P p = pt(x, y);
        dotlight(p, radius * 1.23f, col * (.048f * power));
        Package crate{p, radius, .995f, power, col, x};
        crate.draw(tilt, yaw, pitch);
        dotlight(p + pt(.31f, -.51f) * radius, .31f * radius, col * .139f);
    };
    casework(390, 315, 13, .04f, .58f, .42f, amber, 2.2f);
    casework(473, 323, 22, -.16f, .31f, .44f, sea, 1.45f);
    casework(496, 293, 19, .41f, .72f, .64f, lime, 1.62f);
    casework(580, 357, 26, .31f, .56f, .53f, jade, 1.66f);
    casework(613, 325, 11, .42f, .19f, .27f, ice, 1.34f);
    casework(664, 353, 34, -.29f, .64f, .35f, amber, 1.19f);
    casework(768, 401, 26, .56f, .61f, .13f, sea, .98f);
    casework(711, 450, 43, -.33f, .61f, .35f, jade, 1.31f);
    casework(571, 422, 15, .23f, .69f, .31f, amber, 1.61f);
    casework(427, 385, 34, -.37f, .51f, .36f, sea, 1.24f);
    casework(367, 403, 36, .39f, .57f, .24f, jade, 1.16f);
    casework(301, 453, 67, -.32f, .63f, .47f, amber, 1.41f);
    casework(294, 393, 24, .54f, .57f, .63f, jade, 1.22f);
    casework(401, 522, 66, .32f, .58f, .43f, sea, 1.26f);
    casework(598, 532, 43, -.19f, .73f, .33f, jade, .87f);
    casework(803, 517, 58, -.58f, .64f, .45f, sea, .94f);
    plume({{221, 574}, {293, 495}, {327, 478}, {372, 481}}, 94, jade, 42, 611);
    plume({{497, 549}, {593, 505}, {671, 472}, {750, 484}}, 84, sea, 41, 810);
    flare(pt(304, 402), amber, .89f);
    flare(pt(702, 377), ice, .68f);
    flare(pt(384, 290), jade, .84f);
}
} // namespace alpine
static void build_scene() {
    using namespace alpine;
    set_camera({0, 0, 0}, {0, 0, 1}, plane / 540.f);
    EXPOSURE = .64f;
    VIGN = .68f;
    TOP_CALM = .53f;
    BLOOM = 1.19f;
    scale = 7;
    init(540);
    vista();
    swifts();
    rush();
    near();
}
static V3 radiance(V3 d) {
    using namespace alpine;
    float x = 480 + plane * d.x / d.z, y = 270 - plane * d.y / d.z;
    V3 c = tide::read(x, y);
    float sx = x - disc.x, sy = y - disc.y;
    float angle = atan2f(sx, fmaxf(sy, .001f));
    float mist = fbm2(x / 69, y / 26, 4);
    float shaft = sm(.25f, .81f, fbm2(21 * angle + 31, 1, 4));
    c += gold * (.146f * shaft * sm(13, 102, sy) * sm(222, 113, sy) * gauss((angle + .47f) / .94f) * mist);
    c += sun * (.18f * bell(sx / 131, sy / 81) + .13f * bell(sx / 33, sy / 46));
    c += gold * (.24f * bell(sx / 104, sy / 1.84f));
    return c;
}
