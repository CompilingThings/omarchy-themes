// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// zombies: the boneyard in the fog. Dead aeroplanes with their engines gone
// and "defunct" tags on their noses, and the small tow truck "reaper" that
// comes to collect them.
#include "jet.h"

static void layout(V3 p,float fw,Pave&o){
    o.kind=2;float g=fbm2(p.x*.07f+9,p.z*.07f,4);if(g>.62f||fabsf(p.x)>75)o.kind=0;
    // weeds in the joints
    float jx=fabsf(fr(p.x/SLAB+.5f)-.5f)*SLAB,jz=fabsf(fr(p.z/SLAB+.5f)-.5f)*SLAB;float jd=fminf(jx,jz);if(jd<.11f*sm(.35f,.7f,fbm2(p.x*.4f,p.z*.4f,3))*(.4f+1.2f*n2(p.x*6,p.z*6)))o.kind=0;
    o.paint=stripe(p.x-9,.15f,fw)*dash(p.z,3,5)*.6f;o.pcol=P_YEL;
}
static void build_scene(){
    air_init();LAYOUT=layout;SLAB=5.5f;CRACKS=2.2f;PUDDLES=.5f;
    set_camera(v3(0,1.6f,18),v3(-.6f,3.6f,-12),52);
    FOG_S=.0052f;FOG_H=16;EXPOSURE=1.3f;BLOOM=.7f;VOL_NEAR=1;VOL_FAR=300;VOL_STEPS=10;MIST_S=.004f;MIST_H=1.5f;HAS_STEAM=true;
    FOG_AMB=mix(LBG,BLUE,.3f)*.2f;AMB_SKY=mix(LBG,BLUE,.4f)*.34f;AMB_GND=mix(BG,BLUE,.2f)*.06f;GLOW_DIR=norm(v3(.2f,0,-1));CITY_GLOW=.3f;CLOUDS=.5f;STARS=.4f;
    MOON_DIR=norm(v3(-.55f,.42f,-1));MOON_R=.03f;SUN_ON=true;SUN_DIR=MOON_DIR;SUN_COL=mix(FG,BLUE,.45f)*.55f;SUN_SOFT=.02f;
    Rng R{66};
    // ---------- the dead, in two ragged rows
    const char*names[]={"cron","sleep","make","find","sort","tar","wait","login","sync","mount"};V3 accs[]={RED,BLUE,GREEN,MAGENTA,ORANGE,CYAN,YELLOW,BLUE,RED,GREEN};
    for(int row=0;row<2;row++)for(int i=0;i<6;i++){JetOpt o;int n=row*6+i;o.acc=mix(mix(accs[n%10],BG,.35f),MUTED,.3f)*.5f;o.title=names[n%10];o.pid="defunct";o.lights=0;o.dead=1+(n%3==1)+(n%5==3);o.seed=40+n;o.flap=(n%2)?28:0;o.engines=(n*7+1)%3==0?1:0;if(o.four)o.engines*=2;
        float x=row?-50+i*40.f:24+i*36.f,z=row?-74-i*10.f-R.f()*8:-16-i*14.f-R.f()*6;float yaw=row?(-.1f+(R.f()-.5f)*.3f):(-.45f+(R.f()-.5f)*.25f);
        if(n==0){x=-9.6f;z=-9.5f;yaw=-.26f;o.dead=1;o.engines=0;o.title="cron";}
        jet(o,v3(x,0,z),yaw,0,0);}
    // the tag on the nearest nose, and smaller ones further back
    {V3 f=fwd_of(-.26f);V3 nose=v3(-9.6f,0,-9.5f)+f*17.3f;V3 tn=norm(v3(.3f,0,1));
        tag(nose+v3(0,2.85f,.12f),tn,"defunct",.7f,.5f,.1f);}
    // ---------- the reaper
    tug(v3(4.6f,0,6.6f),1.12f,mix(mix(MUTED,MAGENTA,.25f),BG,.45f)*.42f,"reaper",2,true,1700);
    {V3 f=fwd_of(1.12f);V3 r=v3(f.z,0,-f.x);V3 b=v3(4.6f,0,6.6f)-f*2.9f;pen(M_PLAIN,STEEL*1.3f,.2f,.3f);cyl(b+v3(0,.5f,0),b-f*3.4f+v3(0,.3f,0),.05f);V3 e=b-f*3.4f;for(int s=-1;s<=1;s+=2){pen(M_TREAD,INK*3,.03f);cyl(e+r*(s*.3f)+v3(0,.16f,0),e+r*(s*.4f)+v3(0,.16f,0),.16f);}pen(M_PLAIN,STEEL*1.3f,.2f);cyl(e-r*.4f+v3(0,.16f,0),e+r*.4f+v3(0,.16f,0),.03f);}
    // ---------- what is left lying about
    for(int i=0;i<3;i++){V3 c=v3(17+i*2.6f,0,-6-i*1.3f);pen(M_NAC,BG,.02f,.5f);penPar=0;size_t j=prims.size();tube(v3(0,1.0f,-1.6f),v3(0,1.0f,1.2f),1.0f);pen(M_PLAIN,INK*3,.05f,.5f);tube(v3(0,1.0f,-1.5f),v3(0,1.0f,1.1f),.93f);rotY(j,v3(0,0,0),.4f+i*.5f);move(j,c);}
    cone(v3(-5.6f,0,10.2f));cone(v3(-7.8f,0,7.2f));{size_t j=prims.size();cone(v3(0,0,0));rotA(j,v3(0,0,0),X,1.45f);move(j,v3(-4.6f,.16f,12.2f));}
    {pen(M_PLAIN,mix(MUTED,BROWN,.3f)*.4f,.03f,.6f);for(int i=0;i<5;i++)wheel(v3(-12+(i%3)*.1f,.57f,3+i*.5f),.57f,.4f);for(size_t j=prims.size()-1;0;);}
    
    apron_lamp(v3(7.5f,0,13.5f),6,v3(-1.2f,.2f,-1.2f),160,mix(YELLOW,ORANGE,.5f));
    radio_mast(v3(-70,0,-170),48,1.5f);
    hangar(v3(96,0,-10),-HPI-.3f,20,24,12,0,mix(MUTED,BROWN,.3f)*.42f,"scrap",4);
}
