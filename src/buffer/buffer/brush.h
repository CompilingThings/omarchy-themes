// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "light.h"

// Subpixel drawing in depth order. Tile lists hold only indices, so a thread
// can follow the marks at one sample without walking a whole layer.
struct P {
    float x, y;
    P operator+(P b) const { return {x + b.x, y + b.y}; }
    P operator-(P b) const { return {x - b.x, y - b.y}; }
    P operator*(float t) const { return {x * t, y * t}; }
    float dot(P b) const { return x * b.x + y * b.y; }
    float length() const { return sqrtf(dot(*this)); }
    P normal() const { return P{-y, x} * (1 / (length() + 1e-8f)); }
};
static P lerp(P a, P b, float t) { return a + (b - a) * t; }
static float cloud(float x, float y, int oct = 6) {
    float a = .5f, s = 0;
    for (int i = 0; i < oct; i++) {
        s += a * n2(x, y);
        float t = x * 1.78f - y * 1.04f + 31.47f;
        y = y * 1.78f + x * 1.04f - 9.26f;
        x = t;
        a *= .51f;
    }
    return s;
}
static const V3 night = soot * .007f, mist = unit(BRIGHT_CYAN * CYAN * CYAN),
                rose = unit(RED * RED * RED * MAGENTA), copper = unit(ORANGE * RED * YELLOW);
struct Layer {
    enum Kind { Flat, Tri, Disk, Light, Dot };
    struct Stroke {
        P p, u, v;
        V3 c, gradient;
        float a;
        Kind kind;
    };
    static constexpr int size = 6;
    std::vector<Stroke> marks;
    std::vector<unsigned> tile[540 / size][960 / size];
    void mark(P p, P a, P b, V3 c, float alpha = 1, Kind kind = Flat, V3 gradient = {}) {
        float det = a.x * b.y - a.y * b.x;
        if (fabsf(det) < 1e-9f)
            return;
        P mid = p + (a + b) * .5f;
        float w = (fabsf(a.x) + fabsf(b.x)) * .5f, h = (fabsf(a.y) + fabsf(b.y)) * .5f;
        if (mid.x + w < 0 || mid.x - w > 960 || mid.y + h < 0 || mid.y - h > 540)
            return;
        for (int j = std::max(0, int((mid.y - h) / size));
             j <= std::min(540 / size - 1, int((mid.y + h) / size)); ++j)
            for (int i = std::max(0, int((mid.x - w) / size));
                 i <= std::min(960 / size - 1, int((mid.x + w) / size)); ++i)
                tile[j][i].push_back(marks.size());
        marks.push_back({p, P{b.y, -b.x} * (1 / det), P{-a.y, a.x} * (1 / det), c, gradient, alpha, kind});
    }
    void tri(P p, P q, P r, V3 c, float a = 1) { mark(p, q - p, r - p, c, a, Tri); }
    void quad(P p, P q, P r, P s, V3 c, float a = 1) {
        tri(p, q, r, c, a);
        tri(p, r, s, c, a);
    }
    void line(P p, P q, float w, V3 c, float a = 1) {
        P n = (q - p).normal() * w;
        mark(p - n * .5f, q - p, n, c, a);
    }
    void box(float x, float y, float w, float h, V3 c, float a = 1) { mark({x, y}, {w, 0}, {0, h}, c, a); }
    void disk(P p, float rx, float ry, V3 c, float a = 1) {
        mark(p - P{rx, ry}, {2 * rx, 0}, {0, 2 * ry}, c, a, Disk);
    }
    void glow(P p, float rx, float ry, V3 c) { mark(p - P{rx, ry}, {2 * rx, 0}, {0, 2 * ry}, c, 1, Light); }
    void drop(P p, P d, float r, V3 c) {
        P n = d.normal() * r;
        mark(p - n - d, n * 2, d * 2, c, 1, Dot);
    }
    void lamp(P p, float r, V3 c) {
        glow(p, r * 9, r * 8, c * .14f);
        glow(p, r * 24, r * 1.5f, c * .075f);
        disk(p, r, r, c * 4);
        glow(p, r * 2, r * 2, c * 6);
    }
    V3 paint(float x, float y, V3 under) const {
        const auto &bin = tile[int(y) / size][int(x) / size];
        V3 acc = {};
        float t = 1;
        for (auto i = bin.rbegin(); i != bin.rend(); ++i) {
            const auto &m = marks[*i];
            P q = P{x, y} - m.p;
            float u = q.dot(m.u);
            if (u < 0 || u > 1)
                continue;
            float v = q.dot(m.v);
            if (v < 0 || v > 1)
                continue;
            if (m.kind == Tri && u + v > 1)
                continue;
            if (m.kind >= Disk) {
                float r = sq(u * 2 - 1) + sq(v * 2 - 1);
                if (r >= 1)
                    continue;
                if (m.kind == Light) {
                    acc += m.c * (t * sq(1 - r) / (1 + 9 * r));
                    continue;
                }
                if (m.kind == Dot) {
                    acc += m.c * (t * (1 - r));
                    continue;
                }
            }
            acc += (m.c + m.gradient * v) * (t * m.a);
            if (m.a == 1)
                return acc;
            t *= 1 - m.a;
        }
        return acc + under * t;
    }
};
