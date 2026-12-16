// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A neighbourhood of suspended lanterns. A chamber's local origin is the
// centre of the floor, with its front facing positive Z.
#pragma once

namespace dwellings {

static constexpr int FINISH = M_USER + 97;

static const V3 cedar = mix(BROWN, DARK, .38f) * .40f;
static const V3 brass = mix(BROWN, YELLOW, .42f) * .69f;
static const V3 slate = mix(DARK, BLUE, .15f) * .5f;
static const V3 wick = mix(YELLOW, FG, .2f);

static void timber(float scale = 1) {
    pen(M_PLAIN, cedar * scale, .024f, .68f);
}
static void gilt(float scale = 1) {
    pen(M_PLAIN, brass * scale, .19f, .27f);
}
static void enamel(float scale = 1) {
    pen(M_PLAIN, slate * scale, .09f, .4f);
}
static void post(V3 a, V3 b, float r) {
    rcone(a, b, r, r);
}

// A pressed metal pendant with a little core of hot glass.
static void finial(V3 p, float r, V3 color) {
    gilt(.72f);
    cyl(p + UP * (r * .84f), p + UP * (r * 1.2f), r * .64f);
    cyl(p - UP * (r * .99f), p - UP * (r * .74f), r * .56f);
    rcone(p - UP * r, p - UP * (r * 1.9f), r * .34f, r * .04f);
    orb(p, r, color);
}

// A bundle of wisteria hanging over a balcony or a roof.
static void vine(V3 vineTop, float length, float spread, Rng &rng) {
    for (int i = 0; i < 5; i++) {
        V3 p = vineTop + v3((rng.f() - .5f) * spread, .06f * rng.f(), .24f * rng.f());
        int count = int(length * (.44f + .75f * rng.f()) / .22f);
        for (int k = 0; k < count; k++) {
            V3 q = p + v3((rng.f() - .5f) * .22f, -.22f, (rng.f() - .5f) * .12f);
            pen(M_PLAIN, mix(BROWN, GREEN, .42f) * .25f);
            post(p, q, .025f);
            float sign = (k & 1) ? 1.f : -1.f;
            float w = (.19f + .18f * rng.f()) * (1 - .45f * k / count);
            V3 leaf = mix(CYAN, GREEN, rng.f()) * (.12f + .32f * rng.f());
            pen(M_PLAIN, leaf, .045f, .5f);
            penEmis = leaf * .12f;
            size_t id = prims.size();
            ell(p + X * (sign * .64f * w), v3(w, .45f * w, .18f * w), rng.f() - .5f);
            rotA(id, p, Z, -sign * (.45f + .65f * rng.f()));
            if (rng.f() < .1f) orb(p + Z * .1f, w * .25f, mix(ORANGE, YELLOW, rng.f()) * 3.6f);
            p = q;
        }
    }
}

// The far houses have fewer layers in the roof and plain bronze sills.
static void lantern(float w, float h, float rise, V3 color, uint32_t seed, bool close) {
    Rng rng{seed * 137u + 11u};
    int sides = (seed % 3 == 1) ? 8 : 6;
    float a = PI / sides, radius = .52f * w, width = sinf(a) * radius, depth = cosf(a) * radius;
    float intensity = (2.7f + 2.8f * rng.f()) * (close ? 1.35f : 1);
    V3 roof = UP * h;
    timber(.55f);
    post(roof, UP * rise, w * .016f);
    if (close) {
        for (float y = h + w * .54f; y < rise - .7f; y += 2.3f) {
            gilt();
            cyl(UP * y, UP * (y + .38f), .024f * w);
            gl(color * 2);
            cyl(UP * (y + .15f), UP * (y + .22f), .026f * w);
        }
    }
    float cap = fminf(w * .49f, rise - h);
    gilt();
    cyl(roof + UP * (cap * .45f), roof + UP * cap, w * .062f);
    for (int i = 0; i < sides; i++) {
        V3 n = fwd_of(i * 2 * a), t = cross(UP, n), o = n * depth;
        V3 l = o - t * width, r = o + t * width;
        bool front = close && n.z > -.2f;
        pen(M_PANE, INK);
        penEmis = color * (intensity * (.6f + .5f * rng.f()));
        boxF(o + UP * (h * .5f), v3(width, h * .5f, w * .007f), t, UP, n);
        timber(.6f);
        post(l, l + roof, w * .028f);
        auto rail = [&](float y, float scale, float size) {
            V3 offset = n * (depth * scale) + UP * y;
            boxF(offset, v3(width * scale + size, size, size), t, UP, n);
        };
        rail(.42f * h, 1.02f, w * .015f);
        rail(.82f * h, 1.02f, w * .017f);
        rail(h, 1.025f, w * .036f);
        if (front) {
            rail(.15f * h, 1.03f, w * .016f);
            for (int k : {-1, 1}) {
                V3 q = o * 1.027f + t * (k * width * .64f);
                post(q, q + roof, .009f * w);
            }
            // Arches with warm edges, over translucent shelves.
            for (int k = -4; k < 4; k++) {
                auto at = [&](int j) {
                    float theta = j * PI * .125f;
                    return o * 1.06f + t * (.94f * width * sinf(theta)) +
                           UP * (h * (.71f + .23f * cosf(theta)));
                };
                post(at(k), at(k + 1), w * .013f);
            }
            gilt(.55f);
            rail(.145f * h, 1.07f, w * .006f);
            rail(.422f * h, 1.058f, w * .006f);
            for (float y : {0.f, .42f * h, .82f * h, h})
                cyl(l + UP * (y - .03f * w), l + UP * (y + .035f * w), .04f * w);
        }
        enamel(.72f);
        hull({roof + l * 1.38f, roof + r * 1.38f, roof + UP * (cap * .91f), roof - UP * (w * .036f)});
        hull({l * 1.12f, r * 1.12f, -UP * (w * .23f), UP * (w * .035f)});
        timber(.55f);
        rail(0, 1.15f, .044f * w);
        rail(h, 1.31f, .03f * w);
        gilt();
        rail(-.036f * w, 1.16f, .01f * w);
        if (front) {
            post(roof + l * 1.36f, roof + UP * (cap * .91f), w * .017f);
            post(l * 1.15f, -UP * (w * .225f), .012f * w);
            post(l * 1.06f + UP * (h * .81f), l * 1.35f + roof, w * .022f);
            gl(color * 2.8f);
            rail(h - .022f * w, 1.335f, .007f * w);
            rail(-.05f * w, 1.15f, .006f * w);
            if (i % 2 == 0) vine(l * 1.2f, w * (.25f + .25f * rng.f()), .7f, rng);
        }
    }
    timber(.6f);
    cyl(UP * (h - .015f * w), UP * (h + .022f * w), depth * 1.3f);
    cyl(-UP * (w * .058f), UP * (w * .022f), depth * 1.13f);
    gilt();
    cyl(-UP * (.3f * w), -UP * (.17f * w), .095f * w);
    if (close) {
        finial(-UP * (w * .34f), w * .055f, mix(color, FG, .24f) * 9);
        lamp(v3(0, -.37f * w, .12f * w), color * (w * w * .42f), -UP, -2, -2, 0, .14f);
        lamp(v3(0, h * .68f, .68f * w), color * (w * w * .62f), -UP, -2, -2, 0, .32f);
    } else {
        orb(-UP * (.31f * w), w * .052f, color * 7);
        lamp(v3(0, h * .55f, w * .76f), color * (10 * w * w * PANE_K), -UP, -2, -2, 0, .5f);
    }
}

// Round, leaded skylight at the back of the reading room. Either side,
// books and glass lamps sit in the cubbies of wooden shelves.
static void reading_room(Rng &rng) {
    timber(1.28f);
    box(v3(0, 6.5f, -4.2f), v3(8.2f, 6.5f, .25f));
    V3 moon = v3(.04f, 4.8f, -3.64f);
    pen(M_PANE, INK);
    penEmis = wick * 5;
    cyl(moon - Z * .18f, moon, 3.42f);
    timber(.36f);
    ring(moon, Z, 3.43f, .24f, 72);
    ring(moon + Z * .03f, Z, 2.80f, .064f, 64);
    for (int k = 0; k < 24; k++) {
        float th = PI * k / 12;
        V3 d = X * cosf(th) + UP * sinf(th);
        post(moon + d * 2.81f, moon + d * 3.37f, .045f);
    }
    for (int k = -1; k <= 1; k++) {
        float w = 2.8f * sqrtf(1 - sq(k * .5f));
        post(moon + X * (1.4f * k) - UP * w, moon + X * (1.4f * k) + UP * w, .065f);
        post(moon + UP * (1.4f * k) - X * w, moon + UP * (1.4f * k) + X * w, .065f);
    }
    gilt();
    ring(moon + Z * .16f, Z, 3.54f, .09f, 72);
    for (int sign : {-1, 1}) {
        timber(1.15f);
        for (float x : {3.76f, 7.39f})
            box(v3(sign * x, 6.4f, -3.18f), v3(.16f, 6.4f, .62f));
        for (int i = 0; i < 7; i++) {
            float y = .3f + 1.74f * i;
            timber(2);
            box(v3(sign * 5.57f, y, -3.16f), v3(1.98f, .1f, .78f));
            if (i % 3 == (sign > 0 ? 2 : 0)) {
                for (int j = 0; j < 4; j++) {
                    float r = .19f + .16f * rng.f();
                    finial(v3(sign * (4.32f + j * .81f), y + .14f + 2 * r, -2.83f), r,
                           mix(BLUE, YELLOW, rng.f()) * (2 + 3 * rng.f()));
                }
                continue;
            }
            for (float x = 3.93f; x < 6.99f;) {
                float w = .14f + .23f * rng.f(), height = .7f + .71f * rng.f();
                V3 c = v3(sign * (x + .48f * w), y + .10f + height * .5f, -3.25f + .18f * rng.f());
                V3 col = mix(mix(BROWN, RED, rng.f()), mix(BLUE, YELLOW, rng.f()), rng.f());
                pen(M_PLAIN, col * (.09f + .24f * rng.f()));
                penEmis = col * .12f;
                box(c, v3(w * .47f, height * .5f, .37f));
                gilt(.65f);
                for (float f : {-.28f, .33f})
                    box(c + v3(0, f * height, .374f), v3(w * .43f, .027f, .013f));
                x += w;
            }
        }
        V3 p = v3(sign * 4.95f, 8.2f - sign, 1.65f);
        gilt();
        post(p, p + UP * 5, .045f);
        finial(p, .6f, wick * 16);
        lamp(p + v3(-sign * .73f, -.33f, -.39f), mix(AMBER, YELLOW, .32f) * 345, -UP, -2, -2, 0, .39f);
    }
    // A small hanging model of the planetary system.
    V3 center = v3(-.09f, 9.94f, -1.91f);
    gilt(.76f);
    post(center, center + UP * 3.54f, .026f);
    for (int i = 0; i < 3; i++) {
        float angle = .39f + PI * i / 3;
        V3 edge = norm(v3(cosf(angle), sinf(angle), .15f));
        V3 normal = norm(cross(edge, Z) + Z * .38f);
        ring(center, normal, 1.55f, .033f, 48);
        finial(center + edge * 1.55f, .134f, mix(AMBER, BLUE, .45f * i) * 4);
        gilt(.82f);
    }
    orb(center, .49f, wick * 12);
    lamp(center + X * .61f, BLUE * BLUE * 420, -UP, -2, -2, 0, .12f);
    lamp(v3(4.7f, 4.6f, -.67f), BLUE * BLUE * 890, -UP, -2, -2, 0, .54f);
    // Stacks of reading material and a lamp on a high desk.
    V3 desk = v3(0, 1.71f, .21f);
    timber();
    box(desk, v3(3.86f, .19f, 1.28f));
    for (float x : {-3.4f, 3.4f})
        for (float z : {-.7f, 1.1f}) {
            rcone(v3(x, .1f, z), v3(x, 1.69f, z), .09f, .18f);
        }
    for (int i = 0; i < 3; i++) {
        V3 q = desk + v3(-3.26f + .93f * i, .31f, .38f);
        int books = 3 + (i == 1 ? 3 : 0);
        for (int j = 0; j < books; j++) {
            float yaw = rng.f() * .27f - .12f;
            pen(M_PLAIN, mix(RED, BLUE, rng.f()) * .34f);
            boxY(q, v3(.43f, .114f, .61f), yaw);
            pen(M_PLAIN, FG * .71f);
            boxY(q + Z * .012f, v3(.414f, .085f, .62f), yaw);
            q += UP * .234f;
        }
    }
    V3 q = desk + v3(2.1f, .18f, .61f);
    gilt(.64f);
    cyl(q, q + UP * .12f, .48f);
    post(q, q + UP * 1.62f, .066f);
    dome(q + UP * 1.49f, v3(.71f, .51f, .71f));
    orb(q + UP * 1.32f, .22f, wick * 15);
    lamp(q + UP * 1.19f + X * .29f, wick * 86, -UP, -2, -2, 0, .11f);
    lamp(v3(.3f, 7.12f, -2.85f), mix(YELLOW, ORANGE, .16f) * 460, v3(0, -.26f, 1), .42f, .88f, 0, .47f);
}

// Folding slatted shutters with brass hinge straps, below an arched transom.
static void portal(Rng &rng) {
    for (int side : {-1, 1}) {
        timber();
        box(v3(side * 7.46f, 6.4f, 4.1f), v3(.87f, 6.5f, .36f));
        post(v3(side * 6.68f, 0, 4.55f), v3(side * 6.68f, 6.8f, 4.55f), .32f);
        gilt();
        for (float y : {.32f, .74f, 5.75f, 6.32f}) {
            V3 p = v3(side * 6.68f, y, 4.55f);
            cyl(p, p + UP * .28f, .38f);
        }
        V3 hinge = v3(side * 6.91f, 3.51f, 4.72f);
        V3 d = norm(v3(side * .61f, 0, 1)), n = norm(v3(-side, 0, .61f));
        V3 mid = hinge + d * 1.58f;
        timber(.68f);
        boxF(mid, v3(1.59f, 2.92f, .09f), d, UP, n);
        for (int i = -6; i <= 6; i++) {
            enamel(1.15f + .64f * rng.f());
            V3 center = mid + n * .16f + UP * (i * .405f);
            boxF(center, v3(1.34f, .166f, .071f), d, UP, n);
            gilt(.6f);
            boxF(center + n * .079f + UP * .152f, v3(1.32f, .02f, .024f), d, UP, n);
        }
        for (int j : {-1, 1}) {
            gilt(.64f);
            V3 strap = mid + UP * (j * 2.06f) + n * .29f;
            boxF(strap, v3(1.56f, .106f, .04f), d, UP, n);
            for (int k = -1; k <= 1; k++)
                sph(strap + d * (1.3f * k) + n * .044f, .065f);
            timber(1.44f);
            boxF(mid + d * (1.44f * j) + n * .14f, v3(.122f, 2.87f, .14f), d, UP, n);
        }
    }
    auto arc = [](int i, float offset = 0) {
        float a = PI * i / 36;
        return v3((6.62f + offset) * cosf(a), 6.2f + (5.58f + offset) * sinf(a), 4.45f);
    };
    for (int i = 0; i < 36; i++) {
        V3 p = arc(i), q = arc(i + 1);
        V3 a = v3(p.x, 13, p.z), b = v3(q.x, 13, q.z);
        timber(.88f + .46f * rng.f());
        hull({p, q, a, b, p - Z * .68f, q - Z * .68f, a - Z * .68f, b - Z * .68f});
        timber(2.1f);
        post(p, q, .33f);
        gilt();
        for (float d : {-.23f, .22f})
            post(arc(i, d) + Z * .24f, arc(i + 1, d) + Z * .24f, .064f);
        gl(AMBER * 3.2f);
        post(p + Z * .34f, q + Z * .34f, .037f);
        if (i % 2 == 0) {
            gilt();
            sph(arc(i, .48f) + Z * .024f, .12f);
        }
    }
    for (int i = -7; i <= 7; i++) {
        timber(.65f + rng.f());
        box(v3(1.09f * i, -.28f, .62f), v3(.533f, .33f, 5.31f));
    }
    timber();
    box(v3(0, .38f, 4.52f), v3(8.48f, .35f, .79f));
    gilt();
    box(v3(0, .74f, 4.65f), v3(8.58f, .079f, .91f));
    for (int i = -8; i <= 8; i++)
        sph(v3(i, .41f, 5.34f), .081f);
}

// A cat watching the lights from the sill.
static void watcher() {
    V3 seat = v3(.025f, .82f, 5.04f);
    pen(M_PLAIN, INK * .14f, .001f, .84f);
    ell(seat + UP * .49f, v3(.47f, .57f, .49f));
    ell(seat + v3(.11f, .95f, 0), v3(.34f, .69f, .32f));
    V3 head = seat + v3(.16f, 1.59f, .05f);
    ell(head, v3(.38f, .345f, .31f));
    for (int side : {-1, 1}) {
        V3 ear = head + v3(side * .24f, .16f, 0);
        hull({ear + X * .149f, ear - X * .15f, ear + Z * .135f, ear - Z * .15f,
              ear + v3(side * .065f, .365f, 0)});
    }
    V3 start = seat + v3(.17f, .51f, .14f), next;
    for (int i = 1; i <= 16; i++) {
        float t = i / 16.f;
        next = seat + v3(.17f + .58f * sinf(t * 1.93f) + .38f * t,
                         .51f + .92f * t * t + .11f * sinf(t * 3 * PI), .14f);
        rcone(start, next, .095f, .092f);
        start = next;
    }
}

static void library(float rise) {
    Rng rng{93};
    reading_room(rng);
    portal(rng);
    watcher();
    for (int side : {-1, 1}) {
        pen(M_PANE, INK);
        penEmis = mix(YELLOW, ORANGE, .7f) * 3;
        box(v3(side * 8, 6.5f, 0), v3(.18f, 6.5f, 4.1f));
        timber(.77f);
        for (int i = -2; i <= 2; i++)
            box(v3(side * 8, 6.5f, i * 2), v3(.27f, 6.5f, .17f));
        for (int i = 0; i <= 3; i++)
            box(v3(side * 8, i * 4, 0), v3(.29f, .16f, 4.3f));
        for (int k : {-1, 1}) {
            timber(.45f);
            V3 q = v3(side * 9.83f, 12.8f, k * 5.49f);
            post(q, q - UP * 2.62f, .049f);
            finial(q - UP * 2.97f, .43f, wick * 12);
            timber(.52f);
            post(q, v3(side * 7.94f, 10.4f, k * 4.18f), .19f);
            timber(.24f);
            post(q, v3(side * 4.85f, rise, -6.1f), .097f);
        }
        vine(v3(side * 5.02f, .74f, 5.74f), 3.88f, 2.63f, rng);
        vine(v3(side * 8.07f, 12.83f, 5.95f), 3.47f, 2.04f, rng);
    }
    // Stepped hips in verdigris and brass. The eaves sweep upward.
    timber();
    box(v3(0, 13, 0), v3(10.14f, .25f, 5.82f));
    for (int i = 0; i < 6; i++) {
        float w = 10.7f - 1.03f * i, d = 6.04f - .87f * i, y = 13.27f + i * .65f;
        enamel(.88f + rng.f() * .42f);
        hull({v3(-w, y, d), v3(w, y, d), v3(w, y, -d), v3(-w, y, -d), v3(-w + 1.8f, y + .95f, d - 1.4f),
              v3(w - 1.8f, y + .95f, d - 1.4f), v3(w - 1.8f, y + .95f, -d + 1.4f),
              v3(-w + 1.8f, y + .95f, -d + 1.4f)});
        gilt(.65f);
        post(v3(-w, y, d), v3(w, y, d), .114f);
        for (int k : {-1, 1}) {
            post(v3(k * w, y, -d), v3(k * w, y, d), .12f);
            post(v3(k * w, y, d), v3(k * (w + .62f), y + .31f, d + .16f), .107f);
        }
    }
    for (int i = -17; i <= 17; i++) {
        timber(1.7f);
        box(v3(i * .581f, 12.8f, 5.1f), v3(.159f, .22f, .93f));
        gilt();
        sph(v3(i * .581f, 12.8f, 6.04f), .083f);
    }
    gl(wick * 2.75f);
    post(v3(-10.5f, 13.17f, 6.09f), v3(10.5f, 13.17f, 6.09f), .044f);
    // A ribbed bowl below the gallery, narrowing to a glass lantern.
    enamel(.55f);
    hull({v3(-8.64f, -.57f, 5.92f), v3(8.64f, -.57f, 5.92f), v3(-8.64f, -.57f, -4.72f),
          v3(8.64f, -.57f, -4.72f), v3(-2, -2.82f, 1.85f), v3(2, -2.82f, 1.85f), v3(-2, -2.82f, -1.24f),
          v3(2, -2.82f, -1.24f)});
    gilt(.7f);
    for (int i = -6; i <= 6; i++)
        post(v3(i * 1.46f, -.66f, 5.98f), v3(i * .35f, -2.87f, 1.82f), .086f);
    post(v3(-8.68f, -.61f, 5.96f), v3(8.68f, -.61f, 5.96f), .12f);
    gl(AMBER * 3.5f);
    post(v3(-8.68f, -.74f, 5.92f), v3(8.68f, -.74f, 5.92f), .04f);
    gilt();
    cyl(-UP * 3.29f, -UP * 2.75f, 1.48f);
    finial(-UP * 4.2f, .96f, wick * 11);
    lamp(v3(.6f, -3.82f, 1.05f), AMBER * 153, -UP, -2, -2, 0, .24f);
    lamp(v3(-4.4f, 9.8f, 10.16f), mix(AMBER, FG, .46f) * 390, -UP, -2, -2, 0, .56f);
}

// Slatted footway with two cables and open balusters. Curve both the
// footway and handrails so that they hang together under their own weight.
static void bridge(V3 from, V3 to) {
    V3 axis = norm(cross(to - from, UP));
    float span = len(to - from), sag = span * .084f;
    auto at = [&](float t, float y, float side) {
        return mix(from, to, t) + UP * (y - sag * 4 * t * (1 - t)) + axis * (.73f * side);
    };
    int n = std::max(4, int(span / .48f));
    for (int i = 0; i < n; i++) {
        float t0 = float(i) / n, t1 = float(i + 1) / n;
        timber(.63f + .84f * h1(i));
        V3 l = at(t0 + .01f / n, 0, 0), r = at(t1 - .01f / n, 0, 0);
        beam(l, r, .083f, .89f);
        for (int side : {-1, 1}) {
            gilt(.65f);
            post(at(t0, -.086f, side), at(t1, -.086f, side), .063f);
            post(at(t0, 1.19f, side), at(t1, 1.19f, side), .044f);
            if (i % 3 == 0) {
                post(at(t0, 0, side), at(t0, 1.33f, side), .043f);
                if (i % 6 == 0) orb(at(t0, 1.4f, side), .106f, wick * 7);
            }
        }
    }
}
} // namespace dwellings

static V3 house(V3 top, float drop, float w, V3 col, uint32_t seed, float yaw = 0, int detail = 0,
                bool open = false) {
    size_t start = prims.size(), lightsStart = lights.size();
    float h = open ? 13 : w * (.89f + .38f * h1(seed * 277u));
    if (open)
        dwellings::library(drop + h);
    else
        dwellings::lantern(w, h, drop + h, col, seed, detail > 0);
    V3 base = top - UP * (drop + h);
    place(start, lightsStart, base, yaw);
    return base;
}

// The outer rooms hang from the twisting end of the bough. Find the
// underside above each peak, moving the room slightly when the bough bends.
static V3 suspension(V3 roof) {
    V3 anchor = roof + UP * 20;
    float t = 58, best = 1e9f;
    for (const Prim &bark : prims)
        if (bark.mat == M_BARK && bark.type == PATCH) {
            V3 d = bark.c - roof;
            if (d.y < .3f || d.y > 58) continue;
            if (bark.lo.x <= roof.x && bark.hi.x >= roof.x && bark.lo.z <= roof.z && bark.hi.z >= roof.z) {
                if (hit_prim(bark, roof, UP, .5f, t, nullptr)) {
                    anchor = roof + UP * (t + .36f);
                    best = 0;
                }
            }
            float score = d.x * d.x + d.z * d.z + .004f * d.y * d.y;
            if (score < best) {
                best = score;
                anchor = bark.c + UP * .31f;
            }
        }
    return anchor;
}

static void home_row(V3 a, V3 d, float r) {
    size_t start = prims.size();
    V3 side = norm(cross(d, UP));
    struct Address {
        float along, fromAxis, width, drop, twist;
    };
    const Address row[] = {
        {18, -4.2f, 7.2f, 16.2f, .33f},  {31, -5.1f, 8.2f, 13.4f, -.16f}, {55, -8.3f, 16.4f, 16.9f, .122f},
        {80, -1.0f, 8.9f, 22.2f, -.27f}, {94, -1.8f, 6.8f, 13.4f, .26f},  {23, 5.2f, 4.4f, 21.9f, .35f},
        {75, 4.3f, 6.1f, 36.3f, .46f},   {88, 5.2f, 4.6f, 39.1f, -.35f},  {98, 3.8f, 5.3f, 31.6f, .35f}};
    V3 base[sizeof(row) / sizeof(*row)];
    int i = 0;
    for (const Address &b : row) {
        V3 top = a + d * b.along + side * b.fromAxis - UP * (r * .21f);
        V3 toEye = cam.pos - top;
        V3 c = mix(ORANGE, YELLOW, h1(i * 13u));
        if (i == 1 || i == 4) c = mix(YELLOW, FG, .33f);
        if (i == 3 || i == 6) c = mix(BLUE, CYAN, .4f);
        if (i > 4) c *= .48f;
        V3 peak = top - UP * b.drop;
        if (b.along > 70) top = suspension(peak + UP * (.47f * b.width));
        base[i] =
            house(top, top.y - peak.y, b.width, c, 100 + i, yaw_to(toEye) + b.twist, i < 5 ? 1 : 0, i == 2);
        i++;
    }
    V3 along = norm(cross(UP, side));
    dwellings::bridge(base[1] + along * 3.9f, base[2] - along * 7.6f);
    for (size_t j = start; j < prims.size(); j++)
        if (prims[j].mat == M_PLAIN) prims[j].mat = dwellings::FINISH;
}
