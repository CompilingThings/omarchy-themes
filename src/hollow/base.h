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
// Scene roles. Each picture maps its own Omarchy palette onto these names.
static V BACKGROUND,DARKER_BACKGROUND,FOREGROUND,LIGHT_FOREGROUND,MUTED;
static V RED,YELLOW,ORANGE,GREEN,CYAN,BLUE,MAGENTA,BROWN;
// Falling water: a grain that widens its strands and bands when the fall is small in the frame,
// and a sway that bends the ropes sideways by the height they have fallen (a tall fall stays wavy).
static float waterGrain=1.6f,waterSway=1;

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
enum Material {STONE,WOOD,METAL,LEAF,GRASS,WATER,GLOW,CLOTH,CLIFF,FOAM,MASONRY,SAND,SNOW,ICE,BED,SEA,POOL,MIRROR=256};
struct Face {V a,b,c,albedo; int mat;};
struct Light {V pos,col; float range; bool sparkle=true;};
static std::vector<Face> faces;
static std::vector<Light> lights;
// Pools of daylight under openings in a roof: position, tint and reach.
static std::vector<Light> skylights;
inline void point(V p,V c,float r,bool sparkle=true){lights.push_back({p,c,r,sparkle});}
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

// Raised pools. Each is a level ellipse through which its own reflected
// copy of the surroundings is seen.
struct Pool {
    V c;float rx,rz,salt;
    float wobble(float t)const{return 1.03f+.05f*sinf(3*t+salt)+.03f*sinf(7*t);}
    bool holds(V q)const{
        float dx=(q.x-c.x)/rx,dz=(q.z-c.z)/rz;
        return dx*dx+dz*dz<sq(wobble(atan2f(dz,dx)));
    }
};
static std::vector<Pool> pools;

// What disturbs the lake: rings spreading from a point, and patches of foam.
struct Swell {V pos;float reach,wave,amp;};
struct Froth {V pos;float radius,gain;};
static std::vector<Swell> swells;
static std::vector<Froth> froths;

// Distance from any point of the lake to the nearest thing that breaks its
// surface: a shore, a stone, a stem. Filled in when the lake is flooded.
struct ShoreMap {
    float x0=0,z0=0,cell=1,far=3;
    int nx=0,nz=0;
    std::vector<float> d;
    std::vector<std::array<float,4>> marks;
    void mark(V a,V b){marks.push_back({a.x,a.z,b.x,b.z});}
    void finish(){
        if(marks.empty())return;
        float x1=-1e9f,z1=-1e9f;x0=z0=1e9f;
        for(auto &m:marks){
            x0=std::min({x0,m[0],m[2]});x1=std::max({x1,m[0],m[2]});
            z0=std::min({z0,m[1],m[3]});z1=std::max({z1,m[1],m[3]});
        }
        x0=std::max(x0,-160.f)-far;z0=std::max(z0,-200.f)-far;x1=std::min(x1,160.f)+far;z1=std::min(z1,120.f)+far;
        cell=std::max(.04f,std::max(x1-x0,z1-z0)/3000);
        nx=int((x1-x0)/cell)+2;nz=int((z1-z0)/cell)+2;
        d.assign(size_t(nx)*nz,far);
        for(auto &m:marks){
            float l=hypotf(m[2]-m[0],m[3]-m[1]);
            int n=int(l/(cell*.5f))+1;
            for(int i=0;i<=n;i++){
                float t=float(i)/n;
                int x=int((mix(m[0],m[2],t)-x0)/cell),z=int((mix(m[1],m[3],t)-z0)/cell);
                if(unsigned(x)<unsigned(nx)&&unsigned(z)<unsigned(nz))d[size_t(z)*nx+x]=0;
            }
        }
        // Two sweeps spread the distance outwards from the marked cells.
        const float s=cell,g=cell*1.4142f;
        for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            float &v=d[size_t(z)*nx+x];
            if(x)v=std::min(v,d[size_t(z)*nx+x-1]+s);
            if(z){
                v=std::min(v,d[size_t(z-1)*nx+x]+s);
                if(x)v=std::min(v,d[size_t(z-1)*nx+x-1]+g);
                if(x+1<nx)v=std::min(v,d[size_t(z-1)*nx+x+1]+g);
            }
        }
        for(int z=nz-1;z>=0;z--)for(int x=nx-1;x>=0;x--){
            float &v=d[size_t(z)*nx+x];
            if(x+1<nx)v=std::min(v,d[size_t(z)*nx+x+1]+s);
            if(z+1<nz){
                v=std::min(v,d[size_t(z+1)*nx+x]+s);
                if(x)v=std::min(v,d[size_t(z+1)*nx+x-1]+g);
                if(x+1<nx)v=std::min(v,d[size_t(z+1)*nx+x+1]+g);
            }
        }
        marks.clear();marks.shrink_to_fit();
    }
    float at(float x,float z)const{
        if(d.empty())return far;
        float fx=(x-x0)/cell-.5f,fz=(z-z0)/cell-.5f;
        int ix=int(floorf(fx)),iz=int(floorf(fz));
        if(ix<0||iz<0||ix>=nx-1||iz>=nz-1)return far;
        float a=fx-ix,b=fz-iz;
        const float *r=&d[size_t(iz)*nx+ix];
        return mix(mix(r[0],r[1],a),mix(r[nx],r[nx+1],a),b);
    }
};
static ShoreMap shore;
int scene,W,H,spp;
struct Camera {
    V eye,forward,up,right{1,0,0};
    float focal,span=50,dist=57,tilt;
    // Orbit the origin: `angle` tilts the view down, `turn` swings it round.
    void set(float angle,float width=50,float distance=57,float turn=0) {
        tilt=angle*PI/180; span=width; dist=distance;
        float yaw=turn*PI/180;
        right=X*cosf(yaw)-Z*sinf(yaw);
        V level=-Z*cosf(yaw)-X*sinf(yaw);
        forward=level*cosf(tilt)-Y*sinf(tilt);
        up=cross(right,forward); eye=-forward*dist; focal=W*dist/span;
    }
    V project(V p) const {
        p-=eye;
        float z=dot(p,forward), f=focal/z;
        return V{W*.5f+dot(p,right)*f,H*.5f-dot(p,up)*f,z};
    }
    V ray(float x,float y) const {
        return forward+right*((x-.5f*W)/focal)+up*((.5f*H-y)/focal);
    }
    V at(float u,float v,float depth) const {return eye+ray(u*W,v*H)*depth;}
} cam;
V sun, key, dome, bounce, haze, zenith, horizon, cloudTop, cloudShade;
V cataract, impacts[2];
float fogRate, sunX, sunY;
// Per-picture look. Every scene sets these before it builds its geometry.
struct Look {
    float moss=1,snow=0,strata=0,wet=1,joints=1,lamina=0,laminaFreq=6;   // rock dressing
    V mossTint{},bandA{},bandB{};
    float cloudFloor=-25;                 // level of the stratus deck
    float shaft=.00023f,shaftNear=.64f,shaftFar=25;
    V glow{};float glowGain=.1f;          // sun aureole in the sky
    float exposure=1,topShade=.46f,bloom=.035f,vignette=.84f;
    float lightSpan=63;                   // width covered by the sun map
    float waterLevel=-1e9f;               // planar mirror, when present
    V waterBody{};float ripple=1;
    V flowerA{},flowerB{};
    bool fineNeedles=false;
    float skyWisps=.38f;
    V ambientPos{},ambientShade{1,1,1};float ambientRange=0,ambientFloor=1; // enclosed places
    float sunDisk=0,lowFog=0,lowFogY=0,lowFogScale=4,shaftSoft=9,shaftDust=0,cloudShadow=0,cloudDensity=1.33f;
    V lowFogCol{};
    float poolWarm=0,fresnel=.2f,poolSheen=0,skyMirror=.82f,waterReflect=1,mirrorGain=1;
    V seaDeep{},seaShallow{};
    float fallBlur=0,topPeak=.048f;
    float mistTint=0,barkMoss=0,leafSnow=1,foamGain=1;
    bool enclosed=false;                  // no sun beyond the edge of the sun map
    float shaftSteps=1;                   // finer marching for narrow beams
    float glowHalo=1,fogStart=1.04f,shaftCeil=1e9f;   // no beams in the open air above
    float foamSun=1.25f,foamShade=.75f;   // falling water in and out of the sun
    float sprayReach=1;                   // size of the spray zone round an impact
    float vineGain=1;                     // brightness of creeper leaves
    V waterShallow{};float shoreSlope=.55f,wetBand=.3f,lakeFoam=1,lakeGlint=1;
} look;
