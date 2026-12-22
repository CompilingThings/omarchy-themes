// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static V3 sky(V3 d) { return core::range(480 + 1160 * d.x / d.z, 384.5f - 1160 * d.y / d.z); }

namespace core {
// Once towards the underside of the stack. Keep the fine wave crests
// in world space so their reflections compress towards the horizon.
static V3 pool(V3 p, V3 d) {
    float u = p.x * .18f, v = p.z * .35f;
    float f = nightCloud(u * .42f, v * .14f, 4);
    float m = nightCloud(u * 1.71f + f, v * 1.22f + f, 4);
    float k = nightCloud(u * 4 + 2 * m, v * 6 + f, 4);
    V3 n = norm({.019f * f + .006f * k, 1, .027f * m + .012f * k});
    V3 r = d - n * (2 * dot(d, n));
    float warm =
        (.5f * gauss((p.x + 2) / 14.f) + .55f * gauss((p.x - 7) / 5.f) + .39f * gauss((p.x + 16) / 4.2f)) *
        gauss((p.z + 48) / 66.f);
    V3 c = steel * (.019f + .128f * gauss((p.x + 28) / 26.f)) + copper * (.22f * warm);
    if (p.z < 49 && r.y > 0) {
        Hit h;
        if (trace(p + Y * .005f, r, .002f, 168, h)) {
            const Prim &b = prims[h.id];
            V3 reflected = b.emis + b.col * (.19f + sat(dot(h.n, SUN_DIR)) * .53f);
            if (b.mat == BOARD || b.mat == DIE || b.mat == IRIS)
                reflected += copper * .119f;
            c = mix(c, reflected, sm(49, 23, p.z));
        }
    }
    V3 sheen = mix(steel * .024f, brass * .77f, warm);
    return c * (.43f + .35f * f + .17f * k) +
           sheen * (.18f + sm(.02f, .38f, k + m) + 1.74f * sm(.31f, .59f, k - m));
}

static void metal(const Prim &b, const Hit &h, V3 p, V3 rd, Surf &s) {
    V3 q = local(p);
    float r = h1(b.seed);
    V3 w = rd - h.n * (2 * dot(rd, h.n));
    float back = gauss((w.x + .62f) / .58f) * gauss((w.y - .33f) / .46f);
    float warmth = sm(45, 25, fabsf(q.x));
    s.emis += ice * (.0027f + .095f * back) * (.4f + .55f * fabsf(h.n.y) + .34f * r);
    s.emis += copper * (.011f * warmth * (.29f + .72f * r));
    if (b.mat == IRIS) {
        float z = sqrtf(sq(q.y) + sq(q.z)) / b.h.x;
        float t = atan2f(q.z, q.y) / PI;
        float ring = fr(z * 14);
        float border = gauss((z - .89f) * 41) + gauss((z - .35f) * 50);
        float fac = fr(t * 48) < .62f ? 1 : .3f;
        float reflection = .45f + .76f * gauss((q.y + q.z * .57f - 2.3f) / 1.2f) +
                           .44f * gauss((q.y + q.z * .51f + 2.8f) / .72f);
        if (z < .29f)
            s.emis += mix(copper, sunGold, z * 2.71f) * (.16f + 3.37f * gauss((z - .25f) * 53));
        if (z > .47f && z < .78f) {
            s.alb = brass * (.14f + sq(fac));
            s.emis += mix(copper, brass, reflection * .73f) * (.04f + fac * .66f * reflection);
        }
        s.emis += sunGold * (border * 3.21f + .35f * gauss((ring - .44f) * 8) * fac) * reflection;
        return;
    }
    if (b.type != BOX)
        return;
    int face = h.face % 3;
    float u = face == 0 ? h.lp.z : h.lp.x;
    float v = face == 1 ? h.lp.z : h.lp.y;
    float du = (face == 0 ? b.h.z : b.h.x) - fabsf(u);
    float dv = (face == 1 ? b.h.z : b.h.y) - fabsf(v);
    float edge = fminf(du, dv);
    if (edge < .075f) {
        V3 n = du < dv ? (face == 0 ? b.Wv : b.U) : (face == 1 ? b.Wv : b.Vv);
        s.n = norm(s.n + n * ((du < dv ? u : v) < 0 ? -1 : 1) * sm(.075f, 0, edge));
        s.alb = mix(s.alb, FOREGROUND, .65f);
        s.emis += steel * (.021f + .171f * sat(dot(s.n, SUN_DIR)));
        if (fabsf(q.x) < 37)
            s.emis += flame * (.057f + .25f * r);
    }
    if (b.mat == CASE || b.mat == FLANGE) {
        float grain =
            .64f * nightCloud(u * .56f + q.x, v * .64f, 5) + .32f * nightCloud(u * 1.71f, v * 8.6f, 4);
        bool groove = fabsf(edge - .34f) < .044f || fabsf(edge - .67f) < .023f;
        if (groove) {
            s.alb *= .06f;
            s.emis *= .13f;
        }
        float reflection = gauss((v + u * .47f + 3.8f + grain * 1.67f) / 6);
        float strip = gauss((u + v * .29f + 8 + 5 * grain) / 7);
        V3 glaze = steel * (.054f * reflection + .045f * strip + .085f * gauss((v + u * .5f + 8) / 1.2f));
        s.emis += (glaze + silver * .006f) * ((.34f + grain * .65f) * sq(1 - dot(-rd, h.n)));
        s.emis += copper * (gauss((fabsf(q.x) - 36) / 3) * (.61f + .77f * grain) *
                            (.032f + .051f * sat(dot(h.n, -rd))));
        s.alb *= .79f + .59f * grain;
        if (face != 0 && edge > .126f && fabsf(q.x) > 39 && du < 2.76f && dv < 3.5f) {
            float channel = fr((u + v * .073f) * 7.5f);
            float brushed = n2(u * 13.06f + v * .54f, v * .57f);
            s.alb *= .51f + brushed * .95f;
            s.emis += steel * ((.009f + .059f * sq(brushed)) * sm(.74f, .87f, channel) * sm(3.1f, 1.9f, dv));
        }
        if (fabsf(q.x) > 37) {
            float cloud = gauss((q.y - 11.f + grain * 6.7f) / 7.5f);
            float edgeLight = .079f * (.27f + cloud) * gauss((q.y - 10.84f + q.z * .57f) / 9.5f);
            s.emis += steel * (edgeLight * (.89f + .57f * grain));
            s.emis += copper * (gauss((fabsf(q.x) - 37.5f) / 4.5f) * (.069f + .056f * grain));
        }
        if (edge > .84f) {
            float corner = sqrtf(sq(du - 1.18f) + sq(dv - 1.18f));
            if (corner < .33f) {
                s.alb = corner < .21f ? DARKER_BACKGROUND : LIGHT_FOREGROUND;
                s.emis *= .21f;
            }
            if (edge < 1.2f && du > 1.86f && v < 0 && fr(u * 2.36f) > .267f)
                s.emis += brass * (.19f + .31f * h1(b.seed));
        }
    } else if (b.mat == DIE || b.mat == BOARD) {
        float a = u * 2.36f, bv = v * 2.41f;
        float id = h2(floorf(a) + b.seed, floorf(bv));
        float pad = fr(a) < .82f && fr(bv) < .86f ? 1 : .13f;
        s.alb *= pad * (.64f + id * .86f);
        float power = (b.mat == DIE ? .15f : .059f) * sm(44, 24, fabsf(q.x));
        s.emis += brass * (pad * (.003f + power * sq(sq(id))));
        if (fabsf(q.x) > 30) {
            float r = gauss((q.y - 9.7f + u * .73f) / 8.7f);
            s.emis += steel * (.028f * pad * r + .014f * r);
        }
        if (b.mat == DIE && edge < .126f && edge > .05f)
            s.emis += sunGold * .93f;
        // Branches leave each cell diagonally and gather at a readout strip.
        if (face == 0 && edge > .21f) {
            float trace = fr((v + .62f * sat(1.05f - fabsf(u))) * 4.26f);
            float speed = h2(b.seed, floorf((v + .62f * sat(1.05f - fabsf(u))) * 4.26f));
            float active = sm(.19f, .35f, dv) * sm(.74f, 1.31f, du);
            if (b.mat == DIE) {
                if (trace > .83f && speed > .24f)
                    s.emis += brass * (active * (.25f + .75f * speed));
                if (fabsf(u) < .087f)
                    s.emis += sunGold * (active * (.73f + speed));
                if (du < .56f && du > .4f && fr(v * 2.17f) < .55f)
                    s.emis += flame * (.25f + .36f * speed);
            } else if (q.x > 33) {
                float m = fmaxf(fabsf(u), fabsf(v)) + .23f * fabsf(fabsf(u) - fabsf(v));
                if (fr(m * 2.4f) < .14f && m < 1.84f)
                    s.emis += brass * (.053f + .41f * sq(speed));
                if (trace > .78f && (fabsf(v) > 1.83f || fabsf(u) > 1.93f))
                    s.emis += brass * (active * .2f);
            }
        }
    }
}
} // namespace core

static void surface(const Prim &pr, const Hit &h, V3 p, V3 d, float, Surf &s) {
    using namespace core;
    if (pr.mat == PLAIN) {
        s.emis = pool(p, d);
        return;
    }
    if (pr.mat == ROCK) {
        float k = gauss((p.x + 1) / 25) * gauss((p.z + 24) / 76);
        float rolled = .31f + fbm2(p.x * 3.5f, p.z * 4.1f, 3);
        s.alb *= rolled;
        s.emis += copper * (k * (.22f * sat(dot(h.n, norm(C - p))) + .056f * h1(pr.seed)) * rolled);
        return;
    }
    metal(pr, h, p, d, s);
}
