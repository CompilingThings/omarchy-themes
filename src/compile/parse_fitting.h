// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace parse {
static void drum(V3 p, V3 n, V3 v, float r) {
    V3 u = cross(n, v);
    auto P = [&](float t) { return p + n * (r * t); };
    auto drumPiece = [&](float a, float b, float d, V3 c) {
        plate(c);
        cyl(P(a), P(b), d * r);
    };
    drumPiece(-1.52f, 1.52f, 1.13f, iron);
    drumPiece(1.49f, 1.68f, 1.21f, enamel);
    drumPiece(1.62f, 1.71f, .97f, ink);
    drumPiece(1.68f, 1.86f, .54f, steel);
    drumPiece(1.81f, 1.91f, .36f, iron);
    for (int i = 0; i < 32; ++i) {
        float a = PI * i / 16;
        V3 d = u * sinf(a) + v * cosf(a), t = cross(d, n);
        V3 q = P(1.68f) + d * (r * 1.08f);
        plate(i % 4 ? iron : zinc);
        cube(q, {r * .065f, r * .043f, r * .073f}, d, t, n);
        plate(iron);
        cube(P(.32f) + d * (r * 1.18f), {r * .079f, r * .063f, r * .92f}, d, t, n);
        if (i % 4 != 1) {
            V3 z = P(1.717f) + d * (r * .84f);
            line(z - t * (.062f * r), z + t * (.062f * r), .021f * r, i % 2 ? heat * 4.f : ORANGE * 1.41f);
        }
    }
    dotlamp(P(1.91f), r * .088f, ORANGE * 5);
}

// Fixed pivot, counterweight, lattice boom and paired falls on the grapple.
static void crane(V3 foot, V3 swivel, V3 tip, V3 hook, float w) {
    V3 u = norm(tip - swivel), n = norm(cross(Y, u)), v = cross(u, n);
    if (dot(n, swivel) > 0)
        n = -n;
    V3 crown = swivel + Y * (5.1f * w) - u * (2.47f * w);
    V3 base = foot + u * (1.6f * w);
    ram(base, swivel, n, w * 1.33f);
    drum(swivel, n, v, 1.71f * w);
    drum(base, n, v, 1.6f * w);
    auto bar = [&](V3 p, V3 size, V3 c) {
        plate(c);
        cube(p, size * w, u, v, n);
    };
    auto strut = [&](V3 a, V3 b, float h, V3 c) {
        plate(c);
        beam(a, b, w * h, w * h);
    };
    V3 tail = swivel - u * (5.8f * w), top = crown + v * .36f * w;
    bar(tail, {1.87f, 1.79f, 1.96f}, iron);
    bar(tail + v * (1.7f * w), {1.81f, .26f, 1.9f}, enamel);
    strut(tail, swivel, .87f, iron);
    strut(crown, tail, .32f, steel);
    strut(swivel, crown, .49f, iron);
    strut(crown, swivel + u * (3 * w), .24f, steel);
    drum(tip, n, v, .9f * w);
    drum(crown, n, v, .53f * w);
    dotlamp(top + v * .42f * w, .107f * w, heat * 4);
    float span = len(tip - swivel);
    int count = std::max(4, int(span / (1.75f * w)));
    for (float s : {-1.f, 1.f}) {
        V3 d = n * s;
        for (int i = -2; i <= 2; i++) {
            V3 p = tail + v * (i * .57f * w) + d * (w * 1.82f);
            bar(p, {1.89f, .18f, .29f}, i == 2 ? enamel : steel);
            if (i == 2)
                line(p + d * .31f * w - u * 1.64f * w, p + d * .31f * w + u * 1.64f * w, .053f * w, heat * 4);
        }
        V3 a = swivel + d * (1.33f * w), b = tip + d * (1.1f * w);
        cable(top + d * (.67f * w), b + v * w, -Y * w * 1.28f, w * .073f, ink);
        cable(top + d * (.52f * w), b + v * w, -Y * w * 1.88f, w * .041f, zinc);
        cable(top + d * (.52f * w), tail + d * w, Y * w * .31f, w * .062f, iron);
        V3 e = swivel + d * (1.63f * w) - u * (1.49f * w);
        V3 f = base + d * (1.71f * w) - u * (2.62f * w);
        plate(iron);
        cyl(e, f, .29f * w);
        plate(enamel);
        cyl(mix(e, f, .51f), f, .39f * w);
        cable(tail + d * w, f, -u * w * 3.5f, w * .063f, ink);
        cable(tail + d * w, f, -u * w * 5.7f, w * .046f, ink);
        strut(a - v * w, b - v * w, .21f, iron);
        strut(a + v * w, b + v * w, .24f, iron);
        line(a + v * 1.19f * w, b + v * 1.19f * w, w * .048f, hot * 2.7f);
        for (int i = 0; i < count; ++i) {
            V3 p = mix(a, b, float(i) / count), q = mix(a, b, float(i + 1) / count);
            V3 t = mix(p, q, .5f);
            strut(p - v * w, p + v * w, .073f, zinc);
            strut(p - v * w, t + v * w, .13f, steel);
            strut(t + v * w, q - v * w, .13f, steel);
            strut(t + v * w, t + v * 1.68f * w, .042f, iron);
            strut(t + v * 1.68f * w, t + v * 1.68f * w + (q - p), .032f, zinc);
            strut(p - v * w, p - d * 2.18f * w - v * w, .093f, steel);
            strut(q - v * w, p - d * 2.18f * w - v * w, .054f, zinc);
            bar(p - v * w, {.242f, .27f, .284f}, i % 3 ? iron : enamel);
            if (i % 4 == 1)
                dotlamp(p - v * w + d * .32f * w, .071f * w, ORANGE * 2.6f);
        }
        for (int k : {-1, 1}) {
            V3 p = b + u * (k * .67f * w), q = hook + d * w + u * (k * .39f * w);
            plate(steel);
            cyl(p, q, .062f * w);
            cyl(p, mix(p, q, .26f), .105f * w);
            bar(q, {.24f, .41f, .186f}, enamel);
        }
        cable(a - v * w, b - v * w, -Y * (6 * w), w * .049f, ink);
        cable(a - v * w, mix(a, b, .49f) - v * w, -Y * (5 * w), w * .061f, ink);
    }
    // Broad window band on a small cab next to the winch.
    V3 cab = swivel + u * (3 * w) - v * (1.64f * w) + n * (1.93f * w);
    bar(cab, {1.79f, 1.08f, 1.04f}, iron);
    bar(cab + v * .94f * w, {1.81f, .21f, 1.09f}, enamel);
    bar(cab - v * .83f * w, {1.71f, .11f, 1.1f}, steel);
    for (int i = 0; i < 8; i++) {
        V3 p = cab + n * (1.046f * w) + u * (.403f * w * (i - 3.5f));
        glow((i == 3 || i == 6 ? YELLOW : ORANGE) * (.71f + .94f * h1(i)));
        cube(p + v * .28f * w, v3(.172f, .34f, .013f) * w, u, v, n);
        plate(steel);
        cube(p - v * .32f * w, v3(.161f, .147f, .022f) * w, u, v, n);
    }
    bar(hook, {1.1f, .39f, 1.49f}, iron);
    drum(hook, n, v, .79f * w);
}

static void clamp(V3 p, V3 n, float r, int id) {
    V3 u = norm(cross(n, Y)), v = cross(u, n);
    float angle = id == 3 ? .24f : id == 4 ? -.44f : id == 5 ? .13f : -.32f;
    u = u * cosf(angle) + v * sinf(angle);
    v = cross(u, n);
    float spread = id == 3 ? .12f : id == 4 ? .67f : id == 5 ? .42f : -.11f;
    for (float s : {-1.f, 1.f}) {
        V3 a = p + (u * s * .52f - v * .65f) * r;
        V3 b = a + (u * s * spread - v * .94f) * r;
        V3 c = b - (u * s * (.271f - spread * .46f) + v * .54f) * r;
        ram(a, b, n, .131f * r);
        knuckle(b, n, .17f * r);
        ram(b, c, n, .092f * r);
        dotlamp(c, .054f * r, hot * 3.42f);
        cable(a, b, -v * (.84f * r) + u * (s * 1.11f * r), .021f * r, iron);
        cable(a, b, -v * (.84f * r) + u * (s * 1.46f * r), .014f * r, iron);
    }
    plate(iron);
    V3 a = p - v * .77f * r;
    cyl(a, p - v * 1.26f * r, .31f * r);
    plate(zinc);
    cyl(a, p - v * 1.49f * r, .193f * r);
    line(p - v * 1.41f * r, p - v * 1.62f * r, .108f * r, current * 2.61f);
}

static void spatter(V3 o, V3 n, float r, int seed) {
    Rng rng{hsh(seed)};
    lamp(o + norm(-o) * r, hot * (134.f * r * r), Y, -2, -2, r * .32f);
    dotlamp(o, r * .45f, FOREGROUND * 16);
    arcs.push_back({o, r});
    for (int i = 0; i < 10; i++) {
        V3 a = norm(n + X * (rng.f() - .5f) * 1.73f + Z * (rng.f() - .5f) * 1.42f);
        float reach = r * (3 + rng.f() * 12);
        for (int j = 0; j < 72; j++) {
            float t = sq(rng.f());
            V3 d = (a + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * .22f) * reach;
            V3 p = o + d * t - Y * sq(t) * r * 13;
            V3 u = norm(d - Y * t * r * 26);
            float h = r * (.016f + .031f * sq(rng.f())) * (1 - .78f * t);
            glow(mix(ORANGE, RED, sat(t * 1.08f)) * (.39f + 6.9f * rng.f()));
            rcone(p, p + u * (r * (.11f + .98f * sq(rng.f()))), h * .17f, h);
        }
    }
}
} // namespace parse
