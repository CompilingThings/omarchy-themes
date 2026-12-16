// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The river kit of the Fork pictures: streams of light drawn as lines on a map, the
// valley they cut (gorges, banks, rock ridges, strata, snow), the light the
// water throws on the land, the water itself, mist and spray, and the small
// lights of whatever lives along the banks.
//
// How it works: a scene sets its camera, lays streams as lines (add_line), then
// calls river_bake(). The bake fills a map that is fine near the camera and coarse
// far away (or a plain even map for views from straight above): for every cell
// the nearest stream, its colour, the light arriving from the streams around
// it, and the height of the land with the stream beds cut in. The renderer
// then marches that height map.
#pragma once
#include "props.h"

// ---------- streams
struct SPt {
    float x, z, hw;
    V3 col;
    float live;
}; // a point on a stream: place, half width, colour, 1 = flowing / 0 = a dark bed
struct Seg {
    float ax, az, bx, bz, ha, hb, sa, sb;
    V3 ca, cb;
    float live;
};
struct Fork {
    float x, z, w;
    V3 col;
}; // where a stream splits: spray rises here
static std::vector<Seg> segs;
static std::vector<Fork> forks;
static float SEG_MIN = 2.5f, SEG_K = .004f;
// add a stream; s0 = how far along the flow its first point already is (so streaks run on through a fork).
// Returns s at its end.
static float add_line(const std::vector<SPt> &p, float s0 = 0) {
    size_t n = p.size(), i = 0;
    float s = s0;
    while (i + 1 < n) {
        size_t j = i + 1;
        float L = hypotf(p[j].x - p[i].x, p[j].z - p[i].z);
        float want = fmaxf(SEG_MIN, SEG_K * hypotf(p[i].x - cam.pos.x, p[i].z - cam.pos.z));
        while (j + 1 < n && L < want) {
            L += hypotf(p[j + 1].x - p[j].x, p[j + 1].z - p[j].z);
            j++;
        }
        float Ls = hypotf(p[j].x - p[i].x, p[j].z - p[i].z);
        segs.push_back({p[i].x, p[i].z, p[j].x, p[j].z, p[i].hw, p[j].hw, s, s + Ls, p[i].col, p[j].col,
                        fminf(p[i].live, p[j].live)});
        s += Ls;
        i = j;
    }
    return s;
}
// the colours a river fans into: cyan, blue, purple, pink, orange
static inline V3 ramp(float t) {
    const V3 c[5] = {BCYA, BBLU, BMAG, BRED, BYEL};
    t = sat(t) * 4;
    int i = std::min(3, (int)t);
    return mix(c[i], c[i + 1], t - i);
}
static const V3 WHITEW = mix(FG, BBLU, .3f); // the unsplit river: the palette's own pale blue-white

// a stretch of stream that wanders about a heading: from (x,z) for len metres, width w0 to w1, colour c0
// turning to c1 over the first cl metres
static void run(std::vector<SPt> &pts, float &x, float &z, float head, float len, float w0, float w1, V3 c0,
                V3 c1, float cl, float mamp, float mfreq, float ph, float live = 1, float lock = 80,
                float step = 1.5f) {
    if (pts.empty()) pts.push_back({x, z, w0 * .5f, c0, live});
    for (float s = step; s <= len + .01f; s += step) {
        float a = head +
                  mamp * (fbm2(s * mfreq + ph * 9, ph * 3, 3) - .5f) * sm(0, lock, s) * sm(len, len - lock, s);
        x += sinf(a) * step;
        z -= cosf(a) * step;
        pts.push_back({x, z, mixf(w0, w1, s / len) * .5f, mix(c0, c1, sm(0, cl, s)), live});
    }
}
// ---------- the map
struct Cell {
    float d, s, lat, hw, live, spray, wl, ex, ez;
    V3 col, en;
}; // d: metres to the nearest water's edge (below 0 = in the water); en: light from the streams; ex,ez: where
   // it comes from
static const int CF = sizeof(Cell) / sizeof(float);
static std::vector<Cell> cells;
static std::vector<float> Hm;
static int MMODE = 0, MU = 0, MV = 0;
static float MOx, MOz, MFx, MFz, MRx, MRz, MA0 = 1, MA1 = 2, MTAN = 1, MLOG = 1, FX0, FX1, FZ0, FZ1;
static inline void w2g(float x, float z, float &fu, float &fv) {
    if (MMODE == 0) {
        float dx = x - MOx, dz = z - MOz;
        float a = dx * MFx + dz * MFz;
        if (a < MA0) a = MA0;
        if (a > MA1) a = MA1;
        float b = dx * MRx + dz * MRz;
        fu = (b / (a * MTAN) * .5f + .5f) * MU - .5f;
        fv = logf(a / MA0) * (MV / MLOG) - .5f;
    } else {
        fu = (x - FX0) / (FX1 - FX0) * MU - .5f;
        fv = (z - FZ0) / (FZ1 - FZ0) * MV - .5f;
    }
    fu = fminf(fmaxf(fu, 1.f), MU - 3.f);
    fv = fminf(fmaxf(fv, 1.f), MV - 3.f);
}
static inline void g2w(int i, int j, float &x, float &z) {
    if (MMODE == 0) {
        float a = MA0 * expf((j + .5f) / MV * MLOG);
        float b = ((i + .5f) / MU * 2 - 1) * a * MTAN;
        x = MOx + MFx * a + MRx * b;
        z = MOz + MFz * a + MRz * b;
    } else {
        x = FX0 + (i + .5f) / MU * (FX1 - FX0);
        z = FZ0 + (j + .5f) / MV * (FZ1 - FZ0);
    }
}
// a map that follows the view: a0..a1 = nearest and farthest ground it covers (metres ahead of the camera),
// res = cells across
static void map_view(float a0, float a1, int res, float margin = 1.12f) {
    MMODE = 0;
    V3 f = norm(v3(cam.fwd.x, 0, cam.fwd.z));
    MOx = cam.pos.x;
    MOz = cam.pos.z;
    MFx = f.x;
    MFz = f.z;
    MRx = f.z;
    MRz = -f.x;
    if (dot(v3(MRx, 0, MRz), cam.right) < 0) {
        MRx = -MRx;
        MRz = -MRz;
    }
    float t = 0;
    for (int k = 0; k < 4; k++) {
        float sx = (k & 1 ? 1 : -1) * (8.f / 9.f), sy = (k & 2 ? .5f : -.5f);
        V3 d = cam.fwd * cam.focal + cam.right * sx + cam.up * sy;
        float a = d.x * MFx + d.z * MFz, b = d.x * MRx + d.z * MRz;
        if (a > 1e-3f) t = fmaxf(t, fabsf(b) / a);
    }
    MTAN = fminf(t, 2.5f) * margin;
    MA0 = a0;
    MA1 = a1;
    MLOG = logf(a1 / a0);
    MU = res;
    MV = std::max(64, (int)(res * .9f));
}
// an even map over a rectangle (for views from above)
static void map_flat(float x0, float x1, float z0, float z1, int res) {
    MMODE = 1;
    FX0 = x0;
    FX1 = x1;
    FZ0 = z0;
    FZ1 = z1;
    MU = res;
    MV = std::max(64, (int)(res * (z1 - z0) / (x1 - x0)));
}
static inline void cell_at(float x, float z, Cell &o) {
    float fu, fv;
    w2g(x, z, fu, fv);
    int i = fu, j = fv;
    float u = fu - i, v = fv - j;
    const float *a = (const float *)&cells[(size_t)j * MU + i], *b = a + CF, *c = a + (size_t)MU * CF,
                *d = c + CF;
    float *q = (float *)&o;
    float w0 = (1 - u) * (1 - v), w1 = u * (1 - v), w2 = (1 - u) * v, w3 = u * v;
    for (int k = 0; k < CF; k++)
        q[k] = a[k] * w0 + b[k] * w1 + c[k] * w2 + d[k] * w3;
}
static inline float hmap(float x, float z) {
    float fu, fv;
    w2g(x, z, fu, fv);
    int i = fu, j = fv;
    float u = fu - i, v = fv - j;
    float u2 = u * u, u3 = u2 * u, v2 = v * v, v3_ = v2 * v;
    float wu[4] = {(1 - 3 * u + 3 * u2 - u3) / 6, (3 * u3 - 6 * u2 + 4) / 6,
                   (-3 * u3 + 3 * u2 + 3 * u + 1) / 6, u3 / 6},
          wv[4] = {(1 - 3 * v + 3 * v2 - v3_) / 6, (3 * v3_ - 6 * v2 + 4) / 6,
                   (-3 * v3_ + 3 * v2 + 3 * v + 1) / 6, v3_ / 6};
    float h = 0;
    for (int r = 0; r < 4; r++) {
        const float *p = &Hm[(size_t)(j - 1 + r) * MU + i - 1];
        h += wv[r] * (p[0] * wu[0] + p[1] * wu[1] + p[2] * wu[2] + p[3] * wu[3]);
    }
    return h;
}

// ---------- the land before the streams cut it
static float (*MTN)(float, float) = nullptr; // a scene says where mountains stand: 0 plain .. 1 mountain
static float L_FLOOR = 12, L_ROCK = 26, L_MTN = 900, L_MBASE = 160, L_STRATA = .55f, L_SCALE = 1;
static float RS = 90; // how far from a stream the map knows about it (metres)
static float DEPTH_MAX = 22, DEPTH_K = 1.2f, BANK_K = 1, KL = 1,
             KL0 = 1; // gorge depth and bank width factors; strength of the streams' light on the land
static inline float ridged(float x, float z, int oct) {
    float s = 0, a = .5f, w = 1;
    for (int i = 0; i < oct; i++) {
        float n = 1 - fabsf(2 * n2(x, z) - 1);
        n *= n * w;
        w = sat(n * 2.2f);
        s += a * n;
        float nx = 1.66f * x - 1.24f * z + 13.3f;
        z = 1.24f * x + 1.66f * z - 7.1f;
        x = nx;
        a *= .5f;
    }
    return s;
}
static inline float strata(float h, float x, float z, float T, float k) {
    float q = h / T + 1.6f * fbm2(x * .004f + 2, z * .004f + 6, 3);
    float f = fr(q);
    float st = (floorf(q) + sm(.5f, .95f, f) - q) * T;
    return h + st * k;
}
static inline float floor_y(float x, float z) {
    return L_FLOOR * 2 * (fbm2(x * .00035f / L_SCALE + 1, z * .00035f / L_SCALE + 5, 3) - .5f);
}
// noise with its slope, and the eroded hills built from it: each finer layer is laid on thinner where the
// coarser ones are steep
static inline float n2d(float x, float y, float &dx, float &dy) {
    int i = floorf(x), j = floorf(y);
    float u = x - i, w = y - j;
    float du = 30 * u * u * (u * (u - 2) + 1), dw = 30 * w * w * (w * (w - 2) + 1);
    float uu = u * u * u * (u * (u * 6 - 15) + 10), ww = w * w * w * (w * (w * 6 - 15) + 10);
    float a = h2(i, j), b = h2(i + 1, j), c = h2(i, j + 1), d = h2(i + 1, j + 1);
    dx = du * ((b - a) + (a - b - c + d) * ww);
    dy = dw * ((c - a) + (a - b - c + d) * uu);
    return a + (b - a) * uu + (c - a) * ww + (a - b - c + d) * uu * ww;
}
static float eroded(float x, float z, int oct) {
    float a = 0, b = 1, dx = 0, dz = 0, nrm = 0;
    for (int i = 0; i < oct; i++) {
        float gx, gz;
        float n = n2d(x, z, gx, gz);
        dx += gx;
        dz += gz;
        a += b * n / (1 + dx * dx + dz * dz);
        nrm += b;
        b *= .5f;
        float nx = 1.6f * x - 1.2f * z, nz = 1.2f * x + 1.6f * z;
        x = nx + 3.1f;
        z = nz - 1.7f;
    }
    return a / nrm * 1.6f;
}
static void (*CELL_FIX)(float, float,
                        Cell &) = nullptr; // a scene may touch up a map cell (the colours inside a pool)
// A common datum for adjoining channels prevents steps at the forks.
static float WATER_LEVEL = -6, BANK_NOISE = 1;
static float (*LEVEL)(float, float) = nullptr;
static float (*EXTENT)(float, float) = nullptr;
static float (*WAVES)(float, float, const Cell &) = nullptr;
static float (*LAND_ADD)(float, float,
                         float) = nullptr; // a scene's own rise or dip: x, z, metres to the water
static float CRAG = 3.2f, LIGHT_E = 70, OPEN_R = 70, MESA_H = 34, MESA_C = .5f, MESA_F = .0019f;
static float
land(float x, float z,
     float open) { // open: 1 = far from any stream, 0 = at one (rocks and mountains stand back from the water)
    float S = 1 / L_SCALE;
    float wx = x + 140 * L_SCALE * (fbm2(x * .0011f * S + 3, z * .0011f * S, 3) - .5f),
          wz = z + 140 * L_SCALE * (fbm2(x * .0011f * S, z * .0011f * S + 8, 3) - .5f);
    float fl = floor_y(x, z);
    // table rock on the plain: a scree skirt, a cliff, a second step, a worn top
    float cr = ridged(wx * .031f * S + 2, wz * .031f * S + 7, 5);
    float m1 = eroded(wx * MESA_F * S + 9, wz * MESA_F * S + 2, 7) + .10f * (open - 1) +
               .035f * (fbm2(wx * .016f * S, wz * .016f * S + 3, 5) - .5f) + .012f * (cr - .4f);
    float c = MESA_C;
    float top = fbm2(wx * .006f * S, wz * .006f * S, 4);
    float mesa =
        MESA_H * L_SCALE *
        (.30f * sm(c - .10f, c, m1) + .42f * sm(c, c + .022f, m1) + .40f * sm(c + .08f, c + .10f, m1) +
         .5f * sm(c + .14f, c + .3f, m1) + .22f * (top - .5f) * sm(c - .1f, c + .02f, m1));
    float edge = sm(c - .12f, c - .01f, m1) *
                 sm(c + .16f, c + .02f, m1); // how close to a cliff: crags and fallen blocks gather there
    float rock = mesa + L_ROCK * L_SCALE * .1f * sq(ridged(wx * .012f * S, wz * .012f * S, 4)) +
                 2.0f * L_SCALE * (fbm2(wx * .021f * S, wz * .021f * S, 4) - .5f) +
                 CRAG * L_SCALE * (.25f + edge) * (cr - .35f) +
                 CRAG * .5f * L_SCALE * sq(sm(.55f, .8f, ridged(wx * .11f * S + 1, wz * .11f * S + 4, 3))) *
                     (.3f + edge);
    float m = MTN ? MTN(x, z) : 0;
    float mt = 0;
    if (m > 0) {
        float r1 = eroded(wx * .00042f + 4, wz * .00042f + 1, 9);
        float r2 = ridged(wx * .0011f + 8, wz * .0011f + 3, 6);
        mt = m * (L_MBASE + L_MTN * (r1 * .8f + r2 * .28f * r1)) + m * m * L_MBASE;
        if (L_STRATA > 0) mt = mixf(mt, strata(mt, x, z, 11 * L_SCALE, L_STRATA), sm(2, 14, mt));
    }
    // Fluted runnels between the ledges and the river.
    float spur = ridged(wx * .007f * S + 3, wz * .013f * S + 4, 5);
    rock += L_SCALE * (20 * sq(spur) + 6 * cr * spur);
    return fl + (rock + mt) * sm(0, .5f, open) * (.6f + .4f * open);
}
// far and fine detail added when the map is read (the map itself is too coarse for it)
static float DET_M = 0, DET_N = 0, DET_NS = 1;
static float terr(float x, float z) {
    float h = hmap(x, z);
    if (DET_M > 0) {
        float k = sat((h - 40) / 260);
        if (k > 0) h += DET_M * k * (ridged(x * .006f + 3, z * .006f, 4) - .42f);
    }
    if (DET_N > 0) {
        float dx = x - cam.pos.x, dz = z - cam.pos.z;
        float k = sm(sq(260 * DET_NS), sq(30 * DET_NS), dx * dx + dz * dz);
        if (k > 0) {
            Cell c;
            cell_at(x, z, c);
            float g = sm(.3f, 3.f, c.d);
            if (g > 0)
                h += DET_N * k * g *
                     (fbm2(x * .9f / DET_NS, z * .9f / DET_NS, 4) - .5f +
                      .5f * sq(ridged(x * .23f / DET_NS + 5, z * .23f / DET_NS, 3)));
        }
    }
    return h;
}

// ---------- the bake
static void river_bake() {
    double t0 = omp_get_wtime();
    size_t N = (size_t)MU * MV;
    cells.assign(N, Cell{});
    Hm.assign(N, 0);
    // streams sorted into buckets, each stream piece in every bucket it can reach
    float x0 = 1e30f, x1 = -1e30f, z0 = 1e30f, z1 = -1e30f, hwmax = 0;
    for (const Seg &s : segs) {
        x0 = fminf(x0, fminf(s.ax, s.bx));
        x1 = fmaxf(x1, fmaxf(s.ax, s.bx));
        z0 = fminf(z0, fminf(s.az, s.bz));
        z1 = fmaxf(z1, fmaxf(s.az, s.bz));
        hwmax = fmaxf(hwmax, fmaxf(s.ha, s.hb));
    }
    float pad = RS + hwmax + 1;
    x0 -= pad;
    x1 += pad;
    z0 -= pad;
    z1 += pad;
    float B = fmaxf(RS * .5f, fmaxf(x1 - x0, z1 - z0) / 1600.f);
    int nx = (int)ceilf((x1 - x0) / B), nz = (int)ceilf((z1 - z0) / B);
    std::vector<int> cnt((size_t)nx * nz + 1, 0);
    std::vector<int> items;
    auto each = [&](bool fill) {
        for (size_t k = 0; k < segs.size(); k++) {
            const Seg &s = segs[k];
            float R = RS + fmaxf(s.ha, s.hb);
            int i0 = std::max(0, (int)((fminf(s.ax, s.bx) - R - x0) / B)),
                i1 = std::min(nx - 1, (int)((fmaxf(s.ax, s.bx) + R - x0) / B)),
                j0 = std::max(0, (int)((fminf(s.az, s.bz) - R - z0) / B)),
                j1 = std::min(nz - 1, (int)((fmaxf(s.az, s.bz) + R - z0) / B));
            for (int j = j0; j <= j1; j++)
                for (int i = i0; i <= i1; i++) {
                    if (fill)
                        items[--cnt[(size_t)j * nx + i]] = (int)k;
                    else
                        cnt[(size_t)j * nx + i]++;
                }
        }
    };
    each(false);
    for (size_t k = 1; k < cnt.size(); k++)
        cnt[k] += cnt[k - 1];
    items.resize(cnt.back());
    each(true);
    std::vector<std::vector<int>> fb((size_t)nx * nz);
    for (size_t k = 0; k < forks.size(); k++) {
        const Fork &f = forks[k];
        float R = (f.w * 1.6f + 6) * 3;
        int i0 = std::max(0, (int)((f.x - R - x0) / B)), i1 = std::min(nx - 1, (int)((f.x + R - x0) / B)),
            j0 = std::max(0, (int)((f.z - R - z0) / B)), j1 = std::min(nz - 1, (int)((f.z + R - z0) / B));
        for (int j = j0; j <= j1; j++)
            for (int i = i0; i <= i1; i++)
                fb[(size_t)j * nx + i].push_back((int)k);
    }
    float hmax = -1e30f;
#pragma omp parallel for schedule(dynamic, 16) reduction(max : hmax)
    for (int j = 0; j < MV; j++)
        for (int i = 0; i < MU; i++) {
            float x, z;
            g2w(i, j, x, z);
            Cell c{};
            c.d = RS;
            c.live = 1;
            V3 en = {0, 0, 0};
            float ex = 0, ez = 0, wsum = 0;
            float spray = 0;
            int bi = (int)((x - x0) / B), bj = (int)((z - z0) / B);
            if (bi >= 0 && bj >= 0 && bi < nx && bj < nz) {
                size_t b = (size_t)bj * nx + bi;
                for (int q = cnt[b]; q < cnt[b + 1]; q++) {
                    const Seg &s = segs[items[q]];
                    float vx = s.bx - s.ax, vz = s.bz - s.az, px = x - s.ax, pz = z - s.az;
                    float L2 = vx * vx + vz * vz + 1e-6f;
                    float t = sat((px * vx + pz * vz) / L2);
                    float qx = px - vx * t, qz = pz - vz * t;
                    float r2 = qx * qx + qz * qz;
                    float r = sqrtf(r2);
                    float hw = mixf(s.ha, s.hb, t);
                    float d = r - hw;
                    if (d < c.d) {
                        c.d = d;
                        c.s = mixf(s.sa, s.sb, t);
                        c.lat = (vx * pz - vz * px > 0 ? r : -r);
                        c.hw = hw;
                        c.live = s.live;
                        c.col = mix(s.ca, s.cb, t);
                    }
                    if (s.live > 0 && r < RS) {
                        float L = sqrtf(L2);
                        float e = fmaxf(d, 0);
                        float win = sq(1 - sq(r / RS));
                        float w = L * sqrtf(hw) * win / (e * e + LIGHT_E * (1 + .1f * hw)) * s.live;
                        en += mix(s.ca, s.cb, t) * w;
                        if (r > 1e-3f) {
                            ex -= qx / r * w;
                            ez -= qz / r * w;
                        }
                        wsum += w;
                    }
                }
            }
            if (bi >= 0 && bj >= 0 && bi < nx && bj < nz)
                for (int fi : fb[(size_t)bj * nx + bi]) {
                    const Fork &f = forks[fi];
                    float dx = x - f.x, dz = z - f.z;
                    float R = f.w * 1.6f + 6;
                    float r2 = (dx * dx + dz * dz) / (R * R);
                    if (r2 < 9) spray += expf(-r2 * 1.2f);
                }
            c.en = en;
            c.spray = spray;
            if (wsum > 0) {
                c.ex = ex / wsum;
                c.ez = ez / wsum;
            }
            if (CELL_FIX) CELL_FIX(x, z, c);
            // the land, and the bed cut into it
            float fl = floor_y(x, z);
            float h;
            float fall = EXTENT ? EXTENT(x, z) : 1;
            float level = LEVEL ? LEVEL(x, z) : 0;
            if (c.d < RS && fabsf(c.d) < 10 && BANK_NOISE > 0) {
                float K = fminf(1, c.hw * .18f) * sm(10, 3, fabsf(c.d)) * BANK_NOISE;
                c.d += K * (2.4f * (fbm2(x * .14f, z * .14f, 4) - .46f) +
                            .6f * (fbm2(x * .64f, z * .64f, 3) - .45f));
            }
            if (c.d < RS) {
                // Relax the bank profile away from the shore. Two channels sharing
                // a ridge should not carve a step where their distances agree.
                float gauge = mixf(c.hw, 9.f, sm(0, 22, c.d));
                float D = fminf(DEPTH_K * powf(gauge, .8f) + .5f, DEPTH_MAX);
                float wl = WATER_LEVEL;
                c.wl = wl;
                if (c.d <= 0)
                    h = wl + (WAVES ? WAVES(x, z, c) : 0);
                else {
                    float nb = fbm2(x * .03f / L_SCALE + 5, z * .03f / L_SCALE, 3);
                    float BW = (D * (.7f + 3.2f * sq(nb) * 1.6f) + 1.2f) * BANK_K;
                    float open = sm(BW * .5f, BW + OPEN_R, c.d);
                    float hb = land(x, z, open);
                    hb += L_SCALE *
                          (1.9f * ridged(x * .175f / L_SCALE, z * .175f / L_SCALE, 3) +
                           5.0f * sq(ridged(x * .048f / L_SCALE, z * .061f / L_SCALE, 4))) *
                          sm(0, 3, c.d) * sm(RS, RS * .72f, c.d);
                    float k = sm(0, BW, c.d);
                    k = powf(k, .6f);
                    h = mixf(wl, hb, k);
                    // ledges where the bank is rock
                    float led = sm(.5f, .7f, fbm2(x * .012f / L_SCALE, z * .012f / L_SCALE + 4, 3));
                    float hh = h - wl;
                    float T = fmaxf(1.2f, D * .34f);
                    float q = hh / T + .6f * fbm2(x * .05f, z * .05f, 2);
                    h += led * (floorf(q) + sm(.35f, .9f, fr(q)) - q) * T * sm(BW * 1.6f, BW * .3f, c.d) * .8f;
                    if (LAND_ADD) h += LAND_ADD(x, z, c.d);
                    if (h < wl + .02f) h = wl + .02f + .3f * sm(0, 2, c.d);
                }
            } else {
                c.wl = fl - 1;
                h = land(x, z, 1);
                if (LAND_ADD) h += LAND_ADD(x, z, c.d);
            }
            if (fall < 1) {
                // At the head of the plain the channels narrow into shallow washes.
                h = mixf(land(x, z, 1), h, fall);
                c.en *= fall;
                c.d = mixf(RS, c.d, sm(0, .42f, fall));
            }
            c.wl += level;
            h += level;
            size_t p = (size_t)j * MU + i;
            cells[p] = c;
            Hm[p] = h;
            hmax = fmaxf(hmax, h);
        }
    GROUND_MAX = hmax + DET_M * .6f + DET_N + 2;
    fprintf(stderr, "river: %zu pieces, %zu forks, map %dx%d, top %.0f m, bake %.1fs\n", segs.size(),
            forks.size(), MU, MV, hmax, omp_get_wtime() - t0);
}

// ---------- the look of land and water
static float W_CORE = 1.0f, W_TS = 1, W_CLOSE0 = 60, W_CLOSE1 = 260, W_CLOSEG = 1, W_GAIN = 1, W_FAR0 = 1800,
             W_FAR1 = 4200;
static V3 (*CURRENT)(V3, const Cell &,
                     float) = nullptr;             // water brightness; where the streaks fade to an even glow
static float DOTS = 1, DOT_CELL = 9, DOT_NEAR = 0; // the small lights along the banks
static float SNOW_Y = 330, BED_PALE = 1;

static void (*GROUND_EXTRA)(V3, float, const Cell &, Surf &) = nullptr;
static inline V3 stream_light(const Cell &c, V3 n) { // what the streams throw on a surface that faces n
    float dl = sqrtf(c.ex * c.ex + c.ez * c.ez);
    if (lum(c.en) <= 0) return {0, 0, 0};
    float fac = .35f;
    if (dl > 1e-3f) {
        V3 l = norm(v3(c.ex, .12f * dl, c.ez));
        float nl = dot(n, l);
        fac = mixf(.35f, sat((nl + .3f) / 1.3f) * 1.25f, sat(dl * 1.2f));
    }
    return c.en * (KL * KL0 * fac);
}
// Luminous sediment at different depths. Distort the broad currents
// first, then add ripples and short, broken highlights at the crests.
static V3 current(V3 col, float u, float v, float core, V3 p, float spray) {
    float shear = fbm2(u * .17f + 8, v * .036f, 4) - .46f;
    u += 2.4f * shear + .55f * (fbm2(u * .66f, v * .085f, 3) - .45f);
    float roll = fbm2(u * .38f, v * .033f + 8, 5);
    float thread = fbm2(u * 1.37f + 10, v * .105f + 1, 4);
    float crest = fbm2(u * 3 + 2, v * .53f + 19, 3);
    float chop = fbm2(p.x * .48f + 3, p.z * .48f + 7, 4);
    float fast = sm(.35f, .76f, roll + .32f * (thread - .45f));
    float light = sm(.48f, .82f, thread + .5f * (roll - .45f));
    float foam = sm(.48f, .78f, chop + .18f * shear) * sat(.62f * spray + .45f * (1 - core));
    float glint = sq(sm(.54f, .84f, crest + chop * .32f)) * light;
    V3 body = mix(col * col, col, .33f);
    return (body * (.32f + 2.25f * fast) + col * (1.25f * light + .25f) +
            mix(col, BRIGHT_FOREGROUND, .72f) * (.9f * light * light + 3.8f * glint + 2.1f * foam)) *
           (.68f + .48f * core);
}
static void ground(V3 p, float dist, Surf &s) {
    Cell c;
    cell_at(p.x, p.z, c);
    float fw = dist * PXK;
    float S = 1 / L_SCALE;
    float g = fbm2(p.x * .01f * S, p.z * .01f * S, 4), g2 = fbm2(p.x * .08f * S, p.z * .08f * S, 3),
          g3 = fbm2(p.x * .7f, p.z * .7f, 3);
    float sl = 1 - s.n.y;
    float fine = sm(.5f, .08f, fw);
    g3 = mixf(.5f, g3, fine);
    // soil, rock where it is steep, bands of strata in the rock, snow up high, pale silt by the water
    float patch = sm(.3f, .7f, fbm2(p.x * .004f * S + 3, p.z * .004f * S, 4));
    V3 soil = mix(MUTED, DFG, .2f + .5f * g) * (.30f + .3f * g2) * (1 - .5f * patch) * (.75f + .5f * g3);
    float band = fbm2(p.x * .003f + 1, (p.y + 6 * g2) * .55f, 2);
    V3 rock = mix(mix(MUTED, DFG, .65f), mix(DFG, MAGENTA, .25f), sm(.4f, .6f, band)) * (.42f + .5f * g2) *
              (.7f + .6f * g3);
    V3 a = mix(soil, rock, sm(.10f, .28f, sl + .1f * (g2 - .5f)));
    V3 snow = mix(FG, BRIGHT_FOREGROUND, .5f) * .78f;
    a = mix(a, snow, sm(SNOW_Y, SNOW_Y + 190, p.y + 90 * g) * sm(.6f, .32f, sl));
    float wet = sm(5, 0.f, c.d) * sm(c.wl + 2.5f, c.wl + .2f, p.y);
    if (c.d < RS * .6f) {
        float silt = sm(14 + 20 * g, 2, c.d) * sm(.25f, .05f, sl);
        a = mix(a, mix(DFG, FG, .35f) * (.30f + .2f * g3), silt * .6f * BED_PALE);
    }
    a = a * (1 - .55f * wet);
    s.rough = mixf(.85f, .47f, wet);
    s.refl = mixf(.01f, .06f, wet);
    // fine grain in the surface normal
    { // grain in the surface: cracked rock at two sizes, each fading out before it would be finer than a pixel
        float rk = .25f + sm(.06f, .3f, sl);
        V3 bn = {0, 0, 0};
        float cav = 0;
        for (int o = 0; o < 2; o++) {
            float f = (o ? 1.9f : .42f) * S, amp = (o ? .5f : .9f);
            float k = sm(.5f / f, .12f / f, fw);
            if (k <= 0) continue;
            float e = .18f / f;
            float rx = (.83f * p.x - .56f * p.z) * f + o * 9 + 2.2f * g2,
                  rz = (.56f * p.x + .83f * p.z) * f + 2.2f * g;
            float b0 = ridged(rx, rz, 3), bx = ridged(rx + .83f * e * f, rz + .56f * e * f, 3),
                  bz = ridged(rx - .56f * e * f, rz + .83f * e * f, 3);
            bn += v3(b0 - bx, 0, b0 - bz) * (amp * k / (e * f));
            cav += k * amp * (b0 - .42f);
        }
        s.n = norm(s.n + bn * (.28f * rk));
        a = a * sat(1 + .9f * cav * rk);
        // thin beds showing in the steep faces
        float bk = sm(.4f, .1f, fw);
        if (bk > 0 && sl > .08f) {
            float q = (p.y + 2.2f * g2 * L_SCALE + 7 * g * L_SCALE + .4f * g3 * L_SCALE) * 1.1f * S;
            float jq = h1((uint32_t)(int)floorf(q) * 2654435761u + 17u);
            float ln = mixf(1, sm(.0f, .2f, fabsf(fr(q) - .5f)), sm(.35f, .6f, jq)) *
                       sm(.0f, .3f, fabsf(fr(q * .37f + .2f) - .5f));
            a = a * mixf(1, .72f + .28f * ln,
                         bk * sm(.12f, .4f, sl) *
                             sm(.35f, .6f, fbm2(p.x * .05f * S + 3, p.z * .05f * S, 2) + .3f * sl));
        }
        s.alb = a;
    }
    float aa = sm(fw, -fw, c.d);
    float strength = EXTENT ? EXTENT(p.x, p.z) : 1;
    aa *= strength;
    bool dead = c.live < .5f;
    if (aa > 0 && !dead) { // the water itself: light, brighter down the middle, streaked along the flow
        float hw = fmaxf(c.hw, .5f), core = sm(.3f, -fminf(6.f, hw * .60f), c.d);
        float close = sm(W_CLOSE1, W_CLOSE0, dist);
        float k = sm(W_FAR1, W_FAR0, dist);
        float silk = 1;
        if (k > 0) silk = mixf(1, .56f + 1.9f * sq(fbm2(c.lat * .52f + 31, c.s * .035f, 4)), k);
        V3 e = (c.col * (1.35f + core) + mix(FG, c.col, .3f) * (W_CORE * core * core)) * silk;
        if (close > 0) {
            V3 moving =
                CURRENT ? CURRENT(p, c, dist) : current(c.col, c.lat * W_TS, c.s * W_TS, core, p, c.spray);
            e = mix(e, moving * W_CLOSEG, close);
        }
        e *= W_GAIN;
        s.emis = e * aa;
        s.alb = a * (1 - aa);
        s.refl = 0;
        s.rough = .9f;
        s.n = mix(s.n, v3(0, 1, 0), aa);
    } else if (dead &&
               c.d < 1.5f) { // a bed gone dark: pale cracked silt, and here and there a last dim red pool
        float cr = 1 - fabsf(2 * fbm2(p.x * .35f, p.z * .35f, 3) - 1);
        float crack = sm(.86f, .97f, cr) * fine;
        V3 bed = mix(DFG, FG, .6f) * (.55f + .25f * g3) * (1 - .6f * crack) * BED_PALE;
        float k = sm(1.5f, -.5f, c.d);
        s.alb = mix(s.alb, bed, k);
        s.rough = .9f;
        s.refl = .01f;
        float pool = sm(.61f, .69f, fbm2(c.lat * .05f + 5, c.s * .006f, 3)) *
                     sm(0, -fminf(3.f, c.hw * .5f), c.d) * sm(2600, 900, dist);
        s.emis = bed * (.108f * k * strength) + RED * RED * (.38f * pool * (.35f + g2));
        s.alb = s.alb * (1 - .6f * pool);
    }
    // the light the streams throw on the land around them
    float land_k = 1 - aa * (dead ? 0 : 1);
    if (land_k > 0) s.emis += s.alb * stream_light(c, s.n) * land_k;
    // a thin bright line where water touches the bank
    if (!dead && c.d > 0 && c.d < 6) {
        float rim = expf(-c.d / fmaxf(.5f, fw * 1.2f)) * .35f;
        s.emis += mix(c.col, FG, .3f) * (rim * (.5f + g2) * W_GAIN * strength * sm(c.wl + 3, c.wl, p.y));
    }
    // small lights along the streams: whatever lives off them
    if (DOTS > 0 && c.d > 3 && c.d < RS && c.live > .5f && sl < .12f && dist > DOT_NEAR) {
        float cs = DOT_CELL;
        int ci = floorf(p.x / cs), cj = floorf(p.z / cs);
        float h = h2(ci, cj);
        float vil = .35f + 2.4f * sm(.5f, .72f, fbm2(p.x * .0045f * S + 7, p.z * .0045f * S + 1, 3));
        if (h < .07f * DOTS * vil * expf(-c.d / (RS * .42f))) {
            float ox = (ci + .25f + .5f * h2(ci + 7, cj)) * cs, oz = (cj + .25f + .5f * h2(ci, cj + 7)) * cs;
            float r0 = cs * .1f;
            float r = fmaxf(r0, fw * .9f);
            float dd = sqrtf(sq(p.x - ox) + sq(p.z - oz));
            float k = sm(r, r * .4f, dd) * sq(r0 / r) * (r > r0 ? 1.6f : 1);
            float hh = h2(ci + 3, cj + 5);
            s.emis += mix(mix(c.col, FG, .55f), BYEL, hh < .35f ? .7f : 0.f) * (26 * k);
        }
    }
    if (GROUND_EXTRA) GROUND_EXTRA(p, dist, c, s);
}
// rocks, trees and other solids standing in the valley take the streams' light too
static void river_surf(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == M_GLOW) return;
    pass_surf(pr, h, p, rd, dist, s);
    Cell c;
    cell_at(p.x, p.z, c);
    V3 n = s.n;
    if (dot(n, rd) > 0) n = -n;
    float up = sat(1 - (p.y - c.wl) / 60.f);
    s.emis += s.alb * stream_light(c, n) * up;
}

// ---------- mist over the water, spray at the forks
static float MIST_K = .005f, MIST_FAR = 4000, MIST_TOP = 70, SPRAY_K = .02f;
static float WL_LO = -40, WL_HI = 40;
static float mist(V3 p, V3 &e) {
    Cell c;
    cell_at(p.x, p.z, c);
    if (c.d > 40 && c.spray < .02f) return 0;
    float h = p.y - c.wl;
    if (h < 0 || h > MIST_TOP) return 0;
    if (c.live < .5f && c.spray < .02f) return 0;
    float n = fbm3(v3(p.x * .012f / L_SCALE, p.y * .03f / L_SCALE, p.z * .012f / L_SCALE), 3);
    float k =
        c.live * expf(-fmaxf(c.d, 0) / (34.f * L_SCALE)) * expf(-h / (15.f * L_SCALE)) * sm(.25f, .7f, n);
    float sp = c.spray > 0
                   ? c.spray * expf(-h / (22.f * L_SCALE)) *
                         sm(.2f, .65f,
                            fbm3(v3(p.x * .03f / L_SCALE, p.y * .05f / L_SCALE - 3, p.z * .03f / L_SCALE), 3))
                   : 0;
    float dx = p.x - cam.pos.x, dz = p.z - cam.pos.z;
    float fade = sm(sq(MIST_FAR * .9f), sq(MIST_FAR * .45f), dx * dx + dz * dz);
    e = (c.col * (MIST_K * k) + mix(c.col, FG, .6f) * (SPRAY_K * sp)) * fade;
    return 0;
}
static bool mist_range(V3 o, V3 d, float &a, float &b) {
    float y0 = WL_LO - 2, y1 = WL_HI + MIST_TOP;
    if (fabsf(d.y) < 1e-6f) {
        if (o.y < y0 || o.y > y1) return false;
        a = 0;
        b = MIST_FAR;
        return true;
    }
    float ta = (y0 - o.y) / d.y, tb = (y1 - o.y) / d.y;
    if (ta > tb) std::swap(ta, tb);
    a = fmaxf(ta, 0);
    b = fminf(tb, MIST_FAR);
    return b > a;
}

// what every Fork scene starts from
static bool DBG_NOSUN = false;
static void river_init() {
    pass_init();
    USER_SURF = river_surf;
    GROUND_USER = ground;
    GROUND_Y = terr;
    EMIT = mist;
    EMIT_RANGE = mist_range;
    EMIT_STEPS = 12;
    if (getenv("NOMIST")) EMIT = nullptr;
    DBG_NOSUN = getenv("NOSUN") != 0;
    if (getenv("KL")) KL0 = atof(getenv("KL"));
    FOG_S = .00010f;
    FOG_H = 500;
    TOP_CALM = .4f;
    BLOOM = 1.0f;
    VOL_NEAR = 5;
    VOL_FAR = 40000;
    T_FAR = 24000;
    AO_DIST = 30;
    GSHADOW_FAR = 2500;
    GITER = 3600;
    GSTEP = .005f;
    DUSK = .14f;
    GLOW_DIR = norm(v3(0, 0, -1));
    CLOUDS = .55f;
    STARS = 1.2f;
    HILLS = 1.45f;
    MILKY = .9f;
    CITY_GLOW = .8f;
    AMB_SKY = mix(LBG, BLUE, .4f) * .16f;
    AMB_GND = mix(BG, BLUE, .3f) * .02f;
    FOG_AMB = mix(mix(LBG, BLUE, .4f), MAGENTA, .25f) * .06f;
    FOG_ALB = mix(FG, BBLU, .3f);
    SUN_ON = true;
    SUN_COL = mix(BLUE, FG, .4f) * 1.5f;
    SUN_SOFT = .012f;
    WHITE_TINT = BRIGHT_FOREGROUND * 1.22f;
    SKY_USER = [](V3 d, V3 c) {
        float y = fmaxf(d.y, 0);
        return c + mix(MAGENTA, BLUE, .5f) * (.16f * expf(-y * 16.f)) +
               mix(BRED, BMAG, .5f) * (.10f * expf(-y * 40.f));
    };
}
// sets the moon in the sky and its light on the land from one direction
static void moon(V3 dir, float size = .013f, float light = 1.5f) {
    MOON_DIR = norm(dir);
    MOON_R = size;
    SUN_DIR = MOON_DIR;
    SUN_COL = mix(BLUE, FG, .4f) * light;
    if (DBG_NOSUN) SUN_ON = false;
}
// the map resolution follows the picture width (argv is not seen here, so the build passes it in)
#ifndef MAPRES
#define MAPRES 4608
#endif

static void release_scene() {
    std::vector<Cell>().swap(cells);
    std::vector<float>().swap(Hm);
    std::vector<Prim>().swap(prims);
    std::vector<Seg>().swap(segs);
    std::vector<Node>().swap(nodes);
}

// Colonies of firs favour sheltered hollows.
static void forest(int seed, int limit, float near, float far, float h, float density) {
    Rng R{(uint32_t)seed};
    for (int k = 0, made = 0; k < limit * 10 && made < limit; k++) {
        float d = near + (far - near) * R.f(), x = cam.pos.x + (R.f() - .5f) * 1.65f * (MMODE ? far : d);
        float z = cam.pos.z - d;
        Cell c;
        cell_at(x, z, c);
        if (c.d < 3) continue;
        float g = fbm2(x * .009f + 13, z * .009f, 4);
        if (g < density || R.f() > sm(density, density + .15f, g) + .08f) continue;
        float y = terr(x, z);
        if (fabsf(terr(x + 2, z) - y) + fabsf(terr(x, z - 2) - y) > 1.7f) continue;
        pine(v3(x, y - .3f, z), h * (.42f + .74f * R.f()), k, 0, false);
        made++;
    }
}
