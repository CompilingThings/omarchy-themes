// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

static void lead(V3 a, V3 b, float sag, float width) {
    V3 last = a;
    pen(METAL, steel * .28f);
    for (int j = 1; j <= 32; j++) {
        float u = j / 32.f;
        V3 p = mix(a, b, u) - up(4 * sag * u * (1 - u));
        rcone(last, p, width, width);
        last = p;
    }
}

static void station() {
    Rng g{56123};
    float yaw = -.48f;
    V3 U = spoke(yaw, 1), W = cross(U, up(1));
    auto pos = [&](float x, float y, float z) { return U * x + up(y) + W * z; };
    auto block = [&](float x, float y, float z, float w, float h, float d) {
        boxY(pos(x, y, z), v3(w, h, d), yaw);
    };
    // Landing platform keyed into a natural island, with a timber quay.
    for (int i = 0; i < 1150; i++) {
        float phi = tau * g.f();
        float r = 5 + sqrtf(g.f()) * (2.73f + .65f * sinf(phi * 3) + .45f * sinf(phi * 7));
        V3 p = spoke(phi, r);
        float s = .076f + sq(g.f()) * 1.25f;
        float lift = s * (.78f + .41f * g.f());
        if (dot(p, W) < -5.12f && fabsf(dot(p, U) - 1.5f) < 2.1f)
            lift = fminf(lift, .58f);
        stone(p - up(.19f), s, fminf(lift, 1.06f), g);
        if (p.z > 1 && s > .86f && g.f() < .38f)
            fir(p + up(.35f), 1.75f + g.f() * 4.2f, g);
    }
    V3 frame = steel * .92f, wood = BRIGHT_MAGENTA * v3(.19f, .089f, .068f);
    pen(METAL, frame);
    cyl(up(-1), up(1.06f), 6.7f);
    for (float y : {.48f, .72f, 1.04f}) {
        glow(y > .9f ? amber * .7f : mint * .64f);
        band(up(y), 6.7f, .036f);
    }
    for (int j = 0; j < 52; j++) {
        float a = j * tau / 52;
        V3 p = spoke(a, 6.72f);
        pen(METAL, frame);
        boxY(p + up(.45f), v3(.22f, .66f, .124f), a);
        pen(BARK, wood * (.51f + g.f()));
        float x = (j - 25.5f) * .26f;
        float depth = sqrtf(sq(6.8f) - sq(x));
        block(x, 1.104f, 0, .126f, .063f, depth);
    }
    pen(METAL, frame * .46f);
    cyl(up(.66f), up(1.148f), 6.95f);
    pen(METAL, frame * 1.18f);
    band(up(1.144f), 6.95f, .051f);
    band(up(.78f), 6.96f, .037f);
    glow(amber * .34f);
    for (int i = 0; i < 33; i++)
        band(up(.926f), 6.96f, .029f, i * tau / 33, .026f);
    pen(METAL, frame);
    for (float side : {.81f, 2.19f})
        block(side, .48f, -9, .09f, .1f, 3.32f);
    for (int j = 0; j < 42; j++) {
        float z = -5.65f - j * .158f;
        pen(BARK, wood * (.66f + .66f * g.f()));
        block(1.5f, .63f, z, .88f, .066f, .076f);
        if (j % 10 == 0)
            for (float side : {.57f, 2.43f}) {
                V3 a = pos(side, 0, z);
                pen(METAL, frame);
                cyl(a - up(.45f), a + up(.92f), .105f);
                glow(amber * 2.72f);
                cyl(a + up(.91f), a + up(1.16f), .073f);
                pen(METAL, frame);
                cyl(a + up(1.163f), a + up(1.219f), .11f);
            }
    }
    for (int j = 0; j < 7; j++) {
        pen(BARK, wood);
        block(1.5f, 1.12f - .077f * j, -6.16f - .241f * j, 1, .065f, .133f);
        glow(amber * .49f);
        block(1.5f, 1.12f - .077f * j, -6.295f - .241f * j, .96f, .016f, .009f);
    }
    // A two-storey glazed gable. Draw the panes behind their timber reveals.
    pen(BARK, wood);
    for (int j = 0; j < 3; j++)
        block(.51f, 1.25f + j * .11f, -3.59f + j * .166f, .91f, .066f, .544f);
    block(0, 1.32f, 0, 3.98f, .21f, 2.9f);
    for (int j = -12; j <= 12; j++) {
        float x = j * .29f;
        float upper = 8.13f - 1.61f * fabsf(x);
        pen(GLASS, amber * (.88f + .24f * g.f()));
        block(x, (upper + 1.5f) * .5f, 0, .146f, (upper - 1.5f) * .5f, 2.64f);
    }
    for (int j = -6; j <= 6; ++j) {
        float x = j * .58f;
        float y = 7.98f - 1.61f * fabsf(x);
        pen(BARK, wood * 1.62f);
        block(x, (y + 1.5f) * .5f, -2.69f, .036f, (y - 1.5f) * .5f, .074f);
    }
    for (float y : {1.56f, 2.26f, 3.61f, 4.06f, 5.84f, 6.21f}) {
        pen(BARK, wood * 1.24f);
        block(0, y, -2.69f, (8.03f - y) * .62f, .054f, .068f);
    }
    pen(BARK, wood * .65f);
    block(.58f, 2.58f, -2.78f, .593f, 1.18f, .08f);
    glow(amber * 1.69f);
    block(.58f, 2.98f, -2.87f, .484f, .67f, .03f);
    pen(BARK, wood);
    block(.58f, 2.98f, -2.91f, .029f, .681f, .04f);
    block(.58f, 2.98f, -2.91f, .505f, .04f, .04f);
    block(.58f, 2.08f, -2.91f, .051f, .174f, .048f);
    for (float dir : {-1.f, 1.f}) {
        auto roof = [&](float z, float offset) {
            return std::make_pair(pos(0, 8.2f + offset, z), pos(4.46f * dir, 1.1f + offset, z));
        };
        pen(METAL, frame * 1.1f);
        auto [a, b] = roof(0, 0);
        beam(a, b, .145f, 3.5f);
        for (int j = 0; j < 28; j++) {
            auto [c, d] = roof(-3.44f + .252f * j, .255f);
            pen(METAL, frame * (.86f + .54f * g.f()));
            beam(c, d, .046f, .022f);
        }
        pen(BARK, wood * 1.35f);
        auto [c, d] = roof(-3.54f, .04f);
        beam(c, d, .206f, .084f);
        glow(amber * 1.2f);
        auto [e, f] = roof(-3.633f, -.048f);
        beam(e, f, .023f, .016f);
        pen(METAL, frame * 1.63f);
        block(4.46f * dir, 1.2f, 0, .14f, .21f, 3.55f);
    }
    pen(METAL, frame);
    block(0, 8.29f, 0, .171f, .15f, 3.67f);
    block(-1.18f, 7.36f, .81f, .362f, 1.33f, .42f);
    block(-1.18f, 8.65f, .81f, .45f, .113f, .52f);

    // Overhang flashing, finial, veranda railings and suspended bulbs.
    for (float x : {-1.f, 1.f}) {
        pen(METAL, frame * .33f);
        beam(pos(.0f, 8.18f, -2.99f), pos(4.46f * x, 1.08f, -2.99f), .18f, .509f);
        for (int j = 0; j < 7; j++) {
            V3 a = pos((j + .42f) * .639f * x, 8.2f - (j + .42f) * 1.012f, -3.43f);
            pen(METAL, frame);
            beam(a + up(.02f), a - up(.36f), .104f, .084f);
            glow(amber * .79f);
            sph(a - up(.36f), .052f);
        }
    }
    for (int j = 0; j < 2; j++) {
        float y = 5.31f + 1.48f * j;
        V3 a = pos((8.54f - y) * .628f, y, -1.45f), b = pos((8.54f - y) * .628f, y, 2.67f);
        pen(METAL, frame * .21f);
        beam(a, b, .056f, .065f);
        for (int k = 0; k < 6; k++)
            beam(a + W * (.81f * k) + up(.091f), a + W * (.81f * k) - up(.27f), .038f, .056f);
    }
    for (int j = 0; j < 3; j++) {
        float y = 1.72f + j * .31f;
        pen(METAL, frame * .37f);
        block(4.89f, y, .15f, .431f, .145f, .72f);
        for (int k = 0; k < 3; k++) {
            glow((k == 0 ? mint : aqua) * 1.02f);
            block(4.89f - .19f + k * .19f, y, -.581f, .071f, .048f, .027f);
        }
    }
    for (float x : {-2.65f, 2.62f}) {
        V3 base = pos(x, 1.15f, -3.31f);
        pen(BARK, wood * 2.1f);
        cyl(base, base + up(.46f), .305f);
        pen(METAL, frame * .37f);
        band(base + up(.43f), .315f, .054f);
        for (int k = 0; k < 66; k++) {
            float h = .23f + .49f * g.f();
            V3 a = base + up(.41f) + spoke(tau * g.f(), .242f * g.f());
            V3 b = a + spoke(tau * g.f(), .35f * g.f()) + up(h);
            pen(NEEDLES, GREEN * (.16f + .41f * g.f()));
            rcone(a, b - up(.13f), .035f, .059f);
            rcone(b - up(.21f), b, .065f, .007f);
        }
    }
    for (int j = 0; j <= 16; j++) {
        float x = (j - 8) * .49f;
        if (x > .1f && x < 2.64f)
            continue;
        pen(BARK, wood);
        block(x, 1.62f, -4.31f, .046f, .62f, .045f);
        if (j % 4 == 0) {
            glow(amber * 3);
            sph(pos(x, 2.26f, -4.31f), .13f);
        }
    }
    pen(BARK, wood);
    for (float y : {1.62f, 2.16f}) {
        block(-1.99f, y, -4.31f, 2.05f, .06f, .068f);
        block(3.39f, y, -4.31f, .596f, .06f, .068f);
    }
    for (float x : {-4.36f, 4.36f}) {
        pen(METAL, frame);
        block(x, 2.67f, -3.5f, .084f, 1.52f, .084f);
        V3 a = pos(x, 4.19f, -3.5f), b = pos(0, 6.55f, -3.8f);
        if (x < 0)
            beam(pos(0, 6.55f, -2.7f), b, .039f, .049f);
        lead(a, b, 1.18f, .017f);
        for (int k = 0; k < 11; k++) {
            float t = k / 11.f;
            glow(amber * (1.6f + 2.4f * g.f()));
            sph(mix(a, b, t) - up(4.72f * t * (1 - t) + .04f), .071f);
        }
    }
    // The bracketed antenna and its three stays.
    V3 m = pos(4.96f, 0, 1.91f);
    pen(METAL, frame);
    cyl(m, m + up(4.21f), .53f);
    cyl(m + up(4), m + up(11.76f), .178f);
    cyl(m + up(11.3f), m + up(13.8f), .054f);
    for (int j = 0; j < 12; j++) {
        float y = 1.41f + .22f * j;
        glow((j % 4 == 0 ? aqua : mint) * .76f);
        cyl(m + up(y), m + up(y + .1f), .542f);
    }
    for (int k = 0; k < 3; k++) {
        V3 s = spoke(tau * k / 3, .23f);
        pen(METAL, frame * 1.7f);
        cyl(m + s * 2 + up(4), m + s + up(10.14f), .063f);
        V3 post = pos(k == 1 ? -3.45f : (k == 0 ? 5.44f : 4.75f), 1.13f, k == 0 ? -3.7f : 4.8f);
        V3 anchor = k == 1 ? pos(0, 8.44f, 2.7f) : post + up(.63f);
        lead(m + s + up(9.71f), anchor, k == 1 ? .81f : .37f, .017f);
        if (k != 1) {
            cyl(post, anchor, .113f);
            glow(mint);
            sph(anchor, .099f);
        }
    }
    for (int k = 0; k < 9; k++) {
        V3 r = spoke(k * tau / 9, .53f);
        pen(METAL, frame * .43f);
        cyl(m + r + up(1.22f), m + r + up(4.36f), .081f);
        V3 end = m + r * .52f + up(9.98f);
        cyl(m + r + up(4.28f), end, .054f);
        glow((k % 3 == 0 ? aqua : mint) * 1.27f);
        cyl(m + r * 1.11f + up(4.28f), end + r * .09f, .019f);
    }
    for (int k = 0; k < 12; k++) {
        float y = 4.3f + .43f * k;
        float r = .67f - k * .027f;
        V3 c = m + up(y);
        pen(METAL, frame);
        cyl(c, c + up(.127f), r);
        if (k % 3 == 0) {
            glow(k % 2 == 0 ? aqua : emerald);
            band(c + up(.153f), r, .03f);
        }
    }
    pen(METAL, frame * 1.5f);
    for (int k = 0; k < 4; k++)
        cyl(m + up(11.27f + k * .2f), m + up(11.34f + k * .2f), .328f);
    glow(emerald * 5);
    band(m + up(11.4f), 1.13f, .028f);
    for (int j = 0; j < 6; j++) {
        V3 c = m + up(11.4f);
        V3 s = spoke(j * tau / 6, 1.13f);
        pen(METAL, frame * 2.38f);
        cyl(c - up(.36f), c + s, .032f);
        cyl(c + s, c + s + up(.69f), .036f);
        glow(mint * 2);
        sph(c + s + up(.69f), .055f);
    }
    cyl(m + up(13.59f), m + up(14.01f), .076f);
    sph(m + up(14.01f), .152f);
    flare(m + up(14.01f), mint, .32f, 1.42f);
    flare(pos(-1.96f, 2.27f, -4.31f), amber, .102f, .46f);
    flare(pos(.48f, 3.81f, -2.93f), amber, .66f, .23f);
    flare(pos(-.82f, 5.66f, -2.74f), amber, .27f, .34f);
}
