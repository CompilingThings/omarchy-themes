// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Hard shade at ground level, bright almost yellow-green high in the canopy.
static void leaf(V3 a, V3 b, float w, V3 color, V3 normal = UP) {
    V3 axis = norm(b - a);
    V3 u = cross(axis, normal);
    if (dot(u, u) < .001f)
        u = perp(axis);
    else
        u = norm(u);
    pen(LEAF, color, .012, .91);
    Prim &p = prims[ell((a + b) * .5f, {w, len(b - a) * .5f, w * .12f})];
    p.U = u;
    p.Vv = axis;
    p.Wv = cross(u, axis);
}
static void garland(V3 top, float size, float spread = .14) {
    float a = roll(0, 7);
    V3 p = top;
    V3 U = radial(a);
    for (float h = .1; h <= size; h += roll(.105, .23)) {
        V3 q = top - UP * h + U * (.15f * sinf(a + h * 2.7f));
        pen(M_BARK, BARK);
        rcone(p, q, .014, .012);
        p = q;
        if (roll() < .1f) continue;
        V3 out = radial(a + h * 20);
        float r = spread * roll(.55, 1.5);
        leaf(q, q + out * r - UP * r * 1.7f, r * .53f, MOSS * roll(.73, 2.4), UP + out * .3f + jitter(.45));
    }
}
static void shrub(V3 c, float r, int count = 12) {
    V3 tone = mix(MOSS, GREEN * v3(1.55, 1.55, .36), roll());
    for (int i = 0; i < count; i++) {
        float a = roll(0, 6.3);
        V3 ap = c + jitter(.34f * r);
        V3 b = ap + (radial(a) * roll(.5f, 1.f) + UP * roll(.15, 1.15)) * r;
        leaf(ap, b, roll(.08, .25) * r, tone * roll(.53, 1.27), UP + jitter(.68));
    }
}
static void fern(V3 basepos, float size) {
    float phi = roll(0, 3);
    for (int i = 0; i < 8; i++) {
        V3 u = radial(phi + i * 2.4f), v = cross(u, UP);
        float R = size * roll(.72, 1.25), h = roll(.79, 1.67), w = roll(.63, 1.21);
        auto stem = [&](float t) {
            return basepos + (u * (t * (.6f + .4f * t) * w) + UP * (t * (h - .64f * t))) * R;
        };
        V3 p = basepos;
        V3 color = mix(MOSS, ACCENT * v3(1.23, 1.74, .45), roll(.1, 1));
        for (int j = 1; j <= 12; j++) {
            float t = j / 12.f;
            V3 q = stem(t);
            pen(LEAF, color, .018, .93);
            rcone(p, q, .008 * R, .006 * R);
            p = q;
            float l = .155f * R * sqrtf(fabsf(sinf(PI * t * .98f)));
            for (int s : {-1, 1}) {
                leaf(q, q + norm(stem(t + .02) - q) * (.12f * R) + v * (s * l) + UP * roll(-.045, .042) * R,
                     l * .214f, color * roll(.78, 1.25), UP + v * (s * .4f) + jitter(.29));
            }
        }
    }
}
static void wood(std::initializer_list<V3> p, std::initializer_list<float> r, int channels = 0,
                 V3 pulse = JADE) {
    spline_wood(p, r, pulse, channels, hsh(penSeed));
}
static void crown(V3 p, V3 dir, float radius, int depth) {
    V3 q = p + dir;
    if (depth <= 0) {
        pen(M_BARK, BARK);
        rcone(p, q, radius, .008);
        for (int j = 1; j <= 7; j++) {
            V3 u = mix(p, q, j / 7.f) + jitter(.078);
            V3 b = u + radial(roll(0, 6.3)) * roll(.27, .7) + UP * roll(-.13, .35);
            pen(M_BARK, BARK);
            rcone(u, b, .013, .004);
            shrub(b, roll(.25, .61), 10);
        }
        if (roll() < .115) garland(q, roll(.6f, 3.5f));
        return;
    }
    V3 mid = p + dir * roll(.38, .68) + jitter(.24);
    pen(M_BARK, BARK);
    rcone(p, mid, radius, radius * .83);
    rcone(mid, q, radius * .83, radius * .61);
    float phi = roll(0, 6.3);
    for (int j = 0; j < 3; j++) {
        V3 t = radial(phi + j * 2.1f);
        V3 b = dir * roll(.28, .68) + t * roll(1.2, 2.25) + UP * roll(-.25, .92);
        crown(j == 2 ? mid : q, b, radius * .54, depth - 1);
    }
}
