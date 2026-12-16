// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// branch: blue hour at the points. The train swings off the main line (blue
// lamps, straight on) onto the new side line, which is lit in green; the
// pointsman stands by the switch lantern at the crossover in front.
#include "rail.h"

static void build_scene(){
    rail_init();
    set_camera(v3(2.3f,1.25f,18.5f),v3(-5.3f,2.7f,38),50);
    DUSK=.42f;GLOW_DIR=norm(v3(-.25f,0,1));CITY_GLOW=.6f;CLOUDS=.9f;
    FOG_S=.003f;FOG_H=12;FOG_AMB=mix(LBG,BLUE,.3f)*.10f;AMB_SKY=mix(LBG,BLUE,.45f)*.38f;AMB_GND=mix(BG,BLUE,.15f)*.05f;
    EXPOSURE=1.3f;BLOOM=.75f;VOL_NEAR=1;VOL_FAR=300;VOL_STEPS=10;MIST_S=.0038f;MIST_H=2.2f;HAS_STEAM=true;WET=.6f;PUDDLES=.69f;
    Rng R{2024};const float OFF=11,G=5.4f;V3 cMain=BBLU,cNew=BGRN;
    tracks.push_back({0,{},-400,3000,cMain,0,0});                                   // 0 main
    tracks.push_back({-OFF,{{16,50,OFF}},-400,67,cNew,0,0});                        // 1 the new line
    tracks.push_back({G,{},-400,3000,ORANGE,0,0});                                  // 2 second main
    tracks.push_back({0,{{26,22,G}},25,49,MUTED,0,0});                              // 3 crossover in front
    Track path=tracks[1];path.ze=3000;
    lay_track(tracks[0],8,140);lay_track(tracks[1],8,68);lay_track(tracks[2],8,100);lay_track(tracks[3],25,49);
    commit_lamps(tracks[0],-200,1500,11,-1.7f,6);commit_lamps(tracks[2],-200,1500,17,1.7f,9);
    for(float z=-60;z<60;z+=5.5f){float x=track_x(tracks[1],z);commit_lamp(v3(x-1.75f,0,z+2),cNew,9);if(z<40)commit_lamp(v3(x+1.75f,0,z+4.7f),cNew,9);}
    // the points in front: machine at the toe, lantern, check rails
    point_machine(v3(0,0,26.4f),-1);switch_lantern(v3(-2.05f,0,24.6f),cNew,12);
    rail_piece(v3(-GAUGE+.09f,0,36),v3(-GAUGE+.09f,0,40.5f),1);rail_piece(v3(track_x(tracks[3],36)+GAUGE-.09f,0,36),v3(track_x(tracks[3],40.5f)+GAUGE-.09f,0,40.5f),1);
    // ---------- the train, bending through the junction
    Liv lv{mix(LBG,BLUE,.4f)*.62f,mix(BYEL,ORANGE,.15f)*.75f,mix(MUTED,BG,.4f)*.5f};
    {size_t i0=prims.size(),l0=lights.size();eloco(lv,1,2,true,"e 100",2400);seat(i0,l0,path,38.4f,LOCO_L,-1);}
    for(int i=0;i<7;i++){size_t i0=prims.size(),l0=lights.size();coach(lv,10+i,1,"feat",cNew);seat(i0,l0,path,38.4f+LOCO_L*.5f+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}
    // ---------- the pointsman, the branch's name, a lamp over the points
    {V3 f=v3(-2.6f,0,26.6f);worker(f,PI*.35f,P_POINT,0,1);hand_lamp(point_hand(f,PI*.35f)+v3(0,-.1f,0),cNew,9);}
    sign(v3(-14.0f,4.1f,30.6f),1.5f,.52f,"feat",.85f,mix(cNew,FG,.2f),4.5f,-3.6f);
    yard_lamp(v3(3.6f,0,30.5f),5.7f,v3(-2.2f,.25f,-.3f),600);
    {V3 q=v3(-1.9f,0,33.5f);V3 d=norm(v3(-.8f,.22f,.55f));pen(M_PLAIN,DARK*1.4f,.2f,.3f);box(q+v3(0,.18f,0),v3(.2f,.18f,.3f));pen(M_GLOW,BG);penEmis=WARM*18;box(q+v3(-.205f,.24f,0),v3(.008f,.1f,.24f));lamp(q+v3(-.5f,.4f,0),WARM*480,d,cosf(1.0f),cosf(.45f),0,.3f);}
    pen(M_PANEL,mix(MUTED,BG,.3f)*.6f,.2f,.35f);penPar=.5f;box(v3(-2.9f,.55f,29.2f),v3(.3f,.55f,.22f));plate(v3(-2.9f,.75f,28.98f),NZ,"p 7",.12f,.06f);
    // ---------- overhead line
    for(float z=60;z<1300;z+=(z<400?46.f:90.f)){cat_mast(v3(-3.0f,0,z+20),3.0f);cat_mast(v3(G+3.0f,0,z-14),-3.0f);}
    cat_wire(tracks[0],80,1300,46);cat_wire(tracks[2],46,1300,46);
    for(float z=-22;z<70;z+=34){float x=track_x(tracks[1],z);cat_mast(v3(x-3.1f,0,z),3.1f);}
    cat_wire(path,-22,80,34);
    // ---------- signals on the main, a relay hut, the yard and town beyond
    signal_post(v3(2.7f,0,58),4.6f,PI,3,0,BRED,"s 21",12);signal_post(v3(G+2.7f,0,52),4.6f,PI,3,2,BGRN,"s 23",12);
    house(v3(15,0,44),v3(2.6f,1.6f,3.4f),.7f,5,mix(BROWN,MUTED,.4f)*.5f,false);yard_lamp(v3(11,0,60),7,v3(-1.5f,.2f,0),200);
    {V3 cols[]={mix(BROWN,BG,.3f)*.5f,mix(RED,BG,.55f)*.5f,mix(GREEN,BG,.5f)*.45f,mix(MUTED,FG,.15f)*.45f};float z=64;
        for(int i=0;i<6;i++){size_t i0=prims.size(),l0=lights.size();float t=R.f();if(t<.45f)boxcar(cols[int(R.f()*3)],30+i);else if(t<.75f)tanker(cols[3],30+i);else flatcar(30+i,R);seat(i0,l0,tracks[2],z+10,WAGON_L,1);z+=WAGON_L+.5f;}}
    {Liv l2{mix(RED,BROWN,.4f)*.5f,FG*.6f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();eloco(l2,9,1,true,"e 311");seat(i0,l0,tracks[2],240,LOCO_L,-1);
        for(int i=0;i<4;i++){i0=prims.size();l0=lights.size();coach(l2,80+i,1,"main",cMain);seat(i0,l0,tracks[2],240+LOCO_L*.5f+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}}
    flood_mast(v3(40,0,150),27,v3(8,0,100),3200,.6f,.25f);
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f};int k=20;
        for(int side=-1;side<=1;side+=2)for(float z=60;z<1800;){float off=side<0?(34+R.f()*10):(30+R.f()*14);float d=6+R.f()*9;int rows=2+int(R.f()*4);
            for(int r=0;r<rows;r++){float w=4+R.f()*6,hh=2.6f+R.f()*R.f()*8;float x=side*(off+r*(15+R.f()*6)+R.f()*4);
                house(v3(x,0,z+d),v3(w,hh,d),.15f+R.f()*.4f,k++,bc[int(R.f()*3)]);if(R.f()<.15f)stack(v3(x+side*9,0,z+d),1.3f,26+R.f()*24,R.f()<.5f?.02f:0);
                if(R.f()<.3f)yard_lamp(v3(x-side*(w+2),0,z+d),6,v3(side*1.2f,.2f,0),110);}
            z+=2*d+3+R.f()*10;}}
}
