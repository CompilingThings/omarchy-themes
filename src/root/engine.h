// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// CPU ray tracer. A binned surface-area BVH holds the cavern, tree and
// lanterns. Lighting and mist have separate variance estimates for filtering.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <string>
#include <omp.h>
#include <png.h>

struct V3 {
    float x, y, z;
};
static inline V3 v3(float x, float y, float z) {
    return {x, y, z};
}
static inline V3 operator+(V3 a, V3 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
static inline V3 operator-(V3 a, V3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
static inline V3 operator-(V3 a) {
    return {-a.x, -a.y, -a.z};
}
static inline V3 operator*(V3 a, float s) {
    return {a.x * s, a.y * s, a.z * s};
}
static inline V3 operator*(float s, V3 a) {
    return {a.x * s, a.y * s, a.z * s};
}
static inline V3 operator*(V3 a, V3 b) {
    return {a.x * b.x, a.y * b.y, a.z * b.z};
}
static inline V3 operator/(V3 a, float s) {
    float i = 1 / s;
    return {a.x * i, a.y * i, a.z * i};
}
static inline V3 &operator+=(V3 &a, V3 b) {
    a = a + b;
    return a;
}
static inline V3 &operator*=(V3 &a, float s) {
    a = a * s;
    return a;
}
static inline float dot(V3 a, V3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline V3 cross(V3 a, V3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
static inline float len(V3 a) {
    return sqrtf(dot(a, a));
}
static inline V3 norm(V3 a) {
    return a / len(a);
}
static inline V3 mix(V3 a, V3 b, float k) {
    return a + (b - a) * k;
}
static inline float mixf(float a, float b, float k) {
    return a + (b - a) * k;
}
static inline float sat(float x) {
    return x < 0 ? 0 : x > 1 ? 1 : x;
}
static inline float sq(float x) {
    return x * x;
}
static inline float sm(float a, float b, float x) {
    float t = sat((x - a) / (b - a));
    return t * t * (3 - 2 * t);
}
static inline float lum(V3 c) {
    return .2126f * c.x + .7152f * c.y + .0722f * c.z;
}
static inline float fr(float x) {
    return x - floorf(x);
}
static const float PI = 3.14159265f;

// ---------- hashing / noise
static inline uint32_t hsh(uint32_t s) {
    s = (s ^ (s >> 16)) * 0x7feb352du;
    s = (s ^ (s >> 15)) * 0x846ca68bu;
    return s ^ (s >> 16);
}
static inline float h1(uint32_t s) {
    return (hsh(s) >> 8) * (1.f / 16777216.f);
}
static inline float h2(int i, int j) {
    return h1(0x9e3779b1u * (uint32_t)i + 0x51d7348du * (uint32_t)j + 2735u);
}
static inline float h3(int i, int j, int k) {
    return h1(0x9e3779b1u * (uint32_t)i + 0x51d7348du * (uint32_t)j + 0x2c1b3c6du * (uint32_t)k + 977u);
}
static inline float n2(float x, float y) {
    int i = floorf(x), j = floorf(y);
    float u = x - i, w = y - j;
    u = u * u * (3 - 2 * u);
    w = w * w * (3 - 2 * w);
    return mixf(mixf(h2(i, j), h2(i + 1, j), u), mixf(h2(i, j + 1), h2(i + 1, j + 1), u), w);
}
static inline float n3(V3 p) {
    int i = floorf(p.x), j = floorf(p.y), k = floorf(p.z);
    float u = p.x - i, w = p.y - j, q = p.z - k;
    u = u * u * (3 - 2 * u);
    w = w * w * (3 - 2 * w);
    q = q * q * (3 - 2 * q);
    float a = mixf(mixf(h3(i, j, k), h3(i + 1, j, k), u), mixf(h3(i, j + 1, k), h3(i + 1, j + 1, k), u), w);
    float b = mixf(mixf(h3(i, j, k + 1), h3(i + 1, j, k + 1), u),
                   mixf(h3(i, j + 1, k + 1), h3(i + 1, j + 1, k + 1), u), w);
    return mixf(a, b, q);
}
static inline float fbm2(float x, float y, int oct) {
    float s = 0, a = .5f;
    for (int i = 0; i < oct; i++) {
        s += a * n2(x, y);
        x = x * 2.03f + 17.1f;
        y = y * 2.03f - 9.7f;
        a *= .5f;
    }
    return s;
}
static inline float fbm3(V3 p, int oct) {
    float s = 0, a = .5f;
    for (int i = 0; i < oct; i++) {
        s += a * n3(p);
        p = p * 2.02f + v3(13.1f, 7.7f, -5.3f);
        a *= .5f;
    }
    return s;
}

struct Rng {
    uint32_t s;
    float f() {
        s = s * 747796405u + 2891336453u;
        uint32_t w = ((s >> ((s >> 28) + 4)) ^ s) * 277803737u;
        return ((w >> 22) ^ w) * (1.f / 4294967296.f);
    }
};

// ---------- scene description
enum { BOX, CYL, SPH, RCONE, ELL, HULL, PATCH };
struct Prim {
    int type, mat, seed;
    float refl, rough, par;
    V3 c, h, U, Vv,
        Wv; // box: centre, half size, axes.  cyl: c=a, U=axis, h.x=radius, h.y=length. sph: c, h.x=r
    V3 col, emis;
    V3 lo, hi;
    int cut;
    float cutA, cutC, cutD; // parameters for the procedural surfaces
    int h0, hn; // convex solid: its planes in hullpl (normal and distance, in the solid's own frame)
    int tag;    // free for a scene kit (Root: which name is grown into this limb)
};
static std::vector<float> hullpl;
struct Light {
    V3 pos, col, dir;
    float cosO, cosI, range;
    int hero;
    float rad;
};
struct Hit {
    float t;
    int id;
    V3 n;
    V3 lp;
    int face;
};
struct Surf {
    V3 alb, emis, n;
    float refl, rough, fres;
};

static std::vector<Prim> prims;
static std::vector<Light> lights;
#include "patch.h"
// current "pen" state for builders
static V3 penCol = {.2f, .2f, .2f}, penEmis = {0, 0, 0};
static float penRefl = 0.03f, penRough = .4f, penPar = 0;
static int penMat = 0, penSeed = 0;
static inline void pen(int mat, V3 col, float refl = .03f, float rough = .4f) {
    penMat = mat;
    penCol = col;
    penEmis = {0, 0, 0};
    penRefl = refl;
    penRough = rough;
    penPar = 0;
}
static inline Prim base() {
    Prim p{};
    p.mat = penMat;
    p.seed = penSeed++;
    p.refl = penRefl;
    p.rough = penRough;
    p.par = penPar;
    p.col = penCol;
    p.emis = penEmis;
    return p;
}
static int box(V3 c, V3 h) {
    Prim p = base();
    p.type = BOX;
    p.c = c;
    p.h = h;
    p.U = {1, 0, 0};
    p.Vv = {0, 1, 0};
    p.Wv = {0, 0, 1};
    prims.push_back(p);
    return prims.size() - 1;
}
static int boxY(V3 c, V3 h, float yaw) {
    Prim p = base();
    p.type = BOX;
    p.c = c;
    p.h = h;
    float cs = cosf(yaw), sn = sinf(yaw);
    p.U = {cs, 0, sn};
    p.Vv = {0, 1, 0};
    p.Wv = {-sn, 0, cs};
    prims.push_back(p);
    return prims.size() - 1;
}
// box whose local x runs from a to b (length), with half height hy and half width hz; up stays as vertical as
// possible
static int beam(V3 a, V3 b, float hy, float hz) {
    Prim p = base();
    p.type = BOX;
    p.c = (a + b) * .5f;
    V3 d = b - a;
    float L = len(d);
    p.U = d / L;
    V3 up = {0, 1, 0};
    if (fabsf(p.U.y) > .999f) up = {1, 0, 0};
    p.Wv = norm(cross(p.U, up));
    p.Vv = cross(p.Wv, p.U);
    p.h = {L * .5f, hy, hz};
    prims.push_back(p);
    return prims.size() - 1;
}
static int cyl(V3 a, V3 b, float r) {
    Prim p = base();
    p.type = CYL;
    p.c = a;
    V3 d = b - a;
    float L = len(d);
    p.U = d / L;
    p.h = {r, L, 0};
    V3 up = fabsf(p.U.y) > .9f ? v3(1, 0, 0) : v3(0, 1, 0);
    p.Wv = norm(cross(p.U, up));
    p.Vv = cross(p.Wv, p.U);
    prims.push_back(p);
    return prims.size() - 1;
}
// tapered capsule from a (radius ra) to b (radius rb)
static int rcone(V3 a, V3 b, float ra, float rb) {
    Prim p = base();
    p.type = RCONE;
    p.c = a;
    V3 d = b - a;
    float L = len(d);
    p.U = d / L;
    p.h = {ra, L, rb};
    if (L <= fabsf(ra - rb) + 1e-4f) {
        p.type = SPH;
        p.c = ra > rb ? a : b;
        p.h = {fmaxf(ra, rb), 0, 0};
    }
    V3 up = fabsf(p.U.y) > .9f ? v3(1, 0, 0) : v3(0, 1, 0);
    p.Wv = norm(cross(p.U, up));
    p.Vv = cross(p.Wv, p.U);
    prims.push_back(p);
    return prims.size() - 1;
}
// ellipsoid: centre, radii along right/up/forward of a frame turned by yaw
static int ell(V3 c, V3 r, float yaw = 0) {
    Prim p = base();
    p.type = ELL;
    p.c = c;
    p.h = r;
    float cs = cosf(yaw), sn = sinf(yaw);
    p.U = {cs, 0, sn};
    p.Vv = {0, 1, 0};
    p.Wv = {-sn, 0, cs};
    prims.push_back(p);
    return prims.size() - 1;
}
static int dome(V3 c, V3 r, float yaw = 0) {
    int i = ell(c, r, yaw);
    prims[i].cut = 1;
    return i;
} // upper half of an ellipsoid, open below
static int sph(V3 c, float r) {
    Prim p = base();
    p.type = SPH;
    p.c = c;
    p.h = {r, 0, 0};
    prims.push_back(p);
    return prims.size() - 1;
}
// convex solid around a handful of corner points: every plane through three of them that has all the others
// behind it
static int hull(const V3 *pts, int n) {
    Prim p = base();
    p.type = HULL;
    V3 c = {0, 0, 0};
    for (int i = 0; i < n; i++)
        c += pts[i];
    c = c / float(n);
    p.c = c;
    p.U = {1, 0, 0};
    p.Vv = {0, 1, 0};
    p.Wv = {0, 0, 1};
    p.h0 = hullpl.size() / 4;
    p.hn = 0;
    V3 e = {0, 0, 0};
    float sc = 0;
    for (int i = 0; i < n; i++) {
        V3 q = pts[i] - c;
        e = {fmaxf(e.x, fabsf(q.x)), fmaxf(e.y, fabsf(q.y)), fmaxf(e.z, fabsf(q.z))};
        sc = fmaxf(sc, len(q));
    }
    p.h = e;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++) {
                V3 nn = cross(pts[j] - pts[i], pts[k] - pts[i]);
                float l = len(nn);
                if (l < 1e-7f * sc * sc) continue;
                nn = nn / l;
                float d = dot(nn, pts[i] - c);
                float mn = 0, mx = 0;
                for (int m = 0; m < n; m++) {
                    float t = dot(nn, pts[m] - c) - d;
                    mn = fminf(mn, t);
                    mx = fmaxf(mx, t);
                }
                float eps = sc * 2e-3f;
                if (mx > eps && mn < -eps) continue;
                if (mx > eps) {
                    nn = -nn;
                    d = -d;
                }
                bool dup = false;
                for (int q = 0; q < p.hn; q++) {
                    const float *f = &hullpl[(p.h0 + q) * 4];
                    if (f[0] * nn.x + f[1] * nn.y + f[2] * nn.z > .9995f && fabsf(f[3] - d) < eps * 2) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) {
                    hullpl.push_back(nn.x);
                    hullpl.push_back(nn.y);
                    hullpl.push_back(nn.z);
                    hullpl.push_back(d);
                    p.hn++;
                }
            }
    prims.push_back(p);
    return prims.size() - 1;
}
static int hull(std::initializer_list<V3> pts) {
    return hull(pts.begin(), (int)pts.size());
}
static float LIGHT_CUT = .004f;
static int lamp(V3 pos, V3 col, V3 dir = {0, -1, 0}, float cosO = -2, float cosI = -2, int hero = 0,
                float rad = .1f) {
    Light l{pos, col, norm(dir), cosO, cosI, 0, hero, rad};
    l.range = sqrtf(lum(col) / LIGHT_CUT);
    lights.push_back(l);
    return lights.size() - 1;
}
// a small person, ~1.75 m tall, feet at p, facing yaw
static void person(V3 p, float yaw, V3 coat, float s = 1) {
    V3 keepC = penCol;
    int km = penMat;
    float kr = penRefl, ko = penRough;
    V3 r = {cosf(yaw) * s, 0, sinf(yaw) * s}, f = {-sinf(yaw) * s, 0, cosf(yaw) * s}, u = {0, s, 0};
    float st = (h1(penSeed * 7 + 3) - .5f) * .5f;
    pen(0, coat * .55f, .02f, .6f);
    for (int sd = -1; sd <= 1; sd += 2) {
        V3 hip = p + r * (sd * .1f) + u * .88f, knee = p + r * (sd * .11f) + f * (sd * st * .22f) + u * .47f,
           foot = p + r * (sd * .12f) + f * (sd * st * .3f) + u * .06f;
        cyl(hip, knee, .085f * s);
        cyl(knee, foot, .068f * s);
        sph(knee, .07f * s);
        beam(foot - f * .08f + u * -.01f, foot + f * .17f - u * .01f, .045f * s, .055f * s);
    }
    pen(0, coat, .02f, .6f);
    cyl(p + u * .84f, p + u * 1.12f, .16f * s);
    cyl(p + u * 1.1f, p + u * 1.4f, .185f * s);
    sph(p + u * 1.4f, .185f * s);
    cyl(p + u * .8f, p + u * .9f, .165f * s);
    for (int sd = -1; sd <= 1; sd += 2) {
        V3 sh = p + r * (sd * .215f) + u * 1.43f, el = p + r * (sd * .26f) - f * (sd * st * .12f) + u * 1.14f,
           ha = p + r * (sd * .27f) + f * (.05f - sd * st * .2f) + u * .88f;
        sph(sh, .075f * s);
        cyl(sh, el, .058f * s);
        cyl(el, ha, .048f * s);
        sph(ha, .05f * s);
    }
    cyl(p + u * 1.5f, p + u * 1.6f, .06f * s);
    pen(0, coat * .8f, .02f, .6f);
    sph(p + u * 1.67f, .115f * s);
    sph(p + u * 1.69f - f * .02f, .12f * s);
    penCol = keepC;
    penMat = km;
    penRefl = kr;
    penRough = ko;
}
// turn every primitive added since index i0 about a vertical axis through pivot
static void rotY(size_t i0, V3 pivot, float ang) {
    float cs = cosf(ang), sn = sinf(ang);
    auto rv = [&](V3 a) { return v3(a.x * cs - a.z * sn, a.y, a.x * sn + a.z * cs); };
    for (size_t i = i0; i < prims.size(); i++) {
        Prim &p = prims[i];
        p.c = pivot + rv(p.c - pivot);
        p.U = rv(p.U);
        p.Vv = rv(p.Vv);
        p.Wv = rv(p.Wv);
    }
}
// turn every primitive added since i0 about any axis through pivot
static void rotA(size_t i0, V3 pivot, V3 ax, float ang) {
    ax = norm(ax);
    float cs = cosf(ang), sn = sinf(ang);
    auto rv = [&](V3 a) { return a * cs + cross(ax, a) * sn + ax * (dot(ax, a) * (1 - cs)); };
    for (size_t i = i0; i < prims.size(); i++) {
        Prim &p = prims[i];
        p.c = pivot + rv(p.c - pivot);
        p.U = rv(p.U);
        p.Vv = rv(p.Vv);
        p.Wv = rv(p.Wv);
    }
}
static void move(size_t i0, V3 d) {
    for (size_t i = i0; i < prims.size(); i++)
        prims[i].c += d;
}
static void rotY_lights(size_t i0, V3 pivot, float ang) {
    float cs = cosf(ang), sn = sinf(ang);
    auto rv = [&](V3 a) { return v3(a.x * cs - a.z * sn, a.y, a.x * sn + a.z * cs); };
    for (size_t i = i0; i < lights.size(); i++) {
        Light &l = lights[i];
        l.pos = pivot + rv(l.pos - pivot);
        l.dir = rv(l.dir);
    }
}

// ---------- scene hooks (defined by the scene file)
struct Camera {
    V3 pos, fwd, right, up;
    float focal;
};
static Camera cam;
static int IMG_H = 2160; // height of the picture being rendered, known before build_scene runs
static void set_camera(V3 pos, V3 target, float fovy_deg, float roll = 0) {
    cam.pos = pos;
    cam.fwd = norm(target - pos);
    cam.right = norm(cross(v3(0, 1, 0), cam.fwd));
    cam.up = cross(cam.fwd, cam.right);
    cam.focal = .5f / tanf(fovy_deg * PI / 360.f);
    (void)roll;
}
static void build_scene();
static V3 sky(V3 d);
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s);
static void ground_surf(V3 p, float dist, Surf &s);
static V3 AMB_SKY = {.02f, .03f, .05f}, AMB_GND = {.01f, .01f, .012f};
static float FOG_S = .004f, FOG_H = 30.f, FOG_G = .6f;
static V3 FOG_ALB = {1, 1, 1}, FOG_AMB = {.02f, .03f, .05f};
static float T_FAR = 1500.f, AO_DIST = 6.f, EXPOSURE = 1.f, BLOOM = 1.f, VIGN = .3f;
static V3 WHITE_TINT = {1, 1, 1};
static float TOP_CALM = .45f, FIREFLY = 10, SHIN_MAX = 80, REFL_ROUGH_MAX = .15f;
static int DET_MAX = 28;  // up to this many lamps near a point are all evaluated (no sampling noise)
static float DENOISE = 1; // strength of the noise filter (0 = off)
static thread_local int g_depth = 0, g_s = 0, g_spp = 1;
static thread_local float g_r1 = 0, g_d0 = 0;
static float VOL_LAMP_MIN =
    0; // lamps weaker than this throw no glow into the fog (a scene with hundreds of small lamps)
// a glowing medium (fire, beams, aurora mist): EMIT gives what a point sends out per metre and returns how much
// it blocks per metre; EMIT_RANGE narrows the stretch of a ray that needs looking at
static float (*EMIT)(V3, V3 &) = nullptr;
static bool (*EMIT_RANGE)(V3, V3, float &, float &) = nullptr;
static int EMIT_STEPS = 40;

// ---------- BVH
struct Node {
    V3 lo, hi;
    int left, right, start, count;
};
static std::vector<Node> nodes;
static std::vector<int> order;
static void prim_bounds(Prim &p) {
    if (p.type == PATCH) return;
    if (p.type == BOX || p.type == HULL) {
        V3 e = {fabsf(p.U.x) * p.h.x + fabsf(p.Vv.x) * p.h.y + fabsf(p.Wv.x) * p.h.z,
                fabsf(p.U.y) * p.h.x + fabsf(p.Vv.y) * p.h.y + fabsf(p.Wv.y) * p.h.z,
                fabsf(p.U.z) * p.h.x + fabsf(p.Vv.z) * p.h.y + fabsf(p.Wv.z) * p.h.z};
        p.lo = p.c - e;
        p.hi = p.c + e;
    } else if (p.type == RCONE) {
        V3 b = p.c + p.U * p.h.y;
        float r = p.h.x, q = p.h.z;
        p.lo = {fminf(p.c.x - r, b.x - q), fminf(p.c.y - r, b.y - q), fminf(p.c.z - r, b.z - q)};
        p.hi = {fmaxf(p.c.x + r, b.x + q), fmaxf(p.c.y + r, b.y + q), fmaxf(p.c.z + r, b.z + q)};
    } else if (p.type == CYL) {
        V3 b = p.c + p.U * p.h.y;
        float r = p.h.x;
        p.lo = {fminf(p.c.x, b.x) - r, fminf(p.c.y, b.y) - r, fminf(p.c.z, b.z) - r};
        p.hi = {fmaxf(p.c.x, b.x) + r, fmaxf(p.c.y, b.y) + r, fmaxf(p.c.z, b.z) + r};
    } else if (p.type == ELL) {
        V3 e = {fabsf(p.U.x) * p.h.x + fabsf(p.Vv.x) * p.h.y + fabsf(p.Wv.x) * p.h.z,
                fabsf(p.U.y) * p.h.x + fabsf(p.Vv.y) * p.h.y + fabsf(p.Wv.y) * p.h.z,
                fabsf(p.U.z) * p.h.x + fabsf(p.Vv.z) * p.h.y + fabsf(p.Wv.z) * p.h.z};
        p.lo = p.c - e;
        p.hi = p.c + e;
    } else {
        float r = p.h.x;
        p.lo = p.c - v3(r, r, r);
        p.hi = p.c + v3(r, r, r);
    }
}
static inline float axis(V3 a, int k) {
    return k == 0 ? a.x : k == 1 ? a.y : a.z;
}
static int build_node(int s, int e) {
    Node n;
    n.lo = v3(1e30f, 1e30f, 1e30f);
    n.hi = v3(-1e30f, -1e30f, -1e30f);
    V3 clo = n.lo, chi = n.hi;
    for (int i = s; i < e; i++) {
        Prim &p = prims[order[i]];
        n.lo = {fminf(n.lo.x, p.lo.x), fminf(n.lo.y, p.lo.y), fminf(n.lo.z, p.lo.z)};
        n.hi = {fmaxf(n.hi.x, p.hi.x), fmaxf(n.hi.y, p.hi.y), fmaxf(n.hi.z, p.hi.z)};
        V3 c = (p.lo + p.hi) * .5f;
        clo = {fminf(clo.x, c.x), fminf(clo.y, c.y), fminf(clo.z, c.z)};
        chi = {fmaxf(chi.x, c.x), fmaxf(chi.y, c.y), fmaxf(chi.z, c.z)};
    }
    n.left = n.right = -1;
    n.start = s;
    n.count = e - s;
    int id = nodes.size();
    nodes.push_back(n);
    if (e - s <= 4) return id;
    V3 ext = chi - clo;
    int ax = ext.x > ext.y ? (ext.x > ext.z ? 0 : 2) : (ext.y > ext.z ? 1 : 2);
    if (axis(ext, ax) < 1e-6f) return id;
    // binned SAH
    const int NB = 12;
    int cnt[NB] = {0};
    V3 blo[NB], bhi[NB];
    for (int b = 0; b < NB; b++) {
        blo[b] = v3(1e30f, 1e30f, 1e30f);
        bhi[b] = v3(-1e30f, -1e30f, -1e30f);
    }
    float k0 = axis(clo, ax), k1 = NB * .999f / axis(ext, ax);
    for (int i = s; i < e; i++) {
        Prim &p = prims[order[i]];
        int b = int((axis((p.lo + p.hi) * .5f, ax) - k0) * k1);
        cnt[b]++;
        blo[b] = {fminf(blo[b].x, p.lo.x), fminf(blo[b].y, p.lo.y), fminf(blo[b].z, p.lo.z)};
        bhi[b] = {fmaxf(bhi[b].x, p.hi.x), fmaxf(bhi[b].y, p.hi.y), fmaxf(bhi[b].z, p.hi.z)};
    }
    float best = 1e30f;
    int bs = -1;
    auto area = [](V3 lo, V3 hi) {
        V3 d = hi - lo;
        return d.x * d.y + d.y * d.z + d.z * d.x;
    };
    for (int sp = 1; sp < NB; sp++) {
        V3 l0 = v3(1e30f, 1e30f, 1e30f), l1 = v3(-1e30f, -1e30f, -1e30f), r0 = l0, r1 = l1;
        int nl = 0, nr = 0;
        for (int b = 0; b < sp; b++)
            if (cnt[b]) {
                nl += cnt[b];
                l0 = {fminf(l0.x, blo[b].x), fminf(l0.y, blo[b].y), fminf(l0.z, blo[b].z)};
                l1 = {fmaxf(l1.x, bhi[b].x), fmaxf(l1.y, bhi[b].y), fmaxf(l1.z, bhi[b].z)};
            }
        for (int b = sp; b < NB; b++)
            if (cnt[b]) {
                nr += cnt[b];
                r0 = {fminf(r0.x, blo[b].x), fminf(r0.y, blo[b].y), fminf(r0.z, blo[b].z)};
                r1 = {fmaxf(r1.x, bhi[b].x), fmaxf(r1.y, bhi[b].y), fmaxf(r1.z, bhi[b].z)};
            }
        if (!nl || !nr) continue;
        float c = nl * area(l0, l1) + nr * area(r0, r1);
        if (c < best) {
            best = c;
            bs = sp;
        }
    }
    if (bs < 0) return id;
    int m = std::partition(order.begin() + s, order.begin() + e,
                           [&](int i) {
                               Prim &p = prims[i];
                               return int((axis((p.lo + p.hi) * .5f, ax) - k0) * k1) < bs;
                           }) -
            order.begin();
    if (m == s || m == e) return id;
    int l = build_node(s, m);
    int r = build_node(m, e);
    nodes[id].left = l;
    nodes[id].right = r;
    nodes[id].count = 0;
    return id;
}
static void build_bvh() {
    order.resize(prims.size());
    for (size_t i = 0; i < prims.size(); i++) {
        prim_bounds(prims[i]);
        order[i] = i;
    }
    nodes.clear();
    nodes.reserve(prims.size() * 2);
    if (!prims.empty()) build_node(0, prims.size());
}

static inline bool intersect(const Prim &p, V3 o, V3 d, float tmin, float &tmax, Hit *h) {
    if (p.type == PATCH) return hit_patch(p, o, d, tmin, tmax, h);
    if (p.type == BOX) {
        V3 oc = o - p.c;
        V3 lo = {dot(oc, p.U), dot(oc, p.Vv), dot(oc, p.Wv)}, ld = {dot(d, p.U), dot(d, p.Vv), dot(d, p.Wv)};
        float t0 = tmin, t1 = tmax;
        int f0 = -1;
        float s0 = 0;
        float ix = 1 / ld.x, a = (-p.h.x - lo.x) * ix, b = (p.h.x - lo.x) * ix;
        float sg = -1;
        if (a > b) {
            std::swap(a, b);
            sg = 1;
        }
        if (a > t0) {
            t0 = a;
            f0 = 0;
            s0 = sg;
        }
        if (b < t1) t1 = b;
        if (t0 > t1) return false;
        float iy = 1 / ld.y;
        a = (-p.h.y - lo.y) * iy;
        b = (p.h.y - lo.y) * iy;
        sg = -1;
        if (a > b) {
            std::swap(a, b);
            sg = 1;
        }
        if (a > t0) {
            t0 = a;
            f0 = 1;
            s0 = sg;
        }
        if (b < t1) t1 = b;
        if (t0 > t1) return false;
        float iz = 1 / ld.z;
        a = (-p.h.z - lo.z) * iz;
        b = (p.h.z - lo.z) * iz;
        sg = -1;
        if (a > b) {
            std::swap(a, b);
            sg = 1;
        }
        if (a > t0) {
            t0 = a;
            f0 = 2;
            s0 = sg;
        }
        if (b < t1) t1 = b;
        if (t0 > t1) return false;
        if (f0 < 0) return false; // origin inside
        tmax = t0;
        if (h) {
            h->t = t0;
            h->face = f0;
            h->n = (f0 == 0 ? p.U : f0 == 1 ? p.Vv : p.Wv) * s0;
            h->lp = lo + ld * t0;
            h->face = f0 + (s0 > 0 ? 0 : 3);
        }
        return true;
    }
    if (p.type == HULL) {
        V3 oc = o - p.c;
        V3 lo = {dot(oc, p.U), dot(oc, p.Vv), dot(oc, p.Wv)}, ld = {dot(d, p.U), dot(d, p.Vv), dot(d, p.Wv)};
        float t0 = -1e30f, t1 = tmax;
        int f0 = -1;
        const float *f = &hullpl[p.h0 * 4];
        for (int k = 0; k < p.hn; k++, f += 4) {
            float dn = f[0] * ld.x + f[1] * ld.y + f[2] * ld.z,
                  nm = f[3] - (f[0] * lo.x + f[1] * lo.y + f[2] * lo.z);
            if (dn < -1e-9f) {
                float t = nm / dn;
                if (t > t0) {
                    t0 = t;
                    f0 = k;
                }
            } else if (dn > 1e-9f) {
                float t = nm / dn;
                if (t < t1) t1 = t;
            } else if (nm < 0)
                return false;
            if (t0 > t1) return false;
        }
        if (f0 < 0 || t0 <= tmin) return false;
        tmax = t0;
        if (h) {
            const float *g = &hullpl[(p.h0 + f0) * 4];
            h->t = t0;
            h->face = f0;
            h->n = p.U * g[0] + p.Vv * g[1] + p.Wv * g[2];
            h->lp = lo + ld * t0;
        }
        return true;
    }
    if (p.type == CYL) {
        V3 oc = o - p.c;
        float dd = dot(d, p.U), od = dot(oc, p.U);
        float A = 1 - dd * dd, B = dot(oc, d) - od * dd, C = dot(oc, oc) - od * od - p.h.x * p.h.x;
        if (A > 1e-8f) {
            float disc = B * B - A * C;
            if (disc < 0) return false;
            float sq_ = sqrtf(disc);
            float t = (-B - sq_) / A;
            float y = od + t * dd;
            if (y >= 0 && y <= p.h.y) {
                if (t <= tmin || t >= tmax) return false;
                tmax = t;
                if (h) {
                    h->t = t;
                    V3 q = oc + d * t - p.U * y;
                    h->n = q / p.h.x;
                    h->face = 0;
                    h->lp = {atan2f(dot(q, p.Wv), dot(q, p.Vv)) * p.h.x, y, 0};
                }
                return true;
            }
            // caps
            float yc = y < 0 ? 0 : p.h.y;
            if (fabsf(dd) < 1e-8f) return false;
            float tc = (yc - od) / dd;
            if (tc <= tmin || tc >= tmax) return false;
            V3 q = oc + d * tc - p.U * yc;
            if (dot(q, q) > p.h.x * p.h.x) return false;
            tmax = tc;
            if (h) {
                h->t = tc;
                h->n = p.U * (y < 0 ? -1.f : 1.f);
                h->face = 1;
                h->lp = {dot(q, p.Vv), yc, dot(q, p.Wv)};
            }
            return true;
        }
        return false;
    }
    if (p.type == RCONE) {
        float ra = p.h.x, rb = p.h.z;
        V3 ba = p.U * p.h.y;
        V3 oa = o - p.c, ob = oa - ba;
        float rr = ra - rb;
        float m0 = dot(ba, ba), m1 = dot(ba, oa), m2 = dot(ba, d), m3 = dot(d, oa), m5 = dot(oa, oa),
              m6 = dot(ob, d), m7 = dot(ob, ob);
        float d2 = m0 - rr * rr, k2 = d2 - m2 * m2, k1 = d2 * m3 - m1 * m2 + m2 * rr * ra,
              k0 = d2 * m5 - m1 * m1 + m1 * rr * ra * 2 - m0 * ra * ra;
        float hh = k1 * k1 - k0 * k2;
        if (hh < 0) return false;
        float t = (-sqrtf(hh) - k1) / k2;
        float y = m1 - ra * rr + t * m2;
        if (y > 0 && y < d2) {
            if (t <= tmin || t >= tmax) return false;
            tmax = t;
            if (h) {
                h->t = t;
                h->n = norm((oa + d * t) * d2 - ba * y);
                h->face = 0;
                h->lp = {0, y / d2 * p.h.y, 0};
            }
            return true;
        }
        float h1_ = m3 * m3 - m5 + ra * ra, h2_ = m6 * m6 - m7 + rb * rb;
        if (fmaxf(h1_, h2_) < 0) return false;
        float tb = 1e30f;
        V3 nb = {0, 1, 0};
        float yb = 0;
        if (h1_ > 0) {
            float tt = -m3 - sqrtf(h1_);
            tb = tt;
            nb = (oa + d * tt) / ra;
            yb = 0;
        }
        if (h2_ > 0) {
            float tt = -m6 - sqrtf(h2_);
            if (tt < tb) {
                tb = tt;
                nb = (ob + d * tt) / rb;
                yb = p.h.y;
            }
        }
        if (tb <= tmin || tb >= tmax) return false;
        tmax = tb;
        if (h) {
            h->t = tb;
            h->n = nb;
            h->face = 1;
            h->lp = {0, yb, 0};
        }
        return true;
    }
    if (p.type == ELL) {
        V3 oc = o - p.c;
        V3 lo = {dot(oc, p.U) / p.h.x, dot(oc, p.Vv) / p.h.y, dot(oc, p.Wv) / p.h.z},
           ld = {dot(d, p.U) / p.h.x, dot(d, p.Vv) / p.h.y, dot(d, p.Wv) / p.h.z};
        float a = dot(ld, ld), b = dot(lo, ld), c = dot(lo, lo) - 1;
        float disc = b * b - a * c;
        if (disc < 0) return false;
        float t = (-b - sqrtf(disc)) / a;
        if (t >= tmax || (!p.cut && t <= tmin)) return false;
        if (p.cut) {
            V3 q = lo + ld * t;
            if (q.y < 0 || t <= tmin) {
                t = (-b + sqrtf(disc)) / a;
                q = lo + ld * t;
                if (q.y < 0 || t <= tmin || t >= tmax) return false;
            }
        } // dome: upper half only
        tmax = t;
        if (h) {
            V3 q = lo + ld * t;
            h->t = t;
            h->n = norm(p.U * (q.x / p.h.x) + p.Vv * (q.y / p.h.y) + p.Wv * (q.z / p.h.z));
            h->face = 0;
            h->lp = q;
        }
        return true;
    }
    V3 oc = o - p.c;
    float B = dot(oc, d), C = dot(oc, oc) - p.h.x * p.h.x;
    float disc = B * B - C;
    if (disc < 0) return false;
    float t = -B - sqrtf(disc);
    if (t <= tmin || t >= tmax) return false;
    tmax = t;
    if (h) {
        h->t = t;
        h->n = (oc + d * t) / p.h.x;
        h->face = 0;
        h->lp = h->n;
    }
    return true;
}
// Evaluate quadratics near the solid. A small distant lantern otherwise
// loses its radius to floating-point cancellation.
static inline bool hit_prim(const Prim &p, V3 o, V3 d, float tmin, float &tmax, Hit *h) {
    if (p.type == BOX || p.type == HULL || p.type == PATCH) return intersect(p, o, d, tmin, tmax, h);
    float proj = dot(p.c - o, d);
    float localMax = tmax - proj;
    if (!intersect(p, o + d * proj, d, tmin - proj, localMax, h)) return false;
    tmax = localMax + proj;
    if (h) h->t = tmax;
    return true;
}
static inline bool hit_aabb(const Node &n, V3 o, V3 inv, float tmax, float &tn) {
    float a = (n.lo.x - o.x) * inv.x, b = (n.hi.x - o.x) * inv.x;
    float t0 = fminf(a, b), t1 = fmaxf(a, b);
    a = (n.lo.y - o.y) * inv.y;
    b = (n.hi.y - o.y) * inv.y;
    t0 = fmaxf(t0, fminf(a, b));
    t1 = fminf(t1, fmaxf(a, b));
    a = (n.lo.z - o.z) * inv.z;
    b = (n.hi.z - o.z) * inv.z;
    t0 = fmaxf(t0, fminf(a, b));
    t1 = fminf(t1, fmaxf(a, b));
    tn = t0;
    return t1 >= fmaxf(t0, 0.f) && t0 < tmax;
}
static bool trace_prims(V3 o, V3 d, float tmin, float tmax, Hit *h, bool any) {
    if (nodes.empty()) return false;
    V3 inv = {1 / d.x, 1 / d.y, 1 / d.z};
    int stack[64];
    int sp = 0;
    stack[sp++] = 0;
    bool found = false;
    float tn;
    while (sp) {
        const Node &n = nodes[stack[--sp]];
        if (!hit_aabb(n, o, inv, tmax, tn)) continue;
        if (n.left < 0) {
            for (int i = n.start; i < n.start + n.count; i++) {
                int id = order[i];
                if (hit_prim(prims[id], o, d, tmin, tmax, h)) {
                    found = true;
                    if (h) h->id = id;
                    if (any) return true;
                }
            }
        } else {
            float ta, tb;
            bool ha = hit_aabb(nodes[n.left], o, inv, tmax, ta),
                 hb = hit_aabb(nodes[n.right], o, inv, tmax, tb);
            if (ha && hb) {
                if (ta < tb) {
                    stack[sp++] = n.right;
                    stack[sp++] = n.left;
                } else {
                    stack[sp++] = n.left;
                    stack[sp++] = n.right;
                }
            } else if (ha)
                stack[sp++] = n.left;
            else if (hb)
                stack[sp++] = n.right;
        }
    }
    return found;
}
// The lake is a single plane with a perturbed normal.
static float trace_ground(V3 o, V3 d, float tmin, float tmax) {
    if (d.y >= -1.e-6f) return -1;
    float t = -o.y / d.y;
    return t > tmin && t < tmax ? t : -1;
}
// returns 0 none, 1 prim, 2 ground
static int trace(V3 o, V3 d, float tmin, float tmax, Hit &h) {
    int r = 0;
    h.t = tmax;
    if (trace_prims(o, d, tmin, tmax, &h, false)) {
        r = 1;
        tmax = h.t;
    }
    float tg = trace_ground(o, d, tmin, tmax);
    if (tg > 0) {
        r = 2;
        h.t = tg;
    }
    return r;
}
static bool occluded(V3 o, V3 d, float tmin, float tmax) {
    if (trace_prims(o, d, tmin, tmax, nullptr, true)) return true;
    return trace_ground(o, d, tmin, tmax) > 0;
}

// ---------- light grid (xz)
static const int LG = 192;
static std::vector<int> lgrid[LG * LG];
static V3 lgLo, lgHi;
static std::vector<int> heroes;
static void build_lightgrid() {
    lgLo = {-850, 0, -850};
    lgHi = {850, 0, 850};
    for (size_t i = 0; i < lights.size(); i++) {
        Light &l = lights[i];
        if (l.hero) {
            heroes.push_back(i);
            continue;
        }
        int x0 = (l.pos.x - l.range - lgLo.x) / (lgHi.x - lgLo.x) * LG,
            x1 = (l.pos.x + l.range - lgLo.x) / (lgHi.x - lgLo.x) * LG;
        int z0 = (l.pos.z - l.range - lgLo.z) / (lgHi.z - lgLo.z) * LG,
            z1 = (l.pos.z + l.range - lgLo.z) / (lgHi.z - lgLo.z) * LG;
        x0 = std::max(0, x0);
        z0 = std::max(0, z0);
        x1 = std::min(LG - 1, x1);
        z1 = std::min(LG - 1, z1);
        for (int z = z0; z <= z1; z++)
            for (int x = x0; x <= x1; x++)
                lgrid[z * LG + x].push_back(i);
    }
}
static inline const std::vector<int> *cell_lights(V3 p) {
    float fx = (p.x - lgLo.x) / (lgHi.x - lgLo.x), fz = (p.z - lgLo.z) / (lgHi.z - lgLo.z);
    if (fx < 0 || fx >= 1 || fz < 0 || fz >= 1) return nullptr;
    return &lgrid[int(fz * LG) * LG + int(fx * LG)];
}
static inline float cone_f(const Light &l, V3 toP) {
    if (l.cosO < -1) return 1;
    float c = dot(l.dir, toP);
    return sm(l.cosO, l.cosI, c);
}
static inline float win(const Light &l, float d2) {
    float q = d2 / (l.range * l.range);
    return q >= 1 ? 0 : sq(1 - q * q);
}

// ---------- fog
static inline float fog_density(float y) {
    return FOG_S * expf(-fmaxf(y, -20.f) / FOG_H);
}
static inline float fog_tau(V3 o, V3 d, float t) {
    float k = d.y / FOG_H;
    float s0 = FOG_S * expf(-o.y / FOG_H);
    if (fabsf(k) < 1e-5f) return s0 * t;
    float e = k * t;
    if (e > 30) e = 30;
    return s0 * (1 - expf(-e)) / k;
}
static inline float hg(float c, float g) {
    float d = 1 + g * g - 2 * g * c;
    return (1 - g * g) / (4 * PI * d * sqrtf(d));
}

// ---------- shading
static V3 emit_march(V3 o, V3 d, float T, float jit, int steps, float &tr) {
    tr = 1;
    V3 L = {0, 0, 0};
    if (!EMIT) return L;
    float a = 0, b = T;
    if (EMIT_RANGE && !EMIT_RANGE(o, d, a, b)) return L;
    b = fminf(b, T);
    a = fmaxf(a, 0);
    if (b <= a) return L;
    float dt = (b - a) / steps;
    for (int k = 0; k < steps; k++) {
        float t = a + (k + jit) * dt;
        V3 e = {0, 0, 0};
        float sg = EMIT(o + d * t, e);
        if (sg <= 0 && e.x + e.y + e.z <= 0) continue;
        float st = expf(-sg * dt);
        L += e * (tr * expf(-fog_tau(o, d, t)) * (sg > 1e-6f ? (1 - st) / sg : dt));
        tr *= st;
        if (tr < .003f) break;
    }
    return L;
}
struct Aux {
    V3 alb, irr, n, p;
};
static V3 shade(V3 o, V3 d, Rng &rng, int depth, float &dist_out, Aux *aux = nullptr);
// returns the diffuse irradiance E (surface colour not applied); mirror-like highlights go to spec
static V3 direct_light(V3 p, V3 n, V3 vdir, const Surf &s, Rng &rng, int depth, V3 &spec) {
    V3 E = {0, 0, 0};
    float shin = 2 / (sq(sq(s.rough)) + 1e-3f);
    if (shin > SHIN_MAX) shin = SHIN_MAX;
    float specn = (shin + 8) / (8 * PI) * sat(s.refl * 6);
    auto add = [&](V3 col, V3 l, float nl, float k) {
        E += col * (nl / PI * k);
        if (specn > 0) {
            V3 hv = l + vdir;
            float hl = len(hv);
            if (hl > 1e-4f) {
                hv = hv / hl;
                float nh = sat(dot(n, hv));
                float q = sat(1 - dot(hv, vdir));
                float f0 = s.fres > 1.5f ? s.refl : .04f;
                float f = f0 + (1 - f0) * q * q * q * q * q;
                float sp = nh > 1e-4f ? expf(shin * logf(nh)) : 0.f;
                spec += col * (f * specn * sp * nl * k);
            }
        }
    };
    for (int hi : heroes) {
        const Light &l = lights[hi];
        V3 lp = l.pos + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (2 * l.rad);
        V3 tl = lp - p;
        float d2 = dot(tl, tl);
        if (d2 > l.range * l.range) continue;
        float dl = sqrtf(d2);
        tl = tl / dl;
        float nl = dot(n, tl);
        if (nl <= 0) continue;
        float cf = cone_f(l, -tl);
        if (cf <= 0) continue;
        if (occluded(p + n * .02f, tl, .01f, dl - .05f)) continue;
        add(l.col, tl, nl, cf * win(l, d2) / d2);
    }
    const std::vector<int> *cl = cell_lights(p);
    if (cl && !cl->empty()) {
        if ((int)cl->size() <= (depth == 0 ? DET_MAX : DET_MAX / 2)) {
            for (int li : *cl) {
                const Light &l = lights[li];
                V3 t0 = l.pos - p;
                float d20 = dot(t0, t0);
                if (d20 > l.range * l.range) continue;
                if (dot(n, t0) <= -l.rad) continue;
                float cf = cone_f(l, t0 * (-1 / sqrtf(d20)));
                if (cf <= 0) continue;
                V3 lp = l.pos + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (2 * l.rad);
                V3 tl = lp - p;
                float d2 = dot(tl, tl);
                float dl = sqrtf(d2);
                tl = tl / dl;
                float nl = dot(n, tl);
                if (nl <= 0) continue;
                if (occluded(p + n * .02f, tl, .01f, dl - .12f)) continue;
                add(l.col, tl, nl, cf * win(l, d20) / (d2 + .05f));
            }
            return E;
        }
        int K = depth == 0 ? 2 : 1;
        float W = 0;
        int pick[2] = {-1, -1};
        float pw[2] = {0, 0};
        float u[2] = {rng.f(), rng.f()};
        for (int li : *cl) {
            const Light &l = lights[li];
            V3 tl = l.pos - p;
            float d2 = dot(tl, tl);
            if (d2 > l.range * l.range) continue;
            float nl = dot(n, tl);
            if (nl <= 0) continue;
            float dl = sqrtf(d2);
            float cf = cone_f(l, tl * (-1 / dl));
            if (cf <= 0) continue;
            float w = lum(l.col) * cf * win(l, d2) * (nl / dl + .15f) / (d2 + .05f);
            if (w <= 0) continue;
            W += w;
            for (int k = 0; k < K; k++) {
                if (u[k] * W < w) {
                    pick[k] = li;
                    pw[k] = w;
                    u[k] = u[k] * W / w;
                } else if (W > w)
                    u[k] = (u[k] * W - w) / (W - w);
            }
        }
        for (int k = 0; k < K; k++)
            if (pick[k] >= 0) {
                const Light &l = lights[pick[k]];
                V3 lp = l.pos + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (2 * l.rad);
                V3 tl = lp - p;
                float d2 = dot(tl, tl);
                float dl = sqrtf(d2);
                tl = tl / dl;
                float nl = dot(n, tl);
                if (nl <= 0) continue;
                if (occluded(p + n * .02f, tl, .01f, dl - .12f)) continue;
                V3 tl0 = norm(l.pos - p);
                float d20 = dot(l.pos - p, l.pos - p);
                E += l.col * (nl / PI * cone_f(l, -tl0) * win(l, d20) / (d2 + .05f) * (W / (pw[k] * K)));
            }
    }
    return E;
}
static V3 cos_dir(V3 n, float u, float v) {
    v *= 2 * PI;
    float r = sqrtf(u);
    V3 t = norm(fabsf(n.y) < .9f ? cross(n, v3(0, 1, 0)) : cross(n, v3(1, 0, 0)));
    V3 b = cross(n, t);
    return norm(t * (r * cosf(v)) + b * (r * sinf(v)) + n * sqrtf(1 - u));
}
static inline V3 ambient(V3 n) {
    return mix(AMB_GND, AMB_SKY, n.y * .5f + .5f);
}
static inline V3 simple_fog(V3 c, V3 o, V3 d, float t) {
    float tr = expf(-fog_tau(o, d, t));
    return c * tr + FOG_AMB * (1 - tr);
}
static V3 shade(V3 o, V3 d, Rng &rng, int depth, float &dist_out, Aux *aux) {
    if (aux) {
        aux->alb = {0, 0, 0};
        aux->irr = {0, 0, 0};
        aux->n = {0, 0, 0};
        aux->p = o + d * T_FAR;
    }
    Hit h;
    int r = trace(o, d, depth ? .02f : .0f, T_FAR, h);
    dist_out = h.t;
    g_depth = depth; // g_depth: a surface may look different in a mirror image
    if (!r) {
        dist_out = T_FAR;
        return sky(d);
    }
    V3 p = o + d * h.t;
    Surf s;
    s.fres = 1;
    float dtot = h.t + (depth ? g_d0 : 0.f);
    V3 hn = {0, 1, 0};
    if (r == 1) {
        const Prim &pr = prims[h.id];
        s.alb = pr.col;
        s.emis = pr.emis;
        s.refl = pr.refl;
        s.rough = pr.rough;
        s.n = h.n;
        surface(pr, h, p, d, dtot, s);
    } else {
        s.n = {0, 1, 0};
        hn = s.n;
        s.alb = {.1f, .1f, .1f};
        s.emis = {0, 0, 0};
        s.refl = .03f;
        s.rough = .5f;
        ground_surf(p, dtot, s);
    }
    if (s.refl == 0 && dot(s.alb, s.alb) == 0) return s.emis;
    V3 n = s.n;
    if (dot(n, d) > 0) {
        if (dot(n, d) > .3f)
            n = -n;
        else
            n = norm(n - d * (dot(n, d) * 1.02f));
    }
    V3 gn = n; // guide normal for the noise filter: the plain shape, before bumps
    if (r == 1) {
        gn = h.n;
        if (dot(gn, d) > 0) gn = -gn;
    } else
        gn = hn;
    // ambient with one occlusion ray (stratified over the samples of a pixel)
    float ao = 1;
    if (depth == 0 && AO_DIST > 0) {
        V3 ad = cos_dir(n, (g_s + rng.f()) / g_spp, fr(g_s * .61803399f + g_r1));
        Hit ah;
        int ar = trace(p + n * .02f, ad, .01f, AO_DIST, ah);
        if (ar) ao = sq(ah.t / AO_DIST) * .85f;
    } else
        ao = .7f;
    V3 spec = {0, 0, 0};
    V3 E = ambient(n) * ao + direct_light(p, n, -d, s, rng, depth, spec);
    {
        float m = fmaxf(E.x, fmaxf(E.y, E.z));
        if (m > FIREFLY * 6) E = E * (FIREFLY * 6 / m);
    }
    if (s.fres > 1.5f) {
        float m = fmaxf(s.alb.x, fmaxf(s.alb.y, s.alb.z)) + 1e-5f;
        spec = spec * (s.alb / m);
        s.alb = s.alb * .3f;
    } // metal: coloured highlights, little diffuse
    V3 rest = s.emis + spec;
    float keep = 1;
    if (depth == 0 && s.refl > .015f && s.rough < REFL_ROUGH_MAX) {
        float cs = fmaxf(dot(n, -d), 0);
        float F = s.refl + (1 - s.refl) * sq(sq(sat(1 - cs))) * sat(1 - cs) * s.fres;
        V3 rd = d - n * (2 * dot(d, n));
        if (s.rough > 0) {
            rd = norm(rd + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (s.rough * s.rough * 1.6f));
        }
        if (dot(rd, gn) < .01f) rd = norm(rd + gn * (.02f - dot(rd, gn)));
        float dd;
        g_d0 = h.t;
        V3 rc = shade(p + gn * .02f, rd, rng, 1, dd);
        if (EMIT) {
            float et;
            V3 em = emit_march(p + gn * .02f, rd, fminf(dd, T_FAR), rng.f(), std::max(4, EMIT_STEPS / 2), et);
            rc = rc * et + em;
        }
        rc = simple_fog(rc, p, rd, fminf(dd, T_FAR));
        rest = rest * (1 - F) + rc * F;
        keep = 1 - F;
    }
    if (aux) {
        aux->alb = s.alb * keep;
        aux->irr = E;
        aux->n = gn;
        aux->p = p;
    }
    return s.alb * E * keep + rest;
}

// ---------- per-tile light lists for glows
static const int TW = 64, TH = 36;
static std::vector<int> tiles[TW * TH];
static void bin_glows(float aspect) {
    for (size_t i = 0; i < lights.size(); i++) {
        const Light &l = lights[i];
        if (!l.hero && lum(l.col) < VOL_LAMP_MIN) continue;
        V3 v = l.pos - cam.pos;
        float z = dot(v, cam.fwd);
        float R = l.range;
        int x0 = 0, x1 = TW - 1, y0 = 0, y1 = TH - 1;
        if (z > R * 1.05f) {
            float x = dot(v, cam.right) / z * cam.focal, y = dot(v, cam.up) / z * cam.focal;
            float rr = R / (z - R) * cam.focal * 1.3f;
            x0 = floorf(((x - rr) / aspect + .5f) * TW);
            x1 = floorf(((x + rr) / aspect + .5f) * TW);
            y0 = floorf((.5f - (y + rr)) * TH);
            y1 = floorf((.5f - (y - rr)) * TH);
            x0 = std::max(0, x0);
            y0 = std::max(0, y0);
            x1 = std::min(TW - 1, x1);
            y1 = std::min(TH - 1, y1);
        } else if (z < -R)
            continue;
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                tiles[y * TW + x].push_back(i);
    }
}
// in-scattered light along a primary ray up to distance T, plus transmittance
static V3 volume(V3 o, V3 d, float T, int tile, int s, int spp, Rng &rng, float &trOut) {
    V3 L = {0, 0, 0};
    float tauT = fog_tau(o, d, T);
    L += FOG_AMB * FOG_ALB * (1 - expf(-tauT));
    // lamps: equi-angular sample per light (exact for a bare point lamp in even fog)
    for (int li : tiles[tile]) {
        const Light &l = lights[li];
        if (!l.hero && lum(l.col) < VOL_LAMP_MIN) continue;
        V3 v = l.pos - o;
        float t0 = dot(v, d);
        V3 perp = v - d * t0;
        float D2 = dot(perp, perp);
        if (D2 > l.range * l.range) continue;
        float D = sqrtf(D2) + .02f;
        float hl = sqrtf(fmaxf(l.range * l.range - D2, 0));
        float ta = fmaxf(0, t0 - hl), tb = fminf(T, t0 + hl);
        if (tb <= ta) continue;
        if (l.cosO > .05f) { // a spot lamp: sample only the stretch of the ray that lies inside its cone
            V3 co = o - l.pos;
            float c2 = l.cosO * l.cosO, dv = dot(d, l.dir), cv = dot(co, l.dir);
            float A = dv * dv - c2, B = dv * cv - c2 * dot(d, co), C = cv * cv - c2 * dot(co, co);
            float cut[4];
            int nc = 0;
            cut[nc++] = ta;
            float disc = B * B - A * C;
            if (fabsf(A) > 1e-9f && disc > 0) {
                float sq_ = sqrtf(disc);
                float r1 = (-B - sq_) / A, r2 = (-B + sq_) / A;
                if (r1 > r2) std::swap(r1, r2);
                if (r1 > ta && r1 < tb) cut[nc++] = r1;
                if (r2 > ta && r2 < tb) cut[nc++] = r2;
            }
            cut[nc++] = tb;
            float na = 1e30f, nb = -1e30f;
            for (int k = 0; k + 1 < nc; k++) {
                float tm = (cut[k] + cut[k + 1]) * .5f;
                V3 q = co + d * tm;
                float qv = dot(q, l.dir);
                if (qv > 0 && qv * qv > c2 * dot(q, q)) {
                    na = fminf(na, cut[k]);
                    nb = fmaxf(nb, cut[k + 1]);
                }
            }
            if (nb <= na) continue;
            ta = na;
            tb = nb;
        }
        float tha = atanf((ta - t0) / D), thb = atanf((tb - t0) / D);
        float th = mixf(tha, thb, (s + rng.f()) / spp);
        float t = t0 + D * tanf(th);
        V3 p = o + d * t;
        V3 tl = p - l.pos;
        float d2 = dot(tl, tl);
        float dl = sqrtf(d2);
        V3 tln = tl * (1 / (dl + 1e-6f));
        float cf = cone_f(l, tln);
        if (cf <= 0) continue;
        if (l.hero && occluded(p, -tln, .05f, dl - .1f)) continue;
        float dn = fog_density(p.y);
        float ph = l.hero ? hg(-dot(d, tln), FOG_G) : 1 / (4 * PI);
        L += l.col * FOG_ALB * (dn * cf * win(l, d2) * ph * expf(-fog_tau(o, d, t)) * (thb - tha) / D);
    }
    trOut = expf(-tauT);
    return L;
}

// ---------- image
struct Img {
    int w, h;
    std::vector<V3> p;
    V3 get(int i, int j) const {
        i = i < 0 ? 0 : i >= w ? w - 1 : i;
        j = j < 0 ? 0 : j >= h ? h - 1 : j;
        return p[j * w + i];
    }
};
static void bloom(Img &a, int level, const float *wts, int nl) {
    Img b;
    b.w = (a.w + 1) / 2;
    b.h = (a.h + 1) / 2;
    b.p.resize((size_t)b.w * b.h);
    auto row4 = [&](int i, int j) {
        return (a.get(i - 1, j) + a.get(i + 2, j) + (a.get(i, j) + a.get(i + 1, j)) * 3.f) * .125f;
    };
#pragma omp parallel for
    for (int j = 0; j < b.h; j++)
        for (int i = 0; i < b.w; i++) {
            int x = 2 * i, y = 2 * j;
            b.p[j * b.w + i] = (row4(x, y - 1) + row4(x, y + 2) + (row4(x, y) + row4(x, y + 1)) * 3.f) * .125f;
        }
    if (level < nl - 1 && b.w > 2 && b.h > 2) bloom(b, level + 1, wts, nl);
#pragma omp parallel for
    for (int j = 0; j < a.h; j++)
        for (int i = 0; i < a.w; i++) {
            int x = i / 2, y = j / 2, xx = x + (i % 2 ? 1 : -1), yy = y + (j % 2 ? 1 : -1);
            V3 z = (b.get(x, y) * 9.f + (b.get(xx, y) + b.get(x, yy)) * 3.f + b.get(xx, yy)) * .0625f;
            a.p[j * a.w + i] = a.p[j * a.w + i] * wts[level] + z;
        }
}
static inline float tone1(float x) { // filmic shoulder, linear toe
    return x < .18f ? x : 1 - .82f / (1 + (x - .18f) / .82f * 1.25f);
}
static V3 develop(V3 c, float x, float y) {
    c = c * EXPOSURE;
    c = c * (1 - VIGN * sq(.9f * x * x + 1.3f * y * y));
    c = c * (1 - TOP_CALM * sm(.391f, .514f, y));
    float m = fmaxf(c.x, fmaxf(c.y, c.z));
    if (m <= 0) return {0, 0, 0};
    float l = tone1(m);
    V3 hue = c / m;
    hue = mix(hue, WHITE_TINT, sm(1.65f, 8.5f, m) * .62f);
    return hue * l;
}
static float dith(int x, int y) {
    int r = 0;
    for (int b = 0; b < 3; b++) {
        int i = (x >> b) & 1, j = (y >> b) & 1;
        r = 4 * r + 2 * (i ^ j) + j;
    }
    return (r + .5f) / 64.f;
}
static int save_png(const char *path, uint8_t *rgb, int w, int h) {
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        perror(path);
        return 1;
    }
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    png_infop info = png_create_info_struct(png);
    if (setjmp(png_jmpbuf(png))) return 1;
    png_init_io(png, fp);
    png_set_IHDR(png, info, w, h, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);
    png_set_compression_level(png, 4);
    png_write_info(png, info);
    for (int j = 0; j < h; j++)
        png_write_row(png, (png_bytep)(rgb + (size_t)j * w * 3));
    png_write_end(png, info);
    png_destroy_write_struct(&png, &info);
    return fclose(fp) != 0;
}
static long nanV = 0, nanS = 0;
static inline bool okf(float x) {
    uint32_t u;
    memcpy(&u, &x, 4);
    return ((u >> 23) & 255) < 160;
}
// Edge-aware a-trous filter. sig is smoothed across pixels that lie on the same
// surface (surf) or at a similar depth (fog), and only as far as its own noise
// (var = variance of the pixel mean) allows, so real shadow edges stay.
static void atrous(std::vector<V3> &sig, std::vector<float> var, const std::vector<V3> &gn,
                   const std::vector<V3> &gp, const std::vector<float> &gz, int w, int h, bool surf, int iters,
                   float pxang) {
    static const float kw[5] = {1 / 16.f, 1 / 4.f, 3 / 8.f, 1 / 4.f, 1 / 16.f};
    std::vector<V3> out(sig.size());
    std::vector<float> vo(var.size());
    { // soften the variance estimate
#pragma omp parallel for
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                float a = 0, ws = 0;
                for (int y = -2; y <= 2; y++)
                    for (int x = -2; x <= 2; x++) {
                        int X = i + x, Y = j + y;
                        if (X < 0 || Y < 0 || X >= w || Y >= h) continue;
                        float k = kw[x + 2] * kw[y + 2];
                        a += k * var[(size_t)Y * w + X];
                        ws += k;
                    }
                vo[(size_t)j * w + i] = a / ws;
            }
        var.swap(vo);
    }
    for (int it = 0; it < iters; it++) {
        int st = 1 << it;
#pragma omp parallel for schedule(dynamic, 8)
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                size_t p = (size_t)j * w + i;
                V3 np = gn[p];
                float zp = gz[p];
                if (surf && dot(np, np) < .25f) {
                    out[p] = sig[p];
                    vo[p] = var[p];
                    continue;
                }
                float lp = lum(sig[p]);
                float sl = 1 / (DENOISE * 3.f * sqrtf(fmaxf(var[p], 0)) + 1e-4f + lp * .01f);
                float foot = zp * pxang;
                V3 a = {0, 0, 0};
                float ws = 0, va = 0;
                for (int y = -2; y <= 2; y++)
                    for (int x = -2; x <= 2; x++) {
                        int X = i + x * st, Y = j + y * st;
                        if (X < 0 || Y < 0 || X >= w || Y >= h) continue;
                        size_t q = (size_t)Y * w + X;
                        float k = kw[x + 2] * kw[y + 2];
                        if (q != p) {
                            if (surf) {
                                float nd = dot(np, gn[q]);
                                if (nd < .9f) continue;
                                float pd = fabsf(dot(np, gp[q] - gp[p]));
                                k *= sq(sq(sq(nd))) * sq(sq(nd)) * expf(-pd / (foot * st * 1.5f + .004f));
                            } else
                                k *= expf(-fabsf(gz[q] - zp) / (zp * .04f + .02f));
                            k *= expf(-fabsf(lum(sig[q]) - lp) * sl);
                        }
                        a += sig[q] * k;
                        ws += k;
                        va += k * k * var[q];
                    }
                out[p] = a / ws;
                vo[p] = va / (ws * ws);
            }
        sig.swap(out);
        var.swap(vo);
    }
}
int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: out.png width spp [x,y,w,h]\n");
        return 2;
    }
    int W = atoi(argv[2]), H = W * 9 / 16, spp = atoi(argv[3]);
    int cx = 0, cy = 0, cw = W, ch = H;
    if (argc > 4 && argv[4][0]) sscanf(argv[4], "%d,%d,%d,%d", &cx, &cy, &cw, &ch);
    double t0 = omp_get_wtime();
    IMG_H = H;
    build_scene();
    build_bvh();
    build_lightgrid();
    bin_glows(16.f / 9.f);
    fprintf(stderr, "%zu prims, %zu lights, %zu nodes, build %.1fs\n", prims.size(), lights.size(),
            nodes.size(), omp_get_wtime() - t0);
    size_t N = (size_t)cw * ch;
    Img a;
    a.w = cw;
    a.h = ch;
    a.p.resize(N);
    std::vector<V3> bA(N), bI(N), bV(N), gN(N), gP(N);
    std::vector<float> gZ(N), vI(N), vV(N);
    float px = 1.f / H;
    int done = 0;
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < ch; j++) {
        for (int i = 0; i < cw; i++) {
            int X = i + cx, Y = j + cy;
            Rng rng{hsh(X * 7919u + Y * 104729u + 17u)};
            V3 c = {0, 0, 0}, sA = {0, 0, 0}, sI = {0, 0, 0}, sV = {0, 0, 0}, sN = {0, 0, 0}, sP = {0, 0, 0};
            float sZ = 0, qI = 0, qV = 0;
            uint32_t perm = hsh(X * 31u + Y * 977u);
            g_spp = spp;
            g_r1 = h1(perm + 5);
            for (int s = 0; s < spp; s++) {
                float u = (s + rng.f()) / spp, t = fr((s * 0.61803399f) + rng.f() / spp + h1(perm));
                float sx = (X + u - W * .5f) * px, sy = (H * .5f - Y - t) * px;
                V3 d = norm(cam.fwd * cam.focal + cam.right * sx + cam.up * sy);
                g_s = (s * 5 + (perm >> 10)) % spp;
                float dist;
                Aux ax;
                V3 col = shade(cam.pos, d, rng, 0, dist, &ax);
                int tx = std::min(TW - 1, std::max(0, int((sx / (16.f / 9.f) + .5f) * TW))),
                    ty = std::min(TH - 1, std::max(0, int((.5f - sy) * TH)));
                float tr;
                int ss = (s * 7 + (perm & 1023)) % spp;
                V3 vol = volume(cam.pos, d, dist, ty * TW + tx, ss, spp, rng, tr);
                if (!(okf(vol.x) && okf(vol.y) && okf(vol.z))) {
#pragma omp atomic
                    nanV++;
                    vol = {0, 0, 0};
                }
                if (!(okf(col.x) && okf(col.y) && okf(col.z) && okf(ax.irr.x) && okf(ax.irr.y) &&
                      okf(ax.irr.z) && okf(ax.alb.x) && okf(ax.alb.y) && okf(ax.alb.z))) {
#pragma omp atomic
                    nanS++;
                    col = {0, 0, 0};
                    ax.alb = {0, 0, 0};
                    ax.irr = {0, 0, 0};
                }
                if (!okf(tr)) tr = 1;
                V3 em = {0, 0, 0};
                float etr = 1;
                if (EMIT) {
                    em = emit_march(cam.pos, d, dist, (ss + rng.f()) / spp, EMIT_STEPS, etr);
                    if (!(okf(em.x) && okf(em.y) && okf(em.z) && okf(etr))) {
                        em = {0, 0, 0};
                        etr = 1;
                    }
                    tr *= etr;
                }
                col = col * tr;
                {
                    float m = fmaxf(col.x, fmaxf(col.y, col.z));
                    if (m > FIREFLY) {
                        col = col * (FIREFLY / m);
                        ax.alb = ax.alb * (FIREFLY / m);
                    }
                }
                {
                    float m = fmaxf(vol.x, fmaxf(vol.y, vol.z));
                    if (m > FIREFLY) vol = vol * (FIREFLY / m);
                }
                c += v3(fmaxf(col.x, 0), fmaxf(col.y, 0), fmaxf(col.z, 0)) + em;
                sA += ax.alb * tr;
                sI += ax.irr;
                sV += vol;
                sN += ax.n;
                sP += ax.p;
                sZ += dist;
                float li = lum(ax.irr), lv = lum(vol);
                qI += li * li;
                qV += lv * lv;
            }
            float inv = 1.f / spp;
            size_t p = (size_t)j * cw + i;
            a.p[p] = c * inv;
            bA[p] = sA * inv;
            bI[p] = sI * inv;
            bV[p] = sV * inv;
            float nl = len(sN);
            gN[p] = nl > spp * .85f ? sN / nl : v3(0, 0, 0);
            gP[p] = sP * inv;
            gZ[p] = sZ * inv;
            float mi = lum(bI[p]), mv = lum(bV[p]);
            vI[p] = fmaxf(qI * inv - mi * mi, 0) / std::max(1, spp - 1);
            vV[p] = fmaxf(qV * inv - mv * mv, 0) / std::max(1, spp - 1);
        }
#pragma omp critical
        {
            done++;
            if (ch >= 10 && done % (ch / 10) == 0)
                fprintf(stderr, "%d%% %.0fs\n", done * 100 / ch, omp_get_wtime() - t0);
        }
    }
    // noise filter: light on surfaces and light in the fog, each on its own
    if (DENOISE > 0 && !getenv("NODENOISE")) {
        float pxang = px / cam.focal;
        std::vector<V3> fI = bI, fV = bV;
        atrous(fI, vI, gN, gP, gZ, cw, ch, true, 4, pxang);
        atrous(fV, vV, gN, gP, gZ, cw, ch, false, 3, pxang);
#pragma omp parallel for
        for (size_t p = 0; p < N; p++) {
            V3 c = a.p[p] + bA[p] * (fI[p] - bI[p]) + fV[p];
            a.p[p] = v3(fmaxf(c.x, 0), fmaxf(c.y, 0), fmaxf(c.z, 0));
        }
    } else
        for (size_t p = 0; p < N; p++)
            a.p[p] += bV[p];
    {
        std::vector<V3>().swap(bA);
        std::vector<V3>().swap(bI);
        std::vector<V3>().swap(gP);
    }
    Img g = a;
#pragma omp parallel for
    for (size_t p = 0; p < N; p++) {
        V3 c = a.p[p];
        float m = fmaxf(c.x, fmaxf(c.y, c.z)) * EXPOSURE;
        g.p[p] = c * sm(.35f, 2.5f, m);
    }
    static const float wts[] = {.10f, .085f, .07f, .055f, .04f, .03f, .02f, .012f};
    int lvl = 0;
    while (lvl < 4 && (W << lvl) < 3000)
        lvl++;
    if (!getenv("NOBLOOM")) bloom(g, lvl, wts, 8);
    std::vector<uint8_t> rgb(N * 3);
#pragma omp parallel for
    for (int j = 0; j < ch; j++)
        for (int i = 0; i < cw; i++) {
            size_t p = (size_t)j * cw + i;
            float x = (i + cx + .5f - W * .5f) * px, y = (H * .5f - j - cy - .5f) * px;
            V3 c = develop(a.p[p] + g.p[p] * BLOOM, x, y);
            // Leave a band of quiet colour behind the desktop status bar.
            c *= 1 - .91f * sm(.425f, .496f, y);
            float r = dith(i + cx, j + cy);
            float ch3[3] = {c.x, c.y, c.z};
            for (int k = 0; k < 3; k++) {
                float l = sat(ch3[k]);
                float sr = l < .0031308f ? 12.92f * l : 1.055f * powf(l, 1 / 2.4f) - .055f;
                rgb[p * 3 + k] = (uint8_t)std::min(255.f, 255.f * sr + r);
            }
        }
    int rc = save_png(argv[1], rgb.data(), cw, ch);
    fprintf(stderr, "done %.1fs  bad samples: fog %ld surface %ld\n", omp_get_wtime() - t0, nanV, nanS);
    return rc;
}
