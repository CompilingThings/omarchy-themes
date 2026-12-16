// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Untreated solid surfaces and the bevel along a milled edge.
#pragma once
#include "engine.h"

enum { M_PLAIN = 0, M_GLOW = 7, M_USER = 24 };
// face coordinates in metres, u to the viewer's right, v up; hu,hv half sizes
static inline void face_uv(const Prim &pr, const Hit &h, float &u, float &v, float &hu, float &hv) {
    int ax = h.face % 3;
    bool neg = h.face >= 3;
    if (pr.type != BOX) {
        u = h.lp.x;
        v = h.lp.y;
        hu = pr.h.x * PI;
        hv = pr.h.y * .5f;
        v -= hv;
        return;
    }
    if (ax == 0) {
        u = neg ? -h.lp.z : h.lp.z;
        v = h.lp.y;
        hu = pr.h.z;
        hv = pr.h.y;
    } else if (ax == 2) {
        u = neg ? h.lp.x : -h.lp.x;
        v = h.lp.y;
        hu = pr.h.x;
        hv = pr.h.y;
    } else {
        u = h.lp.x;
        v = h.lp.z;
        hu = pr.h.x;
        hv = pr.h.z;
    }
}
static void std_surface(const Prim &pr, const Hit &h, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    float fw = dist * .0005f;
    // a small bevel on every box edge: it catches the light and reads as a crisp edge
    float edge = 0;
    if (pr.type == BOX && pr.mat != M_GLOW) {
        float hx[3] = {pr.h.x, pr.h.y, pr.h.z}, l[3] = {h.lp.x, h.lp.y, h.lp.z};
        V3 ax[3] = {pr.U, pr.Vv, pr.Wv};
        int a = h.face % 3;
        float be = fminf(.012f, fminf(hx[(a + 1) % 3], hx[(a + 2) % 3]) * .3f);
        if (be > fw * .6f) {
            for (int q = 1; q < 3; q++) {
                int k = (a + q) % 3;
                float dd = hx[k] - fabsf(l[k]);
                if (dd < be) {
                    float t = 1 - dd / be;
                    s.n = s.n + ax[k] * ((l[k] > 0 ? 1.f : -1.f) * t * .9f);
                    edge = fmaxf(edge, t);
                }
            }
            if (edge > 0) s.n = norm(s.n);
        }
    }
    switch (pr.mat) {
    case M_PLAIN: {
        float g = fbm2(u * 3.f + pr.seed, v * 3.f, 3);
        bool wall = pr.type != BOX || h.face % 3 != 1;
        float streak = wall ? sm(.45f, .8f, fbm2(u * 4.f + pr.seed, v * .3f, 3)) * .3f : 0;
        float scr =
            sm(.80f, .9f, n2(u * 2.f + pr.seed, v * 90.f)) * sm(.4f, .6f, n2(u * .7f, v * .7f + pr.seed)) * .5f;
        float chip = 0;
        if (pr.type == BOX) {
            float ed = fminf(hu - fabsf(u), hv - fabsf(v));
            chip = sm(.5f, .72f, fbm2(u * 14.f + pr.seed, v * 14.f, 3)) * (1 - sm(.0f, .05f, ed));
        }
        s.alb = pr.col * (.8f + .4f * g) * (1 - streak) * (1 + scr) * (.94f + .12f * n2(u * 70.f, v * 70.f)) *
                (1 + .6f * edge) * (1 + .9f * chip);
    } break;
    case M_GLOW:
        s.alb = {0, 0, 0};
        s.refl = 0;
        break;
    }
}
