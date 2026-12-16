// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// conflict: two trains have been sent onto the same piece of line and stand
// nose to nose at the junction, in the rain, under red signals, while the
// crew talk it over between the buffers with their lamps.
#include "rail.h"

static void build_scene(){
    rail_init();
    const float FOV=47;
    set_camera(v3(-8.6f,1.4f,-6.2f),v3(1.2f,3.15f,2.6f),FOV);
    DUSK=0;GLOW_DIR=norm(v3(.6f,0,1));CITY_GLOW=.8f;CLOUDS=1;STARS=0;
    FOG_S=.004f;FOG_H=16;FOG_AMB=mix(LBG,MAGENTA,.25f)*.07f;AMB_SKY=mix(LBG,BLUE,.3f)*.14f;AMB_GND=mix(BG,RED,.15f)*.03f;
    EXPOSURE=1.3f;BLOOM=.8f;VOL_NEAR=.5f;VOL_FAR=200;VOL_STEPS=10;MIST_S=.005f;MIST_H=4;HAS_STEAM=true;WET=1;RAINING=1;PUDDLES=.56f;
    Rng R{733};const float G=5.4f;V3 cA=BBLU,cB=mix(MAGENTA,BRIGHT_MAGENTA,.3f)*1.25f;
    // ---------- one line through the junction, a second that joins it from each side
    tracks.push_back({0,{},-600,600,cA,0,0});                         // 0 the contested line
    tracks.push_back({G,{{-64,40,-G}},-600,-24,cB,0,0});              // 1 comes in from the far side, behind the right-hand train... joins at z=-24
    tracks.push_back({-G,{{30,40,G}},-600,70,cA,0,0});                // 2 loop on the near side
    tracks.push_back({2*G,{},-600,600,ORANGE,0,0});                   // 3 a through line beyond
    for(Track&t:tracks)lay_track(t,-46,46);
    commit_lamps(tracks[0],-300,-14,10,-1.7f,2);commit_lamps(tracks[0],14,300,10,-1.7f,5);commit_lamps(tracks[1],-300,-30,12,1.7f,7);commit_lamps(tracks[2],-300,60,14,-1.7f,3);commit_lamps(tracks[3],-300,300,16,1.7f,1);
    // ---------- the two trains, a couple of metres apart
    Liv lA{mix(LBG,BLUE,.4f)*.62f,mix(BYEL,ORANGE,.15f)*.75f,mix(MUTED,BG,.4f)*.5f},lB{mix(MAGENTA,BG,.4f)*.6f,FG*.6f,mix(MUTED,BG,.4f)*.5f};
    const float gap=2.3f;
    {size_t i0=prims.size(),l0=lights.size();eloco(lA,1,2,true,"e 100",900);seat(i0,l0,tracks[0],gap+LOCO_L*.5f,LOCO_L,-1);}
    for(int i=0;i<5;i++){size_t i0=prims.size(),l0=lights.size();coach(lA,10+i,1,"main",cA);seat(i0,l0,tracks[0],gap+LOCO_L+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}
    {size_t i0=prims.size(),l0=lights.size();eloco(lB,2,2,true,"e 311",900);seat(i0,l0,tracks[0],-gap-LOCO_L*.5f,LOCO_L,1);}
    {Track p=tracks[1];p.ze=600;for(int i=0;i<5;i++){size_t i0=prims.size(),l0=lights.size();coach(lB,20+i,1,"feat",cB);seat(i0,l0,p,-gap-LOCO_L-.75f-COACH_L*.5f-i*(COACH_L+.75f),COACH_L,1);}}
    // ---------- the signal bridge above them: every head at red, and the word
    {float z=.0f,y=7.0f,x0=-G-3.4f,x1=2*G+3.4f;pen(M_PLAIN,STEEL*1.15f,.15f,.3f);
        for(float x:{x0,x1}){for(float dz:{-.6f,.6f}){column(v3(x,0,z+dz),y+1.3f,.1f);pen(M_PLAIN,STEEL*1.15f,.15f,.3f);}for(float yy=1;yy<y;yy+=1.6f)cyl(v3(x,yy,z-.6f),v3(x,yy+1.6f,z+.6f),.03f);}
        truss(v3(x0,y,z-.6f),v3(x1,y,z-.6f),1.25f,.05f);truss(v3(x0,y,z+.6f),v3(x1,y,z+.6f),1.25f,.05f);pen(M_GRATE,STEEL*1.2f,.1f);box(v3((x0+x1)*.5f,y-.03f,z),v3((x1-x0)*.5f,.03f,.6f));
        pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(x0,y+1.25f,z-.6f),v3(x1,y+1.25f,z-.6f),1.f,false);
        for(float x:{-G,0.f,2*G}){for(int s=-1;s<=1;s+=2){pen(M_PLAIN,STEEL*1.1f,.2f);cyl(v3(x+s*1.5f,y,z+s*.72f),v3(x+s*1.5f,y-.5f,z+s*.72f),.04f);sig_head(v3(x+s*1.5f,y-1.15f,z+s*.72f),s>0?0:PI,3,0,BRED,x==0?26.f:12.f);}}
        }
    sign(v3(3.3f,4.75f,2.05f),1.6f,.42f,"conflict",HPI,BRED,6,-4.3f);
    // ---------- the crew between the buffers
    {V3 f=v3(-2.0f,0,-1.1f);worker(f,.5f,P_POINT,0,1);hand_lamp(point_hand(f,.5f)+v3(0,-.1f,0),BRED,12);}
    worker(v3(-2.2f,0,1.5f),PI*.9f,P_TABLET,1,1);worker(v3(-4.3f,0,-.2f),-HPI*.9f,P_STAND,2,1);hand_lamp(v3(-4.0f,.95f,.05f),BYEL,14);
    switch_lantern(v3(-2.3f,0,-22),BRED,8);point_machine(v3(0,0,-23),-1);
    // ---------- the yard around: lamps, another train held at a red further off, sheds
    for(float z=-80;z<100;z+=36){yard_lamp(v3(2*G+3.2f,0,z+10),8,v3(-1.6f,.2f,0),200);}
    yard_lamp(v3(-G-3.4f,0,-30),8,v3(1.6f,.2f,0),200);yard_lamp(v3(-G-3.4f,0,42),8,v3(1.6f,.2f,0),200);
    {Liv l3{mix(YELLOW,BROWN,.45f)*.6f,FG*.6f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();eloco(l3,3,1,true,"e 207");seat(i0,l0,tracks[3],64,LOCO_L,-1);
        for(int i=0;i<4;i++){i0=prims.size();l0=lights.size();coach(l3,40+i,1,"dev",BYEL);seat(i0,l0,tracks[3],64+LOCO_L*.5f+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}}
    for(float z=-150;z<200;z+=44){if(fabsf(z)<8)continue;cat_portal(z+22,-G-3.3f,2*G+3.3f,{0.f,2*G});}
    cat_wire(tracks[0],-198,198,44);cat_wire(tracks[3],-198,198,44);
    flood_mast(v3(30,0,40),26,v3(6,0,6),1800,.6f,.25f);
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f};int k=20;
        for(float z=-260;z<700;){float d=6+R.f()*9;int rows=2+int(R.f()*4);for(int r=0;r<rows;r++){float w=4+R.f()*6,hh=2.6f+R.f()*R.f()*8;float x=26+r*(15+R.f()*6)+R.f()*4;
                house(v3(x,0,z+d),v3(w,hh,d),.15f+R.f()*.4f,k++,bc[int(R.f()*3)]);if(R.f()<.15f)stack(v3(x+9,0,z+d),1.3f,26+R.f()*24,R.f()<.5f?.02f:0);
                if(R.f()<.3f)yard_lamp(v3(x-w-2,0,z+d),6,v3(-1.2f,.2f,0),110);}
            z+=2*d+3+R.f()*10;}}
    // ---------- rain
    rain(cam.pos+cam.fwd*13+v3(0,3,0),v3(16,6.5f,16),40000,99,v3(.14f,-1,.06f),FOV);
}
