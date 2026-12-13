// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <omp.h>
using std::min, std::max, std::clamp;
constexpr float PI = 3.14159265359f, TAU = 2*PI;
static int width, height, samples;
static float pixel;

struct V {
    float x,y,z;
    constexpr V(float a=0):x(a),y(a),z(a){}
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    float &operator[](int a) {return a==0?x:a==1?y:z;}
    float operator[](int a) const {return a==0?x:a==1?y:z;}
    V operator-() const {return {-x,-y,-z};}
};
#define VECTOR_OP(OP) \
inline V operator OP(V a,V b){return {a.x OP b.x,a.y OP b.y,a.z OP b.z};} \
inline V &operator OP##=(V &a,V b){return a=a OP b;}
VECTOR_OP(+)
VECTOR_OP(-)
VECTOR_OP(*)
VECTOR_OP(/)
#undef VECTOR_OP
inline float sq(float a){return a*a;}
inline float sat(float a){return clamp(a,0.f,1.f);}
inline float sm(float a,float b,float x){
    float u=sat((x-a)/(b-a));
    return u*u*(3-2*u);
}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(len2(a));}
inline V norm(V a){return a/len(a);}
inline V refl(V i,V n){return i-2*dot(i,n)*n;}
inline float linear(float s){return s<=.04045f ? s/12.92f:powf((s+.055f)/1.055f,2.4f);}
#include "palette.h"
