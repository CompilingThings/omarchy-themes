// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// kill: an aeroplane stopped hard at the red stop bar in the rain. The
// marshaller stands with crossed red wands; the sign says "kill -9".
#include "jet.h"

static const float HW=8.f,BAR=-.6f,PZ=-15.f; // taxiway half width, the stop bar, the aeroplane's main wheels are at PZ-1.9
static void layout(V3 p,float fw,Pave&o){
    if(fabsf(p.x)>HW+3.5f){o.kind=0;return;}
    o.kind=1;float m=stripe(p.x,.15f,fw);m=fmaxf(m,fmaxf(stripe(fabsf(p.x)-HW,.15f,fw),stripe(fabsf(p.x)-HW+.3f,.15f,fw)));float blk=stripe(p.x,.45f,fw);
    if(fabsf(p.x)<HW-.3f){float e=p.z-BAR;m=fmaxf(m,stripe(e-.15f,.3f,fw));m=fmaxf(m,stripe(e-.75f,.3f,fw));m=fmaxf(m,fmaxf(stripe(e+.45f,.3f,fw),stripe(e+1.05f,.3f,fw))*dash(p.x+HW,.9f,.9f));if(e>-1.5f&&e<1.2f)blk=1;}
    o.paint=fmaxf(m,blk*.9f*(m<.5f));o.pcol=m>.5f?P_YEL:P_BLK;
    // black rubber where the locked wheels slid
    float r=0;for(float wx:{-4.24f,-3.36f,3.36f,4.24f}){float zz=p.z-(PZ-1.9f);if(zz<.3f&&zz>-34)r=fmaxf(r,sm(.22f,.12f,fabsf(p.x-wx-.25f*sinf(zz*.11f)))*sm(-34,-12,zz)*(.75f+.25f*n2(p.x*30,p.z*2)));}
    for(float wx:{-.25f,.25f}){float zz=p.z-(PZ+12.1f);if(zz<.2f&&zz>-22)r=fmaxf(r,sm(.11f,.06f,fabsf(p.x-wx-.2f*sinf(zz*.13f)))*sm(-22,-8,zz));}
    o.rubber=r+.2f*sm(.5f,.8f,fbm2(p.x*1.4f,p.z*.05f,3))*sm(4.6f,3.4f,fabsf(fabsf(p.x)-3.8f)*3);
}
static void build_scene(){
    air_init();LAYOUT=layout;RAINING=1;PUDDLES=.47f;
    set_camera(v3(2.9f,1.35f,15.8f),v3(-1.5f,3.5f,-6),52);
    FOG_S=.0048f;FOG_H=18;EXPOSURE=1.25f;BLOOM=.7f;VOL_NEAR=1;VOL_FAR=380;VOL_STEPS=7;MIST_S=.003f;MIST_H=1.4f;HAS_STEAM=true;
    FOG_AMB=mix(LBG,MAGENTA,.2f)*.24f;AMB_SKY=mix(LBG,BLUE,.3f)*.32f;GLOW_DIR=norm(v3(-.4f,0,-1));CITY_GLOW=1;CLOUDS=.4f;STARS=0;
    Rng R{9};
    // ---------- the stopped aeroplane, nose down on its front leg, smoke at the wheels
    {JetOpt o;o.acc=mix(RED,BG,.08f)*.62f;o.title="loop";o.pid="pid 9";o.lights=2;o.seed=9;o.flap=20;o.beam=.9f;o.nosedip=.028f;jet(o,v3(0,0,PZ),0);}
    for(float wx:{-3.8f,3.8f})plume(v3(wx,.1f,PZ-2.6f),1.1f,6,.16f,v3(wx*.5f,0,-5));plume(v3(0,.1f,PZ+11.6f),.6f,3.5f,.12f,v3(1.5f,0,-2));
    // ---------- the marshaller and the bar
    crew(v3(.3f,0,6.6f),PI+.08f,C_STOP,1,mix(YELLOW,GREEN,.3f)*.62f,22,RED);
    for(float x=-HW+.9f;x<=HW-.8f;x+=1.3f)inset_light(v3(x,0,BAR-1.6f),RED,9);
    asign(v3(-HW-2.2f,0,BAR-1.4f),norm(v3(.36f,0,1)),{{"kill -9",2,3.4f},{"c",0,1.0f}},.62f,2.4f,.4f);
    asign(v3(HW+2.4f,0,BAR-2.5f),norm(v3(-.3f,0,1)),{{"c",0,1.0f},{"hold",2,2.2f}},.5f,2.2f);
    guard_light(v3(-HW-1.0f,0,BAR+5.2f),PI,0);guard_light(v3(HW+1.0f,0,BAR+5.2f),PI,1);
    int k=0;for(float z=40;z>-330;z-=7,k++){for(int s=-1;s<=1;s+=2)edge_light(v3(s*(HW+.9f),0,z),PASTEL[(k/2)%7],8);if(k%2==0&&fabsf(z-BAR)>3)inset_light(v3(0,0,z+3.5f),GREEN,3.2f);}
    cone(v3(-3.4f,0,8.2f));cone(v3(4.3f,0,4.6f));
    // ---------- behind: two more waiting, terminal glow, tower, floods
    {const char*nm[]={"sleep","cron"};V3 ac[]={BLUE,GREEN};for(int i=0;i<2;i++){JetOpt o;o.acc=mix(ac[i],BG,.12f)*.62f;o.title=nm[i];o.pid="pid 31";o.lights=2;o.seed=30+i;o.beam=.5f;jet(o,v3(-2-i*7,0,PZ-52-i*50),.05f+i*.12f);}}
    terminal(v3(-88,0,-70),norm(v3(1,0,.2f)),70,12,26,6);for(int i=0;i<3;i++){V3 a=v3(-86+i*5,0,-30-i*36);jet_bridge(a,a+v3(15,0,3),4.2f,i);}
    tower(v3(64,0,-150),46,5.2f,1,true,2.2f);
    flood_mast(v3(-32,0,10),26,v3(-2,2,-14),9000,.8f,.4f,1);flood_mast(v3(40,0,-40),30,v3(4,0,-30),7000,.8f,.4f,1);
    hangar(v3(70,0,-40),-HPI-.2f,20,24,12,.5f,mix(MUTED,BLUE,.25f)*.5f,"hangar 5",2);
    // ---------- rain
    rain(cam.pos+cam.fwd*14+v3(0,4,0),v3(18,7,14),9000,5,v3(.12f,-1,.05f),52);
}
