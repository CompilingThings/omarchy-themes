// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A strip of terrain is sampled in perspective coordinates. Store a pair
// of running horizons for every strip, so rays can skip entire hidden slopes.
namespace route {
struct Relief {
    float h, nx, nz, occlusion;
};
struct Span {
    float left, right;
    int row;
};
struct Hit {
    V p, normal;
    float ao;
};
static std::vector<Relief> grid;
static std::vector<float> depths;
static std::vector<std::vector<Span>> spans;
static int nx, nz;
constexpr float left = -.892f, right = .892f;

void survey(float nearZ, float farZ) {
    nx = std::max(2400, width * 3 / 2);
    nz = std::max(1500, height * 3 / 2);
    grid.resize((nx + 1) * (nz + 1));
    spans.resize(nx);
    depths.resize(nz + 1);
    for (int j = 0; j <= nz; j++)
        depths[j] = nearZ * powf(farZ / nearZ, float(j) / nz);
    float dx = (right - left) / (lens * nx);
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j <= nz; j++) {
        float z = depths[j];
        for (int i = 0; i <= nx; i++) {
            float x = z * (left / lens + dx * i);
            grid[i + (nx + 1) * j].h = elevation(x, z);
        }
    }
#pragma omp parallel for
    for (int j = 0; j <= nz; j++) {
        float z = depths[j];
        float dz = depths[std::min(j + 1, nz)] - depths[std::max(j - 1, 0)];
        for (int i = 0; i <= nx; i++) {
            Relief *p = &grid[i + (nx + 1) * j];
            float sx = (p[i < nx].h - p[-(i > 0)].h) / (2 * z * dx);
            float sy =
                (p[(j < nz) * (nx + 1)].h - p[-(j > 0) * (nx + 1)].h) / dz - sx * (left / lens + dx * i);
            p->nx = -sx;
            p->nz = -sy;
            // Sample opposing horizons in two directions at logarithmic intervals.
            float occ = 0;
            for (int d = 2; d <= 128; d *= 4) {
                float a = p[std::min(d, nx - i)].h + p[-std::min(d, i)].h;
                float b = p[(nx + 1) * std::min(d, nz - j)].h + p[-(nx + 1) * std::min(d, j)].h;
                occ += sat((a - 2 * p->h) / (z * dx * d)) + sat(2 * (b - 2 * p->h) / (dz * d));
            }
            p->occlusion = expf(-.36f * occ);
        }
    }
#pragma omp parallel for
    for (int i = 0; i < nx; i++) {
        auto &column = spans[i];
        float a = -1000, b = -1000;
        for (int j = 0; j <= nz; j++) {
            Relief *p = &grid[i + j * (nx + 1)];
            float k = lens / depths[j];
            float l = skyline + (p[0].h - eye) * k, r = skyline + (p[1].h - eye) * k;
            if (j > 0 && (l > a || r > b)) column.push_back({fmaxf(l, a), fmaxf(r, b), j});
            a = fmaxf(a, l);
            b = fmaxf(b, r);
        }
    }
}

inline bool trace(float x, float y, Hit &hit) {
    float f = (x - left) * (nx / (right - left));
    int i = int(f);
    float a = f - i;
    auto &column = spans[i];
    int lo = 0, hi = int(column.size());
    while (lo < hi) {
        int m = (lo + hi) >> 1;
        if (mix(column[m].left, column[m].right, a) < y)
            lo = m + 1;
        else
            hi = m;
    }
    for (int k = lo; k < int(column.size()); k++) {
        int j = column[k].row;
        const Relief *b = &grid[i + j * (nx + 1)], *c = b - (nx + 1);
        float z1 = depths[j], z0 = depths[j - 1];
        float v = (y - skyline) / lens;
        float dh = mix(b->h, b[1].h, a) - eye - v * z1;
        if (dh < 0) continue;
        float dl = mix(c->h, c[1].h, a) - eye - v * z0;
        float t = sat(-dl / fmaxf(dh - dl, 1e-8f));
        float z = mix(z0, z1, t);
        hit.p = {x * z / lens, eye + v * z, z};
        auto interp = [&](float Relief::*q) {
            return mix(mix(c[0].*q, c[1].*q, a), mix(b[0].*q, b[1].*q, a), t);
        };
        hit.normal = norm({interp(&Relief::nx), 1, interp(&Relief::nz)});
        hit.ao = interp(&Relief::occlusion);
        return true;
    }
    return false;
}

// Capsule splines for roadside details. The 3D endpoints project to
// screen tiles, keeping the cost independent of the full object count.
struct Stem {
    V p, d, color;
    float w, dw, inv, relief;
};
constexpr int tilesX = 180, tilesY = 100;
static std::vector<Stem> pieces[tilesY][tilesX];
inline V project(V p) { return {lens * p.x / p.z, skyline + lens * (p.y - eye) / p.z, p.z}; }
void stem(V p, V q, float w, float e, V color, float relief = 0) {
    if (p.z <= 0 || q.z <= 0) return;
    V a = project(p), b = project(q);
    w *= lens / p.z;
    e *= lens / q.z;
    float r = fmaxf(w, e);
    int x0 = int((fminf(a.x, b.x) - r + .9f) * 100);
    int x1 = int((fmaxf(a.x, b.x) + r + .9f) * 100);
    int y0 = int((fminf(a.y, b.y) - r + .5f) * 100);
    int y1 = int((fmaxf(a.y, b.y) + r + .5f) * 100);
    Stem g = {a, b - a, color, w, e - w, 1 / fmaxf(1e-14f, sq(b.x - a.x) + sq(b.y - a.y)), relief};
    for (int i = std::max(0, x0); i <= std::min(x1, tilesX - 1); i++)
        for (int j = std::max(0, y0); j <= std::min(y1, tilesY - 1); j++)
            pieces[j][i].push_back(g);
}
inline bool details(float x, float y, float &depth, V &light) {
    bool any = false;
    auto &tile = pieces[std::min(99, int((y + .5f) * 100))][int((x + .9f) * 100)];
    for (const auto &g : tile) {
        float u = x - g.p.x, v = y - g.p.y;
        float s = sat((u * g.d.x + v * g.d.y) * g.inv);
        float d2 = sq(u - s * g.d.x) + sq(v - s * g.d.y), r = g.w + g.dw * s;
        if (d2 >= r * r) continue;
        float radial = sqrtf(1 - d2 / sq(r));
        float z = g.p.z * (g.p.z + g.d.z) / (g.p.z + (1 - s) * g.d.z) * (1 - r * radial / lens);
        if (z >= depth) continue;
        depth = z;
        light = g.color;
#ifdef RIBBED_STEMS
        if (g.relief > 1) {
            float a = (u - s * g.d.x) / r, b = (v - s * g.d.y) / r;
            float flank = (a * g.d.y - b * g.d.x) * sqrtf(g.inv);
            light = ribbedStem(light, x, y, z, a, b, radial, flank);
            any = true;
            continue;
        }
#endif
        if (g.relief > 0)
            light += g.relief * (.008f * CYAN * radial + ORANGE * (.2f * sm(.42f, .03f, radial)));
        if (g.relief < 0) {
            // Reflect a strip of horizon and the cold sky in turned metal.
            float nx = (u - s * g.d.x) / r, ny = (v - s * g.d.y) / r;
            float inward = x < .18f ? nx : -nx;
            float sky = sat(.56f + ny * .67f + .33f * inward);
            float spec = expf(-sq((inward - .86f) / .094f));
            light *= .24f + sky * .94f;
            light -= g.relief *
                     (CYAN * (sq(sky) * .046f) + ORANGE * (spec * .092f + sm(.41f, .03f, radial) * .072f));
        }
        any = true;
    }
    return any;
}

inline float grit(float x, float z, float footprint) {
    // Granules at four scales, with footprint filtering near the horizon.
    float a = .32f * (n2(x * 8 + z * 4, z * 8 - x * 4) - .5f);
    if (footprint < .05f) a += .46f * sm(.05f, .017f, footprint) * (n2(x * 27, z * 27) - .5f);
    if (footprint < .016f)
        a += .58f * sm(.016f, .006f, footprint) * (n2(x * 85 - z * 33, z * 85 + x * 33) - .5f);
    if (footprint < .006f)
        a += .56f * sm(.006f, .002f, footprint) * (n2(x * 214 + z * 111, z * 214 - x * 111) - .5f);
    return a;
}
} // namespace route
