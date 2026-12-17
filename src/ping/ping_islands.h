// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A crown of independently fed blades around the transmitting column.
static void transmitter() {
    Rng g{484};
    auto tube = [&](float lo, float hi, float radius) { cyl(up(lo), up(hi), radius); };
    pen(METAL, steel * .48f);
    tube(0, 4.8f, 5.45f);
    for (int i = 0; i < 68; i++) {
        float a = i * tau / 68;
        V3 p = spoke(a, 5.46f);
        pen(CITY, steel * .66f);
        penEmis = mint * .48f;
        boxY(p + up(1.43f), v3(.21f, 1.43f, .23f), a);
        glow(mint * 1.7f);
        boxY(p + up(2.48f), v3(.24f, .094f, .16f), a);
    }
    pen(METAL, steel * .38f);
    tube(4, 8, 3.7f);
    tube(8, 19, 1.4f);
    for (int i = 0; i < 3; i++) {
        float y = 18.1f + .31f * i;
        pen(METAL, steel * .82f);
        tube(y, y + .14f, 1.58f);
        glow(mint * (.82f + .56f * i));
        band(up(y + .21f), 1.48f, .042f);
    }
    for (int i = 0; i < 36; i++) {
        float y = 3 + i * .41f;
        float r = 1.75f + 4.45f * sq(1 - i / 36.f);
        pen(METAL, steel * (.34f + .21f * g.f()));
        tube(y, y + .24f, r);
        glow(mint * (.19f + 1.75f * sq(g.f())));
        tube(y + .25f, y + .35f, r - .17f);
    }
    for (int i = 0; i < 31; i++) {
        float a = tau * g.f();
        V3 u = spoke(a, 1);
        glow(mint * (.6f + 3 * g.f()));
        float r = g.f() * 1.25f;
        cyl(up(13) + u * r, up(17 + g.f() * 7) + u * r * .47f, .023f + .084f * g.f());
    }
    glow(emerald * 5);
    tube(15, 25, .29f);
    glow(ice * 14);
    sph(up(25), .74f);
    flare(up(25), mint, 1.45f, 1.4f);
    // Short green telemetry bursts orbit the centre of the aperture.
    for (int i = 0; i < 67; i++) {
        float a = i * tau / 67;
        float y = 22.35f + .2f * g.f();
        if (g.f() < .56f) {
            glow(mint * (1.5f + g.f() * 2.5f));
            band(up(y), 5.7f, .023f, a, .012f);
        }
    }
    for (int i = 0; i < 180; i++) {
        V3 p = spoke(tau * g.f(), 3.55f + g.f() * 3) + up(17 + g.f() * 11);
        glow(mix(ice, emerald, g.f()) * 4);
        rcone(p, p + up(.055f + sq(g.f()) * .35f), .025f, .013f);
    }
    for (int i = 0; i < 8; i++) {
        float a = i * tau / 8 + .16f;
        V3 arm = spoke(a, 1), ortho = spoke(a + PI * .5f, 1);
        auto point = [&](float r, float y, float t = 0.f) { return up(y) + arm * r + ortho * t; };
        float rise[] = {29, 26, 17, 24, 31, 15, 9, 13};
        float h = rise[i];
        float r = i == 6 ? 6.1f : i % 2 ? 8.6f : 10.1f;
        V3 bottom = point(r, 1), knee = point(2.3f, h * .66f), tip = point(2.82f, h);
        auto frame = [&](V3 x, V3 y, float w) {
            pen(METAL, steel * .36f);
            int id = beam(x, y, w * .58f, w * .59f);
            V3 n = prims[id].Vv;
            for (int k = -1; k <= 1; k += 2) {
                V3 s = ortho * (k * w);
                pen(CITY, steel * .65f);
                penEmis = mint * .4f;
                beam(x + s * .68f, y + s * .68f, w * .71f, w * .16f);
                glow(emerald * 2.1f);
                beam(x + s * .872f, y + s * .872f, w * .069f, w * .045f);
                glow(mint * 1.75f);
                rcone(x + s * .46f + n * w * .6f, y + s * .46f + n * w * .6f, .047f, .047f);
                for (int j = 0; j < 14; j++) {
                    float u = j / 14.f;
                    pen(METAL, steel * .7f);
                    beam(mix(x, y, u) + s * .71f, mix(x, y, u + .022f) + s * .71f, w * .74f, w * .19f);
                    if (g.f() < .56f) {
                        glow(mint * 2);
                        sph(mix(x, y, u) + s * .91f, .057f);
                    }
                }
            }
        };
        frame(bottom, knee, .86f);
        frame(knee, tip, .65f);
        pen(METAL, steel * .94f);
        boxY(knee, v3(.69f, .51f, .84f), a);
        pen(CITY, steel * .68f);
        penEmis = mint * .7f;
        boxY(knee + up(.04f), v3(.72f, .28f, .89f), a);
        glow(mint * 1.15f);
        boxY(knee - up(.21f), v3(.739f, .034f, .909f), a);
        for (int j = 0; j < 4; j++) {
            float angle = a + .32f + .055f * j;
            float rr = 1.4f + 4.45f * sq(1 - 2 / 36.f);
            V3 last = spoke(angle, rr) + up(3.84f);
            for (int k = 3; k <= 36; k++) {
                float y = 3 + k * .41f;
                V3 q = spoke(angle, 1.81f + 4.45f * sq(1 - k / 36.f)) + up(y);
                pen(METAL, steel * (.76f + .49f * g.f()));
                if (j == 2 && k % 8 < 6)
                    glow(mint * 1.3f);
                rcone(last, q, .058f, .058f);
                last = q;
            }
        }
        pen(METAL, steel);
        beam(tip - up(1), tip + up(1), .37f, .37f);
        for (int j = 0; j < 4; j++) {
            V3 u = tip + up(.1f + .22f * j);
            pen(METAL, steel * .58f);
            boxY(u, v3(.42f, .068f, .42f), a);
            glow(mint * 1.22f);
            boxY(u + up(.082f), v3(.39f, .022f, .395f), a);
        }
        for (int j = 0; j < 4; j++) {
            V3 p = tip + ortho * ((j - 1.5f) * .19f);
            float high = g.f() * 3 + .9f;
            pen(METAL, steel * .7f);
            cyl(p, p + up(high), .053f);
            glow(emerald * 5);
            cyl(p + up(high), p + up(high + .44f), .038f);
            sph(p + up(high + .44f), .077f);
        }
        for (int j = 0; j < 7; j++) {
            float y = j * .15f;
            V3 p = point(r + 1 + y * 1.7f, 1.64f - y, j * .13f);
            for (int k = 1; k <= 22; k++) {
                float v = k / 22.f;
                V3 q = point(2 + (r - 1 + y * 1.7f) * sq(1 - v), 1.64f - y + v * v * (h * .82f - 2), j * .13f);
                pen(METAL, steel * .56f);
                if (j == 0 || j == 3)
                    glow(emerald * (.4f + .67f * g.f()));
                rcone(p, q, .055f, .055f);
                p = q;
            }
        }
    }
    glow(mint * 2.2f);
    for (int k = 0; k < 13; k++)
        band(up(2.55f), 9.8f, .047f, k * tau / 13, .063f);
    for (int k = 0; k < 21; k++)
        band(up(5.95f), 6.7f, .039f, k * tau / 21, .039f);
    band(up(18.7f), 4.6f, .031f);
    for (int k = 0; k < 5; k++)
        band(up(18.92f), 4.67f, .062f, k * tau / 5, .15f);
}
static void receiver(V3 p, float h, V3 hue, int seed) {
    Rng g{uint32_t(seed)};
    pen(METAL, steel * .56f);
    cyl(p, p + up(h * .64f), h * .042f);
    for (int j = 0; j < 8; j++) {
        V3 s = spoke(j * tau / 8, h * .065f);
        float y = h * (.38f + .48f * g.f());
        pen(CITY, steel * .51f);
        penEmis = hue * .5f;
        beam(p + s * 2, p + s + up(y), h * .022f, h * .023f);
        glow(hue * 3.4f);
        rcone(p + s + up(y), p + s + up(y + .22f), .04f, .024f);
    }
    glow(hue * 4);
    cyl(p + up(h * .57f), p + up(h), .054f);
    sph(p + up(h), .15f);
    band(p + up(h * .64f), h * .14f, .031f);
    flare(p + up(h), hue, .042f * h, 1.46f);
}
static void settlement(float x, float z, float r, float height, int count, V3 hue, int seed) {
    Rng g{uint32_t(seed)};
    float a = tau * g.f();
    for (int i = 0; i < count; i++) {
        float phi = tau * g.f(), d = sqrtf(g.f());
        float rr = d * r * (.91f + .26f * sinf(phi * 3 + seed) + .14f * sinf(phi * 7));
        float xx = x + cosf(phi) * rr, zz = z + sinf(phi) * rr * .61f;
        V3 o = coast(xx, zz);
        float k = fbm2(xx * .36f, zz * .36f, 4);
        float h = height * (.038f + 1.33f * sq(1 - d)) * (.39f + 1.03f * k) * (.58f + .67f * g.f());
        float w = r * (.006f + .029f * g.f()) * (count > 700 ? 1 : 1.8f);
        if (g.f() < .69f || k < .32f) {
            pen(FACET, steel * (.18f + .53f * g.f()));
            Prim &p =
                prims[boxY(o + up((h - 1) * .5f), v3(w * 1.6f, (h + 1) * .5f, w * 2.12f), a + g.f() * .54f)];
            p.cut = 1;
            p.cutA = 1.7f * (g.f() - .5f);
            p.cutB = 1.7f * (g.f() - .5f);
        } else {
            float l = w * (.65f + 1.45f * g.f());
            h *= 1.08f;
            pen(CITY, steel * (.16f + .54f * g.f()));
            V3 accent = mix(hue, BRIGHT_BLUE, .43f * g.f());
            penEmis = accent * (.28f + g.f() * .98f);
            boxY(o + up((h - 1) * .5f), v3(w, (h + 1) * .5f, l), a);
            if (g.f() < .46f) {
                glow(accent * (.52f + g.f() * 2.1f));
                boxY(o + up(h), v3(.89f * w, .018f, .12f * l), a);
                pen(METAL, steel * .62f);
                boxY(o + up(h + .07f), v3(w * .6f, .05f, l * .63f), a);
                if (g.f() < .21f) {
                    float y = g.f() * .31f * height;
                    cyl(o + up(h), o + up(h + y), .033f);
                    glow(accent * 2.56f);
                    sph(o + up(h + y), .07f);
                }
            }
        }
    }
}
#include "ping_ports.h"
static void archipelago() {
    int i = 0;
    for (auto &w : pulses) {
        float h = i == 1 ? 10 : i == 2 ? 8 : i == 3 ? 6 : i == 4 ? 4 : 9;
        float r = i == 0 ? 14 : i == 1 ? 12 : i == 2 ? 11 : i == 4 ? 6 : 9;
        V3 o = coast(w.x, w.z);
        settlement(w.x, w.z, r, i == 0 ? 4 : .435f * h, 1750, w.hue, 120 + i);
        if (!i)
            transmitter();
        else
            receiver(o, h, w.hue, 270 + i);
        i++;
    }
    Rng g{351};
    for (i = 0; i < 173; i++) {
        float z = 73 + sq(g.f()) * 280;
        float x = (g.f() - .5f) * (z + 205) * 1.26f;
        float r = 2 + g.f() * 12;
        if (sqrlen(x, z) < 84)
            continue;
        settlement(x, z, r, r * (.06f + .17f * g.f()), 170, mix(dusk, aqua, g.f()) * .98f, 234 + i);
    }
    settlement(-29, -76, 19, 8, 3700, aqua, 925);
    settlement(61, -78, 22, 12, 5300, dusk * 1.91f, 325);
    settlement(98, 65, 22, 5, 2100, aqua, 263);
    settlement(-98, 44, 14, 5, 1600, aqua, 854);
    port(53, -76, 1.05f, .48f, mix(dusk, aqua, .42f), 861);
    port(-30, -74, .94f, -.69f, aqua, 490);
}
