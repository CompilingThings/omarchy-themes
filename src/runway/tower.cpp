// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// tower: the control tower seen from below through the fog. The cab is lit,
// the controllers look out over the field, the beacon sweeps a white and a
// green shaft, and one aeroplane climbs away behind.
#include "jet.h"

static void layout(V3 p,float fw,Pave&o){o.kind=(p.z<-150||fabsf(p.z+60)<9)?1:2;if(fabsf(p.z+60)<9){o.paint=stripe(p.z+60,.15f,fw);o.pcol=P_YEL;}}
// banks of thicker fog drifting past the cab
static float bank(V3 p){if(p.y<25||p.y>80)return 0;float n=fbm3(v3(p.x*.045f+3,p.y*.09f,p.z*.03f),4);return .0075f*sm(.47f,.72f,n)*sm(25,38,p.y)*sm(80,62,p.y);}
static void build_scene(){
    air_init();LAYOUT=layout;USER_STEAM=bank;HAS_STEAM=true;
    const float H=46,CR=5.6f;V3 B=v3(0,0,0);
    {V3 cp=v3(-40,1.7f,128);V3 t=v3(-9,0,0);float dh=len(t-v3(cp.x,0,cp.z));t.y=cp.y+dh*tanf(11.2f*PI/180);set_camera(cp,t,27);}RIPPLE=.5f;
    FOG_S=.0042f;FOG_H=90;EXPOSURE=1.25f;BLOOM=.8f;VOL_NEAR=40;VOL_FAR=380;VOL_STEPS=14;
    FOG_AMB=mix(LBG,MAGENTA,.15f)*.34f;AMB_SKY=mix(LBG,BLUE,.3f)*.3f;AMB_GND=mix(BG,ORANGE,.3f)*.16f;
    GLOW_DIR=norm(v3(.3f,0,-1));CITY_GLOW=.6f;CLOUDS=.6f;STARS=.25f;
    V3 fl=tower(B,H,CR,3.2f,true,3.02f,0x155,22.f);
    // ---------- the controllers: three at the glass on the near side, two seated further in
    V3 toCam=norm(v3(cam.pos.x,0,cam.pos.z));float a0=atan2f(toCam.z,toCam.x);
    struct C{float da,r;int pose;int seed;float turn;};C cs[]={{-.50f,CR-.62f,C_LOOK,1,.0f},{-.12f,CR-.66f,C_STAND,2,.25f},{.2f,CR-.62f,C_HOLD,3,-.2f},{.55f,CR-.7f,C_STAND,4,.5f},{-.86f,CR-.75f,C_STAND,5,-.4f}};
    V3 shirts[]={mix(BLUE,BG,.3f)*.42f,mix(MAGENTA,BG,.4f)*.4f,mix(FG,BLUE,.4f)*.42f,mix(ORANGE,BG,.4f)*.4f,mix(GREEN,BG,.4f)*.4f};
    CREW_PLAIN=true;for(int i=0;i<5;i++){float a=a0+cs[i].da;V3 n=v3(cosf(a),0,sinf(a));V3 f=fl-v3(0,.5f,0)+n*cs[i].r;crew(f,yaw_to(n)+cs[i].turn,cs[i].pose,cs[i].seed+10,shirts[i]);
        lamp(f+n*.5f+v3(0,.95f,0),mix(WARM,FG,.4f)*6,-n+v3(0,.5f,0),-.2f,.5f,0,.2f);}
    // ---------- up there with it: a second mast, a climbing aeroplane far behind
    radio_mast(v3(15,0,-46),66,1.8f);
    {JetOpt o;o.acc=mix(MAGENTA,BG,.12f)*.62f;o.title="make";o.pid="pid 77";o.lights=3;o.seed=5;o.flap=12;o.gear=true;o.beam=1.6f;V3 q=cam.pos+cam.fwd*480+cam.right*120+cam.up*20;jet(o,v3(q.x,0,q.z),yaw_to(norm(cam.right+v3(0,0,.55f))),.2f,q.y);}
    lamp(v3(-34,3,60),mix(BYEL,FG,.45f)*12000,norm(v3(-1,46,0)-v3(-34,3,60)),cosf(.26f),cosf(.1f),0,1.2f);lamp(v3(40,3,30),mix(BLUE,FG,.5f)*9000,norm(v3(0,44,0)-v3(40,3,30)),cosf(.22f),cosf(.1f),0,1.2f);
    // ---------- the field below: aeroplanes at their stands, the terminal, a taxiway with its lights
    {const char*nm[]={"cron","sleep","sort","find"};V3 ac[]={BLUE,GREEN,YELLOW,RED};float xs[]={-64,44,86,-108};for(int i=0;i<4;i++){JetOpt o;o.acc=mix(ac[i],BG,.12f)*.62f;o.title=nm[i];o.pid="pid 12";o.lights=i<2?2:1;o.cabin=.8f;o.seed=30+i;o.flap=0;o.beam=.5f;jet(o,v3(xs[i],0,-110-(i&1)*8),i<2?.15f-i*.3f:PI);}}
    terminal(v3(0,0,-190),Z,150,12,26,4);for(int i=0;i<5;i++){V3 a=v3(-120+i*56,0,-190);jet_bridge(a,a+v3(3,0,17),4.2f,i);}
    int k=0;for(float x=-220;x<220;x+=8,k++){edge_light(v3(x,0,-50),PASTEL[(k/2)%7],9);edge_light(v3(x,0,-70),PASTEL[(k/2)%7],9);if(k&1)inset_light(v3(x,0,-60),GREEN,4);}
    for(int i=0;i<7;i++)apron_lamp(v3(-150+i*50,0,-140),14,v3(0,.2f,2.4f),520);
    flood_mast(v3(-130,0,-150),30,v3(-90,0,-110),6000,.8f,.4f,0);flood_mast(v3(120,0,-150),30,v3(70,0,-110),6000,.8f,.4f,0);
    fuel_truck(v3(-44,0,-96),1.2f,mix(YELLOW,ORANGE,.2f)*.55f,"jet a1");tug(v3(58,0,-88),-1.f,mix(MAGENTA,BG,.3f)*.45f,"tow 2",1);
}
