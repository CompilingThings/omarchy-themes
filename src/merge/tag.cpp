// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// tag: the night express stands under the station sign "v1.0". Platform lamps,
// a clock at seven past midnight, steam from the heating, the last travellers.
#include "rail.h"

static void build_scene(){
    rail_init();
    set_camera(v3(-4.7f,PLAT_H+1.25f,24.2f),v3(-1.9f,3.25f,8),45);
    DUSK=0;GLOW_DIR=norm(v3(.5f,0,-1));CITY_GLOW=.7f;MOON_DIR=norm(v3(.52f,.36f,-1));MOON_R=.02f;CLOUDS=.8f;
    FOG_S=.0024f;FOG_H=14;FOG_AMB=mix(LBG,MAGENTA,.2f)*.06f;AMB_SKY=mix(LBG,BLUE,.3f)*.10f;EXPOSURE=1.2f;BLOOM=.7f;VOL_NEAR=1;VOL_FAR=220;VOL_STEPS=10;
    WET=.75f;PUDDLES=.66f;MIST_S=.003f;MIST_H=1.6f;HAS_STEAM=true;CLOCK_HOUR=0;CLOCK_MIN=7;CLOCK_GLOW=1.6f;
    Rng R{404};const float G=5.4f;
    // ---------- lines: the express line, a goods line, a far line
    tracks.push_back({0,{},-600,400,BBLU,0,0});tracks.push_back({G,{},-600,400,BGRN,0,0});tracks.push_back({2.6f*G,{},-600,400,MAGENTA,0,0});
    for(Track&t:tracks)lay_track(t,-30,60);
    commit_lamps(tracks[0],-200,300,13,1.75f,2);commit_lamps(tracks[1],-300,300,17,1.6f,5);commit_lamps(tracks[2],-300,300,19,1.6f,9);
    // ---------- the express
    Liv lv{mix(LBG,BLUE,.4f)*.62f,mix(BYEL,ORANGE,.15f)*.75f,mix(MUTED,BG,.4f)*.5f};
    {size_t i0=prims.size(),l0=lights.size();eloco(lv,1,2,true,"e 100",420);seat(i0,l0,tracks[0],5,LOCO_L,1);}
    for(int i=0;i<6;i++){size_t i0=prims.size(),l0=lights.size();coach(lv,10+i,1,"v1.0",BYEL);seat(i0,l0,tracks[0],5-LOCO_L*.5f-.75f-COACH_L*.5f-i*(COACH_L+.75f),COACH_L,1);}
    plume(v3(3.0f,.2f,7.5f),.8f,8,.06f,v3(5,0,-3));plume(v3(1.7f,.3f,18.2f),.9f,7,.075f,v3(3.5f,0,2.5f));plume(v3(-.6f,3.9f,-4.6f),.7f,9,.05f,v3(5,0,7));plume(v3(-1.3f,.2f,-4.5f),.9f,7,.09f,v3(-2,0,5));plume(v3(1.5f,.2f,-29),1.f,7,.08f,v3(2,0,4));plume(v3(-1.3f,.3f,-54),1.f,8,.08f,v3(-3,0,4));
    // ---------- platform 1 with its canopy and the station building
    platform(-9.2f,-1.76f,-170,46,2);
    canopy(-5.6f,-166,14,2.9f,3.5f,150);
    house(v3(-13.2f,0,-78),v3(4,4.6f,74),.5f,3,mix(BROWN,ORANGE,.3f)*.5f);
    for(float z=-140;z<0;z+=24){pen(M_PLAIN,mix(LBG,MUTED,.3f)*.5f,.2f,.3f);box(v3(-9.15f,PLAT_H+1.25f,z),v3(.06f,1.25f,.8f));pen(M_WIN,BG,.3f,0);penPar=.9f;penSeed=int(z);box(v3(-9.08f,PLAT_H+1.6f,z),v3(.008f,.6f,.5f));}
    // the name board, the clock, the departure board
    {V3 c=v3(-3.9f,PLAT_H+3.4f,14.9f);board(c,Z,1.4f,.48f,"v1.0",2.1f);pen(M_PLAIN,DARK*1.4f,.2f,.3f);for(float dx:{-1.2f,1.2f})cyl(c+v3(dx,.48f,-.07f),c+v3(dx,1.0f,-.07f),.025f);
        }
    hang_clock(v3(-8.5f,PLAT_H+3.15f,13.2f),.42f,.6f);
    sign(v3(-8.3f,PLAT_H+3.3f,5),1.5f,.3f,"v1.0 00:10 plat 1",0,BYEL,2.2f,.95f);
    {pen(M_BOARD,LBG*.5f,.1f,.3f);penPar=str_id("1");int i=wbox(v3(-5.6f,PLAT_H+2.5f,13.9f),Z,.22f,.22f,.03f);prims[i].cutA=0;}
    // people and things on the platform
    {V3 f=v3(-2.5f,PLAT_H,10.6f);worker(f,PI*.9f,P_POINT,1,0);hand_lamp(point_hand(f,PI*.9f)+v3(0,-.1f,0),BGRN,9);}
    traveller(v3(-6.6f,PLAT_H,12.5f),PI*1.05f,3,1);traveller(v3(-4.2f,PLAT_H,5.5f),PI*.5f,8,2);traveller(v3(-3.4f,PLAT_H,-2),PI*.4f,5,1);traveller(v3(-3.9f,PLAT_H,-2.6f),PI*.6f,12,0);
    for(int i=0;i<16;i++){float z=-10-R.f()*120;traveller(v3(-2.9f-R.f()*4.5f,PLAT_H,z),R.f()*6.28f,20+i,int(R.f()*3));}
    bench(v3(-8.4f,PLAT_H,10),HPI);bench(v3(-8.4f,PLAT_H,2),HPI);for(float z=-20;z>-150;z-=18)bench(v3(-8.4f,PLAT_H,z),HPI);
    bin(v3(-8.5f,PLAT_H,11.2f));bin(v3(-5.6f,PLAT_H,-9.7f));trolley(v3(-7.6f,PLAT_H,15.2f),.5f,R);
    yard_lamp(v3(-8.7f,PLAT_H,39),4.8f,v3(2.2f,.25f,0),300);
    for(float x:{-2.6f,-3.6f}){pen(M_PLAIN,DARK*1.3f,.2f);box(v3(x,PLAT_H+4.25f,14.85f),v3(.16f,.1f,.12f));pen(M_GLOW,BG);penEmis=WARM*30;box(v3(x,PLAT_H+4.14f,14.9f),v3(.13f,.012f,.09f));}
    lamp(v3(-3.1f,PLAT_H+3.95f,15.3f),WARM*150,norm(v3(.75f,-1,.25f)),.35f,.8f,0,.3f);
    // ---------- the goods line and the island platform beyond
    {V3 cols[]={mix(BROWN,BG,.3f)*.5f,mix(RED,BG,.55f)*.5f,mix(GREEN,BG,.5f)*.45f,mix(MUTED,FG,.15f)*.45f};float z=-17;{Liv ls{mix(ORANGE,BROWN,.4f)*.6f,FG*.6f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();shunter(ls,5);seat(i0,l0,tracks[1],8.5f,SHUNT_L,1);}
        for(int i=0;i<11;i++){size_t i0=prims.size(),l0=lights.size();float t=R.f();if(t<.45f)boxcar(cols[int(R.f()*3)],30+i);else if(t<.75f)tanker(cols[3],30+i);else flatcar(30+i,R);seat(i0,l0,tracks[1],z,WAGON_L,1);z-=WAGON_L+.5f;}}
    platform(G+1.76f,2.6f*G-1.76f,-150,2,3);canopy(1.8f*G,-140,-22,2.4f,2.4f,120);
    for(int i=0;i<7;i++)traveller(v3(1.8f*G+(R.f()-.5f)*4,PLAT_H,-20-R.f()*100),R.f()*6.28f,60+i,int(R.f()*3));
    {Liv l2{mix(RED,BROWN,.4f)*.5f,FG*.6f,mix(MUTED,BG,.4f)*.5f};for(int i=0;i<4;i++){size_t i0=prims.size(),l0=lights.size();coach(l2,70+i,1,"main",BBLU,i==0);seat(i0,l0,tracks[2],-30-i*(COACH_L+.75f),COACH_L,1);}}
    // ---------- overhead line, signals, yard
    for(float z=24;z>-200;z-=42){cat_mast(v3(2.7f,0,z),-2.7f);cat_mast(v3(2.6f*G+2.9f,0,z-6),-2.9f);}
    cat_wire(tracks[0],-186,150,42);cat_wire(tracks[2],-192,144,42);
    signal_post(v3(2.55f,0,36),4.4f,PI,3,2,BGRN,"s 10",10);signal_post(v3(G+2.6f,0,6),4.0f,0,3,0,BRED,"s 12");signal_post(v3(2.6f*G+2.7f,0,-8),4.0f,0,3,2,BGRN,"s 16");
    for(float z=40;z>-260;z-=46)yard_lamp(v3(2.6f*G+5,0,z),9,v3(-1.6f,.2f,0),200);
    flood_mast(v3(34,0,-60),26,v3(10,0,-20),900,.6f,.25f);
    // ---------- the town beyond the yard
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f};int k=20;
        for(float z=60;z>-700;){float d=6+R.f()*9;int rows=2+int(R.f()*4);for(int r=0;r<rows;r++){float w=4+R.f()*6,hh=2.6f+R.f()*R.f()*8;float x=30+r*(15+R.f()*6)+R.f()*4;
                house(v3(x,0,z-d),v3(w,hh,d),.15f+R.f()*.4f,k++,bc[int(R.f()*3)]);if(R.f()<.15f)stack(v3(x+9,0,z-d),1.3f,26+R.f()*24,R.f()<.5f?.02f:0);
                if(R.f()<.3f)yard_lamp(v3(x-w-2,0,z-d),6,v3(-1.2f,.2f,0),110);}
            z-=2*d+3+R.f()*10;}}
    signal_box(v3(-14,0,44),X,"box a");
}
