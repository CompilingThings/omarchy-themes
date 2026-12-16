// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 2 slash. At the waterline, with the sap running up the buttress roots.
#include "grove.h"

// Near the shore, the sheen comes mostly from the broad patch of sky
// mirrored by the lake. Integrate this highlight across the wet facets.
static void shoreline(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    grove_surf(pr, h, p, rd, dist, s);
    if ((pr.mat != M_ROCK && pr.mat != M_BARK) || p.y > 8) return;
    float wet = sm(8, 4, p.y);
    float facing = fabsf(dot(rd, s.n));
    V3 r = rd - s.n * (2 * dot(rd, s.n));
    float sky = sm(.08f, .64f, r.y) * (.05f + .85f * sq(1 - facing));
    float line = expf(-sq((r.y - .22f) * 9)) * (.13f + .36f * sq(1 - facing));
    float coat = s.refl * wet;
    if (pr.mat == M_ROCK && dist < 160) {
        // Thin seams of quartz run across the fractured slate. The
        // upper planes catch light from the lichen around the stems.
        float thickness = fbm3(p * v3(1.2f, 2.9f, 1.2f), 4);
        float fleck = fbm3(p * 9, 3);
        float seam = fabsf(fr(p.y * 1.8f + p.x * .41f + p.z * .22f + thickness * .81f) - .5f);
        float lichen = sm(.48f, .69f, .69f * thickness + .46f * fleck) * sm(.15f, .72f, h.n.y);
        s.emis += BLUE * (.047f * sm(.079f, .0f, seam) * sm(.39f, .68f, fleck));
        s.emis += mix(GREEN, CYAN, .52f) * (lichen * .119f);
        coat *= (.42f + 1.36f * fleck) * (1 - .82f * lichen);
    }
    s.emis += (mix(BLUE, FG, .24f) * sky + AMBER * line) * coat;
    s.refl *= 1 - .984f * wet;
}

// Clusters of little translucent ink caps grow from cracks in the shale.
static void colony(V3 p, float scale, Rng &rng) {
    V3 colour = mix(BLUE, CYAN, rng.f() * .45f);
    int n = 5 + int(rng.f() * 8);
    for (int j = 0; j < n; j++) {
        V3 base = p + v3(rng.f() - .5f, 0, rng.f() - .5f) * scale * 2;
        float h = scale * (.34f + 1.55f * sq(rng.f()));
        V3 head = base + v3((rng.f() - .5f) * .62f, 1, (rng.f() - .5f) * .57f) * h;
        float w = (.14f + .17f * rng.f()) * h;
        pen(M_PLAIN, mix(FG, BLUE, .5f) * .19f, .05f, .45f);
        penEmis = colour * .18f;
        rcone(base - UP * (scale * 1.3f), head, w * .17f, w * .12f);
        V3 c = colour * colour * (3 + 5 * rng.f());
        size_t id = prims.size();
        gl(c);
        ell(head, v3(w, .14f * w, w));
        pen(M_PLAIN, colour * .13f, .14f, .32f);
        penEmis = c * .15f;
        dome(head, v3(w * 1.05f, w * .76f, w * 1.05f));
        gl(c * 1.4f);
        for (int k = 0; k < 10; k++) {
            float a = k * PI * .2f, t = .24f + .61f * rng.f();
            sph(head + v3(cosf(a) * t, .76f * sqrtf(1 - t * t), sinf(a) * t) * w, .048f * w);
        }
        rotA(id, head, Z, (base.x - head.x) / h);
    }
    lamp(p + UP * scale, colour * (scale * scale * 26), -UP, -2, -2, 0, .23f);
}

static void build_scene() {
    grove_init();
    USER_SURF = shoreline;
    STRANDS_TRUNK = 28;
    STRANDS_BOUGH = 7;
    STRAND_K = .30f;
    NAME_K = .3f;
    BARK_K = 2.1f;
    LIT_K = 3.7f;
    LIT_W = .5f;
    view(v3(39, 7, 116), v3(19, 26, -2), 44);
    atmosphere();
    BLOOM = .365f;
    MIST_E = .003f;
    MIST_R = 206;
    MIST_C1 = mix(BLUE, GREEN, .12f);
    MIST_C2 = BLUE;
    cavern();
    WorldOpt o;
    o.scene = 2;
    o.names = 1u << 18;
    o.tmp_fall = .18f;
    o.houses = false;
    o.graft = false;
    world(o);
    cave_light(3.35e6f, .48f);
    lamp(v3(144, 84, 51), mix(AMBER, FG, .25f) * 9e4f, -UP, -2, -2, 0, 5);
    lamp(v3(-30, 12, 150), mix(AMBER, ORANGE, .4f) * 1.9e4f, -UP, -2, -2, 0, 4);
    lamp(v3(-110, 60, -103), mix(BLUE, FG, .24f) * 5.5e5f, -UP, -2, -2, 0, 8);
    lamp(v3(145, 50, -102), BLUE * BLUE * 1.22e6f, -UP, -2, -2, 0, 7);
    // Reflected light picks out the damp edges of the roots.
    lamp(v3(8, 5, 55), mix(AMBER, YELLOW, .6f) * 1200, -UP, -2, -2, 0, 2);
    lamp(v3(56, 6, 31), BLUE * 5500, -UP, -2, -2, 0, 2);
    Rng rng{9};
    for (int i = 0; i < 58; i++) {
        float a = rng.f() * 2 * PI, rd = 45 + 150 * rng.f();
        V3 p = v3(cosf(a) * rd, .15f, sinf(a) * rd);
        seed_light(p, .14f + .23f * rng.f(),
                   mix(mix(GREEN, YELLOW, rng.f()), ORANGE, rng.f() * .5f) * (3 + 5 * rng.f()), 1.0f);
        if (rng.f() < .35f) rings.push_back({p.x, p.z, 1 + 3 * rng.f(), .038f});
    }
    // Sparse tendrils along the largest roots, pale green at the wet tips.
    for (int i = 0; i < 15; i++) {
        float a = .2f + i * .18f;
        V3 dir = v3(cosf(a), 0, sinf(a)), side = cross(dir, UP);
        V3 p0 = UP * 22 + dir * 13;
        V3 p1 = dir * 23 + UP * (12 + 5 * rng.f()) + side * (6 * rng.f());
        V3 p2 = dir * (35 + 7 * rng.f()) + UP * (5 + 3 * rng.f()) - side * (8 * rng.f());
        V3 p3 = dir * (46 + 12 * rng.f()) + side * (9 * rng.f());
        spline_wood({p0, p1, p2, p3, p3 + dir * 8 - UP * 3}, {.25f, 1.14f, .74f, .28f, .05f},
                    mix(AMBER, GREEN, rng.f()) * 5, 0, 3, 1900 + i, 0, nullptr, 18, false, 0, true);
    }
    for (int i = 0; i < 19; i++) {
        float a = .31f + 2.57f * rng.f(), d = 26 + 51 * rng.f();
        V3 p = v3(cosf(a) * d, .26f, sinf(a) * d);
        float scale = .68f + .94f * rng.f();
        rock_pen(ROCKC, .4f);
        crag(p, cam.right, scale * 2.3f, scale * .6f, scale * 1.6f, i + 177, .8f);
        for (int k = 0; k < 14; k++) {
            float a = 2.4f * k + i, s = scale * (.12f + .64f * sq(h2(i, k)));
            V3 q = p + v3(1.84f * cosf(a), -.22f, 1.21f * sinf(a)) * scale;
            crag(q, cam.right, s, .68f * s, .81f * s, 612 + i * 14 + k, .82f, false);
        }
        colony(p + UP * scale * .47f, scale, rng);
    }
}
