// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "evening.h"

namespace ranges {
// X and Z are sampled on a perspective mesh. Store height / Z, so a
// triangular face projects to a straight segment even at grazing angles.
struct Segment {
    float top, bottom;
    V hi, lo;
    float invDepth;
};
struct Profile {
    std::vector<Segment> rows;
    float high = -1.f;
    void add(float low, float up, V c0, V c1, float iz) {
        if (up <= low || up <= high) return;
        rows.push_back({up, low, c1, c0, iz});
        high = up;
    }
    inline bool sample(float y, V &c, float &iz) const {
        if (y > high || rows.empty()) return false;
        auto it = std::lower_bound(rows.begin(), rows.end(), y,
                                   [](const Segment &s, float b) { return s.top < b; });
        if (it == rows.end() || y < it->bottom) return false;
        c = mix(it->lo, it->hi, sat((y - it->bottom) / (it->top - it->bottom)));
        iz = it->invDepth;
        return true;
    }
};

struct Range {
    int nx, nz;
    float left, dx, dt, eye, xsun;
    struct Vertex {
        float h, low, high;
    };
    std::vector<Vertex> grid;
    std::vector<float> z;
    std::vector<Profile> direct, mirror;

    float xAt(int i) const { return left + (i + .5f) * dx; }
    int index(float x) const { return std::clamp(int((x - left) / dx), 0, nx - 1); }
    float relief(int i, int j, int radius, float h) const {
        int a = std::max(i - radius, 0), b = std::min(i + radius, nx - 1);
        int d = std::max(j - radius, 0), e = std::min(j + radius, nz - 1);
        return (grid[j * nx + a].h + grid[j * nx + b].h - 2 * h) / dx / radius +
               (grid[d * nx + i].h + grid[e * nx + i].h - 2 * h) / dt / radius;
    }
    // Project the two edges of an extended light source backwards
    // through the grid. The envelope between these two surfaces gives
    // the fraction of the disc visible to the rock and suspended dust.
    void shadow(float sunY, float radius) {
        float ratio = expf(dt);
#pragma omp parallel
        for (int j = nz - 1; j >= 0; j--) {
#pragma omp for schedule(static)
            for (int i = 0; i < nx; i++) {
                Vertex &v = grid[j * nx + i];
                v.low = v.high = v.h;
                if (j == nz - 1) continue;
                float at = ((xAt(i) - xsun) / ratio + xsun - left) / dx - .5f;
                int k = std::clamp(int(at), 0, nx - 2);
                float f = sat(at - k);
                Vertex &a = grid[(j + 1) * nx + k], &b = grid[(j + 1) * nx + k + 1];
                v.low = fmaxf(v.h, mix(a.low, b.low, f) * ratio - (sunY - radius) * (ratio - 1));
                v.high = fmaxf(v.h, mix(a.high, b.high, f) * ratio - (sunY + radius) * (ratio - 1));
            }
        }
    }
    float visibility(int i, int j, float h) const {
        Vertex a = grid[j * nx + i];
        return sm(-.16f, 1.13f, (h - a.high + .00016f) / (a.low - a.high + .00018f));
    }
    template <class Shape, class Material>
    void build(float x0, float x1, float z0, float z1, float camera, float sunX, float sunY, float radius,
               Shape shape, Material mat) {
        nx = int((x1 - x0) * height * 2.65f) + 1;
        nz = int(logf(z1 / z0) * height * .715f) + 1;
        left = x0;
        dx = (x1 - x0) / nx;
        dt = logf(z1 / z0) / (nz - 1);
        eye = camera;
        xsun = sunX;
        grid.resize(nx * nz);
        z.resize(nz);
        direct.resize(nx);
        mirror.resize(nx);
        for (int j = 0; j < nz; j++)
            z[j] = z0 * expf(j * dt);
#pragma omp parallel for schedule(dynamic, 4)
        for (int j = 0; j < nz; j++) {
            float t = logf(z[j]);
            for (int i = 0; i < nx; i++)
                grid[j * nx + i].h = shape(xAt(i), t);
        }
        shadow(sunY, radius);
#pragma omp parallel for schedule(dynamic, 8)
        for (int i = 0; i < nx; i++) {
            V last;
            float prev = -1, ref = -1;
            for (int j = 0; j < nz; j++) {
                float h = grid[j * nx + i].h;
                if (h <= 0) {
                    prev = -eye / z[j];
                    ref = -prev;
                    continue;
                }
                float a = h - eye / z[j], b = h + eye / z[j];
                if (a < direct[i].high && b < mirror[i].high) {
                    prev = a;
                    ref = b;
                    continue;
                }
                float sx =
                    (grid[j * nx + std::min(i + 1, nx - 1)].h - grid[j * nx + std::max(i - 1, 0)].h) /
                    (.000001f + 2 * dx);
                float sz =
                    (grid[std::min(j + 1, nz - 1) * nx + i].h - grid[std::max(j - 1, 0) * nx + i].h) /
                        (2 * dt) +
                    h - sx * (xAt(i) - xsun);
                V n = norm(V(-sx, 1, -sz));
                float cavity =
                    .48f * relief(i, j, 3, h) + .33f * relief(i, j, 12, h) + .19f * relief(i, j, 42, h);
                float open = sat(.78f - .19f * cavity);
                V c = mat(*this, i, j, n, open);
                if (j == 0 || grid[(j - 1) * nx + i].h <= 0) last = c;
                direct[i].add(prev, a, last, c, 1 / z[j]);
                mirror[i].add(ref, b, last, c, 1 / z[j]);
                prev = a;
                ref = b;
                last = c;
            }
        }
        std::vector<Vertex>().swap(grid);
    }
};

// Triangular planes meet at joints of several orders. The sharper side
// of each joint is kept, to carve buttresses instead of rolling hills.
inline float facets(float x, float y) {
    int i = floorf(x), j = floorf(y);
    x -= i;
    y -= j;
    int step = hash(i + 291, j) > .5f ? -1 : 1;
    if (step < 0) {
        x = 1 - x;
        i++;
    }
    float a = hash(i + step, j), b = hash(i, j + 1);
    return x + y < 1 ? a * x + b * y + hash(i, j) * (1 - x - y)
                     : a * (1 - y) + b * (1 - x) + hash(i + step, j + 1) * (x + y - 1);
}
inline float rock(float x, float t, int count) {
    float amplitude = .51f, ret = 0;
    for (int i = 0; i < count; i++) {
        float f = facets(x, t), g = facets(t + 235.2f, x + 31.2f);
        ret += (.5f * (f + g) - .5f + .63f * (.234f - fabsf(f - g))) * amplitude;
        float xx = x * 1.86f + t * .91f + 23.151f;
        t = t * 1.86f - x * .91f + 274.5f;
        x = xx;
        amplitude *= .477f;
    }
    return ret;
}
} // namespace ranges
