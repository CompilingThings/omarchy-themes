// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace lift {
static Img farLights;
void collect() {
    using namespace night;
    Rng rnd{6197};
    auto r = [&]() { return rnd.f(); };
    auto scatter = [&]() { return dust(rnd); };
    V3 inlet = film(walker::bulb - UP * 25.7f - cam.pos);
    scale = 4;
    for (int layer : {0, 1}) {
        plate = {960 * scale, 540 * scale, {}};
        plate.p.resize(plate.w * plate.h);
        auto current = [&](const Path &arc, int count, float w, float lum) {
            for (int i = 0; i < count; i++) {
                float radius = w * (.1 + .91 * sq(r()));
                float phase = r() * 2 * PI, turn = 6 + 7 * r();
                float bend = scatter() * w;
                float fall = r();
                float light = lum * (.084 + 1.23 * sq(r()));
                float size = .075 + .17 * sq(r());
                auto path = [&](float t) {
                    float a = phase + turn * t;
                    float k = sm(1.018, .62, t);
                    float d = (1 - .56 * t) * radius;
                    return arc(t) + pt(d * cosf(a) + bend * .43f, d * sinf(a) + bend * .28f) * k;
                };
                auto tint = [&](float t) {
                    float u = t + .17 * (fall - .5f);
                    return mix(mix(blue, ice, fall), mix(rose, honey, sm(.73, .98, t)), sm(.37, .83, u));
                };
                V3 a = path(0);
                for (int j = 1; j <= 334; j++) {
                    float t = j / 334.f;
                    V3 q = path(t), c = tint(t) * (light * (.13 + 1.09 * sq(t)));
                    silk(a, q, size, c);
                    if (i % 4 == 0)
                        silk(a, q, 1.43f, c * .086f);
                    a = q;
                }
                for (int j = 0; j < 21; j++) {
                    float t = r();
                    float sz = (.18f + 2.77f * powf(r(), 10)) * (layer ? .98f : .64f);
                    float loose = sm(1, .72, t) * (j % 4 == 0 ? 21.f : 6.f);
                    V3 p = path(t) + pt(scatter(), scatter()) * loose;
                    V3 col = tint(t) * (light * (.47 + 6.7 * sq(r()))) * (1 - .61f*sm(.67f,.94f,t));
                    gem(p, sz, col, sz > 1.31f ? .9f : 0.f);
                    if (sz > .66f) {
                        V3 u = norm(path(t - .001f) - path(t + .001f));
                        silk(p, p + u * (sz * 2.3f), sz * .69f, col * 1.72f);
                        silk(p, p + u * (sz * 7.9f), sz * .41f, col * .26f);
                    }
                }
            }
        };
        if (!layer) {
            current({pt(996, 493), pt(844, 368), pt(696, 363), pt(476, 458), pt(301, 460), inlet + pt(-7, 74),
                     inlet + pt(-21, 31), inlet},
                    58, 59, .95f);
            farLights = std::move(plate);
        } else {
            current({pt(674, 619), pt(519, 503), pt(351, 382), inlet + pt(80, 134), inlet + pt(-17, 82),
                     inlet + pt(-20, 36), inlet},
                    42, 49, 1.06f);
            current({pt(-30, 468), pt(74, 450), inlet + pt(13, 79), inlet + pt(-9, 36), inlet}, 19, 41, .7f);
            gem(inlet, 8, honey * 3.8, 1.5);
            dab(inlet, 49, 43, rose * .31f);
        }
    }
}
} // namespace lift
