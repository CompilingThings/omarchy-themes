// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

// Turn successive octaves so the edges of the cloud banks do not line
// up with the much more regular structures on the ground.
static float nightCloud(float u, float v, int n) {
    float a = .53f, q = 0;
    while (n--) {
        q += a * (n2(u, v) - .5f);
        float s = 1.68f * u + 1.19f * v + 29.9f;
        v = 1.68f * v - 1.19f * u - 12.2f;
        u = s;
        a *= .53f;
    }
    return q;
}

// The moon has two levels of impact relief above a field of basalt seas.
static float nightRelief(float u, float v) {
    int i = floorf(u), j = floorf(v);
    float dx = u - i - .33f - .34f * h2(i, j);
    float dy = v - j - .33f - .34f * h2(j + 418, i);
    float r = sqrtf(dx * dx + dy * dy) / (.09f + .19f * h2(i, j - 37));
    float l = (dx - dy) / sqrtf(dx * dx + dy * dy + .001f);
    return (sm(.46f, .95f, r) - sm(.95f, 1.35f, r)) * (.25f - .3f * l)
           - (.12f + .17f * l) * sm(.94f, .4f, r);
}

static float nightDisc(float u, float v) {
    float z = sqrtf(sat(1 - u * u - v * v));
    float light = z * .92f + u * .34f - v * .18f;
    float m = nightCloud(u * 2.6f + .47f * z, v * 2.9f + 4.3f, 6);
    float seas = sm(.04f, .18f, m - .19f * v);
    float rock = 1.14f - .52f * seas - .6f * m;
    rock += nightRelief(2.5f * u + z, 2.5f * v) + .78f * nightRelief(8 * u, 8 * v + z);
    return .12f + rock * sm(-.11f, .32f, light) * (1.2f + .8f * light);
}

static float nightStars(float x, float y) {
    float u = x / 13, v = y / 13;
    int i = floorf(u), j = floorf(v);
    float mag = h2(i, j - 911);
    if (mag < .6f)
        return 0;
    float dx = u - i - .12f - .76f * h2(i + 7, j);
    float dy = v - j - .12f - .76f * h2(i, j + 715);
    float r = (sq(dx) + sq(dy)) * sq(13);
    return sm(12, 25, y) * sm(85, 36, y) * sq(sq(mag)) *
           (.36f * expf(-r * 19) + .012f * expf(-r * 1.7f));
}

// Inputs are in a 960 x 540 viewfinder. The haze at the horizon is lit
// from two sides, moonlight above and the reflected fire far below.
static V3 night(float x, float y) {
    const V3 steel = CYAN * v3(.45f, .72f, 1.1f);
    const V3 silver = BRIGHT_CYAN * v3(.69f, .84f, 1.1f);
    const V3 ember = mix(ORANGE, ACCENT, .35f);
    float dx = x - 746, dy = y - 53, r = sqrtf(dx * dx + dy * dy);
    float high = sm(0, 108, y);
    float halo = .07f * expf(-sq(r / 158)) + .36f * expf(-r / 27);
    float fire = expf(-sq((x - 535) / 131) - sq((y - 99) / 41));
    V3 c = steel * (.014f + .082f * high + halo) + ember * (.19f * fire);
    c += silver * nightStars(x, y);
    if (r < 20)
        c += silver * nightDisc(dx / 20, dy / 20);

    float u = x / 114, v = y / 42 + .13f * sinf(u * 1.94f);
    float curl = nightCloud(u + 7, v, 5);
    float wind = nightCloud(u - 10.5f, v + curl, 5);
    float cloud = nightCloud(u + wind, v + curl * .89f, 7);
    float silk = nightCloud(1.63f * u + wind, 5 * v + 1.95f * curl + cloud, 5);
    float veil = sm(-.12f, .46f, silk) * sm(6, 38, y);
    c = c * (1 - veil * .38f) + veil * (steel * (.016f + halo * .33f) + ember * (.026f * fire));

    // A gap in the higher bank keeps the moon's outline readable. A
    // lower shelf catches reflected light along its ragged underside.
    float gap = expf(-sq(dx / 66) - sq((dy + 9) / 23));
    float depth = .52f - fabsf((y - 58) / 48) + 1.93f * cloud + .39f * silk - 1.29f * gap;
    float shadow = sm(-.12f, .59f, depth) * sm(6, 28, y);
    float edge = sm(.63f, -.01f, depth);
    V3 bank = steel * (.011f + (.022f + .27f * halo) * (.63f + cloud + .44f * silk));
    bank += edge * (silver * (.009f + halo * 1.5f) + ember * (.31f * fire));
    c = mix(c, bank, shadow * .96f);
    float low = nightCloud(2.4f * u + curl, 8 * v + wind + cloud, 6);
    float haze = sm(47, 116, y + 13 * low);
    float heat = expf(-sq((x - 535) / 70) - sq((y - 107) / 24));
    return c + haze * (steel * (.04f + .026f * low + halo) + ember * (.13f * fire + .47f * heat));
}
