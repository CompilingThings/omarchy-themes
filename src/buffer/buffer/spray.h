// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Droplets over the lip and through the vapour at the foot of each chute.
namespace spray {
struct Drop {
    float x, y, r, ry, f;
};
static constexpr int size = 6;
static std::vector<Drop> bins[540 / size][960 / size];
static void init() {
    Rng r{193785};
    for (int i = 0; i < 4200; i++) {
        bool top = i < 1560;
        float x, y, age = r.f(), f = .55f + 3 * r.f();
        if (top) {
            x = 209 + (r.f() + .5f * r.f() - .75f) * 63;
            y = crest(x) + 3;
            float a = 2.6f + sq(r.f()) * 17;
            x += age * (r.f() - .5f) * a * 2;
            y += 8 * a * age * (age - .69f);
        } else {
            x = 566 + (i % 3 - 1) * 28 + (r.f() - .5f) * 28;
            y = 365 + r.f() * 8;
            x += age * (r.f() - .5f) * 87;
            y += 4 * (4 + sq(r.f()) * 28) * age * (age - 1);
        }
        float rad = .054f + .28f * sq(r.f()), length = rad * (1 + 1.3f * sq(age));
        Drop d{x, y, rad, length, f * (.56f + .77f * age)};
        for (int k = int((x - rad) / size); k <= int((x + rad) / size); k++)
            for (int j = int((y - length) / size); j <= int((y + length) / size); j++)
                bins[j][k].push_back(d);
    }
}
static V3 paint(float x, float y, V3 col) {
    if (y < 196 || y >= 486 || x >= 920) return col;
    for (auto &d : bins[int(y) / size][int(x) / size]) {
        if (fabsf(d.x - x) > d.r) continue;
        float off = sq((d.x - x) / d.r) + sq((d.y - y) / d.ry);
        col += frost * (sm(1, .56f, off) * d.f);
    }
    return col;
}
} // namespace spray
