// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Concentric rails with a gap between the exposed conductor and the shell.
static void die(float x, float r, float w, int n, float opening = 0) {
    V3 o = X * x;
    Rng rand{hsh(n)};
    float step = 2 * PI / n;
    for (int i = 0; i < n; i++) {
        float a = (i + .5f) * step;
        V3 u = arc(a), v = arc(a + .5f * PI);
        V3 center = o;
        if (opening > 0)
            center += arc((floorf(a * 2 / PI) + .5f) * PI * .5f) * opening;
        auto P = [&](float dx, float dr, float t) {
            return center + X * (dx * w) + arc(a + t * step) * (r + dr * w);
        };
        auto slab = [&](float dx, float dr, float t, float l, float h, float f, V3 c) {
            plate(c);
            cube(P(dx, dr, t), {l * w * .5f, h * w * .5f, r * step * f * .5f}, X, u, v);
        };
        slab(0, 0, 0, 4, 2.6f, 1.04f, steel);
        slab(-1.f, 2, 0, 1.9f, 1.7f, 1.04f, ink);
        if (i % 5)
            slab(.3f, 1, 0, 5, 3, .93f, i % 2 ? steel : zinc * .53f);
        slab(.45f, -1.7f, 0, 3, .94f, .82f, steel);
        slab(.3f, -2.36f, 0, 2, .78f, .7f, brass);
        // Feed relays, two narrow galleries, and a cage above each service pod.
        for (int j = 0; j < 4; j++) {
            float t = j * .22f - .4f;
            slab(2.58f, .5f, t, .9f, .65f, .1f, steel * .35f);
            line(P(3.05f, .51f, t), P(3.05f, .51f, t + .06f), .04f * w, aqua * 3.f);
            slab(.5f, -3.73f, t, 2.51f, 1.32f, .052f, steel * .88f);
        }
        for (int h : {-1, 1}) {
            plate(zinc);
            cyl(P(1.8f * h, 4.6f, -.5f), P(1.8f * h, 4.6f, .5f), .084f * w);
            cyl(P(1.8f * h, 4.6f, .5f), P(1.8f * h, 2.5f, -.5f), .104f * w);
            cyl(P(1.8f * h, 2.5f, .5f), P(1.8f * h, 4.6f, .5f), .064f * w);
        }
        if (i % 3)
            line(P(.5f, 4.f, -.46f), P(.5f, 4.f, .44f), .081f * w, aqua * 2);
        for (int j = 0; j < 7; j++) {
            float h = (j == 1 ? 1.1f : .28f) + rand.f() * .64f;
            slab(rand.f() * 3 - 1, 2.54f + .24f * h, (rand.f() - .5f) * .76f, .4f + rand.f() * 1.2f, h,
                 .1f + rand.f() * .29f, rand.f() < .21f ? zinc : steel);
        }
        if (i % 6 == 1 || i % 6 == 2) {
            slab(.4f, 3.6f, 0, 4.5f, 2.9f, .98f, steel);
            slab(.4f, 5.1f, 0, 2.6f, .43f, .7f, zinc);
            line(P(2.69f, 3.58f, -.44f), P(2.69f, 3.58f, .44f), .18f * w, ORANGE * 3.2f);
            for (int j = 0; j < 8; j++) {
                slab(.6f, 5.34f, j * .1f - .35f, 1.51f, .16f, .061f, steel * .45f);
                if (j % 4)
                    dotlamp(P(1.15f, 5.43f, j * .1f - .35f), .08f * w, aqua * 3);
            }
            for (int j = 0; j < 3; j++) {
                float t = j * .28f - .3f;
                plate(ink);
                cyl(P(1.7f, 6.f, t), P(-1.67f, 6.f, t), .42f * w);
                cyl(P(-1.37f, 4.4f, t), P(-1.37f, 6.f, t), .22f * w);
                cyl(P(1.37f, 4.4f, t), P(1.37f, 6.f, t), .22f * w);
                dotlamp(P(1.71f, 6.f, t), .19f * w, hot * 4);
            }
        }
        for (int j : {-1, 1}) {
            float k = (float)j;
            slab(3 * k, .71f, .13f, 1.55f, 2, .34f, ink);
            slab(3.12f * k, -.21f, .15f, 1.65f, .39f, .30f, brass);
            for (int m = -1; m < 2; m++) {
                plate(ink);
                cyl(P((3 + .39f * m) * k, 1.75f, -.016f), P((3 + .39f * m) * k, 1.75f, .28f), .145f * w);
                line(P((3 + .39f * m) * k, 1.82f, -.016f), P((3 + .39f * m) * k, 1.82f, .17f), .108f * w,
                     hot * 2.6f);
            }
            plate(steel);
            cyl(P(3.15f * k, .45f, -.5f), P(3.15f * k, .45f, .5f), .35f * w);
            line(P(2.86f * k, 1.9f, -.5f), P(2.86f * k, 1.9f, .5f), .12f * w, heat * 2.4f);
            line(P(2.45f * k, -1.59f, -.5f), P(2.45f * k, -1.59f, .5f), .19f * w, heat * 3.17f);
            line(P(2.12f * k, -2.33f, -.5f), P(2.12f * k, -2.33f, .5f), .10f * w, hot * 4.f);
        }
        line(P(0, -3, -.5f), P(0, -3, .5f), .46f * w, heat * 3.54f);
        line(P(.15f, -4.65f, -.5f), P(.15f, -4.65f, .5f), .126f * w, hot * 3.f);
        if (i % 4 == 0) {
            plate(steel);
            cyl(P(0, 2, 0), P(0, 6.8f, 0), w * .13f);
            dotlamp(P(0, 6.8f, 0), .22f * w, RED * 5);
        }
        if (i % 4 == 2)
            lamp(P(4, -5, 0), heat * (132 * w), u, .01f, .65f, .45f);
    }
}

// The lines enter circular field coils in each unfinished engine bay.
static void throat(V3 p, float r) {
    for (int i = 0; i < 32; i++) {
        float a = 2.f * PI * i / 32, b = 2.f * PI * (i + 1) / 32;
        V3 u = arc(a) * r, v = arc(b) * r;
        line(p + u, p + v, .104f, aqua * 2.9f);
        line(p + u * .63f, p + v * .63f, .067f, aqua * 2.1f);
        line(p + u + X * 3, p + v + X * 3, .087f, aqua * 1.5f);
        if (i % 2 == 0) {
            line(p + u, p + u + X * 3, .062f, aqua * 2.2f);
            line(p + u * .63f, p + u, .062f, aqua * .91f);
        }
        if (i % 4 == 2) {
            line(p + u * .63f, p + u * .75f - X * 1.2f, .11f, aqua * 3);
            line(p + u * .96f, p + u * .91f + X * 13, .074f, aqua * 1.1f);
        }
    }
}

// Written lines bend into bundles at the ghost engines.
static void source() {
    Rng rng{773};
    throat({-106, -1, -29}, 6);
    throat({-100, 0, -12}, 7);
    throat({-100, 0, 5}, 8);
    throat({-107, -1, 29}, 7);
    for (int i = 0; i < 81; i++) {
        int j = i % 5;
        float b = rng.f() - .5f;
        float m = rng.f() - .5f;
        V3 dest = {j == 0  ? -107.f
                   : j < 3 ? -100.f
                           : -106.f,
                   8 * b + (j == 0   ? -1
                            : j == 1 ? 1
                            : j == 4 ? -2
                                     : 0),
                   j == 0   ? 29.f
                   : j == 1 ? 5.f
                   : j == 2 ? -12.f
                            : -29.f};
        V3 start = pixel(-.08f,
                         .17f + j * .154f + b * .128f +
                             (j == 0   ? -.061f
                              : j == 2 ? -.044f
                                       : 0),
                         340.f),
           a = pixel(.09f, .14f + j * .163f + b * .125f + (j == 2 ? -.043f : 0), 339.f),
           c = dest - X * (21 + 16 * b) + Y * (j == 4 ? -9.f : 1.f) + Z * (11 * m);
        V3 old = start;
        for (int k = 1; k <= 56; k++) {
            float t = k / 56.f, l = 1 - t;
            V3 p = start * (l * l * l) + a * (3 * l * l * t) + c * (3 * l * t * t) + dest * (t * t * t);
            V3 col = mix(j % 3 == 0 ? hot : heat, aqua, sm(.56f, .88f, t)) * (.43f + 3.22f * sq(h1(i)));
            line(old, p, .029f + .081f * h1(i + 4), col);
            if (rng.f() < .14f) {
                glow(col * 2.91f);
                rcone(old, mix(old, p, .46f + rng.f() * .52f), .046f, .167f);
            }
            old = p;
        }
    }
}

// Welds throw showers in separate fans, like filings along field lines.
static void weld(V3 p, float power, int seed) {
    Rng rng{hsh(seed)};
    lamp(p, hot * (220.f * power), X, -2, -2, 1.f);
    V3 u = norm({0, p.y, p.z});
    dotlamp(p, .86f * power, FOREGROUND * 15);
    for (int i = 0; i < 9; i++) {
        V3 d = norm(u * .72f + X * (rng.f() * 2 - 1) + cross(X, u) * (rng.f() * 3 - 1.5f));
        float span = power * (8 + rng.f() * 23);
        for (int k = 0; k < 54; k++) {
            float t = sq(rng.f()), w = .6f + rng.f() * .6f;
            V3 vel = (d + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * .27f) * span;
            V3 q = p + vel * t - Y * (9 * t * t);
            V3 tangent = norm(vel - Y * (18 * t));
            float r = (.028f + sq(rng.f()) * .08f) * power;
            V3 color = mix(ORANGE, RED, t) * ((1 - t * .84f) * w * 7);
            glow(color);
            rcone(q, q + tangent * (.11f + 1.95f * sq(rng.f())), r * .18f, r * 1.27f);
        }
    }
}

static void knuckle(V3 p, V3 v, float r) {
    plate(steel * .4f);
    cyl(p - v * (2 * r), p + v * (2 * r), 1.52f * r);
    for (float s : {-1.f, 1.f}) {
        V3 a = v * (r * s);
        plate(brass);
        cyl(p + a * 1.9f, p + a * 2.32f, r * 1.18f);
        plate(ink);
        cyl(p + a * 2.25f, p + a * 2.57f, r * .74f);
        dotlamp(p + a * 2.58f, r * .2f, hot * 4);
    }
}

static void ram(V3 p, V3 q, V3 v, float w) {
    V3 u = norm(q - p), n = norm(cross(u, v)), o = norm(cross(n, u));
    float l = len(q - p);
    plate(steel * .39f);
    cube((p + q) * .5f, {l * .5f, w, w * 1.3f}, u, n, o);
    for (float s : {-1.f, 1.f}) {
        V3 a = p + o * (s * w * 1.21f), b = q + o * (s * w * 1.21f);
        plate(zinc);
        cyl(a, b, w * .42f);
        plate(brass);
        cube(mix(a, b, .4f), {l * .31f, w * .82f, w * .44f}, u, n, o);
        line(a + o * (s * w * .46f), mix(a, b, .65f) + o * (s * w * .46f), w * .12f, ORANGE * 3);
        for (int i = 0; i < 6; i++) {
            plate(steel * .57f);
            cube(mix(a, b, i * .041f + .13f) + o * (s * w * .34f), {l * .01f, w * .69f, w * .25f}, u, n, o);
        }
    }
    line(p + n * w, q + n * w, .13f * w, heat * 3);
}
static void gantry(float a, V3 p, float size, float skew) {
    V3 u = arc(a), v = arc(a + .5f * PI);
    V3 b = -X * 14 + u * 49, e = b + X * 14 + u * 3 + v * skew, r = p + u * 8 + X * 7;
    if (a < 1.f) {
        r = p + u * 12 - X * 7 + v * 6;
        e = b - X * 1 - u * 7 + v * 15;
    }
    knuckle(b, v, size * 1.65f);
    knuckle(e, v, size * 1.21f);
    knuckle(r, v, size);
    ram(b, e, v, size * 1.42f);
    ram(e, r, v, size);
    ram(r, mix(r, p, .72f), v, .77f * size);
    line(mix(r, p, .55f), p, size * .21f, ORANGE * 6);
    for (float k : {-1.f, 1.f}) {
        V3 tip = r + v * (size * k * 1.64f) - u * 4;
        plate(steel);
        cyl(r + v * (size * k), tip, size * .39f);
        line(tip, p, .074f, heat * 3.3f);
    }
}
struct Spark {
    V3 p;
    float brightness;
};
std::vector<Spark> arcs;
struct Exhaust {
    V3 p, d, bend;
    float radius;
};
static std::vector<Exhaust> exhaust;
static inline V3 ionLight(V3 o, V3 d, float distance) {
    V3 c = {};
    for (auto &plume : exhaust) {
        V3 r = plume.p - o;
        float z = dot(r, d), l = dot(plume.d, plume.d);
        V3 offset = r - d * z;
        if (z < 0 || dot(offset, offset) > 1.35f * l)
            continue;
        // Two iterations on the projected distance to the quadratic curve.
        V3 u = plume.d - d * dot(d, plume.d), v = plume.bend - d * dot(d, plume.bend);
        float t = sat(-dot(offset, u) / dot(u, u));
        for (int i = 0; i < 2; i++) {
            V3 tangent = u + v * (2 * t);
            t = sat(t - dot(tangent, offset + (v * t + u) * t) / dot(tangent, tangent));
        }
        if (dot(d, r + (plume.bend * t + plume.d) * t) > distance)
            continue;
        V3 q = offset + (v * t + u) * t;
        float h = dot(q, q) / sq(plume.radius);
        float intensity = expf(-t * 9);
        float soft = expf(-h / sq(.31f + .45f * t)) * .17f * intensity;
        float spine = expf(-h / sq(.036f + .074f * intensity)) * (.84f + 4.1f * expf(-t * 33));
        c += aqua * ((soft + spine) * sq(1 - t));
    }
    return c;
}
// Look through the bluish column of vapour in which the aft decks are traced.
// Light from the far side of the hull is attenuated within this volume.
static V3 volumeLight(V3 o, V3 d, float t, float &tr) {
    tr = 1;
    V3 c = {};
    V3 r = {0, .067f, .033f}, q = o * r, v = d * r;
    float k = dot(v, v), z = -dot(q, v) / k;
    V3 s = q + v * z;
    float a = 1 - dot(s, s);
    if (a > 0 && d.x < -.001f) {
        float l = sqrtf(a / k);
        float near = fmaxf(z - l, -o.x / d.x), far = fminf(fminf(z + l, (-102 - o.x) / d.x), t);
        if (near < far) {
            float spine = o.x + .5f * (near + far) * d.x;
            tr = expf(-(far - near) * .109f * sm(0, .51f, a) * (.11f + .89f * sm(-103, -70, spine)));
            c += aqua * (.076f * (1 - tr));
        }
    }
    for (auto e : arcs) {
        V3 r = e.p - o;
        float depth = dot(r, d);
        float visible = sm(depth - 22.f, depth - 4, t);
        V3 delta = r - d * depth;
        float h = dot(delta, delta);
        float flare = sq(dot(delta, cam.up) * 2.12f) + sq(dot(delta, cam.right) * .07f);
        c += heat * (e.brightness * visible * (.43f / sq(1 + h * .021f) + 2.f / (1 + h * .67f)));
        c += ORANGE * (e.brightness * visible * (.54f / sq(1 + flare) + 3.f / (1 + h)));
    }
    return c + ionLight(o, d, t);
}
static void yard() {
    die(-15, 49, 1.26f, 64);
    die(-60, 43, .69f, 52);
    source();
    EMIT = volumeLight;
    arcs = {{{0, 20, 0}, 1}, {{1, 4, -29}, 1.3f}, {{2, -13, -14}, 1.07f}};
    weld(arcs[0].p, 1, 43);
    weld(arcs[1].p, 1.23f, 100);
    weld(arcs[2].p, 1.20f, 96);
    gantry(.18f, arcs[0].p, 1.03f, -8);
    gantry(1.42f, arcs[1].p, .95f, -4);
    gantry(2.49f, arcs[2].p, 1.1f, -1);
    gantry(3.69f, {-1, -14, 12}, 1.25f, 3);
    gantry(4.82f, {-2, 14, 18}, 1.05f, -4);
}
