// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// The six views. Heights, lines, dots and colours all come from the numbers of the two trained nets.
#pragma once
static const V PINK = vivid(mix(stock::RED, stock::MAGENTA, .25f), 1.75f), GOLD = vivid(mix(stock::ORANGE, stock::YELLOW, .45f), 1.7f), SKY = vivid(mix(stock::CYAN, stock::BLUE, .45f), 2.1f), BLUE = vivid(stock::BLUE, 1.5f), TEAL = vivid(stock::CYAN, 1.8f), LEAF = vivid(stock::GREEN, 1.5f), VIOLET = vivid(mix(stock::BLUE, stock::MAGENTA, .55f), 2.9f), WHITE = vivid(stock::FOREGROUND, 1), NIGHT = stock::BACKGROUND;
struct Field {                                     // a square of heights over x and z from -1 to 1
    int n; std::vector<float> h;
    float at(float x, float z) const {               // smooth to the second derivative, so no facets show in the light
        float u = sat(x * .5f + .5f) * (n - 1), v = sat(z * .5f + .5f) * (n - 1); int i = int(u), j = int(v); u -= i; v -= j; float a[4], b[4]; auto w = [](float t, float* q) { q[0] = (1 - t) * (1 - t) * (1 - t) / 6; q[1] = (3 * t * t * t - 6 * t * t + 4) / 6; q[2] = (-3 * t * t * t + 3 * t * t + 3 * t + 1) / 6; q[3] = t * t * t / 6; }; w(u, a); w(v, b);
        float s = 0; for (int q = 0; q < 4; q++) { const float* r = &h[size_t(std::clamp(j + q - 1, 0, n - 1)) * size_t(n)]; float t = 0; for (int p = 0; p < 4; p++) t += a[p] * r[std::clamp(i + p - 1, 0, n - 1)]; s += b[q] * t; } return s;
    }
    V up(float x, float z, float e = .0025f) const { return norm({at(x - e, z) - at(x + e, z), 2 * e, at(x, z - e) - at(x, z + e)}); }
};
static const float SPAN = .95f;
static Field landscape(const Spirals& s, int n = 480) {
    Field f{n, std::vector<float>(size_t(n) * size_t(n))};
    #pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) f.h[size_t(j) * size_t(n) + size_t(i)] = s.loss(s.at((2.f * i / (n - 1) - 1) * SPAN, (2.f * j / (n - 1) - 1) * SPAN).data());
    for (float& v : f.h) v += .045f * (std::log10(v + 1e-5f) + 5);   // a little of the logarithm, so the lowest valley has a floor to roll to
    auto q = f.h; std::sort(q.begin(), q.end()); float lo = q[0], hi = std::log1p((q[size_t(q.size() * .985f)] - lo) * 2.2f);
    for (float& v : f.h) { v = std::log1p((v - lo) * 2.2f) / hi; if (v > .8f) v = .8f + .25f * std::tanh((v - .8f) / .25f); v *= .62f; } return f;
}
static V hues(float y) { V c = mix(SKY, VIOLET, sm(.02f, .18f, y)); c = mix(c, PINK, sm(.17f, .36f, y)); return mix(c, GOLD, sm(.40f, .64f, y)); }
// Walk along each ray until it dips under the surface.
static void terrain(Canvas& c, const Cam& cam, const Field& f, int spp, const std::function<V(V, V, float, float)>& paint, float x0, float x1, float z0, float z1, V fog, float f0, float f1) {
    #pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < c.h; j++) for (int i = 0; i < c.w; i++) {
        Rng r(uint64_t(j) * uint64_t(c.w) + uint64_t(i) + 1); V s; float nearest = 1e9f;
        for (int k = 0; k < spp; k++) {
            V d = norm(cam.z * cam.f + cam.x * ((i + r.f() - c.w * .5f) / c.h) + cam.y * ((c.h * .5f - j - r.f()) / c.h)), fp = cam.o + d * (cam.focus / dot(d, cam.z)); float an = 6.2831853f * r.f(), q = cam.lens * std::sqrt(r.f()); V o = cam.o + cam.x * (std::cos(an) * q) + cam.y * (std::sin(an) * q); d = norm(fp - o);
            float a = .01f, b = 9; auto cut = [&](float p, float v, float lo, float hi) { if (std::fabs(v) < 1e-6f) { if (p < lo || p > hi) b = -1; return; } float t = (lo - p) / v, u = (hi - p) / v; a = std::max(a, std::min(t, u)); b = std::min(b, std::max(t, u)); }; cut(o.x, d.x, x0, x1); cut(o.z, d.z, z0, z1);
            V back = mix(fog, NIGHT * .16f, sm(-.12f, .45f, d.y)); if (b <= a) { s = s + back; continue; } float t = a, prev = a; V p = o + d * t; if (p.y < f.at(p.x, p.z)) { s = s + back; continue; } bool hit = false;
            for (int n = 0; n < 900 && t < b; n++) { p = o + d * t; float g = p.y - f.at(p.x, p.z); if (g < 0) { for (int m = 0; m < 10; m++) { float h = (prev + t) * .5f; p = o + d * h; (p.y < f.at(p.x, p.z) ? t : prev) = h; } p = o + d * t; hit = true; break; } prev = t; t += std::max(.0009f + t * .0004f, g * .30f); }
            if (!hit) { s = s + back; continue; } V n = f.up(p.x, p.z); float ao = 0, y = f.at(p.x, p.z); for (int m = 1; m <= 5; m++) { float e = .022f * m; ao += std::max(0.f, (f.at(p.x + e, p.z) + f.at(p.x - e, p.z) + f.at(p.x, p.z + e) + f.at(p.x, p.z - e)) * .25f - y) / e; } ao = std::exp(-ao * .8f); if (dot(n, d) > 0) n = norm(n - d * (dot(n, d) + .01f));
            float z = dot(p - cam.o, cam.z); nearest = std::min(nearest, z); V light = paint(p, n, ao, t / (cam.f * 1080)); float rim = std::pow(1 - sat(-dot(n, d)), 3.f); s = s + mix(light + BLUE * (.09f * rim * ao), back, sm(f0, f1, t));
        }
        c.p[size_t(j) * size_t(c.w) + size_t(i)] = s * (1.f / spp); c.depth[size_t(j) * size_t(c.w) + size_t(i)] = nearest;
    }
}
static float contour(float y, float step, V n, float px, float width) { float v = y / step, f = std::fabs(v - std::floor(v + .5f)) * step, g = std::sqrt(std::max(0.f, 1 - n.y * n.y)) / std::max(n.y, .05f), d = f / std::max(g, .03f) * std::max(n.y, .2f); return std::exp(-d * d / (width * width * px * px + 1e-12f)); }
static V lined(V p, V n, float ao, float px) { V c = hues(p.y); static const V sun = norm({-.7f, .55f, -.2f}); return c * ((.016f + .10f * sat(dot(n, sun))) * ao) + c * ((contour(p.y + .006f, .0125f, n, px, .62f) * .55f + contour(p.y + .006f, .0625f, n, px, 1.f) * 1.7f) * (.35f + .65f * ao)); }
// Let go of a ball on the surface and note its way down.
static std::vector<V> roll(const Field& f, float x, float z, int steps, float rate, float drag = .86f) { std::vector<V> p; float vx = 0, vz = 0; for (int i = 0; i < steps; i++) { p.push_back({x, f.at(x, z), z}); V n = f.up(x, z); vx = vx * drag + rate * n.x; vz = vz * drag + rate * n.z; x = std::clamp(x + vx, -.99f, .99f); z = std::clamp(z + vz, -.99f, .99f); } return p; }

// 1: how wrong the net is, over a flat cut through all its weights. Ten balls roll to the lowest valley.
static void gradient(Canvas& c, int spp, float& expo, float& bloom) {
    Spirals s; Field f = landscape(s); Cam cam({-.42f, 1.02f, -.93f}, {.03f, .20f, .13f}, .86f, -.04f); cam.focus = 1.3f; cam.lens = .004f;
    terrain(c, cam, f, spp, lined, -.985f, .985f, -.985f, .985f, NIGHT * .45f, 1.9f, 3.4f);
    for (int k = 0; k < 16; k++) { float a = k * 6.2831853f / 16 + .1f; auto p = roll(f, .54f * std::cos(a), .54f * std::sin(a), 1400, .00042f); size_t end = p.size(); while (end > 2 && len(p[end - 1] - p.back()) < .004f) end--; for (size_t i = 1; i < end; i++) c.line3(cam, p[i - 1] + V{0, .004f, 0}, p[i] + V{0, .004f, 0}, .0011f, mix(GOLD, WHITE, .55f), len(p[i] - p[i - 1]) * 22000 * (.35f + .65f * i / end), true); c.soft3(cam, p.front() + V{0, .006f, 0}, .0042f, mix(GOLD, WHITE, .5f), 450, true); }
    c.pour(); expo = 1.5f; bloom = .22f;
}
// 2: the net that reads digits, with a 3 going in on the left. Each line is one weight times the signal in it.
static void network(Canvas& c, int spp, float& expo, float& bloom) {
    Digits d; std::vector<std::vector<float>> a, z; float x[64]; Rng q(40); Digits::draw(3, q, x, .07f); d.net.run(d.net.w.data(), x, a, z); Cam cam({-2.0f, 1.35f, -5.9f}, {-.42f, -.02f, 0}, 1.52f, .02f); cam.lens = .055f; cam.focus = 5.7f;
    auto at = [&](int l, int i) { if (l == 0) return V{-3.05f, (3.5f - i / 8) * .30f, (i % 8 - 3.5f) * .30f}; if (l == 1) return V{-1.0f, (2.5f - i / 6) * .46f, (i % 6 - 2.5f) * .46f}; if (l == 2) return V{1.0f, (1.5f - i / 6) * .58f, (i % 6 - 2.5f) * .52f}; return V{2.75f, (4.5f - i) * .285f, 0}; };
    int from = 0; const float K = c.h / 1080.f;
    for (int l = 0; l < 3; l++) { int I = d.net.n[size_t(l)], O = d.net.n[size_t(l + 1)]; float big = 1e-6f; for (int i = 0; i < I; i++) for (int o = 0; o < O; o++) big = std::max(big, std::fabs(a[size_t(l)][size_t(i)] * d.net.w[size_t(from + i * O + o)]));
        #pragma omp parallel for schedule(dynamic, 1)
        for (int i = 0; i < I; i++) { for (int o = 0; o < O; o++) { float v = a[size_t(l)][size_t(i)] * d.net.w[size_t(from + i * O + o)] / big, m = std::pow(std::fabs(v), 1.15f); if (m < .004f) continue; V p = at(l, i), t = at(l + 1, o), col = v > 0 ? mix(SKY, WHITE, .35f * m) : mix(PINK, GOLD, .25f); float all = (.010f + .30f * m) * 2340; const int S = 40;
            for (int k = 0; k < S; k++) { auto on = [&](float u) { return V{mixf(p.x, t.x, u), mixf(p.y, t.y, sm(0, 1, u)), mixf(p.z, t.z, sm(0, 1, u))}; }; float u = (k + .5f) / S; c.line3(cam, on(float(k) / S), on(float(k + 1) / S), .0016f + .0055f * m, col, all / S * (.7f + .6f * u)); } } }
        from += (I + 1) * O; }
    for (int l = 0; l < 4; l++) { float big = 1e-6f; for (float v : a[size_t(l)]) big = std::max(big, v); 
        #pragma omp parallel for schedule(dynamic, 1)
        for (int i = 0; i < d.net.n[size_t(l)]; i++) { Rng r(uint64_t(l * 1000 + i + 90007)); float v = sat(a[size_t(l)][size_t(i)] / big); if (l == 3) v = std::pow(v, 3.f); V p = at(l, i), col = l == 0 ? mix(VIOLET, WHITE, v * .85f) : l == 3 ? mix(GOLD, WHITE, .35f * v) : mix(BLUE, mix(GOLD, WHITE, .3f), sm(.2f, .8f, v)); int n = int(6500 * K * K * spp); float R = l == 0 ? .105f : l == 3 ? .085f : .075f;
            for (int k = 0; k < n; k++) { V u; if (l == 0) u = V{(r.f() - .5f) * .03f, (r.f() * 2 - 1) * R, (r.f() * 2 - 1) * R}; else { do u = {r.f() * 2 - 1, r.f() * 2 - 1, r.f() * 2 - 1}; while (dot(u, u) > 1); u = norm(u) * R; } c.dot3(cam, p + u, .001f, col, (.012f + .34f * v * v) * (l == 3 ? 1.5f : 1) / (K * K) * 4 / spp, r); } } }
    #pragma omp parallel for
    for (size_t i = 0; i < c.p.size(); i++) c.p[i] = c.p[i] + mix(NIGHT * .10f, mix(NIGHT, BLUE, .10f) * .34f, std::exp(-std::pow((float(i / size_t(c.w)) / c.h - .5f) * 2.4f, 2.f)));
    c.pour(); expo = 1.25f; bloom = .30f;
}
// 3: thousands of digits as the net sees them. It was never told where to put them; it sorted them into ten clouds.
static void embedding(Canvas& c, int spp, float& expo, float& bloom) {
    Digits d; const int N = 26000; std::vector<std::vector<float>> all(N); std::vector<int> lab(N); 
    #pragma omp parallel for
    for (int i = 0; i < N; i++) { Rng r(uint64_t(i) * 3 + 5); float x[64]; std::vector<std::vector<float>> a, z; lab[size_t(i)] = i % 10; Digits::draw(i % 10, r, x, mixf(.10f, .30f, r.f())); d.net.run(d.net.w.data(), x, a, z); auto v = z.back(); float t = 0, m = *std::max_element(v.begin(), v.end()); for (float& q : v) { q = std::exp((q - m) * .30f); t += q; } for (float& q : v) q /= t; all[size_t(i)] = v; }
    // ten corners on a ball, one for each digit; the surer the net is, the closer a dot sits to its corner
    std::vector<V> p(N), mid(10); for (int i = 0; i < N; i++) { V s; for (int k = 0; k < 10; k++) { float y = 1 - (k + .5f) / 5, g = std::sqrt(1 - y * y), an = 2.39996f * k + .5f; s = s + V{1.45f * g * std::cos(an), .95f * y, 1.45f * g * std::sin(an)} * all[size_t(i)][size_t(k)]; } Rng r(uint64_t(i) + 77); p[size_t(i)] = s * 1.75f + V{gauss(r), gauss(r), gauss(r)} * .035f; mid[size_t(lab[size_t(i)])] = mid[size_t(lab[size_t(i)])] + p[size_t(i)] * (10.f / N); }
    const V col[10] = {SKY, GOLD, PINK, TEAL, VIOLET, LEAF, BLUE, mix(PINK, GOLD, .5f), mix(VIOLET, PINK, .5f), mix(SKY, WHITE, .5f)}; Cam cam({-2.6f, 1.5f, -4.3f}, {.12f, .0f, 0}, 1.30f, .08f); cam.lens = .10f; cam.focus = 4.4f; (void)spp;
    #pragma omp parallel for schedule(dynamic, 64)
    for (int i = 0; i < N; i++) { Rng r(uint64_t(i) + 99); int l = lab[size_t(i)]; float w = std::pow(r.f(), 3.f), e = (.05f + .9f * w) * 19; c.soft3(cam, p[size_t(i)], .0032f + .006f * w, mix(col[l], WHITE, .15f + .3f * w), e);
        if (i < 5200) for (int k = 0; k < 12; k++) { V q = mid[size_t(l)], d = p[size_t(i)] - q; c.line3(cam, q + d * (k / 12.f), q + d * ((k + 1) / 12.f), .0010f, col[l], .8f / 12 * (1 - .05f * k)); } }
    #pragma omp parallel for
    for (size_t i = 0; i < c.p.size(); i++) c.p[i] = c.p[i] + mix(NIGHT, VIOLET, .06f) * .16f;
    c.pour(); expo = 1.2f; bloom = .28f;
}
// 4: what the first net believes about every point of the plane: one spiral is a hill, the other a trench.
static void boundary(Canvas& c, int spp, float& expo, float& bloom) {
    Spirals s; const int n = 900; Field f{n, std::vector<float>(size_t(n) * size_t(n))};
    #pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < n; j++) { std::vector<std::vector<float>> a, z; for (int i = 0; i < n; i++) { float x[2] = {(2.f * i / (n - 1) - 1) * 1.12f, (2.f * j / (n - 1) - 1) * 1.12f}; s.net.run(s.net.w.data(), x, a, z); f.h[size_t(j) * size_t(n) + size_t(i)] = .115f * std::tanh(z.back()[0] * .22f); } }
    Cam cam({-.50f, .92f, -1.22f}, {.02f, -.03f, -.06f}, 1.10f, .03f); cam.lens = .005f; cam.focus = 1.45f; static const V sun = norm({-.6f, .5f, .25f});
    terrain(c, cam, f, spp, [](V p, V m, float ao, float px) { float q = sm(-.09f, .09f, p.y); V k = mix(SKY, PINK, sm(.38f, .62f, q)); float d = sat(dot(m, sun)); return k * ((.03f + .20f * d) * ao) + mix(k, WHITE, .1f) * (contour(p.y + .0001f, .0115f, m, px, .7f) * .42f) + mix(GOLD, WHITE, .4f) * (contour(sat(std::fabs(p.y) * 6) * 1.f, 2.f, {m.x, m.y, m.z}, px, 3.2f) * 2.2f); }, -.985f, .985f, -.985f, .985f, NIGHT * .45f, 2.0f, 3.6f);
    const float K = c.h / 1080.f;
    #pragma omp parallel for schedule(dynamic, 1)
    for (int i = 0; i < int(s.pts.size()); i++) { Rng r(uint64_t(i) + 5); V p{s.pts[size_t(i)].x / 1.12f, 0, s.pts[size_t(i)].z / 1.12f}; float y = f.at(p.x, p.z); V k = s.lab[size_t(i)] > .5f ? mix(PINK, WHITE, .55f) : mix(SKY, WHITE, .55f); int m = int(24000 * K * K); for (int q = 0; q < m; q++) { V u; do u = {r.f() * 2 - 1, r.f() * 2 - 1, r.f() * 2 - 1}; while (dot(u, u) > 1); c.dot3(cam, V{p.x, y + .035f, p.z} + u * .0085f, .0006f, k, .055f / (K * K), r, true); if (q % 5 == 0) c.dot3(cam, V{p.x, y + .035f * r.f(), p.z}, .0006f, k, .03f / (K * K), r, true); } }
    c.pour(); expo = 1.5f; bloom = .22f;
}
// 5: the same cut through the loss, drawn again every few steps while the net learns. Time runs toward us.
static void epochs(Canvas& c, int spp, float& expo, float& bloom) {
    Spirals s; const int T = 92, N = 1100; std::vector<std::vector<float>> h(T, std::vector<float>(N)); 
    #pragma omp parallel for schedule(dynamic, 1)
    for (int t = 0; t < T; t++) { size_t at = size_t(std::pow(t / float(T - 1), 1.7f) * (s.path.size() - 1)); for (int i = 0; i < N; i++) { float a = (2.f * i / (N - 1) - 1) * 1.05f; std::vector<float> q = s.path[at]; for (int k = 0; k < s.D; k++) q[size_t(k)] += a * s.A[size_t(k)]; h[size_t(t)][size_t(i)] = s.loss(q.data()); } }
    std::vector<float> all; for (auto& v : h) all.insert(all.end(), v.begin(), v.end()); std::sort(all.begin(), all.end()); float hi = all[size_t(all.size() * .97f)]; int S = 3, w = c.w, H = c.h; Cam cam({-.35f, 1.55f, -2.55f}, {.0f, .10f, .28f}, 1.10f, .03f);
    // back to front; each curve hides what lies behind it
    std::vector<V> img(size_t(w) * size_t(H) * 1); std::vector<float> top1(static_cast<size_t>(w)); (void)S; (void)spp;
    for (int y = 0; y < H; y++) for (int x = 0; x < w; x++) img[size_t(y) * size_t(w) + size_t(x)] = mix(NIGHT * .12f, mix(NIGHT, VIOLET, .15f) * .40f, std::exp(-std::pow((float(y) / H - .20f) * 4.5f, 2.f)));
    for (int t = 0; t < T; t++) {
        float z = 2.0f - 3.05f * t / (T - 1), q = t / float(T - 1); std::vector<float> Y(size_t(w), 1e9f), L(size_t(w), 0), E(size_t(w), 0); std::vector<V> pt; for (int i = 0; i < N; i++) { float a = 2.f * i / (N - 1) - 1, v = std::min(1.35f, std::pow(h[size_t(t)][size_t(i)] / hi, .75f)); float x = a * 1.75f; V d = V{x, v * .62f * sm(1.f, .80f, std::fabs(a)) , z} - cam.o; float k = cam.f * H / dot(d, cam.z); pt.push_back({w * .5f + dot(d, cam.x) * k, H * .5f - dot(d, cam.y) * k, v}); }
        for (int i = 0; i + 1 < N; i++) { V a = pt[size_t(i)], b = pt[size_t(i + 1)]; for (int x = std::max(0, int(std::ceil(a.x - .5f))); x < w && x + .5f < b.x; x++) { float u = (x + .5f - a.x) / (b.x - a.x); Y[size_t(x)] = mixf(a.y, b.y, u); L[size_t(x)] = mixf(a.z, b.z, u); E[size_t(x)] = (b.y - a.y) / (b.x - a.x); } }
        float px = H / 1080.f * mixf(.75f, 1.55f, q);
        #pragma omp parallel for
        for (int x = 0; x < w; x++) { float y0 = Y[size_t(x)]; if (y0 > 1e8f) continue; float v = L[size_t(x)], sl = std::sqrt(1 + E[size_t(x)] * E[size_t(x)]); V k = mix(mix(GOLD, PINK, sm(.0f, .42f, q)), mix(VIOLET, SKY, sm(.60f, 1.f, q)), sm(.38f, .68f, q)); float edge = sm(1.f, .78f, std::fabs(2.f * x / w - 1) * .95f); float bright = (.20f + 1.6f * std::pow(sat(v), .8f)) * mixf(.65f, 1.25f, q) * edge;
            for (int y = std::max(0, int(y0 - 14 * px * sl)); y < H; y++) { float d = (y + .5f - y0) / sl, a = std::exp(-d * d / (px * px * 1.1f)), under = sat((y + .5f - y0) + .5f); V& o = img[size_t(y) * size_t(w) + size_t(x)]; V fill = k * (.055f * std::exp(-std::max(d, 0.f) / (26 * px)) * edge) + NIGHT * .07f; o = mix(o, fill, under); o = o + mix(k, WHITE, .25f * a) * (a * bright); if (y > y0 + 400 * px * sl) { for (int m = y + 1; m < H; m++) img[size_t(m) * size_t(w) + size_t(x)] = NIGHT * .07f; break; } } }
    }
    c.p = img; expo = 1.45f; bloom = .26f;
}
// 6: thousands of balls let go at once, seen from above. Their ways join like brooks into rivers, and every river ends in a valley.
static void descent(Canvas& c, int spp, float& expo, float& bloom) {
    Spirals s; Field f = landscape(s); Cam cam({.10f, 2.02f, -.80f}, {.02f, .0f, .05f}, 1.32f, .10f); cam.lens = .012f;
    terrain(c, cam, f, std::max(4, spp / 3), [](V p, V n, float ao, float px) { V k = hues(p.y); return k * (.030f * ao * (.4f + sat(dot(n, norm({-.5f, .6f, .4f}))))) + k * (contour(p.y + .015f, .031f, n, px, .6f) * .05f); }, -.985f, .985f, -.985f, .985f, NIGHT * .3f, 5, 9);
    #pragma omp parallel for schedule(dynamic, 8)
    for (int k = 0; k < 7000; k++) { Rng r(uint64_t(k) + 3); float x = r.f() * 1.94f - .97f, z = r.f() * 1.94f - .97f; auto p = roll(f, x, z, 1500, .00030f, .80f); size_t end = p.size(); while (end > 2 && len(p[end - 1] - p.back()) < .003f) end--; float run = 0; for (size_t i = 1; i < end; i++) { float g = len(p[i] - p[i - 1]); run += g; V k1 = mix(hues(p[i].y), WHITE, .12f + .25f * sm(.2f, 1.2f, run)); c.line3(cam, p[i - 1] + V{0, .003f, 0}, p[i] + V{0, .003f, 0}, .0007f, k1, g * 2600 * (.06f + .20f * sm(0, .8f, run)), true); } }
    c.pour(); expo = 1.35f; bloom = .25f;
}
