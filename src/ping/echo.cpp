// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "strand.h"

static const V3 eye = {12, 22, 0};
#include "echo_harbor.h"

struct Crest {
    float x, z, r, h;
    V3 color;
    float dist(float u, float v) const { return sqrlen(u - x, v - z) - r; }
};
static const Crest waves[] = {{12, 0, 37, 1.96f, aqua}, {55, -75, 107, 3.8f, emerald}};
static float churn(float x, float z) { return fbm2(x * .71f, z * .53f, 5) - .49f; }
static float surface(float x, float z) {
    float n = seaNoise(x, z);
    for (auto &w : waves) {
        float q = w.dist(x, z);
        if (q < -15 || q > 8)
            continue;
        float v = churn(x, z);
        q = q * (2 / w.h) + v * .96f + n * .43f;
        float lip = spike(sq(q * (q < 0 ? .74f : 1.65f)));
        float profile = lip + .27f * bell(q * .63f) - .18f * bell((q - 1.66f) * 1.43f) +
                        .125f * bell((q + 3.65f) * 1.73f) + .048f * bell((q + 6.1f) * 2.2f);
        n += w.h * profile * (1 + .84f * v + .23f * (n2(x * 4, z * 4) - .5f));
    }
    return n;
}
static int sprayStart;
static void breakers() {
    Rng g{47315};
    for (auto &w : waves) {
        bool green = w.h > 3;
        for (int i = 0; i < 610; i++) {
            float a = green ? 1.65f + g.f() * 1.27f : tau * g.f();
            float force = .43f + 1.26f * sq(g.f());
            for (int j = 0; j < 61 * force; j++) {
                float angle = a + (g.f() - g.f()) * 1.65f / w.r;
                float len = w.h * force * (.023f + 1.04f * sq(g.f()) * g.f());
                V3 p = v3(w.x, 0, w.z) + spoke(angle, w.r + (g.f() - g.f()) * .45f * w.h);
                p.y = height(p.x, p.z) + len;
                p += spoke(angle, len * .54f);
                if (fabsf(p.x) > 60)
                    continue;
                float r = .005f + sq(g.f()) * .021f;
                glow(mix(w.color, ice, g.f() * .68f) * (.42f + g.f() * 4));
                if (g.f() < .16f)
                    rcone(p, p + up(.016f + g.f() * .114f) + spoke(angle, .024f), r, .003f);
                else
                    sph(p, r);
            }
        }
        for (int i = 0; i < 180; i++) {
            float a = green ? 1.6f + g.f() * 1.24f : tau * g.f();
            float arc = (.38f + sq(g.f()) * 9.12f) / w.r;
            float r = w.r + (g.f() - .5f) * w.h;
            float h = w.h * (.98f + .48f * g.f());
            float k = .006f + .013f * g.f();
            float gain = .27f + g.f() * 2.64f;
            V3 p = v3(w.x, h, w.z) + spoke(a, r);
            for (int j = 1; j <= 32; ++j) {
                float t = j / 32.f;
                V3 q = v3(w.x, h, w.z) + spoke(a + arc * t, r);
                glow(w.color * (gain * sm(0, .72f, t) * sm(1.03f, .95f, t)));
                rcone(p, q, k, k);
                p = q;
            }
        }
    }
    // Trace the ridge of the interference peak. A second plume rises
    // around its displaced position, outside the two circular wave trains.
    V3 peak{};
    for (float x = -29; x < -19; x += .052f)
        for (float z = -9; z < 2; z += .052f) {
            float h = height(x, z);
            if (h > peak.y)
                peak = {x, h, z};
        }
    flare(peak + up(.11f), aqua, .29f, 1.3f);
    for (int i = 0; i < 365; i++) {
        float a = tau * g.f();
        V3 o = peak + spoke(a, sq(g.f()) * 1.2f);
        o.y = height(o.x, o.z);
        float lift = .37f + sq(g.f()) * 2.51f;
        float travel = .39f + g.f() * 2.59f;
        for (int j = 0; j < 21; j++) {
            float t = g.f();
            V3 p = o + up(t * (lift - t * 2.7f)) + spoke(a, travel * t);
            p += v3(g.f() - .5f, g.f() - .5f, g.f() - .5f) * (.46f * t);
            float r = .005f + .019f * sq(g.f());
            V3 speed = spoke(a, travel) + up(lift - 5.4f * t);
            glow(mix(ice, aqua, g.f()) * (.56f + g.f() * 4.7f));
            rcone(p, p + speed * (r * .96f), r, r * .68f);
        }
    }
}
static void build_scene() {
    EXPOSURE = .705f;
    set_camera(v3(0, 9.9f, -66), v3(0, 10.65f, 0), 1.18f);
    tide();
    iris();
    harbor();
    sprayStart = prims.size();
    breakers();
    for (float a : {3.86f, 4.26f, 5.29f}) {
        V3 p = spoke(a, 37) + v3(12, 0, 0);
        flare(p + up(height(p.x, p.z) + .23f), aqua, .126f, 1.4f);
    }
}
static V3 sky(V3 d) {
    float x = d.x / d.z, y = d.y / d.z;
    float west = bell((x + .45f) * 4.1f);
    float clouds = fbm2(x * 3.8f + 11, y * 19, 6);
    float wisps = fbm2(x * 7.5f + clouds, y * 53 + clouds * 2.2f, 7);
    float m = fbm2(x * 20 + 2 * wisps, y * 129 + wisps * 3, 5);
    float f = sm(.32f, .71f, clouds * .39f + wisps * .38f + m * .23f);
    V3 c = ink * 4 + dusk * ((.023f + .31f * expf(-y * 12)) * (.31f + clouds));
    c += violet * (bell((y - .045f) * 10) * (.097f + west * .56f) * (.48f + wisps));
    c += BRIGHT_BLUE * (bell(y * 32) * (.12f + west * 1.15f));
    c += stars(x, y, 106, .9f, 1.28f) * sm(.06f, .17f, y);
    // Light follows a rippling sheet above the receding pulse.
    float ax = x + y * .35f + .022f * sinf(y * 15 + x * 5);
    float base = .149f + .27f * sq(ax + .09f) + .065f * sinf(9 * ax) + .053f * (fbm2(ax * 13, 9, 5) - .5f);
    float high = y - base;
    float rays = fbm2(ax * 118, 3 + y, 6);
    float curtain = sm(-.026f, .03f, high) * expf(-fabsf(high) * 11) * bell((ax + .33f) * 2.66f);
    c += mix(emerald, aqua, sm(.01f, .17f, high)) * (curtain * (.096f + .76f * sq(rays)));
    c = mix(c, dusk * (.013f + .12f * sq(m)) + violet * (.052f * west), f * sm(.38f, .09f, y) * .89f);
    float cover = fbm2(x * 4 + wisps * .68f, 62 * y + clouds * 1.37f, 6);
    float low = sm(.7f, .3f, cover) * bell((y - .029f - .025f * clouds) * 17);
    float threads = fbm2(17 * x + cover * 1.13f, 141 * y + wisps * 3, 6);
    c = mix(c, dusk * .078f + violet * (.027f + .46f * sq(m) + .21f * sq(threads)), low * .9f);
    return c;
}
static V3 shade(const Hit &hit, V3 origin, V3 d, bool mirror) {
    auto &b = prims[hit.id];
    V3 p = origin + d * hit.t, n = hit.n;
    if (b.mat == LAMP)
        return b.emis;
    float rim = rimLight(d, n), seed = h1(b.seed);
    float r = sqrlen(p.x - eye.x, p.z);
    V3 delta = eye - p;
    V3 key = norm(v3(-.45f, .34f, .95f));
    float dir = sat(dot(n, key));
    if (!mirror && dir > 0 && trace_prims(p + n * .004f, key, .003f, 45, nullptr, true))
        dir *= .17f;
    float hot = (.2f + sat(dot(n, norm(delta)))) * 233 / (8 + dot(delta, delta));
    V3 light = BLUE * (.17f + .26f * sat(n.y)) + violet * (dir * 1.77f + rim * .78f);
    light += aqua * (hot + .83f * spike((p.y - 2) * .51f) + .78f * rim);
    light += emerald * (.64f * sat(.23f - n.x) * sm(18, -14, p.x));
    V3 c = b.col * light * (.45f + .55f * sm(-.2f, 3, p.y));
    if (b.mat == FACET)
        return rock(p, n, d, c, aqua * .22f);
    if (b.type == BOX) {
        float edge = seam(b, hit);
        float u = hit.face % 3 == 0 ? hit.lp.z : hit.lp.x;
        float v = hit.face % 3 == 1 ? hit.lp.z : hit.lp.y;
        float cell = u * 3 + 7 * seed, slab = v * 2.4f + 3 * seed;
        float j = h3(floorf(cell), floorf(slab), b.seed);
        c *= (.56f + .65f * j) * (.45f + .55f * sm(0, .042f, fminf(fr(cell), fr(slab))));
        c += light * (.055f * sm(.022f, .003f, edge));
        if (b.mat == CITY && fabsf(n.y) < .52f) {
            float floor = p.y * 3.66f, bay = u * 6.8f + seed * 4;
            float k = h3(floorf(bay), floorf(floor), b.seed);
            float on = .33f + 8 * spike(r * .133f) + seed * 1.32f;
            float activation = .022f + .76f * sm(on + .6f, on - .34f, p.y) + 3.17f * bell((p.y - on) * 4);
            if (fr(floor) > .37f && fr(bay) > .26f && k > .37f && edge > .036f)
                c += b.emis * ((.29f + 1.33f * k) * activation);
            if (b.h.y - hit.lp.y < .113f && fr(bay * .39f) > .18f)
                c += b.emis * (activation * .82f + .052f);
            if (edge > .032f && edge < .063f && j > .52f)
                c += b.emis * (.37f * activation);
        }
    } else if (b.type == CYL && b.h.x > .52f) {
        float u = hit.lp.x * 4.8f;
        c *= .56f + .87f * h2(floorf(u), b.seed);
        if (fr(u) < .05f)
            c += light * .076f;
    }
    return c;
}
static V3 water(V3 p, V3 d, float t) {
    Sea s(p, d, t, .91f);
    V3 v = s.refl;
    float west = bell((v.x + .43f) * 5);
    float sun = bell((v.y - .055f) * 7);
    float caustic = sq(sat((s.rough + s.flow - .73f) * 1.68f));
    V3 c = ink * 3 + dusk * (.014f + .086f * sq(s.wide));
    c += (violet * ((.13f + .64f * west) * sun) + BRIGHT_MAGENTA * (west * .7f * bell(v.y * 24))) * s.fresnel;
    Hit h;
    V3 o = p + s.normal * .014f;
    if (v.y > 0 && trace_prims(o, v, .02f, 96, &h, false) && h.id < sprayStart) {
        float strength = sm(95, 49, h.t) * sm(0, .082f, v.y);
        c = mix(c, shade(h, o, v, true) * (.35f + s.fresnel), strength);
    }
    float r = sqrlen(p.x - eye.x, p.z);
    c += aqua * (spike((v.x - .19f) * 25) * (.14f + 3.3f * bell((v.y - .51f) * 6)) * s.fresnel);
    c += aqua * (spike((r - 14) * .28f) * (.096f + .42f * caustic));
    float previous = 0;
    // Sample foam in space to hold the scale of the bubbles on steep faces.
    float froth = sm(.12f, 1.74f, p.y);
    float bubbles = .5f, eddy = .5f;
    if (froth > 0) {
        V3 q = p * v3(2.91f, 1.62f, 2.63f);
        eddy = fbm3(q + up(2.31f * s.wide), 5);
        bubbles = fbm3(q * 3.45f + v3(3.4f, 5.8f, 4.7f) * eddy, 4);
    }
    for (auto &w : waves) {
        float q = w.dist(p.x, p.z) * 2 / w.h;
        if (q < -28 || q > 20)
            continue;
        float b = churn(p.x, p.z);
        float a = q + .91f * b + .58f * (s.flow - .49f);
        float f = fbm2(p.x * 4 + 4 * s.wide, p.z * 3 + 3 * s.flow, 5);
        f = mixf(f, .69f * eddy + .41f * bubbles - .039f, .88f * froth);
        float strand = a + .91f * (f - .49f) + .59f * (s.rough - .49f);
        float head = sm(.32f, 1.24f, p.y / w.h);
        float glare = spike((strand - .32f) * 5.6f);
        float fragment = sm(.37f, .73f, f * .69f + s.rough * .31f);
        float lace = sm(.077f, .006f, fabsf(f + .29f * s.rough - .67f));
        float foam = (.22f + 1.28f * fragment + 1.48f * glare + .46f * lace) * (head + .13f);
        foam *= 1 + froth * (1.02f * (eddy - .48f) + .94f * (bubbles - .46f));
        float cap = sm(.39f, .76f, eddy * .48f + bubbles * .52f) * froth * bell(a * .78f);
        c += ice * (.54f * cap * sq(head));
        float streak = spike((strand + 3.64f) * 7) + .46f * spike((strand + 6.14f) * 7);
        float haze = spike(a * .86f) * (.081f + .25f * caustic) + spike(q * .18f) * (.036f + .29f * caustic);
        float trail =
            sm(-16, -6, a) * sm(-.14f, -3, a) * sq(.5f + .5f * cosf(strand * 2.8f)) * (.036f + .16f * fragment);
        float runes = spike((q - 2.3f) * 18) + .46f * spike((q - 2.78f) * 20) + .72f * spike((q + 5) * 17);
        float strength = (haze + streak * (.24f + caustic) + foam * spike(a * .91f) + trail + runes * .54f) *
                         sm(20, 10, q) * sm(-28, -16, q);
        c += w.color * (strength * (.58f + .82f * s.wide)) +
             ice * (strength * previous * 1.85f +
                    head * (fragment * glare * .69f + lace * .12f) * bell(q * .54f));
        previous = strength;
    }
    return c;
}
static V3 radiance(V3 d) {
    float t = hitSea(d, 9.89f, .16f);
    Hit hit;
    bool geo = trace_prims(cam.pos, d, .01f, fminf(t, 240), &hit, false);
    V3 mist{};
    // A droplet in front of the port transmits light from the windows behind it.
    for (int i = 0; geo && hit.id >= sprayStart && i < 3; i++) {
        mist += prims[hit.id].emis;
        geo = trace_prims(cam.pos, d, hit.t + .003f, fminf(t, 240), &hit, false);
    }
    if (geo && hit.id >= sprayStart)
        geo = false;
    if (geo)
        t = hit.t;
    if (!geo && d.y >= 0)
        return sky(d) + scatter(d, t) + mist;
    V3 p = cam.pos + d * t;
    V3 c = geo ? shade(hit, cam.pos, d, false) : water(p, d, t);
    float m = fbm2(p.x * .084f, p.z * .21f, 4);
    float fog = sm(73, 179, t);
    V3 horizon{};
    if (fog > 0) {
        float ripple = fbm2(d.x * 43, d.y * 1243, 4);
        float spread = sm(0, -.032f, d.y);
        horizon = sky(v3(d.x, fabsf(d.y) * (.37f + .54f * ripple), d.z));
        horizon *= 1 - spread * (.49f - .37f * ripple);
        horizon += violet * (.32f * spread * m);
    }
    c = mix(c, horizon, fog);
    c += aqua * (.135f * sm(8, 0, p.y) * bell((p.x - 12) * .05f) * m);
    c += emerald * (.14f * sm(9, 1, p.y) * bell(waves[1].dist(p.x, p.z) * .13f));
    return c + scatter(d, t) + mist;
}
