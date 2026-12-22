// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// A cast iron arch over the fern walk. Copper bosses pick out the web
// of diagonal braces. Long scarves of ivy hang from the spring points.
static void ribs() {
    constexpr int teeth = 64;
    V3 center = {-2.38f, 2.78f, 15.24f};
    auto arc = [&](float i, float r) {
        float a = i * (PI / teeth);
        return center + v3(r * cosf(a), r * sinf(a), 0);
    };
    for (int k = 0; k < teeth; k++) {
        V3 x = arc(k, 8.42f), y = arc(k + 1, 8.42f);
        V3 a = arc(k, 9.04f), b = arc(k + 1, 9.04f);
        paint(DARK);
        rcone(x, y, .099f, .099f);
        rcone(a, b, .12f, .12f);
        rcone(x, a, .036f, .036f);
        rcone(x, b, .028f, .028f);
        cast(COPPER * .57f);
        rcone(x + FRONT * .093f, y + FRONT * .093f, .023f, .023f);
        sph(x + FRONT * .08f, .062f);
        if (k % 4 == 0) {
            V3 p = arc(k, 8.736f);
            paint(DARK);
            cyl(p + FRONT * .091f, p - FRONT * .088f, .177f);
            cast(BRASS);
            sph(p + FRONT * .076f, .105f);
            paint(STEEL);
            cyl(p + FRONT * .17f, p + FRONT * .198f, .038f);
        }
    }
    for (int k : {0, teeth}) {
        V3 p = arc(k, 8.74f);
        paint(STEEL);
        cyl(p - UP * 3, p, .48f);
        for (int j = 0; j < 23; j++) {
            V3 q = arc(k == 0 ? j * .56f : teeth - j * .56f, 8.57f);
            shrub(q, roll(.43f, .95f), 21);
            garland(q, roll(.74f, 3.15f), roll(.12f, .25f));
        }
    }
}
// A barrel vault of iron and leaded lights. The sloping panes lap like
// shingles, with a decorative cast-iron knee under each principal arch.
static void greenhouse() {
    const float radius = 10.5f, spring = 5.2f;
    auto arc = [&](float a, float x, float inset = 0) {
        return v3(x, spring + sinf(a) * (radius - inset), 12.5f + cosf(a) * (radius - inset));
    };
    const int bays = 20;
    for (int i = -2; i < bays - 4; i++) {
        float a = PI * i / bays, b = PI * (i + 1) / bays;
        V3 start = i < 0 ? v3(0, spring + i * 3.2f, 23) : arc(a, 0);
        V3 end = i < 0 ? start + UP * 3.2f : arc(b, 0);
        V3 pane = end - start, out = norm(cross(RIGHT, pane));
        V3 middle = mix(start, end, .5f);
        pen(GLAZING, {}, 0);
        Prim &glass = prims[box(middle + out * .047f, {26, len(pane) * .505f, .025f})];
        glass.Vv = norm(pane);
        glass.Wv = out;
        paint(DARK);
        beam(start - RIGHT * 26, start + RIGHT * 26, .048f, .067f);
        for (int j = -13; j <= 13; j++) {
            float x = j * 1.83f;
            bool major = j % 3 == 0;
            float w = major ? .123f : .034f;
            paint(DARK);
            rcone(start + RIGHT * x, end + RIGHT * x, w, w);
            if (!major) continue;
            cast(STEEL);
            V3 p = start + RIGHT * x - out * .23f, q = end + RIGHT * x - out * .23f;
            rcone(p, q, .038f, .038f);
            for (int k = 0; k <= 5; k++) {
                V3 t = mix(p, q, k / 5.f);
                cast(COPPER * .53f);
                rcone(t, t + out * .25f, .018f, .018f);
                sph(t, .044f);
            }
            if (i == 0) {
                for (int side : {-1, 1}) {
                    V3 center = p + RIGHT * (side * 2.3f) - UP * .3f;
                    V3 last = p - UP * .3f;
                    for (int k = 1; k <= 32; k++) {
                        float t = k * PI / 64;
                        V3 tip = center + (UP * sinf(t) - RIGHT * (side * cosf(t))) * 2.3f;
                        paint(DARK);
                        rcone(last, tip, .06f, .06f);
                        if (k % 2 == 0) {
                            cast(COPPER);
                            sph(tip, .081f);
                            rcone(tip, v3(tip.x, 7.31f, tip.z), .019f, .019f);
                        }
                        last = tip;
                    }
                }
                paint(DARK);
                box({x, 7.31f, p.z}, {2.75f, .065f, .09f});
            }
        }
    }
    pen(GLAZING, {}, 0);
    box({0, 7, -3}, {26, 10, .1f});
    for (int s : {-1, 1})
        box({25.f * s, 7, 7}, {.13f, 10, 18});
    for (int i = 0; i < 56; i++) {
        float x = (roll() < .52f ? -1 : 1) * roll(6.37f, 15.4f);
        float a = roll(.33f, 1.31f);
        V3 p = arc(a, x, .15f);
        shrub(p, roll(.4f, 1.06f), 19);
        garland(p, roll(1, 4.21f), roll(.13f, .25f));
    }
    for (float x : {-10.98f, -5.49f, 0.f, 5.49f, 10.98f}) {
        cast(STEEL);
        cyl({x, 0, 22.3f}, {x, 7.43f, 22.3f}, .17f);
        for (int i = 0; i < 16; i++) {
            V3 p = v3(x, roll(1, 8.63f), 22.23f) + jitter(.45f);
            shrub(p, roll(.48f, 1.03f));
            if (i % 4 == 0) garland(p, roll(.65f, 2.17f));
        }
    }
    for (int i = 0; i < 3; i++) {
        V3 a = {roll(-17, -11), roll(9.22f, 11.45f), 16.1f}, b = {roll(10, 15), roll(9.77f, 13.1f), 20.06f};
        paint(DARK);
        wire(a, a + v3(4, -3, 0), b + v3(-8, -4, 0), b, roll(.015f, .043f), 74);
    }
    lamp({-3.8f, 10, 19}, AQUA * 105, 1.65f);
    lamp({8.4f, 8, 8.47f}, AQUA * 18, .58f);
}

// Leaves and wings have extremely thin edges. Emit both faces.
static void membrane(int first, int rows, int cols) {
    int reverse = verts.size();
    for (int i = 0; i <= rows; ++i)
        for (int j = cols; j >= 0; --j) {
            auto v = verts[first + i * (cols + 1) + j];
            v.n = -v.n;
            verts.push_back(v);
        }
    for (int k : {first, reverse})
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                quad(k + i * (cols + 1) + j, cols + 1, base());
}
// A narrow curled leaf bends at the rib and turns towards the light.
static void blade(V3 a, V3 b, V3 n, float width, V3 color) {
    V3 d = b - a, side = norm(cross(n, d)), up = norm(cross(d, side));
    float curve = roll(.17f, .6f), ripple = roll(-.6f, .6f);
    int rows = 8;
    pen(BLADE, color, .027f, .61f);
    int first = verts.size();
    for (int i = 0; i <= rows; i++) {
        float v = i / float(rows), k = fmaxf(.01f, sinf(PI * v));
        V3 rib = a + d * v + up * (width * curve * k) + side * (ripple * width * v * k);
        for (int j = -2; j <= 2; j++) {
            float u = .5f * j;
            V3 q = rib + (side * u + up * (.33f * u * u + .13f * u * sinf(16 * v))) *
                             (width * sqrtf(k) * (1.19f - .43f * v));
            V3 nn = norm(up - side * (.67f * u) - norm(d) * (curve * cosf(PI * v) * .57f));
            verts.push_back({q, nn, {u, v, 0}});
        }
    }
    membrane(first, rows, 4);
    // Dew catches a pinprick from the valve above the leaflet.
    float sprinkle = h1(first * 6143u);
    if (sprinkle < .27f && a.z < 13.2f) {
        int row = sprinkle < .068f ? 4 : 7;
        V3 c = verts[first + row * 5 + 2].p;
        float r = (.008f + .013f * h1(first + 7)) * sm(.012f, .062f, width);
        if (r > .003f) {
            c += up * (.74f * r);
            pen(ENAMEL, DARK * .48f, .42f, .04f);
            sph(c, r);
            lit(c.x > 0 ? SUN : AQUA, 2.7f);
            sph(c + norm(FRONT * .73f + UP + RIGHT * .42f) * r, r * .22f);
        }
    }
}
static void frond(V3 origin, V3 reach, V3 face, float bow, float width) {
    V3 side = norm(cross(reach, face));
    float drift = roll(-.32f, .32f), phase = roll(0, 6);
    auto stem = [&](float t) {
        return origin + reach * t + UP * (bow * sinf(PI * t)) + side * (drift * t * sinf(PI * t));
    };
    V3 color = mix(GREEN * v3(.61, .84, .46), ACCENT * v3(.88, 1.57, .58), roll());
    V3 prev = origin;
    int count = int(roll(19, 32));
    for (int i = 1; i <= count; i++) {
        float t = i / float(count);
        V3 c = stem(t), dir = norm(c - prev);
        pen(LEAF, color * 1.35f);
        rcone(prev, c, width * (.024f - .017f * t), width * (.024f - .017f * t));
        prev = c;
        if (i < 3) continue;
        V3 ax = norm(cross(dir, face)), front = norm(cross(ax, dir));
        for (int s : {-1, 1}) {
            float length =
                width * sqrtf(fmaxf(.001f, sinf(3.12f * t))) * roll(.85f, 1.11f) * (1.29f - .64f * t);
            V3 end = c + (ax * (s * (1 - t * .36f)) + dir * (.31f + sq(t) * 1.44f) +
                          front * (.16f * sinf(phase + 11 * t) + roll(-.12f, .12f))) *
                             length;
            blade(c, end, front + ax * (.2f * s) + jitter(.14f),
                  (.047f + .028f * t) * width * roll(.8f, 1.12f), color * roll(.8f, 1.19f));
        }
    }
}

// A young frond still rolled up into a shepherd's crook. Two ranks of
// leaflets open along the shoulder, the last ones still pressed flat.
static void crozier(V3 root, float r, float lean, float turn) {
    V3 side = radial(turn);
    V3 base = root + (UP + side * lean) * r;
    V3 v = norm(UP + side * lean), u = norm(side - UP * lean);
    V3 normal = norm(cross(u, v));
    V3 color = mix(GREEN, ACCENT, roll()) * v3(1.41f, 1.75f, .55f);
    auto point = [&](float t) {
        if (t <= 0) return base + (v * t + u * (.16f * sq(t))) * r;
        float angle = 8.21f * t, radius = .117f * (1 - .86f * t);
        return base + (u * (.117f - radius * cosf(angle)) + v * (radius * sinf(angle))) * r;
    };
    V3 last = point(-1);
    for (int j = -39; j <= 85; ++j) {
        float t = j <= 0 ? j / 40.f : j / 85.f;
        V3 q = point(t), tangent = norm(q - last), out = norm(cross(tangent, normal));
        float w = r * (.015f - .0068f * t);
        pen(LEAF, color);
        penEmis = color * (.06f + .48f * sat(t));
        rcone(last, q, w, w);
        last = q;
        if (j < -34 || j > 35 || j % 2 == 0) continue;
        for (int s : {-1, 1}) {
            float scale = r * (.047f - .044f * t) * roll(.76f, 1.08f);
            V3 d = (out * -.73f + tangent + normal * (s * .77f)) * scale;
            leaf(q, q + d, scale * .31f, color, normal + jitter(.41f));
            prims.back().emis = color * (.28f + .86f * sat(t));
        }
    }
}
static void gardens() {
    seeds.s = 54406;
    ribs();
    seeds.s = 7261;
    for (int i = 0; i < 260; i++) {
        float z = roll(6.1f, 21.7f);
        V3 p = {roll(-15, 15), roll(0, .96f), z};
        if (len(v3(p.x - 3.09f, 0, p.z - 12.1f)) < 2.48f) continue;
        float r = roll(.53f, 1.45f);
        pen(STONE, MOSS);
        ell(p, v3(1, .6f, 1) * r);
        shrub(p + UP * (.48f * r), r);
        if (i % 2 == 0) fern(p + UP * (.63f * r), r * 1.12f);
        if (i % 3 == 0)
            for (int j = 0; j < 11; j++) {
                V3 d = radial(roll(0, 6.29f));
                float s = roll(.4f, 1.52f);
                blade(p, p + (d + UP * roll(.17f, 1.5f)) * s, UP + jitter(.39f), s * roll(.12f, .29f),
                      MOSS * roll(.73f, 1.68f));
            }
    }
    for (int s : {-1, 1}) {
        for (int i = 0; i < 13; i++) {
            V3 p = {s * roll(4.95f, 6.9f), roll(1.1f, 1.81f), roll(4.8f, 7.13f)};
            V3 dir = {-s * roll(.81f, 2.21f), roll(.74f, 2.36f), roll(-.63f, 1.22f)};
            frond(p, dir, FRONT + jitter(.26f), roll(.41f, .87f), roll(.42f, .72f));
        }
    }
    frond({-2.66f, 1.26f, 6.9f}, {2.82f, 1.17f, 1.3f}, FRONT + UP * .5f, .86f, .67f);
    frond({-4.13f, 1.86f, 7.67f}, {2.34f, 1.89f, .74f}, FRONT + UP * .31f, .75f, .61f);
    frond({3.36f, 1.41f, 7.06f}, {-2.86f, .57f, -.48f}, FRONT + UP * .31f, .33f, .58f);
    frond({6.87f, 1.45f, 10.63f}, {-2.64f, 2.52f, .34f}, FRONT + UP * .2f, 1.06f, .73f);
    frond({-.35f, 1.49f, 11.23f}, {1.88f, 1.11f, -1.61f}, FRONT + UP * .47f, .35f, .48f);
    for (V3 root : {v3(-2.29f, 1.06f, 7.94f), v3(2.03f, .84f, 7.18f), v3(3.89f, 1.05f, 9.26f)}) {
        crozier(root, roll(1.71f, 2.17f), -.27f, roll(-.44f, .45f));
        crozier(root, roll(1.37f, 1.53f), .23f, roll(-.35f, .14f));
    }
    for (int i = 0; i < 5; ++i) {
        V3 p = v3(4.75f, 1.31f, 7.8f) + jitter(.41f);
        frond(p, v3(roll(-.22f, 1.14f), roll(2.22f, 3.33f), roll(1.11f, 1.44f)), FRONT + jitter(.16f),
              roll(.18f, .48f), roll(.39f, .77f));
    }
    frond({1.07f, 1.23f, 6.48f}, {-1.94f, .6f, 1.27f}, FRONT + UP * .42f, .37f, .44f);
    frond({4.97f, 1.36f, 8.4f}, {-2.87f, 1.11f, .37f}, FRONT + UP * .29f, .34f, .47f);
    lamp({2.01f, 4.42f, 7.57f}, SUN * 9.5f, .42f);
    lamp({-3.13f, 5.74f, 8.41f}, JADE * 19, .46f);
}

// Luna moths. Each leading edge is swept back over an eyespot on the
// hindwing, which narrows to a pair of trailing tails.
static void moth(V3 p, float r, float angle, float tilt, float fold, V3 glow) {
    V3 head = RIGHT * sinf(angle) + UP * cosf(angle);
    V3 span = RIGHT * cosf(angle) - UP * sinf(angle);
    V3 front = norm(FRONT + span * tilt);
    span = norm(cross(front, head));
    pen(SCALES, IVORY);
    penEmis = glow;
    rcone(p - head * (r * .38f), p + head * (r * .21f), r * .04f, r * .082f);
    sph(p + head * (.19f * r), r * .1f);
    if (r > .16f) {
        // The two compound eyes, feelers and short scales at the thorax.
        for (int s : {-1, 1}) {
            V3 eye = p + (head * .232f + span * (s * .061f) + front * .057f) * r;
            paint(DARK);
            sph(eye, r * .044f);
            lit(SUN, 2);
            sph(eye + (front * .036f + head * .017f) * r, r * .009f);
        }
        for (int k = 1; k <= 6; k++) {
            V3 point = p - head * (.056f * k * r);
            pen(SCALES, IVORY);
            penEmis = (k % 2 == 0 ? glow * .96f : EMBER * .81f);
            sph(point, r * (.092f - .005f * k));
        }
    }
    for (int side : {-1, 1}) {
        V3 axis = span * (side * cosf(fold)) + front * sinf(fold);
        V3 nose = p + head * (.22f * r);
        pen(SCALES, IVORY);
        penEmis = glow;
        wire(nose, nose + head * (r * .23f), nose + (head * .17f + axis * .19f) * r,
             nose + (head * .26f + axis * .25f) * r, r * .009f, 8);
        for (int back = 0; back <= 1; ++back) {
            int first = verts.size();
            float sweep = back ? -.34f : .44f;
            float w = back ? .72f : 1.04f;
            pen(SCALES, IVORY);
            penEmis = glow * (back ? .76f : 1);
            int rows = r > .16f ? 22 : 9;
            int cols = r > .16f ? 18 : 8;
            for (int i = 0; i <= rows; i++) {
                float u = float(i) / rows;
                float fan = powf(fmaxf(.007f, sinf(PI * u)), back ? .44f : .55f);
                for (int j = 0; j <= cols; ++j) {
                    float v = float(j) / cols, suffix = back ? sq(sm(.38f, .02f, v)) * sq(u) : 0;
                    float x = u * w * (back ? .95f : (.78f + .24f * v)) + .125f * suffix;
                    float y = u * sweep + (back ? -.18f : .055f) + fan * (v - .5f) * .81f - suffix * .37f;
                    y += .021f * sinf(26 * u) * fan * (1 - v);
                    x += .024f * sinf(21 * v) * sq(u);
                    V3 point = p + (axis * x + head * y + front * (fan * .18f + v * .03f)) * r;
                    verts.push_back({point, front, {u, v, float(back)}});
                }
            }
            membrane(first, rows, cols);
        }
    }
}
static void migration() {
    seeds.s = 8311;
    for (int i = 0; i < 58; i++) {
        float t = roll(0, 1);
        V3 p =
            mix(v3(-7, 4.1f, 17), v3(2.04f, 7.56f, 9.23f), t) + UP * sinf(t * PI * 2) * .74f + jitter(1.28f);
        if (t > .6f && p.x / p.z > .105f && p.x / p.z < .396f) p.x -= 3.1f;
        V3 color = mix(AMBER * 2, JADE * 1.3f, roll());
        moth(p, roll(.029f, .107f), roll(-1.1f, 1.54f), roll(-.83f, .8f), roll(-1.3f, 1.3f),
             color * roll(.66f, 2.12f));
    }
    moth({-.17f, 4.91f, 8.79f}, .173f, .34f, .18f, .18f, SUN * 2.21f + JADE * .36f);
    moth({-.97f, 4.27f, 7.72f}, .124f, -.31f, .38f, -.49f, JADE * 2.5f);
    moth({3.89f, 3.57f, 8.61f}, .142f, -.78f, -.36f, .31f, SUN * 3.75f);
    for (int j = 0; j < 1390; ++j) {
        V3 p = {roll(-11, 11), roll(1.38f, 10.84f), roll(5, 19)};
        lit(roll() < .6f ? JADE : AMBER, roll(.35f, 4.1f));
        sph(p, roll(.002f, .015f));
    }
}
