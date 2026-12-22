// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
// Follow a parcel from the trough to the tip. Successive tracks rise
// towards the camera, overtake one another and turn back over the bay.
static P profile(float t, float a) {
    static Path far{{635, 457},  {-18, 433},  {-197, 335}, {-240, 313}, {-238, 298},
                    {-217, 286}, {-184, 275}, {-161, 279}, {-150, 280}};
    static Path crown{{1063, 486}, {521, 432}, {306, 365}, {244, 293}, {279, 183},
                      {406, 91},   {567, 74},  {686, 131}, {704, 235}};
    static Path near{{1190, 497}, {765, 443}, {502, 383}, {392, 319}, {398, 242},
                     {463, 182},  {564, 153}, {662, 169}, {682, 219}};
    float low = sat(a / .789f);
    P p = mix(far(t), crown(t), low);
    p.y += sin(PI * low) * ((20 + 17 * sinf(13 * low)) * sm(.28f, .85f, t));
    p.y -= (111 * sm(.42f, .69f, a) * sm(.787f, .639f, a) + 52 * sm(.05f, .39f, a) * sm(.64f, .37f, a)) *
           sm(.63f, 1, t);
    p.x -= 44 * sin(PI * low) * sm(.14f, .52f, t) * sm(.86f, .44f, t);
    p.x += 48 * sin(PI * low) * gauss((t - .286f) * 7);
    p.y += 18 * cos(5 * low + 4 * t) * sm(.48f, .18f, t);
    p = mix(p, near(t), sat((a - .789f) / .211f));
    float crest = sm(.42f, .95f, t);
    float s = fbm2(a * 15 + 23, t * 4, 4) - .5f, r = fbm2(a * 28 + 9, t * 7 + 12, 4) - .5f;
    p += pt(19 * s + 5 * r, 13 * r + 9 * s) * (1 + 2 * crest);
    p += pt(-17 * r, 12 * s) * sm(.82f, 1, t);
    return p;
}
static V3 tint(float t, float a) {
    float green = sm(.4f, .98f, t + .28f * sin(22 * a + 3 * t) + .12f * cos(84 * a));
    return mix(sea, jade, green);
}
static P flow(float t, float a) {
    P p = profile(t, a);
    float u = fbm2(t * 9, a * 84, 5) - .5f, v = fbm2(t * 17 + 11, a * 115 + u * 2.5f, 4) - .5f;
    return p + pt(7 * u - 3 * v, 3 * u + 4 * v) * (1 + sm(.6f, .92f, t));
}
static V3 current(float a, float t) {
    float p = a + (.026f * fbm2(a * 34, t * 4, 5) + .012f * fbm2(a * 90 + 3, t * 11, 4));
    float n = fbm2(p * 220, t * 14, 6);
    float q = fbm2(p * 51, t * 4.4f, 5);
    float f = fbm2(a * 88 + 3 * n, t * 71 + q * 7, 5);
    float ridge = sq(sat((n - .31f) * 2.2f)) + .45f * sq(sat((f - .28f) * 1.9f));
    float r = sm(.28f, .67f, t);
    V3 h = tint(t, a);
    float crest = sm(.52f, .92f, t);
    float gleam = gauss((a - .952f) * 24) * r + gauss((a - .806f) * 21) * .58f;
    V3 c =
        ink * .57f + h * ((.033f + (.21f + gleam * .75f) * sq(q) + .27f * ridge) * (.21f + r + .27f * gleam));
    c += mix(h, ice, .36f) * ((1.39f * ridge + .52f * q) * sq(crest));
    c *= .74f + .53f * sm(.48f, .81f, t) + gauss((a - .96f) * 33) * .67f;
    return c;
}
struct Sample {
    P p;
    float t, a;
};
static void facet(Sample l, Sample m, Sample n) {
    P u = m.p - l.p, v = n.p - l.p;
    float det = u.x * v.y - u.y * v.x;
    if (fabsf(det) < .000001f)
        return;
    int left = std::max(0, int(scale * std::min({l.p.x, m.p.x, n.p.x}))),
        right = std::min(plate.w - 1, int(scale * std::max({l.p.x, m.p.x, n.p.x})));
    int top = std::max(0, int(scale * std::min({l.p.y, m.p.y, n.p.y}))),
        bottom = std::min(plate.h - 1, int(scale * std::max({l.p.y, m.p.y, n.p.y})));
    for (int j = top; j <= bottom; j++)
        for (int i = left; i <= right; i++) {
            float x = (i + .5f) / scale - l.p.x, y = (j + .5f) / scale - l.p.y;
            float s = (x * v.y - v.x * y) / det, d = (u.x * y - u.y * x) / det;
            if (s < 0 || d < 0 || s + d > 1)
                continue;
            float t = l.t + (m.t - l.t) * s + (n.t - l.t) * d;
            float a = l.a + (m.a - l.a) * s + (n.a - l.a) * d;
            float alpha = sm(0, .22f, t) * sm(1, .934f, t) * sm(1, .965f, a) * sm(0, .14f, a);
            V3 &dst = plate.p[j * plate.w + i];
            dst = mix(dst, current(a, t), alpha * .994f);
        }
}
static void sheet() {
    constexpr int count = 580;
    Sample prev[count + 1], row[count + 1];
    for (int i = 0; i <= 800; i++) {
        float a = i / 800.f;
        for (int j = 0; j <= count; j++) {
            float t = float(j) / count;
            row[j] = {flow(t, a), t, a};
            if (i && j) {
                facet(prev[j - 1], prev[j], row[j - 1]);
                facet(row[j - 1], prev[j], row[j]);
            }
        }
        std::copy(row, row + count + 1, prev);
    }
}
// Braided streaks become individual drops beyond the lip.
static void streaks(int layer) {
    Rng r{uint32_t(1891 + layer)};
    for (int i = 0; i < 248; i++) {
        float a = .114f + .883f * r.f(), t0 = .11f + .55f * r.f(),
              t1 = std::min(1.f, t0 + .126f + .56f * r.f());
        float seed = r.f() * 400;
        V3 c = tint(t1, a);
        if (r.f() < .13f)
            c = lime;
        if (r.f() < .051f)
            c = amber;
        float light = .071f + 1.38f * sq(sq(r.f()));
        int count = 1 + int(r.f() * 6);
        for (int k = 0; k < count; k++) {
            float scatter = dust(r), w = .052f + .22f * sq(r.f()), e = r.f() + .3f;
            P prev{};
            for (int j = 0; j <= 170; j++) {
                float u = j / 170.f, t = mixf(t0, t1, u);
                float q = n2(seed, u * 5) - .5f;
                P p = profile(t, a + .007f * scatter + .013f * q);
                p += pt(4 * scatter * sinf(seed + u * 9), 7 * scatter * q);
                V3 col =
                    c * (light * e * fmaxf(0, .49f + 1.3f * q) * sm(0, .21f, u) * sm(1, .83f, u) * sm(.04f, .47f, t));
                if (j)
                    silk(prev, p, w, col);
                if (r.f() < .079f)
                    dotlight(p, .12f + .54f * sq(r.f()), col * (1 + 4 * r.f()));
                prev = p;
            }
        }
    }
}
static void freight(int layer) {
    Rng r{475848u + layer};
    for (int i = 0; i < 6600; i++) {
        float t = .16f + .835f * r.f(), a = .108f + .887f * r.f();
        P p = flow(t, a);
        if (p.x < 0)
            continue;
        P d = profile(t + .002f, a) - profile(t - .002f, a);
        float f = r.f(), s = (.49f + 4.35f * sq(f) * f) * (.7f + .55f * a) * (1 + .33f * layer);
        float k = .16f + sq(r.f()) * 2.15f;
        V3 c = tint(t, a);
        if (r.f() < .14f)
            c = lime;
        if (r.f() < .12f)
            c = mix(amber, sun, r.f());
        float power = k * (.57f + sm(.43f, .93f, t) * 2.3f);
        float o = .33f + .55f * r.f();
        if (s < 1)
            dotlight(p, s * .45f, c * power);
        else
            cargo(p, s, atan2f(d.y, d.x) + dust(r) * .27f, c, o, power, r);
    }
}
static void foam() {
    Rng r{112714};
    for (int k = 0; k < 730; k++) {
        float a = .13f + .832f * r.f(), t0 = .756f + .24f * r.f();
        P x = profile(t0, a);
        P dir = norm(profile(t0 + .003f, a) - profile(t0 - .003f, a));
        float height = 7 + sq(r.f()) * 55;
        float wide = 15 + sq(r.f()) * 97;
        V3 dye = r.f() < .135f ? amber : mix(jade, ice, r.f());
        float e = .04f + sq(r.f()) * 1.42f;
        int n = 24 + int(r.f() * 61);
        P prev = x;
        for (int j = 0; j < n; j++) {
            float u = float(j + 1) / n;
            P p = x + dir * (u * wide) + pt(0, (-2 * u + 2.2f * u * u) * height);
            float span = .95f + u * (4 + .18f * height);
            P q = p + pt(dust(r), dust(r)) * span;
            float s = r.f();
            V3 col = dye * (e * sm(1, .23f, u));
            if (k % 5 == 0)
                silk(prev, p, .13f, col * .67f);
            if (s > .975f && s < .996f)
                cargo(q, 1 + 2.8f * r.f(), u * 4, dye, .79f, e, r);
            else if (s > .996f)
                gem(q, .53f, col * 6, 1);
            else
                dotlight(q, .1f + .72f * sq(s) * s, col * (.31f + 2.7f * r.f()));
            prev = p;
        }
    }
}
static void breaker() {
    sheet();
    for (int i = 0; i < 2; i++) {
        streaks(i);
        freight(i);
    }
    foam();
}
} // namespace tide
