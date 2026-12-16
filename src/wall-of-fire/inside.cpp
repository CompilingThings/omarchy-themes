// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 6 Inside. An elevated view over the protected city. The last light of
// the fire is reflected in the smoke beyond the eastern districts.
#include "city.h"

static const V3 BASE = {0, 0, -1000};
static const V3 JADE = mix(GREEN * GREEN, CYAN *CYAN, .53f);
static const V3 AQUA = mix(CYAN * CYAN, BCYA, .22f);
static const V3 PEARL = mix(BCYA, BGRN, .42f);
static const V3 ALLOY = mix(MUTED, CYAN, .08f) * .42f;
static const V3 GOLDEN = mix(BYEL, ORANGE, .3f);
enum { M_CORE = 80 };

// In the cool, moist air each moving light has a small green aureole.
// Bin these by screen row while building the lanes.
static std::vector<V3> gleams[64];
static V3 lanterns(V3 d, float dist) {
    V3 origin = BASE + UP * 395 - cam.pos;
    float t = dot(origin, d);
    float r = len(origin - d * t);
    V3 luminescence = AQUA * (.11f * expf(-sq((r - 46) / 12.f)) * sm(115, 45, t - dist));
    int row = std::clamp(int(64 * (.5f - dot(d, cam.up) * cam.focal / dot(d, cam.fwd))), 0, 63);
    for (V3 v : gleams[row]) {
        float along = dot(v, d);
        V3 q = v - d * along;
        float r2 = dot(q, q);
        if (r2 < 81 && along < dist + 12) {
            float halo = .75f / (1 + r2 * 1.8f) + .066f * expf(-r2 / 22);
            luminescence += AQUA * (halo * sm(12, 2, along - dist) * sm(81, 43, r2));
        }
    }
    return luminescence;
}

static V3 afterglow(V3 d, V3 night) {
    float az = atan2f(d.x, d.z), y = fmaxf(0, d.y);
    float warp = fbm2(az * 4 + 13, y * 8, 4) - .5f;
    float bank = fbm2(az * 7 + warp * .65f, y * 19 + warp * 1.45f + 3, 7);
    float ridge = fbm2(az * 15 + warp, y * 55 + bank * 2 + 7, 6);
    float smog = sm(.32f, .76f, bank * .69f + ridge * .31f);
    float billow = sm(.2f, .8f, fbm2(az * 21 + smog, y * 15 + 2, 5));
    float glow = expf(-sq(y / (.086f + .045f * billow + .04f * warp)));
    V3 ember = mix(RED * RED, ORANGE * ORANGE, sm(0, .9f, glow));
    V3 dusk = mix(MAGENTA * MAGENTA, CYAN * CYAN, .37f);
    V3 c = dusk * (.009f + .05f * expf(-y * 7));
    c += night * (.52f * sm(.085f, .24f, y));
    c += ember * (glow * (.51f + .87f * billow) * (.17f + .83f * sm(1, .12f, smog)));
    // Low smoke pools in the gaps between bright updrafts.
    float eddy = fbm2(az * 18 - 8, y * 35 + warp * 3, 5) - .5f;
    float shelf = fbm2(az * 32 + eddy * 1.7f, y * 115 + eddy * 3 + 16, 6);
    float ink = sm(.37f, .68f, shelf * .69f + bank * .31f);
    float rim = sm(.08f, .36f, ink) * sm(.93f, .41f, ink);
    float low = expf(-sq((y - .058f) / .055f));
    c *= 1 - .69f * ink * low;
    c += mix(ORANGE * ORANGE, BYEL, .23f) * (low * rim * (.20f + .83f * billow));
    // A high, broken layer catches copper along its lower edge.
    float edge = sm(.26f, .46f, smog) * sm(.89f, .44f, smog);
    c += mix(RED, MAGENTA, .23f) * (.19f * edge * expf(-sq((y - .106f) / .072f)));
    c += dusk * (.065f * smog * sm(.34f, .13f, y));
    return c;
}

// Broken bands of lit cells on the spherical beacon. A different number
// per parallel keeps the spacing even as the rows approach the poles.
static void inside_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat != M_CORE) {
        city_surf(pr, h, p, rd, dist, s);
        if (pr.mat == M_TOWER && pr.type == BOX && h.face % 3 != 1) {
            float u, v, w, t;
            face_uv(pr, h, u, v, w, t);
            float fw = dist * PXK;
            float trim = sm(.33f + fw, .06f, fminf(w - fabsf(u), t - fabsf(v)));
            float wet = .26f + .74f * n2(pr.seed * .3f, p.y * .037f);
            s.emis += mix(AQUA, pr.emis, .12f) * (.18f * wet * trim);
            if (dist < 800) {
                float seam = line_mask(v + t, pr.par * 4, .14f, fw);
                float near = sm(800, 480, dist);
                s.emis += pr.emis * (near * seam * (.045f + .16f * wet));
            }
        }
        return;
    }
    V3 q = h.n, axis = norm(v3(-.19f, 1, .31f));
    float lat = asinf(std::clamp(dot(q, axis), -1.f, 1.f));
    V3 u = norm(v3(1, .19f, 0)), v = cross(u, axis);
    float a = atan2f(dot(q, u), dot(q, v)) / (2 * PI);
    float row = lat * (54 / PI);
    int j = int(floorf(row)), n = std::max(1, int(108 * cosf((j + .5f) * PI / 54)));
    float col = a * n + h1(j) * 18;
    int i = (int(floorf(col)) % n + n) % n;
    float cell = sm(.49f, .28f, fabsf(fr(row) - .5f)) * sm(.5f, .35f, fabsf(fr(col) - .5f));
    float fill = sm(.32f, .73f, fbm3(q * 3.2f + v3(3, 3, 8), 4));
    float lit = h2(i, j) < fill ? (.42f + sq(h2(i + 29, j)) * 3.7f) : .08f;
    float rim = 1 - sat(-dot(rd, q));
    s.emis = AQUA * (.05f + sq(rim) * 1.8f + cell * lit) + PEARL * (sq(sq(rim)) * 3);
    s.rough = .35f;
    s.alb = BG * .1f;
    s.refl = 0;
}

static V3 radial(float t) {
    return v3(cosf(t), 0, sinf(t));
}
static void window_bank(int index, float floor, float bay, float lit, V3 light, int style) {
    Prim &p = prims[index];
    p.par = floor;
    p.cutD = bay;
    p.emis = light;
    p.cut = style;
    p.cutA = lit;
    p.cutB = .085f;
}

// Seen from below, the braces and service ledges separate the bands of light.
static void gallery(V3 o, float r, float height, V3 light) {
    pen(M_PANEL, ALLOY, .08f, .34f);
    penPar = 3;
    for (float y : {0.f, height})
        cyl(o + UP * y, o + UP * (y + 1.7f), r + 1.5f);
    pen(M_TOWER, ALLOY * .46f);
    window_bank(cyl(o, o + UP * height, r), height, 3.5f, .8f, light * 3.2f, 1);
    for (int i = 0; i < 48; i++) {
        V3 f = radial(i * PI / 24), p = o + f * r;
        pen(M_PLAIN, ALLOY);
        cyl(p, p + UP * height, .74f);
        if (i % 2 == 0)
            rcone(p, o + f * (r - 14) - UP * 11, .96f, .58f);
    }
    gl(light * 2.4f);
    ring(o + UP * (height + 1.63f), UP, r + 1.5f, .41f, 160);
}

static void relay() {
    V3 core = BASE + UP * 395;
    // Central drum, vertical cooling fins and two observation levels.
    pen(M_TOWER, ALLOY * .53f);
    window_bank(cyl(BASE, BASE + UP * 234, 62), 4.2f, 3, .21f, JADE * 2.65f, 1);
    window_bank(cyl(BASE + UP * 231, BASE + UP * 316, 41), 3.6f, 2.6f, .29f, AQUA * 2.2f, 2);
    for (int i = 0; i < 26; i++) {
        float a = i * PI / 13;
        V3 f = radial(a);
        pen(M_PANEL, ALLOY);
        penPar = 5;
        boxY(BASE + f * 63 + UP * 108, v3(2, 108, 1.12f), a);
        boxY(BASE + f * 42 + UP * 279, v3(1.8f, 39, .9f), a);
        if (i % 2 == 0) {
            float y = 82 + 88 * h1(i + 11);
            gline(BASE + f * 65.5f + UP * y, BASE + f * 65.5f + UP * 213, .54f, JADE * 4.3f);
            gline(BASE + f * 44 + UP * 252, BASE + f * 44 + UP * 307, .48f, AQUA * 2.4f);
        }
    }
    gallery(BASE + UP * 216, 83, 11, JADE);
    gallery(BASE + UP * 232, 76, 6, AQUA);
    gallery(BASE + UP * 315, 57, 8, PEARL);
    // Flanking towers rise to different heights around the suspended core.
    for (int side : {-1, 1}) {
        float y = side < 0 ? 364 : 432;
        V3 t = BASE + v3(side * 69, 0, 14);
        pen(M_TOWER, ALLOY * .6f);
        window_bank(box(t + UP * (y * .5f), v3(12, y * .5f, 28)), 3.7f, 2.4f, .29f, AQUA * 2.6f, 2);
        for (int j = 0; j < 4; j++) {
            float h = y - 34 * j + 9;
            V3 o = t + v3(side * (j * 6.f + 3), 0, -18);
            pen(M_PANEL, ALLOY);
            penPar = 3;
            box(o + UP * (h * .5f), v3(2.9f, h * .5f, 19));
            box(o + UP * h, v3(3.22f, 1.1f, 19.5f));
            V3 f = o - v3(0, 0, 19.35f);
            gline(f + UP * (h - 105), f + UP * (h - 2), .66f, JADE * (j == 0 ? 5 : 2.4f));
            for (int k = 1; k < 9; k++)
                gline(f + UP * (h - 110 - 6 * k), f + UP * (h - 112 - 6 * k), .58f, PEARL * 2.2f);
        }
        for (int k = 0; k < 3; k++) {
            V3 o = t + v3(0, y, k * 13.f - 11);
            float h = 21 + 36 * h2(k, side + 17);
            pen(M_PANEL, ALLOY);
            penPar = 2;
            rcone(o, o + UP * h, 1.3f, .26f);
            for (int j = 0; j < 4; j++)
                cyl(o + UP * (j * 4.f), o + UP * (j * 4.f + .65f), 2);
            gl(k == 0 ? GOLDEN * 8 : AQUA * 4);
            sph(o + UP * h, 1.02f);
        }
    }
    // Rotor with two rails joined by short ribs and bright packets between.
    V3 axis = norm(v3(-.31f, .86f, .44f)), u = perp(axis), v = cross(axis, u);
    auto point = [&](float a, float r) { return core + (u * cosf(a) + v * sinf(a)) * r; };
    pen(M_PANEL, ALLOY);
    penPar = 3;
    ring(core, axis, 110, 1.45f, 192);
    gl(AQUA * 4.6f);
    ring(core, axis, 112, .7f, 192);
    gl(JADE * 3);
    ring(core, axis, 101, .51f, 192);
    for (int i = 0; i < 120; i++) {
        float a = i * PI / 60;
        pen(M_PLAIN, ALLOY);
        rcone(point(a, 101), point(a, 110), .44f, .59f);
        if (i % 6 >= 4 || h1(i) < .21f)
            continue;
        gline(point(a + .009f, 105), point(a + .043f, 105), .89f, PEARL * (.7f + 3 * h1(i / 6 + 19)));
    }
    pen(M_CORE, BG, 0);
    sph(core, 47);
    for (int j = 0; j < 3; j++) {
        gl((j == 0 ? AQUA : JADE) * 3);
        ring(BASE + UP * (331 + 7 * j), UP, 33.f - 5 * j, .78f, 96);
    }
    // An open throat below the beacon lets the sky show between filaments.
    for (int i = 0; i < 18; ++i) {
        V3 f = radial(i * PI / 9);
        gline(BASE + UP * 324 + f * 9, BASE + UP * 349 + f * 2, .31f, AQUA * (1 + 3 * h1(i)));
    }
    pen(M_TANK, ALLOY, .14f, .32f);
    cyl(BASE + UP * 323, BASE + UP * 327, 13);
    lamp(core, AQUA * 1.8e5f);
    lamp(core - UP * 50, AQUA * 1.5e4f, -UP, .06f, .6f, 6);
    lamp(core - v3(0, 0, 55), JADE * 3e4f, v3(0, 0, 1), 0, .42f, 7);
    lamp(BASE + v3(-96, 204, -76), JADE * 2.75e4f, norm(v3(1, .2f, 1)), .1f, .88f, 9);
}

// A packet follows its own curved lane all the way into a gallery.
// The luminous tail follows the same curve as the leading edge.
static void traffic(V3 a, V3 b, V3 c, V3 d, int lanes, float scale) {
    Rng rng{1249};
    for (int k = 0; k < lanes; k++) {
        float shift = (k - .5f * (lanes - 1)) * 3.15f * scale;
        float dy = scale * (rng.f() - .5f) * 8;
        V3 hue = k % 3 == 0 ? AQUA : k % 3 == 1 ? JADE : mix(PEARL, JADE, .61f);
        auto path = [&](float t) {
            float u = 1 - t;
            V3 p = a * (u * u * u) + b * (3 * t * u * u) + c * (3 * t * t * u) + d * (t * t * t);
            V3 tangent = (b - a) * (u * u) + (c - b) * (2 * u * t) + (d - c) * (t * t);
            return p + norm(cross(UP, tangent)) * shift + UP * (dy + shift * .26f);
        };
        V3 prev = path(0);
        float length = 0, next = rng.f() * 68, trail = 38, lastRadius = .16f * scale;
        for (int i = 1; i <= 480; i++) {
            V3 p = path(i / 480.f);
            length += len(p - prev);
            float hot = sm(trail, 0, next - length);
            float radius = scale * (.16f + hot * .28f);
            gl(hue * (.38f + hot * 2.9f));
            rcone(prev, p, lastRadius, radius);
            if (length >= next) {
                gl(PEARL * 4.6f);
                sph(p, .47f * scale);
                V3 v = p - cam.pos;
                float z = dot(v, cam.fwd);
                if (z > 20) {
                    float y = 64 * (.5f - dot(v, cam.up) * cam.focal / z);
                    float radius = 64 * cam.focal * 12 / z;
                    for (int l = std::max(0, int(y - radius)); l <= std::min(63, int(y + radius)); l++)
                        gleams[l].push_back(v);
                }
                next = length + (39 + 99 * rng.f()) * scale;
                trail = (24 + 28 * rng.f()) * scale;
                radius = .16f * scale;
            }
            if (k == lanes / 2 && i % 75 == 30)
                lamp(p - UP * 2, JADE * 2100, -UP, .15f, .76f, 6);
            lastRadius = radius;
            prev = p;
        }
    }
}

// A glazed maintenance gallery wraps the upper storey of a rooftop plant.
static void roof_plant(V3 o, V3 light, float width, float height) {
    V3 size = v3(width, 1, width * .65f);
    pen(M_PANEL, ALLOY * .6f);
    penPar = 2;
    box(o + UP * .65f, size);
    pen(M_TOWER, ALLOY * .46f);
    window_bank(box(o + UP * (height * .5f + 1.4f), v3(width - .6f, height * .5f, size.z - .6f)),
                height * .5f, 2.36f, .68f, light * 2.15f, 1);
    pen(M_PANEL, ALLOY);
    penPar = 2;
    box(o + UP * (height + 1.64f), v3(width, .44f, size.z));
    for (int k : {-1, 1}) {
        V3 f = o + v3(k * (width - .22f), 0, -size.z);
        gline(f + UP * 1.6f, f + UP * (height + 1.4f), .19f, light * 2);
        V3 a = o + v3(k * width * .55f, 2 + height, 0);
        pen(M_PLAIN, ALLOY);
        rcone(a, a + UP * (k == 1 ? 11.f : 7.f), .31f, .09f);
        gl(GOLDEN * 5);
        sph(a + UP * (k == 1 ? 11.f : 7.f), .28f);
    }
    lamp(o + v3(0, height, -size.z - 4), light * 145, v3(0, -1, .55f), 0, .6f, 1.5f);
}

static void districts() {
    Rng rng{739};
    for (int iz = 0; iz < 34; iz++)
        for (int ix = -16; ix <= 24; ix++) {
            float x = ix * 53 + 9 * (rng.f() - .5f), z = -1810 + iz * 53 + 9 * (rng.f() - .5f);
            V3 p = v3(x, 0, z), v = p - cam.pos;
            float depth = dot(cam.fwd, v);
            if (fabsf(dot(cam.right, v)) > .64f * depth + 60 || len(p - BASE) < 129)
                continue;
            float r = rng.f(), u = rng.f(), w = rng.f(), l = rng.f();
            // Near the relay leave a gap for the raised lanes. In the distance
            // taller buildings gather in clusters with low roofs between.
            float rise = sm(.35f, .66f, fbm2(x * .002f + 1, z * .003f + 7, 4));
            float h = 27 + 55 * r + sq(sq(u)) * (84 + rise * 155);
            if (depth < 725)
                h = fminf(h, 78 + 44 * w + .1f * (depth - 410));
            if (z < -990 && x > -470 && x < 105)
                h = fminf(h, 61 + 51 * w);
            if (z < -900 && x > 120 && z > -1200)
                h = fminf(h, 190);
            if (depth > 1090 && depth < 1720 && x > -290 && x < 330)
                h *= .74f;
            if (iz == 13 && ix == -10)
                h = 287;
            if (iz == 16 && ix == 5)
                h = 243;
            if (iz == 5 && ix == -9)
                h = 177;
            if (iz == 4 && ix == -2)
                h = 161;
            Tw t;
            t.detail = lod(p, 650, 1470);
            t.col = ALLOY * (.55f + .46f * w);
            t.win = (l < .42f   ? JADE
                     : l < .76f ? AQUA
                     : l < .92f ? mix(PEARL, JADE, .4f)
                                : mix(BCYA, MAGENTA, .67f)) *
                    (.95f + 1.6f * r);
            t.lit = .095f + .19f * w;
            t.alt = .09f;
            t.beacon = l > .77f ? GOLDEN * 6 : AQUA * 7;
            t.mast = .37f;
            if (t.detail == 2) {
                t.lit += .065f;
                t.alt = .19f;
                t.win = t.win * 1.23f;
            }
            if (iz == 4 && ix == -2) {
                t.win = mix(AQUA, BCYA, .63f) * 1.3f;
                t.lit = .27f;
            }
            if (iz == 5 && ix == -9)
                t.win = JADE * 2.5f;
            float width = 14 + 8 * w, half = 13 + 8 * l;
            tower(p, width, half, h, 5400 + iz * 50 + ix, t);
            if (iz == 13 && ix == -10)
                roof_plant(TOP, AQUA, 11, 12);
            if (iz == 4 && ix == -2)
                roof_plant(TOP, GOLDEN, 9, 7.4f);
            if (iz == 5 && ix == -9)
                roof_plant(TOP, JADE, 8, 9);
            if (t.detail && u > .73f && h > 75) {
                for (int k : {-1, 1}) {
                    float y = h * (.21f + .11f * k);
                    V3 a = p + v3(k * (width + .72f), 7, -half - .72f);
                    gline(a, a + UP * y, .25f, t.win * 1.1f);
                }
            }
            if (t.detail == 2 && l < .42f) {
                V3 o = TOP + v3(0, 3.5f, -6);
                pen(M_PLAIN, ALLOY);
                cyl(TOP + v3(0, 0, -6), o, .21f);
                gline(o - v3(1.2f, 0, 0), o + v3(1.2f, 0, 0), .22f, PEARL * 3);
                lamp(o - UP * .44f, t.win * 150, -UP, .12f, .72f, .36f);
            }
        }
}

static void build_scene() {
    city_init();
    cview(v3(-420, 205, -2050), v3(-145, 215, -1000), 33);
    EXPOSURE = 1.04f;
    BLOOM = .41f;
    SKY_USER = afterglow;
    AIR_LIGHT = lanterns;
    USER_SURF = inside_surface;
    STARS = 1.25f;
    CLOUDS = 0;
    AVE_HW = 0;
    STREET_COL = AQUA;
    STREET_I = .05f;
    AMB_SKY = mix(MAGENTA, BCYA, .66f) * .12f;
    AMB_GND = JADE * .035f;
    FOG_S = .00088f;
    FOG_H = 145;
    FOG_G = .18f;
    FOG_AMB = AQUA * .083f;
    FOG_ALB = mix(BCYA, FG, .53f);
    VOL_LAMP_MIN = 2800;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.63f, .32f, .78f));
    SUN_COL = mix(GOLDEN, RED, .47f) * .62f;
    WIN_ALT = GOLDEN;
    WHITE_TINT = mix(BCYA, FG, .52f) * 1.16f;
    relay();
    districts();
    traffic(v3(-515, 137, -1800), v3(-34, 119, -1500), v3(-736, 174, -1230), BASE + UP * 232, 5, 1);
    traffic(BASE + UP * 226, v3(295, 205, -1090), v3(-118, 151, -1230), v3(530, 156, -1570), 3, .78f);
}
