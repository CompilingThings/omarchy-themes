// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Night sky, cloud layers and far mountains.
#pragma once
#include "mats.h"

static V3 (*SKY_USER)(V3, V3) = nullptr; // a scene may add to the sky (direction, colour so far)
static float DUSK = 0;                   // 1 = light on the horizon, 0 = night
static V3 GLOW_DIR = {0, 0, -1};         // where on the horizon the light sits
static V3 MOON_DIR = {0, 0, 0};
static float MOON_R = 0; // moon off while the radius is zero
static float CLOUDS = 1, HILLS = 1, STARS = 1, CITY_GLOW = .3f, MILKY = 1;

static V3 sky(V3 d) {
    float y = fmaxf(d.y, -.02f);
    float hl = sqrtf(d.x * d.x + d.z * d.z) + 1e-6f;
    float az = sat(.5f + .5f * (d.x * GLOW_DIR.x + d.z * GLOW_DIR.z) / hl);
    float a2 = az * az, a4 = a2 * a2, a6 = a4 * a2;
    // dawn colours
    V3 horD = mix(mix(MAGENTA, LBG, .6f) * .5f, mix(BYEL, YELLOW, .35f) * 1.9f, a6);
    V3 midD = mix(mix(LBG, MAGENTA, .3f) * .55f, mix(BYEL, RED, .5f) * .8f, a4);
    V3 hiD = mix(LBG, BLUE, .35f) * .45f, topD = mix(BG, BLUE, .2f) * .22f;
    // night colours: deep blue, a faint violet band low down
    V3 horN = mix(mix(LBG, BLUE, .3f) * .40f, mix(MAGENTA, BLUE, .4f) * .5f, a6 * CITY_GLOW);
    V3 midN = mix(LBG, BLUE, .16f) * .28f, hiN = mix(BG, LBG, .6f) * .16f, topN = mix(DBG, LBG, .3f) * .075f;
    V3 hor = mix(horN, horD, DUSK), mid = mix(midN, midD, DUSK), hi = mix(hiN, hiD, DUSK),
       top = mix(topN, topD, DUSK);
    V3 c = mix(hor, mid, sm(0, .07f, y));
    c = mix(c, hi, sm(.05f, .22f, y));
    c = mix(c, top, sm(.18f, .6f, y));
    // stars, and a faint band of them across the sky
    if (STARS > 0 && y > .04f) {
        float band = 0;
        if (MILKY > 0) {
            V3 ax = norm(v3(.45f, .5f, .74f));
            float b = dot(d, ax);
            band = expf(-b * b * 22.f) * (.55f + .9f * fbm3(d * 5.f + v3(3, 1, 7), 4)) * MILKY;
            c += mix(MAGENTA, BLUE, .6f) * (.035f * band * sm(.04f, .3f, y) * (1 - .8f * DUSK));
        }
        for (int L = 0; L < 2; L++) {
            V3 s = d * (L ? 310.f : 560.f);
            int i = floorf(s.x), j = floorf(s.y), k = floorf(s.z);
            float hh = h3(i, j, k + L * 71);
            float thr = L ? .9985f : .9968f - .004f * band;
            if (hh > thr) {
                V3 f = {fr(s.x) - .5f, fr(s.y) - .5f, fr(s.z) - .5f};
                float b = h3(k, i, j);
                float rr = L ? .36f : .3f;
                c += mix(mix(FG, BBLU, h3(j, k, i)), BYEL, h3(i, k, j) > .85f ? .5f : 0.f) *
                     (STARS * (L ? 1.3f : .22f + 1.2f * b * b * b) * sm(rr, 0, len(f)) * sm(.04f, .3f, y) *
                      (1 - .8f * DUSK));
            }
        }
    }
    // the moon: a thin crescent with a soft halo
    float moon = 0;
    if (MOON_R > 0) {
        float ca = dot(d, MOON_DIR);
        float ang = acosf(fminf(ca, 1.f));
        if (ang < MOON_R * 9) {
            V3 rt = norm(cross(v3(0, 1, 0), MOON_DIR)), upm = cross(MOON_DIR, rt);
            float mx = dot(d, rt) / MOON_R, my = dot(d, upm) / MOON_R;
            float r = sqrtf(mx * mx + my * my);
            float disc = 1 - sm(.97f, 1.f, r);
            float cut = 1 - sm(.90f, .94f, sqrtf(sq(mx - .42f) + sq(my - .22f)) / 1.02f);
            moon = disc * (1 - cut);
            float mare = .8f + .4f * fbm2(mx * 2.5f + 3, my * 2.5f, 4);
            c += mix(FG, BBLU, .25f) * (moon * 2.6f * mare) + mix(LBG, BLUE, .4f) * (.09f * disc * cut) +
                 mix(LBG, BLUE, .5f) * (.5f * expf(-r * .9f) * (1 - disc));
        }
    }
    // clouds in two layers, lit from the glow side
    if (CLOUDS > 0) {
        float q = 1 / (y + .06f);
        float u = d.x * q, v = d.z * q;
        float c1 = fbm2(u * .5f + 4.f, v * .13f + 2.3f, 6);
        float m1 = sm(.5f, .74f, c1) * sm(.015f, .07f, y) * (1 - sm(.3f, .6f, y)) * CLOUDS;
        float edge = sm(.5f, .57f, c1) * (1 - sm(.57f, .72f, c1));
        V3 litD = mix(mix(MAGENTA, RED, .4f) * .55f, mix(BYEL, YELLOW, .4f) * 1.5f, a2 * az),
           darkD = mix(BG, MAGENTA, .25f) * .36f;
        V3 litN = mix(LBG, MAGENTA, .35f) * (.30f + .3f * a4 * CITY_GLOW), darkN = mix(BG, LBG, .5f) * .14f;
        V3 lit = mix(litN, litD, DUSK), dark = mix(darkN, darkD, DUSK);
        c = mix(c, mix(dark, lit, sat(edge * 1.5f * (.25f + .75f * az))), m1 * .9f * (1 - .8f * moon));
        float c2 = fbm2(u * 1.5f + 13.f, v * .4f + 7.f, 5);
        float m2 = sm(.55f, .68f, c2) * sm(.0f, .03f, y) * (1 - sm(.1f, .2f, y)) * CLOUDS;
        V3 lowD = mix(mix(MAGENTA, BG, .5f) * .5f, mix(BYEL, FG, .3f) * 2.f, a6 * a4),
           lowN = mix(mix(LBG, BG, .3f) * .3f, mix(MAGENTA, BLUE, .4f) * .5f, a6 * a4 * CITY_GLOW);
        c = mix(c, mix(lowN, lowD, DUSK), m2 * .75f);
    }
    // far mountains in three ranges
    if (HILLS > 0) {
        float azim = atan2f(d.x, -d.z);
        for (int kk = 0; kk < 3; kk++) {
            float rg = fbm2(azim * (5.f + 4 * kk) + kk * 5.f, kk * 3.f, 6);
            float pk = sq(sm(.3f, .75f, fbm2(azim * (11.f + 3 * kk) + kk * 9.f, 4.f, 4)));
            float el = ((.004f + .008f * kk) + (rg - .4f) * (.035f + .014f * kk) + pk * .02f) * HILLS;
            if (d.y < el) {
                V3 mc = mix(mix(BG, LBG, .5f) * (.5f - .1f * kk) * (.35f + .65f * DUSK), hor * .7f,
                            .5f - .18f * kk);
                c = mix(c, mc, sm(el, el - .001f, d.y));
            }
        }
    }
    if (SKY_USER) c = SKY_USER(d, c);
    return c;
}
