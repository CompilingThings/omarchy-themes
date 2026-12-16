// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The Root kit: everything the six pictures share. The surfaces (bark with strands
// of light and names grown into it, layered wet rock, lit panes with shelves, soft
// orbs, a terminal screen, disk platters), the lake, the mist, and the builders:
// rock walls laid ledge by ledge, the tree and its boughs, the hanging chambers,
// the device shapes, and world(), which puts the whole cavern together. Metres.
#pragma once
#include "glyphs.h"

enum { M_BARK = M_USER, M_ROCK, M_PANE, M_ORB, M_TTY, M_DISC, M_CUT, M_SEED };
static float PXK = .0005f; // size of a pixel at one metre (set by view())
static void view(V3 pos, V3 target, float fov) {
    set_camera(pos, target, fov);
    PXK = 1.f / (cam.focal * IMG_H);
}
static const V3 AMBER = mix(YELLOW, ORANGE, .45f), BARK = mix(BROWN, BG, .45f) * .20f,
                ROCKC = mix(BG, MUTED, .5f) * .36f, NAMEC = mix(FG, YELLOW, .5f);

// ---------- names grown into the wood
// A name lies in a flat frame (o = its middle, ux = reading direction, uy = up, n = towards the viewer) and is
// pressed through the limb that carries it, so it reads undistorted from where the picture is taken.
struct Inlay {
    V3 o, ux, uy, n;
    float sz, bold, mid, I;
    int id;
    V3 col;
    bool guard;
};
static std::vector<Inlay> inlays;
static int inlay_n(V3 o, V3 n, V3 ux, const char *txt, float sz, V3 col, float I = 10, float mid = 2.5f,
                   bool guard = true) {
    n = norm(n);
    ux = norm(ux - n * dot(ux, n));
    Inlay q;
    q.o = o;
    q.n = n;
    q.ux = ux;
    q.uy = cross(ux, n);
    q.sz = sz;
    q.bold = 1.f;
    q.mid = mid;
    q.I = I;
    q.id = txt_id(txt);
    q.col = col;
    q.guard = guard;
    inlays.push_back(q);
    return inlays.size();
}
// a name along a limb, turned to face the camera
static int inlay(V3 o, V3 along, const char *txt, float sz, V3 col, float I = 10, bool guard = true) {
    V3 c = norm(cam.pos - o), d = norm(along);
    V3 n = norm(c - d * dot(c, d));
    V3 ux = dot(d, cam.right) >= 0 ? d : -d;
    return inlay_n(o, n, ux, txt, sz, col, I, 2.5f, guard);
}
static inline bool inlay_eval(const Inlay &I, V3 p, V3 gn, float &d, float &x, float &y) {
    if (dot(gn, I.n) < .08f) return false;
    V3 q = p - I.o;
    // Project onto a common tangent plane so surface relief cannot buckle the baseline.
    float depth = fabsf(I.ux.y) < .001f && I.sz > 1.f ? 0.f : fminf(8.f, I.sz * 8.5f);
    V3 eye = cam.pos - p;
    q += eye * ((depth - dot(q, I.n)) / fmaxf(1, dot(eye, I.n)));
    float u = dot(q, I.ux), v = dot(q, I.uy);
    const Run &r = runs[I.id];
    x = u / I.sz + r.w * .5f;
    y = v / I.sz + I.mid;
    if (y < -3.9f || y > 9.4f || x < -1.9f || x > r.w + 1.9f) return false;
    d = txt_dist(r, x, y);
    return true;
}
// would something at P hide a name from the camera?
static bool blocks_name(V3 P, float pad = 1.6f) {
    for (const Inlay &I : inlays) {
        if (!I.guard) continue;
        float den = dot(P - cam.pos, I.n);
        if (den > -1e-4f) continue;
        float s = dot(I.o - cam.pos, I.n) / den;
        if (s < 1.0005f) continue; // P lies between the camera and the name's plane
        V3 Q = cam.pos + (P - cam.pos) * s - I.o;
        const Run &r = runs[I.id];
        float x = dot(Q, I.ux) / I.sz + r.w * .5f, y = dot(Q, I.uy) / I.sz + I.mid;
        if (x > -pad && x < r.w + pad && y > -2.6f - pad && y < 7.8f + pad) return true;
    }
    return false;
}

// ---------- surfaces
static float BED_F = .35f; // beds of rock per metre of height
static float STRAND_K = 1, NAME_K = 1, PANE_K = 1, BARK_K = 1, LIT_K = 7, LIT_W = 1.7f,
             MOSS = .8f; // a picture taken close up turns its lights down
#include "bark.h"
static void grove_surf(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    float fw = dist * PXK;
    s.emis = {0, 0, 0};
    float fwg = fw / fmaxf(fabsf(dot(h.n, rd)), .15f);
    switch (pr.mat) {
    case M_BARK:
        bark(pr, h, p, fw, s);
        break;
    case M_ROCK: { // rock in layers: bands, cracks, runs of water that shine. par = scale, cutA = how wet, emis
                   // = faint veins of light
        float sc = pr.par > 0 ? pr.par : .04f;
        V3 q = p * sc;
        float warp = fbm3(q * .7f + v3(3, 9, 1), 3);
        float yy = q.y * 4.f + warp * 3.f + (q.x + q.z) * .25f;
        float st = fbm2(yy, 1.7f, 4);
        float ln = n2(yy * 3.1f, 5.3f);
        float line = sm(.55f, .9f, 1 - fabsf(2 * ln - 1));
        float mott = fbm3(q * 4.3f + v3(1, 2, 3), 4);
        float rid = 1 - fabsf(2 * fbm3(q * 1.9f + v3(7, 1, 4), 4) - 1);
        float crack = sm(.9f, .975f, rid);
        float fd = sm(.3f, .06f, fw * sc * 40);
        float fine = fd > 0 ? fbm3(q * 40.f, 3) - .5f : 0;
        V3 alb = pr.col * (.5f + 1.0f * mott) * (.8f + .4f * st) * (1 - .22f * line) * (1 - .45f * crack) *
                 (1 + fd * .9f * fine);
        alb = mix(alb, alb * v3(1.25f, 1.0f, .8f), sm(.45f, .7f, fbm3(q * .8f + v3(2, 2, 9), 3)) * .6f);
        {
            float by = p.y * BED_F + warp * 2.2f + (p.x + p.z) * .012f;
            float fb = fr(by);
            float aa2 = fminf(.45f, fw * BED_F * 1.5f);
            float thin =
                h1((uint32_t)(int)floorf(by) * 7u + 3u); // beds: a dark joint, the lip above it lighter
            float jn = sm(.10f + aa2, .03f, fb) + sm(.90f - aa2, .97f, fb);
            float lip = sm(.10f, .2f + aa2, fb) * sm(.42f, .2f, fb);
            float k = sm(.9f, .3f, aa2 * 2.2f) * sat(1 - fabsf(h.n.y) * 1.2f);
            alb = alb * (1 - k * .6f * jn) * (1 + k * .5f * lip) * (1 + k * (.5f * thin - .25f));
        }
        V3 g = v3(n3(q * 9.f) - .5f, n3(q * 9.f + v3(7, 7, 7)) - .5f, n3(q * 9.f + v3(13, 1, 5)) - .5f);
        V3 g2 = v3(fbm3(q * 1.3f + v3(2, 5, 1), 3) - .5f, fbm3(q * 1.3f + v3(9, 3, 7), 3) - .5f,
                   fbm3(q * 1.3f + v3(4, 8, 2), 3) - .5f);
        V3 nn = s.n + g * .5f + g2 * .7f +
                UP * ((n2(yy * 3.1f + .2f, 5.3f) - n2(yy * 3.1f - .2f, 5.3f)) * 1.2f) + g * (crack * .8f);
        float wet = sm(.46f, .64f, fbm3(q * v3(1.6f, .3f, 1.6f) + v3(9, 2, 4), 3)) * pr.cutA;
        wet = fmaxf(wet, sm(6, 1, p.y) * sat(pr.cutA * 4));
        alb = alb * (1 - .5f * wet);
        s.refl = mixf(.012f, .32f, wet);
        s.rough = mixf(.9f, .17f, wet);
        if (wet > .5f) nn = mix(nn, s.n, .6f);
        if (pr.emis.x + pr.emis.y + pr.emis.z > 0) {
            float vv = 1 - fabsf(2 * fbm3(q * 1.1f + v3(5, 5, 5), 4) - 1);
            float m = sm(.95f, .985f, vv) * sm(.42f, .6f, fbm3(q * .5f, 2));
            s.emis = pr.emis * m;
        }
        s.alb = alb;
        s.n = norm(nn);
    } break;
    case M_PANE: { // the wall of a lit chamber: warm light behind shelves of small dark shapes (the files
                   // inside the folder)
        float nv = (v + hv) / (2 * hv);
        bool side = pr.type != BOX || h.face % 3 != 1;
        V3 e = pr.emis * (PANE_K * (.55f + .6f * nv));
        if (side) {
            float ry = nv * 3.f;
            int rj = floorf(ry);
            float fy = fr(ry);
            float bw = 2 * hu / 9.f;
            float bx = (u + hu) / bw;
            int bi = floorf(bx);
            float fx = fr(bx);
            float hgt = .3f + .55f * h3(bi, rj, pr.seed);
            bool has = h3(bi, rj, pr.seed + 3) < .72f;
            float a1 = fwg / (2 * hv / 3.f), a2 = fwg / bw;
            float book = has ? sm(hgt + a1, hgt - a1, fy) * sm(.07f - a1, .07f + a1, fy) *
                                   sm(.04f - a2, .04f + a2, fx) * sm(.96f + a2, .96f - a2, fx)
                             : 0;
            float shelf = sm(.07f + a1, .07f - a1, fy);
            float k = (1 - book * (.45f + .4f * h3(bi, rj, pr.seed + 7))) * (1 - .8f * shelf);
            k = mixf(k, .66f, sm(.25f, .7f, a2));
            V3 tint = h3(bi, rj, pr.seed + 11) < .3f ? mix(e, GREEN * lum(e), .6f) : e;
            e = mix(e, tint, book) * k;
        }
        s.emis = e * (g_depth ? .12f : 1);
        s.alb = INK;
        s.refl = 0;
    } break;
    case M_SEED:
    case M_ORB: {
        V3 q = h.lp;
        float face = sat(-dot(h.n, rd));
        float along = q.y;
        float az = atan2f(q.x, q.z);
        float ribs = cosf(az * 6 + along * 1.8f);
        float near = sm(1.5f, 6, pr.h.x / fw);
        float filament = sm(.91f, .999f, ribs) * near;
        float cap = sm(.74f, .90f, fabsf(along)) * near;
        float fire = expf(-sq((along + .25f) * 1.8f)) * sq(face);
        float gleam = sm(.90f, .995f, dot(h.n, norm(cam.up * .55f - cam.fwd * .7f - cam.right * .56f)));
        s.alb = {0, 0, 0};
        s.refl = 0;
        s.emis = pr.emis * ((.034f + .81f * fire + .12f * face * face + .29f * filament) * (1 - .88f * cap));
        if (pr.mat == M_SEED) s.emis *= 1 - .74f * sm(-.1f, .81f, along) * near;
        s.emis += WHITE_TINT * (near * gleam * .9f + .33f * fire * fire);
        if (!near) s.emis = pr.emis * (.17f + 1.28f * face * face * face);
    } break;
    case M_CUT: { // sawn wood: growth rings, a few of them alight
        V3 rel = p - pr.c;
        V3 rad = rel - pr.U * dot(rel, pr.U);
        float r = len(rad) / pr.h.x;
        float wob = fbm3(p * .35f, 3);
        float k = r * 17.f + wob * 2.4f;
        float ring = sm(.25f, .5f, fabsf(fr(k) - .5f) * 2);
        float cr =
            sm(.9f, .98f, 1 - fabsf(2 * fbm2(atan2f(dot(rad, pr.Wv), dot(rad, pr.Vv)) * 5.f, r * .7f, 3) - 1)) *
            sm(.2f, .6f, r);
        s.alb = pr.col * (.6f + .5f * ring) * (.8f + .4f * fbm3(p * 1.3f, 3)) * (1 - .7f * cr);
        s.rough = .6f;
        s.refl = .02f;
        int ki = floorf(k);
        if (pr.type == CYL && h.face == 1 && h1(ki * 31u + 7u) < .3f)
            s.emis = pr.emis * ((1 - ring) * (.4f + .8f * fbm3(p * .9f, 2)));
    } break;
    default:
        break;
    }
}

// ---------- the lake
struct UW {
    V3 a, b, col;
    float w;
};
static std::vector<UW> uws; // roots of light under the water: seen as a glow through it
struct Ring {
    float x, z, R, k;
};
static std::vector<Ring> rings; // ripples where something has just fallen in
static float UW_R = 0;
static void water(V3 p, float dist, Surf &s) {
    float g = fbm2(p.x * .02f, p.z * .02f, 3);
    s.alb = mix(BG, BLUE, .25f) * (.02f + .02f * g);
    s.refl = .52f;
    s.rough = .006f;
    s.fres = 1;
    float k = sm(1150, 60, dist) * .013f + .003f * sm(60, 5, dist);
    V3 nn = v3((fbm2(p.x * .25f, p.z * .6f, 3) - .5f) * k, 1,
               (fbm2(p.x * .25f + 7, p.z * .6f + 3, 3) - .5f) * k * 2);
    for (const Ring &R : rings) {
        float dx = p.x - R.x, dz = p.z - R.z;
        float d = sqrtf(dx * dx + dz * dz);
        if (d > R.R + 3) continue;
        float e = d - R.R;
        float wv = sinf(e * 5.f) * expf(-sq(e / 1.1f)) * R.k * sm(0, .5f, d);
        nn.x += dx / (d + 1e-3f) * wv;
        nn.z += dz / (d + 1e-3f) * wv;
    }
    s.n = norm(nn);
    if (UW_R > 0 && p.x * p.x + p.z * p.z < UW_R * UW_R) {
        V3 e = {0, 0, 0};
        float wob = 3.5f * (fbm2(p.x * .06f, p.z * .06f, 3) - .5f);
        for (const UW &r : uws) {
            float ex = r.b.x - r.a.x, ez = r.b.z - r.a.z, px = p.x - r.a.x, pz = p.z - r.a.z;
            float L2 = ex * ex + ez * ez;
            float t = sat((px * ex + pz * ez) / L2);
            float dx = px - ex * t, dz = pz - ez * t;
            float d = sqrtf(dx * dx + dz * dz) + wob;
            float ww = mixf(r.a.y, r.b.y, t);
            if (d > ww * 5) continue;
            float dd = d / ww;
            e += r.col * (mixf(1, r.w, t) * (expf(-dd * dd) + .22f * expf(-fabsf(dd) * .7f)));
        }
        float ca = .6f + .8f * fbm2(p.x * .35f + 11, p.z * .35f, 3);
        s.emis = e * ca;
    }
}

// ---------- mist over the lake: a thin glowing layer that takes the colours of the lights above it
static float MIST_E = 0, MIST_TOP = 18, MIST_R = 300, MIST_A = .0015f;
static V3 MIST_C1, MIST_C2, MIST_O = {0, 0, 0};
static float mist(V3 p, V3 &e) {
    if (p.y < 0 || p.y > MIST_TOP) return 0;
    float dx = p.x - MIST_O.x, dz = p.z - MIST_O.z;
    float f = expf(-(dx * dx + dz * dz) / (MIST_R * MIST_R));
    if (f < .02f) return 0;
    float n = fbm3(v3(p.x * .014f, p.y * .11f, p.z * .014f) + v3(3, 1, 7), 3);
    float d = sm(.36f, .72f, n) * sq(1 - p.y / MIST_TOP) * sm(0, 1.5f, p.y) * f;
    if (d <= 0) return 0;
    float c = n2(p.x * .006f + 5, p.z * .006f);
    e = mix(MIST_C1, MIST_C2, sm(.3f, .7f, c)) * (MIST_E * d);
    return d * MIST_A;
}
static bool mist_range(V3 o, V3 d, float &a, float &b) {
    if (fabsf(d.y) < 1e-5f) {
        if (o.y < 0 || o.y > MIST_TOP) return false;
        a = 0;
        b = MIST_R * 3;
        return true;
    }
    float t0 = (0 - o.y) / d.y, t1 = (MIST_TOP - o.y) / d.y;
    if (t0 > t1) std::swap(t0, t1);
    if (t1 <= 0) return false;
    a = fmaxf(t0, 0);
    b = fminf(t1, a + MIST_R * 4);
    return b > a;
}

static void grove_init() {
    font_init();
    USER_SURF = grove_surf;
    GROUND_USER = water;
    WHITE_TINT = FG * 1.53f;
    FIREFLY = 9;
    SHIN_MAX = 60;
}

// ---------- small builders
static void orb(V3 c, float r, V3 col) {
    pen(M_ORB, BG);
    penEmis = col;
    sph(c, r);
}
static void seed_light(V3 c, float r, V3 col, float tilt = 0) {
    pen(M_SEED, BG);
    penEmis = col;
    int i = ell(c, v3(.66f * r, 1.53f * r, .69f * r), h1(penSeed) * PI);
    rotA(i, c, cam.fwd, tilt);
}
static void gl(V3 col) {
    pen(M_GLOW, BG);
    penEmis = col;
}
static void rock_pen(V3 col = ROCKC, float sc = .04f, V3 vein = v3(0, 0, 0)) {
    pen(M_ROCK, col, .01f, .9f);
    penPar = sc;
    penEmis = vein;
}
static int wetset(int i, float wet) {
    prims[i].cutA = wet;
    return i;
}
// a block of rock: a convex solid round c, about hw x hh x hd, its long side along r; slab = flat on top like a
// ledge. The corners are spread over a ball, pushed in and out, and the whole block dips a little, so no two
// are alike
static int crag(V3 c, V3 r, float hw, float hh, float hd, uint32_t seed, float wet = .6f, bool slab = true) {
    Rng R{seed * 2654435761u + 11u};
    r = norm(v3(r.x, (R.f() - .5f) * .3f, r.z));
    V3 n = norm(cross(UP, r));
    V3 u = cross(r, n);
    if (u.y < 0) u = -u;
    n = norm(n + u * ((R.f() - .5f) * .3f));
    u = cross(r, n);
    if (u.y < 0) u = -u;
    V3 pts[16];
    const int N = 15;
    for (int k = 0; k < N; k++) {
        float z = 1 - 2 * (k + .5f) / N, a = k * 2.39996f + R.f() * .9f;
        float q = sqrtf(fmaxf(1 - z * z, 0));
        V3 d = v3(cosf(a) * q, z, sinf(a) * q);
        float y = slab ? fmaxf(-1.f, fminf(1.f, d.y * 1.9f)) : d.y;
        float m = .7f + .3f * R.f();
        pts[k] = c + r * (d.x * hw * m) + u * (y * hh * (slab ? 1 : m)) + n * (d.z * hd * m);
    }
    int i = hull(pts, N);
    prims[i].cutA = wet;
    return i;
}

// ---------- the cavern
static const V3 CAVE_C = {0, -40, 60}, CAVE_R = {600, 455, 700};
// distance from the cavern's axis to its wall, looking the way th points, at height y
static float wall_r(float th, float y) {
    float q = 1 - sq((y - CAVE_C.y) / CAVE_R.y);
    if (q < .0004f) q = .0004f;
    float k = sqrtf(q);
    float c = cosf(th) / (CAVE_R.x * k), s = sinf(th) / (CAVE_R.z * k);
    return 1 / sqrtf(c * c + s * s);
}
static V3 wall_p(float th, float y, float in = 0) {
    float r = wall_r(th, y) - in;
    return v3(CAVE_C.x + cosf(th) * r, y, CAVE_C.z + sinf(th) * r);
}
static V3 ROOF_O = {70, 400, -60};
static void cavern_rock(float keep_clear) {
    // the shell behind everything
    {
        rock_pen(ROCKC * .8f, .011f);
        int i = dome(CAVE_C, CAVE_R);
        prims[i].cutA = .5f;
    }
    Rng R{3};
    // the walls: great masses first, then ledges on them, every block a little in or out of line, so shelves
    // and overhangs form
    for (int pass = 0; pass < 2; pass++)
        for (float y = -10; y < 330;) {
            float hh = pass ? 9 + 13 * R.f() : 30 + 26 * R.f();
            int n = int((pass ? 40 : 17) - y * (pass ? .06f : .02f));
            float off = R.f() * 6.28f;
            for (int k = 0; k < n; k++) {
                if (pass && R.f() < .3f) continue;
                float th = off + (k + .25f + .5f * R.f()) * 2 * PI / n;
                float in =
                    (pass ? 22 : 4) + (pass ? 50 : 40) * R.f() * R.f() + 30 * sq(fbm2(th * 3.f, y * .01f, 3));
                V3 c = wall_p(th, y + hh, in);
                if (len(c - cam.pos) < keep_clear + (pass ? 0 : 60) || len(c - ROOF_O) < 170) continue;
                V3 t = v3(-sinf(th), 0, cosf(th));
                float hw = wall_r(th, y) * 2 * PI / n * (pass ? .4f + .5f * R.f() : .6f + .3f * R.f());
                rock_pen(ROCKC * (.75f + .5f * R.f()), .035f + .02f * R.f(),
                         R.f() < .3f ? mix(BLUE, CYAN, .4f) * .35f : v3(0, 0, 0));
                crag(c, t, hw, hh * (.9f + .5f * R.f()), pass ? 16 + 26 * R.f() : 45 + 40 * R.f(), R.s,
                     .35f + .5f * R.f(), pass ? R.f() < .7f : R.f() < .3f);
            }
            y += hh * (pass ? 1.7f : 1.25f);
        }
    // thin shelves on top of all that, some with threads of root hanging from their lips and cold crystals
    // growing on them
    for (float y = 2; y < 300;) {
        float hh = 2.2f + 4.5f * R.f();
        int n = int(64 - y * .1f);
        float off = R.f() * 6.28f;
        for (int k = 0; k < n; k++) {
            float a1 = R.f(), a2 = R.f(), a3 = R.f(), a4 = R.f(), a5 = R.f(), a6 = R.f();
            if (a1 < .45f) continue;
            float th = off + (k + .25f + .5f * a2) * 2 * PI / n;
            float in = 30 + 70 * a3 * a3 + 30 * sq(fbm2(th * 3.f, y * .01f, 3));
            V3 c = wall_p(th, y + hh, in);
            if (len(c - cam.pos) < keep_clear || len(c - ROOF_O) < 170) continue;
            V3 t = v3(-sinf(th), 0, cosf(th));
            V3 inw = v3(-cosf(th), 0, -sinf(th));
            float hw = wall_r(th, y) * 2 * PI / n * (.5f + .7f * a4), hd = 12 + 20 * a5;
            rock_pen(ROCKC * (.8f + .5f * a6), .05f);
            crag(c, t, hw, hh, hd, R.s, .5f + .5f * a5, true);
            if (a6 < .4f) {
                int m = 3 + int(a4 * 9);
                for (int j = 0; j < m; j++) {
                    V3 q = c + t * ((R.f() - .5f) * 1.4f * hw) + inw * (hd * .62f) - UP * (hh * .6f);
                    float L = 4 + 26 * R.f() * R.f();
                    pen(M_PLAIN, BARK * 1.2f, .02f, .7f);
                    rcone(q + UP * 2, q - v3(0, L, 0), .22f, .08f);
                    orb(q - v3(0, L + .3f, 0), .3f + .35f * R.f(),
                        mix(AMBER, GREEN, R.f() * .6f) * (3 + 4 * R.f()));
                }
            } else if (a6 > .72f) {
                V3 q = c + t * ((R.f() - .5f) * hw) + inw * (hd * .4f) + UP * (hh * .8f);
                V3 cc = mix(BLUE, CYAN, R.f()) * (1.6f + 2.2f * R.f());
                for (int j = 0; j < 5; j++) {
                    V3 d = norm(v3(R.f() - .5f, .6f + R.f(), R.f() - .5f));
                    gl(cc * (.6f + .8f * R.f()));
                    rcone(q + v3((R.f() - .5f) * 3, -1, (R.f() - .5f) * 3), q + d * (3 + 8 * R.f()),
                          .5f + .7f * R.f(), .06f);
                }
            }
        }
        y += hh * 2 + 3 + 8 * R.f();
    }
    // great piers that stand out from the wall, from the lake to the roof
    for (int k = 0; k < 13; k++) {
        float th = (k + .5f * R.f()) * 2 * PI / 13 + .2f;
        float in = 70 + 70 * R.f();
        float lean = (R.f() - .5f) * 40;
        float y = -8;
        float r0 = 34 + 26 * R.f();
        while (y < 400) {
            float hh = 16 + 20 * R.f();
            float f = 1 - .45f * sm(0, 160, y) + .6f * sm(200, 400, y);
            V3 c = wall_p(th + lean * y * 1e-5f, y + hh, in * (1 - .5f * sm(150, 380, y)));
            if (len(c - cam.pos) > keep_clear + r0 && len(c - ROOF_O) > 150) {
                rock_pen(ROCKC * (.7f + .5f * R.f()), .04f);
                crag(c + v3((R.f() - .5f) * 12, 0, (R.f() - .5f) * 12), v3(-sinf(th), 0, cosf(th)),
                     r0 * f * (.8f + .4f * R.f()), hh, r0 * f * (.8f + .4f * R.f()), R.s, .5f + .4f * R.f());
            }
            y += hh * 1.5f;
        }
    }
    // what hangs from the roof and stands in the lake
    for (int k = 0; k < 300; k++) {
        float a = R.f() * 2 * PI, rd = 60 + 520 * sqrtf(R.f());
        float x = CAVE_C.x + cosf(a) * rd, z = CAVE_C.z + sinf(a) * rd * 1.1f;
        float q = 1 - sq((x - CAVE_C.x) / CAVE_R.x) - sq((z - CAVE_C.z) / CAVE_R.z);
        if (q < .06f) continue;
        float yt = CAVE_C.y + CAVE_R.y * sqrtf(q);
        float L = 22 + 120 * R.f() * R.f(), r = 4 + 10 * R.f();
        if (len(v3(x - ROOF_O.x, 0, z - ROOF_O.z)) < 70) continue;
        rock_pen(ROCKC * (.55f + .3f * R.f()), .06f, R.f() < .25f ? mix(BLUE, CYAN, .4f) * .3f : v3(0, 0, 0));
        V3 tip = v3(x + (R.f() - .5f) * 5, yt - L, z + (R.f() - .5f) * 5);
        wetset(rcone(v3(x, yt + 8, z), tip, r, .35f), .85f);
        if (R.f() < .5f)
            wetset(
                rcone(v3(x + r * .8f, yt + 8, z + r * .3f), tip + v3(r * .9f, L * .45f, r * .4f), r * .6f, .3f),
                .85f);
    }
    for (int k = 0; k < 110; k++) {
        float a = R.f() * 2 * PI, rd = 215 + 420 * R.f();
        float x = cosf(a) * rd, z = CAVE_C.z + sinf(a) * rd;
        if (len(v3(x - cam.pos.x, 0, z - cam.pos.z)) < keep_clear + 20) continue;
        {
            float cl = len(v3(cam.pos.x, 0, cam.pos.z));
            float t = sat((x * cam.pos.x + z * cam.pos.z) / (cl * cl));
            if (len(v3(x - cam.pos.x * t, 0, z - cam.pos.z * t)) < 60) continue;
        } // nothing stands between the camera and the tree
        float L = 7 + 46 * R.f() * R.f(), r = 3 + 8 * R.f();
        rock_pen(ROCKC * (.6f + .3f * R.f()), .07f);
        if (R.f() < .55f) {
            wetset(rcone(v3(x, -4, z), v3(x + (R.f() - .5f) * 3, L, z + (R.f() - .5f) * 3), r, .5f), .8f);
            if (R.f() < .5f)
                wetset(rcone(v3(x + r, -4, z + r * .4f), v3(x + r * 1.2f, L * .5f, z + r * .5f), r * .7f, .4f),
                       .8f);
        } else if (rd > 470)
            crag(v3(x, L * .12f, z), v3(R.f() - .5f, 0, R.f() - .5f), r * 2.2f, L * .3f + 2, r * 1.6f, R.s, .8f,
                 false);
    }
}
// a root that climbs the cavern wall from the lake, forking as it goes; faint strands of light in it
static void wall_root(float th, float y0, float r, float len_, Rng &R, V3 vein, int depth = 0) {
    float y = y0;
    float dth = (R.f() - .5f) * .004f;
    V3 prev = wall_p(th, y, 8 + r);
    float s = 0, rp = r;
    for (int i = 0; i < 40 && s < len_ && y < 360; i++) {
        float st = 14 + 10 * R.f();
        y += st * (.75f + .25f * R.f());
        th += dth * st + (R.f() - .5f) * .03f;
        s += st;
        float r2 = fmaxf(r * (1 - .7f * s / len_), .45f);
        V3 q = wall_p(th, y, 6 + r2 + 10 * fbm2(th * 9, y * .03f, 2));
        pen(M_BARK, BARK * 1.3f, .01f, .85f);
        penEmis = vein;
        penPar = 5;
        int id = rcone(prev, q, rp, r2);
        prims[id].cutA = fminf(1.6f, .75f / rp);
        prims[id].cutC = rp > 1.5f ? 3 : 1;
        prims[id].cutD = s;
        if (rp <= 1.5f) prims[id].emis = vein * .35f;
        prev = q;
        rp = r2;
        if (depth < 2 && R.f() < .25f && r2 > 1.2f)
            wall_root(th, y, r2 * .65f, (len_ - s) * .8f, R, vein, depth + 1);
    }
}
static void cavern(float keep_clear = 70) {
    cavern_rock(keep_clear);
    Rng Rr{41};
    for (int k = 0; k < 46; k++) {
        float th = (k + Rr.f()) * 2 * PI / 46;
        wall_root(th, -3, 4.5f + 5.5f * Rr.f(), 170 + 220 * Rr.f(), Rr, AMBER * (2.2f + 2.2f * Rr.f()));
    }
}

// ---------- the tree
struct Tip {
    V3 p, col;
    int bough;
};
struct Hang {
    V3 p;
    float r;
    int bough;
};
static std::vector<Tip> tips;
static std::vector<Hang> hangs;
#include "wood.h"
static void limb(V3 p, V3 d, float L, float r, int depth, Rng &R, V3 leaf, int bough, float s0 = 0,
                 float lift = 1, const V3 *pre = nullptr, const Stem *base = nullptr) {
    int ns = depth >= 4 ? 4 : 3;
    V3 q = p;
    float rr = r;
    V3 vein = mix(VEIN_BASE, mix(leaf, YELLOW, .4f), sat(1 - depth / 5.f)) * (2.2f + .9f * depth);
    int N = strands_for(r);
    std::vector<V3> P{p};
    std::vector<float> Rr{r};
    bool cut = false;
    for (int i = 0; i < ns; i++) {
        V3 jit = v3(R.f() - .5f, R.f() - .5f, R.f() - .5f);
        d = norm(d + jit * .38f + v3(0, (depth <= 2 ? .14f : .03f) * lift, 0));
        V3 q2 = q + d * (L / ns);
        float r2 = rr * (i == ns - 1 ? .74f : .9f);
        if (r < 5 && (blocks_name(q2) || blocks_name(mix(q, q2, .5f)))) {
            cut = true;
            break;
        } // never grow across a name
        P.push_back(q2);
        Rr.push_back(r2);
        if (depth >= 3 && i > 0) hangs.push_back({mix(q, q2, .5f), rr, bough});
        q = q2;
        rr = r2;
        if (depth >= 2 && i < ns - 1 && R.f() < .65f) {
            V3 e1 = perp(d);
            float a = R.f() * 2 * PI;
            V3 sd = norm(d * .5f + (e1 * cosf(a) + cross(d, e1) * sinf(a)) + v3(0, .2f * lift, 0));
            limb(q, sd, L * .5f, rr * .5f, depth - 2, R, leaf, bough, 0, lift);
        }
    }

    // Run the parent down to a point inside the fork. The daughter
    // branches start below the collar and emerge at full thickness.
    if (P.size() > 1 && r > 2) {
        P.push_back(q + d * (rr * .55f));
        Rr.push_back(rr * .66f);
        P.push_back(q + d * (rr * .98f));
        Rr.push_back(.06f * rr);
    }
    if (base) {
        P.insert(P.begin(), base->path.begin(), base->path.end());
        Rr.insert(Rr.begin(), base->radii.begin(), base->radii.end());
        if (base->leader) {
            // Run the same fibres all the way up to the top of the crown.
            size_t start = prims.size();
            spline_wood(P, Rr, AMBER * 5.5f, 0, STRANDS_TRUNK, 1, base->tag, nullptr, 4, true);
            for (size_t i = start; i < prims.size(); i++) {
                Prim &w = prims[i];
                if (w.c.y < 90) w.tag = base->extra;
                w.emis = mix(w.emis, VEIN_BASE * 4.8f, sm(94, 166, w.c.y));
            }
        } else
            spline_wood(P, Rr, VEIN_BASE * 6.7f, 0, STRANDS_BOUGH, bough * 31 + 2, base->tag, nullptr, 4, false,
                        base->extra, true);
    } else if (P.size() > 1)
        spline_wood(P, Rr, vein, s0, N, R.s, 0, pre, r > 1.2f ? 3 : 2);
    if (cut) {
        if (P.size() > 1) tips.push_back({q, leaf, bough});
        return;
    }
    if (depth == 0) {
        tips.push_back({q, leaf, bough});
        return;
    }
    int nc = depth >= 4 ? 3 : 2 + (R.f() < .45f ? 1 : 0);
    float a0 = R.f() * 2 * PI;
    for (int c = 0; c < nc; c++) {
        float a = a0 + c * 2 * PI / nc + (R.f() - .5f) * .8f;
        V3 e1 = perp(d), e2 = cross(d, e1);
        float sp = .5f + .4f * R.f();
        V3 cd = norm(d + (e1 * cosf(a) + e2 * sinf(a)) * sp + v3(0, .08f * lift, 0));
        limb(q - cd * (rr * .68f), cd, L * (.68f + .16f * R.f()), rr * .72f, depth - 1, R, leaf, bough, 0,
             lift);
    }
}

#include "homes.h"
static void strand_to(V3 top, V3 c, float r = .14f) {
    pen(M_PLAIN, BARK * .7f, .02f, .7f);
    rcone(top, c, r, r);
}
#include "devices.h"
static void dev_small(V3 c, float r, V3 col, Rng &R) {
    int k = int(R.f() * 4);
    V3 a = norm(v3(R.f() - .5f, R.f() - .5f, R.f() - .5f)), b = perp(a), e = cross(a, b);
    if (k == 0) {
        pen(M_ORB, BG);
        penEmis = col;
        boxF(c, v3(r, r, r) * .8f, a, b, e);
    } else if (k == 1) {
        gl(col * .8f);
        ring(c, a, r * 1.2f, r * .22f, 10);
    } else if (k == 2) {
        pen(M_ORB, BG);
        penEmis = col;
        cyl(c - a * (r * .2f), c + a * (r * .2f), r * 1.1f);
    } else {
        pen(M_ORB, BG);
        penEmis = col;
        boxF(c, v3(r * 1.6f, r * .35f, r * .35f), a, b, e);
    }
}

// a falling light: its colour for how much of its fall is left (1 = just let go), and the thin tail it draws
// behind it
static V3 fall_col(V3 col, float life) {
    return mix(mix(RED, ORANGE, .35f) * .8f,
               mix(mix(ORANGE, col, .6f), mix(YELLOW, FG, .4f), sm(.55f, 1, life)), sm(.1f, .6f, life));
}
static void fall_tail(V3 p, float r, float L, V3 c, Rng &R) {
    float a = R.f() * 2 * PI;
    V3 prev = p;
    for (int i = 1; i <= 8; i++) {
        float t = i / 8.f;
        V3 q = p + UP * (t * L) + cam.right * (L * t * (-.18f + .16f * sinf(a + t * 3.8f)));
        gl(c * (.41f * sq(1 - t) + .008f));
        rcone(prev, q, r * (.12f - .10f * t), r * (.11f - .1f * t));
        prev = q;
    }
}

// ---------- the world
struct BoughSpec {
    const char *name;
    float az, el, y, r, L0, ns;
    V3 col;
    int depth;
    float L;
}; // ns = where along the first stretch the name sits
enum { B_HOME, B_ETC, B_VAR, B_DEV, B_BIN, B_TMP, B_OPT, B_MNT, B_USR, NBOUGH };
static const BoughSpec BSPEC[NBOUGH] = {{"home", 2.60f, .30f, 86, 9.5f, 62, 35, GREEN, 5, 38},
                                        {"etc", .42f, .36f, 90, 9.0f, 50, 29, YELLOW, 5, 38},
                                        {"var", .04f, .10f, 70, 9.0f, 56, 32, mix(ORANGE, RED, .35f), 5, 38},
                                        {"dev", 3.35f, .09f, 68, 9.0f, 109, 23, RED, 5, 32},
                                        {"bin", 5.15f, .70f, 94, 8.0f, 40, 24, CYAN, 5, 38},
                                        {"tmp", 5.75f, .20f, 80, 8.5f, 70, 36, mix(ORANGE, YELLOW, .6f), 5, 36},
                                        {"opt", 1.02f, .72f, 94, 8.0f, 40, 24, mix(BLUE, FG, .15f), 5, 38},
                                        {"mnt", 4.50f, .12f, 62, 9.0f, 86, 56, MAGENTA, 0, 0},
                                        {"usr", 1.57f, 1.45f, 104, 11.0f, 46, 28, BLUE, 5, 36}};
struct BoughGeo {
    V3 a, b, d;
    int tag;
};
static BoughGeo bough[NBOUGH];
static V3 trunk_at(float y) {
    const float ty[] = {-4, 10, 26, 48, 70, 92, 108}, tx[] = {0, 1, 3, 2, -1, -2, -2},
                tz[] = {0, 0, -1, -2, -1, 0, 0};
    for (int k = 0; k < 6; k++)
        if (y <= ty[k + 1]) {
            float t = sat((y - ty[k]) / (ty[k + 1] - ty[k]));
            return v3(mixf(tx[k], tx[k + 1], t), y, mixf(tz[k], tz[k + 1], t));
        }
    return v3(-2, y, 0);
}
static V3 bough_dir(int k) {
    const BoughSpec &B = BSPEC[k];
    return norm(v3(cosf(B.az) * cosf(B.el), sinf(B.el), sinf(B.az) * cosf(B.el)));
}
static V3 bough_at(int k, float s) {
    return trunk_at(BSPEC[k].y) + bough_dir(k) * (6 + s);
} // a point on the first stretch, s metres along it
static const char *DEV_NAME[] = {"null", "tty", "sda"};
static const V3 SCION_BARK = mix(MUTED, FG, .4f) * .30f, SCIONC = MAGENTA;
#include "graft.h"
struct WorldOpt {
    int scene = 1;
    unsigned names = ~0u;
    float tmp_fall = 1;
    bool houses = true;
    bool graft = true;
}; // names: one bit per bough, bit 16 the devices, bit 18 the "/" on the trunk
static const V3 TV = AMBER * 5.5f;
static void world(const WorldOpt &O) {
    // For views extending above the fork, continue directly into /usr.
    const bool high = O.scene == 1 || O.scene == 3 || O.scene == 5;
    Stem leader;
    // ---------- trunk and roots; "/" cut into the trunk
    {
        rock_pen(ROCKC * .6f, .06f, AMBER * .35f);
        wetset(ell(v3(0, -5, 0), v3(32, 7, 29)), .9f);
        Rng Ri{23};
        for (int k = 0; k < 70; k++) {
            float a = Ri.f() * 2 * PI, rd = 58 + 44 * Ri.f();
            rock_pen(ROCKC * (.6f + .4f * Ri.f()), .25f);
            float rs = 1.2f + 3.2f * Ri.f() * Ri.f();
            V3 q = v3(cosf(a) * rd, -rs * .19f, sinf(a) * rd);
            crag(q, v3(cosf(a + .7f), 0, sinf(a + .7f)), rs * 1.64f, rs * .65f, rs, 1003 + k, .96f, false);
            for (int j = 0; j < 4; j++) {
                V3 off = v3(Ri.f() - .5f, 0, Ri.f() - .5f) * rs * 2.7f;
                float w = rs * Ri.f() * .72f + .15f;
                crag(q + off, v3(sinf(a), 0, cosf(a)), w * 1.35f, w * .75f, w, j + 1100 + k * 4, .96f, false);
            }
        }
        V3 c = trunk_at(44);
        V3 n = norm(v3(cam.pos.x - c.x, 0, cam.pos.z - c.z));
        int tag = (O.names >> 18 & 1) ? inlay_n(c + n * 17, n, cross(n, UP), "/", 2.9f, NAMEC, 12, 3.25f) : 0;
        {
            std::vector<V3> P;
            std::vector<float> Rr;
            for (float y = -4; y <= 124.1f; y += 8) {
                P.push_back(trunk_at(y));
                Rr.push_back(15 + 16 * expf(-(y + 4) / 13.f) + 1.2f * sm(55, 95, y) - 15.8f * sm(95, 124, y));
            }
            if (high) {
                leader.leader = true;
                leader.extra = tag;
                for (size_t i = 0; i < P.size() && P[i].y <= 100; i++)
                    leader.add(P[i], Rr[i]);
            } else
                spline_wood(P, Rr, TV, 0, STRANDS_TRUNK, 1, tag, nullptr, 1, true);
        }
        // At the waterline the little forks are close enough to see
        // their individual ridges and their emergence from the buttress.
        bool shore = O.scene == 2 || O.scene == 5;
        Rng R{7};
        for (int k = 0; k < 12; k++) {
            float a = k * 2 * PI / 12 + (R.f() - .5f) * .35f;
            V3 d = v3(cosf(a), 0, sinf(a));
            float L = 72 + 39 * R.f();
            V3 sd = cross(d, UP);
            float sweep = (R.f() - .5f) * 19;
            V3 p0 = d * 19 + UP * (15.6f + 4 * R.f()) + sd * (sweep * .37f);
            V3 pm = d * (L * .34f) + UP * (7.8f + 3.6f * R.f()) + sd * sweep;
            V3 p1 = d * (L * .54f) + UP * (3.6f + 3.2f * R.f()) + sd * ((R.f() - .5f) * 13);
            V3 p2 = d * (L * .8f) + UP * .2f + sd * ((R.f() - .5f) * 17),
               p3 = d * (L * 1.1f) - UP * 4 + sd * ((R.f() - .5f) * 15);
            spline_wood({d * 7 + UP * 43, d * 12 + UP * 28, p0, pm, p1, p2, p3},
                        {2.5f, 4.4f, 6.8f, 5.7f, 3.7f, 2.3f, .56f}, TV, 0, 7, k * 13 + 20, 0, nullptr, 6, false,
                        0, true);
            for (int j : {-1, 1}) {
                float f = h2(k, j);
                V3 fork = pm + sd * (j * (6 + 3 * f)) + UP * (.9f + 2 * f);
                if (shore) {
                    V3 base = d * 12 + UP * 28;
                    V3 side = sd * j;
                    spline_wood({base, p0 + side * 2, fork, p1 + side * 8, p2 + side * 13 - UP * 2},
                                {.36f, 1.35f, 1.27f, .88f, .13f}, TV * .78f, 0, 3, 300 + k * 7 + j, 0, nullptr,
                                9, false, 0, true);
                    continue;
                }
                spline_wood(
                    {p0, mix(p0, fork, .39f) + UP * 1.2f, fork, p1 + sd * (j * 6), p2 + sd * (j * 13) - UP * 2},
                    {.65f, 1.8f, 2, 1.46f, .16f}, TV * .84f, 0, 3, 300 + k * 7 + j);
            }
            // under the water the root goes on as a line of light
            V3 e = p3 + d * (40 + 50 * R.f()) + sd * ((R.f() - .5f) * 40);
            uws.push_back({v3(p2.x, 2.6f, p2.z), v3(p3.x, 2.0f, p3.z), AMBER * 1.3f, 1});
            uws.push_back({v3(p3.x, 2.0f, p3.z), v3(e.x, 1.2f, e.z), AMBER * 1.3f, .25f});
            V3 e2 = e + norm(d + sd * (R.f() - .5f)) * (40 + 40 * R.f());
            uws.push_back({v3(e.x, 1.2f, e.z), v3(e2.x, .8f, e2.z), AMBER * .33f, 0});
            if (R.f() < .75f) {
                float sg = R.f() < .5f ? 1.f : -1.f;
                V3 q = p1 + d * (L * .3f) + sd * (sg * L * .25f) - v3(0, 7, 0);
                spline_wood({mix(pm, p1, .78f), p1, mix(p1, q, .5f) + v3(0, 1.5f, 0), q - UP * 2},
                            {.35f, 1.8f, 1.55f, .2f}, TV * .7f, 40, 3, k + 80, 0, &pm, 3, false, 0, shore);
                V3 e3 = q + norm(d + sd * sg) * (30 + 30 * R.f());
                uws.push_back({v3(q.x, 1.6f, q.z), v3(e3.x, .9f, e3.z), AMBER * .9f, 0});
            }
        }
        UW_R = 330;
    }
    // ---------- the great boughs: first the names (so that nothing is grown across them), then the wood

    for (int k = 0; k < NBOUGH; k++) {
        const BoughSpec &B = BSPEC[k];
        V3 d = bough_dir(k);
        V3 a = bough_at(k, 0), b = a + d * B.L0;
        bough[k] = {a, b, d, 0};
        if (!(O.names >> k & 1)) continue;
        V3 m = a + d * (B.ns + (k == B_DEV ? 2.3f : 0.f));
        float sz = B.r * (O.scene == 1 ? .153f : .132f);
        bool side = fabsf(dot(d, norm(cam.pos - m))) < .86f;
        if (k == B_USR) {
            V3 n = norm(v3(cam.pos.x - m.x, 0, cam.pos.z - m.z));
            bough[k].tag = inlay_n(m + n * B.r, n, cross(n, UP), B.name, sz * .66f, NAMEC, 10);
        } else if (side)
            bough[k].tag = inlay(m, d, B.name, sz, NAMEC, 10);

        if (k == B_DEV && side && (O.names >> 16 & 1))
            for (int j = 0; j < 3; j++)
                inlay(a + d * (49 + 24 * j), d, DEV_NAME[j], .84f, mix(NAMEC, ORANGE, .35f), 9);
    }
    for (int k = 0; k < NBOUGH; k++) {
        const BoughSpec &B = BSPEC[k];
        BoughGeo &G = bough[k];
        Rng R{(uint32_t)k * 17u + 5u};
        VEIN_BASE = mix(mix(YELLOW, ORANGE, .5f), B.col, k == B_MNT ? 0.f : .5f);
        V3 vein = VEIN_BASE * 6.7f;

        if (k == B_MNT && !O.graft) continue;
        LIMB_BARK = BARK;
        Stem stem;
        stem.tag = G.tag;
        stem.extra = k == B_DEV && G.tag && (O.names >> 16 & 1) ? 3 : 0;
        V3 side = norm(cross(G.d, UP)), rise = cross(side, G.d);
        stem.add(trunk_at(B.y) - rise * 4, B.r * .67f);
        stem.add(G.a - rise * 3, B.r * 1.32f);
        stem.add(G.a + G.d * 6 - rise * 1.6f, B.r * 1.24f);
        stem.add(G.a + G.d * 14 - side * .37f, B.r * 1.06f);
        for (int j = 2; j <= 6; j++) {
            float u = j / 7.f, s = B.L0 * u;
            // Keep a radius of straight wood between the collar and the
            // first turn. A tighter corner folds over the near-side grain.
            if (s < 14 + B.r || s > B.L0 - (k == B_MNT ? 16 : 6)) continue;
            V3 wave = rise * (1.18f * sinf(8 * u + k)) + side * (2.4f * sinf(7 * u + k));
            stem.add(G.a + G.d * s + wave, B.r * (1.05f - .17f * u + .05f * sinf(12 * u + k)));
        }
        if (high && k == B_USR) {
            stem = leader;
            stem.tag = G.tag;
            stem.add(G.a, 14);
            stem.add(G.a + G.d * 12 - side * 1.6f, 12.45f);
            stem.add(G.a + G.d * 26, 11.76f);
            stem.add(G.a + G.d * 36 + side * 1.1f, 10.72f);
        } else if (high && (k == B_OPT || k == B_BIN)) {
            // These offshoots start low in the crotch, then curl outwards.
            stem = Stem{};
            stem.add(trunk_at(71), 2.2f);
            stem.add(trunk_at(86) + G.d * 6, B.r * .82f);
            stem.add(G.a + G.d * 8, B.r * 1.13f);
            stem.add(G.a + G.d * 24, B.r * .94f);
        }
        if (!B.depth) {
            stem.add(G.b - G.d * 9, B.r * .88f);
            spline_wood(stem.path, stem.radii, vein, 0, STRANDS_BOUGH, k * 31 + 2, G.tag);
        } else {
            V3 d2 = norm(G.d + UP * (k == B_USR ? 0 : .22f));
            limb(G.b, d2, B.L, B.r * .88f, B.depth, R, B.col, k, 6 + B.L0, k == B_TMP ? .3f : 1, &G.a, &stem);
            // limbs that leave the name stretch go up and to the back, clear of the letters
            if (k != B_USR)
                for (int j = 0; j < (k == B_DEV ? 4 : 2); j++) {
                    V3 p = G.a + G.d * (B.L0 * (k == B_DEV ? .2f + .2f * j : .34f + .4f * j));
                    V3 back = norm(cross(G.d, UP)) * (dot(cross(G.d, UP), cam.pos - p) > 0 ? -1.f : 1.f);
                    V3 sd = norm(UP + back * (.5f + .3f * R.f()) + G.d * (.2f + .3f * R.f()));
                    limb(p + sd * (B.r * .22f), sd, B.L * .7f, B.r * .42f, 3, R, B.col, k, 0,
                         k == B_TMP ? .3f : 1);
                }
        }
    }
    VEIN_BASE = mix(YELLOW, ORANGE, .5f);
    if (O.graft) graft(O.scene);
    // ---------- rootlets: thin threads that hang under the great boughs, a small light at the end of each
    {
        Rng R{57};
        for (int k = 0; k < NBOUGH; k++) {
            if (k == B_USR || (k == B_MNT && !O.graft) || (k == B_DEV && O.scene == 4)) continue;
            const BoughSpec &B = BSPEC[k];
            const BoughGeo &G = bough[k];
            V3 sd = norm(cross(G.d, UP));
            int n = int(B.L0 * 1.1f);
            for (int i = 0; i < n; i++) {
                float sx = 16 + (B.L0 - (k == B_MNT ? 28 : 18)) * R.f();
                float ph = (R.f() - .5f) * 2.2f;
                float L = 1.5f + 13 * R.f() * R.f();
                float rr = .04f + .05f * R.f();
                float I = 4 + 6 * R.f();
                V3 top = G.a + G.d * sx + sd * (sinf(ph) * B.r * .59f) - UP * (cosf(ph) * B.r * .9f);
                V3 tip = top - v3((R.f() - .5f) * .6f, L, (R.f() - .5f) * .6f);
                if (blocks_name(tip, 1) || blocks_name(mix(top, tip, .5f), 1)) continue;
                pen(M_PLAIN, BARK * 1.2f, .02f, .7f);
                rcone(top + UP * (B.r * .78f), tip, rr * 1.4f, rr);
                seed_light(tip - v3(0, .1f, 0), .12f + .14f * R.f(),
                           mix(k == B_MNT ? AMBER : B.col, YELLOW, .3f) * I);
            }
        }
    }
    // ---------- the files: a cloud of small lights round every twig end; some of them light the wood
    std::vector<V3> shed;
    {
        Rng R{11};
        int kk = 0;
        for (const Tip &t : tips) {
            int n = 7 + int(R.f() * 6);
            bool dev = t.bough == B_DEV, mnt = t.bough == B_MNT;
            float keep = 1, dim = 1;
            if (mnt) n *= 2;
            if (t.bough == B_TMP) {
                float far_ = sat(len(t.p - bough[B_TMP].a) / 170.f);
                keep = mixf(.8f, .0f, sm(.3f, .85f, far_));
                dim = mixf(.9f, .4f, far_);
                if (far_ > .3f) shed.push_back(t.p);
            }
            for (int i = 0; i < n; i++) {
                V3 o = v3(R.f() - .5f, R.f() - .5f, R.f() - .5f);
                o = o * (2 * (2.5f + 6 * R.f()));
                float r = .32f + .6f * R.f() * R.f();
                float pale = R.f();
                V3 c = mix(t.col, (mnt || pale < .15f) ? FG : YELLOW,
                           R.f() * (mnt ? .4f : .28f) * (mnt && pale > .3f ? .2f : 1.f));
                if (mnt) o = o * .50f;
                float I = 2.5f + 4.5f * R.f();
                if (R.f() > keep || blocks_name(t.p + o, 1.2f)) continue;
                if (dev)
                    dev_small(t.p + o, r * 1.15f, c * I, R);
                else
                    seed_light(t.p + o, r, c * (I * 1.18f * dim), 1.15f * sinf(t.p.x * .35f + o.y * .38f));
            }
            if (kk % 3 == 0 && keep > .3f)
                lamp(t.p + v3(0, -1, 0), mix(t.col, YELLOW, .15f) * (300 * dim), v3(0, -1, 0), -2, -2, 0, 1.5f);
            kk++;
        }
        // motes drifting in the air round the crown and over the water
        for (int i = 0; i < 1100; i++) {
            float a = R.f() * 2 * PI, rd = 30 + 210 * sqrtf(R.f());
            V3 p = v3(cosf(a) * rd, 6 + 250 * R.f(), sinf(a) * rd);
            if (blocks_name(p, .5f)) continue;
            orb(p, .16f + .25f * R.f(), mix(mix(GREEN, YELLOW, R.f()), FG, .2f) * (5 + 7 * R.f()));
        }
    }
    // ---------- /tmp sheds its lights: they drift down, fade, and go out on the water
    if (O.tmp_fall > 0 && !shed.empty()) {
        Rng R{313};
        V3 col = BSPEC[B_TMP].col;
        int n = int(520 * O.tmp_fall);
        for (int i = 0; i < n; i++) {
            V3 t = shed[int(R.f() * shed.size()) % shed.size()];
            float k = R.f();
            k = k * k * (3 - 2 * k) * .3f + k * .7f;
            float y = mixf(t.y, 0.6f, k);
            V3 p = v3(t.x + (R.f() - .5f) * 30 + k * 10, y, t.z + (R.f() - .5f) * 30);
            float life = sat(y / fmaxf(t.y, 1));
            if (blocks_name(p, .6f)) continue;
            float r = .4f + .8f * R.f() * R.f();
            float I = (1.0f + 6.5f * life * life) * (.6f + .8f * R.f());
            V3 c = fall_col(col, life);
            seed_light(p, r * (.6f + .4f * life), c * I, .22f);
            fall_tail(p, r, (3 + 9 * R.f() * life), c * I, R);
        }
        for (int i = 0; i < int(110 * O.tmp_fall); i++) {
            V3 t = shed[int(R.f() * shed.size()) % shed.size()];
            V3 p = v3(t.x + (R.f() - .5f) * 46 + 8, 0, t.z + (R.f() - .5f) * 46);
            float q = R.f();
            if (q < .6f) {
                rings.push_back({p.x, p.z, .8f + 5 * R.f(), .05f + .1f * R.f()});
                if (R.f() < .6f)
                    orb(p + v3(0, .12f, 0), .2f + .2f * R.f(), mix(RED, ORANGE, .4f) * (.5f + 1.5f * R.f()));
            } else {
                pen(M_PLAIN, INK * 2, .1f, .3f);
                sph(p - v3(0, .06f, 0), .16f + .16f * R.f());
                rings.push_back({p.x, p.z, .6f + 1.5f * R.f(), .06f});
            }
        }
    }
    // ---------- the folders: lit chambers hanging on strands; under /home they hang in two rows
    {
        Rng R{19};
        int made = 0;
        for (size_t i = 0; O.houses && O.scene != 3 && i < hangs.size() && made < 64; i++) {
            if (R.f() > .7f) continue;
            const Hang &h = hangs[i];
            if (h.p.y < 70 || h.bough == B_TMP || h.bough == B_MNT || h.bough == B_DEV) continue;
            float w = 3.8f + 5.1f * R.f() * R.f();
            float drop = 10 + 42 * R.f();
            if (h.p.y - drop - w * 2 < 26) drop = fmaxf(6, h.p.y - 26 - w * 2);
            V3 top = h.p + v3(0, h.r * .06f, 0);
            V3 c = top - v3(0, drop + w * .5f, 0);
            bool hid = false;
            for (int a = -1; a <= 1 && !hid; a++)
                for (int b = -1; b <= 1 && !hid; b++)
                    hid = blocks_name(c + v3(a * w, b * w * 1.6f, 0), 2.5f) ||
                          blocks_name(mix(top, c, .5f) + v3(0, b * drop * .5f, 0), 1);
            if (hid) continue;
            house(top, drop, w, mix(AMBER, YELLOW, R.f()), i + 3, .1f + R.f() * .6f);
            made++;
        }
        const BoughGeo &G = bough[B_HOME];
        Rng Rh{77};
        V3 sd = norm(cross(G.d, UP));
        float r = BSPEC[B_HOME].r;
        int n = 0;
        if (O.scene == 3) home_row(G.a, G.d, r);
        for (float s = 17; O.houses && O.scene != 3 && s < BSPEC[B_HOME].L0 + 3; s += 8.6f)
            for (int side = -1; side <= 1; side += 2, n++) {
                float jit = Rh.f(), ws = Rh.f(), dr = Rh.f(), cs = Rh.f(), yw = Rh.f();
                if (jit < .1f) continue;
                V3 top = G.a + G.d * (s + side * 2.1f + 2 * jit) + sd * (side * r * .6f) - UP * (r * .72f);
                float w = 5.0f + 3.8f * ws;
                float drop = 8 + 19 * dr + (side > 0 ? 5 : 0);
                V3 c = top - v3(0, drop + w * .5f, 0);
                bool clear = !blocks_name(c, 1.8f);
                for (int dx : {-1, 0, 1})
                    for (int dy : {-1, 0, 1})
                        if (blocks_name(c + (cam.right * dx * .65f + UP * dy) * w, 1.6f)) clear = false;
                for (int j = 1; j < 12 && clear; j++)
                    clear = !blocks_name(mix(top, c, j / 12.f), 1.2f);
                if (clear) house(top, drop, w, mix(AMBER, YELLOW, cs), 500 + n, .1f + yw * .7f);
            }
    }
    if (O.scene == 1 || O.scene == 4) devices(bough[B_DEV].a, bough[B_DEV].d, BSPEC[B_DEV].r, O.scene);
    collar::index_trunk();
    LIMB_BARK = BARK;
}
// light from an opening in the roof, high over the crown; coloured light thrown outwards from the crown onto
// the walls
static void cave_light(float beam = 4.5e6f, float walls = 1) {
    V3 o = ROOF_O, t = v3(-5, 70, 10);
    lamp(o, mix(BLUE, FG, .35f) * beam, t - o, .93f, .985f, 1, 6);
    gl(mix(BLUE, FG, .5f) * 7);
    ell(o + v3(4, 14, -4), v3(46, 6, 40));
    lamp(v3(0, 175, 0), AMBER * 1.2e4f, v3(0, -1, 0), -2, -2, 0, 30);
    for (int k = 0; k < NBOUGH - 1; k++) {
        const BoughSpec &B = BSPEC[k];
        V3 d = v3(cosf(B.az), 0, sinf(B.az));
        V3 p = d * 215 + v3(0, 120 + 40 * sinf(k * 2.1f), 0);
        lamp(p, mix(mix(BLUE, CYAN, .5f), B.col, .35f) * (1.9e5f * walls), norm(d + v3(0, .12f, 0)), .05f, .6f,
             0, 30);
    }
    lamp(v3(-60, 150, -360), mix(BLUE, CYAN, .5f) * (6e5f * walls), v3(0, -1, 0), -2, -2, 0, 40);
    lamp(v3(0, 300, 0), mix(BLUE, FG, .3f) * (2e5f * walls), v3(0, 1, 0), .1f, .7f, 0, 40);
}
static void atmosphere() {
    FOG_S = .00055f;
    VOL_LAMP_MIN = 1e9f;
    FOG_H = 20000;
    FOG_G = .55f;
    EXPOSURE = 1.15f;
    TOP_CALM = .78f;
    BLOOM = .45f;
    T_FAR = 6000;
    AO_DIST = 6;
    LIGHT_CUT = .03f;
    DET_MAX = 20;
    AMB_SKY = mix(BG, BLUE, .5f) * .035f;
    AMB_GND = mix(BROWN, ORANGE, .3f) * .03f;
    FOG_AMB = mix(BG, BLUE, .4f) * .012f;
    FOG_ALB = mix(FG, BLUE, .2f);
    EMIT = mist;
    EMIT_RANGE = mist_range;
    EMIT_STEPS = 14;
    MIST_E = .0035f;
    MIST_C1 = mix(AMBER, GREEN, .3f);
    MIST_C2 = mix(BLUE, GREEN, .5f);
}
// far out on the lake: a boat with a lantern, for scale
static void boat(V3 b, float yaw = .5f) {
    size_t i0 = prims.size(), l0 = lights.size();
    pen(M_PLAIN, BARK * .5f, .02f, .6f);
    ell(v3(0, .25f, 0), v3(3.4f, .75f, 1.1f));
    cyl(v3(1.9f, .4f, 1.0f), v3(1.9f, 2.7f, 1.0f), .05f);
    orb(v3(1.9f, 2.9f, 1.0f), .24f, AMBER * 30);
    lamp(v3(1.9f, 2.9f, 1.3f), AMBER * 160, v3(0, -1, 0), -2, -2, 0, .2f);
    person(v3(-.6f, .5f, -.2f), .5f, BARK * .8f, 1);
    place(i0, l0, b, yaw);
}
