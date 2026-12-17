// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The little yard tugs give a sense of the length of the ferry. Their ion
// trails curl away from the flight paths under the influence of the coils.
static void tug(float x, float y, float depth, float radius, float angle, float bank, float length) {
    V3 o = pixel(x, y, depth);
    V3 u = norm(cam.right * cosf(angle) + cam.up * sinf(angle) - cam.fwd * .26f);
    V3 w = cam.right * (-sinf(angle)) + cam.up * cosf(angle);
    V3 v = w * cosf(bank) + cross(u, w) * sinf(bank);
    V3 n = cross(u, v);
    auto P = [&](float a, float b, float c) { return o + (u * a + v * b + n * c) * radius; };
    auto pod = [&](float a, float b, float c, float l, float h, float z, V3 col) {
        plate(col);
        cube(P(a, b, c), v3(l, h, z) * radius, u, v, n);
    };
    pod(0, 0, 0, .74f, .24f, .28f, zinc);
    pod(-.21f, -.19f, 0, .61f, .19f, .61f, steel);
    pod(.31f, .27f, 0, .36f, .12f, .22f, brass);
    pod(.03f, .40f, 0, .09f, .12f, .07f, ink);
    dotlamp(P(.03f, .52f, 0), .043f * radius, heat * 4);
    for (float k : {-1.f, 1.f}) {
        pod(-.35f, 0, k * .63f, .55f, .23f, .18f, ink);
        pod(-.31f, .17f, k * .63f, .47f, .12f, .22f, zinc);
        pod(-.54f, .17f, k * .63f, .09f, .135f, .24f, brass);
        plate(steel);
        cyl(P(-1, 0, k * .63f), P(-.72f, 0, k * .63f), radius * .217f);
        cyl(P(.16f, 0, k * .63f), P(.96f, 0, k * .63f), radius * .074f);
        cyl(P(.16f, 0, k * .63f), P(.44f, 0, k * .63f), radius * .138f);
        dotlamp(P(.96f, 0, k * .63f), .062f * radius, hot * 4);
        dotlamp(P(-1.f, 0, k * .63f), .191f * radius, aqua * 10);
        line(P(.2f, .27f, k * .233f), P(.64f, .27f, k * .233f), .05f * radius, ORANGE * 3.f);
        exhaust.push_back({P(-1, 0, k * .63f), -u * (radius * length),
                           -(v * (bank * .44f) + n * .24f) * (radius * length), radius});
    }
    line(P(.692f, .27f, .19f), P(.692f, .27f, -.19f), .053f * radius, ORANGE * 4);
}

static void baseUnits(V3 a) {
    // Rows of plate magazines & the operator's cab beside the crane rail.
    for (int k : {0, 1, 2}) {
        V3 p = a + X * (2.1f + k * 7.51f);
        float h = k == 1 ? 3.3f : 2.41f + k;
        V3 v = norm(Y - X * .45f), u = norm(X + Y * .45f);
        plate(ink);
        box(p + Y * (h * .4f), {.98f, h * .65f, 2.31f});
        for (int j = 0; j < 7; j++) {
            V3 q = p + Z * (.53f * j - 1.58f) + Y * (h * .58f);
            plate(zinc * (j % 2 ? .47f : .87f));
            cube(q, {.47f, h * .58f, .18f}, u, v, Z);
            plate(steel * .29f);
            cube(q + v * (h * .56f), {.39f, .14f, .18f}, u, v, Z);
            if (j != 2)
                line(q + v * (h * .4f) + u * .48f, q + v * (h * .54f) + u * .48f, .021f, aqua * 3);
        }
        plate(steel);
        box(p + Y * 1.2f + X * 1.63f, {.33f, 1.25f, 3.23f});
        line(p + Y * 2.48f + X * 1.63f - Z * 3.2f, p + Y * 2.48f + X * 1.63f + Z * 3.2f, .029f, hot * 2);
    }
    V3 p = a + X * 13 + Z * 1.7f + Y * 5;
    plate(steel * .43f);
    box(p - Y * 1.92f, {.9f, 1.97f, 1.07f});
    box(p + Y * .43f, {1.21f, .08f, 1.61f});
    box(p - Y * .13f, {1.17f, .14f, 1.51f});
    glow(mix(CYAN, aqua, .63f) * .83f);
    box(p + Y * .21f, {1.04f, .2f, 1.28f});
    plate(ink);
    for (int j = 0; j < 7; j++)
        box(p + Y * .21f + Z * (j * .399f - 1.19f), {1.11f, .28f, .04f});
    for (int j = 0; j < 6; j++)
        box(p + Y * .21f + X * (j * .376f - .91f), {.031f, .28f, 1.36f});
    mast(p + Y * .43f, 2.45f, .14f, heat * 2);
    mast(p + Y * .44f - Z * .86f, 1.7f, .094f, aqua * 2);
    for (float y : {.64f, .9f, 1.36f}) {
        plate(zinc);
        box(p + Y * y, {.18f, .033f, .53f});
    }
}
static void cable(V3 a, V3 b, V3 bow, float r, V3 c) {
    V3 p = a;
    plate(c);
    for (int j = 1; j <= 29; j++) {
        float t = j / 29.f;
        V3 q = mix(a, b, t) + bow * (t * (1 - t));
        cyl(p, q, r);
        p = q;
    }
}

static void dryDock() {
    tug(.676f, .666f, 170, 2.04f, 2.81f, -.52f, 13.f);
    tug(.709f, .622f, 198, 1.17f, 2.97f, -.23f, 15.f);
    tug(.65f, .758f, 243, 1.68f, 2.66f, -.67f, 11.f);
    tug(.206f, .19f, 392, 2.04f, -.42f, .57f, 16.f);
    tug(.164f, .2f, 352, 1.4f, -.28f, .49f, 17.f);
    tug(.142f, .913f, 184, 1.51f, .47f, .33f, 20.f);

    // Near end of the travelling gantry. Struts and pipes terminate at the
    // crane track. A catwalk projects over the open space of the yard.
    Rng rand{1345};
    V3 a = pixel(.787f, 1.03f, 86.f);
    plate(steel * .41f);
    box(a + X * 16 - Y * 4, {16, 5, 3});
    for (int i = 0; i < 16; i++) {
        V3 p = a + X * (1.88f * i);
        plate(i % 3 == 1 ? steel * .54f : zinc * .52f);
        box(p, {.902f, 1.31f, 3.22f});
        plate(ink);
        box(p - Y * 1.22f, {.74f, 1, 3.44f});
        line(p + X * .77f + Y * 1.23f - Z * 3.27f, p - X * .76f + Y * 1.23f - Z * 3.27f, .038f, aqua * 2.34f);
        plate(steel * .72f);
        for (float j : {-1.f, 1.f}) {
            cyl(p + Z * (3.41f * j) - X * .93f, p + Z * (3.41f * j) + X * .98f, .12f);
            box(p + Z * (3.26f * j), {.14f, .72f, .33f});
        }
        int h = (i % 4 == 3 ? 1 : 0);
        for (int j = 0; j < 9; j++) {
            V3 q = p + X * (rand.f() * 1.6f - .8f) + Z * (rand.f() * 4.9f - 2.45f);
            float height = .21f + sq(rand.f()) * .7f + h * rand.f();
            plate(rand.f() > .32f ? steel : ink);
            box(q + Y * (1.22f + height * .5f), {.07f + rand.f() * .28f, height * .5f, .18f + rand.f() * .5f});
            if (rand.f() < .07f)
                mast(q + Y * (1.09f + height), .3f + rand.f() * 1.6f, .05f, heat);
        }
    }
    baseUnits(a);
    V3 base = a + X * 9;
    plate(ink);
    cyl(base, base + Y * 3.24f, 2.7f);
    plate(steel);
    cyl(base + Y * 2.8f, base + Y * 3.65f, 2.6f);
    V3 knee = base + Y * 9.5f - X * 1.2f;
    knuckle(base + Y * 3, Z, 1.1f);
    ram(base + Y * 3, knee, Z, 1.16f);
    knuckle(knee, Z, .97f);
    V3 end = knee - X * 8.75f + Y * 3.4f;
    V3 crown = knee + Y * 3 + X * .73f;
    plate(steel);
    beam(knee, crown, .28f, .58f);
    beam(crown, knee - X * 1.3f, .12f, .24f);
    beam(knee, crown + X * .61f, .21f, .24f);
    for (float s : {-1.f, 1.f}) {
        V3 h = Z * s;
        plate(ink);
        cyl(crown - h, crown + h, .37f);
        cyl(knee + h * 1.92f, knee + h * 2.06f, 1.4f);
        cable(crown + h * .76f, end + Y * 1.46f + h * 1.3f, -Y * .83f, .065f, ink);
        cable(crown + h * .97f, end + Y * 1.46f + h * 1.4f, -Y * 1.4f, .036f, zinc);
        cable(crown + h * .96f, base + X * 3 + h * 2, X * 1.2f, .056f, ink);
        V3 p = knee + h * 2.02f;
        for (int j = 0; j < 24; j++) {
            float a = j * PI / 12;
            V3 d = X * cosf(a) + Y * sinf(a);
            V3 u = p + d * 1.17f;
            plate(j % 3 ? zinc : brass);
            cyl(u, u + h * .117f, .071f);
            if (j % 3)
                line(u + h * .117f, u + h * .174f, .038f, ORANGE * .73f);
            plate(steel);
            cube(p + d * 1.48f - h * .95f, {.065f, .126f, .96f}, d, cross(d, h), h);
        }
    }
    for (float s : {-1.f, 1.f}) {
        V3 n = Z * (s * 1.36f);
        V3 p = knee + n, q = end + n;
        plate(steel);
        beam(p, q, .19f, .21f);
        beam(p + Y * 1.3f, q + Y * 1.3f, .16f, .18f);
        for (int i = 0; i < 10; i++) {
            V3 l = mix(p, q, .1f * i), r = mix(p, q, .1f * (i + 1));
            beam(l, l + Y * 1.3f, .054f, .054f);
            beam(l + Y * ((i % 2) * 1.3f), r + Y * ((1 - i % 2) * 1.3f), .039f, .04f);
            beam(l, l - 2 * n, .071f, .067f);
            box(l + Y * 1.28f, {.2f, .17f, .26f});
            cyl(l + Y * 1.7f, l + Y * 1.34f, .036f);
            cyl(l + Y * 1.68f, r + Y * 1.68f, .029f);
            if (i % 3 == 0) {
                plate(brass);
                box(l, {.23f, .24f, .25f});
                plate(steel);
            }
        }
        line(p + Y * 1.48f, q + Y * 1.48f, .032f, hot * 1.23f);
        dotlamp(q + Y * 1.54f, .116f, RED * 3);
        cable(q, mix(q, p, .43f), -Y * 4, .057f, ink);
        cable(q, mix(q, p, .43f), -Y * 5.1f, .043f, steel);
        cable(q - X * .21f, end - Y * 2.6f + n * .61f, -X * .27f, .061f, steel);
        cable(q + X * .41f, end - Y * 2.6f + n * .61f, X * .16f, .041f, ink);
    }
    plate(ink);
    box(end, {.65f, .46f, 1.73f});
    line(end + X * .62f - Z * 1.6f - Y * .47f, end + X * .62f + Z * 1.6f - Y * .47f, .061f, aqua * 2);
    for (float s : {-1.f, 1.f}) {
        plate(steel);
        V3 p = end + Z * (s * 1.69f);
        cyl(p, p + Z * (s * .31f), .57f);
        plate(brass);
        cyl(p, p + Z * (s * .38f), .29f);
        dotlamp(p + Z * (s * .39f), .086f, hot * 4);
    }
    // Burnished sheet clamped in the magnetic grapple.
    V3 gr = end - Y * 2.61f;
    plate(ink);
    box(gr, {.56f, .21f, 1.31f});
    plate(steel);
    box(gr - Y * .45f, {1.63f, .23f, 2.05f});
    for (int i = 0; i < 7; i++) {
        plate(i % 2 ? ink : zinc * .69f);
        box(gr - Y * .65f + Z * (.59f * i - 1.73f), {1.67f, .1f, .14f});
        if (i % 2)
            line(gr - Y * .53f + Z * (.59f * i - 1.88f) + X * 1.68f,
                 gr - Y * .53f + Z * (.59f * i - 1.58f) + X * 1.68f, .041f, hot * 3);
    }
    // Steel retaining rings at the axle and clamps on the lifted plate.
    for (float s : {-1.f, 1.f}) {
        V3 z = Z * s;
        plate(zinc);
        cyl(end + z * 1.80f, end + z * 1.96f, .607f);
        cyl(end + z * 1.96f, end + z * 2.03f, .436f);
        plate(ink);
        cyl(end + z * 2.03f, end + z * 2.05f, .385f);
        for (float t : {-1.f, 1.f}) {
            V3 p = gr + z * 1.87f + X * (t * 1.23f);
            plate(brass);
            box(p - Y * .48f, {.12f, .35f, .29f});
            line(p - Y * .12f, p - Y * .12f + z * .27f, .023f, ORANGE);
        }
        V3 edge = gr + z * 2.06f - Y * .32f;
        line(edge - X * .99f, edge + X * .99f, .025f, aqua * 1.32f);
    }
    mast(crown, .59f, .095f, heat * 2);
}
