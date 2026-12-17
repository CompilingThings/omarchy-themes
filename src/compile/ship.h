// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

#include "ship_engine.h"
#include "palette.h"
#include <array>
#include "ship_orbit.h"


static constexpr V3 X = {1, 0, 0}, Y = {0, 1, 0}, Z = {0, 0, 1};
static const V3 frost = LIGHT_FOREGROUND, zinc = mix(BLUE, LIGHT_FOREGROUND, .38f),
                steel = mix(MUTED, LIGHTER_BACKGROUND, .44f), ink = DARK_BACKGROUND * 1.4f,
                aqua = mix(GREEN * 3, CYAN * 1.45f, .34f), heat = RED * 1.4f, hot = mix(RED, ORANGE, .33f),
                brass = mix(YELLOW, RED, .67f);
static V3 arc(float a) { return {0, cosf(a), -sinf(a)}; }
static void glow(V3 col) {
    pen(M_GLOW, {});
    penEmis = col;
}
static void line(V3 a, V3 b, float w, V3 c) {
    if (dot(b - a, b - a) < .0001f)
        return;
    glow(c);
    cyl(a, b, w);
}
static void dotlamp(V3 p, float r, V3 c) {
    glow(c);
    sph(p, r);
}
static void plate(V3 c, int mat = M_PANEL) { pen(mat, c, .06f, .48f); }
static void cube(V3 c, V3 h, V3 u, V3 v, V3 w) {
    Prim &p = prims[box(c, h)];
    p.U = u;
    p.Vv = v;
    p.Wv = w;
}
static void face(V3 a, V3 b, V3 c) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    V3 n = cross(p.U, p.Vv);
    if (dot(n, n) < 1e-10f)
        return;
    p.Wv = norm(n);
    prims.push_back(p);
}
static void quad(V3 a, V3 b, V3 c, V3 d) {
    face(a, b, c);
    face(a, c, d);
}
static V3 pixel(float x, float y, float depth) {
    return cam.pos + (cam.fwd + (cam.right * ((x - .5f) * 16 / 9) + cam.up * (.5f - y)) / cam.focal) * depth;
}

// Split every plane into long armour panels with fine joints, inserts and fasteners.
enum { SKIN = M_USER, DECK, GLASS, BILGE };
// A ship carrying a runnable Linux binary gets its format for a callsign.
static bool stencil(float x, float y) {
    float v = 1 - y;
    if (v < 0 || v > 1 || x < 0 || x > 2.33f)
        return false;
    int k = int(x / .84f);
    float u = x - .84f * k;
    if (u > .645f)
        return false;
    if (u < .16f)
        return true;
    if (k != 1 && (v < .16f || (u < .55f && fabsf(v - .474f) < .08f)))
        return true;
    return k != 2 && v > .84f;
}
static bool flying = false;
static bool (*detail)(const Prim &, const Hit &, V3, V3, float, Surf &) = nullptr;
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (detail && detail(pr, h, p, rd, dist, s))
        return;
    V3 n = s.n;
    float u = p.x, v = fabsf(n.y) > fabsf(n.z) ? fabsf(p.z) : p.y;
    bool side = fabsf(n.z) > .77f;
    if (fabsf(n.x) > .88f) {
        u = p.z;
        v = p.y;
        side = false;
    }
    if (pr.type == BOX) {
        u = h.face % 3 ? h.lp.x : h.lp.y;
        v = h.face % 3 == 2 ? h.lp.y : h.lp.z;
        u += h1(pr.seed) * 33;
        v += h1(pr.seed + 822) * 12;
        side = false;
    }
    if (pr.type == CYL) {
        u = h.lp.y;
        v = h.lp.x;
        side = false;
    }
    if (pr.mat == GLASS) {
        float g = h2(floorf(u * 2), floorf(v * 2)), f = fr(u * 2);
        s.emis = aqua * ((.25f + sq(g) * 2.3f) * (f > .16f && fr(v * 1.6f) > .11f));
        s.alb *= .15f;
        return;
    }
    float a = v * .72f, row = floorf(a), b = u * (.15f + .16f * h1(765 + int(row))) + h1(int(row) + 4) * 13;
    int col = floorf(b);
    float seed = h2(col, row), stud = h2(col + 45, row), e = fabsf(fr(b) - .5f), f = fabsf(fr(a) - .5f);
    float joint = fmaxf(e * 3 - 1, f);
    float wash = fbm2(u * .56f, v * 4.17f, 4);
    bool nameplate = (p.z < -25.f || (flying && p.z > 25.f)) && side;
    bool callSign = pr.mat == DECK && nameplate && u > 21 && u < 35;
    s.alb *= (.71f + .49f * seed) * (.83f + .34f * wash);
    s.rough = .34f + seed * .19f;
    if (joint > .481f)
        s.alb *= .12f;
    else if (joint > .443f)
        s.alb *= ((e * 3 - 1 > f ? fr(b) : fr(a)) > .5f ? 2.1f : .58f);
    else if (!callSign && stud < .065f && e < .32f && f < .32f)
        s.alb *= fr(u * 3.4f) < .74f ? .04f : .63f;
    else if (stud < .48f && sq(3 * (e - .45f)) + sq(f - .38f) < .0036f)
        s.alb *= .18f;
    else if (!callSign && stud > .95f && fr(a) > .26f && fr(a) < .72f && e < .45f) {
        float m = fr(b) * 6;
        s.alb *= fr(m) > .74f ? .41f : .096f;
        if (fr(m) > .2f && fr(m) < .42f && f < .07f)
            s.emis += aqua * .75f;
    } else if (!callSign && stud > .89f && fr(a) < .27f && fr(b) > .64f)
        s.alb = s.alb * brass;
    // Blue rim of the planet reflected in the lacquer. Fine brushing along
    // the direction of flight modulates the height of the reflected horizon.
    if (pr.mat >= SKIN) {
        float band = n.y * .67f + n.z * .22f + .027f * seed + .05f * wash;
        float sheen = expf(-sq((band - .13f) * 13.f));
        s.emis += s.alb * aqua * (.56f * sheen);
    }
    if (side && pr.mat == BILGE) {
        float t = fr(v * 1.4f), q = fr(u * 2.4f), j = h2(int(floorf(v * 1.4f)), int(floorf(u * 2.4f)));
        if (t < .38f && q < .69f && seed > .55f && j > .28f)
            s.emis = (stud > .7f ? ORANGE : CYAN) * (j * 1.2f);
    }
    if (pr.mat >= SKIN) {
        if (pr.mat == DECK) {
            float bands = p.x + .46f * p.y;
            if ((bands > 64 && bands < 69) || (bands > 62.f && bands < 63.f) || (bands > 11 && bands < 14) ||
                (bands > 15 && bands < 15.7f))
                s.alb = s.alb * RED * 1.8f;
            if (nameplate) {
                float x = p.z > 0 ? 33.6f - u : u - 23.f;
                if (stencil((x - .1f * p.y) * .22f, (p.y - .021f * (u - 20) + .22f) * .22f)) {
                    s.alb = ink;
                    s.emis = {};
                } else {
                    s.emis += s.alb * CYAN * (.29f * sm(38, 33, u) * sm(11, 22, u));
                }
            }
        }
        if (flying) {
            s.emis += s.alb * aqua * (.36f * sm(-36, -114, p.x) + .13f * sat(n.z));
            s.emis += s.alb * ORANGE * (.63f * sq(sm(.12f,-1.f,n.y)) * sm(-38,102,p.x));
        } else
            s.emis += s.alb * heat * (sq(sm(11, -9, p.x)) * .31f);
        s.emis += s.alb * aqua * (.37f * sq(sq(1 - sat(-dot(n, rd)))) + .008f);
    }
}

#include "ship_hull.h"
#include "ship_yard.h"
#include "ship_port.h"

