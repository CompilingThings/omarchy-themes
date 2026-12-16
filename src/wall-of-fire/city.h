// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The Wall of Fire kit: the fire itself (a glowing medium along the line z = 0),
// the data towers with their setbacks, ledges, piers, roof gear and masts, the
// window surface, the wet ground and the avenue, the gate with its number, the
// traffic (streams of light, bursts where a stream is dropped), embers and
// boards with words. Metres. The outside is +z, the protected city is -z, the
// avenue runs along x = 0.
#pragma once
#include "pass.h"

enum { M_TOWER = 60 };
static const V3 WA = {1, 0, 0}, WN = {0, 0, 1}; // along the wall, the way it faces (outwards)
static inline V3 wpt(float xw, float y, float zw) {
    return v3(xw, y, zw);
}

// ---------- colours (all mixed from the palette)
static const V3 FIREC = mix(ORANGE, RED, .25f) * mix(ORANGE, YELLOW, .3f) *
                        1.6f; // the light the fire throws (two palette colours multiplied: a deeper orange)
static const V3 GATEC = mix(BCYA, CYAN, .4f); // the open gate and what may pass
static const V3 OKC = mix(BCYA, CYAN, .3f);
static const V3 DENYC = mix(BMAG, FG, .25f);         // traffic that will be turned away
static const V3 CONC = mix(MUTED, BROWN, .3f) * .5f; // tower concrete
static const V3 HOTC = mix(FG, BYEL, .6f);

// ---------- helpers
static void gl(V3 col) {
    pen(M_GLOW, BG);
    penEmis = col;
}
static void gline(V3 a, V3 b, float r, V3 col) {
    gl(col);
    rcone(a, b, r, r);
}
// a board with a word: c centre, n the way it faces. style 2 = letters of light (lit). flags: 2 = capitals
// and figures only. size = metres per font unit (0 fits)
static int plate(V3 c, V3 n, float hw, float hh, const char *txt, V3 col, int style, V3 lit = v3(0, 0, 0),
                 int flags = 0, float border = 0, float th = .012f, float size = 0) {
    pen(M_TEXT, col, .03f, .5f);
    penPar = txt_id(txt);
    penEmis = lit;
    int i = boxF(c, v3(hw, hh, th), cross(UP, n), UP, n);
    prims[i].cut = style;
    prims[i].cutA = flags;
    prims[i].cutB = size;
    prims[i].cutC = 0;
    prims[i].cutD = border;
    return i;
}
static float word_w(const char *txt, float size) {
    int id = txt_id(txt);
    return runs[id].w * size;
}
// letters of light on a thin dark board; h = the height of a capital letter in metres. returns the width used
static float word(V3 c, V3 n, const char *txt, float h, V3 lit, bool caps = false, V3 back = v3(0, 0, 0)) {
    float sz = h / 7.2f;
    float w = word_w(txt, sz);
    plate(c, n, w * .5f + h * .25f, h * .85f, txt, back, 2, lit, caps ? 2 : 0, 0, h * .03f, sz);
    return w;
}

// ---------- the fire
// Its colours: Ristretto's red, orange and yellow are pale, so the body of the fire uses each of them
// multiplied by itself (the same hue, darker and deeper); only the hottest core is the plain pale yellow.
static inline V3 deep(V3 c, float k = 1) {
    return mix(c, v3(c.x * c.x, c.y * c.y, c.z * c.z), k);
}
static const V3 F_DARK = deep(mix(RED, BROWN, .3f)), F_MID = deep(mix(ORANGE, RED, .3f), .85f),
                F_HOT = deep(mix(YELLOW, ORANGE, .3f), .6f);
static float FH = 400, FIRE_I = 1, FIRE_X = 2600, FIRE_FINE = .14f, FIRE_COOL = 0, FIRE_EDGE = .11f,
             FIRE_BASE = .46f, FIRE_FALL = .74f, FIRE_SCALE = 1,
             FIRE_THICK = 1; // FIRE_THICK < 1: a thinner sheet of flame, crisper from close by   // FIRE_BASE
                             // lower = dark gaps between the tongues down to the foot   // height, strength,
                             // half length, fine detail, FIRE_COOL > 0 keeps the white core down
struct Gap {
    float x, y, hw, hh;
};
static std::vector<Gap> gaps;
static inline float gapmask(float x, float y) {
    float m = 1;
    for (auto &g : gaps) {
        float d = fmaxf(fabsf(x - g.x) - g.hw, fabsf(y - g.y) - g.hh);
        m = fminf(m, sm(-3, 7, d));
    }
    return m;
}
// Each flame sheet is a separate depth sample of the wall. Curl the
// coordinates from the plume scale down to eddies a few pixels wide.
// Rotating the noise grid at each octave keeps the lattice out of the fire.
static inline float eddies(float x, float y, int octaves) {
    float a = .55f, s = 0;
    for (int i = 0; i < octaves; i++) {
        s += a * (n2(x, y) - .5f);
        float xp = 1.81f * x + .95f * y + 19;
        y = 1.81f * y - .95f * x - 31;
        x = xp;
        a *= .51f;
    }
    return s;
}
static V3 fire(V3 o, V3 d, float T, float &tr) {
    tr = 1;
    V3 radiance = {};
    if (fabsf(d.z) < 1e-5f)
        return radiance;
    float iz = 1.f / d.z;
    float center = -o.z * iz;
    float dz = FIRE_THICK * 17.f * fabsf(iz);
    if (center - dz >= T || center + dz <= 0)
        return radiance;
    // Smoke pools over the wall, with a burnt orange underside.
    V3 p = o + d * center;
    float h = p.y / FH;
    if (center > 0 && center < T && h > .17f && h < 2.2f && fabsf(p.x) < FIRE_X) {
        float ax = p.x / FH, ay = h;
        float shear = eddies(ax * 4.f, ay * 3.7f, 5);
        float density = eddies(4.1f * ax + 2 * shear, 4.8f * ay + shear, 7);
        float smoke =
            sm(3100, 1400, center) * sm(.17f, .64f, h) * sm(2.2f, .96f, h) * sm(-.22f, .31f, density);
        float under = sm(1.32f, .36f, h + .38f * shear - .35f * density);
        radiance += mix(mix(BG, MAGENTA, .28f) * .092f, F_MID * .23f, under) * smoke;
        tr -= .62f * smoke;
    }
    for (int layer = -1; layer <= 1; layer++) {
        float t = center + layer * dz;
        if (t <= 0 || t >= T)
            continue;
        p = o + d * t;
        if (p.y < 0 || p.y > FH * 1.45f || fabsf(p.x) > FIRE_X)
            continue;
        float cover = gapmask(p.x, p.y) * sm(FIRE_X, FIRE_X - 260, fabsf(p.x));
        if (cover <= 0)
            continue;
        float k = p.y / FH, offset = layer * 17.3f;
        float x = p.x * FIRE_SCALE * .019f, y = p.y * FIRE_SCALE * .0068f;
        k /= 1.f + .86f * eddies(x * .20f + 8, 2.34f, 3);
        if (k > 1.42f)
            continue;
        float drift = eddies(x * .42f + 15 + offset, y * .83f, 4);
        x += drift * 1.84f + offset - .21f * y;
        float u = eddies(x * 1.31f, y * 1.74f + 2.6f, 5);
        float v = eddies(x * 1.2f + 9.7f, y * 2.6f, 4);
        x += u * .83f;
        y += v * .21f;
        float curl = eddies(x * 4.3f + 9.7f, y * 6.8f + 8.f, 4);
        x += curl * .24f;
        y += curl * .075f;
        float shred = eddies(19 * x + 3.7f * curl, 14 * y + 3 * v, 4);
        x += shred * .052f;
        y += .016f * shred;
        float plume = eddies(x, y, 5);
        float fingers = eddies(x * 3.7f + 31.f, y * 2.3f - 3.f, 5);
        float filament = eddies(x * 15, y * 10.f, 4) + .32f * eddies(x * 58, y * 21, 3);
        float f =
            FIRE_BASE - .055f - k * FIRE_FALL + .86f * plume + .41f * fingers + FIRE_FINE * .54f * filament;
        if (layer != 0)
            f -= .105f;
        if (f < -.17f)
            continue;
        float body = sm(-.055f, FIRE_EDGE, f);
        float hot = sat(.078f + 2.24f * f + .42f * fingers + .22f * u + .27f * filament - .34f * FIRE_COOL);
        // At a fold we look along the flame. The bright whorl has a thin
        // hot lip, a hollow and a deeper red, translucent outer fringe.
        float fold = fabsf(f - .115f + .095f * fingers + .045f * filament);
        float rim = 1 - sm(.002f, .032f, fold);
        float lace = 1 - sm(0, .023f, fabsf(f + .046f + .046f * filament));
        float wisps = sm(-.16f, .01f, f) * sm(-.12f, .27f, filament + fingers);
        V3 ember = deep(F_MID);
        V3 gold = mix(deep(F_HOT), F_HOT, .42f);
        V3 c = mix(ember * .47f, F_MID * 1.36f, sm(.02f, .39f, hot));
        c = mix(c, gold * 2.6f, sm(.38f, .77f, hot));
        c = mix(c, HOTC * 4.25f, sm(.78f, 1.f, hot));
        float visibility = cover * sm(1.42f, .92f, k) * sm(3100, 1400, t);
        float weight = layer == 0 ? 1.f : layer == 1 ? .61f : .53f;
        float vein = 1 - sm(.0004f, .012f, fabsf(.23f - f + .16f * curl + .08f * filament));
        float wisp = 1 - sm(.0004f, .008f, fabsf(f + .065f + .126f * curl + .035f * shred));
        V3 emission =
            c * body + gold * (rim * (.33f + .86f * wisps) + .47f * lace * wisps) + ember * (.31f * wisps);
        emission += F_HOT * (vein * .95f + wisp * .5f) * (.12f + sm(-.15f, .25f, shred + filament));
        emission *= .91f + .46f * filament + .12f * shred;
        radiance += emission * (tr * weight * FIRE_I * visibility * expf(-fog_tau(o, d, t)));
        tr *= 1 - visibility * weight * (.75f * body + .1f * wisps);
    }
    return radiance;
}
static float FIRE_LY = 110, FIRE_BOUNCE = 0;
// a burner pylon at the foot of the fire: xw along the wall, h high. fine = seen from close: vents, pipes, a
// ladder, its port number on both faces
static float PORT_H = 3.6f;
static int PORT0 = 60;
static float BURNER_FINE = 0, BURNER_STEP = 62, BURNER_Z = 0;
static void burner(float xw, float h, const char *num, bool fine) {
    const V3 BC = mix(MUTED, BG, .35f) * .4f;
    size_t i0 = prims.size();
    pen(M_PANEL, BC, .05f, .5f);
    penPar = 5;
    box(v3(xw, h * .5f, 0), v3(7, h * .5f, 9));
    box(v3(xw, h + 2, 0), v3(9, 2, 11));
    box(v3(xw, 5, 0), v3(9, 5, 15));
    pen(M_PANEL, BC * .8f, .05f, .5f);
    penPar = 3;
    for (int s = -1; s <= 1; s += 2) {
        box(v3(xw, h * .3f, s * 11.f), v3(4, h * .3f, 2.5f));
        box(v3(xw, h * .585f, s * 9.8f), v3(2.4f, 1.2f, 1.2f));
    }
    // Ceramic cap, slotted manifold and trouble lights. The visible face of
    // each service riser looks away from the plane of the flame.
    if (len(v3(xw - cam.pos.x, 0, -cam.pos.z)) < 840) {
        for (int f : {-1, 1}) {
            auto at = [&](float x, float y, float z) { return v3(x + xw, y, z * f); };
            pen(M_LOUVRE, BC * .8f, .08f, .5f);
            penPar = .72f;
            box(at(0, h + 2, 11), v3(8.5f, 1.68f, .38f));
            box(at(0, h * .42f, 13.45f), v3(3.74f, h * .115f, .32f));
            pen(M_PANEL, BC, .08f, .47f);
            penPar = 2;
            for (float y : {h * .58f, h + 4, h - .42f})
                box(at(0, y, 0), v3(y > h - 1 ? 9.56f : 7.4f, .32f, 11.6f));
            for (int k = -3; k <= 3; k++) {
                float x = k * 2.4f;
                pen(M_TANK, BC, .1f, .43f);
                penPar = 1.45f;
                cyl(at(x, h + 4, 8.4f), at(x, h + 5.3f, 8.4f), .87f);
                gl(ORANGE * (.6f + h2(xw, k) * 2));
                cyl(at(x, h + 5.3f, 8.4f), at(x, h + 5.55f, 8.4f), .72f);
                gl(FIREC * (.22f + 1.7f * h2(k, xw)));
                box(at(x, h + 2.6f, 11.4f), v3(.87f, .13f, .05f));
            }
            for (int a : {-1, 1}) {
                pen(M_TANK, BC * 1.6f, .12f, .4f);
                penPar = 3.45f;
                cyl(at(a * 6.68f, 10, 9.2f), at(a * 6.68f, h - .8f, 9.2f), .82f);
                for (float y = 12; y < h - 1; y += 7.4f)
                    cyl(at(a * 6.68f, y, 9.2f), at(a * 6.68f, y + .45f, 9.2f), .98f);
                gline(at(5 * a, h * .61f, 10), at(5 * a, h * .89f, 10), .1f, FIREC);
                gline(at(a * 7.15f, 14, 4), at(a * 7.15f, h * .72f, 4), .13f, FIREC * .36f);
            }
            if (!fine)
                gline(at(-6, h - 1, 9.42f), at(6, h - 1, 9.42f), .22f, FIREC * 2);
        }
    }
    if (!fine) {
        move(i0, v3(0, 0, BURNER_Z));
        return;
    }
    for (int f = -1; f <= 1; f += 2) {
        pen(M_LOUVRE, BC * 1.1f, .05f, .5f);
        penPar = .5f;
        box(v3(xw, h * .45f, f * 9.15f), v3(3.2f, h * .09f, .2f));
        pen(M_TANK, BC * 1.3f, .1f, .35f);
        penPar = 4;
        for (int s = -1; s <= 1; s += 2) {
            cyl(v3(xw + s * 5.6f, 10, f * 9.7f), v3(xw + s * 5.6f, h, f * 9.7f), .55f);
            for (float y = 14; y < h - 2; y += 9)
                box(v3(xw + s * 5.6f, y, f * 9.5f), v3(.8f, .25f, .5f));
        }
        gline(v3(xw - 6.2f, h - .9f, f * 9.25f), v3(xw + 6.2f, h - .9f, f * 9.25f), .22f,
              mix(YELLOW, ORANGE, .5f) * 9);
        pen(M_PANEL, BC, .03f, .5f);
        box(v3(xw, h * .77f, f * 9.85f), v3(5.9f, PORT_H * .88f, 1.5f));
        word(v3(xw, h * .77f, f * 11.5f), v3(0, 0, f), num, PORT_H, mix(YELLOW, ORANGE, .4f) * 9, true,
             BC * .25f);
        pen(M_PLAIN, BC * 1.4f, .08f, .4f);
        for (int s = -1; s <= 1; s += 2)
            cyl(v3(xw + s * .6f - 3.6f, 10, f * 9.3f), v3(xw + s * .6f - 3.6f, h * .42f, f * 9.3f), .07f);
        for (float y = 10.6f; y < h * .42f; y += .9f)
            cyl(v3(xw - 4.2f, y, f * 9.3f), v3(xw - 3.0f, y, f * 9.3f), .05f);
        gl(mix(RED, ORANGE, .3f) * 14);
        for (int s = -1; s <= 1; s += 2)
            sph(v3(xw + s * 8.2f, h + 4.4f, f * 10.2f), .35f);
        pen(M_PLAIN, BC, .05f, .5f);
        for (int s = -1; s <= 1; s += 2) {
            box(v3(xw, 10.2f, f * 14.8f + 0), v3(9, .2f, .2f));
        }
    }
    move(i0, v3(0, 0, BURNER_Z));
}
// the fire as a medium, the lamps that stand in for its light, its plinth and burners
static void fire_wall(float lampI = 6.0e4f, float lampStep = 125, float lampX = 1125, bool burners = true) {
    EMIT = fire;
    for (float xw = -lampX; xw <= lampX + 1; xw += lampStep) {
        if (fabsf(xw) < 60)
            continue;
        lamp(wpt(xw, FIRE_LY, 10), FIREC * lampI, norm(v3(0, -.75f, 1)), .06f, .5f, 26);
        lamp(wpt(xw, FIRE_LY, -10), FIREC * lampI, norm(v3(0, -.75f, -1)), .06f, .5f, 26);
    }
    // what the lit ground throws back at the wall's own foot: a low warm wash on the burners
    if (FIRE_BOUNCE > 0)
        for (float xw = -lampX; xw <= lampX + 1; xw += lampStep)
            lamp(v3(xw + lampStep * .5f, 14, 95), FIREC * FIRE_BOUNCE, norm(v3(0, .15f, -1)), .2f, .7f, 10);
    if (!burners)
        return;
    pen(M_STONE, mix(MUTED, BG, .4f) * .35f, .02f, .8f);
    penPar = 6;
    if (gaps.empty())
        box(v3(0, 7, 0), v3(FIRE_X, 7, 13));
    else {
        box(v3(-FIRE_X * .5f - 37, 7, 0), v3(FIRE_X * .5f - 37, 7, 13));
        box(v3(FIRE_X * .5f + 37, 7, 0), v3(FIRE_X * .5f - 37, 7, 13));
    }
    // Continuous return ducts and access galleries, broken at the portal.
    for (int k = -36; k < 36; k++) {
        float x = 24 * k + 12.f;
        if (!gaps.empty() && fabsf(x) < 80)
            continue;
        int s = cam.pos.z > 0 ? 1 : -1;
        V3 base = v3(x, 0, 13 * s);
        pen(M_PANEL, CONC * .7f, .08f, .4f);
        penPar = 2;
        box(base + UP * 11, v3(12, .42f, 1.8f));
        box(base + UP * 6.1f, v3(.8f, 6.1f, 1.55f));
        pen(M_LOUVRE, CONC, .05f, .5f);
        penPar = .64f;
        box(base + UP * 6, v3(10, 3.4f, .8f));
        for (int i = 0; i < 3; i++) {
            V3 p = base + v3(0, 3 + i * 1.18f, s * 1.8f);
            pen(M_TANK, CONC, .1f, .33f);
            cyl(p - X * 12, p + X * 12, .51f);
        }
        V3 top = base + v3(0, 13.45f, s * .6f);
        gline(top - X * 10, top + X * 10, .17f, FIREC * (.48f + .8f * h1(k)));
        for (int a : {-1, 1}) {
            V3 light = base + v3(a * 10.5f, 10.4f, s * 1.64f);
            gline(light - X * .62f, light + X * .62f, .18f, BYEL * 2.6f);
        }
    }
    Rng R{4};
    int nb = int(2500 / BURNER_STEP);
    for (int i = -nb; i <= nb; i++) {
        float xw = i * BURNER_STEP + (R.f() - .5f) * (BURNER_STEP > 100 ? 0.f : 10.f);
        float h = 34 + 34 * R.f();
        if (fabsf(xw) < 86 && !gaps.empty())
            continue;
        bool fine = len(v3(xw - cam.pos.x, 0, -cam.pos.z)) < BURNER_FINE;
        char num[8];
        snprintf(num, 8, "%d", PORT0 - i);
        burner(xw, h, num, fine);
    }
}
static V3 SKYFIRE_DIR = {0, 0, -1};
static float SKYFIRE = 1;
static V3 fire_sky(V3 d, V3 c) {
    float y = fmaxf(d.y, 0);
    float hl = sqrtf(d.x * d.x + d.z * d.z) + 1e-6f;
    float az = sat(.5f + .5f * (d.x * SKYFIRE_DIR.x + d.z * SKYFIRE_DIR.z) / hl);
    float a = az * az;
    return c * .5f + (mix(ORANGE, RED, .4f) * (.10f * expf(-y * 5.f)) +
                      mix(BROWN, RED, .3f) * (.05f * expf(-y * 1.8f))) *
                         (a * SKYFIRE);
}

// ---------- surfaces
static V3 WIN_ALT = {1, 1, 1}; // the second window colour (scaled to the strength of the first)
static void city_surf(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < 60) {
        pass_surf(pr, h, p, rd, dist, s);
        return;
    }
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    float fw = dist * PXK;
    s.emis = {0, 0, 0};
    float fwg = fw / fmaxf(fabsf(dot(h.n, rd)), .15f);
    switch (pr.mat) {
    case M_TOWER: { // a tower face: floors of windows between piers. par = floor height, cutA = share lit,
                    // cutB = share in the second colour, cut = window style, cutD = bay width
        bool side = pr.type != BOX || h.face % 3 != 1;
        float uu = u + hu, vv = v + hv;
        float fh = pr.par > 0 ? pr.par : 3.4f;
        float grime = fbm2(uu * .15f + pr.seed, vv * .05f, 3);
        float streak = sm(.45f, .8f, fbm2(uu * 1.3f + pr.seed, vv * .06f, 3));
        s.alb = pr.col * (.7f + .6f * grime) * (1 - .3f * streak);
        s.refl = .03f;
        s.rough = .5f;
        if (!side) {
            float g = fmaxf(line_mask(u, 3.f, .12f, fwg), line_mask(v, 3.f, .12f, fwg));
            s.alb = s.alb * (.6f - .25f * g);
            break;
        }
        float bw = pr.cutD > 0 ? pr.cutD : 2.8f;
        int nb = std::max(1, (int)roundf(2 * hu / bw));
        bw = 2 * hu / nb;
        int style = pr.cut;
        int nf = std::max(1, (int)floorf(2 * hv / fh));
        int i = floorf(uu / bw), j = floorf(vv / fh);
        float fu = fr(uu / bw), fv = fr(vv / fh);
        float au = fwg * .6f / bw + 1e-3f, av = fwg * .57f / fh + 1e-3f;
        float wu0 = .17f, wu1 = .83f, wv0 = .26f, wv1 = .80f;
        if (style == 1) {
            wu0 = .03f;
            wu1 = .97f;
            wv0 = .36f;
            wv1 = .76f;
        } else if (style == 2) {
            wu0 = .30f;
            wu1 = .70f;
            wv0 = .10f;
            wv1 = .92f;
        }
        float win = sm(wu0 - au, wu0 + au, fu) * sm(wu1 + au, wu1 - au, fu) * sm(wv0 - av, wv0 + av, fv) *
                    sm(wv1 + av, wv1 - av, fv);
        if (j >= nf || j < 0)
            win = 0;
        float rowr = h2(j, pr.seed + 11);
        float litp = pr.cutA * (rowr > .86f ? 3.2f : rowr < .3f ? .12f : 1.f);
        float lit = h3(i, j, pr.seed) < litp ? 1.f : 0.f;
        float I = lum(pr.emis);
        V3 alt = WIN_ALT * (I / fmaxf(lum(WIN_ALT), 1e-4f));
        V3 c = h3(i, j, pr.seed + 9) < pr.cutB ? alt : pr.emis;
        float in = .25f + 1.25f * sq(h3(i, j, pr.seed + 3));
        float wy = (fv - wv0) / (wv1 - wv0), wx = (fu - wu0) / (wu1 - wu0);
        float mul = style == 2 ? 0 : line_mask(wx - .5f, style == 1 ? .25f : 1.f, .035f, au / (wu1 - wu0));
        float blind =
            h3(i, j, pr.seed + 77) < .3f ? (wy > .35f + .5f * h3(i, j, pr.seed + 78) ? .3f : 1.f) : 1.f;
        float room = (.5f + .5f * sm(.15f, .95f, wy)) * (.8f + .4f * n2(uu * 1.7f + j, vv * 1.1f));
        // Recessed glazing with a reveal, ceiling strip and equipment
        // silhouettes on some floors. Fade the details before subpixel size.
        float near = sm(.46f, .09f, fwg);
        if (near > 0 && win > 0) {
            float inset = fminf(fminf(wx, 1 - wx), fminf(wy, 1 - wy));
            float row = sm(.06f, .14f, wy) * sm(.94f, .87f, wy);
            float recess = sm(.018f, .105f, inset);
            float ceiling = sm(.07f, .015f, fabsf(wy - .84f)) * h2(i + pr.seed, j + 99);
            float rack = sm(.25f, .21f, fabsf(wx - .65f)) * sm(.40f, .34f, wy);
            room *= mixf(1, (.25f + .75f * recess) * (.8f + .2f * row) + .66f * ceiling, near);
            if (h3(i, j, pr.seed + 934) < .39f)
                room *= 1 - .75f * rack * near;
            s.alb *= 1 + .52f * near * sm(.04f, 0, fabsf(inset));
        }
        V3 det = c * (win * lit * in * room * blind * (1 - .7f * mul));
        float area = (wu1 - wu0) * (wv1 - wv0);
        V3 avg = mix(pr.emis, alt, pr.cutB) * (pr.cutA * .95f * area * .66f * .62f);
        float far = sm(fh * .3f, fh * 1.1f, fwg);
        s.emis = mix(det, avg, far);
        // piers and spandrels: joints, a shadow under each lintel
        float joint = fmaxf(line_mask(vv, fh, .07f, fwg), line_mask(uu, bw, .05f, fwg));
        s.alb = s.alb * (1 - .45f * joint * (1 - win));
        if (win > .01f) {
            float glassk = win * (1 - far);
            s.alb = mix(s.alb, pr.col * .22f, glassk);
            if (lit < .5f) {
                s.refl = mixf(s.refl, .42f, glassk);
                s.rough = mixf(s.rough, .02f, glassk);
            }
            float lint = sm(wv1 - .10f, wv1, fv);
            s.emis = s.emis * (1 - .5f * lint * (1 - far));
        } else if (style != 1) {
            float sh = sm(wv0 - .02f, wv0 - .10f, fv) * sm(wu0, wu0 + .02f, fu) * sm(wu1, wu1 - .02f, fu);
            s.alb = s.alb * (1 + .25f * sh * (1 - far));
        }
    } break;
    }
}
// the camera; proofs are rendered narrower than 3840, so their pixels cover more of a surface
static void cview(V3 pos, V3 target, float fov) {
    view(pos, target, fov);
    const char *w = getenv("WIDTH");
    if (w && atoi(w) > 0)
        PXK *= 3840.f / atoi(w);
}

// ---------- the ground: wet dark paving, the avenue with two lines of light
static float AVE_HW = 36, AVE_I = .5f, AVE_Z0 = -1e9f, AVE_Z1 = 1e9f;
static V3 AVE_COL = GATEC, STREET_COL = MAGENTA;
static float STREET_I = .03f, GND_REFL = 1, AVE_REFL = .2f, AVE_RIPPLE = .10f;
static void ground(V3 p, float dist, Surf &s) {
    float g = fbm2(p.x * .05f, p.z * .05f, 4), g2 = fbm2(p.x * .16f, p.z * .16f, 3);
    float wet = sm(.38f, .62f, g);
    s.alb = mix(BG, MUTED, .2f) * (.07f + .08f * g2);
    s.refl = mixf(.05f, .30f, wet) * GND_REFL;
    s.rough = 0;
    float fw = dist * PXK * 3;
    if (fabsf(p.x) < AVE_HW && p.z > AVE_Z0 && p.z < AVE_Z1) {
        float j = fmaxf(line_mask(p.x, 12.f, .10f, fw), line_mask(p.z, 24.f, .10f, fw));
        s.alb = s.alb * (1 - .5f * j);
        s.refl = AVE_REFL * (1 - .6f * j) * GND_REFL;
        s.rough = 0;
        s.n = norm(
            v3(0, 1,
               (fbm2(p.x * .03f + 9, p.z * .16f + 3, 3) - .5f) *
                   AVE_RIPPLE)); // ripples, so that what the wet avenue mirrors is drawn out and never grainy
        float d = fabsf(fabsf(p.x) - (AVE_HW - 4));
        float ln = 1 - sm(.22f, .3f + fw, d);
        s.emis = AVE_COL * (AVE_I * ln);
    } else {
        float ln = fmaxf(line_mask(p.x + 23, 46.f, .5f, fw), line_mask(p.z + 23, 46.f, .5f, fw));
        s.emis = STREET_COL * (STREET_I * ln);
        V3 along = norm(v3(cam.fwd.x, 0, cam.fwd.z));
        float a = dot(p, along), b = dot(p, cross(UP, along));
        float ripple = eddies(a * .22f, b * .018f, 3) * .026f;
        s.n = norm(UP + along * ripple);
    }
}

// ---------- towers
struct Tw {
    V3 col = CONC;
    V3 win = MAGENTA * 2;
    float lit = .16f, alt = .2f;
    int detail = 1;
    V3 beacon = mix(RED, ORANGE, .3f) * 22;
    float mast = .4f;
    const char *sign = nullptr;
    V3 signN = {0, 0, 1}, signC = {1, 1, 1};
};             // a word in letters of light on the roof, the way it faces, its colour
static V3 TOP; // the middle of the roof of the last tower built
// a mast of four legs with rings and braces, a beacon at its tip
static void lattice(V3 c, float h, float w, V3 col, V3 beacon) {
    pen(M_PLAIN, col, .05f, .5f);
    float wt = w * .18f;
    int nl = std::max(3, int(h / 7));
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            rcone(c + v3(sx * w, 0, sz * w), c + v3(sx * wt, h, sz * wt), .22f, .12f);
    for (int k = 1; k <= nl; k++) {
        float t = k / float(nl), t0 = (k - 1) / float(nl);
        float a = mixf(w, wt, t), b = mixf(w, wt, t0);
        float y = h * t, y0 = h * t0;
        V3 q[4] = {v3(-a, y, -a), v3(a, y, -a), v3(a, y, a), v3(-a, y, a)},
           q0[4] = {v3(-b, y0, -b), v3(b, y0, -b), v3(b, y0, b), v3(-b, y0, b)};
        for (int e = 0; e < 4; e++) {
            rcone(c + q[e], c + q[(e + 1) % 4], .09f, .09f);
            rcone(c + q0[e], c + q[(e + 1) % 4], .07f, .07f);
        }
    }
    rcone(c + v3(0, h, 0), c + v3(0, h + h * .22f, 0), .14f, .05f);
    gl(beacon);
    sph(c + v3(0, h + h * .22f + .5f, 0), .55f);
    sph(c + v3(wt * 1.5f, h * .55f, wt * 1.5f), .4f);
}
// a data tower: c = the middle of its foot, hw/hd half sizes, H height. A podium, one to three tiers that
// step back, ledges, corner piers, a parapet, roof gear and a mast. detail 0 = far away (shape only), 1 =
// middle distance, 2 = close
static void tower(V3 c, float hw, float hd, float H, uint32_t seed, const Tw &t) {
    Rng R{seed * 2654435761u + 17u};
    penSeed = seed * 13 + 1;
    int style = int(R.f() * 3) % 3;
    float fh = 3.f + 1.4f * R.f(), bw = 2.4f + 1.6f * R.f();
    if (style == 2)
        bw *= .62f;
    int nt = H > 110 ? 3 : H > 55 ? 2 : 1;
    float r0 = R.f();
    if (r0 < .25f && nt < 3)
        nt++;
    else if (r0 > .8f && nt > 1)
        nt--;
    float ph = fminf(H * .16f, 4 + 5 * R.f());
    pen(M_PANEL, t.col * .8f, .05f, .5f);
    penPar = 3;
    box(c + v3(0, ph * .5f, 0), v3(hw + 1.2f, ph * .5f, hd + 1.2f));
    if (t.detail >= 2) {
        V3 lc = t.win * (.6f / fmaxf(lum(t.win), 1e-3f)) * 5;
        for (int s = -1; s <= 1; s += 2) {
            gline(c + v3(-hw * .5f, ph - .6f, s * (hd + 1.25f)), c + v3(hw * .5f, ph - .6f, s * (hd + 1.25f)),
                  .12f, lc);
            gline(c + v3(s * (hw + 1.25f), ph - .6f, -hd * .5f), c + v3(s * (hw + 1.25f), ph - .6f, hd * .5f),
                  .12f, lc);
        }
    }
    float y = ph, w = hw, d = hd, ox = 0, oz = 0, rem = H - ph;
    for (int k = 0; k < nt; k++) {
        float th = k == nt - 1 ? rem : rem * (.48f + .22f * R.f());
        rem -= th;
        pen(M_TOWER, t.col * (.85f + .3f * R.f()), .04f, .5f);
        penEmis = t.win * (.7f + .6f * R.f());
        penPar = fh;
        int i = box(c + v3(ox, y + th * .5f, oz), v3(w, th * .5f, d));
        prims[i].cutA = t.lit * (.5f + R.f());
        prims[i].cutB = t.alt;
        prims[i].cut = style;
        prims[i].cutD = bw;
        float lw = .7f + .5f * R.f();
        pen(M_PANEL, t.col * .95f, .06f, .45f);
        penPar = 4;
        box(c + v3(ox, y + th + .3f, oz), v3(w + lw, .3f, d + lw));
        if (t.detail >= 1) {
            if (style != 1)
                for (int sx = -1; sx <= 1; sx += 2)
                    for (int sz = -1; sz <= 1; sz += 2)
                        box(c + v3(ox + sx * w, y + th * .5f, oz + sz * d), v3(.75f, th * .5f, .75f));
            else {
                box(c + v3(ox, y + th * .5f, oz + d), v3(.9f, th * .5f, .5f));
                box(c + v3(ox, y + th * .5f, oz - d), v3(.9f, th * .5f, .5f));
                box(c + v3(ox + w, y + th * .5f, oz), v3(.5f, th * .5f, .9f));
                box(c + v3(ox - w, y + th * .5f, oz), v3(.5f, th * .5f, .9f));
            }
            if (t.detail >= 2) {
                if (style == 2) {
                    int nfz = std::max(2, int(w / 3.2f)), nfx = std::max(2, int(d / 3.2f));
                    for (int f = 1; f < nfz; f++) {
                        float x = -w + 2 * w * f / nfz;
                        for (int sz = -1; sz <= 1; sz += 2)
                            box(c + v3(ox + x, y + th * .5f, oz + sz * (d + .2f)), v3(.16f, th * .5f, .4f));
                    }
                    for (int f = 1; f < nfx; f++) {
                        float z = -d + 2 * d * f / nfx;
                        for (int sx = -1; sx <= 1; sx += 2)
                            box(c + v3(ox + sx * (w + .2f), y + th * .5f, oz + z), v3(.4f, th * .5f, .16f));
                    }
                } else {
                    int nbelt = int(th / (fh * 5));
                    for (int b = 1; b <= nbelt; b++) {
                        float yy = y + floorf(th * b / (nbelt + 1) / fh) * fh;
                        box(c + v3(ox, yy, oz), v3(w + .35f, .22f, d + .35f));
                    }
                }
            }
        }
        y += th;
        if (k < nt - 1) {
            float nw = w * (.6f + .22f * R.f()), nd = d * (.6f + .22f * R.f());
            if (t.detail >= 1) {
                pen(M_PANEL, t.col * .9f, .05f, .5f);
                penPar = 2;
                for (int s = -1; s <= 1; s += 2) {
                    box(c + v3(ox, y + .9f, oz + s * (d + lw - .2f)), v3(w + lw, .6f, .2f));
                    box(c + v3(ox + s * (w + lw - .2f), y + .9f, oz), v3(.2f, .6f, d + lw));
                }
            }
            ox += (R.f() - .5f) * (w - nw) * 1.3f;
            oz += (R.f() - .5f) * (d - nd) * 1.3f;
            w = nw;
            d = nd;
        }
    }
    V3 top = c + v3(ox, y + .6f, oz);
    TOP = top;
    float rm = R.f(), r1 = R.f(), r2 = R.f(), r3 = R.f();
    if (t.detail >= 1) {
        pen(M_PANEL, t.col * .9f, .05f, .5f);
        penPar = 2;
        for (int s = -1; s <= 1; s += 2) {
            box(top + v3(0, .7f, s * (d + .3f)), v3(w + .5f, .7f, .2f));
            box(top + v3(s * (w + .3f), .7f, 0), v3(.2f, .7f, d + .5f));
        }
        pen(M_LOUVRE, t.col * 1.1f, .05f, .5f);
        penPar = .3f;
        box(top + v3(-w * .4f, 1.3f, d * .35f), v3(w * .3f, 1.3f, d * .3f));
        if (r1 > .4f) {
            pen(M_PANEL, t.col * .85f, .05f, .5f);
            penPar = 1.5f;
            box(top + v3(w * .45f, 1.f, -d * .4f), v3(w * .25f, 1.f, d * .28f));
        }
        if (r2 > .5f) {
            pen(M_TANK, t.col * 1.2f, .08f, .4f);
            penPar = 1.2f;
            float tr = fminf(w, d) * .22f;
            cyl(top + v3(w * .4f, 0, d * .45f), top + v3(w * .4f, tr * 1.8f, d * .45f), tr);
            dome(top + v3(w * .4f, tr * 1.8f, d * .45f), v3(tr, tr * .4f, tr));
        }
        if (r3 > .6f && t.detail >= 2) {
            pen(M_PLAIN, t.col * 1.6f, .1f, .4f);
            float dr = fminf(w, d) * .2f;
            cyl(top + v3(-w * .45f, 0, -d * .45f), top + v3(-w * .45f, 2.2f, -d * .45f), .25f);
            ell(top + v3(-w * .45f, 2.2f + dr * .4f, -d * .45f), v3(dr, dr * .45f, dr));
        }
        if (t.detail >= 2) {
            pen(M_PLAIN, t.col * .8f, .05f, .5f);
            strand({top + v3(-w * .1f, .25f, d * .35f), top + v3(w * .1f, .25f, d * .3f),
                    top + v3(w * .2f, .25f, -d * .4f)},
                   .18f);
        }
    }
    if (t.sign) {
        V3 n = t.signN, r = cross(n, UP);
        float half = fabsf(n.z) > .5f ? w : d, off = fabsf(n.z) > .5f ? d : w;
        float sh = fminf(4.6f, 1.7f * half / (word_w(t.sign, 1 / 7.2f) + .5f));
        V3 c = top + n * (off - .5f) + UP * (sh * 1.5f + 1.4f);
        pen(M_PLAIN, t.col * 1.2f, .05f, .5f);
        for (int s = -1; s <= 1; s += 2) {
            cyl(top + n * (off - .9f) + r * (s * half * .7f), c + r * (s * half * .7f) - n * .4f, .14f);
            rcone(c + r * (s * half * .7f) - n * .4f, top + n * (off - 4) + r * (s * half * .7f), .08f, .08f);
        }
        float ww = word(c, n, t.sign, sh, t.signC, false, t.col * .2f);
        pen(M_PLAIN, t.col * 1.2f, .05f, .5f);
        boxF(c - UP * (sh * .95f) - n * .2f, v3(ww * .5f + sh * .3f, .12f, .2f), r, UP, n);
        boxF(c + UP * (sh * .95f) - n * .2f, v3(ww * .5f + sh * .3f, .12f, .2f), r, UP, n);
    }
    if (rm < t.mast && !t.sign) {
        float mh = 8 + 26 * R.f() * (H > 60 ? 1.f : .6f);
        if (t.detail >= 1 && H > 70 && r1 > .55f)
            lattice(top + v3(0, 0, 0), mh + 12, fminf(w, d) * .3f + 1, t.col * 1.2f, t.beacon);
        else {
            pen(M_PLAIN, t.col * 1.1f, .05f, .5f);
            float mx = (r2 - .5f) * w * .8f, mz = (r3 - .5f) * d * .8f;
            rcone(top + v3(mx, 0, mz), top + v3(mx, mh, mz), .34f, .1f);
            if (t.detail >= 1) {
                box(top + v3(mx, mh * .62f, mz), v3(1.3f, .07f, .07f));
                box(top + v3(mx, mh * .8f, mz), v3(.07f, .07f, .9f));
            }
            gl(t.beacon);
            sph(top + v3(mx, mh + .5f, mz), .5f + .2f * r1);
        }
    }
}
// made-up neutral words for roof signs
static const char *SIGNS[] = {"node 7", "rack 12", "eth0",   "cache", "relay", "proxy", "dns",
                              "ntp",    "mail",    "host 3", "core",  "mesh",  "loop",  "hub 9",
                              "link",   "data",    "swap",   "sync",  "tty1",  "log"};
static inline int lod(V3 c, float nearD = 260, float midD = 900) {
    float d = len(v3(c.x - cam.pos.x, 0, c.z - cam.pos.z));
    return d < nearD ? 2 : d < midD ? 1 : 0;
}

// ---------- the gate on the avenue: two pylons and a lintel edged with light, its number above, on both
// faces
static const float GATE_HW = 47, GATE_H = 100;
static float GATE_LAMP = 5e4f, GATE_WASH = 6e3f;
static void gate(const char *num = "443", float I = 1, bool lamps = true) {
    const V3 gc = GATEC * I, shell = mix(MUTED, BG, .25f) * .62f, metal = shell * 1.6f;
    const V3 pilot = mix(ORANGE, YELLOW, .5f), green = mix(BCYA, GREEN, .42f) * I;
    gaps.push_back({0, 42, GATE_HW, 58});
    auto panel = [&](float scale, float pitch = 3) {
        pen(M_PANEL, shell * scale, .075f, .4f);
        penPar = pitch;
    };
    for (int s : {-1, 1}) {
        float x = s * 58.f;
        panel(1, 5.5f);
        box(v3(x, 62, 0), v3(11, 62, 22));
        box(v3(x, 4, 0), v3(14, 4, 26));
        box(v3(x, 128, 0), v3(8, 4, 17));
        box(v3(x, 136, 0), v3(5, 4, 12));
        panel(.8f);
        box(v3(x + s * 13.f, 34, 0), v3(3, 34, 15));
        box(v3(x + s * 17.5f, 18, 0), v3(2.5f, 18, 10));
        box(v3(x, 132, 0), v3(8.4f, .4f, 17.5f));
        pen(M_PLAIN, metal, .06f, .4f);
        rcone(v3(x, 140, 0), v3(x, 166, 0), .5f, .15f);
        box(v3(x, 152, 0), v3(2, .1f, .1f));
        gl(mix(RED, ORANGE, .3f) * 12);
        sph(v3(x, 166.7f, 0), .8f);
        for (int f : {-1, 1}) {
            auto at = [&](float dx, float y, float z) { return v3(x + s * dx, y, f * z); };
            // Armoured uprights either side of the inspection windows.
            for (int side : {-1, 1}) {
                float dx = side * 6.8f;
                panel(1.3f);
                box(at(dx, 53, 22.8f), v3(1.4f, 45, 1.2f));
                pen(M_TANK, metal, .12f, .36f);
                penPar = 2;
                cyl(at(dx + side * 2, 8, 23), at(dx + side * 2, 99, 23), .46f);
            }
            for (int j = 0; j < 4; j++) {
                float y = 19.2f + j * 22.f;
                pen(M_LOUVRE, shell * .82f, .08f, .46f);
                penPar = .63f;
                box(at(0, y - 2, 22.25f), v3(4.7f, 5.5f, .4f));
                // Three slits framed by fins, with a projecting service gallery.
                for (int l = -1; l <= 1; l++) {
                    gl((l == 0 ? green : gc) * ((j == 1 || j == 3) ? 2.6f : 4.f));
                    box(at(1.55f * l, y - 2, 22.75f), v3(l == 0 ? .45f : .24f, 4.3f, .15f));
                }
                panel(1.2f);
                box(at(0, y + 4, 23), v3(10.5f, .48f, 2.8f));
                box(at(0, y + 6.6f, 22.4f), v3(5.1f, 1.9f, .42f));
                gline(at(-7.7f, y + 3.7f, 25.8f), at(7.7f, y + 3.7f, 25.8f), .21f, gc * 5);
                for (int k = -4; k <= 4; k++) {
                    pen(M_PLAIN, metal, .08f, .42f);
                    cyl(at(k * 2.5f, y + 4, 25.5f), at(k * 2.5f, y + 5.8f, 25.5f), .065f);
                    gl((k == 4 ? pilot : green) * (.5f + 4 * h2(k + 5, j + s)));
                    box(at(k, y + 6.6f, 22.9f), v3(.34f, .63f, .12f));
                }
                pen(M_PLAIN, metal, .08f, .42f);
                cyl(at(-10, y + 5.8f, 25.5f), at(10, y + 5.8f, 25.5f), .085f);
            }
            // The two luminous edges mark the near and far mouths of the tunnel.
            gline(at(-11.5f, 0, 23), at(-11.5f, 99.5f, 23), .83f, gc * 19);
            gline(at(11.5f, 8, 23), at(11.5f, 124, 23), .41f, gc * 7.5f);
            gline(at(-7, 130, 17.1f), at(7, 130, 17.1f), .3f, gc * 4);
            if (lamps) {
                lamp(at(0, 5, 36), gc * GATE_WASH, v3(0, 1, -f * .5f), .2f, .7f, 2);
                panel(1, 1);
                box(at(0, .8f, 33), v3(2.2f, .8f, 1.4f));
                gline(at(-1.6f, 1.78f, 33), at(1.6f, 1.78f, 33), .22f, gc * 11);
            }
        }
    }

    // Successive illuminated ribs carry the eye into the opening.
    panel(1, 6);
    box(v3(0, 112, 0), v3(GATE_HW, 12, 22));
    box(v3(0, 126, 0), v3(50, 2, 19));
    for (int k = -2; k <= 2; k++) {
        float z = k * 8.f;
        panel(.88f);
        box(v3(0, 99, z), v3(47, 1, 1.1f));
        for (int s : {-1, 1}) {
            box(v3(s * 46.f, 50, z), v3(1, 50, 1.1f));
            beam(v3(s * 45.8f, 89, z), v3(s * 36.8f, 98, z), .9f, 1.1f);
        }
        for (int s : {-1, 1}) {
            gline(v3(s * 44.8f, 6, z), v3(s * 44.8f, 89, z), .18f, gc * 4);
            gline(v3(s * 44.8f, 89, z), v3(s * 36, 97.8f, z), .18f, gc * 4);
            for (int j = 0; j < 3; j++) {
                float x0 = s * (4 + 11 * j);
                gline(v3(x0, 97.8f, z), v3(x0 + s * 8, 97.8f, z), .16f, gc * 2.7f);
            }
        }
    }
    for (int f : {-1, 1}) {
        V3 n = v3(0, 0, f);
        gline(v3(-46.5f, 99.5f, f * 23.f), v3(46.5f, 99.5f, f * 23.f), .83f, gc * 19);
        gline(v3(-69.5f, 124, f * 23.f), v3(69.5f, 124, f * 23.f), .41f, gc * 7.5f);
        panel(1.45f);
        box(v3(0, 112, f * 22.9f), v3(24, 10.2f, 1));
        plate(v3(0, 112, f * 24.f), n, 22.6f, 9.2f, num, mix(BG, MUTED, .2f) * .08f, 2, gc * 21, 2, 0, .25f,
              1.78f);
        for (int s : {-1, 1}) {
            pen(M_LOUVRE, shell * .9f, .08f, .46f);
            penPar = .66f;
            box(v3(s * 46.f, 111, f * 22.5f), v3(18, 6.5f, .55f));
            for (int k = 0; k < 7; k++) {
                float x = s * (29.f + 5.6f * k);
                panel(1.3f);
                box(v3(x, 111, f * 23.5f), v3(.95f, 7, .64f));
                gline(v3(x, 107, f * 24.2f), v3(x, 115, f * 24.2f), .21f, gc * (k % 3 == 0 ? 6.f : 2.8f));
            }
            for (int k = 0; k < 15; k++) {
                gl(green * (.6f + 3 * h2(k, f + s)));
                box(v3(s * (28 + k * 2.6f), 120.6f, f * 22.2f), v3(.95f, .72f, .25f));
            }
        }
        if (lamps)
            lamp(v3(0, 103, f * 34.f), gc * 2300, v3(0, .55f, -f), .23f, .8f, 3);
    }
    if (lamps)
        lamp(v3(0, 60, 0), gc * GATE_LAMP, v3(0, -1, 0), -2, -2, 8);
    for (int k = -1; k <= 1; k++)
        gline(v3(-46, .16f, k * 14.f), v3(46, .16f, k * 14.f), .17f, gc * 4);
}
// a lamp post of the avenue: a tapered pole on a block, a ring of light round a bright ball
static void ave_post(V3 q, float h, V3 gc, float lampI = 0) {
    const V3 PC = mix(MUTED, BG, .3f) * .4f;
    pen(M_PANEL, PC, .05f, .5f);
    penPar = 1;
    box(q + v3(0, .8f, 0), v3(1.1f, .8f, 1.1f));
    pen(M_PLAIN, PC, .1f, .35f);
    rcone(q + v3(0, 1.6f, 0), q + v3(0, h - 1.6f, 0), .42f, .22f);
    for (float y = h * .3f; y < h - 3; y += h * .3f)
        cyl(q + v3(0, y, 0), q + v3(0, y + .25f, 0), .5f);
    gl(gc * 9);
    ring(q + v3(0, h, 0), UP, 1.9f, .16f, 28);
    gl(gc * 30);
    sph(q + v3(0, h, 0), .95f);
    pen(M_PLAIN, PC, .1f, .35f);
    for (int k = 0; k < 3; k++) {
        float a = k * 2 * PI / 3;
        rcone(q + v3(0, h - 1.6f, 0), q + v3(cosf(a) * 1.9f, h, sinf(a) * 1.9f), .1f, .08f);
    }
    if (lampI > 0)
        lamp(q + v3(0, h, 0), gc * lampI, v3(0, -1, 0), -2, -2, 1);
}

// ---------- the traffic
// a stream: a thin thread with bright packets on it, from a to b, bowed by sag
static void stream(V3 a, V3 b, V3 col, float I, uint32_t seed, float sag = 0, float pr = .6f,
                   float dens = 1) {
    Rng R{seed * 77u + 5u};
    float L = len(b - a);
    int n = std::max(6, int(L / 40));
    std::vector<V3> pts;
    pts.push_back(a);
    for (int i = 1; i <= n; i++) {
        float t = i / float(n);
        pts.push_back(mix(a, b, t) + v3(0, sag * 4 * t * (1 - t), 0));
    }
    gl(col * (I * .07f));
    for (size_t i = 0; i + 1 < pts.size(); i++)
        rcone(pts[i], pts[i + 1], pr * .3f, pr * .3f);
    float s = R.f() * 40;
    while (s < L - 10) {
        float pl = 5 + 12 * R.f();
        float t0 = s / L, t1 = fminf((s + pl) / L, 1);
        V3 p0 = mix(a, b, t0) + v3(0, sag * 4 * t0 * (1 - t0), 0),
           p1 = mix(a, b, t1) + v3(0, sag * 4 * t1 * (1 - t1), 0);
        if (len(p0 - cam.pos) > 70) {
            gl(col * (I * (.6f + .8f * R.f())));
            rcone(p0, p1, pr * .55f, pr);
        }
        s += pl + (25 + 90 * R.f() * R.f()) / dens;
    }
}
#include "impacts.h"

// Catch the rising air in streaks of different depths and lengths.
// Keep the glass of the rule display and the lintel clear.
static bool masks_text(V3 p) {
    V3 a = p - cam.pos;
    float depth = dot(a, cam.fwd);
    if (depth <= 0)
        return true;
    float u = .5f + dot(a, cam.right) * cam.focal / depth * 9 / 16;
    float v = .5f - dot(a, cam.up) * cam.focal / depth;
    if (v < .025f)
        return true;
    if (cam.pos.x > 200 && u < .48f && u > .18f && v > .12f && v < .85f)
        return true;
    if (!gaps.empty() && cam.pos.x <= 200 && fabsf(u - .5f) < .14f &&
        fabsf(v - (cam.pos.z > 0 ? .55f : .25f)) < .05f)
        return true;
    return false;
}
static void embers(int n, float xhalf, int nearN = 90, uint32_t seed = 55, float size = 1) {
    Rng R{seed};
    auto coal = [&](V3 p, float r, float length) {
        if (masks_text(p))
            return;
        float light = .35f + R.f() * R.f() * 6.5f;
        V3 c = mix(F_MID, YELLOW, R.f());
        float sway = eddies(p.x * .019f, p.y * .023f, 2) * 1.85f;
        V3 up = norm(v3(sway + .6f * (R.f() - .5f), 1, R.f() - .45f));
        gl(c * light);
        rcone(p, p + up * length, .12f * r, r);
        if (length > r * 4) {
            gl(F_MID * light * .45f);
            rcone(p, p - up * length * .92f + X * (length * .17f), .12f * r, .01f * r);
        }
    };
    for (int i = 0; i < n; i++) {
        float x = (R.f() - .5f) * 2 * xhalf, y = 25 + FH * (.1f + 1.43f * R.f());
        float z = (R.f() < .5f ? -1 : 1) * (9 + sq(R.f()) * 115);
        float r = size * (.12f + .48f * sq(R.f()));
        coal(v3(x, y, z), r, r * (1 + 5 * sq(R.f())));
    }
    // Wind carries small groups of fragments together above one updraft.
    for (int i = 0; i < n / 13; i++) {
        V3 p = v3((R.f() - .5f) * 2 * xhalf, FH * (.17f + R.f() * .94f), (R.f() - .5f) * 84);
        float drift = .52f * (R.f() - .5f), span = 8 + R.f() * 36;
        int count = 5 + int(R.f() * 14);
        for (int k = 0; k < count; k++) {
            float y = span * R.f(), x = drift * y + (R.f() - .5f) * (.24f * y + 4);
            coal(p + v3(x, y, 4 * R.f()), size * (.06f + .18f * R.f()), size * (.25f + R.f() * 2.9f));
        }
    }
    for (int i = 0; i < nearN; i++) {
        V3 d = norm(cam.fwd + cam.right * ((R.f() - .5f) * 1.3f) + cam.up * ((R.f() - .5f) * .8f));
        float t = 90 + 450 * R.f();
        V3 p = cam.pos + d * t;
        if (p.y < 3)
            continue;
        float r = t * (.00024f + .00067f * R.f());
        coal(p, r, r * (3 + 8 * R.f()));
    }
}

// ---------- start: night, thin haze, the fire's colours in the air
static void city_init() {
    pass_init();
    USER_SURF = city_surf;
    GROUND_USER = ground;
    FOG_S = .00007f;
    FOG_H = 220;
    FOG_G = .35f;
    EXPOSURE = 1.0f;
    TOP_CALM = .5f;
    BLOOM = .6f;
    T_FAR = 9000;
    AO_DIST = 12;
    LIGHT_CUT = .05f;
    CLOUDS = .5f;
    STARS = .35f;
    CITY_GLOW = .6f;
    GLOW_DIR = norm(v3(0, 0, -1));
    AMB_SKY = mix(LBG, MAGENTA, .3f) * .07f;
    AMB_GND = mix(BROWN, ORANGE, .4f) * .035f;
    FOG_AMB = mix(mix(BROWN, RED, .3f), BG, .4f) * .03f;
    FOG_ALB = mix(FG, BYEL, .3f);
    WIN_ALT = mix(RED, MAGENTA, .5f);
    WHITE_TINT = mix(FG, BYEL, .5f) * 1.1f;
    SKY_USER = fire_sky;
}
