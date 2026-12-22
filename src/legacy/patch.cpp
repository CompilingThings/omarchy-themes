// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// A live splice over the gorge.
#define SCENE_SKY "spray.h"
#include "forest.h"

enum { SHALE = 20, FOAM, IRONWORK, HEMP, OAK, HAZARD, TORN, INSULATION, DROPS };
static const V3 PATINA = GREEN * v3(.48, .89, 1.26), RUST = ORANGE * v3(.86, .67, .36);
static V3 sky(V3 d) {
    return mix(FOREGROUND * 2, GREEN * v3(.39, 1, 2.5), sm(.01, .36, d.y));
}
static void ground_surf(V3 p, float dist, Surf &s) {
    s.alb = GREEN * v3(.14, .56, .85);
    s.rough = .29;
    s.emis = JADE * .023f * (1 + 3 * sq(fbm2(p.x * 1.5f, p.z * 2, 4)));
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == DROPS) {
        float taper = sat(dot(p - pr.c, pr.U) / pr.h.y);
        s.emis *= (.34f + .77f * taper) * (.66f + .44f * sat(-dot(h.n, rd)));
        return;
    }
    if (pr.mat == GLOW && pr.type == RCONE) {
        // Refraction along the curved wall of the luminous conductors.
        float c = sat(-dot(h.n, rd));
        float core = sm(.42, .96, c);
        s.emis *= .15f + .91f * core * core + .48f * sm(.43, .02, c);
        s.emis += IVORY * (.62f * sm(.1, .024, fabsf(dot(h.n, v3(.52, .84, -.27)) - .74f)));
        return;
    }
    if (pr.mat < 20) return common_surface(pr, h, p, rd, dist, s);
    float n = fbm3(p * 3.6f, 4), f = fbm3(p * 34, 3);
    if (pr.mat == SHALE) {
        float m = fbm3(p * v3(.21, .86, .26), 5);
        float band = fr(p.y * .62f + .71f * m + .08f * n + .036f * p.x + .025f * p.z);
        float k = sm(.49, .72, .83f * m + .26f * n + .24f * s.n.y + .12f * f);
        float wet = sm(.57, .71, m + .16f * n);
        float relief = .19f + .38f * n + .72f * m + .22f * f;
        s.alb = mix(s.alb * (1 - .72f * wet), MOSS * (.32f + 1.5f * sq(f + n * .5f)), k) * relief *
                (.53f + .47f * sm(0, .09f, band));
        s.n = norm(s.n + v3(n3(p * 5) - .5, m - .4f + .3f * (n - .5f), n3(p * 11) - .5) * .73f);
        s.refl = .014f + .08f * wet;
    } else if (pr.mat == FOAM) {
        float v = h.lp.y;
        float a = h.lp.x + .114f * n + .29f * fbm2(p.x, p.y * .57f, 4);
        float wash = fbm2(a * 4, v * .22f, 5), wisp = fbm2(a * 20, v * 1.2f, 3);
        float foam = sq(.85f * wash + .65f * wisp + .24f * f);
        float eddy = fbm2(a * 2.6f, v * .61f, 4);
        foam *= .68f + .65f * sm(.32, .68, eddy);
        s.alb = {};
        s.refl = 0;
        s.emis = mix(GREEN * v3(.41, 1.25, 2.1), FOREGROUND * v3(1.43, 1.83, 2.21), foam) *
                 (.15 + .85 * sm(2, 35, p.y)) * (.41 + .59 * sm(.03, .37, h.lp.z + .43f * (eddy - .5f)));
    } else if (pr.mat == OAK) {
        V3 q = h.lp;
        float grain = fbm2(52 * q.z + 2.7f * n, q.x * 2.2f, 4);
        s.alb *= (.25 + .64 * grain + .62 * n + .27 * f) * (1 - .71 * sm(.62, .72, grain));
        s.n = norm(s.n + pr.Wv * (grain - .43f) * .58f);
    } else if (pr.mat == HEMP) {
        V3 l = p - pr.c;
        float phi = atan2f(dot(l, pr.Wv), dot(l, pr.Vv));
        float t = 3 * phi + (pr.par + dot(l, pr.U)) * 3.2f / pr.h.x;
        float cord = cosf(t);
        s.alb *= (.53 + .36 * cord + .4 * f + .23 * n) * (.81 + .32 * n3(p * 160));
        s.n = norm(s.n + pr.U * (sin(t) * .32f));
    } else {
        float grime = fbm3(p * v3(8, 1.4, 8), 4);
        float rust = sm(.53, .65, .45 * n + .46 * grime + .3 * f);
        if (pr.mat == INSULATION) rust *= .3f;
        if (pr.mat == HAZARD) {
            float stripe = fr(h.lp.x * 1.1f + h.lp.y * 1.21f);
            s.alb = stripe < .47f ? CYAN : DARK * .53;
        }
        if (pr.mat == TORN) s.emis = HOT * .47;
        float moss = sm(.63, .79, .41 * n + .32 * grime + .23 * f + .31 * s.n.y);
        s.alb = mix(mix(s.alb, RUST, rust * .91f), MOSS, moss) * (.38f + .57f * grime + .56f * f + .25f * n);
        s.n = norm(s.n + v3(f - .4f, n - .4f, grime - .4f) * (.08f + .26f * rust));
        if (pr.mat == INSULATION) s.emis *= .76f + .45f * n;
    }
}
#include "cliffs.h"
#include "splice.h"

static void build_scene() {
    set_camera({0, 38, 0}, {0, 27.6, 30}, 49);
    T_FAR = 190;
    AMB_SKY = GREEN * v3(2.09, 1.87, 3.16);
    AMB_GND = GREEN * v3(.24, .36, .86);
    FOG_AMB = GREEN * v3(.094, .46, 1.15);
    FOG_S = .014;
    FOG_H = 38;
    AO_DIST = 3.8;
    LIGHT_CUT = .046;
    VIGN = .59;
    EXPOSURE = .67;
    BLOOM = .92;
    DENOISE = 1.46;
    ravine();
    trunk_line();
    station();
}
