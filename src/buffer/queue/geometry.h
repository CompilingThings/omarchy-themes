// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Intersect beams in their local frames. The individual railings, cables
// and lamp housings all cast their own silhouettes, even in the water.
namespace hall {
static V3 absv(V3 a) { return {fabsf(a.x), fabsf(a.y), fabsf(a.z)}; }
static float biggest(V3 a) { return fmaxf(fmaxf(a.x, a.y), a.z); }
static float smallest(V3 a) { return fminf(fminf(a.x, a.y), a.z); }
static V3 minimum(V3 a, V3 b) { return {fminf(a.x, b.x), fminf(a.y, b.y), fminf(a.z, b.z)}; }
static V3 maximum(V3 a, V3 b) { return {fmaxf(a.x, b.x), fmaxf(a.y, b.y), fmaxf(a.z, b.z)}; }
static V3 inverse(V3 a) { return {1 / a.x, 1 / a.y, 1 / a.z}; }
static constexpr V3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
struct Ray {
    V3 eye, dir, inv;
    Ray(V3 p, V3 d) : eye(p), dir(d), inv(inverse(d)) {}
    V3 at(float t) const { return eye + dir * t; }
};
struct Bounds {
    V3 lo{500, 500, 500}, hi{-500, -500, -500};
    void include(const Bounds &b) {
        lo = minimum(lo, b.lo);
        hi = maximum(hi, b.hi);
    }
    float intersect(const Ray &r, float limit) const {
        V3 a = (lo - r.eye) * r.inv, b = (hi - r.eye) * r.inv;
        float enter = biggest(minimum(a, b)), leave = smallest(maximum(a, b));
        return (leave > 0 && enter < limit && enter < leave) ? enter : 1000;
    }
};
enum Material {
    IRON,
    CAST,
    GLAZE,
    EMIT,
    TRUSS,
    RIM,
    CONCRETE,
    WALL,
    GLASS,
    PIPE,
    COPPER,
    TRACK,
    LANDING,
    WET,
    CLAMP,
    PLATE,
    CUBE,
    PORTAL,
    MOTOR
};
enum Shape { BLOCK, BEAM, TUBE };
struct Element {
    Bounds bounds;
    V3 center, size;
    V3 u, v, w;
    Shape shape;
    Material material;
    V3 tint;
    V3 local(V3 p) const { return {dot(u, p), dot(v, p), dot(w, p)}; }
    V3 world(V3 p) const { return u * p.x + v * p.y + w * p.z; }
};
static std::vector<Element> scene;
static void box(V3 c, V3 size, Material m, V3 tint = {}) {
    scene.push_back({{c - size, c + size}, c, size, X, Y, Z, BLOCK, m, tint});
}
static void beam(V3 a, V3 b, float wide, float thick, Material m, V3 tint = {}, bool round = false) {
    V3 w = norm(b - a), u = norm(cross(fabsf(w.z) < .98f ? Z : X, w)), v = cross(w, u);
    V3 p = (a + b) * .5f, s = {wide, thick, len(b - a) * .5f};
    V3 r = absv(u) * s.x + absv(v) * s.y + absv(w) * s.z;
    scene.push_back({{p - r, p + r}, p, s, u, v, w, round ? TUBE : BEAM, m, tint});
}
static void rod(V3 a, V3 b, float radius, Material m = PIPE, V3 tint = {}) {
    beam(a, b, radius, radius, m, tint, true);
}

struct Hit {
    const Element *obj = nullptr;
    float t = 200;
    V3 n{}, q{};
};
static void test(const Element &s, const Ray &r, Hit &h) {
    V3 p = r.eye - s.center, d = r.dir, inv = r.inv;
    if (s.shape != BLOCK) {
        p = s.local(p);
        d = s.local(d);
        inv = inverse(d);
    }
    V3 low = (-s.size - p) * inv, high = (s.size - p) * inv;
    V3 t1 = minimum(low, high);
    float t = biggest(t1), exit = smallest(maximum(low, high));
    if (exit < 0 || t >= h.t || exit <= t)
        return;
    V3 n{};
    if (s.shape == TUBE) {
        float a = d.x * d.x + d.y * d.y, b = p.x * d.x + p.y * d.y, c = p.x * p.x + p.y * p.y - sq(s.size.x);
        float delta = b * b - a * c;
        if (delta < 0)
            return;
        float root = sqrtf(delta), t0 = (-b - root) / a;
        if ((-b + root) / a < t1.z)
            return;
        t = fmaxf(t0, t1.z);
        if (t < .0001f || t >= h.t || t >= exit)
            return;
        if (t == t1.z)
            n = Z * (d.z > 0 ? -1 : 1);
        else
            n = norm(v3(p.x + d.x * t, p.y + d.y * t, 0));
    } else {
        if (t < .0001f)
            return;
        n = t == t1.x ? X * (d.x > 0 ? -1 : 1) : t == t1.y ? Y * (d.y > 0 ? -1 : 1) : Z * (d.z > 0 ? -1 : 1);
    }
    h = {&s, t, s.world(n), p + d * t};
}

struct Node {
    Bounds bounds;
    int a, b;
};
static std::vector<Node> tree;
static int split(int first, int end) {
    int node = tree.size();
    Node n{};
    Bounds pivots;
    for (int i = first; i < end; i++) {
        n.bounds.include(scene[i].bounds);
        pivots.include({scene[i].center, scene[i].center});
    }
    tree.push_back(n);
    if (end - first <= 4) {
        n.a = -1 - first;
        n.b = end;
    } else {
        V3 w = pivots.hi - pivots.lo;
        V3 axis = w.x > w.y && w.x > w.z ? X : w.y > w.z ? Y : Z;
        int mid = (first + end) / 2;
        std::nth_element(
            scene.begin() + first, scene.begin() + mid, scene.begin() + end,
            [axis](const Element &a, const Element &b) { return dot(a.center, axis) < dot(b.center, axis); });
        n.a = split(first, mid);
        n.b = split(mid, end);
    }
    tree[node] = n;
    return node;
}
static Hit findSurface(const Ray &r) {
    Hit h;
    int stack[40] = {0}, top = 1;
    while (top) {
        const Node &n = tree[stack[--top]];
        if (n.a < 0) {
            for (int i = -1 - n.a; i < n.b; i++)
                test(scene[i], r, h);
        } else {
            float ta = tree[n.a].bounds.intersect(r, h.t);
            float tb = tree[n.b].bounds.intersect(r, h.t);
            if (ta < tb) {
                if (tb < h.t)
                    stack[top++] = n.b;
                if (ta < h.t)
                    stack[top++] = n.a;
            } else {
                if (ta < h.t)
                    stack[top++] = n.a;
                if (tb < h.t)
                    stack[top++] = n.b;
            }
        }
    }
    return h;
}
} // namespace hall
