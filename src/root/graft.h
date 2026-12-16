// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// /mnt. The rootstock ends in a copper sleeve. Two braids cross over the
// sleeve, pinned by a clasp. A scion fans out from the cut, above the lake.
#pragma once

static constexpr int M_COPPER = M_USER + 13;

static void copper_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, Surf &s) {
    // Slightly hammered, with a dark bloom of oxide in the pits. The long
    // specular highlights follow the cave roof and the water at its foot.
    float patina = sm(.50f, .71f, fbm3(p * 1.16f, 4));
    float grain = n3(p * 13.6f);
    V3 dent = v3(n3(p * 5), n3(p * 5 + X * 7), n3(p * 5 + Z * 11)) - v3(.5f, .5f, .5f);
    V3 n = norm(h.n + dent * (.08f + .19f * patina));
    if (dot(n, rd) > 0) n = -n;
    V3 r = rd - n * (2 * dot(n, rd));
    V3 metal = mix(pr.col * (.72f + .4f * grain), mix(BLUE, DARK, .53f) * .4f, patina * .62f);
    float edge = powf(sat(1 + dot(rd, n)), 3);
    float roof = expf(-sq((r.y - .76f) / .14f));
    float water = expf(-sq((r.y + .28f) / .045f));
    float fire = expf(-sq(dot(r, cam.right) * 5)) * sat(dot(r, cam.fwd));
    s.n = n;
    s.alb = metal * .47f;
    s.fres = 2;
    s.refl = 0;
    s.rough = .33f + .20f * patina;
    s.emis = metal * (.009f + .97f * roof + .50f * water + .69f * fire + .35f * edge) * (1 - .68f * patina);
}

static void ferrule(V3 b, V3 d, bool close) {
    const V3 front = norm(cross(d, UP)), u = cross(front, d);
    const V3 gilt = mix(YELLOW, FG, .22f), bronze = mix(BROWN, YELLOW, .14f),
             bronzeLight = mix(ORANGE, YELLOW, .25f);
    const V3 rose = mix(SCIONC, FG, .12f);
    auto metal = [&](V3 c) { pen(close ? M_COPPER : M_PLAIN, c, .16f, .29f); };
    auto at = [&](float t) { return b + d * t; };
    auto radial = [&](float a) { return front * cosf(a) + u * sinf(a); };
    auto band = [&](float start, float stop, float r, V3 col) {
        metal(col);
        cyl(at(start), at(stop), r);
    };
    int steps = close ? 128 : 40;
    auto edge = [&](float t, float r, float w, V3 c) {
        metal(c);
        ring(at(t), d, r, w, steps);
    };

    // Layers behind the bindings, then the exposed whorls of end grain.
    band(-11, .35f, 9.12f, bronze * .34f);
    pen(M_CUT, mix(BROWN, FG, .22f), .02f, .65f);
    penEmis = AMBER * 3;
    cyl(at(.3f), at(.83f), 8.92f);
    edge(.79f, 8.95f, .23f, gilt);
    edge(.88f, 8.45f, .09f, bronzeLight);
    edge(.88f, 6.44f, .17f, gilt);
    gl(rose * 8);
    ring(at(1), d, 6.18f, .22f, steps);
    edge(1.1f, 5.97f, .10f, bronze);
    for (int sign : {-1, 1}) {
        float y = -5 + sign * 4.74f;
        V3 c = sign < 0 ? AMBER : rose;
        band(y - 1.1f, y + 1.1f, 9.53f, bronze * .7f);
        edge(y - .94f, 9.57f, .24f, bronzeLight);
        edge(y + .94f, 9.57f, .24f, bronzeLight);
        gl(c * 13);
        ring(at(y), d, 9.59f, .18f, steps);
        if (close) {
            for (int m : {-1, 1}) {
                edge(y + m * .35f, 9.56f, .095f, gilt);
                edge(y + m * .58f, 9.58f, .042f, bronzeLight);
            }
        }
    }
    if (!close) return;

    // Two chased wires, each wound around the same dark core. Lift one
    // and then the other at the crossings so their silhouettes interlock.
    for (int sign : {-1, 1}) {
        for (int thread = -1; thread <= 1; thread++) {
            V3 last;
            for (int k = 0; k <= 320; k++) {
                float a = 2 * PI * k / 320, phase = 4 * (a - .53f);
                float y = -5 + sign * 3.3f * cosf(phase);
                float r = 9.42f + sign * .22f * sinf(phase);
                V3 p = at(y + .37f * thread) + radial(a) * r;
                if (k) {
                    metal(thread == 0 ? bronzeLight : gilt);
                    float w = thread == 0 ? .21f : .073f;
                    rcone(last, p, w, w);
                }
                last = p;
            }
        }
    }
    // Cabochons punctuate the braid. The nearest is a much larger clasp.
    for (int i = 0; i < 8; i++) {
        float a = .53f + i * (PI / 4);
        V3 n = radial(a), t = radial(a + HPI);
        V3 c = at(-5) + n * 9.28f;
        float r = i == 0 ? 3.27f : 1.28f;
        metal(bronze);
        cyl(c - n * (r * .3f), c + n * .25f, r);
        metal(gilt);
        ring(c + n * .26f, n, r, .15f, i == 0 ? 72 : 32);
        metal(INK * 4);
        cyl(c + n * .24f, c + n * .34f, r * .95f);
        gl((i % 2 ? AMBER : rose) * 4);
        ring(c + n * .35f, n, r * .79f, .055f, i == 0 ? 72 : 32);
        metal(bronzeLight);
        ring(c + n * .36f, n, r * .63f, .11f, i == 0 ? 64 : 32);
        if (i == 0) {
            for (int j = 0; j < 24; j++) {
                float q = j * PI / 12;
                V3 v = d * cosf(q) + t * sinf(q);
                metal(gilt);
                rcone(c + v * 2.22f + n * .39f, c + v * (j % 2 ? 2.79f : 2.98f) + n * .38f, .074f, .044f);
                if (!(j % 3)) sph(c + v * 3.21f + n * .35f, .18f);
            }
        }
        // A bright lenticular jewel under gold ribs.
        pen(M_ORB, BG);
        penEmis = (i % 2 ? AMBER : rose) * (i ? 4 : 9);
        int gem = ell(c + n * .31f, v3(.55f * r, .55f * r, .29f * r));
        prims[gem].U = d;
        prims[gem].Vv = t;
        prims[gem].Wv = n;
        metal(gilt);
        ring(c + n * .35f, n, r * .54f, .078f, i == 0 ? 56 : 32);
        if (!i) {
            for (int j = 0; j < 6; j++) {
                float q = j * PI / 3;
                V3 prev;
                for (int k = 0; k <= 16; k++) {
                    float f = HPI * k / 16, th = q + .39f * sinf(2 * f);
                    V3 p = c + n * (.36f + .29f * r * sinf(f)) +
                           (d * cosf(th) + t * sinf(th)) * (.56f * r * cosf(f));
                    if (k) rcone(prev, p, .062f, .062f);
                    prev = p;
                }
            }
            sph(c + n * 1.32f, .24f);
            lamp(c + n * 2.0f, rose * 68, -n, -2, -2, 0, .75f);
        }
    }

    // Raised studs on both rims and alternating copper fingers around the
    // new wood. Each finger bends away from the narrow face of the cut.
    for (int i = 0; i < 48; i++) {
        float a = (i + .5f) * PI / 24;
        V3 n = radial(a);
        for (float y : {-9.74f, -.26f}) {
            V3 o = at(y) + n * 9.64f;
            metal(bronze);
            cyl(o - n * .14f, o + n * .13f, .23f);
            metal(gilt);
            sph(o + n * .16f, .12f);
        }
        if (i % 4) continue;
        metal(bronzeLight);
        V3 p = at(.92f) + n * 8.05f;
        V3 q = at(1.5f) + n * 6.96f;
        V3 s = at(i % 8 ? 4.1f : 5.4f) + n * 5.45f;
        rcone(p, q, .21f, .31f);
        rcone(q, s, .31f, .13f);
        metal(gilt);
        sph(q, .34f);
        gl(rose * 3);
        sph(q + d * .3f, .13f);
    }
    // Short strings of beads hanging from loops on the underside.
    for (int i = -1; i <= 1; i++) {
        V3 o = at(-5 + 4.6f * i) - u * 9.35f;
        metal(bronzeLight);
        ring(o - UP * .29f, front, .55f, .13f, 28);
        float drop = 8.6f - 2.7f * abs(i) + 1.42f * i;
        V3 p = o - UP * .79f;
        V3 end = o - UP * drop;
        pen(M_PLAIN, BROWN * .4f, .035f, .55f);
        rcone(p, end, .09f, .075f);
        for (int k = 0; k <= 5; k++) {
            V3 a = mix(p, end, k * .2f);
            metal(k % 2 ? bronze : gilt);
            sph(a, k == 0 || k == 5 ? .25f : .15f);
        }
        float size = i ? .96f : 1.42f;
        V3 centre = end - UP * size;
        for (int k = 0; k < 2; k++) {
            metal(gilt);
            ring(centre, k ? norm(front + d * 1.8f) : front, size, .085f, 36);
        }
        orb(centre, size * .58f, (i ? AMBER : rose) * 13);
        metal(gilt);
        sph(centre - UP * size, .24f);
        V3 point = centre - UP * (size + 1.25f);
        rcone(centre - UP * size, point, .10f, .061f);
        orb(point, .18f, (i ? AMBER : rose) * 9);
        if (!i) lamp(centre, rose * 55, UP, -2, -2, 0, .7f);
    }
}

// The small tree blooms on five-petalled shoots. Shape each petal as a
// curved sheet with a split tip. The surface follows the ribs out from the
// centre instead of lighting all the petals at the same brightness.
static constexpr int M_PETAL = M_USER + 14;
static void petal_surface(const Prim &pr, const Hit &h, V3 rd, Surf &s) {
    float u = h.lp.x, v = h.lp.y;
    float face = sat(-dot(h.n, rd));
    float ribs = powf(.5f + .5f * cosf((u + .12f * sinf(5 * v + pr.seed)) * 18), 6);
    float light = sm(.04f, .90f, v) * (.72f + .45f * face);
    float lip = sm(.91f, 1, v) + .42f * sm(.82f, 1, fabsf(u));
    float crown = sq(sq(1 - v));
    s.alb = pr.col * (.06f + .34f * light);
    s.emis = pr.emis * ((.14f + .8f * light + 1.7f * lip + .37f * ribs) * (.45f + .55f * face));
    s.emis += ORANGE * (1.8f * crown);
    s.refl = .004f;
}

static void flower(V3 o, V3 n, float scale, Rng &rng, bool drifting = false) {
    V3 x = perp(n), y = cross(n, x);
    float phase = rng.f() * PI;
    float energy = .12f + 3.15f * sq(rng.f());
    V3 tint = mix(SCIONC, RED, rng.f() * .48f) * SCIONC * 1.9f;
    for (int k = 0; k < (drifting ? 1 : 5); k++) {
        float a = phase + 2 * PI * (k + .26f * rng.f()) / 5;
        V3 v = x * cosf(a) + y * sinf(a), u = cross(v, n);
        float bend = .12f + .46f * rng.f();
        float width = .28f + .19f * rng.f();
        float sz = scale * (.85f + .25f * rng.f());
        pen(M_PETAL, tint * .19f, .008f, .66f);
        penEmis = tint * (energy * (.52f + .6f * rng.f()));
        Prim shape = base();
        int start = verts.size();
        constexpr int cols = 10, rows = 7;
        for (int j = 0; j <= rows; j++) {
            float t = float(j) / rows;
            float w = .03f + width * sinf(t * 2.27f) * sqrtf(t);
            for (int i = 0; i <= cols; i++) {
                float h = 2.f * i / cols - 1;
                float r = t * (1 - .18f * h * h - .071f * expf(-sq(h * 4.4f)) * t * t);
                float lift = r * r * bend + .26f * h * h * w;
                V3 p = o + (u * (h * w) + v * r + n * lift) * sz;
                V3 nn = norm(n - u * (h * .56f) - v * (2 * r * bend));
                verts.push_back({p, nn, {h, t, 0}});
            }
        }
        for (int j = 0; j < rows; j++)
            for (int i = 0; i < cols; i++)
                quad(start + j * (cols + 1) + i, cols + 1, shape);
    }
    if (drifting) return;
    orb(o + n * (.11f * scale), .135f * scale, YELLOW * 16);
    if (scale > 1) {
        for (int i = 0; i < 7; i++) {
            float a = phase + 2 * PI * i / 7;
            V3 f = o + ((x * cosf(a) + y * sinf(a)) * .19f + n * (.15f + .1f * rng.f())) * scale;
            gl(AMBER * 1.3f);
            rcone(o, f, .018f, .012f);
            orb(f, .04f, YELLOW * 5);
        }
    }
}
static void blossom_spray(V3 tip, Rng &rng) {
    float turn = 2 * PI * rng.f();
    int count = 3 + int(rng.f() * 4);
    for (int j = 0; j < count; j++) {
        float a = turn + 2.4f * j;
        V3 side = cam.right * cosf(a) + cam.up * sinf(a);
        V3 v = side * (1.2f + 2.35f * rng.f()) + UP * .42f;
        V3 q = tip + v + cam.fwd * (rng.f() * 5 - 2.5f);
        V3 joint = mix(tip, q, .53f) - UP * .37f;
        pen(M_PLAIN, BROWN * .34f, .02f, .74f);
        rcone(tip, joint, .068f, .043f);
        rcone(joint, q, .043f, .024f);
        V3 n = norm(norm(cam.pos - q) + side * (.12f + 1.31f * rng.f()));
        flower(q, n, j ? .62f + .67f * rng.f() : 1.25f + .74f * rng.f(), rng);
        orb(joint, .09f + .13f * rng.f(), mix(AMBER, YELLOW, rng.f()) * 9);
    }
    if (rng.f() < .4f) {
        float drop = 1.2f + 3.7f * rng.f();
        V3 q = tip - UP * drop;
        pen(M_PLAIN, DARK, .05f, .6f);
        rcone(tip, q, .043f, .027f);
        orb(q, .19f + .17f * rng.f(), mix(AMBER, FG, rng.f()) * 14);
    }
    if (rng.f() < .35f) lamp(tip - UP, SCIONC * 164, -UP, -2, -2, 0, 1.4f);
}

// The scion is an asymmetrical, wind-swept fan. These control points run
// along the bough, vertically, and towards the near shore, in metres.
static void graft(int scene) {
    const BoughGeo &g = bough[B_MNT];
    const V3 side = norm(cross(g.d, UP)), along = norm(v3(g.d.x, 0, g.d.z));
    ferrule(g.b, g.d, scene == 6);
    LIMB_BARK = SCION_BARK * .45f;
    VEIN_BASE = mix(SCIONC, FG, .13f);
    auto pos = [&](float x, float y, float z) { return g.b + along * x + UP * y + side * z; };
    auto shape = [&](const std::vector<V3> &p, const std::vector<float> &r, int lines, int id, int tag = 0) {
        spline_wood(p, r, VEIN_BASE * 6, 0, lines, id, tag, nullptr, 5);
    };
    int tag = 0;
    bool near = scene == 6;
    if (near) tag = inlay(pos(16.1f, 4.65f, 1.25f), along + UP * .67f, "sdb1", .71f, mix(SCIONC, FG, .12f), 15);
    shape({g.b - g.d * 4, g.b + g.d * 3.5f, pos(11, 1.65f, .8f), pos(20, 7, 1.6f),
           (near ? pos(24.8f, 13.3f, .44f) : pos(25, 13, -1)), pos(24, 20, -1), pos(19, 26, -2), pos(16, 30, 0),
           pos(15, 33, 1)},
          {5.3f, 5.72f, 5.24f, 5.18f, 4.8f, 3.68f, 2.68f, 1.48f, .52f}, 9, 881, tag);
    shape({pos(18, 5, 1), (near ? pos(24, 10, -.7f) : pos(24, 8.6f, 2.6f)), pos(30, 11, 2), pos(36, 11, 3),
           pos(42, 11.5f, 6), pos(47, 15, 5), pos(53, 16, 3)},
          {1.86f, (near ? 2.78f : 3.2f), 2.65f, 2.08f, 1.55f, .99f, .28f}, 5, 876);
    shape({pos(24, 17, -1), pos(26, 21, -1.4f), pos(32, 24, -3), pos(37, 23, -4), pos(43, 25, -2),
           pos(47, 28, 0)},
          {2.6f, 2.26f, 1.83f, 1.21f, .83f, .24f}, 5, 898);
    shape({pos(20, 25, -2), pos(21, 28, -2.4f), pos(27, 30, -1.8f), pos(30, 33, -1), pos(34, 34, 0)},
          {1.7f, 1.4f, 1.1f, .68f, .22f}, 3, 824);
    shape({pos(23, 20, -1), (near ? pos(18, 23.4f, -4) : pos(18, 23, -3)), pos(11, 22, -4), pos(6, 21, -6),
           pos(.6f, 22, -6), pos(-4, 25, -5), pos(-10, 27, -5), pos(-15, 30, -5)},
          {(near ? 1.75f : 2.68f), 2.32f, 1.74f, 1.53f, 1.32f, .92f, .62f, .22f}, 5, 838);
    shape({pos(19, 26, -2), (near ? pos(14, 29, -1) : pos(14, 28, 1)), pos(9, 26, 3), pos(6, 26, 6),
           pos(1, 29, 8)},
          {(near ? 1.08f : 1.85f), 1.5f, .99f, .67f, .26f}, 3, 826);
    shape({pos(36, 11, 3), pos(40, 10, .8f), pos(43, 8, -2), pos(48, 8, -5), pos(53, 10, -5)},
          {1.43f, 1.04f, .74f, .4f, .2f}, 3, 855);

    // Narrow sprays at different depths keep windows of water between
    // the branches. The tips get their lights along with the parent tree.
    Rng rnd{994}, petals{119};
    auto spray = [&](V3 p, V3 q, float width, int count) {
        V3 v = q - p;
        V3 elbow = mix(p, q, .55f) - UP * (.19f * len(v)) + side * (rnd.f() * 1.6f - .8f);
        shape({p, elbow, q}, {width, width * .54f, width * .24f}, 1, rnd.s);
        for (int i = 0; i < count; i++) {
            V3 origin = mix(elbow, q, sat(i * .6f));
            V3 dest =
                q + along * (5 * (rnd.f() - .5f)) + UP * (.5f + 4 * rnd.f()) + side * (8 * (rnd.f() - .5f));
            V3 halfway = mix(origin, dest, .55f) + along * ((rnd.f() - .5f) * 1.78f) - UP * .35f;
            shape({origin, halfway, dest}, {.24f, .18f, .06f}, 1, rnd.s);
            if (blocks_name(dest, 1.25f)) continue;
            V3 color = mix(SCIONC, RED, .2f * rnd.f());
            if (scene == 6)
                blossom_spray(dest, petals);
            else
                tips.push_back({dest, color, B_MNT});
        }
    };
    spray(pos(53, 16, 3), pos(56, 18, 4), .32f, 4);
    spray(pos(47, 15, 5), pos(49, 19, 9), .55f, 4);
    spray(pos(42, 11.5f, 6), pos(46, 13, 13), .51f, 3);
    spray(pos(36, 11, 3), pos(41, 16, 4), .85f, 5);
    spray(pos(30, 11, 2), pos(34, 16, 9), .83f, 4);
    spray(pos(53, 10, -5), pos(59, 10, -7), .22f, 3);
    spray(pos(48, 8, -5), pos(49, 11, -9), .42f, 3);
    spray(pos(43, 8, -2), pos(42, 12, -5), .59f, 3);
    spray(pos(47, 28, 0), pos(49, 30, 1), .29f, 4);
    spray(pos(43, 25, -2), pos(47, 25, -7), .65f, 5);
    spray(pos(37, 23, -4), pos(39, 28, -4), .88f, 4);
    spray(pos(32, 24, -3), pos(34, 23, 5), .81f, 4);
    spray(pos(34, 34, 0), pos(37, 35, 1), .28f, 5);
    spray(pos(30, 33, -1), pos(32, 31, 5), .55f, 5);
    spray(pos(27, 30, -1.8f), pos(26, 34, -4), .72f, 4);
    spray(pos(15, 33, 1), pos(14, 34, 1), .57f, 4);
    spray(pos(16, 30, 0), pos(19, 32, 4), .92f, 5);
    spray(pos(1, 29, 8), pos(-3, 29, 11), .29f, 3);
    spray(pos(6, 26, 6), pos(6, 30, 9), .54f, 3);
    spray(pos(9, 26, 3), pos(8, 28, 1), .82f, 4);
    spray(pos(11, 22, -4), pos(7, 23, -11), .91f, 3);
    spray(pos(.6f, 22, -6), pos(-5, 22, -10), .81f, 4);
    spray(pos(-10, 27, -5), pos(-14, 26, -2), .47f, 4);
    spray(pos(-15, 30, -5), pos(-18, 30, -7), .25f, 5);
    if (scene == 6) {
        // A ribbon of shed petals curls out over the water in the updraft.
        for (int j = 0; j < 120; j++) {
            float f = petals.f(), a = f * 2 * PI;
            float x = 47 + 6 * sinf(a) - 25 * f + 22 * (petals.f() - .5f);
            float y = 7 - 36 * f + 16 * (petals.f() - .5f);
            float z = 9 * cosf(a) + (petals.f() - .3f) * 29;
            V3 p = pos(x, y, z);
            if (blocks_name(p, 1.4f)) continue;
            V3 n = norm(norm(cam.pos - p) + cam.up * (3 * petals.f() - 1.5f) +
                        cam.right * (3 * petals.f() - 1.5f));
            if (j % 3)
                flower(p, n, .35f + .99f * sq(petals.f()), petals, true);
            else
                orb(p, .09f + .11f * petals.f(), YELLOW * 7);
        }
        lamp(pos(5, -1, 7), SCIONC * 110, -side, -2, -2, 0, 1.2f);
        lamp(pos(23, 15, -14), mix(BLUE, SCIONC, .3f) * 3500, -side, -2, -2, 0, 2);
    }
    LIMB_BARK = BARK;
    VEIN_BASE = mix(YELLOW, ORANGE, .5f);
}
