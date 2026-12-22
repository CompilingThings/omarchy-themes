// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace night {
// A block of memory in projection. Two softer faces, a hot edge and a
// fading trace that elongates as the packet gains speed.
static void packet(P p, P dir, float w, float h, V3 c, float lean) {
    P across = {-dir.y, dir.x, 0};
    P a = dir * h, b = across * w;
    P side = (dir * .5f + across * lean) * w * .54f;
    int count = std::max(1, int(2 * w * scale));
    for (int i = 0; i < count; i++) {
        float k = 2 * (i + .5f) / count - 1;
        P o = p + b * k;
        silk(o - a, o + a, .18f, c * ((.3f + .6f * sq(k)) * w / count / .175f));
        silk(o + a, o + a + side, .13f, c * .56f);
    }
    for (float i : {1.f, -1.f}) {
        silk(p - a + b * i, p + a + b * i, .13f, c * 1.45f);
        silk(p + a * i - b, p + a * i + b, .14f, c);
        silk(p - a + b * i, p - a + b * i - dir * h * 2.7f, .14f, c * .22f);
    }
    silk(p + a + side + b, p + a + side - b, .14f, c * 1.24f);
    gem(p + a + b, .29f, c * 1.65f);
}

static void stream(Path path, float width, float gain, int n, int seed, V3 color) {
    Rng r{uint32_t(seed)};
    P a = path(0);
    // Offset fibres in their local normal plane. A slow common twist groups
    // fine strands around faster moving streams and opens gaps between them.
    for (int i = 0; i < n; i++) {
        int bundle = i % 7;
        float phase = h2(seed, bundle) * 6.28f, turn = 3 + 5 * h2(seed + 9, bundle);
        float drift = dust(r) * .48f, twist = r.f() * 5, bias = dust(r);
        float range = r.f() < .18f ? 1.65f : .79f;
        auto pos = [&](float t) {
            P c = path(t), d = norm(path(t + .065f) - path(t - .065f));
            float spread = width * mixf(.19f, 1, sm(0, .19f, t)) * mixf(1, .06f, sm(.31f, 1, t));
            float osc = .56f * sinf(t * turn + phase) + .46f * cosf(phase) + .2f * sinf(9 * t + phase) + drift;
            osc += .09f * cosf(t * 17 + twist) + .06f * (n2(t * 8, twist * 6) - .5f);
            return c + pt(-d.y, d.x) * (spread * 1.84f * tanhf(range * osc / 1.84f));
        };
        float radius = (.075f + .16f * sq(r.f())) * (.48f + .52f * sm(0, 16, width));
        float energy = (.075f + .76f * sq(r.f())) * gain;
        if (i % 9 == 1) {
            radius *= 2.6f;
            energy *= .21f;
        }
        if (i % 21 == 0) {
            radius *= .72f;
            energy *= 2.6f;
        }
        V3 blue = mix(color, ice, .68f * r.f());
        if (i % 7 == 3)
            blue = mix(MAGENTA, ORANGE, r.f());
        V3 hot = mix(ORANGE, YELLOW, r.f());
        auto colorAt = [&](float t) {
            return mix(blue, hot, sm(.32f, .83f, t + .11f * bias)) * sm(1, .75f, t);
        };
        P from = pos(0);
        for (int j = 1; j <= 230; j++) {
            float t = j / 230.f;
            P to = pos(t);
            float power = (.06f + sq(n2(t * 10, 2 * twist)) + .65f * n2(t * 6, phase * 8)) * energy;
            silk(from, to, radius, colorAt(t) * power);
            from = to;
        }
        for (int j = 0; j < 13; j++) {
            float t = r.f() * .92f;
            P p = pos(t), d = norm(pos(t + .001f) - pos(t - .001f));
            float q = r.f(), s = r.f();
            V3 col = colorAt(t) * (.12f + 5.6f * q * q) * gain;
            float size = width / 16;
            if (j == 0 || j == 1) {
                float w = (.34f + 1.32f * sq(s)) * size * (1 - t);
                float h = w * (1.06f + 6 * t * t + 1.17f * r.f());
                packet(p, d, w, h, col * .85f, bias);
            } else if (s < .45f) {
                float h = (.27f + r.f() * 2.6f) * (1 + t * 2) * sqrtf(size);
                silk(p - d * h, p, .10f + .14f * q, col * 1.3f);
            } else {
                p += pt(d.y, -d.x) * (dust(r) * width * (.13f + .74f * sq(r.f())) * (1 - t));
                float radius = (.09f + .28f * sq(r.f())) * sqrtf(size);
                dotlight(p, radius, col * 1.6f);
                if (r.f() < .04f)
                    gem(p, radius * 1.4f, col * 1.24f, 1.32f);
            }
        }
    }
    gem(a, .144f * width, color * (gain * 8), 1.7f);
    dab(a, 2.1f * width, .036f * width, color * (gain * .85f));
    dotlight(a, width * .91f, color * (gain * .94f));
}
static void currents() {
    V3 turquoise = CYAN * CYAN * BLUE * 1.7f;
    stream({{130, 368}, {137, 319}, {172, 285}, {229, 263}, {292, 246}, {357, 228}, {430, 211}, {491, 204}}, 20,
           2.27f, 130, 119, turquoise);
    stream({{822, 267}, {812, 230}, {788, 199}, {748, 173}, {685, 148}, {628, 116}, {582, 91}}, 15, 1.72f, 89,
           282, azure);
    stream({{241, 310}, {247, 287}, {283, 254}, {350, 229}, {423, 208}}, 6, .76f, 41, 186, azure);
    stream({{694, 319}, {687, 294}, {665, 266}, {642, 243}, {633, 218}, {626, 198}, {612, 185}, {582, 186}}, 8,
           1.62f, 56, 879, turquoise);
    stream({{403, 349}, {424, 331}, {477, 317}, {541, 305}, {585, 288}, {618, 247}, {625, 204}, {621, 174}}, 4,
           .99f, 35, 835, MAGENTA);
}
} // namespace night

// Transfer streams sit at their own depths. Buildings behind a source can
// never cut across the emerging light.
namespace night {
static Img flow;
static void lift() {
    flow.w = plate.w;
    flow.h = plate.h;
    flow.p.resize(plate.p.size());
    std::swap(plate, flow);
    currents();
    std::swap(plate, flow);
}
static V3 light(V3 d, float dist) {
    float T = dist;
    V3 L = {};
    if (T < T_FAR) {
        float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
        float l = sm(117, 680, T);
        float w = fbm2(x * .016f + 24, y * .039f, 5);
        float air = sm(235, 570, T) * expf(-sq((y - 403 + 49 * w) / 64)) * (.3f + 1.8f * sq(w));
        L += azure * (.119f * air) + ice * (.024f * air);
        L += mix(ORANGE, rose, .42f) * (l * .185f * expf(-sq((x - 495) / 213) - sq((y - 332) / 39)));
        L +=
            azure * (.18f * expf(-sq((x - 488) / 244) - sq((y - 451 + 48 * w) / 64)) * sm(130, 302, T) * sq(w));
    }
    float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    if (y > 412 || y < 47)
        return L;
    float z = x < 198 ? 115 : x < 324 ? 298 : x < 560 ? 1030 : x < 789 ? 430 : 375;
    return L + sample(flow, x, y) * sm(z - 5, z, -dist * d.z);
}
} // namespace night
