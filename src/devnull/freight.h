// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

enum { SKIN = M_USER, RAIL, CAST, LATCH, MEM, RUNNER };
const V3 alloy = mix(BLUE, FOREGROUND, .51f), steel = BLUE * .38f, rubber = BLUE * .043f;
static void lit(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < M_USER)
        return;
    float rim = sq(1 - sat(-dot(h.n, rd)));
    float sun = sat(.2f + .82f * dot(h.n, SUN_DIR));
    s.emis += ACCENT * (rim * .34f * sun);
    float heat = sm(115, 148, -p.z);
    float glint = sm(-32, -105, p.z);
    s.emis += (ORANGE * (.041f + sun * .25f + rim * .16f)) * glint;
    s.emis += mix(ORANGE, ACCENT, heat) * (sq(heat) * (.43f + sun + rim));
    if (pr.type != BOX) {
        s.emis += mix(azure, ACCENT, heat) * (.059f * rim + .19f * sun);
        return;
    }
    int face = h.face % 3, i = face == 0 ? 2 : 0, j = face == 1 ? 2 : 1;
    float u = axis(h.lp, i), v = axis(h.lp, j), a = axis(pr.h, i), b = axis(pr.h, j);
    float edge = fminf(a - fabsf(u), b - fabsf(v));
    float fres = gauss(edge / .015f);
    s.emis += (mix(ice, ORANGE, .31f + sun * .58f)) * (fres * (.022f + .52f * sun + .32f * rim));
    if (pr.mat == RUNNER) {
        s.emis += azure * (.42f * gauss((p.y + 8) / .44f));
        return;
    }
    if (pr.mat == CAST) {
        // Broken reflections on rolled steel. Round the lip towards
        // both adjoining faces over the last two centimetres.
        float width = fminf(.026f, .35f * fminf(a, b));
        float du = sm(width, 0, a - fabsf(u)), dv = sm(width, 0, b - fabsf(v));
        s.n = norm(h.n + (i == 0 ? pr.U : pr.Wv) * copysignf(du, u) +
                   (j == 1 ? pr.Vv : pr.Wv) * copysignf(dv, v));
        if (dist < 66) {
            float m = fbm2(pr.seed + 13 * u, v * 4, 4);
            s.alb *= .5f + .9f * m;
            s.emis += ORANGE * (sm(.6f, .86f, dot(s.n, SUN_DIR)) * (.048f + .25f * sq(m)));
        }
        return;
    }
    float q = fbm2(u * 3.7f + pr.seed, v * 2, 4);
    float grime = n2(u * 77 + 7 * q, v * 6);
    s.alb *= (.68f + .44f * q + .16f * grime);
    if (pr.mat == SKIN || pr.mat == MEM) {
        float off = h1(pr.seed);
        if (face == 2) {
            s.emis += ice * (.028f * (q + .34f) * sm(-b + .75f, -b, v));
            if (pr.mat == MEM) {
                float U = (u + a) * 6.35f, V = (v + b) * 5.34f;
                int x = int(U), y = int(V);
                if (fr(U) < .18f || fr(V) < .28f)
                    s.alb *= .26f;
                if (fr(U) > .32f && fr(U) < .89f && fr(V) > .46f && fr(V) < .81f && h2(x / 4, y / 2) > .52f)
                    s.emis += mix(azure, ice, h2(pr.seed, y)) * (1.58f * sq(h3(x, y, pr.seed)));
            }
        }
        if (face == 1) {
            float strip = fr(u * 2.f);
            if (strip < .07f)
                s.alb *= .41f;
            if (strip > .92f)
                s.alb *= 1.25f;
        }
        s.alb *= .96f + .25f * off - .67f * sm(.42f, .017f, edge);
    }
    if (pr.mat == RAIL) {
        float k = fr((u + a) * 4.5f);
        if (k < .035f)
            s.alb *= .08f;
        if (k > .92f)
            s.alb *= 1.28f;
        if (k > .24f && k < .74f && fabsf(v) < .5f * b)
            s.alb *= .52f;
        s.emis += ice * (.065f * gauss((v + b * .8f) * 24));
    }
    if (pr.mat == LATCH) {
        if (fabsf(v) < .76f * b && fabsf(u) < .9f * a && fr((u - v) * 4.34f) < .58f) {
            s.alb = ACCENT * .75f;
            s.emis += ACCENT * .18f;
        }
    }
}

// Interpolate the line in space, then invert arc length so each pair
// of bogies sits on the same two rails, even on the banked turn.
namespace freight {
static Path line({{24, -8, -10},
                  {17, -8.2f, -18},
                  {8.5f, -8.2f, -27},
                  {-2, -8.7f, -40},
                  {-21, -10, -60},
                  {-44, -5, -80},
                  {-55, 6.2f, -106},
                  {-31, 19, -131},
                  {24, 41, -151},
                  {74, 87, -174},
                  {117, 150, -194}});
static std::vector<float> length;
static V3 path(float d) {
    auto it = std::lower_bound(length.begin(), length.end(), d);
    int i = std::clamp(int(it - length.begin()), 1, int(length.size() - 1));
    float t = (d - length[i - 1]) / (length[i] - length[i - 1]);
    return line((i - 1 + t) / (length.size() - 1));
}

struct Chassis {
    V3 o, X, Y, Z;
    Chassis(float d, float half) {
        V3 a = path(d - half), b = path(d + half);
        o = (a + b) * .5f;
        X = norm(b - a);
        V3 up = {.075f - .29f * sm(75, 119, d), 1, .016f};
        Z = norm(cross(X, up));
        Y = cross(Z, X);
    }
    V3 pos(float x, float y, float z) const { return o + X * x + Y * y + Z * z; }
    void part(float x, float y, float z, float l, float h, float w) const {
        Prim &p = prims[box(pos(x, y, z), {l * .5f, h * .5f, w * .5f})];
        p.h.x *= len(X);
        p.h.y *= len(Y);
        p.U = norm(X);
        p.Vv = norm(Y);
        p.Wv = Z;
    }
};
static void wagon(float d, int id) {
    Chassis car(d, 3.72f);
    const float stretch = sm(9, 13, id);
    float shift = 2.3f * sq(stretch);
    car.o += car.X * shift;
    // Short containers leave room for overhang on the inside of the bend.
    float clearance = .06f * sm(34, 68, d) * sm(152, 125, d) + .16f * gauss((d - 109) / 17);
    car.X *= 1 + shift / 5.3f - clearance;
    car.Y *= 1 - sq(stretch) * .61f;
    auto sheet = [&](float x, float y, float z, float l, float h, float w) { car.part(x, y, z, l, h, w); };
    float warm = sm(113, 165, d);
    V3 signal = mix(ice, ACCENT, warm);
    V3 carpaint[] = {BLUE * .26f, ORANGE * .56f, BLUE * .52f,   alloy * .73f,
                     RED * .62f,  steel,         ACCENT * .58f, BACKGROUND};
    V3 paint = carpaint[id % 8];
    bool memory = (id % 4 == 3);
    pen(CAST, rubber);
    sheet(0, 1.03f, 0, 10.96f, .52f, 4.29f);
    sheet(0, .87f, 0, 12.3f / (1 - clearance), .24f, .82f);
    pen(RAIL, steel);
    sheet(0, 1.35f, 0, 11.1f, .27f, 4.57f);
    pen(memory ? MEM : SKIN, paint, .085f, .34f);
    sheet(0, 3.36f, 0, 10.33f, 3.68f, 4.02f);
    pen(SKIN, paint * .59f);
    sheet(0, 5.26f, 0, 10.54f, .19f, 4.16f);
    // Recessed roof plates, vents and a pair of longitudinals.
    for (int n = -6; n <= 6; n++) {
        pen(CAST, paint * (.42f + .39f * h2(id, n)));
        sheet(n * .758f, 5.34f, 0, .698f, .112f, 3.49f);
        if (n % 4 == 0) {
            pen(RAIL, rubber);
            sheet(n * .758f, 5.409f, 0, .55f, .11f, 2.84f);
            for (int j = -6; j <= 6; j++) {
                pen(CAST, steel);
                sheet(n * .758f, 5.465f, j * .2f, .49f, .055f, .07f);
            }
        }
    }
    for (int k : {-1, 1}) {
        pen(CAST, steel);
        sheet(0, 5.37f, k * 1.8f, 10.6f, .24f, .2f);
        lit(ACCENT * 1.8f);
        sheet(0, 5.49f, k * 1.8f, 9.9f, .045f, .056f);
        // Clamped door leaves and their locking rods.
        for (int j : {-1, 1}) {
            pen(SKIN, paint * .92f);
            sheet(k * 5.24f, 3.38f, j * .96f, .14f, 3.48f, 1.87f);
            for (int m = 0; m < 4; m++) {
                pen(CAST, paint);
                sheet(k * 5.323f, 2.07f + m * .84f, j * .967f, .08f, .55f, 1.62f);
            }
            for (float z : {.46f, 1.42f}) {
                pen(CAST, alloy * .6f, .18f, .26f);
                cyl(car.pos(k * 5.4f, 1.68f, j * z), car.pos(k * 5.4f, 5.11f, j * z), .047f);
                for (float y : {1.85f, 2.54f, 4.94f}) {
                    pen(CAST, steel);
                    sheet(k * 5.388f, y, j * z, .17f, .132f, .246f);
                }
            }
            pen(CAST, steel);
            sheet(k * 5.43f, 2.54f, j * .78f, .19f, .103f, .7f);
            lit(ORANGE * 3);
            sheet(k * 5.454f, 4.61f, j * 1.11f, .04f, .063f, .41f);
        }
        for (float y : {1.65f, 5.18f}) {
            pen(CAST, alloy * .47f, .14f, .28f);
            sheet(k * 5.29f, y, 0, .32f, .21f, 4.24f);
            pen(LATCH, rubber);
            sheet(k * 5.47f, y, 0, .044f, .136f, 1.86f);
        }
        // A bank of raised ribs. The blue cars are open-sided racks.
        for (int n = -11; n <= 11; n++) {
            float x = n * .426f;
            if (memory && n % 5 != 0)
                continue;
            pen(CAST, memory ? steel : paint * .95f, .069f, .32f);
            sheet(x, 3.38f, k * 2.046f, .194f, 3.28f, .13f);
            if (!memory) {
                sheet(x, 3.38f, k * 2.114f, .138f, 3.16f, .055f);
            }
        }
        for (float y : {1.64f, 5.17f}) {
            pen(CAST, paint * .67f);
            sheet(0, y, k * 2.11f, 10.57f, .28f, .17f);
            lit(y > 3 ? ORANGE * 1.8f : signal * 1.26f);
            sheet(0, y + .032f, k * 2.2f, 9.04f, .04f, .028f);
        }
        pen(CAST, steel);
        sheet(0, .946f, k * 2.124f, 10.4f, .35f, .24f);
        lit(azure * 2.76f);
        sheet(0, 1.054f, k * 2.26f, 9.42f, .07f, .05f);
        for (int j : {-1, 1}) {
            pen(CAST, steel * .96f);
            sheet(j * 5.14f, 3.42f, k * 2.086f, .365f, 3.68f, .32f);
            for (float y : {1.68f, 5.14f}) {
                pen(CAST, alloy * .69f);
                sheet(j * 5.136f, y, k * 2.073f, .52f, .43f, .443f);
                pen(CAST, rubber);
                sheet(j * 5.136f, y, k * 2.294f, .31f, .14f, .024f);
            }
            lit(j == 1 ? signal * 2 : ORANGE * 3);
            sheet(j * 5.14f, 4.78f, k * 2.252f, .09f, .31f, .037f);
            sheet(j * 5.14f, 2.13f, k * 2.252f, .09f, .45f, .037f);
            // Locking lugs, lift shoes and wheel hubs below the deck.
            pen(CAST, rubber);
            sheet(j * 3.72f, .59f, k * 1.66f, 2.91f, .82f, 1.2f);
            for (float x : {2.98f, 4.47f}) {
                auto disc = [&](float z0, float z1, float r) {
                    cyl(car.pos(j * x, .53f, k * z0), car.pos(j * x, .53f, k * z1), r * len(car.Y));
                };
                pen(CAST, steel);
                disc(1.94f, 2.34f, .468f);
                lit(signal * 1.48f);
                disc(2.33f, 2.35f, .347f);
                pen(CAST, rubber);
                disc(2.34f, 2.4f, .29f);
                pen(CAST, alloy * .5f);
                disc(2.38f, 2.43f, .14f);
                pen(CAST, steel * .34f);
                disc(2.422f, 2.45f, .105f);
                for (int n = 0; n < 8; n++) {
                    float angle = n * PI / 4;
                    V3 nut = car.pos(j * x + .221f * (len(car.Y) / len(car.X)) * cosf(angle),
                                     .53f + .221f * sinf(angle), k * 2.4f);
                    pen(CAST, alloy * .71f);
                    cyl(nut, nut + car.Z * (.043f * k), .025f * len(car.Y));
                }
            }
            pen(LATCH, rubber);
            sheet(j * 3.72f, 1.24f, k * 2.308f, 1.8f, .25f, .07f);
            lit(signal * 4.68f);
            sheet(j * 3.72f, .142f, k * 2.17f, 2.91f, .102f, .32f);
            lamp(car.pos(j * 3.72f, .21f, k * 2.78f), signal * 2.3f, {0, 1, 0}, -2, -2, .27f);
        }
        // A recessed controller and a barcode of status lights.
        if (id % 3 == 2) {
            // A double door in the side with four hasps and a lift bar.
            for (int j : {-1, 1}) {
                pen(SKIN, paint * .8f);
                sheet(j * 1.31f, 3.4f, k * 2.171f, 2.514f, 3.23f, .126f);
                pen(CAST, steel * .48f);
                sheet(j * 1.31f, 3.52f, k * 2.23f, 2.36f, 2.75f, .092f);
                for (int l = 0; l < 8; l++) {
                    pen(CAST, paint * .94f);
                    sheet(j * 1.31f, 2.34f + l * .336f, k * 2.289f, 2.06f, .244f, .116f);
                }
                for (float a : {.31f, 2.38f}) {
                    pen(CAST, alloy * .67f);
                    cyl(car.pos(a * j, 1.81f, k * 2.355f), car.pos(a * j, 5, k * 2.355f), .054f);
                    for (float y : {1.98f, 2.91f, 4.85f}) {
                        pen(CAST, steel);
                        sheet(a * j, y, k * 2.36f, .223f, .18f, .176f);
                    }
                }
                pen(LATCH, steel);
                sheet(j * 1.31f, 2.12f, k * 2.361f, 1.44f, .3f, .08f);
                lit(ORANGE * 2);
                sheet(j * 1.31f, 4.78f, k * 2.37f, 1.23f, .041f, .047f);
            }
            continue;
        }
        float x0 = memory ? -2.71f : id % 3 == 1 ? -.06f : 3.16f;
        pen(CAST, steel);
        sheet(x0, 3.47f, k * 2.16f, 2.36f, 1.56f, .25f);
        pen(CAST, rubber);
        sheet(x0, 3.47f, k * 2.299f, 2.2f, 1.43f, .09f);
        for (int i = 0; i < 16; i++) {
            float x = x0 + (i - 7.5f) * .123f;
            lit(signal * (h2(i, id) > .44f ? 2.1f : .18f));
            sheet(x, 3.93f, k * 2.35f, .079f, .16f, .036f);
            pen(CAST, steel * .78f);
            sheet(x, 3.19f, k * 2.35f, .062f, .59f, .075f);
        }
        lit(ORANGE * 2);
        sheet(x0 - .33f, 3.619f, k * 2.356f, 1.23f, .058f, .055f);
        lit(signal);
        sheet(x0 + .73f, 3.619f, k * 2.356f, .44f, .058f, .055f);
    }
}

// Light shears off each leading wagon. Run the torn strips along the
// tangent of the track and draw the exposed corners as four long threads.
static void shear(float d, float reach, float shrink, int id) {
    Rng r{hsh(707 + id)};
    for (int j = 0; j < 135; j++) {
        float z = 2 * (r.f() * 2 - 1), y = 1.56f + 3.64f * r.f();
        if (j % 2)
            y = r.f() < .5f ? 1.56f : 5.2f;
        else
            z = r.f() < .5f ? -2 : 2;
        if (j < 4) {
            z = j % 2 ? -2 : 2;
            y = j < 2 ? 1.56f : 5.2f;
        }
        float l = reach * (.2f + .96f * r.f());
        float bend = dust(r) * (id == 13 ? 6.f : 2.1f);
        auto pos = [&](float t) {
            Chassis c(d + t * l, .37f);
            float squeeze = shrink * (1 - .78f * sm(0, 1, t));
            float h = 2.26f + (y - 2.26f) * squeeze + bend * t;
            return project(c.pos(0, h, z * squeeze));
        };
        V3 col = mix(ORANGE, YELLOW, r.f());
        if (j % 12 == 5)
            col = ice;
        if (j < 4)
            col = BRIGHT_YELLOW;
        float amp = j < 4 ? 3.7f : .105f + .91f * sq(r.f());
        amp *= sm(10.5f, 14, id);
        P a = pos(0);
        float w = .082f + .19f * sq(r.f());
        for (int k = 1; k <= 48; k++) {
            float t = k / 48.f;
            P b = pos(t);
            silk(a, b, w, col * (amp * sm(1, .56f, t) * sm(-.02f, .23f, t)));
            if (r.f() < .039f)
                gem(b, w * 1.47f, col * 3);
            a = b;
        }
    }
}
static void linework() {
    // The rails are continuous tubes with a wide field of finer moving lines.
    for (float d = 5; d < 226; d += .51f) {
        Chassis a(d, .27f), b(d + .51f, .27f);
        for (int s : {-1, 1}) {
            float heat = sm(87, 171, d);
            auto rail = [&](float y, float z, float width, V3 col) {
                float fade = sm(226, 171, d);
                // A ray below one pixel still catches the glow as
                // the solid rail tapers to a thread.
                float w = width * fade;
                if (w < .004f)
                    return;
                lit(col);
                rcone(a.pos(0, y, z * s), b.pos(0, y, z * s), w, w);
            };
            V3 cold = mix(azure, YELLOW, heat);
            rail(0, 1.82f, .124f, cold * 5.1f);
            rail(-.55f, 1.82f, .059f, cold * 1.8f);
            rail(.01f, 2.8f, .073f, mix(ice, YELLOW, heat) * 4.1f);
            rail(-.38f, 3, .037f, cold * 2.76f);
            rail(-.71f, 2.93f, .021f, ORANGE * 3.52f);
            rail(-.96f, 2.5f, .046f, cold * 2.14f);
            rail(-.14f, .57f, .047f, cold * 2.98f);
        }
    }
    for (float d = 5; d < 149; d += 1.3f) {
        Chassis a(d, .31f);
        a.X *= sm(150, 122, d);
        pen(RUNNER, steel * .33f);
        a.part(0, -.34f, 0, .185f, .42f, 5.48f);
        for (int s : {-1, 1}) {
            pen(RAIL, steel);
            a.part(0, -.5f, s * 2.79f, .36f, .76f, .67f);
            lit(mix(azure, ACCENT, sm(75, 148, d)) * 1.6f);
            a.part(0, -.43f, s * 3.14f, .148f, .4f, .08f);
        }
    }
    Rng r{289};
    for (int i = 0; i < 134; i++) {
        float y = -.24f - sq(r.f()) * 1.4f, z = (r.f() - .5f) * 6.8f, drift = dust(r);
        float start = r.f() * 97;
        if (i % 3 == 0)
            start = 5;
        float stop = 179 + r.f() * 113;
        float w = .058f + sq(r.f()) * .24f;
        float phi = r.f() * 2 * PI;
        V3 base = mix(azure, ice, r.f());
        if (i % 7 == 0)
            base = ORANGE;
        for (float d = start; d < stop; d += .54f) {
            auto tip = [&](float d) {
                Chassis a(d, .29f);
                float q = sm(105, 195, d);
                return project(a.pos(0, y + drift * (.44f + q) + .34f * sinf(.097f * d + phi), z));
            };
            V3 col = mix(base, ACCENT, sm(77, 181, d));
            P a = tip(d), b = tip(d + .54f);
            silk(a, b, w, col * ((.068f + 1.23f * sq(n2(d * .12f, phi * 9))) * sm(stop, start, d)));
            if (r.f() < .008f)
                gem(b, w * 1.73f, col * 4.8f, 1.2f);
        }
    }
}
} // namespace freight
static Img mist;
static void convoy() {
    using namespace freight;
    length.push_back(0);
    for (int i = 1; i <= 4000; i++)
        length.push_back(length.back() + len(line(i / 4000.f) - line((i - 1) / 4000.f)));
    linework();
    float d = 8.4f;
    for (int i = 0; i < 14; i++) {
        wagon(d, i);
        d += 11.72f + 4.6f * sq(sm(9, 13, i));
    }
    mist.w = plate.w;
    mist.h = plate.h;
    mist.p.resize(plate.p.size());
    std::swap(plate, mist);
    for (int i = 11; i < 17; i++) {
        float d = 8.4f + i * 11.72f;
        shear(d + 3, 24 + (i - 11) * 12, sm(17, 12, i), i);
    }
    P focus = project(Chassis(179, .74f).pos(0, 1, 0));
    gem(focus, 2.51f, BRIGHT_YELLOW * 5.1f, 1.17f);
    dotlight(focus, 22, ACCENT * .65f);
    dab(focus, 73, .46f, ORANGE * 1.71f);
    // Light from the induction coils scatters around the running gear.
    for (float d : {18.f, 33.f, 61.f, 108.f}) {
        P source = project(Chassis(d, .31f).pos(0, -.01f, -2.7f));
        float s = 24 / (d + 8);
        gem(source, 1.63f * s, ice * 4.92f, 1.1f);
        dab(source, 57 * s, .56f * s, azure * 2.18f);
        dotlight(source, 34 * s, azure * .42f);
    }
    std::swap(plate, mist);
    AIR_LIGHT = [](V3 d, float z) {
        P p = project(d);
        return sample(mist, p.x, p.y);
    };
}
