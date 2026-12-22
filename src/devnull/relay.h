// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
// The little slash marks and single-storey terminals on the rack use
// the same bent light pipe as its engraved drive indicators.
static void legend(const Frame &f, float y, float z, float s) {
    int start = penSeed;
    float origin = -22;
    auto line = [&](float x1, float y1, float x2, float y2) {
        rcone(f.pt((origin + x1) * s, y + y1 * s, z), f.pt((origin + x2) * s, y + y2 * s, z), s * .31f,
              s * .31f);
    };
    auto arc = [&](float x, float y, float r, float a, float b) {
        auto p = [&](float a) { return v3(x + r * cosf(a), y + r * sinf(a), 0); };
        for (int i = 0; i < 48; i++) {
            V3 u = p(mixf(a, b, i / 48.f)), v = p(mixf(a, b, (i + 1) / 48.f));
            line(u.x, u.y, v.x, v.y);
        }
    };
    for (char c : std::string("/dev/null")) {
        switch (c) {
        case '/':
            line(.4f, -.49f, 3.5f, 5.86f);
            break;
        case 'd':
            arc(1.8f, 1.91f, 1.82f, 0, 2 * PI);
            line(3.62f, .1f, 3.62f, 5.86f);
            break;
        case 'e':
            arc(1.8f, 1.91f, 1.82f, 0, 1.78f * PI);
            line(0, 1.91f, 3.6f, 1.91f);
            break;
        case 'v':
            line(.06f, 3.78f, 1.8f, .1f);
            line(1.8f, .1f, 3.54f, 3.78f);
            break;
        case 'n':
            line(.12f, .1f, .12f, 3.78f);
            arc(1.86f, 2, 1.74f, 0, PI);
            line(3.6f, 2, 3.6f, .1f);
            break;
        case 'u':
            line(.12f, 3.78f, .12f, 1.84f);
            arc(1.86f, 1.84f, 1.74f, PI, 2 * PI);
            line(3.6f, 3.78f, 3.6f, .1f);
            break;
        case 'l':
            line(1, 5.8f, 1, .86f);
            arc(1.76f, .86f, .76f, PI, 1.5f * PI);
            line(1.76f, .1f, 2.5f, .1f);
            origin -= 1.4f;
            break;
        }
        origin += 5.36f;
    }
    // The lettering is emissive and needs no material seeds.
    penSeed = start;
}
static void relay() {
    V3 o = at(130, 372, 118);
    Frame f(o, -.21f);
    auto drum = [&](float lo, float hi, float r) { cyl(o + Y * lo, o + Y * hi, r); };
    pen(SLOTS, iron, .05f, .34f);
    f.slab(0, -42, 0, 30, 73, 23);
    pen(CASING, iron, .1f, .32f);
    f.slab(0, -7, 0, 32, 2, 25);
    f.slab(0, -5.1f, 0, 29, 2.8f, 22);
    for (int s : {-1, 1}) {
        pen(LOUVER, iron);
        f.slab(s * 14, -23, 10, 3, 34, 5);
        pen(CASING, steel * .28f);
        f.slab(s * 14, -22, 13, 1.7f, 35, 1);
        f.slab(s * 14, -5, 8, 4.5f, 4.1f, 8);
        glow(ORANGE * 1.32f);
        f.slab(s * 14, -17, 13.56f, .38f, 19, .19f);
        for (int k = 0; k < 5; k++)
            f.slab(s * 14, -29 - k, 13.56f, .38f, .5f, .19f);
    }
    pen(CASING, metal * .23f);
    f.slab(0, -15, 11.72f, 23, 8.4f, 1.1f);
    pen(M_PLAIN, metal * .022f);
    f.slab(0, -15, 12.3f, 22.3f, 7.7f, .55f);
    glow(BRIGHT_CYAN * 1.9f);
    legend(f, -16.11f, 12.68f, .44f);
    penSeed += 110; // reserve the original lettering's slots in the city palette
    pen(M_PLAIN, metal * .04f);
    f.slab(0, -20, 11.78f, 22.8f, 1.4f, 1.12f);
    for (int s : {-1, 1}) {
        pen(M_PLAIN, steel * .4f);
        for (int i = 0; i < 8; i++)
            f.slab(s * (4 + i * .94f), -9.1f, 12, .44f, 1.63f, 1.2f);
        glow(ORANGE * 1.48f);
        for (int i = 0; i < 21; i++)
            if (h2(s, i) < .78f)
                f.slab(s * (.58f + i * .53f), -20, 12.4f, .26f, .4f, .3f);
    }
    pen(COIL, metal * .24f);
    drum(-4, -2.7f, 11);
    drum(-3, -.1f, 9);
    for (int i = 0; i < 38; i++) {
        float a = i * 2 * PI / 38;
        V3 axis = {cosf(a), 0, sinf(a)};
        pen(LOUVER, metal * .46f);
        boxY(o + axis * 9.6f - Y * 1.84f, {1.85f, 1.15f, .62f}, a);
        glow(ice * (i % 4 ? .83f : 3.2f));
        boxY(o + axis * 9.6f - Y * .65f, {1.37f, .06f, .18f}, a);
    }
    glow(azure * 3.4f);
    drum(-2.7f, -2.47f, 10.5f);
    drum(-.1f, .16f, 8);
    pen(COIL, iron);
    drum(.16f, .61f, 7.33f);
    glow(ice * 6);
    drum(.61f, .82f, 5.9f);
    for (int s : {-1, 1}) {
        for (int k = 0; k < 3; k++) {
            float x = s * (10 + k * 2.24f);
            V3 p = f.pt(x, -4, -3.7f - k * 1.8f);
            pen(CASING, steel * .41f);
            float h = (4 + k * 1.68f) * (s == 1 ? .96f : 1.47f);
            boxY(p + Y * h * .5f, {.8f, h * .5f, 1.25f}, f.yaw);
            glow(ice * 2);
            boxY(p + Y * h, {.73f, .26f, 1.19f}, f.yaw);
            if (k == 2)
                aerial(p + Y * h, s > 0 ? 5 : 16, .27f, RED * 7);
        }
        pen(LOUVER, iron);
        f.slab(s * 15, -9.5f, 8, 1.55f, 5.4f, 8);
        for (int k = 0; k < 7; k++) {
            V3 port = f.pt(s * 15.6f, -8 - k * .5f, 5 + k);
            pen(COIL, metal * .61f);
            cyl(port, port + f.R * (s * .63f), .49f);
            glow(k == 2 ? ice * 2 : ORANGE * .82f);
            cyl(port + f.R * (s * .42f), port + f.R * (s * .5f), .51f);
            pen(M_PLAIN, steel * .31f, .12f, .26f);
            if (k == 2)
                glow(azure * .84f);
            f.cable(port + f.R * (s * .55f), f.pt(s * 39, -52 - k * 2, 3 * k), 7 + k * .58f,
                    .14f + k * .014f);
        }
    }
    lamp(o + Y * 6, ice * 475, {0, -1, 0}, -1, -1, 1);
    lamp(f.pt(0, -15, 15), azure * 7, {0, -1, 0}, -1, -1, 1);
}
static void route() {
    // A pair of recessed tracks leading from the lower edge to the city.
    auto path = [](float z) { return v3(-47 + .107f * z + 23 * sinf(z * .013f - 1.54f), 84, -z); };
    int k = 0;
    Rng r{364};
    float prev[2][4] = {};
    for (int z = 96; z < 755; z += 8, k++) {
        V3 a = path(z), b = path(z + 8);
        V3 u = norm(b - a);
        pen(CASING, steel * .26f);
        beam(a - u * .6f, b + u * .6f, 2.9f, 9.4f);
        if (k % 4 == 0) {
            pen(CASING, iron);
            box(a - Y * 40, {4.8f, 38, 1.22f});
        }
        for (float s : {-1.f, 1.f}) {
            V3 col = s < 0 ? ORANGE : ice;
            auto rail = [&](float x, float y, float h, float w) {
                V3 offset = X * x * s + Y * y;
                beam(a + offset - u * .17f, b + offset + u * .17f, h, w);
            };
            pen(LOUVER, iron * .7f);
            rail(8.9f, 2, 2.2f, .54f);
            pen(M_PLAIN, steel * .035f);
            rail(4.39f, 2.96f, .04f, 4.1f);
            glow(col * .88f);
            rail(8.25f, 3.45f, .12f, .11f);
            rail(.62f, 3.03f, .04f, .12f);
            for (int i = 0; i < 4; i++) {
                float inten = .18f + 3 * sq(sq(r.f())) + 6 * sq(sinf(k * .56f + i * 1.3f));
                float &last = prev[s > 0][i];
                pen(LANE, col * (k ? last : inten), 0);
                penEmis = col * inten;
                last = inten;
                rail(1.5f + i * 1.8f, 3.3f, .082f, .108f);
            }
            if (k % 4 == 0) {
                pen(CASING, iron);
                box(a + X * (9 * s), {1.27f, 5, 1.16f});
                glow(col * 3);
                box(a + X * (9 * s) + Y * 5, {1.05f, .29f, 1.05f});
                lamp(a + X * (9 * s) + Y * 5.5f, col * 51);
            }
        }
    }
}
// Coolant vessels sit in a service cradle. Tubes step down into the
// next bay, ending in narrow copper collars.
static void coolers() {
    Frame f(at(896, 427, 109), .45f);
    pen(SLOTS, iron);
    f.slab(0, -29, 0, 46, 58, 22);
    pen(CASING, iron);
    f.slab(0, -.67f, 0, 46, 1.35f, 23);
    for (int k = -1; k < 2; k++) {
        V3 o = f.pt(k * 13, 0, 0);
        auto tank = [&](float a, float b, float r) { cyl(o + Y * a, o + Y * b, r); };
        float h = k < 0 ? 8.1f : k > 0 ? 10 : 14;
        pen(COIL, metal * .27f, .12f, .24f);
        tank(0, h, 5.54f);
        for (int j = 0; j < 3; j++) {
            float y = .47f * j;
            pen(COIL, steel * .62f);
            tank(y, y + .24f, 5.93f);
            tank(h - y - .52f, h - y - .26f, 5.89f);
        }
        pen(COIL, iron);
        tank(h, h + .42f, 4.97f);
        glow(ORANGE * 3.18f);
        tank(h - 2.13f, h - 1.7f, 5.69f);
        glow(azure * 1.54f);
        tank(1.82f, 2.12f, 5.65f);
        pen(COIL, metal * .44f);
        tank(h + .42f, h + 1, 3.26f);
        for (int j = -2; j <= 2; j++) {
            V3 a = o + f.R * (j * .89f) + f.F * 6.27f;
            V3 b = a + Y * (h - 2.54f) - f.F * 1.4f, c = b + f.F * 3 - Y * 1.95f, d = c - Y * (h - 4);
            pen(M_PLAIN, metal * .53f, .19f, .26f);
            rcone(b, c, .38f, .38f);
            rcone(c, d, .38f, .38f);
            int seed = penSeed;
            pen(COIL, metal * .38f);
            cyl(d, d + Y * 1.45f, .53f);
            cyl(d, d + Y * .95f, .62f);
            penSeed = seed;
            for (float offset : {.55f, 1.23f, h - 5.38f}) {
                pen(M_PLAIN, metal * .62f);
                cyl(c - Y * offset, c - Y * (offset + .47f), .51f);
                glow(j == 0 ? ice : ORANGE * .37f);
                cyl(c - Y * offset, c - Y * (offset + .081f), .53f);
            }
        }
        for (float s : {-1.f, 1.f}) {
            V3 p = o + f.R * (5.83f * s);
            pen(LOUVER, iron);
            boxY(p + Y * h * .48f, {.5f, h * .52f, 2.12f}, f.yaw);
            glow(ice * 2);
            boxY(p + Y * (h + .03f), {.39f, .06f, 1.99f}, f.yaw);
        }
        lamp(o + Y * (h + 3) + f.F * 6, ORANGE * 139);
    }
    for (int i = -2; i <= 2; i++) {
        V3 p = f.pt(i * 10, -1.35f, 11.46f);
        pen(COIL, metal * .32f);
        for (float x : {-.38f, .38f})
            cyl(p + f.R * x, p + f.R * x - Y * 21, .29f);
        for (int j = 1; j <= 5; j++) {
            pen(LOUVER, iron);
            f.slab(i * 10, -4 * j, 11.43f, 1.72f, 1.33f, .93f);
        }
    }
    for (int i = 0; i < 20; i++) {
        float x = i * 2.25f - 21.4f;
        pen(CASING, steel * .42f);
        f.slab(x, -2, 11.7f, 1.9f, 3.12f, 1);
        if (i % 5 == 0) {
            glow(ice * 4.6f);
            f.slab(x, -1, 12.27f, 1.6f, .4f, .28f);
            lamp(f.pt(x, -1, 12.96f), azure * 36, {0, -1, 0}, .48f, .83f, .2f);
        }
        pen(M_PLAIN, iron);
        f.slab(x, 1, 10.9f, .11f, 2, .11f);
    }
    for (float y : {.78f, 2.f}) {
        pen(M_PLAIN, steel);
        f.slab(0, y, 10.9f, 45, .11f, .11f);
    }
}
static void transmitter(float x, float y, float z, float r) {
    V3 o = at(x, y, z);
    pen(COIL, iron);
    cyl(o - Y * 21, o - Y * 1.7f, r);
    for (int i = 0; i < 23; i++) {
        float a = i * 2 * PI / 23;
        V3 v = {cosf(a), 0, sinf(a)};
        pen(LOUVER, metal * .38f);
        boxY(o + v * r - Y * 5.5f, {r * .32f, 4.6f, r * .117f}, a);
    }
    glow(ice * 3);
    cyl(o - Y * 2.3f, o, r * .89f);
    cyl(o - Y * 6.6f, o - Y * 6.12f, r * 1.37f);
    lamp(o + Y * 3, azure * 276);
}
