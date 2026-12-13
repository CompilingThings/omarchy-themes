// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <omp.h>
#include <png.h>

constexpr float PI=3.14159265359f, TAU=2*PI;
struct V {
    float x,y,z;
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float t)const{return {x*t,y*t,z*t};}
    V operator/(float t)const{return *this*(1/t);}
    void operator+=(V b){*this=*this+b;}
    void operator-=(V b){*this=*this-b;}
    void operator*=(float b){*this=*this*b;}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},one{1,1,1};
inline V operator*(float t,V a){return a*t;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V v){return sqrtf(dot(v,v));}
inline V norm(V v){return v/sqrtf(dot(v,v)+1.e-25f);}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float cubic(float a){return a*a*(3-2*a);}
inline float sm(float a,float b,float t){return cubic(sat((t-a)/(b-a)));}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline V axis(float angle){return X*cosf(angle)+Z*sinf(angle);}
inline V lin(V c){
    auto decode=[](float t){return t<=.04045f?t/12.92f:powf((t+.055f)/1.055f,2.4f);};
    return {decode(c.x),decode(c.y),decode(c.z)};
}
#include "palette.h"

// Coordinate hashes are independent of thread scheduling. The sequence is
// used only for constructing the geometry, before scan conversion starts.
static uint32_t seed;
inline uint32_t smear(uint32_t x){
    x^=x>>16; x*=0x7feb352du; x^=x>>15; x*=0x846ca68bu;
    return x^(x>>16);
}
inline float value(uint32_t x){return (smear(x)>>8)*0x1p-24f;}
inline float rnd(){return value(seed+=0x9e3779b9u);}
inline float rnd(float a,float b){return mix(a,b,rnd());}
inline int ri(int n){return int(n*rnd());}
inline uint32_t grid(int x,int y,int z=0){return 0xd168aaadu*x+0xaf723597u*y+0x8d12e231u*z;}
inline float noise(V p) {
    int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);
    float u=cubic(p.x-x),v=cubic(p.y-y),w=cubic(p.z-z);
    uint32_t q=grid(x,y,z);
    auto layer=[&](uint32_t h){
        auto row=[&](uint32_t k){return mix(value(k),value(k+grid(1,0)),u);};
        return mix(row(h),row(h+grid(0,1)),v);
    };
    return mix(layer(q),layer(q+grid(0,0,1)),w);
}
inline float signedN(V p){return 2*noise(p)-1;}
enum Material {STONE,WOOD,METAL,LEAF,GRASS,WATER,GLOW,CLOTH,CLIFF,FOAM,MASONRY};
struct Face {V a,b,c,albedo; int mat;};
struct Light {V pos,col; float range;};
static std::vector<Face> faces;
static std::vector<Light> lights;
inline void point(V p,V c,float r){lights.push_back({p,c,r});}
inline void tri(V a,V b,V c,V color,int mat=STONE){faces.push_back({a,b,c,color,mat});}
inline void quad(V a,V b,V c,V d,V color,int mat=STONE){
    tri(a,b,c,color,mat);tri(c,d,a,color,mat);
}
static void box(V p,V u,V v,V w,V col,int mat=STONE){
    for(int i=0;i<3;i++){
        quad(p-u-v-w,p+u-v-w,p+u+v-w,p-u+v-w,col,mat);
        quad(p-u-v+w,p+u-v+w,p+u+v+w,p-u+v+w,col,mat);
        std::swap(u,v);std::swap(v,w);
    }
}
static void tube(V a,V b,float ra,float rb,int sides,V col,int mat=WOOD){
    V d=norm(b-a),u=norm(cross(d,fabsf(d.x)<.8f?X:Z)),v=cross(d,u),q=u;
    for(int i=1;i<=sides;i++){
        float t=TAU*i/sides;V r=i==sides?u:u*cosf(t)+v*sinf(t);
        if(ra>0){tri(a+ra*q,b+rb*q,a+ra*r,col,mat);tri(a,a+ra*r,a+ra*q,col,mat);}
        if(rb>0){tri(a+ra*r,b+rb*q,b+rb*r,col,mat);tri(b,b+rb*q,b+rb*r,col,mat);}
        q=r;
    }
}
static void ball(V p,V r,int n,V col,int mat=STONE){
    int m=std::max(3,n/2);
    auto vertex=[&](int i,int j){
        float t=PI*(float(j)/m-.5f);
        return p+r*(axis(TAU*(i%n)/n)*cosf(t)+Y*sinf(t));
    };
    for(int j=0;j<m;j++){
        V a=vertex(0,j),b=vertex(0,j+1);
        for(int i=1;i<=n;i++){
            V c=vertex(i,j+1),d=vertex(i,j);
            quad(a,b,c,d,col,mat);a=d;b=c;
        }
    }
}

int scene,W,H,spp;
struct Camera {
    V eye,forward,up;
    float focal,span=50,dist=57,tilt;
    void set(float angle,float width=50,float distance=57) {
        tilt=angle*PI/180; span=width; dist=distance;
        forward=-Z*cosf(tilt)-Y*sinf(tilt);
        up=cross(X,forward); eye=-forward*dist; focal=W*dist/span;
    }
    V project(V p) const {
        p-=eye;
        float z=dot(p,forward), f=focal/z;
        return V{W*.5f+p.x*f,H*.5f-dot(p,up)*f,z};
    }
    V ray(float x,float y) const {
        return forward+X*((x-.5f*W)/focal)+up*((.5f*H-y)/focal);
    }
    V at(float u,float v,float depth) const {return eye+ray(u*W,v*H)*depth;}
} cam;
V sun, key, dome, bounce, haze, zenith, horizon, cloudTop, cloudShade;
V beacon, chimney, cataract, impacts[2];
float fogRate, sunX, sunY;
