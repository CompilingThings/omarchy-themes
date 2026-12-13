// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Two views of the same port. Project a second camera underneath the bay
// to integrate reflections over narrow, anisotropic cones of wave slopes.
namespace port {
constexpr float F = 1.15f, eye = 18, horizon = -.075f, sunset = -.224f;
const V up(0, 1, 0), east(1, 0, 0), north(0, 0, 1);
float bell(float x) { return expf(-x * x); }

V mist(float x, float y) {
    float light = bell((x - sunset) * 2.9f);
    return (MUTED * .36f + ORANGE * (.09f * light) + RED * (.055f + .135f * light)) * expf(-9 * y) +
           LIGHTER_BACKGROUND * .55f;
}

// A few high cirrus banks. The downwind tips run out into streaks.
// Integrate across a narrow range of heights for the illuminated undersides.
float ice(float x, float y) {
    float h = n2(x * 4, y * 20) * .43f + n2(x * 10 + 1, y * 40) * .26f + n2(x * 19, y * 107) * .15f;
    return h + n2(x * 47, y * 264) * .085f + n2(x * 113, y * 570) * .045f + n2(x * 249, y * 966) * .03f;
}
V sky(float x, float y) {
    float dx = x - sunset, s = bell(dx * 2.3f), r = sqrtf(sq(dx * .6f) + sq(y - .025f));
    V c = mix(DARK_BACKGROUND * .84f, SELECTION * .85f, sm(.56f, .159f, y));
    c += MUTED * (.095f * bell((y - .211f) * 8));
    float glow = sm(.40f, .101f, y);
    c += RED * ((.46f + s * .52f) * expf(-8.2f * y) * glow);
    c += ORANGE * ((.25f + s * .25f) * expf(-19 * y) + 1.25f * expf(-11 * r)) * glow;
    c += YELLOW * (.58f * expf(-11 * r)) * glow;
    c += stars(x, y) * (.92f * sm(.18f, .48f, y));
    if (y < .36f) {
        float u = x + .24f * y, v = y - .055f * sq(x + .13f) + .010f * n2(x * 5, y * 2);
        u += .003f * n2(u * 19, v * 133);
        v += .004f * n2(u * 23, v * 41) + .0016f * n2(u * 75, v * 235) + .0006f * n2(u * 214, v * 619);
        float weight = sm(.36f, .155f, y);
        float body = ice(u, v) + .08f * n2(x * 2, v * 60) - .64f;
        if (body > -.14f) {
            float shade = sm(-.035f, .17f, body);
            float edge = sm(-.14f, .06f, body) - sm(.01f, .18f, ice(u - .004f, v - .0025f) - .58f);
            c = mix(c, LIGHTER_BACKGROUND + RED * ((.16f + s * .31f) * expf(-6 * y)),
                    shade * weight * .84f);
            c += YELLOW * (.30f * weight * sat(edge) * (.42f + s));
        }
    }
    // Mountain islands sit beyond the last row of lights.
    if (y < .132f) {
        for (int j = 0; j < 2; j++) {
            float a = x + j * 1.114f;
            float ridge = .01f + .072f * n2(a * 5, 1) + .032f * n2(a * 14, 7) + .012f * n2(a * 40, 9) +
                          .006f * n2(a * 100, 8) + .0028f * n2(a * 255, 4) + .0012f * n2(a * 725, 11);
            if (y < ridge * (1 - .23f * j)) c = mix(c, mist(x, y), .51f + .32f * j);
        }
    }
    return c;
}

// Roof horizon map, also used for estimating how much of each face is lit
// by the sky and the fraction of the wide sunset visible between towers.
constexpr int N = 1664, M = 720;
float roofs[N * M];
void footprint(V o, float halfSide, float h) {
    int a = N / 2 + int(o.x * .25f), b = int(o.z * .25f), s = int(halfSide * .25f);
    for (int j = std::max(0, b - s); j <= std::min(M - 1, b + s); j++)
        for (int i = std::max(0, a - s); i <= std::min(N - 1, a + s); i++)
            roofs[i + N * j] = fmaxf(h, roofs[i + N * j]);
}
float roofSlope(V p, V d) {
    float slope = 0;
    for (float t = 8; t < 600; t = t * 1.15f + 3) {
        int i = N / 2 + int((p.x + t * d.x) * .25f), j = int((p.z + t * d.z) * .25f);
        if ((unsigned)i >= N || (unsigned)j >= M) break;
        slope = fmaxf(slope, (roofs[i + N * j] - p.y) / t);
    }
    return slope;
}
V irradiance(V p, V n) {
    V tangent = cross(up, n);
    float skyArea = 0, sunArea = 0;
    for (int i = -3; i <= 3; i++) {
        float a = i * .4f;
        float s = roofSlope(p + 4 * n, n * cosf(a) + tangent * sinf(a));
        skyArea += 1.f / (1.f + s * s);
        V d = norm(V(sunset / F + i * .033f, .0f, 1));
        sunArea += sat(dot(n, d)) * sm(.17f, .025f, roofSlope(p + 4 * n, d));
    }
    return V(skyArea / 7, sunArea / 7, 0);
}

enum Surface { plain, curtain, litPanel, bulb };
struct Material {
    V base, tube;
    Surface type;
    int key;
    float side;
    Material(V c = BACKGROUND) : base(c), tube(), type(plain), key(0), side(0) {}
};
struct Vertex {
    V p, uv, light;
    Vertex(V p) : p(p) {}
    Vertex(V p, V uv, V l) : p(p), uv(uv), light(l) {}
};
struct Triangle {
    V a, b, c, la, lb, lc;
    // Screen barycentrics and reciprocal depth
    float ax, ay, bx, by, cx, cy, ia, ib, ic, nearest;
    int mat;
};
struct Projection {
    static constexpr int nx = 600, ny = 288;
    static constexpr float scale = 256;
    std::vector<int> cell[nx * ny];
    std::vector<Triangle> tri;
    struct Halo {
        float x, y, iz, r2;
        V color;
    };
    std::vector<Halo> scatter[nx * ny];
    bool mirror;
    Projection(bool m) : mirror(m) {}
    V screen(V p) { return V(p.x * F, (p.y + (mirror ? eye : -eye)) * F, 1) / p.z; }
    void glow(V p, float radius, V color) {
        V a = screen(p);
        float r = radius * F * a.z;
        int i0 = std::max(0, int((a.x - 9 * r) * scale + nx / 2)),
            i1 = std::min(nx - 1, int((a.x + 9 * r) * scale + nx / 2));
        int j0 = std::max(0, int((a.y - 9 * r) * scale + 72)),
            j1 = std::min(ny - 1, int((a.y + 9 * r) * scale + 72));
        for (int j = j0; j <= j1; j++)
            for (int i = i0; i <= i1; i++)
                scatter[i + nx * j].push_back({a.x, a.y, a.z, r * r, color * .054f});
    }
    void project(Vertex a, Vertex b, Vertex c, int mat) {
        V pa = screen(a.p), pb = screen(b.p), pc = screen(c.p), u = pb - pa, v = pc - pa;
        int x0 = std::max(0, int(floorf(std::min({pa.x, pb.x, pc.x}) * scale + nx / 2)));
        int x1 = std::min(nx - 1, int(floorf(std::max({pa.x, pb.x, pc.x}) * scale + nx / 2)));
        int y0 = std::max(0, int(floorf(std::min({pa.y, pb.y, pc.y}) * scale + 72)));
        int y1 = std::min(ny - 1, int(floorf(std::max({pa.y, pb.y, pc.y}) * scale + 72)));
        float det = u.x * v.y - u.y * v.x;
        if (x0 > x1 || y0 > y1 || fabsf(det) < 1e-14f) return;
        Triangle t = {a.uv * pa.z,
                      b.uv * pb.z,
                      c.uv * pc.z,
                      a.light * pa.z,
                      b.light * pb.z,
                      c.light * pc.z,
                      pa.x,
                      pa.y,
                      v.y / det,
                      -v.x / det,
                      -u.y / det,
                      u.x / det,
                      pa.z,
                      pb.z,
                      pc.z,
                      std::max({pa.z, pb.z, pc.z}),
                      mat};
        int id = tri.size();
        tri.push_back(t);
        float slackB = (fabsf(t.bx) + fabsf(t.by)) * .501f / scale;
        float slackC = (fabsf(t.cx) + fabsf(t.cy)) * .501f / scale;
        float slackA = (fabsf(t.bx + t.cx) + fabsf(t.by + t.cy)) * .501f / scale;
        for (int j = y0; j <= y1; j++)
            for (int i = x0; i <= x1; i++) {
                float x = (i - nx / 2 + .5f) / scale - pa.x, y = (j - 72 + .5f) / scale - pa.y;
                float qb = x * t.bx + y * t.by, qc = x * t.cx + y * t.cy;
                if (qb >= -slackB && qc >= -slackC && qb + qc <= 1 + slackA) cell[i + nx * j].push_back(id);
            }
    }
    void sort() {
        for (auto &p : cell)
            std::sort(p.begin(), p.end(), [this](int i, int j) { return tri[i].nearest > tri[j].nearest; });
    }
    bool trace(float x, float y, V &radiance);
};
Projection direct(false), reflected(true);
std::vector<Material> mats;

void triangle(Vertex a, Vertex b, Vertex c, int mat) {
    direct.project(a, b, c, mat);
    reflected.project(a, b, c, mat);
}
void face(Vertex a, Vertex b, Vertex c, Vertex d, Material m) {
    int i = mats.size();
    mats.push_back(m);
    triangle(a, b, c, i);
    triangle(c, d, a, i);
}
void panel(V a, V b, V c, V d, V ca, V cb, V cc, V cd) {
    Material m;
    m.type = litPanel;
    face(Vertex(a, ca, 0), Vertex(b, cb, 0), Vertex(c, cc, 0), Vertex(d, cd, 0), m);
}
void wash(V a, V b, V c, V d, V lower, V upper) { panel(a, b, c, d, lower, lower, upper, upper); }
void beam(V a, V b, float radius, V color) {
    V d = norm(b - a);
    V w = norm(cross(d, norm(a + b))) * radius, h = radius * cross(d, norm(w));
    face(a - w, b - w, b + w, a + w, color);
    face(a - h, b - h, b + h, a + h, color * .76f);
}
void block(V p, V u, V v, float h, V color) {
    V a = p - u - v, b = p + u - v, c = p + u + v, d = p - u + v, k = up * h;
    face(a, b, b + k, a + k, color);
    face(b, c, c + k, b + k, color * .81f);
    face(c, d, d + k, c + k, color);
    face(d, a, a + k, d + k, color * 1.4f);
    face(a + k, b + k, c + k, d + k, color * 1.45f);
    face(a, b, c, d, color * .36f);
}
void light(V p, float r, V c) {
    Material m(c);
    m.type = bulb;
    r *= 1.13f;
    face(Vertex(p - east * r - up * r, V(-1, -1, 0), 0), Vertex(p + east * r - up * r, V(1, -1, 0), 0),
         Vertex(p + east * r + up * r, V(1, 1, 0), 0), Vertex(p - east * r + up * r, V(-1, 1, 0), 0), m);
    direct.glow(p, r * 2.9f, c);
    reflected.glow(p, r * 2.9f, c);
}

V wall(Material m, V uv, V L, float y) {
    int k = m.key;
    float a = hash(k, 11), t = hash(k, 65), b = hash(k, 53);
    float floors = uv.y / (3.18f + .93f * a), cols = uv.x / (1.8f + 1.4f * t);
    int f = floorf(floors), i = floorf(cols);
    float r = fract(floors), u = fract(cols), e = std::min(uv.x, m.side - uv.x);
    float strip = hash(k + 57, i), floorVal = hash(f + 211, k);
    float range = hash(k * 31 + i / 4, f * 129 + k);
    float tint = hash(k + i * 39, f * 3271);
    float refl = sm(.14f, .45f, y + .16f * L.x);
    float reflection = .35f + .65f * sm(hash(i / 3, k) * .12f - .06f, .105f, y);
    V skyGlass = (SELECTION * (.25f + .45f * refl) + MUTED * .065f) * reflection;
    // Low winter sunset reflected in the most oblique corner panes.
    float incidence = sq(1 - sat(L.z));
    skyGlass += ORANGE * (.27f * incidence * sm(.42f, .08f, y) * reflection);
    V c = m.base * (.28f + .72f * L.x) + ORANGE * (L.y * .84f);
    bool glass = r > .14f && r < .89f && u > .05f && u < .95f;
    if (glass) {
        c += skyGlass * (b * L.x * (.68f + .38f * strip + .16f * tint));
        float on = .58f * range + .22f * tint + .2f * floorVal;
        if (on > (k == 2134 ? .62f : .815f - .24f * hash(k, 72))) {
            V lamps = mix(ORANGE, FOREGROUND, .66f * floorVal);
            if (t > .61f || hash(k, f + 17) > .83f)
                lamps = mix(GREEN, LIGHT_FOREGROUND, .28f + .51f * range);
            // Recessed ceiling fixtures above blinds and transoms.
            float glow = (.1f + 1.09f * sq(hash(k, f * 41 + i / 6))) * (.35f + .96f * tint);
            c += lamps * (glow * (r > .68f ? 1.6f : r < .26f ? .28f : .74f));
        }
        if (tint > .86f && r < .64f) c *= .28f;
    } else {
        c *= .78f + .30f * strip;
        if (r > .87f && r < .93f) c += MUTED * (.17f * L.x) + ACCENT * (.24f * L.y);
    }
    if (a < .29f && i % 4 == 0 && u < .6f) c = c * .23f + m.base * (.91f + L.x);
    if (m.tube.x + m.tube.y > 0) {
        float top = uv.z;
        if ((e < .48f && a > .37f) || top < 1.18f || (a < .56f && top < 6 && top > 4.9f) ||
            (b > .73f && r < .12f && f % 9 == 1))
            c = m.tube * 2.24f;
        c += m.tube * (.19f * expf(-.78f * top) + .11f * expf(-.95f * e));
    }
    if (k == 2134) {
        float glassBay = fract(uv.x / 14.f);
        if (glassBay < .19f) c = LIGHTER_BACKGROUND * (.51f + .64f * L.x);
        if (glassBay < .063f) c = GREEN * (.78f + .4f * L.x);
        if (f % 11 == 0) c = r > .26f ? DARKER_BACKGROUND : FOREGROUND * 1.4f;
        if (uv.z < 9 && uv.z > 5) c = u < .19f ? BACKGROUND : CYAN * .47f;
    }
    return c;
}

V water(float x, float y);
bool Projection::trace(float x, float y, V &radiance) {
    int i = nx / 2 + int(floorf(x * scale)), j = 72 + int(floorf(y * scale));
    if ((unsigned)i >= nx || (unsigned)j >= ny) return false;
    int found = -1;
    float front = 0, p = 0, q = 0;
    for (int id : cell[i + nx * j]) {
        const Triangle &t = tri[id];
        if (t.nearest < front) break;
        float dx = x - t.ax, dy = y - t.ay;
        float b = dx * t.bx + dy * t.by, c = dx * t.cx + dy * t.cy, a = 1 - b - c;
        if (a < 0 || b < 0 || c < 0) continue;
        float inv = a * t.ia + b * t.ib + c * t.ic;
        if (mats[t.mat].type == bulb) {
            V uv = t.a * a + t.b * b + t.c * c;
            if (dot(uv, uv) > inv * inv) continue;
        }
        if (inv > front) {
            found = id;
            front = inv;
            p = b;
            q = c;
        }
    }
    V aura;
    bool scatterLight = false;
    for (const auto &l : scatter[i + nx * j]) {
        if (l.iz * 1.04f < front) continue;
        float d = (sq(l.x - x) + sq(l.y - y)) / l.r2;
        if (d > 81) continue;
        aura += l.color * (sm(81, 16, d) / (1 + d));
        scatterLight = true;
    }
    if (found < 0) {
        if (!scatterLight) return false;
        radiance = (y < 0 ? water(x, -y) : sky(x, y)) + aura;
        return true;
    }
    const Triangle &t = tri[found];
    const Material &m = mats[t.mat];
    float z = 1 / front;
    V c = m.base;
    if (m.type == litPanel) c = (t.a * (1 - p - q) + t.b * p + t.c * q) * z;
    if (m.type == curtain) {
        V uv = (t.a * (1 - p - q) + t.b * p + t.c * q) * z;
        V l = (t.la * (1 - p - q) + t.lb * p + t.lc * q) * z;
        c = wall(m, uv, l, y);
    }
    float h = fmaxf(0, y + (mirror ? -1 : 1) * eye * F * front);
    float density = fmaxf(z - 422, 0) * .00056f;
    float fog = 1 - expf(-sq(density) * expf(-4.9f * h));
    radiance = mix(c + aura, mist(x, h), fog);
    return true;
}

V tube(int k) {
    float s = hash(k, 32);
    if (s < .30f) return RED * 1.55f;
    if (s < .45f) return ACCENT;
    return mix(GREEN, CYAN, .08f + .75f * hash(k, 51)) * 1.57f;
}
struct Building {
    V p, u, v;
    float h;
    int key;
};
std::vector<Building> blocks;

void tower(V p, V u, V v, float h, int k, V neon, float rake = 0, float taper = 1) {
    float cut = hash(k, 13) > .64f ? .68f : 1;
    V outline[] = {-u - v * cut, -u * cut - v, u * cut - v,  u - v * cut,
                   u + v * cut,  u * cut + v,  -u * cut + v, -u + v * cut};
    V apex = p + up * h;
    for (int j = 0; j < 8; j++) {
        V a = outline[j], b = outline[(j + 1) % 8];
        float w = len(b - a);
        if (w < .05f) continue;
        V n = norm(cross(up, b - a));
        float h1 = h + rake * dot(a, u) / dot(u, u), h2 = h + rake * dot(b, u) / dot(u, u);
        V A = p + a, B = p + b, C = p + b * taper + up * h2, D = p + a * taper + up * h1;
        int cap = mats.size();
        mats.push_back(Material(LIGHTER_BACKGROUND));
        triangle(C, D, apex, cap);
        if (dot(n, A) > 0) continue;
        Material m(mix(DARK_BACKGROUND, LIGHTER_BACKGROUND, hash(k, j)) * (.45f + .83f * hash(k, 37)));
        m.type = curtain;
        m.key = k;
        m.side = w;
        m.tube = neon;
        V la = irradiance(A, n), lb = irradiance(B, n), lc = irradiance(C, n), ld = irradiance(D, n);
        la.z = ld.z = -dot(n, norm(A));
        lb.z = lc.z = -dot(n, norm(B));
        face(Vertex(A, V(0, p.y, h1), la), Vertex(B, V(w, p.y, h2), lb), Vertex(C, V(w, C.y, 0), lc),
             Vertex(D, V(0, D.y, 0), ld), m);
    }
}
void aerial(V p, float h, float r, V lamp) {
    beam(p, p + up * h, r, DARKER_BACKGROUND);
    for (int i = 1; i <= 3; i++)
        beam(p + up * h * (.25f * i), p + up * h * (.25f * i + .045f), r * 1.3f, CYAN * .4f);
    light(p + up * h, r * 1.56f, lamp);
}
void downtown() {
    for (int j = 0; j < 12; j++) {
        float z = 921.f + j * 132;
        int key = 1000 + j * 100;
        float x = -.92f * z;
        for (int t = 0; x < .92f * z; t++) {
            int k = key + t;
            float w = 21 + 45 * hash(k, 72);
            float d = 19 + 32 * hash(k, 52);
            float az = (hash(k, 48) - .5f) * 1.55f;
            float sx = x * F / z;
            float mass = .11f + .81f * bell((sx - .31f) * 4.9f) + .47f * bell((sx + .366f) * 6.3f) +
                         .50f * bell((sx - .77f) * 10) + .24f * bell((sx + .83f) * 9);
            float h = 23 + 45 * hash(k, 94) +
                      (.21f + .79f * hash(k, 67)) * mass * fminf(1, .016f + j * .214f) * 315;
            if (j == 0) h *= .54f;
            V p(x, 6, z + hash(k, 18) * 72);
            V u = norm(V(cosf(az), 0, sinf(az))), v = cross(u, up);
            if (!(j >= 2 && j <= 5 && fabsf(sx - .304f) < .117f)) {
                blocks.push_back({p, u * w * .5f, v * d * .5f, h, k});
                footprint(p, .43f * std::min(w, d), h + 6);
            }
            x += w + 8 + 28 * hash(k, 48);
        }
    }
    for (auto &t : blocks) {
        int k = t.key;
        V p = t.p, u = t.u, v = t.v;
        float h = t.h;
        float neonChance = .29f + .28f * sm(58, 210, h);
        V neon = hash(k, 39) < neonChance ? tube(k) : V();
        float rake = hash(k, 89) > .83f ? (.5f - hash(k, 74)) * .18f * h : 0;
        tower(p, u, v, h, k, neon, rake);
        if (rake != 0) continue;
        p += up * h;
        if (hash(k, 91) > .67f) {
            float b = std::min(36.f, h * .13f);
            u *= .79f;
            v *= .79f;
            tower(p, u, v, b, k, neon);
            p += up * b;
        }
        block(p, u * .48f, v * .49f, 5, DARK_BACKGROUND);
        if (hash(k, 61) > .48f) aerial(p + up * 5, h * .086f + 6, .47f, RED * 3);
        if (hash(k, 23) > .66f) block(p + u * .7f + v * .4f, u * .13f, v * .16f, 3, SELECTION * .45f);
    }
    // Cluster of angular sail-like towers. Paired ascending fins frame
    // recessed luminous lift cores, with a deck suspended between them.
    V core(369, 6, 1360), u = norm(V(1, 0, -.46f)), v = cross(u, up);
    tower(core, u * 54, v * 43, 265, 2134, GREEN * .9f);
    V a = core - u * 26 + up * 265, b = core + u * 35 + up * 265;
    tower(a, u * 27, v * 35, 182, 2244, CYAN * 1.4f, 30, .84f);
    tower(b, u * 20, v * 34, 238, 2133, ACCENT * 1.4f, -38, .92f);
    tower(core + v * 13 + up * 265, u * 16, v * 18, 102, 2311, RED);
    block(a + up * 151 + u * 36, u * 20, v * 16, 12, LIGHTER_BACKGROUND);
    beam(a + up * 156 + u * 21 - v * 16, a + up * 156 + u * 38 - v * 16, 1.6f, CYAN * 3);
    for (float j : {-1.f, 1.f}) {
        V start = b + u * 20 * j - v * 34;
        V end = b + u * 18.4f * j - v * 31.28f + up * (238 - 38 * j);
        beam(start, end, 1.35f, FOREGROUND * 2);
        beam(start - up * 265, end, 3, ACCENT * .36f);
    }
    aerial(b + up * 276 - u * 17, 57, .78f, RED * 7);
    aerial(b + up * 262 - u * 12, 43, .55f, RED * 4);
    tower(V(221, 6, 1280), east * 32, north * 24, 263, 2983, RED * 1.43f);
    for (int j = 0; j < 3; j++)
        tower(V(221, 269 + 15 * j, 1280), east * (27 - 6 * j), north * (21 - 4 * j), 15, 2983, RED * 1.1f);
    aerial(V(221, 314, 1280), 22, .67f, ACCENT * 1.55f);
    tower(V(540, 6, 1315), u * 35, v * 25, 354, 2478, GREEN * 2.1f, 25);
    tower(V(592, 6, 1260), u * 36, v * 28, 310, 2522, GREEN * 1.5f, -27);
    tower(V(-482, 6, 1380), east * 43, north * 32, 219, 1999, ACCENT * .9f, -18);
}

void quay() {
    for (int i = -21; i < 21; i++) {
        int k = i + 451;
        float z = 804 + hash(k) * 38;
        V p(i * 39, 0, z);
        block(p, east * 19.5f, north * 155, 6, DARKER_BACKGROUND * .43f);
        V edge = p + up * 5.8f - north * 155;
        beam(edge - east * 19.5f, edge + east * 19.5f, .22f, tube(k) * (.18f + 1.8f * sq(hash(k, 87))));
        for (int j = -1; j <= 1; j++) {
            V s = edge + east * 13 * j;
            if (hash(k, 31) > .21f && hash(k * 3 + j, 47) > .10f) {
                float t = hash(k, 14), h = 3.3f + 2.6f * t;
                beam(s, s + up * h, .105f, BACKGROUND);
                V tint = t > .70f ? CYAN : ORANGE;
                light(s + up * h, .38f, tint * (4 + 9 * sq(hash(k, j))));
                light(s + up * (h + .22f), .165f, tint * 25);
            }
            block(s - up * 5.8f - north * .53f, east * .68f, north * .71f, 6, BACKGROUND);
        }
        V c = edge + north * 32 + up * .2f;
        tower(c, east * (11 + 7 * hash(k, 14)), north * 13, 4 + 16 * hash(k, 18), k,
              tube(k) * (.11f + .24f * hash(k, 64)));
    }
    // Circular passenger terminal on piles. Glazed galleries taper back
    // under narrow cantilevered illuminated canopies.
    V hub(260, 0, 562);
    for (int j = 0; j < 64; j++) {
        float q = TAU * j / 64, r = TAU * (j + 1) / 64;
        V a(cosf(q) * 1.58f, 0, sinf(q)), b(cosf(r) * 1.58f, 0, sinf(r));
        V pile = hub + a * 33;
        for (int k = 0; k < 6; k++) {
            float t = TAU * k / 6;
            V p = pile + .91f * V(cosf(t), 0, sinf(t));
            V q = pile + .91f * V(cosf(t + TAU / 6), 0, sinf(t + TAU / 6));
            V rim = MUTED * (.24f * sat(-cosf(t))) + DARKER_BACKGROUND;
            wash(p, q, q + up * 7, p + up * 7, rim * .35f, rim);
        }
        beam(pile + up * 2.4f, pile + up * 2.62f, 1, CYAN * .12f);
        if (j % 4 == 0) light(pile + up * 5.92f + a * .84f, .14f, CYAN * 4);
        for (int t = 0; t < 4; t++) {
            V o = hub + up * (7 + 6 * t);
            float rad = 41 - t * 6;
            V ca = o + a * rad, cb = o + b * rad;
            V tint = t % 2 ? CYAN : ACCENT;
            float cosine = sat(dot(norm(a), -norm(ca)));
            for (int k = 0; k < 3; k++) {
                V m = mix(ca, cb, k / 3.f), n = mix(ca, cb, (k + 1) / 3.f);
                V l = tint * (.055f + sq(hash(44 * j + k, t)) * .65f) * (.26f + .74f * cosine);
                V c = DARK_BACKGROUND + MUTED * (.21f * sq(1 - cosine));
                V q = m + up * 3.92f, r = n + up * 3.92f;
                wash(m, n, r, q, c + l * .24f, c + l);
                wash(q, r, n + up * 5, m + up * 5, c + l * 1.54f, c);
                beam(m + up * .74f, n + up * .74f, .083f, DARKER_BACKGROUND);
                beam(q, r, .052f, c);
                if ((k + j) % 3 == 0)
                    beam(m + up * 3.78f + east * .23f, n + up * 3.78f - east * .23f, .071f, l * 2.8f);
                beam(m, m + up * 5, .094f, DARKER_BACKGROUND);
            }
            beam(ca + a * .27f + up * 1.04f, cb + b * .27f + up * 1.04f, .076f, SELECTION * .82f);
            beam(ca + a * .27f + up * 1.38f, cb + b * .27f + up * 1.38f, .093f, tint * .51f);
            beam(ca, ca + up * 6, .39f, DARKER_BACKGROUND);
            ca += up * 5 + a * 1.5f;
            cb += up * 5 + b * 1.5f;
            wash(ca - up * .65f, cb - up * .65f, cb + up * .99f, ca + up * .99f, DARKER_BACKGROUND,
                 tint * .34f);
            wash(ca - a * 1.5f - up * .69f, cb - b * 1.5f - up * .69f, cb - up * .65f, ca - up * .65f,
                 tint * .24f, DARKER_BACKGROUND);
            beam(ca + a * .16f, cb + b * .16f, .27f, tint * (2.2f + 1.6f * fabsf(a.x)));
            beam(ca + a * .16f + up * .69f, cb + b * .16f + up * .69f, .11f, tint * .7f);
            int id = mats.size();
            mats.push_back(Material(DARK_BACKGROUND));
            triangle(ca + a * .93f, cb + b * .93f, o + up * 5, id);
        }
    }
}

V bridgePoint(float z) { return V(-155 - .032f * z, 39 - .044f * fmaxf(0, z - 505), z); }
void pier(V a, V b, float radius) {
    // Stiffeners and horizontal seams catch the sky. Pools of sodium
    // light alternate with cool spill from fixtures on the bridge deck.
    int sections = 1 + int(len(b - a) * .46f);
    V x = east * radius, z = north * (radius * 1.27f);
    for (int j = 0; j < sections; j++) {
        float f = float(j) / sections;
        V p = mix(a, b, f), q = mix(a, b, (j + 1.f) / sections);
        auto shine = [](float f) {
            return DARK_BACKGROUND * .57f + GREEN * (.36f * expf(-7.7f * f)) +
                   ORANGE * (.055f * expf(-12 * (1 - f)));
        };
        V c = shine(f), d = shine((j + 1.f) / sections);
        panel(p - x - z, p + x - z, q + x - z, q - x - z, c * .81f, c * 1.06f, d * 1.06f, d * .81f);
        panel(p + x - z, p + x + z, q + x + z, q + x - z, c * 1.53f, c * 1.91f, d * 1.91f, d * 1.53f);
        wash(p - x - z, p - x + z, q - x + z, q - x - z, c * .44f, d * .44f);
        if (j % 3 == 2) {
            beam(p - x - z, p + x - z, .049f, BACKGROUND * .41f);
            beam(p + x - z, p + x + z, .055f, BACKGROUND * .54f);
            for (float t : {-.83f, -.53f, .53f, .83f}) {
                V pin = p + x * t - z - up * .17f;
                beam(pin, pin + up * .095f, .064f, MUTED * .46f);
            }
        }
    }
    for (float r : {-.92f, -.64f, .65f, .91f})
        beam(a + x * r - z, b + x * r - z, .12f, r > 0 ? SELECTION * .56f : DARKER_BACKGROUND);
    for (float r : {-1.f, 1.f})
        beam(a + x + z * .92f * r, b + x + z * .92f * r, .16f, MUTED * .55f);
    block(b, x * 1.05f, z * 1.04f, .67f, SELECTION * .51f);
}
void span() {
    const V steel = DARKER_BACKGROUND * .48f;
    // Four deck ribbons and two trussed girders. The far span slopes
    // down into the quay. All cables and piers are in the reflection view.
    for (float z = 160; z < 965; z += 10) {
        V a = bridgePoint(z), b = bridgePoint(z + 10);
        face(a - 12 * east, b - 12 * east, b + 12 * east, a + 12 * east, BACKGROUND);
        face(a - 12 * east - up * 3, b - 12 * east - up * 3, b + 12 * east - up * 3, a + 12 * east - up * 3,
             steel);
        for (float s : {-1.f, 1.f}) {
            V p = a + east * (s * 12), q = b + east * (s * 12);
            face(p, q, q - 3 * up, p - 3 * up, steel);
            beam(p, q, .29f, s > 0 ? RED * 5 : CYAN * 3);
            beam(p - up * 2.76f, q - up * 2.76f, .14f, CYAN);
            beam(p - up * 6.5f, q - up * 6.5f, .21f, steel);
            beam(p - up * 2.8f, q - up * 6.5f, .26f, steel);
            beam(p - up * 6.5f, q - up * 2.8f, .26f, steel);
            beam(p + up * .97f, q + up * .97f, .143f, steel);
            if (int(z) % 30 == 0) {
                beam(p, p + up * 5, .119f, steel);
                beam(p + up * 5, p + up * 5 - east * s * 1.5f, .093f, steel);
                light(p + up * 5 - east * s * 1.5f, .22f, FOREGROUND * 9);
            }
        }
    }
    for (float z : {290.f, 567.f, 844.f}) {
        V p = bridgePoint(z);
        float h = 85 - .106f * (z - 290);
        V foot = p - up * p.y;
        block(foot, east * 20, north * 6, 2.5f, DARKER_BACKGROUND);
        block(foot + up * 2.5f, east * 19.5f, north * 5.5f, .78f, LIGHTER_BACKGROUND * .67f);
        for (int i = -9; i <= 9; i++) {
            V m = foot + east * i * 2 - north * 6;
            beam(m, m + up * 2.95f, .28f, steel);
        }
        for (float s : {-1.f, 1.f}) {
            V a = p + east * (16 * s), b = p + east * (11 * s) + up * h;
            V c = a - up * (a.y - 3);
            pier(c, a, 2.61f);
            pier(a, b, 2.29f);
            block(c, east * 3.33f, north * 3.94f, 1.47f, SELECTION * .44f);
            V inset = east * 1.94f - north * 2.99f;
            beam(a + inset, b + inset, .167f, GREEN * 1.52f);
            light(b + up * .88f, .31f, RED * 7);
            for (float t : {-1.f, 1.f})
                light(c + up * 1.62f + east * t * 1.89f - north * 3.61f, .147f, CYAN * 8);
            V prev;
            for (int j = 0; j <= 50; j++) {
                float t = j / 50.f;
                float rise = h * sq(1 - t) * sq(1 - t) + (h - 29.36f) * sq(t) * sq(t) + 4 * t * (1 - t) * 5;
                if (z > 600) rise = h * sq(1 - t) + 3 * t;
                if (z + 277 * t > 963) break;
                V m = bridgePoint(z + 277 * t) + up * rise + east * (11 + 2.9f * sin(PI * t)) * s;
                if (j) beam(prev, m, .33f, steel);
                if (j % 2 == 0) light(m + .28f * east, .19f, ORANGE * 6);
                if (j > 0 && j < 50) beam(m, bridgePoint(m.z) + east * (12 * s), .071f, steel);
                prev = m;
            }
            if (z == 290) {
                for (int j = 0; j <= 38; j++) {
                    float t = j / 38.f;
                    V m = bridgePoint(z - 175 * t) + up * (h * sq(1 - t) + 2 * t) + east * (11 + 3 * t) * s;
                    if (j) beam(prev, m, .36f, steel);
                    if (j % 2 == 0) light(m + .28f * east, .19f, ORANGE * 5);
                    beam(m, bridgePoint(m.z) + east * (12 * s), .073f, steel);
                    prev = m;
                }
            }
        }
        for (float t : {.76f, .966f}) {
            V a = p + up * (t * h), w = east * (16 - 5 * t);
            beam(a - w, a + w, 1.66f, steel);
            beam(a - w - up * 1.25f - north, a + w - up * 1.25f - north, .27f, ACCENT);
        }
        V q = p - 6 * up;
        beam(q - 16 * east, q + 16 * east, 2.5f, steel);
    }
}

const V keel(-44, 0, 173), bow = norm(V(1, 0, .25f)), starboard = cross(up, bow);
V ferryPoint(float x, float y, float z = 0) { return keel + bow * x + up * y + starboard * z; }
void ferry() {
    V hull = DARKER_BACKGROUND, trim = MUTED * .41f;
    block(ferryPoint(-1, 1.78f), bow * 11.7f, starboard * 3.14f, .29f, hull);
    for (float s : {-1.f, 1.f}) {
        V a, b;
        float w0 = 0;
        for (int j = 0; j <= 36; j++) {
            float t = j / 36.f;
            float w = (3.51f - .53f * bell(t * 7)) * (1 - sq(sq(sq(t))));
            V c = ferryPoint(-14.5f + t * 30, 2.03f + .88f * sq(sq(t)), s * w);
            V d = ferryPoint(-14.1f + t * 27, 0, s * w * .85f);
            if (j) {
                V cove = LIGHTER_BACKGROUND * (.34f + .68f * sq(t));
                wash(a, c, d, b, cove, hull * .43f);
                face(a, c, c - starboard * s * w, a - starboard * s * w0, trim);
                beam(a, c, .063f, MUTED);
                beam(mix(a, b, .23f), mix(c, d, .23f), .047f, RED * (.24f + .38f * t));
                beam(mix(a, b, .59f), mix(c, d, .59f), .067f, DARKER_BACKGROUND);
                if (j < 6 || j > 28) {
                    beam(a, a + up * .68f, .027f, trim);
                    beam(a + up * .68f, c + up * .68f, .028f, CYAN * .45f);
                    beam(a + up * .32f, c + up * .32f, .019f, trim);
                }
                if (j % 3 == 0 && j < 26) {
                    V rim = mix(a, b, .44f) + starboard * .061f * s;
                    beam(rim, rim + up * .21f, .16f, SELECTION);
                    light(rim + up * .107f + starboard * .18f * s, .084f,
                          ORANGE * (.064f + .48f * hash(j, 131)));
                }
            }
            a = c;
            b = d;
            w0 = w;
        }
    }
    for (int level = 0; level < 2; level++) {
        float h = level ? 4.65f : 2, lo = level ? -2.4f : -11.4f, hi = level ? 7.1f : 8.3f;
        float w = level ? 2.46f : 3.14f;
        int panels = level ? 6 : 14;
        block(ferryPoint((lo + hi) * .5f, h), bow * ((hi - lo) * .5f), starboard * w, 2.55f,
              DARK_BACKGROUND);
        block(ferryPoint((lo + hi) * .5f, h + 2.53f), bow * ((hi - lo) * .5f + .44f),
              starboard * (w + .22f), .17f, trim);
        for (float s : {-1.f, 1.f}) {
            for (int j = 0; j < panels; j++) {
                V a = ferryPoint(mix(lo, hi, float(j) / panels) + .063f, h + .69f, s * (w + .035f));
                V b = a + bow * ((hi - lo) / panels - .154f);
                V lamp = level ? mix(GREEN, LIGHT_FOREGROUND, .19f) : mix(ORANGE, FOREGROUND, .32f);
                V c = lamp * (.24f + .55f * sq(hash(j / 2, level))) * (.67f + .37f * hash(j, 51));
                if (hash(j + 84, level) > .79f) c *= .25f;
                // Backlit blinds and the shadow at the side of each
                // recessed cabin window, with overhanging ceiling fixtures.
                V out = starboard * (.057f * s);
                V v = a + up * 1.31f, u = b + up * 1.31f;
                V gl = SELECTION * .25f;
                panel(a, b, u, v, gl + c * .13f, gl + c * .28f, gl + c, gl + c * .71f);
                wash(v, u, b + up * 1.53f, a + up * 1.53f, gl + c * .5f, gl);
                V al = mix(a, b, .23f), bl = mix(a, b, .88f);
                beam(al + up * 1.34f, bl + up * 1.34f, .049f, c * 2.81f);
                beam(a + out, b + out, .037f, trim);
                beam(a + out, a + out + up * 1.54f, .036f, SELECTION * .50f);
                beam(a + out + up * 1.18f, b + out + up * 1.18f, .028f, hull);
                if (hash(j, 6) > .76f) {
                    for (int k = 0; k < 4; k++)
                        beam(a + up * (1.09f - .133f * k), b + up * (1.09f - .133f * k), .048f, c * .28f);
                } else if (!level) {
                    V l = a + (b - a) * hash(j, 198) * .34f;
                    V r = l + bow * .61f;
                    V top = up * (.20f + .19f * hash(j, 119));
                    wash(l, r, r + top, l + top, gl, gl + c * .105f);
                }
                if (!level && j % 5 == 1) {
                    V p = a + out * 1.81f - up * .61f;
                    beam(p, p + up * 2.37f, .071f, trim);
                    beam(p + bow * .16f, p + bow * .16f + up * 2.37f, .071f, hull);
                }
            }
            V a = ferryPoint(lo, h + .50f, s * (w + .051f)), b = a + bow * (hi - lo);
            wash(a - up * .49f, b - up * .49f, b, a, hull, SELECTION * .78f);
            beam(a, b, .052f, trim);
            if (!level) {
                V ledge = starboard * (s * .37f);
                beam(a + ledge + up * .38f, b + ledge + up * .38f, .018f, ORANGE * .45f);
                beam(a + ledge + up * .08f, b + ledge + up * .08f, .027f, SELECTION);
                for (int j = 0; j <= panels; j++) {
                    V p = mix(a, b, float(j) / panels) + ledge;
                    beam(p - up * .5f, p + up * .38f, .026f, trim);
                }
            }
            beam(ferryPoint(lo - .42f, h + 2.61f, s * (w + .228f)),
                 ferryPoint(hi + .42f, h + 2.61f, s * (w + .228f)), .044f,
                 level ? ACCENT * 2 : CYAN * 2.3f);
        }
    }
    block(ferryPoint(-6, 4.69f), bow * 1.18f, starboard * 1.43f, 1.47f, SELECTION * .48f);
    block(ferryPoint(-6, 6.13f), bow * 1.21f, starboard * 1.46f, .21f, RED * .61f);
    for (int i = 0; i < 4; i++) {
        V p = ferryPoint(-7.08f, 5.71f - .17f * i, 1.46f);
        beam(p, p + 2.16f * bow, .053f, DARKER_BACKGROUND);
    }
    for (int i = -12; i < -2; i++) {
        V p = ferryPoint(i, 4.65f, 3.05f);
        beam(p, p + up * .79f, .027f, trim);
        beam(p + up * .79f, p + up * .79f + bow, .031f, trim);
    }
    V mast = ferryPoint(.85f, 7.23f);
    beam(mast, mast + 4.12f * up, .062f, trim);
    beam(mast + 2.42f * up - starboard * 1.36f, mast + 2.42f * up + starboard * 1.36f, .058f, trim);
    beam(mast + 2.37f * up, mast + bow * 2, .027f, hull);
    block(mast + 2.79f * up, bow * .61f, starboard * .12f, .18f, LIGHT_FOREGROUND * .65f);
    light(mast + 4.14f * up, .075f, FOREGROUND * 7);
    light(ferryPoint(-14, 2.74f, 2.85f), .084f, RED * 8);
    light(ferryPoint(7.41f, 7.27f, 2.69f), .078f, GREEN * 11);
    light(ferryPoint(14, 3.41f, 1.03f), .056f, CYAN * 9);
}

// Convolve the mirrored city with a vertical distribution of unresolved
// capillary wave slopes. Two scales retain finite widths on the light paths.
struct Lookup {
    int w, h;
    std::vector<V> data;
    V &at(int x, int y) { return data[x + y * w]; }
    V sample(float x, float y) {
        float i = fminf(w - 1.001f, fmaxf(0, (x * .45f + .5f) * w - .5f));
        float j = fminf(h - 1.001f, fmaxf(0, y * h * 1.25f - .5f));
        int a = i, b = j;
        return mix(mix(at(a, b), at(a + 1, b), i - a), mix(at(a, b + 1), at(a + 1, b + 1), i - a), j - b);
    }
    void soften(float xWidth, float yWidth) {
        float a = 1 - expf(-.9f / (w * xWidth * .45f)), b = 1 - expf(-.9f / (h * yWidth * 1.25f));
#pragma omp parallel for
        for (int j = 0; j < h; j++) {
            for (int i = 1; i < w; i++)
                at(i, j) = mix(at(i - 1, j), at(i, j), a);
            for (int i = w - 2; i >= 0; i--)
                at(i, j) = mix(at(i + 1, j), at(i, j), a);
        }
#pragma omp parallel for
        for (int i = 0; i < w; i++) {
            for (int j = 1; j < h; j++)
                at(i, j) = mix(at(i, j - 1), at(i, j), b);
            for (int j = h - 2; j >= 0; j--)
                at(i, j) = mix(at(i, j + 1), at(i, j), b);
        }
    }
} streak, smear;
void mirrorCity() {
    int res = std::max(540, height);
    streak.w = int(res / .45f);
    streak.h = int(res * .8f);
    streak.data.resize(streak.w * streak.h);
#pragma omp parallel for schedule(dynamic)
    for (int j = 0; j < streak.h; j++)
        for (int i = 0; i < streak.w; i++) {
            V c;
            for (int k = 0; k < 4; k++) {
                float x = ((i + (k + .5f) * .25f) / streak.w - .5f) / .45f;
                float y = (j + (((3 * k + 1) % 4) + .5f) * .25f) / (streak.h * 1.25f);
                V d;
                if (!reflected.trace(x, y, d)) d = sky(x, y);
                if (y < .023f) d *= sm(.01f, .023f, y);
                c += d;
            }
            streak.at(i, j) = c * .25f;
        }
    streak.soften(.00072f, .0054f);
    smear = streak;
    smear.soften(.003f, .067f);
}

// Tessellate a random directional wave spectrum into a periodic slope field.
// Incommensurable metric scales and rotations decorrelate the wave trains.
constexpr int S = 1024;
V slopes[S * S];
void seaSpectrum() {
    constexpr int count = 91;
    std::vector<float> a(S * count), b(S * count), c(S * count), d(S * count);
    V dir[count];
    for (int i = 0; i < count; i++) {
        float w = 11 + 25 * hash(i, 871), angle = (hash(i, 859) + hash(i, 390) - 1) * 1.44f;
        float k = roundf(w * sinf(angle)), l = roundf(w * cosf(angle));
        dir[i] = norm(V(k, l, 0)) * .00252f;
        for (int j = 0; j < S; j++) {
            float x = TAU * (k * j / S + hash(i, 654)), y = TAU * l * j / S;
            a[j * count + i] = sinf(x);
            b[j * count + i] = cosf(x);
            c[j * count + i] = sinf(y);
            d[j * count + i] = cosf(y);
        }
    }
#pragma omp parallel for
    for (int j = 0; j < S; j++)
        for (int i = 0; i < S; i++) {
            V slope;
            for (int k = 0; k < count; k++) {
                int p = i * count + k, q = j * count + k;
                slope += dir[k] * (a[p] * d[q] + b[p] * c[q]);
            }
            slopes[i + S * j] = slope;
        }
}
V train(float x, float y, float scale) {
    float u = fract(x / scale) * S, v = fract(y / scale) * S;
    int i = int(u) & (S - 1), j = int(v) & (S - 1), k = (i + 1) & (S - 1), l = (j + 1) & (S - 1);
    return mix(mix(slopes[i + j * S], slopes[k + j * S], u - i),
               mix(slopes[i + l * S], slopes[k + l * S], u - i), v - j);
}
V water(float x, float y) {
    float z = eye * F / y, px = x * z / F;
    float footprint = z * pixel / y;
    V a = train(px, z, 58.73f), b = train(z * .31f - px, z + .31f * px, 17.97f);
    V c = train(px + .16f * z, z - .16f * px, 5.72f), d = train(px - .49f * z, z + .49f * px, 1.89f);
    V wave =
        a + b * .96f + c * (.84f * sm(.48f, .025f, footprint)) + d * (.68f * sm(.163f, .012f, footprint));
    V delta = V(px, 0, z) - keel;
    float along = dot(delta, bow), side = fabsf(dot(delta, starboard));
    float foam = 0;
    if (along < 13 && along > -170 && side < 52) {
        float strength = sm(13, -5, along) * expf(along * .026f);
        float drift = sm(-7, -40, along) * (a.y * 43 + b.x * 13);
        float wake = side - 5.91f + .18f * along + wave.x * 24 + wave.y * 10 + drift;
        float swell = strength * bell(wake * .31f);
        wave.y += swell * (.042f * sinf(wake * 5));
        float inner = side - 2.72f + wave.x * 23 + .42f * drift;
        foam = strength * (.34f * bell(wake * .79f) +
                           .17f * bell(inner * .70f) * sm(-10, -19, along) * sm(-57, -18, along));
        foam += .41f * bell((along - 9) * .23f) * bell((wake + 1.11f) * .86f);
        foam *= .36f + .74f * sat(.52f + wave.y * 17);
    }
    V n = norm(V(wave.x, 1, wave.y));
    V dir = norm(V(x, -y, F)), r = refl(dir, n);
    float w = sat(1 - z / 1025);
    // The gallery and the individual piles occlude skylight. At a
    // piling's foot its reflection moves only a fraction of a ripple.
    float shadow = 0;
    if (z > 427 && z < 623 && x > .27f && x < .81f) {
        float dx = (px - 260) / 1.58f, dz = z - 562;
        float radius = sqrtf(sq(dx) + sq(dz));
        float angle = atan2f(dz, dx);
        float along = (fract(64 * angle / TAU + .5f) - .5f) * (33 * TAU / 64);
        float contact = expf(-sq((radius - 33) * .14f) - sq(along * .85f));
        shadow = .53f * sm(62, 26, radius) + .29f * contact;
        w *= 1 - .78f * sm(75, 32, radius);
    }
    // At the waterline the virtual image is fixed to the near hull.
    float nearHull = sm(26, 11, fabsf(x - F * keel.x / keel.z) * keel.z / F) * sm(56, 8, side);
    w = mix(w, sat(.105f + 1 - z / keel.z), nearHull * sm(.107f, .118f, y));
    float sx = mix(x, F * r.x / r.z, w), sy = mix(y, F * r.y / r.z, w);
    sy = fmaxf(.021f, sy);
    float ndv = sat(-dot(n, dir));
    float fresnel = .022f + .978f * powf(1 - ndv, 5);
    V incident = mix(streak.sample(sx, sy), smear.sample(sx, sy), .26f + .24f * sm(.10f, .28f, y));
    V sea =
        DARK_BACKGROUND * (.34f + .4f * sm(.22f, .04f, y)) + SELECTION * (.035f + .35f * sat(wave.y * 9));
    return (sea * (1 - fresnel) + incident * (.91f * fresnel)) * (1 - shadow) + LIGHT_FOREGROUND * foam;
}

} // namespace port

void setup() {
    using namespace port;
    downtown();
    quay();
    span();
    ferry();
    direct.sort();
    reflected.sort();
    mirrorCity();
    seaSpectrum();
}
V scene(float x, float y) {
    using namespace port;
    y -= horizon;
    V c;
    if (direct.trace(x, y, c)) return c;
    if (y < 0) return water(x, -y);
    return sky(x, y);
}
