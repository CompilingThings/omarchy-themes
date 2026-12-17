// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "ping_common.h"

static const V3 keep = {7, 0, 54};
static const V3 cobalt = aqua * v3(.68f, .74f, 1.85f);
static const V3 flash = violet * v3(1.54f, .97f, 1.1f);
static const V3 core = emerald * v3(1, 1, .98f);
static const V3 arc = BRIGHT_MAGENTA * v3(1.1f, .57f, 1.9f);
static const V3 pinnacle = keep + up(25.8f);

struct Breaker {
    float x, z, radius, h, center, spread, width;
    float lip(float t) const { return h * (.17f + .83f * bell((t - center) / spread)); }
    float edge(float t) const { return x - copysignf(sqrtf(fmaxf(0, sq(radius) - sq(t - z))), x); }
};
static const Breaker walls[] = {{-78, 31, 62, 17.36f, 31, 13, 1},
                                {58, 47, 38, 13.8f, 45, 14, .92f},
                                {98, 68, 55, 31.42f, 67, 24, 1.8f},
                                {-103, 73, 58, 20, 74, 18, 1.6f}};
struct Source {
    float x, z, first, spacing, strength;
    float phase(float x0, float z0) const { return (sqrlen(x0 - x, z0 - z) - first) / spacing; }
};
static const Source sources[] = {{7, 54, 13.7f, 6.6f, 1},
                                 {-49, 42, 42, 10.8f, .72f},
                                 {55, 62, 44, 9.2f, .76f},
                                 {27, -56, 70, 13.4f, .47f}};
static float distanceToFront(float phase) {
    return fr(phase + .5f) - .5f;
}

// First build the sea in material coordinates. The steep fronts are offset
// horizontally as a function of height, turning the lips over the trough.
static float profile(float u) {
    return u > 0 ? .7f * bell(u * .67f) + .3f * bell(u * .154f) : bell(u * .126f);
}
static float tide(float x, float z) {
    float rough = fbm2(.43f * x, z * .72f, 5) - .5f;
    float chop = fbm2(.22f * x + .4f * rough, .28f * z + 1.1f * rough, 4) - .48f;
    float y = .49f * rough + 1.01f * chop + .13f * (n2(2 * x, 5 * z) - .5f);
    float surf = 0;
    for (auto &w : walls) {
        float q = (sqrlen(x - w.x, z - w.z) - w.radius) / w.width;
        if (q < -24 || q > 18)
            continue;
        float u = q + .82f * chop + .46f * rough;

        surf += w.lip(z) * profile(u) * (1 + .12f * chop + .08f * rough);
    }
    float j = 0;
    for (auto &w : sources) {
        float a = w.phase(x, z);
        float q = distanceToFront(a + .035f * chop + .031f * rough);
        float amp = w.strength * sm(-1, 0, a) * sm(6, 4.9f, a);
        j += amp * (.79f * bell(q * 14) + .51f * bell(q * 5) - .29f);
    }
    return y + surf + j * (.56f + .51f * rough);
}
static const int size = 4096;
static const float step = 1.f / 24;
static std::vector<float> crossSea;
static float shift(float x, float y, float z) {
    if (y < .5f)
        return 0;
    float a = fminf(1000, y * 24), b = z * 24;
    int i = int(a), j = int(b);
    const float *r = &crossSea[j * 1024 + i];
    float wind = mixf(mixf(r[0], r[1], a - i), mixf(r[1024], r[1025], a - i), b - j);
    float tilt = (x < 0 ? .038f : -.015f) * sq(fminf(25, fmaxf(0, y - 3.5f)));
    return tilt + (1.15f + .14f * fabsf(tilt)) * wind * sm(.5f, 4, y);
}
static std::vector<float> height, ceiling;
static void surface() {
    crossSea.resize(1024 * size);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < size; j++) {
        for (int i = 0; i < 1024; i++) {
            float z = j * step, y = i * step;
            float a = fbm2(z * .62f, y * .19f, 4) - .46f;
            float b = fbm2(z * .75f + a * 1.32f, y * .71f + a * .92f, 6) - .49f;
            crossSea[j * 1024 + i] = .74f * a + .52f * b;
        }
    }
    height.resize(size * size);
    ceiling.resize(size * size);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < size; j++)
        for (int i = 0; i < size; i++)
            height[j * size + i] = tide((i - size / 2) * step, j * step);
    // An upper bound over a two metre interval lets rays cross the void
    // between fronts quickly without stepping past a narrow ridge.
    std::vector<float> strip(size * size);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < size; j++)
        for (int i = 0; i < size; i++) {
            float top = -20;
            for (int k = std::max(0, i - 30); k <= std::min(size - 1, i + 30); k++)
                top = fmaxf(top, height[j * size + k]);
            strip[j * size + i] = top;
        }
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < size - 48; j++)
        for (int i = 0; i < size; i++) {
            float top = -20;
            for (int k = 0; k <= 47; k++)
                top = fmaxf(top, strip[(j + k) * size + i]);
            ceiling[j * size + i] = top;
        }
}
static float readHeight(float x, float z) {
    float a = x / step + size * .5f, b = z / step;
    int i = floorf(a), j = floorf(b);
    if (unsigned(i) >= size - 1 || unsigned(j) >= size - 1)
        return 0;
    const float *r = &height[j * size + i];
    return mixf(mixf(r[0], r[1], a - i), mixf(r[size], r[size + 1], a - i), b - j);
}
static float hitSea(V3 d) {
    float u = d.x / d.z, v = d.y / d.z;
    float speed = 1.05f + fabsf(u) + fabsf(v) * (u < 0 ? 1.9f : .76f);
    float z = 3;
    while (z < 115) {
        float y = cam.pos.y + v * z;
        if (y > 40)
            break;
        float x = u * z - shift(u, y, z);
        int i = int(x / step + size * .5f);
        if (unsigned(i) >= size - 1)
            break;
        if (y - fmaxf(-v * 1.84f, 0.f) > ceiling[int(z / step) * size + i]) {
            z += fminf(1.84f, .52f / (speed - 1.f));
            continue;
        }
        if (y <= readHeight(x, z)) {
            float lo = z - .076f, hi = z;
            for (int k = 0; k < 10; k++) {
                float a = (lo + hi) * .5f, b = cam.pos.y + v * a;
                if (b > readHeight(u * a - shift(u, b, a), a))
                    lo = a;
                else
                    hi = a;
            }
            return hi / d.z;
        }
        z += .076f / speed;
    }
    return 1000;
}

// A nested battery of sea gates carries the central lightning mast.
static void citadel() {
    Rng rng{4041};
    auto metal = [&](float factor) { pen(METAL, steel * factor); };
    auto slab = [&](float y, float r, float h) { cyl(keep + up(y), keep + up(y + h), r); };
    for (int i = 0; i < 4; i++) {
        float r = 13 - i * 2.86f, y = i * 3.33f;
        float h = 3.46f;
        metal(.6f);
        slab(y - .5f, r - .9f, h + .5f);
        int sides = 36 - 6 * i;
        for (int j = 0; j < sides; j++) {
            float a = j * tau / sides + .19f * i - .04f;
            V3 u = spoke(a, 1), v = spoke(a + PI * .5f, 1);
            float wid = r * tanf(PI / sides);
            float f = rng.f();
            auto stepBlock = [&](float radius, float base, float d, float ht, float w) {
                boxY(keep + u * radius + up(y + base), v3(d, ht, w * wid), a);
            };
            pen(CITY, steel * (.29f + .5f * f));
            penEmis = cobalt * (.36f + .77f * f);
            stepBlock(r - .98f, 1.38f, 1.1f, 2, .992f);
            metal(.73f);
            stepBlock(r, 3.36f, .39f, .17f, 1.02f);
            glow(cobalt * (.32f + f * 1.97f));
            stepBlock(r + .13f, 3.04f, .072f, .043f, .83f);
            for (float s : {-1.f, 1.f}) {
                V3 p = keep + u * (r + .14f) + up(y + 3.68f) + v * (s * .91f * wid);
                V3 q = p + u * 1.26f - up(4.2f);
                metal(.68f);
                beam(p, q, .21f, .11f);
                metal(.37f);
                beam(p + u * .2f, q + u * .2f, .075f, .097f);
                glow(cobalt * (.4f + f));
                beam(p + u * .288f, mix(p, q, .36f) + u * .288f, .02f, .024f);
            }
            for (int k = 0; k < 6; k++) {
                metal(.62f);
                V3 p =
                    keep + u * (r - .32f - rng.f() * .82f) + v * ((rng.f() - .5f) * wid * 1.58f) + up(y + h);
                boxY(p, v3(.22f, .1f + .34f * rng.f(), .14f), a);
                if (rng.f() < .25f) {
                    V3 tip = p + up(.62f + 1.86f * rng.f());
                    cyl(p, tip, .037f);
                    glow(cobalt * 2.2f);
                    sph(tip, .064f);
                }
            }
        }
    }
    for (int j = 0; j < 10; j++) {
        float a = tau * j / 10 + .15f;
        V3 p = keep + spoke(a, 9.8f);
        float h = 7 + 3.4f * rng.f() + 3.f * fabsf(cosf(a));
        for (int k = 0; k < 4; k++) {
            V3 offset = spoke(a, .47f * k);
            pen(CITY, steel * .54f);
            penEmis = BLUE * (1.65f * rng.f());
            float high = h - k * .91f;
            boxY(p + offset + up(.5f * high), v3(.48f, high * .5f, 1.2f - k * .14f), a);
            metal(.8f);
            boxY(p + offset + up(high), v3(.57f, .13f, 1.27f - k * .14f), a);
            glow(cobalt * (.32f + 1.21f * rng.f()));
            boxY(p + offset + up(high - .3f), v3(.498f, .052f, 1.222f - k * .14f), a);
        }
        for (int k = -2; k <= 2; k++) {
            V3 b = p + spoke(a + PI * .5f, k * .39f) + up(h - .35f);
            V3 t = b + up(.88f + 2.76f * rng.f());
            metal(.76f);
            rcone(b, t, .085f, .044f);
            glow(cobalt * 3);
            sph(t, .07f);
        }
    }
    metal(.37f);
    slab(10.8f, 2.72f, 7.5f);
    for (int j = 0; j < 28; j++) {
        float y = 13.3f + j * .34f;
        float r = 1.f + 2.47f * sq(1 - j / 28.f);
        metal(.79f);
        slab(y, r, .26f);
        glow(cobalt * (.38f + 1.42f * rng.f()));
        slab(y + .256f, r - .061f, .084f);
    }
    for (int k = 0; k < 10; k++) {
        float a = tau * k / 10 + .077f;
        V3 u = spoke(a, 1);
        V3 p = keep + u * 4.5f + up(10.5f);
        V3 mid = keep + u * 2.2f + up(18.4f);
        V3 q = keep + u * (1.26f + .36f * rng.f()) + up(21 + 3 * rng.f());
        pen(CITY, steel * .46f);
        penEmis = BLUE * .76f;
        beam(p, mid, .53f, .42f);
        beam(mid, q, .43f, .38f);
        metal(.66f);
        boxY(mid, v3(.53f, .3f, .48f), a);
        cyl(q - up(1), q + up(1.08f), .087f);
        glow(cobalt * 2.67f);
        rcone(p + u * .58f, mid + u * .58f, .047f, .047f);
        rcone(mid + u * .48f, q + u * .48f, .035f, .035f);
        sph(q + up(1.08f), .08f);
    }
    // Masts, communication galleries and armored cable runs.
    for (int i = 0; i < 12; i++) {
        float a = tau * i / 12 + .096f;
        V3 u = spoke(a, 1), v = spoke(a + PI * .5f, 1);
        float h = 10.6f + 5.f * sq(rng.f());
        V3 base = keep + u * 6.6f;
        pen(CITY, steel * (.42f + rng.f() * .74f));
        penEmis = cobalt * .85f;
        boxY(base + up(h * .5f), v3(.8f, h * .5f, .74f), a);
        for (int j = 0; j < 6; j++) {
            float w = .92f + .18f * sin(j * .8f);
            V3 p = base + up(h - j * .28f);
            metal(.96f);
            boxY(p, v3(w, .09f, w * .91f), a);
            glow(mix(BRIGHT_BLUE, cobalt, rng.f()) * .91f);
            boxY(p - up(.12f), v3(w - .052f, .033f, (w - .062f) * .91f), a);
        }
        for (int j = -1; j <= 1; j++) {
            V3 p = base + v * (.33f * j) + up(h);
            V3 tip = p + up(.5f + 2.85f * sq(rng.f()));
            metal(.84f);
            cyl(p, tip, .053f);
            glow(cobalt * 1.7f);
            sph(tip, .078f);
        }
        V3 p = keep + u * 12.9f;
        for (int j = -2; j <= 2; j++) {
            V3 b = p + v * (.17f * j) + up(1.1f);
            V3 end = base + up(h - 2.11f) + v * (.17f * j);
            V3 last = b;
            metal(.74f);
            if (j == 0 && i % 3 != 0)
                glow(cobalt * .82f);
            for (int k = 1; k <= 12; k++) {
                float t = k / 12.f;
                V3 q = mix(b, end, t) + u * (3.89f * t * (1 - t));
                rcone(last, q, .066f, .066f);
                last = q;
            }
        }
    }
    glow(cobalt * 4.5f);
    cyl(keep + up(21), pinnacle, .25f);
    glow(ice * 9);
    sph(pinnacle, .31f);
    flare(pinnacle, arc, .91f, 2.42f);
    flare(keep + v3(-5, 10.1f, -9), aqua, .49f, .61f);
    flare(keep + v3(8.22f, 8.6f, -8.3f), cobalt, .31f, .52f);
}

// Start with a continuous branching skeleton. Each channel forks again
// at the displaced midpoint. Its width and charge decay toward its tip.
static void channel(V3 a, V3 b, float width, float gain, float end, int n, Rng &g) {
    if (n == 0) {
        glow(arc * (gain * (.75f + .5f * g.f())));
        rcone(a, b, width, width);
        return;
    }
    V3 v = b - a;
    V3 m = a + v * (.39f + .22f * g.f());
    float jitter = (n < 4 ? .27f : .15f) * len(v);
    m += v3(g.f() - g.f(), g.f() - g.f(), g.f() - g.f()) * jitter;
    float energy = mixf(gain, end, .46f);
    channel(a, m, width, gain, energy, n - 1, g);
    channel(m, b, width, energy, end, n - 1, g);
    if (n > 2 && g.f() < .31f && energy > .6f) {
        float k = g.f() > .5f ? 1 : -1;
        V3 tip = m + v * (.11f + .3f * g.f()) + v3(-v.y * k, v.x * k, 0) * (.21f + .34f * g.f());
        channel(m, tip, width * .46f, energy * .56f, 0, n - 1, g);
    }
}
static void storm() {
    Rng g{762};
    V3 a = {1.2f, 28, 56}, b = {-3.6f, 29.6f, 58}, c = {-8.3f, 34, 61}, d = {-17, 36, 64};
    channel(pinnacle, a, .071f, 14, 12, 6, g);
    channel(a, b, .056f, 12, 13, 6, g);
    channel(b, c, .054f, 13, 9, 6, g);
    channel(c, d, .047f, 9, 6, 7, g);
    channel(d, {-32, 38, 68}, .032f, 6, 0, 8, g);
    channel(a, {-21, 14, 57}, .022f, 7, 0, 8, g);
    channel(b, {-24, 30, 61}, .031f, 7, 0, 9, g);
    channel(c, {-5, 39, 67}, .019f, 4, 0, 7, g);
    V3 e = {20.3f, 29.1f, 60}, f = {33, 36, 68};
    channel(pinnacle, e, .044f, 9, 10, 8, g);
    channel(e, f, .031f, 10, 4, 8, g);
    channel(f, {52, 36.8f, 76}, .022f, 4, 0, 8, g);
    channel(e, {29.5f, 14, 73}, .021f, 6, 0, 8, g);
    channel({23, 5, 78}, {72, 40, 76}, .045f, 13, 0, 9, g);
    flare(b, arc, .47f, .65f);
    flare(e, arc, .41f, .29f);
}

// Fragments of the collision fly forward from individual sections of the curl.
static void froth() {
    Rng g{676};
    Rng droplets{4076};
    for (auto &w : walls) {
        for (int i = 0; i < 680; i++) {
            float t = w.center + (g.f() - .5f) * w.spread * 2.15f;
            float x = w.edge(t);
            float h = readHeight(x, t);
            float sign = x < 0 ? 1 : -1;
            float power = .09f + .84f * sq(g.f());
            if (g.f() < .22f) {
                for (int k = 0; k < 8; k++) {
                    float z = t + (g.f() - .5f) * .62f;
                    V3 p = v3(x + shift(x, h, z), h, z);
                    float lift = (1.7f + 2.1f * g.f()) * power;
                    float reach = (2.1f + 3.71f * g.f()) * power;
                    float drop = lift * .51f + 3.45f * g.f();
                    float span = (g.f() - .5f) * 1.9f;
                    float thickness = .005f + .014f * sq(g.f());
                    float heat = .26f + 2.53f * sq(g.f());
                    float split = .13f + .51f * sq(droplets.f());
                    V3 prev = p;
                    for (int j = 1; j <= 18; j++) {
                        float u = j / 18.f;
                        V3 q = p + v3(sign * reach * u, (lift - drop * u) * u, span * u);
                        float atomized = sm(split * .4f, split + .22f, u);
                        V3 light = mix(ice, core, u) * (heat * sm(1.03f, .24f, u));
                        if (atomized < 1) {
                            glow(light * (1 - atomized));
                            float r = thickness * (1.29f - .94f * u) * (.52f + .84f * droplets.f());
                            rcone(prev, q, r, r * .91f);
                        }
                        // Once the jet separates, the drops retain its velocity
                        // but spread out in the crosswind.
                        for (int n = 0; n < 3 && atomized > 0; ++n) {
                            V3 wind = v3(droplets.f() - .5f, droplets.f() - .5f, droplets.f() - .5f);
                            V3 b = mix(prev, q, droplets.f()) + wind * ((.18f + .37f * u) * atomized);
                            float r = thickness * (.41f + .91f * sq(droplets.f()));
                            glow(light * (atomized * (.38f + 1.21f * droplets.f())));
                            rcone(b, b + (q - prev) * (.05f + .22f * droplets.f()), r, .55f * r);
                        }
                        prev = q;
                    }
                    float r = thickness * (.56f + 1.62f * g.f());
                    glow(mix(ice, core, g.f()) * (.4f + heat));
                    sph(prev, r);
                }
            }
            for (int j = 0; j < 39 * power; j++) {
                float z = t + .62f * (g.f() - g.f());
                float u = g.f();
                float dy = (.34f + 2.2f * power) * (2.3f * u - 2.6f * u * u);
                float dx = sign * power * (.78f + .31f * g.f()) * u * 3.62f;
                V3 p = v3(x + shift(x, h, z) + dx, h + dy, z);
                p += v3(g.f() - g.f(), g.f() - g.f(), g.f() - g.f()) * (.13f + u * .62f);
                float r = .004f + .013f * sq(g.f());
                glow(mix(emerald, ice, g.f()) * (.11f + 2.64f * sq(g.f())));
                if (g.f() < .57f)
                    rcone(p, p + v3(sign * r * 3.1f, r * (1 - u * 2) * 4.1f, 0), r, r * .41f);
                else
                    sph(p, r);
            }
        }
    }
}

// The curved wave trains have a displaced crest, an electrical discharge
// and interrupted filaments carried out of the trough and up the walls.
enum { TRAIL = LAMP + 1 };
static void echoes() {
    Rng g{752};
    for (auto &w : sources) {
        bool home = w.x == keep.x;
        for (int j = 0; j < 6; j++) {
            float radius = w.first + j * w.spacing;
            for (int k = 0; k < (home ? 5 : 3); k++) {
                float offset = (g.f() - .51f) * .89f;
                float r = radius + (k == 0 ? 0 : offset);
                float h = (k == 0 ? .89f : .41f + g.f() * 1.13f) + (home ? .46f : 0);
                float width = (k == 0 ? .017f : .004f + .014f * g.f()) * (home ? 1.36f : .74f);
                float strength = (k == 0 ? 2.2f : 1.76f * sq(g.f())) * (home ? 2.1f : .84f);
                V3 p{}, lastGlow{};
                int count = int(tau * r * 8);
                for (int i = 0; i <= count; i++) {
                    float a = tau * i / count;
                    V3 q = v3(w.x, h, w.z) + spoke(a, r);
                    if (q.z < 7 || q.z > 97 || fabsf(q.x) > .96f * q.z) {
                        p = {};
                        continue;
                    }
                    float margin = 100;
                    for (auto &wall : walls) {
                        float d = (sqrlen(q.x - wall.x, q.z - wall.z) - wall.radius) / wall.width;
                        margin = fminf(d, margin);
                        if (d < 0)
                            q.y = -100;
                        if (d > 0)
                            q.y += wall.lip(q.z) * profile(d * .79f);
                    }
                    if (q.y <= 0) {
                        p = {};
                        continue;
                    }
                    q.x += (q.x < 0 ? .038f : -.015f) * sq(fmaxf(0, q.y - 3.5f));
                    float swash = sm(1.3f, 3.8f, q.y);
                    q.x += (q.x < 0 ? .46f : -.46f) * swash;
                    float bright = sm(.28f, .77f, fbm2(q.x * .26f, q.z * .27f, 3));
                    float pulse = fr(a * 17 / tau + .73f * j + .27f * k);
                    float fade = k == 0 ? .47f + .85f * bright : sm(0, .22f, pulse) * sm(.92f, .59f, pulse);
                    fade *= sm(0, k == 0 ? .73f : 1.86f, margin) * sm(10, 16, q.z);
                    fade *= sm(.71f, .24f, swash * sm(42, 57, q.z));
                    float lum = strength * fade * (.61f + .65f * bright);
                    if (p.z > 0 && (fade > 0 || lastGlow.y > 0)) {
                        pen(TRAIL, lastGlow);
                        penEmis = core * lum;
                        rcone(p, q, width, width);
                        if (k == 0 && g.f() < .53f) {
                            int num = int((2 + 9 * bright) * g.f());
                            for (int m = 0; m < num; m++) {
                                V3 b =
                                    p + v3(g.f() - g.f(), g.f() - .4f, g.f() - g.f()) * (.33f + .41f * swash);
                                float size = .008f + .017f * g.f();
                                glow(mix(ice, core, g.f()) * (.21f + 1.7f * lum));
                                rcone(b, b + up(size * (1 + 2 * swash)), size, size * .37f);
                            }
                        }
                    }
                    p = q;
                    lastGlow = core * lum;
                }
            }
        }
    }
}
static int firstPacket;
static void build_scene() {
    set_camera({0, 6.52f, 0}, {0, 6.63f, 1}, 1.08f);
    float roll = .073f;
    cam.right = cam.right * cosf(roll) + cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    EXPOSURE = .69f;
    surface();
    citadel();
    storm();
    firstPacket = prims.size();
    echoes();
    froth();
}
static V3 cloudLight(V3 d) {
    float x = d.x / d.z, y = d.y / d.z;
    float a = fbm2(x * 2 + .47f * y, 5 * y + 14, 6);
    float b = fbm2(x * 6 + 1.25f * a, 12 * y - .71f * a, 7);
    float c = fbm2(x * 12 + 2 * b, 18 * y + 1.72f * b, 8);
    float f = fbm2(x * 48 + 2.34f * c, 42 * y + 4 * c, 5);
    float depth = .32f * a + .38f * b + .22f * c + .08f * f;
    float front = sm(.61f, .32f, depth);
    float spot = bell(x * 4.7f) * bell((y - .41f) * 6) + .72f * bell((x - .49f) * 6) * bell((y - .37f) * 6);
    float ray = spike((x - .15f) * 7) * spike((y - .38f) * 6);
    V3 sky = BACKGROUND * .79f + dusk * (.007f + .072f * front);
    sky += flash * ((.24f + 2.2f * front) * spot * (.18f + front));
    sky += arc * (ray * (.045f + .45f * front));
    sky += violet * (.19f * bell((y - .28f) * 5) * (.12f + front));
    sky += flash * (.22f * bell((y - .04f) * 12) * (.49f + 1.8f * front));
    sky += dusk * (.14f * bell(y * 13) * (.52f + front));
    return sky;
}
static V3 structure(Hit h, V3 d) {
    V3 p = cam.pos + d * h.t;
    auto &b = prims[h.id];
    if (b.mat == LAMP)
        return b.emis;
    V3 n = h.n;
    V3 l = norm(pinnacle - p);
    float rim = sq(1 - sat(-dot(n, d)));
    float top = .13f + .98f * sat(dot(n, l));
    float s = sm(11, 1, p.y), sky = sat(dot(n, norm(v3(-1, .4f, 1))));
    V3 light = BLUE * (.14f + .13f * n.y) + arc * (.58f * top + .98f * sky + .66f * rim) + core * (.83f * s);
    if (trace_prims(p + n * .003f, l, .002f, len(pinnacle - p) - 1, nullptr, true))
        light *= .46f;
    float gloss = fbm3(p * v3(6, 2, 6), 3);
    float wet = sm(.4f, .79f, gloss);
    V3 c = b.col * light * (.78f + .42f * gloss);
    V3 reflected = d - n * (2 * dot(n, d));
    c += arc * (sat(dot(reflected, l)) * rim * (.05f + .11f * wet));
    c += cobalt * (wet * rim * .064f);

    if (b.type == BOX) {
        V3 q = h.lp, e = b.h - v3(fabsf(q.x), fabsf(q.y), fabsf(q.z));
        float u = h.face % 3 == 0 ? q.z : q.x, v = h.face % 3 == 1 ? q.z : q.y;
        float dist = h.face % 3 == 0 ? fminf(e.z, e.y) : h.face % 3 == 1 ? fminf(e.x, e.z) : fminf(e.x, e.y);
        float a = u * 2.31f + 5.6f, f = v * 3.7f;
        float m = h3(floorf(a), floorf(f), b.seed);
        c *= .62f + .69f * m;
        c += light * (.086f * sm(.021f, 0, dist));
        c *= .53f + .47f * sm(0, .042f, fminf(fr(a), fr(f)));
        if (b.mat == CITY && fabsf(n.y) < .31f) {
            float shutter = h2(floorf(f), b.seed);
            c *= .54f + .46f * sm(.035f, .087f, fr(f));
            if (fr(a) < .58f && fr(f) < .28f && m > .49f) {
                float bay = sm(.046f, .01f, fabsf(fr(a) - .29f));
                c += b.emis * ((.31f + m * 1.34f) * (.19f + shutter * 1.3f) * (1 - .72f * bay));
            }
            if (fr(f) > .86f && m > .32f)
                c += light * (.094f * sm(.86f, 1, fr(f)) * shutter);
        } else {
            c += light * (.104f * sm(.034f, .007f, fabsf(fr(f) - .2f)) * sm(.6f, .87f, m));
        }
    }
    return c;
}
static V3 water(V3 p, V3 d) {
    float y = p.y, z = p.z, x = p.x - shift(p.x, y, z);
    float e = .041f;
    float dx = (readHeight(x - e, z) - readHeight(x + e, z)) / (2 * e);
    float dz = (readHeight(x, z - e) - readHeight(x, z + e)) / (2 * e);
    dz -= dx * (shift(x, y, z + e) - shift(x, y, z - e)) / (2 * e);
    float n = fbm2(p.x * .52f + y * .84f, z * .76f, 5);
    float m = fbm2(p.x * 1.6f + y * 1.2f + 2 * n, z * 3.1f + 3 * n, 5);
    float f = fbm2(p.x * 6 + 5.5f * y + 2 * m, z * 9 + 3 * m, 5);
    float steep = sm(.9f, 4, y);
    float dy = 1 - dx * (shift(x, y + e, z) - shift(x, y - e, z)) / (2 * e);
    V3 normal = norm(v3(dx + .56f * (m - .5f), dy, dz + .87f * (f - .5f)));
    V3 ref = d - normal * (2 * dot(normal, d));
    float fres = sq(1 - sat(-dot(normal, d)));
    float sun = spike((ref.x - .12f) * 7) * spike((ref.y - .38f) * 6);
    float r = sqrlen(x - keep.x, z - keep.z);
    V3 c = ink * 3 + dusk * (.01f + .027f * n);
    c += violet * ((.027f + sun * .46f) * (.4f + fres));
    c += arc * (fres * sun * sun * .84f);
    // Partition the breaking foam by the displaced volume of each swell.
    // Where two fronts overlap, the shorter one only contributes its share.
    float wall = 0, weight = 0;
    for (auto &w : walls) {
        float q = sqrlen(x - w.x, z - w.z) - w.radius;
        float a = profile(q / w.width);
        float mass = a * w.lip(z);
        weight += mass;
        wall += mass * a;
    }
    wall *= sm(1, 5, y) / fmaxf(1, weight);
    wall *= 1 + .42f * (y - weight) / (1 + weight);

    // Wind combs narrow channels through the froth. Curl the local
    // coordinates first so the fine bubbles travel with these currents.
    float along = z + x * .51f;
    float cross = y + .66f * p.x + z * .29f;
    float drift = fbm2(along * .53f, cross * .42f, 5);
    float u = fbm2(along * 1.66f + drift * 2.66f, cross * .96f + n * .47f, 6);
    float v = fbm2(along * 6 + 4.3f * u + .84f * y, cross * 2.44f + m * 1.57f + u, 5);
    float l = fbm2(along * 24 + 6.2f * v + 1.8f * y, cross * 11.4f + 4.2f * m + f, 4);
    float stem = sm(.28f, .76f, u * .58f + v * .42f);
    float tip = sm(.39f, 1.12f, wall + .62f * (u - .5f));
    float foam = sm(.82f, 1.17f, wall + .49f * (v - .5f) + .32f * (l - .49f) + .41f * (u - .5f));
    float silk = sm(.59f, .9f, v + .6f * (l - .43f) + .61f * (f - .46f));
    c *= .67f + .93f * sq(v);
    c += aqua * (.036f * steep * stem * (1 + fres));
    c += core * (.59f * tip * stem + .15f * wall * stem + .46f * foam);
    c += ice * (foam * (.12f + 1.21f * silk + .69f * sq(l)));
    float foamEdge = sm(.74f, 1.f, wall + .36f * (v - .45f));
    c += core * (foamEdge * (.19f + 1.81f * sq(stem) + .74f * silk));
    c += ice * (foamEdge * stem * (.14f + silk * 2.51f));
    float streak = sm(.49f, .77f, fbm2(along * 24 + 2 * m, cross * 4 + 2 * u, 4));
    c += aqua * (.45f * streak * stem * tip);
    c += ice * (.89f * streak * stem * foamEdge);

    c += core * (steep * (.32f * silk + .18f * sq(l)) * stem);
    float heat = 0;
    for (auto &w : sources) {
        float ph = w.phase(p.x, z) + y * .074f;
        float q = distanceToFront(ph);
        float a = sm(-1, 0, ph) * sm(6, 4.9f, ph) * w.strength;
        float pulse = spike((q - .056f * (m - .46f) - .054f * (n - .49f)) * 96);
        float packet = spike((q - .089f) * 296) + spike((q + .12f) * 242) * .76f;
        float energy =
            (pulse * (.28f + sq(f) * 1.78f) + .41f * packet + .038f * spike(q * 11)) * (.09f + 1.16f * n);
        heat += energy * a;
    }
    c += core * (heat * (.19f + sm(.38f, .64f, m) * 1.16f) * sm(1, .15f, steep));
    c += ice * (.65f * sm(.89f, 1.8f, heat) * sm(1, .15f, steep));
    c += cobalt * (.22f * spike((r - 13) * .28f) * (.46f + fres));
    c += core * (.15f * spike(distanceToFront(sources[0].phase(x, z)) * 15) * sm(8, 2, y) * (.42f + fres));
    c += ice * (.29f * silk * stem * (.22f + fres));
    c += dusk * (.048f * spike((ref.x - .12f) * 7) * sm(1, -.1f, y));

    return c;
}
static V3 radiance(V3 d) {
    float t = hitSea(d);
    Hit h;
    V3 c, streak{};
    // Distant spray scatters the same green energy as the breaking lip.
    float x = d.x / d.z, y = d.y / d.z;
    float fall = bell((x + .36f) * 6.7f) * bell((y - .286f) * 8);
    float spill = bell((x + .23f) * 14) * bell((y - .184f) * 6);
    float right = bell((x - .51f) * 6.f) * bell((y - .32f) * 10);
    streak += core * ((.127f * fall + .072f * spill + .095f * right) * (.39f + fbm2(x * 15, y * 17, 5)));

    bool solid = false;
    V3 filament{};
    float z = .01f;
    for (int i = 0; i < 10 && trace_prims(cam.pos, d, z, t, &h, false); i++) {
        if (h.id < firstPacket) {
            solid = true;
            break;
        }
        auto &b = prims[h.id];
        V3 pulse = b.emis;
        if (b.mat == TRAIL)
            pulse = mix(b.col, b.emis, sat(h.lp.y / b.h.y));
        // Low rings disappear sooner than the spray above the fog.
        float clearance = sm(1, 8, cam.pos.y + h.t * d.y);
        pulse *= mixf(sm(84, 44, h.t), sm(112, 66, h.t), clearance);
        filament = {fmaxf(filament.x, pulse.x), fmaxf(filament.y, pulse.y), fmaxf(filament.z, pulse.z)};

        z = h.t + .002f;
    }
    streak += filament;
    if (solid) {
        t = h.t;
        c = structure(h, d);
    } else if (t < 900) {
        c = water(cam.pos + d * t, d);
    } else {
        return cloudLight(d) + scatter(d, t) + streak;
    }
    V3 p = cam.pos + d * t;
    float mist = fbm2(p.x * .15f, p.z * .24f, 5);
    float low = sm(9, .2f, p.y) * (.21f + mist);
    c += core * (low * .049f * sm(18, 43, t));
    c += cobalt * (sm(29, 46, t) * sm(81, 56, t) * sm(18, 0, p.y) * .036f * (.24f + mist));

    c = mix(c, flash * (.14f + .31f * mist), sm(40, 142, t) * .62f);
    float fog = sm(43, 83, t) * sm(9, -1, p.y);
    if (fog > 0)
        c = mix(c, cloudLight(d), fog);
    return c + scatter(d, t) + streak;
}
