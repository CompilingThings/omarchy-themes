// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The wave runs through the hot skin of the wall. The packet breaks into
// sprays of fragments which fly back out into the city.
#pragma once

static float BURST_LAMP = 1.5e4f, BURST_I = 1;
struct Impact {
    V3 p, cold;
    float size, radius, phase, energy;
    bool close;
};
static std::vector<Impact> impacts;

// Roll the expanding gas back on itself where it hits rising columns of flame.
static void roll(float &x, float &y, float cx, float cy, float radius, float turn) {
    float u = x - cx, v = y - cy;
    float k = 1 - (u * u + v * v) / (radius * radius);
    if (k <= 0)
        return;
    float a = turn * k * k;
    x = cx + cosf(a) * u - sinf(a) * v;
    y = cy + sinf(a) * u + cosf(a) * v;
}

// Light in the wake stretches out from the flash before catching in eddies.
static V3 vapour(const Impact &w, V3 p, float r) {
    float dx = fbm2(p.x * .11f, p.y * .12f, 5) - .48f;
    float dy = fbm2(p.x * .095f + 7, p.y * .1f - 5, 5) - .48f;
    float u = (p.x + dx * 4) / (r + 2), v = (p.y + dy * 4) / (r + 2);
    float gas = fbm2(u * 6 + r * .049f, v * 6 + r * .029f, 4);
    float fringe = fbm2(u * 13 + dy * 4, v * 13 - dx * 2, 4);
    float folds = sm(.43f, .72f, gas + fringe * .36f - .17f);
    float f = folds * sm(55, 13, r) * (.68f + .46f * v);
    V3 c = mix(w.cold, BMAG, sm(.33f, .66f, fringe));
    return c * (1.5f * f * (.35f + fringe));
}

// Emission along the leading edge of a pressure front. Turbulence in the flame
// tears holes in the rim. Wisps of cooler gas trail behind the bright knots.
static V3 shock(const Impact &w, float x, float y, float r, bool echo) {
    float phase = w.phase + (echo ? 6.2f : 0.f);
    float dr = r - w.radius * (echo ? 1.52f : 1.f);
    if (fabsf(dr) > 15)
        return {};
    float billow = fbm2(x * .094f + phase, y * .079f, 4) - .47f;
    float heat = fbm2(x * .12f, y * .12f + phase, 4);
    float crease = fbm2(x * .52f + phase + billow * 2, y * .42f + heat, 4) - .47f;
    float a = dr + billow * 14 + crease * 1.6f;
    float stress = fbm2(x * .047f + 4, y * .051f + phase, 3);
    float gas = sm(.31f, .66f, heat + crease * .3f) * sm(.21f, .47f, stress);
    float front = 1 / (1 + sq(a / (.13f + .46f * gas)));
    float wake = expf(-fabsf(a) * (a > 0 ? .74f : .23f));
    float folds = sm(.18f, .52f, heat + crease * .85f + .1f * billow);
    V3 fringe = echo ? F_MID : w.cold;
    V3 edge = mix(fringe, echo ? YELLOW : BMAG, gas);
    return (edge * (front * 2.8f) + fringe * (wake * folds * 1.38f)) *
           (gas * sm(15, 10, fabsf(dr)) * (echo ? .83f : 1));
}

static V3 impact_light(V3 d, float dist) {
    if (d.z >= -1.e-4f)
        return {};
    V3 light = {};
    for (const auto &w : impacts) {
        float t = (w.p.z - cam.pos.z) / d.z;
        if (t < 0 || t > dist + 9 * w.size)
            continue;
        V3 p = (cam.pos + d * t - w.p) / w.size;
        float r2 = p.x * p.x + p.y * p.y;
        if (r2 > sq(76.f))
            continue;
        float r = sqrtf(r2);
        // The shock follows the wall, but the plasma bulges toward the camera.
        // Use distance from the ray to the centre for the latter.
        V3 q = p - d * dot(d, p);
        float radius2 = dot(q, q);
        float u = p.x / (r + .12f), v = p.y / (r + .12f);
        float streaks = sm(.37f, .79f, fbm2(20 * u + w.phase, 20 * v, 3));
        float flare = expf(-fabsf(dot(q, cam.up)) * 2.f - r * .095f);
        V3 hot = mix(FG, w.cold, .25f);
        V3 core = hot * (55 / (3.5f + radius2) + flare * 5.f) +
                  w.cold * (expf(-r * .097f) * (streaks * streaks * 6 + .42f));
        V3 rim = {};
        if (w.close) {
            roll(p.x, p.y, -22, 21, 22, 1.08f);
            roll(p.x, p.y, -35, -9, 18, -.72f);
            roll(p.x, p.y, 13, 31, 15, -.99f);
            roll(p.x, p.y, 25, -18, 18, .95f);
            roll(p.x, p.y, -8, -27, 14, -.72f);
            roll(p.x, p.y, -12, 47, 18, -1.04f);
            roll(p.x, p.y, 44, 12, 19, 1.31f);
            float rr = len(p);
            rim = vapour(w, p, rr) + shock(w, p.x, p.y, rr, true) + shock(w, p.x, p.y, rr, false);
        } else
            rim = shock(w, p.x, p.y, r, false);
        light += (core + rim) * (w.energy * sm(76, 62, r) * sm(9, 2, (t - dist) / w.size));
    }
    return light;
}

static void burst(V3 p, V3 n, V3 col, uint32_t seed, float size = 1, float age = 0, int sparks = 90,
                  bool lit = true, float width = 1, float reach = 1, bool close = false) {
    Rng rng{seed * 191u + 7u};
    float energy = BURST_I * sq(1 - age);
    float radius = close ? 31.f : (17 + 10 * rng.f()) * (1 + .38f * age);
    V3 cold = deep(mix(col, MAGENTA, .82f));
    impacts.push_back({p, cold, size, radius, 31 * rng.f(), energy, close});
    AIR_LIGHT = impact_light;
    if (lit)
        lamp(p + n * 7, col * (BURST_LAMP * size * size * energy), -UP, -2, -2, 4);

    // Ejecta travel in families. Each shares a launch direction, crosswind and
    // fall, but its fragments leave the core at slightly different speeds.
    V3 side = cross(UP, n);
    int families = close ? 19 : 6 + int(4 * rng.f());
    for (int i = 0; i < families; i++) {
        float angle = 2 * PI * (i + rng.f()) / families;
        float spread = .06f + .36f * rng.f();
        float push = .04f + .62f * sq(rng.f());
        float bend = (rng.f() - .5f) * .52f;
        float gravity = .12f + .22f * rng.f() + .18f * age;
        float range = (20 + 42 * rng.f()) * size * reach;
        int count = std::max(3, int((.5f + .84f * rng.f()) * sparks / families));
        for (int j = 0; j < count; j++) {
            float a = angle + spread * (rng.f() - .5f);
            V3 tangent = side * cosf(a) + UP * sinf(a);
            V3 velocity = norm(tangent + n * (push + rng.f() * .21f) + UP * .13f);
            V3 drift = cross(n, tangent) * (bend + .14f * (rng.f() - .5f)) - UP * gravity;
            float length = range * (j == 0 ? 1.f : .19f + .85f * sq(rng.f()));
            float fall = -(velocity.y + drift.y);
            if (fall > 0)
                length = fminf(length, (p.y - 12) / fall);
            if (length <= 1)
                continue;
            auto path = [&](float t) { return p + (velocity + drift * t) * (length * t); };
            float r = (.13f + .26f * sq(rng.f())) * width * size;
            bool trailer = j > 1 && rng.f() < .59f;
            float start = trailer ? .68f + .29f * rng.f() : .04f + .46f * age;
            float gain = (1.6f + 4.5f * rng.f()) * energy;
            V3 tint = mix(cold, F_HOT, rng.f());
            V3 end = mix(F_DARK, F_MID, rng.f());
            int steps = trailer ? 3 : close ? 22 : 8;
            V3 prev = path(start);
            float thickness = trailer ? .08f : 1.f;
            for (int k = 1; k <= steps; k++) {
                float f = k / float(steps), t = mixf(start, 1, f);
                V3 point = path(t);
                V3 heat = mix(mix(FG, tint, .38f), tint, sm(.05f, .54f, t));
                heat = mix(heat, end, sm(.57f, 1.f, t));
                float tip = trailer ? f : 1 - .8f * f;
                gl(heat * (gain * (trailer ? f : 1 - .68f * t)));
                rcone(prev, point, r * thickness, r * tip);
                prev = point;
                thickness = tip;
            }
            if (trailer || j == 0) {
                // A hot leading chip, then its smaller tumbling splinters.
                V3 axis = norm(velocity + drift * 2);
                V3 a1 = perp(axis), a2 = cross(axis, a1);
                float radius = r * (1.2f + 1.7f * rng.f());
                gl(mix(YELLOW, FG, rng.f()) * (gain * 2));
                rcone(prev - axis * (radius * 1.9f), prev, radius * .6f, radius);
                int pieces = close ? 2 + int(5 * rng.f()) : 1;
                for (int k = 0; k < pieces; k++) {
                    V3 scatter = a1 * (rng.f() - .5f) + a2 * (rng.f() - .5f);
                    V3 chip = prev + (scatter * 3 - axis * (rng.f() * 6)) * radius;
                    float w = radius * (.12f + .4f * rng.f());
                    gl(mix(ORANGE, FG, rng.f()) * gain);
                    boxF(chip, v3(w * 1.8f, w, w * .46f), axis, a1, a2);
                }
            }
        }
    }
}
