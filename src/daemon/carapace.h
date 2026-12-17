// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "lanterns.h"

namespace archive {
using namespace night;
static std::vector<float> opacity;

// Silhouettes soften the architecture seen between threads. Keep a little
// light even through the thickest part of the shell.
template <class Outline> static void shade_in(const Outline &edge, float density, float cover, int n = 720) {
    std::vector<std::vector<float>> cuts(plate.h);
    P a = edge(0) * scale;
    for (int i = 1; i <= n + 1; ++i) {
        P b = edge(i <= n ? float(i) / n : 0) * scale;
        for (int j = std::max(0, int(ceilf(fminf(a.y, b.y) - .5f))); j + .5f < fmaxf(a.y, b.y) && j < plate.h;
             j++)
            cuts[j].push_back(mixf(a.x, b.x, (j + .5f - a.y) / (b.y - a.y)));
        a = b;
    }
    for (int j = 0; j < plate.h; ++j) {
        auto &c = cuts[j];
        std::sort(c.begin(), c.end());
        for (size_t l = 1; l < c.size(); l += 2)
            for (int i = std::max(0, int(c[l - 1])); i < plate.w && i <= int(c[l]); ++i) {
                float w = sat(i + 1 - c[l - 1]) * sat(c[l] - i);
                int k = j * plate.w + i;
                opacity[k] += w * density * (1 - opacity[k]);
                plate.p[k] = mix(plate.p[k], iris * .022f, w * cover);
            }
    }
}
static void shadow(const Veil &v, float density = .98f) {
    shade_in([&](float t) { return t < .5f ? v.near(2 * t) : v.far(2 - 2 * t); }, density, .94f);
}

// Equidistant polar map. The ridge above the spine and the flare of the
// lip at either end both rise a little above the ellipsoid.
static P disk(float a, float r = 1) {
    return pt(cosf(a) * r, sinf(a) * r);
}
struct Dome {
    P q;
    float facing;
};
static Dome roundback(P uv) {
    float r = len(uv), a = atan2f(uv.y, uv.x), l = r * 1.5707963f;
    float lower = sm(.76f, 1, r);
    float u = cosf(a) * sinf(l), v = sinf(a) * sinf(l), w = cosf(l);
    float x = 297 * u * (1 + .042f * lower);
    float z = 209 * v * (1 + .042f * lower - .065f * u);
    float h =
        191 * w + 4 * gauss(uv.y / .28f) - 4 * u + lower * (33 * sq(u) + 1.6f * cosf(24 * a) + 4 * sinf(5 * a));
    P q = pt(404 + .812f * x + .583f * z, 300 + .456f * (.812f * z - .583f * x) - .89f * h);
    return {q, .763f * v - .397f * u + .975f * w};
}
static void polish(P a, P b, float w, V3 light, Rng &r, float sparkle) {
    silk(a, b, w, light);
    if (r.f() < sparkle) {
        float k = sq(r.f());
        P p = mix(a, b, r.f()) + pt(dust(r), dust(r)) * .87f;
        if (k > .96f)
            gem(p, .32f + .43f * r.f(), light * 7.2f, .8f);
        else
            dotlight(p, .083f + .26f * k, light * (1.2f + 6 * k));
    }
}
static P round_corner(const std::vector<P> &s, float t, float corner) {
    int n = s.size();
    float x = fr(t) * n;
    int i = std::min(n - 1, int(x));
    float k = x - i;
    P p = s[i], q = s[(i + 1) % n];
    if (k < corner)
        return mix(p, q, k) + (s[(i + n - 1) % n] + q - p * 2) * (sq(k - corner) / (4 * corner));
    if (k > 1 - corner)
        return mix(p, q, k) + (s[(i + 2) % n] + p - q * 2) * (sq(k - 1 + corner) / (4 * corner));
    return mix(p, q, k);
}
// Growth rings. The corners soften as they approach the old centre of each
// shield. Short pulses overtake one another along adjacent rings.
static void shield(std::vector<P> rim, int seed, int count, bool writing = false) {
    Rng rng{hsh(seed)};
    P centre = {};
    for (auto p : rim)
        centre += p;
    centre = centre / rim.size();
    centre += pt(dust(rng), dust(rng)) * (count > 60 ? .043f : .012f);
    float phase = rng.f(), freq = 6 + rng.f() * 6, offset = rng.f() * 300;
    auto trace = [&](float t, float radius) {
        P outer = round_corner(rim, t, mixf(.44f, .115f, radius));
        float swing = .04f * sinf(6 * PI * t + 3 * radius + offset) + .023f * sinf(12 * PI * t - 5 * radius);
        float r = radius + sin(PI * radius) * (swing + .026f * (n2(12 * t + offset, 8 * radius) - .5f));
        return roundback(mix(centre, outer, r));
    };
    V3 old = mix(RED, ORANGE, rng.f()), fresh = mix(gold, pearl, rng.f());
    int m = count > 60 ? 404 : 136;
    for (int i = 0; i < count; ++i) {
        float size = (i + rng.f()) / count;
        float radius = .052f + .898f * size;
        bool bright = i % 17 == 15 || i == count - 2;
        float w = bright ? .176f : .052f + .08f * rng.f();
        float gain = (bright ? 1.39f : .053f + sq(rng.f()) * .49f);
        if (centre.x < -.5f)
            gain *= .71f;
        float rand = rng.f();
        V3 hue = mix(old, fresh, .35f + .5f * rand);
        if (i % 11 == 7)
            hue = mix(BLUE, coral, .41f);
        float begin = rng.f(), k = rng.f(), end = k < .34f ? .22f + .45f * rng.f() : 1;
        float pulse = rng.f() * 20;
        Dome last = trace(begin, radius);
        int steps = std::max(24, int(m * end * (.24f + radius)));
        for (int j = 1; j <= steps; j++) {
            float t = begin + end * j / steps;
            Dome b = trace(t, radius);
            float lit = sm(-.025f, .096f, b.facing);
            if (lit > 0) {
                float y = sm(334, 130, b.q.y);
                float hot = .4f + .78f * sq(.5f + .5f * sinf(phase + freq * size + 4 * PI * t));
                float fade = end == 1 ? 1 : sm(0, .09f, t - begin) * sm(end, end - .09f, t - begin);
                float strength = gain * hot * fade * (.1f + 1.4f * n2(19 * t, pulse)) * (.58f + .66f * y);
                V3 c = mix(mix(coral, hue, .59f), mix(hue, pearl, .17f), y);
                polish(last.q, b.q, w, c * (lit * strength * (.57f + sat(b.facing))), rng,
                       bright ? .39f : .065f);
            }
            last = b;
        }
    }
    // Knots of light mark the larger intervals on a ring.
    for (int k = 0; k < 5; k++) {
        float v = .15f + .184f * k + .09f * rng.f(), base = rng.f();
        int n = int(v * m * .37f);
        for (int i = 0; i < n; i++) {
            float t = (i + rng.f() * .55f) / n;
            Dome b = trace(base + .65f * t, v + .023f * sinf(17 * t));
            if (b.facing <= .14f)
                continue;
            float hot = .38f + sq(rng.f()) * 4.1f;
            V3 c = mix(gold, coral, rng.f()) * (hot * sm(.14f, .44f, b.facing));
            gem(b.q, .14f + .49f * sq(rng.f()), c, .81f);
        }
    }
    for (int k = 0; k < 6; k++) {
        float start = rng.f(), radius = k == 0 ? .989f : .92f + (.07f * rng.f());
        Dome a = trace(start, radius);
        for (int j = 1; j <= m; j++) {
            Dome b = trace(start + float(j) / m, radius);
            float lit = sm(-.025f, .16f, b.facing);
            if (lit > 0) {
                float v = sm(365, 123, b.q.y);
                float gain = (k == 0 ? 1.48f : .42f) * (.4f + .81f * sq(cosf(phase + 8.f * j / m)));
                V3 hue = mix(coral, mix(ORANGE, BYEL, v), .34f + .66f * v);
                polish(a.q, b.q, k == 0 ? .25f : .11f, hue * (lit * gain), rng, .13f);
                if (k == 0 && count > 60)
                    silk(a.q, b.q, 1.22f, hue * (.052f * gain * lit));
            }
            a = b;
        }
    }
    if (!writing)
        return;
    // The newest record is still hot. Behind the point the pen flicks
    // sideways, throwing loose sparks above the old grooves.
    auto ink = [&](float t) { return trace(.17f + .77f * t, .78f).q; };
    for (int i = 0; i < 10; i++) {
        auto line = [&](float t) { return trace(.17f + .77f * t, .78f + .008f * (i - 5) * sinf(12 * t)).q; };
        stroke(line, i % 2 ? gold : pearl, .14f, 400, 1.8f);
    }
    stroke(ink, BYEL, 2.1f, 340, .34f);
    stroke(ink, pearl, .57f, 381, 4.2f);
    P end = ink(.975f);
    gem(end, 3.2f, BYEL * 8, .76f);
    dab(end, 31, 24, ORANGE * .23f);
    for (int i = 0; i < 610; i++) {
        P p = end + pt(dust(rng), dust(rng)) * (1 + sq(rng.f()) * 26);
        dotlight(p, .11f + .29f * rng.f(), mix(ORANGE, pearl, rng.f()) * (1 + rng.f() * 7));
    }
}
static void shell() {
    using std::vector;
    // Solve the outline on each meridian. The rear shields roll out of
    // sight before they reach the lower edge.
    auto edge = [](float u) {
        float a = 2 * PI * u;
        float b = .763f * sinf(a) - .397f * cosf(a);
        return roundback(disk(a, fminf(1, atan2f(.975f, -b) * 2 / PI))).q;
    };
    shade_in(edge, .99f, .992f, 1140);
    dab(pt(387, 216), 164, 82, coral * .036f);
    dab(pt(468, 199), 185, 63, gold * .029f);
    dab(pt(264, 307), 135, 59, RED * .025f);
    // Fine oblique fibres under the laminae follow the curvature of the dome.
    Rng r{450};
    for (int i = 0; i < 1450; i++) {
        float v = r.f() * 2 - 1, shift = r.f() * 31, w = r.f();
        auto surf = [&](float t) {
            float a = PI * (t - .5f), b = v + .052f * sinf(4 * t + v * 6) + .018f * sinf(12 * t + shift);
            return roundback(pt(sinf(a), b * cosf(a)));
        };
        V3 c = mix(coral, gold, r.f()) * (.057f + .342f * sq(w));
        auto prev = surf(0);
        for (int j = 1; j <= 310; j++) {
            auto curr = surf(j / 310.f);
            if (curr.facing > 0)
                polish(prev.q, curr.q, .091f, c * sm(0, .23f, curr.facing), r, .049f);
            prev = curr;
        }
    }
    float widths[] = {-.85f, -.555f, -.185f, .185f, .555f, .85f};
    auto end = [](float x, float s) { return pt(x, s * (fabsf(x) > .79f ? .044f : .167f)); };
    auto tip = [](float x, float s) { return pt(x, s * (.308f - .17f * x * x)); };
    for (int i = 0; i < 5; i++) {
        float a = widths[i], b = widths[i + 1], cx = (a + b) * .5f;
        shield({end(a, -1), tip(cx, -1), end(b, -1), end(b, 1), tip(cx, 1), end(a, 1)}, 1608 + i, 102);
    }
    for (int s : {-1, 1}) {
        float angle[] = {2.94f, 2.12f, 1.57f, 1.022f, .2f};
        for (int i = 0; i < 4; i++) {
            float a = widths[i], b = widths[i + 1], c = widths[i + 2];
            vector<P> cell = {tip((a + b) * .5f, s), end(b, s), tip((b + c) * .5f, s)};
            if (i == 3)
                cell.push_back(end(c, s));
            for (int j = 0; j <= 2; j++)
                cell.push_back(disk(s * mixf(angle[i + 1], angle[i], j * .5f), .861f));
            if (i == 0)
                cell.push_back(end(a, s));
            shield(cell, 465 + i + 5 * s, 139, s == 1 && i == 1);
        }
    }
    // Marginal scutes.
    for (int i = 0; i < 24; i++) {
        float a = PI * i / 12, b = PI * (i + 1) / 12;
        shield({disk(a, .867f), disk(b, .867f), disk(b), disk(a)}, 55 + i, 43);
    }
    for (int i = 0; i < 28; i++) {
        float t0 = r.f(), w = sq(r.f());
        auto line = [&](float t) {
            return edge(fr(t + t0)) + pt(1.6f * cosf(49 * t + i), 1.4f * sinf(32 * t + i));
        };
        stroke(line, mix(ORANGE, BYEL, r.f()), .086f + .07f * r.f(), 1180, .12f + .57f * w);
        for (int j = 0; j < 140; j++) {
            float u = r.f();
            dotlight(line(u) + pt(dust(r), dust(r)) * 2, .105f + .21f * r.f(), gold * (.62f + r.f() * 4.6f));
        }
    }
    for (int i = 0; i < 3; i++) {
        auto line = [&](float t) { return edge(fr(i * .333f + t * .52f)); };
        stroke(line, pearl, .49f, 745, 2.5f);
        stroke(line, gold, 2.79f, 745, .097f);
    }
    // The signal comes up from the quays to the point where this
    // evening's record is still being laid down.
    P nib = pt(370, 295);
    Veil curl = {{{-33, 264}, {86, 314}, {162, 329}, {244, 287}, {324, 270}, nib},
                 {{-20, 280}, {70, 322}, {178, 289}, {238, 315}, {331, 274}, nib},
                 ORANGE,
                 RED};
    plume(curl, 57, .94f, 4032, .49f);
    for (int i = 0; i < 5; ++i) {
        auto turn = [&](float t) { return curl(t, .24f * i + .12f * sinf(13 * t + i)); };
        stroke(turn, mix(gold, coral, i * .16f), .146f, 314, 1.2f);
        for (int j = 0; j < 28; ++j) {
            float u = (j + .37f * r.f()) / 29, w = sq(r.f());
            P p = turn(u);
            gem(p, .16f + .49f * w, gold * (2.3f + 5 * w), .74f);
        }
    }
}

// A raised chin, wrinkled folds and a heavy lid above a small dark iris.
static void neck() {
    Veil throat = {{{575, 246},
                    {630, 214},
                    {664, 178},
                    {682, 150},
                    {704, 134},
                    {735, 126},
                    {768, 127},
                    {790, 140},
                    {803, 161},
                    {801, 177}},
                   {{583, 318},
                    {638, 310},
                    {684, 294},
                    {712, 261},
                    {726, 224},
                    {744, 205},
                    {767, 199},
                    {784, 188},
                    {794, 178},
                    {801, 177}},
                   pearl,
                   coral,
                   -.078f};
    shadow(throat, .997f);
    dab(pt(725, 173), 55, 30, ORANGE * .062f);
    weave(throat, 413, 245, 1.28f, 318);
    stroke(throat.near, pearl, .52f, 299, 3.1f);
    stroke(throat.far, ORANGE, .43f, 320, 2.6f);
    Rng r{1425};
    for (int i = 0; i < 78; i++) {
        float u = .078f + .383f * (i + r.f()) / 78;
        float phase = 7 * u + .19f * dust(r);
        auto fold = [&](float v) {
            return throat(u + (.094f + .034f * cosf(phase)) * sinf(v * PI) + .018f * sinf(12 * v - phase), v);
        };
        stroke(fold, mix(coral, ORANGE, r.f()), .117f, 145, .18f + .98f * sq(r.f()));
        if (i % 9 == 0) {
            for (int j = 0; j < 31; j++)
                dotlight(fold(r.f()), .25f, gold * (.34f + 1.92f * r.f()));
        }
    }
    Path mouth = {{729, 177}, {742, 179}, {758, 177}, {776, 170}, {789, 167}, {797, 170}, {801, 177}};
    for (int i = 0; i < 214; i++)
        dab(mouth(i / 213.f), 1.3f, 1.7f, iris * .012f, .63f);
    for (int i = 0; i < 15; i++) {
        float dy = .61f * i;
        auto lip = [&](float t) { return mouth(t) + pt(-dy, .44f * dy + 2.7f); };
        stroke(lip, mix(ORANGE, coral, r.f()), .124f, 107, .15f + sq(r.f()) * .51f);
    }
    stroke(mouth, gold, .31f, 125, 2.54f);
    stroke([&](float t) { return mouth(t) + pt(0, 3); }, coral, .19f, 125, 2.36f);
    stroke(Path{{706, 149}, {731, 139}, {754, 138}, {772, 144}, {787, 159}}, pearl, .29f, 138, 1.99f);
    P eye = pt(753, 152);
    dab(eye, 18, 13, iris * .014f, 1.22f);
    dab(eye, 12, 10, iris * .014f, 1.89f);
    for (int i = 0; i < 325; i++) {
        float a = 2 * PI * i / 325;
        auto rim = [&](float t) { return eye + pt(5.23f * t * cosf(a), 4.29f * t * sinf(a)); };
        silk(rim(.596f), rim(1), .122f, mix(ORANGE, pearl, r.f()) * (.12f + .61f * sq(r.f())));
        dotlight(rim(1.08f), .177f, ORANGE * (.45f + .4f * cosf(a + 2)));
    }
    for (int i = 0; i < 6; i++) {
        float turn = .3f + .71f * i;
        auto arc = [&](float t) {
            float u = turn + 1.37f * t;
            return eye + pt(7.4f * cosf(u), 5.79f * sinf(u));
        };
        stroke(arc, mix(ORANGE, gold, r.f()), .156f, 49, .39f + .74f * r.f());
    }
    gem(eye + pt(2.8f, -1.7f), .94f, FG * 5.2f, .4f);
    gem(eye + pt(-2.3f, 2.6f), .66f, BBLU * 3);
    stroke(Path{{726, 155}, {744, 146}, {753, 145}, {762, 148}, {771, 155}}, BYEL, .43f, 124, 2.84f);
    stroke(Path{{739, 153}, {746, 159}, {755, 159}, {764, 157}, {770, 153}}, ORANGE, .38f, 120, 2.17f);
    P nostril = pt(790, 155);
    dab(nostril, 4, 2.5f, iris * .01f, 1.42f);
    stroke(Path{{784, 157}, {788, 153}, {793, 153}, {795, 155}}, gold, .26f, 61, 2.9f);
    for (int i = 0; i < 188; i++) {
        P p = throat(.355f + .376f * r.f(), r.f() * .26f + .024f);
        if (len(p - eye) > 16)
            gem(p, .16f + .37f * sq(r.f()), mix(pearl, ORANGE, r.f()) * (.7f + 4.36f * r.f()));
    }
}
static void leg(const Veil &v, int seed, bool front, float power) {
    shadow(v);
    weave(v, 342, 163, power, seed);
    stroke(v.near, BYEL, .35f, 154, 1.68f * power);
    stroke(v.far, ORANGE, .49f, 176, 2.2f * power);
    Rng r{hsh(seed)};
    for (int i = 0; i < 10; i++) {
        float u = (i + .45f) / 10;
        auto line = [&](float t) { return v(t, u + .033f * sinf(i * .6f + t * 13)); };
        stroke(line, mix(gold, coral, r.f()), .22f, 170, power);
        for (int j = 0; j < 21; j++)
            gem(line(r.f()), .15f + .26f * r.f(), ORANGE * (2.08f * power));
    }
    // Overlapping pebbled scales on the outer surface.
    for (int j = 0; j < 7; j++) {
        float t = .291f + .088f * j + .024f * dust(r);
        for (int i = 0; i < 7; i++) {
            float u = .078f + .128f * i + .054f * (j % 2) + .022f * dust(r);
            float width = .047f + .024f * r.f();
            auto arch = [&](float x) { return v(t + .038f * sinf(x * PI), u + width * (2 * x - 1)); };
            stroke(arch, mix(ORANGE, pearl, r.f()), .23f, 45, (.59f + 1.17f * r.f()) * power);
            gem(arch(.51f), .31f, FG * power);
        }
    }
    // The weight is taken by the pad, with just the last curve of each
    // nail extending past it.
    for (int i = 0; i < 21; i++) {
        auto pad = [&](float u) { return v(.884f + .0058f * i, u); };
        stroke(pad, mix(RED, ORANGE, i * .05f), .116f, 110, .19f + .72f * sq(r.f()));
    }
    for (int i = 0; i < 4; i++) {
        float v0 = .18f + .206f * i;
        P q = v(.91f, v0), p = v(1, v0);
        P toe = p + pt(front ? 7 : 5, 4.74f + sinf(i) * 1.63f);
        Veil nail = {{q, p + pt(5, 0), toe}, {q - pt(7, 0), p - pt(4, -4), toe}, gold, ORANGE};
        weave(nail, 68, 41, 1.16f * power, seed + i, .91f);
        stroke(nail.near, BYEL, .22f, 32, 2.17f * power);
        gem(toe, .54f, ORANGE * (3.4f * power));
    }
}
static void pilgrim() {
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
    opacity.resize(plate.w * plate.h);
    leg({{{213, 299}, {188, 314}, {154, 338}, {145, 367}, {152, 385}, {168, 395}},
         {{261, 334}, {238, 354}, {218, 375}, {214, 382}, {205, 392}, {197, 391}},
         BLUE,
         RED},
        9132, false, .62f);
    leg({{{560, 243}, {600, 269}, {597, 309}, {635, 336}, {672, 345}, {689, 350}, {697, 354}},
         {{594, 218}, {648, 233}, {692, 265}, {714, 292}, {724, 318}, {736, 333}, {736, 343}},
         BLUE,
         ORANGE},
        2342, true, .86f);
    Veil belly = {{{161, 307}, {262, 294}, {411, 281}, {543, 255}, {655, 243}},
                  {{161, 307}, {250, 396}, {397, 421}, {548, 394}, {655, 243}},
                  RED,
                  ORANGE};
    shadow(belly);
    weave(belly, 263, 366, .66f, 178);
    for (int i = 0; i < 14; i++) {
        auto under = [&](float t) { return belly(t, .87f + i * .009f); };
        stroke(under, mix(RED, ORANGE, .07f * i), .15f, 371, .58f + .37f * cosf(i * 1.51f));
    }
    neck();
    leg({{{258, 320}, {229, 352}, {221, 397}, {235, 429}, {233, 449}, {243, 460}, {249, 465}},
         {{346, 341}, {335, 374}, {314, 404}, {311, 432}, {322, 446}, {319, 454}, {309, 459}},
         gold,
         coral,
         .07f},
        731, false, 1.25f);
    leg({{{487, 313}, {496, 338}, {533, 370}, {548, 395}, {545, 419}, {556, 430}, {573, 434}},
         {{577, 286}, {614, 310}, {628, 344}, {627, 379}, {639, 403}, {641, 417}, {627, 428}},
         coral,
         pearl,
         -.08f},
        333, true, 1.52f);
    // A spool of light rolls up from the town and passes over the shell.
    Veil unfurl = {{{-40, 332}, {67, 258}, {135, 283}, {168, 331}, {243, 369}, {346, 368}},
                   {{-12, 215}, {64, 293}, {133, 314}, {190, 308}, {235, 326}, {312, 371}},
                   coral,
                   gold};
    plume(unfurl, 89, 1.21f, 563);
    plume({{{-72, 408}, {76, 351}, {115, 252}, {165, 213}, {273, 213}},
           {{-32, 347}, {57, 377}, {107, 272}, {194, 249}, {273, 226}},
           RED,
           ORANGE},
          52, 1.47f, 411);
    shell();
    for (int i = 0; i < 2; i++) {
        P p = i ? pt(271, 464) : pt(603, 433);
        dab(p, 58, 12, ORANGE * .071f);
        Rng r{hsh(411 + i)};
        for (int j = 0; j < 7; j++) {
            Path arc = {p + pt(-74, -7), p + pt(-28, 8), p + pt(40, 6), p + pt(71, -7)};
            auto line = [&](float t) { return p + (arc(t) - p) * (.58f + .091f * j); };
            stroke(line, mix(ORANGE, coral, r.f()), .107f, 130, .38f * r.f());
            for (int n = 0; n < 41; n++)
                dotlight(line(r.f()) + pt(dust(r), dust(r)) * 3, .127f + .15f * r.f(),
                         gold * (.3f + .76f * r.f()));
        }
    }
}
} // namespace archive
