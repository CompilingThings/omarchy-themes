// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
// Sweep the woody stems in a parallel-transport frame. A point in a cross
// section keeps its angular coordinate as the wood tapers and twists.
// The shader gets the same coordinates, including on the closing edge.
static int STRANDS_TRUNK = 12, STRANDS_BOUGH = 5;
static inline int strands_for(float r) {
    return r > 12 ? STRANDS_TRUNK : r > 7 ? STRANDS_BOUGH : r > 4.5f ? 4 : r > 2.4f ? 3 : 1;
}
static V3 LIMB_BARK = BARK, VEIN_BASE = mix(YELLOW, ORANGE, .5f);

struct Stem {
    std::vector<V3> path;
    std::vector<float> radii;
    int tag = 0, extra = 0;
    bool leader = false;
    void add(V3 p, float r) {
        path.push_back(p);
        radii.push_back(r);
    }
};
static void spline_wood(const std::vector<V3> &P, const std::vector<float> &Rr, V3 vein, float s0, int N,
                        uint32_t seed, int tag = 0, const V3 *pre = nullptr, int sub = 3, bool trunk = false,
                        int extra = 0, bool roundBends = false) {
    int n = P.size();
    float scale = fmaxf(.75f, *std::max_element(Rr.begin(), Rr.end()));
    float pixelRadius = 0;
    for (int i = 0; i < n; i++)
        pixelRadius = fmaxf(pixelRadius, Rr[i] * 2160 * cam.focal / len(P[i] - cam.pos));
    bool detailed = roundBends || scale >= 3.2f || tag || pixelRadius > 52;
    int sides = tag || trunk ? 112 : pixelRadius > 90 ? 64 : pixelRadius > 40 ? 36 : 20;
    pen(M_BARK, LIMB_BARK * (BARK_K * (.88f + .24f * h1(seed))), .012f, .72f);
    penEmis = vein * (N > 1 ? 1.f : .12f);
    Prim proto = base();
    proto.seed = seed;
    proto.cutA = .75f / scale;
    proto.cutC = N;
    proto.tag = tag;
    proto.cut = extra;
    int first = verts.size(), rows = 0;
    V3 fv = {}, prev = P.front();
    float phase = 2 * PI * h1(seed);
    for (int i = 0; i + 1 < n; i++) {
        V3 b = P[i], c = P[i + 1], a = i > 0 ? P[i - 1] : (pre ? *pre : b * 2.f - c),
           d = i + 2 < n ? P[i + 2] : c * 2.f - b;
        // Limit tangents on short links to avoid loops where a root doubles back.
        float L = len(c - b);
        auto tangent = [&](V3 m) { return m * fminf(.5f, L * 1.25f / (len(m) + .0001f)); };
        V3 m = tangent(c - a), z = tangent(d - b);
        float rb = Rr[i], rc = Rr[i + 1];
        if (roundBends) {
            // Uniform cubic B-spline for thick wood. At a close pair of
            // control points, interpolating both would turn the sections
            // through one another on the inside of the bend.
            m = (c - a) * .5f;
            z = (d - b) * .5f;
            V3 start = (a + b * 4 + c) / 6;
            c = (b + c * 4 + d) / 6;
            b = start;
            L = len(c - b);
            if (i) rb = (Rr[i - 1] + Rr[i] * 4 + Rr[i + 1]) / 6;
            if (i + 2 < n) rc = (Rr[i] + Rr[i + 1] * 4 + Rr[i + 2]) / 6;
        }
        int steps = detailed ? std::max(sub, int(ceilf(L / (tag || trunk       ? .86f
                                                            : pixelRadius > 70 ? 1.34f
                                                                               : 2.65f))))
                             : sub;
        for (int j = (i ? 1 : 0); j <= steps; j++) {
            float t = float(j) / steps, t2 = t * t, k = t2 * (3 - 2 * t);
            V3 q = mix(b, c, k) + m * (t * (1 - t) * (1 - t)) - z * (t2 * (1 - t));
            float r = mixf(rb, rc, mixf(t, k, .35f));
            V3 u = norm((c - b) * (6 * t * (1 - t)) + m * ((1 - t) * (1 - 3 * t)) + z * (t * (3 * t - 2)));
            if (j || i) {
                if (!detailed) {
                    auto &w = prims[rcone(prev, q, mixf(Rr[i], Rr[i + 1], float(j - 1) / steps), r)];
                    w.cutA = proto.cutA;
                    w.cutC = N;
                    w.seed = seed;
                    w.cutD = s0;
                }
                s0 += len(q - prev);
            }
            prev = q;
            if (!detailed) continue;
            if (!rows) fv = perp(u);
            fv = norm(fv - u * dot(fv, u));
            V3 fw = cross(u, fv);
            float twist = .18f * sinf(s0 * .09f + phase) + .07f * sinf(s0 * .18f + phase * 7);
            for (int l = 0; l <= sides; l++) {
                float a = 2 * PI * (l % sides) / sides;
                V3 ray = fv * cosf(a + twist) + fw * sinf(a + twist);
                float w = a + .036f * sinf(4 * a + s0 * .096f + phase);
                float flute = .055f * cosf(w * 5 + phase) + .034f * cosf(w * 9 - phase) +
                              .017f * cosf(w * 17 + 2 * phase);
                float noise = fbm3(v3(cosf(w) * 4 + phase, sinf(w) * 4, s0 * .14f), 3) - .4375f;
                float R = r * (1 + flute + .116f * noise);
                verts.push_back({q + ray * R, ray, {r * cosf(a), r * sinf(a), s0}});
            }
            rows++;
        }
    }
    if (!detailed) return;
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
