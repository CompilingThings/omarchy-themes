// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Six short rules. Each takes a point and says where it goes next. Follow one point for a billion steps and the
// places it visits most draw the picture.
#pragma once
#include "base.h"
#include <functional>
static const V CYAN = vivid(stock::CYAN, 1.7f), BLUE = vivid(stock::BLUE, 1.6f), VIOLET = vivid(stock::MAGENTA, 1.9f), PINK = vivid(mix(stock::MAGENTA, stock::RED, .55f), 1.9f), RED = vivid(stock::RED, 1.6f), GOLD = vivid(mix(stock::YELLOW, stock::ORANGE, .5f), 1.7f), LEAF = vivid(stock::GREEN, 1.6f), WHITE = vivid(stock::FOREGROUND, .8f), NIGHT = stock::BACKGROUND;
struct Tally {                                     // counts how often each pixel is visited, and in which colour
    int w, h; std::vector<std::vector<float>> bin; Tally(int a, int b) : w(a), h(b), bin(size_t(omp_get_max_threads())) {}
    void add(int thread, float x, float y, V c) { auto& b = bin[size_t(thread)]; if (b.empty()) b.assign(size_t(w) * size_t(h) * 4, 0); x -= .5f; y -= .5f; if (!(x >= 0 && y >= 0 && x < w - 1 && y < h - 1)) return; int i = int(x), j = int(y); x -= i; y -= j; float* p = &b[(size_t(j) * size_t(w) + size_t(i)) * 4]; float k[4] = {(1 - x) * (1 - y), x * (1 - y), (1 - x) * y, x * y}; float* q[4] = {p, p + 4, p + 4 * w, p + 4 * w + 4}; for (int n = 0; n < 4; n++) { q[n][0] += c.x * k[n]; q[n][1] += c.y * k[n]; q[n][2] += c.z * k[n]; q[n][3] += k[n]; } }
    // Brightness follows the logarithm of the count. Sparse places are averaged over a wider spot, so no grain is left.
    void show(Canvas& c, float gain, float span, float curve, float white, V sky) {
        std::vector<float> a; for (auto& b : bin) { if (b.empty()) continue; if (a.empty()) { a.swap(b); continue; }
            #pragma omp parallel for
            for (size_t i = 0; i < a.size(); i++) a[i] += b[i];
            std::vector<float>().swap(b); }
        double sum = 0; for (size_t i = 3; i < a.size(); i += 4) sum += a[i]; float mean = float(sum / (double(w) * h)); std::vector<float> r(size_t(w) * size_t(h) * 4);
        #pragma omp parallel for schedule(dynamic, 8)
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            float s[4] = {}, n = 0; auto take = [&](int rad) { for (int k = 0; k < 4; k++) s[k] = 0; n = 0; float t = 2.f / float((rad + 1) * (rad + 1)); for (int j = -rad; j <= rad; j++) for (int i = -rad; i <= rad; i++) { int u = x + i, v = y + j; if (u < 0 || v < 0 || u >= w || v >= h) continue; float g = std::exp(-t * float(i * i + j * j)); const float* p = &a[(size_t(v) * size_t(w) + size_t(u)) * 4]; for (int k = 0; k < 4; k++) s[k] += p[k] * g; n += g; } return s[3]; };
            take(0); float last = s[3] / n; float best[4] = {s[0] / n, s[1] / n, s[2] / n, last};
            for (int rad : {1, 2, 4, 7}) { if (last * n > 420) break; take(rad); float now = s[3] / n; if (rad > 1 && now > 1.7f * last + .3f) break; for (int k = 0; k < 4; k++) best[k] = s[k] / n; last = now; }      // stop before a bright neighbour leaks in
            float* o = &r[(size_t(y) * size_t(w) + size_t(x)) * 4]; for (int k = 0; k < 4; k++) o[k] = best[k];
        }
        #pragma omp parallel for
        for (size_t i = 0; i < c.p.size(); i++) { float d = r[i * 4 + 3]; V k = d > 0 ? V{r[i * 4], r[i * 4 + 1], r[i * 4 + 2]} * (1 / d) : V{}; float l = std::pow(std::log1p(d / mean * gain) / std::log1p(span), curve); float u = float(i % size_t(w)) / h - .5f * w / h, v = float(i / size_t(w)) / h - .5f; k = mix(k, WHITE, white * sm(.85f, 1.5f, l)); c.p[i] = k * (l * 1.9f) + mix(NIGHT * .18f, sky, std::exp(-(u * u * 1.1f + v * v * 3) * 2.2f)); }
    }
};
// Runs many points at once, each with its own thread and start.
template <class F> static void follow(Tally& t, double total, F step) {
    int n = 256; long each = long(total / n);
    #pragma omp parallel for schedule(dynamic, 1)
    for (int k = 0; k < n; k++) { Rng r(uint64_t(k) * 7 + 3); step(t, omp_get_thread_num(), each, r); }
}
