// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
// Long exposures along individual currents. Pulses of light accelerate
// as the crest rolls over and break free at the end of each line.
static void ribbon(const Path &rail, V3 tint, float spread, float intensity, int seed, int count) {
    Rng r{unsigned(seed)};
    for (int i = 0; i < count; i++) {
        float o = dust(r), f = 6.28f * r.f(), g = dust(r);
        float value = intensity * (.05f + sq(sq(r.f())));
        float peak = r.f(), frequency = 5 + 8 * r.f();
        float sigma = .08f + .44f * sq(r.f());
        V3 c = mix(tint, ice, r.f() * .41f);
        float s = r.f() * .33f, e = .72f + .28f * r.f();
        if (i < 2) {
            value = intensity * 1.75f;
            s = 0;
            e = 1;
        }
        P prev{};
        for (int j = 0; j <= 360; j++) {
            float t = j / 360.f, u = mixf(s, e, t);
            P x = rail(u);
            P d = norm(rail(u + .001f) - rail(u - .001f));
            P n = pt(-d.y, d.x);
            float off = spread * (o * (.87f + .62f * sinf(7 * u + f)) + g * .62f * cosf(u * frequency + f));
            x += n * (off + .77f * (fbm2(26 * u, f, 3) - .5f));
            float m = value * (.67f + .66f * n2(u * 26, f)) * sm(0, .19f, t) * sm(1, .82f, t) *
                      (.15f + 1.21f * gauss((u - peak) * 5));
            if (j)
                silk(prev, x, sigma, c * m);
            if (r.f() < .065f) {
                float r1 = r.f();
                P p = x + n * (spread * dust(r) * .39f);
                if (r1 > .968f && m > .24f)
                    gem(p, .65f, c * (m * 5), 1.33f);
                else
                    dotlight(p, .16f + .74f * sq(r1), c * (m * 2.23f));
            }
            prev = x;
        }
    }
}
// Small trains of packages separate in the shear. Each one has the
// heading of its own flight path and leaves a short, fading wake.
static void dispatch(const Path &path, int n, float size, int seed, V3 dye) {
    Rng r{unsigned(seed)};
    for (int j = 0; j < n; j++) {
        float t = (j + .76f * r.f()) / n;
        P mid = path(t);
        P d = norm(path(t + .002f) - path(t - .002f));
        P off = pt(d.y, -d.x) * (dust(r) * size);
        float k = (.38f + .95f * sq(r.f())) * size;
        float power = .32f + 1.47f * r.f();
        V3 col = r.f() > .17f ? mix(dye, ice, .24f * r.f()) : amber;
        P last = mid + off;
        for (int i = 1; i <= 20; i++) {
            P next = path(t - i * .0047f) + off;
            silk(last, next, .23f, col * (power * .6f * sq(1 - i * .05f)));
            last = next;
        }
        dotlight(mid + off, .83f * k, col * (.058f * power));
        cargo(mid + off, k, atan2f(d.y, d.x) + .32f * dust(r), col, .92f, power, r);
        if (j % 5 == 0)
            gem(mid + off + d * (.57f * k), .53f, col * 4.1f, 1.2f);
    }
}
static void pulses() {
    dispatch({{497, 452}, {297, 393}, {228, 310}, {241, 225}, {338, 151}}, 24, 10, 446, jade);
    dispatch({{418, 406}, {333, 345}, {317, 250}, {389, 163}, {507, 114}, {644, 138}}, 36, 7, 182, sea);
    dispatch({{286, 406}, {170, 361}, {134, 294}, {176, 207}, {218, 189}}, 22, 8, 32, jade);
    dispatch({{30, 382}, {64, 312}, {48, 244}, {97, 173}, {172, 153}}, 16, 10, 204, sea);
    dispatch({{376, 236}, {424, 150}, {537, 99}, {649, 137}, {701, 208}}, 23, 8, 109, jade);
    dispatch({{512, 134}, {601, 141}, {661, 189}, {697, 257}}, 16, 6, 10, lime);
    V3 pearl = mix(ice, lime, .54f);
    ribbon({{866, 504},
            {604, 484},
            {396, 420},
            {286, 337},
            {262, 252},
            {321, 153},
            {470, 89},
            {590, 95},
            {675, 139}},
           jade, 13, 1.04f, 442, 28);
    ribbon({{746, 430},
            {543, 413},
            {430, 370},
            {384, 316},
            {389, 248},
            {461, 180},
            {585, 150},
            {672, 197},
            {696, 245}},
           pearl, 9, 1.39f, 185, 19);
    ribbon({{664, 436}, {508, 421}, {362, 363}, {321, 295}, {367, 207}, {441, 175}}, jade, 14, .85f, 385, 17);
    ribbon({{453, 437}, {364, 397}, {302, 323}, {287, 256}, {313, 215}}, amber, 8, .68f, 922, 13);
    ribbon({{558, 463}, {321, 398}, {190, 293}, {211, 199}, {294, 146}, {403, 138}}, sea, 13, 1.45f, 728, 24);
    ribbon({{484, 495}, {230, 421}, {102, 343}, {70, 268}, {124, 200}, {238, 180}, {295, 210}}, lime, 9,
           1.19f, 304, 29);
    ribbon({{391, 464}, {174, 396}, {74, 343}, {6, 272}, {70, 212}}, sea, 7, 1.9f, 182, 23);
    ribbon({{-79, 299}, {22, 204}, {153, 172}, {237, 146}, {327, 105}, {432, 93}}, pearl, 7, 1.69f, 213, 29);
    ribbon({{187, 188}, {326, 137}, {427, 76}, {517, 65}, {631, 94}, {696, 161}, {699, 217}, {672, 246}},
           jade, 10, 1.37f, 32, 37);
    ribbon({{329, 154}, {439, 116}, {551, 101}, {638, 138}, {679, 186}, {667, 228}}, pearl, 9, 1.2f, 244, 18);
    ribbon({{552, 145}, {616, 139}, {671, 170}, {687, 210}, {673, 246}, {657, 259}}, amber, 5, 1.5f, 110, 17);
    ribbon({{567, 95}, {679, 124}, {728, 175}, {743, 224}, {731, 243}}, pearl, 5, .96f, 527, 12);
}
} // namespace tide
