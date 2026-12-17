// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

static const V3 pivot = v3(18, 18, 0);
static const V3 pole = norm(v3(-.745f, .54f, -.47f));
static const V3 sideArm = norm(cross(pole, up(1)));
static const V3 topArm = cross(sideArm, pole);
static const float radius = 8.7f, bend = .036f;
static V3 dish(float a, float r, float z = 0) {
    return pivot + (sideArm * cosf(a) + topArm * sinf(a)) * r + pole * (bend * r * r + z);
}
static float reach(int i) {
    i = (i + 60) % 60;
    if (i >= 7 && i <= 11)
        return 3.75f + 1.3f * h1(i);
    if (i == 6 || i == 12 || i == 23 || i == 27 || i == 28 || i == 29)
        return 5.1f + 2.9f * h1(i);
    return radius;
}
// Intersect the broken collector itself as a paraboloid. The radial ribs
// have their own depth, and can be seen standing proud of the remaining skin.
static float collector(V3 o, V3 d, float limit, V3 &normal, V3 &local) {
    V3 a = o - pivot;
    float u = dot(a, pole), v = dot(d, pole);
    float A = bend * (1 - v * v), B = bend * (dot(a, d) - u * v) - .5f * v, C = bend * (dot(a, a) - u * u) - u;
    float disc = B * B - A * C;
    if (disc < 0 || A < 1e-7f)
        return limit;
    for (float sign : {-1.f, 1.f}) {
        float t = (-B + sign * sqrtf(disc)) / A;
        if (t < .012f || t >= limit)
            continue;
        V3 q = a + d * t;
        float x = dot(q, sideArm), y = dot(q, topArm), r = sqrlen(x, y);
        if (r > radius)
            continue;
        float k = fr(atan2f(y, x) / tau) * 60;
        int ring = int(r * 1.1f);
        if (r > reach(int(k)) || (r > 3 && h2(int(k), ring) < .043f))
            continue;
        normal = norm(pole - (sideArm * x + topArm * y) * (2 * bend));
        if (dot(d, normal) > 0)
            normal = -normal;
        local = v3(k, r, dot(q, pole));
        return t;
    }
    return limit;
}
static void brokenDish() {
    Rng g{3030};
    pen(METAL, steel);
    cyl(pivot - pole * 1.75f, pivot + pole * .57f, 1.61f);
    // Sealed bearing, retaining flange and the exposed heads of the fasteners.
    V3 joint = pivot + pole * .57f;
    for (int j = 0; j < 3; j++) {
        V3 b = joint + pole * (.13f * j);
        pen(METAL, steel * (j == 1 ? .39f : 1.34f));
        cyl(b, b + pole * .132f, 1.32f - .32f * j);
    }
    for (int j = 0; j < 24; j++) {
        V3 b = joint + (sideArm * cosf(j * tau / 24) + topArm * sinf(j * tau / 24)) * 1.47f;
        pen(METAL, steel * 1.49f);
        cyl(b, b + pole * .11f, .079f);
    }
    for (int i = 0; i < 60; i++) {
        float a = tau * i / 60;
        float r = reach(i);
        float h = fmaxf(r, reach(i - 1));
        if (h < radius)
            h += g.f() * 1.3f;
        pen(METAL, steel * (.56f + .59f * g.f()));
        sweep([&](float t) { return dish(a, mixf(.83f, h, t), .026f); }, i % 3 ? .037f : .076f, 18);
        if (i % 3 == 0) {
            sweep([&](float t) { return dish(a, mixf(.5f, h, t), mixf(-1.55f, -.29f, t)); }, .089f, 18);
            for (int k = 0; k < 8; k++) {
                float t = k / 8.f;
                V3 p = dish(a, mixf(.5f, h, t), mixf(-1.55f, -.29f, t));
                V3 q = dish(a, mixf(.5f, h, t + .125f), mixf(-1.55f, -.29f, t + .125f));
                V3 b = dish(a, mixf(.5f, h, t + .0625f));
                cyl(p, b, .032f);
                cyl(b, q, .032f);
            }
        }
        for (int k = 1; k <= 9; k++) {
            float rr = k == 9 ? radius : k / 1.1f;
            if (rr > r)
                continue;
            sweep([&](float t) { return dish(a + tau / 60 * t, rr, .018f); }, k == 9 ? .103f : .024f, 4);
            if (k == 9) {
                sweep([&](float t) { return dish(a + tau / 60 * t, rr, -.25f); }, .067f, 4);
                cyl(dish(a, rr), dish(a, rr, -.28f), .062f);
                cyl(dish(a, rr, -.27f), dish(a + tau / 60, rr), .033f);
            }
        }
    }
    V3 hub = pivot + pole * 7.27f;
    for (int k = 0; k < 3; k++) {
        float a = tau * (k / 3.f + .013f);
        V3 end = hub + topArm * .14f;
        for (float s : {-1.f, 1.f}) {
            V3 p = dish(a + .054f * s, 7.96f);
            cyl(p, end + sideArm * (.14f * s), .059f);
            cyl(p, pole * .24f + p, .19f);
        }
        cyl(dish(a + .31f, 8.59f), hub, .021f);
    }
    for (int i = 0; i < 9; i++) {
        V3 p = hub + pole * ((i - 4) * .17f);
        cyl(p, p + pole * .17f, .29f + sq(cosf(i * .81f)) * .28f);
    }
    cyl(hub + pole * .5f, hub + pole * 1.68f, .09f);
    cable(hub, dish(4.1f, 8.6f), 2.1f, .034f);
    for (int i = 0; i < 7; i++) {
        V3 p = dish((27 + i * .32f) * tau / 60, 6.7f + g.f() * .55f);
        float len = 1.27f + 3.3f * g.f();
        sweep([&](float t) { return p - up(t * len) + sideArm * (.46f * sinf(5 * t + i) * t); },
              .012f + .022f * g.f(), 23);
    }
}
static void derelict() {
    Rng g{1771};
    V3 origin = pivot - up(pivot.y);
    auto center = [&](float y) { return origin + up(y) + v3(.053f, 0, .016f) * (18 - y); };
    auto tower = [&](float a, float r, float y) { return center(y) + spoke(a, r); };
    auto drum = [&](float y, float h, float r) {
        pen(METAL, steel * (.38f + .65f * g.f()));
        cyl(center(y), center(y + h), r);
    };
    drum(0, 5.5f, 5.1f);
    drum(4.88f, 2.37f, 4.6f);
    drum(6.83f, 5.2f, 1.8f);
    for (int k = 0; k < 3; k++) {
        drum(11.48f + k * .55f, .56f, 2.52f - .13f * k);
        drum(11.52f + k * .55f, .13f, 2.76f - .13f * k);
    }
    for (int i = 0; i < 24; i++) {
        float a = tau * i / 24;
        pen(METAL, steel * (.48f + .61f * g.f()));
        boxY(tower(a, 4.33f, 5.58f), v3(.34f, 1.75f, .49f), a);
        for (int k = 0; k < 6; k++)
            boxY(tower(a, 4.63f, 6.03f + .16f * k), v3(.17f, .041f, .455f), a);
        if (i % 3)
            continue;
        V3 p = tower(a, 4.21f, 6.8f), q = tower(a, 1.83f, 11.91f);
        beam(p, q, .22f, .35f);
        for (int j = 0; j < 8; j++)
            beam(mix(p, q, j / 8.f), mix(p, q, j / 8.f + .05f), .27f, .41f);
        cyl(p + spoke(a, .39f), q + spoke(a, .39f), .102f);
    }
    for (float s : {-1.f, 1.f}) {
        V3 p = center(12.7f) + sideArm * (s * 1.43f);
        V3 q = pivot - pole * 1.46f + sideArm * s;
        beam(p - up(.26f), q, .65f, .43f);
        cyl(q - sideArm, q + sideArm, .94f);
        cyl(q, p + spoke(.35f, 1.26f), .119f);
        for (int i = 0; i < 4; i++) {
            V3 a = q + sideArm * ((1 + i * .12f) * s);
            cable(a, tower(s < 0 ? 3.41f : 5.91f, 4, 6.44f) + up(i * .16f), 2.91f + g.f(), .051f);
        }
    }
    for (float y : {7.32f, 11.85f}) {
        float radius = y < 8 ? 5.55f : 3.18f;
        int count = y < 8 ? 46 : 28;
        drum(y, .19f, radius);
        for (int i = 0; i < count; i++) {
            if ((i >= count - 5 && y < 8) || (i > 13 && i < 17 && y > 8))
                continue;
            float a = i * tau / count;
            pen(METAL, steel * .76f);
            V3 b = tower(a, radius - .086f, y);
            cyl(b, b + up(.94f), .042f);
            for (float d : {.49f, .92f})
                sweep([&](float t) { return tower(a + t * tau / count, radius - .086f, y) + up(d); }, .033f, 4);
        }
    }
    // The service pier ends abruptly where two landings have fallen away.
    for (int i = 0; i < 13; i++) {
        V3 p = v3(20.3f, 3.7f, -5) + v3(1.07f, -.12f, -.27f) * i;
        pen(METAL, steel);
        if (i == 8 || i == 10)
            continue;
        V3 stride = v3(1.07f, -.12f, -.27f);
        for (int j = -2; j <= 2; j++) {
            pen(METAL, steel * (.54f + .51f * h2(i, j)));
            boxY(p + stride * (j * .2f), v3(.106f, .083f, 1.04f), -.24f);
        }
        pen(METAL, steel * .85f);
        boxY(p - up(.15f), v3(.16f, .089f, 1.07f), -.24f);
        for (float s : {-1.f, 1.f}) {
            V3 a = p + v3(.22f, 0, .93f) * s;
            cyl(a, a - up(5), .132f);
            cyl(a, a + up(.82f), .052f);
            for (float y : {-.24f, .14f, .78f})
                cyl(a + up(y), a + up(y + .063f), y > 0 ? .084f : .181f);
            if (i != 7 && i != 9 && i < 12) {
                for (float y : {.47f, .82f})
                    cyl(a + up(y), a + up(y) + stride, .029f);
                beam(a - up(.12f), a + stride - up(.12f), .084f, .079f);
                beam(a - up(1.36f), a + stride - up(.19f), .058f, .053f);
            } else {
                beam(a - up(.12f) - stride * .48f, a + stride * .52f - up(.12f), .079f, .08f);
            }
            if (i == 7 || i == 9)
                cable(a + up(.74f), a + stride * 2 + up(i == 7 ? .27f : .8f), .93f + .36f * s, .024f);
        }
    }
    V3 anchor = v3(29.6f, 0, 1.92f);
    for (int k = 0; k < 3; k++) {
        V3 end = anchor + v3(1.62f * k - 1.8f, 6.34f + g.f() * 3, 0);
        pen(METAL, steel);
        cyl(anchor + spoke(.4f, k), end, .13f);
        for (int i = 0; i < 4; i++) {
            V3 p = end - up(.21f * i);
            cyl(p, p + up(.088f), .25f);
            cable(p, tower(.01f, 2.54f, 12.76f - .12f * i), 3.27f + g.f() * 1.83f, .033f);
        }
    }
}
static void reef() {
    Rng g{802};
    for (int i = 0; i < 2350; i++) {
        float a = tau * g.f(), t = sqrtf(g.f());
        float radius = t * (1 + .16f * sinf(5 * a) + .093f * sinf(11 * a));
        V3 p = v3(18 + cosf(a) * radius * 16, 0, 1 + sinf(a) * radius * 10);
        float ridge = fbm2(p.x * .29f, p.z * .39f, 4);
        float h = .14f + sq(1 - t) * 11 + 2.93f * sq(ridge) * sm(1, .73f, t);
        float r = .11f + 1.18f * sq(g.f());
        basalt(p, r * .86f, r * 1.39f, h * (.5f + g.f() * .94f), .13f + g.f() * .69f, g);
    }
    for (int j = 0; j < 16; j++) {
        V3 o = j < 7 ? v3(33 + g.f() * 9, 0, -g.f() * 23) : v3(-5 + g.f() * 19, 0, -g.f() * 8);
        float h = .24f + g.f() * .78f;
        for (int i = 0; i < 47; i++) {
            float r = g.f();
            V3 p = o + spoke(tau * g.f(), r * 3.71f);
            basalt(p, .12f + g.f() * .59f, .64f, h * (1 - r) * (.38f + 1.3f * g.f()), g.f(), g);
        }
    }
}
