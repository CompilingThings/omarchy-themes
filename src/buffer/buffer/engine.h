// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Fork renderer, adapted for layered matte painting. Coordinates for the
// sample shader are expressed in a 960 x 540 view of the whole valley.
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
static inline float lum(V3 c) { return .2126f * c.x + .7152f * c.y + .0722f * c.z; }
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

struct Rng {
    uint32_t s;
    float f() {
        s = s * 747796405u + 2891336453u;
        uint32_t w = ((s >> ((s >> 28) + 4)) ^ s) * 277803737u;
        return ((w >> 22) ^ w) * (1.f / 4294967296.f);
    }
};

#include "palette.h"
static float EXPOSURE = 1.f, BLOOM = .77f, VIGN = .33f, TOP_CALM = .48f;
static V3 WHITE_TINT = {1, 1, 1};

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
            b.p[j * b.w + i] =
                (row4(x, y - 1) + row4(x, y + 2) + (row4(x, y) + row4(x, y + 1)) * 3.f) * .125f;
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
    c = c * (1 - TOP_CALM * sm(.40f, .5f, y));
    float m = fmaxf(c.x, fmaxf(c.y, c.z));
    if (m <= 0) return {0, 0, 0};
    float l = tone1(m);
    V3 hue = c / m;
    hue = mix(hue, WHITE_TINT, sm(.8f, 6.f, m) * .8f);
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

static void build_scene();
static V3 valley(float x, float y);

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: out.png width spp [x,y,w,h]\n");
        return 2;
    }
    int W = atoi(argv[2]), H = W * 9 / 16, spp = atoi(argv[3]);
    int cx = 0, cy = 0, cw = W, ch = H;
    if (argc > 4 && argv[4][0]) sscanf(argv[4], "%d,%d,%d,%d", &cx, &cy, &cw, &ch);
    double t0 = omp_get_wtime();
    build_scene();
    fprintf(stderr, "built valley in %.1fs\n", omp_get_wtime() - t0);
    size_t N = (size_t)cw * ch;
    Img a{cw, ch, std::vector<V3>(N)};
    float px = 1.f / H, scale = 960.f / W;
    // Low-discrepancy subpixel positions. Each block of four samples
    // covers all quadrants, so tiny lit windows retain their shape.
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < ch; j++) {
        for (int i = 0; i < cw; i++) {
            int X = i + cx, Y = j + cy;
            V3 c{};
            int p = hsh(X * 31u + Y * 977u) & 3;
            for (int k = 0; k < spp; ++k) {
                int q = (k + p) % 4;
                float u = ((q & 1) + fr(.5f + (k / 4) * .754877666f)) * .5f;
                float v = ((q >> 1) + fr(.5f + (k / 4) * .569840296f)) * .5f;
                if (spp == 1) u = v = .5f;
                c += valley((X + u) * scale, (Y + v) * scale);
            }
            a.p[j * cw + i] = c / spp;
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
    if (!getenv("NOBLOOM")) bloom(g, lvl, wts, 8);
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
    int rc = save_png(argv[1], rgb.data(), cw, ch);
    double sum = 0;
    for (auto channel : rgb)
        sum += channel;
    fprintf(stderr, "done %.1fs  mean %.4f\n", omp_get_wtime() - t0, sum / (765. * N));
    return rc;
}
