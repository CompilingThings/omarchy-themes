// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Error. Looking forward along the flank of the ferry, past the idle press.
#include "ship.h"

namespace slip {
enum { ARMOUR = BILGE + 1, LIP, LINER, FURNACE };
static const V3 alarm = RED * RED * 1.15f + RED * .35f;
static V3 eye, aim;

// Paint and wear are continuous across triangles, including the triangles
// surrounding the cut. Inset the joint, brighten one lip and warp the other.
static bool material(const Prim &pr, const Hit &, V3 p, V3, float, Surf &s) {
    if (pr.mat == FURNACE) {
        float x = p.x - 1.85f;
        float y = p.y - .55f;
        float d = fminf(sq(x) + sq(y - 5.78f), sq(x) + sq(y + 2.31f));
        float k = fbm2(1.81f * x + y * .45f, 1.05f * y, 6);
        float haze = fbm2(.69f * x + y * .05f, 3.7f * y, 6);
        float core = expf(-.147f * d);
        s.emis = mix(RED, ORANGE, .22f + .78f * core) * (.44f + 1.42f * haze + 2.1f * core * k);
        s.emis += FOREGROUND * (core * core * (1.86f + 3.5f * haze));
        return true;
    }
    if (pr.mat == LINER || pr.mat == LIP) {
        float k = fbm2(p.x * 8.2f + 3 * p.z, p.y * 7, 5);
        float b = fbm2(p.x * 2.3f + p.z, p.y * 2.65f, 4);
        float t = sm(-.1f, 1.42f, p.z);
        s.emis = heat * (pr.mat == LIP ? .012f + .11f * sq(k) : (.15f + k * .35f + .78f * t) * (.33f + b));
        s.alb *= .11f + .49f * k;
        s.refl = .019f;
        return true;
    }
    if (pr.mat != ARMOUR)
        return false;
    float u = p.x, v = p.y;
    float a = v * .437f + .42f;
    int i = (int)floorf(a);
    float w = .096f + h1(i + 584) * .096f;
    float b = u * w + h1(i + 832) * 12;
    int j = (int)floorf(b);
    float tone = h2(j, i), key = h2(j + 500, i);
    float y = (fr(a) - .5f) / .437f, x = (fr(b) - .5f) / w;
    float dx = (.5f / w - fabsf(x)), dy = (.5f / .437f - fabsf(y));
    float seam = fminf(fminf(dx, dy), (dx + dy - .126f) * .71f);
    float dust = fbm2(.41f * u, .75f * v, 5);
    float wear = fbm2(u * 7.5f, v * 21.f, 4);
    float runs = fbm2(u * .48f, v * .32f, 4);
    float paint = fabsf(u + .37f * v - .73f);
    if ((paint > 7.3f && paint < 9.54f) || (paint > 6.44f && paint < 6.8f))
        s.alb = mix(s.alb, RED * .8f, sm(.18f, .4f, wear));
    if (key < .083f)
        s.alb *= .43f;
    float groove = .39f + .47f * tone + .22f * wear + .23f * dust;
    s.alb *= groove * (.56f + .45f * runs);
    s.rough = .31f + .18f * dust + .19f * key;
    s.refl = .11f;
    float slip = seam + (wear - .5f) * .025f;
    if (slip < .019f) {
        s.alb *= .028f;
        s.refl = .003f;
    } else if (slip < .055f) {
        float side = dx < dy ? x : y;
        s.alb *= side > 0 ? .23f : 1.71f;
        V3 n = dx < dy ? X : Y;
        s.n = norm(s.n + n * (side > 0 ? .32f : -.32f));
    } else {
        if (tone > .37f && seam < .142f && seam > .122f && x > -.57f)
            s.alb *= .34f;
        if (key > .5f && key < .78f && x < 0 && dx > .47f && dx < 2.16f && y < -.63f && y > -.78f) {
            float pitch = fr(9.21f * dx - 2.8f * y);
            s.alb = mix(s.alb, brass * .47f, sm(.23f, .39f, pitch));
        }
        if (tone < .13f && x > 0 && dx > .69f && dx < 1.63f && y > .41f && y < .93f) {
            float radius = sq(dx - 1.14f) + sq(y - .68f);
            if (radius < .06f) {
                s.alb *= radius < .03f ? .17f : .41f;
                if (radius > .03f)
                    s.n = norm(s.n + X * (dx - 1.14f) - Y * (y - .68f));
            }
        }
        float rivet = sq(dx - .207f) + sq(dy - .192f);
        if (rivet < sq(.074f)) {
            s.alb *= rivet > sq(.05f) ? .098f : .75f;
            s.n = norm(s.n + X * ((dx - .207f) * 7.f) + Y * ((dy - .192f) * 7.f));
        } else if (key < .31f && x > 0 && dx > .45f && dx < 1.35f && y < -.56f && y > -.83f) {
            s.alb *= fr(9 * dx + y * 1.8f) < .36f ? .51f : .03f;
        } else if (key > .68f && x < 0 && dx > .56f && dx < 1.8f && y < .73f && y > .61f) {
            s.alb *= fr(2 * dx) > .96f ? .7f : .27f;
        }
    }
    // Red light returned to the plating from the press, and the planet
    // reflected in the lower chine of each panel.
    float d = fminf(sq(u) + sq(v - 5.8f), sq(u) + sq(v + 2.31f));
    s.emis += s.alb * alarm * (.74f * expf(-.064f * d));
    s.emis += s.alb * aqua * (.18f * expf(-sq((v + 6.1f + .13f * u + 1.2f * dust) / 1.87f)));
    return true;
}

// For each corner of the punch, a corresponding corner on the uncut
// outer sheet. Several consecutive points may share the same corner.
struct Corner {
    float x, y, X, Y;
};
static void aperture(bool tail) {
    float lo = tail ? -10.9f : 1.39f, hi = tail ? 1.39f : 10.9f;
    float a = tail ? .48f : 8.8f, b = tail ? -5.02f : 2.4f;
    std::vector<Corner> pt = {{-2.55f, a, -6, hi}, {2.55f, a, 6, hi}, {3.45f, a - .91f, 6, hi}};
    if (tail) {
        pt.insert(pt.end(), {{3.45f, -4.15f, 6, -5},
                             {2.86f, -5.99f, 6, lo},
                             {-1.97f, -10.14f, -1.97f, lo},
                             {-4.14f, -9.13f, -6, lo},
                             {-.65f, b, -6, b - .81f}});
    } else {
        pt.insert(pt.end(), {{3.45f, b + .91f, 6, lo}, {2.55f, b, 6, lo}});
    }
    pt.insert(pt.end(), {{-2.55f, b, -6, tail ? b - .81f : lo},
                         {-3.45f, b + .91f, -6, tail ? b + .91f : lo},
                         {-3.45f, a - .91f, -6, hi}});
    int count = int(pt.size());
    auto edge = [&](int i) {
        Corner k = pt[(i + count) % count];
        return v3(k.x, k.y, 0);
    };
    auto outside = [&](int i) {
        Corner k = pt[i % count];
        return v3(k.X, k.Y, 0);
    };
    auto inset = [&](int k, float w, float z) {
        V3 p = edge(k);
        V3 a = norm(edge(k - 1) - p), b = norm(p - edge(k + 1));
        return p + cross(Z, a + b) * (w / (1.f + dot(a, b))) + Z * z;
    };
    for (int i = 0; i < count; ++i) {
        auto strip = [&](float w0, float z0, float w1, float z1) {
            quad(inset(i, w0, z0), inset(i + 1, w0, z0), inset(i + 1, w1, z1), inset(i, w1, z1));
        };
        plate(zinc, ARMOUR);
        // At the hook, one diagonal would run across the open part
        // of the punch. Keep both triangles clockwise.
        V3 a = outside(i), b = outside(i + 1), c = inset(i + 1, -.36f, 0), d = inset(i, -.36f, 0);
        if (cross(b - a, c - a).z > 0 || cross(c - a, d - a).z > 0)
            quad(b, c, d, a);
        else
            quad(a, b, c, d);
        plate(steel, LIP);
        strip(-.36f, 0, -.22f, -.09f);
        strip(-.22f, -.09f, -.12f, -.09f);
        plate(brass, LINER);
        strip(-.12f, -.09f, 0, .01f);
        strip(0, .01f, 0, .28f);
        strip(0, .28f, .08f, .32f);
        strip(.08f, .32f, .08f, .75f);
        strip(.08f, .75f, -.22f, 1.01f);
        strip(-.22f, 1.01f, -.22f, 2.46f);
        V3 u = norm(edge(i + 1) - edge(i)), v = cross(Z, u);
        int n = std::max(1, (int)(len(edge(i + 1) - edge(i)) / .49f));
        for (int j = 0; j < n; ++j) {
            float t = (j + .5f) / n;
            V3 p = mix(edge(i), edge(i + 1), t);
            plate(ink, LIP);
            cube(p + v * .08f + Z * .51f, {.052f, .028f, .18f}, u, v, Z);
            if (j % 3 == 0) {
                plate(steel, LIP);
                cube(p + v * .062f + Z * .18f, {.146f, .08f, .064f}, u, v, Z);
                line(p + v * .149f + Z * .18f - u * .083f, p + v * .149f + Z * .18f + u * .083f, .023f, hot * 2);
            }
            V3 bolt = mix(inset(i, -.17f, -.09f), inset(i + 1, -.17f, -.09f), t);
            plate(ink, LIP);
            cyl(bolt, bolt - Z * .017f, .034f);
        }
    }
}

static void breach() {
    aperture(false);
    aperture(true);
    plate(ink, FURNACE);
    box({1, 0, 2.52f}, {10, 14, .11f});
    for (float y : {5.67f, -2.21f}) {
        lamp({.32f, y, -.93f}, hot * 68, Z, -2, -2, .41f);
        lamp({.92f, y, 1.47f}, ORANGE * 29, -Z, -2, -2, .34f);
        // The unshielded bay. Mask the outer edge of the plasma chamber
        // with cooling fins and a pair of stepped contact rails.
        Rng rnd{hsh(y < 0 ? 1732 : 1410)};
        for (int j = 0; j < 13; ++j) {
            V3 p = {-1.94f, y - 2.84f + .46f * j, 1.82f};
            plate(brass, LINER);
            box(p, {.44f + rnd.f() * .21f, .122f, .18f});
            line(p - X * .2f - Y * .124f, p + X * .54f - Y * .124f, .032f, hot * (1.f + rnd.f() * 2.f));
        }
        for (int j = 0; j < 8; ++j) {
            V3 p = {2.94f, y - 2.6f + .71f * j, .71f};
            plate(brass, LINER);
            box(p, {.216f, .06f, .34f});
            line(p - X * .21f, p - X * .21f - Z * .33f, .025f, ORANGE);
        }
        for (int k = 0; k < 5; ++k) {
            float x0 = (k < 2 ? -3.36f : 3.14f) + rnd.f() * .16f;
            V3 origin = {x0, y + (rnd.f() - .5f) * 4, -.06f};
            V3 speed = norm(v3(1.21f * rnd.f() - .56f, rnd.f() - .43f, -.55f - rnd.f() * .69f));
            float span = 2.13f + rnd.f() * 6.87f;
            for (int j = 0; j < 37; ++j) {
                float t = sq(rnd.f());
                V3 d = norm(speed + v3(rnd.f() - .5f, rnd.f() - .5f, rnd.f() - .5f) * .61f);
                V3 q = origin + d * (span * t);
                float r = (.007f + sq(rnd.f()) * .032f);
                float power = powf(1.f - t, .56f) * (1.03f + sq(rnd.f()) * 6.7f);
                glow(mix(ORANGE, RED, t) * power + hot * 1.3f);
                rcone(q, q + d * (.021f + sq(rnd.f()) * .31f), r * .17f, r);
            }
        }
    }
    lamp({-1, -8, -.62f}, alarm * 27, Z, -2, -2, .25f);
}

// Ventilator banks and service galleries between the side and the angled
// plates. A stripe of bridge lights runs along the entire length of the ship.
static void gallery(float s) {
    Rng rng{hsh(s > 0 ? 135 : 86)};
    const V3 up = Y * s;
    auto pos = [&](float x, float y, float z) { return v3(x, y * s, z); };
    plate(steel * .39f);
    box(pos(12, 11.93f, 1.98f), {52, 1.04f, 1.13f});
    plate(zinc, ARMOUR);
    quad(pos(-40, 12.83f, 0), pos(64, 12.83f, 0), pos(64, 16.22f, 5.21f), pos(-40, 16.22f, 5.21f));
    plate(steel);
    box(pos(12, 10.62f, .57f), {52, .51f, .53f});
    for (float q : {10.92f, 12.81f}) {
        plate(ink);
        box(pos(12, q, .41f), {52, .085f, .64f});
        plate(zinc);
        cyl(pos(-40, q, -.21f), pos(64, q, -.21f), .082f);
    }
    for (int i = -13; i < 20; ++i) {
        float x = i * 3.14f;
        auto point = [&](float u, float v, float z) { return pos(x + u, v, z); };
        float tint = rng.f();
        for (int j = 0; j < 2; ++j) {
            float b = j == 0 ? 11.3f : 12.41f;
            plate((j == 0 ? brass : steel) * (.26f + .41f * tint));
            box(point(0, b, .62f), {1.49f, .29f, .43f});
            plate(ink);
            box(point(0, b, .18f), {1.39f, .16f, .06f});
            for (int k = 0; k < 11; ++k) {
                float u = k * .24f - 1.22f;
                if (rng.f() < .16f)
                    continue;
                glow((j == 0 && tint < .25f ? hot : aqua) * (.18f + 1.21f * sq(rng.f())));
                box(point(u, b, .103f), {.078f, .082f, .022f});
            }
        }
        plate(ink);
        box(point(-1.5f, 11.82f, .29f), {.086f, .86f, .46f});
        cyl(point(-1.54f, 11.78f, .18f), point(1.52f, 11.78f, .18f), .095f);
        for (int j = 0; j < 5; ++j) {
            float u = -.98f + j * .52f;
            plate(zinc * .58f);
            beam(point(u, 11.61f, .32f), point(u + .35f, 12.1f, .32f), .04f, .07f);
        }
        if (i % 7 != 0)
            line(point(-1.37f, 10.86f, -.28f), point(1.37f, 10.86f, -.28f), .047f,
                 (i % 7 == 1 ? hot : aqua) * (1.05f + 1.45f * tint));
        if ((i + 1) % 4 == 0 || i == 1) {
            plate(brass);
            box(point(0, 11.8f, .12f), {.59f, .97f, .61f});
            plate(ink);
            box(point(0, 11.8f, -.42f), {.39f, .86f, .12f});
            for (int k = 0; k < 7; ++k) {
                float y = 11.18f + k * .205f;
                plate(steel);
                box(point(0, y, -.52f), {.33f, .05f, .14f});
            }
            dotlamp(point(0, 12.34f, -.69f), .084f, alarm * 6);
            lamp(point(0, 12.34f, -1.31f), alarm * 13, up * -1, -2, -2, .18f);
        }
        float width = rng.f() * 1.23f + .23f, h = rng.f() * .87f + .57f;
        plate(steel);
        box(point(.21f, 15.74f, 5.08f), {width, h, 1.68f});
        for (int j = 0; j < 4; ++j) {
            float u = (rng.f() - .5f) * width * 2;
            float top = 15.16f + h + 1.15f * rng.f();
            plate(j % 3 == 0 ? brass : ink);
            box(point(u, top - .62f, 4.54f), {.23f, .67f, 1});
            if ((i == 3 || i == 4 || i == 13) && j == 1) {
                V3 p = point(u, top, 4);
                plate(zinc);
                cyl(p, p + up * 3, .056f);
                dotlamp(p + up * 3, .09f, heat * 4);
            }
        }
    }
    for (int i : {-8, -3, 1, 5, 7, 13, 18}) {
        float x = i * 3.14f;
        float scale = .39f + sq(rng.f()) * .83f;
        auto P = [&](float q, float y, float z) {
            return pos(x + q * scale, 15.64f + y * scale, 4.84f + z * scale);
        };
        plate(steel);
        box(P(0, .64f, 0), v3(2.41f, 1.85f, 2.01f) * scale);
        box(P(-.52f, 2.7f, 0), v3(1.1f, 1.23f, 1.3f) * scale);
        plate(ink);
        box(P(0, 2.42f, 0), v3(2.65f, .23f, 2.12f) * scale);
        plate(zinc);
        box(P(-.3f, 3.82f, 0), v3(1.36f, .18f, 1.4f) * scale);
        for (int j = 0; j < 14; ++j) {
            float q = -2.43f + j * .369f;
            if (rng.f() > .74f)
                continue;
            glow((rng.f() > .4f ? aqua : ORANGE) * (.31f + rng.f()));
            box(P(q, 2.41f, -2.13f), v3(.127f, .076f, .08f) * scale);
        }
        for (int j = 0; j < 4; ++j) {
            float q = -.89f + j * .38f;
            V3 p = P(q, 3.71f, .24f), t = P(q, 4.41f + 2.04f * rng.f(), .24f);
            plate(ink);
            cyl(p, t, .048f * scale);
            cyl(p, mix(p, t, .36f), .11f * scale);
            if (j == 1 || j == 3)
                dotlamp(t, .066f * scale, j == 1 ? alarm * 4 : aqua);
        }
        for (float t : {-1.f, 1.f}) {
            plate(steel);
            beam(P(t * 2.48f, 1.82f, -1.64f), P(t * 1.06f, 3.34f, -1.34f), .24f * scale, .18f * scale);
        }
    }
    plate(ink);
    box(pos(12, 14.4f, 11.27f), {52, 1.69f, 6.72f});
}
static void flank() {
    breach();
    for (float s : {-1.f, 1.f}) {
        plate(zinc, ARMOUR);
        quad({s * 6, 10.9f, 0}, {s * 64, 10.9f, 0}, {s * 64, -10.9f, 0}, {s * 6, -10.9f, 0});
        gallery(s);
    }
    for (int i : {-3, -2, -1, 1, 2, 3, 4, 5}) {
        float x = i * 12.f + 2 + (i == -2 ? -1.04f : i == -1 ? .79f : i == 1 ? 2.8f : 0.f);
        float m = i < 0 ? 1.f : -1.f;
        V3 u = norm(Y + X * (.135f * m)), v = norm(X - Y * (.135f * m));
        auto P = [&](float q, float y, float z) { return X * x + u * y + v * q + Z * z; };
        plate(ink);
        cube(P(0, 0, -.03f), {1.28f, 10.83f, .31f}, v, u, Z);
        for (int j = -4; j <= 4; ++j) {
            float y = 2.36f * j;
            plate(j % 3 == 1 ? brass : zinc * .76f);
            cube(P(0, y, -.36f), {.96f, 1.06f, .19f}, v, u, Z);
            plate(ink);
            cube(P(.18f, y, -.54f), {.59f, .84f, .021f}, v, u, Z);
            if (h2(i, j) < .35f) {
                for (int k = 0; k < 5; ++k) {
                    float l = -.26f + .22f * k;
                    plate(k % 2 ? steel : ink);
                    cyl(P(l, y - .79f, -.59f), P(l, y + .79f, -.59f), .086f);
                    if (k % 2)
                        line(P(l, y - .55f, -.67f), P(l, y + .41f, -.67f), .034f, aqua * .73f);
                }
            } else
                for (int k = 0; k < 9; ++k) {
                    float h = y - .72f + k * .18f;
                    plate(steel);
                    cube(P(.18f, h, -.57f), {.57f, .047f, .061f}, v, u, Z);
                }
            if ((j + 7 + i) % 5 == 1 && (j > 1 || i != -1) && (j < 0 || i != -2)) {
                line(P(-.65f, y - .72f, -.56f), P(-.65f, y + .72f, -.56f), .072f, alarm * 2.16f);
                lamp(P(-.92f, y, -1.57f), alarm * 42, Z, -2, -2, .22f);
            }
            for (float t : {-1.f, 1.f}) {
                plate(steel);
                cube(P(t * 1.12f, y, -.39f), {.11f, .12f, .18f}, v, u, Z);
                cyl(P(t * 1.14f, y - 1.17f, -.39f), P(t * 1.14f, y + 1.17f, -.39f), .084f);
                plate(ink);
                cyl(P(t * 1.13f, y, -.5f), P(t * 1.13f, y, -.61f), .057f);
            }
        }
    }
}

// Looking through the cone from the searchlight, the effective path in
// illuminated dust grows with distance from the projector.
static V3 scatter(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    V3 c = ionLight(o, d, dist);
    V3 p = eye - o, a = aim - eye;
    V3 u = p - d * dot(p, d), v = a - d * dot(a, d);
    float t = sat(-dot(u, v) / fmaxf(.0001f, dot(v, v)));
    V3 q = u + v * t;
    float z = dot(p + a * t, d), core = sq(.113f + 2.14f * t);
    float r = dot(q, q) / core;
    float vis = sm(z - 1, z + 1, dist);
    c += aqua * (vis * (1 - t * .47f) * (.42f * expf(-r * 1.21f) + .031f * expf(-r * .35f)) / (.21f + t));
    float plane = -o.z / fmaxf(.01f, d.z);
    V3 wall = o + d * plane;
    float reveal = sm(plane - 28, plane, dist);
    for (float y : {5.7f, -2.31f}) {
        float x = wall.x, y0 = wall.y - y;
        float b = y0 - (y > 0 ? .15f : -.042f) * x;
        float h = 2.67f + .081f * x;
        float f = sm(0.f, 4.f, x) * expf(-.096f * x) * sm(31.f, 17.f, x);
        float s = b / fmaxf(1, h);
        if (f > 0 && fabsf(s) < 3) {
            float shafts = n2(s * 6, y) * .97f + n2(s * 17, y + 1) * .56f + n2(s * 47, y + 2) * .21f;
            c += hot * (reveal * f * (1.18f * expf(-sq(s * 1.31f)) * (.16f + shafts) + .13f * expf(-sq(s * .65f))));
        }
    }
    for (auto fl : arcs) {
        V3 r = fl.p - o;
        float z0 = dot(r, d);
        V3 delta = r - d * z0;
        float power = fl.brightness * sm(z0 - 1, z0 - .12f, dist);
        float radius = dot(delta, delta), spike = sq(dot(delta, cam.up) * 17) + sq(dot(delta, cam.right) * .2f);
        c += alarm * (power * (.94f / sq(1 + radius * .43f) + 2.14f / (1 + 14 * radius)));
        c += hot * (power * (.62f / sq(1 + spike)));
    }
    return c;
}

// Index marks, grease nipples and the ring of bolts on a hydraulic joint.
static void swivel(V3 p, V3 n, float w) {
    knuckle(p, n, w);
    V3 u = norm(cross(n, Y)), v = cross(n, u);
    V3 a = p - n * (2.3f * w);
    for (int j = 0; j < 32; ++j) {
        float t = j * PI / 16;
        V3 r = u * cosf(t) + v * sinf(t), d = cross(n, r);
        V3 q = a + r * (w * .94f);
        plate(ink);
        cyl(q, q - n * (w * .096f), w * .079f);
        plate(zinc);
        cyl(q - n * (w * .096f), q - n * (w * .131f), w * .064f);
        plate(j % 5 ? steel : brass);
        cube(p + r * (w * 1.49f) - n * w, v3(.126f, .045f, .91f) * w, d, r, n);
        if (j % 4) {
            q = a + r * (w * .67f) - n * (w * .28f);
            line(q - d * (.036f * w), q + d * (.036f * w), .016f * w, j % 2 ? hot * 2 : aqua);
        }
        if (j % 4 == 0) {
            plate(ink);
            cube(a + r * (1.21f * w) + n * (w * .155f), v3(.17f, .086f, .25f) * w, d, r, n);
        }
    }
    V3 q = p - n * (w * 2.56f);
    plate(brass);
    cyl(q, q - n * (w * .09f), w * .28f);
    glow(alarm * 3.4f);
    cyl(q - n * (w * .09f), q - n * (w * .128f), w * .197f);
    dotlamp(q - n * (w * .13f), w * .16f, alarm * 4);
    arcs.push_back({q - n * (w * .32f), .18f * w});
    lamp(q - n * (w * .48f), alarm * (4 * w), n, -2, -2, .11f);
}
static void hydraulics(V3 a, V3 b, V3 n, float w) {
    ram(a, b, n, w);
    V3 u = norm(b - a), v = norm(cross(n, u));
    for (float s : {-1.f, 1.f}) {
        V3 d = (v * (1.16f * s) - n * .45f) * w;
        V3 p = a + d, q = b + d;
        plate(zinc);
        cyl(p, q, .14f * w);
        plate(steel);
        cyl(p, mix(p, q, .58f), .265f * w);
        for (int j = 0; j < 4; ++j) {
            float f = .45f + j * .036f;
            plate(j % 3 ? ink : brass);
            cyl(mix(p, q, f), mix(p, q, f + .021f), .319f * w);
        }
        plate(brass);
        cyl(mix(p, q, .84f), mix(p, q, .93f), .226f * w);
        for (float t : {.28f, .78f}) {
            V3 r = mix(p, q, t);
            plate(ink);
            cyl(r, r - v * (s * .8f * w), .233f * w);
        }
        V3 f = n * w;
        cable(p - f * .42f, q - f * .43f, (v * (s * 2.15f) - Y * 1.83f) * w, .067f * w, ink);
        cable(p - f * .61f, q - f * .61f, (v * (s * 1.85f) - Y * 2.73f) * w, .039f * w, zinc);
    }
}
// The press is stopped with its jaws still open. The smaller tool on the
// far side has an interrupted torch and the remains of its wire feed.
static void head(V3 p, V3 target, float w, bool pliers) {
    V3 u = norm(target - p), v = norm(cross(cam.fwd, u)), n = cross(u, v);
    auto P = [&](float a, float b = 0, float z = 0) { return p + (u * a + v * b + n * z) * w; };
    plate(steel);
    cyl(p, P(2.4f), w * .59f);
    for (int j = 0; j < 7; ++j) {
        float a = 1.01f + j * .19f;
        plate(j % 3 ? ink : zinc);
        cyl(P(a), P(a + .104f), w * .72f);
    }
    plate(brass);
    cyl(P(2.32f), P(2.63f), w * .76f);
    for (int j = 0; j < 12; ++j) {
        V3 r = v * cosf(j * PI / 6) + n * sinf(j * PI / 6);
        plate(steel);
        cyl(P(2.36f) + r * w * .67f, P(2.72f) + r * w * .67f, w * .055f);
    }
    if (pliers) {
        for (float s : {-1.f, 1.f}) {
            V3 a = P(2.5f, .48f * s), b = P(3.36f, 1.11f * s), c = P(4.82f, .94f * s), e = P(5.21f, .43f * s);
            plate(zinc);
            beam(a, b, .24f * w, .28f * w);
            plate(ink);
            beam(b, c, .18f * w, .23f * w);
            plate(brass);
            beam(c, e, .14f * w, .24f * w);
            plate(frost);
            beam(c - n * .17f, e - n * .17f, .093f * w, .12f * w);
            for (V3 h : {a, b, c}) {
                plate(steel);
                cyl(h - n * .31f * w, h + n * .31f * w, .29f * w);
                plate(brass);
                cyl(h - n * .34f * w, h + n * .34f * w, .18f * w);
                dotlamp(h - n * .344f * w, .051f * w, hot * 3);
            }
            for (int j = 0; j < 6; ++j) {
                plate(steel);
                cube(mix(b, c, .18f + j * .12f), v3(.042f, .23f, .27f) * w, u, v, n);
            }
            cable(P(1.31f, .73f * s), c, (v * (s * 1.53f) - Y * .49f) * w, .048f * w, ink);
            line(b + v * (s * .21f * w), c + v * (s * .21f * w), w * .026f, aqua * 1.73f);
        }
    } else {
        plate(ink);
        cyl(P(2.4f), P(3.3f), w * .51f);
        plate(zinc);
        cyl(P(3.3f), P(3.92f), w * .35f);
        for (int j = 0; j < 5; ++j) {
            float t = j * .16f + 2.57f;
            plate(steel);
            cyl(P(t), P(t + .09f), w * .63f);
        }
        plate(ink);
        cyl(P(3.8f), P(4.72f), w * .18f);
        dotlamp(P(4.72f), w * .142f, hot * 4);
        for (float s : {-1.f, 1.f}) {
            V3 tip = P(4.57f, s * .41f);
            plate(brass);
            cyl(P(2.31f, s * .72f), P(3.44f, s * .72f), w * .14f);
            plate(steel);
            cyl(P(3.31f, s * .72f), tip, w * .063f);
            dotlamp(tip, w * .052f, aqua * 2);
            cable(P(2.6f, s * .72f), P(-2.1f, .94f * s), v * (s * 4.72f * w) - Y * .76f, .04f * w, ink);
        }
    }
}
static void machines() {
    V3 a = pixel(-.086f, .72f, 18), b = pixel(.135f, .306f, 20), c = pixel(.25f, .401f, 26);
    V3 n = norm(cam.fwd + cam.right * .066f);
    hydraulics(a, b, n, 1.29f);
    hydraulics(b, c, n, .86f);
    swivel(b, n, 1.21f);
    swivel(c, n, .72f);
    head(c, pixel(.353f, .28f, 28), .91f, true);
    cable(a, c, cam.right * (-4) - Y * 8, .116f, ink);
    cable(a, c, cam.right * (-4) - Y * 6.8f, .081f, ink);
    V3 p = pixel(1.07f, .54f, 24), q = pixel(.894f, .738f, 27), r = pixel(.813f, .648f, 35);
    n = norm(cam.fwd - cam.right * .021f + cam.up * .026f);
    hydraulics(p, q, n, 1.22f);
    hydraulics(q, r, n, .97f);
    swivel(q, n, 1.23f);
    swivel(r, n, .74f);
    head(r, pixel(.738f, .555f, 39), 1.07f, false);
    for (int i = 0; i < 4; ++i)
        cable(q, r + cam.fwd * (i * .27f), -Y * (8.61f + i * .51f) + cam.right * (3.f + i * .43f), .064f, ink);
    lamp(pixel(.334f, .14f, 27), alarm * 63, cam.fwd, -2, -2, .66f);
    lamp(pixel(.34f, .43f, 25), aqua * 14, cam.fwd, -2, -2, .23f);
    lamp(pixel(.17f, .2f, 16), alarm * 41, cam.fwd, -2, -2, .45f);
    lamp(pixel(.876f, .861f, 25), aqua * 21, cam.fwd, -2, -2, .22f);
}
static void repair() {
    V3 p = pixel(.379f, .646f, 27);
    float k = 1.41f;
    tug(.379f, .646f, 27, k, .32f, -.51f, 7);
    eye = p + (cam.right * .94f + cam.up * .57f - cam.fwd * .39f) * k;
    aim = {-4.52f, -1.38f, 0};
    const V3 u = norm(cam.right * cosf(.32f) + cam.up * sinf(.32f) - cam.fwd * .26f);
    const V3 y = cam.right * (-sinf(.32f)) + cam.up * cosf(.32f);
    const V3 v = y * cosf(-.51f) + cross(u, y) * sinf(-.51f), n = cross(u, v);
    auto P = [&](float x, float h, float z) { return p + (u * x + v * h + n * z) * k; };
    for (float s : {-1.f, 1.f}) {
        for (int j = 0; j < 6; ++j) {
            V3 q = P(-.71f + .14f * j, .15f, s * .84f);
            plate(j % 3 ? steel : ink);
            cube(q, v3(.034f, .14f, .046f) * k, u, v, n);
            if (j == 2 || j == 3)
                line(q + n * (s * .06f) - v * .1f, q + n * (s * .06f) + v * .1f, .013f, hot * 2);
        }
        plate(zinc);
        cyl(P(-.18f, .2f, s * .63f), P(-.53f, .39f, s * .63f), .065f);
        box(P(-.51f, .38f, s * .63f), {.13f, .076f, .073f});
        cyl(P(-.56f, .38f, s * .63f), P(-.81f, .64f, s * .63f), .031f);
        dotlamp(P(-.81f, .64f, s * .63f), .038f, s < 0 ? heat * 4 : aqua * 2);
        plate(ink);
        cyl(P(-.88f, 0, s * .63f), P(-.93f, 0, s * .63f), .25f * k);
        cable(P(.61f, .08f, s * .62f), P(.24f, -.14f, s * .63f), -v * .61f, .025f, brass);
    }
    plate(steel);
    V3 d = norm(aim - eye);
    cyl(P(.52f, .16f, -.16f), eye - d * .19f, .19f);
    cyl(eye - d * .53f, eye - d * .1f, .21f);
    plate(brass);
    cyl(eye - d * .18f, eye - d * .02f, .24f);
    lamp(aim - Z * .91f, aqua * 5.3f, Z, -2, -2, .25f);
    dotlamp(eye + d * .084f, .246f, aqua * 14);
    lamp(eye - cam.fwd * .41f + cam.up * .27f, aqua * 1.25f);
    lamp(eye + d * .52f, aqua * 1270, d, .988f, .999f, .085f);
    lamp(p - cam.fwd * 2.3f + cam.up * .96f, aqua * 8);
}

} // namespace slip

static V3 sky(V3 d) {
    float z = dot(d, cam.fwd);
    if (z < .5f)
        return LIGHTER_BACKGROUND;
    V3 q = d * (cam.focal / z);
    float x = .5f + .5625f * dot(q, cam.right), y = .5f - dot(q, cam.up);
    return observatory::deepSky(x * 1.78f + .24f, y) * 1.2f;
}

static void build_scene() {
    set_camera({-26, -6, -34}, {-8, 0, 0}, 44);
    float roll = -.14f;
    cam.right = cam.right * cosf(roll) - cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    AMB_SKY = CYAN * .28f;
    AMB_GND = GREEN * .17f + BACKGROUND * .69f;
    SUN_ON = true;
    SUN_DIR = norm({.83f, .54f, -.086f});
    SUN_COL = aqua * 1.92f;
    FOG_S = .00033f;
    FOG_AMB = BACKGROUND;
    FOG_H = 12;
    VOL_LAMP_MIN = 77.f;
    AO_DIST = 2.8f;
    TOP_CALM = .53f;
    FIREFLY = 16;
    BLOOM = .72f;
    VIGN = .49f;
    LIGHT_CUT = .148f;
    detail = slip::material;
    EMIT = slip::scatter;
    slip::flank();
    slip::machines();
    slip::repair();
}
