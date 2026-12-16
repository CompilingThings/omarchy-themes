// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
// A quad stores the index of the first vertex and the stride to the next
// row. Both triangles interpolate the same normals and material coordinates.
struct Vertex {
    V3 p, n, uv;
};
static std::vector<Vertex> verts;
static void quad(int i, int stride, Prim p) {
    p.type = PATCH;
    p.h0 = i;
    p.hn = stride;
    p.c = verts[i].p;
    p.lo = p.hi = p.c;
    for (int j : {i + 1, i + stride, i + stride + 1}) {
        V3 a = verts[j].p;
        p.lo = {fminf(p.lo.x, a.x), fminf(p.lo.y, a.y), fminf(p.lo.z, a.z)};
        p.hi = {fmaxf(p.hi.x, a.x), fmaxf(p.hi.y, a.y), fmaxf(p.hi.z, a.z)};
    }
    p.U = norm(verts[i + stride].p + verts[i + stride + 1].p - p.c - verts[i + 1].p);
    prims.push_back(p);
}
static inline bool hit_patch(const Prim &p, V3 o, V3 d, float tmin, float &tmax, Hit *h) {
    const Vertex *a = &verts[p.h0], *b = a + 1, *c = a + p.hn, *e = c + 1;
    V3 q = o - a->p, diag = e->p - a->p, per = cross(d, diag);
    float num = dot(q, per);
    // Wood is opaque. Test the triangle on the visible side of the diagonal.
    const Vertex *v = num >= 0 ? b : c;
    V3 side = v->p - a->p;
    float det = dot(side, per);
    if (fabsf(det) < 1e-10f) return false;
    float u = num / det;
    if (u < 0 || u > 1.00003f) return false;
    V3 r = cross(q, side);
    float w = dot(d, r) / det;
    if (w < -.00003f || u + w > 1.00003f) return false;
    float t = dot(diag, r) / det;
    if (t <= tmin || t >= tmax) return false;
    tmax = t;
    if (h) {
        h->face = 0;
        h->t = t;
        h->n = norm(a->n * (1 - u - w) + v->n * u + e->n * w);
        h->lp = a->uv * (1 - u - w) + v->uv * u + e->uv * w;
    }
    return true;
}
