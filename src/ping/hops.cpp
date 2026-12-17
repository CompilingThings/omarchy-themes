// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "ping_common.h"

static const V3 first = {-21, 0, 55.5f}, interval = {30, 0, 38};
static const V3 cool = aqua * v3(.68f, .81f, 1.2f);
static const V3 charge = emerald * v3(1, 1, 1.4f);
static const float tip = 22;
static constexpr int stations = 12;

static void armour(float weight) { pen(METAL, steel * weight); }
static void cabins(float weight, V3 windows) {
    pen(CITY, steel * weight);
    penEmis = windows;
}
static void basalt(V3 p, float s, float y, Rng &r) {
    pen(FACET, steel * (.2f + .37f * r.f()));
    Prim &b = prims[boxY(p + up((y - 1) * .5f), v3(s, (y + 1) * .5f, s * (r.f() + .47f)), .51f + .8f * r.f())];
    b.cut = 1;
    b.cutA = 1.6f * r.f() - .8f;
    b.cutB = 1.6f * r.f() - .8f;
}

#include "hops_station.h"

// Split the packet into bright ballistic strands, with a short scatter of
// smaller charges lagging behind each moving head.
static V3 jump(int i, float t) { return first + interval * (i + t) + up(tip + 56 * t * (1 - t)); }
static constexpr int FILAMENT = LAMP + 1;
static void filament(V3 color) {
    pen(FILAMENT, {});
    penEmis = color;
}
static void transmit(int i) {
    Rng g{9340u + unsigned(i)};
    float phase = .27f + .46f * g.f();
    V3 side = norm(cross(interval, up(1)));
    for (int k = -1; k < (i < 4 ? 59 : 9); k++) {
        float seed = g.f(), a = g.f() * tau, turn = 2 + g.f() * 8;
        float width = k < 0 ? .063f : .008f + .021f * sq(g.f());
        float span = k < 0 ? 0 : .25f + sq(seed) * 2.25f;
        auto path = [&](float t) {
            float rot = a + turn * t + .31f * n2(8 * t, a);
            float w = span * sinf(PI * t) * (1 + .21f * sinf(33 * t + a));
            return jump(i, t) + (side * sinf(rot) + up(cosf(rot))) * w;
        };
        float offset = g.f(), power = (.43f + 3 * sq(g.f())) / (.5f + span);
        float cadence = 1 + g.f() * 4;
        int N = i < 3 ? 264 : 96;
        V3 p = path(0);
        for (int j = 1; j <= N; j++) {
            float t = float(j) / N;
            V3 q = path(t);
            float rib = fr(t * cadence + offset);
            float gain = k < 0 ? 7.2f : power * (.14f + .9f * rib + 3 * bell((t - phase) * 15));
            if (k >= 0)
                gain *= sm(.18f, .34f, rib) * sm(1, .96f, rib);
            if (gain > 0) {
                filament(charge * gain);
                rcone(p, q, width, width);
            }
            if (rib > .82f && g.f() < .11f && i < 4) {
                filament(mix(ice, charge, g.f()) * 4);
                rcone(p, q, .009f, .032f);
            }
            p = q;
        }
        if (k < 0)
            continue;
        for (int j = 0; j < 47; j++) {
            float t = g.f();
            float spread = .19f + .26f * span + 1.08f * bell((t - phase) * 12);
            V3 p = path(t) + (spoke(tau * g.f(), g.f()) + up(g.f() - .5f)) * spread;
            float w = .01f + .03f * sq(g.f());
            filament(mix(emerald, ice, sq(g.f())) * (.44f + 6 * g.f()));
            rcone(p - (path(t + .003f) - path(t)) * (2 * sq(g.f())), p, .003f, w);
        }
    }
    filament(ice * 8);
    sph(jump(i, phase), .215f);
    if (i < 5)
        flare(jump(i, phase), charge, .52f, 1.1f);
}

// A low, ridged ground swell carrying the spreading response from each foot.
static float height(float x, float z) {
    float sea = fbm2(x * .076f, z * .12f, 5);
    float chop = fbm2(.33f * x + .91f * sea, .52f * z + sea * 1.6f, 4);
    float breakers = fbm2(.91f * x + sea * 1.63f, 1.71f * z + chop * 3, 3);
    float phase = x * .29f + z * .97f + sea * 8.7f + chop * 2.67f;
    float swell = .52f + .4f * sinf(phase) + .26f * sinf(z * 1.41f - x * .44f + chop * 4.6f);
    float y = (sea - .5f) * 1.43f + sq(swell) * (.21f + .82f * sea + .43f * breakers) + .61f * chop +
              .22f * breakers - .73f;
    for (int i = 0; i < 5; i++) {
        V3 p = first + interval * i;
        float d = sqrlen(x - p.x, z - p.z);
        if (d < 18) {
            float r = d + .69f * (chop - .55f) + .32f * (sea - .47f);
            float wake = spike((r - 9.7f) * 2.8f) + .4f * spike((r - 8.4f) * 4) + .3f * spike((r - 12) * 3);
            y += (.33f + chop * .54f + .51f * breakers) * wake * sm(18, 14, d);
        }
    }
    return y;
}
// A radial falloff keeps the transition to far water beyond the visible
// whitecaps at either side of the camera's field of view.
static constexpr int dim = 4608;
static constexpr int texels = 16, halfSpan = (dim / texels) / 2;
static constexpr float nearEdge = 13;
static std::vector<float> ocean;
static float wave(float x, float z) {
    float u = (x + halfSpan) * texels, v = (z - nearEdge) * texels;
    int i = int(u), j = int(v);
    if (unsigned(i) >= dim - 1 || unsigned(j) >= dim - 1)
        return 0;
    const float *q = ocean.data() + i + j * dim;
    return mixf(mixf(q[0], q[1], u - i), mixf(q[dim], q[dim + 1], u - i), v - j);
}
static int sprayBegin;
static void spindrift(int i) {
    Rng g{813u + unsigned(i)};
    V3 c = first + interval * i;
    for (int k = 0; k < (i < 2 ? 340 : 105); k++) {
        float a = g.f() * tau;
        V3 w = c + spoke(a, 9.69f);
        float h = wave(w.x, w.z);
        float spread = (.2f + sq(g.f())) * sm(-.38f, 1.12f, h);
        for (int j = 0; j < 32 * spread; j++) {
            float angle = a + (g.f() - g.f()) * .1f;
            float d = 9.66f + (g.f() - g.f()) * .69f;
            V3 p = c + spoke(angle, d);
            float lift = (.19f + sq(g.f()) * .96f) * spread;
            p.y = wave(p.x, p.z) + lift;
            p += spoke(angle, lift * .61f) + v3(lift * .63f, 0, 0);
            float radius = .006f + .022f * sq(g.f());
            glow(mix(cool, ice, .65f * g.f()) * (.82f + 5.4f * sq(g.f())));
            rcone(p, p + v3(radius, radius * 1.81f, 0), radius, .003f);
        }
        if (h > .56f && g.f() < .14f) {
            float start = a;
            V3 p = w + up(h + .046f);
            for (int j = 1; j < 19; j++) {
                float t = j / 18.f;
                V3 q = c + spoke(start + t * .39f, 9.69f + .1f * t);
                q.y = mixf(h, .6f, t) + .047f;
                glow(cool * 1.7f * (1 - t));
                rcone(p, q, .013f, .013f);
                p = q;
            }
        }
    }
}
static void build_scene() {
    set_camera(v3(0, 18.1f, 0), v3(0, 18.1f - .079f, 1), 1.19f);
    float tilt = -.065f;
    cam.right = cam.right * cosf(tilt) + cam.up * sinf(tilt);
    cam.up = cross(cam.fwd, cam.right);
    ocean.resize(dim * dim);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < dim; j++)
        for (int i = 0; i < dim; i++) {
            float x = float(i) / texels - halfSpan, z = float(j) / texels + nearEdge;
            ocean[i + j * dim] = height(x, z) * sm(218, 121, sqrlen(x, z));
        }
    for (int i = 0; i < stations; i++) {
        relay(i);
        if (i + 1 < stations)
            transmit(i);
    }
    sprayBegin = int(prims.size());
    for (int i = 0; i < 5; i++)
        spindrift(i);
}
// Bracket the first crossing from above the tallest breaker. Use the
// analytic intersection outside the displaced region.
static float seaHit(V3 d) {
    if (d.y >= 0)
        return 1200;
    float base = -cam.pos.y / d.y;
    if (base > 257)
        return base;
    float t = (4.2f - cam.pos.y) / d.y, dt = .1f;
    for (int i = 0; i < 214; i++) {
        V3 p = cam.pos + d * t;
        float dy = p.y - wave(p.x, p.z);
        if (dy < 0) {
            float lo = t - dt;
            for (int k = 0; k < 8; k++) {
                float mid = (lo + t) * .5f;
                V3 m = cam.pos + d * mid;
                if (m.y > wave(m.x, m.z))
                    lo = mid;
                else
                    t = mid;
            }
            return t;
        }
        dt = fmaxf(.023f, dy * .29f);
        t += dt;
    }
    return base;
}

#include "hops_light.h"
