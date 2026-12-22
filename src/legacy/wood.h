// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
// Sweep the woody stems in a parallel-transport frame. A point in a cross
// section keeps its angular coordinate as the wood tapers and twists.
// The shader gets the same coordinates, including on the closing edge.
static void spline_wood(const std::vector<V3> &P, const std::vector<float> &Rr, V3 vein, int N,
                        uint32_t seed) {
    float s0 = 0;
    int n = P.size();
    float scale = fmaxf(.08f, *std::max_element(Rr.begin(), Rr.end()));
    float pixelRadius = 0;
    for (int i = 0; i < n; i++)
        pixelRadius = fmaxf(pixelRadius, Rr[i] * 2160 * cam.focal / len(P[i] - cam.pos));
    int sides = pixelRadius > 90 ? 64 : pixelRadius > 40 ? 36 : 20;
    pen(M_BARK, BARK, .012f, .72f);
    penEmis = vein * (N > 1 ? 1.f : .12f);
    Prim proto = base();
    proto.seed = seed;
    proto.cutA = .75f / scale;
    proto.cutC = N;
    proto.tag = N;
    int first = verts.size(), rows = 0;
    V3 fv = {}, prev = P.front();
    float phase = 2 * PI * h1(seed);
    for (int i = 0; i + 1 < n; i++) {
        V3 b = P[i], c = P[i + 1], a = i > 0 ? P[i - 1] : (b * 2.f - c),
           d = i + 2 < n ? P[i + 2] : c * 2.f - b;
        float rb = Rr[i], rc = Rr[i + 1];
        // Uniform cubic B-spline for thick wood. At a close pair of
        // control points, interpolating both would turn the sections
        // through one another on the inside of the bend.
        V3 m = (c - a) * .5f;
        V3 z = (d - b) * .5f;
        V3 start = (a + b * 4 + c) / 6;
        c = (b + c * 4 + d) / 6;
        b = start;
        float L = len(c - b);
        if (i) rb = (Rr[i - 1] + Rr[i] * 4 + Rr[i + 1]) / 6;
        if (i + 2 < n) rc = (Rr[i] + Rr[i + 1] * 4 + Rr[i + 2]) / 6;
        int steps = std::max(6, int(ceilf(L / (N ? .86f : pixelRadius > 70 ? 1.34f : 2.65f))));
        for (int j = (i ? 1 : 0); j <= steps; j++) {
            float t = float(j) / steps, t2 = t * t, k = t2 * (3 - 2 * t);
            V3 q = mix(b, c, k) + m * (t * (1 - t) * (1 - t)) - z * (t2 * (1 - t));
            float r = mixf(rb, rc, mixf(t, k, .35f));
            V3 u = norm((c - b) * (6 * t * (1 - t)) + m * ((1 - t) * (1 - 3 * t)) + z * (t * (3 * t - 2)));
            if (j || i) s0 += len(q - prev);
            prev = q;
            if (!rows) fv = perp(u);
            fv = norm(fv - u * dot(fv, u));
            V3 fw = cross(u, fv);
            float twist = .18f * sinf(s0 * .8f + phase) + .07f * sinf(s0 * 1.4f + phase * 7);
            for (int l = 0; l <= sides; l++) {
                float a = 2 * PI * (l % sides) / sides;
                V3 ray = fv * cosf(a + twist) + fw * sinf(a + twist);
                float w = a + .036f * sinf(4 * a + s0 * .096f + phase);
                float flute = .055f * cosf(w * 5 + phase) + .034f * cosf(w * 9 - phase) +
                              .017f * cosf(w * 17 + 2 * phase);
                float noise = fbm3(v3(cosf(w) * 4 + phase, sinf(w) * 4, s0 * .9f), 3) - .4375f;
                float R = r * (1 + flute + .19f * noise);
                verts.push_back({q + ray * R, ray, {r * cosf(a), r * sinf(a), s0}});
            }
            rows++;
        }
    }
    auto ix = [&](int j, int i) { return first + j * (sides + 1) + (i + sides) % sides; };
    for (int j = 0; j < rows; j++)
        for (int i = 0; i <= sides; i++) {
            Vertex &v = verts[first + j * (sides + 1) + i];
            V3 around = verts[ix(j, i + 1)].p - verts[ix(j, i - 1)].p;
            V3 along = verts[ix(std::min(j + 1, rows - 1), i)].p - verts[ix(std::max(0, j - 1), i)].p;
            V3 nn = norm(cross(around, along));
            if (dot(v.n, nn) > 0) v.n = nn;
        }
    for (int j = 1; j < rows; j++)
        for (int i = 0; i < sides; i++)
            quad(first + (j - 1) * (sides + 1) + i, sides + 1, proto);
}
