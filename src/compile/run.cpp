// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Run. Race the leading edge of the dawn.
#include "ship.h"
#include "run_keel.h"

static V3 sky(V3 d) {
    float facing = dot(cam.fwd, d);
    if (facing < .35f)
        return LIGHTER_BACKGROUND;
    V3 view = d * (cam.focal / facing);
    float x = dot(view, cam.right), y = .5f - dot(view, cam.up);
    float u = x - .49f, a = x + .29f;
    float edge = .699f - .11f * x + .052f * sq(u);
    float b = y - edge;
    float light = expf(-sq(a * 2.53f));
    float sep = sqrtf(sq(a) + sq(b));
    float halo = expf(-fabsf(b) * (b < 0 ? 14.f : 7.f));
    V3 c;
    if (b < 0) {
        c = observatory::deepSky(.99f - x, y * .81f + .07f) * .55f;
        c += mix(GREEN * .24f, heat * .73f, light) * halo;
    } else {
        // Grazing sunlight picks out the highest tops in a shallow layer.
        float z = sqrtf(b * 4.5f);
        c = observatory::surface(u * 1.12f + .23f, z + .34f, b, light * halo);
        c *= .51f;
        float f = observatory::vapour(x * 5.1f, z * 17, 6);
        float field = observatory::vapour(x * 16 + 2 * f, z * 31 + f, 7);
        float ridge = sm(-.05f, .26f, field + f);
        float fire = sm(.018f, .34f, field - .35f * f);
        float sea = sm(.37f, 0.f, b);
        c += (ORANGE * fire + YELLOW * .23f) * (sea * light * (1 - ridge) * .94f);
        c = mix(c, mix(BACKGROUND, GREEN * .34f, fire) + heat * (light * fire * sea),
                .77f * ridge * sm(0, .044f, b));
    }
    float beam = 1.f / (1.f + 29 * sq(a));
    c += mix(GREEN * .39f, RED * .44f, light) * (.25f * halo);
    c += mix(aqua * .31f, ORANGE * 1.06f, light) * expf(-fabsf(b) * 126);
    c += mix(CYAN, FOREGROUND * 3, light) * expf(-fabsf(b) * 390);
    c += ORANGE * (beam * .41f * halo + .84f / (1 + 410 * sep * sep));
    c += FOREGROUND * (sm(.030f, .029f, sep) * sm(.012f, -.002f, b) * 16 + 2 / (1 + 1400 * sep * sep));
    return c;
}

// Concentric throttle rings with a cage of long sliding vanes.
struct Motor {
    V3 nozzle;
    float radius;
};
static const Motor motors[] = {
    {{-115, -1, 29}, 5.9f}, {{-111, 0, 10}, 7.92f}, {{-111, 0, -10}, 7.92f}, {{-115, -1, -29}, 5.9f}};
static void engine(Motor m) {
    V3 p = m.nozzle;
    float r = m.radius;
    plate(steel);
    cyl(p + X, p + X * (r * 3.4f), r);
    for (int i = 0; i < 5; ++i) {
        V3 b = p + X * (r * (.1f + i * .37f));
        plate(i == 1 || i == 4 ? brass : ink);
        cyl(b, b + X * (.17f * r), r * 1.12f);
        glow(aqua * (i == 0 ? 5.f : 2.f));
        cyl(b - X * .48f, b, r * 1.07f);
    }
    for (int i = 0; i < 24; ++i) {
        V3 n = arc(PI * i / 12), v = cross(X, n);
        plate(i % 3 ? zinc : steel);
        cube(p + n * r * 1.11f + X * r * 1.47f, {1.04f * r, .07f * r, .096f * r}, X, n, v);
        if (i % 2 == 0)
            line(p + n * r * 1.17f + X * r, p + n * r * 1.17f + X * r * 1.63f, .112f, CYAN * 4);
    }
    lamp(p - X * 4, aqua * 540, X, -2, -2, 2);
}

// Hot core, expansion waves and a turbulent boundary to each jet.
// The closest point is on the portion of its axis in front of the first surface.
static V3 plasma(V3 o, V3 d, float t, float &tr) {
    tr = 1;
    V3 c = {};
    float k = sq(d.y) + sq(d.z);
    for (Motor m : motors) {
        V3 q = o - m.nozzle;
        float v = -(q.y * d.y + q.z * d.z) / (k + .000001f);
        float z = -(q.x + d.x * v);
        if (z < -50 || (t < T_FAR && v > t + 30) || v < 0)
            continue;
        float s = fmaxf(z, 0);
        float r = m.radius;
        float fade = (t >= T_FAR ? 1 : sm(t + r, t - 2 * r, v)) * sm(-1.5f * r, .25f * r, z) * sm(2250, 1500, v);
        float w = s / r;
        float y = q.y + v * d.y, x = q.z + v * d.z;
        float b = (x * d.y - y * d.z) / (r * sqrtf(k + .000001f));
        float den = fabsf(b) / (1 + .008f * w);
        if (den > 7.f)
            continue;
        float noise = observatory::vapour(w * .14f, b * 12 + m.nozzle.z, 5);
        float fine = n2(b * 75 + noise, w * .71f);
        float wave = .78f + .093f * sinf(w * 2.73f + noise * 1.2f) * expf(-w * .055f);
        float edge = den + .14f * noise;
        float fall = 1.f / (1 + w * .113f);
        float intensity = expf(-sq(den * 2.84f / wave)) * (2.9f + noise + fine);
        intensity += sm(wave, wave * .66f, edge) * (.47f + fine * .46f);
        intensity += expf(-sq((edge - wave) * 11)) * (.21f + fine);
        float flank = .25f * expf(-sq(den * .82f)) * (.94f + noise);
        tr *= expf(-.67f * (intensity + flank) * fade);
        c += aqua * ((intensity + flank) * fade * fall * 1.37f);
        c += CYAN * (fade * expf(-.6f * w - den * den) * 10);
    }
    // Low, oblique light from the sun behind the bow.
    float f = cam.focal / dot(cam.fwd, d), x = f * dot(cam.right, d) + .29f;
    float y = .763f - (.5f - f * dot(cam.up, d));
    c += YELLOW * (.74f / (1 + sq(x * 4) + sq(y * 530)) + .12f / (1 + 76 * (x * x + y * y)));
    return c + ionLight(o, d, t);
}

static void fairings() {
    // Runways recessed into the lower chine, access ports, heat exchangers.
    for (float s : {-1.f, 1.f}) {
        loft({{-100, 1, 33 * s, 3, 2},
              {-78, 1, 34 * s, 5, 3},
              {-53, 1, 33 * s, 5, 3},
              {-21, 1, 30 * s, 5, 3},
              {9, 1, 28 * s, 5, 2}},
             {zinc, SKIN});
        loft({{-91, -6, 24 * s, 3, 6},
              {-62, -7, 21 * s, 4, 8},
              {-18, -7, 19 * s, 4, 7},
              {19, -6, 17 * s, 3, 7},
              {48, -5, 11 * s, 2, 5},
              {76, -2, 6 * s, 1, 3}},
             {steel, BILGE});
        loft({{-94, -9, 23 * s, 2, 5},
              {-61, -10, 21 * s, 2, 6},
              {-18, -10, 19 * s, 2, 6},
              {20, -9, 16 * s, 2, 5},
              {52, -6, 11 * s, 1, 4},
              {76, -3, 6 * s, 1, 3}},
             {frost, SKIN});
        V3 rail[] = {{-98, -1, 35.65f * s},
                     {-78, -1, 37.18f * s},
                     {-53, -1, 36.12f * s},
                     {-21, -1, 33.13f * s},
                     {1, -1, 31.16f * s}};
        for (int i = 1; i < 5; i++) {
            V3 p = rail[i - 1], q = rail[i];
            plate(ink);
            beam(p, q, 1.48f, .3f);
            for (int j = 0; j < 4; ++j) {
                V3 off = Z * (.34f * s) + Y * (.32f * j);
                line(p + off, q + off, j ? .083f : .19f, aqua * (j ? 2.f : 4.f));
            }
            for (int j = 0; j < 9; j++) {
                V3 rib = mix(p, q, (j + .25f) / 9);
                plate(j < 2 && i == 2 ? brass : steel);
                beam(rib + Y * 1.4f, rib + Y * 4 - Z * s, .42f, .72f);
                dotlamp(rib - Y * 1.15f + Z * (.38f * s), .08f, hot * 2);
            }
        }
        // A darker stripe of windows below the prow sides.
        loft({{2, -9, 10 * s, 3, 3},
              {32, -8, 9 * s, 3, 3},
              {57, -5, 7 * s, 2, 2},
              {82, -1, 4 * s, 1, 2},
              {94, 2, 3 * s, .5f, 1}},
             {ink, BILGE});
        loft({{4, -12, 10 * s, 1, 3},
              {32, -11, 9 * s, 1, 3},
              {57, -7, 7 * s, .8f, 2},
              {82, -2, 4 * s, .4f, 2},
              {94, 1, 3 * s, .5f, 1}},
             {frost, SKIN});
        V3 edge[] = {{6, -12, 13 * s}, {32, -11, 12 * s}, {57, -7, 9 * s}, {82, -2, 6 * s}, {94, 1, 4 * s}};
        for (int i = 1; i < 5; i++) {
            line(edge[i - 1], edge[i], .108f, ORANGE * 3.34f);
            for (int j = 1; j < 7; j++) {
                V3 p = mix(edge[i - 1], edge[i], j / 7.f) + Y * .75f;
                plate(brass);
                box(p, {.35f, .75f, .16f});
            }
        }
    }
}

// Split bearings around the shafts holding each quarter of the die.
static void shellBands(V3 p, V3 n, V3 w) {
    for (float side : {-1.f, 1.f}) {
        V3 c = p + w * (side * 6.48f);
        plate(zinc * .81f);
        cyl(c - w * .45f, c + w * .45f, 6.88f);
        plate(ink);
        cyl(c - w * .23f, c + w * .23f, 6.96f);
        for (int i = 0; i < 30; i++) {
            float a = 2 * PI * i / 30;
            V3 u = n * sinf(a) + X * cosf(a), v = cross(w, u);
            V3 b = p + u * 6.61f;
            plate(i % 3 ? steel : zinc * .61f);
            cube(b + side * w * 3.37f, {.22f, .56f, 2.37f}, u, v, w);
            plate(ink);
            cube(b + u * .24f + side * w * 3.37f, {.12f, .44f, 1.91f}, u, v, w);
            if (i % 4 != 1) {
                V3 l = b + u * .38f + side * w * 3.37f;
                for (int k = 0; k < 4; k++) {
                    V3 t = l + w * (k * .87f - 1.42f);
                    line(t - v * .24f, t + v * .24f, .074f, i % 3 ? CYAN : ORANGE * 1.7f);
                }
            }
            plate(brass);
            cyl(c + u * 6.84f, c + u * 7.14f, .25f);
        }
    }
}
static void railYard() {
    die(-199, 57, 1.65f, 64, 18);
    die(-290, 57, 1.32f, 56, 11);
    for (int j = 0; j < 4; ++j) {
        float a = PI * .5f * (j + .5f);
        V3 n = arc(a), w = cross(n, X);
        V3 p = n * 83 - X * 199, q = n * 75 - X * 290;
        // Service rails along the telescoping bridges.
        for (float side : {-1.f, 1.f}) {
            V3 a = p + w * (side * 4.8f), b = q + w * (side * 4.8f);
            plate(zinc);
            cyl(a, b, .63f);
            for (int i = 0; i < 20; i++) {
                V3 v = mix(a, b, (i + .5f) / 20);
                plate(i % 4 ? steel : brass);
                cube(v, {1.78f, 1.5f, 2.02f}, X, n, w);
                if (i % 5)
                    line(v + w * (side * 2.1f) - X, v + w * (side * 2.1f) + X, .23f, aqua * 1.65f);
                plate(steel * .41f);
                cyl(v, v - n * 6, .48f);
            }
        }
        ram(p, q, w, 2.7f);
        knuckle(p, w, 4.3f);
        knuckle(q, w, 3.7f);
        for (float k : {-1.f, 1.f}) {
            V3 u = arc(a + .693f * k);
            V3 l = p + w * (10 * k) + n * 6, r = u * 57 + n * 18 - X * 199;
            plate(steel);
            beam(l, r, 1.24f, 1.62f);
            line(l + X * 2, r + X * 2, .22f, aqua * 2);
            for (int i = 0; i < 9; i++) {
                V3 b = mix(l, r, i / 9.f);
                plate(zinc);
                box(b, {2, 1.72f, 1.94f});
                dotlamp(b + X * 2, .29f, i % 2 ? hot * 4 : CYAN);
            }
        }
    }
}

// Streaks in the shipping lanes close to the camera spread radially
// away from the flight axis. A short exposure keeps the ferry crisp.
static void traffic() {
    Rng g{733};
    for (int i = 0; i < 173; i++) {
        float x = g.f() * 1.27f - .17f, y = g.f();
        if (y < .1f || (y < .84f - .57f * x && y > .135f - .075f * x))
            continue;
        float depth = 29 + g.f() * 74;
        V3 p = pixel(x, y, depth);
        float bright = g.f();
        glow(mix(aqua, ORANGE, g.f() > .45f ? 1 : 0) * (.09f + 1.76f * sq(bright)));
        float w = (.008f + .036f * sq(bright)) * depth / 64;
        V3 step = X * (1 + sq(g.f()) * depth * .29f);
        rcone(p - step, p, .002f, w);
        rcone(p, p + step * .068f, w, .002f);
    }
}

static void build_scene() {
    set_camera({79, -64, 123}, {-4, -6, 0}, 64);
    float roll = .67f;
    cam.right = cam.right * cosf(roll) - cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    AMB_SKY = CYAN * .17f;
    AMB_GND = BLUE * .53f + LIGHTER_BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({.63f, -.44f, -.59f});
    SUN_COL = mix(ORANGE, FOREGROUND, .23f) * 6.f;
    FOG_S = 0;
    AO_DIST = 3;
    TOP_CALM = .66f;
    FIREFLY = 16;
    BLOOM = .94f;
    VIGN = .48f;
    LIGHT_CUT = .13f;
    flying = finished = true;
    lamp({36, 9, 45}, CYAN * 564, -Z, .53f, .82f, 2);
    lamp({74, -17, 9}, hot * 413, Y, .61f, .98f, 1);
    lamp({-64, 12, 45}, aqua * 245, -Z, .14f, .83f, 1);
    ship();
    command();
    fairings();
    keel();
    for (Motor m : motors)
        engine(m);
    railYard();
    traffic();
    for (int j = 0; j < 4; ++j) {
        V3 n = arc(PI * .5f * (j + .5f));
        shellBands(n * 83 - X * 199, n, cross(n, X));
    }
    tug(.194f, .25f, 254, 3.58f, 3.32f, -.38f, 25.f);
    tug(.227f, .274f, 271, 2.43f, 3.31f, -.47f, 26.f);
    tug(.747f, .692f, 174, 2.22f, 3.75f, .51f, 21.f);
    EMIT = plasma;
}
