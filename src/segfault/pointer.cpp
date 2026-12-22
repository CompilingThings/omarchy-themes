// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Pointer. A dipping compass hangs between the reader and the array.
static constexpr float BLOOM_PROFILE[] = {.015f, .024f, .052f, .076f, .13f, .17f, .153f, .118f, .072f};
#include "fault/common.h"

namespace pointer {
enum { HAND = BUS + 1, RIM, RUBY, MARK, HAIR, CASING, PANEL, SOCKET, RISER };
static const V3 selene = BRIGHT_CYAN * v3(.72f, .9f, 1.12f);
static const V3 amber = mix(brass, fire, .19f);
static const V3 ruby = mix(alarm, fire, .31f);
static const V3 tail = {-187, 119, 4}, point = {115, 17, -77};
static const V3 origin = mix(tail, point, .377f);
static const V3 sweep = norm(point - tail);
static const V3 back = norm(cross(sweep, Y));
static const V3 width = norm(back + cross(back, sweep) * .24f);
static const V3 axis = cross(width, sweep);
static const float rear = len(origin - tail), front = len(point - origin);
static constexpr float waist = 19.6f;
static V3 local(float u, float v, float h) { return origin + sweep * u + width * v + axis * h; }
static V3 radial(float r, float a, float h) { return local(r * cosf(a), r * sinf(a), h); }
static void facet(V3 a, V3 b, V3 c) {
    Prim t = base();
    t.c = a;
    t.U = b - a;
    t.Vv = c - a;
    t.Wv = norm(cross(t.U, t.Vv));
    t.type = TRI;
    prims.push_back(t);
}

// The two points share the same, diamond-cut cross section. A tiny
// bevel catches light between the polished faces and the lower cheeks.
static void blades() {
    for (V3 end : {point, tail}) {
        for (int side : {-1, 1}) {
            V3 a = local(0, 0, 8.8f), b = local(0, side * .86f * waist, 2.1f);
            V3 c = local(0, side * waist, .5f), d = local(0, side * waist, -.9f), e = local(0, 0, -6);
            pen(HAND, ink, .035f, .3f);
            facet(a, b, end);
            facet(b, c, end);
            facet(c, d, end);
            facet(d, e, end);
        }
    }
    light(point, .67f, selene * 13);
    // The corona contracts to tiny bits on the descending end.
    Rng rng{9126};
    for (int k = 0; k < 412; k++) {
        float t = rng.f();
        float a = 2 * PI * rng.f();
        float r = (1 + sq(t) * 23) * rng.f();
        V3 p = local(front - 96 * sq(t), cosf(a) * r, sinf(a) * r);
        float size = .054f + .102f * sq(rng.f());
        float L = .54f + 4 * sq(rng.f());
        if (k % 8 == 0)
            ray(p, p + sweep * (.45f + 2 * sq(rng.f())), size * .64f, silver * L);
        else
            light(p, size, selene * L);
    }
    light(tail, .56f, ruby * 9);
}
static void faces(V3 p, Surf &s) {
    V3 q = p - origin;
    float u = dot(q, sweep), v = dot(q, width), h = dot(q, axis);
    bool north = u > 0;
    float t = fabsf(u) / (north ? front : rear), w = waist * (1 - t);
    float a = fabsf(v), edge = w - a;
    float k = a / fmaxf(w, .001f);
    float line = fr((u + 4) * .131f), z = fr((u + 4) * .524f);
    float brush = .63f * n2(u * .22f, v * 7.4f) + .37f * n2(u * .04f, v * 1.19f);
    float glint = expf(-sq((u + v * .48f - 48) * .036f)) + .47f * expf(-sq((u - v - 115) * .079f)) +
                  .68f * expf(-sq((u + v + 72) * .10f));
    float gleam = (v > 0 ? .48f : .027f) + glint * (v > 0 ? 1.42f : .067f) + .06f * sq(k);
    V3 metal = north ? selene : ruby;
    V3 light = north ? selene : amber;
    V3 shade = north ? silver : ruby;
    V3 c = mix(shade, metal, .25f + .7f * glint) * gleam * (.61f + .72f * brush);
    if (h < .02f)
        c = shade * .032f;
    else if (k > .86f)
        c = light * ((v > 0 ? .16f : .31f) + .65f * glint) * (.62f + .73f * brush);
    else if (k > .53f && k < .74f) {
        // Engraved optical scale, set on the dark facet.
        if (k < .56f || k > .715f)
            c *= .11f;
        else if (v < 0 && edge > 1.4f) {
            c *= .41f;
            if (line < .042f || (z < .11f && k > .625f))
                c = light * (.35f + .7f * glint);
        }
    }
    if (k < .192f && h > 0) {
        if (k > .16f)
            c = metal * (v < 0 ? .67f : .12f);
        else if (a > .22f) {
            c = shade * (.02f + .075f * glint);
            if (k < .097f && k > .067f)
                c = metal * .39f;
            if (line > .78f && k > .097f)
                c = shade * .196f;
        }
    }
    if (h > 0 && a < .15f)
        c = light * (1.58f + 2 * glint);
    if (edge < .36f && h > -.18f)
        c = light * (1.31f + 4 * glint + 3 * t);
    c += light * (sq(sq(t)) * (north ? (v > 0 ? 2.52f : .04f) : .32f));
    if (v > 0 && k > .81f && k < .836f)
        c += metal * (.45f + 2.54f * glint);
    if (v < 0 && k > .31f && k < .33f)
        c += metal * (.33f + glint);
    // Light travels along the cut edge. The body of the hand darkens
    // sharply where it enters the socket and under the raised lip.
    float rim = sm(.20f, .05f, edge);
    float streak = expf(-sq((u - 62.f + v * .63f) * .19f)) + .62f * expf(-sq((u + 74.f - v) * .31f));
    c *= 1 + streak * (.14f + .87f * rim);
    if (h > 0 && k < .86f && k > .83f && fr(u * 1.48f) < .53f)
        c *= .42f;
    s.emis = c * (.13f + .87f * sm(26, 34, len(q)));
}
static void dial() {
    // The collar is built from turned brass and black lacquer. Cylinders
    // share a centre line but have different bevels, knurl and engravings.
    auto ring = [](float r, float h, float top, V3 tint) {
        pen(RIM, tint, .088f, .27f);
        cyl(local(0, 0, h), local(0, 0, top), r);
    };
    ring(25, -6, -3.5f, ink);
    ring(26.7f, -4, -2.4f, DARK_FOREGROUND);
    ring(27, -2.4f, 2.74f, ink);
    ring(27.3f, 2.6f, 3.45f, brass);
    ring(26.88f, 3.41f, 3.92f, ink);
    ring(26, 3, 6.8f, brass);
    ring(25.7f, 6, 8.5f, DARK_FOREGROUND);
    ring(24.5f, 8, 9, brass);
    ring(23.3f, 8, 9.4f, ink);
    ring(17.5f, 9, 10.2f, brass);
    ring(16.6f, 10, 10.9f, ink);
    ring(14.5f, 10, 11.8f, DARK_FOREGROUND);
    ring(13.4f, 11, 12.2f, ink);
    ring(12.92f, 11, 12.43f, DARK_FOREGROUND);
    ring(12, 11, 13, brass);
    ring(11.7f, 12, 13.4f, ink);
    ring(9.7f, 13, 14, brass);
    pen(RUBY, {}, 0, .2f);
    for (int i = 0; i < 12; i++) {
        float a = 2 * PI * i / 12, b = 2 * PI * (i + 1) / 12;
        V3 top = local(0, 0, 17.8f);
        V3 shoulder = radial(6, (a + b) * .5f, 17.1f);
        V3 next = radial(6, b + (b - a) * .5f, 17.1f);
        V3 l = radial(9.24f, a, 13.8f), r = radial(9.24f, b, 13.8f);
        facet(top, shoulder, next);
        facet(shoulder, l, r);
        facet(shoulder, r, next);
    }
    for (int i = 0; i < 120; i++) {
        float angle = 2 * PI * i / 120;
        bool major = i % 10 == 0;
        float r = major ? 18.3f : i % 5 == 0 ? 19 : 20.6f;
        ray(radial(r, angle, 9.5f), radial(22.27f, angle, 9.5f), major ? .25f : .122f,
            (major ? selene : flame) * ((major ? 1.43f : .46f) * (.8f + .34f * cosf(4 * angle))));
        if (major) {
            V3 a = radial(15.61f, angle, 10.94f);
            pen(MARK, ink, .1f, .32f);
            cyl(a - axis * .12f, a + axis * .26f, .79f);
            V3 slit = (sweep * cosf(angle) + width * sinf(angle)) * .48f;
            ray(a + axis * .28f - slit, a + axis * .28f + slit, .084f, brass * .73f);
        }
    }
    // A free, broken outer limb and its bearing marks.
    for (int i = 0; i < 360; i++) {
        int j = i % 180;
        if (j < 19 || j > 161)
            continue;
        float a = 2 * PI * i / 360, b = 2 * PI * (i + 1) / 360;
        for (int band : {0, 1, 2}) {
            if (band == 2 && (j < 64 || j > 116))
                continue;
            float r = band == 0 ? 42 : band == 1 ? 43.6f : 47.5f;
            float d = band == 0 ? .61f : band == 1 ? .16f : .088f;
            pen(HAIR, ink);
            penEmis = band == 0 ? brass * .39f : band == 1 ? selene * .89f : brass * .54f;
            V3 u = radial(r, a, -2), v = radial(r, b, -2), w = radial(r + d, a, -2), x = radial(r + d, b, -2);
            facet(u, v, w);
            facet(v, w, x);
        }
        bool mark = i % 15 == 0;
        float r = mark ? 35 : i % 5 == 0 ? 38.5f : 40.5f;
        ray(radial(r, a, -2), radial(41.7f, a, -2), mark ? .21f : .097f,
            (mark ? ice : flame) * (mark ? 1.7f : .57f));
        if (i % 90 == 0) {
            V3 b = radial(46, a - .062f, -2), c = radial(46, a + .062f, -2), d = radial(56, a, -2);
            V3 ridge = radial(46, a, -.7f);
            luminous(amber * .44f);
            facet(b, ridge, d);
            luminous(flame * 1.84f);
            facet(c, ridge, d);
            ray(b, d, .119f, flame * 2.4f);
            ray(c, d, .119f, flame * 1.71f);
            ray(b, c, .089f, brass * .96f);
        }
    }
}
static void bearing(const Prim &pr, const Hit &h, V3 p, V3 rd, Surf &s) {
    V3 q = p - origin;
    float u = dot(q, sweep), v = dot(q, width);
    float r = sqrtf(u * u + v * v), a = atan2f(v, u), t = a / (2 * PI);
    if (pr.mat == RUBY) {
        V3 refl = rd - s.n * (2 * dot(rd, s.n));
        // A second set of facets appears below the table of the ruby.
        float sector = fr(t * 12);
        float inset = fabsf(.5f - sector) * 2;
        float depth = 3 + (1 - inset) * 2.5f;
        float shade = sm(.04f, .35f, r - depth);
        float caustic = expf(-sq((r - depth) * 3.57f));
        float refraction = fr(t * 24 + dot(refl, sweep) * .18f);
        float liveliness = sm(.3f, .82f, refraction);
        float sparkle = expf(-sq((r - 7.54f + .7f * inset) * 3.21f));
        float glow = sq(fmaxf(0, .5f + .5f * dot(refl, axis)));
        float spec = sm(.88f, .97f, dot(refl, norm(v3(.56f, .19f, 1))));
        float edge = 1 - sm(.91f, 1.f, sector);
        float glint = expf(-sq((u + .53f * v - 4.24f) * 1.2f));
        float core = expf(-sq(.52f * r));
        V3 tint = pr.seed % 2 ? ruby : alarm;
        float f = h1(pr.seed);
        float density =
            .018f + .42f * sq(sq(f)) + .076f * glow * edge + .17f * liveliness + .23f * shade * liveliness;
        s.emis =
            tint * (density + caustic * .17f + sq(core) * 3.4f + sm(8.43f, 9.f, r) * .82f) +
            flame * (core * .84f + glow * f * .14f + .36f * caustic * liveliness + sparkle * .53f * sq(f)) +
            selene * (glint * spec * 3 + spec * (f * .68f + .27f));
        return;
    }
    if (pr.mat == MARK && h.face == 1) {
        float d = sqrtf(sq(h.lp.x) + sq(h.lp.z));
        if (d > .5f && d < .62f)
            s.emis = selene * (.21f + .16f * h.lp.x);
    }
    if (pr.mat != RIM)
        return;
    float z = dot(q, axis);
    float brush = .56f + .8f * n2(u * .18f + v * .04f, r * 7.5f) + .11f * sinf(49.f * r);
    if (h.face == 0)
        brush = .72f + .41f * n2(32 * t, z * 5);
    bool polished = pr.col.x > .4f;
    float streak = .076f + 1.86f * sq(sq(sq(sq(cosf(a + .53f))))) + .12f * sq(sinf(7 * a + .1f));
    streak += 1.27f * expf(-sq((a - 1.2f) * 16)) + 1.14f * expf(-sq((a + 2.17f) * 12));
    float edge = pr.h.x - r;
    float bevel = h.face == 0 ? .61f : edge < .24f ? 1.58f : 1;
    V3 tint = polished ? mix(flame, selene, .62f * sm(.92f, 2.4f, streak)) : selene;
    s.emis += tint * (brush * bevel * streak * (polished ? .76f : pr.col.x * .65f));
    if (polished)
        s.alb *= .16f;
    if (h.face == 0 && r > 26.9f && z < 2.52f) {
        float g = fr(t * 120);
        s.emis = selene * (.039f * streak * sm(.32f, .69f, g));
        if (g < .19f && z < 1.18f && z > -.29f)
            s.emis = amber * .94f;
        if (z > 1.45f && z < 1.63f)
            s.emis = brass * .39f;
    }
    if (h.face == 1 && r > 18 && r < 22.56f) {
        float g = fr(t * 120);
        if (g > .42f && g < .54f && r > 21.2f)
            s.emis = brass * (.27f + .17f * streak);
        if (fabsf(r - 19.93f) < .047f)
            s.emis = brass * .24f;
    }
    if (h.face == 0 && fr(t * 160) < .29f && r > 20)
        s.emis *= .19f;
    if ((fabsf(r - 22.66f) < .075f || fabsf(r - 17.94f) < .12f || fabsf(r - 11.33f) < .09f) && h.face == 1)
        s.emis = brass * .71f;
}

#include "fault/pointer-grid.h"
} // namespace pointer

static V3 sky(V3) { return {}; }
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float, Surf &s) {
    using namespace pointer;
    if (pr.mat == HAND)
        faces(p, s);
    else if (pr.mat <= HAIR)
        bearing(pr, h, p, rd, s);
    else
        arraySurface(pr, h, p, rd, s);
}
static void build_scene() {
    using namespace pointer;
    set_camera({0, 250, -260}, {0, 0, 0}, 50.3f);
    AMB_SKY = silver * .44f;
    AMB_GND = ink * .65f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.52f, .68f, .91f));
    SUN_COL = ice * 2.97f;
    SUN_SOFT = .113f;
    EMIT = air;
    T_FAR = 1800;
    AO_DIST = 7;
    TOP_CALM = .52f;
    VIGN = .64f;
    BLOOM = .88f;
    FIREFLY = 12;
    WHITE_TINT = BRIGHT_CYAN * 1.15f;
    blades();
    dial();
    grid();
}
