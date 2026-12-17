// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The town is drawn from back to front on a sloping perspective grid.
// Retain the drawing in small screen tiles so that even the wirework on
// the bridges and the slits in the shutters get full subpixel coverage.
namespace town {
struct P {
    float x, y;
    P operator+(P b) const { return {x + b.x, y + b.y}; }
    P operator-(P b) const { return {x - b.x, y - b.y}; }
    P operator*(float k) const { return {x * k, y * k}; }
    float dot(P b) const { return x * b.x + y * b.y; }
    float len() const { return sqrtf(dot(*this)); }
};
static const V3 lamp = YELLOW * ORANGE * ORANGE * 2.6f;
static const V3 hot = YELLOW * YELLOW * 1.5f;
static const V3 cold = CYAN * BLUE * 1.9f;
static const V3 ink = DARKER_BACKGROUND * BLUE * .92f;
static const V3 steel = BLUE * BLUE * .19f;
static const V3 rim = CYAN * BLUE * .42f;

// u and v map a sample into the coordinates of a parallelogram. Use a
// negative alpha for additive pools of light. Nonzero ids select facades.
struct Mark {
    P p, u, v;
    V3 col, light;
    float alpha, cols, rows;
    int id;
};
static std::vector<Mark> marks;
static constexpr int span = 4;
static std::vector<int> tiles[540 / span][960 / span];
static void panel(P p, P a, P b, V3 col, float alpha = 1, int id = 0, float cols = 0, float rows = 0,
                  V3 light = {}) {
    float area = a.x * b.y - a.y * b.x;
    if (fabsf(area) < 1e-7f) return;
    int n = marks.size();
    marks.push_back(
        {p, P{b.y, -b.x} * (1 / area), P{-a.y, a.x} * (1 / area), col, light, alpha, cols, rows, id});
    P c = p + (a + b) * .5f;
    float w = (fabsf(a.x) + fabsf(b.x)) * .5f, h = (fabsf(a.y) + fabsf(b.y)) * .5f;
    int x0 = std::max(0, int((c.x - w) / span)), y0 = std::max(0, int((c.y - h) / span));
    int x1 = std::min(960 / span - 1, int((c.x + w) / span)),
        y1 = std::min(540 / span - 1, int((c.y + h) / span));
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            tiles[y][x].push_back(n);
}
static void wire(P p, P q, float w, V3 c, float alpha = 1) {
    P d = q - p;
    P b = P{-d.y, d.x} * (w / (d.len() + 1e-9f));
    panel(p - b * .5f, d, b, c, alpha);
}
static void glow(P p, float w, float h, V3 c) { panel(p - P{w, h}, P{w * 2, 0}, P{0, h * 2}, c, -1); }
static void bulb(P p, float r, V3 col) {
    glow(p, r * 6, r * 5, col * .064f);
    glow(p, r * 1.7f, r * 1.7f, col * 2);
}
static V3 facade(const Mark &m, float u, float v) {
    float x = u * m.cols, y = v * m.rows;
    float t = h3(int(x), int(y), m.id);
    float strip = h2(m.id, int(y));
    V3 c = m.col * (.52f + .51f * v + .37f * h2(int(x), m.id));
    if (u < .022f || (v > .96f && m.rows > 3)) c += rim * .36f;
    if (fr(y) > .92f) return c * .47f;
    if (fr(x) < .08f || fr(x) > .91f || fr(y) < .28f || fr(y) > .76f) return c;
    if (m.rows >= 3 && (fr(x) < .18f || fr(y) < .38f)) return c * .37f;
    float f = t + strip * .53f;
    return f < .91f ? c * .52f : c + m.light * ((.2f + sq((f - .91f) * 3.1f)) * (.42f + .58f * v));
}
static V3 paint(float x, float y, V3 under) {
    if (y < 320 || y >= 540 || x < 0 || x >= 960) return under;
    V3 sum{};
    float left = 1;
    const auto &t = tiles[int(y) / span][int(x) / span];
    for (int k = int(t.size()) - 1; k >= 0; --k) {
        const auto &m = marks[t[k]];
        P d = P{x, y} - m.p;
        float u = d.dot(m.u), v = d.dot(m.v);
        if (u < 0 || v < 0 || u > 1 || v > 1) continue;
        if (m.alpha < 0) {
            float r = sq(2 * u - 1) + sq(2 * v - 1);
            if (r < 1) sum += m.col * (left * sq(1 - r) / (1 + 6 * r));
        } else {
            sum += (m.id ? facade(m, u, v) : m.col) * (m.alpha * left);
            if (m.alpha == 1) return sum;
            left *= 1 - m.alpha;
        }
    }
    return sum + under * left;
}

// Project the street plan and its local axes. The road network on the
// opposite bank has a different orientation.
struct Plot {
    P p, a, b, up;
    float scale;
};
static Plot project(float u, float v, int side) {
    float angle = side < 0 ? .46f : -.63f;
    float co = cosf(angle), si = sinf(angle);
    float x = u * co - v * si, z = u * si + v * co;
    float s = 1 / (1 - z * .00109f);
    P p{480 + x * s, 457 + .42f * z * s};
    P dx{s, 0}, dz{x * .00109f * s * s, .42f * s * s};
    return {p, dx * co + dz * si, dx * (-si) + dz * co, P{x * .00043f * s * s, -.91f * s}, s};
}
static float margin(P p, int side) { return (p.x - stream(p.y)) * side - widthAt(p.y); }
static float district(P p, int side) {
    auto d = [&](float x, float y, float w, float h) { return expf(-sq((p.x - x) / w) - sq((p.y - y) / h)); };
    return side < 0 ? d(364, 448, 98, 44) + .66f * d(258, 487, 94, 31) + .88f * d(481, 477, 89, 31) +
                          .53f * d(389, 405, 73, 20)
                    : .85f * d(659, 416, 74, 35) + .68f * d(775, 476, 78, 44) + .62f * d(696, 515, 72, 29);
}
struct Building {
    Plot l;
    float w, d, h;
    int id;
    float density;
};
static void highrise(Building t) {
    Plot b = t.l;
    Rng r{unsigned(t.id)};
    float w = t.w, d = t.d, h = t.h, s = b.scale;
    float lit = (.84f + 3.26f * r.f()) * (.39f + 1.53f * n2(b.p.x * .06f, b.p.y * .085f));
    float near = sm(100, 22, fabsf(stream(b.p.y) - b.p.x) - widthAt(b.p.y));
    V3 glass = (r.f() > .89f ? cold * .46f : mix(lamp, hot, r.f() * .65f)) * lit;
    V3 roof = steel * (.34f + 1.14f * r.f() + near) + lamp * (.004f + .017f * r.f());
    V3 side = ink * (1.22f + 1.29f * r.f()) + lamp * .004f;
    V3 wall = side * .65f + steel * (.13f + .44f * r.f() + near * .45f);
    P a = b.a * w, z = b.b * d;
    if (a.y < 0) a = a * (-1);
    P p = b.p;
    glow(p, w * 1.8f, h * .39f + 4, lamp * (.017f * t.density * lit));
    auto box = [&](float height, bool windows) {
        P up = b.up * height, front = p + (a + z) * .5f;
        float floors = std::max(1.f, roundf(height / 1.6f));
        panel(front - a, a, up, side, 1, windows ? t.id : 0, roundf(w * 1.18f), floors, glass);
        panel(front - z, z, up, wall, 1, windows ? t.id + 7 : 0, roundf(d * .88f), floors, glass * .78f);
        panel(p - (a + z) * .5f + up, a, z, roof);
        p = p + up;
        if (windows) {
            P m = p - (a + z) * .5f;
            wire(m, m + a, .24f * s, ink);
            wire(m, m + z, .29f * s, ink);
            wire(m, m + a, .1f * s, rim);
            wire(m, m + z, .1f * s, rim);
            wire(m + a, m + a + z, .22f * s, side);
            wire(m + z, m + a + z, .21f * s, side);
        }
        if (height > 1.7f) {
            P f = front + up;
            wire(f - a, f, .13f * s, rim);
            wire(f - z, f, .12f * s, rim * .7f);
            if (r.f() < .29f) wire(f - a - up * .07f, f - up * .07f, .18f * s, glass * 1.4f);
        }
    };
    if (h > 17) {
        box(h * .26f, true);
        a = a * .79f;
        z = z * .81f;
        w *= .79f;
        d *= .81f;
        h *= .74f;
    }
    if (h > 24) {
        P bottom = p + (a + z) * .5f;
        box(h * .72f, true);
        P top = p + (a + z) * .5f;
        wire(bottom, top, .24f, glass * .44f);
        wire(top - a, top, .23f, hot);
        wire(top - z, top, .23f, hot);
        a = a * .71f;
        z = z * .71f;
        w *= .71f;
        d *= .71f;
        h *= .28f;
    }
    box(h, true);
    // Rooftop service blocks and louvres
    if (w > 3 && h > 2) {
        P ra = a, rz = z, roofCenter = p;
        int count = w > 8 ? 2 + (t.id % 2) : 1;
        for (int j = 0; j < count; j++) {
            p = roofCenter + ra * ((j + .5f) / count - .5f) + rz * (r.f() * .52f - .26f);
            a = ra * ((.29f + .47f * r.f()) / count);
            z = rz * (.15f + .24f * r.f());
            roof *= .82f;
            box(t.h > 22 && !j ? 1.7f : .3f + r.f() * .76f, false);
            for (int i = -2; i <= 2; ++i)
                wire(p + a * (i * .18f) - z * .42f, p + a * (i * .18f) + z * .42f, .11f * s, ink);
            wire(p + (a + z) * .5f, p + (a - z) * .5f, .12f * s, rim * .8f);
        }
        if (t.id % 5 == 0) {
            wire(roofCenter - ra * .41f - rz * .32f, roofCenter + ra * .34f - rz * .32f, .24f * s, rim * .4f);
            wire(roofCenter + ra * .34f - rz * .32f, roofCenter + ra * .34f + rz * .42f, .24f * s, rim * .4f);
        }
    }
    if (t.h > 19 || r.f() < .052f) {
        P tip = p + b.up * (1.8f + .21f * t.h * r.f());
        wire(p, tip, s * .15f, rim);
        wire(p, p + (tip - p) * .45f, s * .45f, side);
        bulb(tip, .26f * s, r.f() < .76f ? RED * RED * 5 : hot * 2);
    }
}
static void street(P p, P q, float scale, Rng &r) {
    P d = q - p;
    P n = P{-d.y, d.x} * (scale / d.len());
    wire(p, q, 2.55f * scale, ink, .88f);
    wire(p, q, 1.35f * scale, lamp * .055f);
    wire(p, q, .55f * scale, ink * .7f);
    for (int i = 0; i <= 7; i++)
        glow(p + d * (i / 7.f), 10 * scale, 5 * scale, lamp * (.014f + .036f * h2(i, int(q.x))));
    for (int a : {-1, 1}) {
        P m = p + n * (a * .68f);
        wire(m, m + d, .14f * scale, lamp * (.09f + .38f * r.f()));
        int count = int(d.len() / (3.2f * scale));
        for (int i = 0; i < count; i++) {
            P pos = m + d * ((i + .5f) / count);
            if (r.f() < .78f) bulb(pos, .24f * scale, hot * 2.52f);
            if (r.f() < .24f)
                wire(pos - n * (a * .36f), pos - n * (a * .36f) + d * (r.f() / count), .21f * scale,
                     a == 1 ? hot : lamp);
        }
    }
}
// Rail and highway approaches follow the banks around the bends.
static std::vector<P> pavement;
static void approach(P a, P b, P c, P d, float w) {
    auto curve = [&](float u) {
        float v = 1 - u;
        return a * (v * v * v) + b * (3 * u * v * v) + c * (3 * u * u * v) + d * (u * u * u);
    };
    for (int i = 0; i < 36; i++) {
        P p = curve(float(i) / 36), q = curve(float(i + 1) / 36), e = (q - p) * .084f;
        float t = sm(36, 25, i);
        if (t > .22f) pavement.push_back(p);
        wire(p - e, q + e, w * 4.5f, ink, t);
        wire(p - e, q + e, w * 2.5f, steel * .89f, t);
        P bed{0, (w < .8f ? -1.7f : 0) * w};
        float gauge = w < .8f ? 2.02f : 1.f;
        wire(p - e + bed, q + e + bed, w * .32f, lamp, t);
        bed.y += gauge * w;
        wire(p - e + bed, q + e + bed, w * .23f, hot * .93f, t);
        if (i % 3 == 0) bulb(p - P{0, w}, .28f * w, hot * 1.9f * t);
        if (i % 4 == 0) glow(p, 8 * w, 6 * w, lamp * .078f * t);
    }
}
static bool offRoad(P c, float radius) {
    for (auto p : pavement)
        if (sq(c.x - p.x) + sq((c.y - p.y) * 2.35f) < sq(radius + 2)) return false;
    return true;
}
static void grid(int side, std::vector<Building> &list) {
    Rng r{4196u + unsigned(side)};
    for (int i = -11; i <= 11; ++i)
        for (int j = -12; j <= 12; ++j) {
            float u = i * 52.f, v = j * 41.f;
            Plot block = project(u + 26, v + 20.5f, side);
            P p = block.p;
            if (p.x < 105 || p.x > 895 || p.y < 350 || p.y > 589 || margin(p, side) < -85 ||
                district(p, side) < .072f)
                continue;
            for (P d : {P{52, 0}, P{0, 41}}) {
                Plot start = project(u, v, side), end = project(u + d.x, v + d.y, side);
                P mid = (start.p + end.p) * .5f;
                if (mid.y < foot(mid.x) + 5 || margin(start.p, side) < 12 || margin(end.p, side) < 12 ||
                    margin(mid, side) < 12)
                    continue;
                float edge = std::min(district(start.p, side), district(end.p, side));
                if (edge > .21f && r.f() > .08f) street(start.p, end.p, block.scale * (d.x ? .74f : 1), r);
            }
            int nx = 2 + int(4 * r.f()), ny = 2 + int(3 * r.f());
            float gx = 47.f / nx, gy = 36.f / ny;
            for (int ia = 0; ia < nx; ia++)
                for (int ib = 0; ib < ny; ib++) {
                    Plot l = project(u + 2.5f + (ia + .5f) * gx, v + 2.5f + (ib + .5f) * gy, side);
                    P c = l.p;
                    float den = district(c, side) * (.61f + .78f * n2(c.x * .038f, c.y * .072f));
                    if (c.y < foot(c.x) + 8 || c.y > 566 || margin(c, side) < 13 + l.scale * 6 ||
                        den < .17f + .53f * r.f())
                        continue;
                    float h =
                        1.8f + (2.4f + 3 * r.f()) * den + sq(r.f()) * den * (16 + 32 * sm(.56f, 1.15f, den));
                    h *= .7f + .65f * sm(404, 493, c.y);
                    float w = gx * (.48f + .39f * r.f()), d = gy * (.49f + .4f * r.f());
                    int id = 1 + int(r.f() * 100000);
                    bool light = r.f() > .66f;
                    if (!offRoad(c, .5f * sqrtf(w * w + d * d) * l.scale)) continue;
                    float hill = expf(-sq((c.x - 742) / 55) - sq((c.y - 499) / 22));
                    h *= 1 + hill * (.7f + 2.2f * h1(id + 47));
                    if (c.y > 414 && c.x > 430 && c.x < 551) h = fminf(h, fmaxf(2, (c.y - 420) * .71f));
                    if (sq((c.x - 752) / 20) + sq((c.y - 501) / 11) < 1) continue;
                    list.push_back({l, w, d, h, id, den});
                    panel(c - l.a * (gx * .52f) - l.b * (gy * .55f), l.a * gx, l.b * (gy * 1.15f), ink, .59f);
                    if (light) bulb(c + l.b * (gy * .47f), .35f * l.scale, hot * 2.4f);
                }
        }
}
// Two levels of traffic. A low railway above the tailrace and a high
// suspension crossing at the broad bend.
static void crossing(float y, float s, bool high) {
    float x = stream(y), w = widthAt(y);
    P o{x, y}, axis{1, high ? -.074f : .044f};
    P lift{.072f * s, -s};
    float span = w * (high ? 1.93f : 1.64f);
    auto arch = [&](float dx) { return o + axis * dx + lift * ((high ? 7.2f : 4.2f) * (1 - sq(dx / span))); };
    wire(o - axis * span + lift * -1.6f, o + axis * span + lift * -1.6f, s * 3.5f, ink, .25f);
    for (int i = -1; i <= 1; i++) {
        if (high && !i) continue;
        float dx = i * w * .74f;
        P k = o + axis * dx;
        panel(k + P{-2.6f, 1.6f} * s, axis * (5.2f * s), lift * 2.9f, steel * .83f);
        wire(k + lift * (-.4f), arch(dx), s * 2.2f, ink);
        wire(k + lift * (-.4f) + axis * (s * .92f), arch(dx) + axis * (s * .92f), s * .36f, rim);
    }
    for (int i = -28; i < 28; i++) {
        P a = arch(i * span / 28), b = arch((i + 1) * span / 28);
        P extension = (b - a) * .08f;
        wire(a - extension, b + extension, 4.6f * s, ink);
        wire(a - extension - lift * 1.5f, b + extension - lift * 1.5f, s * .28f, rim);
        wire(a - extension + lift * .8f, b + extension + lift * .8f, 1.94f * s, steel * .53f);
        wire(a - extension + lift * 1.7f, b + extension + lift * 1.7f, s * .26f, hot);
        wire(a - extension - lift * .32f, b + extension - lift * .32f, s * .29f, lamp * .9f);
        if (i % 2 == 0) {
            wire(a, a + lift * 1.45f, .11f * s, ink);
            bulb(a + lift * 1.45f, .29f * s, hot * 2);
        }
        if (h1(i + 103) < .41f) {
            P d = lift * (i % 2 ? 1.13f : .41f);
            wire(a + d, a + d + (b - a) * .85f, .34f * s, i % 2 ? cold * 2 : lamp * 1.7f);
        }
    }
    if (!high) return;
    float pylon = w * .74f;
    for (int j : {-1, 1}) {
        float dx = pylon * j;
        P foot = arch(dx), apex = foot + lift * 24;
        for (int k : {-1, 1}) {
            P a = foot + P{.84f, .98f} * k, b = apex + P{.38f, .5f} * k;
            wire(a, b, s * 1.7f, ink);
            wire(a + axis * .59f, b + axis * .59f, s * .27f, rim);
            wire(a + lift * 3.3f, b - lift * 2.4f, s * .19f, lamp * .71f);
            bulb(b, .32f, lamp * 1.9f);
        }
        wire(foot + lift * 14, apex, .54f, ink);
        for (int k : {6, 16, 21})
            wire(foot + lift * k, foot + lift * k + P{1, 1}, s * .86f, ink);
    }
    auto cable = [&](float dx) {
        float f = fabsf(dx);
        float z = f <= pylon ? 4 + 20 * sq(f / pylon) : 2 + 22 * sq((span - f) / (span - pylon));
        return arch(dx) + lift * z;
    };
    for (int i = -40; i < 40; i++) {
        float dx = i * span / 40;
        P a = cable(dx), b = cable(dx + span / 40);
        wire(a, b, .41f, ink);
        wire(a + lift * .26f, b + lift * .26f, .16f, hot);
        if (i % 2 == 0) wire(a, arch(dx), .16f, ink);
    }
}
// Patches of firs between the outlying streets and the river.
static void copses() {
    Rng rng{47712};
    for (int j = 0; j < 2100; j++) {
        P p{123 + 716 * rng.f(), 371 + 173 * rng.f()};
        float d = margin(p, p.x < stream(p.y) ? -1 : 1);
        if (d < 7 || p.y < foot(p.x) + 10) continue;
        float cover = fbm2(p.x * .03f, p.y * .063f, 4);
        if (cover < .37f) continue;
        float light = expf(-d * .042f);
        for (int i = 0; i < 14; i++) {
            P pt{p.x + 11 * rng.f(), p.y + 4 * rng.f()};
            float h = (.6f + 2.5f * rng.f()) * sm(335, 535, p.y);
            float marginAtBase = margin(pt, pt.x < stream(pt.y) ? -1 : 1);
            if (marginAtBase < 9 || pt.y < foot(pt.x) + 12) continue;
            V3 shade = ink * .23f + rim * (light * .38f) + lamp * (.007f * rng.f());
            wire(pt, pt - P{0, h}, .16f, shade);
            for (int m = 0; m < 5; m++) {
                float a = .1f + .175f * m;
                P tip = pt - P{0, h * a};
                wire(tip - P{h * (1 - a) * .17f, 0}, tip + P{h * (1 - a) * .19f, 0}, h * .23f, shade);
            }
        }
    }
}
static void init() {
    copses();
    std::vector<Building> list;
    approach({571, 482.5f}, {546, 484}, {502, 507}, {447, 499}, .94f);
    approach({718, 471.5f}, {756, 469}, {756, 443}, {726, 432}, .94f);
    // Follow the arch tangent out onto the embankments.
    float railSpan = widthAt(413) * 1.64f;
    float grade = 2 * 4.2f * .73f / railSpan;
    P left{492 - railSpan, 413 - railSpan * .044f};
    P right{492 + railSpan, 413 + railSpan * .044f};
    approach(left, left - P{17, 17 * (.044f - grade)}, {406, 400}, {376, 407}, .73f);
    approach(right, right + P{23, 23 * (.044f + grade)}, {597, 396}, {641, 407}, .73f);
    for (int side : {-1, 1})
        grid(side, list);
    // Two terraced towers on the same grid, just above the near crossing.
    Plot tower = project(140, 213, 1);
    tower.p = {745, 502};
    list.push_back({tower, 14, 13, 57, 37841, 1.2f});
    tower.p = {760, 498};
    list.push_back({tower, 11, 12, 38, 9734, 1.1f});
    std::sort(list.begin(), list.end(), [](auto &a, auto &b) { return a.l.p.y < b.l.p.y; });
    bool rail = false, road = false;
    for (const auto &t : list) {
        if (!rail && t.l.p.y > 414) {
            crossing(413, .73f, false);
            rail = true;
        }
        if (!road && t.l.p.y > 478) {
            crossing(477, 1, true);
            road = true;
        }
        highrise(t);
    }
    // Catch the light of whole blocks in the valley mist.
    for (const auto &t : list) {
        P p = t.l.p;
        float w = t.w * t.l.scale;
        float bright = h1(t.id + 53);
        glow(p, w * 2.3f, w * 1.5f, lamp * (.029f * t.density * bright));
        if (bright > .83f) {
            P c = p + t.l.up * (t.h * .55f);
            glow(c, w * 3.6f, w * 2.1f, lamp * (.086f * t.density));
        }
    }
    glow({348, 429}, 109, 48, lamp * .074f);
    glow({287, 472}, 97, 43, lamp * .048f);
    glow({477, 469}, 105, 55, lamp * .032f);
    glow({674, 411}, 68, 41, lamp * .032f);
    glow({763, 479}, 97, 68, lamp * .074f);
}
} // namespace town
