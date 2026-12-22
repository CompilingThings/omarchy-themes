// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Mount, the mill race.
#define SCENE_SKY "mill_sky.h"
#include "forest.h"
enum { BRONZE = 12, PLANK, MAGNETIC, WINDING, SPRAY, FOAM };
static const V3 W = {4.48, 4.84, 18}, X = radial(.42f), Z = cross(X, UP);
static V3 mill(float x, float y, float z) {
    return W + X * x + UP * y + Z * z;
}
static V3 blade(float a, float r, float z) {
    return mill(cosf(a) * r, sinf(a) * r, z);
}

static V3 sky(V3 d) {
    float n = fbm2(d.x * 7, d.y * 17, 4);
    float k = dot(toSun, d);
    return SUN * ((.61f + n) * (1 + 3 * expf((k - 1) * 13)) + 58 * sm(.9993f, .9996f, k));
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == WINDING || pr.mat == BRONZE) {
        V3 q = p - W;
        float x = dot(q, X), y = q.y, a = atan2f(y, x), r = sqrtf(sq(x) + sq(y));
        float satin = .96f + .055f * sinf(r * 225 + .2f * sinf(9 * a));
        float flare = sat(cosf(3 * a - 1));
        float wear = fbm3(p * 7, 4), lap = fabsf(fr(r * 42) - .5f);
        if (pr.mat == WINDING) {
            float band = n2(r * 43, 0);
            s.alb *= .4f + band;
            s.emis = HOT * ((.04f + .31f * sq(1 - r * .28f) + .27f * sq(sq(flare))) *
                            (.4f + .95f * band + 1.2f * sm(.35f, .47f, lap)));
        } else {
            V3 c = mix(s.alb, GREEN * .27, sm(.53f, .7f, wear) * .85f);
            s.alb = c * (.46f + wear) * satin;
            s.emis += c * ((.065f + .33f * sq(sq(flare)) + .095f * sat(sinf(7 * a))) * (.57f + wear) * satin *
                           (.26f + .74f * sq(dot(h.n, Z))));
            V3 v = rd - h.n * (2 * dot(h.n, rd));
            float glaze =
                sq(sat(v.y)) * .81f + .81f * expf(-sq((v.x + .81f) * 4.3f) - sq((v.y - .27f) * 3.8f));
            float stripe = expf(-sq((sinf(a * 2 + .66f) + .12f) * 4.32f));
            float scuff = n2(r * 264, a * 4 + .16f * n2(r * 98, a * 126));
            s.emis += (c * .77f + IVORY * .23f) *
                      ((.37f + scuff) * (.71f * glaze + .43f * stripe * sq(dot(h.n, Z))));
        }
    } else if (pr.mat == PLANK) {
        V3 uv = h.lp;
        float v = uv.y + uv.z + h1(pr.seed) * 14;
        float u = uv.x;
        float warp = fbm2(u * 1.1f, v * 7, 3) * .043f;
        float grain = fbm2(3 * u, 100 * (v + warp), 3);
        float seam = sm(.02f, .0f, fminf(pr.h.y - fabsf(uv.y), pr.h.x - fabsf(uv.x)));
        s.alb *= .44f + grain + seam * .37f;
        s.n = norm(h.n + pr.Vv * ((grain - .5f) * .41f));
    } else if (pr.mat == MAGNETIC) {
        float u = h.lp.x, v = h.lp.y;
        float b = fabsf(v);
        float edge = sm(.425, .49, b);
        float line = sat(sm(.357, .375, b) - sm(.385, .4, b));
        float digit = sm(.18, .15, fabsf(fr(u * 7) - .5f)) * sm(.36, .305, b) * sm(.12, .23, fr(v * 13)) *
                      sm(.88, .8, fr(v * 13)) * sm(.39, .6, h2(floorf(u * 7), floorf(v * 13)));
        s.emis = AMBER * (.235f + 3.7f * line + 7.57f * edge + 1.82f * digit);
    } else if (pr.mat == SPRAY) {
        float k = sm(.3, .68, fbm3(p * v3(22, 7, 22), 4));
        s.emis *= .18f + k * 1.5f;

    } else if (pr.mat == FOAM) {
        float g = fbm3(p * v3(12, 11, 23), 4);
        float k = fbm3(p * v3(29, 38, 35), 3);
        float w = sm(.0f, .14f, h.lp.y) * (.3f + .7f * sm(.25f, .61f, g)) * (.47f + .85f * k);
        V3 light = mix(IVORY, SUN, .2f + .16f * h.n.x);
        s.alb = mix(DARK, IVORY, w);
        s.emis = light * w * (.27f + 1.46f * sm(.3, .74, k) + .27f * sq(h.n.z));
        s.refl = .52f - .37f * sat(w);
        s.rough = .084f;
        s.n = norm(mix(UP, h.n, sm(0, .14, h.lp.y)) + v3(g - .45f, k - .43f, k - .43f) * .16f);
    } else {
        common_surface(pr, h, p, rd, dist, s);
    }
}
static void ground_surf(V3 p, float dist, Surf &s) {
    float x = dot(p - W, X), z = dot(p - W, Z);
    float bend = fbm2(.6f * x, 1.7f * z, 4);
    float h = fbm2(x * 3.6f + 7 * bend, z * 6 + 3 * bend, 4);
    float g = fbm2(5.2f * x + 6 * bend, 13 * z + 3 * h, 4);
    float eddy = expf(-sq((x - 1) / 4.3f) - sq((z - 1.12f) / 1.42f));
    float run = sm(.56, .7, h * .85f + .17f * g + .14f * eddy);
    float foam = eddy * sm(.29f, .56f, g * .42f + .53f * h + .11f * bend) + .28f * run;
    foam = sat(foam * .21f);
    float s1 = 1 + .7f * run + 1.64f * eddy;
    s.n = norm(UP + X * ((h - .46f) * .086f * s1) + Z * ((g - .46f) * .115f * s1));
    s.refl = .61f * (1 - .82f * sat(foam));
    s.rough = .037;
    s.alb = GREEN * v3(.052, .3, .53) + IVORY * (foam * .52f);
    s.emis = mix(IVORY, SUN, .37f) * (.45f * foam);
}

static void bronze(float k = 1) {
    pen(BRONZE, BRASS * k, .17, .32);
}
static void hoop(V3 c, float r, float t, int n = 160) {
    V3 a = c + X * r;
    for (int i = 1; i <= n; i++) {
        float u = i * 2 * PI / n;
        V3 b = c + (X * cosf(u) + UP * sinf(u)) * r;
        rcone(a, b, t, t);
        a = b;
    }
}
static void tire(float r, float z0, float z1, float w) {
    constexpr int n = 256;
    for (int i = 0; i < n; i++) {
        float a = 2 * PI * i / n;
        int j = box(blade(a, r, (z0 + z1) * .5f), {(r + w) * tanf(PI / n), w, (z1 - z0) * .5f});
        Prim &p = prims[j];
        p.U = X * sinf(a) - UP * cosf(a);
        p.Vv = X * cosf(a) + UP * sinf(a);
        p.Wv = Z;
    }
}
static void buckets() {
    for (float z : {.67f, 2.48f}) {
        paint(DARK);
        tire(4.38f, z, z + .17f, .19f);
        bronze(.69);
        hoop(mill(0, 0, z), 4.57, .04);
        hoop(mill(0, 0, z), 4.27, .027);
        for (int j = 0; j < 12; j++) {
            float a = j * PI / 6 + .14f;
            pen(PLANK, BROWN * 1.24f);
            beam(blade(a, .86, z), blade(a, 4.54, z), .123, .11);
            paint(STEEL);
            beam(blade(a, 1.14, z - .1f), blade(a, 4.54, z - .1f), .039, .028);
        }
    }
    for (int i = 0; i < 36; i++) {
        float a = i * PI / 18 + .14f;
        V3 hub = blade(a, 4.43, 1.64), d = X * cosf(a + .21f) + UP * sinf(a + .21f);
        V3 t = cross(Z, d);
        auto board = [&](float r, float y, float w, float h) {
            int j = box(hub + d * r + t * y, {1.13, w, h});
            prims[j].U = Z;
            prims[j].Vv = d;
            prims[j].Wv = t;
        };
        for (int j = 0; j < 3; j++) {
            pen(PLANK, mix(BROWN, ORANGE, roll(.12, .5)), .08, .55);
            board(.175f + .273f * j, .0, .133, .076);
        }
        paint(STEEL);
        board(.852, .0, .062, .093);
        bronze(.82);
        board(.875, .085, .027, .014);
        for (float z : {.45f, 2.83f}) {
            V3 q = hub + Z * (z - 1.64f);
            paint(STEEL);
            beam(q - d * .23f, q + d * .91f, .098, .062);
            bronze(1.4f);
            for (float w : {.11f, .69f}) {
                V3 p = q + d * w;
                cyl(p - Z * .088f, p + Z * .11f, .061);
                sph(p - Z * .085f, .046);
            }
        }
    }
}
static void spool() {
    auto disc = [](float r, float z, float d) { cyl(mill(0, 0, z), mill(0, 0, z - d), r); };
    paint(DARK);
    disc(1.24, 3.48, 4.29);
    disc(3.88, .64, .16);
    pen(WINDING, BROWN * .84f, .12, .36);
    disc(3.38, .49, 1.0);
    paint(DARK * .4f);
    tire(3.8, -.77, -.51, .27);
    bronze(.89f);
    tire(3.86, -.80, -.54, .19);
    bronze(1.66f);
    hoop(mill(0, 0, -.791), 4.04, .066, 256);
    hoop(mill(0, 0, -.798), 3.67, .033, 256);
    lit(HOT, 1.8);
    hoop(mill(0, 0, -.65), 4.071, .029, 256);
    lit(AMBER, 6.4);
    hoop(mill(0, 0, -.802), 3.94, .041, 256);
    hoop(mill(0, 0, -.619), 3.56, .052, 256);
    for (int i = 0; i < 168; i++) {
        float a = i * PI / 84;
        if (i % 14 == 0) {
            paint(DARK);
            cyl(blade(a, 3.79, -.79), blade(a, 3.79, -.826), .064);
            bronze(2.25);
            cyl(blade(a, 3.79, -.82), blade(a, 3.79, -.861), .047);
        } else {
            if (i % 7 == 0)
                lit(AMBER, 2.5);
            else
                paint(DARK);
            beam(blade(a, i % 7 ? 3.753 : 3.707, -.803), blade(a, 3.846, -.803), .014, .012);
        }
    }
    // The reel face has three flared spokes, each with rolled edges.
    for (int j = 0; j < 3; j++) {
        float a = j * 2 * PI / 3 + .32f;
        auto spoke = [&](float f, float w) {
            float r = 1.21f + 2.45f * f;
            float width = .275f + .41f * powf(fabsf(2 * f - 1), 5);
            return blade(a + .22f * (f - .5f) + w * width / r, r, -.78f - .065f * (1 - w * w));
        };
        bronze(1.88);
        int first = verts.size();
        Prim proto = base();
        for (int i = 0; i <= 52; i++) {
            float f = i / 52.f;
            for (int k = 0; k <= 12; k++) {
                float w = k / 6.f - 1;
                V3 q = spoke(f, w);
                V3 n = norm(cross(spoke(f, w + .001f) - q, spoke(f + .001f, w) - q));
                verts.push_back({q, n, {}});
                if (i && k) quad(first + (i - 1) * 13 + k - 1, 13, proto);
            }
        }
        for (float w : {-1.f, -.44f, 0.f, .44f, 1.f}) {
            if (w == 0)
                lit(AMBER, 3.7f);
            else if (fabsf(w) > .5f)
                bronze(.91);
            else
                paint(DARK);
            for (int i = 0; i < 52; i++) {
                V3 p = spoke(i / 52.f, w), q = spoke((i + 1) / 52.f, w);
                if (fabsf(w) > .5f) {
                    p += Z * .089f;
                    q += Z * .089f;
                    rcone(p, q, .082, .082);
                } else
                    rcone(p, q, .018, .018);
            }
        }
        for (float f : {.15f, .83f}) {
            V3 q = spoke(f, 0);
            paint(DARK);
            cyl(q, q - Z * .024, .083);
            bronze(2);
            cyl(q - Z * .024, q - Z * .05, .052);
        }
    }
    bronze(1.7);
    disc(1.41, -.59, .31);
    lit(AMBER, 5);
    hoop(mill(0, 0, -.91), 1.327, .044);
    paint(DARK);
    disc(1.19, -.9, .046);
    bronze(1.29);
    disc(1.07, -.943, .081);
    lit(HOT, 3.2);
    hoop(mill(0, 0, -1.033), .885, .024);
    paint(STEEL);
    disc(.76, -1.013, .18);
    bronze(2.1);
    disc(.65, -1.18, .15);
    paint(DARK * .42f);
    disc(.49, -1.32, .12);
    bronze(1.17);
    disc(.32, -1.42, .16);
    paint(DARK);
    disc(.19, -1.58, .015);
    lit(JADE, 3.9);
    hoop(mill(0, 0, -1.61), .147, .026, 64);
    for (int i = 0; i < 12; i++) {
        float a = i * PI / 6 + .06f;
        paint(DARK);
        cyl(blade(a, .963, -1.02), blade(a, .963, -1.075), .072);
        bronze(2.4);
        cyl(blade(a, .963, -1.074), blade(a, .963, -1.106), .051);
        if (i % 3 == 1)
            lit(JADE, 2.1);
        else
            bronze(1.4);
        sph(blade(a, .4, -1.45), .038);
    }
    lamp(mill(0, 1, -3.4), AMBER * 18, .64);
    lamp(mill(-3, -2, -1.75), AMBER * 8, .42);
}

// Shed wall, shuttered transformer alcoves and a catwalk over the race.
static void housing() {
    auto body = [](float x, float y, float z, V3 size) { boxY(mill(x, y, z), size, .42f); };
    paint(DARK);
    body(2.9f, -.52f, 6.7f, {6.8f, 4.75, 3.36f});
    paint(STEEL);
    body(2.92f, 4.15f, 6.77f, {7.15f, .19f, 3.8f});
    bronze(1.6);
    body(2.92f, 4.15f, 2.925f, {7.17f, .045f, .053f});
    for (int side : {-1, 1}) {
        for (int j = 0; j < (side > 0 ? 3 : 1); j++) {
            float x = side > 0 ? 4.85f + 1.85f * j : -3;
            paint(STEEL);
            body(x, -.14f, 3.2f, {.89f, 4, .27f});
            paint(DARK * .49f);
            body(x, -.16f, 2.92f, {.76f, 3.96f, .09f});
            for (int i = 0; i < 21; i++) {
                float y = i * .29f - 2.63f;
                if (i % 7 == 0) {
                    bronze();
                    body(x, y, 2.74f, {.77f, .086f, .164f});
                    lit(AMBER, 1.47);
                    body(x, y - .058f, 2.555f, {.73f, .015f, .016f});
                } else {
                    pen(PLANK, BROWN * 1.47f);
                    body(x - .18f, y, 2.782f, {.54f, .112f, .118f});
                    for (int k = 0; k < 7; k++) {
                        paint(DARK);
                        body(x - .56f + k * .126f, y, 2.66f, {.024f, .07f, .024f});
                    }
                    for (int k : {0, 1}) {
                        if (roll() < .63f)
                            lit(k ? JADE : HOT, roll(1, 6));
                        else
                            paint(BROWN);
                        body(x + .47f + .142f * k, y, 2.769f, {.047f, .065f, .071f});
                    }
                }
            }
            for (float k : {-.81f, .81f}) {
                bronze(.76);
                body(x + k, 0, 2.91f, {.034f, 3.86f, .12f});
            }
        }
    }
    pen(PLANK, BROWN * 1.36f);
    body(8.14f, -1.6f, 1.35f, {2.8, .18, 2});
    for (int i = 0; i < 7; i++) {
        V3 p = mill(5.62f + .85f * i, -1.47f, -.59f);
        paint(STEEL);
        cyl(p, p + UP, .041f);
        beam(p - UP * .32f, p + Z * 3.8f - UP * 2.47f, .11, .15);
        bronze(1.46);
        sph(p + UP, .061);
        if (i < 6) {
            rcone(p + UP, p + UP + X * .85f, .037, .037);
            rcone(p + UP * .61f, p + UP * .61f + X * .85f, .024, .024);
        }
    }
    for (int i = 0; i < 186; i++) {
        float x = roll(-4, 10);
        V3 q = mill(x, 4.42, roll(3, 6));
        shrub(q, roll(.3, 1.26));
        if (i % 5 == 0) garland(mill(x, 4.42f, 2.86f), roll(.5, 3.7), .17);
    }
    for (int i = 0; i < 32; i++) {
        float x = roll(5.5, 10.7);
        V3 q = mill(x, -1.46, roll(-.48, 1));
        shrub(q, roll(.34, .81));
        if (i % 3 == 0) garland(mill(x, -1.42f, -.74f), roll(.47, 2.32));
    }
    // Remote guide roller carried on a cantilever.
    for (float z : {2.6f, 3.18f}) {
        paint(STEEL);
        beam(mill(-3, 3.82, z), mill(-6.19f, 3, z), .128, .108);
        beam(mill(-3, 1.63, z), mill(-6.19f, 2.96, z), .099, .113);
    }
    V3 p = mill(-6.19f, 2.96f, 0);
    paint(DARK);
    cyl(p + Z * 3.45f, p - Z * .57f, .26);
    pen(BRONZE, BRASS * 1.58f, .008, .62);
    for (float z : {-.62f, .55f})
        cyl(p + Z * z, p + Z * (z + .071f), .36);
    // Matte packing ring below the roller cap, immediately beside the light.
    pen(ENAMEL, DARK, .001, .77);
    cyl(p - Z * .615f, p - Z * .69f, .22);
    lit(AMBER, 2.72);
    cyl(p - Z * .69f, p - Z * .72f, .145);
    pen(BRONZE, BRASS * 1.63f, .012, .51);
    hoop(p - Z * .62f, .334, .013, 64);
    for (int i = 0; i < 8; i++) {
        float t = i * PI / 4;
        V3 q = p - Z * .62f + (X * cosf(t) + UP * sinf(t)) * .272f;
        paint(DARK * .84f);
        cyl(q, q - Z * .016f, .027);
        bronze(2.3f);
        cyl(q - Z * .015f, q - Z * .022f, .018);
    }
}

static void tape() {
    float along = 0;
    auto strand = [&](V3 a, V3 b, V3 c, V3 d, float twist, float end) {
        auto curve = [&](float t) {
            float u = 1 - t;
            return a * (sq(u) * u) + b * (3 * sq(u) * t) + c * (3 * u * sq(t)) + d * (sq(t) * t);
        };
        float start = along;
        for (int face : {-1, 1}) {
            pen(MAGNETIC, BROWN * .82f, .064, .46);
            Prim proto = base();
            along = start;
            V3 p = a;
            for (int i = 0; i <= 128; i++) {
                float t = i / 128.f;
                V3 q = curve(t),
                   u = norm((b - a) * sq(1 - t) + (c - b) * (2 * t * (1 - t)) + (d - c) * sq(t));
                V3 v = norm(cross(UP, u)), w = cross(u, v);
                float k = mixf(twist, end, sm(0, 1, t));
                V3 ax = v * cosf(k) + w * sinf(k);
                V3 n = cross(ax, u) * face;
                along += len(p - q);
                for (int s : {-face, face})
                    verts.push_back({q + ax * (.422f * s), n, {along, .486f * s, 0}});
                if (i) quad(verts.size() - 4, 2, proto);
                p = q;
            }
        }
    };
    V3 a = mill(0, 3.38f, 0), b = mill(-6.19f, 3.22f, 0);
    strand(a, a - X * 2, b + X * 2, b, 0, 0);
    V3 c = {-6.19f, 4.34f, 16.8f};
    strand(b, b - X * 3, c + v3(2.84, 0, -3.2), c, 0, 1.38);
    V3 d = {-13.17f, 7.52f, 29.6f};
    strand(c, c + v3(-3.55, 0, 4), d + v3(3.9f, 0, -5), d, 1.38, 4.87);
    V3 e = {-13, 4.11, 44};
    strand(d, d + v3(-4.3f, 0, 5.55f), e - v3(4, 0, 1), e, 4.87, 9.47);
    strand(e, e + v3(4, 0, 1), {-4, 11, 54}, {-8, 11, 66}, 9.47, 14);
}

static void splash() {
    seeds.s = 3071;
    for (int i = 0; i < 278; i++) {
        float a = (i % 5) * PI / 18 + .14f + PI * 1.5f;
        float r = roll(4.76f, 5.34f);
        V3 p = blade(a, r, roll(.48, 2.83));
        if (p.y < .04f) continue;
        float speed = roll(.48f, 2.34f);
        for (int j = 0; j < 24; j++) {
            float t = j * .031f;
            V3 q = p + (X * speed + UP * (speed * cosf(a) - 5 * t)) * t + jitter(.16f) * t;
            if (q.y < 0) break;
            pen(SPRAY, STEEL, .13, .33);
            penEmis = mix(JADE, SUN, roll()) * roll(.22, 1.72);
            float size = roll(.002, .009f);
            V3 vel = X * speed + UP * (speed * cosf(a) - 10 * t);
            V3 b = q + vel * roll(.002, .018);
            rcone(q, b, size, size * .86f);
        }
    }

    // Rough free surface where the paddles churn the water. Foam
    // concentrates at each crest, trailing off downstream in flecks.
    auto level = [](float x, float z) {
        float f = fbm2(x * 3.5f, z * 3.7f, 4);
        float b = fbm2(x * .83f, z * 1.7f, 3);
        float m = z - 1.52f + .77f * (b - .47f);
        float width = 1.53f + b * .45f;
        float uprush = expf(-sq((x + 2.13f + b * .5f) / .88f)) + .45f * expf(-sq((x - 2.74f) / .93f));
        float k = sm(width + .9f, width - .53f, fabsf(m)) * sm(-4.21f, -2.69f, x) * sm(5.73f, 2.71f, x);
        return k * (.03f + .27f * f + .34f * uprush) * (f + .25f * b) - .027f;
    };
    pen(FOAM, IVORY, .067, .33);
    int j0 = verts.size();
    Prim foam = base();
    for (int i = 0; i <= 135; i++) {
        float z = 4.405f - .039f * i;
        for (int j = 0; j <= 256; j++) {
            float x = -4.26f + .04f * j, y = level(x, z);
            V3 n = norm(UP * .04f - X * (level(x + .04f, z) - y) - Z * (level(x, z + .04f) - y));
            verts.push_back({mill(x, y - W.y, z), n, {x, y, z}});
        }
    }
    for (int i = 0; i < 135; i++)
        for (int j = 0; j < 256; j++)
            quad(j0 + i * 257 + j, 257, foam);

    for (int i = 0; i < 245; i++) {
        V3 p = mill(roll() < .52f ? roll(-2.73, -1.94) : roll(1.9, 3.1), -W.y, roll(.38, 2.9));
        V3 u = radial(roll(0, 6.3)) * roll(.37, 1.65) + UP * roll(.72, 2.91) + X * .59f;
        float size = roll(.42, 1.67);
        for (int j = 0; j < 26; j++) {
            float t = roll(0, .57);
            V3 q = p + (u - UP * 5 * t + jitter(.27)) * t;
            if (q.y < .035f) continue;
            pen(SPRAY, IVORY, .05, .33);
            penEmis = mix(IVORY, SUN, roll()) * roll(.24, 2.6);
            sph(q, roll(.002, .016) * size);
        }
    }
}

static void rushes(V3 p, float size) {
    for (int i = 0; i < 18; i++) {
        V3 q = p + jitter(size * .17f);
        V3 u = radial(roll(0, 6.3));
        V3 d = u * roll(.11, .62) + UP * roll(.5, 1.36);
        float l = roll(.72, 1.28) * size;
        if (i % 8) {
            leaf(q, q + d * l, .037f * l, MOSS * roll(.74, 2.72), u + UP * .3f);
        } else {
            V3 t = norm(u * .16f + UP);
            V3 tip = q + t * (l * 1.33f);
            pen(LEAF, ACCENT);
            rcone(q, tip, .015f * l, .009f * l);
            pen(PLANK, ORANGE * .89f);
            rcone(tip - t * (.22f * l), tip, .043f * l, .034f * l);
        }
    }
}
static void race() {
    seeds.s = 56723;
    for (int side : {-1, 1}) {
        for (int i = 0; i < 166; i++) {
            float x = roll(-18, 14);
            float bend = sq(fmaxf(0, -x - 1.6f) / 2.99f);
            float z = .65f + bend +
                      side * (roll(6.4, 9.3) + (side == -1 ? 1.93f : 0.f) + 1.28f * sinf(x * .37f + .6f));
            V3 q = mill(x, -5.12f, z);
            float r = roll(.83, 1.92);
            pen(STONE, DARK);
            ell(q, v3(1.4, .6, 1.32) * r, roll(-3, 3));
            for (int j = 0; j < 19; j++) {
                V3 p = q + radial(roll(0, 6.3)) * roll(.23, 1.18) * r + UP * roll(.22, .55) * r;
                pen(STONE, DARK * .87f);
                ell(p, v3(1, .78, 1) * roll(.16, .54));
                shrub(p, roll(.23, .74), 13);
                if (!j && i % 3 == 2) fern(p, roll(.57, 1.27));
            }
            if (i % 3 == 0) rushes(q + UP * .23f - Z * (side * 1.13f * r), roll(.53, 1.29));
        }
    }
}

static void willow(V3 p, float l) {
    V3 q = p;
    float a = roll(0, 7);
    V3 color = mix(MOSS, ACCENT * 1.28f, roll());
    for (float h = .11; h < l; h += roll(.08, .19)) {
        V3 t = p - UP * h + v3(.27f * sinf(a + h * .78f), 0, .16f * cosf(a + h * 1.74f));
        pen(M_BARK, BARK);
        rcone(q, t, .009, .009);
        V3 u = radial(h * 22);
        leaf(t, t + (u * roll(.19, .81) - UP) * roll(.27, .58), roll(.032, .059), color * roll(.69, 1.64),
             u + jitter(.72));
        q = t;
    }
}
static void clearing() {
    seeds.s = 88665;
    for (int i = 0; i < 167; i++) {
        V3 p = {roll(-35, 26), -.94f, roll(27, 67)};
        float r = roll(.28, 1.47);
        if (fabsf(p.x + p.z * .24f) < 5.96f) continue;
        if (p.z < 48 && p.x > -18 && p.x < -10) continue;
        V3 q = p + UP * roll(9, 16) + jitter(1.38);
        pen(M_BARK, BARK);
        rcone(p, q, r, r * .73f);
        rcone(q, q + UP * 13 + jitter(4), r * .73f, .18);
        if (i % 2) crown(q, radial(roll(0, 7)) * 3 + UP * 1.27, r * .46, 2);
        for (int k = 0; k < 6; k++) {
            V3 a = mix(p, q, roll(.35, 1));
            V3 b = a + radial(roll(0, 7)) * roll(1, 4) + UP * roll(.58, 2.22);
            pen(M_BARK, BARK);
            rcone(a, b, .21, .049);
            shrub(b, roll(.6, 1.76));
        }
        pen(STONE, DARK);
        ell(p, v3(3.1f, roll(1.3, 3.2), 2.8f));
    }
    for (V3 p : std::vector<V3>{{-12, 0, 18},
                                {-10.3, 0, 11.75},
                                {-18, 0, 22},
                                {1.8, 0, 26},
                                {-.6, 0, 35},
                                {17, 0, 27},
                                {14, 0, 20},
                                {11, 0, 12}}) {
        float r = roll(.61, 1.22);
        V3 q = p + UP * 10 + jitter(1.5);
        wood({p - UP * 1.2f, p + UP * 2 + jitter(.4), mix(p, q, .61), q, q + UP * 12 + jitter(3)},
             {r * 1.62f, r, r * .83f, r * .73f, r * .4f});
        for (int k = 0; k < 7; k++) {
            V3 v = radial(roll(0, 7));
            wood({p + UP * 2, p + v * r + UP * .58f, p + v * 2.14f, p + v * 3.72f - UP},
                 {r * .42f, r * .35f, .23, .04});
            V3 a = q + jitter(1.25);
            V3 b = a + v * roll(2.2, 4.2) + UP * roll(1.23, 3.84);
            wood({q - UP * 1.56f, a, b}, {r * .39f, r * .28f, .063});
            crown(b, v * 1.4 + UP * .77, .21, 2);
            if (p.x < -6 || p.x > 8) {
                for (int j = 0; j < 11; j++)
                    willow(b + jitter(.85), roll(.5, 2.13));
            }
        }
        for (int j = 0; j < 30; j++) {
            V3 a = p + jitter(.86);
            pen(STONE, DARK);
            ell(a, v3(1, .63, 1) * roll(.42, 1.31));
            shrub(a, roll(.67, 1.42));
        }
    }
    wood({{-11.6, 0, 21}, {-10.95, 2, 21}, {-11.6, 5.2, 21}, {-9.91, 11.3, 21}, {-10.7, 18, 20}},
         {1, .72, .58, .44, .27});
    wood({{-11.33, 6.3, 21}, {-10.1, 8.21, 21}, {-7.93, 9.42, 21}, {-6.17, 9.81, 22}}, {.45, .29, .18, .072});
    for (int k = 0; k < 89; k++) {
        V3 q = mix(v3(-10.1, 8.21, 21), v3(-6.17, 9.81, 22), roll()) + jitter(.37);
        shrub(q, roll(.32, .86));
        if (k % 3 == 0) willow(q, roll(.6, 1.91));
    }
    for (int k = 0; k < 290; k++) {
        V3 q = {roll(-14, -6.67), roll(.31, 1.51), roll(21, 25)};
        shrub(q, roll(.34, .84));
        if (k % 6 == 0) fern(q, roll(.42, 1.63));
    }
    for (int i = 0; i < 1900; i++) {
        V3 p = {roll(-17, 13), roll(.19, 13), roll(7, 34)};
        lit(roll() < .28f ? JADE : SUN, roll(.28, 4.1));
        sph(p, roll(.003, .018));
    }
}

static void flag_iris(V3 p, float r) {
    V3 u = radial(roll(0, 6.3));
    V3 q = p + (u * .14f + UP) * r;
    pen(LEAF, ACCENT);
    wire(p, p + UP * r * .41f, q - UP * r * .23f, q, .009);
    for (int i = 0; i < 7; i++) {
        V3 v = radial(i * 2.4f);
        leaf(p, p + (UP * roll(.34, .86) + v * roll(.12, .45)) * r, r * .036f, MOSS * roll(1.2, 2.46), v);
    }
    for (int i = 0; i < 3; i++) {
        V3 v = radial(roll(0, .3) + i * 2 * PI / 3);
        float w = roll(.88, 1.09);
        V3 a = q + (v * .088f + UP * .055f) * w;
        leaf(q, a, .034, AMBER);
        prims.back().emis = AMBER * .42f;
        leaf(a, a + (v * .074f - UP * .069f) * w, .053, HOT * 1.73f, v);
        prims.back().emis = HOT * .65f;
        leaf(q, q + (v * .052f + UP * .13f) * w, .041, CYAN, v);
        prims.back().emis = SUN * .87f;
    }
    lit(AMBER, 2.4);
    sph(q + UP * .056, .033);
}
static void fringe() {
    seeds.s = 16652;
    for (V3 c : std::vector<V3>{{-6.3, .54, 12.5},
                                {-5.23, .61, 11.6},
                                {-4.8, .42, 12.3},
                                {-.94, .48, 11.5},
                                {6.2, .53, 12.2},
                                {7.41, .53, 12.8}}) {
        for (int i = 0; i < 8; i++) {
            flag_iris(c + jitter(.37), roll(.69, 1.54));
        }
        rushes(c - UP * .26f, 1.61f);
    }

    // Struts and ivy leaning out over the left side of the race.
    for (float z : {3.28f, 4.96f}) {
        V3 p = mill(-4.35, -4.87, z);
        pen(PLANK, BROWN);
        beam(p, p + UP * 8.78f, .17, .17);
        beam(p + UP * 4.76f, p + UP * 8.07f - X * 1.82f, .12, .16);
        for (int i = 0; i < 11; i++) {
            V3 q = p + UP * (.83f + i * .72f);
            if (i % 3 == 0)
                bronze(.76f);
            else
                paint(STEEL);
            boxY(q, {.216, .053, .216}, .42f);
            if (i % 2 == 0) {
                lit(JADE, 1.4);
                boxY(q - Z * .21f, {.091, .028, .018}, .42f);
            }
            if (roll() < .73f) shrub(q - X * .16f, roll(.16, .51));
        }
        for (int i = 0; i < 7; i++) {
            V3 q = p + UP * 7.9f - X * roll(0, 1.75);
            garland(q, roll(.46, 3.8), .108);
            shrub(q, roll(.28, .58));
        }
    }
    for (int i = 0; i < 42; i++) {
        V3 q = mill(roll(-6, -4), roll(-4.72, -4.02), roll(2.27, 3.67));
        pen(STONE, DARK);
        ell(q, v3(1, .61, 1) * roll(.28, .7));
        shrub(q, roll(.28, .81));
    }
    for (int i = 0; i < 52; i++) {
        V3 q = {roll(9.67, 12), roll(1.15, 4.43), roll(15, 19)};
        shrub(q, roll(.52, 1.14));
        if (i % 6 == 0) willow(q, roll(.91, 2.21));
    }

    // A veil of saplings in the light at the far bend.
    for (int i = 0; i < 31; i++) {
        V3 a = {roll(-25, -8), -.3f, roll(52, 68)};
        V3 b = a + UP * roll(7, 16) + jitter(1.38f);
        float r = roll(.12, .48);
        Rng keep = seeds;
        V3 middle = mix(a, b, .48f) + jitter(.4);
        V3 lo = mix(a, middle, .53f) + jitter(.16), hi = mix(middle, b, .56f) + jitter(.25);
        wood({a, lo, middle, hi, b}, {r, r * .85f, r * .71f, r * .52f, r * .31f});
        // Keep the branches rooted on the same cubic as the bole.
        auto junction = [&](float f) {
            V3 c0 = f < .5f ? lo : middle, c1 = f < .5f ? middle : hi;
            V3 c2 = f < .5f ? hi : b, c3 = f < .5f ? b : b * 2 - hi;
            float t = fr(f * 2), u = 1 - t;
            return (c0 * (u * u * u) + c1 * (4 - 6 * t * t + 3 * t * t * t) +
                    c2 * (4 - 6 * u * u + 3 * u * u * u) + c3 * (t * t * t)) /
                   6;
        };
        for (int k = 0; k < 4; k++) {
            float t = roll(.08, .89);
            V3 q = junction(t);
            V3 u = radial(roll(0, 6.3));
            V3 v = q + u * roll(1.1, 2.8) + UP * roll(.52, 1.71);
            wood({q, q + u * .64f + UP * .2f, v}, {r * .21f, r * .108f, .023});
            for (int j = 0; j < 3; j++)
                shrub(v + jitter(.42), roll(.34, .81), 9);
        }
        seeds = keep;
        for (int j = 0; j < 4; j++) {
            V3 q = a + jitter(.53f);
            pen(STONE, DARK);
            ell(q, v3(1.47, .77, 1.76) * roll(1.1, 2.3));
            shrub(q + UP * 1.14f, roll(.72, 1.36));
        }
        crown(b, radial(roll(0, 7)) * roll(1, 3) + UP * 1.4f, .142, 1);
    }
}

static void build_scene() {
    set_camera({0, 7.1, 0}, {0, 4.39f, 18}, 43);
    AMB_SKY = GREEN * v3(1.38, 1.33, 3.34);
    AMB_GND = GREEN * v3(.32, .42, .87);
    FOG_AMB = GREEN * v3(.055, .132, .37);
    FOG_H = 26;
    FOG_S = .019f;
    T_FAR = 86;
    AO_DIST = 2.9;
    LIGHT_CUT = .069;
    DENOISE = 1.46;
    EXPOSURE = .95;
    BLOOM = .85;
    VIGN = .67;
    buckets();
    spool();
    housing();
    tape();
    splash();
    lamp(mill(-7, 1.8f, -1.6), SUN * 47, 1.13);
    lamp(mill(4, -3, -1), JADE * 10, .6);
    lamp({-5.73, 2.4, 12.63}, SUN * 3.6, .69);
    race();
    clearing();
    fringe();
    for (int i = 0; i < 31; i++) {
        V3 q = {roll(12, 15), roll(.47, 5.34), roll(19, 22)};
        shrub(q, roll(.78, 1.57));
        if (i % 3 == 0) fern(q, roll(.91, 1.48));
    }
    for (int i = 0; i < 66; i++) {
        V3 q = {roll(-2, 1.77), roll(.46, 1.52), roll(27, 32)};
        shrub(q, roll(.48, 1.26));
    }
}
