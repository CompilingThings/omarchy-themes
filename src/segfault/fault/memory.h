// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Machine-cut address in the dielectric cap. Two slashed zeros flank an x.
static bool address(float x, float y) {
    float a = fabsf(x), sign = x < 0 ? -1 : 1;
    if (a < .82f)
        return fabsf(y) < .94f && fabsf(fabsf(y) - a * 1.18f) < .259f;
    x = a - 2.37f;
    float dx = fabsf(x), dy = fabsf(y);
    float d = fmaxf(fmaxf(dx - .873f, dy - 1.39f), .71f * (dx + dy - 1.93f));
    return d < 0 && (d > -.293f || (dy < 1.17f && fabsf(sign * x - .528f * y) < .146f));
}

#include "lacquer.h"
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float t, Surf &s) {
    if (pr.mat == FLOOR) {
        float x = p.x * .083f, u = p.z * .052f;
        float g = gap(p);
        float f = fbm2(x, u, 5);
        float m = fbm2(x + 4 * f, 2 * u - f * 2, 5);
        float ripple = fabsf(2 * m - 1);
        float k = (.04f + .66f * sm(5, 39, g + 17 * f - 15 * m)) *
                  (.24f + sq(f) * 2 + 1.38f * expf(-sq(16 * ripple)));
        s.emis = mix(alarm, BRIGHT_GREEN, sm(.12f, 2.8f, k)) * k;
        return;
    }
    if (pr.type == BOX) {
        int a = h.face % 3;
        float w = a != 0 ? pr.h.x : pr.h.z;
        float l = a == 1 ? pr.h.z : pr.h.y;
        float u = (a != 0 ? h.lp.x : h.lp.z), v = (a == 1 ? h.lp.z : h.lp.y);
        float du = w - fabsf(u), dv = l - fabsf(v), edge = fminf(du, dv);
        float r = h1(pr.seed);
        if (edge < .039f) {
            V3 axis = du < dv ? (a != 0 ? pr.U : pr.Wv) : (a == 1 ? pr.Wv : pr.Vv);
            s.n = norm(s.n + axis * ((du < dv ? u : v) < 0 ? -1 : 1));
            s.alb = FOREGROUND * .67f;
        }
        lacquer(pr, h, u, v, w, l, du, dv, t, s);
        if (pr.mat == STAR && h.face == 1) {
            if (address(u, v))
                s.emis = flame * 2.4f;
            if (edge > .31f && edge < .39f)
                s.emis = brass * .87f;
            if (dv > .67f && dv < 1.1f && du > .86f && v < 0 && fr(u * 2.1f) > .35f)
                s.emis = brass * .48f;
            if (dv > .72f && dv < .91f && du > .86f && v > 0 && du < 1.75f)
                s.emis = alarm * 2;
        }
        if (pr.mat == MEMORY || pr.mat == LAND || pr.mat == UNDER) {
            if (a == 1) {
                if (edge < .17f && edge > .11f)
                    s.alb *= 3.1f;
                if (edge > .22f && edge < .35f)
                    s.alb *= .11f;
                if (du > .6f && dv > .6f)
                    s.alb *= .4f + r;
                if (dv < .14f && du > .81f && fr(u * 2.3f) < .7f && r < .24f)
                    s.emis = ice * (1 + 2 * r);
                if (du < .32f && du > .21f && dv < .96f)
                    s.emis = (p.x < 0 ? alarm : ice) * (.04f + 1.95f * r);
            } else {
                float x = u * 1.16f, y = v * .9f;
                float f = h2(pr.seed + floorf(x), floorf(y));
                if (fr(x) > .86f || fr(y) > .91f)
                    s.alb *= .07f;
                else
                    s.alb *= .5f + 1.8f * f;
                if (fr(x) > .47f && fr(y) < .22f && f > .62f)
                    s.emis = (r < .63f ? ice : brass) * (.008f + .12f * f);
                if (fr(x) > .8f && fr(x) < .84f && p.y < -2)
                    s.emis = fire * (r * r * 2);
            }
        }
    }
    float g = gap(p);
    float ao = sm(-20, 2, g);
    float hot = sm(13, -16, p.y);
    float face = sat(dot(s.n, norm(v3(divide(p.z).x - p.x, -26 - p.y, 7))));
    s.emis += s.alb * mix(alarm, brass, sm(0, -30, p.y)) * (ao * (.17f + hot * (.12f + 7.3f * face)));
}

// The lower bus stacks go on for kilometres. The bank pulling apart
// exposes their copper backing while undamaged arrays stay flush.
static void tile(V3 p, Axes a, float size, float rim, Rng &rng) {
    float h = size * (.91f + .5f * rng.f());
    V3 b = {size * .472f, h * .5f, size * .472f};
    chip(p - a.y * b.y, a, b, MEMORY, rng, p.z < 145);
    if (rim > -12) {
        int n = p.z < 440 ? 4 : 1;
        float depth = 115.f / n;
        for (int i = 0; i < n; i++) {
            pen(UNDER, DARK_FOREGROUND * (.45f + .51f * rng.f()), .017f, .68f);
            float r = size * (.38f + .194f * rng.f());
            GRID.add({p.x, -h - depth * (i + .5f), p.z}, {r, depth * .496f, r});
        }
    }
}
static void banks() {
    Rng rng{43518};
    pen(FLOOR, {}, 0, .9f);
    box({0, -99, 1300}, {1600, 1, 1400});
    for (int iz = 0; iz < 345; iz++) {
        int m = std::min(355, 2 * iz + 15);
        for (int ix = -m; ix <= m; ix++) {
            V3 p = GRID.pt(ix * 8, 0, iz * 8);
            if (p.z < 35 || p.z > 2350 || fabsf(p.x) > p.z + 20)
                continue;
            float g = gapRough(p);
            if (g > 3)
                continue;
            float r = rng.f();
            Axes a = GRID;
            p.y = rng.f() * 4 - 3 + sm(130, 280, p.z) * 6 * sq(rng.f());
            if (g > -5) {
                float angle = (.17f + 1.08f * r * r) * (p.x > divide(p.z).x ? 1 : -1);
                a.tilt(angle, (rng.f() - .5f) * .7f);
                p.y -= (2 * r);
            }
            tile(p, a, 8, g, rng);
            if (p.z > 450 && g < -27 && rng.f() > .86f) {
                float h = (rng.f() * rng.f() * 40 + 2) * sm(450, 1000, p.z);
                pen(LAND, ink, .025f, .5f);
                GRID.add(p + Y * (h * .5f), {3, h * .5f, 3});
            }
        }
    }
}
