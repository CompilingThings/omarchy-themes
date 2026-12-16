// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// tee: the T-junction. One belt comes in; the machine copies every block.
// One stream goes straight on, its twin climbs the side belt to the big
// storage tanks marked out.log. Steam leaks from the tanks and valves.
#include "kit.h"

static const float BY=3.0f;
static float paint(V3 p,float fw){
    float m=0;for(float lx:{-2.6f,2.6f})if(p.z<-5.5f)m=fmaxf(m,1-sm(.06f,.07f+fw,fabsf(p.x-lx)));
    float bx=fabsf(p.x-6.3f),bz=fabsf(p.z+7.6f);if(bx<1.6f&&bz<1.3f){float e=fminf(1.6f-bx,1.3f-bz);m=fmaxf(m,e<.08f?1.f:(fr((p.x+p.z)/.5f)<.3f?1.f:0.f));}
    return m;
}
static void build_scene(){
    kit_init();
    set_camera(v3(8.6f,4.6f,-23),v3(-5.5f,8.2f,6),50);
    FOG_S=.0034f;FOG_H=30;FOG_AMB=LBG*.12f;EXPOSURE=1.3f;BLOOM=1.0f;VOL_NEAR=2;VOL_FAR=180;VOL_STEPS=10;PUDDLES=.48f;WET=.8f;GROUND_PAINT=paint;STEAM_EQUI=true;
    Rng R{51};V3 X={1,0,0},Z={0,0,1},NZ={0,0,-1},NX={-1,0,0};
    V3 bs={1.35f,.9f,1.1f};
    // ---------- belts: in, straight on, and the branch up to the tanks
    belt(v3(0,BY,-60),v3(0,BY,-4.2f),2.0f,1);
    belt(v3(0,BY,4.2f),v3(0,BY,140),2.0f,1);
    V3 b0=v3(-4.0f,BY+2.6f,0),b1=v3(-9.5f,BY+2.6f,0),b2=v3(-22.5f,16.3f,9.2f);
    belt(b0,b1,1.8f,1);belt(b1,b2,1.8f,1);
    {int k=0;for(float z=-57;z<-5;z+=3.4f,k++){penSeed=k*100;crate(v3((R.f()-.5f)*.2f,BY,z),bs,(R.f()-.5f)*.3f,1.5f,mix(ACC,BRIGHT,.3f+.5f*h1(k*7)));}
     // after the machine every block has a twin with the same text
     for(int i=0;i<34;i++){float z=6.5f+i*3.4f;penSeed=5000+i*100;V3 tint=mix(ACC,BRIGHT,.3f+.5f*h1(i*13+1));crate(v3(0,BY,z),bs,0,1.7f,tint);
        if(i<6){float t=(i+.55f)/6.f;float L1=len(b1-b0),L2=len(b2-b1);float s=t*(L1+L2);penSeed=5000+i*100;
            if(s<L1){V3 p=mix(b0,b1,s/L1);crate(p,bs,HPI,1.7f,tint);}
            else{V3 p=mix(b1,b2,(s-L1)/L2);V3 d=norm(b2-b1);size_t i0=prims.size();crate(p+v3(0,.02f,0),bs,atan2f(d.z,d.x),1.7f,tint);rotA(i0,p,cross(UP,d),-asinf(d.y));}}}}
    // cleats of the climbing belt
    {V3 d=norm(b2-b1);V3 s=norm(cross(d,UP));pen(M_PLAIN,INK*3,.05f);for(float t=.5f;t<len(b2-b1);t+=1.1f)beam(b1+d*t-s*.8f+v3(0,.03f,0),b1+d*t+s*.8f+v3(0,.03f,0),.03f,.03f);}
    // ---------- the tee machine straddling the line
    {
        pen(M_PANEL,STEEL2*1.1f,.14f,.35f);penPar=1.25f;
        for(int s=-1;s<=1;s+=2)box(v3(s*2.9f,3.6f,0),v3(1.1f,3.6f,3.9f));                   // side housings
        box(v3(0,6.95f,0),v3(4.0f,1.55f,3.9f));                                               // head over the belt
        pen(M_PANEL,STEEL*1.15f,.12f,.35f);penPar=1.1f;box(v3(-.6f,9.9f,.3f),v3(2.6f,1.4f,2.6f));
        pen(M_PANEL,STEEL,.1f);penPar=2;box(v3(0,8.6f,0),v3(4.25f,.1f,4.15f));box(v3(-.6f,11.4f,.3f),v3(2.8f,.1f,2.8f));
        // the mouth over the incoming belt: lit from inside, rubber strips
        for(float z:{-2.4f,0.f,2.4f})tube_light(v3(-1.5f,5.3f,z),v3(1.5f,5.3f,z),mix(ACC,BRIGHT,.6f),85);
        penSeed=5000-100;crate(v3(0,BY,-1.9f),bs,0,1.7f,mix(ACC,BRIGHT,.6f));pen(M_BELT,v3(.016f,.02f,.026f),.08f,.3f);box(v3(0,BY-.03f,0),v3(1.f,.03f,4.2f));
        pen(M_PANEL,STEEL*.8f,.1f);penPar=1;for(int s=-1;s<=1;s+=2)box(v3(s*1.79f,4.3f,0),v3(.005f,1.1f,3.8f));
        for(float z:{-2.9f,-.9f}){pen(M_PLAIN,PALE*.8f,.3f,.2f);for(int s=-1;s<=1;s+=2)box(v3(s*1.3f,4.2f,z),v3(.05f,1.15f,.05f));box(v3(0,5.2f,z),v3(1.35f,.05f,.05f));glow(mix(ACC,BRIGHT,.7f)*9.f);box(v3(0,5.13f,z),v3(1.2f,.012f,.02f));for(int s=-1;s<=1;s+=2)box(v3(s*1.24f,4.2f,z),v3(.012f,.9f,.02f));}
        lamp(v3(0,4.6f,-4.6f),mix(ACC,BRIGHT,.5f)*45.f,NZ,-.2f,.5f,0,.8f);lamp(v3(0,4.6f,4.8f),mix(ACC,BRIGHT,.5f)*100.f,Z,-.2f,.5f,0,.8f);
        lamp(v3(-5.2f,6.6f,0),mix(ACC,BRIGHT,.5f)*90.f,NX,-.2f,.5f,0,.8f);
        pen(M_PLAIN,INK*2.5f,.15f,.2f);for(int i=0;i<12;i++){float x=-1.65f+i*.3f;float l=.55f+.5f*h1(i*3+1);if(i>3&&i<8)l=.35f;box(v3(x,5.35f-l*.5f,-3.93f),v3(.13f,l*.5f,.012f));}
        pen(M_HAZ,PAINT);penPar=.14f;box(v3(0,5.52f,-3.92f),v3(1.8f,.17f,.012f));for(int s=-1;s<=1;s+=2)box(v3(s*1.82f,4.2f,-3.92f),v3(.1f,1.2f,.012f));
        // the copier window: one block becomes two
        pen(M_PLAIN,DARK,.2f);box(v3(0,7.2f,-3.93f),v3(1.6f,.75f,.03f));pen(M_PLAIN,INK,.5f,.02f);box(v3(0,7.2f,-3.965f),v3(1.5f,.65f,.004f));
        for(int s=-1;s<=1;s+=2){penSeed=777;pen(M_CRATE,DFG*.5f,.12f,.1f);penEmis=BRIGHT*(s<0?2.2f:1.0f);box(v3(s*.72f,7.15f,-3.98f),v3(.52f,.36f,.006f));}
        glow(BRIGHT*5);for(int i=0;i<3;i++){box(v3(-.12f+i*.12f,7.15f,-3.98f),v3(.035f,.02f,.006f));}
        sign(v3(-.6f,9.95f,-2.42f),2.2f,.95f,"tee",0,BRIGHT,4.4f);
        plate(v3(2.9f,5.4f,-3.9f),NZ,"tee -a out.log",.62f,.085f);
        // doors, vents, boxes, pipes on the near faces
        jbox(v3(2.9f,3.2f,-3.9f),NZ,.5f,.75f,.1f,2,"t1");vent(v3(-2.9f,5.6f,-3.9f),NZ,.6f,.5f);vent(v3(2.9f,6.5f,-3.9f),NZ,.6f,.35f);
        jbox(v3(-2.9f,3.0f,-3.9f),NZ,.4f,.6f,.09f,2,"t2");screen(v3(-2.9f,4.4f,-3.9f),NZ,.4f,.28f,CYAN,.7f);
        hazard(v3(2.9f,.35f,-3.9f),NZ,1.1f,.3f,.2f);hazard(v3(-2.9f,.35f,-3.9f),NZ,1.1f,.3f,.2f);
        greeble(v3(4.0f,4.2f,0),X,3.6f,2.6f,16,R);greeble(v3(4.0f,7.f,0),X,3.6f,1.2f,6,R);
        for(float z:{-3.f,-1.f,1.f,3.f})wall_lamp(v3(4.0f,8.2f,z),X,mix(ACC,BRIGHT,.5f),0);
        lamp(v3(5.4f,8.3f,0),mix(ACC,BRIGHT,.6f)*150.f,v3(-.3f,-1,0),.2f,.8f,0,.8f);
        for(float x:{-2.9f,2.9f})wall_lamp(v3(x,8.25f,-3.9f),NZ,mix(ACC,BRIGHT,.5f),24);
        pen(M_PLAIN,DARK*1.3f,.2f);ladder(v3(4.0f,0,2.6f),8.7f,Z,X,true);
        pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(-4.2f,8.7f,-4.1f),v3(4.2f,8.7f,-4.1f));railing(v3(4.2f,8.7f,-4.1f),v3(4.2f,8.7f,4.1f));railing(v3(-3.3f,11.5f,-2.4f),v3(2.1f,11.5f,-2.4f));
        pen(M_TANK,STEEL2,.3f,.2f);penPar=3;pipe_run({v3(3.3f,8.7f,-3.0f),v3(3.3f,10.6f,-3.0f),v3(3.3f,10.6f,6)},.16f,2.5f);pipe_run({v3(2.7f,8.7f,-3.3f),v3(2.7f,10.0f,-3.3f),v3(-9,10.0f,-3.3f)},.1f,2.5f);
        valve(v3(3.3f,9.6f,-3.0f),NZ,.17f);
        stack(v3(1.2f,11.5f,1.4f),.42f,5.5f,.45f);stack(v3(-2.4f,11.5f,1.8f),.3f,3.6f,.0f);
        pen(M_PLAIN,STEEL*1.2f);cable_tray(v3(-4.1f,7.9f,-4.0f),v3(-4.1f,7.9f,4.0f),.36f,5);
        beacon(v3(4.1f,9.85f,-4.0f),ACC,6,.1f);beacon(v3(-4.1f,9.85f,-4.0f),ACC,6,.1f);
        worker(v3(1.6f,8.7f,-3.4f),PI,P_RAIL,2);
        // the branch leaves through a hood on the side
        pen(M_PANEL,STEEL2*1.1f,.14f,.35f);penPar=1.1f;box(v3(-5.0f,BY+4.25f,0),v3(1.0f,.12f,1.35f));for(int s=-1;s<=1;s+=2)box(v3(-5.0f,BY+3.4f,s*1.3f),v3(1.0f,.85f,.06f));
        pen(M_HAZ,PAINT);penPar=.1f;box(v3(-6.01f,BY+4.25f,0),v3(.012f,.12f,1.35f));
        pen(M_PLAIN,STEEL);column(v3(-9.5f,0,1.2f),BY+2.2f,.1f);column(v3(-9.5f,0,-1.2f),BY+2.2f,.1f);
    }
    // ---------- storage tanks: out.log
    V3 tk[3]={v3(-23.5f,0,14),v3(-36.5f,0,9.5f),v3(-30,0,27)};float th[3]={15.2f,17.5f,16.2f};
    for(int i=0;i<3;i++){penSeed=900+i*50;tank(tk[i],5.6f,th[i],1,norm(v3(.45f,0,-1)));}
    {V3 n=norm(v3(.25f,0,-1));V3 c=tk[1]+n*6.3f+v3(-.5f,0,0);pen(M_PLAIN,STEEL,.2f);V3 r=wright(n);column(c-r*3.7f,10.3f,.13f);column(c+r*3.7f,10.3f,.13f);
     sign(c+v3(0,8.6f,0)+n*.2f,4.6f,1.25f,"out.log",atan2f(-n.x,n.z),CYAN,5.2f);
     pen(M_PLAIN,STEEL,.2f);ibeam(c-r*3.7f+v3(0,10.2f,0),c+r*3.7f+v3(0,10.2f,0),.12f,.1f);}
    // head house on the first tank, bridge to the others
    {V3 h=tk[0]+v3(1.0f,th[0]+1.2f,-4.6f);pen(M_PANEL,STEEL2,.14f,.35f);penPar=1.1f;box(h+v3(0,1.5f,0),v3(1.8f,1.5f,1.8f));
     glow(mix(ACC,BRIGHT,.5f)*3);box(h+v3(1.3f,1.3f,-1.81f),v3(.35f,.5f,.01f));wall_lamp(h+v3(0,2.6f,-1.8f),NZ,mix(ACC,BRIGHT,.5f),40);
     catwalk(tk[0]+v3(0,th[0]+1.9f,0),tk[1]+v3(0,th[1]+1.9f,0),1.1f,false,3);catwalk(tk[0]+v3(0,th[0]+1.9f,0),tk[2]+v3(0,th[2]+1.9f,0),1.1f,false,3);
     worker(mix(tk[0],tk[1],.42f)+v3(0,mixf(th[0],th[1],.42f)+1.9f,0),PI*.9f,P_RAIL,0);
     for(int i=0;i<3;i++){pen(M_TANK,STEEL2,.3f,.2f);penPar=3;cyl(tk[i]+v3(2,th[i]+1,1.5f),tk[i]+v3(2,th[i]+3.2f,1.5f),.22f);plume(tk[i]+v3(2,th[i]+3.2f,1.5f),1.6f,24,1.0f,v3(9,0,-7));lamp(tk[i]+v3(2.6f,th[i]+5.5f,.6f),mix(ACC,BRIGHT,.6f)*28.f,v3(0,1,0),-2,-2,0,.6f);beacon(tk[i]+v3(-1.5f,th[i]+1.7f,-1),mix(ACC,BRIGHT,.4f),10,.3f);}}
    // manifold at the foot of the tanks: pipes, valves, a leaking flange
    {pen(M_TANK,STEEL2*1.1f,.3f,.2f);penPar=3;
     pipe_run({v3(-12,.55f,-9),v3(-12,.55f,5.5f),v3(-19.6f,.55f,5.5f),v3(-19.6f,.55f,9.6f)},.26f,2.6f);
     pipe_run({v3(-13,1.3f,-9),v3(-13,1.3f,4.4f),v3(-31,1.3f,4.4f),v3(-31,1.3f,5.2f)},.18f,2.6f);
     pipe_run({v3(-14.5f,.4f,-30),v3(-14.5f,.4f,3.2f),v3(-27,.4f,3.2f)},.14f,2.6f);
     valve(v3(-12,.55f,-2),UP,.24f);valve(v3(-13,1.3f,-4.5f),UP,.19f);valve(v3(-16,.55f,5.5f),UP,.24f);valve(v3(-14.5f,.4f,-12),UP,.16f);
     pen(M_PLAIN,STEEL);for(float z:{-7.f,0.f}){box(v3(-12.5f,.2f,z),v3(1.f,.2f,.08f));}
     plume(v3(-16.5f,.5f,5.5f),1.3f,10,2.2f,v3(2,0,-3));plume(v3(-12,.5f,-6.5f),1.f,8,2.0f,v3(1.5f,0,-2));lamp(v3(-11.2f,2.6f,-6.f),mix(ACC,BRIGHT,.6f)*14.f,v3(0,1,0),-2,-2,0,.4f);plume(v3(3.3f,10.6f,-1),.7f,7,1.0f,v3(2,0,-2));
     lamp(v3(-15,3.2f,2),mix(ACC,BRIGHT,.5f)*50.f,v3(0,-1,0),-2,-2,0,.5f);}
    // ---------- yard: people, robot, cabinet, lamps
    {V3 c=v3(6.3f,0,-5.4f);V3 n=norm(v3(.15f,0,-1));V3 r=wright(n);
     pen(M_PANEL,STEEL2*1.1f,.15f,.35f);penPar=.6f;boxF(c+v3(0,1.0f,0),v3(.75f,1.0f,.3f),cross(UP,n),UP,n);pen(M_PLAIN,DARK,.2f);boxF(c+v3(0,.05f,0),v3(.8f,.05f,.34f),cross(UP,n),UP,n);
     V3 f=c+n*.3f;screen(f+v3(0,1.45f,0)-r*.28f,n,.32f,.24f,CYAN);vent(f+v3(0,.45f,0),n,.55f,.2f);plate(f+v3(0,1.86f,0),n,"copy ctl",.3f,.055f);
     for(int i=0;i<3;i++)for(int j=0;j<3;j++){glow((h2(i,j)<.6f?ACC:BRIGHT)*(h2(i+5,j)<.7f?7.f:.4f));wbox(f+r*(.2f+i*.12f)+v3(0,1.3f+j*.12f,0),n,.024f,.024f,.01f);}
     beacon(c+v3(-.5f,2.0f,0),ACC,1.2f,.1f);
     worker(c+n*1.3f-r*.2f,atan2f(n.x,-n.z),P_TABLET,1);}
    robot(v3(-4.6f,0,-9.5f),-2.4f,0,.6f);
    worker(v3(-9.2f,0,-6.2f),-1.9f,P_WALK,3);
    for(V3 q:{v3(-8,0,-17),v3(-18,0,-4),v3(9,0,12)})pole_lamp(q,8,v3(q.x>0?-2.f:2.f,.3f,.4f),mix(ACC,BRIGHT,.4f),120);
    gantry(v3(-16,0,26),v3(16,0,26),13,4,280);gantry(v3(-14,0,62),v3(14,0,62),13,4,280);gantry(v3(-14,0,100),v3(14,0,100),13,4,280);
    for(float z=20;z<140;z+=16)pole_lamp(v3(4.6f,0,z),8.5f,v3(-2.2f,.3f,0),mix(ACC,BRIGHT,.35f),100);
    lamp(v3(60,50,-70),mix(ACC,CYAN,.5f)*6000.f,norm(v3(-8,4,0)-v3(60,50,-70)),cosf(.5f),cosf(.25f),1,3.f);
    lamp(v3(-28,30,-14),mix(ACC,BRIGHT,.5f)*2400.f,norm(v3(-27,8,14)-v3(-28,30,-14)),cosf(.6f),cosf(.3f),1,2.f);
    // ---------- the plant behind
    backdrop(R,-420,420,-60,560,[](float x,float z){return !(x>-52&&x<26&&z<56)&&!(fabsf(x)<18);},1,.6f);
    for(V3 q:{v3(-200,0,330),v3(140,0,420),v3(300,0,220)})cooling_tower(q,32,100);
}
