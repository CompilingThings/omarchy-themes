// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace roads {
using namespace tide;
const float sx = 214, sy = 216, level = 300, f = 530;
const V3 honey = mix(amber, sun, .24f), morning = mix(sea, jade, .48f);
const V3 saffron = mix(amber, FOREGROUND, .28f);
const V3 deep = ink + sea * .021f;

static V3 heaven(float x, float y) {
    float dx = x - sx, dy = y - sy;
    float a = fbm2(x * .004f, y * .009f, 5) - .5f;
    float b = fbm2(x * .014f + a * 2, y * .033f + a * 1.6f, 5) - .5f;
    float v = y + 14 * a + 8 * b, u = x + 6 * b;
    float d = hypotf(dx, dy);
    V3 azimuth = mix(morning * .27f, sea * .19f + plum * .037f, sm(81, 764, x));
    V3 c = mix(deep * 1.09f, azimuth, sm(-40, 175, v));
    c = mix(c, mix(honey * .45f, amber * .24f + plum * .13f, sm(315, 796, x)), sm(38, 230, v));
    c = mix(c, mix(sun, amber, .31f) * (.25f + .34f * gauss(dx / 363)), sm(151, 300, v));
    c += honey * (.56f * gauss(d / 156) + .7f * gauss(d / 77));

    // High banks of cloud with sunlit edges and long gaps between them.
    float slope = .00036f * sq(u - 289) - .10f * u;
    float m = fbm2(.0081f * u, .033f * (y + slope + 35 * a + 18 * b), 6);
    float n = fbm2(.023f * u + 2 * b, .088f * (y + slope + 14 * a + 7 * b) + m * 2, 5);
    float weather = .68f * m + .32f * n + .12f * a + .08f * b;
    float overcast = sm(.46f, .64f, weather) * sm(257, 122, y);
    V3 shadow = mix(deep * 1.31f, plum * .151f + morning * .048f, sm(52, 219, y));
    c = mix(c, shadow + sun * (.18f * gauss(d / 152)), overcast * .9f);
    c += honey * (sm(.39f, .54f, weather) * sm(.59f, .49f, weather) * (.028f + .41f * gauss(d / 242)) *
                  sm(9, 141, y));
    float fan = atan2f(dx, -dy) + .023f * b + .027f * a;
    float rays = sm(.28f, .68f, fbm2(fan * 15 + 41, 2.74f, 5)) * gauss(d / 244) * sm(5, 65, d);
    c += amber * (.119f * rays * sm(32, 174, y) * sm(2.16f, 1.21f, fabsf(fan)));
    c += saffron * (.83f * gauss(d / 51) + .67f * bell(dx / 179, dy / 1.6f));
    c += mix(saffron, amber, sm(-34, 36, dy)) * (6.4f * sm(32.85f, 32.43f, d));
    float silk = fbm2(.022f * x + a * .9f, y * .23f + 5 * a + b, 6);
    c = mix(c, sun * (.34f + gauss(d / 86)) + amber * .31f, sm(.54f, .76f, silk) * sm(160, 266, y) * .72f);

    if (y < 80)
        return c;
    for (int layer = 0; layer < 6; layer++) {
        float seed = layer * 32.71f;
        float h = fbm2(u * .008f + seed, 57 + layer, 7);
        float z = fbm2(x * .024f + seed * .6f, 89 + layer, 6);
        float m = fbm2(x * .14f, seed, 4);
        float slope =
            sm(162 + 24 * layer, -30 + 16 * layer, x) + .91f * sm(310 + 106 * layer, 574 + 124 * layer, x);
        float foot = 254 + 9 * layer;
        float ridge =
            foot - (h - .46f) * 48 - (z - .5f) * 28 - 3 * m - slope * (55 + 34 * h) + 22 * gauss(dx / 87);
        if (layer >= 3)
            ridge += 16;
        if (y < ridge)
            continue;
        float t = layer * .2f;
        float distance = sm(0, 83, y - ridge);
        float glow = gauss(dx / (171 - 11 * layer));
        float pine = fbm2((x + y * .23f) * .13f + a, (y + .2f * x) * .044f, 5);
        V3 land = mix(plum * .094f + sun * .12f + sea * .034f, deep * .82f, sm(0, 1, t));
        land += honey * (glow * (.72f - .139f * layer) * (.74f + .32f * gauss((y - ridge) / 23)));
        land += morning * ((.017f + .068f * t) * pine * pine);
        land *= .79f + .41f * pine;
        land += honey * ((.017f + .073f * glow) * distance);
        c = land;
    }
    c += honey * ((.045f + .21f * gauss(dx / 142)) * gauss((y - 294 - 9 * b) / 14));
    if (x < 180 && y > 265) {
        float houses = sm(28, 78, x) * sm(180, 104, x);
        float line = 301 - houses * (11 + 12 * n2(x * .091f, 66) + 8 * h1(int(x * .51f)));
        if (y > line)
            c = mix(c, deep + honey * (.043f + .024f * n2(x * .45f, y * .25f)), .91f);
    }
    return c;
}
static void birds(Rng &g) {
    // Silhouettes of gulls turning in the low sun.
    for (int i = 0; i < 32; i++) {
        float t = (i + g.f()) / 32;
        P base = pt(85 + t * 385, 190 - 63 * sinf(3.2f * t) + dust(g) * 22);
        float span = .72f + 3.1f * sq(g.f());
        float phase = 5 * g.f();
        P along = pt(cosf(.41f * sinf(phase)), sinf(.41f * sinf(phase)));
        for (int side : {-1, 1})
            for (int j = 0; j <= 72; j++) {
                float u = j / 72.f;
                P p = base + along * (side * span * u) +
                      pt(0, span * (.17f * u * sinf(phase) - (.22f + .19f * cosf(phase)) * sinf(2.95f * u)));
                float r = .046f + span * .056f * (1 - sq(u));
                dab(p, r, r, deep * .56f, .61f);
            }
    }
}
static void daylight() {
    init(540);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < 301 * scale; ++j)
        for (int i = 0; i < plate.w; ++i)
            plate.p[j * plate.w + i] = heaven((i + .5f) / scale, (j + .5f) / scale);
    Rng g{8219};
    birds(g);
    // Lights in the fishing villages below the ridges.
    for (int i = 0; i < 38; i++) {
        float x = g.f() * 960;
        if (x > 173 && x < 318)
            continue;
        for (int j = 0; j < 63; j++) {
            float u = x + 24 * dust(g), v = 298 - (3 + 17 * gauss((u - x) / 13)) * sq(g.f());
            if ((u > 43 && u < 152) || u > 337)
                gem(pt(u, v), .12f + .31f * sq(g.f()), mix(honey, sun, g.f()) * (.13f + sq(g.f()) * 2.6f));
        }
    }
}
} // namespace roads
