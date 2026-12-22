// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
// A city of plug-in boards, rack enclosures, coolers and elevated busways.
const V3 Y = {0, 1, 0}, X = {1, 0, 0}, Z = {0, 0, 1};
const V3 metal = mix(BLUE, FOREGROUND, .21f), steel = BLUE * BLUE, iron = metal * .24f;
enum Part { CASING = M_USER, SLOTS, BLADES, LOUVER, TOWER, COIL, LANE };
static V3 at(float x, float y, float z) {
    return {(x - 480) * z / lens, 126 + (horizon - y) * z / lens, -z};
}
static void glow(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
static void ground_surf(V3 p, float dist, Surf &s) {
    s.alb = iron;
    s.rough = .45f;
    s.emis = azure * .03f;
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        return;
    if (pr.mat == LANE) {
        s.emis = mix(pr.col, pr.emis, sm(-pr.h.x, pr.h.x, h.lp.x));
        s.alb = {};
        return;
    }
    int seed = pr.seed;
    bool side = h.face % 3 == 0;
    float u = side ? h.lp.z : h.lp.x, v = h.lp.y, a = side ? pr.h.z : pr.h.x, b = pr.h.y;
    if (h.face % 3 == 1) {
        v = h.lp.z;
        b = pr.h.z;
    }
    if (pr.mat == COIL && h.face == 0) {
        if (fr(h.lp.y * 1.06f) < .48f)
            s.alb *= .25f;
        if (fr(h.lp.x * .62f) < .15f)
            s.alb *= 1.85f;
        float rim = sq(1 - sat(-dot(rd, h.n)));
        s.emis += ORANGE * (.34f * rim * sat(1.7f * dot(SUN_DIR, h.n) + .31f));
        return;
    }
    // Bevel highlights on the folded edge of each plate. Across the tops
    // of the machines the entire width of the disc is a light source.
    float d = std::min(a - fabsf(u), b - fabsf(v));
    float face = sat(dot(h.n, norm(v3(-p.x * .006f, .48f, -1))) + .1f);
    float rim = sq(1 - sat(-dot(h.n, rd)));
    float light = sm(49, 132, p.y);
    float fall = light * (.25f + .75f * face);
    if (h.face == 1)
        s.emis += ORANGE * (.075f * fall);
    if (h.face != 1) {
        float sideGlow = sm(.0f, .64f, fabsf(h.n.x));
        s.emis += ORANGE * (.147f * fall * sideGlow * (.35f + .65f * rim));
        s.emis += ORANGE * (.26f * fall * expf(-fabsf(v - b) * 2.4f));
    }
    if (d < .084f) {
        s.alb *= 2.5f;
        s.emis += mix(azure, ORANGE, light) * (.071f + .62f * fall);
    }
    float r = h1(seed);
    if (h.face % 3 == 1 || pr.mat == CASING) {
        float fu = fr(u / 3.7f), fv = fr(v / 6.f);
        float panel = h3(floorf(u / 3.7f), floorf(v / 6.f), seed);
        s.alb *= .62f + .85f * panel;
        if (fv < .016f || fu < .022f)
            s.alb *= .2f;
        if (panel < .35f && fv > .11f && fv < .91f && fu > .12f && fu < .88f && fr(fv * 19) < .62f) {
            s.alb *= .18f;
            s.emis *= .32f;
        }
        if (fv < .07f && panel > .5f && fu > .64f && fr(fu * 12) < .5f)
            s.emis += azure * .41f;
        if (fv > .94f && fu < .45f && fr(fu * 15) > .25f && panel > .88f)
            s.emis += mix(azure, fire, h1(seed + 30)) * 1.6f;
        return;
    }
    if (pr.mat == LOUVER) {
        float f = fr(v * 1.97f);
        s.alb *= f > .79f ? 1.9f : f > .35f ? .1f : .5f;
        if (fr(u / 5) < .09f)
            s.alb = iron;
        return;
    }
    float pitch = (pr.mat == TOWER ? 2.23f : pr.mat == BLADES ? 1.1f : 1.62f) * (.81f + r * .43f);
    float U = (u + a) / pitch, V = (v + b) / pitch;
    int x = floorf(U), y = floorf(V);
    float m = fr(U), n = fr(V);
    float row = h2(y, seed * 2), data = h3(x, y, seed), block = h3(x / 4, y / 4, seed);
    V3 hue = h2(y / 5, seed) < .18f ? ORANGE : mix(azure, CYAN * 1.48f, h2(x / 6, seed));
    s.alb *= .32f + .84f * block;
    if (d > .17f) {
        if (pr.mat == TOWER) {
            if (m < .11f || n < .1f)
                s.alb *= .29f;
            if (n > .37f && n < .81f && m > .16f && m < .79f) {
                s.alb *= .18f;
                if (row < .38f || block > .73f) {
                    float j = (data > .25f ? .1f + sq(data) : .02f) * (.48f + 2.08f * sq(h1(seed + 71)));
                    s.emis += hue * j * (fr(m * 4) < .25f ? .27f : 1.f);
                }
            }
            if (y % 6 == 0 && n < .18f && m > .13f && m < .86f && row > .5f)
                s.emis += hue * 1.16f;
        } else if (pr.mat == SLOTS) {
            if (n < .24f || fr(U / 4.f) < .035f)
                s.alb *= .07f;
            if (n > .39f && n < .76f) {
                if (fr(U * 3.5f) < .48f)
                    s.alb *= .15f;
                if ((x % 4 == 0 || x % 4 == 1) && m > .23f && m < .75f && data > .54f && row > .19f)
                    s.emis += hue * (.36f + sq(data) * 3.2f);
                if (x % 4 == 3 && m < .8f && data < .19f)
                    s.emis += RED * 1.4f;
            }
        } else {
            if (m < .29f)
                s.alb *= .16f;
            if (m > .58f && m < .79f && n > .12f && n < .87f && h3(x, y / 8, seed + 107) > .66f)
                s.emis += hue * (.45f + .98f * data);
            if (n > .11f && n < .26f && fr(m * 4) < .54f && data > .62f)
                s.emis += hue * (.16f + .49f * row);
        }
    }
}
struct Frame {
    V3 o, R, F;
    float yaw;
    Frame(V3 p, float a) : o(p), R{cosf(a), 0, sinf(a)}, F{-sinf(a), 0, cosf(a)}, yaw(a) {}
    V3 pt(float x, float y, float z) const { return o + R * x + Y * y + F * z; }
    void slab(float x, float y, float z, float w, float h, float d) const {
        boxY(pt(x, y, z), v3(w, h, d) * .5f, yaw);
    }
    void cable(V3 a, V3 b, float sag, float r) const {
        V3 prev = a;
        for (int k = 1; k <= 18; k++) {
            float f = k / 18.f;
            V3 p = mix(a, b, f) - Y * (4 * f * (1 - f) * sag);
            rcone(prev, p, r, r);
            prev = p;
        }
    }
};
static void aerial(V3 p, float h, float r, V3 c) {
    pen(M_PLAIN, iron);
    cyl(p, p + Y * h, r * .24f);
    cyl(p, p + Y * (h * .54f), r * .48f);
    cyl(p, p + Y * (h * .26f), r * .96f);
    glow(c);
    sph(p + Y * h, r * .42f);
    if (r > .65f)
        lamp(p + Y * h, c * 1.4f, {0, -1, 0}, -2, -2, .47f);
    cyl(p + Y * (h * .57f), p + Y * (h * .60f), r * .34f);
}
static void block(V3 p, float w, float d, float yaw, Rng rng, int level) {
    Frame f(p, yaw);
    V3 paint = metal * (.092f + .49f * sq(rng.f()));
    float variant = rng.f();
    V3 light = rng.f() < .21f ? ORANGE : mix(azure, ice, rng.f());
    int face = variant < .28f ? BLADES : variant > .71f ? SLOTS : TOWER;
    pen(face, paint, .074f, .38f);
    f.slab(0, -p.y * .5f, 0, w, p.y, d);
    pen(CASING, paint * .86f);
    f.slab(0, -1, 0, w * 1.03f, 2.9f, d * 1.023f);
    float step = .6f + .38f * rng.f();
    f.slab(0, 1, 0, w * step, 4, d * step);
    if (level == 0)
        return;
    if (rng.f() > .46f)
        aerial(f.pt(w * (rng.f() - .5f) * .69f, 2, 0), 8 + 34 * sq(rng.f()), .54f + rng.f() * .46f, RED * 3);
    if (variant < .46f || p.y > 140) {
        pen(LOUVER, paint);
        f.slab(0, 3.2f, 0, w * step * .74f, 5, d * step * .74f);
        glow(light * 1.47f);
        f.slab(0, 3, 0, w * step * .76f, .6f, d * step * .76f);
        f.slab(0, -2.7f, 0, w * 1.014f, .46f, d * 1.013f);
    }
    if (level < 2)
        return;
    if (rng.f() > .48f) {
        int n = 2 + int(rng.f() * 5);
        pen(COIL, metal * .51f, .1f, .34f);
        V3 a = f.pt(-w * .39f, -p.y * .8f, d * .527f);
        for (int k = 0; k < n; k++) {
            V3 o = a + f.R * (k * .57f);
            cyl(o, o + Y * (p.y * .8f), .23f);
        }
        for (int k = 0; k < 5; k++) {
            pen(CASING, iron);
            f.slab(-w * .39f + .285f * (n - 1), -p.y * (.1f + .16f * k), d * .52f, n * .59f, .72f, d * .08f);
        }
    }
    if (variant > .53f) {
        int n = 1 + int(rng.f() * 4);
        for (int k = 0; k < n; k++) {
            V3 t = f.pt((k - n * .5f) * 3.2f, 1.6f, -3);
            float h = 5 + rng.f() * 10;
            pen(COIL, iron);
            cyl(t, t + Y * h, 1.54f);
            glow(ORANGE * 1.3f);
            cyl(t + Y * (h - 1.1f), t + Y * (h - .59f), 1.58f);
        }
    }
    for (int side : {-1, 1}) {
        pen(CASING, paint * 1.36f);
        float nm = side * (w * .48f);
        f.slab(nm, -p.y * .5f, 0, w * .083f, p.y + 1, d * 1.074f);
        if (variant < .36f) {
            glow(light * .75f);
            f.slab(nm, -p.y * .27f, d * .537f, .37f, p.y * .42f, .24f);
        }
    }
    for (int i = 0; i < 4; i++) {
        float x = (rng.f() - .5f) * w * .73f, z = (rng.f() - .5f) * d * .79f;
        float h = 4 + rng.f() * 6;
        pen(CASING, paint);
        f.slab(x, h * .5f, z, w * (.07f + .1f * rng.f()), h, d * .19f);
        if (rng.f() < .36f)
            aerial(f.pt(x, h, z), h * 1.51f, .34f, light * 3);
        if (i == 1 && variant > .33f) {
            glow(light * 2.1f);
            f.slab(x, h - .66f, z + d * .095f, w * .071f, .57f, .32f);
            lamp(f.pt(x, h - .23f, z + d * .12f), light * 23);
        }
    }
    for (int i = 0; i < 3; i++) {
        float y = -p.y * (.08f + .29f * i);
        pen(CASING, iron);
        f.slab(0, y, 0, w * 1.09f, 1.1f, d * 1.14f);
        if (variant > .68f) {
            glow(light * .65f);
            f.slab(0, y - .8f, 0, w * 1.036f, .28f, d * 1.08f);
        }
    }
}
static void city() {
    Rng r{7123};
    for (int j = 0; j < 54; j++) {
        float z = 155 + 42 * j;
        for (int i = -j - 6; i <= j + 6; i++) {
            float x = 41.f * i + (j % 2 ? 17 : 0) + (r.f() - .5f) * 10;
            float depth = z + (r.f() - .5f) * 14;
            if (fabsf(x) > depth * .88f + 20)
                continue;
            float valley = x / depth;
            float h = 28 + 54 * r.f();
            h += (40 + 75 * fbm2(x * .008f, z * .008f, 4)) * sq(sq(r.f())) * sm(200, 590, z);
            if (z < 410 && fabsf(valley) > .27f)
                h += r.f() * 39;
            if (z < 500 && fabsf(valley) < .22f)
                h *= .69f;
            if (fabsf(valley) < .165f)
                h *= .78f;
            if (z < 350 && fabsf(valley) > .75f)
                h += 41;
            if (fabsf(x + 47 - .107f * depth - 23 * sinf(depth * .013f - 1.54f)) < 31 && depth < 760)
                h = std::min(h, 67.f);
            if (valley < -.43f && valley > -.72f && z < 420)
                h = std::min(h, 111.f);
            float w = 13 + 22 * r.f(), d = 12 + 18 * r.f(), yaw = (r.f() - .5f) * .64f;
            block({x, h, -depth}, w, d, yaw, Rng{hsh(23780 + j * 517 + i)}, z > 1300 ? 0 : z > 730 ? 1 : 2);
        }
    }
    block(at(823, 277, 393), 31, 29, .32f, Rng{1283}, 2);
    block(at(860, 312, 402), 22, 35, .34f, Rng{183}, 2);
    block(at(241, 322, 315), 20, 30, -.18f, Rng{389}, 2);
    block(at(61, 312, 320), 32, 29, -.26f, Rng{87}, 2);
    block(at(930, 341, 190), 40, 35, .29f, Rng{484}, 2);
    block(at(693, 343, 479), 24, 32, .17f, Rng{173}, 2);
}
