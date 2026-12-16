// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// grep: the sieve drum close up. Blocks ride in on the high belt at the left,
// tumble inside the lit drum; the ones that match drop through its windows onto
// the belt that runs towards the viewer, the rest slide down the reject chute.
#include "kit.h"

static const V3 C={0,7.5f,0};static const float R=2.6f;
static float paint(V3 p,float fw){
    float m=0;for(float lx:{-2.3f,2.3f})m=fmaxf(m,1-sm(.06f,.07f+fw,fabsf(p.x-lx)));
    if(p.z<4)m=0;
    // hatched box in front of the control cabinet
    float bx=fabsf(p.x+2.6f),bz=fabsf(p.z-9.6f);if(bx<1.3f&&bz<1.1f){float e=fminf(1.3f-bx,1.1f-bz);m=fmaxf(m,e<.08f?1.f:(fr((p.x+p.z)/.5f)<.3f?1.f:0.f));}
    return m;
}
static void build_scene(){
    kit_init();
    set_camera(v3(-8.6f,4.4f,14.8f),v3(-1.2f,6.2f,0),44);
    FOG_S=.003f;FOG_AMB=LBG*.12f;FOG_H=30;EXPOSURE=1.25f;BLOOM=1.0f;VOL_NEAR=2;VOL_FAR=160;VOL_STEPS=6;PUDDLES=.47f;WET=.7f;GROUND_PAINT=paint;
    Rng Rn{77};

    // ---------- the drum
    pen(M_PERF,STEEL2*1.25f,.25f,.25f);
    tube(v3(-4.5f,C.y,0),v3(-2.4f,C.y,0),R,1,.34f,.34f,.105f,.14f);
    tube(v3(2.4f,C.y,0),v3(4.5f,C.y,0),R,1,.34f,.34f,.105f,.14f);
    tube(v3(-2.4f,C.y,0),v3(2.4f,C.y,0),R,2,2.33f,2.4f,.80f,0);
    for(float x:{-4.5f,-2.56f,2.28f,4.22f}){pen(M_PANEL,PALE*.9f,.3f,.2f);penPar=.68f;tube(v3(x,C.y,0),v3(x+.28f,C.y,0),R+.08f);ring(v3(x,C.y,0),v3(1,0,0),R+.08f,.03f,48);ring(v3(x+.28f,C.y,0),v3(1,0,0),R+.08f,.03f,48);}
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);ring(v3(0,C.y,0),v3(1,0,0),R+.02f,.035f,48);
    // gear ring and its teeth
    {pen(M_PLAIN,STEEL2*1.3f,.3f,.2f);tube(v3(-2.2f,C.y,0),v3(-2.0f,C.y,0),R+.16f);
     for(int i=0;i<72;i++){float a=i*2*PI/72;size_t i0=prims.size();box(v3(-2.1f,C.y+R+.2f,0),v3(.1f,.06f,.055f));rotA(i0,C+v3(-2.1f,0,0),v3(1,0,0),a);}}
    // lifter bars inside
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);for(int i=0;i<6;i++){float a=i*PI/3+.3f;size_t i0=prims.size();box(v3(0,C.y+R-.09f,0),v3(4.4f,.08f,.05f));rotA(i0,C,v3(1,0,0),a);}
    // support rollers, bearing blocks, frame
    for(float x:{-4.36f,4.36f})for(int s=-1;s<=1;s+=2){float a=.66f;V3 rc=C+v3(x,-cosf(a)*(R+.08f+.32f),s*sinf(a)*(R+.08f+.32f));
        pen(M_PLAIN,PALE,.35f,.15f);cyl(rc-v3(.2f,0,0),rc+v3(.2f,0,0),.32f);cyl(rc-v3(.34f,0,0),rc+v3(.34f,0,0),.07f);bolts(rc+v3(x>0?.2f:-.2f,0,0),v3(1,0,0),.2f,6,.02f);
        pen(M_PANEL,STEEL2,.2f,.3f);penPar=5;for(float o:{-.3f,.3f})box(rc+v3(o,-.22f,0),v3(.05f,.24f,.2f));
        pen(M_PLAIN,STEEL,.2f);box(rc+v3(0,-.5f,0),v3(.42f,.05f,.3f));}
    float fy=C.y-cosf(.66f)*(R+.4f)-.55f-.16f; // top of frame beams
    pen(M_PLAIN,STEEL*1.1f,.2f,.3f);
    for(int s=-1;s<=1;s+=2){float z=s*sinf(.66f)*(R+.4f);ibeam(v3(-5.2f,fy-.0f,z),v3(5.2f,fy-.0f,z),.16f,.11f);
        for(float x:{-4.6f,4.6f}){column(v3(x,0,z),fy-.17f,.12f);pen(M_PLAIN,STEEL*1.1f,.2f,.3f);}
        cyl(v3(-4.6f,.5f,z),v3(-1.5f,fy-.3f,z),.035f);cyl(v3(4.6f,.5f,z),v3(1.5f,fy-.3f,z),.035f);}
    for(float x:{-4.6f,4.6f}){float z=sinf(.66f)*(R+.4f);ibeam(v3(x,fy-.6f,-z),v3(x,fy-.6f,z),.1f,.08f);cyl(v3(x,.4f,-z),v3(x,fy-.8f,z),.03f);cyl(v3(x,.4f,z),v3(x,fy-.8f,-z),.03f);}
    // on the frame, viewer's side: conduit, junction boxes, name plates, warning bands on the column feet, a grease line
    {float z=sinf(.66f)*(R+.4f);
     pen(M_PLAIN,PALE*.7f,.3f,.2f);cyl(v3(-5.2f,fy-.05f,z+.125f),v3(5.2f,fy-.05f,z+.125f),.018f);cyl(v3(-5.2f,fy+.05f,z+.125f),v3(1.5f,fy+.05f,z+.125f),.012f);
     for(float x=-4.2f;x<5;x+=1.4f){pen(M_PLAIN,PALE*.9f,.3f);box(v3(x,fy,z+.13f),v3(.03f,.11f,.012f));}
     for(float x:{-4.6f,4.6f}){jbox(v3(x,2.2f,z+.12f),v3(0,0,1),.16f,.24f,.06f,2,x<0?"a1":"a2");pen(M_HAZ,PAINT);penPar=.09f;box(v3(x,.45f,z+.125f),v3(.1f,.45f,.005f));box(v3(x+.125f,.45f,z),v3(.005f,.45f,.1f));box(v3(x-.125f,.45f,z),v3(.005f,.45f,.1f));}
     plate(v3(1.2f,fy,z+.125f),v3(0,0,1),"sieve 2 - 4 rpm",.42f,.06f);plate(v3(-1.4f,fy,z+.125f),v3(0,0,1),"keep clear",.3f,.06f);
     pen(M_PLAIN,STEEL*1.2f,.2f);for(float x:{-2.2f,0.f,2.2f}){box(v3(x,fy,z),v3(.012f,.15f,.1f));}                     // web stiffeners
     for(float x:{-4.36f,4.36f}){pen(M_PLAIN,PALE,.4f,.15f);V3 rc=C+v3(x,-cosf(.66f)*(R+.4f),sinf(.66f)*(R+.4f));cyl(rc+v3(0,-.1f,.34f),rc+v3(0,-.5f,.45f),.012f);sph(rc+v3(0,-.1f,.34f),.025f);}}
    // drive: motor, gearbox, chain guard on the viewer's side
    {V3 m=v3(-2.9f,fy+.55f,2.55f);pen(M_PLAIN,STEEL,.2f);box(m-v3(-.3f,.42f,0),v3(1.1f,.04f,.5f));motor(m+v3(-.2f,0,0),v3(1,0,0),.26f,.8f);
     pen(M_PANEL,STEEL2*1.2f,.2f,.3f);penPar=4;box(m+v3(.62f,.02f,0),v3(.28f,.34f,.3f));
     pen(M_HAZ,PAINT);penPar=.07f;size_t i0=prims.size();box(m+v3(.8f,.75f,-.25f),v3(.07f,.75f,.22f));rotA(i0,m+v3(.8f,0,0),v3(1,0,0),-.35f);
     plate(m+v3(.62f,.05f,.3f),v3(0,0,1),"m1",.12f,.06f);}
    // fixed light bar inside the drum, and the light that pours out of it
    {pen(M_PLAIN,DARK,.2f);cyl(v3(-6.2f,C.y+1.5f,0),v3(6.0f,C.y+1.5f,0),.04f);
     tube_light(v3(-4.1f,C.y+1.42f,0),v3(4.1f,C.y+1.42f,0),mix(ACC,BRIGHT,.7f),150);
     for(float x:{-1.3f,1.3f})lamp(v3(x,C.y+.9f,0),mix(ACC,BRIGHT,.6f)*110.f,v3(0,-1,0),-2,-2,1,.25f);
     pen(M_PLAIN,STEEL,.2f);column(v3(-6.2f,0,0),C.y+1.6f,.1f);}
    // blocks tumbling inside
    for(int i=0;i<9;i++){float x=-3.7f+i*.9f+(Rn.f()-.5f)*.3f;float a=-.35f+1.25f*Rn.f();float rr=R-.5f-.25f*Rn.f();bool match=h1(i*13+2)<.5f;
        V3 c=C+v3(x,-cosf(a)*rr,-sinf(a)*rr);crate_tumble(c,v3(.9f,.6f,.7f),v3(Rn.f()-.2f,Rn.f()-.5f,Rn.f()-.5f),Rn.f()*3,match?2.6f:.35f,match?mix(ACC,BRIGHT,.7f):DFG);}
    // matches dropping through
    crate_tumble(C+v3(-1.0f,-R-.05f,.35f),v3(.9f,.6f,.7f),v3(.3f,.2f,1),.5f,3.f,BRIGHT);
    crate_tumble(v3(.55f,3.85f,-.2f),v3(.9f,.6f,.7f),v3(1,.3f,.2f),1.1f,3.f,mix(ACC,BRIGHT,.8f));
    crate_tumble(v3(-.35f,3.02f,.5f),v3(.9f,.6f,.7f),v3(.2f,1,.3f),.35f,3.f,BRIGHT);

    // ---------- belts
    belt(v3(-34,6.9f,0),v3(-4.75f,6.9f,0),1.6f,1);
    for(float x=-33;x<-5.2f;x+=2.3f)crate(v3(x,6.9f,(Rn.f()-.5f)*.3f),v3(.9f,.6f,.7f),HPI+(Rn.f()-.5f)*.5f,1.3f,mix(DFG,ACC,.3f+.7f*Rn.f()));
    belt(v3(0,2.3f,-3.4f),v3(0,2.3f,70),1.7f,1);
    for(float z=2.6f;z<68;z+=2.7f)crate(v3((Rn.f()-.5f)*.25f,2.3f,z),v3(.9f,.6f,.7f),(Rn.f()-.5f)*.4f,2.3f,mix(ACC,BRIGHT,.5f+.5f*Rn.f()));
    // skirt boards that guide the falling blocks
    pen(M_PANEL,STEEL2,.2f,.3f);penPar=1.1f;for(int s=-1;s<=1;s+=2){size_t i0=prims.size();box(v3(s*1.35f,3.0f,0),v3(.03f,.55f,2.2f));rotA(i0,v3(s*1.0f,2.5f,0),v3(0,0,1),-s*.35f);}
    hazard(v3(-1.55f,3.35f,2.21f),v3(0,0,1),.25f,.12f,.06f);
    // ---------- reject chute and bin
    {V3 a=v3(4.55f,C.y-R+.1f,0),b=v3(10.2f,2.0f,-1.6f);V3 d=norm(b-a);V3 s=norm(cross(d,UP));
     pen(M_PANEL,STEEL2*1.1f,.25f,.25f);penPar=1.3f;beam(a,b,.03f,.75f);for(int k=-1;k<=1;k+=2)beam(a+s*(k*.75f)+v3(0,.2f,0),b+s*(k*.75f)+v3(0,.2f,0),.22f,.025f);
     pen(M_PLAIN,STEEL,.2f);for(float t:{.3f,.75f}){V3 p=mix(a,b,t);for(int k=-1;k<=1;k+=2)column(v3(p.x+s.x*k*.7f,0,p.z+s.z*k*.7f),p.y-.1f,.07f);}
     crate_tumble(mix(a,b,.28f)+v3(0,.45f,0),v3(.9f,.6f,.7f),s,-.46f,.28f,DFG);crate_tumble(mix(a,b,.66f)+v3(0,.5f,.1f),v3(.9f,.6f,.7f),v3(.3f,.5f,1),.9f,.24f,DFG);
     V3 bc=v3(11.6f,0,-2.0f);pen(M_PANEL,STEEL*1.2f,.15f,.35f);penPar=1.2f;
     for(int k=-1;k<=1;k+=2){box(bc+v3(k*1.5f,.9f,0),v3(.05f,.9f,1.4f));box(bc+v3(0,.9f,k*1.4f),v3(1.5f,.9f,.05f));}
     pen(M_HAZ,PAINT);penPar=.16f;box(bc+v3(0,1.62f,1.46f),v3(1.52f,.16f,.012f));box(bc+v3(-1.56f,1.62f,0),v3(.012f,.16f,1.42f));
     plate(bc+v3(0,1.0f,1.46f),v3(0,0,1),"no match",.5f,.1f);
     for(int i=0;i<5;i++)crate_tumble(bc+v3(-.8f+i*.45f,1.5f+.3f*(i%2)+.15f*i*(i<3),-.3f+.3f*(i%3)),v3(.9f,.6f,.7f),v3(Rn.f(),Rn.f(),Rn.f()),Rn.f()*3,.18f,DFG,false);}
    // ---------- sign on its frame, pipes and trays behind the drum
    {pen(M_PLAIN,STEEL,.2f,.3f);for(float x:{-10.1f,-5.1f}){column(v3(x,0,1.3f),11.6f,.13f);pen(M_PLAIN,STEEL,.2f,.3f);}
     truss(v3(-10.1f,10.6f,1.3f),v3(-5.1f,10.6f,1.3f),1.f,.05f);
     sign(v3(-7.6f,9.35f,1.45f),2.1f,.7f,"grep ok",0,BRIGHT,2.7f,.55f);
     pen(M_TANK,STEEL2,.3f,.2f);penPar=3;pipe_run({v3(-3.9f,0,-3.7f),v3(-3.9f,10.4f,-3.7f),v3(9,10.4f,-3.7f)},.16f,3);pipe_run({v3(-4.3f,0,-3.7f),v3(-4.3f,9.9f,-3.7f),v3(9,9.9f,-3.7f)},.11f,3);
     pen(M_TANK,STEEL2,.3f,.2f);valve(v3(-3.9f,1.5f,-3.7f),v3(0,0,1),.17f);valve(v3(-4.3f,2.1f,-3.7f),v3(0,0,1),.13f);
     pen(M_PLAIN,STEEL*1.2f,.2f);cable_tray(v3(-9,10.9f,-3.9f),v3(9,10.9f,-3.9f),.4f,6);
     wall_lamp(v3(-3.6f,5.2f,-3.25f),v3(0,0,1),mix(ACC,BRIGHT,.5f),26);wall_lamp(v3(3.6f,5.2f,-3.25f),v3(0,0,1),mix(ACC,BRIGHT,.5f),26);}
    // ---------- catwalk, stairs and the checker at the reject end
    catwalk(v3(6.6f,4.4f,7.2f),v3(6.6f,4.4f,1.3f),1.3f,true,3);stairs(v3(6.6f,0,13.2f),v3(6.6f,4.4f,7.2f),1.1f);
    pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(6.0f,4.4f,1.32f),v3(7.2f,4.4f,1.32f));
    worker(v3(6.5f,4.4f,2.5f),HPI*1.25f,P_TABLET,0);
    wall_lamp(v3(7.22f,6.0f,4),v3(-1,0,0),mix(ACC,BRIGHT,.5f),0);pen(M_PLAIN,STEEL,.2f);cyl(v3(7.22f,4.4f,4),v3(7.22f,6.2f,4),.03f);
    lamp(v3(6.6f,6.4f,3.6f),mix(ACC,BRIGHT,.5f)*30,v3(0,-1,0),.2f,.8f,0,.1f);
    // ---------- control cabinet and its minder
    {V3 c=v3(-8.4f,1.5f,4.6f);V3 n=norm(v3(.12f,0,1));V3 r=wright(n);
     catwalk(v3(-11.0f,1.5f,5.0f),v3(-6.0f,1.5f,5.0f),2.6f,true,1);stairs(v3(-4.0f,0,5.6f),v3(-6.0f,1.5f,5.6f),1.0f);
     pen(M_HAZ,PAINT);penPar=.1f;box(v3(-8.5f,1.38f,6.31f),v3(2.5f,.1f,.006f));
     pen(M_PANEL,STEEL2*1.1f,.15f,.35f);penPar=.6f;boxF(c+v3(0,1.05f,0),v3(.8f,1.05f,.3f),cross(UP,n),UP,n);pen(M_PLAIN,DARK,.2f);boxF(c+v3(0,.05f,0),v3(.84f,.05f,.34f),cross(UP,n),UP,n);
     V3 f=c+n*.3f;screen(f+v3(0,1.55f,0)-r*.3f,n,.34f,.24f,CYAN);vent(f+v3(0,.45f,0)+r*.3f,n,.3f,.22f);plate(f+v3(0,1.95f,0),n,"grep ctl",.3f,.055f);
     hazard(f+v3(0,.12f,0),n,.78f,.07f,.07f);
     for(int i=0;i<4;i++)for(int j=0;j<3;j++){glow((h2(i,j)<.6f?ACC:BRIGHT)*(h2(i+5,j)<.7f?7.f:.4f));wbox(f+r*(.18f+i*.11f)+v3(0,1.4f+j*.11f,0),n,.022f,.022f,.01f);}
     pen(M_PLAIN,PALE,.3f,.2f);for(int i=0;i<3;i++){V3 q=f+r*(.2f+i*.16f)+v3(0,1.12f,0);cyl(q,q+n*.035f,.035f);}
     pen(M_PLAIN,INK*3,.1f);cyl(c-r*.6f+v3(0,2.1f,0),c-r*.6f+v3(0,2.6f,0),.03f);cyl(c-r*.6f+v3(0,2.6f,0),v3(-4.6f,fy-.2f,sinf(.66f)*(R+.4f)),.03f);
     beacon(c+v3(.5f,2.1f,0),ACC,1.2f,.1f);
     worker(c+n*1.05f+r*.5f,atan2f(n.x,-n.z)+.0f,P_POINT,1);
     robot(v3(-10.1f,1.5f,5.4f),.5f,0,.5f);}
    robot(v3(3.6f,0,7.4f),-2.2f,1,.7f);
    // drums, pallets, a floor drain: yard clutter that stays out of the way
    for(int i=0;i<5;i++){float x=-9.5f-(i%3)*.85f,z=3.5f-(i/3)*.9f;pen(M_TANK,mix(BROWN,DFG,.2f+.3f*Rn.f())*.45f,.3f,.2f);penPar=.3f;cyl(v3(x,0,z),v3(x,.9f,z),.3f);pen(M_PLAIN,PALE*.6f,.3f);cyl(v3(x,.9f,z),v3(x,.92f,z),.28f);}
    // ---------- light from the yard
    gantry(v3(-24,0,-13),v3(24,0,-13),14,5,300);
    pole_lamp(v3(-12,0,2),8,v3(2,.3f,.5f),mix(ACC,BRIGHT,.4f),110);pole_lamp(v3(10,0,16),8,v3(-2,.3f,-.5f),mix(ACC,BRIGHT,.4f),90);
    lamp(v3(-30,40,60),mix(ACC,CYAN,.5f)*5200.f,norm(v3(0,5,0)-v3(-30,40,60)),cosf(.5f),cosf(.25f),1,3.f);
    // ---------- the plant behind
    backdrop(Rn,-420,420,-520,-22,[](float x,float z){return z<-20&&!(fabsf(x)<30&&z>-34);},1,.6f);
    for(V3 q:{v3(-210,0,-330),v3(150,0,-420),v3(330,0,-250)})cooling_tower(q,32,100);
    for(float x:{-17.f,19.f})stack(v3(x,0,-30),1.2f,42,.05f);
    plume(v3(8,0,-8),2.2f,16,.05f);plume(v3(-9,0,-6),2.f,14,.04f);
}
