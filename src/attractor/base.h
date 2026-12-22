// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Vectors, noise-free random numbers, the camera, a canvas for specks of light, and the last steps to a PNG.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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
inline float gauss(Rng& r) { return std::sqrt(-2 * std::log(r.f() + 1e-7f)) * std::cos(6.2831853f * r.f()); }
struct Cam {
    V o, x, y, z; float f, focus = 1, lens = 0;
    Cam(V eye, V at, float zoom, float roll = 0) : o(eye), f(zoom) { z = norm(at - eye); x = norm(cross({std::sin(roll), std::cos(roll), 0}, z)); y = cross(z, x); focus = len(at - eye); }
};
struct Canvas {
    int w, h; std::vector<V> p; std::vector<std::vector<float>> bin; std::vector<float> depth;
    Canvas(int a, int b) : w(a), h(b), p(size_t(a) * size_t(b)), bin(size_t(omp_get_max_threads())), depth(p.size(), 1e9f) {}
    void speck(float x, float y, V c, float e) {
        auto& b = bin[size_t(omp_get_thread_num())]; if (b.empty()) b.assign(p.size() * 3, 0); int i = int(std::floor(x - .5f)), j = int(std::floor(y - .5f)); float u = x - .5f - i, v = y - .5f - j;
        for (int d = 0; d < 4; d++) { int a = i + (d & 1), q = j + (d >> 1); if (a < 0 || q < 0 || a >= w || q >= h) continue; float k = e * ((d & 1) ? u : 1 - u) * ((d >> 1) ? v : 1 - v); float* s = &b[(size_t(q) * size_t(w) + size_t(a)) * 3]; s[0] += c.x * k; s[1] += c.y * k; s[2] += c.z * k; }
    }
    // A speck in space: thickness in world units, blur from the lens; energy is per pixel of a 1080-line picture.
    void dot3(const Cam& c, V q, float thick, V col, float e, Rng& r, bool hide = false) {
        V d = q - c.o; float z = dot(d, c.z); if (z < .02f) return; float s = c.f * h / z, bl = c.lens * std::fabs(z - c.focus) / c.focus * c.f * h / z, an = 6.2831853f * r.f(), k = std::sqrt(r.f());
        float x = w * .5f + dot(d, c.x) * s + gauss(r) * std::max(thick * s, .35f) + std::cos(an) * k * bl, y = h * .5f - dot(d, c.y) * s + gauss(r) * std::max(thick * s, .35f) + std::sin(an) * k * bl;
        if (hide) { int i = int(x), j = int(y); if (i >= 0 && j >= 0 && i < w && j < h && depth[size_t(j) * size_t(w) + size_t(i)] < z * .997f - .004f) return; }
        speck(x, y, col, e * (float(h) / 1080) * (float(h) / 1080));
    }
    // One soft dot at x, y: a round bell when sharp, an even disc with a soft rim when out of focus. No noise.
    void stamp(float x, float y, float s, float bl, V c, float e) {
        auto& b = bin[size_t(omp_get_thread_num())]; if (b.empty()) b.assign(p.size() * 3, 0); bool disc = bl > 2.2f * s; if (!disc) s = std::sqrt(s * s + bl * bl * .25f);
        float reach = disc ? bl + 2 * s : 3.2f * s, k = e / (disc ? 3.14159f * bl * bl : 6.28319f * s * s); if (x < -reach || y < -reach || x > w + reach || y > h + reach) return;
        for (int j = std::max(0, int(y - reach)); j <= std::min(h - 1, int(y + reach)); j++) for (int i = std::max(0, int(x - reach)); i <= std::min(w - 1, int(x + reach)); i++) {
            float u = i + .5f - x, v = j + .5f - y, q = u * u + v * v, a = disc ? sm(bl + 1.6f * s, bl - 1.6f * s, std::sqrt(q)) * (.8f + .4f * q / (bl * bl)) : std::exp(-.5f * q / (s * s)); if (a < 1e-4f) continue; a *= k; float* o = &b[(size_t(j) * size_t(w) + size_t(i)) * 3]; o[0] += c.x * a; o[1] += c.y * a; o[2] += c.z * a; }
    }
    bool place(const Cam& c, V q, float& x, float& y, float& s, float& bl, float& z) const { V d = q - c.o; z = dot(d, c.z); if (z < .02f) return false; s = c.f * h / z; bl = c.lens * std::fabs(z - c.focus) / c.focus * s; x = w * .5f + dot(d, c.x) * s; y = h * .5f - dot(d, c.y) * s; return true; }
    bool hidden(float x, float y, float z) const { int i = int(x), j = int(y); return i >= 0 && j >= 0 && i < w && j < h && depth[size_t(j) * size_t(w) + size_t(i)] < z * .997f - .004f; }
    void soft3(const Cam& c, V q, float thick, V col, float e, bool hide = false) { float x, y, s, bl, z; if (!place(c, q, x, y, s, bl, z) || (hide && hidden(x, y, z))) return; float g = float(h) / 1080; stamp(x, y, std::max(.6f, thick * s), bl, col, e * g * g); }
    // A line drawn as close-set soft dots; e is the light of the whole line.
    void line3(const Cam& c, V a, V b, float thick, V col, float e, bool hide = false) { float x, y, s, bl, z, x1, y1, s1, b1, z1; if (!place(c, a, x, y, s, bl, z) || !place(c, b, x1, y1, s1, b1, z1)) return; float l = std::hypot(x1 - x, y1 - y), g = std::max(.6f, thick * s); int n = std::max(1, int(std::ceil(l / (.6f * std::sqrt(g * g + bl * bl * .25f))))); for (int i = 0; i < n; i++) soft3(c, mix(a, b, (i + .5f) / n), thick, col, e / n, hide); }
    void pour() { for (auto& b : bin) if (!b.empty()) {
        #pragma omp parallel for
        for (size_t i = 0; i < p.size(); i++) p[i] = p[i] + V{b[i * 3], b[i * 3 + 1], b[i * 3 + 2]};
        b.clear(); } }
};
inline void blur(std::vector<V>& a, int W, int H, float s) {
    int r = int(s * 2.6f) + 1; std::vector<float> k(size_t(r) + 1); float t = 0;
    for (int i = 0; i <= r; i++) { k[size_t(i)] = std::exp(-.5f * float(i * i) / (s * s)); t += i ? 2 * k[size_t(i)] : k[size_t(i)]; }
    std::vector<V> b(a.size());
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V c; for (int i = -r; i <= r; i++) c = c + a[size_t(y) * W + std::clamp(x + i, 0, W - 1)] * (k[size_t(std::abs(i))] / t); b[size_t(y) * W + x] = c; }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V c; for (int i = -r; i <= r; i++) c = c + b[size_t(std::clamp(y + i, 0, H - 1)) * W + x] * (k[size_t(std::abs(i))] / t); a[size_t(y) * W + x] = c; }
}
inline std::vector<V> glowLayer(const std::vector<V>& a, int W, int H, float s) {
    int q = 4, w = W / q, h = H / q; std::vector<V> b(size_t(w) * h), o(a.size());
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { V c; for (int j = 0; j < q; j++) for (int i = 0; i < q; i++) c = c + a[size_t(y * q + j) * W + x * q + i]; b[size_t(y) * w + x] = c * (1.f / (q * q)); }
    blur(b, w, h, s / q);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float u = std::clamp((x + .5f) / q - .5f, 0.f, w - 1.001f), v = std::clamp((y + .5f) / q - .5f, 0.f, h - 1.001f); int i = int(u), j = int(v); u -= i; v -= j; auto g = [&](int c, int d) { return b[size_t(d) * w + c]; }; o[size_t(y) * W + x] = mix(mix(g(i, j), g(i + 1, j), u), mix(g(i, j + 1), g(i + 1, j + 1), u), v); }
    return o;
}
inline bool finish(Canvas& m, const char* file, float expo, float bloom) {
    int W = m.w, H = m.h; auto& a = m.p; std::vector<V> soft(a.size());
    for (size_t i = 0; i < a.size(); i++) { a[i] = a[i] * expo; soft[i] = a[i] * std::min(1.f, 12 / (top(a[i]) + 1e-6f)); }
    std::vector<V> g1 = glowLayer(soft, W, H, H * .006f), g2 = glowLayer(soft, W, H, H * .035f); std::vector<uint8_t> o(a.size() * 3);
    #pragma omp parallel for
    for (int j = 0; j < H; j++) for (int i = 0; i < W; i++) {
        size_t q = size_t(j) * W + i; V c = a[q] * (1 - bloom) + g1[q] * (bloom * .6f) + g2[q] * (bloom * .55f); float u = (i + .5f) / W - .5f, v = (j + .5f) / H - .5f;
        c = c * (1 - .65f * sm(.30f, .85f, std::sqrt(u * u + v * v))) * (1 - .45f * sm(.030f, .0f, (j + .5f) / H));
        for (int n = 0; n < 3; n++) { float t = c[n]; t = (t * (2.51f * t + .03f)) / (t * (2.43f * t + .59f) + .14f); o[q * 3 + n] = uint8_t(std::pow(sat(t), 1 / 2.2f) * 254 + .5f + h1(i, j, n) * .98f - .49f); }
    }
    png_image im{}; im.version = PNG_IMAGE_VERSION; im.width = png_uint_32(W); im.height = png_uint_32(H); im.format = PNG_FORMAT_RGB; return png_image_write_to_file(&im, file, 0, o.data(), 0, nullptr);
}
