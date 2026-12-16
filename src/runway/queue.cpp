// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// queue: a wet taxiway at night. A long line of aeroplanes, nose to tail,
// waits at the red stop bar for the one runway; the board names it.
#include "jet.h"

static const float QC=.0062f,HALF=11.5f,HOLD=30.5f;
static inline float cl_x(float z){return z<0?-QC*z*z:0;}
static void layout(V3 p,float fw,Pave&o){
    float sl=p.z<0?-2*QC*p.z:0;float d=(p.x-cl_x(p.z))/sqrtf(1+sl*sl);float ad=fabsf(d);
    bool rw=p.z>58;                                    // the runway crosses beyond the hold line
    if(ad>HALF+3.5f&&!rw){o.kind=0;return;}
    o.kind=1;o.nopud=sm(-8,-12,p.x)*sm(8,13,p.z);
    if(rw){float e=p.z-58;o.paint=stripe(e-1.2f,.9f,fw);o.pcol=P_WHT;o.rubber=.5f*sm(.35f,.7f,fbm2(p.x*.02f,p.z*.6f,3))*sm(4,12,e);return;}
    float m=stripe(d,.15f,fw);                                                             // centre line
    m=fmaxf(m,stripe(ad-HALF,.15f,fw));m=fmaxf(m,stripe(ad-HALF+.3f,.15f,fw));             // double edge lines
    float blk=stripe(d,.45f,fw);
    if(ad<HALF-.3f){float e=p.z-HOLD;                                                      // holding position: two solid, two broken lines
        m=fmaxf(m,stripe(e-.15f,.3f,fw));m=fmaxf(m,stripe(e-.75f,.3f,fw));
        m=fmaxf(m,fmaxf(stripe(e+.45f,.3f,fw),stripe(e+1.05f,.3f,fw))*dash(p.x+HALF,.9f,.9f));
        if(e>-1.5f&&e<1.2f)blk=1;}
    o.paint=fmaxf(m,blk*.9f*(m<.5f));o.pcol=m>.5f?P_YEL:P_BLK;
    // tyre polish along the line and a little rubber where the nose wheels stop
    o.rubber=.28f*sm(.5f,.8f,fbm2(p.x*1.4f,p.z*.05f,3))*(sm(4.6f,3.4f,fabsf(ad-3.8f)*3)+sm(1.2f,.2f,ad));
}
static void build_scene(){
    air_init();LAYOUT=layout;PUDDLES=.6f;
    set_camera(v3(-9.5f,1.1f,43),v3(-9.5f,5.2f,0),46);
    FOG_S=.0045f;FOG_H=18;EXPOSURE=1.3f;FOG_AMB=mix(LBG,MAGENTA,.15f)*.3f;AMB_SKY=mix(LBG,BLUE,.3f)*.35f;BLOOM=.7f;VOL_NEAR=1;VOL_FAR=420;VOL_STEPS=8;MIST_S=.0035f;MIST_H=1.3f;HAS_STEAM=true;
    GLOW_DIR=norm(v3(-.3f,0,-1));CITY_GLOW=1.f;CLOUDS=.3f;STARS=0;
    Rng R{11};
    // ---------- the queue
    const char*names[]={"init","cron","sleep","make","find","sort","login","tar","nice","wait"};
    const char*pids[]={"pid 1","pid 412","pid 977","pid 1204","pid 1650","pid 2048","pid 3111","pid 4096","pid 5120","pid 6001"};
    V3 accs[]={BLUE,RED,GREEN,MAGENTA,ORANGE,CYAN,YELLOW,BLUE,RED,GREEN};
    float z=0;
    for(int i=0;i<9;i++){JetOpt o;o.acc=mix(accs[i],BG,.12f)*.62f;o.title=names[i];o.pid=pids[i];o.seed=i+3;o.lights=2;o.beam=i?.8f:1.f;o.cabin=.75f+.2f*R.f();
        float x=cl_x(z);float sl=-2*QC*z;jet(o,v3(x,0,z),yaw_to(norm(v3(sl,0,1))));
        z-=44/sqrtf(1+sl*sl);}
    // ---------- lights: pastel edge lamps, green centre line, the red stop bar
    int k=0;for(float zz=56;zz>-420;zz-=7,k++){float sl=zz<0?-2*QC*zz:0;V3 t=norm(v3(sl,0,1)),nn=v3(t.z,0,-t.x);V3 c=v3(cl_x(zz),0,zz);V3 col=PASTEL[(k/2)%7];
        for(int s=-1;s<=1;s+=2)edge_light(c+nn*(s*(HALF+.9f)),col,8);
        if(k%2==0&&fabsf(zz-HOLD)>2)inset_light(c+t*3.5f,GREEN,3.2f);}
    for(float x=-HALF+1.2f;x<=HALF-1.1f;x+=1.5f)inset_light(v3(x,0,HOLD-1.4f),RED,7);
    guard_light(v3(-HALF-2.4f,0,HOLD+.3f),PI,0);guard_light(v3(HALF+2.4f,0,HOLD+.3f),PI,1);
    // ---------- the board and the small signs
    big_board(v3(-22,7.9f,10),norm(v3(.3f,0,1)),4.7f,1.4f,"run queue",0,2.6f,1.6f);
    asign(v3(-14.4f,0,22.5f),norm(v3(.3f,0,1)),{{"cpu 0",2,2.3f},{"a",0,.95f}},.5f,2.4f);
    asign(v3(15.0f,0,29.0f),norm(v3(-.3f,0,1)),{{"a",0,.95f},{"cpu 0",2,2.3f}},.5f,2.4f);
    windsock(v3(20,0,36),v3(-1,0,.4f));
    // ---------- the field beyond: tower, terminal, hangars, masts
    tower(v3(10,0,-230),48,5.4f,1,true,2.5f);
    terminal(v3(95,0,-70),norm(v3(-1,0,.2f)),70,11,26,3);
    for(int i=0;i<4;i++){V3 a=v3(92-i*6,0,-30-i*34);jet_bridge(a,a+v3(-15,0,3),4.2f,i);}
    hangar(v3(54,0,-8),HPI+.25f,20,24,12,.5f,mix(MUTED,BLUE,.25f)*.5f,"hangar 2",2);
    flood_mast(v3(26,0,44),26,v3(0,0,20),9000,.8f,.4f,1);flood_mast(v3(-75,0,20),32,v3(-45,0,-75),16000,.9f,.45f,1);flood_mast(v3(-36,0,40),24,v3(0,3,2),7000,.6f,.3f,1);
    radio_mast(v3(-10,0,-330),60,1.8f);
    for(int i=0;i<5;i++)apron_lamp(v3(60-i*4,0,-60-i*40),12,v3(-2.2f,.2f,0),420);
    fuel_truck(v3(27,0,-10),-2.2f,mix(YELLOW,ORANGE,.2f)*.55f,"jet a1");
    tug(v3(24,0,-30),-2.0f,mix(MAGENTA,BG,.3f)*.5f,"tow 4",1);
}
