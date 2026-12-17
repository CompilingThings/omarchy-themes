// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The transit register consists of a pair of milled digit channels with
// inclined corners. Lay the strokes down in the local plane of its face.
static void registerFace(V3 p, V3 side, V3 outward, float yaw, int id) {
    auto tile = [&](float x, float y, float z, float w, float h, float d) {
        boxY(p + side * x + up(y) + outward * z, v3(w, h, d), yaw);
    };
    armour(.37f);
    tile(0, 0, .08f, 2.74f, 2.17f, .48f);
    armour(.88f);
    tile(0, 0, .43f, 2.55f, 1.94f, .18f);
    armour(.061f);
    tile(0, 0, .59f, 2.48f, 1.85f, .11f);
    for (int sign : {-1, 1}) {
        armour(1);
        tile(0, sign * 2.04f, .44f, 2.74f, .064f, .33f);
        glow(cool * 1.2f);
        tile(0, sign * 1.96f, .674f, 2.36f, .026f, .01f);
        for (int j = 0; j < 23; j++) {
            if (j % 5 == 1)
                glow(ice * .66f);
            else
                armour(.78f);
            tile(sign * 2.63f, j * .152f - 1.67f, .649f, .08f, .041f, .092f);
        }
    }
    auto glyph = [&](float center, std::initializer_list<std::pair<float, float>> path) {
        bool start = true;
        V3 last{};
        for (auto xy : path) {
            V3 q = p + outward * .706f + side * (center + xy.first) + up(xy.second);
            if (!start)
                rcone(last, q, .135f, .135f);
            last = q;
            start = false;
        }
    };
    glow(mix(ice, mint, .41f) * 1.75f);
    glyph(-.98f, {{.55f, 1.09f},
                  {.37f, 1.24f},
                  {-.37f, 1.24f},
                  {-.65f, .96f},
                  {-.65f, -.96f},
                  {-.37f, -1.24f},
                  {.37f, -1.24f},
                  {.65f, -.96f},
                  {.65f, -.29f},
                  {.37f, -.01f},
                  {-.65f, -.01f}});
    if (!id) {
        glyph(.98f,
              {{.39f, -1.24f}, {.39f, 1.24f}, {.21f, 1.24f}, {-.77f, -.24f}, {-.77f, -.34f}, {.78f, -.34f}});
    } else if (id == 1) {
        glyph(.98f, {{-.62f, 1.07f},
                     {-.41f, 1.24f},
                     {.37f, 1.24f},
                     {.65f, .96f},
                     {.65f, .25f},
                     {.37f, 0},
                     {-.18f, 0},
                     {.37f, 0},
                     {.65f, -.25f},
                     {.65f, -.96f},
                     {.37f, -1.24f},
                     {-.41f, -1.24f},
                     {-.62f, -1.07f}});
    } else {
        glyph(.98f, {{-.65f, .77f},
                     {-.65f, .96f},
                     {-.37f, 1.24f},
                     {.37f, 1.24f},
                     {.65f, .96f},
                     {.65f, .37f},
                     {.39f, .08f},
                     {-.4f, -.37f},
                     {-.65f, -.65f},
                     {-.65f, -1.24f},
                     {.65f, -1.24f}});
    }
}

static void relay(int i) {
    V3 p = first + interval * i;
    Rng g{unsigned(393 + i)};
    float yaw = i == 0 ? .16f : -.32f;
    V3 side = spoke(yaw, 1), fwd = spoke(yaw - PI / 2, 1);
    auto point = [&](float x, float h, float z) { return p + up(h) + side * x + fwd * z; };
    auto shell = [&](float x, float h, float z, float w, float sy, float sz) {
        boxY(point(x, h, z), v3(w, sy, sz), yaw);
    };
    for (int k = 0; k < (i < 3 ? 553 : 84); k++) {
        float a = g.f() * tau, radius = 4.83f + 3.57f * g.f();
        float high = (.34f + 1.9f * g.f()) * (9 - radius) * .45f;
        V3 o = p + spoke(a, radius + .77f * sinf(a * 6 + i));
        if (g.f() < .75f)
            basalt(o, .22f + .61f * g.f(), high, g);
        else {
            cabins(.6f, cool * (.31f + .71f * g.f()));
            boxY(o + up(high * .58f), v3(.24f + .22f * g.f(), high * .72f, .52f), a);
            glow(cool * (1.62f * g.f() + .41f));
            boxY(o + up(high * 1.28f), v3(.31f, .017f, .52f), a);
            armour(.61f);
            boxY(o + up(high * 1.34f), v3(.28f, .083f, .49f), a);
            boxY(o + up(high * 1.38f), v3(.11f, .12f, .31f), a);
            if (g.f() < .34f) {
                V3 b = o + up(high * 1.4f + .45f + .8f * g.f());
                cyl(o + up(high), b, .026f);
                glow(ice * (1.74f * g.f()));
                sph(b, .037f);
            }
        }
    }
    // Vary the breakwaters and give the exposed pontoons their own aerials.
    for (int k : {-1, 1}) {
        float dist = (6.13f + 1.05f * g.f()) * k;
        V3 root = point(dist, 0, -.51f);
        float h = 4.37f + 4.42f * g.f();
        cabins(.7f, cool * .66f);
        boxY(root + up(h * .3f), v3(.53f, h * .43f, .66f), yaw);
        for (int j = 0; j < 3; j++) {
            float y = .73f * h - .36f * j;
            armour(.61f);
            boxY(root + up(y), v3(.74f, .092f, .84f), yaw);
            glow(cool * (.41f + 1.25f * g.f()));
            boxY(root + up(y - .14f), v3(.62f, .041f, .76f), yaw);
        }
        V3 top = root + up(h + 1.26f);
        armour(.66f);
        cyl(root + up(.72f * h), top, .052f);
        for (int j = 1; j <= 6; j++)
            cyl(top - up(.26f * j), top - up(.26f * j - .08f), .131f);
        glow(cool * 4.71f);
        sph(top, .094f);
        if (!i)
            flare(top, cool, .18f, .69f);
        for (int j = 0; j < 5; j++) {
            V3 a = top - up(.25f + .27f * j);
            V3 b = point(k * 2.41f, 13.94f - .21f * j, -.79f);
            V3 q = a;
            if (j == 2)
                glow(aqua * .74f);
            else
                armour(.57f);
            float sag = 2.16f + 1.03f * g.f();
            for (int s = 1; s <= 24; s++) {
                float t = s / 24.f;
                V3 next = mix(a, b, t) - up(4 * sag * t * (1 - t));
                rcone(q, next, .018f, .018f);
                q = next;
            }
        }
    }
    armour(.36f);
    cyl(p - up(2), p + up(3.9f), 5.13f);
    for (int j = 0; j < 8; j++) {
        V3 c = p + up(2.4f + .44f * j);
        float r = 4.95f - .18f * j;
        armour(.62f);
        cyl(c, c + up(.32f), r);
        glow(cool * .91f);
        cyl(c + up(.32f), c + up(.45f), r - .12f);
    }
    cabins(.35f, cool * .76f);
    shell(0, 9.01f, 0, 2.36f, 4.81f, 1.91f);
    shell(0, 14.15f, 0, 2.1f, 2.24f, 1.79f);
    for (int sign : {-1, 1}) {
        cabins(.66f, cool);
        shell(sign * 2.52f, 8.83f, 0, .42f, 4.73f, 1.64f);
        armour(.46f);
        shell(sign * 2.91f, 9, 0, .15f, 5.14f, 1.37f);
        glow(cool * 1.61f);
        shell(sign * 2.84f, 9.46f, 1.64f, .049f, 3.83f, .067f);
        for (int k = 0; k < 4; k++) {
            float dist = sign * (2 + k * .21f);
            float h = 8.9f + .69f * g.f();
            armour(.73f);
            shell(dist, 6, 2.1f, .089f, h - 6, .18f);
            glow(cool * .8f);
            shell(dist, 6.89f, 2.3f, .024f, h - 7, .037f);
        }
    }
    for (int k = 0; k < 13; k++) {
        float a = k * tau / 13 + yaw;
        V3 arm = spoke(a, 1), ortho = spoke(a + PI / 2, 1);
        V3 x = p + arm * 6.24f + up(.9f), y = p + arm * 2.47f + up(9.28f);
        armour(.47f);
        int body = beam(x, y, .64f, .51f);
        V3 offset = prims[body].Vv * .647f;
        for (int j = 0; j < 23; j++) {
            float t = .041f * j + .03f;
            V3 loc = mix(x, y, t) + offset;
            V3 next = mix(x, y, t + .027f) + offset;
            armour(.78f);
            beam(loc, next, .066f, .38f);
            if (g.f() < .51f) {
                glow(cool * (.58f + sq(g.f())));
                V3 off = offset * .11f + ortho * -.21f;
                beam(loc + off, mix(loc, next, .34f) + off, .01f, .071f);
            }
        }
        for (float s : {-1.f, 1.f}) {
            V3 off = ortho * s * .52f;
            armour(.76f);
            int id = beam(x + off, y + off, .74f, .12f);
            V3 face = off + prims[id].Vv * .742f;
            glow(cool * (1 + g.f()));
            beam(x + face, y + face, .026f, .03f);
            for (int j = 0; j < 9; j++) {
                armour(.88f);
                beam(mix(x, y, .08f + j * .1f) + off, mix(x, y, .105f + j * .1f) + off, .81f, .16f);
            }
        }
    }
    for (int k = 0; k < 3; k++) {
        float y = 9.02f + 4.8f * k, w = 3.07f - k * .22f;
        if (k == 2)
            y = 15.92f;
        armour(.56f);
        shell(0, y, 0, w, .21f, 2.34f);
        glow(k ? emerald * .85f : cool);
        shell(0, y - .25f, 0, w - .15f, .054f, 2.24f);
        armour(.68f);
        shell(0, y + .16f, 0, w + .1f, .069f, 2.51f);
        if (i < 3)
            for (int side : {-1, 1}) {
                V3 a = point(-w, y + .21f, side * 2.44f), b = a + spoke(yaw, 2 * w);
                for (int j = 0; j <= 20; j++) {
                    V3 v = mix(a, b, j * .05f);
                    cyl(v, v + up(.26f), .015f);
                }
                for (int j = 1; j <= 2; j++)
                    cyl(a + up(j * .13f), b + up(j * .13f), .014f);
            }
    }
    if (i < 3)
        registerFace(point(0, 11.54f, 1.91f), side, fwd, yaw, i);
    for (int k = 0; k < 29; k++) {
        float h = 14.11f + .187f * k;
        float r = 1.79f - .031f * k;
        armour(.61f);
        cyl(p + up(h), p + up(h + .12f), r);
        glow(charge * (.29f + sq(g.f()) * 2.4f));
        cyl(p + up(h + .12f), p + up(h + .19f), r - .094f);
    }
    for (int k = 0; k < 8; k++) {
        float a = yaw + (k + .33f) * tau / 8;
        V3 arm = spoke(a, 1), ortho = spoke(a + PI / 2, 1);
        float high = k < 5 ? 23.14f + g.f() * 2.03f : 18.83f + g.f() * 1.28f;
        V3 x = p + arm * 1.68f + up(15.41f), y = p + arm * 2.39f + up(18.66f), z = p + arm * 2.71f + up(high);
        armour(.48f);
        beam(x, y, .37f, .25f);
        beam(y, z, .218f, .24f);
        for (int j = 0; j < 9; j++) {
            float t = .081f + .084f * j;
            armour(.67f);
            V3 low = mix(x, y, t), high = mix(x, y, t + .051f);
            beam(low, high, .392f, .22f);
            if (j % 3 == 0) {
                glow(mint);
                beam(low, mix(low, high, .21f), .396f, .18f);
            }
        }
        for (int j = 0; j < 4; j++) {
            float t = .08f + j * .2f;
            armour(.7f);
            beam(mix(y, z, t), mix(y, z, t + .034f), .28f, .29f);
        }
        for (int j : {-1, 1}) {
            V3 off = ortho * (.251f * j);
            glow(emerald * 1.88f);
            beam(x + off, y + off, .088f, .031f);
            beam(y + off, z + off, .056f, .022f);
            armour(.76f);
            V3 antenna = z + off + up(.32f + .96f * g.f());
            cyl(z + off - up(.4f), antenna, .041f);
            glow(charge * 5.2f);
            sph(antenna, .079f);
        }
        armour(.81f);
        boxY(z, v3(.28f, .15f, .31f), a);
        if (i < 3 && (k < 4 || k == 7)) {
            for (int j = 0; j < 4; j++) {
                V3 q = p + arm * (5.18f + j * .29f) + up(2.5f);
                for (int s = 1; s <= 28; s++) {
                    float t = s / 28.f;
                    V3 w = p + arm * (3.25f + sq(1 - t) * (1.93f + j * .29f)) + up(mixf(2.5f, 13.8f, t));
                    armour(.54f);
                    if (j == 2 && s % 4)
                        glow(cool * .72f);
                    rcone(q, w, .036f, .036f);
                    q = w;
                }
            }
        }
    }
    for (int j = 0; j < 44; j++) {
        V3 r = spoke(g.f() * tau, .13f + 1.35f * g.f());
        glow(charge * (.58f + 3.84f * sq(g.f())));
        rcone(p + r + up(18.14f), p + r * .39f + up(21 + 1.16f * g.f()), .046f, .017f);
    }
    glow(charge * 3.5f);
    cyl(p + up(19), p + up(tip), .19f);
    glow(ice * 17);
    sph(p + up(tip), .53f);
    for (int k = 0; k < 21; k++) {
        glow(charge * (1.3f + g.f()));
        band(p + up(19.9f), 3.26f, .028f, k * tau / 21, .032f);
    }
    for (int k = 0; k < (i < 4 ? 450 : 24); k++) {
        V3 q = p + spoke(tau * g.f(), 1 + g.f() * 2.9f) + up(18.3f + g.f() * 6);
        glow(mix(ice, charge, g.f()) * 3.8f);
        rcone(q, q + up(.024f + .31f * sq(g.f())), .017f, .008f);
    }
    flare(p + up(tip), charge, .94f, 1.2f / (1 + .55f * i));
}
