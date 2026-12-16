// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
// The heartwood is exposed in a long chisel cut, flanked by gold leaf
// and two small split diamonds.
static void slash_cut(const Inlay &I, V3 p, float fw, Surf &s) {
    V3 rel = p - I.o;
    float x = dot(rel, I.ux), y = dot(rel, I.uy);
    if (fabsf(y) > 19 || fabsf(x) > 13) return;
    float u = x - .452f * y, v = y + .09f * x;
    float side = fabsf(u), z = fabsf(v);
    float width = 1.46f + .38f * sm(7, 13, z);
    float d = fmaxf(side - width, z - 13.f + .5f * side);
    float aa = .016f + fw * .68f;
    auto line = [&](float d, float w) { return sm(w + aa, w - aa, fabsf(d)); };
    float core = sm(aa, -aa, d), rim = line(d - .78f, .12f);
    float point = fabsf(z - 15.4f) * .59f + side;
    float facets = sm(.92f + aa, .92f - aa, point);
    float split = line(side - 3.28f, .075f) * sm(11, 6, z);
    float fl = fbm3(p * .82f, 4), spark = sm(.48f, .74f, fl);
    float rd = sqrtf(sq(x / 10.55f) + sq(y / 11.94f));
    float az = atan2f(y / 11.94f, x / 10.55f);
    float ring = line((rd - 1) * 11, .095f) + .64f * line((rd - .95f) * 11, .047f);
    float ticks = sm(.95f, .994f, cosf(az * 64)) * sm(1.10f, 1.06f, rd) * sm(1.01f, 1.03f, rd);
    ring = (ring + ticks) * sm(4, 6, side);
    float surround = fmaxf(sm(4, 1, d), sm(1.16f, .89f, rd));
    s.emis *= 1 - surround;
    s.alb *= 1 - .85f * sm(1.6f, .4f, d);
    s.n = norm(s.n + I.ux * ((u > 0 ? -1 : 1) * line(d - .18f, .52f)));
    if (g_depth) return;
    float bevel = .22f + .83f * sm(0, -.57f, d);
    V3 fire = mix(ORANGE, mix(YELLOW, FG, .7f), sm(1.2f, .25f, side));
    float veins = .76f + .54f * fl + .55f * spark + .42f * line(side - .8f, .055f);
    s.emis += AMBER * ring * (.87f + fl);
    s.emis += fire * (core * bevel * veins * 6.5f) + AMBER * ((rim + split * .60f + facets) * (1 + fl) * 2.25f);
    s.emis += ORANGE * (.29f * expf(-fmaxf(d, 0.f) * .82f) * surround * (.55f + fl));
}

static void carve(const Inlay &I, V3 p, float fw, Surf &s) {
    if (dot(I.n, p - I.o) < -8.f) return;
    if (I.mid == 3.25f) {
        slash_cut(I, p, fw, s);
        return;
    }
    float d, x, y;
    if (!inlay_eval(I, p, I.n, d, x, y)) return;
    float aa = fminf(.48f, fw / I.sz * .59f + .012f);
    float w = TXT_W * I.bold + .065f * sm(.12f, .42f, fw / I.sz);
    float core = sm(w + aa, w - aa, d);
    float lip = sm(w + .34f + aa, w + .24f - aa, d) * (1 - core);
    float bevel = sm(w + .24f + aa, w - aa, d) * (1 - core);
    float clear = sm(1.58f, .57f, d);
    if (d < w + .42f && fw < I.sz * .34f) {
        const Run &r = runs[I.id];
        float e = .045f;
        float gx = txt_dist(r, x + e, y) - txt_dist(r, x - e, y);
        float gy = txt_dist(r, x, y + e) - txt_dist(r, x, y - e);
        s.n = norm(s.n - (I.ux * gx + I.uy * gy) * (14 * bevel - 4 * lip));
    }
    s.emis *= 1 - clear;
    s.alb *= 1 - .87f * lip - .98f * core;
    if (!g_depth) {
        float t = sm(w, .0f, d);
        float grain = fbm3(p * (2.75f / I.sz), 3);
        V3 fill = mix(ORANGE, I.col, sm(.0f, .52f, t));
        float fire = (.46f + .68f * t + .28f * grain);
        float spill = expf(-fmaxf(0, d - w) * 2.75f) * (.065f + .08f * grain) * (1 - .76f * lip);
        s.emis += (fill * (core * fire) + I.col * (spill * clear)) * I.I * NAME_K;
    }
}

// Long ridges follow the same warped cylindrical coordinates as the
// sap. Different frequencies pick out plates, fibres and wet edges.
static void grain(const Prim &pr, const Hit &h, V3 p, float fw, Surf &s) {
    bool patch = pr.type == PATCH;
    V3 axis = pr.U;
    V3 q = p - pr.c;
    float r = .75f / fmaxf(pr.cutA, .022f);
    float theta = patch ? atan2f(h.lp.y, h.lp.x) : atan2f(dot(q, pr.Wv), dot(q, pr.Vv));
    float y = patch ? h.lp.z : dot(q, axis) + pr.cutD;
    V3 side = cross(axis, h.n);
    side = side / sqrtf(dot(side, side) + 1.e-6f);
    float seed = h1(pr.seed) * 52;
    V3 wrap = v3(cosf(theta), sinf(theta), 0.f);
    float phase = fbm3(wrap * 4.f + v3(seed, 1, y * .09f), 3);
    float kn = 0, dx = 0;
    if (patch) {
        float hcell = y / (r * 1.25f) + seed;
        float seg = floorf(hcell);
        float x = fr(theta * (3 / PI) + h2(seg, pr.seed)) - .5f;
        float z = fr(hcell) - .5f;
        float q2 = (x * x * 2 + z * z) * 47;
        float wave = expf(-q2);
        dx = x * wave * 1.4f;
        kn = wave * (.4f + .6f * cosf(18 * sqrtf(q2)));
    }
    float phi = theta + .19f * (phase - .456f) + dx;
    float rr = fminf(r, 13.f);
    float a = cosf(phi), b = sinf(phi);
    V3 uv = v3(a * rr + seed, b * rr, y * .12f);
    V3 du = v3(-b, a, 0);
    float detail = sm(.34f, .035f, fw);
    auto profile = [&](V3 v) {
        float q = fbm3(v * .85f, 3);
        float g = fabsf(q - .454f);
        return .36f * q + .45f * sm(.005f, .135f, g) + .28f * sm(.01f, .04f, g);
    };
    float level = profile(uv);
    float grad = profile(uv - du * .075f) - profile(uv + du * .075f);
    float scale = fbm3(uv * .245f + v3(2, 7, 4), 3);
    V3 fine = uv * v3(5.1f, 5.1f, 3.2f);
    float grain = fbm3(fine, 3);
    float cuts = sm(.063f, .008f, fabsf(grain - .456f));
    float fibre = detail * (fbm3(fine * 3.6f, 2) - .37f);
    float fac = (.16f + 1.18f * level) * (.45f + 1.28f * scale) * (.68f + .62f * grain + fibre * 1.04f) *
                (1 - .76f * cuts * detail);
    V3 base = pr.col * fac;
    float moss = sm(.48f, .68f, fbm3(uv * .47f + v3(1, 4, 9), 4) + .15f * fibre) * sm(.08f, .72f, h.n.y) * MOSS;
    s.alb = mix(base, mix(GREEN, CYAN, .47f) * (.046f + .12f * grain), moss);
    s.n = norm(h.n + side * (grad * 1.47f + fibre * 1.1f + .68f * kn) + axis * ((grain - .4f) * .42f));
    s.rough = .73f;
    s.refl = .013f;
    // Light scattered back from the deeper ridges between two furrows.
    float lift = sm(.09f, .75f, level) * (.7f + .57f * grad + .29f * fibre);
    float count = pr.cutC;
    float spark = sm(.4f, .68f, scale);
    s.emis = pr.emis * (.025f * cuts * level * spark * STRAND_K);
    if (count > 1) {
        float turns = phi * count / (2 * PI) + seed;
        int lane = (int(floorf(turns)) % int(count) + int(count)) % int(count);
        float k = h2(lane, pr.seed);
        float s0 = fr(turns) - .5f;
        float localRadius = patch ? sqrtf(sq(h.lp.x) + sq(h.lp.y)) : rr;
        float unit = 2 * PI * fmaxf(rr * .6f, localRadius) / count;
        float d = fabsf(s0) * unit;
        float hw = (.044f + .106f * k) * fminf(1, localRadius * .32f + .33f);
        float aa = fw * .73f + .004f;
        float line = sm(hw + aa, hw - aa, d) * fminf(1.f, hw / aa * 1.4f);
        float satellite = sm(.036f + aa, .031f - aa, fabsf(s0 * unit - .43f)) * sm(.47f, .65f, phase) *
                          fminf(1.f, .045f / aa);
        float pulse = fbm2(y * .129f, k * 33, 3);
        float bright = (.58f + 1.35f * pulse + 2.5f * sm(.53f, .75f, pulse)) * (.48f + .6f * k);
        float edge = expf(-d / (LIT_W * .8f)) * sat(dot(s.n, h.n * .65f + side * (s0 < 0 ? 1 : -1)));
        V3 hot = mix(pr.emis, WHITE_TINT * lum(pr.emis) * 1.5f, .26f);
        float glow = .21f * expf(-d / (hw * 2.55f)) + .013f * expf(-d / .67f);
        s.emis += (hot * (line * 1.9f + satellite) + pr.emis * glow + pr.emis * s.alb * (edge * LIT_K)) *
                  (bright * STRAND_K);
        s.alb *= 1 - .73f * sm(hw * 2.3f, hw, d);
    } else
        s.emis += pr.emis * (.58f * sm(.12f, .016f, fabsf(phase - .42f)));
    s.emis += s.alb * (lift * 1.18f * (.5f + .5f * sat(dot(h.n, -cam.fwd))));
    if (p.y < 4) {
        float wet = sm(4, .8f, p.y + 1.4f * phase);
        s.alb *= 1 - .55f * wet;
        s.refl = mixf(.013f, .16f, wet);
        s.rough = mixf(.73f, .18f, wet);
    }
}

// A collar grows out of the same tissue as the stem. To carry grain and
// veins through the junction, follow a short radial ray back to the actual
// fluted surface. Index its quads by height and azimuth.
namespace collar {
constexpr int bins = 128, height = 112;
static std::vector<Prim> shell;
static std::vector<int> cells[height][bins];
static float angle(V3 p) {
    return (atan2f(p.z, p.x) + PI) * (bins / (2 * PI));
}
static void index_trunk() {
    for (const Prim &p : prims) {
        if (p.type != PATCH || p.seed != 1 || p.lo.y >= height || p.hi.y < 0) continue;
        int id = shell.size();
        shell.push_back(p);
        float a = angle(p.c), lo = a, hi = a;
        for (int k : {1, p.hn, p.hn + 1}) {
            float b = angle(verts[p.h0 + k].p);
            b += b - a > bins / 2 ? -bins : b - a < -bins / 2 ? bins : 0;
            lo = fminf(lo, b);
            hi = fmaxf(hi, b);
        }
        for (int y = std::max(0, int(p.lo.y)); y <= std::min(height - 1, int(p.hi.y)); y++)
            for (int t = int(floorf(lo)); t <= int(floorf(hi)); t++)
                cells[y][(t + bins) % bins].push_back(id);
    }
}
static void coat(V3 p, float fw, Surf &s) {
    V3 axis = {p.x, 0, p.z};
    float radius = len(axis);
    if (radius < 6 || radius > 39 || p.y < 0 || p.y >= height) return;
    V3 inward = axis * (-1.f / radius);
    float t = 4.6f;
    Hit h{};
    const Prim *parent = nullptr;
    for (int i : cells[int(p.y)][int(angle(p)) % bins])
        if (hit_patch(shell[i], p, inward, -.02f, t, &h)) parent = &shell[i];
    if (!parent) return;
    Surf v{};
    grain(*parent, h, p + inward * t, fw, v);
    float f = sm(4.6f, .06f, t) * sm(height, height - 7, p.y);
    s.n = norm(mix(s.n, v.n, f));
    s.alb = mix(s.alb, v.alb, f);
    s.emis = mix(s.emis, v.emis, f);
    s.refl = mixf(s.refl, v.refl, f);
    s.rough = mixf(s.rough, v.rough, f);
}
} // namespace collar

static void bark(const Prim &pr, const Hit &h, V3 p, float fw, Surf &s) {
    grain(pr, h, p, fw, s);
    if (pr.type == PATCH && pr.seed != 1) collar::coat(p, fw, s);
    if (pr.tag > 0)
        for (int j = 0; j <= pr.cut; j++)
            carve(inlays[pr.tag - 1 + j], p, fw, s);
}
