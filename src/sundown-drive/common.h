// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <omp.h>

constexpr float PI = 3.14159265359f, TAU = 2 * PI;
static int width, height, samples;
static float pixel;
static thread_local int sampleIndex;

struct V {
    float x, y, z;
    constexpr V(float a = 0) : x(a), y(a), z(a) {}
    constexpr V(float a, float b, float c) : x(a), y(b), z(c) {}
    float &operator[](int i) { return i == 0 ? x : i == 1 ? y : z; }
    float operator[](int i) const { return i == 0 ? x : i == 1 ? y : z; }
    V operator-() const { return {-x, -y, -z}; }
    V &operator+=(V b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    V &operator-=(V b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    V &operator*=(V b) {
        x *= b.x;
        y *= b.y;
        z *= b.z;
        return *this;
    }
    V &operator/=(V b) {
        x /= b.x;
        y /= b.y;
        z /= b.z;
        return *this;
    }
};
inline V operator+(V a, V b) { return a += b; }
inline V operator-(V a, V b) { return a -= b; }
inline V operator*(V a, V b) { return a *= b; }
inline V operator/(V a, V b) { return a /= b; }
inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float len(V a) { return sqrtf(dot(a, a)); }
inline V norm(V a) { return a / len(a); }
inline V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline V refl(V i, V n) { return i - 2 * dot(i, n) * n; }
inline V mix(V a, V b, float t) { return a + (b - a) * t; }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
inline float sq(float x) { return x * x; }
inline float sat(float f) { return fminf(1, fmaxf(0, f)); }
inline float sm(float a, float b, float x) {
    float u = sat((x - a) / (b - a));
    return u * u * (3 - 2 * u);
}
inline float fract(float v) { return v - floorf(v); }
#include "palette.h"

// Hashes describe positions and dimensions in the world. The film
// uses deterministic rounding error diffusion without added grain.
inline float uniformBits(uint32_t u) {
    u ^= u >> 16;
    u *= 0x7feb352du;
    u ^= u >> 15;
    u *= 0x846ca68bu;
    u ^= u >> 16;
    return (u >> 8) * 0x1p-24f;
}
inline float hash(int x, int y = 0) { return uniformBits(x * 0x4cb2b83du + y * 0x9e3779b9u + 45376u); }
inline float lattice2(int i, int j, float a, float b) {
    return mix(mix(hash(i, j), hash(i + 1, j), a), mix(hash(i, j + 1), hash(i + 1, j + 1), a), b);
}
inline float n2(float x, float y) {
    int i = floorf(x), j = floorf(y);
    return lattice2(i, j, sm(0, 1, x - i), sm(0, 1, y - j));
}
inline float n3(V p) {
    int i = floorf(p.x), j = floorf(p.y), k = floorf(p.z);
    float a = sm(0, 1, p.x - i), b = sm(0, 1, p.y - j);
    return mix(lattice2(i + k * 631, j, a, b), lattice2(i + (k + 1) * 631, j, a, b), sm(0, 1, p.z - k));
}

// A point spread function for three populations of stars. Approximate
// the additional convolution for proofs smaller than the print size.
inline V stars(float x, float y) {
    V light;
    for (int i = 0; i < 3; i++) {
        float f = 15 + 32 * i, u = (x + 1.1f) * f, v = (y + 1.4f) * f;
        int a = floorf(u), b = floorf(v);
        float flux = hash(71 + a, b - i);
        if (flux < .41f) continue;
        float dx = (u - a - .09f - .82f * hash(a, b + 136)) / f;
        float dy = (v - b - .09f - .82f * hash(a - 59, b)) / f;
        float r = sq(.00019f + .00027f * sq(flux) / (1 + 1.9f * i));
        float area = r + fmaxf(0, sq(pixel) - sq(1.f / 2160)) * .13f, d = (dx * dx + dy * dy) / area;
        if (d > 200) continue;
        float intensity = (.12f + 2.7f * sq(sq(flux))) / (1 + 3 * i);
        light += mix(CYAN, FOREGROUND, hash(a + 500, b)) *
                 (r / area * intensity * (expf(-d) + .042f * expf(-d * .12f) + .005f * expf(-d * .022f)));
    }
    return light;
}
