// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Vector maths, distance functions, noise, lights and the ray tracer shared
// by all five pictures. Lengths are millimetres. Colours are linear light.

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

typedef float V __attribute__((vector_size(16)));
#define v3(x,y,z) ((V){(x),(y),(z),0.f})
#define PI 3.14159265f

static inline float dot(V a, V b) { V c=a*b; return c[0]+c[1]+c[2]; }
static inline float len(V a) { return sqrtf(dot(a,a)); }
static inline V norm(V a) { return a/(len(a)+1e-20f); }
static inline V cross(V a, V b) {
    return v3(a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]);
}
static inline float sq(float x) { return x*x; }
static inline float clampf(float x, float a, float b) { return x<a?a:(x>b?b:x); }
static inline float mixf(float a, float b, float t) { return a+(b-a)*t; }
static inline V mixv(V a, V b, float t) { return a+(b-a)*t; }
static inline float sm(float a, float b, float x) {
    float t=clampf((x-a)/(b-a),0.f,1.f);
    return t*t*(3.f-2.f*t);
}
static inline float len2(float x, float y) { return sqrtf(x*x+y*y); }
static inline V reflectv(V d, V n) { return d-n*(2.f*dot(d,n)); }
static inline float lum(V c) { return .2126f*c[0]+.7152f*c[1]+.0722f*c[2]; }
static inline V rotY(V p, float a) {
    float c=cosf(a), s=sinf(a);
    return v3(c*p[0]+s*p[2], p[1], -s*p[0]+c*p[2]);
}
static inline V rotX(V p, float a) {
    float c=cosf(a), s=sinf(a);
    return v3(p[0], c*p[1]-s*p[2], s*p[1]+c*p[2]);
}
static inline V rotZ(V p, float a) {
    float c=cosf(a), s=sinf(a);
    return v3(c*p[0]-s*p[1], s*p[0]+c*p[1], p[2]);
}

// ---------------------------------------------------------------- noise
static inline uint32_t hashu(uint32_t x) {
    x^=x>>16; x*=0x7feb352dU; x^=x>>15; x*=0x846ca68bU; x^=x>>16;
    return x;
}
static inline float hash3(int x, int y, int z) {
    return hashu((uint32_t)x*73856093U^(uint32_t)y*19349663U^(uint32_t)z*83492791U)*(1.f/4294967296.f);
}
static inline float hash1(int x) { return hashu((uint32_t)x*2654435761U+12345U)*(1.f/4294967296.f); }
static float noise3(V p) {
    float fx=floorf(p[0]), fy=floorf(p[1]), fz=floorf(p[2]);
    int ix=(int)fx, iy=(int)fy, iz=(int)fz;
    float x=p[0]-fx, y=p[1]-fy, z=p[2]-fz;
    x=x*x*x*(x*(x*6.f-15.f)+10.f);
    y=y*y*y*(y*(y*6.f-15.f)+10.f);
    z=z*z*z*(z*(z*6.f-15.f)+10.f);
    float a=mixf(hash3(ix,iy,iz),hash3(ix+1,iy,iz),x);
    float b=mixf(hash3(ix,iy+1,iz),hash3(ix+1,iy+1,iz),x);
    float c=mixf(hash3(ix,iy,iz+1),hash3(ix+1,iy,iz+1),x);
    float d=mixf(hash3(ix,iy+1,iz+1),hash3(ix+1,iy+1,iz+1),x);
    return mixf(mixf(a,b,y),mixf(c,d,y),z);
}
// Octaves finer than the pixel footprint fw are faded out, so textures never
// turn into speckle.
static float fbm(V p, int oct, float fw) {
    float s=0.f, a=.5f, f=1.f, n=0.f;
    for (int i=0; i<oct; i++) {
        float k=1.f-sm(.25f,.6f,fw*f);
        if (k<=0.f) break;
        s+=a*k*noise3(p*f+v3(17.f*i,31.f*i,7.f*i));
        n+=a;
        a*=.5f; f*=2.03f;
    }
    return n>0.f ? s/n : .5f;
}

// ---------------------------------------------------- distance functions
static inline float sdSphere(V p, float r) { return len(p)-r; }
static inline float sdBox(V p, V b) {
    float x=fabsf(p[0])-b[0], y=fabsf(p[1])-b[1], z=fabsf(p[2])-b[2];
    float o=sqrtf(sq(fmaxf(x,0.f))+sq(fmaxf(y,0.f))+sq(fmaxf(z,0.f)));
    return o+fminf(fmaxf(x,fmaxf(y,z)),0.f);
}
static inline float sdRBox(V p, V b, float r) { return sdBox(p, b-v3(r,r,r))-r; }
static inline float sdBox2(float px, float py, float bx, float by) {
    float x=fabsf(px)-bx, y=fabsf(py)-by;
    return len2(fmaxf(x,0.f),fmaxf(y,0.f))+fminf(fmaxf(x,y),0.f);
}
// Upright cylinder of radius r and half height h, edges rounded by rr.
static inline float sdCylY(V p, float r, float h, float rr) {
    float x=len2(p[0],p[2])-r+rr, y=fabsf(p[1])-h+rr;
    return fminf(fmaxf(x,y),0.f)+len2(fmaxf(x,0.f),fmaxf(y,0.f))-rr;
}
static inline float sdCylZ(V p, float r, float h, float rr) {
    return sdCylY(v3(p[0],p[2],p[1]), r, h, rr);
}
static inline float sdCylX(V p, float r, float h, float rr) {
    return sdCylY(v3(p[1],p[0],p[2]), r, h, rr);
}
static inline float sdSeg(V p, V a, V b, float r) {
    V pa=p-a, ba=b-a;
    float h=clampf(dot(pa,ba)/dot(ba,ba),0.f,1.f);
    return len(pa-ba*h)-r;
}
// Segment whose radius runs from ra at a to rb at b.
static inline float sdCone(V p, V a, V b, float ra, float rb) {
    V pa=p-a, ba=b-a;
    float h=clampf(dot(pa,ba)/dot(ba,ba),0.f,1.f);
    return len(pa-ba*h)-mixf(ra,rb,h);
}
static inline float sdTorusY(V p, float R, float r) {
    return len2(len2(p[0],p[2])-R, p[1])-r;
}
static inline float smin(float a, float b, float k) {
    float h=fmaxf(k-fabsf(a-b),0.f)/k;
    return fminf(a,b)-h*h*k*.25f;
}
static inline float smax(float a, float b, float k) { return -smin(-a,-b,k); }
// Distance to the nearest wall of a honeycomb with cells s wide.
static inline float hexEdge(float x, float y, float s) {
    float rx=s, ry=s*1.7320508f;
    float ax=x-rx*floorf(x/rx)-rx*.5f, ay=y-ry*floorf(y/ry)-ry*.5f;
    float bx=x-rx*.5f, by=y-ry*.5f;
    bx=bx-rx*floorf(bx/rx)-rx*.5f; by=by-ry*floorf(by/ry)-ry*.5f;
    float gx, gy;
    if (ax*ax+ay*ay<bx*bx+by*by) { gx=fabsf(ax); gy=fabsf(ay); }
    else { gx=fabsf(bx); gy=fabsf(by); }
    return .5f*s-fmaxf(gx, .5f*gx+.8660254f*gy);
}

// ------------------------------------------------------------- materials
typedef struct {
    V alb;        // diffuse colour, or the mirror colour of a metal
    V emit;       // emitted radiance
    float rough;  // 0 mirror .. 1 matt
    float metal;  // 0 or 1
    float f0;     // reflectance of a non-metal at normal incidence
    V nrm;        // shading normal (may be bumped)
} Mat;

typedef struct { V c, u, v, n, col; float hu, hv, soft, spec; int panes; int seen; } RLight;
typedef struct { V p, col; float r; } PLight;
static RLight RL[8];
static int nRL;
static PLight PL[512];
static int nPL;
static V AMB_UP, AMB_DN;
static float FOG;        // extinction per mm on camera rays
static V FOGC;
static float GLASS_WOB = .012f;
static float EXPOSURE = 1.f, BLOOM = 1.f, VIGNETTE = .45f, FIREFLY = 60.f;
static float RFADE0 = 0.f, RFADE1 = 0.f; // the same for what mirrors show, from the mirror
static float FADE0 = 0.f, FADE1 = 0.f;   // far surfaces melt into the backdrop between these distances
static float BRANCH_FAR = 0.f;  // per mm: far glass gets fewer mirror rays
static int EXTRA = 0;    // samples beyond 16 for the busiest pixels

static struct { V o, f, r, u; float tan, aspect, aper, focus; } CAM;
static float PIXANG;

static void camera(V pos, V at, float fovdeg, float roll) {
    CAM.o=pos;
    CAM.f=norm(at-pos);
    V up=v3(sinf(roll),cosf(roll),0.f);
    CAM.r=norm(cross(CAM.f,up));
    CAM.u=cross(CAM.r,CAM.f);
    CAM.tan=tanf(fovdeg*PI/360.f);
    CAM.aspect=16.f/9.f;
}
static RLight *rect(V c, V at, float hu, float hv, V col, float soft) {
    RLight *l=&RL[nRL++];
    l->c=c; l->n=norm(at-c);
    V up=fabsf(l->n[1])>.95f ? v3(1,0,0) : v3(0,1,0);
    l->u=norm(cross(up,l->n)); l->v=cross(l->n,l->u);
    l->hu=hu; l->hv=hv; l->col=col; l->soft=soft; l->panes=0; l->seen=0; l->spec=1.f;
    return l;
}
static void point(V p, V col, float r) {
    PLight *l=&PL[nPL++];
    l->p=p; l->col=col; l->r=r;
}

// Scene interface: every picture supplies these.
static _Thread_local int MID;   // material id of the nearest opaque surface
static _Thread_local V MQ;      // local coordinates for its texture
static _Thread_local int MI;    // instance number (which tube)
static void setup(void);
static float mapO(V p);                       // opaque solids
static float mapG(V p);                       // glass, negative inside the glass
static float coatG(V p);                      // mirror film on the glass, 0..1
static void matO(V p, V n, float fw, Mat *m); // material of the opaque hit
static V glowSeg(V ro, V rd, float t1);       // light emitted by gas along a ray
static V env(V ro, V rd, int primary);        // what a ray that leaves sees

// U adds a measured surface; B adds only a bound ("nothing is nearer than
// this"), which may be stepped by but is no use for judging penumbras; UP adds
// the result of a part function, which says through PARTB which of the two
// it returned.
static _Thread_local float TD;
static _Thread_local int PARTB;
#define U(dd,id) do { float d_=(dd); if (d_<d) { d=d_; MID=(id); } if (d_<TD) TD=d_; } while (0)
#define B(dd) do { float d_=(dd); if (d_<d) d=d_; } while (0)
#define UP(dd) do { int m_=MID; float d_=(dd); if (!PARTB && d_<TD) TD=d_; if (d_<d) d=d_; else MID=m_; } while (0)

// A rectangular lamp seen along a ray; rough widens its edge.
static V rectSeen(V ro, V rd, float rough, int primary) {
    V s={0};
    for (int i=0; i<nRL; i++) {
        const RLight *l=&RL[i];
        if ((primary && !l->seen) || l->spec<=0.f) continue;
        float dn=dot(rd,l->n);
        if (dn>-1e-3f) continue;
        float t=dot(l->c-ro,l->n)/dn;
        if (t<=0.f) continue;
        V q=ro+rd*t-l->c;
        float a=dot(q,l->u), b=dot(q,l->v);
        float blur=l->soft+rough*t*1.1f;
        float ma=1.f-sm(l->hu-blur,l->hu+blur,fabsf(a));
        float mb=1.f-sm(l->hv-blur,l->hv+blur,fabsf(b));
        float m=ma*mb;
        if (m<=0.f) continue;
        m*=(l->hu*l->hv)/((l->hu+.6f*blur)*(l->hv+.6f*blur));
        // Brighter in the middle, like cloth over a lamp.
        m*=.72f+.28f*(1.f-sq(a/l->hu))*(1.f-sq(b/l->hv));
        if (l->panes) {
            // Glazing bars: the lamp becomes a window.
            float bw=.035f*l->hv+blur*.5f;
            float pa=a/l->hu*l->panes*.5f+.5f*l->panes;
            float fa=fabsf(pa-floorf(pa+.5f))*2.f*l->hu/l->panes;
            float fb=fabsf(b);
            float bar=fminf(sm(bw*.5f,bw,fa), sm(bw*.5f,bw,fb));
            m*=mixf(1.f,bar,1.f/(1.f+rough*8.f));
        }
        s+=l->col*(m*l->spec);
    }
    return s;
}

static float shadow(V ro, V rd, float tmax, float k) {
    // The closest miss along the ray gives the penumbra. Only measured
    // surfaces count for it; bounds would draw false rings.
    float res=1.f, t=.08f;
    for (int i=0; i<96; i++) {
        float h=mapO(ro+rd*t);
        if (h<.003f) return 0.f;
        res=fminf(res,k*TD/t);
        t+=clampf(h,.05f,3.f+.12f*t);
        if (t>tmax || res<.004f) break;
    }
    res=clampf(res,0.f,1.f);
    return res*res*(3.f-2.f*res);
}

static V normalO(V p, float h) {
    V n={0};
    static const float K[4][3]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};
    for (int i=0; i<4; i++) {
        V e=v3(K[i][0],K[i][1],K[i][2]);
        n+=e*mapO(p+e*h);
    }
    return norm(n);
}
static V normalG(V p, float h) {
    V n={0};
    static const float K[4][3]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};
    for (int i=0; i<4; i++) {
        V e=v3(K[i][0],K[i][1],K[i][2]);
        n+=e*mapG(p+e*h);
    }
    n=norm(n);
    if (GLASS_WOB>0.f) {
        // Hand-drawn glass is never perfectly even.
        V q=p*.11f;
        V w=v3(noise3(q)-.5f, noise3(q+v3(31,17,5))-.5f, noise3(q+v3(7,53,29))-.5f);
        n=norm(n+w*GLASS_WOB);
    }
    return n;
}

typedef struct { float t; int kind; } Hit;
// kind 0: nothing, 1: opaque, 2: glass surface.
static Hit march(V ro, V rd, float tmax, int inGlass, float tbase) {
    float t=0.f;
    Hit h={tmax,0};
    for (int i=0; i<400; i++) {
        V p=ro+rd*t;
        float eps=.003f+(tbase+t)*PIXANG*.35f;
        float dop=mapO(p);
        if (dop<eps) { h.t=t; h.kind=1; return h; }
        float dg=mapG(p);
        if (inGlass) dg=-dg;
        if (dg<eps && t>0.f) { h.t=t; h.kind=2; return h; }
        t+=fminf(dop,fmaxf(dg,eps))*.94f;
        if (t>tmax) return h;
    }
    h.t=t; h.kind=0;
    return h;
}

static V trace(V ro, V rd, int inGlass, int depth, float w, float tbase);

static V shade(V p, V rd, int depth, float w, float tbase) {
    float fw=.004f+tbase*PIXANG;
    V n=normalO(p, fminf(fmaxf(fw*.5f,.004f),.5f));
    int mid=MID;
    (void)mid;
    Mat m;
    m.nrm=n; m.emit=v3(0,0,0); m.alb=v3(.5f,.5f,.5f); m.rough=.5f; m.metal=0.f; m.f0=.04f;
    mapO(p);  // refresh MID, MQ and MI for this thread
    matO(p, n, fw, &m);
    n=m.nrm;
    if (dot(n,rd)>0.f) n=n-rd*(1.02f*dot(n,rd));
    n=norm(n);
    V v=-rd;
    V po=p+n*(.01f+fw);
    float ao=1.f;
    {
        float o=0.f, s=1.f;
        for (int i=1; i<=5; i++) {
            float h=.25f*i*i;
            mapO(p+n*h);
            // Measured surfaces only: a bound is not an occluder.
            o+=fmaxf(h-TD,0.f)*s/h;
            s*=.75f;
        }
        ao=clampf(1.f-.42f*o,0.f,1.f);
    }
    float up=.5f+.5f*n[1];
    V diff=mixv(AMB_DN,AMB_UP,up)*ao;
    V spec={0};
    float a2=fmaxf(sq(m.rough),.0009f);
    for (int i=0; i<nRL; i++) {
        const RLight *l=&RL[i];
        V lv=l->c-p;
        float d2=dot(lv,lv), d=sqrtf(d2);
        lv/=d;
        float nl=dot(n,lv), cl=-dot(lv,l->n);
        if (nl<=0.f || cl<=0.f) continue;
        float sh=shadow(po,lv,d,5.f*d/(l->hu+l->hv));
        if (sh<=0.f) continue;
        diff+=l->col*(nl*cl*sh*4.f*l->hu*l->hv/(PI*(d2+l->hu*l->hv)));
    }
    for (int i=0; i<nPL; i++) {
        const PLight *l=&PL[i];
        V lv=l->p-p;
        float d2=dot(lv,lv);
        if (d2>sq(l->r)*900.f) continue;
        float d=sqrtf(d2);
        lv/=d;
        float nl=dot(n,lv);
        if (nl<=0.f) continue;
        float fall=sq(l->r)/(d2+sq(l->r));
        fall*=1.f-sm(sq(l->r)*400.f,sq(l->r)*900.f,d2);
        diff+=l->col*(nl*fall*mixf(ao,1.f,.4f));
        V hv=norm(lv+v);
        float nh=fmaxf(dot(n,hv),0.f);
        float dd=nh*nh*(a2*a2-1.f)+1.f;
        float D=fminf(a2*a2/(PI*dd*dd), 60.f);
        spec+=l->col*(fall*nl*D*.25f*ao);
    }
    float nv=fmaxf(dot(n,v),0.f);
    float fr=powf(1.f-nv,5.f);
    V r=reflectv(rd,n);
    V F=m.metal>.5f ? mixv(m.alb,v3(1,1,1),fr*.8f) : v3(1,1,1)*(m.f0+(1.f-m.f0)*fr*(1.f-m.rough*.7f));
    V refl;
    float wf=w*fmaxf(F[0],fmaxf(F[1],F[2]));
    if (m.rough<.12f && depth<3 && wf>.012f) {
        refl=trace(po,r,0,depth+1,wf,tbase);
    } else {
        float occ=shadow(po,r,120.f,2.f+6.f*(1.f-m.rough));
        refl=(rectSeen(po,r,m.rough,0)+env(po,r,0))*occ;
        refl=mixv(refl,mixv(AMB_DN,AMB_UP,.5f+.5f*r[1])*ao,sm(.3f,1.f,m.rough));
    }
    V c=m.emit;
    if (m.metal>.5f) c+=F*refl+m.alb*spec+m.alb*diff*(.15f+.7f*m.rough);
    else c+=m.alb*diff*(1.f-m.f0)+F*refl+spec*(m.f0*4.f+fr);
    return c;
}

static float fresnel(float ci, float n1, float n2) {
    float s2=sq(n1/n2)*(1.f-ci*ci);
    if (s2>=1.f) return 1.f;
    float ct=sqrtf(1.f-s2);
    float rs=(n1*ci-n2*ct)/(n1*ci+n2*ct);
    float rp=(n1*ct-n2*ci)/(n1*ct+n2*ci);
    return .5f*(rs*rs+rp*rp);
}

#define IOR 1.5f
static V GLASS_ABS;   // absorption per mm
static V COATC;       // colour of the mirror film

static V trace(V ro, V rd, int inGlass, int depth, float w, float tbase) {
    V col={0}, thr=v3(1,1,1);
    for (int b=0; b<14; b++) {
        Hit h=march(ro,rd,6000.f,inGlass,tbase);
        if (!inGlass) col+=thr*glowSeg(ro,rd,h.t);
        else thr*=v3(expf(-GLASS_ABS[0]*h.t),expf(-GLASS_ABS[1]*h.t),expf(-GLASS_ABS[2]*h.t));
        if (depth==0 && FOG>0.f && !inGlass && h.kind) {
            float f=expf(-FOG*h.t);
            col+=thr*FOGC*(1.f-f);
            thr*=f;
        }
        if (h.kind==0) {
            col+=thr*(env(ro,rd,depth==0 && b==0)+rectSeen(ro,rd,0.f,depth==0));
            return col;
        }
        V p=ro+rd*h.t;
        tbase+=h.t;
        if (h.kind==1) {
            V c=shade(p,rd,depth,w*fmaxf(thr[0],thr[1]),tbase);
            if (depth==0 && FADE1>0.f && tbase>FADE0) c=mixv(c,env(ro,rd,1),sm(FADE0,FADE1,tbase));
            if (depth>0 && RFADE1>0.f && h.t>RFADE0) c=mixv(c,env(ro,rd,0),sm(RFADE0,RFADE1,h.t));
            if (b>=5) {
                // Seen through several walls of glass, a lamp is a tiny warped
                // image: keep it from turning into a stray bright dot.
                float mx=fmaxf(c[0],fmaxf(c[1],c[2]));
                if (mx>1.6f) c*=1.6f/mx;
            }
            col+=thr*c;
            return col;
        }
        float eg=.004f+tbase*PIXANG*.35f;
        V n=normalG(p, fmaxf(eg,.01f));
        if (inGlass) n=-n;
        float ci=-dot(n,rd);
        if (ci<0.f) { n=n+rd*(1.02f*ci); n=norm(n); ci=-dot(n,rd); }
        float n1=inGlass?IOR:1.f, n2=inGlass?1.f:IOR;
        float F=fresnel(ci,n1,n2);
        float coat=coatG(p);
        V R=v3(F,F,F), T=v3(1.f-F,1.f-F,1.f-F);
        if (coat>0.f) {
            R=mixv(R,COATC,coat);
            T*=sq(1.f-coat)*(1.f-coat);
        }
        float rw=fmaxf(R[0],fmaxf(R[1],R[2])), tw=T[0];
        float tm=fmaxf(thr[0],fmaxf(thr[1],thr[2]));
        V rr=reflectv(rd,n);
        float off=3.f*eg;
        if (F>=1.f || tw<.004f) {
            thr*=R; rd=rr; ro=p+n*off;
            if (fmaxf(thr[0],thr[1])*w<.004f) return col;
            continue;
        }
        if (depth==0) {
            if (w*tm*rw>.006f*(1.f+tbase*BRANCH_FAR))
                col+=thr*R*trace(p+n*off,rr,inGlass,1,w*tm*rw,tbase);
        } else if (rw>tw) {
            thr*=R; rd=rr; ro=p+n*off;
            continue;
        }
        float eta=n1/n2;
        float k=1.f-eta*eta*(1.f-ci*ci);
        rd=norm(rd*eta+n*(eta*ci-sqrtf(fmaxf(k,0.f))));
        ro=p-n*off;
        thr*=T;
        inGlass=!inGlass;
    }
    return col+thr*env(ro,rd,0);
}

static V radiance(float sx, float sy, float lx, float ly) {
    V d=CAM.f+CAM.r*(sx*CAM.tan*CAM.aspect)+CAM.u*(sy*CAM.tan);
    V o=CAM.o;
    if (CAM.aper>0.f) {
        V fp=o+d*CAM.focus;
        o+=CAM.r*(lx*CAM.aper)+CAM.u*(ly*CAM.aper);
        d=fp-o;
    }
    return trace(o,norm(d),0,0,1.f,0.f);
}
