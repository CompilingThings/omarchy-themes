// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Vectors, shapes, the ray tree and the light transport shared by all six pictures.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <vector>
#include <omp.h>
#include <png.h>

struct V { float x = 0, y = 0, z = 0; float operator[](int i) const { return i == 0 ? x : i == 1 ? y : z; } };
inline V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V operator*(V a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V operator*(V a, V b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V a) { return std::sqrt(dot(a, a)); }
inline V norm(V a) { return a * (1 / std::sqrt(dot(a, a) + 1e-20f)); }
inline float sat(float x) { return std::clamp(x, 0.f, 1.f); }
inline float sm(float a, float b, float x) { x = sat((x - a) / (b - a)); return x * x * (3 - 2 * x); }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline V mix(V a, V b, float t) { return a + (b - a) * t; }
inline float top(V c) { return std::max({c.x, c.y, c.z}); }
inline V lin(V c) { return {std::pow(c.x, 2.2f), std::pow(c.y, 2.2f), std::pow(c.z, 2.2f)}; }
// Push a palette colour away from grey, so that it still reads as itself when it shines.
inline V vivid(V c, float k) { float l = dot(c, {.3f, .5f, .2f}); V r = V{l, l, l} + (c - V{l, l, l}) * k; r = {std::max(r.x, 0.f), std::max(r.y, 0.f), std::max(r.z, 0.f)}; return r * (1 / (top(r) + 1e-6f)); }
inline uint32_t mixbits(uint32_t x) { x ^= x >> 16; x *= 0x7feb352d; x ^= x >> 15; x *= 0x846ca68b; return x ^ (x >> 16); }
inline float h1(int a, int b = 0, int c = 0) { return mixbits(uint32_t(a) * 73856093u ^ uint32_t(b) * 19349663u ^ uint32_t(c) * 83492791u) / 4294967296.f; }
struct Rng {
    uint64_t s;
    explicit Rng(uint64_t q) : s(q * 0x9E3779B97F4A7C15ull + 0x1234567) { for (int i = 0; i < 6; i++) f(); }
    float f() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return float((s * 0x2545F4914F6CDD1Dull) >> 40) / 16777216.f; }
};

struct Mat { V col{.5f, .5f, .5f}; float metal = 1, rough = .25f; V glow{}; int axis = -1; float from = 0, to = 0, tail = 0; };
enum Kind { BOX, BALL, POST, ROD };
struct Shape { Kind k; V a, b; float r; float bev; Mat m; };   // BOX: centre a, half size b. BALL: a, r. POST: upright, centre a, half height b.y, r. ROD: from a to b, r.
struct Box3 { V lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    void add(V p) { lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)}; hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)}; } };
struct Node { V lo, hi; int first, count; };                    // count 0: children are at first and first + 1

struct World {
    std::vector<Shape> s; std::vector<Node> n;
    void box(V c, V h, Mat m, float bev = .03f) { s.push_back({BOX, c, h, 0, std::min({bev, h.x * .8f, h.y * .8f, h.z * .8f}), m}); }
    void ball(V c, float r, Mat m) { s.push_back({BALL, c, {}, r, 0, m}); }
    void post(V c, float half, float r, Mat m, float bev = .02f) { s.push_back({POST, c, {r, half, r}, r, std::min(bev, r * .5f), m}); }
    void rod(V a, V b, float r, Mat m) { s.push_back({ROD, a, b, r, 0, m}); }
    static Box3 bounds(const Shape& q) {
        Box3 b;
        if (q.k == BOX || q.k == POST) { b.add(q.a - q.b); b.add(q.a + q.b); }
        else { V r{q.r, q.r, q.r}; b.add(q.a - r); b.add(q.a + r); if (q.k == ROD) { b.add(q.b - r); b.add(q.b + r); } }
        return b;
    }
    void build() { n.clear(); n.reserve(s.size() * 2 + 2); n.push_back({}); split(0, 0, int(s.size())); }
    void split(int at, int lo, int hi) {
        Box3 b, c;
        for (int i = lo; i < hi; i++) { Box3 q = bounds(s[size_t(i)]); b.add(q.lo); b.add(q.hi); c.add((q.lo + q.hi) * .5f); }
        n[size_t(at)] = {b.lo, b.hi, lo, hi - lo};
        if (hi - lo <= 3) return;
        // cheapest of a few cuts on each axis (surface area rule)
        float best = 1e30f; int ax = -1; float cut = 0;
        auto area = [](const Box3& q) { V d = q.hi - q.lo; return d.x < 0 ? 0.f : d.x * d.y + d.y * d.z + d.z * d.x; };
        for (int a = 0; a < 3; a++) {
            float l = c.lo[a], w = c.hi[a] - l; if (w < 1e-5f) continue;
            const int B = 12; Box3 bin[B]; int cnt[B] = {};
            for (int i = lo; i < hi; i++) { Box3 q = bounds(s[size_t(i)]); int k = std::min(B - 1, int(((q.lo + q.hi) * .5f)[a] * (B / w) - l * (B / w))); k = std::max(k, 0); bin[k].add(q.lo); bin[k].add(q.hi); cnt[k]++; }
            for (int k = 1; k < B; k++) { Box3 x, y; int nx = 0, ny = 0;
                for (int j = 0; j < B; j++) if (cnt[j]) { Box3& t = j < k ? x : y; t.add(bin[j].lo); t.add(bin[j].hi); (j < k ? nx : ny) += cnt[j]; }
                float cost = area(x) * nx + area(y) * ny; if (nx && ny && cost < best) { best = cost; ax = a; cut = l + w * k / B; } }
        }
        int mid = (lo + hi) / 2;
        if (ax >= 0) { auto it = std::partition(s.begin() + lo, s.begin() + hi, [&](const Shape& q) { Box3 t = bounds(q); return ((t.lo + t.hi) * .5f)[ax] < cut; }); int m = int(it - s.begin()); if (m > lo && m < hi) mid = m; }
        int k = int(n.size()); n.push_back({}); n.push_back({}); n[size_t(at)].first = k; n[size_t(at)].count = 0;
        split(k, lo, mid); split(k + 1, mid, hi);
    }
    static bool slab(V lo, V hi, V o, V inv, float tm, float& t0) {
        float a = (lo.x - o.x) * inv.x, b = (hi.x - o.x) * inv.x, c = (lo.y - o.y) * inv.y, d = (hi.y - o.y) * inv.y, e = (lo.z - o.z) * inv.z, f = (hi.z - o.z) * inv.z;
        t0 = std::max({std::min(a, b), std::min(c, d), std::min(e, f), 0.f}); return t0 <= std::min({std::max(a, b), std::max(c, d), std::max(e, f), tm});
    }
    static float hit(const Shape& q, V o, V d, V inv) {
        if (q.k == BOX) { float t; if (!slab(q.a - q.b, q.a + q.b, o, inv, 1e9f, t) || t <= 1e-4f) return 1e9f; return t; }
        if (q.k == BALL) { V p = o - q.a; float b = dot(p, d), c = dot(p, p) - q.r * q.r, k = b * b - c; if (k < 0) return 1e9f; float t = -b - std::sqrt(k); return t > 1e-4f ? t : 1e9f; }
        if (q.k == POST) {
            V p = o - q.a; float a = d.x * d.x + d.z * d.z, b = p.x * d.x + p.z * d.z, c = p.x * p.x + p.z * p.z - q.r * q.r, k = b * b - a * c, best = 1e9f;
            if (k > 0 && a > 1e-9f) { float t = (-b - std::sqrt(k)) / a; if (t > 1e-4f && std::fabs(p.y + d.y * t) <= q.b.y) best = t; }
            if (std::fabs(d.y) > 1e-7f) { float t = ((d.y > 0 ? -q.b.y : q.b.y) - p.y) / d.y; float x = p.x + d.x * t, z = p.z + d.z * t; if (t > 1e-4f && t < best && x * x + z * z <= q.r * q.r) best = t; }
            return best;
        }
        V ba = q.b - q.a, oa = o - q.a; float bb = dot(ba, ba), bd = dot(ba, d), bo = dot(ba, oa), rd = dot(d, oa), oo = dot(oa, oa);
        float a = bb - bd * bd, b = bb * rd - bo * bd, c = bb * oo - bo * bo - q.r * q.r * bb, k = b * b - a * c;
        if (k >= 0) { float t = (-b - std::sqrt(k)) / a, y = bo + t * bd; if (y > 0 && y < bb) return t > 1e-4f ? t : 1e9f; V oc = y <= 0 ? oa : o - q.b; b = dot(d, oc); c = dot(oc, oc) - q.r * q.r; k = b * b - c; if (k > 0) { t = -b - std::sqrt(k); return t > 1e-4f ? t : 1e9f; } }
        return 1e9f;
    }
    int trace(V o, V d, float& t) const {
        V inv{1 / (std::fabs(d.x) < 1e-9f ? 1e-9f : d.x), 1 / (std::fabs(d.y) < 1e-9f ? 1e-9f : d.y), 1 / (std::fabs(d.z) < 1e-9f ? 1e-9f : d.z)};
        struct E { int i; float t; } st[64]; int k = 0, id = -1; float t0; t = 1e8f;
        if (!slab(n[0].lo, n[0].hi, o, inv, t, t0)) return -1;
        st[k++] = {0, t0};
        while (k) {
            E e = st[--k]; if (e.t >= t) continue; const Node& q = n[size_t(e.i)];
            if (q.count) { for (int i = q.first; i < q.first + q.count; i++) { float h = hit(s[size_t(i)], o, d, inv); if (h < t) { t = h; id = i; } } continue; }
            float a, b; bool x = slab(n[size_t(q.first)].lo, n[size_t(q.first)].hi, o, inv, t, a), y = slab(n[size_t(q.first + 1)].lo, n[size_t(q.first + 1)].hi, o, inv, t, b);
            if (x && y) { if (a < b) { st[k++] = {q.first + 1, b}; st[k++] = {q.first, a}; } else { st[k++] = {q.first, a}; st[k++] = {q.first + 1, b}; } }
            else if (x) st[k++] = {q.first, a}; else if (y) st[k++] = {q.first + 1, b};
        }
        return id;
    }
    // Normals turn over a narrow bevel, so every edge catches the light.
    static V normal(const Shape& q, V p) {
        if (q.k == BALL) return norm(p - q.a);
        if (q.k == ROD) { V ba = q.b - q.a, pa = p - q.a; return norm(pa - ba * sat(dot(pa, ba) / dot(ba, ba))); }
        V l = p - q.a;
        if (q.k == POST) { float r = std::sqrt(l.x * l.x + l.z * l.z) + 1e-9f, a = sat((r - q.r + q.bev) / q.bev), b = sat((std::fabs(l.y) - q.b.y + q.bev) / q.bev); return norm({l.x / r * a, std::copysign(b, l.y), l.z / r * a}); }
        auto e = [&](float v, float h) { return std::copysign(sat((std::fabs(v) - h + q.bev) / q.bev), v); };
        return norm({e(l.x, q.b.x), e(l.y, q.b.y), e(l.z, q.b.z)});
    }
};

struct Lamp { V dir, up; float w, h; V col; };                    // a soft rectangle of light, far away
struct Look {
    V eye, at; float zoom, roll = 0, focus = 10, lens = .05f;
    V low, high; std::vector<Lamp> lamps; V fog; float reach = 60, power = 1.6f; float expo = 1.6f, bloom = .2f, cap = 2.5f; int far = 1;
};
