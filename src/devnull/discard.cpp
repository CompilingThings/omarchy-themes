// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

constexpr float SHADOW = 24, CENTER_X = 645, CENTER_Y = 116;
constexpr float horizon = 264, lens = 600;
constexpr float LENS_SHIFT = (horizon - 270) / 540;
constexpr bool GROUND_PLANE = true;
constexpr float BLOOM_PROFILE[] = {.087f, .068f, .055f, .058f, .047f, .042f, .037f, .023f, .074f};
#include "strokes.h"

const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f, cobalt = azure * azure * azure;
const V3 rose = MAGENTA * MAGENTA;
const V3 iron = BLUE * .16f, paint = BLUE * .46f, ochre = ORANGE * .53f;
const V3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
#include "ebb.h"

static V3 sky(V3 d) {
    using namespace night;
    if (d.z >= -.09f)
        return azure * .024f;
    float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    return mix(azure * .047f, sample(currents, x, y) + read(x, y), sm(-40, 15, y));
}

static V3 transfer(V3 d, float depth) {
    using namespace night;
    float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    float z = -d.z * depth;
    V3 c = {};
    if (y < 340 && depth < T_FAR) {
        float streamDepth = x < 504 ? 173 + 357 * sm(315, 123, y) : x > 687 ? 367 : 585;
        c += read(x, y) * mixf(.15f, 1, sm(streamDepth - 17, streamDepth + 9, z)) * sm(156, 171, z);
    }
    c += MAGENTA * (.071f * gauss((y - 259) / 25) * sm(250, 1500, z));
    float veil = fbm2(x * .013f, y * .042f, 4);
    c += mix(azure, rose, .36f + .29f * sinf(x * .018f)) *
         (.14f * gauss((y - 285 + 17 * veil) / 14) * (veil + .41f) * sm(390, 990, z));
    return c;
}

// The long wave and cat's paws ride in different directions. Fade the
// smallest slopes towards the horizon as the reflected sky narrows.
static void ground_surf(V3 p, float dist, Surf &s) {
    float u = p.x, v = p.z;
    float a = fbm2(.073f * u, .39f * v, 4) - .5f;
    float b = fbm2(.33f * u + .7f * a, .89f * v - 2 * a + .041f * u, 4) - .5f;
    float d = fbm2(.54f * u, 2.6f * v + .13f * u + b, 4) - .5f;
    float f = sm(750, 100, dist);
    float slope = .18f * a + (.19f * b + .16f * d) * f;
    float twist = .091f * b - .072f * d;
    s.n = norm(v3(twist, 1, slope));
    s.alb = BLUE * .043f;
    s.emis = azure * (.011f + .009f * a);
    s.rough = .069f;
    s.refl = .14f;
    if (u > 19 && u < 186 && v > -281 && v < -111) {
        // White water follows the hull, with a loose, broken wake astern.
        float x = fabsf((u - 83) * cosf(-1.91f) + (v + 182) * sinf(-1.91f));
        float t = 38 - (u - 83) * sinf(-1.91f) + (v + 182) * cosf(-1.91f);
        float w = fbm2(2.2f * u, 2.8f * v, 5);
        float age = sm(2, 87, t);
        float edge = 1 + 6.3f * sm(-9, 15, t) + b * .87f + d + 2 * age * a;
        float bow = night::gauss((x - edge) / (1.3f + 2.7f * age)) * sm(76, 24, t);
        float wave = night::gauss((x - 4 - .42f * t + a * 4 + d) / (1 + .046f * fmaxf(0, t))) * sm(79, 11, t);
        float wake = night::gauss(x / 8) * sm(68, 81, t) * sm(141, 74, t);
        float foam = (bow + wave + wake) * sm(.32f, .78f, w + b * .48f) * sm(-1, 4, t);
        s.emis += ice * (.36f * foam);
        s.refl *= 1 - sat(foam);
    }
}

enum Material { GIRDER = M_USER, HATCH, BOXCAR, BLOCK, HULL };
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        return;
    int seed = pr.seed;
    bool side = h.face % 3 == 0;
    float u = side ? h.lp.z : h.lp.x, v = h.lp.y, a = side ? pr.h.z : pr.h.x, b = pr.h.y;
    if (h.face % 3 == 1) {
        v = h.lp.z;
        b = pr.h.z;
    }
    float edge = std::min(a - fabsf(u), b - fabsf(v));
    float west = sat(dot(h.n, SUN_DIR) + .48f);
    float salt = fbm2(.68f * u + seed * .86f, .29f * v, 4);
    s.alb *= .47f + .91f * salt;
    if (pr.mat == GIRDER && h.face % 3 != 1)
        s.emis += mix(azure, ORANGE, west) * (.013f * salt * sm(18, 66, p.y));
    if (edge < .043f && pr.mat != HULL) {
        s.emis += mix(azure, ORANGE, west) * (.025f + west * .21f);
        s.alb *= 1.43f;
    }
    if (pr.mat == GIRDER)
        return;
    if (pr.mat == HULL) {
        if (p.y < 1.53f)
            s.alb = RED * .47f;
        if (p.y < .43f)
            s.alb *= .17f;
        if (p.y > 3.88f && p.y < 4.11f)
            s.alb = YELLOW;
        if (fr(.48f * p.y) < .022f || fr(.15f * p.x) < .01f)
            s.alb *= .59f;
        return;
    }
    if (pr.mat == BOXCAR) {
        float rib = fr((u + a) * 2.63f);
        if (edge > .19f) {
            s.alb *= (rib > .58f ? .91f : rib > .24f ? .39f : 1.42f);
            s.emis += azure * (.02f * sm(.11f, .17f, rib) * sm(.42f, .28f, rib));
        } else if (edge > .14f)
            s.alb *= .12f;
        return;
    }
    float scale = pr.mat == BLOCK ? .42f : 1.34f;
    float x = u * scale, y = v * scale;
    float q = h3(floorf(x), floorf(y), seed), k = h2(floorf(y), seed);
    s.alb *= .39f + q * .88f;
    if (fr(x) < .047f || fr(y) < .126f)
        s.alb *= .14f;
    if (pr.mat == BLOCK) {
        if (h.face % 3 != 1 && fr(y) > .46f && fr(y) < .83f && fr(x) > .19f && fr(x) < .84f && k > .48f &&
            q > .61f)
            s.emis += (k < .47f ? ORANGE : ice) * (.18f + 1.01f * sq(q));
    } else if (q > .44f && fr(y) > .21f && fr(y) < .76f && fr(x * 6) > .27f)
        s.alb *= .12f;
}

static void glow(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}

struct Dock {
    V3 o, U, W;
    float yaw;
    Dock(V3 p, float a) : o(p), U{cosf(a), 0, sinf(a)}, W{sinf(a), 0, -cosf(a)}, yaw(a) {}
    V3 at(float x, float y, float z) const { return o + U * x + Y * y + W * z; }
    void slab(float x, float y, float z, float w, float h, float d) const {
        boxY(at(x, y, z), v3(w, h, d) * .5f, yaw);
    }
    void rod(float x, float y, float z, float xx, float yy, float zz, float r) const {
        cyl(at(x, y, z), at(xx, yy, zz), r);
    }
    void line(float x, float y, float z, float xx, float yy, float zz, float r, float sag) const {
        V3 a = at(x, y, z), b = at(xx, yy, zz), p = a;
        for (int i = 1; i <= 18; i++) {
            float t = i / 18.f;
            V3 q = mix(a, b, t) - Y * (4 * t * (1 - t) * sag);
            rcone(p, q, r, r);
            p = q;
        }
    }
    void beacon(float x, float y, float z, V3 c, float r) const {
        glow(c);
        sph(at(x, y, z), r);
    }
    void rail(float x, float y, float z, float l) const {
        pen(GIRDER, paint);
        for (float off : {.6f, 1.13f})
            rod(x, y + off, z, x, y + off, z + l, .056f);
        for (float d = 0; d <= l; d += 2)
            rod(x, y, z + d, x, y + 1.17f, z + d, .066f);
    }
};

static void crate(const Dock &f, V3 color, V3 lamp, bool detail) {
    pen(BOXCAR, color);
    f.slab(0, 0, 0, 5.63f, 4.32f, 8.19f);
    int id = penSeed;
    if (!detail) {
        if (h1(id) > .38f) {
            glow(lamp * 1.34f);
            float w = 3.2f + h1(id + 159) * 3.1f;
            f.slab(-2.81f, -1.66f, -.13f, .26f, .27f, w);
        }
        return;
    }
    for (int a : {-1, 1}) {
        float z = h1(id + 22) * 4.16f - 2.08f;
        if (h1(id) < .74f) {
            pen(GIRDER, iron);
            f.slab(2.91f * a, 0, z, .24f, 2.37f, 2.73f);
            pen(HATCH, paint);
            f.slab(3.04f * a, -.39f, z, .11f, 1.27f, 2.16f);
            glow(lamp * .91f);
            for (int i = 0; i < 9; i++)
                if (h2(id, i) > .21f)
                    f.slab(3.04f * a, .78f, z - .93f + i * .22f, .14f, .41f, .17f);
            glow(ORANGE * 1.18f);
            f.slab(3.06f * a, .34f, z + .59f, .12f, .15f, .95f);
        } else {
            pen(GIRDER, YELLOW);
            for (int i = -1; i < 2; i++) {
                V3 p = f.at(2.84f * a, -.33f, z + .94f * i);
                beam(p - f.W * .14f, p + f.W * .21f + Y * .93f, .14f, .037f);
            }
        }
        pen(GIRDER, paint);
        f.slab(2.8f * a, 0, -4.1f, .33f, 4.47f, .34f);
        f.slab(2.8f * a, 0, 4.1f, .33f, 4.47f, .34f);
        for (float x : {.33f, 2.21f}) {
            pen(HATCH, iron);
            f.rod(a * x, -1.8f, -4.16f, a * x, 1.8f, -4.16f, .093f);
            for (float y : {-1.58f, .17f, 1.58f})
                f.slab(a * x, y, -4.19f, .4f, .12f, .17f);
        }
        glow(lamp * 2.87f);
        f.slab(a * 2.841f, 1.73f, 0, .13f, .091f, 7.54f);
        f.slab(a * 2.841f, -1.73f, 0, .13f, .091f, 7.54f);
        f.slab(a * 2.812f, .0f, -4.276f, .14f, 4.14f, .083f);
        f.slab(0, a * 1.97f, -4.12f, 4.98f, .115f, .16f);
        for (int i = 0; i < 9; i++)
            if (h2(penSeed, i) > .22f)
                f.slab(a * (.61f + .17f * i), .88f, -4.13f, .111f, .39f, .12f);
    }
}

// A cantilever conveyor with paired trusses, narrow inspection walks,
// armoured feeder lines, canted feet and marker lights at water level.
static void pier(const Dock &f, float height, int bays, int seed, bool close) {
    Rng r{uint32_t(seed)};
    float l = bays * 12;
    pen(HATCH, iron);
    f.slab(0, -1, -l / 2, 12, 1.43f, l);
    pen(GIRDER, cobalt * .047f);
    f.slab(0, -.24f, -l / 2, 7.86f, .38f, l);
    for (int a : {-1, 1}) {
        pen(GIRDER, iron);
        f.slab(a * 4.7f, -7.24f, -l / 2, 1.24f, 1.27f, l);
        f.slab(a * 4.67f, .18f, -l / 2, 1.5f, 1.24f, l);
        glow(ice * 1.32f);
        f.slab(a * 3.91f, .63f, -l / 2, .12f, .24f, l);
        glow(ORANGE * 1.42f);
        f.slab(a * 6, -1.4f, -l / 2, .11f, .1f, l);
        pen(GIRDER, paint);
        for (float h : {-2.1f, -2.87f})
            f.rod(a * 5.13f, h, 0, a * 5.13f, h, -l, .31f);
        if (close)
            f.rail(a * 5.88f, -.36f, -l, l);
    }
    if (close)
        for (float z = .39f; z < l; z += .79f) {
            pen(M_PLAIN, paint, .16f, .27f);
            f.rod(-3.87f, 0, -z, 3.87f, 0, -z, .36f);
        }
    for (int k = 0; k < bays; k++) {
        float z = -12 * k;
        V3 c = k % 3 == 1 ? ORANGE : ice;
        V3 body = mix(paint, ochre, sq(r.f()));
        if (close || r.f() > .1f || k < 4)
            crate(Dock(f.at(.19f * (r.f() - .5f), 2.6f,
                            z - (k == 7   ? 7.45f
                                 : k == 6 ? 4.43f
                                          : 5.43f)),
                       f.yaw),
                  body, c, close);
        pen(GIRDER, iron);
        f.slab(0, -6.88f, z - .34f, 10, .84f, .62f);
        for (int s : {-1, 1}) {
            float x = s * 4.82f;
            if (close) {
                pen(HATCH, paint);
                f.slab(s * 5.59f, -6.93f, z - .46f, .36f, 1.47f, 1.84f);
                for (int i = 0; i < 4; i++) {
                    pen(GIRDER, paint);
                    f.rod(s * 5.63f, -6.93f, z - 1.1f + .42f * i, s * 5.81f, -6.93f, z - 1.1f + .42f * i,
                          .13f);
                }
                f.rod(x, -6.14f, z - .41f, x, -6.14f, z - 12.41f, .079f);
                f.rod(x, -6.51f, z - .41f, x, -6.51f, z - 12.41f, .079f);
            }
            pen(GIRDER, paint * .54f);
            f.slab(x, -4, z - .38f, .83f, 7.1f, .74f);
            for (int dir : {-1, 1})
                beam(f.at(x, -7, z - 6), f.at(x, -1.41f, z - 6 + 5.76f * dir), .37f, .42f);
            pen(HATCH, iron);
            f.slab(6 * s, -.32f, z - .8f, 1.03f, 2.83f, 1.13f);
            glow(ORANGE * 2);
            f.slab(6 * s, .72f, z - .8f, 1.19f, .24f, 1.22f);
            glow(ice * 4);
            f.slab(5.48f * s, -3.49f, z - .37f, .28f, .34f, .88f);
            if (close) {
                lamp(f.at(5.83f * s, -3.81f, z - .37f), azure * 41, {0, -1, 0}, .16f, .66f, .27f);
                lamp(f.at(3.21f * s, 1.22f, z - 6), c * 4);
                lamp(f.at(4.32f * s, 2.16f, z - 1), c * 6);
                pen(GIRDER, iron);
                f.rod(5.7f * s, .47f, z - .83f, 5.7f * s, 2.58f, z - .83f, .11f);
                f.rod(5.7f * s, 2.58f, z - .83f, 4.87f * s, 2.89f, z - .83f, .12f);
                glow(c * 4.87f);
                f.slab(4.87f * s, 2.74f, z - .83f, .34f, .26f, .72f);
            }
        }
        if (close && k % 4 == 1 && k + 4 < bays) {
            for (int m = 0; m < 5; m++) {
                pen(M_PLAIN, iron);
                if (m == 1)
                    glow(azure * .49f);
                f.line(5.43f, -7.21f, z, 5.43f, -7.21f, z - 48, .092f, 2.81f + .48f * m);
            }
        }
        if (k % 4 != 1)
            continue;
        pen(HATCH, iron);
        f.slab(0, -height + 1.88f, z, 14, 6.3f, 9);
        f.slab(0, -7.12f, z, 13, 2.73f, 5);
        for (int s : {-1, 1}) {
            pen(GIRDER, iron);
            beam(f.at(4.2f * s, -height + 3, z), f.at(5 * s, -7, z), 2.18f, 1.79f);
            beam(f.at(4.2f * s, -height + 3, z), f.at(4.7f * s, -7, z - 9), .87f, 1.11f);
            f.rod(s * 3.5f, -height + 3, z - 2.34f, s * 3.5f, -7, z - 2.34f, .52f);
            for (float dx : {-2.8f, 2.8f}) {
                pen(GIRDER, paint * .49f);
                f.rod(s * 6.8f, -height, z + dx, s * 6.8f, -height + 6, z + dx, .97f);
                glow(ORANGE * 4.1f);
                f.rod(s * 6.8f, -height + 5.6f, z + dx, s * 6.8f, -height + 6.07f, z + dx, 1);
            }
            glow(ice * 2.87f);
            f.slab(5.71f * s, -height / 2, z - 2.2f, .19f, height * .31f, .16f);
        }
    }
    pen(HATCH, iron);
    f.slab(0, -4.1f, .48f, 11.73f, 6.78f, 1.5f);
    glow(ice * 2.4f);
    f.slab(0, -.74f, 1.24f, 10.34f, .29f, .14f);
    for (int s : {-1, 1}) {
        pen(HATCH, iron);
        f.slab(s * 5, 2, -.58f, 1.79f, 9, 3);
        glow(ice * 3.45f);
        f.slab(s * 5, 6, -.58f, 1.9f, .41f, 3.14f);
    }
    if (close)
        lamp(f.at(0, 5, 1.5f), ice * 396, {0, 1, 0}, -2, -2, 2);
}

// The crane carries its trolley under the lower chord of the jib.
static void crane(const Dock &f, float height, float reach, float rise, bool close) {
    float lo = -reach * .34f, hi = reach;
    auto h = [&](float z) { return height + z * rise; };
    float hook = .65f * reach;
    for (int s : {-1, 1}) {
        float x = s * 1.61f;
        pen(GIRDER, ochre);
        for (int d : {-1, 1})
            beam(f.at(s * 4.25f, 0, d * 5.6f), f.at(x, height, d * 1.5f), 1.11f, 1.15f);
        beam(f.at(x, height, -2.75f), f.at(x, height + 15, -.68f), .56f, .63f);
        beam(f.at(x, height, 2.75f), f.at(x, height + 15, -.68f), .56f, .63f);
        for (float y : {0.f, 2.89f})
            beam(f.at(x, h(lo) + y, lo), f.at(x, h(hi) + y, hi), .34f, .32f);
        int n = int((hi - lo) / 3.1f);
        for (int i = 0; i < n; i++) {
            float a = mixf(lo, hi, i / float(n)), b = mixf(lo, hi, (i + 1.f) / n);
            beam(f.at(x, h(a) + 2.89f * (i % 2), a), f.at(x, h(b) + 2.89f * (1 - i % 2), b), .19f, .17f);
            beam(f.at(-x, h(a), a), f.at(x, h(a), a), .14f, .13f);
        }
        pen(GIRDER, iron);
        for (float z : {hi, hi * .57f, lo})
            f.line(x, height + 15, -.61f, x, h(z) + 2.87f, z, .106f, .27f);
        if (close) {
            f.line(x, h(lo), lo, x, height, 0, .075f, 3);
            f.line(x, height, 0, x, h(hook), hook, .072f, 4);
        }
        for (int k : {-1, 1})
            f.rod(x * .67f, h(hook), hook + k, x * .67f, height - 11, hook + k, .061f);
        for (float y = 4; y < height - 2; y += 5.37f) {
            float w = mixf(4.25f, 1.61f, y / height);
            float d = mixf(5.6f, 1.5f, y / height);
            f.slab(w * s, y, 0, 1.37f, .54f, d * 2.11f);
            f.rod(w * s, y, d, (w - .21f) * s, y + 5.37f, -d + .42f, .36f);
        }
        f.beacon(x, h(hi) + 3.43f, hi, RED * 6.71f, .26f);
        f.beacon(x, height + 15.73f, -.68f, RED * 6.71f, .34f);
        f.beacon(x, h(lo) + 3.43f, lo, ice * 4, .29f);
    }
    if (close) {
        crate(Dock(f.at(0, height - 13.81f, hook), f.yaw), ochre, ORANGE, true);
        for (float d : {-.2f, 9.81f, 21.33f, 34.27f, 45.1f}) {
            pen(HATCH, iron);
            f.slab(0, h(d) - .42f, d, 4.16f, .71f, .89f);
            glow(ice * 3.48f);
            f.slab(0, h(d) - .82f, d, 4.09f, .22f, .67f);
            lamp(f.at(-1.1f, h(d) - 1.24f, d), azure * 51, {0, -1, 0}, .57f, .88f, .36f);
        }
        for (float x : {-1.41f, 1.41f}) {
            pen(M_PLAIN, iron);
            f.line(x, height - 2, 1.5f, x, height - 21, 3.2f, .11f, 1);
            f.line(x, height - 2, 1.91f, x, height - 21, 3.44f, .13f, 1.3f);
            f.rod(x, height + 15.41f, -.61f, x, height + 18.75f, -.61f, .09f);
            f.beacon(x, height + 18.75f, -.61f, ice * 3.7f, .16f);
        }
        pen(GIRDER, paint);
        for (float x : {-4.24f, -3.46f})
            f.rod(x, 26, -.79f, x, 60, -.79f, .071f);
        pen(GIRDER, paint);
        for (float y = 26; y < 60; y += .43f)
            f.rod(-4.31f, y, -.79f, -3.39f, y, -.79f, .057f);
        for (float y : {26.f, 46.f, 60.f}) {
            pen(HATCH, iron);
            f.slab(0, y - .33f, 0, 10.43f, .87f, 8.63f);
            f.rail(-4.91f, y, -4, 8);
            glow(ORANGE * 2.1f);
            f.slab(-5.2f, y, 0, .17f, .13f, 8.6f);
            lamp(f.at(-4.4f, y + 1.4f, 2), ORANGE * 39);
        }
    }
    pen(HATCH, ochre);
    f.slab(0, height - 11, hook, 3.55f, 1.19f, 4.23f);
    cyl(f.at(-1.64f, height - 11, hook), f.at(1.64f, height - 11, hook), .89f);
    f.slab(0, h(hook) - .78f, hook, 4.1f, 1.59f, 3.85f);
    f.slab(0, height + 15, -.68f, 4.81f, 1.1f, 1.43f);
    f.slab(0, height - 3, 0, 7.86f, 2.42f, 9.31f);
    f.slab(0, h(lo) - .32f, lo + 2, 6.26f, 5.1f, 5.51f);
    f.slab(0, 3, 0, 14.53f, 6.4f, 19.63f);
    for (int s : {-1, 1}) {
        pen(HATCH, paint);
        f.slab(s * 3, height - 4.4f, 3, 3.25f, 3.83f, 5.27f);
        f.slab(s * 3, height - 2.1f, 3, 4.27f, .78f, 6.3f);
        glow(YELLOW * 2.39f);
        for (int j = 0; j < 5; j++)
            f.slab(s * 3, height - 4.12f, 1.08f + j * .94f, 3.42f, 1.17f, .72f);
        f.slab(s * 3, height - 4.12f, 5.61f, 2.81f, 1.17f, .21f);
        if (close) {
            f.rail(s * 3.73f, height - 1.78f, -4, 4);
            lamp(f.at(s * 4.81f, height - 5.1f, 3), ORANGE * 24);
        }
    }
    glow(ice * 3.6f);
    f.slab(0, h(hook) - 1.64f, hook, 3.97f, .21f, 3.3f);
}

static void freighter(const Dock &f, int seed) {
    Rng r{uint32_t(seed)};
    pen(HULL, iron);
    f.slab(0, 1.82f, -3, 13, 6.66f, 60);
    // Sheer from the deck up to the forward fairlead and flare above
    // the water. Join the shell to the parallel midbody at station 27.
    auto plate = [](V3 a, V3 b, V3 c) {
        Prim t = base();
        t.type = TRI;
        t.c = a;
        t.U = b - a;
        t.Vv = c - a;
        t.Wv = norm(cross(t.U, t.Vv));
        prims.push_back(t);
    };
    for (int s : {-1, 1}) {
        auto top = [&](float t) { return f.at(s * 6.5f * (1 - t * t), 5.15f + t * t * 1.56f, 27 + 12 * t); };
        auto bottom = [&](float t) { return f.at(s * 6.5f * (1 - t * t), -1, 27 + 8 * t); };
        for (int i = 0; i < 12; i++) {
            float a = i / 12.f, b = (i + 1) / 12.f;
            pen(HULL, iron);
            plate(top(a), bottom(a), bottom(b));
            plate(top(a), bottom(b), top(b));
            plate(top(a), top(b), f.at(0, 5.15f, 27));
            pen(M_PLAIN, paint);
            V3 h = Y * .87f;
            rcone(top(a), top(b), .14f, .14f);
            rcone(top(a) + h, top(b) + h, .06f, .06f);
            if (i % 2 == 0)
                cyl(top(a), top(a) + h, .07f);
        }
        pen(HATCH, paint);
        f.slab(s * 3.41f, 6.29f, 30, 1.4f, 1.86f, 2.71f);
        f.beacon(s * 3.41f, 7.41f, 30, ORANGE * 4, .34f);
    }
    pen(HATCH, paint);
    f.slab(0, 9.75f, -24, 9.76f, 10.37f, 9);
    f.slab(0, 15, -24, 13.49f, .92f, 9.57f);
    f.slab(0, 12.1f, -24, 13.2f, 1.41f, 9.48f);
    for (int s : {-1, 1}) {
        glow(YELLOW * 3.2f);
        for (int i = -3; i <= 3; i++) {
            f.slab(s * 5.71f, 13.83f, -24 + i * 1.24f, 1.89f, 1.13f, .93f);
            f.slab(i * 1.55f, 13.83f, -19.67f, 1.13f, 1.13f, .73f);
        }
        f.rail(6.36f * s, 5.17f, -32, 58);
        for (int j = 0; j < 8; j++) {
            pen(GIRDER, iron);
            f.slab(6.56f * s, 5.1f, j * 7 - 27, .39f, 1.24f, .75f);
            f.beacon(6.56f * s, 5.8f, j * 7 - 27, ice * 4.37f, .24f);
        }
    }
    for (int s : {-1, 1}) {
        for (float z : {-17.f, 4.f, 25.f}) {
            pen(GIRDER, paint);
            f.rod(s * 6.12f, 5, z, s * 6.12f, 11, z, .19f);
            f.slab(s * 6, 10.91f, z, 1.83f, .41f, 1.19f);
            glow(YELLOW * 4.3f);
            f.slab(s * 6, 10.62f, z, 1.68f, .28f, 1.04f);
            lamp(f.at(s * 6.67f, 10.13f, z), ORANGE * 47, {0, -1, 0}, -.41f, .45f, .37f);
            for (float dx : {-.51f, .51f}) {
                pen(GIRDER, iron);
                f.slab(s * 6.81f, 3.33f, z + dx, .68f, 2.74f, .74f);
            }
        }
        lamp(f.at(s * 7.11f, 13.84f, -23), YELLOW * 56);
        lamp(f.at(s * 7.11f, 4.1f, 21), azure * 42);
    }
    for (int i = -1; i <= 1; i++)
        for (int k = 0; k < 5; k++) {
            int n = int(1.43f + 2.17f * r.f());
            for (int j = 0; j < n; j++) {
                pen(BOXCAR, mix(paint, ochre, sq(r.f())));
                f.slab(i * 3.77f, 6.62f + j * 2.76f, -12 + 8.31f * k, 3.67f, 2.67f, 8.01f);
            }
        }
    pen(GIRDER, iron);
    for (float z : {-16.1f, .31f, 16.81f}) {
        pen(GIRDER, ochre);
        f.rod(0, 5, z, 0, 16.66f, z, .33f);
        beam(f.at(0, 12, z), f.at(0, 14, z + 7.8f), .33f, .31f);
        f.line(0, 16.66f, z, 0, 14.1f, z + 7.8f, .057f, .13f);
        f.beacon(0, 16.66f, z, ORANGE * 4, .21f);
    }
    pen(GIRDER, iron);
    f.slab(0, 12, -30.11f, 5.1f, 12.24f, 3.68f);
    glow(ORANGE);
    f.slab(0, 16, -30.11f, 5.31f, .61f, 3.87f);
    for (float z : {-24.f, 28.f}) {
        float h = z < 0 ? 25 : 16;
        pen(GIRDER, paint);
        f.rod(0, 5, z, 0, h, z, .24f);
        f.slab(0, h - 2, z, 5.64f, .32f, .41f);
        for (int s : {-1, 1}) {
            f.line(0, h - 1, z, s * 5, 5, z - 1, .043f, .39f);
            f.line(0, h - 1, z, s * 4, 5, z + 3, .047f, .58f);
            f.beacon(s * 2.72f, h - 1.82f, z, s < 0 ? RED * 3 : ice * 4, .27f);
        }
        f.beacon(0, h, z, YELLOW * 8, .34f);
    }
}

// As the contents leave the belt, the corners of the rigid enclosure
// survive for a little longer than the centre. Roll it about the line of
// sight and light the raised seams. The distance is in camera space.
static void airborne(float x, float y, float z, float yaw, float roll, float decay) {
    V3 o = {(x - 480) * z / lens, 56 + (horizon - y) * z / lens, -z};
    V3 lamp = mix(ice, YELLOW, .33f * decay);
    size_t start = prims.size();
    crate(Dock(o, yaw), iron, lamp * (1.41f + 1.7f * decay), true);
    auto rotate = [&](V3 v) {
        return v3(v.x * cosf(roll) - v.y * sinf(roll), v.x * sinf(roll) + v.y * cosf(roll), v.z);
    };
    for (size_t i = start; i < prims.size(); i++) {
        Prim &p = prims[i];
        p.c = rotate(p.c - o) + o;
        p.U = rotate(p.U);
        p.Vv = rotate(p.Vv);
        p.Wv = rotate(p.Wv);
        if (p.mat == BOXCAR)
            p.emis += lamp * (.013f + .42f * sq(decay));
    }
}
static void build_scene() {
    cam = {{0, 56, 0}, {0, 0, -1}, X, Y, lens / 540};
    VOL_LAMP_MIN = 18;
    VIGN = .42f;
    BLOOM = 1.11f;
    FIREFLY = 21;
    T_FAR = 4600;
    FOG_S = .0029f;
    FOG_H = 52;
    FOG_AMB = azure * .064f + rose * .023f;
    AMB_SKY = azure * .21f;
    AMB_GND = cobalt * .038f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.275f, .247f, -1));
    SUN_COL = ORANGE * 1.47f;
    SUN_SOFT = .056f;
    night::horizon_light();
    night::current({{365, 310},
                    {410, 295},
                    {446, 261},
                    {468, 203},
                    {487, 144},
                    {523, 101},
                    {570, 91},
                    {602, 101},
                    {621, 111},
                    {623, 106}},
                   172, 24, 2.89f, 1264);
    night::current(
        {{745, 298}, {765, 257}, {770, 213}, {755, 180}, {724, 163}, {687, 152}, {663, 135}, {655, 137}}, 68,
        12, 1.92f, 388);
    night::current({{549, 285}, {559, 244}, {561, 196}, {575, 160}, {611, 137}, {631, 136}, {639, 139}}, 41,
                   7, 1.17f, 1190);
    AIR_LIGHT = transfer;

    pier(Dock({-32.6f, 39, -170}, .2f), 39, 12, 113, true);
    crane(Dock({-58, 0, -103}, 1.12f), 68, 46, .22f, true);
    airborne(399, 296, 183, .75f, .42f, .04f);
    airborne(419, 264, 211, 1.29f, 1.01f, .19f);
    airborne(469, 242, 268, .82f, 1.32f, .33f);
    airborne(467, 205, 319, 1.19f, 1.19f, .55f);
    airborne(453, 167, 428, .6f, .86f, .77f);
    airborne(495, 143, 488, 1.1f, .93f, 1.f);
    pier(Dock({164, 31, -370}, -1.28f), 31, 18, 316, false);
    crane(Dock({232, 0, -356}, -1.39f), 92, 37, .24f, false);
    pier(Dock({70, 31, -608}, -1.43f), 31, 40, 3216, false);
    freighter(Dock({83, 0, -182}, -1.91f), 4398);
    freighter(Dock({29, 0, -441}, 1.18f), 194);
    crane(Dock({-142, 0, -419}, 1.21f), 79, 54, .17f, false);
    crane(Dock({-189, 0, -462}, .89f), 68, 49, .42f, false);
    crane(Dock({-216, 0, -471}, .93f), 65, 56, .49f, false);
    pier(Dock({-74, 25, -420}, 1.43f), 25, 25, 4631, false);
    for (int i = 0; i < 12; i++) {
        float h = 18 + h1(i) * 18;
        pen(BLOCK, iron);
        box({-161.f - i * 27, h / 2, -374.f - 9 * i}, {15.37f, h / 2, 28});
        glow(ORANGE * 2.7f);
        box({-161.f - i * 27, h - 1, -346.f - 9 * i}, {15.41f, .18f, .24f});
    }
    Rng r{301};
    for (int i = 0; i < 270; i++) {
        float x = 1940 * (r.f() - .5f), z = 894 + r.f() * 427;
        if (fabsf(x / z - .269f) < .163f)
            continue;
        float height = (17 + 111 * sq(r.f())) * (.31f + .79f * n2(x * .011f, z * .004f));
        pen(BLOCK, iron);
        box({x, height * .5f, -z}, {8 + 8 * r.f(), height * .5f, 14});
        box({x, height + 4, -z}, {6, 6, 8});
        if (r.f() > .6f) {
            cyl({x, height, -z}, {x, height + 26, -z}, .55f);
            glow(ORANGE * 3);
            sph({x, height + 26, -z}, .89f);
        }
    }
}
