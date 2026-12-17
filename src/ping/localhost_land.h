// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

// Height and maximum-height pyramids for tracing the inside of the caldera.
namespace Land {
static constexpr int maxLevel = 9, size = 4096;
static constexpr float half = 54, cell = 2 * half / size;
static std::vector<float> map[maxLevel + 1];
static float height(float x, float z) {
    float r = sqrlen(x, z);
    float broad = fbm2(.14f * x + 19, .136f * z + 13, 5) - .47f;
    float ridge = fbm2(.72f * x + 6 * broad, .64f * z + 2 * broad, 6) - .48f;
    float chips = fbm2(x * 4, z * 4, 4) - .47f;
    float shore = r - 31 + broad * 4.8f + ridge * 1.61f + chips * .52f;
    float mouth = bell((x + 28) / 15) * sm(6, 23, z);
    float front = sm(-15, -35, z - .04f * x);
    float height = 32 + 17 * (n2(x * .104f, z * .082f) - .53f) + 17 * broad;
    float rise = mixf(height * (1 - .63f * mouth), 3.2f, front);
    float edge = shore + .42f * broad + .47f * ridge;
    float cuts = sinf(5 * (edge + broad)) * .14f + sinf(11 * edge) * .044f;
    float surface = rise * sm(.1f, 9.4f, edge + cuts);
    surface += fminf(4.f, .7f * shore + .38f) + ridge * .78f + .6f * chips;
    return surface - 1.05f - 56 * sm(44, 52, r) - 12 * front * sm(34, 42, r);
}
static void build() {
    map[0].resize(size * size);
#pragma omp parallel for
    for (int j = 0; j < size; ++j) {
        for (int i = 0; i < size; ++i) {
            float x = i * cell - half, z = j * cell - half;
            float s = x * x + z * z;
            map[0][j * size + i] = s < 28 * 28 || s > 53 * 53 ? -10 : height(x, z);
        }
    }
    for (int k = 1; k <= maxLevel; ++k) {
        int dim = size >> k;
        map[k].resize(dim * dim);
#pragma omp parallel for
        for (int j = 0; j < dim; ++j)
            for (int i = 0; i < dim; ++i) {
                const float *p = map[k - 1].data() + j * 4 * dim + 2 * i;
                float top = -100;
                for (int y = 0; y < 3 && 2 * j + y < dim * 2; y++)
                    for (int x = 0; x < 3 && 2 * i + x < dim * 2; x++)
                        top = fmaxf(top, p[y * 2 * dim + x]);
                map[k][j * dim + i] = top;
            }
    }
}
static float at(float x, float z) {
    float u = (x + half) / cell, v = (z + half) / cell;
    int i = (int)u, j = (int)v;
    if (unsigned(i) >= size - 1 || unsigned(j) >= size - 1)
        return -12;
    const float *p = map[0].data() + j * size + i;
    return mixf(mixf(*p, p[1], u - i), mixf(p[size], p[size + 1], u - i), v - j);
}
static V3 normal(float x, float z, float e = cell) {
    return norm(v3(at(x - e, z) - at(x + e, z), 2 * e, at(x, z - e) - at(x, z + e)));
}
// Traverse coarse cells until their highest point can reach the ray.
// Keep the boundary crossings in double precision to handle grazing rays.
static float hit(V3 o, V3 d, float limit) {
    double dx = d.x / cell, dz = d.z / cell;
    double x0 = (o.x + half) / cell, z0 = (o.z + half) / cell;
    double ix = 1 / dx, iz = 1 / dz;
    int sx = dx >= 0, sz = dz >= 0;
    double t = fmax(.001, (sz * -z0 + (1 - sz) * (size - z0)) * iz + .00003f);
    int level = 8;
    for (int step = 0; step < 512 && t < limit; ++step) {
        double x = x0 + dx * t, z = z0 + dz * t;
        if (x < 0 || z < 0 || x >= size || z >= size)
            break;
        int i = (int)x >> level, j = (int)z >> level;
        double end = fmin((((i + sx) << level) - x0) * ix, (((j + sz) << level) - z0) * iz) + .000025f;
        float y = o.y + d.y * (d.y < 0 ? end : t);
        float top = map[level][j * (size >> level) + i];
        if (y <= top && level > 1) {
            --level;
            continue;
        }
        if (y <= top) {
            float lo = t;
            for (int m = 0; m <= 5; ++m) {
                float hi = mixf(t, end, m * .2f);
                V3 a = o + d * hi;
                if (a.y <= at(a.x, a.z)) {
                    for (int b = 0; b < 6; ++b) {
                        float s = (lo + hi) * .5f;
                        V3 p = o + d * s;
                        if (p.y <= at(p.x, p.z))
                            hi = s;
                        else
                            lo = s;
                    }
                    return hi;
                }
                lo = hi;
            }
        }
        t = fmax(t + .00002, end);
        level = std::min(maxLevel, level + 1);
    }
    return 1.e5f;
}
} // namespace Land

static void stone(V3 p, float width, float height, Rng &g) {
    pen(FACET, BLUE * (.12f + .25f * g.f()));
    Prim &b = prims[boxY(p, v3(width, height, width * (.6f + g.f())), tau * g.f())];
    b.cut = 1;
    b.cutA = (g.f() - .5f) * 1.5f;
    b.cutB = (g.f() - .5f) * 1.4f;
}

static void fir(V3 p, float h, Rng &g) {
    Rng needles{hsh(g.s)};
    bool near = p.z < -13 && h > 1.34f;
    V3 axis = up(1) + spoke(tau * g.f(), .09f * g.f());
    pen(BARK, steel * .26f);
    rcone(p - up(.36f * h), p + axis * (.99f * h), h * .021f, h * .0011f);
    float shade = .45f + g.f() * .83f;
    int n = int(16 + h * 7);
    for (int j = 0; j < n; j++) {
        float t = .15f + .832f * j / n;
        V3 a = p + axis * (h * t);
        float s = (.14f + .86f * (1 - t)) * h * (.14f + .13f * g.f());
        V3 dir = spoke(j * 2.4f + .48f * g.f(), 1);
        V3 b = a + (dir - up(.21f + .28f * g.f())) * s;
        V3 color = mix(GREEN, BLUE, .58f) * (.041f + .132f * g.f()) * shade;
        pen(NEEDLES, color);
        rcone(a, b, s * (near ? .114f : .183f), s * .018f);
        int count = 3 + int(h * 1.33f);
        for (int k = 0; k < count; k++) {
            float u = (k + g.f()) / count;
            V3 c = mix(a, b, u);
            float w = s * (.48f - .31f * u) * (.64f + .83f * g.f());
            V3 v = dir * .4f + spoke(tau * g.f(), .66f) + up(.4f + g.f() * .84f);
            pen(NEEDLES, color);
            rcone(c, c + v * w, w * (near ? .127f : .21f), w * .012f);
            if (!near)
                continue;
            // Needle sprays catch the morning sky at the tips of the boughs.
            int sprays = int(7 + 12 * w);
            for (int m = 0; m < sprays; m++) {
                float f = (m + needles.f()) / sprays;
                V3 base = c + v * (w * f);
                float len = w * (.64f - .45f * f) * (.63f + .59f * needles.f());
                V3 tuft =
                    spoke(2.39f * m + .82f * needles.f(), .94f) + v * .31f + up(.06f + .72f * needles.f());
                pen(NEEDLES, color * (.34f + 1.07f * f + .58f * needles.f()));
                rcone(base, base + tuft * len, .133f * len, .007f * len);
            }
        }
    }
}
static void forest() {
    Rng g{46236};
    for (int j = 0; j < 18600; ++j) {
        float a = g.f() * tau;
        float r = 30.1f + 13.7f * sq(g.f());
        V3 p = spoke(a, r);
        p.y = Land::at(p.x, p.z);
        if (p.y < -.43f || p.z < -34)
            continue;
        V3 n = Land::normal(p.x, p.z, .25f);
        float s = .064f + .57f * sq(g.f()) * (p.y < 1 ? .72f : 1);
        if (n.y < .78f || g.f() < .36f)
            stone(p - up(.23f * s), s, s * (.6f + 1.3f * g.f()), g);
        if (n.y > .35f && p.y > .51f && p.y < 33 && r < 42 && g.f() < .58f) {
            float f = fbm2(.32f * p.x, .29f * p.z, 4);
            if (f > .43f)
                fir(p, (.86f + 3.59f * sq(g.f())) * (.52f + f), g);
        }
    }

    for (int j = 0; j < 34; j++) {
        V3 p = spoke(-2.18f - g.f() * .28f, 34.4f + 3 * g.f());
        p.y = Land::at(p.x, p.z);
        if (p.y > 0)
            fir(p, 1.1f + 5.7f * sq(g.f()), g);
    }
}
