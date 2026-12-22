// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// At water level in the gallery, the last line of a raster is still lit.
constexpr float SHADOW = 0, CENTER_X = 0, CENTER_Y = 0;
constexpr float horizon = 362, lens = 510;
constexpr float LENS_SHIFT = (horizon - 270) / 540;
constexpr bool GROUND_PLANE = true;
constexpr float BLOOM_PROFILE[] = {.086f, .065f, .054f, .055f, .061f, .059f, .053f, .057f, .070f};
#include "strokes.h"

const V3 X = {1, 0, 0}, Y = {0, 1, 0}, Z = {0, 0, 1};
const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f, cobalt = azure * azure * azure,
         glow = mix(ORANGE, ACCENT, .75f);
const V3 dusk = mix(cobalt, MAGENTA *MAGENTA, .139f);
const V3 alloy = mix(BLUE, FOREGROUND, .53f), cast = BLUE * .24f, chrome = alloy * .69f;
const V3 window = {10.3f, 24.2f, -47}, tracepoint = {10.3f, 8.21f, -47};
const float radius = 15.3f;
using night::gauss;
enum { STEEL = M_USER, RACK, GLASS, LAST, VENTS, CORD };
static void lit(V3 col) {
    pen(M_GLOW, {});
    penEmis = col;
}

static V3 sky(V3 d) {
    float u = d.x / d.y, v = d.z / d.y;
    float cloud = fbm2(u * 2 + 4, v * 3, 6);
    float haze = fbm2(u * 3 - cloud, v * 4 + cloud, 7);
    float filament = fbm2(u * 4 + 2 * haze + cloud, v * 13 + 6 * cloud, 7);
    return mix(dusk * .047f, mix(ice, BRIGHT_MAGENTA, .21f) * .49f,
               sm(.23f, .83f, filament * cloud + haze * .33f));
}

// The mostly still surface is broken by drops falling off the looms.
static void ground_surf(V3 p, float dist, Surf &s) {
    float x = p.x, z = p.z;
    s.alb = cobalt * .042f;
    s.rough = .018f;
    s.refl = .38f;
    float a = n2(x * .23f, z * 1.8f) - .5f;
    float b = n2(x * .52f, z * 4.4f + 1.3f * a) - .5f;
    float h = .014f * (a + .65f * b + .31f * (n2(x * 2, z * 11 + b) - .5f));
    V3 tilt = {b * .0018f, 1, h};
    auto drop = [&](float x0, float z0, float r, float w) {
        V3 v = p - v3(x0, 0, z0);
        float l = len(v) + .001f;
        float q = (l - r) / w;
        tilt += v * (.032f * gauss(q / 1.9f) * sinf(q * 6.28f) / l);
    };
    drop(-6.1f, -15.5f, 2.2f, .28f);
    drop(-3, -26, 1.26f, .16f);
    drop(6.1f, -18.7f, 3, .29f);
    drop(13.5f, -27.8f, 1.8f, .22f);
    drop(3, -34, 2.5f, .31f);
    s.n = norm(tilt);
}

// Superelliptic glass. The highlights bend more tightly near the frame.
static void tube(float u, float v, V3 rd, bool live, Surf &s, const Prim &pr) {
    float x = u / .879f, y = (v - .053f) / .785f;
    float k = powf(sq(sq(x)) * sq(x) + sq(sq(y)) * sq(y), 1 / 6.f);
    float scuff = fbm2(u * 29, v * 61, 4);
    s.alb *= .74f + .42f * scuff;
    if (k < 1) {
        float l = dot(rd, pr.U) + .36f * x + .26f * x * sq(sq(x));
        float m = dot(rd, pr.Vv) + .31f * y + .37f * y * sq(sq(y));
        float edge = sm(.75f, 1, k);
        V3 c = azure * .002f + ice * (.003f * scuff);
        float height = pr.c.y - 4;
        float lobe = .43f + .56f * h1(pr.seed);
        float f = sm(.17f, .76f, m + .012f * height);
        float w = sm(.33f, .47f, m - .036f * l) * sm(.87f, .52f, m);
        float broad = gauss((l + .41f) * 2.2f);
        float bars = sm(.89f, .96f, sinf(39 * l)) * sm(.27f, .47f, m);
        float lamp = gauss((m - .24f + height * .031f) * 62) * sm(.27f, .18f, fabsf(l - .43f));
        c +=
            mix(ice, azure, .56f) * (f * (.028f + .097f * broad) + w * .031f + .051f * bars + .104f * lamp) * lobe;
        c *= 1 - .54f * edge;
        float reach = gauss((k - .96f) * 54);
        c += ice * (.032f * reach * sat(y) + .007f * sq(k) * sq(scuff));
        // A little colour from the last beam catches on the old glass.
        if (!live) {
            float du = dot(pr.U, norm(tracepoint - pr.c));
            c += MAGENTA *
                 (.041f * (.24f + .76f * h1(pr.seed + 26)) * gauss((l - du) * 75) * gauss((m - .17f) * 5.8f));
            c *= .53f + .47f * sm(-.4f, .5f, m);
        }
        if (live) {
            // The scan collapses to a horizontal streak before it leaves.
            float screen = sm(.99f, .71f, k);
            float curl = y * (1 + .114f * sq(x));
            float lines = .76f + .24f * cosf(273 * curl);
            c += ORANGE * (lines * screen * (.24f + .73f * gauss(y * 2.24f)));
            c += glow * (gauss(x * .95f) * screen * (2.1f * gauss(y * 14) + .8f * gauss(y * 5)));
            c += YELLOW * (sm(.96f, .63f, fabsf(x)) * gauss(y * 120) * 12);
            c += ACCENT * (gauss(x * 6) * gauss(y * 1.82f) * 1.63f);
            // The lip of the tube catches a second reflection of the light.
            c += mix(ice, ACCENT, sm(.02f, -.47f, y)) * (gauss((k - .982f) * 118) * (.034f + .17f * sq(y)));
            c += ORANGE * (gauss((k - .966f) * 56) * gauss(y * 4.11f) * .33f);
            c += ice * (.131f * sm(.4f, .89f, y) * gauss((x + .47f) * 4));
        }
        s.alb = {};
        s.emis = c;
        s.refl = .022f;
        s.rough = .23f;
        s.n = norm(s.n + pr.U * (.20f * x + .22f * x * sq(sq(x))) + Y * (.21f * y + .22f * y * sq(sq(y))));
        return;
    }
    if (k < 1.093f) {
        s.alb *= .084f;
        float rubber = sm(1, 1.011f, k) * sm(1.073f, 1.046f, k);
        s.emis *= .21f;
        s.emis += (live ? ORANGE * .36f : ice * .022f) * rubber * (1.07f - .39f * sq(y));
        if (live) {
            s.emis += ice * (gauss((k - 1.071f) * 340) * (.031f + .29f * sat(-y - x * .32f)));
            s.emis += glow * (gauss((k - 1.032f) * 238) * (.066f + .23f * gauss(y * 2.68f)));
            s.emis += ORANGE * (gauss(y * 4.28f) * rubber * .24f);
        }
        s.emis += (live ? glow : ice) * ((.016f + .1f * sat(-y)) * gauss((k - 1.072f) * 180));
        s.n = norm(s.n - (pr.U * x + Y * y) * 1.52f);
    }
    if (live && k >= 1.093f && fabsf(u) > .956f && fabsf(v) < .818f) {
        float line = gauss((fabsf(u) - .977f) * 114);
        s.alb *= 1 - .69f * line;
        s.emis += ice * (line * .035f * gauss((v - .15f) * 1.3f));
    }
    if (v < -.833f && fabsf(u) < .93f) {
        if (v < -.854f && v > -.969f && u > .7f)
            s.alb *= .14f;
        if (v > -.957f && v < -.858f && u < .56f) {
            float z = fr(42 * u);
            if (z < .56f)
                s.alb *= .12f;
            if (live) {
                if (z < .56f && fr(91 * v) < .58f)
                    s.emis += glow * .012f;
                if (z > .59f && z < .66f)
                    s.emis += ORANGE * .18f;
            }
        }
        if (v > -.938f && v < -.888f && u > .72f && u < .9f)
            s.emis += live ? glow * (fr(u * 49) > .14f ? 2.5f : .11f) : azure * .027f;
    }
    if (v < .89f && fabsf(u) > .96f)
        s.alb *= .37f;
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        return;
    float fresnel = sq(1 - sat(-dot(rd, s.n)));
    float crown = sm(-.28f, .86f, s.n.y);
    float a = .17f + .83f * sat(dot(s.n, norm(window - p)));
    s.emis += mix(azure, dusk, .52f) * ((.008f + .15f * fresnel + .09f * crown) * a) * sqrtf(lum(s.alb) * 3);
    if (pr.mat == CORD) {
        float rib = sm(.13f, .81f, fr(h.lp.y * 24));
        s.alb *= .52f + .53f * rib;
        s.emis += ice * (.034f * sq(fresnel) * rib);
    }
    if (pr.type != BOX)
        return;
    bool side = h.face % 3 == 0;
    float u = side ? h.lp.z : h.lp.x, v = h.lp.y;
    float A = side ? pr.h.z : pr.h.x, B = pr.h.y;
    V3 U = side ? pr.Wv : pr.U, V = pr.Vv;
    if (h.face % 3 == 1) {
        v = h.lp.z;
        B = pr.h.z;
        V = pr.Wv;
    }
    float du = A - fabsf(u), dv = B - fabsf(v);
    float d = fminf(du, dv);
    if (pr.mat == RACK || pr.mat == VENTS) {
        float x = u * .59f, z = v * .36f;
        float tone = h3(floorf(x), floorf(z), pr.seed);
        s.alb *= (.63f + tone * .63f) * (.7f + n2(u * 16, v * 21) * .52f);
        if (fr(x) < .029f || fr(z) < .019f)
            s.alb *= .13f;
        if (tone < .29f && fr(x) > .18f && fr(x) < .82f && fr(z) > .21f && fr(z) < .89f && fr(z * 21) < .57f)
            s.alb *= .21f;
        if (pr.mat == VENTS && fr(v * 5.2f) < .63f && du > .15f && dv > .22f)
            s.alb *= .075f;
    }
    if (pr.mat == STEEL || pr.mat == LAST || pr.mat == GLASS) {
        float rub = fbm2(u * 1.78f + pr.seed * .2f, v * 1.99f, 5);
        s.alb *= .62f + .84f * rub;
        float chip = gauss(d * 8) * sm(.57f, .78f, rub) * sm(.33f, .82f, n2(u * 36, v * 34));
        s.alb += chrome * (.63f * chip);
    }
    if ((pr.mat == GLASS || pr.mat == LAST) && h.face == 2)
        tube(u / A, v / B, rd, pr.mat == LAST, s, pr);
    float bevel = fminf(.093f, .31f * fminf(A, B));
    if (d < bevel) {
        s.n = norm(s.n + (du < dv ? U * copysignf(1, u) : V * copysignf(1, v)) * sm(bevel, 0, d));
        s.emis += ice * (.086f * a * sm(bevel, 0, d));
    }
}

struct Bay {
    V3 o, r, f;
    float yaw;
    Bay(V3 p, float angle) : o(p), r{cosf(angle), 0, sinf(angle)}, f{-sinf(angle), 0, cosf(angle)}, yaw(angle) {}
    V3 pt(float x, float y, float z) const { return o + r * x + Y * y + f * z; }
    void slab(float x, float y, float z, float w, float h, float d) const {
        boxY(pt(x, y, z), v3(w, h, d) * .5f, yaw);
    }
};
static void cable(V3 p, V3 q, float sag, float radius) {
    V3 prev = p;
    for (int j = 1; j <= 32; j++) {
        float u = j / 32.f;
        V3 next = mix(p, q, u) - Y * (4 * sag * u * (1 - u));
        rcone(prev, next, radius, radius);
        prev = next;
    }
}

static void monitor(V3 o, float yaw, float w, bool live, bool near) {
    Bay b(o, yaw);
    float h = w * .69f;
    V3 paint = alloy * (live ? .67f : .14f + .35f * h1(penSeed));
    pen(VENTS, paint * .71f, .11f, .32f);
    b.slab(0, 0, -w * .245f, w * .91f, h * .89f, w * .41f);
    pen(STEEL, cast);
    b.slab(0, 0, -w * .145f, w * .97f, h * .96f, w * .14f);
    pen(live ? LAST : GLASS, paint, .081f, .36f);
    b.slab(0, 0, -w * .044f, w, h, w * .088f);
    if (near) {
        // Stops, trim and a pair of recessed rotary controls.
        pen(STEEL, chrome * .87f, .11f, .28f);
        b.slab(0, -.492f * h, .023f, .97f * w, .017f * h, .089f);
        b.slab(0, .489f * h, .023f, .97f * w, .023f * h, .089f);
        for (int i = 0; i < 2; i++) {
            V3 p = b.pt((.299f + .034f * i) * w, -.449f * h, .002f);
            pen(STEEL, cast * .23f, .13f);
            cyl(p, p + b.f * .073f, .023f * h);
            pen(STEEL, chrome, .12f);
            cyl(p + b.f * .043f, p + b.f * .105f, .017f * h);
            pen(STEEL, cast, .081f);
            cyl(p + b.f * .10f, p + b.f * .163f, .015f * h);
            V3 q = p + b.f * .166f;
            V3 dir = Y * (i ? .8f : 1) + b.r * (i ? .6f : -.24f);
            pen(STEEL, alloy);
            beam(q + dir * (h * .003f), q + dir * (h * .014f), .009f, .011f);
        }
        for (int j = -10; j <= 10; j++) {
            if (j % 4 == 0 || h2(j, penSeed) < .52f)
                continue;
            pen(STEEL, cast * .5f);
            b.slab(j * w * .04f, -h * .48f, .014f, .032f * w, .004f * h, .032f);
        }
    }
    for (int i : {-1, 1}) {
        pen(STEEL, cast);
        b.slab(i * .47f * w, 0, -w * .26f, w * .05f, h * .56f, w * .17f);
        V3 p = b.pt(i * .48f * w, 0, -w * .23f);
        cyl(p, p + b.r * (i * .082f * w), w * .104f);
        pen(STEEL, chrome, .18f, .28f);
        cyl(p + b.r * (i * .06f * w), p + b.r * (i * .071f * w), w * .119f);
        if (!near)
            continue;
        // Retainers, edge seals, hinges and latches.
        if (live) {
            for (float j : {-.382f, .017f, .41f}) {
                V3 a = b.pt(i * w * .488f, j * h, .001f);
                pen(STEEL, cast * .31f);
                cyl(a, a + b.f * .044f, .129f);
                pen(STEEL, chrome, .15f);
                cyl(a + b.f * .035f, a + b.f * .077f, .094f);
                pen(STEEL, cast * .44f);
                beam(a + b.f * .078f - b.r * .059f, a + b.f * .078f + b.r * .059f, .018f, .009f);
            }
            pen(RACK, cast);
            b.slab(i * .496f * w, 0, -w * .032f, .015f * w, h * .87f, .054f * w);
            for (int k : {-1, 1}) {
                pen(STEEL, cast);
                b.slab(i * .5f * w, .424f * h * k, -.027f * w, .028f * w, .042f * h, .061f * w);
                pen(STEEL, chrome);
                b.slab(i * .487f * w, .424f * h * k, .041f, .013f * w, .019f * h, .083f);
            }
        }
        for (float j : {-.436f, .436f}) {
            V3 a = b.pt(i * w * .474f, j * h, 0);
            pen(STEEL, chrome, .16f, .24f);
            cyl(a, a + b.f * .041f, .067f);
            pen(M_PLAIN, cast * .25f);
            beam(a + b.f * .043f - b.r * .04f, a + b.f * .043f + b.r * .04f, .012f, .007f);
        }
        pen(STEEL, cast, .18f, .21f);
        for (float z : {-.075f, -.098f, -.326f})
            b.slab(0, 0, z * w, w * 1.014f, h * 1.019f, .062f);
        for (int j : {-1, 1}) {
            pen(RACK, paint, .1f, .32f);
            b.slab(i * w * .428f, j * h * .496f, -w * .103f, w * .09f, h * .057f, .19f * w);
            pen(STEEL, cast);
            b.slab(i * w * .428f, j * h * .517f, -w * .131f, w * .057f, h * .036f, .021f * w);
        }
        for (int k = 0; k < 4; k++) {
            V3 a = p + b.r * (i * .087f * w) + b.f * ((k - 1.5f) * .29f);
            pen(STEEL, chrome, .12f);
            cyl(a - b.r * (i * .05f * w), a, .11f);
            pen(CORD, cast * .49f);
            V3 q = live ? b.pt(i * (8.12f - .17f * k), -6.82f, -3 - k * .21f)
                        : a + b.r * (i * 1.27f) - Y * (h * .58f) - b.f * 2;
            cable(a, q, 1.63f + .42f * k, .085f);
        }
    }
}

static void roof() {
    auto rim = [](float t, float r, float dy) { return window + v3(cosf(t) * r, dy, sinf(t) * r); };
    constexpr int n = 168;
    for (int i = 0; i < n; i++) {
        float t = i * 2 * PI / n, q = (i + 1) * 2 * PI / n;
        pen(STEEL, cast);
        beam(rim(t, radius + 7.5f, .34f), rim(q, radius + 7.5f, .34f), .34f, 7.63f);
        pen(RACK, cast);
        beam(rim(t, 89, .58f), rim(q, 89, .58f), .34f, 63);
        auto band = [&](float r, float h, float w, float z) { beam(rim(t, r, h), rim(q, r, h), z, w); };
        pen(STEEL, chrome, .11f);
        band(radius, .41f, .28f, .93f);
        band(radius + .56f, -.21f, .24f, .59f);
        band(radius + 1.72f, -.17f, .55f, .43f);
        pen(STEEL, cast);
        band(radius + 1, -.17f, .12f, .74f);
        band(radius + 2.7f, -.17f, .43f, .54f);
        band(radius + 5.3f, -.12f, .29f, .49f);
        lit(ice * 1.71f);
        band(radius - .31f, -.23f, .041f, .081f);
        if ((i % 14) > 1)
            band(radius + .58f, -.84f, .061f, .052f);
        if (i % 7 == 0) {
            pen(RACK, cast * .85f);
            beam(rim(t, radius + .51f, -.42f), rim(t, 68, -.42f), .51f, .39f);
            pen(STEEL, chrome);
            beam(rim(t, radius + 1, -.91f), rim(t, 58, -.91f), .16f, .12f);
            pen(STEEL, cast);
            beam(rim(t, radius - .56f, .61f), rim(t, radius + 2.54f, -.82f), .38f, .33f);
            beam(rim(t, radius - 1.2f, .64f), rim(t, radius - .47f, .61f), .34f, .22f);
            lit(ice * 3.71f);
            beam(rim(t, radius + .22f, -1.05f), rim(t, radius + .68f, -1.05f), .074f, .13f);
        }
        if (i % 3 == 0) {
            pen(STEEL, chrome);
            beam(rim(t, radius + 1.2f, -.8f), rim(t, radius + 2.2f, -.8f), .11f, .1f);
        }
    }
}
static void racks() {
    // Stepped banks of blank glass, with maintenance landings on every tier.
    Rng r{473912};
    for (int side : {-1, 1}) {
        float x = side < 0 ? -14.2f : 30.f;
        float yaw = side * (side < 0 ? 1.01f : .99f);
        for (int i = 0; i < 9; i++) {
            float z = -18 - i * 11;
            bool near = i < 3;
            V3 col = alloy * (.14f + .31f * r.f());
            for (int j = 0; j < 3; j++) {
                float h = j * 8;
                V3 o = {x + side * (j * .65f + r.f() * .7f), h + 4.04f, z};
                monitor(o, yaw + .35f * (r.f() - .5f), 9.35f, false, near);
                pen(RACK, col, .07f);
                V3 a = {x + .77f * side, h, z};
                box(a, {3.64f, .38f, 5.5f});
                pen(STEEL, cast);
                box(a - X * (3.61f * side), {.19f, .46f, 5.49f});
                box(a - X * (3.84f * side), {.17f, .19f, 5.51f});
                for (float y : {.13f, .69f}) {
                    pen(STEEL, chrome);
                    box(a - X * (4 * side) + Y * (y + .32f), {.042f, .038f, 5.51f});
                }
                for (int k = 0; k < 7; k++) {
                    pen(STEEL, chrome);
                    box(a - X * (4 * side) + Y * .65f + Z * (1.54f * k - 4.7f), {.041f, .37f, .041f});
                }
                if (i < 5) {
                    // Braided hoses bridge the gaps in the floor sections.
                    for (int k = 0; k < 2; k++) {
                        V3 u = a - X * (side * (3.92f + .14f * k)) - Y * .13f;
                        pen(CORD, cast * .54f);
                        cable(u - Z * 5.4f, u + Z * 5.4f, h2(i * side, j) * .61f + k * .28f + .12f, .043f);
                    }
                    for (int k = -4; k <= 4; k++) {
                        V3 u = a - X * (side * 3.95f) + Z * (k * 1.19f);
                        pen(STEEL, cast);
                        box(u, {.12f, .23f, .36f});
                        pen(VENTS, chrome);
                        box(u - X * (side * .077f), {.078f, .128f, .21f});
                    }
                }
                if (r.f() < .93f) {
                    V3 l = a - X * (4.135f * side) + Z * (3.1f * r.f());
                    pen(STEEL, cast * .54f);
                    box(l + X * (.18f * side), {.19f, .117f, .43f});
                    lit(ice * (3.7f + 7 * r.f()));
                    l = l - X * (.05f * side);
                    box(l, {.042f, .067f, .34f});
                    lamp(l - X * (side * .42f) - Y * .34f, ice * (h > 0 ? 27.f : 4.f), {side * .24f, -1, 0}, .39f,
                         .88f, .17f);
                }
            }
            float x1 = x + side * .51f;
            pen(RACK, col, .081f);
            box({x1, 11.5f, z + 5.4f}, {2.31f, 13, .47f});
            pen(VENTS, chrome * .58f);
            box({x1 - side * 2.36f, 11.5f, z + 5.4f}, {.21f, 13, .53f});
            pen(STEEL, cast);
            for (int k = 0; k < 3; k++) {
                float v = x1 - side * (2.1f + k * .33f);
                cyl({v, -1, z + 4.75f}, {v, 25, z + 4.75f}, .14f);
            }
            pen(STEEL, cast * .61f);
            for (int k = 0; k < 4; k++) {
                V3 p = {x1 - 2.5f * side, 20 + r.f() * 4, z + 5.5f};
                V3 q = p - Z * (11 * (1 + k % 2)) - Y * (3 * r.f());
                cable(p, q, 3 + 4 * sq(r.f()), .049f + .057f * r.f());
            }
            pen(RACK, col);
            box({x + side * 7, 12, z}, {1, 14, 5.56f});
        }
    }
    pen(RACK, alloy * .49f);
    box({5, 12, -120}, {40, 15, 2});
    for (int i = -2; i <= 2; i++) {
        for (int j = 0; j < 3; j++)
            monitor({i * 11.f + 7, 4 + 8.f * j, -109}, .09f * i, 9.9f, false, false);
    }
}

static void dais() {
    monitor(tracepoint - Y * .31f, .44f, 17.64f, true, true);
    Bay b(tracepoint - Y * 8.21f, .44f);
    V3 center = b.pt(0, 0, -3.1f);
    auto disc = [&](float a, float z, float r) { cyl(center + Y * a, center + Y * z, r); };
    pen(RACK, cast);
    disc(-1, .5f, 11.9f);
    pen(STEEL, chrome);
    disc(.49f, .64f, 11.72f);
    pen(STEEL, cast);
    disc(.62f, 1.02f, 11.23f);
    pen(STEEL, chrome);
    disc(.83f, 1.12f, 10.59f);
    pen(STEEL, cast);
    disc(1.03f, 1.4f, 9.71f);
    pen(STEEL, chrome);
    disc(1.27f, 1.32f, 9.84f);
    lit(azure * .33f);
    disc(.74f, .788f, 11.25f);
    for (int i = 0; i < 94; i++) {
        float a = 2 * PI * i / 94;
        V3 radial = {cosf(a), 0, sinf(a)};
        V3 p = center + radial * 11.5f;
        pen(RACK, cast * (.91f + .7f * h1(i)));
        boxY(p + Y * .36f, {.48f, .41f, .34f}, a);
        pen(STEEL, chrome, .15f);
        cyl(p + Y * .76f, p + Y * .82f, .11f);
        pen(VENTS, cast * .56f);
        boxY(p + radial * .443f + Y * .37f, {.056f, .22f, .24f}, a);
        if (i % 5 == 1) {
            pen(STEEL, chrome);
            boxY(p + radial * .493f + Y * .36f, {.027f, .202f, .064f}, a);
        }
        if (i % 39 < 8) {
            pen(STEEL, cast * .61f);
            V3 u = p - radial * .57f;
            cyl(u + Y * .69f, u + Y * 1.94f, .049f);
            V3 v = center + v3(cosf(a + 2 * PI / 94), 0, sinf(a + 2 * PI / 94)) * 10.93f;
            if (i % 39 < 7) {
                rcone(u + Y * 1.94f, v + Y * 1.94f, .046f, .046f);
                rcone(u + Y * 1.36f, v + Y * 1.36f, .027f, .027f);
            }
        }
        if (i % 13 == 1) {
            lit(ice * 1.72f);
            boxY(p + radial * .537f + Y * .44f, {.021f, .055f, .18f}, a);
        }
    }
    for (int side : {-1, 1}) {
        pen(RACK, chrome * .59f);
        b.slab(3.75f * side, 1.42f, -2.6f, 4.9f, .9f, 4.3f);
        b.slab(8.79f * side, 4.51f, -4, 1, 7, 2.46f);
        pen(STEEL, cast);
        b.slab(8.79f * side, 4.51f, -4, 1.22f, 7, .99f);
        for (int j = 0; j < 8; j++) {
            V3 a = b.pt(8.9f * side, 3 + .43f * j, -2.67f);
            V3 q = b.pt((5.9f - .76f * j) * side, 1.2f, 3.5f + .19f * j);
            pen(STEEL, chrome);
            cyl(a, a + b.f * .46f, .17f);
            pen(STEEL, cast * .41f, .17f, .31f);
            cable(a + b.f * .46f, q, 1.47f + j * .36f, .105f);
        }
    }
    // Jumpers run down the outer wall of the plinth and beneath the water.
    for (int j = 0; j < 6; j++) {
        float a = 2.49f - .039f * j;
        V3 radial = {cosf(a), 0, sinf(a)};
        V3 p = center + radial * 11.84f + Y * .63f;
        pen(STEEL, chrome);
        cyl(p - radial * .14f, p + radial * .46f, .197f);
        pen(STEEL, cast);
        cyl(p + radial * .24f, p + radial * .39f, .232f);
        V3 q = p + radial * .46f;
        pen(CORD, cast * .43f);
        V3 last = q;
        for (int k = 1; k <= 42; k++) {
            float t = k / 42.f;
            V3 next = q + radial * (6 * t) +
                      v3(-5 * sq(t), -1.56f * sq(t) + .074f * sinf(4 * t + j * .33f), t * t * (j + 3));
            rcone(last, next, .116f, .116f);
            last = next;
        }
    }
    lamp(b.pt(-7, 4, 1.8f), glow * 24, {0, -1, 0}, -.27f, .58f, 1.17f);
    lamp(b.pt(7, 3, 2.7f), glow * 21, {0, -1, 0}, -.21f, .64f, 1.17f);
    lamp(b.pt(0, 5.8f, 2.7f), ORANGE * 261, {0, -1, 0}, .07f, .68f, .61f);
}

// Integrate blue light from the oculus along the view ray. The column tilts
// slightly so that the signal stays outlined against blue even near the water.
static V3 shafts(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    V3 m = {.59f, 0, .53f};
    V3 u = (o - window) - Y * (o.y - window.y) - m * (o.y - window.y);
    V3 v = d - Y * d.y - m * d.y;
    float a = dot(v, v) + .0001f, b = dot(u, v), c = dot(u, u);
    float disc = b * b - a * (c - sq(radius * 1.36f));
    if (disc < 0)
        return {};
    float w = sqrtf(disc);
    float lo = fmaxf(0, (-b - w) / a), hi = fminf(dist, (-b + w) / a);
    if (hi < lo)
        return {};
    float t = (lo + hi) * .5f;
    V3 p = o + d * t;
    V3 h = u + v * t;
    float s = sm(-.06f, .98f, p.y / window.y);
    float edge = h.x * (1 - .37f * s);
    float f = fbm2(edge * .44f, 1.7f + .48f * s, 5);
    float g = .0f;
    for (int i = 0; i < 12; i++) {
        float l = mixf(lo, hi, (i + .5f) / 12);
        V3 r = u + v * l;
        float fall = sm(1.18f, .56f, len(r) / radius);
        float shade = sm(.03f, .94f, 1 - sq(sat((o.y + d.y * l) / 26)));
        g += fall * (.59f + 1.15f * gauss((r.x + 2) * .18f)) * (.41f + .59f * shade);
    }
    float I = g * (hi - lo) / 12 * (.004f + .019f * s) * (.099f + 3.2f * sq(f));
    V3 col = mix(mix(azure, dusk, .28f), ice, .54f * s) * I;
    if (o.y < .03f && d.z < -.01f) {
        float t = (tracepoint.z - o.z) / d.z;
        V3 q = o + d * t - tracepoint;
        if (q.y > 0 && t < dist + .5f)
            col += glow * (6 * gauss(q.x * 14) + .44f * gauss(q.x * 1.2f));
    }
    return col;
}

static V3 shines(V3 d, float dist) {
    return night::read(480 - lens * d.x / d.z, horizon + lens * d.y / d.z) * sm(27, 46, -dist * d.z);
}
static void sparks() {
    using namespace night;
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
    Rng r{83652};
    for (int i = 0; i < 4300; i++) {
        P p = pt(538 + dust(r) * 245, 217 + dust(r) * 184);
        float w = gauss((p.x - 538) * .0061f) * sm(314, 206, p.y);
        if (i % 81)
            dotlight(p, .051f + .21f * r.f(), ice * (.1f + w * 2.4f));
        else
            gem(p, .22f + .22f * r.f(), ice * (.1f + w * 3.5f), .81f);
    }
    float x = 480 + lens * tracepoint.x / (-tracepoint.z);
    float y = horizon - lens * (tracepoint.y - cam.pos.y) / (-tracepoint.z);
    P tip = pt(x, y);
    for (int i = 0; i < 19; i++) {
        float k = dust(r) * 11;
        float phi = r.f() * 6.28f;
        auto line = [&](float t) {
            float w = k * expf(-t * 5.2f);
            return tip + pt(w * sinf(phi + t * 11) * sm(0, .06f, t), -t * 211);
        };
        for (int j = 0; j < 161; j++) {
            float t = j / 161.f;
            float v = sm(1, .85f, t) * (.28f + .84f * n2(t * 11, phi));
            silk(line(t), line(t + 1 / 161.f), .181f, glow * (v * 4.17f));
        }
        for (int j = 0; j < 35; j++) {
            float t = r.f() * .95f;
            P p = line(t) + pt((8 + t * 11) * (1 - sm(.49f, 1, t)) * dust(r), 0);
            if (j % 4 == 1)
                gem(p, .15f + .39f * r.f(), glow * (.31f + 4 * r.f()), .53f);
            else
                silk(p, p + pt(0, -.42f - r.f() * 1.71f), .08f + r.f() * .19f, glow * (.74f + 6 * sq(r.f())));
        }
    }
    P end = tip - pt(0, 203);
    gem(end, 1.21f, ACCENT * 6, 1.8f);
    dab(end, 41, .42f, glow * 1.48f);
    silk(tip, end, 1.32f, glow * 1.16f);
    silk(tip, end, 5.13f, ORANGE * .47f);
    gem(tip, 3.14f, YELLOW * 8, 1.2f);
    dab(tip, 75, .51f, ACCENT * 1.84f);
}

static void foreground() {
    // Supply cables descending into the water at the end of each walkway.
    Rng r{8954};
    for (int s : {-1, 1}) {
        V3 o = s < 0 ? v3(-9.6f, .4f, -14.4f) : v3(15.7f, .7f, -18.9f);
        V3 p = s < 0 ? v3(-11.64f, 11.7f, -23.74f) : v3(27.3f, 17, -45.5f);
        pen(RACK, cast);
        box(p + X * (s * .23f) + Z * 1.04f, {.46f, .73f, 1.43f});
        pen(STEEL, chrome);
        for (int j : {-1, 1})
            box(p + X * (s * .23f) + Z * 1.04f + Y * (j * .59f), {.53f, .054f, 1.48f});
        for (int j = 0; j < (s < 0 ? 6 : 4); j++) {
            V3 a = o + X * ((j - 3) * .14f) + Y * .24f;
            pen(STEEL, chrome);
            V3 port = p + Z * (j * .4f);
            cyl(port, port - X * (s * .41f), .13f);
            pen(CORD, cast * (.31f + r.f()));
            cable(port - X * (s * .41f), a, 1.8f + 2.3f * r.f(), .029f + .041f * r.f());
            cable(a, o + X * (s * (-6 - j * .88f)) - Z * (j * 1.65f + 3) - Y * 1.31f, .21f + .48f * r.f(), .06f);
        }
        pen(VENTS, cast);
        box(o - Y * .44f, {.72f, .83f, .48f});
        pen(STEEL, chrome);
        box(o + Y * .23f, {.84f, .052f, .52f});
        box(o - Y * .38f, {.84f, .062f, .55f});
        for (int j = 0; j < 4; j++) {
            V3 a = o + X * ((j - 1.5f) * .31f) + Z * .53f;
            pen(STEEL, chrome);
            cyl(a - Z * .09f, a + Z * .065f, .12f);
            pen(STEEL, cast * .31f);
            cable(a + Z * .046f, o + X * (s * (2 + j * .46f)) + Z * (1.9f + j * .31f) - Y * 2, .45f, .084f);
        }
    }
    for (int j = 0; j < 8; j++) {
        pen(STEEL, cast * .21f);
        V3 a = {-2 + j * .161f, 24.28f, -33.67f};
        V3 q = {-12.46f, 16 + j * .21f, -23.5f - j * .048f};
        cable(a, q, 4.64f + 2.85f * r.f(), j == 2 ? .113f : .032f + .031f * r.f());
    }
}
static void build_scene() {
    cam = {{0, 3.8f, 0}, {0, 0, -1}, X, Y, lens / 540};
    T_FAR = 420;
    AMB_SKY = mix(ice, BRIGHT_MAGENTA, .29f) * .097f;
    AMB_GND = dusk * .032f;
    EXPOSURE = 1;
    VIGN = .48f;
    FIREFLY = 18;
    BLOOM = 1.06f;
    AO_DIST = 3;
    FOG_S = .0057f;
    FOG_H = 18;
    FOG_AMB = mix(dusk, azure, .42f) * .049f;
    VOL_LAMP_MIN = 8;
    lamp(window - Y * 2.5f, ice * 2510, {0, -1, 0}, -.7f, .39f, 2.3f);
    lamp(window - Y * 7 - X * 9, azure * 360, {0, -1, 0}, -.1f, .54f, 1.24f);
    lamp(window - Y * 7 + X * 10, azure * 350, {0, -1, 0}, -.1f, .54f, 1.34f);
    lamp({-3, 16, -25}, mix(azure, dusk, .17f) * 360, {0, -1, 0}, -.7f, .43f, .83f);
    roof();
    racks();
    dais();
    foreground();
    sparks();
    EMIT = shafts;
    AIR_LIGHT = shines;
}
