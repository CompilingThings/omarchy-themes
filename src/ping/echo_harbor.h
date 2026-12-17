// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The iris is tilted towards the approaching signal. A broad yoke takes its
// weight, with return lines from the upper trunnions to the power station.
static void iris() {
    Rng g{5021};
    V3 u = spoke(.29f, 1), v = up(1), w = cross(u, v);
    auto at = [&](float a, float r, float z = 0.f) { return eye + (u * cosf(a) + v * sinf(a)) * r + w * z; };
    auto halo = [&](float r, float z, float width, float start = 0.f, float length = tau) {
        sweep([&](float f) { return at(start + length * f, r, z); }, width, 2 + int(r * length * 4.3f));
    };
    V3 base = eye - up(22);
    auto deck = [&](float y, float h, float r, V3 color, float gain) {
        pen(METAL, color);
        cyl(base + up(y), base + up(y + h), r);
        glow(aqua * gain);
        band(base + up(y + h - .07f), r + .008f, .043f);
    };
    deck(-1, 6, 7, steel * .6f, .85f);
    for (int i = 0; i < 17; i++) {
        float y = 4 + i * .52f;
        float r = 2.24f + 4.51f * sq(1 - i / 17.f);
        deck(y, .53f, r, steel * (.35f + .34f * g.f()), .24f + 1.32f * sq(g.f()));
        for (int k = 0; k < 40; k++) {
            float a = tau * k / 40;
            pen(METAL, steel * .83f);
            boxY(base + spoke(a, r) + up(y + .19f), v3(.17f, .19f, .071f), a);
        }
    }
    // Three feed pipes share each channel down the sloped exterior.
    for (int i = 0; i < 10; i++) {
        float a = .17f + i * tau / 10;
        for (int j = -1; j <= 1; j++) {
            auto point = [&](float t) {
                float r = 2.49f + 4.51f * sq(1 - t);
                return base + spoke(a + j * .039f, r) + up(4.01f + t * 8.92f);
            };
            pen(METAL, steel * 1.4f);
            if (!j)
                glow(aqua * 1.41f);
            sweep(point, .059f, 36);
            for (int k = 0; k < 9; k++) {
                float t = k / 9.f;
                pen(METAL, steel);
                cyl(point(t), point(t + .016f), .094f);
            }
        }
        V3 foot = base + spoke(a, 7.01f);
        pen(METAL, steel * .89f);
        boxY(foot + up(2.21f), v3(.24f, 2.37f, .38f), a);
        for (int s : {-1, 1}) {
            V3 p = foot + spoke(a + s * .91f, .42f);
            glow(aqua * 1.6f);
            cyl(p + up(.27f), p + up(4.18f), .036f);
        }
    }
    // The slot through the centre carries a stream of returning light.
    deck(11.5f, 1.94f, 1.96f, steel, .83f);
    for (int i = 0; i < 10; i++)
        deck(12.3f + i * .19f, .13f, 1.85f - .09f * i, steel, 1.3f);
    for (int i = 0; i < 47; i++) {
        float a = g.f() * tau;
        float r = .67f * g.f();
        glow(mix(aqua, ice, g.f()) * (.62f + g.f() * 3.1f));
        cyl(base + spoke(a, r) + up(13.4f), eye + spoke(a, .24f * r), .012f + .042f * g.f());
    }
    for (int s : {-1, 1}) {
        V3 q = u * float(s);
        V3 foot = base + q * 4.5f + up(2), knee = base + q * 7.7f + up(13), tip = eye + q * 8.5f;
        for (V3 offset : {w * .51f, -w * .51f}) {
            for (int i = 0; i < 2; i++) {
                V3 a = (i ? knee : foot) + offset, b = (i ? tip : knee) + offset;
                pen(CITY, steel * .7f);
                penEmis = aqua * .66f;
                beam(a, b, .59f, .29f);
                for (int j = 0; j < 13; j++) {
                    float t = j / 13.f;
                    pen(METAL, steel * (.65f + g.f() * .54f));
                    beam(mix(a, b, t), mix(a, b, t + .021f), .66f, .34f);
                }
                glow(aqua * 2);
                rcone(a + offset * .7f, b + offset * .7f, .055f, .055f);
            }
        }
        pen(METAL, steel);
        cyl(tip - w, tip + w, 1.03f);
        cyl(tip - q * 1.6f, tip + q * 1.44f, .49f);
        glow(aqua * 2);
        cyl(tip - w * 1.1f, tip - w, .64f);
        pen(METAL, steel * .5f);
        cyl(tip - w * 1.17f, tip, .49f);
        for (int k = 0; k < 6; k++) {
            V3 a = tip + q * (.81f + .08f * k), b = base + q * (14 + .16f * k) + up(3.8f) + w * 4;
            pen(METAL, steel);
            if (k == 1 || k == 5)
                glow(aqua * .79f);
            cable(a, b, 3.41f + .28f * k, .027f);
            pen(METAL, steel);
            cyl(b - up(4), b + up(.26f), .13f);
        }
        pen(METAL, steel * .69f);
        cyl(knee - w, knee + w, .84f);
        // Retaining rings, bolts and cap on each end of the hydraulic yoke.
        for (V3 pivot : {knee, tip}) {
            V3 cap = pivot - w * 1.18f;
            pen(METAL, steel * .51f);
            cyl(cap, pivot, .37f);
            pen(METAL, steel * 1.32f);
            cyl(cap - w * .065f, cap, .26f);
            for (int j = 0; j < 18; j++) {
                float a = tau * j / 18;
                V3 b = pivot + (u * cosf(a) + v * sinf(a)) * .75f;
                pen(METAL, steel * 1.41f);
                cyl(b - w, b - w * 1.05f, .056f);
                if (j % 3 == 0) {
                    glow(aqua * 1.11f);
                    sph(b - w * 1.062f, .029f);
                }
            }
            glow(aqua * .91f);
            sweep([&](float f) { return pivot - w * 1.023f + (u * cosf(f * tau) + v * sinf(f * tau)) * .58f; },
                  .027f, 54);
        }
        for (int k = 0; k < 5; k++) {
            V3 a = tip + q * (.58f + .175f * k);
            float y = 1.75f + g.f() * 2.52f;
            pen(METAL, steel * .93f);
            cyl(a, a + up(y), .055f);
            glow(aqua * 2.4f);
            cyl(a + up(y), a + up(y + .25f), .047f);
        }
    }
    pen(METAL, steel * .72f);
    halo(7.15f, 0, .42f);
    halo(6.31f, -.02f, .16f);
    halo(7.64f, .33f, .091f);
    for (int i = 0; i < 96; i++) {
        float a = i * tau / 96;
        bool lock = i % 8 == 0;
        pen(METAL, steel * (.45f + g.f() * .8f));
        beam(at(a, lock ? 5.91f : 6.45f), at(a, lock ? 7.96f : 7.39f), .116f, lock ? .66f : .53f);
        halo(7.22f, -.43f, .17f, a, .049f);
        pen(METAL, steel * .58f);
        cyl(at(a, 7.21f, -.56f), at(a, 7.21f, -.68f), .091f);
        glow(aqua * (.62f + g.f() * 2));
        halo(6.72f, -.28f, .056f, a, .061f);
        if (lock) {
            halo(7.92f, -.18f, .062f, a - .042f, .084f);
            cyl(at(a, 6.21f, -.69f), at(a, 7.55f, -.69f), .045f);
        } else if (i % 4)
            cyl(at(a, 6.26f, -.56f), at(a, 6.52f, -.56f), .027f);
        if (i % 3)
            halo(7.49f, -.52f, .036f, a, .048f);
    }
    glow(aqua * 2.96f);
    halo(6.08f, -.22f, .072f);
    halo(5.86f, -.28f, .018f);
    // Interrupted bands run around the floating core at several depths.
    for (int k = 0; k < 4; k++) {
        float r = 2.15f + .89f * k;
        for (int i = 0; i < 17; i++) {
            float a = i * tau / 17 + k * .12f;
            glow(aqua * (.5f + g.f() * 3));
            halo(r, .65f - k * .36f, .018f + g.f() * .047f, a, .22f + g.f() * .146f);
            glow(ice * 2);
            if (g.f() < .42f)
                halo(r - .17f, .65f - k * .36f, .012f, a, .057f);
        }
    }
    glow(ice * 18);
    sph(eye, 1.02f);
    flare(eye, aqua, 1.41f, 1.58f);
    for (int i = 0; i < 650; i++) {
        float a = g.f() * tau, r = 1.55f + g.f() * 7.45f;
        V3 p = at(a, r, (g.f() - .5f) * 3);
        glow(mix(aqua, ice, g.f() * .61f) * (.65f + g.f() * 3.62f));
        rcone(p, p + up(.042f + .25f * sq(g.f())), .016f, .009f);
    }
}
static void harbor() {
    Rng g{912};
    for (int j = 0; j < 4; j++) {
        float x0[] = {12, -2, 25, 4}, z0[] = {0, 1, 2, -9}, ht[] = {11, 8, 11, 5}, radius[] = {17, 12, 11, 11};
        for (int i = 0; i < 710; i++) {
            float a = g.f() * tau, t = sqrtf(g.f()),
                  r = radius[j] * t * (1 + .13f * sinf(a * 5) + .09f * sinf(a * 9));
            V3 o = v3(x0[j] + cosf(a) * r, 0, z0[j] + sinf(a) * r * .81f);
            float yaw = -.42f + .09f * j;
            float h = ht[j] * (.1f + .92f * sq(1 - t)) * (.39f + .92f * g.f());
            float w = .14f + .69f * sq(g.f());
            if (i < 548) {
                basalt(o, w * 1.45f, w * 1.15f, h * .87f, yaw + .79f * g.f(), g);
                continue;
            }
            float l = w * (.74f + 1.13f * g.f());
            h *= .97f + .93f * g.f();
            if (j == 0)
                h = fminf(h, 6.1f + .8f * sinf(a));
            V3 hue = mix(aqua, BRIGHT_BLUE, .68f * sq(g.f()));
            pen(CITY, steel * (.34f + .81f * g.f()));
            penEmis = hue * (.37f + g.f() * 1.27f);
            boxY(o + up((h - 1) * .5f), v3(w, (h + 1) * .5f, l), yaw);
            if (h < 1.5f)
                continue;
            pen(METAL, steel * .68f);
            boxY(o + up(h + .045f), v3(w * 1.12f, .06f, l * 1.13f), yaw);
            boxY(o + up(h + .18f), v3(w * .72f, .11f, l * .66f), yaw);
            if (h > 4) {
                for (int s : {-1, 1}) {
                    V3 p = o + spoke(yaw, s * .94f * w) - spoke(yaw + PI * .5f, l);
                    pen(METAL, steel * 1.31f);
                    boxY(p + up(h * .5f), v3(.042f, h * .5f, .066f), yaw);
                    glow(hue * .41f);
                    p = p - spoke(yaw + PI * .5f, .071f);
                    cyl(p + up(.31f * h), p + up(.91f * h), .016f);
                }
            }
            if (g.f() < .69f) {
                V3 q = o + up(h);
                float high = .46f + 1.69f * g.f();
                pen(METAL, steel * .69f);
                cyl(q, q + up(high), .036f);
                for (int j = 0; j < 3; j++)
                    cyl(q + up(high - .09f * j - .06f), q + up(high - .09f * j - .024f), .079f);
                glow(hue * 1.4f);
                sph(q + up(high), .064f);
            }
        }
    }
    for (int i = 0; i < 37; i++) {
        float x = (g.f() - .5f) * 220, z = 34 + g.f() * 61;
        float rad = 3 + g.f() * 7;
        for (int k = 0; k < 70; k++) {
            float a = g.f() * tau, r = g.f();
            V3 p = v3(x, 0, z) + spoke(a, r * rad);
            float h = .4f + sq(1 - r) * rad * g.f();
            pen(CITY, steel * .39f);
            penEmis = mix(dusk, aqua, g.f()) * .32f;
            boxY(p + up((h - 1) * .5f), v3(.49f, (h + 1) * .5f, .4f), .19f);
            if (k % 4 == 0) {
                pen(METAL, steel);
                cyl(p + up(h), p + up(h + 1.9f), .048f);
                glow(aqua * 1.16f);
                sph(p + up(h + 1.9f), .103f);
            }
        }
    }
}
