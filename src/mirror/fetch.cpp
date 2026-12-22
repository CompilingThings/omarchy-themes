// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define MIRROR_GROUND false
#define MIRROR_SHIFT (94.f / 540)
#include "kit.h"

namespace express {
constexpr float F = 950, horizon = 364, grade = .078f, nose = 193;
const V3 jade = GREEN * v3(.12, 1.55, .84), ice = CYAN * v3(.24, 1.17, 1.64),
         gilt = ORANGE * v3(1.58, 1.04, .46), rose = RED * v3(1.63, .42, .86),
         ink = LIGHTER_BACKGROUND * v3(.8, 1.0, 2.15), steel = BLUE * v3(.42, .60, .68),
         brass = ORANGE * v3(.83, .65, .45), lampGold = mix(gilt, FG, .26);
const V3 forward = norm(X + UP * grade), highRail = norm(UP - X * grade);
static V3 rail(float x, float y = 0, float z = 0) { return v3(x, x * grade + y, z); }
static V3 running(float x, float y = 0, float z = 0) { return forward * x + highRail * y + Z * z; }
static void panel(float x, float y, float z, float dx, float dy, float dz) {
    boxF(running(x, y, z), v3(dx, dy, dz) * .5f, forward, highRail, Z);
}
static void neon(V3 e) {
    pen(M_GLOW, {});
    penEmis = e;
}
static void tri(V3 a, V3 b, V3 c) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    V3 n = cross(p.U, p.Vv);
    if (dot(n, n) < 1.e-8f)
        return;
    p.Wv = norm(n);
    prims.push_back(p);
}
static void quad(V3 a, V3 b, V3 c, V3 d) {
    tri(a, b, c);
    tri(a, c, d);
}
enum { ROCK = M_USER, BRIDGE, LIGHTS, CAB, CARGO };
} // namespace express
#include "fetch-sky.h"

namespace express {
static void finish(const Prim &pr, const Hit &h, V3 p, V3, float, Surf &s) {
    float y = p.y;
    if (pr.mat == ROCK) {
        float r = fbm3(p * v3(.087f, .029f, .069f), 5);
        float crack = fbm3(p * v3(.27f, .095f, .19f) + v3(r, r, r) * 2, 5);
        float grain = n3(p * .91f);
        float band = sm(.33, .68, crack) * (.6f + .71f * grain);
        float snow = sm(.48, .88, s.n.y + crack * .5f - .2f) * sm(-135, -22, y + r * 36);
        s.alb = mix(ink * (.10f + .77f * band) * (.34f + 1.6f * r), BBLU * .47, snow * band);
        s.rough = .88f;
    } else if (pr.mat == BRIDGE) {
        float d = fbm3(p * .21f, 4);
        float flow = fbm2(p.x * .78f, p.y * .096f, 4);
        s.alb *= .53f + .48f * d + .43f * flow;
    } else if (pr.mat == LIGHTS) {
        float u, v, hu, hv;
        face_uv(pr, h, u, v, hu, hv);
        if (!h.face || pr.type == BOX) {
            float a = (u + hu) / pr.par, b = (v + hv) / 4.1f;
            float dx = fabsf(fr(a) - .5f), dy = fabsf(fr(b) - .5f);
            int i = floorf(a), j = floorf(b);
            float r = h3(i, j, pr.seed), g = h3(i / 3, j, pr.seed + 999);
            if (dx > .464f || dy > .413f)
                s.alb *= .08;
            if (dx < .401f && dy < .32f) {
                s.emis = mix(pr.emis, gilt, g > .74f ? .86f : .04f) *
                         ((r + g > 1.0f ? .44f : .027f) * (.58f + 1.4f * r) * (.44f + .79f * fr(b)));
                if (fr(a * 3) < .095f)
                    s.emis *= .21f;
            } else
                s.emis = {};
        } else
            s.emis = {};
    } else if (pr.mat == CAB) {
        float a = dot(p, forward) - nose, b = dot(p, highRail);
        if (a < -13.3f && b > 14.7f && b < 20.2f && a > -39.4f + .31f * (b - 15) &&
            a < -13.9f - 1.18f * (b - 14.7f) && fabsf(a + 24.8f + .5f * (b - 15)) > .65f) {
            float band = fr((a - 2 * b) * .082f);
            s.alb = ink * .39;
            s.emis = ice * (.076f + .38f * sq(band) + .68f * sm(18.7f, 20.2f, b));
            s.refl = .13f;
            s.rough = .12f;
        } else {
            float strip = fabsf(b - 9.3f - .18f * fmaxf(0, -24 - a));
            float seam = fr(a * .166f);
            s.alb *= seam < .015f ? .24f : 1.f;
            if (strip < .49f)
                s.emis = lampGold * 2.6;
            else if (strip < 1.3f)
                s.alb = brass;
            if (b > 14.5f)
                s.alb *= .28f;
        }
    } else if (pr.mat == CARGO) {
        float a = dot(p, forward) - pr.par, b = dot(p, highRail);
        float u = (a + 28) / 7, v = (b - 6) / 12;
        float edge = sm(.27, .45, fabsf(fr(u) - .5f));
        int j = floorf(u);
        float r = h2(j, int(pr.par));
        float pulse = sm(.41, .18, fabsf(fr(u) - .5f)) * (.53f + 1.3f * sq(r));
        float fill = sm(.09, .03, fabsf(fr(u * 3) - .5f)) * .25f + .8f;
        float shelves = fr(v * 7 + .4f);
        float glow = gauss((v - .53f) * 4);
        float k = .14f + pulse * (.57f + glow * 1.78f + 1.41f * sm(.41, .29, fabsf(shelves - .5f)));
        float row = fr(u * 7);
        if (shelves > .7f && shelves < .8f)
            k *= .27f;
        if (row < .4f && shelves < .23f)
            k += 2.21f * h3(floorf(u * 7), floorf(v * 7), pr.seed);
        float ref = fr(u * .28f - v * .14f);
        V3 hue = mix(pr.emis, lampGold, (r > .86f ? .81f : .06f));
        k *= .78f + .21f * sm(.27f, .5f, v);
        s.emis =
            hue * (k * (1 - .72f * edge) * (v > .85f ? 1.75f : 1.f) * fill) + BCYA * (.61f * sm(.88, .98, ref));
        if (fr(u * 2) < .032f)
            s.emis *= .23f;
    }
}

static void wheels(float x) {
    pen(M_PANEL, ink * .41f);
    panel(x, 3.5f, 0, 15, 2.8, 14.5);
    for (int i : {-1, 1}) {
        V3 q = running(x + i * 4.5f, 2.48f, 0);
        pen(M_PLAIN, steel * .46f);
        cyl(q - Z * 7.8f, q + Z * 7.8f, 2.35f);
        pen(M_PLAIN, ink * .38f);
        cyl(q + Z * 7.72f, q + Z * 7.92f, 1.81f);
        pen(M_PANEL, brass);
        cyl(q + Z * 7.77f, q + Z * 8.06f, .82f);
        neon(mix(jade, gilt, .61f) * .91f);
        ring(q + Z * 8.08f, Z, .66f, .074f, 24);
    }
    pen(M_PANEL, ink * 1.35f);
    panel(x, 3.1f, 8.13f, 12, .74f, .39f);
    pen(M_PLAIN, brass * .66f);
    panel(x, 3.42f, 8.35f, 9, .21f, .18f);
}

static void train() {
    constexpr float pitch = 64;
    for (int k = 0; k < 5; k++) {
        float x = nose - 90 - k * pitch;
        V3 hue = mix(ice, jade, k * .23f);
        if (k == 0 || k == 3)
            hue = mix(gilt, lampGold, .18f);
        pen(M_PANEL, ink * .55f);
        panel(x, 10, 0, pitch + 1.2, 11, 6.67f);
        panel(x, 5, 0, 62, 3.9f, 17.4f);
        panel(x, 13.6f, 0, 61, 15.2f, 16.5f);
        pen(M_PANEL, brass * .67f);
        panel(x, 19.66f, 0, 61.5f, 2.08f, 17.6f);
        panel(x, 6.65f, 0, 61.2f, 1.07f, 17.9f);
        neon(hue * 3.24f);
        panel(x, 20.72f, 0, 61, .34f, 17.75f);
        panel(x, 5.05f, 0, 61, .43f, 17.8f);
        pen(CARGO, {}, .046f, .067f);
        penEmis = hue;
        penPar = x;
        panel(x, 12.9f, 8.22f, 56, 11.4f, .49f);
        for (int j = -4; j <= 4; j++) {
            float u = x + j * 7;
            pen(M_PANEL, ink);
            panel(u, 13.3f, 8.57f, j % 2 ? .43f : 1.05f, 13.22f, .64f);
            pen(M_PLAIN, brass);
            panel(u + .21f, 13.32f, 8.93f, .21f, 12.98f, .12f);
            if (j % 2 == 0) {
                neon(lampGold * 2.21f);
                panel(u, 5.84f, 9.01f, 1.9f, .36f, .21f);
            }
        }
        for (int s : {-1, 1}) {
            wheels(x + s * 18.5f);
            neon(hue * .88f);
            panel(x + s * 29.65f, 12.96f, 8.38f, .48f, 9.84f, .24f);
            pen(M_PANEL, steel * .72f);
            panel(x + s * 22, 21.74f, 0, 9.8f, 1.5f, 10.51f);
            for (int l = 0; l < 6; l++) {
                pen(M_PLAIN, ink * .71f);
                panel(x + s * 22 + 1.39f * (l - 2.5f), 22.41f, 0, .76f, .57f, 9.74f);
            }
        }
        pen(M_PANEL, steel * .75f);
        panel(x, 4, 0, 18, 3, 14);
        neon(hue * .82f);
        panel(x, 3.79f, 7.11f, 16, .36f, .55f);
        lamp(running(x, 5.87f, 10.31f), hue * 87);
    }
    // Streamlined control car. Sweep a rounded cross section down the
    // tapered prow. The dark windscreen and waistline wrap around its nose.
    auto body = [](float u, float a) {
        float t = sm(-26, -.3f, u);
        float r = sqrtf(sat(1 - sq(sat((u + 6) / 6))));
        float y = mixf(13.5f, 7.7f, t);
        float h = mixf(10.1f, 4.2f, t);
        float c = cosf(a), s = sinf(a);
        return running(nose + u, y + h * r * copysignf(powf(fabsf(c), .61f), c),
                       9.55f * r * copysignf(powf(fabsf(s), .61f), s));
    };
    pen(CAB, BCYA * .83f, .14f, .27f);
    for (int i = 0; i < 58; i++)
        for (int j = 0; j < 48; j++) {
            float u = i - 58, a = j * 2 * PI / 48, b = (j + 1) * 2 * PI / 48;
            quad(body(u, a), body(u + 1, a), body(u + 1, b), body(u, b));
        }
    wheels(nose - 43);
    wheels(nose - 19);
    for (int j = 0; j < 10; j++) {
        pen(M_PANEL, ink * .44);
        panel(nose - 55 + j * 1.37f, 17.4f, 9.41f, .66f, 6.31f, .29f);
        neon(jade * .59f);
        panel(nose - 55 + j * 1.37f, 15.62f, 9.65f, .25f, 1.77f, .23f);
    }
    pen(M_PANEL, steel * .56f);
    panel(nose - 44, 23.08f, 0, 22, 3.5f, 10.6f);
    pen(M_PLAIN, ink);
    panel(nose - 28, 4.83f, 9.04f, 39, 1.52f, .49f);
    neon(lampGold * 8.2f);
    panel(nose - 27, 6.26f, 9.29f, 41, .62f, .43f);
    neon(lampGold * 14);
    ell(running(nose - 4.86f, 7.6f, 7.77f), v3(3.9, 1.18f, .92f), -.31f);
    lamp(running(nose - 3, 8, 10), lampGold * 219);
    pen(M_PANEL, ink);
    panel(nose - 346 - 31, 9.3f, 0, 3.5, 11, 12.5);
    neon(rose * 6.5);
    sph(running(nose - 379, 11, 6.31f), 1.22f);
}

static void permanentWay() {
    // All heights are normal to the grade. The wheel treads are at
    // 2.48 - 2.35, just above the tops of the ties.
    pen(M_PLAIN, ink * .81f);
    for (int i = -161; i <= 161; ++i)
        panel(2.5f * i, -.2475f, 0, 1.02f, .235f, 16.69f);
    for (int side : {-1, 1}) {
        pen(M_PLAIN, steel * .68f, .12f, .2f);
        panel(0, -.052f, side * 7.21f, 808, .161f, .31f);
        penEmis = mix(gilt, ice, .46f) * .18f;
        panel(0, .076f, side * 7.21f, 808, .108f, .47f);
    }
}

static void crossing() {
    pen(M_PANEL, steel * .42f);
    penPar = 7;
    panel(0, -5, 0, 817, 8.5, 28);
    pen(M_STONE, ink);
    panel(0, -9.57f, 0, 816, 3.2, 24);
    pen(M_PLAIN, brass * .62f);
    panel(0, -1, 0, 814, 1.29, 29);
    for (int side : {-1, 1}) {
        V3 hue = side == 1 ? rose : jade;
        for (int j = 0; j < 2; j++) {
            neon(mix(hue, gilt, .45f) * (j ? .41f : .96f));
            panel(side * 196, -2.37 - j * 5.46, 14.2, 392, .45, .66);
        }
    }
    for (int i = -79; i <= 79; i++) {
        float x = 5 * i;
        pen(M_PLAIN, ink * .7f);
        panel(x, -4.82, 14.43, .64, 7.2, 1.51);
        if (i % 4 == 0) {
            pen(M_PANEL, brass * .7f);
            panel(x, -4.7, 14.99, 5.7, 2.59f, 1.31);
            neon(lampGold * 4.1f);
            panel(x, -4.55, 15.77, 3.46, 1.04, .58);
        }
    }
    for (int k = -2; k <= 2; k++) {
        float x = k * 160;
        V3 hue = x > 0 ? rose : jade;
        pen(M_STONE, ink * .92f);
        box(rail(x, -144), v3(8.9f, 137, 15));
        for (int i : {-1, 1}) {
            pen(M_PANEL, steel * .32f);
            penPar = 5;
            box(rail(x + i * 8.9f, -143, 0), v3(1.74f, 136, 16));
            neon(mix(hue, gilt, .33f) * .77f);
            box(rail(x + i * 8.49f, -135, 16.1), v3(.23f, 113, .28f));
        }
        pen(M_PANEL, ink * 1.24f);
        penPar = 6;
        for (int j : {18, 91, 106, 174}) {
            box(rail(x, -j), v3(12, 2.8, 17));
            neon(gilt * 1.6f);
            box(rail(x, -j + .11f), v3(12.22f, .45f, 17.31f));
            pen(M_PANEL, ink * 1.24f);
        }
        pen(M_PANEL, steel * .66f);
        box(rail(x, -13), v3(10, 4.68, 17.5));
        neon(gilt * 3);
        for (int i = -2; i <= 2; i++)
            box(rail(x + i * 3, -13, 17.51f), v3(.65f, 2.2f, .33f));
        lamp(rail(x, -22, 19), gilt * 177);
    }
    for (int k = -2; k < 2; k++) {
        float x = (k + .5f) * 160;
        V3 hue = x > 0 ? rose : jade;
        auto arch = [=](float a, float z, float r) {
            return rail(x + r * sinf(a), -100 + (r + 13) * cosf(a), z);
        };
        for (int side : {-1, 1}) {
            float z = side * 11;
            for (int i = 0; i < 144; i++) {
                float a = PI * (i / 144.f - .5f), b = a + PI / 144;
                pen(BRIDGE, steel * .29f);
                quad(arch(a, z + 2, 67), arch(b, z + 2, 67), arch(b, z + 2, 76), arch(a, z + 2, 76));
                quad(arch(a, z - 2, 67), arch(b, z - 2, 67), arch(b, z + 2, 67), arch(a, z + 2, 67));
                for (float r : {68.f, 75.f}) {
                    pen(M_PLAIN, brass * .54f);
                    rcone(arch(a, z + 2, r), arch(b, z + 2, r), .76f, .76f);
                    if (side > 0) {
                        neon(mix(hue, gilt, .55f) * .67f);
                        rcone(arch(a, z + 2.76f, r), arch(b, z + 2.76f, r), .19f, .19f);
                    }
                }
                if (i % 6 == 0) {
                    pen(M_PLAIN, ink);
                    beam(arch(a, z + 2, 67), arch(a, z + 2, 76), .69f, .73f);
                }
            }
            for (int i = -8; i <= 8; i++) {
                float u = 8 * i, a = asinf(u / 72.f);
                V3 p = arch(a, z, 72), q = rail(x + u, -8, z);
                pen(M_PANEL, ink);
                beam(p, q, 1.05f, 1.68f);
                if (abs(i) > 4)
                    beam(p, rail(x + u - (i < 0 ? -8 : 8), -8, z), .54f, .85f);
            }
        }
    }
}
static void station(int side) {
    V3 hue = side < 0 ? jade : rose;
    V3 tint = mix(hue, side < 0 ? ice : gilt, .27f);
    float x = 361 * side;
    V3 ground = rail(x);
    pen(M_STONE, ink * 1.1f);
    box(ground - UP * 125, v3(72, 119, 38));
    V3 shoulder = ground - X * (side * 74) + Z * 19;
    box(shoulder - UP * 125, v3(7.31f, 119, 8.3f));
    pen(M_PANEL, steel * .39f);
    box(shoulder - UP * 87 + Z * 8, v3(4.21f, 81, 1.9f));
    for (int j : {-1, 1}) {
        neon(tint * .64f);
        box(shoulder - UP * 89 + Z * 9.96f + X * j * 3.7f, v3(.31f, 66, .36f));
    }
    for (int j : {14, 45, 59, 98}) {
        pen(M_PANEL, ink);
        box(shoulder - UP * j, v3(8.2f, 2.7f, 10.48f));
        neon(gilt * .85f);
        box(shoulder - UP * j, v3(8.41f, .36f, 10.78f));
    }
    // Fluted abutments meet the viaduct. Copper girders fan out under
    // the waiting rooms, with a service gallery below the deck.
    for (int k = 0; k < 6; k++) {
        V3 foot = ground + X * (side * (k * 25 - 69)) + Z * 40;
        pen(M_PANEL, steel * .31f);
        penPar = 3.7f;
        box(foot - UP * 97, v3(4.2f, 89, 4.4f));
        pen(M_PANEL, ink * .42f);
        box(foot - UP * 89 + Z * 4.8f, v3(2.7f, 81, 1.32f));
        for (int j : {-1, 1}) {
            pen(M_PLAIN, brass * .56f);
            box(foot - UP * 89 + Z * 6.2f + X * j * 2.22f, v3(.62f, 81, .39f));
            neon(tint * .65f);
            box(foot - UP * 75 + Z * 6.6f + X * j * 1.65f, v3(.22f, 53, .33f));
        }
        pen(M_PANEL, steel * .32f);
        for (float y : {-11.f, -40.f, -81.f, -98.f}) {
            box(foot + UP * y, v3(5.3f, 2.17f, 6.91f));
            neon(gilt * .84f);
            box(foot + UP * y, v3(5.57f, .36f, 7.2f));
            pen(M_PANEL, steel * .32f);
        }
        for (int j = 0; j < 3; j++) {
            neon(tint * 1.57f);
            box(foot - UP * (17 + j * 2) + Z * 6.3f, v3(1.75f, .42f, .32f));
        }
        if (k < 5) {
            V3 start = foot + X * (side * 12.5f);
            for (int j : {-1, 1}) {
                pen(M_PANEL, brass * .52f);
                beam(start - UP * 31 + X * (side * j * 11), start - UP * 9, .98f, 1.29f);
            }
            pen(M_PANEL, ink);
            box(start - UP * 40, v3(12.5f, 2.1f, 2.7f));
            pen(LIGHTS, ink);
            penEmis = tint * .44f;
            penPar = 3.23f;
            box(start - UP * 33.5f - Z, v3(12.5f, 4.4f, 1.5f));
            neon(gilt * 2.53f);
            box(start - UP * 13 + Z * 2, v3(2.7f, .66f, 1.31f));
            lamp(start - UP * 15 + Z * 5, tint * 224);
        }
    }
    pen(M_PANEL, ink);
    box(ground - UP * 4, v3(80, 5, 45));
    neon(tint * 1.48f);
    box(ground - UP * 3, v3(80.2f, .51f, 45.51f));
    // Barrel roof over the platform, open towards the viaduct.
    for (int i = 0; i < 6; i++) {
        V3 a = ground + X * (side * (i * 24 - 59));
        pen(M_PANEL, steel * .42f);
        for (float z : {-32.f, 32.f}) {
            V3 b = a + Z * z;
            cyl(b, b + UP * 28, 1.14f);
            for (int j : {-1, 1})
                beam(b + UP * 15, b + UP * 28 + X * (j * 8), .62f, .7f);
            neon(gilt * 1.3f);
            cyl(b + UP * 18, b + UP * 20, 1.4f);
            pen(M_PANEL, steel * .42f);
        }
        for (int k = 0; k < 38; k++) {
            float r = k * PI / 38, t = (k + 1) * PI / 38;
            auto pt = [&](float v) { return a + UP * (27 + 17 * sinf(v)) + Z * (32 * cosf(v)); };
            rcone(pt(r), pt(t), .91f, .91f);
            if (i < 5) {
                pen(BRIDGE, ink * .72f);
                quad(pt(r), pt(t), pt(t) + X * (side * 24), pt(r) + X * (side * 24));
                pen(M_PANEL, steel * .42f);
            } else if (i == 5) {
                neon(tint * .94f);
                rcone(pt(r) + X * side, pt(t) + X * side, .51f, .51f);
                pen(M_PANEL, steel * .42f);
            }
        }
        if (i < 5) {
            V3 p = a + X * (side * 12) + UP * 14 + Z * 12;
            pen(LIGHTS, ink * .52f);
            penEmis = tint;
            penPar = 5.8f;
            box(p, v3(12, 13, 1));
            neon(gilt * 2.81f);
            box(p + UP * 12 + Z * 20, v3(12, .69f, .65f));
            lamp(p + UP * 10 + Z * 21, tint * 159);
        }
    }
    for (int j = 0; j < 3; j++) {
        float z = j ? -34 : -62;
        float off = j == 0 ? 0 : j == 1 ? 60 : -52;
        float rad = j == 0 ? 39 : j == 1 ? 17 : 14;
        float h = j == 0 ? 137 : j == 1 ? 71 : 56;
        V3 base = ground + v3(side * off, 0, z);
        auto drum = [&](float a, float b, float r) { cyl(base + UP * a, base + UP * b, rad * r); };
        pen(LIGHTS, ink * .68f);
        penEmis = tint;
        penPar = 3.39f;
        drum(0, h, .91);
        for (int k = 0; k < 4; k++) {
            float y = h - (j == 0 ? 16 : 7) * k;
            float w = k == 0 ? 1.13f : 1.01f;
            pen(M_PANEL, steel * .39f);
            penPar = 5;
            drum(y - 4.5f, y, w);
            neon(k % 2 == 0 ? tint * 1.85f : gilt * 1.41f);
            drum(y - 1.52f, y - .77f, w + .012f);
        }
        if (!j) {
            pen(M_PANEL, ink);
            drum(h, h + 3, .96f);
            pen(M_TANK, steel * .31f, .07f, .21f);
            dome(base + UP * (h + 2), v3(rad * .93f, 24, rad * .93f));
            for (int k = 0; k < 14; k++) {
                float a = k * 2 * PI / 14;
                V3 u = v3(cosf(a), 0, sinf(a));
                V3 p = base + u * (rad * .924f);
                pen(M_PANEL, steel * .45f);
                cyl(p + UP * 39, p + UP * (h - 3), 1.61f);
                neon(tint * 1.28f);
                cyl(p + UP * 47 + u * 1.63f, p + UP * (h - 6) + u * 1.63f, .47f);
                pen(M_PLAIN, brass);
                V3 prev = p + UP * (h + 2);
                for (int l = 1; l <= 23; l++) {
                    float b = l * PI / 46;
                    V3 q = base + u * (rad * .94f * cosf(b)) + UP * (h + 2 + 24 * sinf(b));
                    rcone(prev, q, .52f, .52f);
                    prev = q;
                }
            }
            for (int k = 0; k < 4; k++) {
                float y = h + 24 + k * 4;
                pen(M_PANEL, ink);
                drum(y, y + 4, .38f - .087f * k);
                neon(tint * 2.2f);
                drum(y + 2, y + 3, .385f - .087f * k);
            }
            pen(M_PLAIN, steel);
            rcone(base + UP * (h + 33), base + UP * (h + 67), 1.31f, .28f);
            neon(gilt * 4.5);
            sph(base + UP * (h + 67), 1.38f);
            lamp(base + UP * (h + 68), tint * 514);
        } else {
            pen(M_PANEL, steel * .39f);
            drum(h, h + 4, .82f);
            for (int i = -1; i <= 1; i++) {
                V3 b = base + UP * (h + 4) + X * i * 6;
                float t = i == 0 ? 29 : 13;
                cyl(b, b + UP * t, .49f);
                neon(i == 0 ? gilt * 3 : tint);
                sph(b + UP * t, .93f);
                pen(M_PANEL, steel * .39f);
            }
        }
    }
    for (int i = -17; i <= 17; i++) {
        V3 p = ground + X * i * 4.3f + Z * 42;
        pen(M_PANEL, steel);
        cyl(p, p + UP * 6, .34f);
        if (i < 17) {
            for (float y : {2.f, 4.5f})
                beam(p + UP * y, p + UP * y + X * 4.3f, .16f, .18f);
        }
        if (i % 4 == 0) {
            cyl(p, p + UP * 13, .41f);
            neon(lampGold * 3);
            cyl(p + UP * 12, p + UP * 14.3f, .92f);
        }
    }
}

static V3 bluff(float x, float z, int side) {
    if (z > 225) {
        float off = z - 225;
        V3 rim = bluff(x, 225, side);
        float a = fbm2(x * .077f, off * .025f, 5);
        float b = fbm2(x * .027f, off * .009f, 4);
        float t = sm(0, 40, off);
        V3 edge = v3(side * (-.063f * off + 11 * (a - .5f)), 0, off * .14f + 35 * (a - .5f) + 62 * (b - .5f));
        return rim + edge * t - UP * off;
    }
    float a = fbm2(x * .023, z * .017f + 44, 6);
    float b = fbm2(x * .048f + a, z * .051f + 91, 5);
    float y = (x - 380) * .64f + 66 * (a - .5f) + 49 * (b - .5f) - 63;
    if (z > 37)
        y += -27 + 79 * sm(71, 209, z);
    if (x < 438)
        y = fminf(y, -10);
    float p = x - 31 * sq(sm(339, 245, x)) + 19 * (a - .5f);
    y -= 274 * sq(sm(325, 246, x));
    return rail(p * side, y, z);
}
static void mountainside(int side) {
    pen(ROCK, ink);
    for (int j = -56; j < 160; j++) {
        float z = j * 3;
        for (int i = 82; i < 218; i++) {
            float x = i * 3;
            quad(bluff(x, z, side), bluff(x + 3, z, side), bluff(x + 3, z + 3, side), bluff(x, z + 3, side));
        }
    }
    Rng rng{662};
    auto r = [&]() { return rng.f(); };
    for (int j = 0; j < 790; j++) {
        float x = 262 + r() * 263, z = r() * 342 - 132;
        V3 p = bluff(x, z, side) - UP * 3;
        if (x < 440 && z < 76 && z > -100)
            continue;
        float h = (15 + 73 * sq(r())) * (.61f + .68f * sm(296, 438, x));
        V3 top = p + UP * h;
        pen(BRIDGE, ink * .19f);
        rcone(p, top, h * .018f, h * .003f);
        int n = 36 + int(1.68f * h);
        for (int k = 0; k < n; k++) {
            float t = .11f + .89f * r(), a = k * 2.4f;
            float w = h * (1.03f - t) * (.09f + .165f * r());
            V3 b = mix(p, top, t);
            V3 tip = b + v3(cosf(a), r() * .41f - .49f, sinf(a)) * w;
            V3 v = v3(sinf(a), 0, -cosf(a)) * w * .23f;
            pen(BRIDGE, ink * (.11f + .29f * r()));
            tri(b + UP * w * .34f, tip + v * .47f, tip - v * .47f);
            tri(tip, b - UP * w * .29f, b + UP * w * .37f);
            if (w > 1.8f && z > 31) {
                for (int l = 0; l < 7; l++) {
                    float u = .26f + .71f * h3(k, l, 51), n = 1.24f - u;
                    V3 c = mix(b, tip, u);
                    V3 q = c + v * (l % 2 ? 1.f : -1.f) * n - UP * (w * (.10f + .22f * h3(k, l, 73)));
                    tri(c + UP * (.19f * w * n), c + (b - tip) * (.25f * n), q);
                }
            }
        }
    }
}

static V3 aerial(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.1f || o.z < F - .5f)
        return {};
    float x = 480 - F * d.x / d.z, y = horizon + F * d.y / d.z;
    V3 c = cloud.read(x, y, tr);
    // Scatter the thin high-altitude haze behind the nearest cloud bank.
    // The engine's separate additive fog would shine through opaque cloud.
    if (dist < T_FAR) {
        float tau = .000056f * dist * expf((40 - d.y * dist * .5f) / 350);
        float ext = expf(-tau);
        c += FOG_AMB * (tr * (1 - ext));
        tr *= ext;
    }
    float u0 = fabsf(x - 480) - 340;
    float v0 = y - 236 + (x - 480) * grade;
    V3 tint = x < 480 ? jade : rose;
    c += tint *
         ((.014f * gauss(u0 / 65) * gauss(v0 / 97) + .028f * gauss(u0 / 84) * gauss((v0 - 58) / 24)) * tr);

    float u = x - 480 - (nose - 4), v = y - 324 + (nose - 4) * grade + 8;
    if (fabsf(u) < 116 && fabsf(v) < 39) {
        c += lampGold * (gauss(u / 26) * gauss(v / 1.4f) * .63f + gauss(u / 13) * gauss(v / 8) * .71f);
        if (u > 0)
            c += lampGold * (.49f * gauss((v + u * grade) / (2 + u * .135f)) * gauss(u / 57) * sm(0, 5, u) *
                             sm(116, 91, u));
    }
    float dy = y - 324 + (x - 480) * grade;
    float t = x - 294;
    if (t > -135 && t < 423 && fabsf(dy) < 96) {
        float segment = sat(t / 350);
        V3 hue = mix(jade, ice, segment);
        if (t < 389 && t > -50) {
            float hot = sm(0, .72f, gauss((t - 95) / 32) + gauss((t - 287) / 30));
            V3 glow = mix(hue, lampGold, hot);
            c += glow * (.059f * gauss((dy + 11) / 19) * sm(-43, 0, t) * sm(370, 322, t));
        }
        if (t < 12) {
            float s = sm(6, -117, t);
            float v = dy + 10 + 5 * s * s;
            c += hue * (.32f * gauss(v / 7) * gauss((t + 11) / 57) * sm(10, -3, t));
            for (int i = -5; i <= 5; i++) {
                float a = v - i * (.68f + .16f * abs(i) + 1.12f * s) - s * 5 * sin(t * .041f + i * 41);
                float k = gauss(a / (.18f + .18f * h1(i + 6)));
                float w = fr(t * .043f + h1(i + 36)) - .5f;
                c += mix(hue, lampGold, h1(i + 7)) *
                     (k * sm(8, 0, t) * sm(-104, -34, t) * (.67f + 5.45f * gauss(w / .084f)));
            }
        }
    }
    return c;
}
} // namespace express
static V3 sky(V3 d) {
    using namespace express;
    if (d.z > -.1f)
        return BLUE * .12;
    return mountains(480 - F * d.x / d.z, horizon + F * d.y / d.z);
}
static void build_scene() {
    using namespace express;
    cam = {v3(0, -40, F), -Z, X, UP, F / 540.f};
    T_FAR = 2120;
    FOG_S = 0;
    FOG_H = 350;
    FOG_AMB = BLUE * v3(.084, .121, .195);
    AMB_SKY = BLUE * v3(.44, .52, .76);
    AMB_GND = MAGENTA * v3(.047, .056, .13);
    SUN_ON = true;
    SUN_DIR = norm(v3(-.51f, .93f, -.53f));
    SUN_COL = BCYA * 1.4f;
    SUN_SOFT = .043f;
    FIREFLY = 19;
    BLOOM = 1.96;
    EXPOSURE = 1;
    AO_DIST = 7;
    VIGN = .56f;
    TOP_CALM = .63f;
    PXK = 960.f / image_width / F * .48f;
    USER_SURF = finish;
    EMIT = aerial;
    weather();
    crossing();
    train();
    for (int side : {-1, 1}) {
        station(side);
        mountainside(side);
    }
    permanentWay();
}
