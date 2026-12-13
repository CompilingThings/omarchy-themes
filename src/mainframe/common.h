// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <omp.h>

typedef float V __attribute__((vector_size(16)));
static inline V v(float x, float y, float z) { return (V){x,y,z,0}; }
#include "palette.h"

#define PI 3.141592653589793f
#define TAU (2.f * PI)
static float pixel;
static int samples;
static _Thread_local int sample_id;
static inline float sq(float x) { return x*x; }
static inline float sat(float x) { return fmaxf(0.f,fminf(1.f,x)); }
static inline float cubic(float x) { return x*x*(3.f-2.f*x); }
static inline float sm(float a, float b, float x) { return cubic(sat((x-a)/(b-a))); }
static inline float lerpf(float a, float b, float k) { return a+(b-a)*k; }
static inline V blend(V a, V b, float k) { return a+(b-a)*k; }
#define mix(a,b,k) _Generic((a),V:blend,default:lerpf)(a,b,k)
static inline float dot(V a, V b) {
    V d=a*b;
    return d[0]+d[1]+d[2];
}
static inline float len(V a) { return sqrtf(dot(a,a)); }
static inline V norm(V a) { return a/len(a); }
static inline V cross(V a,V b) {
    return v(a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]);
}
static inline V refl(V d,V n) { return d-2.f*dot(d,n)*n; }

static inline float bits01(uint32_t s) {
    s=(s^(s>>16))*0x7feb352du;
    s=(s^(s>>15))*0x846ca68bu;
    return (float)((s^(s>>16))>>8)*0x1p-24f;
}
static inline float hash(int i,int j) { return bits01(0x9e3779b1u*i+0x51d7348du*j+2735u); }
static inline float grid2(int i,int j,float u,float w) {
    return mix(mix(hash(i,j),hash(i+1,j),u),mix(hash(i,j+1),hash(i+1,j+1),u),w);
}
static inline float n2(float x,float y) {
    int i=floorf(x),j=floorf(y);
    return grid2(i,j,cubic(x-i),cubic(y-j));
}
static inline float n3(V p) {
    int i=floorf(p[0]),j=floorf(p[1]),k=floorf(p[2]);
    float u=cubic(p[0]-i),w=cubic(p[1]-j);
    return mix(grid2(i+k*7919,j,u,w),grid2(i+(k+1)*7919,j,u,w),cubic(p[2]-k));
}
