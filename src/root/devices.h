// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The odd fruit of /dev. Local frames point right across the instrument,
// upwards and out towards the viewer. Distances are in metres.
#pragma once

namespace instruments {

enum { ALLOY = 200, VOID_CORE, STREAM };
static const V3 brass = mix(AMBER, BROWN, .36f), copper = mix(ORANGE, BROWN, .52f);
static const V3 steel = mix(BLUE, MUTED, .6f), enamel = mix(DBG, BLUE, .04f);
static const V3 phosphor = mix(BLUE * BLUE, CYAN *CYAN, .26f) * 2.15f, honey = mix(AMBER, YELLOW, .38f);
static int commands[3];
static bool close_view;
static float intensity = 1;
static decltype(USER_SURF) scene_surface;

static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    const float px = dist * PXK;
    switch (pr.mat) {
    case ALLOY: {
        // Long soft highlights on the turned metal. Patina picks up in patches.
        float oxide = fbm3(p * .75f, 4);
        float pat = sm(.53f, .76f, oxide);
        float brushed = fbm3(p * v3(1, 22, 3), 2) - .38f;
        if (pr.type == CYL) {
            float e = h.face ? pr.h.x - sqrtf(sq(h.lp.x) + sq(h.lp.z)) : fminf(h.lp.y, pr.h.y - h.lp.y);
            V3 n = h.face ? norm(pr.Vv * h.lp.x + pr.Wv * h.lp.z) : pr.U * (h.lp.y > pr.h.y * .5f ? 1 : -1);
            s.n = norm(s.n + n * sm(fminf(.11f, pr.h.x * .32f), 0.f, e));
        } else if (pr.type == BOX && pr.h.y < .11f) {
            float ex = sm(.091f, 0, pr.h.x - fabsf(h.lp.x)), ez = sm(.092f, 0, pr.h.z - fabsf(h.lp.z));
            s.n = norm(s.n + pr.U * (h.lp.x > 0 ? ex : -ex) + pr.Wv * (h.lp.z > 0 ? ez : -ez));
        }
        s.alb = mix(pr.col, steel, pat * .62f) * (.075f + .10f * oxide);
        V3 ref = rd - s.n * (2 * dot(rd, s.n));
        float lift = dot(ref, norm(UP + X * .42f)) + .019f * brushed;
        float key = expf(-sq((lift - .51f) * 8)) + .39f * expf(-sq((lift - .84f) * 15));
        float band = expf(-sq((lift - .44f) * 36)) + .6f * expf(-sq((lift - .33f) * 57));
        float edge = .48f * expf(-sq((lift + .44f) * 14)) + expf(-sq((lift + .38f) * 31));
        float fresnel = sq(1 - sat(-dot(s.n, rd)));
        s.emis = (pr.col * (.025f + key * 1.22f + band * 2.9f + fresnel * .77f) + steel * edge) *
                 ((1 - .77f * pat) * (1 + .45f * brushed));
        float sky = dot(ref, norm(X + Z * .14f));
        float slit = expf(-sq((sky - .57f) * 11)) + .6f * expf(-sq((sky + .33f) * 20));
        s.emis += pr.col * (slit * .45f * (1 - pat));
        if (pr.type == BOX && pr.tag > 0 && h.face == 1 && !g_depth) {
            float fw = px / fmaxf(.3f, fabsf(dot(h.n, rd)));
            float stencil = txt_cov(pr.tag - 1, h.lp.x, -h.lp.z, .051f, fw, 1.39f, 3.3f);
            s.emis += mix(FG, phosphor, .52f) * (.61f * stencil * sm(.19f, .058f, fw));
        }
        break;
    }
    case VOID_CORE: {
        // A black centre, with tightly lensed layers of the glowing stream
        // round its limb. Each radius has a different angular velocity.
        float x = dot(h.n, pr.U), y = dot(h.n, pr.Vv);
        float r = sqrtf(sat(1 - sq(dot(h.n, rd))));
        float a = atan2f(y, x);
        float f = fbm2(cosf(a) * 2 + 11 * r, sinf(a) * 2 + 32 * r, 4);
        float k = .04f * sm(.66f, .94f, r) + 5.4f * expf(-sq((r - .793f) * 75));
        k += sm(.802f, .89f, r) * sm(1, .895f, r) * (.12f + 22 * sq(sq(f)));
        k += 1.4f * expf(-sq((r - .969f) * 111));
        s.alb = V3{};
        s.refl = 0;
        s.emis = mix(RED * RED, honey, sm(.2f, 3, k)) * k * (1 - .77f * x);
        break;
    }
    case STREAM: {
        float r = len(p - pr.c) / pr.h.x;
        float x = dot(p - pr.c, pr.Vv) / pr.h.x;
        float y = dot(p - pr.c, pr.Wv) / pr.h.x;
        float t = atan2f(y, x) + 7 * r;
        float f = fbm2(cosf(t) * 2 + 21 * r, sinf(t) * 2 + 3 * r, 4);
        float band = sm(.2f, .84f, f) + .23f * sm(.35f, .85f, n2(r * 77, cosf(t)));
        float k = (.02f + 5 * band) * sm(1, .57f, r) * (.9f + .43f * x);
        s.alb = V3{};
        s.refl = 0;
        s.emis = mix(RED, honey, sm(.15f, 2.5f, k)) * k;
        break;
    }
    case M_TTY: {
        float u = dot(p - pr.c, pr.U), v = dot(p - pr.c, pr.Vv);
        float x = u / pr.h.x, y = v / pr.h.y;
        // Centre of a gently bowed phosphor screen. The border fades into
        // the rubber gasket, and scan lines die away with distance.
        float bow = 1 + .028f * (x * x + y * y);
        u *= bow;
        v *= bow;
        float screen = sm(1.03f, .91f, powf(x, 8) + powf(y, 8));
        float edge = expf(-sq((x + .72f) * 11) - sq((y - .55f) * 2));
        float lit = 0;
        if (!g_depth && close_view) {
            float fw = px / fmaxf(.3f, fabsf(dot(h.n, rd)));
            for (int i = 0; i < 3; i++) {
                const Run &r = runs[commands[i]];
                float sz = .177f;
                float cov =
                    txt_cov(commands[i], u + 6.04f - r.w * sz * .5f, v - 2.26f + i * 2.18f, sz, fw, 1.24f);
                lit = fmaxf(lit, cov * (i == 1 ? 1.25f : 1.f));
            }
            // A rectangular caret after the prompt.
            lit = fmaxf(lit,
                        sm(.54f + px, .54f - px, fabsf(u + 3.84f)) * sm(.61f + px, .61f - px, fabsf(v + 2.1f)));
        } else if (!g_depth) {
            // At lake distance the idle prompt fills the little screen.
            lit = txt_cov(commands[2], u + 2.55f, v, .91f, px, 1.69f, 3.2f);
            lit =
                fmaxf(lit, sm(1.92f + px, 1.92f - px, fabsf(u - 3.48f)) * sm(2.57f + px, 2.57f - px, fabsf(v)));
        }
        float scan = 1 + .12f * sinf(v * 51) * sm(.1f, .04f, px);
        float reflection = sm(-.47f, -.54f, x + .38f * y - .32f * y * y) * sm(.52f, .71f, y + .48f);
        s.alb = INK * .18f;
        s.emis =
            phosphor * ((.008f + .075f * sat(1 - x * x - y * y) + .11f * edge + 4.3f * lit) * scan * screen) +
            steel * (reflection * screen * .13f);
        s.refl = 0;
        break;
    }
    case M_DISC: {
        // Turned nickel, with only short sectors of each spiral track lit.
        if (!h.face) {
            s.alb = steel * .08f;
            s.emis = honey * .17f;
            break;
        }
        float x = h.lp.x / pr.h.x, y = h.lp.z / pr.h.x;
        float r = sqrtf(x * x + y * y), a = atan2f(y, x);
        float track = 31 * r;
        int t = int(track);
        float fw = px / pr.h.x * 31 / fmaxf(.3f, fabsf(dot(h.n, rd)));
        int steps = 20 + 2 * t;
        float phase = a * (steps / (2 * PI)) + .39f * t;
        int sec = int(floorf(phase + steps)) % steps;
        float w = sm(.31f + .45f * fw, .10f - .35f * fw, fabsf(fr(track) - .5f));
        float data = sm(.48f, .27f, fabsf(fr(phase) - .5f)) * w;
        data *= h2(sec + pr.seed, t) > .66f && r > .29f && r < .93f ? 1.f : 0.f;
        float aniso = sq(cosf(2 * a + .3f));
        float streak = .03f + .28f * sq(aniso) + .96f * powf(aniso, 19);
        float rings = sm(.44f, .39f, fabsf(fr(r * 83) - .5f)) * sm(.26f, .12f, fw);
        s.alb = steel * (.045f + .04f * w);
        s.emis = steel * streak * (.55f + .29f * w + .24f * rings) + mix(YELLOW, FG, .22f) * (4.2f * data);
        break;
    }
    default:
        scene_surface(pr, h, p, rd, dist, s);
        return;
    }
    s.emis *= intensity;
}

static void metal(V3 col = brass) {
    pen(ALLOY, col, .075f, .34f);
}
static void lacquer(V3 col = enamel) {
    pen(M_PLAIN, col * .53f, .045f, .38f);
}

// A rectangular loop of round section with radiused corners.
static void trim(V3 c, V3 x, V3 y, float w, float h, float rad, float wire) {
    V3 prev = c + x * w - y * (h - rad);
    for (int i = 0; i < 4; i++) {
        V3 k = c + x * ((i == 0 || i == 3 ? 1 : -1) * (w - rad)) + y * ((i < 2 ? 1 : -1) * (h - rad));
        for (int j = 0; j <= 8; j++) {
            float a = (i + j * .125f) * HPI;
            V3 q = k + (x * cosf(a) + y * sinf(a)) * rad;
            rcone(prev, q, wire, wire);
            prev = q;
        }
    }
}

// Ferrules and dark silk cords, spiralled with a live fibre. The collar
// is fitted to the cord rather than the face of the instrument.
static V3 cable(V3 root, V3 end, V3 hue, float width) {
    V3 d = norm(end - root), x = perp(d), y = cross(d, x);
    // Fit the socket into the wood. The attachment is found by following
    // this cable back to the first point of contact with the curved bough.
    float t = len(root - end);
    for (const auto &p : prims) {
        if (p.type != PATCH || p.mat != M_BARK || len(p.c - root) > 20) continue;
        hit_patch(p, end, -d, .01f, t, nullptr);
    }
    root = end - d * t;
    metal(copper);
    cyl(root - d * .28f, root + d * .61f, width * 3.11f);
    metal();
    cyl(root + d * .55f, root + d * .76f, width * 3.32f);
    cyl(root + d * .76f, root + d * 1.47f, width * 2.15f);
    gl(hue * 3.4f);
    cyl(root + d * .76f, root + d * .97f, width * 2.48f);
    metal(copper);
    cyl(root + d * 1.46f, root + d * 1.91f, width * 1.68f);
    metal();
    cyl(root + d * 1.86f, root + d * 2.06f, width * 1.87f);
    lamp(root + d * 2.27f - cam.fwd * 1.68f, hue * 34, -d, -2, -2, 0, .25f);
    strand_to(root, end, width);
    int n = std::max(32, int(len(root - end) * 10));
    for (int s = 0; s < 5; s++) {
        if (s)
            metal((s & 1 ? copper : steel) * .39f);
        else
            gl(hue * 2.95f);
        float radius = width * (s ? .21f : .24f);
        V3 prev;
        for (int i = 0; i <= n; i++) {
            float u = float(i) / n, a = u * len(root - end) * 1.84f + s * 2 * PI / 5;
            V3 q = mix(root, end, u) + (x * cosf(a) + y * sinf(a)) * width;
            if (i) rcone(prev, q, radius, radius);
            prev = q;
        }
    }
    metal();
    cyl(end - d * 1.1f, end, width * 1.5f);
    for (float l : {.08f, .35f, 1.02f}) {
        metal(l == .35f ? copper : brass);
        cyl(end - d * (l + .12f), end - d * l, width * 1.85f);
    }
    return root + d * 1.53f;
}

// A second, slacker braid carries the little pendant lights between sockets.
static void garland(V3 a, V3 b, float sag, V3 hue, int count) {
    auto at = [&](float u) { return mix(a, b, u) - UP * (sag * 4 * u * (1 - u)); };
    metal(copper);
    swag(a, b, sag, .145f, 40);
    gl(hue * 1.38f);
    swag(a, b, sag + .15f, .050f, 40);
    metal();
    swag(a, b, sag * .65f, .083f, 40);
    for (int i = 0; i < count; i++) {
        float t = (i + 1.f) / (count + 1);
        V3 start = at(t);
        float drop = .14f + 1.36f * sq(h2(count, i));
        V3 q = start - UP * drop;
        metal();
        cyl(start + UP * (.35f * sag * 4 * t * (1 - t)), q, .067f);
        cyl(q + UP * .16f, q - UP * .19f, .19f);
        seed_light(q - UP * .53f, .33f, hue * 6.4f);
    }
}

static void sink(V3 c, V3 top, V3 face) {
    V3 x = norm(cross(face, UP)), y = cross(x, face);
    V3 pole = norm(y + face * .21f - x * .22f);
    V3 equator = norm(cross(face, pole));
    pen(VOID_CORE, INK);
    int id = sph(c, 6.02f);
    prims[id].U = x;
    prims[id].Vv = y;
    pen(STREAM, INK);
    cyl(c - pole * .02f, c + pole * .02f, 10.65f);
    V3 tangent = cross(pole, equator);
    Rng rng{19};
    for (int k = 0; k < 77; k++) {
        float start = 2 * PI * rng.f(), span = .035f + sq(rng.f()) * 1.5f;
        float radius = 6.24f + 5.12f * rng.f(), lift = .11f + .36f * rng.f();
        int n = std::max(2, int(span * 24));
        auto curve = [&](float a) {
            return c + (equator * cosf(a) + tangent * sinf(a)) * radius + pole * lift;
        };
        V3 last = curve(start);
        float w = .018f + .038f * rng.f();
        gl(mix(RED, YELLOW, rng.f()) * (1.4f + 4 * rng.f()));
        for (int i = 1; i <= n; i++) {
            V3 p = curve(start + span * i / n);
            rcone(last, p, w, w);
            last = p;
        }
        if (k % 3 == 0) orb(last, w * 2.5f, honey * 7);
    }
    // The alignment circle is behind the horizon, like an astrolabe.
    V3 anchor = c - face * 3;
    metal();
    ring(anchor, face, 7.99f, .19f, 96);
    metal(copper);
    ring(anchor, face, 7.54f, .097f, 96);
    for (int i = 0; i < 84; i++) {
        float a = 2 * PI * i / 84;
        V3 n = x * cosf(a) + y * sinf(a);
        metal();
        cyl(anchor + n * 7.46f, anchor + n * (i % 7 ? 8.05f : 8.43f), i % 7 ? .06f : .15f);
        if (i % 7 == 0) orb(anchor + n * 8.43f, .16f, honey * 5);
    }
    V3 tap = cable(top, anchor + y * 8, RED, .42f);
    garland(top - x * 19 - UP * 2 - face * 2, tap, 8.31f, honey, 9);
    garland(tap, top + x * 15, 7.84f, ORANGE, 6);
    lamp(c + face * 4 + y * 6, mix(ORANGE, RED, .4f) * 650, UP, -2, -2, 0, .8f);
}

static void terminal(V3 c, V3 top, V3 face) {
    V3 x = norm(cross(face, UP));
    V3 f = norm(face + x * .22f);
    x = norm(cross(f, UP));
    V3 y = cross(x, f);
    auto pos = [&](float u, float v, float w) { return c + x * u + y * v + f * w; };
    auto part = [&](float u, float v, float w, float hw, float hh, float hd) {
        return boxF(pos(u, v, w), v3(hw, hh, hd), x, y, f);
    };

    // Sloping cowl, sprung carrying handles and ventilation slots.
    lacquer();
    hull({pos(-9, -6, -2), pos(-9, 6, -2), pos(9, -6, -2), pos(9, 6, -2), pos(-7, -5, -9), pos(-7, 4, -9),
          pos(7, -5, -9), pos(7, 4, -9)});
    metal(copper);
    part(0, 0, -1.7f, 9.11f, 6.12f, .73f);
    V3 sockets[2];
    for (int k : {-1, 1}) {
        V3 handle = pos(k * 6, 6.3f, -2.2f);
        sockets[k > 0] = cable(top + x * (k * 4.7f), handle, phosphor, .35f);
        metal();
        cyl(handle - y * .53f, handle + y * .25f, .8f);
        lacquer();
        part(k * 9.18f, 0, -2, .13f, 4.6f, 1.03f);
        metal(steel);
        for (int i = -7; i <= 7; i++)
            part(k * 9.33f, i * .53f, -2, .12f, .09f, .87f);
    }
    garland(sockets[0], sockets[1], 2.03f, phosphor, 5);
    garland(sockets[1], top + x * 19, 9.47f, honey, 7);

    // Several sizes of rounded trim around the screen.
    lacquer();
    part(0, 0, -.61f, 9.20f, 6.18f, .59f);
    for (int i = 0; i < 4; i++) {
        metal(i == 0 ? brass : copper);
        trim(pos(0, 0, -.38f - .42f * i), x, y, 9.18f, 6.01f, .83f, .29f);
    }
    metal();
    trim(pos(-.85f, 0, .1f), x, y, 7.94f, 5.46f, 1.13f, .21f);
    lacquer();
    trim(pos(-.85f, 0, .04f), x, y, 7.48f, 5.01f, .88f, .44f);
    metal(steel);
    trim(pos(-.85f, 0, .205f), x, y, 7.13f, 4.68f, .72f, .074f);
    gl(phosphor * .74f);
    trim(pos(-.85f, 0, .28f), x, y, 7.89f, 5.39f, 1.10f, .041f);
    for (int k : {-1, 1})
        for (int j : {-1, 1}) {
            V3 q = pos(k * 8.75f, j * 5.60f, .02f);
            metal();
            cyl(q, q + f * .18f, .24f);
            lacquer();
            beam(q - x * .17f + f * .20f, q + x * .17f + f * .20f, .03f, .03f);
        }
    if (close_view) {
        commands[0] = txt_id("> ls /dev");
        commands[1] = txt_id("null tty sda");
    }
    commands[2] = txt_id(">");
    pen(M_TTY, INK, 0, .85f);
    part(-.85f, 0, .048f, 7.22f, 4.77f, .060f);

    // Twin knurled dials, grille, glass indicators and a row of toggles.
    for (int j = 0; j < 2; j++) {
        V3 q = pos(8.05f, 3.95f - j * 2.23f, 0);
        metal();
        cyl(q, q + f * .21f, .88f);
        lacquer();
        cyl(q, q + f * .72f, .69f);
        metal(steel);
        for (int i = 0; i < 24; i++) {
            float a = i * PI / 12;
            V3 r = q + (x * cosf(a) + y * sinf(a)) * .67f;
            cyl(r + f * .26f, r + f * .69f, .05f);
        }
        metal();
        cyl(q + f * .71f, q + f * .78f, .57f);
        gl(honey * 3);
        rcone(q + f * .80f, q + f * .80f + (y + x * (j ? .6f : -1.18f)) * .42f, .06f, .06f);
    }
    for (int i = 0; i < 9; i++) {
        metal(i % 3 ? steel : brass);
        part(8.05f, .18f - i * .27f, .07f, .70f, .055f, .09f);
    }
    for (int i = 0; i < 3; i++) {
        V3 q = pos(7.46f + i * .55f, -2.89f, 0);
        metal();
        cyl(q, q + f * .27f, .25f);
        orb(q + f * .31f, .18f, (i == 2 ? RED : phosphor) * (i == 1 ? .6f : 6.f));
        q = q - y * 1.3f;
        metal();
        cyl(q, q + f * .21f, .18f);
        metal(steel);
        rcone(q + f * .21f, q + f * .61f + y * (i == 2 ? .37f : -.37f), .065f, .105f);
    }

    // Five staggered rows of keycaps with backlit enamel legends.
    V3 kf = norm(f - y * .56f), ku = cross(x, kf);
    V3 kb = pos(0, -7.77f, 2.36f);
    lacquer();
    boxF(kb, v3(8.93f, .45f, 2.74f), x, ku, kf);
    for (int i : {-1, 1}) {
        metal(i < 0 ? copper : brass);
        trim(kb + ku * (i * .31f), x, kf, 8.94f, 2.75f, .25f, .088f);
        metal(steel);
        for (int j = 0; j < 11; j++) {
            V3 slot = kb + kf * 2.77f + x * (i * (5.4f + j * .28f));
            rcone(slot + ku * .10f, slot - ku * .10f, .052f, .052f);
        }
    }
    gl(phosphor * 1.4f);
    rcone(kb + kf * 2.78f - x * 2, kb + kf * 2.78f + x * 2, .037f, .037f);
    lacquer();
    boxF(kb + ku * .22f, v3(8.75f, .32f, 2.56f), x, ku, kf);
    metal(copper);
    trim(kb + ku * .47f, x, kf, 8.76f, 2.61f, .32f, .12f);
    const char *labels[] = {"#1234567890-=<*>", ">qwertyuiop*+789", "-asdfghjkl:><456", "<zxcvbnm./-+>123",
                            "#=*+       <>0.-"};
    for (int j = 0; j < 5; j++)
        for (int i = 0; i < 16; i++) {
            bool space = j == 4 && i == 4;
            if (j == 4 && i > 4 && i <= 10) continue;
            float hw = space ? 3.57f : .443f;
            V3 p =
                kb + x * ((i - 7.5f + (space ? 3 : 0)) * 1.04f + .19f * (j % 2 - .5f)) + kf * ((j - 2) * .97f);
            lacquer((j == 0 || i == 15 || space ? copper : steel) * .52f);
            boxF(p + ku * .69f, v3(hw, .17f, .414f), x, ku, kf);
            metal((j == 0 || i == 15 || space ? copper : steel) * (.65f + .22f * h2(i, j)));
            int cap = boxF(p + ku * .87f, v3(hw - .053f, .068f, .35f), x, ku, kf);
            if (!space && close_view) {
                char mark[] = {labels[j][i], 0};
                prims[cap].tag = txt_id(mark) + 1;
            }
        }
    for (int k : {-1, 1}) {
        metal();
        beam(pos(k * 7, -5, -1.6f), kb + x * (k * 7) - ku * .3f, .43f, .42f);
        lacquer();
        V3 a = kb + x * (k * 8.3f) - ku * .11f;
        swag(a, pos(k * 9.2f, -3.7f, -1.75f), 3.1f, .14f, 18);
    }
    lamp(pos(-2, -3, 3), phosphor * 190, UP, -2, -2, 0, .8f);
}

static void drive(V3 c, V3 top, V3 face) {
    V3 ax = norm(UP * .83f + face * .72f);
    V3 x = norm(cross(face, UP)), y = cross(x, ax);
    auto p = [&](float u, float v, float h) { return c + x * u + y * v + ax * h; };

    // Dark laminated base plate and brass edge, clipped corners.
    for (int k = 0; k < 3; k++) {
        float h = -4.1f + .42f * k;
        if (k == 1)
            metal();
        else
            lacquer();
        V3 corners[16];
        int i = 0;
        for (int side : {-1, 1})
            for (int end : {-1, 1})
                for (int z : {-1, 1}) {
                    corners[i++] = p(side * 8.35f, end * 6.48f, h + z * .22f);
                    corners[i++] = p(side * 6.76f, end * 8.24f, h + z * .22f);
                }
        hull(corners, 16);
    }
    metal();
    trim(c - ax * 3.02f, x, y, 8.11f, 8, 2.34f, .158f);
    for (int i : {-1, 1}) {
        V3 pin = p(i * 6.39f, 6.15f, -3.1f);
        metal();
        cyl(pin, pin + ax * 1.78f, .81f);
        cable(top + x * (i * 5), pin + ax * 1.4f, honey, .36f);
    }

    // Interleaved nickel platters and stereo read arms on a side post.
    metal(copper);
    cyl(c - ax * 3.23f, c + ax * 2.7f, 2.0f);
    V3 pivot = p(6.44f, -5.99f, 0);
    metal(brass);
    cyl(pivot - ax * 3.56f, pivot + ax * 3.9f, 1.29f);
    lacquer();
    cyl(pivot + ax * 3.81f, pivot + ax * 4.09f, 1.12f);
    metal(steel);
    cyl(pivot + ax * 4.04f, pivot + ax * 4.17f, .72f);
    gl(RED * 4.34f);
    ring(pivot + ax * 4.17f, ax, .57f, .072f, 32);
    metal();
    for (int i = 0; i < 16; i++) {
        float a = i * PI / 8;
        V3 q = pivot + (x * cosf(a) + y * sinf(a)) * 1.26f;
        cyl(q - ax * 3.56f, q + ax * 3.75f, .079f);
    }
    for (int i = 0; i < 3; i++) {
        V3 d = c + ax * ((i - 1) * 2.12f);
        pen(M_DISC, steel, .05f, .28f);
        cyl(d - ax * .23f, d + ax * .23f, 7.6f);
        metal();
        ring(d - ax * .21f, ax, 7.58f, .081f, 104);
        gl(honey * 3.8f);
        ring(d + ax * .21f, ax, 7.58f, .057f, 104);
        V3 from = pivot + ax * ((i - 1) * 2.12f + .94f);
        V3 to = p(1.69f, -3.48f, (i - 1) * 2.12f + .94f);
        V3 u = norm(to - from), v = cross(u, ax);
        lacquer();
        cyl(from - ax * .47f, from + ax * .45f, 1.38f);
        metal();
        cyl(from + ax * .45f, from + ax * .57f, 1.19f);
        for (int k : {-1, 1}) {
            V3 a = from + v * (k * .8f), b = to + v * (k * .19f);
            V3 dir = norm(b - a);
            boxF((a + b) * .5f, v3(len(b - a) * .5f, .19f, .2f), dir, ax, cross(dir, ax));
        }
        metal(steel);
        rcone(to, to - ax * .46f, .38f, .16f);
        gl(RED * 6);
        rcone(from + u * 1.27f, to, .093f, .093f);
        orb(to, .29f, RED * 9);
        if (i == 2) lamp(to + ax * .61f, RED * 38, UP, -2, -2, 0, .3f);
    }
    V3 hub = c + ax * 2.48f;
    metal();
    cyl(hub - ax * .52f, hub + ax * .51f, 1.76f);
    lacquer();
    cyl(hub + ax * .5f, hub + ax * .68f, 1.53f);
    metal(steel);
    cyl(hub + ax * .68f, hub + ax * .83f, .74f);
    for (int i = 0; i < 8; i++) {
        float a = i * PI / 4;
        V3 q = hub + (x * cosf(a) + y * sinf(a)) * 1.13f;
        metal();
        cyl(q + ax * .61f, q + ax * .75f, .18f);
    }
    gl(honey * 4);
    ring(hub + ax * .81f, ax, .71f, .064f, 48);
    lamp(c + face * 8 + y * 5, honey * 310, UP, -2, -2, 0, 1.4f);
}
} // namespace instruments

static void devices(V3 a, V3 d, float r, int scene) {
    instruments::scene_surface = USER_SURF;
    USER_SURF = instruments::surface;
    // At a distance the devices are part of the canopy, with light on
    // the pointing arm and the screens at the level of the other fruit.
    size_t first_prim = prims.size(), first_light = lights.size();
    float k = scene == 4 ? 1.f : .58f;
    instruments::close_view = scene == 4;
    instruments::intensity = k;
    for (int j = 0; j < 3; j++) {
        V3 branch = a + d * (49 + 24 * j);
        V3 c = branch - UP * (j == 0 ? 24 : j == 1 ? 25 : 22);
        V3 face = norm(cam.pos - c);
        V3 top = branch - UP * (.53f * r);
        switch (j) {
        case 0:
            instruments::sink(c, top, face);
            break;
        case 1:
            instruments::terminal(c, top, face);
            break;
        case 2:
            instruments::drive(c, top, face);
            break;
        }
    }
    for (size_t i = first_prim; i < prims.size(); i++)
        prims[i].emis *= k;
    for (size_t i = first_light; i < lights.size(); i++)
        lights[i].col *= k;
}
