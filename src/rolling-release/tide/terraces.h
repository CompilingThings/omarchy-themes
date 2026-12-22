// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace roads {
// Low, staggered roofs between the tall copper spires. Each storey
// steps back to make space for a ring of rooftop trees.
static void terrace(Rng &g, float x, float z, float h, float w, int levels) {
    V3 origin = quay(x, 0, z);
    float step = .38f * h / levels;
    float yaw = .17f;
    for (int i = 0; i < levels; i++) {
        float y = h - step * (levels - 1 - i);
        float radius = w * (1 - .69f * i / levels);
        V3 p = origin + rise(i == 0 ? 0 : y - step);
        block(g, p, radius, radius * .8f, i == 0 ? y : step, yaw);
        pen(IRON, slate);
        boxY(origin + rise(y + .47f), v3(radius * 1.25f, .72f, radius), yaw);
        shine(i % 2 ? gilt * 1.82f : mint * 1.2f);
        boxY(origin + rise(y + .75f), v3(radius * 1.26f, .14f, radius * 1.01f), yaw);
        for (int j = 0; j < 40; j++) {
            float a = 2 * PI * j / 40, r = radius / fmaxf(fabsf(cosf(a)), fabsf(sinf(a)));
            V3 q = origin + polar(yaw, r * cosf(a)) + polar(yaw + PI * .5f, r * .81f * sinf(a)) +
                   rise(y + 1.09f);
            if (!(j % 7))
                post(q, 3, .48f, amber * 8);
            else {
                float l = 2 + sq(g.f()) * 4;
                pen(IRON, bronze);
                cyl(q, q + rise(l * .79f), .148f);
                pen(ROCK, mix(lime, jade, g.f()) * (.41f + .46f * g.f()));
                rcone(q + rise(l * .52f), q + rise(l), .82f, .24f);
                for (int k = 0; k < 6; k++)
                    sph(q + rise(l * (.36f + .52f * g.f())) + polar(g.f() * 6, .74f * g.f()),
                        .24f + g.f() * .59f);
            }
        }
    }
    chimney(origin + rise(h), 6);
}

static void cable(V3 a, V3 b, float sag) {
    auto arch = [&](float t) { return mix(a, b, t) - rise(4 * sag * t * (1 - t)); };
    for (int i = 0; i < 76; i++) {
        V3 p = arch(i / 76.f), q = arch((i + 1) / 76.f);
        pen(IRON, bronze);
        cyl(p, q, .184f);
        cyl(p + rise(1.4f), q + rise(1.4f), .108f);
        if (!(i % 6))
            light(p, .31f, gilt * 5);
        if (i == 22 || i == 26 || i == 47) {
            cyl(p, p - rise(2), .18f);
            boxY(p - rise(2.08f), {1.65f, .32f, 1.25f}, 0);
            pen(ENAMEL, RED);
            boxY(p - rise(3.93f), {1.53f, .61f, 1.21f}, 0);
            shine(gilt * 1.91f);
            boxY(p - rise(2.92f), {1.47f, .56f, 1.16f}, 0);
            for (int j = -1; j <= 1; j++) {
                pen(IRON, bronze);
                boxY(p - rise(2.9f) + v3(1.38f * j, 0, 0), {.1f, .68f, 1.19f}, 0);
            }
        }
    }
}
} // namespace roads
