// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Cold light breaking through two banks of cloud behind the plain.
static V3 range(float x, float y) {
    float u = x / 245.f, v = y / 119.f;
    float n = nightCloud(u + 3, v + 7, 5);
    float a = nightCloud(u + n, v * 1.4f + .9f * n + 8, 6);
    float b = nightCloud(2 * u + a, 2.4f * v + n + 1.3f * a, 6);
    float c = nightCloud(u * 3 + b, 7 * v + n + 2 * b + a, 5);
    float lobe = gauss((x - 178) / 252) * gauss((y - 208) / 133);
    float second = gauss((x - 765) / 236) * gauss((y - 195) / 190);
    float spill = gauss((x - 469) / 228) * gauss((y - 298) / 124);
    float breakUp = .42f + sm(-.27f, .41f, a + .33f * b);
    float cloud = .45f - fabsf(y - 101) * .0052f + a + 1.09f * b + .42f * c;
    V3 light = ice * (.046f + .72f * lobe + .26f * second) + copper * (.045f * spill);
    V3 sky = light * (.04f + breakUp * sm(-60, 385, y)) + steel * .009f;
    V3 bank = light * (.014f + (.85f + .66f * n) * gauss((cloud + .22f) / .41f));
    bank += silver * (.007f + (.013f + .086f * lobe + .04f * second) * (.57f + a + b * .62f + c * .32f));
    sky = mix(sky, bank, sm(-.07f, .27f, cloud) * .95f);
    float ray = gauss((x - 146 + (y - 179) * .95f) / 78.f);
    sky += ice * ((.52f * ray + .31f * lobe) * sm(-.32f, .16f, a + c * .46f) * gauss((y - 202) / 85.f));
    float high = nightCloud(4 * u + .83f * a + 7, 2.7f * v + 1.21f * b, 6);
    float veil = sm(-.08f, .36f, high + .65f * b + .44f * c) * sm(24, 152, y);
    sky = mix(sky, steel * (.005f + .043f * lobe + .054f * second + .025f * sm(-.28f, .37f, c)), veil * .74f);
    sky *= 1 - .46f * gauss((x - 477) / 174.f) * gauss((y - 215) / 136.f);
    float shelf = sm(238, 378, y - 75 * c - 35 * b);
    sky = mix(sky, mix(silver * .032f, copper * .093f, spill), shelf * .77f);
    if (y > 234) {
        for (int i = 0; i < 3; ++i) {
            float t = x / (136.f - 32 * i);
            float h = sm(-.4f, .37f, nightCloud(t, 9.37f * i, 4));
            float f = nightCloud(t * 3 + .1f, 3.77f * i, 6);
            float m = nightCloud(17 * t + 1.92f * f, 5.19f * i, 4);
            float ridge = 374 - (83 - 22 * i) * (h + f * .55f + .35f * m);
            if (y < ridge)
                continue;
            float fog = sm(ridge, 388, y + 28 * c);
            float lambert =
                sq(sat(.33f + nightCloud(t * 8 + (y - ridge) * .053f, y * .021f + 17.51f * i, 5) + .4f * m));
            sky = (silver * (.054f - .019f * i + .027f * fog + lambert * .081f) +
                   copper * (spill * .052f * (1 - i * .34f)));
        }
    }
    return sky + steel * (nightStars(x, y * .52f) * .65f);
}

static V3 air(V3 o, V3 d, float t, float &tr) {
    float u = 480 + 1160 * d.x / d.z, v = 322.7f - 1160 * d.y / d.z;
    float a = nightCloud(u / 168.f, v / 47.f, 4);
    float b = nightCloud(u / 166.f + 1.2f * a, v / 17.f + 3 * a, 4);
    float fall = gauss((v + 62 * a + 17 * b - 327) / 27);
    float ribbon = nightCloud(u / 63 + 3 * b, v / 16 + 2 * a, 5);
    fall *= .84f + .68f * ribbon;
    float fog = sm(212, 581, t);
    V3 c = steel * (.073f * fall) + copper * (.257f * fall * gauss((u - 491) / 238));
    if (t < T_FAR) {
        tr = 1 - fog * .76f;
        c *= sm(111, 338, t);
    }
    float edge = sm(306, 323, v + 10 * a + 6 * b) * sm(231, 516, t + 77 * a + 59 * b + 32 * ribbon);
    tr *= 1 - edge;
    c += silver * (edge * (.046f + .066f * b + .061f * a));
    c += brass * (edge * .107f * gauss((u - 385 + 140 * a) / 166.f) * gauss((v - 349 + 49 * b) / 31.f));
    float g = gauss((u - 498) / 194) * gauss((v - 252) / 158);
    float dust = sm(83, 160, t) * (.73f + .66f * a + .45f * b);
    // A faint streak where the iris projects through the intervening dust.
    V3 focus = at(9.06f, 0, 0) - o;
    float dx = 1160 * (d.x / d.z - focus.x / focus.z);
    float dy = 1160 * (d.y / d.z - focus.y / focus.z);
    float glare = .33f * gauss(dx / 106) * gauss(dy / .77f) + .19f * gauss(dx / 51) * gauss(dy / 3.1f);
    c += sunGold * (glare + .22f * gauss(dx / 18) * gauss(dy / 18));
    return c + copper * (.019f * g * dust);
}

static void plain() {
    Rng rng{83121};
    pen(PLAIN, {}, 0, .78f);
    box({0, -1, 890}, {710, 1, 1120});
    // Small tilted slabs of vitrified memory, concentrated towards the shores.
    for (int i = 0; i < 11650; ++i) {
        float z = -58.f + 375 * sq(rng.f());
        float x = (z + 165) * .83f * (rng.f() - .5f);
        float path = x * 140.f / (z + 165);
        float rim = sm(12, 56, fabsf(path) + 29 * nightCloud(x * .087f, z * .074f, 4));
        float u = fbm2(x * .042f, z * .072f, 4);
        float size = .12f + sq(rng.f()) * (.48f + .74f * rim);
        float h = sm(.29f, .72f, u) * (.41f + rim) * (.068f + .96f * sq(rng.f())) * size;
        if (rng.f() > rim + .13f && z < 56)
            continue;
        Axes B = {{1, 0, 0}, Y, Z};
        B.turn(-.48f + rng.f() * .78f);
        B.tilt((rng.f() - .5f) * .39f, (rng.f() - .5f) * .36f);
        V3 p = {x, -size * .29f, z};
        pen(ROCK, ink * (.18f + .36f * rng.f()), .071f, .49f);
        B.add(p, {size, h + size * .28f, size * (.25f + rng.f())});
        if (rng.f() > .952f) {
            luminous((rng.f() > .41f ? alarm : brass) * (.31f + 1.26f * sq(rng.f())));
            B.add(p + B.pt(size * .53f, h + size * .28f, 0), {size * .13f, .034f, .042f});
        }
    }
}
