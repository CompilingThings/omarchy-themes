// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "maps.h"
using D = double;
static V ember(float a, float s) { V c = mix(CYAN, BLUE, sm(0, .35f, a)); c = mix(c, VIOLET, sm(.3f, .6f, a)); c = mix(c, PINK, sm(.55f, .8f, a)); return mix(c, GOLD, sm(.45f, 1.f, s)); }
// 1: x' = sin(a y) + c cos(a x), y' = sin(b x) + d cos(b y)
static void silk(Canvas& c, D n, float& expo, float& bloom) {
    Tally t(c.w, c.h); const D A = -1.7, B = 1.8, C = -1.9, E = -.4; float s = c.h * .292f; follow(t, n * 9, [&](Tally& o, int id, long m, Rng& r) { D x = r.f(), y = r.f(); for (long i = 0; i < m; i++) { D a = std::sin(A * y) + C * std::cos(A * x), b = std::sin(B * x) + E * std::cos(B * y); float dx = float(a - x), dy = float(b - y); x = a; y = b; if (i < 40) continue; float q = std::sqrt(dx * dx + dy * dy) / 4.2f, an = .5f + .5f * std::sin(std::atan2(dy, dx) + .6f); o.add(id, c.w * .5f + float(x) * s * .985f, c.h * .5f + float(y) * s * 1.12f, ember(an * .75f, q)); } });
    t.show(c, 1.6f, 60, 1.75f, .7f, NIGHT * .35f); expo = 1.05f; bloom = .24f;
}
// A flow in space: step the three speeds a little at a time and draw the path as seen by the camera.
template <class F, class K> static void flow(Canvas& c, D n, const Cam& cam, D dt, F speed, V centre, float size, K colour, float gain, float span, float curve, V sky) {
    Tally t(c.w, c.h); follow(t, n, [&](Tally& o, int id, long m, Rng& r) { D p[3] = {.1 + r.f(), r.f() * .5, 1. + r.f()}, k1[3], k2[3], q[3]; for (long i = -4000; i < m; i++) {
        speed(p, k1); for (int j = 0; j < 3; j++) q[j] = p[j] + k1[j] * dt * .5; speed(q, k2); D l = 0; for (int j = 0; j < 3; j++) { p[j] += k2[j] * dt; l += k2[j] * k2[j]; } if (!(l < 1e9)) { p[0] = .1 + r.f(); p[1] = r.f() * .5; p[2] = 1; i = std::min(i, -100l); continue; } if (i < 0) continue;
        V a = (V{float(p[0]), float(p[2]), float(p[1])} - centre) * size, d = a - cam.o; float z = dot(d, cam.z); if (z < .05f) continue; float s = cam.f * c.h / z, bl = cam.lens * std::fabs(z - cam.focus) / cam.focus * s, an = 6.2831853f * r.f(), k = bl * std::sqrt(r.f()); o.add(id, c.w * .5f + dot(d, cam.x) * s + std::cos(an) * k + gauss(r) * .4f, c.h * .5f - dot(d, cam.y) * s + std::sin(an) * k + gauss(r) * .4f, colour(a, float(std::sqrt(l)), z)); } });
    t.show(c, gain, span, curve, .6f, sky);
}
// The same kind of flow as separate threads: a few points, each drawn as one long line.
template <class F, class K> static void threads(Canvas& c, const Cam& cam, int count, D dt, long steps, F speed, V centre, float size, K colour, float thick, float light, V sky) {
    #pragma omp parallel for schedule(dynamic, 1)
    for (int t = 0; t < count; t++) { Rng r(uint64_t(t) * 13 + 5); D p[3] = {.1 + r.f(), r.f(), 1 + r.f()}, a[3], q[3], b[3]; V last; for (long i = -long(60 / dt); i < steps; i++) {
        speed(p, a); for (int j = 0; j < 3; j++) q[j] = p[j] + a[j] * dt * .5; speed(q, b); D l = 0; for (int j = 0; j < 3; j++) { p[j] += b[j] * dt; l += b[j] * b[j]; } V v = (V{float(p[0]), float(p[2]), float(p[1])} - centre) * size; if (i > 0) c.line3(cam, last, v, thick, colour(v, float(std::sqrt(l)), i / float(steps)), len(v - last) * light); last = v; } }
    c.pour();
    #pragma omp parallel for
    for (size_t i = 0; i < c.p.size(); i++) { float l = top(c.p[i]); if (l > 0) c.p[i] = c.p[i] * (std::log1p(l * 1.5f) / (1.1f * l)); float u = float(i % size_t(c.w)) / c.h - .89f, v = float(i / size_t(c.w)) / c.h - .5f; c.p[i] = c.p[i] + mix(NIGHT * .18f, sky, std::exp(-(u * u * 1.1f + v * v * 3) * 2.2f)); }
}
// 2: the weather rule that gave chaos its butterfly, dx = 10 (y - x), dy = x (28 - z) - y, dz = x y - 8/3 z
static void butterfly(Canvas& c, D n, float& expo, float& bloom) {
(void)n; Cam cam({1.72f, .30f, -2.05f}, {.0f, .02f, 0}, 1.42f, -.05f); cam.lens = .012f; cam.focus = 2.45f;
    threads(c, cam, 48, .004, 3000, [](const D* p, D* v) { v[0] = 10 * (p[1] - p[0]); v[1] = p[0] * (28 - p[2]) - p[1]; v[2] = p[0] * p[1] - 8. / 3 * p[2]; }, {0, 25.5f, 0}, .039f, [](V a, float s, float) { float x = a.x + a.z; V k = mix(CYAN, BLUE, sm(-1.3f, -.5f, x)); k = mix(k, VIOLET, sm(-.7f, .1f, x)); k = mix(k, PINK, sm(.0f, .9f, x)); return mix(k, GOLD, sm(110, 330, s) * .9f); }, .0011f, 270, mix(NIGHT, BLUE, .12f) * .30f); expo = 1.15f; bloom = .24f;
}
// 3: a wheel of seven turned copies, each folded the same way at every step
static void bloomed(Canvas& c, D n, float& expo, float& bloom) {
    Tally t(c.w, c.h); float s = c.h * .41f; follow(t, n * 9, [&](Tally& o, int id, long m, Rng& r) { D x = r.f() * .1 + .05, y = r.f() * .1; const D l = -2.08, a = 1, b = -.1, g = .167; for (long i = 0; i < m; i++) { D x2 = x * x - y * y, y2 = 2 * x * y, x3 = x2 * x - y2 * y, y3 = x2 * y + y2 * x, x6 = x3 * x3 - y3 * y3, y6 = 2 * x3 * y3, p = l + a * (x * x + y * y) + b * (x6 * x - y6 * y); D u = p * x + g * x6, v = p * y - g * y6; float j = float(std::hypot(u - x, v - y)); x = u; y = v; if (i % 20000 == 0 || !(x * x + y * y < 50)) { x = r.f() * .1 + .05; y = r.f() * .1; continue; } if (i % 20000 < 60) continue; /* start afresh now and then: after millions of steps a point can fall into a small loop */ float q = float(std::hypot(x, y)); o.add(id, c.w * .5f + float(x) * s, c.h * .5f + float(y) * s, ember(.5f + .5f * std::sin(float(std::atan2(y, x)) * 1.f + 2.4f), sm(1.0f, .55f, q) * .9f + .12f * j)); } });
    t.show(c, 1.6f, 70, 1.5f, .7f, mix(NIGHT, VIOLET, .10f) * .30f); expo = 1.1f; bloom = .24f;
}
// 4: a slow drift with a turn: one long thread wound into a ball
static void coil(Canvas& c, D n, float& expo, float& bloom) {
    Cam cam({-1.5f, 1.15f, -2.5f}, {0, -.03f, 0}, 1.62f, -.05f); cam.lens = .020f; cam.focus = 2.6f;
    flow(c, n * 5, cam, .004, [](const D* p, D* v) { v[0] = (p[2] - .7) * p[0] - 3.5 * p[1]; v[1] = 3.5 * p[0] + (p[2] - .7) * p[1]; v[2] = .6 + .95 * p[2] - p[2] * p[2] * p[2] / 3 - (p[0] * p[0] + p[1] * p[1]) * (1 + .25 * p[2]) + .1 * p[2] * p[0] * p[0] * p[0]; }, {0, .62f, 0}, .60f, [](V a, float s, float) { float q = std::hypot(a.x, a.z); V k = mix(GOLD, PINK, sm(.05f, .42f, q)); k = mix(k, VIOLET, sm(.38f, .66f, q)); k = mix(k, CYAN, sm(.60f, .92f, q)); return mix(k, WHITE, .12f * sm(1, 5, s)); }, 1.5f, 55, 1.45f, mix(NIGHT, PINK, .08f) * .28f); expo = 1.1f; bloom = .24f;
}
// 5: x' = sin(a y) - cos(b x), y' = sin(c x) - cos(d y)
static void veil(Canvas& c, D n, float& expo, float& bloom) {
    Tally t(c.w, c.h); float s = c.h * .228f; follow(t, n * 9, [&](Tally& o, int id, long m, Rng& r) { D x = r.f(), y = r.f(); for (long i = 0; i < m; i++) { D u = std::sin(1.4 * y) - std::cos(-2.3 * x), v = std::sin(2.4 * x) - std::cos(-2.1 * y); float j = float(std::hypot(u - x, v - y)); x = u; y = v; if (i < 60) continue; float a = sm(-1.9f, 1.7f, float(x) + .35f * float(y)); o.add(id, c.w * .5f + float(x) * s * 1.35f, c.h * .5f - float(y) * s, ember(a, sm(1.6f, 4.0f, j) * .9f)); } });
    t.show(c, 1.4f, 45, 1.7f, .7f, mix(NIGHT, BLUE, .10f) * .30f); expo = 1.1f; bloom = .24f;
}
// 6: three speeds that take turns, dx = -1.4 x - 4 y - 4 z - y y and the same again for y and z
static void propeller(Canvas& c, D n, float& expo, float& bloom) {
    (void)n; Cam cam({-1.95f, 1.75f, -2.15f}, {-.10f, -.10f, -.10f}, 1.42f, .10f); cam.lens = .014f; cam.focus = 3.1f;
    threads(c, cam, 40, .002, 9000, [](const D* p, D* v) { for (int i = 0; i < 3; i++) { D x = p[i], y = p[(i + 1) % 3], z = p[(i + 2) % 3]; v[i] = -1.4 * x - 4 * y - 4 * z - y * y; } }, {-3, -3, -3}, .105f, [](V a, float s, float) { float k = std::atan2(a.x - a.z, 1.732f * (a.y - (a.x + a.z) * .5f)); V q = ember(.5f + .5f * std::sin(k + 1.2f), 0); return mix(q, GOLD, sm(45, 170, s) * .9f); }, .0011f, 260, mix(NIGHT, VIOLET, .10f) * .28f); expo = 1.15f; bloom = .24f;
}
