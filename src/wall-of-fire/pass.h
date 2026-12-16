// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "kit.h"

enum { M_TEXT = M_USER };

// ---------- the sign alphabet: lower-case letters, capitals, figures and a few
// marks, each a handful of straight strokes and arcs with round ends. x-height 5,
// ascender 7.5, capitals and figures 7.2, descender -2.3 units; every glyph has
// its own width and side bearings.
struct FSeg {
    float x0, y0, x1, y1;
};
struct FGl {
    float w, lb, rb;
    int s0, sn;
};
static std::vector<FSeg> fsegs;
static FGl fgl[128];
static int f_cur = 0;
static void fG(char c, float w, float lb, float rb) {
    f_cur = (unsigned char)c;
    fgl[f_cur] = {w, lb, rb, (int)fsegs.size(), 0};
}
static void fL(float x0, float y0, float x1, float y1) {
    fsegs.push_back({x0, y0, x1, y1});
    fgl[f_cur].sn++;
}
static void fA(float cx, float cy, float rx, float ry, float a0, float a1) {
    int n = std::max(2, (int)ceilf(fabsf(a1 - a0) / 12.f));
    float px = 0, py = 0;
    for (int i = 0; i <= n; i++) {
        float a = (a0 + (a1 - a0) * i / n) * PI / 180;
        float x = cx + rx * cosf(a), y = cy + ry * sinf(a);
        if (i)
            fL(px, py, x, y);
        px = x;
        py = y;
    }
}
static void font_init() {
    if (!fsegs.empty())
        return;
    const float S = 1.14f, O = .96f,
                D = .73f; // bearings beside a straight stem, a round side, an open or slanted side
    fG(' ', 2.6f, 0, 0);
    fG('a', 4.2f, O, S);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fL(4.2f, 0, 4.2f, 5);
    fG('b', 4.2f, S, O);
    fL(0, 0, 0, 7.5f);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fG('c', 3.9f, O, D);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 42, 318);
    fG('d', 4.2f, O, S);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fL(4.2f, 0, 4.2f, 7.5f);
    fG('e', 4.2f, O, O);
    fL(0, 2.5f, 4.2f, 2.5f);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 318);
    fG('f', 3.0f, D, D * .3f);
    fL(1.2f, 0, 1.2f, 6.0f);
    fA(2.7f, 6.0f, 1.5f, 1.5f, 180, 70);
    fL(0, 5, 2.8f, 5);
    fG('g', 4.2f, O, S);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fL(4.2f, 5, 4.2f, -.5f);
    fA(2.1f, -.5f, 2.1f, 1.8f, 0, -145);
    fG('h', 4.0f, S, S);
    fL(0, 0, 0, 7.5f);
    fA(2, 3, 2, 2, 180, 0);
    fL(4, 3, 4, 0);
    fG('i', 0, S * 1.15f, S * 1.15f);
    fL(0, 0, 0, 5);
    fL(0, 7.0f, 0, 7.05f);
    fG('j', 1.3f, D, S);
    fL(1.3f, 5, 1.3f, -.9f);
    fA(-.1f, -.9f, 1.4f, 1.4f, 0, -110);
    fL(1.3f, 6.9f, 1.3f, 6.95f);
    fG('k', 3.8f, S, D);
    fL(0, 0, 0, 7.5f);
    fL(0, 1.9f, 3.5f, 5);
    fL(1.25f, 3.0f, 3.8f, 0);
    fG('l', 0, S * 1.15f, S * 1.15f);
    fL(0, 7.5f, 0, 0);
    fG('m', 6.8f, S, S);
    fL(0, 0, 0, 5);
    fA(1.7f, 3.3f, 1.7f, 1.7f, 180, 0);
    fL(3.4f, 3.3f, 3.4f, 0);
    fA(5.1f, 3.3f, 1.7f, 1.7f, 180, 0);
    fL(6.8f, 3.3f, 6.8f, 0);
    fG('n', 4.0f, S, S);
    fL(0, 0, 0, 5);
    fA(2, 3, 2, 2, 180, 0);
    fL(4, 3, 4, 0);
    fG('o', 4.2f, O, O);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fG('p', 4.2f, S, O);
    fL(0, 5, 0, -2.3f);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fG('q', 4.2f, O, S);
    fA(2.1f, 2.5f, 2.1f, 2.5f, 0, 360);
    fL(4.2f, 5, 4.2f, -2.3f);
    fG('r', 2.6f, S, D * .3f);
    fL(0, 0, 0, 5);
    fA(2, 3, 2, 2, 180, 62);
    fG('s', 3.7f, O, O);
    fA(1.85f, 3.75f, 1.85f, 1.25f, 25, 270);
    fA(1.85f, 1.25f, 1.85f, 1.25f, 90, -155);
    fG('t', 3.0f, D, D);
    fL(1.2f, 6.9f, 1.2f, 1.3f);
    fA(2.5f, 1.3f, 1.3f, 1.3f, 180, 285);
    fL(0, 5, 2.8f, 5);
    fG('u', 4.0f, S, S);
    fL(0, 5, 0, 2);
    fA(2, 2, 2, 2, 180, 360);
    fL(4, 0, 4, 5);
    fG('v', 4.2f, D, D);
    fL(0, 5, 2.1f, 0);
    fL(2.1f, 0, 4.2f, 5);
    fG('w', 6.2f, D, D);
    fL(0, 5, 1.55f, 0);
    fL(1.55f, 0, 3.1f, 4.3f);
    fL(3.1f, 4.3f, 4.65f, 0);
    fL(4.65f, 0, 6.2f, 5);
    fG('x', 3.9f, D, D);
    fL(0, 5, 3.9f, 0);
    fL(0, 0, 3.9f, 5);
    fG('y', 4.2f, D, D);
    fL(0, 5, 2.1f, 0);
    fL(4.2f, 5, 1.25f, -2.3f);
    fG('z', 3.8f, O, O);
    fL(0, 5, 3.8f, 5);
    fL(3.8f, 5, 0, 0);
    fL(0, 0, 3.8f, 0);
    fG('0', 4.4f, O, O);
    fA(2.2f, 3.6f, 2.2f, 3.6f, 0, 360);
    fG('1', 1.8f, O, S);
    fL(0, 5.7f, 1.8f, 7.2f);
    fL(1.8f, 7.2f, 1.8f, 0);
    fG('2', 4.2f, O, O);
    fA(2.1f, 5.1f, 2.1f, 2.1f, 165, -42);
    fL(3.66f, 3.69f, 0, 0);
    fL(0, 0, 4.2f, 0);
    fG('3', 4.2f, O, O);
    fA(2.0f, 5.35f, 2.0f, 1.85f, 150, -90);
    fA(2.0f, 1.75f, 2.2f, 1.75f, 90, -150);
    fG('4', 4.4f, O, D);
    fL(3.3f, 0, 3.3f, 7.2f);
    fL(3.3f, 7.2f, 0, 2.1f);
    fL(0, 2.1f, 4.4f, 2.1f);
    fG('5', 4.2f, O, O);
    fL(3.8f, 7.2f, .6f, 7.2f);
    fL(.6f, 7.2f, .3f, 3.9f);
    fA(2.0f, 2.3f, 2.2f, 2.3f, 140, -150);
    fG('6', 4.2f, O, O);
    fA(2.1f, 2.3f, 2.1f, 2.3f, 0, 360);
    fL(0, 2.3f, 0, 3.6f);
    fA(2.8f, 3.6f, 2.8f, 3.6f, 180, 72);
    fG('7', 4.2f, O, D);
    fL(0, 7.2f, 4.2f, 7.2f);
    fL(4.2f, 7.2f, 1.5f, 0);
    fG('8', 4.2f, O, O);
    fA(2.1f, 5.45f, 1.75f, 1.75f, 0, 360);
    fA(2.1f, 1.85f, 2.1f, 1.85f, 0, 360);
    fG('9', 4.2f, O, O);
    fA(2.1f, 4.9f, 2.1f, 2.3f, 0, 360);
    fL(4.2f, 4.9f, 4.2f, 3.6f);
    fA(1.4f, 3.6f, 2.8f, 3.6f, 0, -108);
    fG('-', 2.8f, O, O);
    fL(0, 2.9f, 2.8f, 2.9f);
    fG('.', 0, S, S);
    fL(0, 0, 0, .05f);
    fG(':', 0, S, S);
    fL(0, .3f, 0, .35f);
    fL(0, 4.2f, 0, 4.25f);
    fG('/', 3.2f, D, D);
    fL(0, -1, 3.2f, 7.5f);
    fG('>', 5.4f, S, S);
    fL(0, 3.2f, 5.4f, 3.2f);
    fL(3.0f, 5.6f, 5.4f, 3.2f);
    fL(3.0f, .8f, 5.4f, 3.2f);
    fG('<', 5.4f, S, S);
    fL(0, 3.2f, 5.4f, 3.2f);
    fL(2.4f, 5.6f, 0, 3.2f);
    fL(2.4f, .8f, 0, 3.2f);
    fG('#', 4.6f, O, O);
    fL(1.2f, 0, 1.8f, 6.4f);
    fL(2.9f, 0, 3.5f, 6.4f);
    fL(0, 2.1f, 4.4f, 2.1f);
    fL(.3f, 4.4f, 4.6f, 4.4f);
    fG('=', 4.2f, O, O);
    fL(0, 1.9f, 4.2f, 1.9f);
    fL(0, 3.9f, 4.2f, 3.9f);
    fG('*', 3.6f, O, O);
    fL(1.8f, 1.2f, 1.8f, 5.2f);
    fL(.1f, 2.2f, 3.5f, 4.2f);
    fL(.1f, 4.2f, 3.5f, 2.2f);
    fG('+', 3.8f, O, O);
    fL(1.9f, 1.0f, 1.9f, 4.8f);
    fL(0, 2.9f, 3.8f, 2.9f);
    fG('!', 3.6f, D, D);
    fL(0, 2.6f, 1.3f, .6f);
    fL(1.3f, .6f, 3.6f, 5.6f); // a tick
    fG('A', 5.4f, D, D);
    fL(0, 0, 2.7f, 7.2f);
    fL(2.7f, 7.2f, 5.4f, 0);
    fL(1.0f, 2.5f, 4.4f, 2.5f);
    fG('C', 4.8f, O, D);
    fA(2.9f, 3.6f, 2.9f, 3.6f, 50, 310);
    fG('D', 4.8f, S, O);
    fL(0, 0, 0, 7.2f);
    fL(0, 7.2f, 1.7f, 7.2f);
    fA(1.7f, 3.6f, 3.1f, 3.6f, 90, -90);
    fL(1.7f, 0, 0, 0);
    fG('E', 4.0f, S, D);
    fL(0, 0, 0, 7.2f);
    fL(0, 7.2f, 4, 7.2f);
    fL(0, 3.7f, 3.3f, 3.7f);
    fL(0, 0, 4, 0);
    fG('H', 4.8f, S, S);
    fL(0, 0, 0, 7.2f);
    fL(4.8f, 0, 4.8f, 7.2f);
    fL(0, 3.6f, 4.8f, 3.6f);
    fG('I', 0, S * 1.15f, S * 1.15f);
    fL(0, 0, 0, 7.2f);
    fG('K', 4.6f, S, D);
    fL(0, 0, 0, 7.2f);
    fL(0, 2.6f, 4.2f, 7.2f);
    fL(1.5f, 4.1f, 4.6f, 0);
    fG('L', 3.8f, S, D);
    fL(0, 7.2f, 0, 0);
    fL(0, 0, 3.8f, 0);
    fG('N', 5.0f, S, S);
    fL(0, 0, 0, 7.2f);
    fL(0, 7.2f, 5, 0);
    fL(5, 0, 5, 7.2f);
    fG('O', 5.4f, O, O);
    fA(2.7f, 3.6f, 2.7f, 3.6f, 0, 360);
    fG('P', 4.3f, S, O);
    fL(0, 0, 0, 7.2f);
    fL(0, 7.2f, 2.3f, 7.2f);
    fA(2.3f, 5.3f, 2.0f, 1.9f, 90, -90);
    fL(2.3f, 3.4f, 0, 3.4f);
    fG('R', 4.5f, S, D);
    fL(0, 0, 0, 7.2f);
    fL(0, 7.2f, 2.3f, 7.2f);
    fA(2.3f, 5.3f, 2.0f, 1.9f, 90, -90);
    fL(2.3f, 3.4f, 0, 3.4f);
    fL(2.2f, 3.4f, 4.5f, 0);
    fG('S', 4.4f, O, O);
    fA(2.2f, 5.4f, 2.1f, 1.8f, 20, 270);
    fA(2.2f, 1.8f, 2.2f, 1.8f, 90, -160);
    fG('T', 4.8f, D, D);
    fL(0, 7.2f, 4.8f, 7.2f);
    fL(2.4f, 7.2f, 2.4f, 0);
    fG('U', 4.8f, S, S);
    fL(0, 7.2f, 0, 2.4f);
    fA(2.4f, 2.4f, 2.4f, 2.4f, 180, 360);
    fL(4.8f, 2.4f, 4.8f, 7.2f);
    fG('W', 7.2f, D, D);
    fL(0, 7.2f, 1.8f, 0);
    fL(1.8f, 0, 3.6f, 5.8f);
    fL(3.6f, 5.8f, 5.4f, 0);
    fL(5.4f, 0, 7.2f, 7.2f);
    fG('Y', 5.0f, D, D);
    fL(0, 7.2f, 2.5f, 3.4f);
    fL(5, 7.2f, 2.5f, 3.4f);
    fL(2.5f, 3.4f, 2.5f, 0);
}
struct Run {
    std::vector<FSeg> segs;
    std::vector<float> gx;
    std::vector<int> gs;
    float w;
};
static std::vector<Run> runs;
// lays a word out once
static int txt_id(const char *s) {
    font_init();
    int id = runs.size();
    runs.resize(id + 1);
    Run &r = runs[id];
    float x = 0;
    int n = strlen(s);
    for (int i = 0; i < n; i++) {
        const FGl &g = fgl[(unsigned char)s[i]];
        if (i)
            x += g.lb;
        r.gx.push_back(x);
        r.gs.push_back(r.segs.size());
        for (int k = 0; k < g.sn; k++) {
            FSeg q = fsegs[g.s0 + k];
            q.x0 += x;
            q.x1 += x;
            r.segs.push_back(q);
        }
        x += g.w;
        r.w = x;
        if (i < n - 1)
            x += g.rb;
    }
    r.gx.push_back(x + 9);
    r.gs.push_back(r.segs.size());
    return id;
}
// distance from x,y (font units, origin at the left end of the base line) to the strokes of a word
static inline float txt_dist(const Run &r, float x, float y) {
    float best = 1e9f;
    int n = (int)r.gx.size() - 1;
    if (y < -4 || y > 9.5f || x < -2 || x > r.w + 2)
        return 9;
    for (int g = 0; g < n; g++) {
        if (x < r.gx[g] - 1.6f)
            break;
        if (x > r.gx[g + 1] + 1.6f)
            continue;
        for (int k = r.gs[g]; k < r.gs[g + 1]; k++) {
            const FSeg &q = r.segs[k];
            float ex = q.x1 - q.x0, ey = q.y1 - q.y0, px = x - q.x0, py = y - q.y0;
            float t = sat((px * ex + py * ey) / (ex * ex + ey * ey + 1e-9f));
            float dx = px - ex * t, dy = py - ey * t;
            best = fminf(best, dx * dx + dy * dy);
        }
    }
    return sqrtf(best);
}
static const float TXT_W = .56f; // half the stroke width
// ink coverage of a word centred at u = 0; mid = the height (font units) that sits at v = 0 (2.5 centres
// small letters, 3.6 capitals and figures)
static inline float txt_cov(int id, float u, float v, float sz, float fw, float bold = 1, float mid = 2.5f) {
    const Run &r = runs[id];
    float x = u / sz + r.w * .5f, y = v / sz + mid;
    float aa = fminf(.6f, fw / sz * .75f + .02f);
    float w = TXT_W * bold;
    return 1 - sm(w - aa, w + aa, txt_dist(r, x, y));
}
static inline float txt_fit(int id, float hu, float hv, float fill = .8f) {
    const Run &r = runs[id];
    return fminf(2 * hu * fill / (r.w + 1.2f), 2 * hv * .66f / (7.5f + 1.2f));
}

// Light from lettering on the front surface only. Suppress lettering on mirror bounces.
static void pass_surf(const Prim &pr, const Hit &h, V3, V3 rd, float dist, Surf &s) {
    s.emis = {};
    if (h.face != 2 || g_sec)
        return;
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    float fw = dist * PXK / fmaxf(fabsf(dot(h.n, rd)), .12f);
    int id = int(pr.par);
    float sz = pr.cutB > 0 ? pr.cutB : txt_fit(id, hu, hv);
    float cov = txt_cov(id, u, v, sz, fw * .65f, 1.02f, int(pr.cutA) & 2 ? 3.6f : 2.5f);
    s.alb *= 1 - cov;
    s.emis = pr.emis * cov;
}

static void view(V3 pos, V3 target, float fov) {
    set_camera(pos, target, fov);
    PXK = 1.f / (cam.focal * 2160.f);
}

static void pass_init() {
    kit_init();
    font_init();
    USER_SURF = pass_surf;
}
