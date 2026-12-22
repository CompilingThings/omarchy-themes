// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static void roofLight(V3 p, V3 d, Surf &s) {
    float a = turbulence(p.x * 1.8f, p.z * 3.6f, 4);
    float b = turbulence(p.x * 5, p.z * 14, 3);
    V3 n = norm(s.n + v3(.043f * a, 0, .069f * a + .058f * b));
    V3 ref = d - n * (2 * dot(n, d));
    float x = ref.x / fmaxf(.28f, ref.z);
    float spec = .86f + 1.12f * b;
    Hit hit;
    // Resolve the nearby guard rail and cabinets. At the distance of the stack
    // the wet surface mixes reflected light into two broad, broken highlights.
    if (trace(p + Y * .004f, ref, .006f, 49, hit)) {
        const Prim &q = prims[hit.id];
        if (q.mat == VENT) {
            float u = hit.lp.x, v = hit.lp.y;
            s.emis += alarm * (spec * (.027f + .12f * sm(.71f, .0f, fabsf(v))) * sm(1.5f, .3f, fabsf(u)));
        }
        if (q.mat == M_GLOW)
            s.emis += q.emis * (.073f * spec);
        else
            s.emis += q.col * (.18f * spec);
    } else {
        s.emis += gold * (spec * bloomAt(x + .18f, ref.y - .22f, .17f, .21f) * .24f);
        s.emis += moonlight * (spec * bloomAt(x - .56f, ref.y - .28f, .27f, .26f) * .14f);
    }
    s.n = n;
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 d, float, Surf &s) {
    float r = h1(pr.seed);
    float rim = sq(1 - fabsf(dot(d, s.n)));
    if (pr.type == BOX) {
        int face = h.face % 3;
        float u = face == 0 ? h.lp.z : h.lp.x;
        float v = face == 1 ? h.lp.z : h.lp.y;
        float a = face == 0 ? pr.h.z : pr.h.x, b = face == 1 ? pr.h.z : pr.h.y;
        float du = a - fabsf(u), dv = b - fabsf(v), edge = fminf(du, dv);
        float l = pr.mat == DECK || pr.mat == INSULATOR ? .011f : .059f;
        float bevel = sm(l, 0, edge);
        if (bevel > 0) {
            V3 axis = du < dv ? (face == 0 ? pr.Wv : pr.U) : (face == 1 ? pr.Wv : pr.Vv);
            s.n = norm(s.n + axis * ((du < dv ? u : v) < 0 ? -bevel : bevel));
            s.alb = mix(s.alb, DARK_FOREGROUND * 1.74f, bevel);
            s.emis += moonlight * (bevel * (.003f + .054f * sat(s.n.x + .67f * s.n.y)));
        }
        float m = fbm2(.71f * u + r, 5 * v, 4) + n2(9 * u, 74 * v);
        s.alb *= .64f + .37f * m;
        if (pr.mat == REMOTE && face != 1) {
            float x = u * 1.05f, y = v * .61f;
            float id = h2(pr.seed + floorf(x), floorf(y));
            if (fr(x) < .71f && fr(y) < .21f && id > .72f)
                s.emis += (r > .64f ? copper : ice) * (.036f + .033f * id);
            if (du < .13f && dv > 1 && r > .61f)
                s.emis += moonlight * .082f;
            if (du > .49f && dv < .13f && r < .48f)
                s.emis += alarm * .57f;
        }
        if (pr.mat == CORE) {
            float k = fbm2(p.x * .13f, p.z * .26f, 5);
            float br = pr.par * (1.16f + 11.3f * sq(k)) * (.74f + .5f * r);
            s.emis += mix(copper, BRIGHT_GREEN, .16f + .74f * k) * br;
        }
        if (pr.mat == VENT) {
            if (edge < .028f || fr(v * 11.7f) < .19f)
                s.alb *= .083f;
            else if (du < .036f || fr(v * 11.7f) > .89f)
                s.alb *= 1.63f;
            if (du > .018f && dv > .27f && fr(v * 11.7f) < .13f && r > .4f)
                s.emis += (r > .58f ? copper : ice) * (.053f + .28f * r);
            if (edge < .01f)
                s.emis += moonlight * (.021f + .061f * r);
        }
        if (pr.mat == SLAT && face == 2) {
            float slot = fr(u * 4.7f);
            s.alb *= slot < .29f ? .07f : .47f + slot;
            if (slot < .17f && r > .57f)
                s.emis += copper * (.12f * pr.par + .013f);
        }
        if (pr.mat == SHELL && face == 2) {
            float env = .53f + .39f * sinf(3.1f * (u + r) + .75f * v) + .22f * m;
            s.emis += moonlight * (.012f * env * sat(.56f + .72f * s.n.x) * (.71f + .39f * r));
            if (edge < .16f && edge > .084f)
                s.alb *= .17f;
            if (sq(du - .22f) + sq(dv - .24f) < .011f) {
                s.alb = FOREGROUND * (.13f + .32f * m);
                s.emis = moonlight * (.08f + .28f * sm(.22f, .31f, du));
                if (fabsf(du - .22f) < .031f)
                    s.emis *= .16f;
            }
            if (du > .36f && v > .81f && v < 1.1f && r < .51f) {
                if (fr(u * 2.1f) > .38f)
                    s.emis += ice * (.034f + .18f * r);
            }
            if (du > .49f && v < -.19f && v > -.39f && r > .47f && fr(u * 1.6f) > .12f)
                s.emis += gold * (.086f + pr.par * .44f);
        }
        if ((pr.mat == TRACE || pr.mat == SOCKET) && face == 1) {
            float x = du + .44f * sat((dv - du + 2) * .45f);
            float z = dv + .44f * sat((du - dv + 2) * .45f);
            float lane = fminf(x, z);
            float bank = h2(floorf((x < z ? v : u) * .53f), pr.seed);
            lane += sm(.2f, .9f, bank) * .8f * sat((fmaxf(x, z) - 4.5f) * .5f);
            float fade = sm(16, 1, edge) * (.38f + .67f * bank);
            float slot = fr((x < z ? v : u) * .87f);
            float f = fr(lane * 1.67f);
            if (f < .2f && slot > .2f) {
                s.alb = brass * .82f;
                s.emis += gold * (pr.par * (.069f + .45f * slot) * fade);
            }
            if (slot < .08f || lane < .083f)
                s.alb *= .091f;
            if (edge < .16f)
                s.emis += gold * (1.8f * pr.par);
            s.emis += copper * (pr.par * .091f * expf(-.36f * edge));
            if (slot < .32f && slot > .12f && fr(lane * .26f) < .08f && bank > .55f)
                s.emis += gold * (pr.par * 2.54f);
            if (fr(fmaxf(x, z) * .536f) < .12f && edge > .29f && bank > .36f)
                s.emis *= .13f;
        }
        if (pr.mat == CONTACT) {
            float patina = .57f + sq(r) * 1.37f + bevel * .49f;
            s.emis += mix(copper, gold, r * .71f) * (pr.par * (.14f + 1.26f * r) * patina);
            if (fr(u * 4.7f) > .82f)
                s.emis *= .43f;
            if (du < .07f)
                s.emis *= .21f;
        }
        if (pr.mat == DECK && h.face == 1) {
            roofLight(p, d, s);
            if (edge > .037f && edge < .066f)
                s.emis *= .095f;
            if (du < .33f && dv > .29f && fr(v * 6.1f) > .63f)
                s.alb *= .061f;
            if (sq(du - .141f) + sq(dv - .14f) < .0018f)
                s.alb = FOREGROUND * .48f;
        }
        if (pr.mat == INSULATOR && edge > .025f) {
            if (edge < .046f)
                s.alb *= .16f;
            if (du > .062f && dv > .11f && face != 1) {
                if (fr(v * 9.1f) > .57f)
                    s.alb *= .17f;
                if (fr(v * 9.1f) > .86f && u > 0 && r > .69f)
                    s.emis += alarm * .46f;
            }
        }
        if (pr.par > 0) {
            float hot = expf(-1.5f * dv) * (.39f + .74f * r) * pr.par;
            s.emis += copper * (hot * (.045f + bevel * .47f + rim * .12f));
            float f = sat(.52f + .68f * s.n.x) * (.42f + .61f * m);
            s.emis += moonlight * (f * (.31f + .98f * r) * (.007f + .016f * rim + .18f * bevel));
        }
    }
    s.emis += moonlight * (rim * (.004f + .019f * sat(s.n.x + .4f * s.n.y)));
}
