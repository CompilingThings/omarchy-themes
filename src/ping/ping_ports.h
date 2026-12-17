// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The closest two headlands are seen over the roofs of their cable stations.
// Each has a group of masts on a stepped foundation.
static void port(float x, float z, float scale, float yaw, V3 hue, int seed) {
    Rng g{uint32_t(seed)};
    V3 axis = spoke(yaw, 1), back = spoke(yaw + PI * .5f, 1);
    V3 posts[5];
    for (int i = 0; i < 5; i++) {
        float radius = scale * (i == 2 ? 1.43f : .68f + .45f * g.f());
        float width = radius * .72f;
        V3 p = coast(x, z) + (axis * (4.2f * (i - 2)) + back * (1.4f * g.f())) * scale;
        float h = scale * (5.1f + g.f() * 2.4f + (i == 2 ? 2.94f : 0.f));
        auto tier = [&](float y, float height, float w, float l) {
            boxY(p + up(y), v3(w * radius, height, l * width), yaw);
        };
        pen(CITY, steel * .68f);
        penEmis = hue * .28f;
        tier(h * .5f, h * .5f, 1, 1);
        for (int k = 0; k < 3; k++) {
            float y = h - .34f * k;
            pen(METAL, steel * .78f);
            tier(y - .11f, .084f, 1.12f, 1.21f);
            glow(hue * (.65f + .71f * g.f()));
            tier(y + .012f, .033f, 1.08f, 1.12f);
        }
        for (float sign : {-1.f, 1.f}) {
            V3 q = p + axis * (sign * radius * .84f) - back * width;
            pen(METAL, steel * .77f);
            beam(q, q + up(h), .17f, .17f);
            glow(hue * .87f);
            V3 b = q - back * .222f;
            rcone(b, b + up(h * .86f), .019f, .019f);
        }
        pen(METAL, steel * .86f);
        tier(h + .093f, .052f, 1.14f, 1.24f);
        tier(h + .19f, .04f, .79f, .87f);
        for (int k = 0; k < 12; k++) {
            V3 q = p + up(h + .28f) + axis * (radius * (g.f() - .5f) * 1.64f) +
                   back * (width * (g.f() - .5f) * 1.5f);
            boxY(q, v3(.12f, .14f * g.f(), .081f), yaw);
        }
        float y = h + .95f + scale * (1.1f + g.f() * 3.4f);
        V3 tip = p + up(y);
        posts[i] = tip;
        pen(METAL, steel);
        cyl(p + up(h), tip, .067f);
        rcone(p + up(h), p + up(h + .82f), .31f, .11f);
        for (int k = 1; k < 6; k++)
            cyl(tip - up(.23f * k), tip - up(.23f * k - .05f), .162f);
        glow(hue * 3.6f);
        cyl(tip, tip + up(.3f), .039f);
        sph(tip + up(.3f), .08f);
        if (i == 2)
            flare(tip + up(.3f), hue, .21f, .46f);
    }
    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            V3 a = posts[i] - up(.26f * (k + 1)), b = posts[i + 1] - up(.26f * (k + 1));
            V3 last = a;
            pen(METAL, steel * .48f);
            if (k == 2)
                glow(hue * .65f);
            float sag = scale * (.52f + g.f() * .79f);
            for (int j = 1; j <= 20; j++) {
                float u = j * .05f;
                V3 q = mix(a, b, u) - up(4 * u * (1 - u) * sag);
                rcone(last, q, .014f, .014f);
                last = q;
            }
        }
    }
}
