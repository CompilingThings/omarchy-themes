// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Computed surfaces for the city.
#pragma once
#include "engine.h"
static float PXK = .0005f; // angular pixel footprint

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
static inline float line_mask(float x, float period, float width, float fw) { // 1 on lines
    float d = fabsf(fr(x / period + .5f) - .5f) * period;
    return 1 - sm(width * .5f, width * .5f + fw + 1e-4f, d);
}
static void std_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    float fw = dist * PXK * .6f;
    float fwg = fw / fmaxf(fabsf(dot(h.n, rd)), .1f); // footprint of a pixel on a surface seen at a slant
    // a small bevel on every box edge: it catches the light and reads as a crisp edge
    float edge = 0;
    if (pr.type == BOX && pr.mat != M_GLOW) {
        float hx[3] = {pr.h.x, pr.h.y, pr.h.z}, l[3] = {h.lp.x, h.lp.y, h.lp.z};
        V3 ax[3] = {pr.U, pr.Vv, pr.Wv};
        int a = h.face % 3;
        float be = fminf(.14f, fminf(hx[(a + 1) % 3], hx[(a + 2) % 3]) * .3f);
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
            if (edge > 0)
                s.n = norm(s.n);
        }
    }
    switch (pr.mat) {
    case M_PLAIN: {
        float g = fbm2(u * 3.f + pr.seed, v * 3.f, 3);
        bool wall = pr.type != BOX || h.face % 3 != 1;
        float streak = wall ? sm(.45f, .8f, fbm2(u * 4.f + pr.seed, v * .3f, 3)) * .3f : 0;
        float scr = sm(.80f, .9f, n2(u * 2.f + pr.seed, v * 90.f)) *
                    sm(.4f, .6f, n2(u * .7f, v * .7f + pr.seed)) * .5f;
        float chip = 0;
        if (pr.type == BOX) {
            float ed = fminf(hu - fabsf(u), hv - fabsf(v));
            chip = sm(.5f, .72f, fbm2(u * 14.f + pr.seed, v * 14.f, 3)) * (1 - sm(.0f, .05f, ed));
        }
        s.alb = pr.col * (.8f + .4f * g) * (1 - streak) * (1 + scr) * (.94f + .12f * n2(u * 70.f, v * 70.f)) *
                (1 + .6f * edge) * (1 + .9f * chip);
    } break;
    case M_PANEL: {
        float pw = pr.par > 0 ? pr.par : 1.5f;
        float ph = pr.type == BOX ? pw * 1.6f : pw * 1.2f;
        float uu = u + hu, vv = v + hv;
        int ci = floorf(uu / pw + .5f), cj = floorf(vv / ph + .5f);
        float su = fabsf(fr(uu / pw + .5f) - .5f) * pw, sv = fabsf(fr(vv / ph + .5f) - .5f) * ph;
        float sd = fminf(su, sv);
        float seam = 1 - sm(.005f, .009f + fw, sd);
        float tone = .8f + .4f * h3(ci, cj, pr.seed);
        bool wall = pr.type != BOX || h.face % 3 != 1;
        float streak = wall ? sm(.35f, .75f, fbm2(uu * 2.5f + pr.seed, vv * .25f, 3)) * .45f
                            : sm(.4f, .8f, fbm2(uu * .9f + pr.seed, vv * .9f, 3)) * .3f;
        float blot = sm(.55f, .8f, fbm2(uu * .4f + pr.seed * 3.1f, vv * .4f, 4));
        float wear = sm(.5f, .8f, fbm2(uu * 5.f, vv * 5.f + pr.seed, 3)) * (1 - sm(.0f, .10f, sd));
        float fine = .92f + .16f * n2(uu * 60.f, vv * 14.f);
        float riv = 0, lip = 0;
        if (fw < .13f) {
            float d1 = sqrtf(sq(su - .045f) + sq((fr(vv / .18f) - .5f) * .18f)),
                  d2 = sqrtf(sq(sv - .045f) + sq((fr(uu / .18f) - .5f) * .18f));
            float dr = fminf(d1, d2);
            riv = 1 - sm(.011f, .015f + fw, dr);
            if (riv > 0) {
                V3 t1 = pr.type == BOX ? (h.face % 3 == 0 ? pr.Wv : pr.U) : pr.U;
                s.n = norm(s.n + v3(0, 1, 0) * (.5f * riv * sat((dr) / .012f)) + t1 * .0f);
            }
            lip = (sd > .026f && sd < .044f + fw) ? 1.f : 0.f;
        } else
            riv = .12f * (1 - sm(.03f, .07f, sd));
        s.alb = pr.col * (tone * fine * (1 - streak) * (1 - .35f * blot) * (1 - .75f * seam) *
                          (1 + .7f * riv) * (1 + .25f * lip) * (1 + .5f * wear) * (1 + .6f * edge));
        s.refl = pr.refl * (1 - streak) * (1 - seam);
        s.rough = pr.rough + .2f * blot;
    } break;
    case M_GRATE: {
        float a = line_mask(h.lp.x, .10f, .022f, fw), b = line_mask(h.lp.z, .035f, .008f, fw);
        float m = mixf(fmaxf(a, b), .42f, sm(.006f, .02f, fwg));
        if (pr.type == BOX && h.face % 3 != 1)
            m = 1;
        s.alb = pr.col * (.12f + 1.2f * m) * (1 + .5f * edge);
        s.refl = pr.refl * m;
    } break;
    case M_TANK: {
        float uu = u, vv = h.lp.y;
        float bp = pr.par > 0 ? pr.par : 3.f;
        float band = line_mask(vv, bp, .10f, fw);
        float seam = line_mask(uu, 2.4f, .012f, fw) * (1 - band);
        float streak = sm(.5f, .85f, fbm2(uu * 4.5f + pr.seed, vv * .07f, 3)) *
                       (bp < 40 ? .3f + .7f * (1 - fr(vv / bp)) : 1.f); // runs start under each band
        float riv = 0;
        if (fw < .012f && bp < 40) {
            float bd = fabsf(fr(vv / bp + .5f) - .5f) * bp;
            float d = sqrtf(sq(bd - .03f) + sq((fr(uu / .16f) - .5f) * .16f));
            riv = (1 - sm(.010f, .014f, d));
            float sdv = fabsf(fr(uu / 2.4f + .5f) - .5f) * 2.4f;
            float d2 = sqrtf(sq(sdv - .04f) + sq((fr(vv / .16f) - .5f) * .16f));
            riv = fmaxf(riv, 1 - sm(.010f, .014f, d2));
        }
        float fine = .93f + .14f * n2(uu * 50.f, vv * 9.f);
        s.alb = pr.col * (1 - .5f * streak) * (1 + .45f * band) * (1 - .6f * seam) * (1 + .8f * riv) * fine *
                (.85f + .3f * n2(uu * .3f, vv * .3f + pr.seed));
        s.refl = pr.refl * (1 - .7f * streak);
    } break;
    case M_STONE: { // cast concrete: board lines, tie holes, stains
        float bw = pr.par > 0 ? pr.par : 2.4f, bh = bw * .5f;
        float uu = u + hu, vv = v + hv;
        int cj = floorf(vv / bh);
        int ci = floorf(uu / bw);
        float seam = fmaxf(line_mask(uu, bw, .012f, fw), line_mask(vv, bh, .012f, fw));
        float tone = .85f + .3f * h3(ci, cj, pr.seed);
        float st = fbm3(p * .6f, 4);
        float streak = sm(.42f, .8f, fbm2(uu * .9f + pr.seed, vv * .08f, 4));
        float tie = 0;
        if (fw < .02f) {
            float d = sqrtf(sq((fr(uu / bw) - .5f) * bw * .999f - bw * .3f) + sq((fr(vv / bh) - .5f) * bh));
            tie = 1 - sm(.022f, .03f, d);
        }
        float pit = n3(p * 9.f);
        s.alb = pr.col * (tone * (.7f + .6f * st) * (1 - .5f * streak) * (1 - .5f * seam) * (1 - .6f * tie) *
                          (.9f + .2f * pit) * (1 + .5f * edge));
        s.rough = .8f;
        s.refl = .02f;
    } break;
    case M_LOUVRE: { // slatted vent
        float sp = pr.par > 0 ? pr.par : .07f;
        float k = fr((v + hv) / sp);
        float eu = fminf(hu - fabsf(u), hv - fabsf(v));
        if (eu < .035f || (pr.type == BOX && h.face % 3 == 1)) {
            s.alb = pr.col * 1.2f * (1 + .6f * edge);
        } else if (fwg > sp * .5f) {
            s.alb = pr.col * .45f;
        } else {
            s.alb = pr.col * (k < .3f ? .06f : .5f + .9f * k);
            if (k >= .3f)
                s.n = norm(s.n + v3(0, .7f, 0));
        }
        s.refl = .05f;
    } break;
    default:
        break;
    }
}
