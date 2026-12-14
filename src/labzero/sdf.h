// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Signed-distance modelling kit for the robot: vectors, frames, hard-surface
// primitives (rounded and chamfered boxes, lathe parts, extruded outlines),
// chamfered booleans, and a part list that is sphere-traced with per-part
// bounding boxes. Model units: 1000 from sole to ear tip, x forward, y up,
// z toward the default camera.
namespace model {
struct V {
    float x=0,y=0,z=0;
    V()=default;
    V(double X,double Y,double Z):x(X),y(Y),z(Z){}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(double k)const{return {x*k,y*k,z*k};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V& operator+=(V b){return *this=*this+b;}
};
inline float dp(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dp(a,a));}
inline V unit(V a){return a*(1.f/max(1e-9f,len(a)));}
inline V blend(V a,V b,double t){return a+(b-a)*t;}
inline float sat(float a){return a<0?0:a>1?1:a;}
inline double smooth(double a,double b,double x){double t=sat((x-a)/(b-a));return t*t*(3-2*t);}
inline double gauss(double t){return exp(-t*t);}
inline V pigment(C c){return {decode(c.r),decode(c.g),decode(c.b)};}
const V silk=pigment(fg),cold=pigment(ice),rose=pigment(ear),ink=pigment(bg),slate=pigment(panel);
bool proof=true;

// A frame: origin and three orthonormal axes written in parent coordinates.
struct F {
    V o,a{1,0,0},b{0,1,0},c{0,0,1};
    V in(V p)const{V q=p-o;return {dp(q,a),dp(q,b),dp(q,c)};}
    V dir(V d)const{return {dp(d,a),dp(d,b),dp(d,c)};}
    V out(V l)const{return o+a*l.x+b*l.y+c*l.z;}
    V vec(V l)const{return a*l.x+b*l.y+c*l.z;}
    F at(V l)const{F f=*this;f.o=out(l);return f;}
    // Child frame given in local coordinates.
    F sub(V l,V la,V lb)const{
        F f;f.o=out(l);f.b=unit(vec(lb));f.c=unit(cross(vec(la),f.b));f.a=cross(f.b,f.c);return f;
    }
};
// Frame whose y axis is `up`, x axis as close to `fwd` as possible.
inline F frame(V o,V up,V fwd){
    F f;f.o=o;f.b=unit(up);f.c=unit(cross(fwd,f.b));
    if(len(cross(fwd,f.b))<1e-4f)f.c=unit(cross(V{.31,.2,.93},f.b));
    f.a=cross(f.b,f.c);return f;
}
inline V rotZ(V p,double r){return {p.x*cos(r)-p.y*sin(r),p.x*sin(r)+p.y*cos(r),p.z};}
inline V rotY(V p,double r){return {p.x*cos(r)+p.z*sin(r),p.y,-p.x*sin(r)+p.z*cos(r)};}
inline V rotX(V p,double r){return {p.x,p.y*cos(r)-p.z*sin(r),p.y*sin(r)+p.z*cos(r)};}
inline V axisTurn(V p,V k,double r){k=unit(k);return p*cos(r)+cross(k,p)*sin(r)+k*(dp(k,p)*(1-cos(r)));}

// ---- distance primitives (local space) ----
inline float l2(float a,float b){return sqrtf(a*a+b*b);}
inline float box(V p,V b,float r=0){
    float x=fabsf(p.x)-b.x+r,y=fabsf(p.y)-b.y+r,z=fabsf(p.z)-b.z+r;
    float ox=max(x,0.f),oy=max(y,0.f),oz=max(z,0.f);
    return sqrtf(ox*ox+oy*oy+oz*oz)+min(max(x,max(y,z)),0.f)-r;
}
inline float cap2(float radial,float axial,float r){ // capped profile with edge radius
    float a=radial+r,b=axial+r;
    return min(max(a,b),0.f)+l2(max(a,0.f),max(b,0.f))-r;
}
inline float cylY(V p,float R,float h,float r=0){return cap2(l2(p.x,p.z)-R,fabsf(p.y)-h,r);}
inline float cylZ(V p,float R,float h,float r=0){return cap2(l2(p.x,p.y)-R,fabsf(p.z)-h,r);}
inline float cylX(V p,float R,float h,float r=0){return cap2(l2(p.y,p.z)-R,fabsf(p.x)-h,r);}
// Chamfered cylinder: 45 degree edge of width c.
inline float chamCylZ(V p,float R,float h,float c){
    float a=l2(p.x,p.y)-R,b=fabsf(p.z)-h;return max(max(a,b),(a+b+c)*.70710678f);
}
inline float chamCylY(V p,float R,float h,float c){
    float a=l2(p.x,p.z)-R,b=fabsf(p.y)-h;return max(max(a,b),(a+b+c)*.70710678f);
}
inline float chamCylX(V p,float R,float h,float c){
    float a=l2(p.y,p.z)-R,b=fabsf(p.x)-h;return max(max(a,b),(a+b+c)*.70710678f);
}
inline float sphere(V p,float r){return len(p)-r;}
inline float capsule(V p,V a,V b,float r){
    V pa=p-a,ba=b-a;float h=clamp(dp(pa,ba)/dp(ba,ba),0.f,1.f);return len(pa-ba*h)-r;
}
// Cone with round ends from y=0 (radius r1) down to y=-h (radius r2).
inline float taper(V p,float h,float r1,float r2){
    float q=l2(p.x,p.z),y=-p.y;
    float b=(r1-r2)/h,a=sqrtf(max(0.f,1-b*b)),k=-q*b+y*a;
    if(k<0)return l2(q,y)-r1;
    if(k>a*h)return l2(q,y-h)-r2;
    return q*a+y*b-r1;
}
inline float torusZ(V p,float R,float r){return l2(l2(p.x,p.y)-R,p.z)-r;}
inline float torusY(V p,float R,float r){return l2(l2(p.x,p.z)-R,p.y)-r;}
inline float ellipsoid(V p,V r){
    float k0=len({p.x/r.x,p.y/r.y,p.z/r.z}),k1=len({p.x/(r.x*r.x),p.y/(r.y*r.y),p.z/(r.z*r.z)});
    return k1>1e-9f?k0*(k0-1)/k1:-min(r.x,min(r.y,r.z));
}
// Box whose x/z half-size runs from b0 at y=-h to b1 at y=+h.
inline float tbox(V p,float x0,float z0,float x1,float z1,float h,float r=0){
    float t=clamp((p.y+h)/(2*h),0.f,1.f);
    float sx=(x1-x0)/(2*h),sz=(z1-z0)/(2*h);
    return box(p,{x0+(x1-x0)*t,h,z0+(z1-z0)*t},r)/sqrtf(1+max(sx*sx,sz*sz));
}
struct P2 {float x,y;};
using Outline=vector<P2>;
inline float poly(const Outline& v,float x,float y){
    int n=v.size();float d=1e18f,s=1;
    for(int i=0,j=n-1;i<n;j=i,i++){
        float ex=v[j].x-v[i].x,ey=v[j].y-v[i].y,wx=x-v[i].x,wy=y-v[i].y;
        float t=clamp((wx*ex+wy*ey)/(ex*ex+ey*ey),0.f,1.f),bx=wx-ex*t,by=wy-ey*t;
        d=min(d,bx*bx+by*by);
        bool c1=y>=v[i].y,c2=y<v[j].y,c3=ex*wy>ey*wx;
        if((c1&&c2&&c3)||(!c1&&!c2&&!c3))s=-s;
    }
    return s*sqrtf(d);
}
// Extrude a 2D distance d2 to half-thickness h with a chamfer c on the rim.
inline float slab(float d2,float w,float h,float c=0){
    float b=fabsf(w)-h;
    return c>0?max(max(d2,b),(d2+b+c)*.70710678f):max(d2,b);
}
inline float cmax(float a,float b,float c){return max(max(a,b),(a+b+c)*.70710678f);}  // chamfered intersection
inline float cmin(float a,float b,float c){return min(min(a,b),(a+b-c)*.70710678f);}  // chamfered union
inline float cut(float a,float b){return max(a,-b);}
inline float groove(float a,float line,float w){return max(a,w-fabsf(line));} // slot of half-width w along line=0

// Box with 45 degree chamfers of width c on every edge.
inline float cbox(V p,V b,float c){
    float x=fabsf(p.x)-b.x,y=fabsf(p.y)-b.y,z=fabsf(p.z)-b.z;
    float d=max(x,max(y,z));
    return max(d,max(max(x+y,y+z),x+z)*.70710678f+c*.70710678f);
}
// Chamfered box whose x/z half-size runs from (x0,z0) at y=-h to (x1,z1) at y=+h.
inline float tcbox(V p,float x0,float z0,float x1,float z1,float h,float c){
    float t=clamp((p.y+h)/(2*h),0.f,1.f);
    float sx=(x1-x0)/(2*h),sz=(z1-z0)/(2*h);
    return cbox(p,{x0+(x1-x0)*t,h,z0+(z1-z0)*t},c)/sqrtf(1+max(sx*sx,sz*sz));
}
// Eight-sided bar from y=0 (half-width r1) down to y=-h (r2).
inline float octbar(V p,float h,float r1,float r2){
    float t=clamp(-p.y/h,0.f,1.f),r=r1+(r2-r1)*t;
    float x=fabsf(p.x),z=fabsf(p.z);
    float side=max(max(x,z),(x+z)*.70710678f*1.0824f)-r;
    return max(side,max(p.y,-p.y-h))/sqrtf(1+(r1-r2)*(r1-r2)/(h*h));
}

enum Mat:uint8_t { CREAM,GRAPH,STEEL,CLOTH,LINING,ICE,ICEDIM,PINK,GLASS,RUBBER,PAPER,SCREEN,INKED,MATS };
struct Hit {float d;uint8_t m;};
inline Hit U(Hit a,Hit b){return a.d<b.d?a:b;}
inline Hit H(float d,Mat m){return {d,m};}

struct Part {
    F f;
    function<Hit(V)> fn;
    V lo,hi;             // local bounds
    float k=1;           // distance scale for inexact fields
};
struct Rig {
    vector<Part> parts;
    // Add a part. `guess` is a generous local half-size; the true bounds are
    // measured on a grid so that tracing can skip the part early.
    void add(F f,V centre,V guess,function<Hit(V)> fn,float k=1){
        Part p;p.f=f;p.fn=move(fn);p.k=k;
        constexpr int n=28;
        V cell=guess*(2./n);float reach=len(cell)*.5f/k;
        V lo{1e9,1e9,1e9},hi{-1e9,-1e9,-1e9};
        bool edge=false;
        for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int l=0;l<n;l++){
            V q=centre-guess+V{(i+.5)*cell.x,(j+.5)*cell.y,(l+.5)*cell.z};
            if(p.fn(q).d>reach)continue;
            lo={min(lo.x,q.x),min(lo.y,q.y),min(lo.z,q.z)};
            hi={max(hi.x,q.x),max(hi.y,q.y),max(hi.z,q.z)};
            edge|=i==0||j==0||l==0||i==n-1||j==n-1||l==n-1;
        }
        if(lo.x>hi.x)return;
        if(edge&&getenv("RIGCHECK"))fprintf(stderr,"part %zu touches its guess box\n",parts.size());
        p.lo=lo-cell*.5-V{2,2,2};p.hi=hi+cell*.5+V{2,2,2};
        parts.push_back(move(p));
    }
    // Distance and material at a model-space point.
    Hit at(V p,float best=1e9f)const{
        Hit h{best,0};
        for(auto& q:parts){
            V l=q.f.in(p);
            float dx=max({q.lo.x-l.x,l.x-q.hi.x,0.f}),dy=max({q.lo.y-l.y,l.y-q.hi.y,0.f}),dz=max({q.lo.z-l.z,l.z-q.hi.z,0.f});
            if(dx*dx+dy*dy+dz*dz>=h.d*h.d&&h.d>0)continue;
            Hit e=q.fn(l);e.d*=q.k;
            if(e.d<h.d)h=e;
        }
        return h;
    }
    V normal(V p)const{
        const float e=.11f;
        static const V k[4]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};
        V n;
        for(auto d:k)n+=d*at(p+d*e,6).d;
        return unit(n);
    }
    struct Span {const Part* part;V o,d;float t0,t1;};
    // Sphere trace. Returns the distance along the ray or -1; `soft` gets the
    // penumbra estimate for shadow rays (k = sharpness).
    float trace(V o,V d,float tmin,float tmax,Hit* hit=nullptr,float k=0,float* soft=nullptr)const{
        Span spans[96];int n=0;
        float start=tmax,end=tmin;
        for(auto& q:parts){
            V lo=q.f.in(o),ld=q.f.dir(d);
            float a=tmin,b=tmax;
            const float* po=&lo.x;const float* pd=&ld.x;const float* pl=&q.lo.x;const float* ph=&q.hi.x;
            bool ok=true;
            for(int i=0;i<3&&ok;i++){
                if(fabsf(pd[i])<1e-7f){ok=po[i]>=pl[i]&&po[i]<=ph[i];continue;}
                float u=(pl[i]-po[i])/pd[i],v=(ph[i]-po[i])/pd[i];
                if(u>v)swap(u,v);
                a=max(a,u);b=min(b,v);ok=a<=b;
            }
            if(!ok||n==96)continue;
            spans[n++]={&q,lo,ld,a,b};start=min(start,a);end=max(end,b);
        }
        float t=start,shade=1;
        for(int step=0;step<400&&t<=end;step++){
            float best=1e9f,near=1e9f;uint8_t m=0;
            for(int i=0;i<n;i++){
                auto& s=spans[i];
                if(t>s.t1)continue;
                if(t<s.t0){best=min(best,s.t0-t+.01f);continue;}
                Hit e=s.part->fn(s.o+s.d*t);e.d*=s.part->k;
                near=min(near,e.d);
                if(e.d<best){best=e.d;m=e.m;}
            }
            if(near<.035f){if(hit)*hit={t,m};if(soft)*soft=0;return t;}
            if(k>0&&near<1e8f)shade=min(shade,k*near/(t-tmin+.6f));
            t+=max(best,.02f);
        }
        if(soft)*soft=shade;
        return -1;
    }
};
}
