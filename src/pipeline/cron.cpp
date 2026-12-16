// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// cron: three o'clock at night. The clock tower stands over the dark factory;
// one machine has just woken on schedule, and the watcher on the walkway sees it.
#include "kit.h"

static void build_scene(){
    kit_init();
    set_camera(v3(11.5f,10.0f,-46),v3(-4.5f,33.5f,30),58);
    FOG_S=.0032f;FOG_H=34;FOG_AMB=LBG*.11f;EXPOSURE=1.45f;STEAM_EQUI=true;BLOOM=1.1f;VOL_NEAR=3;VOL_FAR=260;VOL_STEPS=8;PUDDLES=.5f;WET=.7f;SKY_GLOW=.5f;
    Rng R{63};V3 X={1,0,0},Z={0,0,1},NZ={0,0,-1},NX={-1,0,0};
    CLOCK_HOUR=3;CLOCK_MIN=0;CLOCK_GLOW=1.25f;
    // ---------- the tower
    V3 c={-7,0,30};float h=46;
    pen(M_STONE,mix(BROWN,BG,.3f)*.6f,.05f);penPar=2.4f;box(c+v3(0,5,0),v3(8.5f,5,8.5f));
    pen(M_PANEL,STEEL2*.9f,.12f,.4f);penPar=1.7f;box(c+v3(0,10+(h-10)*.5f,0),v3(6,(h-10)*.5f,6));
    pen(M_PANEL,STEEL*1.1f,.1f);penPar=2;for(float y:{10.3f,23.f,36.f,49.7f})box(c+v3(0,y,0),v3(6.4f,.3f,6.4f));
    // corner posts and bracing on the near face
    pen(M_PLAIN,STEEL*1.2f,.2f);for(int sx=-1;sx<=1;sx+=2)for(int sz=-1;sz<=1;sz+=2)box(c+v3(sx*6.1f,10+(h-10)*.5f,sz*6.1f),v3(.22f,(h-10)*.5f,.22f));
    for(float y:{10.6f,23.3f,36.3f}){cyl(c+v3(-5.9f,y,-6.12f),c+v3(5.9f,y+12.4f,-6.12f),.07f);cyl(c+v3(5.9f,y,-6.12f),c+v3(-5.9f,y+12.4f,-6.12f),.07f);cyl(c+v3(6.12f,y,-5.9f),c+v3(6.12f,y+12.4f,5.9f),.07f);cyl(c+v3(6.12f,y,5.9f),c+v3(6.12f,y+12.4f,-5.9f),.07f);}
    // louvres, narrow windows (two lit), pipes, ladder
    for(float y:{17.f,30.f}){vent(c+v3(-2.6f,y,-6),NZ,1.3f,1.6f);vent(c+v3(2.6f,y,-6),NZ,1.3f,1.6f);vent(c+v3(6,y,0),X,1.3f,1.6f);}
    for(int i=0;i<4;i++){float y=14+i*8.6f;glow(mix(ACC,BRIGHT,.4f)*((i==1||i==3)?3.2f:.05f));wbox(c+v3(0,y,-6),NZ,.35f,1.1f,.02f);pen(M_PLAIN,STEEL,.2f);wbox(c+v3(0,y+1.2f,-6),NZ,.5f,.08f,.1f);wbox(c+v3(0,y-1.2f,-6),NZ,.5f,.06f,.1f);
        if(i==1||i==3)lamp(c+v3(0,y,-7.2f),mix(ACC,BRIGHT,.4f)*24,NZ,-.2f,.5f,0,.5f);}
    pen(M_TANK,STEEL2,.3f,.2f);penPar=3;for(float x:{4.3f,4.8f,5.2f})pipe(c+v3(x,0,-6.2f),c+v3(x,h-2,-6.2f),.13f+.04f*(x>4.5f),3);
    pen(M_PLAIN,DARK*1.4f,.2f);ladder(c+v3(-4.6f,10,-6),h-10,X,NZ,true);
    pen(M_PLAIN,STEEL*1.2f);{size_t i0=prims.size();cable_tray(v3(0,0,0),v3(h-12,0,0),.3f,5);rotA(i0,v3(0,0,0),Z,HPI);rotA(i0,v3(0,0,0),UP,HPI);move(i0,c+v3(6.02f,10,3.6f));}
    // clock house
    float cy=h+9.6f,cr=7.6f;
    pen(M_PANEL,STEEL2*1.05f,.14f,.35f);penPar=1.6f;box(c+v3(0,cy,0),v3(9.3f,9.6f,9.3f));
    pen(M_PANEL,STEEL*1.2f,.1f);penPar=2;box(c+v3(0,cy+9.9f,0),v3(9.9f,.35f,9.9f));box(c+v3(0,cy-9.8f,0),v3(9.7f,.3f,9.7f));box(c+v3(0,cy+11.3f,0),v3(6,1.1f,6));
    for(int sx=-1;sx<=1;sx+=2){pen(M_PLAIN,STEEL*1.2f,.2f);cyl(c+v3(sx*6,h-9,-6.1f),c+v3(sx*9.2f,cy-9.8f,-9.2f),.12f);cyl(c+v3(6.1f,h-9,sx*6),c+v3(9.2f,cy-9.8f,sx*9.2f),.12f);}
    for(int f=0;f<2;f++){V3 n=f?X:NZ;V3 r=wright(n);V3 o=c+v3(0,cy,0)+n*9.3f;
        pen(M_PLAIN,STEEL*1.25f,.2f);for(float t=-8.6f;t<=8.7f;t+=2.15f){wbox(o+r*t+v3(0,9.2f,0),n,.3f,.4f,.3f);wbox(o+r*t-v3(0,9.2f,0),n,.3f,.4f,.3f);}
        for(int s=-1;s<=1;s+=2){pen(M_PLAIN,STEEL*1.2f,.2f);wbox(o+r*(s*8.95f),n,.22f,8.8f,.2f);vent(o+r*(s*8.5f)+v3(0,-8.1f,0),n,.45f,.5f);}
        if(!f){pen(M_PLAIN,STEEL*1.35f,.15f);wbox(o+r*7.6f+v3(0,-7.6f,0),n,.45f,.95f,.04f);wall_lamp(o+r*7.6f+v3(0,-6.3f,0),n,mix(ACC,BRIGHT,.4f),8);plate(o+r*6.6f+v3(0,-7.4f,0),n,"k 1",.22f,.1f);}}
    pen(M_PLAIN,STEEL*1.1f);railing(c+v3(-9.9f,cy+10.25f,-9.9f),c+v3(9.9f,cy+10.25f,-9.9f));railing(c+v3(9.9f,cy+10.25f,-9.9f),c+v3(9.9f,cy+10.25f,9.9f));
    for(int f=0;f<2;f++){V3 n=f?X:NZ;V3 dc=c+v3(0,cy,0)+n*9.3f;pen(M_CLOCK,BG);int id=cyl(dc,dc+n*.35f,cr);{Prim&p=prims[id];p.Wv={0,1,0};p.Vv=norm(cross(p.Wv,p.U));}
        pen(M_PLAIN,PALE*.9f,.3f,.2f);ring(dc+n*.35f,n,cr+.12f,.16f,64);bolts(dc+n*.3f,n,cr+.5f,24,.06f);
        lamp(dc+n*5,mix(CYAN,BRIGHT,.5f)*9,n,-.3f,.4f,0,3);
        for(int k=0;k<4;k++){V3 r=wright(n);float a=k*HPI+HPI*.5f;V3 q=dc+r*(cosf(a)*8.6f)+UP*(sinf(a)*8.6f);jbox(q,n,.3f,.4f,.08f,1);}}
    pen(M_PLAIN,DARK*1.4f);cyl(c+v3(0,cy+12.4f,0),c+v3(0,cy+20,0),.22f);cyl(c+v3(0,cy+12.4f,0),c+v3(0,cy+15,0),.45f);glow(BRIGHT*30);sph(c+v3(0,cy+20.3f,0),.3f);
    for(int sx=-1;sx<=1;sx+=2)beacon(c+v3(sx*9.6f,cy+10.25f,-9.6f),ACC,10,.3f);
    // signs on the tower
    sign(c+v3(0,h-4.2f,-6.25f),4.4f,1.45f,"cron",0,BRIGHT,5.5f);
    sign(c+v3(0,h-8.2f,-6.25f),4.4f,.8f,"0 3 * * *",0,CYAN,4.5f);
    // wash lights up the shaft so the steel reads
    for(float y:{10.8f,23.5f,36.5f})for(float x:{-3.5f,3.5f}){glow(BRIGHT*10);wbox(c+v3(x,y,-6.5f),NZ,.2f,.04f,.1f);lamp(c+v3(x,y+.4f,-7.3f),mix(ACC,BRIGHT,.5f)*320.f,norm(v3(0,1,.28f)),.3f,.8f,0,.2f);}
    // base: doors, lamp, boxes
    pen(M_PLAIN,STEEL*1.3f,.15f);wbox(c+v3(-2,1.25f,-8.5f),NZ,.8f,1.25f,.05f);hazard(c+v3(-2,2.75f,-8.5f),NZ,.9f,.12f,.1f);wall_lamp(c+v3(-2,3.5f,-8.5f),NZ,mix(ACC,BRIGHT,.4f),30);
    greeble(c+v3(2.5f,3,-8.5f),NZ,4,2.2f,10,R);greeble(c+v3(8.5f,3,0),X,6,2.2f,10,R);
    pen(M_PLAIN,STEEL*1.1f);railing(c+v3(-8.5f,10,-8.5f),c+v3(8.5f,10,-8.5f));railing(c+v3(8.5f,10,-8.5f),c+v3(8.5f,10,8.5f));

    // ---------- the machine that wakes: a hall to the left of the tower, lights on, steam up, first blocks out
    {
        V3 m={-17,0,2};
        pen(M_PANEL,STEEL2*1.1f,.14f,.35f);penPar=1.4f;box(m+v3(0,5.5f,0),v3(10.5f,5.5f,5.5f));box(m+v3(-3,13.2f,.5f),v3(4.6f,2.2f,3.6f));
        pen(M_PANEL,STEEL,.1f);penPar=2;box(m+v3(0,11.12f,0),v3(10.9f,.12f,5.9f));box(m+v3(-3,15.5f,.5f),v3(4.9f,.1f,3.9f));
        pen(M_WINDOWS,BROWN*.35f,.05f);penPar=.95f;penEmis={3.2f,0,0};box(m+v3(0,7.9f,-5.55f),v3(9.6f,1.7f,.1f));
        sign(m+v3(-3,13.3f,-3.25f),3.9f,1.15f,"job 0300",0,BRIGHT,5.5f);
        for(float x=-9.f;x<9.5f;x+=2.25f){V3 p=m+v3(x,10.8f,-5.5f);pen(M_PLAIN,DARK);box(p+v3(0,0,-.35f),v3(.18f,.08f,.18f));glow(BRIGHT*18);box(p+v3(0,-.09f,-.35f),v3(.12f,.02f,.12f));lamp(p+v3(0,-.3f,-.4f),mix(ACC,BRIGHT,.6f)*140.f,norm(v3(0,-1,.22f)),.55f,.9f,0,.1f);}
        // big door half open, light spilling out
        pen(M_PLAIN,STEEL*1.3f,.15f);wbox(m+v3(-6.2f,2.3f,-5.5f),NZ,1.3f,2.3f,.06f);glow(mix(ACC,BRIGHT,.6f)*4.5f);wbox(m+v3(-3.6f,2.3f,-5.5f),NZ,1.3f,2.3f,.01f);hazard(m+v3(-4.9f,4.75f,-5.5f),NZ,2.7f,.14f,.12f);
        lamp(m+v3(-3.6f,2.4f,-7.2f),mix(ACC,BRIGHT,.5f)*80.f,NZ,-.2f,.5f,0,.8f);
        glow(mix(ACC,BRIGHT,.6f)*4);box(m+v3(10.52f,4.2f,0),v3(.02f,1.2f,1.6f));lamp(m+v3(12,4.4f,0),mix(ACC,BRIGHT,.5f)*200.f,X,-.2f,.5f,0,.8f);
        belt(m+v3(10.6f,3.2f,0),m+v3(90,3.2f,0),2.0f,1);belt(m+v3(-70,3.2f,0),m+v3(-10.6f,3.2f,0),2.0f,1,.25f);
        for(int i=0;i<6;i++){penSeed=300+i*30;crate(m+v3(12.6f+i*3.5f,3.2f,0),v3(1.35f,.9f,1.1f),HPI,2.4f-.15f*i,mix(ACC,BRIGHT,.7f));}
        greeble(m+v3(3.5f,3.f,-5.5f),NZ,6,2.2f,18,R);hazard(m+v3(3.5f,.35f,-5.5f),NZ,7,.3f,.25f);
        pen(M_PLAIN,DARK*1.3f);ladder(m+v3(9.6f,0,-5.5f),11.2f,X,NZ,true);pen(M_PLAIN,STEEL*1.1f);railing(m+v3(-10.9f,11.24f,-5.9f),m+v3(10.9f,11.24f,-5.9f));
        stack(m+v3(-5.5f,15.6f,1),.7f,8,.34f);stack(m+v3(-1.5f,15.6f,1.6f),.5f,5.5f,.22f);stack(m+v3(6,11.2f,2),.6f,7,.26f);
        beacon(m+v3(10.6f,11.24f,-5.6f),BRIGHT,30,.3f);beacon(m+v3(-10.6f,11.24f,-5.6f),BRIGHT,30,.3f);
        worker(m+v3(-1.5f,0,-8.6f),.3f,P_POINT,1);worker(m+v3(-2.5f,0,-8.f),2.6f,P_STAND,2);robot(m+v3(8.5f,0,-7.6f),-2.f,0,.6f);
        pole_lamp(m+v3(13,0,-9),8,v3(-2,.3f,.6f),mix(ACC,BRIGHT,.4f),130);pole_lamp(m+v3(-12,0,-10),8,v3(2,.3f,.6f),mix(ACC,BRIGHT,.4f),130);
        plume(m+v3(-3.6f,0,-7),2.f,9,.07f,v3(3,0,-3));
    }
    // ---------- sleeping machines: dark shapes with dead signs
    {
        for(V3 m:{v3(22,0,26),v3(44,0,-4)}){penSeed=int(m.x)*3;pen(M_PANEL,STEEL2*.9f,.14f,.35f);penPar=1.3f;box(m+v3(0,4.5f,0),v3(5,4.5f,4.5f));box(m+v3(1,10,0),v3(3,1.3f,3));
            pen(M_PANEL,STEEL,.1f);penPar=2;box(m+v3(0,9.1f,0),v3(5.3f,.12f,4.8f));
            pen(M_SIGN,DBG*.25f,.1f,.3f);penPar=str_id(m.x<30?"job 0500":"job 0715");penEmis=ACC*.05f;box(m+v3(0,7.1f,-4.62f),v3(2.9f,.85f,.1f));
            belt(m+v3(-5.2f,3.2f,0),m+v3(-50,3.2f,0),2.f,1,.2f);for(int i=0;i<5;i++)crate(m+v3(-8-i*3.6f,3.2f,0),v3(1.35f,.9f,1.1f),HPI,.07f,DFG,false);
            greeble(m+v3(0,3,-4.5f),NZ,4.6f,2.2f,12,R);stack(m+v3(-2,11.3f,1),.45f,5,0);beacon(m+v3(5,9.2f,-4.4f),ACC,1.5f,.3f);}
    }
    // ---------- the walkway and the watcher
    {
        float y=8.3f;V3 a=v3(-2,y,-37.2f),b=v3(26,y,-37.2f);
        catwalk(a,b,1.6f,true,3);catwalk(v3(5.5f,y,-36.4f),v3(5.5f,y,-20),1.3f,true,3);
        pen(M_HAZ,PAINT);penPar=.1f;box(v3(12,y-.13f,-36.36f),v3(14,.1f,.006f));
        worker(v3(13.6f,y,-36.75f),-.25f,P_RAIL,0,1.3f);
        pen(M_PLAIN,STEEL*1.2f);cable_tray(v3(-2,y-.45f,-36.3f),v3(26,y-.45f,-36.3f),.3f,4);
        V3 cp=v3(15.7f,y,-36.6f);pen(M_PANEL,STEEL2,.2f);penPar=9;box(cp+v3(0,.5f,0),v3(.2f,.5f,.12f));screen(cp+v3(0,1.22f,0),NZ,.28f,.19f,CYAN,.5f);pen(M_PLAIN,DARK*1.3f);cyl(cp+v3(0,1,0),cp+v3(0,1.15f,0),.03f);
        wall_lamp(v3(16.9f,y+2.1f,-36.45f),NZ,mix(ACC,BRIGHT,.4f),0);pen(M_PLAIN,STEEL);cyl(v3(16.9f,y,-36.42f),v3(16.9f,y+2.3f,-36.42f),.03f);lamp(v3(16.6f,y+2.0f,-37.0f),mix(ACC,BRIGHT,.4f)*16.f,norm(v3(-1,-.6f,0)),.1f,.8f,0,.08f);
        beacon(v3(-1.9f,y+1.12f,-36.4f),ACC,2,.1f);
    }
    // ---------- yard and the dark plant
    for(V3 q:{v3(4,0,6),v3(-22,0,-8),v3(12,0,34)})pole_lamp(q,9,v3(-2,.3f,.3f),mix(ACC,BRIGHT,.4f),70);
    backdrop(R,-460,420,-10,620,[&](float x,float z){return !(fabsf(x-c.x)<18&&fabsf(z-c.z)<18)&&!(x>-100&&x<70&&z<24);},.22f,.25f);
    for(V3 q:{v3(-230,0,300),v3(160,0,380),v3(330,0,240),v3(-60,0,470)})cooling_tower(q,32,100);
    for(float x:{-52.f,34.f,70.f})stack(v3(x,0,60+x*.2f),1.4f,48,0);
    lamp(v3(90,90,-120),mix(ACC,CYAN,.5f)*9000.f,norm(v3(0,10,10)-v3(90,90,-120)),cosf(.5f),cosf(.25f),1,5.f);
    lamp(v3(-90,70,-30),mix(ACC,BRIGHT,.5f)*90000.f,norm(v3(-7,40,30)-v3(-90,70,-30)),cosf(.35f),cosf(.18f),1,4.f); // moonlight on the tower
}
