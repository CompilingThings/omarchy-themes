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
// Falling water has its own three tones (lit, deep, sun), so a bright scene does not bleach it,
// and a grain that widens its strands when the fall is small in the frame.
static V WLIGHT,WDEEP,WSUN;
static float waterGrain=1;
// Sideways sway of the ropes of a fall, growing with the height fallen.
static float waterSway=0;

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
enum Material {STONE,WOOD,METAL,LEAF,GRASS,WATER,GLOW,CLOTH,CLIFF,FOAM,MASONRY,SAND,SNOW,ICE,BED,SEA,POOL,
               BARK,ROOT,MOSS,FLOOR,CAP,SHADE,PEAK,MIRROR=256};
// Surfaces that carry a smooth normal across their facets.
inline bool rounded(int mat){return mat==CLIFF||mat==BARK||mat==ROOT||mat==MOSS||mat==FLOOR||mat==CAP||mat==SNOW||mat==ICE||mat==PEAK;}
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

// Raised pools. Each is a level ellipse through which its own reflected
// copy of the surroundings is seen.
struct Pool {
    V c;float rx,rz,salt;
    bool (*shape)(V)=nullptr;   // the wetted outline, when the ground decides it
    // Where this pool's reflected copies start in the face list, and the
    // face each was copied from (its weathering is looked up there).
    size_t first=0;
    std::vector<uint32_t> from;
    float wobble(float t)const{return 1.03f+.05f*sinf(3*t+salt)+.03f*sinf(7*t);}
    bool holds(V q)const{
        float dx=(q.x-c.x)/rx,dz=(q.z-c.z)/rz;
        if(shape)return fabsf(dx)<1&&fabsf(dz)<1&&shape(q);
        return dx*dx+dz*dz<sq(wobble(atan2f(dz,dx)));
    }
};
static std::vector<Pool> pools;
// Disturbances on still water: rings spreading from a point, with optional
// foam inside (`foam`) or a foam line at the rim of a stone (`edge`).
struct Ripple { V pos; float radius,strength,foam,edge; };
static std::vector<Ripple> ripples;
// Ground height under the water, when a scene supplies it; the shallows
// then show their sand and stones.
static float (*bedLevel)(float,float)=nullptr;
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
V cataract, impacts[2];
// Every fall in the picture: its lip, and the places its water strikes.
static std::vector<V> lips,strikes;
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
    float poolWarm=0,fresnel=.2f,poolSheen=0,murk=1.3f,swell=1;
    V bedTone{.3f,.24f,.16f};
    float skyMirrorPad=0,skyMirror=.82f,waterReflect=1,mirrorGain=1;
    V seaDeep{},seaShallow{};
    float fallBlur=0,topPeak=.048f;
    float mistTint=0,barkMoss=0,leafSnow=1,foamGain=1;
    float moon=0,moonX=.5f,moonY=.2f;V moonTone{};   // a pale disc in the sky
    float ringShade=6;                    // light and dark bands on spreading rings
    float moonSeas=1;                     // grey seas on the disc (0 for the sun)
    float leafGlow=0;                     // light let through a thin crown from behind
    float fallAge=1;                      // short falls whiten as early as tall ones
    float mossLine=0,mossFade=6,rootMoss=0;          // moss climbs the bark this far above the ground
    float floorMoss=.5f;                  // share of the forest floor under moss
    float sunBed=0;                       // sun flecks reach the bed of clear water
    float shoreLine=1;                    // the bright thread along a waterline
    float pebbles=0,pebbleScale=1;        // rounded stones on the bed, and how fine
    float shaftFade=0,shaftLow=0;         // beams thin with distance and with height
    V hazeSun{};float hazeTight=1.6f;     // the air glows towards the sun
    float mistMirror=0;                   // still water mirrors that glow instead of open sky
    V iceDeep{};float iceBlue=.5f;        // the blue inside thick ice, and how much of it shows
    float frozen=0,lakeSnow=.5f;          // the still water is clear ice; share of it under blown snow
    float aurora=0,auroraY=.4f,stars=0;   // northern lights, the height of their lower hem, and stars
    V peakRock{},peakWarm{};              // bare stone between the snows of a mountain
    float sparkle=0;                      // sunlit crystals on fresh snow
} look;
// Light that reaches the ice from the far side, when a scene supplies it.
static V (*iceLight)(V p,V n)=nullptr;
