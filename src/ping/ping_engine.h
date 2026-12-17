// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Wall of Fire ray tracer adapted for the ocean. Water and atmospheric
// scattering are evaluated by the scene, before the multi-scale bloom pass.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <omp.h>
#include <png.h>

struct V3 {
    float x, y, z;
};
static inline V3 v3(float x, float y, float z) { return {x, y, z}; }
static inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
static inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
static inline V3 operator*(float s, V3 a) { return {a.x * s, a.y * s, a.z * s}; }
static inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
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
static inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3 cross(V3 a, V3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
static inline float len(V3 a) { return sqrtf(dot(a, a)); }
static inline V3 norm(V3 a) { return a / len(a); }
static inline V3 mix(V3 a, V3 b, float k) { return a + (b - a) * k; }
static inline float mixf(float a, float b, float k) { return a + (b - a) * k; }
static inline float sat(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static inline float sq(float x) { return x * x; }
static inline float sm(float a, float b, float x) {
    float t = sat((x - a) / (b - a));
    return t * t * (3 - 2 * t);
}
static inline float fr(float x) { return x - floorf(x); }
static const float PI = 3.14159265f;

// ---------- hashing / noise
static inline uint32_t hsh(uint32_t s) {
    s = (s ^ (s >> 16)) * 0x7feb352du;
    s = (s ^ (s >> 15)) * 0x846ca68bu;
    return s ^ (s >> 16);
}
static inline float h1(uint32_t s) { return (hsh(s) >> 8) * (1.f / 16777216.f); }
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
enum { BOX, CYL, SPH, RCONE };
struct Prim {
    int type, mat, seed;
    V3 c, h, U, Vv,
        Wv; // box: centre, half size, axes.  cyl: c=a, U=axis, h.x=radius, h.y=length. sph: c, h.x=r
    V3 col, emis;
    V3 lo, hi;
    int cut;
    float cutA, cutB; // material parameters
};
struct Hit {
    float t;
    int id;
    V3 n;
    V3 lp;
    int face;
};
static std::vector<Prim> prims;
// current "pen" state for builders
static V3 penCol = {.2f, .2f, .2f}, penEmis = {0, 0, 0};
static int penMat = 0, penSeed = 0;
static inline void pen(int mat, V3 col) {
    penMat = mat;
    penCol = col;
    penEmis = {0, 0, 0};
}
static inline Prim base() {
    Prim p{};
    p.mat = penMat;
    p.seed = penSeed++;
    p.col = penCol;
    p.emis = penEmis;
    return p;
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
    if (fabsf(p.U.y) > .999f)
        up = {1, 0, 0};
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
static int sph(V3 c, float r) {
    Prim p = base();
    p.type = SPH;
    p.c = c;
    p.h = {r, 0, 0};
    prims.push_back(p);
    return prims.size() - 1;
}
// ---------- scene hooks (defined by the scene file)
struct Camera {
    V3 pos, fwd, right, up;
    float focal;
};
static Camera cam;
static void set_camera(V3 pos, V3 target, float focal) {
    cam.pos = pos;
    cam.fwd = norm(target - pos);
    cam.right = norm(cross(v3(0, 1, 0), cam.fwd));
    cam.up = cross(cam.fwd, cam.right);
    cam.focal = focal;
}
static void build_scene();
static V3 radiance(V3 d);
static float EXPOSURE = .86f, VIGN = .51f, TOP_CALM = .5f, BLOOM = .95f;
static V3 WHITE_TINT = {.86f, 1, .96f};

// ---------- BVH
struct Node {
    V3 lo, hi;
    int left, right, start, count;
};
static std::vector<Node> nodes;
static std::vector<int> order;
static void prim_bounds(Prim &p) {
    if (p.type == BOX) {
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
    } else {
        float r = p.h.x;
        p.lo = p.c - v3(r, r, r);
        p.hi = p.c + v3(r, r, r);
    }
}
static inline float axis(V3 a, int k) { return k == 0 ? a.x : k == 1 ? a.y : a.z; }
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
    if (e - s <= 4)
        return id;
    V3 ext = chi - clo;
    int ax = ext.x > ext.y ? (ext.x > ext.z ? 0 : 2) : (ext.y > ext.z ? 1 : 2);
    if (axis(ext, ax) < 1e-6f)
        return id;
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
        if (!nl || !nr)
            continue;
        float c = nl * area(l0, l1) + nr * area(r0, r1);
        if (c < best) {
            best = c;
            bs = sp;
        }
    }
    if (bs < 0)
        return id;
    int m = std::partition(order.begin() + s, order.begin() + e,
                           [&](int i) {
                               Prim &p = prims[i];
                               return int((axis((p.lo + p.hi) * .5f, ax) - k0) * k1) < bs;
                           }) -
            order.begin();
    if (m == s || m == e)
        return id;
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
    if (!prims.empty())
        build_node(0, prims.size());
}

static inline bool hit_prim(const Prim &p, V3 o, V3 d, float tmin, float &tmax, Hit *h) {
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
        if (b < t1)
            t1 = b;
        if (t0 > t1)
            return false;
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
        if (b < t1)
            t1 = b;
        if (t0 > t1)
            return false;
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
        if (b < t1)
            t1 = b;
        if (t0 > t1)
            return false;
        if (p.cut) {
            // Tilted top and split sides of a basalt stack. Intersect inside its box.
            V3 bevel{};
            auto clip = [&](V3 n, float hgt) {
                float q = dot(n, ld), w = hgt - dot(n, lo);
                if (fabsf(q) < 1e-8f) {
                    if (w < 0)
                        t1 = -1;
                    return;
                }
                if (q > 0)
                    t1 = fminf(t1, w / q);
                else if (w / q > t0) {
                    t0 = w / q;
                    bevel = n;
                    f0 = 6;
                }
            };
            float x = p.h.x, z = p.h.z;
            clip(v3(p.cutA, 1, p.cutB), p.h.y - fminf(p.h.y * .53f, .65f * x));
            clip(v3(1, .19f, 1), .64f * (x + z) + .19f * p.h.y);
            clip(v3(-1, -.07f, 1), .76f * (x + z));
            clip(v3(1, .13f, -1), .71f * (x + z) + .13f * p.h.y);
            clip(v3(-1, .22f, -1), .64f * (x + z) + .22f * p.h.y);
            if (t1 < t0)
                return false;
            if (f0 == 6) {
                tmax = t0;
                if (h) {
                    h->face = 6;
                    h->t = t0;
                    h->n = norm(p.U * bevel.x + p.Vv * bevel.y + p.Wv * bevel.z);
                    h->lp = lo + ld * t0;
                }
                return true;
            }
        }
        if (f0 < 0)
            return false; // origin inside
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
    // Move the ray origin close to a small solid before solving its
    // quadratic. Otherwise the discriminant loses the radius of a wire
    // hundreds of metres from the camera in single precision.
    float shift = dot(p.c - o, d);
    o = o + d * shift;
    tmin -= shift;
    float limit = tmax - shift;
    if (p.type == CYL) {
        V3 oc = o - p.c;
        float dd = dot(d, p.U), od = dot(oc, p.U);
        float A = 1 - dd * dd, B = dot(oc, d) - od * dd, C = dot(oc, oc) - od * od - p.h.x * p.h.x;
        if (A > 1e-8f) {
            float disc = B * B - A * C;
            if (disc < 0)
                return false;
            float sq_ = sqrtf(disc);
            float t = (-B - sq_) / A;
            float y = od + t * dd;
            if (y >= 0 && y <= p.h.y) {
                if (t <= tmin || t >= limit)
                    return false;
                tmax = t + shift;
                if (h) {
                    h->t = t + shift;
                    V3 q = oc + d * t - p.U * y;
                    h->n = q / p.h.x;
                    h->face = 0;
                    h->lp = {atan2f(dot(q, p.Wv), dot(q, p.Vv)) * p.h.x, y, 0};
                }
                return true;
            }
            // caps
            float yc = y < 0 ? 0 : p.h.y;
            if (fabsf(dd) < 1e-8f)
                return false;
            float tc = (yc - od) / dd;
            if (tc <= tmin || tc >= limit)
                return false;
            V3 q = oc + d * tc - p.U * yc;
            if (dot(q, q) > p.h.x * p.h.x)
                return false;
            tmax = tc + shift;
            if (h) {
                h->t = tc + shift;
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
        float t = hh >= 0 && fabsf(k2) > 1e-10f ? (-sqrtf(hh) - k1) / k2 : -1e15f;
        float y = m1 - ra * rr + t * m2;
        if (t > -1e14f && y > 0 && y < d2) {
            if (t <= tmin || t >= limit)
                return false;
            tmax = t + shift;
            if (h) {
                h->t = t + shift;
                h->n = norm((oa + d * t) * d2 - ba * y);
                h->face = 0;
                h->lp = {0, y / d2 * p.h.y, 0};
            }
            return true;
        }
        float h1_ = m3 * m3 - m5 + ra * ra, h2_ = m6 * m6 - m7 + rb * rb;
        if (fmaxf(h1_, h2_) < 0)
            return false;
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
        if (tb <= tmin || tb >= limit)
            return false;
        tmax = tb + shift;
        if (h) {
            h->t = tb + shift;
            h->n = nb;
            h->face = 1;
            h->lp = {0, yb, 0};
        }
        return true;
    }
    V3 oc = o - p.c;
    float B = dot(oc, d), C = dot(oc, oc) - p.h.x * p.h.x;
    float disc = B * B - C;
    if (disc < 0)
        return false;
    float t = -B - sqrtf(disc);
    if (t <= tmin || t >= limit)
        return false;
    tmax = t + shift;
    if (h) {
        h->t = t + shift;
        h->n = (oc + d * t) / p.h.x;
        h->face = 0;
        h->lp = h->n;
    }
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
    if (nodes.empty())
        return false;
    V3 inv = {1 / d.x, 1 / d.y, 1 / d.z};
    int stack[64];
    float nearT[64];
    int sp = 0;
    bool found = false;
    auto push = [&](int id, float t) {
        stack[sp] = id;
        nearT[sp++] = t;
    };
    push(0, 0);
    while (sp) {
        --sp;
        if (nearT[sp] >= tmax)
            continue;
        const Node &n = nodes[stack[sp]];
        if (n.left < 0) {
            for (int i = n.start; i < n.start + n.count; i++) {
                int id = order[i];
                if (hit_prim(prims[id], o, d, tmin, tmax, h)) {
                    found = true;
                    if (h)
                        h->id = id;
                    if (any)
                        return true;
                }
            }
        } else {
            float ta, tb;
            bool ha = hit_aabb(nodes[n.left], o, inv, tmax, ta),
                 hb = hit_aabb(nodes[n.right], o, inv, tmax, tb);
            if (ha && hb) {
                if (ta < tb) {
                    push(n.right, tb);
                    push(n.left, ta);
                } else {
                    push(n.left, ta);
                    push(n.right, tb);
                }
            } else if (ha)
                push(n.left, ta);
            else if (hb)
                push(n.right, tb);
        }
    }
    return found;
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
#ifdef PING_FOREGROUND
void foreground(Img &a, int width, int height, int spp, int cx, int cy);
#endif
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
    if (level < nl - 1 && b.w > 2 && b.h > 2)
        bloom(b, level + 1, wts, nl);
    else
        for (auto &v : b.p)
            v *= .036f;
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
    c = c * (1 - TOP_CALM * sm(.40f, .5f, y));
    float m = fmaxf(c.x, fmaxf(c.y, c.z));
    if (m <= 0)
        return {0, 0, 0};
    float l = tone1(m);
    V3 hue = c / m;
    hue = mix(hue, WHITE_TINT,
              sm(.8f, 6.f, m) * .8f); // Roll off bright streaks along the menu edge without a visible boundary.
    float roll = sm(.422f, .494f, y);
    return hue * mixf(l, l / (1 + 16 * l), roll);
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
    if (setjmp(png_jmpbuf(png)))
        return 1;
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
static inline bool okf(float x) {
    uint32_t u;
    memcpy(&u, &x, 4);
    return ((u >> 23) & 255) < 160;
}
#ifndef PING_WATER_PASS
int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: out.png width spp [x,y,w,h]\n");
        return 2;
    }
    int W = atoi(argv[2]), H = W * 9 / 16, spp = atoi(argv[3]);
    int cx = 0, cy = 0, cw = W, ch = H;
    if (argc > 4 && argv[4][0])
        sscanf(argv[4], "%d,%d,%d,%d", &cx, &cy, &cw, &ch);
    if (spp < 1 || W < 2 || cx < 0 || cy < 0 || cw <= 0 || ch <= 0 || cw > W - cx || ch > H - cy) {
        fprintf(stderr, "Invalid dimensions, sample count or crop rectangle.\n");
        return 2;
    }
    double t0 = omp_get_wtime();
    build_scene();
    build_bvh();
    fprintf(stderr, "%zu prims, %zu nodes, build %.1fs\n", prims.size(), nodes.size(), omp_get_wtime() - t0);
    long bad = 0;
    size_t N = (size_t)cw * ch;
    Img a;
    a.w = cw;
    a.h = ch;
    a.p.resize(N);
    float px = 1.f / H;
    int done = 0;
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < ch; j++) {
        for (int i = 0; i < cw; i++) {
            int X = i + cx, Y = j + cy;
            V3 c{};
            for (int s = 0; s < spp; s++) {
                // A fixed lattice avoids grain in hairline traces.
                float u = (s + .5f) / spp, t = fr(s * .61803399f + .438f);
                float sx = (X + u - W * .5f) * px, sy = (H * .5f - Y - t) * px;
                V3 d = norm(cam.fwd * cam.focal + cam.right * sx + cam.up * sy);
                V3 color = radiance(d);
                if (okf(color.x) && okf(color.y) && okf(color.z))
                    c += color;
                else {
#pragma omp atomic
                    bad++;
                }
            }
            a.p[(size_t)j * cw + i] = c / spp;
        }
#pragma omp critical
        {
            done++;
            if (ch >= 10 && done % (ch / 10) == 0)
                fprintf(stderr, "%d%% %.0fs\n", done * 100 / ch, omp_get_wtime() - t0);
        }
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
    if (!getenv("NOBLOOM"))
        bloom(g, lvl, wts, 8);
#ifdef PING_FOREGROUND
    foreground(a, W, H, spp, cx, cy);
#endif
    std::vector<uint8_t> rgb(N * 3);
#pragma omp parallel for
    for (int j = 0; j < ch; j++)
        for (int i = 0; i < cw; i++) {
            size_t p = (size_t)j * cw + i;
            float x = (i + cx + .5f - W * .5f) * px, y = (H * .5f - j - cy - .5f) * px;
            V3 c = develop(a.p[p] + g.p[p] * BLOOM, x, y);
            float r = dith(i + cx, j + cy);
            float ch3[3] = {c.x, c.y, c.z};
            for (int k = 0; k < 3; k++) {
                float l = sat(ch3[k]);
                float sr = l < .0031308f ? 12.92f * l : 1.055f * powf(l, 1 / 2.4f) - .055f;
                rgb[p * 3 + k] = (uint8_t)std::min(255.f, 255.f * sr + r);
            }
        }
    double avg = 0;
    for (uint8_t v : rgb)
        avg += v;
    int rc = save_png(argv[1], rgb.data(), cw, ch);
    fprintf(stderr, "done %.1fs, bad samples %ld, mean %.4f\n", omp_get_wtime() - t0, bad, avg / (255 * 3 * N));
    return rc;
}
#endif
