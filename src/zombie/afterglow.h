// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace valley {
// Bent sedges on the banks. Clusters of lit seeds catch in the blades.
void scrub() {
    Rng rng{39467};
    auto r = [&]() { return rng.f(); };
    for (int i = 0; i < 9760; i++) {
        float z = 55 + 166 * sq(r()), u = r() * 1010 - 25;
        V3 p = screen(u, 255, z);
        p.y = terrain(p.x, z);
        float k = fbm2(.233 * p.x, z * .127, 3);
        if (p.y < 0 || p.y < 32 - 285 * z / F || k < .33)
            continue;
        float size = .21 + 2.15f * sq(r()) * k;
        if (r() > .76) {
            pen(STONE, deep * .34);
            float w = size * (.4 + 1.6f * r());
            ell(p, v3(w, .31 * w, .59 * w), r() * PI);
            continue;
        }
        V3 hue = mix(deep, pitch, r());
        for (int l = 0; l < 12; l++) {
            V3 b = p + v3((r() - .5) * 1.26, -.25, (r() - .5) * 1.26);
            float h = (.27 + r() * size * 1.46);
            float lean = (r() - .38f) * 1.19;
            V3 tip = b + v3(lean * h, h, (r() - .5) * .4);
            pen(GRASS, hue * (.32 + .78 * r()));
            penEmis = blue * (.002 + .029 * sq(r()));
            V3 q = mix(b, tip, .54) - X * (.19 * lean * h) + UP * (.064 * h);
            V3 w = X * (.014 + .036 * r());
            tri(b + w, q + w * .76, b - w);
            tri(b - w, q + w * .76, q - w * .76);
            tri(q + w * .76, tip, q - w * .76);
        }
        if (k > .54f && r() > .62) {
            V3 tint = r() > .24 ? mix(blue, lilac, r()) : rose;
            int seeds = 2 + int(r() * 5);
            for (int l = 0; l < seeds; l++) {
                float lean = r() - .31, h = (.49 + r()) * size * 2.35;
                V3 b = p - UP * .2f, tip = p + v3(lean * h, h, (r() - .5) * .68);
                V3 q = mix(p, tip, .57) - X * (lean * h * .249) + UP * .13;
                pen(GRASS, pitch);
                penEmis = tint * .04f;
                rcone(b, q, .034, .021);
                rcone(q, tip, .021, .014);
                V3 stem = norm(tip - q);
                float sz = .036f + .065f * r();
                pen(M_GLOW, {});
                penEmis = tint * (.18 + 1.47 * sq(r()));
                rcone(tip, tip + stem * (1.58 * sz), sz * .67, sz);
                sph(tip - stem * (2.2 * sz), sz * .56f);
            }
        }
    }
}
// The rising lights start out the same shape and colour as cursors.
// Higher in the plume there is more crosswind, and just the hot cores remain.
void ascent() {
    using namespace night;
    scale = 4;
    plate.w = 960 * scale;
    plate.h = 380 * scale;
    plate.p.resize(plate.w * plate.h);
    Rng rand{98741};
    auto r = [&]() { return rand.f(); };
    for (int i = 0; i < 85; i++) {
        float start = 739 + r() * 155;
        float phase = 2 * PI * r();
        float bend = dust(rand), drift = dust(rand);
        float h = 202 + 153 * r();
        float bottom = 322 + 22 * r();
        float glow = .126f + sq(r()) * 1.13f;
        auto wake = [&](float t) {
            float d = h * t;
            float x = 759 + drift * (34 + 31 * t) + 44 * sinf(.021 * d - 1.11f + bend * .43f) + .35 * d;
            return pt(mixf(start, x, sm(0, 89, d)) + 10 * sinf(phase + 9 * t), bottom - d);
        };
        auto tint = [&](float t) {
            return mix(ice, mix(rose, honey, sm(.3f, .92f, t)), sm(.19, .45, t)) * sm(1, .51f, t) *
                   sm(0, .18f, t);
        };
        V3 a = wake(0);
        for (int j = 1; j <= 168; j++) {
            float t = j / 168.f;
            V3 b = wake(t), col = tint(t) * glow;
            silk(a, b, .12, col * .35);
            if (!(i % 5))
                silk(a, b, 1.7, col * .036);
            a = b;
        }
        for (int j = 0; j < 39; j++) {
            float t = r(), sz = .14 + 1.45f * powf(r(), 17);
            V3 p = wake(t) + pt(dust(rand) * 8, dust(rand) * 4);
            V3 c = tint(t) * ((.56 + 5 * sq(r())) * glow);
            if (sz > .98f) {
                dab(p, sz, sz, c);
                gem(p, sz * .53, c * 2, 1.32);
                silk(p, p + wake(t - .03) - wake(t), .36, c * .42);
            } else
                gem(p, sz, c, sz > .62);
        }
    }
}
} // namespace valley
