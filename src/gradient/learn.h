// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Two small neural networks, trained from nothing each time the pictures are drawn.
#pragma once
#include "base.h"
#include <cmath>

// A plain network of full layers. bend 0: sine units; bend 1: smooth rectifiers. The caller reads its last layer.
struct Net {
    std::vector<int> n; std::vector<float> w; int bend;
    Net(std::vector<int> sizes, int kind, uint64_t seed, float scale) : n(std::move(sizes)), bend(kind) {
        Rng r(seed); for (size_t k = 0; k + 1 < n.size(); k++) { float s = scale / std::sqrt(float(n[k])); for (int i = 0; i < n[k] * n[k + 1]; i++) w.push_back(gauss(r) * s); for (int i = 0; i < n[k + 1]; i++) w.push_back(kind ? 0.f : gauss(r) * .6f); }
    }
    float f(float x) const { return bend ? (x > 0 ? x : .08f * x) : std::sin(1.6f * x); }
    float df(float x) const { return bend ? (x > 0 ? 1.f : .08f) : 1.6f * std::cos(1.6f * x); }
    // Values before and after each bend; a[0] is the input.
    void run(const float* q, const float* x, std::vector<std::vector<float>>& a, std::vector<std::vector<float>>& z) const {
        a.resize(n.size()); z.resize(n.size()); a[0].assign(x, x + n[0]);
        for (size_t k = 0; k + 1 < n.size(); k++) {
            int I = n[k], O = n[k + 1]; const float* b = q + I * O; z[k + 1].assign(b, b + O);
            for (int i = 0; i < I; i++) { float v = a[k][size_t(i)]; for (int o = 0; o < O; o++) z[k + 1][size_t(o)] += v * q[i * O + o]; }
            a[k + 1] = z[k + 1]; if (k + 2 < n.size()) for (float& v : a[k + 1]) v = f(v); q = b + O;
        }
    }
    // Send the error e at the last layer back through the net and add the slope of every weight to g.
    void back(const float* q0, const std::vector<std::vector<float>>& a, const std::vector<std::vector<float>>& z, std::vector<float> e, float* g) const {
        std::vector<int> at{0}; for (size_t k = 0; k + 1 < n.size(); k++) at.push_back(at.back() + (n[k] + 1) * n[k + 1]);
        for (size_t k = n.size() - 1; k-- > 0;) {
            int I = n[k], O = n[k + 1]; const float* q = q0 + at[k]; float* h = g + at[k];
            for (int i = 0; i < I; i++) for (int o = 0; o < O; o++) h[i * O + o] += a[k][size_t(i)] * e[size_t(o)];
            for (int o = 0; o < O; o++) h[I * O + o] += e[size_t(o)];
            if (!k) break;
            std::vector<float> d(static_cast<size_t>(I)); for (int i = 0; i < I; i++) { float s = 0; for (int o = 0; o < O; o++) s += q[i * O + o] * e[size_t(o)]; d[size_t(i)] = s * df(z[k][size_t(i)]); }
            e = d;
        }
    }
};
struct Adam { std::vector<float> m, v; int t = 0;
    void step(std::vector<float>& w, const std::vector<float>& g, float rate) { if (m.empty()) { m.assign(w.size(), 0); v = m; } t++; float a = 1 - std::pow(.9f, float(t)), b = 1 - std::pow(.999f, float(t));
        for (size_t i = 0; i < w.size(); i++) { m[i] = .9f * m[i] + .1f * g[i]; v[i] = .999f * v[i] + .001f * g[i] * g[i]; w[i] -= rate * m[i] / a / (std::sqrt(v[i] / b) + 1e-8f); } } };

// The puzzle of the first net: tell two spirals apart.
struct Spirals {
    std::vector<V> pts; std::vector<float> lab; Net net{{2, 14, 14, 1}, 0, 11, 1.7f}; std::vector<std::vector<float>> path; std::vector<float> A, B; const int D = 2 * 14 + 14 + 14 * 14 + 14 + 15;
    float loss(const float* w, float* g = nullptr) const {
        double s = 0; std::vector<std::vector<float>> a, z; float k = 1.f / pts.size();
        for (size_t i = 0; i < pts.size(); i++) { float x[2] = {pts[i].x, pts[i].z}; net.run(w, x, a, z); float o = z.back()[0]; s += std::max(o, 0.f) - o * lab[i] + std::log1p(std::exp(-std::fabs(o))); if (g) net.back(w, a, z, {(1 / (1 + std::exp(-o)) - lab[i]) * k}, g); }
        return float(s * k);
    }
    float slope(const float* w, float& u, float& v) const { std::vector<float> g(size_t(D), 0); float l = loss(w, g.data()); u = v = 0; for (int i = 0; i < D; i++) { u += g[size_t(i)] * A[size_t(i)]; v += g[size_t(i)] * B[size_t(i)]; } return l; }
    std::vector<float> at(float a, float b) const { std::vector<float> q = net.w; for (int i = 0; i < D; i++) q[size_t(i)] += a * A[size_t(i)] + b * B[size_t(i)]; return q; }
    Spirals() {
        Rng r(4); for (int i = 0; i < 160; i++) { float t = std::sqrt(mixf(.03f, 1, r.f())) * 10.05f, s = i & 1 ? 1.f : -1.f; pts.push_back({s * t * std::cos(t) / 10 + gauss(r) * .012f, 0, s * t * std::sin(t) / 10 + gauss(r) * .012f}); lab.push_back(i & 1 ? 1.f : 0.f); }
        Adam o; for (int i = 0; i < 5000; i++) { if (i % 10 == 0) path.push_back(net.w); std::vector<float> g(size_t(D), 0); loss(net.w.data(), g.data()); o.step(net.w, g, i < 3500 ? .006f : .0015f); }
        // two directions through weight space, each layer scaled like the layer itself
        for (std::vector<float>* d : {&A, &B}) { d->resize(size_t(D)); size_t i = 0; for (int k : {42, 210, 15}) { float a = 0, b = 0; for (int j = 0; j < k; j++) { float& q = (*d)[i + size_t(j)]; q = gauss(r); a += q * q; b += net.w[i + size_t(j)] * net.w[i + size_t(j)]; } for (int j = 0; j < k; j++) (*d)[i + size_t(j)] *= std::sqrt(b / a); i += size_t(k); } }
        float ab = 0, aa = 0; for (int i = 0; i < D; i++) { ab += A[size_t(i)] * B[size_t(i)]; aa += A[size_t(i)] * A[size_t(i)]; } for (int i = 0; i < D; i++) B[size_t(i)] -= A[size_t(i)] * ab / aa;
        std::fprintf(stderr, "spirals: loss %.6f\n", loss(net.w.data()));
    }
};
// The puzzle of the second net: read ten digits, drawn in 8 x 8 dots, moved about and covered in noise.
struct Digits {
    Net net{{64, 36, 24, 10}, 1, 21, 1.4f};
    static void draw(int d, Rng& r, float* x, float noise = .16f) {
        static const char* F[10] = {"01110100011001110101110011000101110", "00100011000010000100001000010001110", "01110100010000100010001000100011111", "11111000100010000010000011000101110", "00010001100101010010111110001000010", "11111100001111000001000011000101110", "00110010001000011110100011000101110", "11111000010001000100010000100001000", "01110100011000101110100011000101110", "01110100011000101111000010001001100"};
        float dx = r.f() * 1.8f - .4f + .8f, dy = r.f() * .9f + .05f, k = mixf(.75f, 1, r.f()), sl = (r.f() - .5f) * .35f;
        for (int j = 0; j < 8; j++) for (int i = 0; i < 8; i++) { float u = i - dx + sl * (j - 3.5f), v = j - dy; int a = int(std::floor(u)), b = int(std::floor(v)); float s = 0; for (int q = 0; q < 4; q++) { int c = a + (q & 1), e = b + (q >> 1); if (c >= 0 && c < 5 && e >= 0 && e < 7 && F[d][e * 5 + c] == '1') s += ((q & 1) ? u - a : 1 - u + a) * ((q >> 1) ? v - b : 1 - v + b); } x[j * 8 + i] = k * s + gauss(r) * noise; }
    }
    Digits() {
        Rng r(8); Adam o; float x[64]; std::vector<std::vector<float>> a, z; int right = 0;
        for (int s = 0; s < 1500; s++) { std::vector<float> g(net.w.size(), 0); for (int i = 0; i < 40; i++) { int d = int(r.f() * 10) % 10; draw(d, r, x); net.run(net.w.data(), x, a, z); auto e = z.back(); float m = *std::max_element(e.begin(), e.end()), t = 0; if (s >= 1450 && e[size_t(d)] == m) right++; for (float& q : e) { q = std::exp(q - m); t += q; } for (float& q : e) q /= t * 40; e[size_t(d)] -= 1 / 40.f; net.back(net.w.data(), a, z, e, g.data()); } o.step(net.w, g, s < 1100 ? .004f : .001f); }
        std::fprintf(stderr, "digits: %.1f %% right\n", right / 20.f);
    }
};
