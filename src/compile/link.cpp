// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Link. View through the afterbody, looking along the keel of the ship.
#include "ship.h"
#include "link_tools.h"

static V3 sky(V3 d) {
    float z = dot(d, cam.fwd);
    if (z < .35f)
        return LIGHTER_BACKGROUND;
    V3 screen = d * (cam.focal / z);
    float x = dot(screen, cam.right), y = .5f - dot(screen, cam.up);
    float u = x + .26f;
    float depth = y - .567f + .28f * x - .18f * u * u;
    float band = fabsf(depth);
    V3 c = depth < 0 ? observatory::deepSky(x + 1.26f, y + .09f) * .80f
                     : observatory::surface(x * .95f - .03f, sqrtf(depth * 4.35f) + .25f, depth, .07f) * .64f;
    c += GREEN * (.43f * expf(-band * 26));
    c += aqua * (.36f * expf(-band * 138));
    c += CYAN * (.76f * expf(-band * 483));
    return c;
}

// Each socket has its own shield, castellated rail and sliding pins.
static void socket(V3 p, float r, V3 col, int count, float direction) {
    V3 u = X * direction;
    auto disc = [&](float l, float f, V3 c, bool on = false) {
        if (on)
            glow(c);
        else
            plate(c);
        cyl(p - u * (.22f * r), p + u * (l * r), f * r);
    };
    disc(.04f, 1.f, steel);
    disc(.09f, .902f, zinc);
    disc(.16f, .82f, ink);
    disc(.17f, .74f, col * 2.3f, true);
    disc(.23f, .705f, ink);
    disc(.25f, .55f, zinc);
    disc(.26f, .495f, col * 2, true);
    disc(.27f, .415f, steel);
    disc(.29f, .33f, ink);
    disc(.30f, .19f, col * 8, true);
    for (int j = 0; j < count; j++) {
        V3 v = arc(j * 2 * PI / count), w = cross(u, v);
        auto P = [&](float a, float b) { return p + (u * a + v * b) * r; };
        plate(j % 5 ? steel : brass);
        cube(P(.143f, .89f), v3(.095f, .128f, 2.11f / count) * r, u, v, w);
        plate(ink);
        cyl(P(.23f, .88f), P(.27f, .88f), r * .046f);
        if (j % 4)
            dotlamp(P(.27f, .88f), r * .022f, (j % 3 ? CYAN : ORANGE) * 2.2f);
        plate(j % 3 ? zinc : brass);
        cube(P(.243f, .608f), v3(.081f, .064f, 1.12f / count) * r, u, v, w);
        if (j % 3)
            line(P(.33f, .58f), P(.33f, .65f), .012f * r, col * 2.26f);
        plate(steel * .65f);
        cube(P(.289f, .343f), v3(.043f, .084f, .64f / count) * r, u, v, w);
    }
}

struct Guide {
    V3 a, b, col;
    float r;
};
static std::vector<Guide> rails;
static void guide(V3 a, V3 b, float r, V3 colour) {
    rails.push_back({a, b, colour, r});
    V3 u = norm(b - a), n = norm(cross(u, Y)), v = cross(n, u);
    for (int j = 0; j < 8; j++) {
        float w = 2 * PI * j / 8;
        V3 off = (n * cosf(w) + v * sinf(w)) * r * (j % 2 ? 1.3f : .47f);
        line(a + off, b + off, r * (j % 2 ? .03f : .079f), colour * (j % 2 ? 1.51f : 3.3f));
    }
    line(a, b, r * .19f, colour * 6);
    lamp(a + u * 3, colour * (43 * r), -u, -2, -2, .84f);
    lamp(b - u * 3, colour * (58 * r), u, -2, -2, .84f);
}
static V3 lightShafts(V3 o, V3 d, float t, float &tr) {
    tr = 1;
    V3 sum = {};
    for (auto &g : rails) {
        V3 a = g.a - o, b = g.b - g.a;
        V3 u = b - d * dot(d, b);
        float h = sat(-dot(u, a) / (dot(u, u) + .0001f));
        V3 r = a + b * h;
        float z = dot(r, d);
        if (z > t + 6 || z < 0)
            continue;
        V3 delta = r - d * z;
        float q = dot(delta, delta) / sq(g.r);
        float f = .23f * expf(-.45f * q) + .048f * expf(-q * .085f);
        float end = expf(-h * 18) + expf((h - 1) * 18);
        float flare = sq(dot(delta, cam.up) * 3) + sq(dot(delta, cam.right) * .12f);
        f += end * (.73f / (1 + .25f * q) + .46f / sq(1 + flare));
        sum += g.col * (f * sm(z - 6, z + 1, t));
    }
    // A little plasma hangs in front of each active lock.
    for (V3 p : {v3(-42, 0, 26), v3(-42, 0, -26), v3(80, 1, 0)}) {
        V3 delta = p - o - d * dot(d, p - o);
        float q = dot(delta, delta);
        float r = p.x > 0 ? .48f : 1.f;
        float l = sq(dot(delta, cam.up)) * 2.4f + sq(dot(delta, cam.right)) * .031f;
        float visible = sm(dot(d, p - o) - 4, dot(d, p - o), t);
        sum += hot * ((.46f / sq(1 + q * .112f * r) + .64f / sq(1 + l * r)) * visible);
    }
    return sum + ionLight(o, d, t);
}

// Forged annular frame of the central module. Its open service tunnel
// gives the docking crews a clear line of sight to the forward bulkhead.
static void sleeve(float x, float end, float outer, float inner, V3 paint) {
    auto corners = [](float t, float r) { return section({t, 1, 0, 14 * r, 23 * r}); };
    Section a = corners(x, outer), b = corners(end, outer), c = corners(end, inner), e = corners(x, inner);
    for (int j = 0; j < 8; j++) {
        int k = (j + 1) % 8;
        plate(paint, SKIN);
        quad(a[j], a[k], b[k], b[j]);
        quad(a[j], e[j], e[k], a[k]);
        quad(b[j], b[k], c[k], c[j]);
        plate(steel * .64f, BILGE);
        quad(e[j], c[j], c[k], e[k]);
        // Set the conductor clear of the raised inspection bays.
        float offset = x < -36 ? .998f : .957f;
        V3 base = X * x + Y;
        line(mix(base, e[j], offset), mix(base, e[k], offset), .072f, aqua * 1.19f);
    }
}
static void carriage() {
    sleeve(-38, -8, 1.18f, .994f, zinc);
    sleeve(-39, -36, 1.207f, .945f, steel);
    sleeve(-34, -32, 1.22f, .952f, brass);
    sleeve(-29, -26, 1.21f, .932f, steel);
    sleeve(-12, -8, 1.2f, .982f, steel);

    for (float s : {-1.f, 1.f}) {
        loft({{-40, 0, 26 * s, 9, 6},
              {-37, 0, 26 * s, 11, 8},
              {-24, 0, 26 * s, 11, 8},
              {-17, 0, 25 * s, 10, 7},
              {-6, 0, 24 * s, 9, 6}},
             {frost, SKIN});
        loft({{-37, 0, 33 * s, 7, 2}, {-27, 0, 34 * s, 8, 3}, {-16, 0, 33 * s, 7, 2}, {-8, 0, 30 * s, 6, 2}},
             {steel, BILGE});
        loft({{-36, 1, 35 * s, 5, 2}, {-25, 1, 36 * s, 6, 2}, {-8, 1, 31 * s, 4, 2}}, {zinc, SKIN});
        V3 p = {-40, 0, 26 * s};
        socket(p, 5.31f, hot, 32, -1);
        for (float h : {-1.f, 1.f}) {
            V3 cylPos = p + Y * (7 * h);
            socket(cylPos, 1.44f, aqua, 12, -1);
            guide(cylPos - X * .37f, {-86, 7 * h, 26 * s}, .3f, aqua);
            V3 b = {-40.36f, 1 + 14.78f * h, 10 * s};
            plate(steel);
            cyl(b, b + X * 2.1f, 1.49f);
            socket(b, 1.31f, hot, 12, -1);
            guide(b, {-86, 1 + 14.78f * h, 10 * s}, .23f, hot);
        }
        guide(p - X * 1.6f, {-94, 0, 26 * s}, .84f, heat);
    }
}

static void nose() {
    size_t start = prims.size();
    bowOnly = true;
    ship();
    command();
    bowOnly = false;
    move(start, X * 84);
    plate(ink);
    box({83.6f, 1, 0}, {.54f, 10, 18});
    socket({83, 1, 0}, 8.56f, hot, 38, -1);
    lamp({73, 4, 0}, heat * 757);
    for (float s : {-1.f, 1.f}) {
        V3 p = {83, 0, 23 * s};
        plate(steel);
        box(p + X, {.96f, 5, 4});
        socket(p, 4.22f, aqua, 22, -1);
        guide({-6, 0, 24 * s}, p, .82f, aqua);
        for (float h : {-1.f, 1.f}) {
            V3 b = {83, 1 + h * 8, 13 * s};
            socket(b, 1.84f, hot, 12, -1);
            guide({-9, 1 + 14 * h, 11 * s}, b, .46f, hot);
        }
    }
}

static void stern() {
    for (float s : {-1.f, 1.f}) {
        loft({{-120, 0, 28 * s, 11, 9}, {-92, 0, 27 * s, 10, 9}, {-81, 0, 26 * s, 8, 7}, {-77, 0, 26 * s, 7, 5}},
             {zinc, SKIN});
        for (float h : {-1.f, 1.f}) {
            V3 p = {-77, 1 + 14.78f * h, 10 * s};
            plate(steel);
            box(p - X * 11, {11, 2, 5});
            socket(p, 1.71f, hot, 16, 1);
            ram(p - X * 5, {-81, 7 * h, 24 * s}, X, 1.78f);
            knuckle(p - X * 5, X, 1.94f);
        }
    }
}
static void build_scene() {
    set_camera({-104, -2, -2}, {-39, -3.2f, 5}, 47);
    float roll = -.248f;
    cam.right = cam.right * cosf(roll) - cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    AMB_SKY = CYAN * .18f;
    AMB_GND = GREEN * .29f + BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({-.24f, .86f, .48f});
    SUN_COL = CYAN * 5.4f;
    FOG_S = 0;
    AO_DIST = 3;
    TOP_CALM = .57f;
    FIREFLY = 15;
    BLOOM = .87f;
    VIGN = .42f;
    LIGHT_CUT = .14f;
    nose();
    finished = true;
    carriage();
    stern();
    galleries();
    pontoons();
    bridgework();
    for (float s : {-1.f, 1.f}) {
        manifold({-40, 0, 26 * s}, s, 1);
        manifold({-99, 0, 26 * s}, s, 1.13f);
    }
    lamp({-56, 8, 28}, ORANGE * 422, X, .3f, .8f, 1);
    lamp({-54, -9, -29}, ORANGE * 344, X, .4f, .8f, 1);
    tug(.219f, .593f, 48, .94f, .15f, -.53f, 8);
    tug(.258f, .634f, 61, .68f, .28f, -.23f, 8);
    tug(.675f, .897f, 68, 1.14f, 2.91f, -.33f, 15);
    tug(.838f, .238f, 106, 1.27f, -2.82f, .67f, 14);
    EMIT = lightShafts;
}
