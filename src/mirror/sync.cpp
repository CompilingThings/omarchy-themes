// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define MIRROR_GROUND false
#define MIRROR_SHIFT 0
#include "kit.h"

namespace archive {
const float tau = 2 * PI;
constexpr float F = 380, cx = 616, cy = 212;
const V3 bronze = ORANGE * v3(.73, .5, .37), blue = BLUE * v3(.27, .42, .68), ink = LBG * v3(.94, 1.17, 2.77),
         shell = blue * .39, jade = GREEN * v3(.11, 1.53, .91), ice = CYAN * v3(.18, 1.09, 1.61),
         rose = RED * v3(1.59, .31, .89), ember = ORANGE * v3(1.67, .79, .39),
         fire = ORANGE * v3(1.61, 1.24, .68);
enum { BANK = M_USER, RIM, CELL, IRIS, SKIN };
float bell(float a) { return expf(-a * a); }
V3 outward(float a) { return v3(cosf(a), 0, sinf(a)); }
V3 tint(float x, float f = 0) { return mix(mix(jade, ice, f), mix(rose, ember, f * 1.21f), sm(-6, 7, x)); }
void glow(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
void wire(V3 a, V3 b, float r) { rcone(a, b, r, r); }

// Shift a rectilinear lens, keeping the camera aligned with the shaft.
V3 lens(float x, float y) { return norm(v3(x * 540 + 480 - cx, F, y * 540 - 270 + cy)); }

// The central shaft is open to the sky. Backlight spills down the long axis.
V3 air(V3 d, float dist) {
    float x = d.x / d.y * F + 8, y = d.z / d.y * F, r = sqrtf(x * x + y * y);
    float a = atan2f(y, x);
    float haze = sm(12, 240, dist);
    float spokes = fbm2(58 * cosf(a), 58 * sinf(a), 4) - .43;
    float beams = fbm2(14 * cosf(a), 14 * sinf(a), 4);
    V3 c = mix(tint(x * .26, .3), BBLU, .35);
    float intensity = .34f * bell(r / 52) + .079f * bell(r / 121);
    // Light through the fan of roof trusses, and suspended vapour.
    float fan = sm(.37, .84, beams + .5 * spokes);
    float mist = fbm2(x * .013, y * .013, 3);
    float bank = fbm2(x * .026 + 3 * mist, y * .026 + 3 * mist, 4);
    float wisps = sm(.3, .79, .59 * bank + .41 * mist);
    float misting = sm(27, 87, dist) * ((.028 * wisps + .072 * sq(fan) * wisps) * bell(r / 340));
    return c * (intensity * haze * (.27f + 2.29f * beams + spokes) + sm(5, 118, dist) * .006f + misting);
}

void finish(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    V3 neon = tint(p.x), secondary = tint(p.x, .95);
    if (pr.mat == BANK) {
        // Each rack holds a run of cartridges. The groups light independently.
        if (h.face != 5) {
            s.alb *= .77f;
            return;
        }
        int nx = std::max(2, int(hu * 1.58f)), ny = std::max(2, int(hv * 3.2f));
        float x = (u / hu + 1) * .5 * nx, y = (v / hv + 1) * .5 * ny;
        int i = int(x), j = int(y), k = pr.seed;
        float a = fr(x), b = fr(y), room = h3(i / 3, j / 5, k), lamp = h3(i, j, k), strip = h2(k, i);
        float glass = h3(i, j / 5, k * 3);
        float body = .4 + .51 * strip + .24 * lamp;
        if (a < .087 || a > .968 || b < .09)
            body *= .23;
        if (j % 5 == 0 && b < .18)
            body += .53;
        s.alb *= body * (.7 + .6 * n2(u * .8, v * .054));
        V3 hue = mix(neon, secondary, strip);
        if (room > .88 || lamp > .988)
            hue = fire;
        float strength = .4 * room + .31 * strip + .29 * lamp;
        s.emis += hue * (sq(glass) * (.003 + .027 * body));
        // Each cartridge sits on a folded metal lip. The fine detail
        // disappears gradually below a pixel at the far end of the shaft.
        float close = sm(164, 42, dist);
        if (close > 0) {
            float lip = bell((b - .138f) / .037f) * sm(.09, .15, a) * sm(.96, .89, a);
            float rim = bell((a - .941f) / .018f) * sm(.09, .17, b);
            float slot = sm(.14f, .08f, fabsf(a - .52f)) * bell((b - .316f) / .051f);
            float chrome = (.017f + .11f * sq(room)) * (.44f + lamp * .85f);
            s.emis += mix(hue, fire, .31f) * (chrome * close * (lip + .47f * rim + slot));
            s.alb *= 1 - .66f * slot * close;
            if (a > .2f && a < .84f && b > .42f && b < .86f)
                s.emis += hue * (close * (.008f + .044f * glass * glass) * (1 - b));
        }
        if (b > .48 && b < .81 && a > .25 && a < .84) {
            if (strength > .565)
                s.emis += hue * ((.22 + 1.72 * sq(fr(lamp * 12.3))) * glass * (a > .62 ? .52 : 1) *
                                 (.74f + .53f * sm(.48f, .81f, b)));
        } else if (lamp > .79 && a < .185 && a > .09 && b > .42 && b < .75)
            s.emis += secondary * .81;
        return;
    }
    if (pr.mat == RIM) {
        // Unwrap along the spiral. Segment boundaries disappear across the
        // curvature of each of the running lights.
        float r = sqrtf(p.x * p.x + p.z * p.z);
        float theta = atan2f(p.z, p.x) / tau;
        float x = theta * 192, b = fr(x), m = fr(3 * x);
        float k = h2(int(floorf(x)), int(p.y / 44));
        V3 c = mix(neon, secondary, .08 + .53 * sq(k));
        if (fabsf(h.n.y) < .65) {
            s.n = -norm(v3(p.x, 0, p.z));
            float y = fr((p.y - 3.5f) / 44 - theta + .5f) * 44 - 22;
            s.alb *= (.68 + .32 * k) * (b < .013f ? .34 : 1);
            s.emis += c * (.15 * bell((y + 1) / .48));
            if (y > -1.22 && y < -.79)
                s.emis += c * (b < .024 ? .31 : 3.81);
            if (y > -.48 && y < -.37 && m > .19)
                s.emis += mix(c, fire, .36) * (k < .64 ? 1.36 : .23);
        } else {
            s.n = norm(v3(-p.z * 7 / (r * r), -1, p.x * 7 / (r * r)));
            float stain = fbm2(p.y * 11, r * .81, 3);
            s.alb *= (.7 + .4 * k) * (.5 + stain) * (b < .02 ? .23 : 1);
            s.emis += c * (.11 * bell((r - 37.6f) / 1.12));
            if (r < 37.79 || (r > 38.57 && r < 38.71 && b > .09))
                s.emis += c * (b < .026 ? .27 : r < 37.79 ? 3.65 : 1.24);
            if (r > 39 && r < 41.5 && m < .67 && k > .67)
                s.emis += (k > .94 ? fire : c) * (m > .65 ? .61 : .059);
        }
        return;
    }
    if (pr.mat == CELL) {
        float a = fr(u / (2 * hu) * 32 + .5), b = v / hv;
        float pane = sm(.5, .39, fabsf(a - .5f)) * sm(1, .73, fabsf(b));
        float level = fr((b + 1) * 2);
        int i = int(floorf(u / (2 * hu) * 32 + .5f)), j = int(floorf((b + 1) * 2));
        float f = h2(i, j), q = h2(i, 89), rim = fabsf(dot(s.n, rd));
        V3 hue = mix(pr.emis, fire, .28 * f + (q > .8 ? .68 : 0));
        float light = (.42 + 3.44 * q) * (.49 + .44 * f + .5 * level);
        if (level < .088 || (q < .38 && level > .31 && a < .84))
            light *= .25;
        if ((f < .34 && a < .27) || (f > .63 && a > .56 && a < .74))
            light *= .36;
        s.emis = hue * (pane * light * (.21 + .79 * rim));
        if (fabsf(level - .12) < .026 && a > .13 && a < .38)
            s.emis += fire * 2;
        s.emis += ice * (.13 * sq(1 - rim));
        return;
    }
    if (pr.mat == IRIS) {
        float r = sqrtf(sq(h.lp.x) + sq(h.lp.z)) / pr.h.x;
        float angle = atan2f(h.lp.z, h.lp.x) / tau;
        V3 col = pr.emis;
        s.emis = col * (.16 + .14 * bell((r - .77) / .16));
        if (r > .24 && r < .77) {
            float blade = fr(angle * 14 + r * 1.22);
            s.emis += mix(fire, col, blade) * (.37 * sq(blade) + (blade < .035 ? 1.3 : .0));
        }
        if ((r > .28 && r < .31) || (r > .69 && r < .76 && fr(angle * 64) < .68) ||
            (r > .83 && r < .868 && fr(angle * 8) < .87))
            s.emis += col * 2.85;
        s.emis += FG * (4 * bell(r / .208));
        return;
    }
    if (pr.type == CYL && pr.h.x > 2.5) {
        // Turning marks, inset radial ribs and interrupted rings of polished brass.
        V3 q = p - pr.c;
        float r = sqrtf(sq(q.x) + sq(q.z)), angle = atan2f(q.z, q.x) / tau;
        float fluting = fr(angle * 96);
        float a = fabsf(fr(angle * 16 + .5) - .5);
        float bevel = fabsf(fr(r * 7) - .5f);
        float wet = .78f + .53f * fbm3(p * 3.3f, 4);
        float strip = .26f + .74f * sq(sinf(19 * angle + .46));
        float turn = .58f + .42f * n2(r * 47, angle * 4);
        V3 metal = mix(neon, fire, .29f + .62f * sq(sinf(25 * angle)));
        if (h.face) {
            float d = pr.h.x - r;
            s.emis += metal * (turn * strip * wet *
                               (.043f + .28f * bell((d - .032f) / .018f) + .089f * bell(bevel / .11f) +
                                .054f * sat((fluting - .51) * 4)));
            if (a > .21 && d > .13 && d < .16)
                s.emis += fire * .9;
        } else {
            s.emis += metal * (.068 * strip * wet * (.56 + fluting));
        }
    }
    // Reflected illumination from the nearest racks, and metallic edge wear.
    float edge = pr.type == BOX ? fminf(hu - fabsf(u), hv - fabsf(v)) : 2;
    float k = .58 + .66 * fbm3(p * 2.36, 4);
    s.alb *= k;
    float l = sq(1 - fabsf(dot(rd, s.n)));
    s.emis += mix(neon, fire, .34) * ((.002 + .068 * l + .19 * sm(.038, .0, edge)) * k);
}

// A continuous helical ribbon, with radial access bridges into the stacks.
void tri(V3 a, V3 b, V3 c) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    p.Wv = norm(cross(p.U, p.Vv));
    prims.push_back(p);
}
void quad(V3 a, V3 b, V3 c, V3 d) {
    tri(a, b, c);
    tri(c, d, a);
}

void spiral() {
    constexpr int step = 384;
    for (int i = 0; i < 7 * step; i++) {
        float t = i / float(step), dt = 1.f / step;
        auto at = [&](float j, float r, float h) {
            return outward(tau * (t + dt * j)) * r + UP * (3.5f + 44 * (t + dt * j) + h);
        };
        pen(RIM, shell);
        quad(at(0, 37.5, 0), at(1, 37.5, 0), at(1, 37.5, -1.48), at(0, 37.5, -1.48));
        quad(at(0, 37.5, -1.48), at(1, 37.5, -1.48), at(1, 44, -1.48), at(0, 44, -1.48));
        quad(at(0, 44, 0), at(1, 44, 0), at(1, 37.5, 0), at(0, 37.5, 0));
        if (i % 2)
            continue;
        pen(M_PLAIN, bronze);
        wire(at(0, 37.74, 1.37), at(2, 37.74, 1.37), .059);
        wire(at(0, 37.74, .83), at(2, 37.74, .83), .034);
        cyl(at(0, 37.74, 0), at(0, 37.74, 1.37), .053);
        V3 col = tint(at(1, 37.74, 0).x, .34);
        if (i % 12 == 0) {
            // Split braces cradle the inner helix over the machinery.
            for (int side : {-1, 1}) {
                for (int k = 0; k < 9; k++) {
                    auto arch = [&](float q) {
                        float a = 1 - q;
                        return at(side * (1 + a * 4), 39.02 + 7.3 * q, -9.2 + 7.47 * sqrtf(1.01 - q * q));
                    };
                    V3 p = arch(k / 9.f), q = arch((k + 1) / 9.f);
                    pen(SKIN, bronze);
                    wire(p, q, .14);
                    glow((side < 0 ? col : fire) * .165);
                    wire(p - UP * .154, q - UP * .154, .036);
                }
            }
            pen(SKIN, ink);
            beam(at(0, 38.4, -1.62), at(0, 55, -1.62), .24, .36);
            beam(at(0, 40.3, -1.64), at(0, 52, -6.6), .35, .17);
            pen(M_PANEL, ink);
            beam(at(0, 43, -.9), at(0, 56, -.9), .81, 2.28);
            pen(M_PLAIN, bronze);
            cyl(at(0, 38.6, 0), at(0, 38.6, 2.26), .14);
            glow(fire * 4.21);
            cyl(at(0, 38.6, 2.1), at(0, 38.6, 2.92), .21);
            glow(col * 2);
            wire(at(0, 43.9, -1.82), at(0, 49.8, -1.82), .053);
        }
        if (i % 24 == 0) {
            pen(M_TANK, ink);
            cyl(at(0, 42, -1.5), at(0, 42, 4.8), .74);
            glow(col * 2.45);
            cyl(at(0, 42, 4.6), at(0, 42, 5.1), .83);
        }
    }
}
void walls() {
    Rng rng{3899};
    constexpr int bays = 32;
    for (int i = 0; i < bays; i++) {
        float a = i * tau / bays;
        V3 w = outward(a), u = cross(UP, w), col = tint(w.x * 50, rng.f());
        auto point = [&](float x, float y, float z) { return u * x + UP * y + w * z; };
        auto block = [&](float x, float y, float z, float dx, float dy, float dz) {
            boxF(point(x, y, z), v3(dx, dy, dz), u, UP, w);
        };
        pen(M_PANEL, ink * .27);
        block(0, 162, 57, 5.79, 166, 1.12);
        for (int j = 0; j < 17; j++) {
            float h = j * 19.5f;
            float z = 52 + 1.21f * rng.f();
            pen(BANK, mix(ink * .28, shell, rng.f()));
            block(0, h + 9.7, z, 5.13, 9.62, 2.46);
            pen(M_PANEL, shell * .71);
            block(0, h + 19.08, z - 2.45, 5.02, .39, .36);
            pen(SKIN, bronze);
            block(0, h + 18.68, z - 2.76, 5.02, .05, .19);
            for (int k = 0; k < 4; ++k) {
                float x = -3.58f + k * 2.4;
                if (rng.f() < .4) {
                    glow((rng.f() < .76 ? col : fire) * (.25 + rng.f()));
                    block(x, h + 18.62, z - 2.64, .94, .061, .12);
                }
            }
            if (rng.f() < .42) {
                int n = 3 + int(rng.f() * 4);
                float r = 1.14 + .92 * rng.f(), d = 48.81 - r;
                V3 pos = point(-1.49 + rng.f() * 3, h + 3.2, d);
                pen(M_TANK, blue * .34);
                cyl(pos, pos + UP * 15.4, r * .64f);
                for (int k = 0; k < n; ++k) {
                    V3 p = pos + UP * (k * 13.f / n);
                    pen(M_PANEL, ink);
                    cyl(p, p + UP * (9.f / n), r);
                    glow(col * (.21 + .62 * rng.f()));
                    cyl(p + UP * .2, p + UP * .32, r + .02);
                }
                pen(SKIN, shell);
                block(0, h + 3.15, 49, 2, .44, 3.84);
            }
        }
        float d = i % 4 ? 48.7 : 46;
        pen(M_PANEL, shell);
        block(4.81, 161, d + 1.11, 1.02, 165, 2.68);
        pen(M_PLAIN, bronze);
        for (float x : {4.26f, 5.36f}) {
            cyl(point(x, 0, d - 1.58), point(x, 319, d - 1.58), .21);
            if (i % 4) {
                glow(col * .25);
                cyl(point(x, 0, d - 1.78), point(x, 319, d - 1.78), .078);
                pen(M_PLAIN, bronze);
            }
        }
        if (i % 4 == 0) {
            for (int j = 0; j < 19; j++) {
                pen(SKIN, ink);
                block(4.81, 9 + j * 17, d - 1.83, .79, 8.3, .71);
                glow((j % 3 ? col : fire) * 1.44f);
                block(4.81, 9 + j * 17, d - 2.56, .081, 7.71, .04);
            }
        }
    }
}

// Suspended reading rooms carry the duplicate stacks across the shaft.
void lift(V3 hook, V3 tangent, V3 c) {
    auto disk = [&](float hi, float lo, float r) { cyl(hook - UP * lo, hook - UP * hi, r); };
    V3 lateral = norm(cross(tangent, UP));
    for (int s : {-1, 1}) {
        V3 p = hook + tangent * (s * 1.42);
        pen(SKIN, shell);
        beam(p - tangent * .99, p + tangent * .99, .64, 1.06);
        for (int j : {-1, 1}) {
            V3 q = p + lateral * (j * .9);
            pen(M_PLAIN, ink);
            cyl(q, q + lateral * (j * .31), .73);
            glow(c * 3.4);
            cyl(q + lateral * (j * .22), q + lateral * (j * .35), .49);
            pen(M_PANEL, bronze);
            cyl(q, q + lateral * (j * .39), .37);
            wire(q, hook - UP * 2.49 + lateral * (j * 2.34), .11);
        }
    }
    pen(SKIN, ink);
    disk(.23, 2.87, .79);
    disk(1.94, 3.14, 2.99);
    disk(2.83, 3.7, 4.43);
    disk(9.18, 10.24, 4.21);
    disk(10.18, 10.57, 3.83);
    glow(c * 2.94);
    disk(2.31, 2.44, 3.08);
    disk(3.21, 3.41, 4.49);
    disk(9.48, 9.62, 4.24);
    disk(10.44, 10.5, 3.86);
    pen(M_TANK, bronze);
    for (float y : {3.14f, 3.68f, 9.16f, 9.74f})
        disk(y, y + .061, y > 6 ? 4.33 : 4.57);
    pen(CELL, ink, .082, .04);
    penEmis = c;
    disk(3.64, 9.41, 3.91);
    for (int i = 0; i < 16; ++i) {
        float a = tau * i / 16;
        V3 w = outward(a), u = cross(UP, w);
        auto at = [&](float y, float r) { return hook - UP * y + w * r; };
        pen(M_PANEL, shell);
        boxF(at(6.48, 3.99), v3(.134, 2.98, .17), u, UP, w);
        if (i % 2 == 0) {
            pen(M_PLAIN, bronze);
            strand({at(3.52, 4.34), at(4.88, 4.58), at(8.29, 4.54), at(9.21, 4.17)}, .115);
            glow(mix(c, fire, .45) * 2.9);
            wire(at(5.3, 4.665), at(7.75, 4.65), .051);
        }
        pen(SKIN, shell);
        boxF(at(10.17, 3.88), v3(.38, .25, .47), u, UP, w);
        wire(at(10.49, 3.73), at(10.89, 2.88), .104);
        glow((i % 4 ? c : fire) * 3.48);
        for (float k : {-.195f, 0.f, .195f})
            sph(at(10.39, 4.12) + u * k, .083);
    }
    pen(SKIN, ink);
    disk(10.56, 10.98, 3.27);
    pen(SKIN, bronze);
    disk(10.89, 11.12, 2.86);
    for (int j = 0; j < 16; j++) {
        V3 w = outward(j * tau / 16), u = cross(UP, w);
        V3 start = hook + w * 3.72 - UP * 10.52;
        V3 end = hook + w * 2.8 - UP * 11.03;
        pen(SKIN, bronze);
        beam(start, end, .076, .12);
        pen(M_PLAIN, blue);
        for (float t : {.15f, .81f}) {
            V3 bolt = mix(start, end, t) - UP * .09;
            cyl(bolt, bolt - UP * .049, .069);
            pen(SKIN, shell);
            beam(bolt - u * .05 - UP * .048, bolt + u * .05 - UP * .048, .017, .012);
        }
    }
    pen(IRIS, ink);
    penEmis = c;
    disk(11.02, 11.2, 2.6);
    V3 bottom = hook - UP * 11.2;
    pen(M_PLAIN, bronze);
    ring(bottom, UP, 2.62, .086, 88);
    ring(bottom, UP, 1.42, .058, 64);
    glow(FG * 5.6);
    ell(bottom, v3(.44, .24, .44));
    lamp(bottom - UP * .9, c * 1.26, UP, .04, .74, .11);
    lamp(bottom - UP * .6 - Z * 4.3 - X * 2, ice * 9, UP, .09, .76, .16);
    lamp(bottom - UP * 1.2 + X * 3.69, fire * 14, UP, .04, .68, .23);
    lamp(hook - UP * 6.63 + norm(v3(-hook.x, 0, -hook.z)) * 6, c * 11);
}

V3 eyes[2];
void crossway(float a, float b, float t, V3 cargo) {
    auto berth = [&](float phi) {
        V3 p = outward(phi) * 37.5f + UP * (3.5 + 44 * phi / tau);
        p += UP * 3.18;
        pen(SKIN, ink);
        cyl(p - UP * 4, p + UP * .7, 2.47);
        glow(tint(p.x) * 2.76);
        cyl(p - UP * 2.26, p - UP * 2.03, 2.53);
        pen(M_PANEL, bronze);
        cyl(p - UP * 4.2, p - UP * 3.57, 2.66);
        V3 c = tint(p.x, .37);
        for (int k = 0; k < 20; ++k) {
            V3 w = outward(k * tau / 20), u = cross(UP, w);
            pen(SKIN, shell);
            boxF(p + w * 2.48 - UP * .87, v3(.14, 1.49, .076), u, UP, w);
            glow((k % 5 ? c : fire) * 2.56);
            boxF(p + w * 2.5 - UP * .83, v3(.063, .82, .084), u, UP, w);
            sph(p + w * 2.29 - UP * 4.27, .093);
        }
        pen(SKIN, ink);
        cyl(p - UP * 4.56, p - UP * 4.08, 2.016);
        pen(IRIS, ink);
        penEmis = c;
        cyl(p - UP * 4.67, p - UP * 4.35, 1.61);
        return p;
    };
    V3 A = berth(a), B = berth(b), u = norm(B - A), w = norm(cross(u, UP)), hook = mix(A, B, t);
    pen(M_PANEL, ink);
    beam(A, B, .25, .38);
    for (int j : {-1, 1}) {
        V3 offset = w * (.75 * j);
        pen(M_PLAIN, bronze);
        cyl(A + offset, B + offset, .099);
        glow(mix(tint(A.x), cargo, .37) * .96);
        cyl(A + offset - UP * .076, B + offset - UP * .076, .047);
        glow(cargo * 1.26);
        wire(A + offset * .33 - UP * .25, B + offset * .33 - UP * .25, .038);
        pen(M_PLAIN, shell);
        swag(A + offset * 2.4, B + offset * 2.4, 1.5, .036, 36);
    }
    for (int i = 1; i < 35; ++i) {
        V3 p = mix(A, B, i / 35.f);
        pen(M_PLAIN, shell);
        beam(p - w * .88, p + w * .88, .12, .1);
        if (i % 3 == 0) {
            glow(fire * 3.93);
            sph(p - UP * .24, .123);
        }
    }
    eyes[t > .5] = hook - UP * 11.36;
    lift(hook, u, cargo);

    // Mobile storage leaves the same small light packets as the harbour links.
    Rng rng{26723};
    auto random = [&]() { return rng.f(); };
    V3 trail = t < .5 ? -u : u;
    for (int j = 0; j < 14; j++) {
        float offset = (random() - .5f) * 3.79, a = random() * tau;
        float run = .33f + random() * .67f;
        float radius = .012f + .016f * random();
        auto path = [&](float q) {
            float k = 2.12 + 13.4 * q;
            return hook + trail * k + UP * (offset * .52f - 6.3f + .21f * sinf(4 * q + a) + q * offset * .39) +
                   w * (offset + .67f * cosf(q * 5 + a));
        };
        V3 col = mix(cargo, fire, sq(random()));
        for (int i = 0; i < 35; i++) {
            float q = i / 35.f;
            glow(col * (2.76 * (1 - q)));
            wire(path(run * q), path(run * (i + 1) / 35.f), radius);
        }
        for (int i = 0; i < 19; i++) {
            float q = random(), size = .009 + .055 * sq(random());
            V3 p = path(q) + (w * (random() - .5) + UP * (random() - .5)) * (1.5 + 5.3 * q);
            glow(mix(col, FG, .46 * random()) * (1.74 + 6.8 * sq(random())));
            boxF(p, v3(1.6f * size, size, size), u, norm(cross(w, u)), w);
        }
    }
}
void skylight() {
    V3 center = UP * 310;
    for (int k = 0; k < 128; ++k) {
        float a = tau * k / 128;
        V3 w = outward(a), v = outward(a + tau / 128), u = cross(UP, w);
        pen(M_PLAIN, ink);
        quad(center + w * 29, center + v * 29, center + v * 65, center + w * 65);
        V3 tinting = tint(w.x * 37, .51);
        if (k % 4 == 0) {
            glow(tinting * 3.46);
            wire(center + w * 30.3 - UP, center + w * 38 - UP, .21);
        }
        if (k % 8 == 0) {
            pen(SKIN, shell);
            beam(center + w * 23 + UP * 14, center + w * 31, .64, .71);
            beam(center + w * 22.22 + UP * 14, center + w * 9 + UP * 16, .22, .24);
            boxF(center + UP * 12 + w * 23.03, v3(1, 2, 1), u, UP, w);
            glow(fire * 2.14);
            sph(center + UP * 10 + w * 23.03, .74);
        }
    }
    pen(M_PLAIN, ink);
    ring(center + UP * 14, UP, 22.48, 1.21, 124);
    ring(center + UP * 16, UP, 8.94, .57, 76);
    ring(center + UP * 11, UP, 26.81, .53, 118);
    glow(FG * 3);
    ring(center - UP, UP, 28.67, .46, 238);
}

V3 grade(V3 c, float x, float y) {
    float t = lum(c);
    float edge = expf(-sq((x * 540 + 480 - cx + 8) / 238) - sq((y * 540 - 270 + cy) / 211));
    for (int i = 0; i < 2; i++) {
        V3 p = eyes[i] - cam.pos;
        float dx = x * 540 + 480 - cx - F * p.x / p.y;
        float dy = y * 540 - 270 + cy - F * p.z / p.y;
        float size = 32 / p.y;
        float spread = .16f * bell(dx / (54 * size)) * bell(dy / (.34 * size)) +
                       .062f * bell(dx / (32 * size)) * bell(dy / (1.65 * size));
        c += (i ? ice : fire) * spread;
    }
    return c * (mixf(.44, 1.31, sm(.01, .161, t)) * (.97 + .13 * edge));
}
} // namespace archive

static V3 sky(V3 d) { return mix(BCYA, FG, .65) * (1.9 + fbm2(d.x * 87, d.z * 87, 5)); }

static void build_scene() {
    using namespace archive;
    cam = {v3(6.7, 0, 0), UP, X, Z, F / 540};
    LENS = lens;
    AIR_LIGHT = air;
    USER_SURF = finish;
    PXK = .44f * 960 / image_width / F;
    FOG_S = .0024;
    FOG_H = 686;
    FOG_AMB = BLUE * v3(.049, .061, .12);
    AMB_SKY = BLUE * v3(.59, .66, .71);
    AMB_GND = BLUE * v3(.085, .096, .16);
    T_FAR = 520;
    BLOOM = 2.04;
    FIREFLY = 15;
    VIGN = .46;
    TOP_CALM = .78;
    AO_DIST = 3.9;
    FILTER = grade;
    skylight();
    walls();
    spiral();
    crossway(3.66, 6.03, .264, mix(rose, ember, .67));
    crossway(2.51 + tau, 6.97 + tau, .714, ice);
}
