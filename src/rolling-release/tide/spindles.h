// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace narrows {
// White water forms on the leading edge of an arm. Draw the suspended
// mist, droplet trails, and parcels from the same set of launch points.
static void whitewater(const Pool &pool, Rng &g) {
    for (int j = 0; j < 10; j++) {
        float phase = j * 2 * PI / 5 + (j > 4 ? .386f : 0);
        float start = 38 + g.f() * 95 + (j > 4 ? 57 : 0);
        float end = start + 54 + g.f() * 100;
        float width = 6 + 12 * g.f();
        float seed = g.f() * 19;
        float power = (j > 4 ? .55f : 1.23f) * (.73f + g.f());
        auto route = [&](float t, float delta) {
            float r = mixf(start, end, t);
            float a = phase + .14f * sinf(5 * t + seed) + delta;
            return pool.point(r, a);
        };
        V3 dye = pool.crest;
        for (int i = 0; i < 570; i++) {
            float t = g.f();
            P uv = route(t, 0);
            P axis = norm(route(t - .003f, 0) - route(t + .003f, 0));
            P across = pt(axis.y, -axis.x);
            float q = fbm2(t * 11, seed, 5);
            float w = width * (.21f + .92f * q) * sm(0, .24f, t) * sm(1, .72f, t);
            float light = power * pool.boundary(uv) * sm(0, .19f, t) * sm(1, .62f, t) * sm(.12f, .71f, q);
            if (light < .022f)
                continue;
            P launch = uv + across * ((dust(g) * .72f + .9f * q) * w);
            float toss = (.22f + sq(g.f())) * w;
            float flight = 16 + 38 * g.f();
            P prev = project(launch);
            float exposure = light * (.24f + sq(g.f()) * 2.73f) * sm(13, 65, prev.y);
            if (i % 3 == 0)
                dotlight(prev, w * .62f, dye * (.037f * exposure));
            for (int k = 0; k < 27; k++) {
                float u = k / 27.f;
                P dev = launch + axis * (u * flight) + across * (sq(u) * pool.sign * 12);
                P p = project(dev, 3.1f * u * (1 - u) * toss);
                V3 c = dye * (exposure * sm(1, .17f, u));
                if (i % 11 == 0 && k)
                    silk(prev, p, .16f, c);
                prev = p;
                p += pt(dust(g), dust(g)) * (.72f + u * 5.6f);
                float s = g.f();
                if (s > .996f)
                    cargo(p, 1.5f + 3.6f * g.f(), u * 6, dye, .83f, exposure * g.f(), g);
                else if (s > .994f)
                    gem(p, .46f, c * 7, 1.3f);
                else
                    dotlight(p, .11f + .92f * sq(s) * s, c * (.17f + 2.37f * sq(g.f())));
            }
        }
    }
}

static void crossing(Rng &g) {
    Path north{{92, 318},  {121, 209}, {230, 118}, {353, 106}, {430, 151},
               {457, 248}, {483, 340}, {607, 423}, {780, 409}, {963, 322}};
    Path south{{-50, 271}, {85, 168},  {255, 124}, {422, 161}, {522, 224},
               {537, 300}, {600, 368}, {763, 394}, {925, 302}};
    for (int s : {-1, 1}) {
        const Path &road = s < 0 ? north : south;
        for (int j = 0; j < 104; j++) {
            float offset = dust(g) * 13, angle = g.f() * 6;
            float gain = .021f + sq(sq(g.f())) * 1.13f;
            float rad = .09f + .37f * sq(g.f());
            V3 hue = g.f() < .15f ? amber : (s < 0 ? foam : coral);
            P prev{};
            for (int i = 0; i <= 440; i++) {
                float t = i / 440.f;
                P p = road(t), d = norm(road(t + .002f) - road(t - .002f));
                p += pt(-d.y, d.x) *
                     (offset * (.81f + .38f * sinf(t * 17 + angle)) + 6 * (fbm2(t * 14, angle, 4) - .5f));
                V3 c = hue * (gain * sm(.12f, .38f, t) * sm(.93f, .66f, t) * (.12f + n2(angle, t * 27)));
                if (i)
                    silk(prev, p, rad, c);
                if (g.f() < .16f)
                    dotlight(p + pt(dust(g), dust(g)) * 4, .18f + .54f * g.f(), c * 4);
                prev = p;
            }
        }
    }
}
static void chop() {
    Img before = plate;
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++) {
            P p = pt((i + .5f) / scale, (j + .5f) / scale);
            float a = fbm2(p.x * .018f, p.y * .024f, 4) - .477f;
            float b = fbm2(p.x * .047f + 2 * a, p.y * .064f + 1.5f * a, 5) - .481f;
            float c = fbm2(p.x * .121f + 3 * b, p.y * .182f + 1.8f * a, 3) - .433f;
            float w = sm(5, 30, std::min({p.x, 960 - p.x, p.y, 540 - p.y}));
            P base = p + pt(5 * a - 1.47f * b, 3 * a + 2 * b + .56f * c) * w;
            plate.p[j * plate.w + i] = sample(before, base.x, base.y);
        }
}

static void shoals(Rng &g) {
    using namespace port;
    for (P c : {pt(-11, 62), pt(43, 52), pt(117, 40), pt(89, 32), pt(748, 516), pt(928, 441), pt(844, 501),
                pt(947, 490), pt(914, 530), pt(891, 482)}) {
        P uv = ocean(c);
        V3 site = baseRock + v3(uv.x, 0, -uv.y);
        float s = c.x < 150 ? 1.18f : 1.f;
        for (int j = 0; j < 153; j++) {
            float a = 2 * PI * g.f(), t = sqrtf(g.f());
            V3 offset = v3(cosf(a) * 37, 0, sinf(a) * 16 + cosf(a) * 18) * (s * t);
            V3 b = site + offset;
            float w = s * (1 + 6 * g.f()), h = s * (2 + 16 * (1 - t) * g.f());
            pen(ROCK, slate * (.4f + .52f * g.f()));
            Prim &p = prims[boxY(b + rise(h * .5f - 1), v3(w, h * .5f + 1, w * .84f), g.f())];
            p.cut = 1;
            p.cutA = dust(g) * .68f;
            p.cutB = dust(g) * .65f;
            for (int i = 0; i < 25; i++) {
                P q = project(uv + pt(offset.x, -offset.z) + pt(dust(g), dust(g)) * 13 * s);
                dab(q, .26f + 1.1f * g.f(), .12f + .27f * g.f(),
                    (c.x < 150 ? foam : rose) * (.012f + sq(g.f()) * .52f));
            }
            if (j % 6 == 0 && t < .83f)
                block(g, b, w * .89f, w * .72f, h + 7 * s, .4f);
        }
    }
    for (P q : {pt(189, 67), pt(221, 62), pt(715, 468), pt(649, 482)}) {
        P uv = ocean(q);
        float d = q.x < 400 ? .2f : -2.9f;
        float k = q.x < 400 ? .91f : .79f;
        ferry(baseRock + v3(uv.x, 0, -uv.y), d, k);
        for (int i = 0; i < 52; i++) {
            float n = dust(g) * .17f;
            P prev = q;
            for (int j = 0; j < 65; j++) {
                float t = j / 65.f;
                P p = project(uv - radial(-d + n + .31f * t) * (t * 71));
                silk(prev, p, .2f, ice * (sm(1, 0, t) * (.033f + .064f * g.f())));
                prev = p;
            }
        }
    }
}
} // namespace narrows
