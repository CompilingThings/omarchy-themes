// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The mountains, star field and distant lamp share one angular map.
// That gives the lake every detail of the sky, even in tiny ripples.
namespace sound {
using night::gauss;
const V3 blue = MAGENTA * v3(.15, .61, 1.36), ice = GREEN * v3(.73, 1.84, 2.51),
         lilac = CYAN * v3(1.1, .97, 2.27), deep = YELLOW * v3(.39, .53, 1.23),
         pitch = CYAN * v3(.044, .074, .158), rose = RED * v3(1.69, .53, .79),
         honey = RED * v3(1.77, 1.42, .89);
constexpr float sx = 760, sy = 290;
static float spine(float x) {
    return 152 - .339f * (x - 455) - 38 * sinf(.0068f * (x - 148));
}
static float span(float x) {
    return 19 + 41 * gauss((x - 478) / 154) + 18 * gauss((x - 892) / 202);
}
V3 nebula(float x, float y) {
    float u = x * .005, v = y * .009, dy = y - spine(x);
    float bank = sm(-44, 309, y);
    float a = fbm2(u + 21, v, 6);
    float b = fbm2(2.6 * u + 2 * a, 1.4 * v + 1.6 * a, 7);
    float j = fbm2(5 * u + .57 * b, 4.2 * v + a + 1.2 * b, 7);
    float veil = sm(.32, .72, .6 * b + .4 * j);
    V3 col = deep * (.048 + .27f * sq(bank)) + blue * (.018 * veil + .22 * sq(sq(bank)) * (.61 + .73 * b));
    col += lilac * (.15 * gauss((y - 278) / 41));
    float r = gauss((dy + 14) / 147);
    col += blue * (.096 * r * (.46 + .7 * a));
    float d = (dy + 30 * (a - .5) + 19 * (j - .5)) / span(x);
    float tail = gauss(d * .60f);
    float u1 = .0065f * x, v1 = .019f * dy;
    float curl = fbm2(u1 + .8 * j, v1 * .76f + b, 7) - .5f;
    float fog = fbm2(2.4 * u1 + 2.7 * curl, v1 * 1.27 + 1.91 * curl, 7);
    float smoke = fbm2(5.8 * u1 + 4.1 * curl + fog, v1 * 4.7 + fog * 2.4 + curl * 3, 7);
    float fleck = fbm2(19 * u1 + 1.1 * smoke, v1 * 9 + fog + 1.8 * smoke, 5);
    float dist = d + 1.9f * curl + .81f * (smoke - .5f) + .51f * (fleck - .5f);
    float band = gauss(dist * .93f);
    float lace = sm(.36, .81, fog * .37f + smoke * .29f + fleck * .34f);
    float holes = sm(.29, .62, fog - .12f * curl);
    float divide = dy + 25 * curl + 16 * (smoke - .5f) + 7 * (fleck - .5f) - 12 * sinf(.019 * x);
    float split = .96f * gauss(divide / (4 + span(x) * .14f));
    float heart = gauss((x - 419) / 153);
    V3 pearl = mix(lilac, ice, .38f);
    col += mix(blue * .61f, lilac * .72f, heart) * (tail * (.057 + .18 * veil));
    col += mix(blue, pearl, heart) * ((.26f + .7f * heart) * band * (.14f + .91f * lace + 1.68f * sq(lace)) *
                                      (1 - split) * (.37 + .63 * holes));
    col += rose * (.31f * heart * band * (.08f + .61f * lace + .88f * holes) * gauss((dist + .55f) / .65f));
    col += ice * (.24f * heart * tail * gauss((divide - 22) / 19) * lace);
    col *= 1 - .56f * split * heart;
    col += ice * (.42 * sq(lace) * tail * holes);
    col *= .38f + .62f * sm(.11f, .54f, (j * .46 + smoke * .54) - split * tail * .25f);
    return col;
}
void stars() {
    using namespace night;
    Rng rnd{333053};
    auto r = [&]() { return rnd.f(); };
    for (int i = 0; i < 69000; i++) {
        float x = r() * 960, y = i < 9100 ? r() * 313 : spine(x) + span(x) * (dust(rnd) * 1.28f + .21f);
        if (y > 302 || y < 0)
            continue;
        float mask =
            sm(1, 44, y) * sm(286, 178, y) * (1 - .96f * gauss((x - 604) / 54) * gauss((y - 172) / 13));
        if (i >= 9100)
            mask *= sm(.021, .33f, lum(read(x, y)));
        float mag = powf(r(), 8);
        float rad = (.079f + .31f * mag) * (i < 9100 ? 1.35f : .74f);
        V3 hue = mix(ice, r() < .79f ? FG : rose, r());
        V3 col = hue * ((.26 + 1.67 * mag) * mask);
        dotlight(pt(x, y), rad, col);
        if (mag > .66)
            dotlight(pt(x, y), rad * 3, col * .072);
    }
    for (int i = 0; i < 76; i++) {
        float x = 960 * r(), y = 28 + r() * 216;
        gem(pt(x, y), .35 + .58 * sq(r()), mix(ice, FG, r()) * (.38 + 2.2 * sq(r())), r() * 1.2);
    }
    gem(pt(401, 96), 1.32f, FG * 4.41, 1.5);
    gem(pt(628, 168), .87f, ice * 2.68, 1.2);
    gem(pt(186, 177), .71f, ice * 2.2, 1.4);
}
// Three interleaved cirques, etched with gullies and lit on their eastern flanks.
float peak(float x, float c, float r) {
    return sq(sat(1 - fabsf(x - c) / r));
}
V3 mountains(float x, float y, V3 sky) {
    float d = x - sx, dy = y - sy;
    float fan = sat(-d / 478);
    float k = gauss((dy - fan * 52) / (1.41f + fan * 27));
    float blaze = gauss(d / 97) * gauss(dy / 46);
    if (y > 61) {
        float flank = 1 - gauss((x - 396) / 354);
        for (int i = 0; i < 5; i++) {
            float p = .0089f * x + 31 * i;
            float base = 288 + i * 7.5f;
            float mass = 45 + 81 * flank;
            float top = 0;
            if (i == 0)
                top = peak(x, 198, 210) * 49 + peak(x, 572, 240) * 69 + peak(x, 621, 163) * 57 +
                      peak(x, 866, 228) * 72;
            if (i == 1)
                top = peak(x, 86, 204) * 77 + peak(x, 531, 168) * 43 + peak(x, 647, 192) * 29 +
                      peak(x, 934, 277) * 124;
            if (i == 2)
                top = peak(x, 13, 251) * 84 + peak(x, 114, 114) * 32 + peak(x, 833, 166) * 23 +
                      peak(x, 973, 229) * 74;
            if (i == 3)
                top = peak(x, 35, 258) * 62 + peak(x, 933, 184) * 61;
            if (i == 4)
                top = peak(x, 996, 316) * 39 + peak(x, -16, 233) * 37 + peak(x, sx + 5, 90) * 13;
            float rough = (fbm2(p, 13.28f, 9) - .41f) + .116f * (fbm2(11 * p, 1.14, 6) - .47f);
            rough += (.065f + .18f * sat(top / 42)) * (fbm2(p * 6, 37 - i * 11, 7) - .53f);
            rough += .077f * (fbm2(p * 19, 22 + i, 5) - .42f);
            float crest = base - top - (rough * mass + 19 - 4 * i) * (1 - .203f * i);
            float depth = y - crest;
            if (depth < -12)
                continue;
            float wood = sm(.19, .64, n2(x * .151f, i * 7 + 2));
            if (depth < 0) {
                if (i < 2)
                    continue;
                float u = x / (.41 + i * .54f) + .36f * n2(x * .15f, 18 + i);
                int tree = floorf(u);
                float scale = wood * (i - 1.6f) * (.64f + 1.78f * h2(tree, i));
                float point = fabsf(fr(u) - .23f - .5f * h2(i, tree));
                float branch = sm(.13, .92, n2(x * 5, y * 3)) * .51f + .49f;
                if (depth < -scale * (1 - sat(point / (.62f * branch))))
                    continue;
            }
            float mist = sm(0, 47, depth) * .34f + .48f * sm(243, 318, y);
            float band = fbm2(x * .061f + y * .038f, y * .037f + i * 3, 5);
            float slope = .16f + .54f * sinf(p * 2);
            float line = x - depth * slope + 9 * band;
            float face = fbm2(line * .079f, y * .026f + i, 7);
            float strata = fbm2(x * .19f + 1.35f * face, y * .29f + line * .107f, 5);
            float cut = fbm2(.34f * line + 1.81f * strata, .08f * y + band, 4);
            float snow = sm(.54, .68, .41f * face + .27f * strata + .32f * cut) * sm(314, 162, y);
            V3 mountain = deep * (.23 + .82 * sq(band) + .63 * sq(face)) + lilac * .044f;
            mountain += mix(blue, lilac, .34) * ((.026 + .094 * face) * strata);
            if (i < 3)
                mountain += mix(blue, ice, .76) * ((.34 + .96 * sq(band)) * snow);
            mountain += lilac * (gauss(depth / 17) * .12f * face);
            float lum = .92f - i * .223f;
            sky = mountain * lum;
            sky += mix(blue, lilac, .54f) * ((.17f * sm(3, -1, i) + .175f * mist) * sm(4.8, 1, i));
        }
        float wisp = fbm2(x * .011, y * .089, 5);
        sky += mix(lilac, ice, .74f) * (.12 * gauss((y - 309 + 9 * (wisp - .5f)) / 7) *
                                        (.06f + .74f * wisp + .5f * fbm2(x * .018, y * .31, 4)));
    }
    // The lamp turns on a narrow rocky spur above the pines.
    if (fabsf(d) < 82 && dy > 1.6f) {
        float buttress = 22 - 13 * gauss(d / 23) - 5 * gauss((d - 20) / 33);
        buttress += 5 * (fbm2(x * .16f, 3.7f, 6) - .52f);
        float footing = fminf(buttress, 1.64f + sm(1, 7, fabsf(d)) * 12);
        float fog = sm(309, 314, y);
        float cut = sm(footing, footing + .35f, dy) * sm(78, 37, fabsf(d)) * (1 - fog);
        sky = mix(sky, deep * .25f + lilac * (.059f + .032f * fbm2(.26f * x, y * .13f, 4)), .84f * cut);
    }
    if (k > .001 && d < 0) {
        float noise = fbm2(.021 * x, .28 * y + .62f * n2(x * .01f, y * .06f), 5);
        float rays = fbm2((dy - 52 * fan) / (fan + .09f) * .49f, x * .003, 4);
        float lit = (.52 + .68f * noise + .63f * rays) * k * sm(1, .41, fan);
        sky += mix(honey, rose, sm(.02, .56, fan)) * (lit * (.54 + .42f * gauss(fan / .13)));
    }
    return sky + rose * (.37f * blaze + .56f * gauss(d / 34) * gauss(dy / 16)) * (1 - .41f * sm(1, 9, dy));
}
void distant() {
    using namespace night;
    scale = 4;
    plate.w = 960 * scale;
    plate.h = 317 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[plate.w * j + i] = nebula((i + .5f) / scale, (j + .5f) / scale);
    stars();
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++) {
            auto &pix = plate.p[plate.w * j + i];
            pix = mountains((i + .5f) / scale, (j + .5f) / scale, pix);
        }
    // Only one light is burning across the water.
    gem(pt(sx, sy), 2.65, honey * 8.4, .31f);
    dab(pt(sx, sy), 48, .36f, honey * 1.3);
    dab(pt(sx, sy), 8, 6, rose * 1.94);
}
} // namespace sound
