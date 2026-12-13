// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "geometry.h"

namespace gyroid {
// A thickened triply periodic minimal surface, cut by a radiused billet.
// All intersections, visibility queries and print layers use billet space.
constexpr float K=6.93f;
constexpr V halfSize=V(1.51f,1.51f,1.51f);
const Box bounds={-halfSize,halfSize};

V local(V p){return ry(rx(rz(p,.31f),-.56f),.64f);}
V world(V p){return rz(rx(ry(p,-.64f),.56f),-.31f);}
struct Field {
    float g,cut;
    Field(V p){
        V u=p*K+V(.34f,.8f,-.2f);
        g=sinf(u.x)*cosf(u.y)+sinf(u.y)*cosf(u.z)+sinf(u.z)*cosf(u.x);
        V q=V(fabsf(p.x),fabsf(p.y),fabsf(p.z))-(halfSize-.32f);
        cut=len(high(q,0))+min(0.f,max3(q))-.32f;
    }
    float sheet() const {return (fabsf(g)-.394f)*(.566f/K);}
    float distance()const{
        float d=sheet();
        return max(d,cut)+sq(max(.046f-fabsf(d-cut),0.f))*(.25f/.046f);
    }
};
inline float dist(V p){return Field(p).distance();}
V gradient(V p){
    constexpr float e=.000155f;
    V a(e,0,0),b(0,e,0),c(0,0,e);
    return norm({dist(p+a)-dist(p-a),dist(p+b)-dist(p-b),dist(p+c)-dist(p-c)});
}
bool cast(V eye,V d,V& p){
    V a=(bounds.lo-eye)/d,b=(bounds.hi-eye)/d;
    float t=max3(low(a,b)),end=min3(high(a,b));
    if(t>end)return false;
    for(int i=0;i<188 && t<=end+.00003f;i++){
        p=eye+t*d;
        float step=dist(p);
        if(step<.000013f)return true;
        t+=step;
    }
    return false;
}
float visibility(V p,V d,float angle){
    float t=.006f,v=1;
    for(int i=0;i<40;i++){
        V q=p+t*d;
        if(max3(high(q,-q))>1.72f)break;
        float h=dist(q);
        if(h<.0001f)return 0;
        v=min(v,h/(angle*t));
        t+=max(.85f*h,.003f+.014f*t);
        if(t>2.2f)break;
    }
    return sm(0,1,v);
}

struct Panel {V dir,energy;float radius,hot;};
Panel panels[]={
    {norm({-.44f,.9f,.28f}),BRIGHT_CYAN*1.96f,.40f,1.45f},
    {norm({.88f,.20f,-.42f}),mix(ACCENT,ORANGE,.49f)*5.43f,.33f,2.75f},
    {norm({-.83f,.245f,-.58f}),BRIGHT_CYAN*3.77f,.24f,1.88f},
    {norm({.22f,-.9f,.28f}),mix(ACCENT,ORANGE,.64f)*1.04f,.41f,1.51f},
    {norm({.25f,-.73f,-.68f}),mix(ACCENT,ORANGE,.35f)*1.98f,.30f,1.56f}
};
void setup(){
    for(Panel& panel:panels)panel.dir=local(panel.dir);
}

// Satin-metal lobe integrated over a broad panel, with a narrow satin clear
// edge along the rounded cut. Probe the free space above each sheet to
// modulate indirect illumination and the very broad base of the highlight.
// Reflect the large, feathered cards through the satin finish. Their
// apparent width increases with the microfacet lobe, and the recessed
// turns pick up only the portion of the room visible above the sheet.
float card(V p,V d,V c,V u,float w,float h,float feather){
    V n=norm(c);
    float t=dot(n,d);
    if(t<.18f)return 0;
    V q=p-c-d*(dot(n,p-c)/t);
    u=norm(u-n*dot(n,u));
    float x=dot(q,u)/w,y=dot(q,cross(u,n))/h;
    return sm(1+feather,1-feather,fabsf(x))*sm(1+feather*.6f,1-feather*.6f,fabsf(y))
           *(.13f+.87f*sm(-1.2f,1.05f,x-.3f*y));
}

V illuminate(V p,V d,float dx,float dy){
    V n=gradient(p),q=world(p),wn=world(n);
    if(dot(n,d)>0)n=-n;
    float facing=sat(-dot(n,d));
    Field field(p);
    float bevel=sm(-.045f,-.003f,field.cut);
    float h=0;
    for(float t:{.07f,.16f,.34f,.66f,1.25f}){
        h+=sat(dist(p+n*t)/t);
    }
    float occ=sq(sat(.2f*h));
    float edge=fifth(1-facing);
    V ambient=mix(FOREGROUND,ACCENT,sm(-1,1,wn.x)*.46f);
    V radiance=ambient*(.009f+.079f*occ)*(.65f+.35f*wn.y+edge);
    // Successive build layers ripple the normal in the stacking direction.
    float layer=p.y*TAU/.0063f;
    // Suppress layer relief once a projected period falls below two pixels.
    float period=.0063f*facing/(pixel*5.64f);
    float ridges=(cosf(layer)+.26f*cosf(2*layer+.44f))*sm(.42f,2.47f,period)*(1-.78f*bevel);
    V perturbed=norm(n+V(0,.020f*ridges,0));
    V r=refl(d,perturbed);
    float rough=mix(.227f,.113f,bevel);
    for(auto &l:panels){
        float nl=dot(n,l.dir);
        V axis=norm(cross(l.dir,V(0,0,1)));
        V ld=norm(l.dir+.55f*l.radius*(dx*axis+dy*cross(axis,l.dir)));
        if(nl<-.01f)continue;
        float vis=visibility(p+n*.003f,ld,l.radius*.81f);
        float area=sq(rough)+sq(l.radius*.68f);
        float a=sat(dot(l.dir,r));
        float lobe=expf((a-1)/area)*(.67f+.31f*edge)+(.74f+bevel)*expf((a-1)*7/area);
        float base=.051f*sat(nl)+.032f*sat(nl+.12f)*occ;
        radiance+=l.energy*(.29f+.71f*sm(-1.6f,1.45f,q.y+q.x*.36f))*((base+l.hot*lobe*sm(-.02f,.16f,nl))*(.075f*occ+vis));
    }
    V ray=world(r);
    float spread=rough*3.18f;
    float fill=card(q,ray,{-3.8f,1.4f,5},{.9f,.35f,0},2.45f,5.6f,spread);
    float soft=card(q,ray,{3.6f,3.1f,4.2f},{1,-.18f,0},4.4f,1.4f,spread);
    float sweep=expf(-sq((ray.y-.33f*ray.x+.40f)*3.7f));
    float amber=card(q,ray,{5.8f,-1.7f,3.5f},{1,.22f,0},.95f,5.2f,spread);
    radiance+=(BRIGHT_CYAN*(.50f*fill+.41f*soft+.073f*sweep)
              +mix(ACCENT,ORANGE,.48f)*(.88f*amber))*(.007f+occ*.993f)*(.76f+.79f*bevel)*sm(.05f,.68f,facing);
    float bounce=expf(-sq(q.y+.81f)*1.3f-sq(q.x-.35f)*.52f-sq(q.z)*.64f);
    radiance+=mix(ACCENT,ORANGE,.4f)*(.039f*bounce*(1-occ));
    radiance*=1+.034f*ridges*(1-n.y*n.y);
    radiance+=FOREGROUND*(.030f*sm(-2,1.5f,q.y)*sq(sat(dot(r,local({-.5f,.13f,.86f}))))*(1-occ));
    return radiance*(.45f+.66f*sm(-1.45f,1.50f,q.z));
}

V sample(float x,float y,int s){
    V eye(0,0,10.5f);
    V d=norm(V((x+.332f)*5.64f,(y-.033f)*5.64f,-10.5f));
    float phi=2.39996323f*s,rad=.027f*sqrtf((s+.5f)/samples);
    V lens(cosf(phi)*rad,sinf(phi)*rad,0),p;
    V dir=local(norm(d*9.5f-lens));
    if(cast(local(eye+lens),dir,p)){
        float depth=sm(1.6f,-2.1f,world(p).z);
        return mix(illuminate(p,dir,lens.x/.027f,lens.y/.027f),LIGHTER_BACKGROUND,.21f*depth);
    }
    float rim=expf(-sq((x+.002f)*3.5f)-sq((y+.094f-.31f*x)*4.76f));
    float top=expf(-sq((x+.60f)*3.24f)-sq((y-.086f)*3.1f));
    float beam=expf(-sq((x-.042f)*1.32f)-sq((y-.41f*x+.13f)*6.62f));
    V warmth=mix(ACCENT,ORANGE,.54f);
    return DARKER_BACKGROUND*.75f+warmth*(.060f*rim+.016f*beam)
        +BACKGROUND*(2.65f*top+1.21f*beam);
}
}
