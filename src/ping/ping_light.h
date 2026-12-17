// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Broken arcs and bright packet trails in the skin of the advancing wave.
static void spray() {
    Rng g{89302};
    for (auto &w : pulses) {
        bool hero = w.scale == 1;
        if (w.z > 125 || fabsf(w.x) > 90)
            continue;
        V3 c = {w.x, 0, w.z};
        for (int k = 0; k < (hero ? 550 : 125); k++) {
            float a = g.f() * tau;
            float burst = hero ? .36f + 1.3f * sq(g.f()) : .34f + .8f * g.f();
            int count = hero ? 59 * burst : 19;
            for (int i = 0; i < count; i++) {
                float theta = a + (g.f() - g.f()) * 2.8f / w.r;
                float rr = w.r + w.scale * (g.f() - g.f()) * 1.82f;
                float lift = (.12f + 3.15f * sq(g.f()) * g.f()) * burst * w.scale;
                V3 p = c + spoke(theta, rr);
                p.y = wave(p.x, p.z) + sea(p.x, p.z) + lift;
                p += spoke(theta, lift * .35f);
                float r = (.012f + .037f * sq(g.f())) * (hero ? 1 : .89f);
                glow(mix(w.hue, BRIGHT_CYAN, g.f() * .65f) * (.9f + 8.3f * g.f()));
                if (g.f() < .11f)
                    rcone(p, p + up(r * (1 + 8 * g.f())), r, .004f);
                else
                    sph(p, r);
            }
        }
        for (int k = 0; k < (hero ? 144 : 26); k++) {
            float a = g.f() * tau;
            float r = w.r + w.scale * (g.f() * 3 - 1.45f);
            float h = (hero ? 2.9f : 2.55f) + g.f() * .87f;
            float d = (.4f + sq(g.f()) * 18) / w.r;
            float thickness = (hero ? .014f : .009f) + .021f * g.f();
            float intensity = .6f + 4.8f * g.f();
            int N = 4 + int(d * w.r * 1.8f);
            V3 last{};
            for (int i = 0; i <= N; i++) {
                float u = (float)i / N;
                V3 p = c + spoke(a + d * u, r);
                p.y = sea(p.x, p.z) + h * w.scale;
                if (i) {
                    glow(w.hue * (intensity * u * w.gain));
                    rcone(last, p, thickness, thickness);
                }
                last = p;
            }
        }
    }
}

// The brilliant breaks in the wave pull filaments clear of the surface.
static void filaments() {
    Rng g{910};
    for (int i = 0; i < 70; i++) {
        float a = g.f() * tau;
        float f = .36f + sq(g.f()) * 2.5f;
        int N = int(3 + f * 6);
        for (int k = 0; k < N; k++) {
            float phi = a + (g.f() - .5f) * .113f;
            float r = 64 + g.f() * 1.6f - 1;
            float d = .43f + 1.17f * g.f();
            float high = f * (.45f + 1.2f * g.f());
            V3 p0 = spoke(phi, r);
            p0.y = sea(p0.x, p0.z) + .71f * wave(p0.x, p0.z);
            V3 p = p0;
            float b = g.f() * .033f;
            float width = .009f + .017f * g.f();
            for (int j = 1; j <= 10; j++) {
                float t = .1f * j;
                glow(mix(emerald, ice, .46f * t) * (1 + 3 * t));
                V3 q = spoke(phi + b * t * t, r + d * t * t) + up(p0.y + high * t);
                rcone(p, q, width, width * .83f);
                p = q;
            }
            glow(ice * (2.6f + g.f() * 4));
            sph(p, .019f + .03f * g.f());
        }
    }
    for (int i = 0; i < 36; i++) {
        float a = tau * g.f();
        float w = g.f() * 1.5f;
        V3 p = spoke(a, 64);
        p.y = sea(p.x, p.z) + wave(p.x, p.z) + w;
        flare(p, mix(emerald, ice, .45f), .065f + .135f * sq(g.f()), .8f + 1.55f * g.f());
    }
}
