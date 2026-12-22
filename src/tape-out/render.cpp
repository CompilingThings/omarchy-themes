// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Tape-out: six views inside a computer chip. Usage: render out.png scene width samples
#include "core.h"
#include "palette.h"
#include "scenes.h"

static V sky(const Look& k, V d) {
    V c = mix(k.low, k.high, sm(-.2f, 1, d.y));
    for (const Lamp& l : k.lamps) {
        V n = norm(l.dir); float q = dot(d, n); if (q < .05f) continue;
        V x = norm(cross(l.up, n)), y = cross(n, x); float a = std::fabs(dot(d, x) / q / l.w), b = std::fabs(dot(d, y) / q / l.h);
        c = c + l.col * (sm(1, .55f, a) * sm(1, .55f, b));
    }
    return c;
}
static V glowOf(const Mat& m, V p) {
    if (m.axis < 0) return m.glow;
    float v = p[m.axis], q = (v - m.from) / (m.to - m.from);          // a pulse: bright head, long tail
    q = 1 - q; return m.glow * (std::exp(-std::max(q, 0.f) * m.tail) * sm(-.004f, .01f, q) + .012f);
}
struct Seen { V n; float z = 0, zz = 0; };                     // what the first hit looks like, for the noise filter
static V path(const World& w, const Look& k, V o, V d, Rng& r, Seen& e) {
    V th{1, 1, 1}, c; float first = 1e8f;
    for (int b = 0; b < 6; b++) {
        float t; int id = w.trace(o, d, t);
        if (b == 0) { first = t; float z = std::log(std::min(t, 1e4f)); e.z += z; e.zz += z * z; if (id >= 0) e.n = e.n + World::normal(w.s[size_t(id)], o + d * t); }
        if (id < 0) { c = c + th * (b || !k.far ? sky(k, d) : k.fog); break; }
        const Shape& s = w.s[size_t(id)]; const Mat& m = s.m; V p = o + d * t, g = glowOf(m, p);
        if (b) g = g * std::min(1.f, k.cap / (top(g) + 1e-5f));
        c = c + th * g; V n = World::normal(s, p); float nd = dot(n, d);
        if (nd > -.02f) { n = norm(n - d * (nd + .02f)); nd = dot(n, d); }
        float fr = std::pow(1 - sat(-nd), 5.f);
        bool shine = r.f() < std::max(m.metal, m.metal > .5f ? 0.f : .04f + .75f * fr);
        V u; do u = {r.f() * 2 - 1, r.f() * 2 - 1, r.f() * 2 - 1}; while (dot(u, u) > 1);
        if (shine) { V f = d - n * (2 * nd); d = norm(f + u * (m.rough * m.rough * 1.9f)); if (dot(d, n) <= .001f) d = norm(f + n * .02f); if (m.metal > .5f) th = th * mix(m.col, {1, 1, 1}, fr); }
        else { d = norm(n + norm(u) * .999f); th = th * m.col; }
        o = p + n * (.0006f + t * 2e-5f);
        if (b > 1) { float q = std::min(top(th), .95f); if (r.f() > q) break; th = th * (1 / q); }
    }
    return k.far ? mix(k.fog, c, std::exp(-std::pow(first / k.reach, k.power))) : c;
}
// Average neighbours that lie on the same surface and differ by no more than their own noise. Edges and reflections stay.
static void clean(std::vector<V>& a, std::vector<float>& var, const std::vector<Seen>& e, int W, int H) {
    static const float K[3] = {.375f, .25f, .0625f}; std::vector<V> b(a.size()); std::vector<float> vb(var.size());
    for (int step : {1, 2, 4, 8}) {
        #pragma omp parallel for schedule(dynamic, 8)
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            size_t p = size_t(y) * W + x; float near = 0, ws = 0, vs = 0, total = 0; V c;
            float trust = len(e[p].n) > .985f && e[p].zz - e[p].z * e[p].z < 4e-4f ? 7.f : .8f;      // little trust where a pixel sees several surfaces
            for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) { float k = K[std::abs(i)] * K[std::abs(j)]; near += k * var[size_t(std::clamp(y + j, 0, H - 1)) * W + std::clamp(x + i, 0, W - 1)]; }
            for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) {
                int u = x + i * step, v = y + j * step; if (u < 0 || v < 0 || u >= W || v >= H) continue; size_t q = size_t(v) * W + u;
                V d = a[p] - a[q], n = e[p].n - e[q].n; float z = e[p].z - e[q].z;
                float g = K[std::abs(i)] * K[std::abs(j)] * std::exp(-dot(d, d) / (trust * near + 1e-7f) - dot(n, n) * 60 - z * z * 900 / float(step * step));
                c = c + a[q] * g; vs += var[q] * g * g; ws += g;
            }
            total = 1 / ws; b[p] = c * total; vb[p] = vs * total * total;
        }
        a.swap(b); var.swap(vb);
    }
}
static void blur(std::vector<V>& a, int W, int H, float s) {
    int r = int(s * 2.6f) + 1; std::vector<float> k(size_t(r) + 1); float t = 0;
    for (int i = 0; i <= r; i++) { k[size_t(i)] = std::exp(-.5f * float(i * i) / (s * s)); t += i ? 2 * k[size_t(i)] : k[size_t(i)]; }
    std::vector<V> b(a.size());
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V c; for (int i = -r; i <= r; i++) c = c + a[size_t(y) * W + std::clamp(x + i, 0, W - 1)] * (k[size_t(std::abs(i))] / t); b[size_t(y) * W + x] = c; }
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { V c; for (int i = -r; i <= r; i++) c = c + b[size_t(std::clamp(y + i, 0, H - 1)) * W + x] * (k[size_t(std::abs(i))] / t); a[size_t(y) * W + x] = c; }
}
// Wide glows are blurred on a quarter-size copy.
static std::vector<V> glowLayer(const std::vector<V>& a, int W, int H, float s) {
    int q = 4, w = W / q, h = H / q; std::vector<V> b(size_t(w) * h), o(a.size());
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { V c; for (int j = 0; j < q; j++) for (int i = 0; i < q; i++) c = c + a[size_t(y * q + j) * W + x * q + i]; b[size_t(y) * w + x] = c * (1.f / (q * q)); }
    blur(b, w, h, s / q);
    #pragma omp parallel for
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float u = std::clamp((x + .5f) / q - .5f, 0.f, w - 1.001f), v = std::clamp((y + .5f) / q - .5f, 0.f, h - 1.001f); int i = int(u), j = int(v); u -= i; v -= j; auto g = [&](int c, int d) { return b[size_t(d) * w + c]; }; o[size_t(y) * W + x] = mix(mix(g(i, j), g(i + 1, j), u), mix(g(i, j + 1), g(i + 1, j + 1), u), v); }
    return o;
}
int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render out.png scene width samples\n"); return 2; }
    int scene = std::atoi(argv[2]), W = std::atoi(argv[3]), H = W * 9 / 16, spp = std::atoi(argv[4]);
    World w; Look k; compose(scene, w, k); w.build();
    V z = norm(k.at - k.eye), x = norm(cross({std::sin(k.roll), std::cos(k.roll), 0}, z)), y = cross(z, x); std::vector<V> a(size_t(W) * H); std::vector<float> var(a.size()); std::vector<Seen> seen(a.size());
    #pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < H; j++) for (int i = 0; i < W; i++) {
        Rng r(uint64_t(j) * uint64_t(W) + uint64_t(i) + 1); V s, s2; Seen e;
        for (int n = 0; n < spp; n++) {
            float sx = (i + r.f() - W * .5f) / H, sy = (H * .5f - j - r.f()) / H; V d = norm(z * k.zoom + x * sx + y * sy), f = k.eye + d * (k.focus / dot(d, z));
            float an = 6.2831853f * r.f(), q = k.lens * std::sqrt(r.f()); V o = k.eye + x * (std::cos(an) * q) + y * (std::sin(an) * q); V c = path(w, k, o, norm(f - o), r, e);
            c = c * (k.expo * std::min(1.f, 16 / (top(c) + 1e-5f))); s = s + c; s2 = s2 + c * c;
        }
        size_t q = size_t(j) * W + i; float m = 1.f / spp; s = s * m; s2 = s2 * m - s * s; a[q] = s; var[q] = std::max(0.f, s2.x + s2.y + s2.z) * m; seen[q] = {e.n * m, e.z * m, e.zz * m};
    }
    clean(a, var, seen, W, H);
    std::vector<V> soft(a.size()); for (size_t i = 0; i < a.size(); i++) soft[i] = a[i] * std::min(1.f, 12 / (top(a[i]) + 1e-6f));
    std::vector<V> g1 = glowLayer(soft, W, H, H * .006f), g2 = glowLayer(soft, W, H, H * .035f); std::vector<uint8_t> o(a.size() * 3);
    #pragma omp parallel for
    for (int j = 0; j < H; j++) for (int i = 0; i < W; i++) {
        size_t q = size_t(j) * W + i; V c = a[q] * (1 - k.bloom) + g1[q] * (k.bloom * .6f) + g2[q] * (k.bloom * .55f);
        float u = (i + .5f) / W - .5f, v = (j + .5f) / H - .5f; c = c * (1 - .7f * sm(.28f, .85f, std::sqrt(u * u + v * v)));
        c = c * (1 - .45f * sm(.030f, .0f, (j + .5f) / H));               // calm strip behind the bar
        for (int n = 0; n < 3; n++) { float t = c[n]; t = (t * (2.51f * t + .03f)) / (t * (2.43f * t + .59f) + .14f); o[q * 3 + n] = uint8_t(std::pow(sat(t), 1 / 2.2f) * 254 + .5f + h1(i, j, n) * .98f - .49f); }
    }
    png_image im{}; im.version = PNG_IMAGE_VERSION; im.width = png_uint_32(W); im.height = png_uint_32(H); im.format = PNG_FORMAT_RGB;
    if (!png_image_write_to_file(&im, argv[1], 0, o.data(), 0, nullptr)) { std::fprintf(stderr, "%s\n", im.message); return 1; }
}
