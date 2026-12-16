// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 5 tmp. A breeze carries a shower of seeds into the lake.
#include "grove.h"

struct Touch {
    V3 p;
    float r, life;
};
static std::vector<Touch> touches;

// The expanding fronts carry the last light of the seed. Break the
// reflection into short glints with crests of different wavelengths.
static void afterglow(V3 p, float dist, Surf &s) {
    water(p, dist, s);
    V3 green = mix(BLUE, CYAN, .24f);
    V3 light = {};
    for (const Touch &t : touches) {
        V3 q = p - t.p;
        float d2 = dot(q, q) / (t.r * t.r);
        if (d2 > 3.3f) continue;
        float d = sqrtf(d2);
        float glint = fbm2(p.x * 2, p.z * 2, 3);
        float aa = dist * PXK * .8f / t.r;
        float f = d + .014f * (glint - .45f);
        auto crest = [&](float a, float w) { return w / (w + aa) * expf(-sq((f - a) / (w + aa))); };
        float waves =
            crest(.46f, .016f) + .75f * crest(.67f, .012f) + .46f * crest(1, .009f) + .13f * crest(1.42f, .01f);
        float life = t.life;
        float k = (.26f + 3 * glint * glint) * (.24f + life) * (.34f + .66f * sq(dot(q, cam.right) / t.r));
        V3 shine = mix(ORANGE, green, sm(.24f, 1.22f, d));
        light += shine * (waves * k * 2.3f + .048f * expf(-d2 * 2) * life) +
                 AMBER * (4.7f * expf(-d2 * 24) * life * life);
    }
    s.emis += light * 1.95f;
    s.refl *= .77f;
    s.fres = .8f;
}

static void impact(V3 p, float r, float life, Rng &rng) {
    touches.push_back({p, r, life});
    rings.push_back({p.x, p.z, r * .61f, .034f});
    if (life > .18f) seed_light(p + UP * (r * .024f), r * .089f, mix(RED, YELLOW, life) * life * 7, .74f);
    for (int j = 0; j < life * 20; j++) {
        float a = rng.f() * 2 * PI;
        V3 v = X * cosf(a) + Z * sinf(a);
        float u = .1f + rng.f() * .33f;
        V3 q = p + v * (r * u) + UP * (r * (.025f + rng.f() * .19f) * life);
        orb(q, r * (.006f + .008f * rng.f()), mix(AMBER, FG, rng.f()) * (2 + rng.f() * 6));
    }
}

// A lattice of curling ribs surrounds the hot kernel. Fragments drift
// free on the outside of the turn.
static void samara(V3 p, float r, float angle, float life, Rng &rng) {
    V3 col = mix(ORANGE, YELLOW, life);
    size_t start = prims.size();
    seed_light(p, r, col * (8 + life * 8));
    for (int i = 0; i < 6; i++) {
        float a = i * PI / 3;
        V3 prev;
        for (int j = 0; j <= 22; j++) {
            float q = j / 22.f, theta = a + q * q * 2.2f;
            float radius = r * (.03f + .89f * powf(fmaxf(.001f, sinf(q * PI)), .63f) * (1.18f - .42f * q));
            V3 t = p + UP * (r * (-1.59f + q * 3.34f)) + (X * cosf(theta) + Z * sinf(theta)) * radius;
            if (j) {
                pen(M_PLAIN, BROWN * .34f, .15f, .32f);
                penEmis = col * (.042f + .36f * sq(q));
                rcone(prev, t, .054f * r, .054f * r);
                if (j == 8 || j == 16) orb(t, .079f * r, YELLOW * 8);
            }
            prev = t;
        }
    }
    rotA(start, p, cam.fwd, angle);
    for (int i = 0; i < 3; i++) {
        V3 prev = p;
        float offset = rng.f() * 2 * PI;
        for (int j = 1; j <= 30; j++) {
            float q = j / 30.f, u = q * (11 + 6 * life);
            V3 t = p + (UP * u - cam.right * (angle * u + 1.85f * sq(q)) +
                        cam.right * (sinf(u * .53f + offset) * sq(1 - q) * .86f) + Z * (.82f * sin(u * .5f))) *
                           r;
            float w = (.028f + .048f * sq(1 - q)) * r;
            gl(mix(col, RED, q) * ((i == 0 ? 3.f : 1.f) * sq(1 - q) + .01f));
            rcone(prev, t, w, w * .87f);
            if (rng.f() < .34f)
                orb(t + v3(rng.f() - .5f, rng.f() - .5f, rng.f() - .5f) * (r * 2),
                    .021f * r * (1 + 2 * rng.f()), col * (3 + 6 * rng.f()));
            prev = t;
        }
    }
}

static void build_scene() {
    grove_init();
    STRANDS_TRUNK = 19;
    STRANDS_BOUGH = 9;
    STRAND_K = .42f;
    NAME_K = .36f;
    PANE_K = .17f;
    BARK_K = 2.3f;
    LIT_K = 3;
    LIT_W = .77f;
    V3 d = bough_dir(B_TMP), dh = norm(v3(d.x, 0, d.z)), sd = norm(cross(d, UP));
    V3 m = dh * 110;
    view(m - sd * 173 - dh * 9 + UP * 13, m + UP * 38 - dh * 6, 49);
    atmosphere();
    BLOOM = .55f;
    EXPOSURE = 1.03f;
    MIST_C1 = mix(BLUE, BG, .22f);
    MIST_C2 = mix(CYAN, BLUE, .71f);
    MIST_E = .0044f;
    MIST_TOP = 22;
    GROUND_USER = afterglow;
    cavern();
    WorldOpt o;
    o.scene = 5;
    o.names = 1u << B_TMP;
    o.tmp_fall = .70f;
    o.graft = false;
    world(o);
    cave_light(3.1e6f, .8f);
    lamp(m + sd * 108 + UP * 120, BLUE * 1.9e5f, -UP, -2, -2, 0, 9);
    lamp(m + sd * 246 + dh * 130 + UP * 110, BLUE * 5.4e5f, sd, .14f, .7f, 0, 6);
    Rng rng{23};
    // Positions across and along the lake, relative to the near shore.
    V3 across = cam.right, away = norm(cross(across, UP));
    auto over = [&](float x, float z, float y = 0) {
        return cam.pos + across * x + away * z + UP * (y - cam.pos.y);
    };
    impact(over(21, 65), 9.1f, .98f, rng);
    impact(over(-9, 73), 6.4f, .54f, rng);
    impact(over(60, 99), 10.8f, .35f, rng);
    for (int j = 0; j < 20; j++) {
        float z = 93 + 167 * rng.f();
        impact(over((rng.f() - .27f) * z * 1.03f, z), 2 + 5.6f * rng.f(), .14f + .73f * rng.f(), rng);
    }
    samara(over(25, 68, 16.2f), 1.54f, .41f, .71f, rng);
    samara(over(51, 86, 37), 1.07f, -.18f, .87f, rng);
    samara(over(-3, 88, 21), .71f, .36f, .56f, rng);
    samara(over(4, 123, 61), .88f, .21f, .88f, rng);
    for (int i = 0; i < 95; i++) {
        float z = 82 + 104 * rng.f(), y = 1 + 89 * rng.f();
        V3 p = over((rng.f() - .29f) * z * .97f, z, y);
        if (blocks_name(p, 2.f) || len(p - cam.pos) < 80) continue;
        float life = sat(y / 87), r = .16f + .56f * sq(rng.f());
        V3 c = mix(RED, AMBER, .15f + .85f * life) * (2.4f + 8 * life);
        seed_light(p, r, c, .15f + .4f * rng.f());
        fall_tail(p, r, 4 + 9 * life, c, rng);
    }
}
