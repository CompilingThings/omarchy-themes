// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define HIT_FILTER
#define SCENE_SKY "autumn_sky.h"
#include "forest.h"

enum { PAPER = 10, MAPLE, LACQUER, CAP };
static const V3 copper = YELLOW * v3(1.68, .54, .16), russet = ORANGE * v3(1.66, .30, .14);
static const V3 cream = FOREGROUND * v3(1.28, .98, .61);
static const V3 petrol = GREEN * v3(.34, .47, .87);

static V3 sky(V3 d) {
    return mix(JADE * .19f, SUN * .85f, sm(-.08f, .4f, d.y) * fbm2(d.x * 8, d.y * 12, 5));
}

// The face, the flying cards and their shadows share the same punch die.
struct Register {
    float u, v, x, y;
    int col, row;
    Register(const Prim &card, const Hit &h) {
        u = card.type == PATCH ? h.lp.x : h.lp.x / card.h.x;
        v = card.type == PATCH ? h.lp.y : h.lp.y / card.h.y;
        x = u * 14 + 13;
        y = v * 4.8f + 4.1f;
        col = int(floorf(x));
        row = int(floorf(y));
    }
    float edge() const { return fminf(1.f - fabsf(u), fminf(.46f * (1.f - fabsf(v)), 1.29f + u - .46f * v)); }
    float punch(int seed) const {
        if (col < 0 || col >= 26 || row < 0 || row >= 7) return 1;
        uint32_t k = hsh(seed * 31u + col);
        unsigned r = row;
        if ((k & 7) != r && ((k >> 4) & 7) != r && ((k >> 8) & 15) != r) return 1;
        return fmaxf(fabsf(x - col - .5f) - .285f, fabsf(y - row - .5f) - .375f);
    }
};

static inline bool accept_hit(const Prim &p, const Hit &h) {
    if (p.mat != PAPER) return true;
    Register f(p, h);
    return f.edge() > 0 && f.punch(p.seed) > 0;
}

static void paper_face(const Prim &pr, const Hit &h, V3 p, Surf &s) {
    Register f(pr, h);
    float worn = fbm3(p * 5, 5), fibre = n3(p * 160);
    float density = .51f + .58f * worn + .29f * fibre;
    float stain = fbm3(p * 1.32f, 4);
    density *= .65f + .65f * stain;
    float border = sm(.84f, .88f, f.v) * sm(.965f, .945f, f.v);
    float ruled = sm(.038f, .012f, fabsf(fr(f.x + .5f) - .5f)) * .51f;
    ruled += sm(.038f, .012f, fabsf(fr(f.y + .5f) - .5f)) * .35f;
    ruled += sm(.18f, .12f, fabsf(fr(f.x) - .5f)) * sm(.095f, .065f, fabsf(fr(f.y) - .5f)) * .52f;
    if (f.y > 7.15f || f.y < -.13f || f.x < -.2f || f.x > 26.2f) ruled = 0;
    if (f.v > .69f && f.v < .80f && fabsf(f.u) < .87f) ruled = fr(f.x) < .17f || f.col % 5 == 0 ? .78f : .0f;
    if (f.v < -.9f && f.v > -.94f) ruled = .74f;
    if (f.v < -.861f && f.v > -.877f && fabsf(f.u) < .9f) ruled = .55f;
    // Copper ink trapped in the paper fibres, including the registration strip.
    if (f.v > .88f && f.v < .935f && (f.u < -.64f || f.u > .58f))
        border *= fr((f.u + f.v * .32f) * 43) < .32f ? .11f : 1.f;
    if (f.y < 7 && f.y > 0 && f.x > 0 && f.x < 26 && f.col % 5 == 0) border += .22f;
    float stainEdge = sm(.135f, .008f, f.edge()) * sm(.25f, .69f, worn);
    density *= 1 - .63f * stainEdge;
    s.alb = mix(s.alb, russet * .52f, border) * (density * (1 - .79f * sat(ruled)));
    float rim = sm(.018f, .001f, f.edge()) + sm(.095f, .01f, f.punch(pr.seed));
    s.emis = s.alb * pr.par + SUN * (rim * (pr.type == PATCH ? .41f : pr.par * 3.5f));
}

// Two-sided paper, gently lifted at opposite corners by the breeze.
static void billow(V3 mid, V3 u, V3 v, float size) {
    Prim mat = base();
    V3 n = norm(cross(u, v));
    constexpr int N = 42;
    for (int side : {-1, 1}) {
        int start = verts.size();
        for (int i = 0; i <= N; ++i) {
            float x = (2.f * i / N - 1) * side;
            for (float y : {-1.f, 1.f}) {
                float z = curl(x, y);
                V3 normal = n - u * (.6f * x + .105f * y + .248f * cosf(3.1f * x)) - v * (.225f * x);
                verts.push_back(
                    {mid + (u * x + v * (.46f * y) + n * z) * size, norm(normal) * side, {x, y, 0}});
            }
            if (i) quad(start + 2 * (i - 1), 2, mat);
        }
    }
}
static void card(V3 c, float w, float yaw, float pitch, float bank, V3 colour, float glow) {
    pen(PAPER, colour, .008f, .90f);
    penPar = glow;
    int k = box(c, {w, w * .46f, w * .004f});
    rotA(k, c, RIGHT, pitch);
    rotY(k, c, yaw);
    rotA(k, c, -FRONT, bank);
}

static void ground_surf(V3 p, float dist, Surf &s) {
    float earth = fbm2(p.x * .54f, p.z * .58f, 6), moss = fbm3(p * 7, 4);
    float k = sm(.42f, .65f, earth * .7f + moss * .35f);
    s.alb = mix(BROWN * v3(1.35f, 1.62f, 1.45f), MOSS * .47f, k) * (.46f + moss + .4f * n3(p * 45));
    // Lighter soil worn bare where the path runs beneath the card.
    float bare = sm(2.8f, .62f, card_pool(p.x, p.z));
    s.alb = mix(s.alb, cream * (.06f + .122f * moss), bare * .86f);
    s.n = norm(v3(n3(p * 11) - .5f, 3.2, n3(p * 9) - .5f));
    s.rough = .89f;
    s.refl = .009f;
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == PAPER) {
        paper_face(pr, h, p, s);
        return;
    }
    if (pr.mat == MAPLE) {
        float x = fabsf(h.lp.x), y = h.lp.y;
        float lines = fabsf(fr(y * 4 - x * 1.65f + .5f) - .5f);
        float vein = sm(.07f, .015f, x) + .5f * sm(.046f, .009f, lines);
        s.alb *= (p.y < .42f ? .44f : 1.f) * (.85f + .44f * n3(p * 19) + .21f * y) * (1 + .6f * vein);
        s.emis = s.alb * pr.par;
        s.n = norm(s.n + pr.U * (.26f * h.lp.x + .09f * sinf(h.lp.y * 8)));
        return;
    }
    common_surface(pr, h, p, rd, dist, s);
    if (pr.mat == LACQUER) {
        float grime = fbm3(p * v3(13, 2, 13), 4);
        s.alb *= .65f + .54f * grime;
        V3 a = pr.h - v3(fabsf(h.lp.x), fabsf(h.lp.y), fabsf(h.lp.z));
        float bevel = sm(.04f, 0, fminf(a.x + a.y, fminf(a.x + a.z, a.y + a.z)));
        s.alb = mix(s.alb, BRASS * (.73f + grime), bevel * sm(.26f, .6f, n3(p * 25)));
    } else if (pr.mat == CAP) {
        float rib = .5f + .5f * sinf(57 * atan2f(h.lp.x, h.lp.z));
        s.alb *= .65f + .33f * rib + .3f * h.lp.y;
        s.emis += HOT * sm(.33f, .01f, fabsf(h.lp.y)) * (.4f + .48f * rib);
    }
}
#include "reader.h"

static void maple(V3 p, V3 d, V3 colour, float glow, bool five = false) {
    V3 u = norm(cross(d, UP + jitter(.77f))) * len(d);
    pen(MAPLE, colour, .008, .93);
    penPar = glow;
    int l = five ? 2 : 0;
    for (int i = -l; i <= l; ++i) {
        V3 v = d * (1.f - .318f * abs(i)) + u * (.44f * i);
        Prim &s = prims[ell(p + v * .5f, {len(v) * .265f, len(v) * .52f, len(v) * .035f})];
        s.Vv = norm(v);
        s.Wv = norm(cross(u, d));
        s.U = cross(s.Vv, s.Wv);
    }
}

static void bough(V3 a, V3 dir, float r, int depth, V3 tone) {
    V3 b = a + dir;
    V3 mid = mix(a, b, roll(.36f, .68f)) + jitter(.245f);
    pen(M_BARK, BARK);
    rcone(a, mid, r, r * .72f);
    rcone(mid, b, r * .72f, r * .39f);
    if (depth != 0) {
        float phi = roll(0, 2 * PI);
        for (int k = 0; k < 4; k++) {
            V3 q = dir * roll(.33f, .62f) + radial(phi + k * 1.57f) * roll(.72, 1.84) + UP * roll(-.55, 1.22);
            bough(k > 1 ? b : mid, q, r * .53f, depth - 1, tone);
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            V3 m = mix(mid, b, roll());
            V3 q = m + radial(roll(0, 6.3)) * roll(.46, 1.08) + UP * roll(-.49, .43);
            pen(M_BARK, BARK);
            rcone(m, q, .029f, .006f);
            for (int j = 1; j <= 7; j++) {
                V3 o = mix(m, q, j * .142f);
                V3 d = radial(roll(0, 6.3)) * roll(.18, .56) + UP * roll(-.31, .26);
                maple(o, d, tone * roll(.5f, 1.65f), roll(.08, .72), j == 7 || j == 3);
            }
            if (i % 3 == 0)
                card(q, roll(.136, .32), roll(-1, 1), roll(-1.9, 1.2), roll(0, 6.3),
                     mix(copper, cream, roll(.11, .74)), roll(.03, .57));
        }
    }
}

static void great_tree() {
    seeds.s = 11241;
    V3 core = {6.2, 4.36, 23.02};
    wood({core,
          {6.22, 6.61, 23},
          {5.14, 8.34, 23.2},
          {5.54, 9.31, 23.6},
          {8, 11.78, 24},
          {7.23, 14, 23},
          {9.32, 17.69, 24.9},
          {9.82, 21.1, 26}},
         {2.27, 1.66, 1.39, 1.37, 1.15, 1, .74, .21}, 3, HOT * 1.24f);
    wood({{5.69, 7.52, 23},
          {4.62, 9.64, 23},
          {2.17, 10.36, 23},
          {-.46, 10.67, 23.5},
          {-3.13, 12.08, 24.1},
          {-5.74, 11.78, 24.2},
          {-8.89, 12.35, 25.1},
          {-12.6, 15.74, 26.4}},
         {1.17, 1.08, .87, .81, .67, .52, .38, .14}, 2, HOT * .87f);
    wood({{2.51, 10.12, 23},
          {1.16, 11.13, 23},
          {.83, 13.11, 22.9},
          {-1.3, 14.33, 22.3},
          {-2.7, 17.9, 23.3},
          {-4.7, 19, 24}},
         {.72, .53, .43, .35, .25, .17});
    wood({{6, 9.46, 23.8},
          {8.73, 10.46, 23.32},
          {11, 9.74, 22.49},
          {13.44, 10.21, 22},
          {14.58, 12.18, 21.6},
          {17.68, 14, 20.95}},
         {.99, .69, .54, .46, .31, .19}, 2, HOT * .35f);
    wood({{7.62, 13.4, 23.9},
          {6.72, 14.38, 23.41},
          {4.24, 15.35, 22},
          {3.67, 16.84, 21.96},
          {1.09, 19.92, 24}},
         {.73, .63, .46, .37, .12});
    for (int i = 0; i < 11; ++i) {
        V3 u = radial(i * .57f);
        V3 p = core + u * 2.45f;
        wood({core - RIGHT * 1.1f + UP * roll(3.65, 5.3), core + u * 1.56f + UP * 2.05f, p + UP * 1.75f,
              p + u * .4f + UP * .31f},
             {.24, .45, .39, .196}, i % 3 == 1 ? 1 : 0, AMBER);
    }
    for (V3 q : std::vector<V3>{{-11, 14.6, 26},
                                {-8, 12.39, 25},
                                {-5.74, 11.88, 24.2},
                                {-3, 12, 24.1},
                                {-.46, 10.67, 23.5},
                                {.8, 13.11, 23},
                                {-1.3, 14.33, 22.3},
                                {-2.7, 17.9, 23.3},
                                {3.67, 16.84, 21.96},
                                {7.68, 14, 23.5},
                                {8.4, 16.49, 24},
                                {11, 9.74, 22.49},
                                {14.58, 12.18, 21.6},
                                {17.68, 14, 20.95},
                                {12.51, 9.84, 22}}) {
        float phi = roll(-1, 1);
        for (int j = 0; j < 3; j++) {
            V3 hue = mix(russet, AMBER, roll(.025, .87));
            bough(q, radial(phi + j * 2.1f) * roll(1.61, 3.3) + UP * roll(.94, 3.16), .26, 2, hue);
        }
    }
    lamp({2.5, 9.74, 19.07}, HOT * 15, .78);
    lamp({7, 7.62, 20.47}, SUN * 7, .56);
    lamp({12.44, 9.77, 19.68}, AMBER * 9, .75);
    lamp({-3, 10, 21}, AMBER * 12, .82);
}

// Keep the opening in the canopy above the path.
static bool in_light(V3 p) {
    return card_pool(p.x + .65f * p.y, p.z - .55f * p.y) < 2.21f;
}
static void distant_forest() {
    seeds.s = 3198;
    for (int j = 0; j < 188; ++j) {
        float z = roll(29, 86);
        V3 a = {roll(-.91, .91) * z, -.48f, z};
        V3 b = a + UP * roll(5, 12) + jitter(1.2);
        V3 c = b + UP * roll(8, 14) + jitter(2.6);
        float r = roll(.44, 1.58);
        if (j < 24) {
            int s = j % 2 ? 1 : -1;
            if (j < 2)
                a = s > 0 ? v3(12.1, -.6, 14.42) : v3(-10.75, -.6, 13);
            else
                a = v3(s * roll(15, 24), -.61, roll(14, 29));
            b = a + UP * roll(7.3, 9.3) + jitter(.85);
            c = b + UP * roll(8, 11) + jitter(1.7);
            if (j < 2) r = 1.48;
            if (in_light(b) || in_light(c)) continue;
            wood({a, b, c, c + UP * 16 + jitter(2.2)}, {r * 1.39f, r, r * .79f, r * .5f});
            for (int i = 0; i < 2; i++) {
                V3 d = radial(roll(0, 6.3)) * 3.1f + UP * 1.7f;
                if (!in_light(b + d)) crown(b, d, .33, 2);
            }
            continue;
        }
        pen(M_BARK, BARK * roll(.58f, 1.1f));
        rcone(a, b, r * 1.34f, r);
        rcone(b, c, r, r * .77f);
        rcone(c, c + UP * 23 + jitter(3.6), r * .77f, r * .43f);
        for (int i = 0; i < 4; i++) {
            V3 p = mix(b, c, roll(-.36, 1));
            V3 q = p + radial(roll(0, 6.28)) * roll(1.2, 4) + UP * roll(.2, 2.4);
            pen(M_BARK, BARK);
            rcone(p, q, r * .41, r * .18);
            for (int k = 0; k < 4; k++) {
                V3 u = q + radial(roll(0, 6.28)) * roll(.37, 2) + UP * roll(0, 1.7);
                pen(M_BARK, BARK);
                rcone(q, u, .17, .039);
                shrub(u, roll(.8, 1.67), 8);
            }
        }
        for (int i = 0; i < 4; i++)
            shrub(a + jitter(2), roll(1.2, 3.9));
    }
}

static void autumn_floor() {
    seeds.s = 123452;
    for (int i = 0; i < 388; i++) {
        V3 p = {roll(-19, 18), -.08, roll(9.7, 32)};
        if (fabsf(p.x + 2.2f) < 4.7f && p.z < 22) continue;
        V3 r = v3(1, .56, .91) * roll(.28, 1.36);
        pen(STONE, DARK);
        ell(p, r, roll(0, 6.3));
        for (int k = 0; k < 5; k++)
            shrub(p + jitter(.76f * r.x) + UP * (.63f * r.y), roll(.37, .78), 11);
        if (i % 6 == 0) fern(p + UP * r.y, roll(.52, 1.3));
    }
    for (int i = 0; i < 5800; i++) {
        V3 p = {roll(-16, 17), roll(.013, .06), roll(9.4, 28)};
        V3 d = radial(roll(0, 6.29)) * roll(.089, .29f) + UP * roll(-.02f, .08f);
        V3 hue = mix(copper, i % 2 ? AMBER : MOSS, roll());
        if (card_pool(p.x, p.z) < 1.6f && i % 3 != 1) continue;
        maple(p, d, hue * roll(.51, 1.26), roll(.002, .04), i % 4 == 3);
    }
    for (int i = 0; i < 320; i++) {
        V3 p = {roll(-16, 16), roll(.025, .055), roll(9, 26)};
        if (in_light(p)) continue;
        card(p, roll(.18, .59), 0, PI * .5, roll(-.045, .06), mix(AMBER, cream, roll()), .03f);
        rotY(prims.size() - 1, p, roll(0, 6.29));
    }
    for (int i = 0; i < 50; ++i) {
        V3 p = {i % 2 ? roll(-11, -6.4) : roll(2, 10), .14, roll(10.3, 16)};
        for (int j = 0; j < 7; ++j) {
            V3 a = p + radial(roll(0, 6.3)) * roll(.04, .64);
            float r = roll(.068, .22);
            V3 b = a + UP * roll(1.5, 3.1) * r + jitter(.34f * r);
            paint(IVORY);
            rcone(a - UP * .23f, b, .24f * r, .11f * r);
            pen(CAP, copper * roll(.6, 1.6), .055, .45);
            dome(b, v3(1, roll(.36f, .91f), 1) * r);
            lit(AMBER, roll(.11, .82));
            ell(b, v3(.96, .09, .96) * r);
        }
    }
}

static void drift() {
    seeds.s = 61183;
    // A loose corkscrew behind the bole, with a handful caught in the updraft.
    for (int i = 0; i < 2200; ++i) {
        float t = roll(), a = t * 8.22f + .75f;
        V3 p = v3(3 - t * 8, 15 - t * 15, 24) + radial(a) * roll(6, 13) + jitter(2.18);
        if (p.y < .4f || in_light(p)) continue;
        if (p.z < 23 && p.x > -1 && p.x < 10 && p.y < 9) continue;
        float r = roll(.094, .32);
        V3 hue = mix(jitter(.031f) + copper, cream, roll(.0f, .93f));
        card(p, r, roll(-1.75, 1.75), roll(-1.38, 1.38), roll(-3, 3), hue, roll(.025, .66));
    }
    for (int i = 0; i < 92; ++i) {
        V3 p = {roll(-15, 14), roll(.52, 12.7), roll(12, 23)};
        if (in_light(p) || (p.x > -1.5f && p.x < 10 && p.y < 10)) continue;
        card(p, roll(.34, .81), roll(-1, 1), roll(-1.2, 1.2), roll(-2, 2), mix(copper, cream, roll(.13, .8)),
             roll(.08, 1.27));
    }
    for (int i = 0; i < 1800; ++i) {
        lit(roll() < .87 ? AMBER : JADE, roll(.52, 5.6));
        sph({roll(-16, 16), roll(.26, 14), roll(9, 32)}, roll(.004, .019));
    }
    pen(PAPER, cream, .006f, .72f);
    penPar = .147f;
    billow(sheet, sheetU, sheetV, sheetR);
}

static void build_scene() {
    set_camera({0, 4.07, 0}, {0, 5.32, 22}, 53);
    AMB_SKY = GREEN * v3(.88, .98, 1.92);
    AMB_GND = MAGENTA * v3(.13, .34, .61);
    FOG_AMB = GREEN * v3(.038, .111, .29);
    FOG_S = .012f;
    FOG_H = 62;
    T_FAR = 110;
    AO_DIST = 2.56f;
    LIGHT_CUT = .046;
    DENOISE = 1.36;
    EXPOSURE = .91;
    BLOOM = 1.03;
    VIGN = .8;
    reader();
    great_tree();
    distant_forest();
    autumn_floor();
    drift();
    // Roots seeping out from under the housing, partly buried by leaf litter.
    seeds.s = 4435;
    for (int k = 0; k < 15; ++k) {
        V3 a = {roll(.75, 10), 1.24, 20.41};
        a.z -= (a.x - 4.6f) * .46f;
        V3 b = a + FRONT * roll(1.25, 2) - UP * roll(.31, .91);
        V3 c = b + FRONT * roll(1.28, 2.31) + RIGHT * roll(-2.44, 1.53);
        V3 d = c + FRONT * roll(1.33, 2.73) + RIGHT * roll(-2.45, 1.57);
        if (d.x < -.36) d.x = -.36f;
        d.y = -.21f;
        wood({a, b, c, d}, {.34, .29, .16, .07}, k % 4 ? 0 : 2, JADE * .58f);
        fern(b, roll(.5, 1.24));
        shrub(c, roll(.27, .51), 9);
    }
    // Blades of grass and the low herbs along the margins of the path.
    for (int i = 0; i < 360; ++i) {
        V3 c = {i % 2 ? roll(-11, -5.66) : roll(.71, 10), .034f, roll(9.1, 16)};
        float size = roll(.13, .54);
        for (int j = 0; j < 16; j++) {
            V3 a = c + radial(roll(0, 6.3)) * roll(.05, .24);
            V3 b = a + (radial(roll(0, 6.3)) + UP * roll(.6, 1.5)) * size;
            leaf(a, b, roll(.012, .067), mix(MOSS, GREEN, roll()), radial(roll(0, 6.3)));
        }
    }
    // The same gap in the crowns is seen from below and from the path.
    prims.erase(std::remove_if(prims.begin(), prims.end(),
                               [](const Prim &p) {
                                   return p.c.y > 8.f &&
                                          card_pool(p.c.x + .65f * p.c.y, p.c.z - .55f * p.c.y) < 3.2f;
                               }),
                prims.end());
    lamp({3.77, 4.94, 15.49}, SUN * 25, .82);
    lamp({-1.33, 4.21, 18}, JADE * 14, .71);
    lamp({9.4, 4.26, 16.54}, HOT * 1.71, .31);
    lamp({8.25, 1.67, 14.7}, JADE * 11.9, .44);
    lamp({-6.4, 1.43, 12.7}, HOT * 9.4, .32);
    lamp({10.36, 2.54, 15.53}, HOT * 6, .42);
}
