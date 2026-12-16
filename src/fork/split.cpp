// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Split. Low over the rapids as they break against a forested skerry.
#include "river.h"

static const float A = .95f, HALF = 12.5f;
static const V3 cold = mix(BCYA, BBLU, .12f), warm = mix(BRED, BMAG, .20f);
static float spine(float x, float z, float d) {
    auto shelf = [&](float u, float v, float w, float l) {
        float r = sq((x - u) / w) + sq((z - v) / l);
        return sm(1.4f, .25f, r + .6f * (fbm2(x * .12f, z * .12f, 4) - .46f));
    };
    float f = shelf(2, -26, 9, 13) * 2.4f + shelf(-7, -42, 17, 13) * 5.4f + shelf(12, -57, 15, 26) * 8 +
              shelf(2, -63, 24, 31) * 2;
    float crag = ridged(x * .21f + 2, z * .29f, 5);
    float scree = ridged(x * .69f + 17, z * .82f, 4);
    return sm(-.2f, 3, d) * (f + 2.0f * sq(crag) + .62f * sq(scree) + .85f * sm(.41f, .65f, crag));
}
static float mtn(float x, float z) {
    float r = hypotf(x, z);
    return sm(1900, 5900, r) * (.63f + .7f * fbm2(x * .0003f, z * .0003f, 3));
}
static float impact(float x, float z) { return expf(-sq(x / 6) - sq((z + 14 - .38f * fabsf(x)) / 4.8f)); }
static float rapids(float x, float z, const Cell &c) {
    float n = fbm2(x * .49f, z * .63f, 4) - .46f;
    float h = fbm2(x * .16f, z * .36f, 4) - .46f;
    return (h * .46f + n * .24f + (1.68f + 1.96f * n) * impact(x, z) + (.28f + n * .65f) * sm(-2, 0, c.d)) *
           sm(150, 45, hypotf(x, z));
}
static V3 torrent(V3 p, const Cell &c, float dist) {
    float x = p.x, z = p.z, r = fabsf(x);
    // Unroll both arms back to the same coordinates on the incoming water.
    float q = sm(21, -16, z), u = mixf(r, 8 + (r * cosf(A) + z * sinf(A)) * .64f, q);
    float v = mixf(-z, r * sinf(A) - z * cosf(A), q);
    float chop = fbm2(x * 1.4f, z * 2.3f + 6, 4);
    float swell = fbm2(x * .42f, z * .88f + 1, 4);
    float k = sm(24, -9, z + 4 - 1.42f * r + 6 * (swell - .46f));
    V3 side = mix(warm, cold, sm(-3, 3, x));
    V3 col = mix(WHITEW, side, k);
    float un = x + (u - r) * (2 * sm(-3, 3, x) - 1) + 1.3f * (swell - .43f) + .49f * (chop - .5f);
    float shore = sm(-2.4f, -.15f, c.d), hit = impact(x, z);
    V3 flow = current(col, un * 1.32f, v * 1.3f, 1 - shore, p, 0);
    float body = sm(.36f, .77f, fbm2(un * .48f + 3, v * .053f, 5) + .26f * (chop - .4f));
    float sparkle = sm(.54f, .86f, chop + .55f * (swell - .4f));
    float white = sm(.41f, .83f, chop * .67f + swell * .53f + .13f * hit);
    float crest = sm(.48f, .69f, swell + .36f * (chop - .43f));
    float soft = sm(0, 70, dist);
    V3 deep = mix(BLUE * BLUE, side * side, sm(18, -7, z - r));
    V3 e = deep * (.09f + .33f * body) +
           flow * ((.088f + .46f * body + .22f * crest + .13f * soft) * (1 + k * .48f));
    e += mix(BRIGHT_FOREGROUND, col, .25f) * (sparkle * (1.2f + body) + white * (hit * 3 + shore * 1.8f));
    return mix(e, current(c.col, c.lat, c.s, 1 - shore, p, 0), sm(59, 89, hypotf(x, z)));
}
// Limit exposed fins to the slope of the broken stone. Use the physical
// spacing in the perspective grid, and keep the water surface untouched.
static void weather_banks() {
    for (int pass = 0; pass < 4; pass++) {
        int dir = (pass & 1) ? -1 : 1;
        for (int y = 1; y < MV - 1; y++) {
            int j = dir > 0 ? y : MV - 1 - y;
            float depth = MA0 * expf((j + .5f) / MV * MLOG);
            if (depth > 230) continue;
            float dx = depth * MTAN * 2 / MU, dz = depth * MLOG / MV;
            for (int x = 1; x < MU - 1; x++) {
                int i = dir > 0 ? x : MU - 1 - x;
                int n = j * MU + i;
                if (cells[n].d <= .1f) continue;
                float k = 1.48f + .82f * sm(65, 180, depth);
                float cap = fminf(Hm[n - dir] + dx * k, Hm[n - dir * MU] + dz * k);
                Hm[n] = fminf(Hm[n], cap);
            }
        }
    }
}
// Close trees have whorls of drooping limbs, side sprays and rising tips.
static void fir(V3 p, float h, int seed) {
    Rng r{seed * 1181u + 65};
    V3 axis = v3(.09f * (r.f() - .5f), 1, .06f * (r.f() - .5f));
    pen(M_PLAIN, BROWN * .13f, 0, .9f);
    rcone(p - UP * .29f, p + axis * h, h * .017f, .009f);
    float spread = h * (.118f + .092f * r.f());
    int count = int(42 + h * 4);
    bool near = cam.pos.z - p.z < 114;
    for (int i = 0; i < count; i++) {
        float a = i * 2.4f + .48f * r.f();
        float t = .105f + .884f * (i + r.f()) / count;
        float L = spread * powf(1.024f - t, .78f) * (.76f + .62f * r.f());
        float fall = .13f + .63f * r.f();
        V3 f = v3(cosf(a), 0, sinf(a)), w = cross(f, UP), b = p + axis * (t * h);
        V3 limb = (f - UP * fall) * L;
        V3 tone = mix(BG, mix(BLUE, MUTED, .5f), .47f) * (.19f + .21f * r.f());
        pen(M_PINE, tone, 0, .92f);
        rcone(b, b + limb, L * .134f, .008f);
        int n = near ? 8 : 4;
        for (int j = 0; j < n; j++) {
            float u = .10f + .84f * (j + r.f()) / n;
            float S = L * (.38f - .22f * u) * (.69f + .52f * r.f());
            V3 start = b + limb * u;
            V3 tip = start + (w * ((j % 2 ? 1 : -1) * (.45f + .53f * r.f())) + f * .59f +
                              UP * (r.f() - .85f + .54f * u)) *
                                 S;
            rcone(start, tip, S * .41f, .005f);
            if (near && j % 2 == 1)
                rcone(mix(start, tip, .5f), tip + UP * (.57f * S) + f * (.18f * S), S * .22f, .003f);
        }
    }
}
static void build_scene() {
    river_init();
    view(v3(-1, 13, 54), v3(-4, 0, -12), 52);
    L_SCALE = .35f;
    L_FLOOR = 1;
    WATER_LEVEL = -6;
    RS = 60;
    OPEN_R = 32;
    MESA_H = 17;
    MESA_C = .59f;
    CRAG = 3;
    LIGHT_E = 38;
    KL = 2.6f;
    DET_N = .075f;
    DET_NS = .43f;
    BANK_K = .82f;
    WAVES = rapids;
    DOT_NEAR = 150;
    DOT_CELL = 5;
    DOTS = .4f;
    BANK_NOISE = 2.25f;
    W_CLOSE0 = 130;
    W_CLOSE1 = 650;
    W_CLOSEG = .78f;
    CURRENT = torrent;
    GROUND_EXTRA = [](V3 p, float dist, const Cell &c, Surf &s) {
        if (c.d > 0 && dist < 200) {
            // Mineral bands, flakes and damp patches over the exposed faces.
            // Sample all three axes to preserve the grain on vertical walls.
            float amount = sm(200, 84, dist) * sm(0, 1.6f, c.d);
            V3 q = p * v3(1.25f, 2.05f, 1.25f);
            float stone = fbm3(q, 4);
            float vein = fbm3(q * 3.1f + v3(3, 1, 4), 4);
            float wet = sm(.35f, .68f, fbm3(p * .41f + v3(0, -2, 4), 4));
            float band = fbm3(q * v3(.69f, 3.7f, .69f) + UP * vein, 3);
            float detail = (.15f + .83f * stone + .67f * vein + .54f * band) * (.94f - .29f * wet);
            float gain = mixf(1, detail, amount);
            s.emis *= gain;
            s.alb *= gain;
            s.n = norm(s.n + v3(vein - .46f, band - .45f, stone - .46f) * (.59f * amount));
            return;
        }
        if (dist > 149 || c.d > -.4f) return;
        V3 n = v3(fbm2(p.x * 2.4f, p.z * 3.7f, 3) - .45f, 1, fbm2(p.x * 3.2f + 1, p.z * 3.7f, 3) - .45f);
        s.n = norm(n);
        float fade = sm(149, 77, dist) * sm(-.4f, -1.7f, c.d);
        s.rough = .095f;
        s.refl = .017f + .015f * fade;
        s.fres = .48f * fade;
    };
    std::vector<SPt> stem;
    for (int i = 130; i >= 0; i--)
        stem.push_back({0.f, float(i), 16 + 1.9f * sinf(.09f * i) + 5.5f * sm(19, 0, i), WHITEW, 1});
    float base = add_line(stem);
    forks.push_back({0, -14, 2.6f, WHITEW});
    for (int sign : {-1, 1}) {
        V3 dye = sign < 0 ? warm : cold;
        std::vector<SPt> pts;
        float x = 0, z = 0;
        for (int i = 0; i < 1950; i++) {
            float a = sign * (A - .13f * sm(33, 0, i) - sm(40, 175, i) * .69f +
                              .58f * (fbm2(i * .011f, sign * 8.7f, 4) - .47f) * sm(33, 77, i));
            pts.push_back({x, z, HALF + 1.6f * sinf(.068f * i), mix(WHITEW, dye, sm(0, 19, i)), 1});
            x += sinf(a);
            z -= cosf(a);
        }
        add_line(pts, base);
    }
    MTN = mtn;
    L_MTN = 760;
    L_MBASE = 60;
    DET_M = 24;
    LAND_ADD = spine;
    map_view(14, 9600, MAPRES);
    river_bake();
    weather_banks();
    Rng R{4721};
    for (int k = 0; k < 1650; k++) {
        float z = 34 - 620 * sq(R.f()), x = (R.f() - .5f) * (110 - 1.8f * z);
        Cell c;
        cell_at(x, z, c);
        if (c.d < 1.2f || c.d > 10 || fabsf(z) > 115) continue;
        float size = .05f + .39f * sq(R.f());
        boulder(v3(x, terr(x, z) - .28f * size, z), size, k);
    }
    for (int i = 0; i < 950; i++) {
        float x = R.f() * 15 - 7.5f, z = R.f() * -6 - 11 + .43f * fabsf(x);
        float h = 4.1f * sq(R.f()) * impact(x, z);
        pen(M_GLOW, BG);
        penEmis = mix(BRIGHT_FOREGROUND, x < 0 ? warm : cold, .3f) * (1.2f + 3 * R.f());
        sph(v3(x, WATER_LEVEL + .34f + h, z), .009f + .043f * sq(R.f()));
    }
    for (int k = 0, made = 0; k < 51000 && made < 3300; k++) {
        float z = 30 - 1200 * sq(R.f()), x = (R.f() - .5f) * (105 - 1.8f * z);
        Cell c;
        cell_at(x, z, c);
        if (c.d < 4 || (z > -25 && fabsf(x) < 32)) continue;
        float y = terr(x, z);
        if (fabsf(terr(x + 1, z) - y) + fabsf(terr(x, z + 1) - y) > 1.2f) continue;
        float cl = fbm2(x * .056f + 3, z * .047f, 4);
        if (cl < .47f && spine(x, z, 10) < 2) continue;
        float h = (3.5f + 7 * R.f()) * (z > -25 ? .64f : 1);
        if (z > -158)
            fir(v3(x, y - .25f, z), h, k);
        else
            pine(v3(x, y - .25f, z), h, k, 0, false);
        made++;
    }
    EXPOSURE = .84f;
    moon(v3(-.39f, .186f, -1), .024f, 1.6f);
    CLOUDS = .88f;
    STARS = 1.8f;
    FOG_S = .00013f;
    FOG_H = 240;
    MIST_K = .00145f;
    SPRAY_K = .037f;
    MIST_TOP = 24;
    MIST_FAR = 820;
    AO_DIST = 9;
    T_FAR = 11600;
    WL_LO = -9;
    WL_HI = -2;
    BLOOM = .53f;
    HILLS = 2.0f;
    DUSK = .07f;
}
