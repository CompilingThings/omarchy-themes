// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// merge: the station throat from the signal tower at dusk. The dev, main and
// feat lines, each with lamps in its own colour, run together into one; three
// trains wait at the platforms of "merge" and the one on main has the road.
#include "rail.h"

static void build_scene(){
    rail_init();
    set_camera(v3(-3.4f,9.8f,-8),v3(.4f,3.1f,48),25.f);
    DUSK=1;GLOW_DIR=norm(v3(.12f,0,1));
    FOG_S=.0026f;FOG_H=14;FOG_AMB=mix(LBG,MAGENTA,.3f)*.15f;AMB_SKY=mix(LBG,BLUE,.4f)*.42f;AMB_GND=mix(BG,ORANGE,.15f)*.07f;
    EXPOSURE=1.25f;BLOOM=.8f;VOL_NEAR=15;VOL_FAR=520;VOL_STEPS=8;MIST_S=.0028f;MIST_H=4;HAS_STEAM=true;WET=.5f;PUDDLES=.66f;
    Rng R{1337};const float W=9.5f,G=5.4f;
    V3 cDev=BYEL,cMain=BBLU,cFeat=mix(MAGENTA,BRIGHT_MAGENTA,.3f)*1.25f,cYard=ORANGE,cRel=BGRN;
    // ---------- the lines
    auto T=[&](float x0,std::vector<Ramp> r,float zs,float ze,V3 col){tracks.push_back({x0,r,zs,ze,col,0,0});};
    T(0,{},-300,3000,cMain);                                   // 0 main
    T(0,{{6,30,-W},{360,50,W}},6,412,cDev);                    // 1 dev leaves on the left, comes back beyond the station
    T(0,{{8,30,W},{380,50,-W}},8,432,cFeat);                   // 2 feat on the right
    for(int i=0;i<4;i++)T(0,{{8,30,W},{26,34,10.5f+i*G}},26,300+i*14,cYard); // 3..6 sidings
    T(0,{{520,60,-G},{900,60,G}},520,960,cRel);T(0,{{600,60,G},{1100,60,-G}},600,1160,cDev);T(0,{{700,60,-2*G},{1250,70,2*G}},700,1320,cFeat);T(0,{{1000,70,G}},1000,3000,cRel);
    for(size_t i=0;i<tracks.size();i++)lay_track(tracks[i],i<3?6.f:30.f,i<3?120.f:90.f);
    commit_lamps(tracks[0],-10,1500,9,1.7f,1);commit_lamps(tracks[1],6,412,9,-1.7f,4);commit_lamps(tracks[2],8,432,9,1.7f,7);
    for(int i=3;i<7;i++)commit_lamps(tracks[i],44,300,26,1.7f,i*3.f);for(int i=7;i<11;i++)commit_lamps(tracks[i],500,1500,14,1.7f,i);
    for(int i=3;i<7;i++){const Track&t=tracks[i];buffer_stop(v3(track_x(t,t.ze),0,t.ze));}
    point_machine(v3(0,0,7),-1);point_machine(v3(0,0,9.5f),1);point_machine(v3(track_x(tracks[2],31),0,31),1);
    // ---------- three trains at the platform ends
    Liv lMain{mix(LBG,BLUE,.4f)*.62f,mix(BYEL,ORANGE,.15f)*.75f,mix(MUTED,BG,.4f)*.5f},lDev{mix(YELLOW,ORANGE,.3f)*.66f,FG*.6f,mix(MUTED,BG,.4f)*.5f},lFeat{mix(MAGENTA,RED,.12f)*.72f,FG*.6f,mix(MUTED,BG,.4f)*.5f};
    struct Tr{int t;float nose;const Liv*lv;int head;const char*name;V3 c;int n;}trs[]={{0,41,&lMain,2,"main",cMain,7},{1,45,&lDev,1,"dev",cDev,6},{2,48,&lFeat,1,"feat",cFeat,6}};
    for(auto&q:trs){size_t i0=prims.size(),l0=lights.size();eloco(*q.lv,q.t+1,q.head,true,q.t==0?"e 100":q.t==1?"e 207":"e 311",2600);seat(i0,l0,tracks[q.t],q.nose+LOCO_L*.5f,LOCO_L,-1);
        for(int i=0;i<q.n;i++){i0=prims.size();l0=lights.size();coach(*q.lv,q.t*10+i,1,q.name,q.c);seat(i0,l0,tracks[q.t],q.nose+LOCO_L+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}}
    plume(v3(1.8f,.3f,44),.9f,9,.05f,v3(5,0,-4));plume(v3(-W+1.6f,.3f,54),.9f,8,.035f,v3(4,0,-4));
    // ---------- platforms, canopies, people
    for(int s=-1;s<=1;s+=2){float xa=s<0?-W+1.76f:1.76f,xb=s<0?-1.76f:W-1.76f;platform(xa,xb,54,300,3);canopy((xa+xb)*.5f,80,290,2.5f,2.5f,150);
        yard_lamp(v3((xa+xb)*.5f+s*1.6f,PLAT_H,66),4.6f,v3(-s*1.2f,.2f,0),150);
        for(int i=0;i<26;i++){float z=56+R.f()*R.f()*220;traveller(v3(xa+.9f+R.f()*(xb-xa-1.8f),PLAT_H,z),R.f()*6.28f,i+s*40+50,int(R.f()*3));}
        for(float z=70;z<280;z+=24)bench(v3((xa+xb)*.5f+.5f,PLAT_H,z),HPI*s);
        board(v3((xa+xb)*.5f,PLAT_H+3.4f,79.2f),NZ,1.5f,.4f,"merge",1.6f);}
    platform(-W-7.2f,-W-1.76f,54,300,2);canopy(-W-4.6f,80,290,2.3f,2.6f,150);for(int i=0;i<12;i++)traveller(v3(-W-2.6f-R.f()*3.6f,PLAT_H,62+R.f()*200),R.f()*6.28f,i+200,int(R.f()*3));
    house(v3(-W-12.4f,0,170),v3(5,5.2f,60),.55f,3,mix(BROWN,ORANGE,.3f)*.5f);house(v3(-W-12.4f,0,100),v3(4,3.2f,6),.5f,4,mix(BROWN,MUTED,.4f)*.5f);
    // ---------- the signal bridge over the three trains: one head and one name per line, and the station's name
    {float z=52,y=8.4f,x0=-W-3.2f,x1=W+3.4f;pen(M_PLAIN,STEEL*1.15f,.15f,.3f);
        for(float x:{x0,x1}){for(float dz:{-.6f,.6f}){column(v3(x,0,z+dz),y+1.3f,.1f);pen(M_PLAIN,STEEL*1.15f,.15f,.3f);}for(float yy=1;yy<y;yy+=1.6f)cyl(v3(x,yy,z-.6f),v3(x,yy+1.6f,z+.6f),.03f);}
        truss(v3(x0,y,z-.6f),v3(x1,y,z-.6f),1.25f,.05f);truss(v3(x0,y,z+.6f),v3(x1,y,z+.6f),1.25f,.05f);pen(M_GRATE,STEEL*1.2f,.1f);box(v3((x0+x1)*.5f,y-.03f,z),v3((x1-x0)*.5f,.03f,.6f));
        pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(x0,y+1.25f,z-.6f),v3(x1,y+1.25f,z-.6f),1.f,false);
        struct S{float x;const char*n;V3 c;bool go;}ss[]={{-W,"dev",cDev,false},{0,"main",cMain,true},{W,"feat",cFeat,false}};
        for(auto&q:ss){pen(M_PLAIN,STEEL*1.1f,.2f);cyl(v3(q.x-1.9f,y,z-.75f),v3(q.x-1.9f,y-.55f,z-.75f),.04f);sig_head(v3(q.x-1.9f,y-1.2f,z-.75f),PI,3,q.go?2:0,q.go?BGRN:BRED,16);
            sign(v3(q.x+.5f,y+.62f,z-.78f),1.55f,.46f,q.n,0,mix(q.c,FG,.25f),5.5f);}
        board(v3(0,y+2.5f,z-.6f),NZ,3.3f,.82f,"merge",2.4f);pen(M_PLAIN,STEEL*1.15f,.2f);for(float dx:{-2.6f,2.6f})cyl(v3(dx,y+1.25f,z-.64f),v3(dx,y+1.7f,z-.64f),.05f);
        worker(v3(-5.2f,y,z),PI,P_RAIL,0);}
    // ---------- overhead line beyond the bridge
    for(float z=100;z<1300;z+=(z<500?50.f:90.f))cat_portal(z,-W-3.3f-(z<300?5.6f:0),W+3.3f,{-W,0.f,W});
    for(int i=0;i<3;i++)cat_wire(tracks[i],52,i?400:1300,48);
    // ---------- the yard on the right: goods wagons on the sidings, lamps, a flood mast
    {V3 cols[]={mix(BROWN,BG,.3f)*.5f,mix(RED,BG,.55f)*.5f,mix(GREEN,BG,.5f)*.45f,mix(MUTED,FG,.15f)*.45f,mix(BLUE,BG,.6f)*.5f,mix(YELLOW,BROWN,.6f)*.45f};
        for(int i=3;i<7;i++){const Track&t=tracks[i];float z=74+R.f()*14;int k=0;while(z<t.ze-16){if(R.f()<.14f){z+=14+R.f()*20;continue;}size_t i0=prims.size(),l0=lights.size();float ty=R.f();
            if(ty<.5f)boxcar(cols[int(R.f()*6)],i*50+k);else if(ty<.75f)tanker(cols[3+int(R.f()*2)],i*50+k);else flatcar(i*50+k,R);seat(i0,l0,t,z+WAGON_L*.5f,WAGON_L,1);z+=WAGON_L+.5f;k++;}}
        {Liv ls{mix(ORANGE,BROWN,.4f)*.6f,FG*.6f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();shunter(ls,5);seat(i0,l0,tracks[3],62,SHUNT_L,-1);}
        for(float z=60;z<330;z+=44){yard_lamp(v3(W+8,0,z),9,v3(1.6f,.2f,0),230);yard_lamp(v3(W+10.5f+2.5f*G,0,z+22),9,v3(-1.6f,.2f,0),230);}
        flood_mast(v3(W+34,0,150),27,v3(W+14,0,80),5200,.6f,.25f);
        sign(v3(W+13,4.6f,66),1.6f,.4f,"stash",0,cYard,4,-3.9f);
        for(int i=0;i<6;i++)worker(v3(W+7+R.f()*18,0,56+R.f()*90),R.f()*6.28f,i%2?P_WALK:P_STAND,i,1);}
    // ---------- near the tower: signal, lineman, cabinets, spare rails
    // the signal bracket in front of the tower, with the signalman on it
    {float y=5.2f,z=11;pen(M_PLAIN,STEEL*1.15f,.15f,.3f);mast(v3(-13.5f,0,z),y+3.4f,.9f);catwalk(v3(-13.2f,y,z),v3(-3.6f,y,z),1.3f,false,3);
        pen(M_PLAIN,STEEL*1.15f,.15f,.3f);truss(v3(-13.2f,y-.9f,z-.6f),v3(-3.6f,y-.9f,z-.6f),.75f,.04f);truss(v3(-13.2f,y-.9f,z+.6f),v3(-3.6f,y-.9f,z+.6f),.75f,.04f);
        railing(v3(-3.6f,y,z-.62f),v3(-3.6f,y,z+.62f));
        pen(M_PLAIN,STEEL*1.2f,.2f);cyl(v3(-10.4f,y,z-.7f),v3(-10.4f,y+1.5f,z-.7f),.05f);sig_head(v3(-10.4f,y+1.9f,z-.84f),PI,3,2,BGRN,16);plate(v3(-10.4f,y+.9f,z-.76f),NZ,"s 01",.2f,.1f);
        worker(v3(-7.6f,y,z+.2f),.2f,P_RAIL,0,1);pen(M_PANEL,mix(MUTED,BG,.3f)*.6f,.2f,.35f);penPar=.5f;box(v3(-9.6f,y+.45f,z+.2f),v3(.35f,.45f,.3f));
        wall_lamp(v3(-9.6f,y+1.3f,z+.2f),NZ,WARM,14);pen(M_PLAIN,STEEL,.2f);cyl(v3(-9.6f,y+.9f,z+.25f),v3(-9.6f,y+1.5f,z+.25f),.03f);}
    for(float x:{-4.75f,4.75f,-W-3.6f}){pen(M_PLAIN,DARK*1.4f,.2f,.3f);box(v3(x,.2f,37),v3(.35f,.2f,.2f));pen(M_GLOW,BG);penEmis=WARM*20;box(v3(x,.3f,37.21f),v3(.3f,.12f,.01f));lamp(v3(x,.5f,37.6f),WARM*620,norm(v3(x>0?-.5f:x<-6?.3f:.5f,.24f,1)),cosf(.95f),cosf(.4f),0,.3f);}signal_post(v3(7.6f,0,30),4.2f,0,3,0,BRED,"s 02",12);signal_post(v3(-10.2f,0,31),4.2f,0,3,0,BRED,"s 03",12);
    worker(v3(3.0f,0,22),PI*1.3f,P_TABLET,1);worker(v3(-2.6f,0,33),PI*.2f,P_WALK,2);
    pen(M_PANEL,mix(MUTED,BG,.3f)*.6f,.2f,.35f);penPar=.5f;box(v3(4.6f,.6f,17),v3(.5f,.6f,.35f));box(v3(-5.6f,.5f,24),v3(.4f,.5f,.7f));
    // ---------- the town beyond, chimneys, a road bridge far down the line
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f,mix(BROWN,BG,.3f)*.5f};int k=20;
        for(int side=-1;side<=1;side+=2)for(float z=30;z<2100;){float off=side<0?(40+R.f()*10):(74+R.f()*14);
            int rows=2+int(R.f()*5);float d=6+R.f()*9;for(int r=0;r<rows;r++){float w=4+R.f()*6,hh=2.6f+R.f()*R.f()*7+(R.f()<.08f?8:0);float x=side*(off+r*(16+R.f()*6)+R.f()*4);
                if(R.f()<.8f)house(v3(x,0,z+d),v3(w,hh,d),.12f+R.f()*.4f,k++,bc[int(R.f()*4)]);
                if(R.f()<.12f)stack(v3(x+side*9,0,z+d),1.3f,24+R.f()*26,R.f()<.6f?.022f:0);
                if(R.f()<.3f)yard_lamp(v3(x-side*(w+2),0,z+d),6,v3(side*1.2f,.2f,0),110);}
            z+=2*d+3+R.f()*10;}
        float z=900;pen(M_STONE,mix(MUTED,BG,.3f)*.5f,.05f);penPar=2;box(v3(0,9.2f,z),v3(110,.7f,5));for(float x:{-64.f,-40.f,-19.f,19.f,40.f,64.f})box(v3(x,4.3f,z),v3(1.6f,4.3f,4.5f));
        for(int i=0;i<9;i++){float x=-90+R.f()*180;for(float dx:{0.f,1.3f})glowball(v3(x+dx,10.5f,z-4.6f),i%2?FG:BRED,.2f,40,0);}
        for(float x=-96;x<100;x+=24)yard_lamp(v3(x,9.9f,z+4),6,v3(0,.2f,-1.5f),160);}
}
