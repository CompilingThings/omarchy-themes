// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// An arête runs from the summit down the spur. The circumferential
// edges are sliced at common world elevations to join the contours.
namespace ridge {
constexpr float focal = 1.17f, level = .016f;
const V eye(0, 2.68f, 0);
constexpr float sx = -.278f, sy = .143f, radius = .0696f;
const V sun = norm(V(sx, sy - level, focal));

struct Vertex {
    V p;
    float flare;
};
struct Face {
    int a, b, c;
    V n, altitude, crest;
    float emitter;
};
struct Triangle {
    V p, u, v, mid;
    int id;
};
std::vector<Vertex> points;
std::vector<Face> sheet;
std::vector<Triangle> tri;
int vertex(V p, float flare = 0) {
    int i = points.size();
    points.push_back({p, flare});
    return i;
}
void panel(int a, int b, int c, V ridges, float power) {
    V p = points[a].p, q = points[b].p, r = points[c].p;
    V n = cross(q - p, r - p);
    float area = len(n);
    if (area < 1.e-7f) return;
    n /= area;
    if (dot(n, p - eye) > 0) n = -n;
    int id = sheet.size();
    sheet.push_back({a, b, c, n, V(area) / V(len(r - q), len(r - p), len(q - p)), ridges, power});
    tri.push_back({p, q - p, r - p, (p + q + r) / 3, id});
}

// Join a surveyed ridge to its talus apron. Every point is specified
// by bearing, elevation on the film, depth, and the direction of its spur.
// The crest and the long ribs carry filament lighting down the folds.
struct Crown {
    float x, y, z, fork;
};
constexpr Crown divide[] = {
    {-1.33f, .231f, 11, 0},          {-.937f, .154f, 11, -.01f},       {-.846f, .134f, 10.55f, -.06f},
    {-.787f, .183f, 10.67f, .01f},   {-.746f, .17f, 10.8f, .04f},      {-.663f, .212f, 10.29f, .07f},
    {-.638f, .186f, 10.61f, .04f},   {-.612f, .184f, 10.96f, .027f},   {-.577f, .143f, 11.12f, .041f},
    {-.542f, .108f, 10.92f, .067f},  {-.501f, .078f, 11.59f, .087f},   {-.465f, .09f, 11.8f, .083f},
    {-.416f, .013f, 15.25f, .061f},  {-.346f, -.044f, 18.86f, .041f},  {-.293f, -.076f, 20.01f, .01f},
    {-.219f, -.061f, 18.8f, -.017f}, {-.165f, -.018f, 16.58f, -.012f}, {-.118f, .008f, 14.82f, -.078f},
    {-.066f, .029f, 13.6f, -.068f},  {-.041f, .079f, 12.77f, -.068f},  {.013f, .126f, 11.17f, -.104f},
    {.08f, .199f, 10.35f, -.133f},   {.112f, .202f, 10.79f, -.09f},    {.165f, .227f, 10.14f, -.107f},
    {.19f, .268f, 9.45f, -.106f},    {.23f, .279f, 9.74f, -.063f},     {.269f, .341f, 9.32f, -.06f},
    {.283f, .338f, 9.29f, -.035f},   {.309f, .29f, 9.85f, -.014f},     {.36f, .246f, 10.55f, -.007f},
    {.401f, .235f, 10.42f, .014f},   {.432f, .26f, 10.19f, .074f},     {.464f, .214f, 10.82f, .053f},
    {.527f, .139f, 10.55f, .063f},   {.579f, .121f, 11.13f, .037f},    {.612f, .14f, 10.84f, .053f},
    {.66f, .076f, 10.63f, .019f},    {.739f, .117f, 10.54f, .008f},    {.815f, .171f, 10.26f, .018f},
    {.853f, .149f, 10.56f, .079f},   {.949f, .206f, 10.9f, .115f},     {1.48f, .037f, 12.81f, .104f}};
constexpr Crown foot[] = {
    {-1.25f, .25f, 5.68f, 0},       {-.928f, .153f, 5.94f, -.047f}, {-.874f, .094f, 5.92f, .047f},
    {-.819f, .068f, 6.32f, .046f},  {-.794f, .076f, 6.44f, .071f},  {-.753f, .018f, 6.18f, .076f},
    {-.693f, -.007f, 6.05f, .078f}, {-.641f, -.075f, 6.17f, .084f}, {-.566f, -.086f, 6.02f, .119f},
    {-.527f, -.135f, 6.27f, .111f}, {-.469f, -.162f, 6.11f, .073f}, {-.397f, -.257f, 6.24f, .108f},
    {-.325f, -.277f, 6.49f, .131f}, {-.293f, -.327f, 6.63f, .113f}, {-.169f, -.432f, 6.26f, .085f},
    {-.097f, -.471f, 6.21f, .012f}, {-.014f, -.423f, 6.35f, .015f}, {.064f, -.324f, 6.77f, -.051f},
    {.175f, -.292f, 6.57f, -.059f}, {.246f, -.218f, 6.28f, -.076f}, {.348f, -.157f, 5.94f, -.104f},
    {.383f, -.172f, 5.81f, -.087f}, {.432f, -.124f, 6.4f, -.109f},  {.529f, -.074f, 6.28f, -.062f},
    {.568f, -.012f, 5.98f, -.104f}, {.633f, -.031f, 5.75f, -.095f}, {.716f, .041f, 5.62f, -.062f},
    {.766f, .1f, 6.26f, -.101f},    {.794f, .086f, 6.08f, -.095f},  {.838f, .144f, 5.97f, -.056f},
    {.919f, .118f, 5.55f, .002f},   {1.35f, .263f, 5.21f, 0}};
void relief(const Crown *line, int count, int seed, float power, float maxStep) {
    std::vector<Crown> profile;
    for (int k = 0; k < count - 1; k++) {
        Crown a = line[k], b = line[k + 1];
        profile.push_back(a);
        int pieces = (a.x == .112f) ? 1 : int(ceilf((b.x - a.x) / maxStep));
        for (int i = 1; i < pieces; i++) {
            int id = seed + k * 171 + i;
            float t = (i + .37f * hash(id, 21) - .18f) / pieces;
            profile.push_back({mix(a.x, b.x, t), mix(a.y, b.y, t) + .026f * (hash(id, 13) - .5f),
                               mix(a.z, b.z, t) + .28f * (hash(id, 4) - .5f), mix(a.fork, b.fork, t)});
        }
    }
    profile.push_back(line[count - 1]);
    constexpr float cuts[] = {0, .094f, .247f, .404f, .611f, .813f, 1.09f};
    int n = profile.size();
    std::vector<int> prev(n), row(n);
    std::vector<float> spine(n);
    for (int i = 1; i < n - 1; i++) {
        Crown a = profile[i - 1], b = profile[i], c = profile[i + 1];
        if ((b.y > a.y && b.y > c.y) || (b.z < a.z && b.z < c.z)) spine[i] = 1;
        if (seed == 78 && b.x == .165f) spine[i] = 1;
    }
    for (int j = 0; j < int(std::size(cuts)); j++) {
        for (int i = 0; i < n; i++) {
            Crown a = profile[i];
            float t = cuts[j] + (j ? .102f * (hash(i, seed + j) - .5f) : 0);
            float flow = sinf(PI * t);
            float g = hash(i, seed + 343);
            float z = a.z * (1 - .418f * t - .046f * flow * (g * 2 - 1) -
                             .042f * flow * (hash(i + 96, seed + j) - .5f));
            float x = a.x + a.fork * t + .012f * flow * (hash(i + 33, seed + j) - .5f);
            float bank = sm(1.33f, .51f, fabsf(a.x));
            if (seed == 78 || seed == 425) x += (-.236f - a.x) * bank * t * (seed == 78 ? .55f : .39f);
            float h = eye.y + (a.y - level) * a.z / focal;
            V p(x * z / focal, h * (1 - t), z);
            // Set the two flanks of the high arête in one polished plane.
            // The bisector of the view and the low sun sets its normal.
            if (seed == 78 && a.x > .166f && a.x < .411f) {
                p.x += sm(.396f, .173f, a.x) * sm(.047f, .237f, t) * sm(.814f, .52f, t) * .065f * z / focal;
            }
            if (seed == 78 && (a.x == .112f || a.x == .165f) && j >= 2 && j <= 3) {
                V spec(.078f, .084f - level, focal);
                V n = norm(sun - norm(spec)), center = eye + spec * (6.48f / focal);
                p.z = a.x < .15f ? (j == 2 ? 8.73f : 7.95f) : (j == 2 ? 5.71f : 6.06f);
                if (a.x > .15f)
                    p.y = j == 2 ? 3.399f : 2.644f;
                else if (j == 2)
                    p.y = 3.572f;
                p.x -= dot(p - center, n) / n.x;
            }
            row[i] = vertex(p, power * spine[i] * sm(.35f, 0, t));
        }
        for (int i = 0; j && i < n - 1; i++) {
            float along = j == 1 ? 1 : 0;
            if (hash(i, seed * 17 + j) < .55f) {
                panel(prev[i], row[i], row[i + 1], V(0, 0, spine[i]), power);
                panel(prev[i], row[i + 1], prev[i + 1], V(spine[i + 1], along, 0), power);
            } else {
                panel(prev[i], row[i], prev[i + 1], V(0, along, spine[i]), power);
                panel(prev[i + 1], row[i], row[i + 1], V(0, spine[i + 1], 0), power);
            }
        }
        prev.swap(row);
    }
}
void mesh() {
    relief(divide, std::size(divide), 78, 1, .046f);
    relief(foot, std::size(foot), 425, .69f, .056f);
    for (int j = 0; j < 4; j++) {
        std::vector<Crown> line;
        for (int i = -22; i <= 22; i++) {
            float x = (i + .56f * hash(i, j)) * .062f;
            float h = -.037f + .073f * hash(i + 901, j) +
                      .132f * sm(.129f, .505f, fabsf(x - sx)) * hash(i - 112, j) -
                      .082f * sm(.27f, .51f, x);
            line.push_back({x, h + level, 20 + 7 * j + 5 * hash(i, 2 * j), .031f * (hash(i, 49) - .5f)});
        }
        relief(line.data(), line.size(), 81 + j, .04f, .033f);
    }
    int a = vertex({-48, 0, .2f}), b = vertex({48, 0, .2f}), c = vertex({48, 0, 46}),
        d = vertex({-48, 0, 46});
    panel(a, b, c, {}, 0);
    panel(a, c, d, {}, 0);
}

// Keep all coefficients of the barycentric tests hot on the primary path.
struct Projection {
    float x, y, u, v, w, r, za, zb, zc;
    int id;
};
constexpr int BX = 256, BY = 144;
std::vector<Projection> bins[BY][BX];
int col(float x) { return std::clamp(int(x * BY + BX * .5f), 0, BX - 1); }
int row(float y) { return std::clamp(int(y * BY + BY * .5f), 0, BY - 1); }
V screen(V p) { return V(p.x * focal / p.z, level + (p.y - eye.y) * focal / p.z, 1.f / p.z); }
void binsForCamera() {
    for (auto &t : tri) {
        if (dot(t.p - eye, sheet[t.id].n) >= 0) continue;
        V a = screen(t.p), b = screen(t.p + t.u), c = screen(t.p + t.v);
        V u = b - a, v = c - a;
        float det = u.x * v.y - u.y * v.x;
        if (fabsf(det) < 1.e-13f) continue;
        Projection p = {a.x, a.y, v.y / det, -v.x / det, -u.y / det, u.x / det, a.z, b.z, c.z, t.id};
        for (int j = row(std::min({a.y, b.y, c.y})); j <= row(std::max({a.y, b.y, c.y})); ++j)
            for (int i = col(std::min({a.x, b.x, c.x})); i <= col(std::max({a.x, b.x, c.x})); ++i)
                bins[j][i].push_back(p);
    }
}
struct Hit {
    float t = 1.e5f;
    int id = -1;
    V b;
};
Hit first(float x, float y) {
    Hit h;
    float best = 0;
    for (auto &p : bins[row(y)][col(x)]) {
        float i = x - p.x, j = y - p.y;
        float b = p.u * i + p.v * j, c = p.w * i + p.r * j, a = 1.f - b - c;
        if (a < -.000002f || b < -.000002f || c < -.000002f) continue;
        V k(a * p.za, b * p.zb, c * p.zc);
        float z = k.x + k.y + k.z;
        if (z > best) {
            best = z;
            h = {1.f / z, p.id, k / z};
        }
    }
    return h;
}

struct Pin {
    float x, y, size;
};
std::vector<Pin> pins[BY][BX];
void projectPins() {
    // A few hot junctions resolve the diffraction pattern. Account for
    // visibility here so the glints carry across the actual silhouette.
    for (int i = 0; i < (int)points.size(); ++i) {
        V p = points[i].p;
        float energy = (.53f + .47f * hash(i, 441)) * points[i].flare;
        if (energy < .70f) continue;
        V q = screen(p);
        if (fabsf(q.x) > .91f || fabsf(q.y) > .51f) continue;
        Hit h = first(q.x, q.y - .0003f);
        if (h.id < 0 || fabsf(h.t - p.z) > .15f) continue;
        for (int j = row(q.y - .018f); j <= row(q.y + .018f); ++j)
            for (int k = col(q.x - .03f); k <= col(q.x + .03f); ++k)
                pins[j][k].push_back({q.x, q.y, sm(.70f, .96f, energy)});
    }
}
V glints(float x, float y) {
    float flux = 0;
    for (auto &q : pins[row(y)][col(x)]) {
        float u = fabsf(x - q.x), v = fabsf(y - q.y);
        flux += q.size * (.75f * expf(-u * 254.f - v * 2690.f) + .55f * expf(-u * 3510.f - v * 397.f));
    }
    return CYAN * flux;
}
struct Node {
    V lo, hi;
    int begin, end, next;
};
std::vector<Node> tree;
void split(int l, int r) {
    int idx = tree.size();
    V lo(1.e6f), hi(-1.e6f);
    for (int i = l; i < r; ++i) {
        auto &t = tri[i];
        for (auto p : {t.p, t.p + t.u, t.p + t.v})
            for (int a = 0; a < 3; ++a) {
                lo[a] = fminf(lo[a], p[a]);
                hi[a] = fmaxf(hi[a], p[a]);
            }
    }
    tree.push_back({lo, hi, l, r, 0});
    if (r - l > 5) {
        V span = hi - lo;
        int a = span.x > span.z ? 0 : 2;
        int m = (r + l) / 2;
        std::nth_element(tri.begin() + l, tri.begin() + m, tri.begin() + r,
                         [a](const Triangle &u, const Triangle &v) { return u.mid[a] < v.mid[a]; });
        tree[idx].end = l;
        split(l, m);
        split(m, r);
    }
    tree[idx].next = tree.size();
}
Hit trace(V o, V rd, int prev) {
    Hit h;
    V d = 1.f / rd;
    for (int i = 0; i < (int)tree.size();) {
        auto &n = tree[i];
        V a = (n.lo - o) * d, b = (n.hi - o) * d;
        float l = fmaxf(fmaxf(fminf(a.x, b.x), fminf(a.y, b.y)), fmaxf(0.f, fminf(a.z, b.z)));
        float r = fminf(fminf(fmaxf(a.x, b.x), fmaxf(a.y, b.y)), fminf(h.t, fmaxf(a.z, b.z)));
        if (l > r) {
            i = n.next;
            continue;
        }
        for (int j = n.begin; j < n.end; ++j) {
            auto &t = tri[j];
            if (t.id == prev) continue;
            V p = cross(rd, t.v), s = o - t.p;
            float det = dot(t.u, p), u = dot(p, s) / det;
            if (u < 0 || u > 1) continue;
            V q = cross(s, t.u);
            float v = dot(rd, q) / det;
            if (v < 0 || v + u > 1) continue;
            float dist = dot(t.v, q) / det;
            if (dist > .00001f && dist < h.t) h = {dist, t.id, {1 - u - v, u, v}};
        }
        ++i;
    }
    return h;
}

// Shift into coordinates sheared along the centre of the solar disc.
// In each column keep the tallest blocker and the width of its penumbra.
constexpr int MX = 2048, MZ = 1536;
struct Umbra {
    float altitude, dist;
};
Umbra shadow[MZ][MX];
constexpr int CX = 320, CY = 180, CZ = 96;
V mist[CY + 1][CX + 1][CZ];
constexpr float stride = .048f;
constexpr float mx = MX / 64.f, mz = MZ / 52.f;
V sunMap(V p) {
    return {(p.x - p.z * sun.x / sun.z) * mx + MX * .5f, (p.y - p.z * sun.y / sun.z), p.z * mz};
}
void scatter() {
    for (auto &t : tri) {
        V a = sunMap(t.p), b = sunMap(t.p + t.u), c = sunMap(t.p + t.v);
        V u = b - a, v = c - a;
        float inv = 1.f / (u.x * v.z - u.z * v.x);
        int x0 = std::max(0, int(std::min({a.x, b.x, c.x}))),
            x1 = std::min(MX - 1, int(std::max({a.x, b.x, c.x})));
        int z0 = std::max(0, int(std::min({a.z, b.z, c.z}))),
            z1 = std::min(MZ - 1, int(std::max({a.z, b.z, c.z})));
        for (int j = z0; j <= z1; ++j)
            for (int i = x0; i <= x1; ++i) {
                float k = ((i - a.x) * v.z - (j - a.z) * v.x) * inv,
                      l = ((j - a.z) * u.x - (i - a.x) * u.z) * inv;
                if (k >= 0 && l >= 0 && k + l <= 1) {
                    float top = a.y + u.y * k + v.y * l;
                    if (top > shadow[j][i].altitude) shadow[j][i] = {top, j / mz};
                }
            }
    }
    for (int j = MZ - 2; j >= 0; --j)
        for (int i = 0; i < MX; ++i)
            if (shadow[j][i].altitude < shadow[j + 1][i].altitude) shadow[j][i] = shadow[j + 1][i];

// Preintegrate the aerial perspective along each line of sight. The
// three channels store transmittance, sunlit vapour and cold airlight.
#pragma omp parallel for
    for (int j = 0; j <= CY; ++j)
        for (int i = 0; i <= CX; ++i) {
            V d((i - CX * .5f) / (CY * focal), ((j - CY * .5f) / CY - level) / focal, 1);
            float trans = 1.f, warm = 0.f, cool = 0.f, z0 = 0;
            for (int k = 0; k < CZ; ++k) {
                float z = expf(stride * k) - 1;
                V p = eye + d * ((z + z0) * .5f), l = sunMap(p);
                float light = 1;
                if (l.x >= 0 && l.x < MX && l.z < MZ) {
                    auto b = shadow[(int)l.z][(int)l.x];
                    float cone = .12f + .065f * fmaxf(0.f, b.dist - p.z);
                    light = sm(-cone, cone, l.y - b.altitude);
                }
                float fog = expf(-.135f * sq(fmaxf(p.y - .5f, 0)));
                float rho =
                    (.008f + .038f * fog + .106f * sm(2.57f, .6f, p.y) + .097f * sm(8.5f, 17.f, p.z)) *
                    (z - z0) * len(d);
                float amount = trans * (1 - expf(-rho));
                warm += amount * light * fog;
                cool += amount * (1 - .68f * light);
                trans -= amount;
                mist[j][i][k] = V(trans, warm, cool);
                z0 = z;
            }
        }
}
V haze(float x, float y, float z) {
    float i = x * CY + CX * .5f, j = y * CY + CY * .5f, k = fminf(CZ - 1.1f, logf(1 + z) / stride);
    int a = int(i), b = int(j), c = int(k);
    auto f = [&](int r, int t) { return mix(mist[r][t][c], mist[r][t][c + 1], k - c); };
    return mix(mix(f(b, a), f(b, a + 1), i - a), mix(f(b + 1, a), f(b + 1, a + 1), i - a), j - b);
}

// Linear radiance of the sky dome. The low bank of luminous vapour wraps
// around the horizon and appears in the mirror even behind the camera.
V dome(V d, bool primary = false) {
    float h = d.y, a = 2.f - 2.f * dot(d, sun);
    float broad = 1.f / (1 + 7.f * a), core = 1.f / (1 + 95.f * a);
    float forward = sm(-.28f, .91f, dot(sun, d));
    V c = mix(DARKER_BACKGROUND * .38f, BACKGROUND, expf(-5.f * fabsf(h - .28f)));
    c += mix(CYAN, ORANGE, forward) * (.57f * expf(-13.f * fabsf(h)));
    c += mix(GREEN, RED, forward) * (.78f * expf(-10.8f * fabsf(h)) * (.32f + broad));
    c += RED * (.14f * broad * broad) + YELLOW * (1.08f * core);
    c = mix(c, LIGHTER_BACKGROUND * .8f, sm(.073f, .32f, h));
    c = mix(c, DARKER_BACKGROUND, sm(.24f, .43f, h));
    float edge = sqrtf(fmaxf(a, 0)) - radius;
    float feather = primary ? .00055f : .0048f;
    float high = sm(.015f, .168f, h);
    V spectrum = mix(mix(YELLOW, ORANGE, sm(.019f, .124f, h)), FOREGROUND, high);
    c += spectrum * ((1.72f + 3.22f * high) * sm(feather, -feather, edge));
    c += ORANGE * (.45f * expf(-83.f * fabsf(edge)));
    if (!primary) {
        float stripe = d.z - .21f * d.x + .07f * d.y;
        float sunward = sm(-.08f, -.89f, d.x) * sm(-.48f, .28f, d.z);
        c += mix(LIGHT_FOREGROUND, FOREGROUND, sunward) *
             (2.76f * sm(.181f, .198f, stripe) * expf(-19.f * fabsf(stripe - .19f)));
        c += mix(CYAN, ORANGE, sunward) *
             (.37f * expf(-7.f * fabsf(stripe + .37f)) + .11f * expf(-10.f * fabsf(stripe - .55f)));
        c += GREEN * (.37f * expf(-24.f * fabsf(stripe + .52f)));
        c += LIGHT_FOREGROUND * (2.6f * expf(-36.f * fabsf(stripe + .31f)));
        c += sunward * YELLOW * (1.5f * sm(.397f, .451f, stripe) * expf(-8.f * fabsf(stripe - .45f)));
        c += sunward * FOREGROUND * (2.55f * expf(-140.f * fabsf(stripe - .434f)));
        c += CYAN * (.6f * expf(-105.f * fabsf(stripe - .136f)));
        c += mix(CYAN, FOREGROUND, sunward) *
             (1.08f * expf(-31.f * fabsf(h - .732f)) + .21f * expf(-28.f * fabsf(h - .408f)));
        c += LIGHT_FOREGROUND * (.78f * expf(-87.f * fabsf(h - .698f)));
        c += FOREGROUND * (sunward * 2.8f * expf(-52.f * fabsf(h - .177f)));
        c += LIGHT_FOREGROUND *
             (1.88f * expf(-51.f * fabsf(stripe + .802f)) + .36f * expf(-16.f * fabsf(stripe + .745f)));
        c *= .84f;
        c += ORANGE * (.14f * sm(-.34f, -.82f, d.x) * expf(-sq((h - .38f) * 2.5f)));
        c = mix(LIGHTER_BACKGROUND * .41f, c, sm(-.24f, .038f, h));
    }
    return c;
}
V surface(V d, Hit h) {
    V factor(1), radiance;
    for (int pass = 0; pass < 3; pass++) {
        const Face &f = sheet[h.id];
        V p = h.b.x * points[f.a].p + h.b.y * points[f.b].p + h.b.z * points[f.c].p;
        V n = f.n;
        float grazing = 1 - sat(-dot(n, d));
        float contour = fabsf(fract(p.y / .29f + .5f) - .5f) * .29f;
        V dist = h.b * f.altitude;
        float edge = 1e4f;
        for (int k = 0; k < 3; k++)
            if (f.crest[k] > .5f) edge = fminf(edge, dist[k]);
        float cap = sm(1.09f, 4.26f, p.y);
        float w = .0068f;
        float r = edge / (w * (1.f + pass));
        float k = contour / (.0039f * (1.f + pass));
        float e = sm(1.27f, .66f, r) + .22f / (1 + sq(r * .44f)) + .041f / (1 + sq(r * .13f));
        float ring = sm(1.31f, .65f, k) + .13f / (1 + sq(k * .35f));
        float hot = f.emitter * (.08f + .92f * cap) * (e * 5.36f + ring * 1.82f) / (1 + pass * 2.f);
        // Recess each conductor behind two thin polished lips. In a
        // second reflection the optical footprint is already wider
        // than the lips and we integrate just the filament.
        float groove = 0;
        if (!pass) {
            float dist = fminf(r, k);
            float lip = sm(.44f, .02f, fabsf(dist - 2.28f));
            groove = sm(2.36f, 1.36f, dist) * f.emitter * (.28f + .65f * cap);
            radiance += factor * CYAN * (lip * f.emitter * (.022f + .11f * cap));
        }
        radiance += factor * (mix(GREEN, CYAN, .57f) * hot + BACKGROUND * (.15f + .32f * n.y));
        factor *= 1 - .88f * groove;
        factor *= (.82f + .16f * sq(sq(grazing)) * grazing) * mix(.49f, 1.f, sm(1.32f, 3.43f, p.y));
        d = refl(d, n);
        if (d.y > .95f || pass == 2) return radiance + factor * dome(d);
        h = trace(p + .000086f * f.n, d, h.id);
        if (h.id < 0) return radiance + factor * dome(d);
        float air = 1 - expf(-.093f * h.t);
        radiance += factor * air * mix(MUTED * .38f, ORANGE * .67f, sm(.56f, .99f, dot(d, sun)));
        factor *= 1 - air;
    }
    return radiance;
}
} // namespace ridge

void setup() {
    using namespace ridge;
    mesh();
    binsForCamera();
    projectPins();
    scatter();
    split(0, tri.size());
}
V scene(float x, float y) {
    using namespace ridge;
    V d = norm(V(x, y - level, focal));
    Hit h = first(x, y);
    if (h.id < 0) return dome(d, true) + stars(x, y) * (.71f * sm(.19f, .35f, y)) + glints(x, y);
    V trans = haze(x, y, h.t);
    float angle = sq(x - sx) + sq(y - sy);
    V air = mix(GREEN * .36f, ORANGE * .66f, 1.f / (1 + 13.f * angle));
    air += YELLOW * (.71f / (1 + 30.f * angle));
    V shadow = mix(MUTED * .32f, RED * .143f, 1.f / (1 + 9.f * angle));
    shadow += ORANGE * (.38f / (1 + 52.f * angle));
    return trans.x * surface(d, h) + trans.y * air + trans.z * shadow + glints(x, y);
}
