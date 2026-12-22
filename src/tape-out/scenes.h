// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// The six views, from the finished wiring down to one switch and out to the gold wires at the edge.
#pragma once
static const V BLUE = vivid(stock::BLUE, 1.15f), CYAN = vivid(stock::CYAN, 1.35f), AMBER = vivid(stock::ORANGE, 1.9f), RED = vivid(stock::RED, 1.25f), VIOLET = vivid(stock::MAGENTA, 3.2f), PALE = vivid(stock::FOREGROUND, 1);
static const V COPPER = mix(vivid(stock::ORANGE, 1.55f), {1, .52f, .30f}, .45f), GOLD = mix(vivid(stock::YELLOW, 1.8f), {1, .70f, .30f}, .5f);
static Mat metal(V c, float rough, float k = .9f) { Mat m; m.col = c * k; m.rough = rough; return m; }
static Mat dull(V c, float rough = .35f) { Mat m; m.col = c; m.metal = 0; m.rough = rough; return m; }
static Mat lit(V c, float power) { Mat m; m.col = {.02f, .02f, .02f}; m.metal = 0; m.glow = c * power; return m; }
static Mat pulse(V c, float power, int axis, float from, float to, float tail = 5.5f) { Mat m = metal(COPPER, .3f, .5f); m.glow = c * power; m.axis = axis; m.from = from; m.to = to; m.tail = tail; return m; }
static V tint(float h) { return h < .42f ? CYAN : h < .66f ? AMBER : h < .90f ? VIOLET : BLUE; }
static const V SILICON{.016f, .020f, .032f};
static void studio(Look& k, float warm = 1, float cool = 1) {
    k.low = stock::BACKGROUND * .5f; k.high = mix(stock::BACKGROUND, BLUE, .10f) * .30f;
    k.lamps = {{{-.55f, .62f, .75f}, {0, 1, 0}, .60f, .24f, V{1, .87f, .74f} * (4.2f * warm)}, {{.9f, .55f, .35f}, {0, 1, 0}, .25f, .55f, mix(BLUE, {1, 1, 1}, .12f) * (3.4f * cool)}, {{0, 1, -.25f}, {0, 0, 1}, .75f, .4f, mix(BLUE, {1, 1, 1}, .35f) * (.8f * cool)}, {{-.2f, .5f, -1}, {0, 1, 0}, .5f, .16f, V{1, .8f, .62f} * (1.3f * warm)}};
    k.fog = mix(stock::BACKGROUND, BLUE, .07f) * .55f;
}

// 1: layers of wire, each at right angles to the next, cut back like a staircase.
static void tapeout(World& w, Look& k) {
    struct L { float y, h, pitch, wide; }; const L l[6] = {{0, .16f, .9f, .24f}, {.85f, .18f, 1.05f, .28f}, {1.9f, .24f, 1.4f, .38f}, {3.2f, .32f, 2.f, .55f}, {5.f, .46f, 3.1f, .9f}, {7.7f, .75f, 5.2f, 1.6f}};
    w.box({10, -.75f, 40}, {90, .2f, 80}, dull(SILICON, .25f), .01f);
    for (int n = 0; n < 6; n++) {
        const L& q = l[n]; bool ax = n & 1; float umin = ax ? -34 : -14, umax = ax ? 58 : 80, vmin = ax ? -14 : -34, vmax = ax ? 80 : 58;
        for (int j = int(umin / q.pitch); j < int(umax / q.pitch); j++) {
            float u = (j + .5f) * q.pitch; if (h1(j, n, 7) < .10f) continue;
            float seg = q.pitch * (7 + 9 * h1(j, n, 1)), off = h1(j, n, 2) * seg;
            for (int g = int(vmin / seg) - 1; g <= int(vmax / seg) + 1; g++) {
                if (h1(j, n * 131 + 7, g) < .16f) continue;
                float a = g * seg - off + q.pitch * .22f, b = (g + 1) * seg - off - q.pitch * .22f; float x = ax ? u : (a + b) * .5f, cut = n * 3.1f - 1.5f + .10f * x * n;
                if (ax) a = std::max(a, cut); else if (u - q.wide * .5f < cut) continue;
                if (b - a < q.pitch * .6f) continue;
                float mid = (a + b) * .5f, half = (b - a) * .5f, hv = h1(j * 7, n, g * 3); V c = ax ? V{u, q.y, mid} : V{mid, q.y, u}, s = ax ? V{q.wide * .5f, q.h, half} : V{half, q.h, q.wide * .5f};
                bool on = hv < (n < 4 ? .17f : .10f), flip = h1(j, 3, n * 17 + g) < .5f; float bev = .035f * (1 + n * .5f);
                if (on) w.box(c, s, pulse(tint(h1(j, g, n + 60)), 14 / (1 + n * .4f), ax ? 2 : 0, flip ? b : a, flip ? a : b, 4.2f), bev);
                else w.box(c, s, metal(COPPER, .24f + .10f * h1(j, g, n)), bev);
                if (n) for (float v = a + q.pitch * .6f; v < b - q.pitch * .5f; v += q.pitch * 1.7f) if (h1(int(v * 31), j, n + 9) < .42f) { float lo = l[n - 1].y, hh = (q.y - lo) * .5f; w.box(ax ? V{u, lo + hh, v} : V{v, lo + hh, u}, {q.wide * .30f, hh, q.wide * .30f}, metal(stock::FOREGROUND, .3f, .75f), .02f); }
            }
        }
    }
    studio(k); k.eye = {-3.5f, 11.2f, -9.5f}; k.at = {1.8f, 1.6f, 7.2f}; k.zoom = 1.15f; k.roll = .05f; k.focus = 17; k.lens = .06f; k.reach = 48; k.expo = 1.75f; k.bloom = .24f;
}
// 2: standing between the posts that carry signals from floor to floor.
static void via(World& w, Look& k) {
    w.box({0, -.4f, 60}, {90, .4f, 90}, dull(SILICON, .16f), .01f);
    for (int j = -2; j < 26; j++) for (int i = -16; i < 17; i++) {
        float x = i * 4.6f + (j & 1 ? 2.3f : 0) + (h1(i, j) - .5f) * .7f, z = j * 4.4f + (h1(i, j, 1) - .5f) * .7f;
        if ((std::fabs(x - .06f * z) < 2.6f && z < 60) || z < 3) continue;                       // the way through
        bool on = h1(i, j, 2) < .26f; V c = tint(h1(i, j, 3)); int floors = 3 + int(h1(i, j, 4) * 5); float y = 0, r = .62f;
        for (int f = 0; f < floors; f++) {
            float hh = 1.25f + .55f * f, rr = r * (1 + .13f * f); w.post({x, y + .14f, z}, .14f, rr * 1.75f, metal(COPPER, .20f), .05f); w.post({x, y + .28f + hh, z}, hh, rr, on && f < floors - 1 ? pulse(c, 5.5f, 1, y + hh * 2.2f, y, 2.6f) : metal(f & 1 ? COPPER : stock::FOREGROUND, .22f, .8f), .04f);
            if (on) w.post({x, y + .31f, z}, .035f, rr * 1.80f, lit(c, 9), .01f);
            y += .28f + hh * 2;
            if (h1(i, j, 10 + f) < .55f && z > 11) { float L = 2.4f + 4 * h1(i, j, 20 + f); bool ax = f & 1; float s = h1(i, j, 30 + f) < .5f ? -1 : 1; V q{x + (ax ? 0 : s * L), y + .16f, z + (ax ? s * L : 0)}; w.box(q, ax ? V{rr * .72f, .16f, L} : V{L, .16f, rr * .72f}, h1(i, j, 40 + f) < .30f ? pulse(c, 9, ax ? 2 : 0, (ax ? z : x) + s * L * 2, ax ? z : x, 3) : metal(COPPER, .22f), .05f); }
        }
    }
    for (int i = 0; i < 26; i++) { bool on = i % 3 == 1; w.box({.06f * (i * 3.f), .03f, i * 3.f}, {.10f, .03f, 1.2f}, on ? pulse(CYAN, 12, 2, i * 3.f + 1.2f, i * 3.f - 1.2f, 2) : metal(COPPER, .2f), .02f); }
    studio(k, .9f, 1); k.eye = {-.6f, 2.1f, -6.f}; k.at = {1.7f, 6.4f, 16}; k.zoom = .74f; k.focus = 15; k.lens = .05f; k.reach = 44; k.power = 1.4f; k.fog = mix(stock::BACKGROUND, BLUE, .20f) * .55f; k.expo = 1.9f; k.bloom = .26f;
}
// 3: one switch. Thin fins of silicon run through the arms of a gate; where the gate is on, the fin lets the current pass.
static void transistor(World& w, Look& k) {
    w.box({0, -1.f, 0}, {80, 1, 80}, dull(SILICON * 1.2f, .14f), .01f);
    Mat fin = metal(mix(BLUE, {.65f, .75f, .95f}, .55f), .14f, .62f), gate = metal(V{.60f, .62f, .70f}, .22f, .8f);
    for (int i = -8; i <= 9; i++) {
        float x = i * 2.1f; bool on = i == 0;
        if (on) for (int s : {-1, 1}) w.box({x, 1.05f, s * 21.1f}, {.24f, 1.05f, 20.f}, pulse(CYAN, 11, 2, s < 0 ? -1.1f : 30.f, s < 0 ? -26.f : 1.1f, s < 0 ? 1.6f : 1.2f), .06f); else w.box({x, 1.05f, 0}, {.24f, 1.05f, 42}, fin, .06f);
        for (int g = 0; g < 4; g++) { float z = g * 7.6f; bool open = on && g == 0; w.box({x, 1.12f, z}, {.33f, 1.14f, 1.12f}, open ? lit(AMBER, 10) : metal(AMBER, .22f, .8f), .05f); }
    }
    for (int g = 0; g < 4; g++) {
        float z = g * 7.6f;                                              // the gate wraps each fin on three sides
        for (int i = -8; i <= 8; i++) w.box({i * 2.1f + 1.05f, 1.35f, z}, {.70f, 1.35f, .92f}, gate, .10f);
        w.box({.9f, 3.0f, z}, {18.2f, .34f, .92f}, gate, .12f);
        w.box({.9f, 3.42f, z}, {17.9f, .07f, .74f}, g == 0 ? pulse(AMBER, 7, 0, .5f, 19.f, 2.4f) : metal(COPPER, .2f), .03f);
        for (int i = -3; i <= 3; i++) { bool own = g == 0 && i == 2; float x = i * 5.6f + 1.05f; if (!own && h1(i, g, 8) < .35f) continue; w.post({x, 5.6f, z}, 2.15f, .46f, own ? pulse(AMBER, 9, 1, 3.5f, 9.f, 2) : metal(stock::FOREGROUND, .2f, .8f), .05f); w.post({x, 3.62f, z}, .14f, .72f, metal(COPPER, .2f), .04f); }
    }
    for (int i = -8; i <= 9; i++) for (int g = 0; g < 4; g++) if (h1(i, g, 21) < .30f && i != 0) { float x = i * 2.1f, z = g * 7.6f + 3.8f; w.box({x, 2.25f, z}, {.55f, .16f, .75f}, metal(COPPER, .2f), .05f); w.box({x, 4.2f, z}, {.32f, 1.8f, .40f}, metal(COPPER, .2f), .06f); }
    studio(k, 1, 1.1f); k.lamps.push_back({{-.3f, .75f, -.75f}, {0, 1, 0}, .5f, .22f, mix(BLUE, {1, 1, 1}, .3f) * 1.6f}); k.eye = {-8.8f, 8.2f, -13.2f}; k.at = {1.2f, 1.7f, 2.6f}; k.zoom = 1.32f; k.focus = 16.4f; k.lens = .085f; k.reach = 50; k.expo = 1.5f; k.bloom = .22f; k.roll = -.04f;
}
// 4: memory as a stack of floors, cut into stairs so that a wire can land on every one.
static void memory(World& w, Look& k) {
    const int N = 34; const float dy = .40f, run = 1.05f; w.box({0, -.5f, 40}, {90, .5f, 90}, dull(SILICON, .2f), .01f);
    for (int i = 0; i < N; i++) { float x0 = i * run - 16, y = .2f + i * dy; for (int b = 0; b < 5; b++) { float z = 6.4f + b * 13.4f; w.box({(x0 + 60) * .5f, y, z}, {(60 - x0) * .5f, .13f, 6.f}, metal(i & 1 ? COPPER : mix(COPPER, stock::FOREGROUND, .35f), .22f), .04f); w.box({(x0 + 60) * .5f + .06f, y + .2f, z}, {(60 - x0) * .5f, .07f, 5.95f}, dull(SILICON * 1.6f, .15f), .01f);
            for (int s = 0; s < 4; s++) { float pz = z - 4.5f + s * 3.f, hh; bool on = h1(i, b, s + 5) < .13f; hh = on ? (N * dy + 4.f - y) * .5f : .75f + .5f * h1(i, b, s + 90); V c = tint(h1(i, b, s + 50)); w.post({x0 + run * .5f, y + .13f + hh, pz}, hh, .13f, on ? pulse(c, 8, 1, y, y + hh * 2, 1.7f) : metal(stock::FOREGROUND, .2f, .8f), .02f); w.post({x0 + run * .5f, y + .15f, pz}, .03f, .24f, on ? lit(c, 9) : metal(GOLD, .2f), .01f); } } }
    float x1 = N * run - 16;
    for (int b = 0; b < 5; b++) for (int i = 0; i < 30; i++) for (int j = 0; j < 11; j++) { float x = x1 + .8f + i * 1.0f, z = 6.4f + b * 13.4f - 5.2f + j * 1.04f + (i & 1 ? .26f : -.26f); bool on = ((i * 7 + j * 3 + int(h1(i / 3, j / 2, b) * 9)) % 9) < 3; w.post({x, N * dy + .35f, z}, .30f, .30f, metal(GOLD, .2f), .04f); w.post({x, N * dy + .67f, z}, .025f, .19f, on ? lit(h1(i / 4, j / 3, b + 9) < .7f ? CYAN : AMBER, 8) : metal(SILICON * 3, .2f), .01f); }
    studio(k); k.lamps.push_back({{-1, .55f, -.35f}, {0, 1, 0}, .7f, .3f, V{1, .85f, .7f} * 2.2f}); k.lamps.push_back({{-.1f, .35f, -1}, {0, 1, 0}, .8f, .25f, mix(BLUE, {1, 1, 1}, .25f) * 1.5f}); k.eye = {-31.f, 17.f, -13.f}; k.at = {-1.f, 6.2f, 12.f}; k.zoom = 1.28f; k.focus = 33; k.lens = .09f; k.reach = 66; k.expo = 1.7f; k.bloom = .22f;
}
// 5: the clock. One beat enters in the middle and reaches every corner at the same moment.
static void clocktree(World& w, Look& k) {
    w.box({0, -.5f, 0}, {90, .5f, 90}, dull(SILICON, .2f), .01f);
    for (int j = -46; j < 46; j++) for (int i = -46; i < 46; i++) { float h = .05f + .32f * std::pow(h1(i / 2, j / 2, 1), 2.f) + .10f * h1(i, j, 2); bool on = h1(i, j, 3) < .030f; w.box({i * .82f + .41f, h * .5f, j * .82f + .41f}, {.34f, h * .5f + .02f, .34f}, on ? lit(tint(h1(i, j, 4)), .8f) : metal(mix(COPPER * .45f, stock::BLUE * .30f, h1(i / 5, j / 5, 6)), .25f + .15f * h1(i, j, 5), .8f), .05f); }
    std::function<void(float, float, float, int)> tree = [&](float x, float z, float s, int d) {
        float wd = .11f + .30f * std::pow(.72f, d), y = 2.6f - d * .30f, p = 3.6f * std::pow(.66f, d); V c = mix(PALE, d < 2 ? AMBER : d < 4 ? CYAN : BLUE, d == 0 ? .55f : .92f);
        for (int a : {-1, 1}) { w.box({x + a * s * .5f, y, z}, {s * .5f, wd * .55f, wd}, pulse(c, p, 0, x + a * s, x, 1.1f), .04f);
            for (int b : {-1, 1}) { w.box({x + a * s, y, z + b * s * .5f}, {wd, wd * .55f, s * .5f}, pulse(c, p * .8f, 2, z + b * s, z, 1.1f), .04f);
                if (d < 4) { w.post({x + a * s, y - .15f, z + b * s}, .2f, wd * 1.5f, metal(GOLD, .15f), .03f); tree(x + a * s, z + b * s, s * .5f, d + 1); } else w.ball({x + a * s, y, z + b * s}, .15f, lit(PALE, 1.6f)); } } };
    tree(0, 0, 16, 0); w.post({0, 3.4f, 0}, 1.3f, .75f, metal(GOLD, .14f), .08f); w.post({0, 4.75f, 0}, .06f, .60f, lit(PALE, 7), .02f); for (int i = 1; i < 4; i++) w.post({0, 2.4f + i * .55f, 0}, .06f, .98f, lit(AMBER, 5), .02f);
    studio(k, .55f, .8f); k.eye = {-9.f, 25.f, -30.f}; k.at = {-.2f, .3f, -1.0f}; k.zoom = 1.28f; k.roll = .10f; k.focus = 40; k.lens = .16f; k.reach = 92; k.expo = 1.5f; k.bloom = .26f;
}
// 6: the edge, where threads of gold carry everything out into the world.
static void bond(World& w, Look& k) {
    w.box({0, -4.5f, 40}, {120, .5f, 120}, dull(SILICON * .8f, .13f), .01f); w.box({19, -2.f, 40}, {19, 2, 80}, metal(V{.10f, .12f, .17f}, .18f), .10f);
    for (int j = -30; j < 150; j++) for (int i = 0; i < 26; i++) { float x = 6.5f + i * 1.15f, z = j * .8f; float q = h1(i / 3, j / 4, 9); if (h1(i, j, 1) < .25f) continue; bool on = h1(i, j, 2) < .10f; float h = .05f + .22f * q; w.box({x, h * .5f, z}, {.5f, h * .5f + .01f, .30f}, on ? lit(tint(h1(i, j, 3)), 3.2f) : metal(mix(COPPER, stock::BLUE, q * .6f), .22f, .55f), .03f); }
    for (int j = -3; j < 42; j++) {
        float z = j * 2.3f; V a{2.6f, .1f, z}, b{-13.f - 2.2f * (j & 1), -3.9f, z * 1.16f - 1.5f}; bool on = h1(j, 4) < .30f; V c = tint(h1(j, 5)); w.box({2.6f, .04f, z}, {1.05f, .05f, .82f}, metal(GOLD, .16f), .03f); w.ball({2.6f, .36f, z}, .50f, metal(GOLD, .10f));
        w.box({b.x - 5.f, -3.88f, b.z}, {5.8f, .14f, .74f}, metal(GOLD, .20f), .06f); if (on) w.box({b.x - 5.f, -3.72f, b.z}, {5.2f, .02f, .12f}, pulse(c, 12, 0, b.x - 10.f, b.x, 1.8f), .01f);
        V p = a + V{0, .5f, 0}; const int N = 40; float hgt = 5.4f + .9f * h1(j, 6);
        for (int i = 1; i <= N; i++) { float t = float(i) / N, u = std::pow(t, .82f); V q{mixf(a.x, b.x, u), mixf(a.y + .5f, b.y + .12f, std::pow(t, 1.35f)) + hgt * std::pow(std::sin(3.14159f * std::pow(t, .60f)), .85f), mixf(a.z, b.z, u)}; w.rod(p, q, .125f, metal(GOLD, .12f, .97f)); p = q; }
    }
    studio(k, 1.15f, 1.1f); k.eye = {-7.4f, 6.4f, -20.f}; k.at = {-2.4f, .7f, 5.5f}; k.zoom = 1.30f; k.focus = 20; k.lens = .10f; k.reach = 62; k.expo = 1.45f; k.bloom = .20f; k.roll = -.03f;
}
static void compose(int n, World& w, Look& k) { void (*f[6])(World&, Look&) = {tapeout, via, transistor, memory, clocktree, bond}; f[std::clamp(n, 1, 6) - 1](w, k); }
