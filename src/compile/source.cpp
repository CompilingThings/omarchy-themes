// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Source. A retrieval flight through the records below the yard.
#include "ship.h"
#include "source_letters.h"

namespace vault {
constexpr int PAGE = BILGE + 1, PLATE = PAGE + 1, VISOR = PLATE + 1;
struct Sheet {
    V3 centre, u, v, n;
    float w, h, size;
    int row;
    float power;
    V3 point(float a, float b, float c = 0) const { return centre + u * a + v * b + n * c; }
};
static std::vector<Sheet> walls;
static V3 phosphor = mix(GREEN * 4, CYAN, .36f);
static void lettering(const Sheet &wall, V3 p, float dist, Surf &s) {
    float x = dot(p - wall.centre, wall.u) / wall.size + 9;
    float y = -dot(p - wall.centre, wall.v) / (1.53f * wall.size) + wall.row;
    int j = int(floorf(y)), i = int(floorf(x));
    float energised = .36f + .69f * sq(h1(j + 127));
    if (j == 3 || j == 8 || j == 12)
        energised = 1.25f;
    float edge = fminf(x, 18 - x);
    float depth = sm(68, 178, dist);
    float scan = sm(.09f, .18f, fr(y)) * sm(.98f, .84f, fr(y));
    s.alb = DARKER_BACKGROUND * .21f;
    s.emis = mix(BACKGROUND, LIGHTER_BACKGROUND, .17f * scan + .43f * depth) * (.78f + .19f * n2(x, y));
    s.emis += phosphor * (.026f * scan * energised * (.07f + sq(n2(x * .23f, y * .1f))));
    s.emis += aqua * (.038f * expf(-fabsf(edge) * 5) + .007f * sm(.98f, .995f, fr(y)));
    int count = (int)type::listing.size();
    auto &l = type::listing[(j % count + count) % count];
    if (i < 0 || i >= int(l.size()) || l[i] == ' ')
        return;
    char g = l[i];
    bool key = g >= 'A' && g <= 'Z', number = g >= '0' && g <= '9';
    V3 col = key ? heat : number ? FOREGROUND : mix(phosphor, aqua, h1(j) * .6f);
    float value = type::sample(key ? g - 'A' + 'a' : g, fr(x), fr(y), .055f + 1.16f * depth);
    float burn = 1 + .22f * sinf(p.y * 12) * sm(106, 62, dist);
    s.emis += col * (value * burn * wall.power * energised * (1 - .71f * depth));
}
static void wingWall(float x0, float y0, float d0, float x1, float d1, float height, int row, float power) {
    // Two very deep rebates protect the glass at each end of a panel.
    int k = int(walls.size());
    Rng r{hsh(k + 3842)};
    V3 v = norm({-.24f, 1, 0}), a = pixel(x0, y0, d0), b = pixel(x1, y0, d1);
    V3 u = norm(b - a - v * dot(v, b - a)), n = norm(cross(v, u));
    float w = dot(u, b - a) * .5f, h = height * .5f, t = w / (k == 0 ? 10.86f : k == 4 ? 10.f : 9.f);
    V3 o = a + u * w;
    Sheet panel{o, u, v, n, w, h, t, row, power};
    walls.push_back(panel);
    auto P = [&](float x, float y, float z = 0) { return panel.point(x, y, z); };
    auto B = [&](float x, float y, float z, float l, float f, float m, V3 c) {
        plate(c);
        cube(P(x, y, z), {l, f, m}, u, v, n);
    };
    B(0, 0, -8, w + 1.4f, h, 7.8f, steel * .49f);
    pen(PAGE, {}, 0, .9f);
    penPar = float(k);
    cube(P(0, 0, -.15f), {w, h, .15f}, u, v, n);
    for (int side : {-1, 1}) {
        float e = side * w;
        B(e, 0, 0, 1.4f, h, 1.32f, ink);
        B(e + .24f, 0, .8f, .53f, h, 1.31f, steel);
        line(P(e - .95f * side, -h, 1.46f), P(e - .95f * side, h, 1.46f), .062f, phosphor * .96f);
        line(P(e - .72f * side, -h, 1.46f), P(e - .72f * side, h, 1.46f), .021f, aqua * 1.8f);
        plate(zinc * .57f);
        cyl(P(e + .84f * side, -h, 1.7f), P(e + .84f * side, h, 1.7f), .25f);
        for (float y = -h; y < h; y += 5.1f) {
            float pad = .35f + 1.1f * r.f();
            B(e, y, 2.21f, 1.28f, pad, .42f, r.f() > .35f ? steel : brass * .56f);
            B(e, y, 2.62f, .84f, pad * .9f, .29f, ink);
            for (int i = 0; i < 3; i++) {
                float b = y + (i - 1) * pad * .52f;
                B(e, b, 2.95f, .67f, .07f, .13f, steel);
                line(P(e - .52f, b, 3.09f), P(e + (r.f() - .5f) * .98f, b, 3.09f), .055f,
                     r.f() > .62f ? hot * 1.64f : aqua * .7f);
            }
            if (r.f() < .39f) {
                float f = e + side * 1.5f;
                B(f, y, 1.22f, .75f, 2.1f, 1.44f, steel * .66f);
                line(P(f, y - .92f, 2.73f), P(f, y + 1.74f, 2.73f), .12f, RED * .81f);
            }
        }
        for (int i = 0; i < 4; i++) {
            float f = side * (w + 1.64f);
            plate(i % 2 ? zinc * .43f : steel * .56f);
            cyl(P(f, -h, -3 * i), P(f, h, -3 * i), .58f);
        }
    }
    for (float y : {-h, h}) {
        B(0, y, -.4f, w + 1.4f, 1.5f, 2.3f, steel * .6f);
        for (int i = 0; i < 23; i++) {
            float x = w * (i / 11.f - 1);
            float d = .39f + r.f() * 2.f;
            B(x, y, 2, w * .019f, d, .5f, steel);
            if (i % 3)
                dotlamp(P(x, y, 2.54f), .21f, hot * 2);
            if (y > 0 && i % 5 == 0) {
                V3 tip = P(x, h + 1, -3);
                plate(steel);
                cyl(tip, tip + v * (9 + d), .21f);
                cyl(tip, tip + v * (3 + d), .53f);
                dotlamp(tip + v * (9 + d), .27f, heat * 4);
            }
        }
    }
}

// Seen through the lane between stacks. The projectors are the same dies
// used for plating, with their axis now pointing almost away from the viewer.
static V3 focus;
static void foundry() {
    focus = pixel(.601f, .21f, 411);
    V3 x = norm({1.09f, .29f, .48f}), z = norm(cross(x, Y)), y = cross(z, x);
    auto turn = [=](V3 p) { return x * p.x + y * p.y + z * p.z; };
    int start = int(prims.size());
    int first = int(lights.size());
    die(1, 41, 1.1f, 44);
    die(30, 35, .76f, 40);
    for (int i = start; i < int(prims.size()); i++) {
        auto &p = prims[i];
        p.c = focus + turn(p.c);
        p.U = turn(p.U);
        p.Vv = turn(p.Vv);
        p.Wv = turn(p.Wv);
        p.emis *= 1.7f;
    }
    lights.resize(first);
    dotlamp(focus, 3, FOREGROUND * 14);
}
static void canyon() {
    wingWall(.007f, .587f, 48, .327f, 110, 158, 8, 1.12f);
    wingWall(.343f, .714f, 117, .437f, 169, 237, 51, 1.21f);
    wingWall(.442f, .66f, 181, .508f, 244, 262, 98, 1.0f);
    wingWall(.51f, .592f, 254, .55f, 313, 287, 142, 1.26f);
    wingWall(.829f, .526f, 113, 1.027f, 46, 260, 24, .96f);
    wingWall(.777f, .50f, 176, .837f, 119, 242, 77, 1.12f);
    wingWall(.732f, .484f, 242, .78f, 184, 217, 120, 1.42f);
    wingWall(.723f, .54f, 338, .754f, 260, 203, 139, 1.f);
}
#include "source_collector.h"
#include "source_vault.h"
static bool material(const Prim &pr, const Hit &, V3 p, V3, float dist, Surf &s) {
    if (pr.mat == PAGE) {
        lettering(walls[int(pr.par)], p, dist, s);
        return true;
    }
    return laminate(pr, p, norm(p), s);
}
static V3 air(V3 o, V3 d, float t, float &tr) {
    float x = d.x * cam.focal / d.z, y = d.y * cam.focal / d.z;
    V3 q = focus - d * dot(d, focus);
    float l = dot(q, q);
    float deep = sm(50, 290, t);
    tr = 1 - .38f * deep;
    V3 c = mix(BACKGROUND * .53f, GREEN * .19f, sm(-.23f, .52f, y)) * (.38f + expf(-sq((x - .22f) * 2.3f))) * deep;
    c += GREEN * (deep * sm(140, 350, t) * (.032f + .085f * sq(n2(x * 17, y * 8))));
    c += hot * ((.26f / (1 + l * .0017f) + 1.9f / (1 + l * .03f)) * sm(288, 405, t));
    for (auto &f : flashes) {
        V3 w = f.p - o;
        float z = dot(w, d);
        V3 q = (w - d * z) / f.width;
        float a = dot(q, q);
        float flare = sq(q.x * .19f) + sq(q.y * 8);
        c += f.hue * ((.91f / (1 + a * 5) + .39f / sq(1 + a * .3f) + .25f / sq(1 + flare)) *
                      sm(z - f.width * 5, z - f.width, t));
    }
    return c;
}
} // namespace vault
static V3 sky(V3 d) { return observatory::deepSky(.5f + d.x / d.z, .44f - d.y / d.z); }
static void build_scene() {
    using namespace vault;
    set_camera({}, Z, 59);
    AMB_SKY = CYAN * .21f;
    AMB_GND = GREEN * .13f + BACKGROUND * .49f;
    SUN_ON = true;
    SUN_DIR = norm({.25f, .91f, .35f});
    SUN_COL = mix(FOREGROUND, LIGHT_FOREGROUND, .8f) * 5.1f;
    FOG_S = 0;
    AO_DIST = 2;
    TOP_CALM = .72f;
    FIREFLY = 17;
    BLOOM = .91f;
    VIGN = .37f;
    LIGHT_CUT = .12f;
    detail = material;
    EMIT = air;
    type::prepare();
    canyon();
    foundry();
    assemble();
    galleries();
    lift(walls[0], 1, 31);
    lift(walls[0], -1, -14);
    lift(walls[4], -1, -29);
    lift(walls[4], 1, 13);
    gather();
}
