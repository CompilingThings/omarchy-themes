// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static const V3 melt = unit(CYAN * CYAN * CYAN * BRIGHT_CYAN * BRIGHT_CYAN);
static float filament(float v) {
    float r = center(v);
    return .92f * gauss(54 * r) + .38f * gauss(12 * r) + .23f * gauss(4 * r);
}
static void whirl(float &x, float &y, float a, float b, float radius, float rate) {
    float p = x - a, q = y - b;
    float z = (sq(p) + sq(q)) / sq(radius);
    float phi = rate / (1 + z * z);
    x = a + p * cosf(phi) - q * sinf(phi);
    y = b + p * sinf(phi) + q * cosf(phi);
}
// Moments of light in a lane. The head and its wake travel along v.
static float pulse(float u, float v, float seed) {
    float i = floorf(u);
    float s = v + h1(int(i) + int(seed)) * 18;
    float d = fr(s), r = fabsf(fr(u) - .5f);
    float p = h3(i, floorf(s), seed);
    if (p < .36) return 0;
    float h = sm(.16, .05, r) * sm(.038, .03, fabsf(d - .11f));
    return (h * 5 + gauss(r * 15) * sm(.52f, .09f, d) * sm(.08, .13, d) * 2) * sq(p);
}

static V3 lake(float x, float y, float shore, float c) {
    float dist = y - shore, deep = c - y;
    float k = 145.f / (y - 28);
    float u = (x - 490) * k, v = k * 364;
    float ripple = fbm2(u * .12, v * .24, 4);
    float r = ripple - .47f;
    float wind = fbm2(x * .058f, y * .71f, 5) - .484f;
    float chop = fbm2(u * .29f + r * .67f, v * .57f, 4) - .47f;
    float caustic = fbm2(u * .035f + 2 * r, v * .055f + wind, 5);
    float a = u + r * 1.1f, b = v + r * 1.1f + wind * 5;
    whirl(a, b, -117, 361, 62, 3.1);
    whirl(a, b, 191, 312, 47, -2.8);
    whirl(a, b, -183, 258, 29, 2.45);
    float mx = fbm2(a * .023f, b * .017f, 5) - .47f;
    float my = fbm2(a * .009f + 19, b * .012f, 5) - .5f;
    float lane = (a + 28 * mx + 109 * my + 48 * sinf(b * .019f) + 24 * sinf(b * .03f + a * .004f));
    float p = fbm2(lane * .024, b * .008, 4);
    float q = fbm2(lane * .045, b * .011, 4);
    float light = sm(4, 65, dist) + .38f * gauss(deep / 18) + .45f * gauss((x - 560) / 91) * gauss(deep / 35);
    float pattern = lane * .066f + q * .75f;
    float lines = filament(pattern * .28f + .21f) + .45f * filament(pattern * 1.43f);
    float wake = pulse(pattern, b * .037f, 39);
    float shine = sm(.28, .72, p + .16f * q);
    V3 water = mix(lapis, melt, shine) * ((.08 + light) * (.14f + sq(q) * 1.1f) * (.94f + r + .54f * wind));
    water += mix(ice, frost, q) * light * (lines * .83f * shine + 3.8f * sm(.75, .92, ripple) + wake * .78f);
    // A collar of moving water banks up behind the rim. The ripples on
    // the surface only displace this deeper current a little.
    float run = deep - 14 - 9 * sinf(.019f * x) - 6 * my + wind * 2;
    float flux = gauss(run / 16) * sm(0, 13, deep);
    float band = run * .27f + .24f * caustic;
    float channel = sm(.11, .68, fbm2(x * .024f, run * .055f, 4));
    float dash = pulse(band * .45f, x / 48, 167);
    water +=
        melt * (flux * (.19f + .58f * filament(band * .37f) + .56f * filament(band) + 1.5f * dash) * channel);
    water += ice * (1.8f * gauss((p - .52f) * 33) * sq(q) * light);
    float glints = sm(.32, .53, wind + .73f * chop + .41f * r);
    float crests = gauss((wind + .32f * r + .21f * chop - .22f) * 21) * sm(.29, .71, caustic);
    water *= .69f + caustic * .52f + wind * .39f;
    water += frost * ((.19f * crests + glints * 2.75f) * sm(0, 23, dist));
    water += ice * (.89f * gauss(deep / 7) * sq(q + .2f));
    V3 refl = alps::sky(x, fmaxf(0, shore - dist * .84f + 18 * r + 23 * wind));
    float fresnel = sm(57, -9, dist + 8 * r);
    float sun = gauss((x - 363 + 36 * r + 28 * wind) / (23 + dist * .46f));
    float glint = sun * sm(105, 8, dist) * (sm(.106, .29, wind + r * .45f + chop * .6f) * 1.79f + .067f);
    return mix(water, refl * 1.08, fresnel * .78f) + ice * (.47f * gauss(dist / 1.25) * sq(q)) + gold * glint;
}
static V3 river(float x, float y) {
    float ch = stream(y), w = widthAt(y);
    float n = fbm2(x * .042, y * .126, 4);
    float off = (x - ch) / w;
    float rocknoise = fbm2(x * .19f + 43 * n, y * .45f, 4);
    float d = fabsf(x - ch) - w + 21 * (n - .48) + 7 * (rocknoise - .47);
    // The circular plunge pool narrows the head of the stream just
    // behind the falling sheets. Exposed sides catch the wet blue light.
    float impact = sq((x - 566) / 61) + sq((y - 378) / 18);
    d += 19 * sm(384, 369, y) + 6 * sm(.93, 1.4, impact) * sm(394, 372, y);
    float detail = fbm2(.7f * x + 5 * n, 1.7f * y + 2 * rocknoise, 4);
    V3 rock = soot * (.004f + .039f * sq(n) + .019 * sq(rocknoise) + .052f * sq(detail));
    rock *= .57f + sq(.33f + detail);
    rock += ice * ((.014f + .18f * gauss(fmaxf(d, 0) / 23)) * n * sq(rocknoise + .48f));
    float road = y - foot(x) - 6;
    // North access road beneath the pylons.
    if (d > 8 && road < 4) {
        float dot = center(x / 5);
        rock *= .37f;
        if (fabsf(road) < 1.6f) rock += steel * (.074f + .047f * detail);
        if (fabsf(road + .83f) < .18) rock += brass * .27f;
        if (fabsf(road - 1.37f) < .26 && dot < .061) rock += gold * 3.2f;
    }
    float churning = fbm2(1.8f * rocknoise + x * .064f, .47f * y, 4);
    float bank = gauss((d - 1.6f) / 7);
    float border = gauss((d + 3 + 6 * (detail - .49f)) / 4);
    rock += melt * (bank * sq(churning) * .38f);
    rock *= 1 - .46f * sm(.42, .74, detail) * bank;
    if (d > 0) return rock;
    float r = fbm2(x * .36f, y * 1.1f, 4) - .48f;
    float t = fbm2(x * .06f + n, y * .25f, 5);
    float u = off + .32f * (n - .48f) + .036f * r + .096f * (t - .48f);
    float q = fbm2(6 * u, y * .043f, 4);
    float whirl = fbm2(q * 2.7f + u * 16, y * .086, 4);
    float stripe = filament(u * 3.72f + .63f * q) + .61f * filament(u * 13 - 1.54f * whirl);
    float crests = sm(.5, .83, t + r * .5f) * 1.34f;
    float traffic = pulse(u * 6.3f, y * .048f, 103);
    V3 water = mix(lapis, melt, sm(.29, .68, q)) * (.16f + .68f * q + .46f * r + stripe * (.23f + whirl));
    water += frost * (crests + gauss(d / 1.7) * t + .62f * traffic);
    float edge = sm(-23, 3, d + 8 * r);
    water = mix(water, mix(abyss, brass, sm(.46, .77, rocknoise + r * .34f)) * (.21f + t), edge * .79f);
    water += frost * (border * sm(.24f, .8f, churning + r * .36f) * .89f);
    water += ice * (.34f * sm(.34, .86, detail) * sm(.5, .76, churning));
    return mix(rock, water, sm(0, -1.1f, d));
}
static V3 falls(float x, float y, float b, V3 col) {
    float u = x - 566, v = y - 232;
    float m = y - b;
    if (v < -12 || m > 100 || fabsf(u) > 240) return col;
    float t = v / 137;
    float n = fbm2(x * .115, y * .11, 5) - .482f;
    float r = fbm2(x * .89, y * .53, 4) - .47f;
    float k = fbm2(x * .043 + n, y * .079 + r * .31f, 6);
    float mist = expf(-sq((u - 17 * n) / 85) - sq((m + 9 + 23 * n) / 32)) * (1.35f * k + .36f + .22f * n);
    col += ice * (.074 * gauss(fmaxf(0, fabsf(u) - 39) / 29) * sm(-11, 1, v) * sm(14, 0, m));
    if (v >= -1 && m < 27 && fabsf(u) < 82) {
        float flow = sqrtf(fmaxf(0, t) + .011f);
        float s = u + (1 + 4 * sq(t)) * n + 1.8f * t * r;
        float p = fbm2(s * .23f + 31, 11.4 + flow * 3.8, 6);
        float strip = s * 1.39f + 1.1 * p;
        float h = fbm2(strip, p + flow * 14, 4);
        float spread = 1 * t + 6 * sq(t);
        float d = fmaxf(fabsf(s) - 39 - spread, 3.23f - fabsf(fabsf(s) - 14) - spread);
        float q = sm(.12f, .78f, p + .33f * h - .14f);
        float lace = filament(strip * .43f + .91f * h);
        float streams = pulse(s * .57f, flow * 10, 91);
        V3 sheet =
            mix(ice, frost, .6f * q) * (.19f + sq(p) * 2.63f + sq(h) * 1.53f + .83f * lace + .86 * streams);
        sheet += melt * (gauss((v - 8) / 6) * 1.15 + sm(.71, .97, t) * (.64 + n) * 1.8);
        float weight = sm(1.3, -.9, d + (h - .45f) * 4 * t) * (.72f + .28f * q);
        col = mix(col, sheet, weight * sm(21, 0, m + 14 * n));
    }
    float surge = fbm2(.096 * x + 3 * k, .159 * y + 3 * n, 5);
    float height = m + 27 * surge + 17 * n + 6 * r;
    float region = expf(-sq(fmaxf(0, fabsf(u + 10 * n) - 42) / 18) - sq((height - 12) / 17));
    col = mix(col, mix(ice, frost, surge) * (1 + sq(k) * 5.4f), sm(.16, .91, region));
    float pool = sm(25, 6, fabsf(m) + 11 * n) * sm(89, 39, fabsf(u + 4) + 14 * n);
    float backwash = gauss((sqrtf(sq(u / 56) + sq((m - 1) / 15)) + .16f * k - .99f) * 9);
    col += frost * (backwash * sm(.31f, .71f, surge) * .88f);
    col = mix(col, melt * (.46f + sq(k) * 3.2f) + frost * (.95f * surge), pool * .73f);
    float cloud = fbm2(.024f * x + 12 + n, .092f * y + r * .43f, 5);
    float fog = gauss((m - 4 + 12 * cloud + 5 * n) / 14) * gauss(u / 136) * sm(224, 170, fabsf(u));
    col += melt * (fog * sq(cloud) * .42f);
    return col + frost * mist * (.14f + .65f * k) * sm(225, 155, fabsf(u)) * sm(79, 44, m);
}

// A surge has crept over the western end. The advancing front breaks
// into fingers of very different lengths before reaching the valley.
static V3 overflow(float x, float y, float c, V3 col) {
    float u = x - 211, v = y - c;
    if (fabsf(u) > 125 || v < -54 || v > 164) return col;
    float t = fmaxf(0, v) * .009;
    float n = fbm2(x * .097f, y * .133, 5) - .482f;
    float r = fbm2(x * .63f, y * .61f, 4) - .47f;
    float a = u + 1.7f * n + .78f * r - t * 4;
    float k = fbm2(a * .042f + 20, 57.5f, 4);
    float l = fbm2(a * .24f, 38, 4);
    float surge = fbm2(x * .09f + n * 3, y * .13f + r * 1.3f, 5);
    float edge = fabsf(a) - 32 - 26 * (k - .46f) - 22 * n;
    float foam = sm(14, -12, edge + 2 * t);
    float length = fbm2(a * .125f - 11, 1.27f, 4);
    float end = (44 + 147 * (length - .37f) + 61 * (l - .47f) + 14 * r) * foam;
    float at = sm(-8, 7, v - 8 * n) * sm(end + 4, end - 2, v) * sm(.12, .8, foam);
    float p = fbm2(a * .17f, v * .013f + 24, 5);
    float f = fbm2(a * .67 + p, t * 5 + 39, 4);
    float wave = gauss((v - 4 + 11 * n) / 13) * sm(18, 0, edge);
    float spray = gauss((v - 3) / 16) * gauss(u / 44) * sm(.61, .91, surge + r * .56);
    V3 crest =
        mix(ice, frost, k) * (.27f + sq(p) * 2.11f + sq(f) * 2.13f + filament(a * .19f + .45f * f) * .88f);
    col = mix(col, crest, at * sm(.16, .64, f + k * .56 - t * .19));
    col += ice * (gauss((v - 26) / 44) * gauss(u / 66) * .18f);
    col += frost * (gauss((v - end) / 6) * sm(8, 24, end) * .46f * sm(.31f, .63f, surge));
    return col + frost * (wave * (sq(surge) * 4.1f + .42f) + spray * 5);
}
