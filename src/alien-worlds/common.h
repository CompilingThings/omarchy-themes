// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Shared camera and material maths. The last lane is unused.
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef float V __attribute__((vector_size(16)));
static inline V v(float x, float y, float z) { return (V){x, y, z, 0}; }
#include "palette.h"

#define PI 3.14159265359f
#define TAU (2.f * PI)
static float pixel;
static int samples;

static inline float sample_y(int s) {
    static const int y4[] = {1,3,0,2};
    static const int y8[] = {2,5,0,3,7,4,1,6};
    // A rank-one lattice with distinct horizontal and vertical projections.
    if (samples==32) return (((13*s+7)&31)+.5f)/32.f;
    return ((samples==4 ? y4[s] : samples==8 ? y8[s] : s)+.5f)/samples;
}

// Transport radiance in linear light. Keep palette coordinates in sRGB for
// pigment ramps and convert back only at the boundary of a lighting pass.
static inline V linear(V c) {
    for (int k=0; k<3; k++)
        c[k] = c[k]<=.04045f ? fmaxf(0,c[k])/12.92f : powf((c[k]+.055f)/1.055f,2.4f);
    return c;
}
static inline V display(V c) {
    for (int k=0; k<3; k++)
        c[k] = c[k]<=.0031308f ? fmaxf(0,c[k])*12.92f : 1.055f*powf(c[k],1.f/2.4f)-.055f;
    return c;
}

static inline float sat(float a) { return fminf(fmaxf(a, 0.f), 1.f); }
static inline float sq(float x) { return x*x; }
static inline float cubic(float x) { return x*x*(3.f-2.f*x); }
static inline float sm(float a, float b, float x) { return cubic(sat((x-a)/(b-a))); }
static inline float lerpf(float a, float b, float t) { return a+(b-a)*t; }
static inline V blend(V a, V b, float t) { return a+(b-a)*t; }
#define mix(a,b,t) _Generic((a), V: blend, default: lerpf)((a),(b),(t))

static inline float dot(V a, V b) {
    V d = a*b;
    return d[0]+d[1]+d[2];
}
static inline float len(V p) { return sqrtf(dot(p,p)); }
static inline V norm(V p) { return p/len(p); }
static inline V cross(V a, V b) {
    return v(a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]);
}
static inline V refl(V i, V n) { return i-2.f*dot(i,n)*n; }

static inline float bits01(uint32_t s) {
    s ^= s>>16;
    s *= 0x7feb352du;
    s ^= s>>15;
    s *= 0x846ca68bu;
    s ^= s>>16;
    return (float)(s>>8)*0x1p-24f;
}
static inline float hash(int x, int y) { return bits01(x*0x9e3779b1u + y*0x51d7348du + 2735u); }

// Interpolate the same lattice in two or three dimensions.
static inline float lattice(uint32_t k, float u, float w) {
    uint32_t j = k+0x51d7348du;
    return mix(mix(bits01(k), bits01(k+0x9e3779b1u), u),
               mix(bits01(j), bits01(j+0x9e3779b1u), u), w);
}
static inline float n2(float x, float y) {
    int i = (int)floorf(x), j = (int)floorf(y);
    return lattice(i*0x9e3779b1u + j*0x51d7348du + 2735u, cubic(x-i), cubic(y-j));
}
static inline float n3(V p) {
    int i = (int)floorf(p[0]), j = (int)floorf(p[1]), l = (int)floorf(p[2]);
    uint32_t k = i*0x9e3779b1u + j*0x51d7348du + l*0x87c75b97u + 2735u;
    float u = cubic(p[0]-i), w = cubic(p[1]-j);
    return mix(lattice(k,u,w), lattice(k+0x87c75b97u,u,w), cubic(p[2]-l));
}
static inline float fbm(float x, float y, int octaves) {
    float f = .5f, a = .5f;
    for (int i=0; i<octaves; i++) {
        f += (n2(x,y)-.5f)*a;
        float t = x*1.63f - y*1.21f + 3.47f;
        y = x*1.21f + y*1.63f + 1.15f;
        x = t;
        a *= .5f;
    }
    return f;
}
static inline float fbm3(V p, int octaves) {
    float f = .5f, a = .5f;
    for (int i=0; i<octaves; i++) {
        f += (n3(p)-.5f)*a;
        p = v(p[2]*1.63f-p[1]*1.21f, p[2]*1.21f+p[1]*1.63f, p[0]*2.03f) + v(7.2f, 2.3f, 3.4f);
        a *= .5f;
    }
    return f;
}

// Star radii are angular. Convolving each point with a small pixel footprint
// keeps even the faint ones visible in a low resolution proof.
static inline V stars(float x, float y) {
    V c = v(0,0,0);
    for (int i=0; i<3; i++) {
        float grid = 18.f+43.f*i;
        float u = x*grid+13.f*i, w = y*grid;
        int ix = (int)floorf(u), iy = (int)floorf(w);
        float b = hash(ix+177,iy-i);
        if (b < .52f) continue;
        float dx = u-ix-.14f-.72f*hash(ix,iy+358);
        float dy = w-iy-.14f-.72f*hash(ix,iy-182);
        float size = (.00019f+.00026f*sq(b)) / (1.f+.6f*i);
        float area = sq(size)+.14f*sq(pixel);
        float d = (dx*dx+dy*dy)/(grid*grid*area);
        if (d>220.f) continue;
        float light = (expf(-d)+.084f*expf(-.10f*d)+.017f*expf(-.022f*d))*sq(size)/area;
        c += mix(BRIGHT_BLUE,FOREGROUND,hash(ix-90,iy)) * (light*(.15f+.98f*sq(sq(b)))/(1.f+.36f*i));
    }
    return c;
}
