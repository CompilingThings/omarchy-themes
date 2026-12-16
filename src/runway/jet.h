// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The aeroplanes: a twin-engine airliner (also as a larger four-engine one and
// as a stripped hulk) and a small high-wing propeller plane. Each is built
// around the origin with its nose towards +z and its wheels on y = 0, then
// turned, pitched and moved to its place. Sizes are in metres.
#pragma once
#include "air.h"

// one station of a wing: leading edge point, chord (towards -z) and thickness
struct Sta{V3 le;float chord,th;};
static inline Sta sta_mix(const Sta&a,const Sta&b,float t){return {mix(a.le,b.le,t),mixf(a.chord,b.chord,t),mixf(a.th,b.th,t)};}
// aerofoil skin between two stations from chord fraction f0 to f1; td = the direction of thickness
static void foil(const Sta&a,const Sta&b,V3 td,float f0=0,float f1=1){
    static const float F[6]={0,.07f,.3f,.6f,.82f,1},T[6]={.34f,.8f,1,.72f,.36f,.05f};
    auto th=[&](float f){for(int i=0;i<5;i++)if(f<=F[i+1]){float t=(f-F[i])/(F[i+1]-F[i]);return mixf(T[i],T[i+1],t);}return T[5];};
    auto P=[&](const Sta&s,float f,float sg){return s.le+v3(0,0,-s.chord*f)+td*(sg*.5f*s.th*th(f));};
    float cuts[8];int n=0;cuts[n++]=f0;for(int i=1;i<5;i++)if(F[i]>f0+.01f&&F[i]<f1-.01f)cuts[n++]=F[i];cuts[n++]=f1;
    for(int i=0;i+1<n;i++){float g0=cuts[i],g1=cuts[i+1];hull({P(a,g0,1),P(a,g0,-1),P(a,g1,1),P(a,g1,-1),P(b,g0,1),P(b,g0,-1),P(b,g1,1),P(b,g1,-1)});}
    if(f0<=0){V3 off=v3(0,0,-1);rcone(a.le+off*(a.th*.2f),b.le+off*(b.th*.2f),a.th*.2f,b.th*.2f);}
}
static void scale_since(size_t i0,size_t l0,float k){
    for(size_t i=i0;i<prims.size();i++){Prim&p=prims[i];p.c=p.c*k;
        if(p.type==HULL){p.h=p.h*k;for(int q=0;q<p.hn;q++)hullpl[(p.h0+q)*4+3]*=k;}else p.h=p.h*k;}
    for(size_t i=l0;i<lights.size();i++){Light&l=lights[i];l.pos=l.pos*k;l.rad*=k;}
}
struct JetOpt{
    V3 acc=BLUE*.5f;const char*title="init";const char*pid="pid 1";
    int lights=2;        // 0 dark, 1 parked (beacon and position lamps), 2 taxi (adds the nose lamp and cabin), 3 take-off (adds the wing lamps)
    float flap=10;       // degrees
    bool four=false;float k=1;int dead=0;float cabin=.8f;int seed=1;bool gear=true;int engines=4; // dead: 1 hulk; engines: how many are still hung
    float beam=1;bool logo=true;float nosedip=0;
};
// one engine: inlet ring, fan, cowl, boat tail, core nozzle and plug. zr = inlet lip, s = size
static void engine(int fid,V3 c,float s,bool blank,int seed){
    auto P=[&](float x,float y,float z){return c+v3(x,y,z)*s;};float r=1.12f*s;
    pen(M_NAC,BG,.07f,0);penPar=fid;penSeed=seed;tube(P(0,0,-1.05f),P(0,0,-.02f),r);cyl(P(0,0,-3.1f),P(0,0,-1.0f),r);
    {size_t j=prims.size();ell(P(0,0,-3.05f),v3(r,2.5f*s,r));Prim&q=prims[j];q.U={1,0,0};q.Vv={0,0,-1};q.Wv={0,1,0};q.cut=1;}
    pen(M_PLAIN,mix(MUTED,FG,.55f)*.6f,.012f,.5f);ring(P(0,0,0),Z,r-.035f*s,.055f*s,28);                 // polished lip
    pen(M_PLAIN,INK*3,.05f,.4f);tube(P(0,0,-1.05f),P(0,0,-.03f),r-.075f*s);
    if(blank){pen(M_PLAIN,mix(RED,BG,.3f)*.45f,.03f,.6f);cyl(P(0,0,-.2f),P(0,0,-.14f),r-.08f*s);pen(M_PLAIN,FG*.5f,0,.6f);box(P(0,0,-.13f),v3(.5f*s,.06f*s,.004f));}
    else{pen(M_FAN,BG,.2f,.2f);penPar=seed*.37f;cyl(P(0,0,-1.0f),P(0,0,-.95f),r-.08f*s);
        pen(M_PLAIN,INK*4,.25f,0);rcone(P(0,0,-.95f),P(0,0,-.38f),.34f*s,.03f*s);pen(M_PLAIN,FG*.6f,.05f);sph(P(.12f,.1f,-.72f),.05f*s);}
    pen(M_PLAIN,STEEL2*1.1f,.2f,.25f);cyl(P(0,0,-5.2f),P(0,0,-4.3f),.55f*s);pen(M_PLAIN,INK*3,.1f,.4f);rcone(P(0,0,-5.2f),P(0,0,-6.0f),.36f*s,.03f*s);tube(P(0,0,-5.22f),P(0,0,-4.4f),.5f*s);
}
// airliner. Returns its paint record id.
static int jet(const JetOpt&o,V3 pos,float yaw,float pitch=0,float lift=0){
    int fid=jf.size();jf.push_back({});size_t i0=prims.size(),l0=lights.size();
    const float R=1.98f,yc=3.55f,zN=12.6f,nrz=5.4f,zT=-8.2f,zE=-19.2f;
    V3 body=FOREGROUND*.6f,belly=mix(MUTED,FOREGROUND,.35f)*.5f;
    {Jf&J=jf[fid];J.body=body;J.acc=o.acc;J.belly=belly;J.R=R*o.k;J.yc=yc*o.k;J.zw0=-11.2f*o.k;J.zw1=10.3f*o.k;J.wy=.21f*R*o.k;J.znc=zN*o.k;J.nrz=nrz*o.k;J.zsw=-11.4f*o.k;J.zd[0]=11.2f*o.k;J.zd[1]=-12.4f*o.k;
        J.ztitle=6.6f*o.k;J.zpid=-8.0f*o.k;J.finz=-15.9f*o.k;J.finy=(yc+R+2.9f)*o.k;J.finsz=1.25f*o.k;J.cabin=o.cabin;J.k=o.k;J.title=o.title?txt_id(o.title):-1;J.pid=o.pid?txt_id(o.pid):-1;
        char m[2]={o.title?o.title[0]:'o',0};J.mark=txt_id(m);J.dead=o.dead;J.seed=o.seed;}
    penSeed=o.seed*977;
    // fuselage
    pen(M_FUSE,body,.065f,0);penPar=fid;cyl(v3(0,yc,zT),v3(0,yc,zN),R);
    if(o.dead<2)ell(v3(0,yc,zN),v3(R,R,nrz));else{pen(M_PLAIN,INK*3,.03f,.5f);cyl(v3(0,yc,zN),v3(0,yc,zN+.02f),R*.96f);pen(M_FUSE,body,.065f,0);penPar=fid;}
    rcone(v3(0,yc,zT),v3(0,yc+R-.57f,zE),R,.42f);
    pen(M_PLAIN,INK*3,.1f,.4f);cyl(v3(0,yc+R-.57f,zE-.4f),v3(0,yc+R-.57f,zE-.3f),.2f);tube(v3(0,yc+R-.57f,zE-.44f),v3(0,yc+R-.57f,zE),.3f);
    pen(M_WING,belly,.06f,0);penPar=fid;ell(v3(0,yc-1.5f,.1f),v3(2.12f,1.02f,7.2f));
    // wings
    const float tanS=.51f;
    for(int sx=-1;sx<=1;sx+=2){float s=sx;
        Sta S0{v3(s*1.2f,2.32f,3.4f),7.0f,.98f},S1{v3(s*6.2f,2.78f,3.4f-5*tanS),3.95f,.56f},S3{v3(s*17.0f,3.76f,3.4f-15.8f*tanS),1.55f,.2f};Sta S2=sta_mix(S1,S3,.6f);
        pen(M_WING,belly,.06f,0);penPar=fid;
        foil(S0,S1,UP,0,.76f);foil(S1,S2,UP,0,.76f);foil(S2,S3,UP,0,1);
        for(int k=0;k<2;k++){const Sta&a=k?S1:S0,&b=k?S2:S1;size_t j=prims.size();Sta a2=sta_mix(a,b,.02f),b2=sta_mix(a,b,.98f);foil(a2,b2,UP,.775f,1);
            V3 ha=a.le+v3(0,0,-a.chord*.775f),hb=b.le+v3(0,0,-b.chord*.775f);rotA(j,ha,(hb-ha)*s,-o.flap*PI/180);if(o.flap>0)move(j,v3(0,-.05f-.006f*o.flap,-.02f*o.flap*.3f));}
        // flap track fairings
        for(float fx:{4.0f,8.3f,11.5f}){float t=fx<6.2f?(fx-1.2f)/5:(fx-6.2f)/10.8f;Sta q=fx<6.2f?sta_mix(S0,S1,t):sta_mix(S1,S3,t);pen(M_WING,belly,.06f,0);penPar=fid;ell(q.le+v3(0,-q.th*.5f-.08f,-q.chord*.74f),v3(.2f,.26f,1.5f));}
        // tip fence
        pen(M_WING,o.acc,.06f,0);penPar=fid;{V3 t=S3.le;size_t j=prims.size();hull({t+v3(0,0,0),t+v3(0,0,-1.55f),t+v3(s*.08f,.1f,0),t+v3(s*.08f,.1f,-1.55f),t+v3(s*.5f,2.35f,-1.25f),t+v3(s*.5f,2.35f,-1.9f),t+v3(s*.58f,2.35f,-1.25f),t+v3(s*.58f,2.35f,-1.9f)});prims[j].cut=2;}
        // position lamps and the strobe housing
        if(!o.dead){V3 nc=sx<0?RED:GREEN;V3 t=S3.le+v3(s*.02f,.04f,.02f);pen(M_GLOW,BG);penEmis=nc*(o.lights?6.5f:.2f);sph(t,.07f);if(o.lights)lamp(t+v3(s*.25f,0,.2f),nc*18,v3(s,0,.4f),-.4f,.3f,0,.06f);}
        // engines on pylons
        int ne=o.four?2:1;for(int e=0;e<ne;e++){float ex=o.four?(e?10.4f:5.2f):5.75f;float es=o.four?(e?.72f:.78f):1;float t=ex<6.2f?(ex-1.2f)/5:(ex-6.2f)/10.8f;Sta q=ex<6.2f?sta_mix(S0,S1,t):sta_mix(S1,S3,t);
            float ye=q.le.y-q.th*.5f-1.12f*es-.18f;float zr=q.le.z+3.3f*es;int idx=(sx>0?0:ne)+e;bool hung=idx<o.engines;
            if(o.dead&&!hung){pen(M_PLAIN,STEEL*1.2f,.1f,.4f);hull({v3(s*ex-.16f,q.le.y-.1f,q.le.z-.2f),v3(s*ex+.16f,q.le.y-.1f,q.le.z-.2f),v3(s*ex-.16f,q.le.y-.1f,q.le.z-q.chord*.55f),v3(s*ex+.16f,q.le.y-.1f,q.le.z-q.chord*.55f),v3(s*ex-.12f,q.le.y-.7f,q.le.z+.9f),v3(s*ex+.12f,q.le.y-.7f,q.le.z+.9f),v3(s*ex-.12f,q.le.y-.7f,q.le.z-1.4f),v3(s*ex+.12f,q.le.y-.7f,q.le.z-1.4f)});continue;}
            engine(fid,v3(s*ex,ye,zr),es,o.dead>0,o.seed*4+idx);
            pen(M_NAC,BG,.07f,0);penPar=fid;hull({v3(s*ex-.17f,q.le.y-.12f,q.le.z-.3f),v3(s*ex+.17f,q.le.y-.12f,q.le.z-.3f),v3(s*ex-.17f,q.le.y-.2f,q.le.z-q.chord*.6f),v3(s*ex+.17f,q.le.y-.2f,q.le.z-q.chord*.6f),
                v3(s*ex-.14f,ye+1.0f*es,zr-.9f*es),v3(s*ex+.14f,ye+1.0f*es,zr-.9f*es),v3(s*ex-.14f,ye+.6f*es,zr-4.3f*es),v3(s*ex+.14f,ye+.6f*es,zr-4.3f*es)});}
        // tailplane
        {Sta a{v3(s*.5f,yc+.78f,-14.7f),4.0f,.38f},b{v3(s*6.3f,yc+1.4f,-18.0f),1.4f,.14f};pen(M_WING,belly,.06f,0);penPar=fid;foil(a,b,UP);}
        // main gear
        if(o.gear){float gx=s*3.8f,gz=-1.9f;float wy=2.32f+.09f*(3.8f-1.2f)-.4f;pen(M_PLAIN,mix(MUTED,FG,.5f)*.55f,.012f,.5f);cyl(v3(gx,.62f,gz),v3(gx,wy,gz),.115f);cyl(v3(gx,.9f,gz),v3(gx,1.45f,gz),.15f);
            pen(M_PLAIN,PALE,.012f,.5f);cyl(v3(gx,.62f,gz),v3(gx,.9f,gz),.085f);pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(gx,1.4f,gz),v3(gx-s*1.5f,wy-.1f,gz+.1f),.06f);cyl(v3(gx,1.1f,gz+.14f),v3(gx,.7f,gz+.42f),.03f);cyl(v3(gx,.7f,gz+.42f),v3(gx,.62f,gz+.1f),.03f);
            cyl(v3(gx-.5f,.6f,gz),v3(gx+.5f,.6f,gz),.075f);pen(M_PLAIN,INK*3,.05f);cyl(v3(gx+.05f,1.5f,gz-.14f),v3(gx+.02f,.72f,gz-.14f),.014f);
            float flat=o.dead?.06f:0;for(int w=-1;w<=1;w+=2){if(o.four){for(float dz:{-.72f,.72f})wheel(v3(gx+w*.44f,.57f-flat,gz+dz),.57f,.4f);}else wheel(v3(gx+w*.44f,.57f-flat,gz),.57f,.4f);}
            if(o.four){pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(gx,.6f,gz-.72f),v3(gx,.6f,gz+.72f),.09f);for(float dz:{-.72f,.72f})cyl(v3(gx-.5f,.6f,gz+dz),v3(gx+.5f,.6f,gz+dz),.07f);}
            pen(M_WING,belly,.06f,0);penPar=fid;boxF(v3(gx+s*.62f,1.55f,gz),v3(.02f,.62f,.75f),norm(v3(1,s*.12f,0)),norm(v3(-s*.12f,1,0)),Z);}
    }
    // fin
    {Sta a{v3(0,yc+R-.3f,-10.6f),6.9f,.52f},b{v3(0,yc+R+6.3f,-16.6f),2.4f,.2f};pen(M_WING,o.acc,.06f,0);penPar=fid;size_t j=prims.size();
        if(o.dead<3)foil(a,b,X);else foil(a,sta_mix(a,b,.25f),X);for(size_t q=j;q<prims.size();q++)prims[q].cut=1;
        pen(M_FUSE,body,.065f,0);penPar=fid;hull({v3(-.1f,yc+R-.25f,-6.4f),v3(.1f,yc+R-.25f,-6.4f),v3(-.24f,yc+R-.35f,-10.9f),v3(.24f,yc+R-.35f,-10.9f),v3(-.2f,yc+R+.5f,-10.9f),v3(.2f,yc+R+.5f,-10.9f)});}
    // nose gear
    if(o.gear){float gz=12.1f;pen(M_PLAIN,mix(MUTED,FG,.5f)*.55f,.012f,.5f);cyl(v3(0,.75f,gz),v3(0,yc-R+.2f,gz),.075f);pen(M_PLAIN,PALE,.012f,.5f);cyl(v3(0,.4f,gz),v3(0,.78f,gz),.055f);
        pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(-.26f,.38f,gz),v3(.26f,.38f,gz),.05f);cyl(v3(0,1.2f,gz),v3(0,yc-R+.1f,gz-1.0f),.04f);cyl(v3(0,1.0f,gz+.09f),v3(0,.72f,gz+.3f),.022f);cyl(v3(0,.72f,gz+.3f),v3(0,.5f,gz+.07f),.022f);
        float flat=o.dead?.04f:0;for(int w=-1;w<=1;w+=2)wheel(v3(w*.25f,.38f-flat,gz),.38f,.19f);
        pen(M_WING,belly,.06f,0);penPar=fid;for(int w=-1;w<=1;w+=2)box(v3(w*.4f,yc-R-.32f,gz-.2f),v3(.015f,.42f,.95f));
        // the nose lamp
        if(!o.dead){pen(M_PLAIN,DARK,.2f);box(v3(0,1.5f,gz+.1f),v3(.2f,.09f,.06f));for(int w=-1;w<=1;w+=2){pen(M_GLOW,BG);penEmis=HEADC*(o.lights>=2?7.f:.1f);cyl(v3(w*.1f,1.5f,gz+.16f),v3(w*.1f,1.5f,gz+.18f),.075f);}
            if(o.lights>=2)lamp(v3(0,1.5f,gz+.6f),HEADC*(2600*o.beam),norm(v3(0,-.045f,1)),cosf(.2f),cosf(.06f),1,.12f);}
    }
    if(!o.dead){
        // wing-root lamps
        for(int sx=-1;sx<=1;sx+=2){V3 q=v3(sx*2.25f,2.05f,3.25f);pen(M_GLOW,BG);penEmis=HEADC*(o.lights>=3?7.f:o.lights>=2?1.5f:.05f);cyl(q,q+v3(0,0,.03f),.12f);
            if(o.lights>=3)lamp(q+v3(0,0,.5f),HEADC*(4200*o.beam),norm(v3(sx*.02f,-.07f,1)),cosf(.17f),cosf(.05f),1,.15f);
            else if(o.lights>=2)lamp(q+v3(0,0,.5f),HEADC*120,norm(v3(sx*.3f,-.25f,1)),.5f,.9f,0,.15f);}
        // red beacons above and below, white lamp at the tail, lamps on the tailplane that light the fin
        if(o.lights){glowball(v3(0,yc+R+.07f,1.5f),BRED,.09f,40,34);glowball(v3(0,yc-2.58f,-.5f),BRED,.09f,40,34);glowball(v3(0,yc+R-.57f,zE-.5f),FG,.05f,20,6);}
        pen(M_PLAIN,DARK,.2f);cyl(v3(0,yc+R-.02f,1.5f),v3(0,yc+R+.02f,1.5f),.1f);
        if(o.lights>=2&&o.logo)for(int sx=-1;sx<=1;sx+=2)lamp(v3(sx*2.6f,yc+1.25f,-16.2f),mix(FG,BYEL,.2f)*150,norm(v3(-sx*1.f,1.5f,.25f)),.5f,.85f,0,.1f);
        // cabin light spilling out, aerials, probes
        if(o.lights>=2&&o.cabin>0)for(int sx=-1;sx<=1;sx+=2)for(float z=-8;z<10;z+=6)lamp(v3(sx*(R+.9f),yc+.4f,z),WARM*(5*o.cabin),v3(sx,-.2f,0),-.3f,.4f,0,.5f);
        pen(M_PLAIN,PALE,.2f,.3f);for(float z:{6.0f,-2.0f}){hull({v3(-.02f,yc+R-.03f,z),v3(.02f,yc+R-.03f,z),v3(-.02f,yc+R-.03f,z-.5f),v3(.02f,yc+R-.03f,z-.5f),v3(-.01f,yc+R+.4f,z-.3f),v3(.01f,yc+R+.4f,z-.3f),v3(-.01f,yc+R+.4f,z-.5f),v3(.01f,yc+R+.4f,z-.5f)});}
        hull({v3(-.02f,yc-R+.03f,5.f),v3(.02f,yc-R+.03f,5.f),v3(-.02f,yc-R+.03f,4.5f),v3(.02f,yc-R+.03f,4.5f),v3(-.01f,yc-R-.35f,4.7f),v3(.01f,yc-R-.35f,4.7f),v3(-.01f,yc-R-.35f,4.5f),v3(.01f,yc-R-.35f,4.5f)});
        for(int sx=-1;sx<=1;sx+=2){cyl(v3(sx*1.55f,yc-1.05f,15.3f),v3(sx*1.7f,yc-1.1f,15.3f),.012f);cyl(v3(sx*1.7f,yc-1.1f,15.3f),v3(sx*1.7f,yc-1.1f,15.6f),.012f);}
    }
    if(o.k!=1)scale_since(i0,l0,o.k);
    // seat it: nose dip about the main wheels, pitch about the main wheels, turn, move
    V3 piv=v3(0,0,-1.9f*o.k);if(o.nosedip!=0){rotA(i0,piv,X,o.nosedip);rotA_lights(l0,piv,X,o.nosedip);}
    if(pitch!=0){rotA(i0,piv,X,-pitch);rotA_lights(l0,piv,X,-pitch);}
    rotY(i0,v3(0,0,0),yaw);rotY_lights(l0,v3(0,0,0),yaw);V3 mv=pos+v3(0,lift,0);move(i0,mv);for(size_t i=l0;i<lights.size();i++)lights[i].pos+=mv;
    {Jf&J=jf[fid];auto rv=[&](V3 a){float c=cosf(-pitch+o.nosedip),sn=sinf(-pitch+o.nosedip);V3 q=v3(a.x,a.y*c-a.z*sn,a.y*sn+a.z*c);float cy=cosf(yaw),sy=sinf(yaw);return v3(q.x*cy-q.z*sy,q.y,q.x*sy+q.z*cy);};
        J.r=rv(v3(1,0,0));J.u=rv(v3(0,1,0));J.f=rv(v3(0,0,1));
        // origin: the build origin after the same turns (the pitch pivot is not the origin)
        V3 o0=v3(0,0,0)-piv;float c=cosf(-pitch+o.nosedip),sn=sinf(-pitch+o.nosedip);V3 q=v3(o0.x,o0.y*c-o0.z*sn,o0.y*sn+o0.z*c)+piv;float cy=cosf(yaw),sy=sinf(yaw);J.o=v3(q.x*cy-q.z*sy,q.y,q.x*sy+q.z*cy)+mv;}
    return fid;
}

// small high-wing propeller plane, about 8 m long. name on the side, number on the fin
static void prop_plane(V3 pos,float yaw,V3 acc,const char*name,bool running=true){
    size_t i0=prims.size(),l0=lights.size();V3 wht=FOREGROUND*.6f;penSeed=int(pos.x*5+pos.z);
    // cabin: a belly tub, posts, a roof, real glass all round; cowl in front, boom behind
    pen(M_CAB,wht,.07f,0);hull({v3(-.56f,.72f,1.2f),v3(.56f,.72f,1.2f),v3(-.6f,1.42f,1.25f),v3(.6f,1.42f,1.25f),v3(-.56f,.78f,-1.3f),v3(.56f,.78f,-1.3f),v3(-.6f,1.42f,-1.3f),v3(.6f,1.42f,-1.3f)});
    pen(M_CAB,acc,.07f,0);for(int s=-1;s<=1;s+=2)box(v3(s*.605f,1.22f,0),v3(.004f,.06f,1.25f));
    pen(M_CAB,wht,.07f,0);ell(v3(0,1.18f,1.75f),v3(.56f,.5f,.95f));ell(v3(0,1.08f,2.0f),v3(.5f,.45f,.7f));
    rcone(v3(0,1.28f,-1.2f),v3(0,1.52f,-5.0f),.56f,.13f);
    pen(M_CAB,acc,.07f,0);rcone(v3(0,1.1f,-1.2f),v3(0,1.47f,-5.0f),.5f,.1f);
    pen(M_PLAIN,INK*3,.05f,.4f);cyl(v3(0,1.2f,2.62f),v3(0,1.2f,2.7f),.3f);for(int s=-1;s<=1;s+=2)ell(v3(s*.24f,1.06f,2.66f),v3(.12f,.07f,.05f));
    pen(M_PLAIN,DARK*1.4f,.15f,.3f);for(int s=-1;s<=1;s+=2){rcone(v3(s*.58f,1.42f,1.22f),v3(s*.5f,2.08f,.55f),.03f,.03f);cyl(v3(s*.59f,1.42f,.1f),v3(s*.54f,2.08f,.1f),.028f);cyl(v3(s*.59f,1.42f,-1.25f),v3(s*.52f,2.05f,-.95f),.03f);}
    glass(.84f,.07f);for(int s=-1;s<=1;s+=2){hull({v3(s*.6f,1.44f,1.2f),v3(s*.6f,1.44f,.13f),v3(s*.52f,2.06f,.56f),v3(s*.55f,2.06f,.13f),v3(s*.59f,1.44f,1.2f),v3(s*.59f,1.44f,.13f)});
        hull({v3(s*.6f,1.44f,.07f),v3(s*.6f,1.44f,-1.22f),v3(s*.55f,2.06f,.07f),v3(s*.53f,2.04f,-.93f),v3(s*.59f,1.44f,.07f),v3(s*.59f,1.44f,-1.22f)});}
    hull({v3(-.57f,1.44f,1.24f),v3(.57f,1.44f,1.24f),v3(-.49f,2.07f,.57f),v3(.49f,2.07f,.57f),v3(-.57f,1.43f,1.23f),v3(.57f,1.43f,1.23f)});
    pen(M_CAB,wht,.07f,0);box(v3(0,2.12f,-.2f),v3(.56f,.05f,.8f));
    // inside: panel glow, two seats, the pilot
    pen(M_PLAIN,INK*3,.05f,.5f);box(v3(0,1.42f,1.05f),v3(.55f,.14f,.12f));pen(M_GLOW,BG);penEmis=mix(GREEN,CYAN,.4f)*1.2f;box(v3(-.25f,1.44f,.925f),v3(.2f,.08f,.004f));penEmis=mix(YELLOW,ORANGE,.4f)*1.f;box(v3(.25f,1.44f,.925f),v3(.16f,.07f,.004f));
    lamp(v3(0,1.5f,.7f),mix(GREEN,FG,.5f)*.7f,v3(0,0,-1),-2,-2,0,.1f);
    pen(M_PLAIN,mix(BROWN,BG,.3f)*.4f,.03f,.6f);for(int s=-1;s<=1;s+=2){box(v3(s*.28f,1.0f,.3f),v3(.2f,.05f,.22f));box(v3(s*.28f,1.32f,.06f),v3(.2f,.32f,.05f));}
    {V3 skin=mix(BROWN,FOREGROUND,.5f)*.55f;pen(M_CLOTH,mix(BLUE,BG,.5f)*.45f,0,.7f);ell(v3(-.28f,1.38f,.2f),v3(.17f,.24f,.11f));rcone(v3(-.44f,1.5f,.22f),v3(-.4f,1.3f,.55f),.05f,.04f);rcone(v3(-.12f,1.5f,.22f),v3(-.2f,1.32f,.55f),.05f,.04f);
        pen(M_PLAIN,skin,.02f,.5f);ell(v3(-.28f,1.78f,.24f),v3(.075f,.1f,.088f));cyl(v3(-.28f,1.6f,.22f),v3(-.28f,1.7f,.23f),.045f);
        pen(M_PLAIN,INK*3,.1f,.4f);for(int s=-1;s<=1;s+=2)cyl(v3(-.28f+s*.07f,1.78f,.23f),v3(-.28f+s*.105f,1.78f,.23f),.04f);V3 prev;for(int i=0;i<=6;i++){float a=i*PI/6;V3 q=v3(-.28f+cosf(a)*.095f,1.78f+sinf(a)*.115f,.23f);if(i)rcone(prev,q,.008f,.008f);prev=q;}}
    // wing with struts, tips in the accent colour
    for(int sx=-1;sx<=1;sx+=2){float s=sx;Sta a{v3(s*.0f,2.2f,.75f),1.62f,.2f},b{v3(s*5.5f,2.32f,.6f),1.15f,.13f};pen(M_CAB,wht,.07f,0);foil(a,sta_mix(a,b,.93f),UP);pen(M_CAB,acc,.07f,0);foil(sta_mix(a,b,.93f),b,UP);
        pen(M_PLAIN,wht*.9f,.1f,.3f);hull({v3(s*.58f,.9f,.55f),v3(s*.58f,.9f,.4f),v3(s*2.7f,2.14f,.42f),v3(s*2.7f,2.14f,.27f),v3(s*.58f,.94f,.55f),v3(s*.58f,.94f,.4f),v3(s*2.7f,2.18f,.42f),v3(s*2.7f,2.18f,.27f)});
        V3 nc=sx<0?RED:GREEN;glowball(v3(s*5.52f,2.32f,.45f),nc,.045f,30,9);
        // main wheels on sprung legs, with spats
        pen(M_PLAIN,wht*.9f,.1f,.3f);hull({v3(s*.5f,.8f,-.05f),v3(s*.5f,.8f,-.3f),v3(s*1.2f,.32f,-.12f),v3(s*1.2f,.32f,-.3f),v3(s*.5f,.86f,-.05f),v3(s*.5f,.86f,-.3f),v3(s*1.2f,.36f,-.12f),v3(s*1.2f,.36f,-.3f)});
        wheel(v3(s*1.26f,.21f,-.2f),.21f,.14f);pen(M_CAB,acc,.07f,0);dome(v3(s*1.26f,.2f,-.2f),v3(.12f,.3f,.42f));
        // tailplane
        Sta c{v3(s*.05f,1.55f,-4.15f),1.05f,.09f},d{v3(s*1.75f,1.55f,-4.3f),.7f,.06f};pen(M_CAB,wht,.07f,0);foil(c,d,UP);
    }
    {Sta a{v3(0,1.55f,-3.6f),1.6f,.1f},b{v3(0,2.85f,-4.75f),.72f,.07f};pen(M_CAB,acc,.07f,0);foil(a,b,X);}
    glowball(v3(0,2.93f,-5.05f),BRED,.055f,40,22);glowball(v3(0,1.52f,-5.2f),FG,.035f,20,3);
    // nose wheel, propeller, landing lamp
    pen(M_PLAIN,PALE,.3f,.2f);cyl(v3(0,.25f,1.75f),v3(0,.85f,1.6f),.035f);wheel(v3(0,.19f,1.77f),.19f,.12f);
    pen(M_PLAIN,INK*4,.25f,0);rcone(v3(0,1.2f,2.68f),v3(0,1.2f,3.05f),.16f,.03f);
    if(running){glass(.8f,.03f);penEmis=FG*.0015f;cyl(v3(0,1.2f,2.8f),v3(0,1.2f,2.815f),.95f);pen(M_PLAIN,mix(YELLOW,ORANGE,.3f)*.5f,0,.5f);penEmis=mix(YELLOW,ORANGE,.3f)*.012f;tube(v3(0,1.2f,2.8f),v3(0,1.2f,2.815f),.94f);}
    else{pen(M_PLAIN,INK*4,.2f,.2f);size_t j=prims.size();box(v3(0,1.2f,2.8f),v3(.07f,.95f,.012f));rotA(j,v3(0,1.2f,2.8f),Z,.6f);}
    pen(M_GLOW,BG);penEmis=HEADC*6;cyl(v3(0,.93f,2.6f),v3(0,.93f,2.62f),.06f);lamp(v3(0,.93f,3.0f),HEADC*260,norm(v3(0,-.08f,1)),cosf(.3f),cosf(.1f),0,.06f);
    if(name){painted(v3(.608f,1.05f,-.1f),X,.62f,.13f,name,wht);painted(v3(-.608f,1.05f,-.1f),NX,.62f,.13f,name,wht);}
    place(i0,l0,pos,yaw);
}
