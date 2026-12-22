// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Recover — the break is still legible in the rebuilt memory.
static constexpr float BLOOM_PROFILE[] = {.017f, .031f, .063f, .092f, .117f, .153f, .169f, .123f, .106f};
#include "fault/common.h"
#include "fault/night.h"

static const V3 dawn = mix(BRIGHT_CYAN, flame, .37f);
static const V3 honey = mix(BRIGHT_GREEN, ACCENT, .49f);
static const V3 copper = mix(ORANGE, ACCENT, .45f);
static const V3 cloud = mix(BRIGHT_CYAN, silver, .48f);
static const Axes grid = {norm({1, 0, .43f}), Y, norm({-.43f, 0, 1})};
static float bell(float x) { return expf(-x * x); }

struct Point {
    float x, y, r;
};
static V3 ground(float x, float y) {
    V3 d = cam.fwd * cam.focal + cam.right * ((x - 480) / 540) + cam.up * ((270 - y) / 540);
    return cam.pos - d * (cam.pos.y / d.y);
}

// A network of filled fractures on the plane of the wafer. Split at
// several scales, then bucket segments on the surface for fast lookup.
struct Fillet {
    V3 a, v;
    float inv, r, dr;
};
static constexpr int columns = 162, rows = 148;
static constexpr float step = 3.5f;
static std::vector<Fillet> lines[rows][columns];
static int band(float z) { return std::clamp(int(z / step), 0, rows - 1); }
static int slot(float x) { return std::clamp(int(x / step + columns * .5f), 0, columns - 1); }
static void split(V3 a, V3 b, float ra, float rb, Rng &rng, int level = 0) {
    V3 v = b - a;
    float l = len(v);
    if (l > .68f && level < 9) {
        float f = .34f + .31f * rng.f();
        float bend = .19f - .012f * level;
        V3 m = mix(a, b, f) + cross(Y, v) * ((rng.f() * 2 - 1) * bend);
        float r = mixf(ra, rb, f) * (.74f + .5f * rng.f());
        split(a, m, ra, r, rng, level + 1);
        split(m, b, r, rb, rng, level + 1);
        if (l > 4.2f && rng.f() < .24f && r > .109f) {
            float sign = rng.f() > .5f ? 1 : -1;
            V3 tip = m + v * (.14f + .32f * rng.f()) + cross(Y, v) * (sign * (.31f + .33f * rng.f()));
            split(m, tip, r * .36f, .004f, rng, level + 2);
        }
        return;
    }
    if (l < .0001f)
        return;
    float pad = 1.12f + 2.87f * fmaxf(ra, rb);
    for (int i = band(fminf(a.z, b.z) - pad); i <= band(fmaxf(a.z, b.z) + pad); i++)
        for (int j = slot(fminf(a.x, b.x) - pad); j <= slot(fmaxf(a.x, b.x) + pad); j++)
            lines[i][j].push_back({a, v, 1.f / (l * l), ra, rb - ra});
}
static void mend() {
    Rng rng{824051};
    auto seam = [&](std::initializer_list<Point> path) {
        auto a = path.begin();
        for (auto b = a + 1; b != path.end(); a = b++) {
            split(ground(a->x, a->y), ground(b->x, b->y), a->r, b->r, rng);
        }
    };
    seam({{59, 567, 1.14f},
          {195, 456, .88f},
          {341, 417, 1.17f},
          {390, 351, .68f},
          {527, 317, .84f},
          {588, 263, 1.12f},
          {529, 220, .58f},
          {622, 186, .73f},
          {651, 137, 1.06f},
          {754, 99, .68f},
          {740, 53, .48f},
          {818, -12, .37f}});
    seam({{341, 417, .58f},
          {319, 326, .38f},
          {208, 265, .51f},
          {210, 224, .32f},
          {123, 182, .23f},
          {42, 180, .28f},
          {-35, 111, .1f}});
    seam({{319, 326, .21f}, {236, 336, .14f}, {172, 301, .17f}, {60, 338, .01f}});
    seam({{208, 265, .22f}, {265, 202, .21f}, {226, 138, .08f}, {317, 67, .02f}});
    seam({{195, 456, .4f}, {90, 439, .29f}, {22, 462, .26f}, {-24, 453, .13f}});
    seam({{390, 351, .46f}, {497, 414, .33f}, {462, 478, .45f}, {543, 574, .14f}});
    seam({{497, 414, .18f}, {529, 445, .14f}, {656, 442, .04f}});
    seam({{588, 263, .53f}, {701, 279, .75f}, {771, 356, .41f}, {886, 378, .5f}, {999, 463, .32f}});
    seam({{771, 356, .26f}, {744, 407, .34f}, {782, 524, .006f}});
    seam({{701, 279, .29f}, {750, 218, .28f}, {843, 181, .24f}, {944, 87, .02f}});
    seam({{529, 220, .39f}, {448, 209, .52f}, {369, 141, .31f}, {461, 50, .02f}});
    seam({{369, 141, .16f}, {260, 123, .14f}, {106, 72, .01f}});
    seam({{651, 137, .41f}, {546, 98, .27f}, {560, 32, .11f}, {537, -18, .07f}});
}

struct Gold {
    float d, width;
};
static Gold findGold(V3 p) {
    p.y = 0;
    Gold g{10, 0};
    for (const Fillet &f : lines[band(p.z)][slot(p.x)]) {
        V3 w = p - f.a;
        float u = sat(dot(f.v, w) * f.inv);
        float r = f.r + f.dr * u;
        V3 v = w - f.v * u;
        float d2 = dot(v, v);
        if (d2 > sq(g.d + r))
            continue;
        float d = sqrtf(d2) - r;
        if (d < g.d)
            g = {d, r};
    }
    return g;
}

static V3 sky(V3 d) { return dawn * .53f; }
static V3 veil(V3 o, V3 d, float t, float &tr) {
    float x = d.x / d.z;
    float east = bell((x - .47f) / .45f);
    float high = sm(84, 289, t);
    float shade = sm(352, 212, t);
    V3 q = o + d * (32.f / fmaxf(.08f, -d.y));
    float u = q.x * .034f, v = q.z * .062f;
    float curl = nightCloud(u, v, 5);
    float bank = nightCloud(2 * u + 2 * curl, 2 * v + curl, 6);
    float mist = nightCloud(3 * u - 2 * bank, 3 * v + 2 * curl + bank, 6);
    float fluff = sm(.065f, .84f, 1.65f * curl + bank + .67f * mist);
    float f = .013f + high * (.31f + .11f * east + .15f * mist);
    f += fluff * sm(79, 225, t) * .39f;
    tr = expf(-f * 1.8f);
    V3 tint = mix(silver * .116f, copper * .34f, east * .88f);
    float arc = bell((x - .48f) * 8.52f) * bell((t - 240.f) / 46.f);
    tint += dawn * (east * high * (.19f + .28f * east) * shade + arc * .85f);
    tint += cloud * (.069f * high * (1 - east) * sm(.21f, .68f, bank + .41f * mist));
    return tint * (1 - tr) + mix(ice, dawn, east) * (fluff * (.018f + .27f * high));
}

// The solder has a burnt rim, a gold body and a narrow raised lip which
// picks up the new sun. Thin tributaries cool to a quieter copper.
static void inlay(V3 p, Gold g, Surf &s) {
    if (g.d > g.width * 2 + .27f)
        return;
    float a = nightCloud(p.x * 1.7f, p.z * 1.7f, 5);
    float b = nightCloud(p.x * 7 + 2 * a, p.z * 7 + 2 * a, 5);
    float w = g.width + .001f;
    float t = (g.d / w + .21f * a + .12f * b + .13f) * 1.15f;
    float energy = .27f + .99f * sm(.14f, .91f, w);
    float d = fmaxf(g.d, 0);
    s.emis += copper * (energy * .24f * expf(-4 * d / (w + .15f)));
    if (t < .16f) {
        s.alb = brass * .27f;
        s.refl = .036f;
        float metal = .64f + .44f * a + .37f * b;
        float flux = sm(-.35f, .26f, a - .4f * b + .03f);
        float fold = t + .08f * a + .12f * b;
        float highlight = 2.92f * bell((fold + .23f) * 15) + .97f * bell((fold + .78f) * 7);
        float light = metal * energy * (.59f + 1.74f * flux + .91f * bell((b + .12f) * 11) + highlight);
        s.emis = mix(copper, honey, sm(.12f, -.18f, t)) * (light * sm(.09f, -.03f, t));
        s.emis += dawn * (energy * 1.58f * bell((t - .014f) * 27));
    }
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 d, float t, Surf &s) {
    if (pr.mat == CHIP || pr.mat == PLATE) {
        float r = h1(pr.seed);
        float x = h.lp.x, z = h.lp.z;
        float edge = fminf(pr.h.x - fabsf(x), pr.h.z - fabsf(z));
        if (edge < .026f)
            s.alb = FOREGROUND * .67f;
        if (h.n.y < .5f && fr(p.y * 4.5f) > .78f)
            s.alb *= .17f;
        if (pr.mat == CHIP && p.y > .5f && fr((x + z) * 5.27f) < .42f)
            s.emis = flame * (r * .47f);
        return;
    }
    // Project the inlay onto one wafer datum so the trace is continuous
    // at stepped edges. The metal on the risers falls into shadow.
    V3 join = p - d * ((p.y - .38f) / d.y);
    Gold g = findGold(join);
    if (pr.mat == FLOOR || h.face != 1) {
        s.emis = copper * (.003f + .023f * sq(h1(pr.seed)));
        if (pr.mat == MEMORY && fr((p.y + .14f) * 4.12f) < .28f) {
            float a = fr((h.lp.x + h.lp.z) * 2.7f);
            s.emis += a > .15f ? ice * .056f : brass * .017f;
            if (a > .51f && pr.par > .5f)
                s.emis += brass * .74f;
        }
        inlay(join, g, s);
        s.emis *= .77f;
        return;
    }
    float x = h.lp.x, z = h.lp.z, dx = pr.h.x - fabsf(x), dz = pr.h.z - fabsf(z);
    float edge = fminf(dx, dz), r = h1(pr.seed), id = h1(pr.seed + 313);
    float u = dx < dz ? z : x;
    float east = bell((d.x / d.z - .48f) * 3.56f);
    float brush = nightCloud(x * .93f, z * 7 + pr.seed, 4);
    float a = p.x * .046f, b = p.z * .057f;
    float n = nightCloud(a, b, 5);
    float reflection = nightCloud(a * 2 + n, b * 2.3f + 2 * n, 6);
    // Reflected cloud banks change sharpness with the polish of each tile.
    float softness = sm(-.19f, .39f, reflection + .47f * n);
    float gloss = .34f + sq(id) * 1.83f + .25f * brush;
    float high = sm(70, 230, t);
    float glint = bell((d.x / d.z - .46f + r * .04f - .019f * brush) * 9.6f) * sm(98, 251, t);
    V3 tint = silver * (.013f + .023f * softness + .014f * high);
    tint += copper * (east * (.013f + .14f * high) * (.32f + softness));
    tint += dawn * (glint * (.06f + .86f * softness));
    s.emis = tint * gloss;
    if (pr.mat == LAND) {
        s.alb *= .68f;
        s.emis *= .43f;
        if (edge < .039f)
            s.emis += ice * .23f;
        // Stop each row of contacts clear of both corner fasteners.
        float end = pr.h.x - .41f;
        int count = int(2 * end * (3 + id));
        float row = (u / end + 1) * .5f * count;
        float f = fr(row), k = h2(pr.seed, floorf(row));
        float depth = pr.h.x > 3 ? .60f : .32f;
        if (edge > .11f && edge < depth && row >= 0 && row < count && f > .22f && f < .79f) {
            float luster = .18f + .67f * bell((edge - .19f) / .073f);
            s.emis += mix(brass, dawn, .42f * sq(k)) * (luster * (.066f + .24f * id + .18f * k));
            if (id > .76f && k > .85f && edge < .17f)
                s.emis += flame * .81f;
        }
        if (pr.h.x < 3) {
            float bolt = sqrtf(sq(dx - .23f) + sq(dz - .23f));
            if (bolt < .079f)
                s.emis = brass * (bolt > .049f ? .19f : .016f);
            if (edge > .46f && edge < .49f)
                s.emis += cloud * .043f;
            if (edge > .55f) {
                float m = (r < .5f ? x : z) * 4;
                float v = (r < .5f ? z : x) * 5;
                float state = h2(pr.seed + floorf(m), floorf(v));
                if (fr(m) > .12f && fr(v) > .14f) {
                    s.emis += mix(ice, brass, id) * (.032f * sq(state));
                    if (state > .918f && fr(v) < .42f)
                        s.emis += brass * (.19f + .16f * r);
                }
                s.emis += cloud * (.026f * bell((x - .47f * z + 2 * r - 1) * 4));
            }
        }
        inlay(join, g, s);
        return;
    }
    if (edge < .066f) {
        V3 axis = dx < dz ? grid.x : grid.z;
        float sign = (dx < dz ? x : z) < 0 ? -1 : 1;
        s.n = norm(Y + axis * (sign * (1 - edge / .071f)));
        s.alb = DARK_FOREGROUND * 2;
        s.emis += mix(ice, dawn, east) * (.065f + .23f * east);
    }
    if (edge > .108f && edge < .169f)
        s.emis *= .23f;
    if (edge > .32f && edge < .366f)
        s.emis += brass * (.033f + .15f * r);
    if (edge > .49f && edge < .85f && fabsf(u) < 4.6f) {
        float pin = fr(u * 2.5f);
        if (pin < .71f) {
            s.alb = DARK_FOREGROUND * .68f;
            s.emis *= .5f;
            if (pin < .11f)
                s.emis += ice * .053f;
            if (id > .61f && h2(floorf(u * 2.5f), pr.seed) > .73f)
                s.emis += flame * (.23f + 1.31f * sq(r));
        }
    }
    if (edge > 1.03f && edge < 1.11f)
        s.emis *= .39f;
    if (edge > 1.11f) {
        // The cells beneath the lacquer show mainly against the light.
        float k = fr((x + 5) * .72f), j = fr((z + 4) * .58f);
        float key = h2(floorf((x + 5) * .72f) + pr.seed, floorf((z + 4) * .58f));
        float bl = .7f + .42f * key;
        if (k < .04f || j < .036f)
            bl = .34f;
        s.emis *= mixf(1, bl, .37f + .48f * r);
        if (k < .38f && j < .043f && key > .91f)
            s.emis += brass * (.041f + .25f * r);
    }
    if (pr.par > .5f) {
        float fall = bell((x - 5) / 2.5f) * bell((z - 5) / 3);
        s.emis += brass * (.53f * fall);
        // Mirror the lantern below the lacquer and project its image back onto the tile.
        V3 offset = d * (1.79f * pr.par / d.y);
        float rx = x - 5.04f - dot(grid.x, offset) + brush * .21f, rz = z - 5.04f - dot(grid.z, offset);
        float width = .18f * pr.par;
        float glimmer = bell(rx / width) * bell(rz / (width * 1.98f));
        s.emis += dawn * (glimmer * (.69f + brush * .46f));
    }
    inlay(join, g, s);
}

static void beacon(V3 p, float size, Rng &rng) {
    auto P = [&](float x, float y, float z) { return p + grid.pt(x, y, z) * size; };
    auto mount = [&](float y, V3 h, V3 col) {
        pen(PLATE, col, .036f, .36f);
        grid.add(P(0, y, 0), h * size);
    };
    mount(.145f, {.54f, .154f, .56f}, ink);
    mount(.33f, {.425f, .061f, .438f}, DARK_FOREGROUND);
    pen(CHIP, ink);
    grid.add(P(0, .94f, 0), v3(.26f, .59f, .26f) * size);
    mount(1.52f, {.36f, .067f, .36f}, DARK_FOREGROUND);
    luminous(mix(honey, dawn, rng.f()) * 6);
    grid.add(P(0, 1.76f, 0), v3(.283f, .17f, .283f) * size);
    mount(1.974f, {.252f, .046f, .252f}, ink);
    light(P(0, 2.012f, 0), size * .147f, dawn * 12);
    for (int i : {-1, 1}) {
        V3 base = P(i * .274f, 0, 0);
        ray(base + Y * (size * .54f), base + Y * (size * 1.44f), .043f * size, honey * 1.88f);
    }
    if (size > 1.23f) {
        pen(PLATE, FOREGROUND * .65f);
        cyl(P(0, 2, 0), P(0, 3.48f, 0), .042f * size);
        cyl(P(0, 3.38f, 0), P(0, 3.49f, 0), .092f * size);
        light(P(0, 3.52f, 0), size * .078f, alarm * 8);
    }
}
static void build_scene() {
    set_camera({0, 69, 0}, {0, -15, 100}, 56);
    AMB_SKY = ice * .28f;
    AMB_GND = BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({.48f, .184f, 1});
    SUN_COL = dawn * 1.91f;
    SUN_SOFT = .06f;
    T_FAR = 1300;
    EMIT = veil;
    AO_DIST = 3;
    BLOOM = .89f;
    WHITE_TINT = mix(dawn, BRIGHT_GREEN, .16f);
    FIREFLY = 12;
    TOP_CALM = .18f;
    VIGN = .47f;
    mend();
    Rng rng{78924};
    pen(FLOOR, DARKER_BACKGROUND);
    box({0, -2.21f, 220}, {600, 2, 280});
    for (int i = -38; i < 48; i++)
        for (int j = -22; j < 45; j++) {
            V3 p = grid.pt(13 * i, 0, 13 * j);
            if (p.z < 5 || p.z > 396 || fabsf(p.x) > 1.25f * (p.z + 61))
                continue;
            float depth = 1.2f + .3f * rng.f();
            pen(MEMORY, ink * (.21f + .64f * rng.f()), .024f, .48f);
            float raise = .47f * rng.f() + .21f;
            V3 q = p + grid.pt(5.04f, raise, 5.04f);
            Gold g = findGold(q);
            bool on = g.d > 1.35f && (g.d < 7.f || rng.f() < .066f) && rng.f() < .87f;
            penPar = on ? 1.04f + rng.f() * .85f : 0;
            float lampSize = penPar;
            grid.add(p + Y * (raise - depth), {6.04f, depth, 6.04f});
            pen(LAND, ink * .52f, .03f, .46f);
            grid.add(p - Y * .16f, {6.427f, .19f, 6.427f});
            if (on)
                beacon(q, lampSize, rng);
            if (rng.f() < .23f && findGold(p).d > 4.48f) {
                int n = 2 + (rng.f() > .5f);
                float a = 4.44f / n;
                for (int j = 0; j < n; j++)
                    for (int k = 0; k < n; k++) {
                        V3 pt = p + grid.pt((2 * j + 1 - n) * a, raise, (2 * k + 1 - n) * a);
                        float height = .074f + .34f * rng.f();
                        pen(LAND, ink * .5f, .034f, .39f);
                        grid.add(pt + Y * (height - .046f), {a - .09f, height, a - .09f});
                    }
            }
        }
}
