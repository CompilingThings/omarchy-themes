// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// fork: one taxiway splits into twin runways, and two identical aeroplanes
// lift off side by side, lamps blazing through the fog.
#include "jet.h"

static const float RX=19.5f,RW=11,ZE=150,ZF=176; // runway centre lines at +-RX, half width, where they end, where the fork board stands
static int ID_CPU0,ID_CPU1;
static void layout(V3 p,float fw,Pave&o){
    float ax=fabsf(p.x);float d=ax-RX;o.nopud=sm(ZF-6,ZF+2,p.z)*sm(16,11,ax);
    // the stem and the two arms of the fork (the taxiway in front of the camera)
    float t=sat((ZF+34-p.z)/60.f);float armx=RX*sm(0,1,t);float da=ax-armx;bool arm=p.z>ZE-4&&p.z<ZF+70&&fabsf(da)<7.5f;
    bool rwy=p.z<=ZE+6&&fabsf(d)<RW+4;bool gore=p.z>ZE-2&&p.z<ZF+34&&ax<armx;
    if(!rwy&&!arm&&!gore){o.kind=0;return;}
    o.kind=1;float m=0;V3 pc=P_WHT;
    if(gore&&!arm&&!rwy){o.kind=2;o.pcol=P_YEL;o.paint=stripe(fr((p.z-ax*1.3f)/7.f)*7.f-3.5f,1.1f,fw)*(ax<armx-8.6f);return;}
    if(rwy&&p.z<ZE){
        m=stripe(fabsf(d)-RW+.6f,.9f,fw);                                               // side stripes
        m=fmaxf(m,stripe(d,.9f,fw)*dash(ZE-p.z-52,30,20)*(p.z<ZE-52));                  // centre line
        if(p.z>ZE-36&&p.z<ZE-6){float k=fr((d+RW-1.5f)/3.6f);if(fabsf(d)<RW-1.4f&&fabsf(d)>1.7f)m=fmaxf(m,sm(.25f-fw,.25f+fw,fabsf(k-.5f)*-1+.5f));} // threshold bars
        {float u=-(p.x-(p.x>0?RX:-RX)),v=(ZE-44)-p.z;float c=txt_cov(p.x>0?ID_CPU0:ID_CPU1,u,v,1.15f,fw,1.2f);m=fmaxf(m,c);}              // the names of the two runways
        for(int q=0;q<3;q++){float zz=ZE-150-q*150;if(fabsf(p.z-zz)<11.5f&&fabsf(fabsf(d)-6.f)<3)m=fmaxf(m,box_mask(fabsf(d)-6.f,p.z-zz,q==1?2.4f:1.6f,11.2f,fw));}
        o.rubber=.75f*sm(.3f,.75f,fbm2(p.x*1.1f,p.z*.012f,4))*sm(9.5f,3,fabsf(d))*sm(ZE-20,ZE-120,p.z)*sm(ZE-760,ZE-420,p.z);
    }else{pc=P_YEL;m=stripe(da,.15f,fw);m=fmaxf(m,stripe(fabsf(da)-7,.15f,fw));if(p.z>ZF+34)m=fmaxf(m,stripe(ax,.15f,fw));
        if(rwy)m=fmaxf(m,stripe(p.z-ZE-2,.9f,fw)*(fabsf(d)<RW));}
    o.paint=m;o.pcol=pc;
}
static void build_scene(){
    air_init();LAYOUT=layout;ID_CPU0=txt_id("cpu 0");ID_CPU1=txt_id("cpu 1");
    {V3 cp=v3(0,2.3f,ZF+46);set_camera(cp,cp+v3(0,tanf(8.5f*PI/180)*100,-100),40);}RIPPLE=.35f;PUDDLES=.6f;
    FOG_S=.003f;FOG_H=40;EXPOSURE=1.2f;BLOOM=.8f;VOL_NEAR=4;VOL_FAR=560;VOL_STEPS=8;MIST_S=.0016f;MIST_H=2.f;HAS_STEAM=true;
    FOG_AMB=mix(LBG,MAGENTA,.12f)*.22f;AMB_SKY=mix(LBG,BLUE,.3f)*.3f;AMB_GND=mix(LBG,YELLOW,.25f)*.3f;GLOW_DIR=norm(v3(0,0,-1));CITY_GLOW=.9f;CLOUDS=.35f;STARS=.3f;SUN_ON=true;SUN_DIR=norm(v3(.25f,.5f,1));SUN_COL=mix(FG,BLUE,.4f)*1.5f;SUN_SOFT=.02f;
    // ---------- parent and child
    for(int s=-1;s<=1;s+=2){JetOpt o;o.acc=mix(BLUE,BG,.1f)*.62f;o.title="shell";o.pid=s<0?"pid 2048":"pid 2049";o.lights=3;o.seed=7;o.flap=14;o.beam=1.5f;jet(o,v3(s*RX,0,ZE-4),0,.21f,15.5f);}
    // ---------- the board at the fork
    big_board(v3(0,3.0f,ZF),Z,3.0f,1.15f,"fork",0,2.6f,1.2f);
    asign(v3(-13.5f,0,ZF+8),norm(v3(.1f,0,1)),{{"cpu 1",2,2.5f},{">",1,1.2f}},.5f,2.2f);
    asign(v3(13.5f,0,ZF+8),norm(v3(-.1f,0,1)),{{"<",1,1.2f},{"cpu 0",2,2.5f}},.5f,2.2f);
    // ---------- runway lights: pastel edges, white centre, red ends; taxi lights on the fork
    for(int s=-1;s<=1;s+=2){int k=0;for(float z=ZE-4;z>-1500;z-=20,k++){V3 col=PASTEL[k%7];for(int e=-1;e<=1;e+=2)edge_light(v3(s*RX+e*(RW+1.2f),0,z),col,z>-300?46:20,.4f);}
        for(float z=ZE-30;z>ZE-900;z-=30)for(int e=-1;e<=1;e+=2)for(int q=0;q<3;q++)inset_light(v3(s*RX+e*(5.2f+q*1.5f),0,z),FG,5);
        for(float z=ZE-7.5f;z>-1100;z-=7.5f)inset_light(v3(s*RX,0,z),z>ZE-300?RED:(z>ZE-900&&(int(z/7.5f)&1))?RED:FG,z>-200?7:4);
        for(float x=-RW;x<=RW;x+=3)edge_light(v3(s*RX+x,0,ZE+.5f),RED,16,.4f);
        k=0;for(float z=ZF+60;z>ZE;z-=6,k++){float t=sat((ZF+34-z)/60.f);float ax=RX*sm(0,1,t);inset_light(v3(s*ax,0,z),GREEN,3.5f);edge_light(v3(s*(ax+8),0,z),PASTEL[(k/2)%7],8);if(ax>9)edge_light(v3(s*(ax-8),0,z),PASTEL[(k/2)%7],8);}
        slope_lights(v3(s*(RX+RW+7)+(s<0?-7.2f:0),0,ZE-60),X,0);}
    windsock(v3(0,0,ZE-30),v3(.4f,0,1));
    // ---------- far field
    tower(v3(-150,0,-260),52,5.4f,1,true,1.2f);terminal(v3(60,0,-420),Z,160,13,30,8,1.f);
}
