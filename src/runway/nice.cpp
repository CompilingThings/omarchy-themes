// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// nice: a small propeller plane holds short at the "nice 19" sign and
// politely lets a big four-engine jet roll past first.
#include "jet.h"

static const float HOLD=-9.5f,CROSS=-46,HW=6.f,CW=22;
static void layout(V3 p,float fw,Pave&o){
    float dz=p.z-CROSS;bool cross_=fabsf(dz)<CW+3.5f,small_=fabsf(p.x)<HW+2.2f&&p.z>CROSS;
    if(!cross_&&!small_){o.kind=0;return;}
    o.kind=cross_?2:1;float m=0,blk=0;
    if(cross_){m=fmaxf(stripe(dz,.3f,fw),fmaxf(stripe(fabsf(dz)-CW,.15f,fw),stripe(fabsf(dz)-CW+.3f,.15f,fw)));blk=stripe(dz,.7f,fw);
        o.rubber=.3f*sm(.45f,.8f,fbm2(p.x*.05f,p.z*1.3f,3))*sm(2.2f,.6f,fabsf(fabsf(dz)-7.2f));}
    else{m=stripe(p.x,.15f,fw);m=fmaxf(m,fmaxf(stripe(fabsf(p.x)-HW,.15f,fw),stripe(fabsf(p.x)-HW+.3f,.15f,fw)));
        if(fabsf(p.x)<HW-.3f){float e=HOLD-p.z;m=fmaxf(m,stripe(e-.15f,.3f,fw));m=fmaxf(m,stripe(e-.75f,.3f,fw));m=fmaxf(m,fmaxf(stripe(e+.45f,.3f,fw),stripe(e+1.05f,.3f,fw))*dash(p.x+HW,.9f,.9f));
            if(e>-1.4f&&e<1.2f)blk=1;}
        o.rubber=.22f*sm(.5f,.8f,fbm2(p.x*1.4f,p.z*.05f,3))*sm(1.6f,.3f,fabsf(fabsf(p.x)-1.15f));}
    o.paint=fmaxf(m,blk*.9f*(m<.5f));o.pcol=m>.5f?P_YEL:P_BLK;
}
static void build_scene(){
    air_init();LAYOUT=layout;SLAB=7.5f;PUDDLES=.6f;
    set_camera(v3(5.6f,2.5f,8.4f),v3(-3.6f,3.2f,-20),52);
    FOG_S=.0042f;FOG_H=18;EXPOSURE=1.3f;BLOOM=.7f;VOL_NEAR=1;VOL_FAR=420;VOL_STEPS=8;MIST_S=.003f;MIST_H=1.3f;HAS_STEAM=true;
    FOG_AMB=mix(LBG,MAGENTA,.15f)*.28f;AMB_SKY=mix(LBG,BLUE,.3f)*.35f;GLOW_DIR=norm(v3(.5f,0,-1));CITY_GLOW=1;CLOUDS=.3f;STARS=0;
    Rng R{23};
    // ---------- the small one waits, the big one rolls past
    prop_plane(v3(.9f,0,-3.0f),PI-.04f,mix(GREEN,BG,.1f)*.62f,"idle");
    {JetOpt o;o.four=true;o.k=1.5f;o.acc=mix(RED,BG,.1f)*.6f;o.title="init";o.pid="pid 1";o.lights=2;o.seed=2;o.flap=8;o.beam=1.4f;jet(o,v3(4,0,CROSS),HPI);}
    // ---------- the hold: sign, stop bar, guard lamps, edge and centre lights
    asign(v3(-HW-2.6f,0,HOLD+2.3f),norm(v3(.35f,0,1)),{{"nice 19",2,3.3f},{"b",0,1.0f}},.6f,2.3f,.4f);
    asign(v3(HW+3.0f,0,HOLD+.6f),norm(v3(-.3f,0,1)),{{"b",0,1.0f},{"cpu 0 >",1,2.9f}},.5f,2.0f);
    for(float x=-HW+1;x<=HW-.9f;x+=1.3f)inset_light(v3(x,0,HOLD+1.5f),RED,6);
    guard_light(v3(-HW-1.6f,0,HOLD+1.2f),0,0);guard_light(v3(HW+1.6f,0,HOLD+1.2f),0,1);
    int k=0;for(float z=40;z>CROSS+CW+2;z-=6,k++){for(int s=-1;s<=1;s+=2)edge_light(v3(s*(HW+.9f),0,z),PASTEL[(k/2)%7],8);if(k%2==0&&fabsf(z-HOLD)>2.5f)inset_light(v3(0,0,z+2),GREEN,3);}
    k=0;for(float x=170;x>-260;x-=8,k++){V3 col=PASTEL[(k/2+3)%7];if(fabsf(x)>HW+3||true){edge_light(v3(x,0,CROSS-CW-.9f),col,8);if(fabsf(x)>HW+2.5f)edge_light(v3(x,0,CROSS+CW+.9f),col,8);}if(k%2==0)inset_light(v3(x,0,CROSS),GREEN,3.5f);}
    // ---------- the field beyond the crossing
    terminal(v3(-10,0,CROSS-95),Z,95,12,28,5);
    for(int i=0;i<5;i++){V3 a=v3(-80+i*38,0,CROSS-95);jet_bridge(a,a+v3(3,0,17),4.2f,i);}
    {const char*nm[]={"cron","sleep","make","sort"};V3 ac[]={BLUE,MAGENTA,YELLOW,CYAN};for(int i=0;i<4;i++){JetOpt o;o.acc=mix(ac[i],BG,.12f)*.62f;o.title=nm[i];o.pid="pid 300";o.lights=1;o.cabin=.3f;o.seed=20+i;o.flap=0;jet(o,v3(-88+i*38+12,0,CROSS-56),PI);}}
    tower(v3(-118,0,CROSS-70),44,5.2f,1,true,.4f);
    flood_mast(v3(40,0,CROSS-78),30,v3(10,0,CROSS-40),7000,.8f,.4f,1);flood_mast(v3(-64,0,CROSS-80),30,v3(-50,0,CROSS-40),5000,.8f,.4f,0);
    flood_mast(v3(22,0,20),20,v3(1,0,-4),14000,.7f,.3f,1);flood_mast(v3(-46,0,-4),28,v3(-14,5,CROSS),8000,.8f,.4f,1);apron_lamp(v3(-HW-2,0,4),7,v3(1.8f,.2f,-.6f),420);
    windsock(v3(-17,0,-20),v3(-1,0,.3f));
    radio_mast(v3(110,0,CROSS-160),58,1.8f);
}
