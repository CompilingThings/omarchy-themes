// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static const Axes bank = {norm(v3(1, 0, .46f)), Y, norm(v3(-.46f, 0, 1))};
static const V3 slot = {134, 0, -86};
static constexpr float unit = 13, rim = 3.5f * unit;
static V3 cell(float x, float y, float z) { return slot + bank.pt(x, y, z); }
static void gate() {
    // One missing page in the array. Rings of contact pads end exactly
    // at the red seal, leaving the interior without any structure.
    luminous({});
    bank.add(slot - Y * 1.12f, {rim, .31f, rim});
    for (int turn = 0; turn < 4; turn++) {
        Axes a = bank;
        a.turn(turn * PI * .5f);
        auto p = [&](float u, float v, float h) { return slot + a.pt(u, h, rim + v); };
        pen(SOCKET, ink, .082f, .43f);
        a.add(p(0, .52f, -4), {rim + .4f, 4.1f, 1.62f});
        ray(p(-rim + 1, -1, .27f), p(rim - 1, -1, .27f), .27f, ruby * 4);
        ray(p(-rim - .45f, .45f, .23f), p(rim + .45f, .45f, .23f), .11f, alarm * 1.45f);
        for (int j = -21; j <= 21; j++) {
            float u = j * 2;
            pen(SOCKET, ink * 1.69f);
            a.add(p(u, 1.4f, .23f), {.78f, .31f, .67f});
            if (j % 7 == 0)
                ray(p(u - .66f, 1.36f, .62f), p(u + .66f, 1.36f, .62f), .16f, flame * 3);
            else
                ray(p(u - .52f, .84f, .58f), p(u + .52f, .84f, .58f), .13f, alarm * 1.81f);
        }
        for (int k : {-1, 1}) {
            ray(p(k * (rim - 2.87f), -1.84f, .29f), p(k * (rim - 10.46f), -1.84f, .29f), .19f, flame * 3);
            ray(p(k * (rim - 2.87f), -1.84f, .29f), p(k * (rim - 1.84f), -2.87f, .29f), .19f, flame * 3);
        }
    }
}
static void tower(V3 c, float height, Rng &rng) {
    auto p = [&](float x, float y, float z) { return c + bank.pt(x, y, z); };
    int n = rng.f() < .46f ? 1 : 4;
    for (int i = 0; i < n; i++) {
        float h = height * (.36f + .93f * rng.f());
        V3 base = n == 1 ? c : p((i % 2 ? 1 : -1) * 2.67f, 0, (i < 2 ? 1 : -1) * 2.67f);
        float w = n == 1 ? 4.19f : 2.27f;
        float l = w * (.58f + .42f * rng.f());
        pen(RISER, ink * (.43f + .48f * rng.f()));
        bank.add(base + Y * h * .49f, {w, h * .49f, l});
        pen(RISER, ink * .76f);
        bank.add(base + Y * h * .90f, {w * .74f, h * .18f, l * .93f});
        int m = 2 + (i % 2);
        for (int j = 1; j < m; j++) {
            pen(RISER, DARK_FOREGROUND * .84f);
            bank.add(base + Y * h * (.97f * j / m), {w + .14f, .21f, l + .14f});
        }
        if (rng.f() > .42f) {
            V3 t = base + Y * h * 1.08f;
            pen(RISER, ink);
            cyl(t, t + Y * 4, .11f);
            light(t + Y * 4, .24f, alarm * 6);
        }
        if (rng.f() > .56f) {
            V3 ld = base + bank.pt(-w * .77f, 0, -l - .028f);
            ray(ld + Y * h * .62f, ld + Y * h * .97f, .093f, (i % 2 ? ice : brass) * .53f);
        }
    }
}
static void grid() {
    Rng rng{3186};
    gate();
    pen(SOCKET, ink * .74f);
    bank.add(slot - Y * 11, {1040, 1, 1040});
    for (int j = -88; j <= 88; j++)
        for (int i = -88; i <= 88; i++) {
            int d = std::max(abs(i), abs(j));
            if (d < 4)
                continue;
            V3 p = cell(i * unit, 0, j * unit);
            if (p.z > 580 || p.z < -200 || fabsf(p.x) > .76f * p.z + 346)
                continue;
            float density = n2(i * .11f + 12, j * .09f + 19);
            float h = sm(3, 11, d) * (.5f + 10 * sq(rng.f()) * density);
            p.y = h;
            float w = 6.13f - ((i + 91) % 7 == 4 ? .69f : 0), l = 6.13f - ((j + 91) % 7 == 4 ? .69f : 0);
            float variation = .25f + .85f * rng.f();
            pen(CASING, ink * variation, .043f, .45f);
            bank.add(p - Y * (6 + h * .5f), {w, 6 + h * .5f, l});
            if (p.z > 265)
                continue;
            pen(PANEL, ink * (.35f + .79f * rng.f()), .059f, .45f);
            bank.add(p + Y * .22f, {w - .54f, .32f, l - .54f});
            if (d > 7 && density > .62f && rng.f() > .61f)
                tower(p, 6 + sq(rng.f()) * (p.z < 180 ? 49 : 36), rng);
            if ((i + 91) % 7 == 4) {
                float x = i * unit - .52f * unit;
                V3 a = cell(x, .24f, (j - .51f) * unit), b = cell(x, .24f, (j + .51f) * unit);
                ray(a, b, .087f, ice * (.25f + .4f * rng.f()));
                ray(a - bank.x * .42f, b - bank.x * .42f, .074f, ice * .32f);
            }
            if ((j + 91) % 7 == 4) {
                float z = j * unit - .52f * unit;
                V3 a = cell((i - .51f) * unit, .44f, z), b = cell((i + .51f) * unit, .44f, z);
                ray(a, b, .08f, brass * (.33f + .6f * rng.f()));
            }
        }
}
static void arraySurface(const Prim &pr, const Hit &h, V3 p, V3 rd, Surf &s) {
    int face = h.face % 3;
    float x = face == 0 ? h.lp.z : h.lp.x, y = face == 1 ? h.lp.z : h.lp.y;
    float w = face == 0 ? pr.h.z : pr.h.x, l = face == 1 ? pr.h.z : pr.h.y;
    float u = w - fabsf(x), v = l - fabsf(y), edge = fminf(u, v);
    float id = h1(pr.seed), local = h2(pr.seed + floorf(x), floorf(y));
    V3 color = id < .43f ? brass : id > .73f ? ice : ruby;
    float grain = n2(x * .67f, y * 3.76f) + n2(x * 1.75f, y * 8.8f);
    s.alb *= .82f + .22f * grain;
    if (edge < .063f) {
        V3 n = u < v ? (face == 0 ? pr.Wv : pr.U) : (face == 1 ? pr.Wv : pr.Vv);
        s.n = norm(s.n + n * ((u < v ? x : y) < 0 ? -1 : 1));
        s.alb = FOREGROUND * .34f;
    } else if (edge > .17f && edge < .27f)
        s.alb *= .16f;
    if (face == 1 && pr.mat == PANEL) {
        if (edge > .37f && edge < .44f)
            s.alb *= 2;
        if (u < .74f && v > .86f && u > .55f && fr(y * 1.25f) > .27f) {
            s.emis = color * sq(local) * .21f;
            s.alb = brass * .54f;
        }
        if (v < .77f && v > .56f && u > 1 && fr(x * 1.32f) < .78f && local > .38f)
            s.emis = color * (.16f + .82f * id);
        if (edge > 1) {
            float a = fabsf(x), b = fabsf(y);
            float module = h2(floorf(x * 1.26f), pr.seed + floorf(y * .68f));
            if (id < .58f) {
                if (a < .39f)
                    s.alb *= .36f;
                else if (fr((a - .39f) * 1.26f) < .096f || fr(y * .68f) < .086f)
                    s.alb *= .13f;
                else
                    s.alb *= .41f + module;
                if (a < .14f && module > .78f && fr(y * .68f) < .71f)
                    s.emis = color * .53f;
            } else if (a > 3 || b > 3) {
                float c = fmaxf(a, b);
                if (c < 3.11f || c > 3.82f)
                    s.alb *= .22f;
                if (c > 3.3f && c < 3.43f)
                    s.emis = color * .067f;
                if (c > 3.9f && module > .89f)
                    s.emis = color * .31f;
            }
        }
    }
    if (face != 1) {
        if (fr(x * 1.49f) < .21f || fr(y * .86f) < .19f)
            s.alb *= .21f;
        else if (local > .77f && fr(y * .86f) < .34f)
            s.emis = color * (pr.mat == RISER ? .58f : .23f);
        if (u < .38f && u > .17f)
            s.emis = color * (id * .31f);
        if (v < .49f && v > .31f && fr(x * 1.8f) < .71f)
            s.emis = color * (id * .41f);
    }
    // Lacquer reflects the dipping shaft and the red boundary.
    V3 q = p - slot;
    float dist = fabsf(fmaxf(fabsf(dot(q, bank.x)), fabsf(dot(q, bank.z))) - rim);
    float red = expf(-dist * .12f);
    V3 ray = rd - s.n * (2 * dot(rd, s.n));
    V3 n = norm(cross(ray, sweep));
    float t = dot(p - origin, n);
    float u0 = dot(p - origin, sweep);
    float light = sm(-rear - 11, -rear + 8, u0) * sm(front + 7, front - 4, u0);
    float spread = 6 + .085f * (front - u0);
    float glint = expf(-sq((t + grain * 1.2f) / spread)) * light * sm(-.05f, .51f, ray.y);
    float cloud = .73f + .52f * fbm2(p.x * .036f, p.z * .036f, 4);
    glint *= cloud * (.72f + .46f * h1(pr.seed));
    V3 reflection = mix(ruby, silver, sm(-42, 24, u0));
    s.emis +=
        (ruby * (red * 3.2f) + reflection * (glint * 4.26f)) * (s.alb + ink * .39f) * (.61f + 1.04f * id);
}
static V3 air(V3 o, V3 d, float t, float &tr) {
    V3 p = o + d * t;
    V3 at = point - o;
    V3 delta = (d * dot(at, d) - at);
    float r2 = dot(delta, delta);
    V3 flare = selene * (expf(-r2 * .12f) * .58f + expf(-r2 * .008f) * .124f +
                         expf(-sq(delta.x / 15.f) - sq(dot(cam.up, delta) / .22f)) * .91f +
                         expf(-sq(delta.x / .27f) - sq(dot(cam.up, delta) / 6.f)) * .57f);
    V3 offset = p - slot;
    float empty = fmaxf(fabsf(dot(offset, bank.x)), fabsf(dot(offset, bank.z)));
    if (empty < rim - 1.1f && p.y < -.42f)
        return flare;
    if (p.y > 71)
        return {};
    float ux = d.x / -d.y, uz = d.z / -d.y;
    float scatter = expf(-sq((ux - 1.01f) * 1.5f) - sq((uz - 1.82f) * .66f));
    float depth = sm(241, 752, t);
    V3 haze = mix(silver, selene, .33f) * (.052f + .17f * scatter);
    float density = .058f + .81f * depth;
    tr = 1 - density;
    V3 c = haze * density;
    V3 q = o + d * ((53 - o.y) / d.y);
    float x = q.x * .0097f, z = q.z * .014f;
    float a = fbm2(x + 9, z - 1, 5);
    float b = fbm2(x - a * 1.72f, z + a * 2, 6);
    float f = fbm2(2 * x + 2.7f * b, 3 * z - 3.7f * a + b * 2, 6);
    float wisp = fbm2(3 * x + 4.2f * a + f * 3, 10 * z - 5.7f * b + f * 1.3f, 5);
    float cover = sm(.61f, 1.36f, .57f * a + .57f * b + .62f * f + .24f * wisp) *
                  sm(30, 131, q.z + 91 + 74 * b) * sm(55, 9, p.y);
    float curl = fbm2(4 * x + 2 * wisp + f, 4 * z + 2 * b + 2 * wisp, 5);
    float eddy = sm(.31f, .66f, curl * .43f + f * .57f);
    cover *= .58f + .78f * eddy;
    cover *= .53f + .94f * wisp;
    V3 nose = p - point;
    float cone = expf(-sq(len(nose) * .021f)) * (.36f + .86f * f);
    c += silver * (cone * .11f);
    float vapour = sm(.81f, 1.28f, curl + b) * sm(35, 8, p.y);
    c += selene * (.018f * vapour);
    c += haze * (cover * (.22f + 2 * scatter));
    tr *= 1 - .6f * cover;
    return (c + flare) * sm(71, 52, p.y);
}
