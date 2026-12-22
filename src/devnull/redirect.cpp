// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

constexpr float SHADOW = 0, CENTER_X = 0, CENTER_Y = 0;
constexpr float horizon = 120, lens = 570;
constexpr float LENS_SHIFT = (horizon - 270) / 540;
constexpr bool GROUND_PLANE = false;
constexpr float BLOOM_PROFILE[] = {.07f, .068f, .052f, .048f, .046f, .039f, .037f, .040f, .076f};
#include "strokes.h"

const V3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f;
const V3 ember = mix(RED, ORANGE, .65f);
const V3 steel = mix(BLUE, FOREGROUND, .39f), iron = steel * .28f, bronze = mix(ORANGE, BROWN, .47f);
enum { SHELL = M_USER, VANES, RIVET, PAINT, SAFETY, PANEL, EXHAUST, COLLAR };

static V3 sky(V3 d) { return azure * .22f + ice * .08f; }
static void ground_surf(V3, float, Surf &) {}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    float u = h.lp.x, v = h.lp.y, edge = 0;
    V3 bevel = h.n;
    if (pr.type == BOX) {
        int f = h.face % 3;
        u = f ? h.lp.x : h.lp.z;
        v = f == 1 ? h.lp.z : h.lp.y;
        float a = f ? pr.h.x : pr.h.z, b = f == 1 ? pr.h.z : pr.h.y;
        float du = a - fabsf(u), dv = b - fabsf(v);
        float w = std::min(.09f, .32f * std::min(a, b));
        float k = sm(w, 0, du), l = sm(w, 0, dv);
        edge = k + l;
        if (edge > 0)
            bevel =
                norm(h.n + (f ? pr.U : pr.Wv) * copysignf(k, u) + (f == 1 ? pr.Wv : pr.Vv) * copysignf(l, v));
    }
    if (pr.type == CYL) {
        V3 n = h.n;
        if (h.face == 0) {
            float a = pr.h.y;
            edge = sm(std::min({.09f, .2f * a, .18f * pr.h.x}), 0, std::min(v, a - v));
            if (edge > 0)
                bevel = norm(n + pr.U * copysignf(edge, v - a * .5f));
        } else {
            v = h.lp.z;
            edge = sm(std::min(.09f, .2f * pr.h.x), 0, pr.h.x - sqrtf(u * u + v * v));
            if (edge > 0)
                bevel = norm(n + (pr.Vv * u + pr.Wv * v) * (edge / pr.h.x));
        }
    }
    s.n = bevel;
    float oxid = .5f;
    if (dist < 180 && pr.mat != RIVET) {
        float t = pr.seed % 109;
        if (pr.type == RCONE) {
            u = p.x + .37f * p.z;
            v = p.y + .61f * p.z;
            t = 0;
        }
        float grime = fbm2(u * .52f + t, v * .52f, 4);
        float mark = n2(u * 8 + t, v * .98f);
        oxid = .6f * grime + .25f * mark + .15f * n2(u * 16, v * 22);
        s.alb *= .38f + oxid * 1.27f;
        s.rough += .34f * (oxid - .5f);
        if (pr.mat == SAFETY) {
            float st = fr((u + .8f * v) * .61f);
            s.alb = st < .47f ? bronze * .91f : iron * .29f;
        }
        if (pr.mat == PAINT || pr.mat == SAFETY) {
            float f = sm(.68f, .79f, oxid + .21f * edge);
            s.alb = mix(s.alb, steel * .38f, f);
        }
    }
    if (pr.mat == SHELL || pr.mat == PANEL || pr.mat == EXHAUST) {
        float ex = pr.mat == EXHAUST ? .49f : 1;
        float A = u * .20f * ex, B = v * .11f * ex;
        int i = floorf(A), j = floorf(B);
        float tile = h3(i, j, pr.seed), a = fr(A), b = fr(B);
        s.alb *= .69f + .56f * tile;
        float sep = std::min(std::min(a, 1 - a), std::min(b, 1 - b) * 1.8f);
        if (sep < .009f)
            s.alb *= .16f;
        else if (sep < .016f)
            s.alb *= 1.68f;
        if (pr.mat != SHELL) {
            if (tile > .68f && a > .10f && a < .91f && b > .14f && b < .62f) {
                float t = fr(b * 24);
                s.alb *= t < .1f ? 1.46f : t < .7f ? .11f : .48f;
            }
            if (b > .84f && b < .88f && a > .16f && a < .76f && tile < .35f && fr(a * 11) < .68f)
                s.emis += h2(j, pr.seed) < .22f ? ORANGE * 1.84f : ice * 1.9f;
        }
    }
    if (pr.mat == VANES)
        s.alb *= fr(u * 3.71f) < .29f ? 1.f : .12f;
    if (pr.mat == COLLAR && h.face == 0) {
        float t = fr(v * 3.7f);
        s.alb *= t < .14f ? .23f : t < .23f ? 1.5f : .87f;
    }
    // Sky slots and the trough act as long strip lights on the worn edges.
    float wear = edge * (.21f + oxid * 1.44f);
    V3 refl = rd - bevel * (2 * dot(rd, bevel));
    float fres = sq(1 - sat(-dot(bevel, rd)));
    V3 env = ice * (.012f + 1.29f * sq(sm(.18f, .91f, refl.y)) * sm(-.7f, .08f, refl.x));
    env += azure * (.052f * sm(.4f, -.3f, refl.z));
    V3 glow = mix(azure, ORANGE, sm(-25, 8, p.x));
    env += glow * (1.68f * sm(-.25f, .66f, refl.z) * sm(.28f, -.49f, refl.y));
    float stripe = expf(-sq((refl.x - .29f) * 9)) * sm(.05f, .7f, refl.y);
    env += ice * (1.57f * stripe);
    s.emis += env * ((.016f + .199f * fres + .54f * wear) * (.29f + lum(pr.col) * 2.4f) * sm(229, 58, dist));
}

static void metal(V3 c = iron, int material = M_PLAIN) { pen(material, c, .12f, .35f); }
static void neon(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
static void arc(V3 c, V3 a, V3 b, float r, float begin, float end, float thick) {
    auto p = [&](float w) { return c + (a * cosf(w) + b * sinf(w)) * r; };
    int n = std::max(1, int(ceilf(fabsf(end - begin) * sqrtf(r) * 10)));
    V3 last = p(begin);
    for (int j = 1; j <= n; j++) {
        V3 cur = p(mixf(begin, end, j / float(n)));
        rcone(last, cur, thick, thick);
        last = cur;
    }
}
static void race(V3 c, V3 a, V3 b, float r, float thick) { arc(c, a, b, r, 0, 2 * PI, thick); }
static void oriented(V3 c, V3 h, V3 a, V3 b) {
    Prim &p = prims[box(c, h)];
    p.U = a;
    p.Vv = b;
    p.Wv = cross(a, b);
}
static void cable(V3 a, V3 b, float slack, float r) {
    V3 prev = a;
    for (int i = 1; i <= 36; i++) {
        float t = i / 36.f;
        V3 p = mix(a, b, t) - Y * (slack * 4 * t * (1 - t));
        rcone(prev, p, r, r);
        prev = p;
    }
}

// Flanged pipe runs, with a second set of small hydraulic lines in the saddle.
static void pipe(V3 p, V3 q, float r, int joints, V3 color = iron) {
    V3 n = norm(q - p), b = fabsf(n.y) < .9f ? Y : Z, a = norm(cross(n, b));
    b = cross(a, n);
    metal(color, SHELL);
    cyl(p, q, r);
    for (int j = 0; j < joints; j++) {
        V3 o = mix(p, q, (j + .5f) / joints);
        auto band = [&](float d, float w, float rad) {
            cyl(o + n * ((d - w) * r), o + n * ((d + w) * r), rad * r);
        };
        metal(iron * .74f, COLLAR);
        band(0, .169f, 1.05f);
        metal(color * 1.47f);
        for (float s : {-1.f, 1.f})
            band(.071f * s, .057f, 1.13f);
        if (r > 4) {
            for (int i = 0; i < 24; i++) {
                float t = 2 * PI * i / 24;
                V3 l = o + (a * cosf(t) + b * sinf(t)) * r * 1.074f;
                metal(steel * .47f, RIVET);
                cyl(l - n * (r * .157f), l + n * (r * .157f), .027f * r);
            }
            metal(steel * .64f);
            band(.17f, .012f, 1.056f);
        }
    }
    if (r > 6) {
        for (int i = -2; i <= 1; i++) {
            V3 l = (a * (i * .13f) + b * 1.17f) * r;
            metal(steel * .44f, COLLAR);
            cyl(p + l, q + l, r * .049f);
        }
    }
}

static void quad(V3 a, V3 b, V3 c, V3 d) {
    for (V3 q : {b, d}) {
        Prim p = base();
        p.type = TRI;
        p.c = a;
        p.U = q - a;
        p.Vv = c - a;
        p.Wv = norm(cross(p.U, p.Vv));
        prims.push_back(p);
    }
}

static void valve() {
    V3 n = norm(v3(.63f, 0, .78f)), a = cross(Y, n);
    V3 c = {-23, 18, -88}, elbow = c - n * 38;
    auto at = [&](float x, float y, float z) { return c + a * x + Y * y + n * z; };
    auto disk = [&](float lo, float hi, float r) { cyl(at(0, 0, lo), at(0, 0, hi), r); };
    pipe(elbow - Y * 104, elbow + Y * 134, 24, 7);
    pipe(elbow - X * 110, elbow, 18, 4);
    pipe(elbow, c - n * 14, 17, 1, steel * .45f);
    lamp(at(-15, 12, 2), ice * 317, -n, -2, -2, .42f);
    lamp(at(15, -4, 2.72f), ORANGE * 244, -n, -2, -2, .46f);
    lamp(at(-6, -14, 3.7f), azure * 457, -n, -2, -2, .64f);
    lamp(at(4, 15, -2.81f), ORANGE * 137, -n, -2, -2, .66f);
    for (int i = 0; i < 5; i++) {
        V3 pt = elbow - X * 27 + Z * (i * 1.84f + 7);
        pipe(pt - Y * 69, pt + Y * 82, i == 0 ? 1.26f : .72f, 7, steel * .52f);
    }
    metal(iron, COLLAR);
    disk(-16, -12, 20.4f);
    metal(steel * .51f, SHELL);
    disk(-12, -10.2f, 22);
    neon(azure * 2.1f);
    disk(-10.5f, -9.9f, 21.8f);
    metal(iron * .8f, COLLAR);
    disk(-10, -7, 21.2f);
    metal(iron * .49f);
    disk(-7.3f, -6.5f, 19.78f);
    metal(steel * .31f, VANES);
    disk(-6.5f, -6, 17.84f);
    metal(iron * .53f, SHELL);
    disk(-6.1f, -3, 12.5f);
    metal(steel * .39f);
    race(c - n * 6, a, Y, 19.4f, .67f);
    neon(ORANGE * 3.7f);
    race(c - n * 5.63f, a, Y, 14.95f, .29f);
    neon(ember * 1.7f);
    race(c - n * 6.33f, a, Y, 18.69f, .125f);
    for (int i = 0; i < 48; i++) {
        float theta = i * PI / 24;
        V3 u = a * cosf(theta) + Y * sinf(theta), v = cross(n, u);
        auto tile = [&](float r, float z, float w, float h, float d) {
            oriented(c + u * r + n * z, {w, h, d}, u, v);
        };
        metal(i % 4 == 1 ? steel * .4f : iron, PANEL);
        tile(21.46f, -10, 1.28f, 1.31f, 3.72f);
        metal(steel * .36f, RIVET);
        tile(21.3f, -6.26f, .85f, 1.03f, .17f);
        metal(iron * .43f);
        tile(21.26f, -6.07f, .62f, .85f, .06f);
        if (i % 6 == 0) {
            // Eight spokes pass in front of the stationary ring.
            metal(iron * .86f);
            tile(16, -2, 6.66f, 1.89f, 1.34f);
            metal(bronze * .78f, PAINT);
            tile(16, -.61f, 4.2f, 1.4f, .14f);
            metal(steel * .6f);
            tile(16, -.48f, 4.56f, .61f, .24f);
            metal(iron * .45f);
            tile(16, -.2f, 3.65f, .29f, .12f);
            metal(steel * .42f, COLLAR);
            tile(21, -3, 2.23f, 2.36f, 2.83f);
            metal(bronze * .75f, PAINT);
            tile(21, .11f, 2.26f, 2.12f, 1.16f);
            metal(iron, RIVET);
            tile(21, 1.23f, 1.4f, 1.34f, .21f);
            for (int j : {-1, 1}) {
                for (int k : {-1, 1}) {
                    V3 o = c + u * (21 + j * 1.69f) + v * (k * 1.56f) + n * 1.25f;
                    metal(iron * .42f);
                    cyl(o, o + n * .13f, .34f);
                    metal(steel * .71f, RIVET);
                    cyl(o + n * .12f, o + n * .38f, .22f);
                }
                V3 o = c + v * (j * 1.21f) - n * .43f;
                metal(steel * .61f);
                cyl(o + u * 13, o + u * 18.93f, .13f);
                for (int k = 0; k < 4; k++)
                    cyl(o + u * (13.73f + 1.5f * k), o + u * (13.94f + 1.5f * k), .211f);
            }
            V3 o = c + u * 21;
            metal(steel * .53f, COLLAR);
            cyl(o + n * 1.4f, o + n * 1.78f, 1.11f);
            metal(iron * .45f);
            cyl(o + n * 1.78f, o + n * 1.81f, .75f);
            neon(ORANGE * 1.8f);
            cyl(o + n * 1.81f, o + n * 1.86f, .29f);
        } else {
            metal(iron * .57f, SHELL);
            tile(17, -5.16f, .58f, 1.01f, .9f);
            neon(i % 2 == 0 ? ice * 1.8f : ember * 1.65f);
            tile(21.35f, -5.98f, .11f, .59f, .07f);
        }
    }
    metal(bronze * .94f, PAINT);
    race(c, a, Y, 21, 1.36f);
    metal(steel * .67f);
    race(c + n * 1.25f, a, Y, 21.38f, .11f);
    neon(ember * 1.74f);
    race(c + n * 1.28f, a, Y, 20.72f, .12f);
    metal(iron, COLLAR);
    disk(-4, .74f, 12.42f);
    metal(steel * .56f);
    disk(.76f, 1.37f, 12.83f);
    metal(iron * .34f);
    disk(1.37f, 1.68f, 11.64f);
    metal(iron * .32f, VANES);
    disk(1.67f, 1.82f, 10.69f);
    metal(bronze * .69f, PAINT);
    race(c + n * 1.88f, a, Y, 11.29f, .44f);
    neon(ORANGE * 2.9f);
    race(c + n * 1.91f, a, Y, 10.66f, .085f);
    for (int i = 0; i < 32; i++) {
        float t = PI * i / 16;
        V3 bolt = c + (a * cosf(t) + Y * sinf(t)) * 12.18f;
        metal(iron * .6f);
        cyl(bolt + n * 1.37f, bolt + n * 1.5f, .41f);
        metal(steel * .71f, RIVET);
        cyl(bolt + n * 1.5f, bolt + n * 1.88f, .29f);
        if (i % 4 == 0) {
            neon(ice * 2.5f);
            arc(c + n * 1.88f, a, Y, 9.61f, t - .15f, t + .15f, .082f);
        }
    }
    for (int i = 0; i < 128; i++) {
        float t = PI * i / 64;
        V3 u = a * cosf(t) + Y * sinf(t), v = cross(n, u);
        metal(steel * .38f, RIVET);
        penEmis = (i % 4 == 0 ? ice * .48f : azure * .18f) * (.54f + h1(i * 7));
        oriented(c + u * 10.13f + n * 1.86f, {i % 4 == 0 ? .238f : .132f, .042f, .053f}, u, v);
    }
    for (int i = 0; i < 4; i++) {
        float x = -7.16f + 1.27f * i;
        metal(steel * .37f);
        oriented(at(x, 0, 1.95f), {.38f, .94f, .12f}, a, Y);
        metal(iron * .38f);
        oriented(at(x, 0, 2.07f), {.33f, .81f, .09f}, a, Y);
        for (int j = -1; j < 2; j++) {
            neon(j == 0 ? (i != 3 ? ice * 2.57f : ORANGE * .54f)
                        : azure * (.3f + .35f * h1(850 * i + j + 53)));
            oriented(at(x, j * .5f, 2.19f), {.246f, .125f, .05f}, a, Y);
        }
    }
    // An illuminated chevron made of slotted copper channels.
    for (float sign : {-1.f, 1.f}) {
        V3 start = at(-4.03f, sign * 6.25f, 0), end = at(5.08f, 0, 0);
        V3 u = norm(end - start), v = cross(n, u);
        auto channel = [&](float l, float h, float w, float z, float d) {
            // Each bar terminates on the centre plane with a true miter.
            auto rim = [&](float t, float r, float height) {
                return mix(start + v * r, end + v * r - u * (r * v.y / u.y), t) + n * height;
            };
            V3 p = rim(l, -w, z + d), q = rim(l, w, z + d), a = rim(h, w, z + d), b = rim(h, -w, z + d);
            V3 k = n * (2 * d);
            quad(p, q, a, b);
            quad(q, q - k, a - k, a);
            quad(b, b - k, p - k, p);
            quad(p, p - k, q - k, q);
            quad(a, a - k, b - k, b);
        };
        metal(iron * .81f);
        channel(-.073f, 1, 2.15f, 2.31f, .72f);
        metal(steel * .66f);
        channel(-.036f, 1, 1.96f, 3.15f, .24f);
        metal(bronze * .91f, PAINT);
        channel(-.018f, 1, 1.73f, 3.5f, .21f);
        neon(ORANGE * 1.46f);
        channel(0, 1, 1.36f, 3.78f, .13f);
        for (int i = 0; i < 11; i++) {
            neon(YELLOW * (3.86f + 1.42f * h1(i)));
            channel(i / 11.f, (i + .89f) / 11.f, 1.17f, 3.93f, .13f);
        }
        V3 l = mix(start, end, .41f) + n * 4.42f;
        lamp(l, ORANGE * 87, -n, -1, -1, .57f);
    }
}

static void outlet() {
    V3 c = {68, 0, -126}, n = norm(v3(.84f, 0, -.56f)), a = cross(n, Y);
    for (int i = 0; i < 64; i++) {
        float t = i * PI / 32;
        V3 u = a * cosf(t) + Y * sinf(t), v = cross(n, u);
        auto tile = [&](float r, float z, float w, float h, float d) {
            oriented(c + u * r + n * z, {w, h, d}, u, v);
        };
        metal(iron * .35f, SHELL);
        tile(20.1f, 57, 1.82f, 1.14f, 57);
        if (i % 2) {
            metal(iron * .87f, COLLAR);
            cyl(c + u * 22, c + u * 22 + n * 100, 1.79f);
        }
        metal(steel * .36f, SHELL);
        tile(21.58f, 1.8f, 3.6f, 1.14f, 2.55f);
        metal(iron);
        tile(19.82f, -.93f, .73f, .91f, .31f);
        metal(steel * .69f, RIVET);
        cyl(c + u * 19.84f - n * 1.23f, c + u * 19.84f - n * 1.72f, .43f);
        if (i % 4 == 1) {
            metal(iron, PANEL);
            tile(24.24f, 4, 2.23f, 2.61f, 6);
            metal(steel * .48f);
            tile(24.24f, -2.32f, 1.41f, 1.88f, .41f);
            metal(iron * .59f);
            tile(24.24f, -2.7f, 1.13f, 1.55f, .26f);
            neon(ice * 2.96f);
            tile(24.24f, -2.96f, .39f, 1.23f, .13f);
        }
        if (i % 8 == 0) {
            metal(steel * .28f);
            tile(17.81f, 42, 1.49f, .98f, 40);
            neon(ember * 1.76f);
            tile(16.31f, 26, .08f, .21f, 23);
        }
    }
    neon(ice * 1.74f);
    race(c - n * .83f, a, Y, 21.36f, .12f);
    metal(iron, COLLAR);
    race(c, a, Y, 18.23f, 1);
    metal(steel * .51f);
    race(c - n * .56f, a, Y, 24.89f, .56f);
    race(c - n * .59f, a, Y, 23.59f, .36f);
    for (int i = 0; i < 9; i++) {
        metal(steel * .36f);
        race(c + n * (i * 10 + 7), a, Y, 18.16f, 1.1f);
        race(c + n * (i * 10 + 8.5f), a, Y, 18.08f, .36f);
        neon(ember * (1.8f * expf(-i * .34f)));
        race(c + n * (i * 10 + 6.4f), a, Y, 17.32f, .18f);
        metal(iron);
        race(c + n * (i * 10 + 9), a, Y, 23, 2);
    }
    metal(iron * .09f);
    cyl(c + n * 103, c + n * 104, 21);
    // The drop pipes sit on a pair of bolted saddles on the casing.
    for (float sign : {-1.f, 1.f}) {
        float radius = sign > 0 ? 8 : 12;
        V3 center = c + n * (sign > 0 ? 19 : 27);
        V3 up = Y * sign;
        metal(iron * .74f, COLLAR);
        cyl(center + up * 19, center + up * 26, radius * 1.23f);
        metal(steel * .51f);
        cyl(center + up * 25.4f, center + up * 26.5f, radius * 1.35f);
        cyl(center + up * 26.69f, center + up * 27.49f, radius * 1.35f);
        for (int i = 0; i < 24; i++) {
            float t = i * PI / 12;
            V3 q = center + (a * cosf(t) + n * sinf(t)) * (radius * 1.26f);
            metal(steel * .77f, RIVET);
            cyl(q + up * 25.12f, q + up * 27.88f, radius * .047f);
        }
        neon(ice * 2.51f);
        cyl(center + up * 26.45f, center + up * 26.78f, radius * 1.22f);
    }
    pipe(c + Y * 21 + n * 19, c + Y * 139 + n * 19, 8, 5);
    pipe(c - Y * 21 + n * 27, c - Y * 83 + n * 27, 12, 5);
}

// A service bridge doubles as a bundle of cable trays.
static void gantry(V3 p, V3 q, float size, bool near = false) {
    V3 d = norm(q - p), face = cross(d, Y);
    auto at = [&](float x, float y, float z) { return mix(p, q, x) + (face * z + Y * y) * size; };
    auto span = [&](float y, float z, float h, float w) {
        beam(at(0, y, z), at(1, y, z), size * h, size * w);
    };
    metal(iron, SHELL);
    span(-.49f, 0, .5f, 3.74f);
    for (float s : {1.f, -1.f}) {
        if (near && s > 0)
            continue;
        metal(steel * .51f);
        span(-.81f, s * 3.65f, .27f, .27f);
        metal(iron, COLLAR);
        for (float y : {1.51f, 3.37f}) {
            cyl(at(0, y, s * 3.59f), at(1, y, s * 3.59f), size * (y < 2 ? .092f : .165f));
        }
        int count = int(len(q - p) / (size * 3.45f));
        for (int j = 0; j < count; j++) {
            float x = j / float(count);
            metal(steel * .47f);
            beam(at(x, -1.22f, s * 3.62f), at(x, 3.41f, s * 3.62f), size * .17f, size * .12f);
            if (near) {
                for (float y : {1.51f, 3.37f}) {
                    V3 center = at(x, y, s * 3.59f);
                    metal(steel * .42f);
                    cyl(center - d * .26f, center + d * .26f, y < 2 ? .168f : .226f);
                    metal(steel * .76f, RIVET);
                    for (float side : {-1.f, 1.f})
                        cyl(center + d * (.23f * side), center + d * (.296f * side), y < 2 ? .19f : .244f);
                }
                metal(iron, PAINT);
                oriented(at(x, .32f, s * 3.64f), v3(.32f, .42f, .31f) * size, d, Y);
                metal(steel * .62f, RIVET);
                cyl(at(x, .42f, s * 3.64f), at(x, .42f, s * 3.26f), .15f);
            }
            if (j % 3 == 1) {
                metal(iron, PANEL);
                oriented(at(x, .56f, s * 3.6f), v3(.59f, 1.7f, .41f) * size, d, Y);
                pen(SAFETY, bronze, .036f, .55f);
                oriented(at(x, 2.64f, s * 3.6f), v3(.58f, .36f, .41f) * size, d, Y);
                metal(iron, COLLAR);
                oriented(at(x, 3.34f, s * 3.6f), v3(.72f, .31f, .52f) * size, d, Y);
                neon(ice * 3.6f);
                oriented(at(x, 3.64f, s * 3.6f), v3(.57f, .051f, .39f) * size, d, Y);
                neon(ORANGE * 1.8f);
                oriented(at(x, 1.82f, s * 3.6f), v3(.48f, .19f, .42f) * size, d, Y);
                if (near) {
                    metal(iron * .61f);
                    for (int k = -1; k < 2; k++) {
                        oriented(at(x + .27f * k * size / len(q - p), 3.69f, s * 3.6f),
                                 v3(.023f, .052f, .38f) * size, d, Y);
                        oriented(at(x + .27f * k * size / len(q - p), 1.82f, s * 3.6f),
                                 v3(.023f, .19f, .44f) * size, d, Y);
                    }
                    metal(steel * .53f);
                    for (float side : {-1.f, 1.f}) {
                        V3 core = at(x + .41f * side * size / len(q - p), 3.31f, s * 3.6f);
                        cyl(core, core + face * .56f, .099f);
                    }
                    lamp(at(x, 3.97f, s * 3.51f), ice * 2.38f, -Y, -2, -2, .13f);
                    lamp(at(x, 2.2f, s * 2.9f), ember * (4.6f * size * size), -Y, -2, -2, .024f);
                    metal(iron * .56f);
                    cable(at(x, 1.27f, s * 3.18f), at(x + 3.f / count, 1.27f, s * 3.18f), 1.17f * size,
                          .12f * size);
                }
            }
        }
    }
    if (near) {
        metal(iron, VANES);
        span(-.03f, 0, .084f, 1.86f);
        metal(bronze, SAFETY);
        span(.045f, -2.61f, .028f, .41f);
        for (float z : {-2.03f, -3.15f, 2.09f, 3.16f}) {
            metal(steel * .64f);
            span(.038f, z, .071f, .084f);
        }
    }
}
static void works() {
    Rng r{311};
    for (int j = 0; j < 4; j++) {
        float z = -192 - 81 * j;
        for (int i = -8; i <= 8; i++) {
            float x = 34 * i + r.f() * 12;
            float w = 9 + 15 * r.f();
            float q = z + r.f() * 24;
            if (fabsf(x / (-q) - .13f) < .08f && j < 2)
                continue;
            metal(iron * (.46f + r.f()), EXHAUST);
            box({x, -31, q}, {w * .71f, 124, w * .5f});
            metal(iron * .77f, PANEL);
            box({x - w * .68f, -28, q + w * .5f}, {w * .24f, 139, w * .25f});
            for (int k = 0; k < 4; k++) {
                float y = 24 * k - r.f() * 11 - 32;
                metal(steel * .32f, SHELL);
                box({x, y, q}, {w * .95f, 1.51f, w * .69f});
                neon(r.f() < .21f ? ORANGE * 2 : azure * 2);
                box({x, y - .92f, q}, {w * .97f, .26f, w * .71f});
            }
        }
    }
    gantry({-140, 32, -171}, {100, 32, -151}, .76f);
    gantry({-110, 2, -188}, {100, 2, -157}, .71f);
    gantry({-148, 67, -237}, {160, 67, -267}, 1.08f);
    pipe({-110, 27, -171}, {100, 27, -151}, 2.63f, 13);
    pipe({-60, 5, -184}, {130, 5, -184}, 1.4f, 12);
    for (int i = 0; i < 7; i++) {
        float x = -118 + r.f() * 20;
        V3 a = {x, 53 + 5 * r.f(), -128}, b = {88, 71 + 3 * r.f(), -147};
        metal(steel * .36f);
        cable(a, b, 28 + r.f() * 11, .17f + r.f() * .27f);
    }
    for (int i = 0; i < 4; i++) {
        float x = 90 + i * 5.8f;
        pipe({x, -51, -94}, {x, 121, -94}, 2.73f, 9);
    }
    for (int i = 0; i < 6; i++) {
        V3 a = {48 + i * 1.7f, 71, -182};
        pipe(a, a - Y * 160, .68f, 14);
    }
    pipe({-1, -74, -159}, {-1, 96, -159}, 4, 9);
    pipe({-6, -74, -159}, {-6, 96, -159}, 1.52f, 14);
    gantry({-109, 8, -69}, {-28, 8, -91}, .58f);
    lamp({-56, 13, -75}, ice * 524, -Y, -2, -2, 1.63f);
    for (int i = 0; i < 4; i++) {
        V3 base = {-65 + i * 2.91f, 26, -88};
        V3 corner = base + Y * (3 + i * 1.71f);
        V3 start = corner - X * 31;
        float r = i == 3 ? 1.15f : .65f;
        pipe(base - Y * 48, base, r, 7, steel * .51f);
        metal(steel * .37f);
        arc(base - X * (3 + i * 1.71f), X, Y, 3 + i * 1.71f, 0, PI * .5f, r);
        pipe(start, corner - X * (3 + i * 1.71f), r, 2, iron * 1.31f);
        for (int j = 0; j < 2; j++) {
            V3 end = j == 0 ? base : corner - X * (3 + i * 1.71f);
            V3 d = j == 0 ? -Y : -X;
            metal(steel * .49f, COLLAR);
            cyl(end - d * .18f, end + d * .24f, r * 1.36f);
            cyl(end + d * .43f, end + d * .64f, r * 1.33f);
        }
        neon(i == 3 ? ORANGE * 2.8f : ice * 1.75f);
        cyl(base - Y * 13, base - Y * 13.31f, r * 1.08f);
    }
    for (int i = 0; i < 7; i++) {
        metal(steel * .38f);
        V3 p = {-78, 26.65f + i * .73f, -82};
        V3 q = {-14, 38.57f + i * .34f, -128};
        cable(p, q, 8 + i * .67f, .16f);
    }
    // A walk across the crown of the receiving pipe.
    V3 start = {41, 32, -182}, end = {103, 32, -102};
    gantry(start, end, .74f);
    for (float t : {.18f, .35f, .49f, .62f, .72f, .88f}) {
        V3 p = mix(start, end, t);
        metal(steel * .31f, PANEL);
        if (t < .46f || t > .69f) {
            box(p + Y * 17, {.68f, 18, .72f});
            beam(p + Y * 7, p - norm(end - start) * 4, .48f, .41f);
        } else {
            float drop = t < .52f ? 7.09f : 5.43f;
            box(p - Y * drop, {.59f, drop, 1.31f});
            beam(p - Y * 6, p + norm(end - start) * 3, .38f, .43f);
        }
        neon(ember * 2.7f);
        box(p - Y * 1.02f, {.37f, .19f, 2.59f});
    }
    gantry({-2, 10, -10}, {56, 10, -49}, .96f, true);
    for (int i = 0; i < 3; i++) {
        metal(iron * .5f);
        cable({-70, 53 + i * 1.1f, -68}, {-27, 38 + i * 1.34f, -99}, 9 + i * 1.02f, .24f);
    }
}

// The tracer sees solid trough walls, while the much finer fibres accumulate
// on the tangent plane. Both use the same centreline in world space.
namespace current {
using namespace night;
const Path river = {{-83, 1, -67}, {-47, 1, -57}, {-15, 0, -51}, {5.4f, 0, -55}, {18, 1, -69},
                    {35, 1, -93},  {54, 0, -115}, {68, 0, -126}, {96, 0, -145},  {126, 0, -165}};
static V3 right(float t) { return norm(cross(river(t + .002f) - river(t - .002f), Y)); }
static P proj(V3 p) { return pt(480 - lens * p.x / p.z, horizon + lens * (p.y - 27) / p.z); }
static void trough() {
    for (int i = 0; i < 120; i++) {
        float t = i / 120.f, u = (i + 1) / 120.f;
        if (t > .723f)
            break;
        V3 a = river(t), b = river(u);
        V3 d = norm(b - a), r = right(t), s = right(u);
        metal(iron * .38f, SHELL);
        beam(a - Y * 13 - d * .9f, b - Y * 13 + d * .9f, 3.71f, 16.7f);
        for (float sign : {-1.f, 1.f}) {
            V3 p = a + r * (15 * sign), q = b + s * (15 * sign);
            auto edge = [&](float h, float w, float v) {
                beam(p + Y * h - d * .45f, q + Y * h + d * .45f, w, v);
            };
            metal(iron * .37f, SHELL);
            edge(-9.53f, 4.69f, 1.54f);
            metal(steel * .19f);
            edge(-4.88f, .41f, 1.68f);
            metal(iron * .38f);
            for (float off : {-.92f, .39f})
                rcone(p + r * off - Y * 4.39f, q + s * off - Y * 4.39f, .27f, .27f);
            if (i % 5 == 0) {
                V3 dir = norm(cross(Y, r));
                metal(iron * .65f, PAINT);
                oriented(p - Y * 9.46f, {1.06f, 5.31f, 2.16f}, dir, Y);
                metal(steel * .27f, COLLAR);
                oriented(p - Y * 4.21f, {.84f, .33f, 2.08f}, dir, Y);
                metal(iron * .25f);
                oriented(p - Y * 3.88f, {.69f, .12f, 1.62f}, dir, Y);
                if (i % 15 != 0) {
                    neon((sign < 0 ? ORANGE : ice) * 2.31f);
                    oriented(p - Y * 3.72f, {.13f, .07f, 1.34f}, dir, Y);
                }
            }
        }
    }
    for (float sign : {-1.f, 1.f}) {
        V3 side = right(.718f) * sign;
        V3 d = norm(cross(Y, side));
        V3 corner = river(.718f) + side * 15;
        metal(iron * .68f, PANEL);
        oriented(corner - Y * 7, {4.5f, 6.1f, 2.48f}, d, Y);
        metal(steel * .46f, SHELL);
        for (float off : {-.92f, .39f}) {
            V3 o = corner + right(.718f) * off - Y * 4.39f - d * (4.52f * sign);
            cyl(o, o - d * (1.72f * sign), .36f);
            metal(steel * .62f, COLLAR);
            cyl(o - d * (.17f * sign), o - d * (.44f * sign), .67f);
            cyl(o - d * (.67f * sign), o - d * (.89f * sign), .57f);
        }
        metal(steel * .47f, SAFETY);
        oriented(corner - Y * .92f, {4.51f, .34f, 2.49f}, d, Y);
        metal(iron, COLLAR);
        for (int i = -2; i <= 2; i++) {
            V3 p = corner + d * (1.66f * i) - Y * .48f;
            cyl(p, p + Y * 1.19f, .7f);
            neon(ORANGE * 3);
            cyl(p + Y * 1.19f, p + Y * 1.38f, .56f);
            metal(iron, COLLAR);
        }
    }
    for (int i = 0; i < 10; i++) {
        float t = .12f + i * .072f;
        V3 col = mix(azure, ORANGE, sm(.13f, .445f, t));
        lamp(river(t) + Y * 2, col * 231, -Y, -2, -2, 3.64f);
    }
}
static void packet3d(V3 p, V3 length, V3 w, V3 h, V3 light) {
    // Three principal directions for the ribs, with a trailing pair of lines.
    float rad = std::min(.23f, len(proj(p + w) - proj(p)) * .13f);
    for (float s : {1.f, -1.f})
        for (float t : {1.f, -1.f}) {
            P a = proj(p + h * s + w * t - length), b = proj(p + h * s + w * t + length);
            silk(a, b, rad, light * (t > 0 ? 1.3f : .74f));
            silk(a, a + (a - b) * 1.27f, rad * .7f, light * .15f);
            silk(proj(p + h * s + w + length * t), proj(p + h * s - w + length * t), rad, light);
            silk(proj(p + h + w * s + length * t), proj(p - h + w * s + length * t), rad, light);
        }
    P l = proj(p + length - h + w), m = proj(p - length - h + w), n = proj(p + length + h + w),
      o = proj(p - length + h + w);
    float H = len(n - l);
    int count = std::max(1, int(ceilf(H * scale)));
    for (int i = 0; i < count; i++) {
        float t = (i + .5f) / count;
        silk(mix(l, n, t), mix(m, o, t), .21f, light * ((.27f + .26f * sq(t)) * (H / count / .37f)));
    }
    gem(n, .35f, light * 2.6f, 1.16f);
}
static void charge() {
    scale = std::clamp(image_width / 800, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
    Rng r{4111};
    for (int i = 0; i < 626; i++) {
        int b = i % 13;
        float e = dust(r), g = dust(r), h = dust(r), seed = r.f(), ph = 2 * PI * h2(37, b),
              turn = 5 + 7 * h2(89, b);
        float spread = i % 9 == 1 ? 1.48f : .82f;
        auto loc = [&](float t) {
            float swirl = turn * t + ph + .5f * sinf(t * 13 + seed);
            float x =
                3.7f * sinf(swirl) + 8.2f * (h2(347, b) - .5f) + 3 * e + 1.2f * (n2(t * 12, seed * 27) - .5f);
            float y = 3.5f * cosf(swirl) + 5.2f * (h2(723, b) - .5f) + 2.6f * g +
                      1.7f * (n2(t * 14, seed * 79) - .5f);
            float wave = sm(.11f, .38f, t) * sm(.71f, .41f, t);
            y += wave * (2.68f * sinf(t * 12 + ph) + 2.19f);
            float k = spread * sm(1.21f, .66f, t);
            return river(t) + (right(t) * x + Y * y) * k;
        };
        V3 deep = mix(azure, ice, .67f * r.f());
        V3 hot = mix(ember, ACCENT, r.f());
        if (i % 15 == 1)
            deep = ORANGE;
        if (i % 17 == 1)
            hot = ice;
        auto color = [&](float t) {
            return mix(deep, hot, sm(.16f, .419f, t + .133f * h)) * sm(.974f, .581f, t);
        };
        float rad = .078f + .21f * sq(r.f());
        float amp = .184f + 1.49f * sq(sq(r.f()));
        if (i % 7 == 0) {
            rad *= 7.6f;
            amp *= .24f;
        }
        if (i % 21 == 1) {
            amp *= 2.06f;
        }
        P a = proj(loc(.018f));
        for (int k = 1; k <= 300; k++) {
            float t = .018f + .93f * k / 300.f;
            P z = proj(loc(t));
            float gain = (.11f + sq(n2(t * 18, 31 * seed)) + .91f * n2(t * 7, 86 * seed)) * amp;
            silk(a, z, rad * (1.34f - .85f * t), color(t) * gain);
            a = z;
        }
        for (int j = 0; j < 22; j++) {
            float t = .073f + .85f * r.f();
            V3 p = loc(t), d = norm(loc(t + .002f) - loc(t - .002f));
            V3 power = color(t) * (.16f + 5.6f * sq(r.f()));
            if (j == 0 && i < 468) {
                V3 side = right(t);
                float w = .11f + .44f * sq(r.f()), l = w * (1.25f + 2.3f * r.f()), roll = dust(r) * .46f;
                V3 sideAxis = side * cosf(roll) + Y * sinf(roll), up = norm(cross(sideAxis, d));
                packet3d(p, d * l, sideAxis * w, up * (w * .82f), power * 1.17f);
            } else if (r.f() < .47f) {
                P q = proj(p), z = proj(p - d * (.2f + 2.19f * sq(r.f())));
                silk(q, z, .072f + .21f * sq(r.f()), power * 1.73f);
            } else {
                p += Y * (dust(r) * 6.21f) + right(t) * (dust(r) * 6.63f);
                float w = .084f + .33f * sq(r.f());
                if (j % 19 == 0)
                    gem(proj(p), w * 1.61f, power * 1.2f, 1.5f);
                else
                    dotlight(proj(p), w, power * 1.83f);
            }
        }
    }
}
static V3 radiance(V3 d, float dist) {
    float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    float depth = -dist * d.z;
    float shaft = x + .44f * y;
    float fog = sm(77, 193, depth) * gauss((shaft - 622) / 107) * sm(374, 95, y);
    float w = fbm2(x * .008f, y * .014f, 4);
    float beam = .22f + sq(n2(shaft * .056f, 7)) + .78f * n2(shaft * .019f, 64);
    V3 haze = ice * (.336f * fog * beam * (.28f + 1.47f * w));
    haze += azure *
            (.153f * sm(69, 165, depth) * gauss((y - 275 + 72 * (w - .5f)) / 54) * (.16f + 1.46f * sq(w)));
    float mist = gauss((y - 269 - (w - .5f) * 86) / 36) * sm(66, 137, depth);
    float steam = gauss((x - 116 + (w - .5f) * 49) / 61) * sm(216, 291, y) + gauss((x - 536) / 98);
    haze += mix(azure, ice, .28f) * (.31f * mist * steam * (.12f + sq(w) * 1.81f));
    float z = mixf(46, 67, sm(456, 692, x));
    z = mixf(z, 133, sm(681, 814, x));
    haze += ice * (.49f * gauss((x - 221) / 30) * gauss((y - 91) / .53f));
    return haze + read(x, y) * sm(z - 8, z, depth);
}
} // namespace current

static void build_scene() {
    cam = {{0, 27, 0}, -Z, X, Y, lens / 540};
    FOG_S = .00134f;
    FOG_H = 254;
    FOG_AMB = azure * .015f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.39f, .85f, -.33f));
    SUN_COL = ice * 3.6f;
    SUN_SOFT = .098f;
    AMB_SKY = azure * .106f;
    AMB_GND = mix(azure, ember, .48f) * .032f;
    AO_DIST = 4;
    VIGN = .48f;
    EXPOSURE = .81f;
    VOL_LAMP_MIN = 13;
    FIREFLY = 16;
    T_FAR = 719;
    valve();
    outlet();
    works();
    current::trough();
    current::charge();
    AIR_LIGHT = current::radiance;
}
