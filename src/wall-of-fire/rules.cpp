// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 4 rules: the control tower that stands beside the gate, inside the wall. The
// whole face it turns to the fire is a board of lit rule lines; the line that
// lets 443 in is the one alight, and a thread of light runs from it to the gate.
#include "city.h"

static V3 T0, TR, TN; // the foot of the tower, to the reader's right along its face, the way the face looks
static inline V3 tp(float x, float y, float z) {
    return T0 + TR * x + UP * y + TN * z;
}
static int tbox(float x, float y, float z, float hx, float hy, float hz) {
    return boxF(tp(x, y, z), v3(hx, hy, hz), -TR, UP, TN);
}

// Every word, including the digits, is placed by its baseline on the same
// glass face. This also lets the selected rule glow behind its lettering.
enum { M_RULES = 80 };
struct Label {
    int id;
    float x, base, size;
    V3 ink;
};
static std::vector<Label> labels[9];
static const float topLine = 273, pitch = 29.5f;
static const int hits[] = {15, 3, 7, 10, 5, 2, 4, 16};
static const V3 allowInk = mix(GREEN, BCYA, .35f) * 5.2f, dropInk = mix(RED, ORANGE, .22f) * 6;
static const V3 textInk = mix(FG, BMAG, .3f) * 3.2f;
static void lettering() {
    struct Rule {
        const char *number, *action, *protocol, *port;
    };
    const Rule rules[] = {{"10", "allow", "tcp", "443"}, {"20", "allow", "tcp", "22"},
                          {"30", "allow", "udp", "53"},  {"40", "allow", "tcp", "80"},
                          {"50", "drop", "tcp", "23"},   {"60", "drop", "udp", "161"},
                          {"70", "drop", "icmp", "all"}, {"99", "drop", "all", "all"}};
    auto put = [](int row, const char *word, float at, V3 ink, bool right = false) {
        int id = txt_id(word);
        float size = row < 8 ? 1.87f : 1.5f;
        float w = runs[id].w * size;
        float base = row < 8 ? topLine - pitch * row : 308;
        labels[row].push_back({id, right ? at - w * .5f : at + w * .5f, base, size, ink});
    };
    put(8, "chain", -99, textInk * .8f);
    put(8, "input", -53, GATEC * 5);
    put(8, "policy", 13, textInk * .8f);
    put(8, "drop", 99, dropInk, true);
    for (int i = 0; i < 8; i++) {
        const Rule &r = rules[i];
        float focus = i == 0 ? 1.5f : 1.f;
        put(i, r.number, -80, i == 0 ? FG * 4 : mix(FG, MUTED, .45f) * 1.9f, true);
        put(i, r.action, -67, (i < 4 ? allowInk : dropInk) * focus);
        put(i, r.protocol, -10, textInk * focus);
        put(i, r.port, 40.5f, (i < 4 ? allowInk * .87f : textInk) * focus);
    }
}
static void control_surf(const Prim &pr, const Hit &hit, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat != M_RULES) {
        city_surf(pr, hit, p, rd, dist, s);
        return;
    }
    s.alb = pr.col;
    s.emis = {};
    s.refl = 0;
    if (hit.face != 2)
        return;
    float x = -hit.lp.x, y = hit.lp.y + 191;
    float fw = dist * PXK / fmaxf(.15f, fabsf(dot(hit.n, rd)));
    int row = y >= 295 ? 8 : std::clamp(int(floorf((topLine + 5.5f - y) / pitch + .5f)), 0, 7);
    float dy = y - (topLine + 5.5f - row * pitch);
    s.emis = mix(BG, GATEC, .35f) * .009f;
    if (row == 0) {
        float u = fabsf(x) - 103, v = fabsf(dy) - 10;
        float d = fminf(0, fmaxf(u, v)) + sqrtf(sq(fmaxf(u, 0)) + sq(fmaxf(v, 0))) - 3;
        s.emis += GATEC * (.025f * sm(.5f, -.5f, d) + 3.8f * sm(.36f + fw, .36f - fw, fabsf(d)));
    }
    if (row < 8) {
        const V3 ink = row < 4 ? allowInk : dropInk;
        // A fine dividing rule and the recent hit count.
        if (fabsf(x) < 102)
            s.emis += GATEC * (.06f * sm(.18f + fw, .18f - fw, fabsf(dy + 13.7f)));
        float cell = (x - 84) / 1.18f;
        if (cell >= 0 && cell < 16) {
            int k = int(cell);
            bool on = k < hits[row];
            float hh = on ? 2.1f + 3.9f * h2(k, row) : .8f;
            float d = fmaxf((fabsf(fr(cell) - .5f) - .26f) * 1.18f, fabsf(dy) - hh);
            s.emis += ink * ((on ? .48f : .075f) * sm(.65f * fw, -.65f * fw, d));
        }
    } else if (fabsf(x) < 102)
        s.emis += textInk * (.37f * sm(.26f + fw, .26f - fw, fabsf(y - 298)));
    if (g_sec)
        return;
    for (const Label &word : labels[row]) {
        float u = x - word.x;
        if (fabsf(u) > (runs[word.id].w * .5f + 1.5f) * word.size)
            continue;
        float ink = txt_cov(word.id, u, y - word.base, word.size, fw, 1.f, 0);
        s.emis += word.ink * ink;
    }
}

static void build_scene() {
    city_init();
    T0 = v3(-190, 0, -240);
    TN = norm(v3(.74f, 0, .67f));
    TR = cross(TN, UP);
    cview(v3(270, 12, -150), v3(-110, 176, -110), 58);
    EXPOSURE = .8f;
    FIRE_I = .6f;
    FIRE_COOL = .04f;
    FIRE_SCALE = 2.4f;
    FIRE_THICK = .45f;
    FIRE_EDGE = .04f;
    FH = 300;
    FIRE_BASE = .38f;
    FIRE_FINE = .25f;
    SKYFIRE_DIR = v3(-.3f, 0, 1);
    SKYFIRE = .6f;
    VOL_LAMP_MIN = 1e9f;
    BLOOM = .32f;
    AVE_REFL = .25f;
    STREET_COL = GREEN;
    STREET_I = .02f;
    GATE_LAMP = 1.5e4f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.6f, .5f, -.6f));
    SUN_COL = mix(CYAN, LBG, .5f) * .25f;
    SUN_SOFT = .03f;
    gate("443", .7f);
    // At this angle the entire side of the near pier is visible. Armour the
    // far corner so the light fitted to the outer face only shines outward.
    {
        V3 steel = mix(MUTED, BG, .22f) * .67f;
        pen(M_PANEL, steel, .08f, .4f);
        penPar = 3;
        box(v3(70.35f, 66, 21.85f), v3(.92f, 59, 2.15f));
        box(v3(68.5f, 124.7f, 21.85f), v3(3.32f, .6f, 2.65f));
        box(v3(69.45f, 65, -17.4f), v3(.73f, 58, 2.25f));
        for (int k = 0; k < 5; ++k) {
            float y = 15.5f + 22 * k;
            pen(M_LOUVRE, steel * .62f, .13f, .44f);
            penPar = .87f;
            box(v3(70.23f, y, -17.4f), v3(.25f, 6.8f, 1.84f));
            pen(M_PANEL, steel, .11f, .38f);
            box(v3(70, y + 8, -17.4f), v3(1.1f, .48f, 2.82f));
            gline(v3(71.13f, y + 7.73f, -19.55f), v3(71.13f, y + 7.73f, -16.6f), .15f, GATEC * 1.35f);
        }
        for (float z : {-12.6f, -10.2f}) {
            pen(M_TANK, steel * 1.36f, .16f, .39f);
            penPar = 2.8f;
            cyl(v3(70, 68, z), v3(70, 122, z), .79f);
            for (int y = 68; y < 122; y += 9)
                cyl(v3(70, y, z), v3(70, y + .55f, z), 1.07f);
        }
        for (int k = 0; k < 3; ++k) {
            float y = 77 + k * 18;
            pen(M_PANEL, steel, .13f, .34f);
            box(v3(69.6f, y, 1), v3(.83f, 7.4f, 7.8f));
            pen(M_LOUVRE, steel * .8f);
            penPar = 1.1f;
            box(v3(70.6f, y, 1), v3(.24f, 6.34f, 6.8f));
        }
    }
    fire_wall(6e4f, 125, 1400);
    const V3 gc = GATEC, PC = mix(MUTED, BG, .3f) * .42f;
    // ---------- the tower: a slab with two wings, a crown that steps back, masts
    {
        pen(M_PANEL, PC, .06f, .45f);
        penPar = 9;
        tbox(0, 175, 0, 128, 175, 40);
        pen(M_PANEL, PC * .8f, .06f, .45f);
        penPar = 6;
        tbox(0, 14, 4, 150, 14, 52);
        tbox(0, 29, 4, 140, 1.2f, 48); // podium
        for (int s = -1; s <= 1; s += 2) {
            pen(M_TOWER, PC * .9f, .04f, .5f);
            penEmis = mix(GREEN, gc, .4f) * 4;
            penPar = 4.2f;
            int i = tbox(s * 152.f, 120, -6, 24, 120, 30);
            prims[i].cutA = .3f;
            prims[i].cutB = .2f;
            prims[i].cut = 2;
            prims[i].cutD = 2.2f;
            pen(M_PANEL, PC * .9f, .06f, .45f);
            penPar = 4;
            tbox(s * 152.f, 241, -6, 25.5f, 1, 31.5f);
            tbox(s * 152.f, 252, -6, 14, 10, 18);
            tbox(s * 152.f, 263, -6, 15, 1, 19);
            for (int k = 0; k < 4; k++)
                tbox(s * 128.6f, 60 + k * 84.f, 0, .9f, 1.2f, 41.5f);
            pen(M_PLAIN, PC * 1.2f, .05f, .5f);
            rcone(tp(s * 152.f, 264, -6), tp(s * 152.f, 300, -6), .6f, .2f);
            gl(mix(RED, ORANGE, .3f) * 30);
            sph(tp(s * 152.f, 301, -6), 1.f);
        }
        // The crown has two lookout floors. Deep mullions alternate with
        // pale windows. The projecting roof is lit along its lower edge.
        pen(M_PANEL, PC, .06f, .45f);
        penPar = 6;
        tbox(0, 351.5f, 0, 131, 1.5f, 43);
        tbox(0, 366, 0, 96, 13, 38);
        tbox(0, 380, 0, 99, 1.2f, 40);
        tbox(0, 392, 0, 56, 11, 34);
        tbox(0, 404, 0, 58, 1, 36);
        for (int level = 0; level < 2; level++) {
            int bays = level ? 7 : 12;
            float y = level ? 392 : 366, z = level ? 34 : 38;
            for (int k = -bays; k < bays; k++) {
                float x = k * 8 + 4;
                pen(M_PANEL, PC * 1.5f, .08f, .45f);
                penPar = 2;
                tbox(x - 3.9f, y, z + .4f, .46f, 9, .8f);
                for (int j : {-1, 1}) {
                    float r = h3(k, j, level + 200);
                    V3 tint = r > .91f ? mix(YELLOW, ORANGE, .35f) : mix(CYAN, GREEN, r * .75f);
                    gl(tint * (.15f + sq(r) * 2.6f));
                    tbox(x, y + 2.6f * j, z + .1f, 3.1f, 2, .16f);
                }
                if (k % 4 == 0) {
                    pen(M_PLAIN, PC * 1.8f, .08f, .4f);
                    beam(tp(x - 4, y - 9, z + 1), tp(x + 4, y + 9, z + 1), .64f, .7f);
                }
            }
            float w = bays * 8 + 2;
            gline(tp(-w, y + 8, z + 1.4f), tp(w, y + 8, z + 1.4f), .43f, gc * 2);
            for (int side : {-1, 1}) {
                gl(mix(ORANGE, RED, .55f) * 12);
                sph(tp(side * w, y + 12, z + 1), 1.1f);
            }
        }
        size_t i0 = prims.size();
        lattice(v3(0, 0, 0), 74, 9, PC * 1.6f, mix(RED, ORANGE, .3f) * 12);
        move(i0, tp(-20, 405, 0));
        pen(M_PLAIN, PC * 1.2f, .05f, .5f);
        rcone(tp(34, 405, 4), tp(34, 452, 4), .7f, .2f);
        tbox(34, 436, 4, 3, .15f, .15f);
        gl(mix(RED, ORANGE, .3f) * 12);
        sph(tp(34, 453, 4), 1.3f);
        pen(M_PLAIN, PC * 1.5f, .1f, .4f);
        cyl(tp(-70, 380, 6), tp(-70, 386, 6), .6f);
        ell(tp(-70, 390, 6), v3(7, 3.2f, 7));
        cyl(tp(72, 380, -4), tp(72, 385, -4), .5f);
        ell(tp(72, 388, -4), v3(5, 2.4f, 5));
        for (int side : {-1, 1}) {
            lamp(tp(61 * side, 351, 65), gc * 1.7e4f, UP - TN, .12f, .8f, 4);
            pen(M_PANEL, PC * 1.35f, .08f, .4f);
            penPar = 3;
            tbox(121 * side, 193, 41.5f, 3, 150, 2);
            // Maintenance bridges run around both wings.
            for (int k = 0; k < 4; k++) {
                float y = 55 + 52 * k;
                pen(M_PANEL, PC, .08f, .4f);
                penPar = 2;
                tbox(152 * side, y, -6, 25.8f, 1.3f, 32);
                gline(tp(side * 132, y - .85f, 26.3f), tp(side * 176, y - .85f, 26.3f), .32f, gc * 2);
                gline(tp(side * 178, y - .85f, 25), tp(side * 178, y - .85f, -37), .32f, gc * 2);
            }
            for (int k = 0; k < 7; k++) {
                float y = 55 + k * 43;
                gline(tp(121 * side, y, 43.6f), tp(121 * side, y + 19, 43.6f), .44f, gc * 1.5f);
                gl(mix(RED, ORANGE, .35f) * 4);
                sph(tp(121 * side, y + 23, 43.6f), .73f);
            }
        }
        for (int k = -12; k <= 12; k++)
            gline(tp(k * 11.f - 4.f, 20, 56.3f), tp(k * 11.f + 4.f, 20, 56.3f), .6f, mix(GREEN, gc, .4f) * 4);
    }
    // ---------- the board: a dark screen in a frame, the lines of the rules
    {
        const float X0 = -112, X1 = 112, Y0 = 44, Y1 = 338;
        USER_SURF = control_surf;
        lettering();
        pen(M_RULES, mix(BG, MUTED, .15f) * .04f, 0, .65f);
        tbox(0, (Y0 + Y1) * .5f, 40.5f, (X1 - X0) * .5f, (Y1 - Y0) * .5f, .5f);
        pen(M_PANEL, PC * 1.2f, .08f, .4f);
        penPar = 5;
        tbox(0, Y1 + 2, 41, 116, 2, 2);
        tbox(0, Y0 - 2, 41, 116, 2, 2);
        for (int s = -1; s <= 1; s += 2)
            tbox(s * 114.f, (Y0 + Y1) * .5f, 41, 2, (Y1 - Y0) * .5f + 4, 2);
        for (int s = -1; s <= 1; s += 2) {
            gline(tp(s * 110.5f, Y0 + 2, 41.3f), tp(s * 110.5f, Y1 - 2, 41.3f), .22f, gc * 5);
        }
        // Catwalk under the display, with rails.
        for (float y : {Y0 - 6.f}) {
            pen(M_GRATE, PC * .9f, .05f, .5f);
            tbox(0, y, 45, 118, .25f, 3.2f);
            pen(M_PLAIN, PC * 1.2f, .08f, .4f);
            cyl(tp(-118, y + 1.3f, 48), tp(118, y + 1.3f, 48), .09f);
            cyl(tp(-118, y + .7f, 48), tp(118, y + .7f, 48), .06f);
            for (int k = -29; k <= 29; k++)
                cyl(tp(k * 4.f, y, 48), tp(k * 4.f, y + 1.3f, 48), .06f);
            for (int k = -7; k <= 7; k++) {
                pen(M_PLAIN, PC, .05f, .5f);
                rcone(tp(k * 16.f, y - .2f, 47.5f), tp(k * 16.f, y - 4.5f, 41), .2f, .2f);
            }
        }
    }
    // ---------- a thread of light from the matched line to the gate, and the traffic it lets through
    {
        V3 a = tp(112, topLine + 5.5f, 44), b = v3(-58, 138, -12);
        gl(gc * 3);
        swag(a, b, 22, .35f, 56);
        gl(gc * 12);
        sph(b, 1.6f);
        sph(a, 1.6f);
        Rng R{33};
        for (int i = 0; i < 6; i++) {
            float x = -30 + 12 * i + 4 * R.f(), y = 7 + 16 * R.f();
            V3 p = v3(x, y + 20, 700), q = v3(x, y, 0), c = v3(x, y, -1500);
            stream(p, q, OKC, 13, i + 1, 0, .4f);
            stream(q, c, OKC, 13, i + 50, 0, .4f);
        }
    }
    // ---------- the protected city round the tower's foot, lamp posts along the inner avenue
    {
        Rng R{12};
        Tw in;
        in.win = mix(GREEN, gc, .3f) * 4;
        in.lit = .3f;
        in.alt = .25f;
        in.beacon = gc * 20;
        in.col = CONC;
        WIN_ALT = gc;
        for (int i = 0; i < 260; i++) {
            float x = -1500 + R.f() * 1900, z = -90 - R.f() * 900;
            float h = 24 + 80 * R.f() * R.f();
            float r1 = R.f(), r2 = R.f();
            if (fabsf(x) < 60)
                continue;
            V3 q = v3(x, 0, z);
            float dt = dot(q - T0, TN);
            if (len(q - T0) < 230 || (dt > 0 && fabsf(dot(q - T0, TR)) < 170 && dt < 700 && h > 26))
                h = fminf(h, 22);
            if (len(q - T0) < 200)
                continue;
            {
                V3 c0 = v3(cam.pos.x, 0, cam.pos.z), ab = T0 - c0;
                float tt = sat(dot(q - c0, ab) / dot(ab, ab));
                float ds = len(q - (c0 + ab * tt));
                if (ds < 170)
                    h = fminf(h, 10 + ds * .08f);
                if (ds < 40 && tt < .3f)
                    continue;
            }
            in.detail = lod(q, 220, 600);
            tower(q, 13 + 8 * r1, 13 + 8 * r2, h, 300 + i, in);
        }
        for (int k = 0; k < 9; k++)
            for (int s = -1; s <= 1; s += 2)
                ave_post(v3(s * 40.f, 0, -34 - k * 44.f), 13, gc, k < 3 ? 1500.f : 0.f);
    }
    embers(2200, 1300, 80, 55, .6f);
}
