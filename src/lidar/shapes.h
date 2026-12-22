// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Distance to simple shapes, a car, a person, a dog and a deer; smooth random numbers in space.
#pragma once
#include "base.h"
enum Kind { NONE, GROUND, MARK, STONE, CAR, METAL, WOOD, LEAF, LIFE, WATER, GLASS };
struct Hit { float d; int m; };
inline void put(Hit& a, float d, int m) { if (d < a.d) a = {d, m}; }
inline float box(V p, V b, float r = 0) { V q{std::fabs(p.x) - b.x + r, std::fabs(p.y) - b.y + r, std::fabs(p.z) - b.z + r}; return len({std::max(q.x, 0.f), std::max(q.y, 0.f), std::max(q.z, 0.f)}) + std::min(std::max({q.x, q.y, q.z}), 0.f) - r; }
inline float rod(V p, V a, V b, float r) { V q = p - a, d = b - a; return len(q - d * sat(dot(q, d) / dot(d, d))) - r; }
inline float cone(V p, V a, V b, float r, float s) { V q = p - a, d = b - a; float h = sat(dot(q, d) / dot(d, d)); return len(q - d * h) - mixf(r, s, h); }
inline float melt(float a, float b, float k) { float h = sat(.5f + .5f * (b - a) / k); return mixf(b, a, h) - k * h * (1 - h); }
inline float cell(float x, float n) { return (x / n - std::floor(x / n) - .5f) * n; }
inline float noise(V p) {
    int i = int(std::floor(p.x)), j = int(std::floor(p.y)), k = int(std::floor(p.z)); V f = p - V{float(i), float(j), float(k)}; f = f * f * (V{3, 3, 3} - f * 2); float s = 0;
    for (int n = 0; n < 8; n++) s += h1(i + (n & 1), j + (n >> 1 & 1), k + (n >> 2)) * ((n & 1) ? f.x : 1 - f.x) * ((n & 2) ? f.y : 1 - f.y) * ((n & 4) ? f.z : 1 - f.z);
    return s;
}
// The outline of a car from the side, pushed out to its width and pulled in toward the roof.
inline float car(V p, int kind) {
    static const float A[2][14][2] = {{{-2.18f, .34f}, {-2.24f, .62f}, {-2.12f, .92f}, {-1.55f, 1.0f}, {-.95f, 1.38f}, {-.35f, 1.47f}, {.25f, 1.42f}, {1.02f, .98f}, {1.85f, .84f}, {2.18f, .68f}, {2.22f, .42f}, {2.1f, .28f}, {0, .24f}, {-2.0f, .26f}},
        {{-2.2f, .36f}, {-2.26f, .75f}, {-2.2f, 1.05f}, {-2.05f, 1.55f}, {-1.7f, 1.74f}, {-.6f, 1.80f}, {.1f, 1.74f}, {.95f, 1.14f}, {1.85f, 1.02f}, {2.18f, .85f}, {2.24f, .5f}, {2.1f, .34f}, {0, .30f}, {-2.0f, .32f}}};
    if (std::fabs(p.x) > 1.6f || std::fabs(p.z) > 3 || p.y > 2.6f) return std::max({std::fabs(p.x) - 1.05f, std::fabs(p.z) - 2.35f, p.y - 1.9f, .2f});
    const auto& v = A[kind & 1]; float d = 1e9f, s = 1, u = p.z, y = p.y;
    for (int i = 0, j = 13; i < 14; j = i++) { float ex = v[j][0] - v[i][0], ey = v[j][1] - v[i][1], wx = u - v[i][0], wy = y - v[i][1], t = sat((wx * ex + wy * ey) / (ex * ex + ey * ey)), bx = wx - ex * t, by = wy - ey * t; d = std::min(d, bx * bx + by * by); bool a = y >= v[i][1], b = y < v[j][1], c = ex * wy > ey * wx; if ((a && b && c) || (!a && !b && !c)) s = -s; }
    d = s * std::sqrt(d); float half = .90f - .24f * sm(.85f, 1.7f, y) - .07f * sm(1.5f, 2.3f, std::fabs(u)), w = std::fabs(p.x) - half, r = .09f, o = std::min(std::max(d + r, w + r), 0.f) + std::hypot(std::max(d + r, 0.f), std::max(w + r, 0.f)) - r;
    float wz = std::fabs(p.z) - 1.36f, wy = p.y - .34f, q = std::hypot(wz, wy); o = std::max(o, -std::max(q - .42f, .62f - std::fabs(p.x))); float tyre = std::max(q - .34f, std::fabs(std::fabs(p.x) - .79f) - .11f); tyre = std::max(tyre, -std::max(q - .20f, .83f - std::fabs(p.x)));
    return std::min(o, tyre) * .85f;
}
// A person of 1.75 m; stride opens the legs, arm lifts the right hand.
inline float person(V p, float stride, float arm = 0) {
    if (len(p - V{0, .9f, 0}) > 2.2f) return len(p - V{0, .9f, 0}) - 1.2f;
    float s = stride, d = cone(p, {-.09f, .50f, -s * .55f}, {-.085f, .92f, 0}, .062f, .09f); d = std::min(d, cone(p, {-.09f, .09f, -s * 1.25f}, {-.09f, .50f, -s * .55f}, .045f, .062f)); d = std::min(d, cone(p, {.09f, .50f, s * .75f}, {.085f, .92f, 0}, .062f, .09f)); d = std::min(d, cone(p, {.09f, .09f, s * .95f}, {.09f, .50f, s * .75f}, .045f, .062f));
    d = std::min(d, rod(p, {-.09f, .05f, -s * 1.25f}, {-.09f, .04f, -s * 1.25f + .16f}, .042f)); d = std::min(d, rod(p, {.09f, .05f, s * .95f}, {.09f, .04f, s * .95f + .16f}, .042f));
    float torso = melt(rod(p, {-.06f, .95f, 0}, {.06f, .95f, 0}, .115f), rod(p, {-.11f, 1.36f, .0f}, {.11f, 1.36f, .0f}, .105f), .22f); d = melt(d, torso, .05f);
    d = std::min(d, rod(p, {-.21f, 1.40f, 0}, {-.26f, 1.12f, s * .3f}, .048f)); d = std::min(d, rod(p, {-.26f, 1.12f, s * .3f}, {-.25f, .88f, s * .7f + .06f}, .038f)); V e{.27f, 1.12f + arm * .15f, -s * .3f + arm * .1f}; d = std::min(d, rod(p, {.21f, 1.40f, 0}, e, .048f)); d = std::min(d, rod(p, e, {.26f, .88f + arm * .38f, -s * .6f + .06f + arm * .3f}, .038f));
    d = std::min(d, rod(p, {0, 1.45f, 0}, {0, 1.55f, .01f}, .05f)); V h = p - V{0, 1.645f, .02f}; h.y *= .82f; return std::min(d, (len(h) - .098f) * .95f);
}
// A dog walks toward +z; big makes it a deer with antlers.
inline float beast(V p, bool deer) {
    float k = deer ? 1.9f : 1; p = p * (1 / k); if (len(p - V{0, .4f, .1f}) > 1.3f) return (len(p - V{0, .4f, .1f}) - .95f) * k;
    float leg = deer ? .025f : .03f, d = melt(rod(p, {0, .52f, -.28f}, {0, .53f, .25f}, .115f), rod(p, {0, .55f, .22f}, {0, deer ? .86f : .70f, deer ? .40f : .42f}, .065f), .10f); V n{0, deer ? .90f : .74f, deer ? .44f : .46f}; d = melt(d, cone(p, n, n + V{0, -.045f, .19f}, .072f, .034f), .04f);
    for (int i = 0; i < 4; i++) { float x = i & 1 ? .07f : -.07f, z = i & 2 ? .22f : -.27f, s = (i == 1 || i == 2) ? .08f : -.06f; d = std::min(d, cone(p, {x, .50f, z}, {x, .27f, z + s * .4f}, .055f, leg)); d = std::min(d, cone(p, {x, .27f, z + s * .4f}, {x, .02f, z + s}, leg, leg * .8f)); }
    d = std::min(d, rod(p, {0, .56f, -.38f}, {0, deer ? .52f : .74f, deer ? -.44f : -.54f}, .025f)); float ax = std::fabs(p.x); V q{ax, p.y, p.z}; d = std::min(d, rod(q, n + V{.045f, .05f, -.03f}, n + V{deer ? .13f : .075f, .10f, -.05f}, .018f));
    if (deer) { V a = n + V{.03f, .06f, 0}, b = a + V{.13f, .14f, -.08f}, c = b + V{.06f, .20f, .03f}; d = std::min({d, rod(q, a, b, .012f), rod(q, b, c, .011f), rod(q, b, b + V{.02f, .10f, .12f}, .009f), rod(q, mix(b, c, .5f), mix(b, c, .5f) + V{.0f, .10f, .10f}, .009f), rod(q, c, c + V{-.04f, .08f, .06f}, .008f)}); }
    return d * k * .9f;
}
