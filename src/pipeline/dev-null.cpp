// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// /dev/null: the pit, seen from the ground. The reject belt runs out over the
// rim and drops its blocks into the dark; hazard lights ring the hole and mist
// rises out of it.
#include "kit.h"

static const float PR=9.f;
static float paint(V3 p,float fw){
    float d=sqrtf(p.x*p.x+p.z*p.z);float a=atan2f(p.z,p.x);
    if(d>PR+2.3f&&d<PR+3.3f)return fr((a*(PR+2.8f)+d)/.9f)<.5f?1.f:0.f;       // hatched ring
    if(d>PR+4.6f&&d<PR+4.75f)return 1;
    if(d>PR+6&&fabsf(p.x+7.f)<.07f&&p.z<-PR-5)return 1;
    return 0;
}
static void build_scene(){
    kit_init();
    set_camera(v3(-4.2f,2.35f,-20.5f),v3(1.8f,2.9f,0),50);
    FOG_S=.0027f;FOG_H=26;FOG_AMB=LBG*.09f;EXPOSURE=1.55f;BLOOM=1.0f;VOL_NEAR=1;VOL_FAR=160;VOL_STEPS=10;PUDDLES=.5f;WET=.8f;GROUND_PAINT=paint;
    MIST_S=.03f;MIST_H=.9f;STEAM_EQUI=true;
    Rng R{31};V3 X={1,0,0},Z={0,0,1};
    PIT_LAMP=13.f;pit(v3(0,0,0),PR,110,-1,-1,12);
    for(int i=0;i<12;i++){float a=(i+.5f)*PI/6;lamp(v3(cosf(a)*(PR-1.2f),.5f,sinf(a)*(PR-1.2f)),ACC*6.f,v3(0,1,0),-2,-2,0,.4f);} // the rim strip lights the mist
    plume(v3(0,-6,0),PR*.7f,34,.05f,v3(3,0,2));plume(v3(-3,-3,2),3.5f,16,.07f,v3(-2,0,1));plume(v3(4,-2,-3),2.5f,11,.08f,v3(1,0,-2));
    // light from inside the hole
    lamp(v3(0,-5,0),mix(ACC,BRIGHT,.3f)*70.f,v3(0,1,0),cosf(.9f),cosf(.4f),1,1.5f);
    // ---------- the reject belt on its trestle, ending over the rim
    {V3 a=v3(34,5.6f,13),b=v3(5.0f,5.6f,2.0f);V3 d=norm(b-a);V3 s=norm(cross(d,UP));
     belt(a,b,1.9f,1,.8f);
     catwalk(a+s*1.85f-v3(0,.35f,0),b+s*1.85f-v3(0,.35f,0)-d*1.f,1.0f,true,1);
     for(float t=3.2f;t<34;t+=3.3f){V3 p=b-d*t;crate(v3(p.x,5.6f,p.z)+s*((R.f()-.5f)*.3f),v3(1.5f,1.f,1.2f),atan2f(d.z,d.x)+HPI+(R.f()-.5f)*.5f,.5f+.5f*R.f(),mix(DFG,ACC,R.f()*.6f));}
     // head of the belt: drum guard, hazard plate, a lamp looking down the drop
     pen(M_HAZ,PAINT);penPar=.12f;for(int k=-1;k<=1;k+=2){size_t i0=prims.size();box(b+s*(k*1.07f)-d*.5f-v3(0,.2f,0),v3(.6f,.3f,.012f));rotA(i0,b+s*(k*1.07f)-d*.5f,UP,-atan2f(d.z,d.x));}
     pen(M_PLAIN,DARK);cyl(b-d*.3f+v3(0,-.3f,0),b-d*.3f+v3(0,1.9f,0)+s*1.2f,.03f);
     lamp(b+d*1.2f+v3(0,1.2f,0),mix(ACC,BRIGHT,.5f)*160.f,norm(d*.5f-UP),cosf(.7f),cosf(.3f),1,.15f);
     // blocks going over and down
     V3 e=b+d*.2f;float glw[5]={1.9f,1.3f,.75f,.36f,.15f};
     for(int i=0;i<5;i++){float t=.25f+i*.36f;V3 p=e+d*(2.6f*t)+v3(0,.45f-4.9f*.55f*t*t,0);
         crate_tumble(p,v3(1.5f,1.f,1.2f),s+v3(.2f*i,.3f,0),-.55f-1.25f*i,glw[i],mix(DFG,mix(ACC,BRIGHT,.5f),.9f-.2f*i));}
     pen(M_PLAIN,STEEL*1.1f);ladder(mix(a,b,.35f)+s*2.38f-v3(0,5.6f,0),5.2f,d,s,true);
    }
    // ---------- the sign on its gantry behind the pit
    {V3 c=v3(-1.5f,0,PR+7);pen(M_PLAIN,STEEL,.2f);column(c+v3(-7.4f,0,0),10.6f,.16f);column(c+v3(7.4f,0,0),10.6f,.16f);
     pen(M_PLAIN,STEEL,.2f);truss(c+v3(-7.4f,9.4f,0),c+v3(7.4f,9.4f,0),1.2f,.06f);
     sign(c+v3(0,7.9f,-.2f),6.3f,1.25f,"/dev/null",0,ACC,6.f,.3f);
     for(float o:{-4.f,0.f,4.f}){wall_lamp(c+v3(o,9.3f,-.12f),v3(0,0,-1),mix(ACC,BRIGHT,.4f),0);}
     hazard(c+v3(-7.4f,.7f,-.15f),v3(0,0,-1),.16f,.7f,.12f);hazard(c+v3(7.4f,.7f,-.15f),v3(0,0,-1),.16f,.7f,.12f);
     plate(c+v3(-7.4f,1.75f,-.15f),v3(0,0,-1),"no way back",.5f,.09f);}
    // ---------- people and machines at the rim
    worker(v3(-6.8f,0,-PR-1.75f),.38f,P_RAIL,0);lamp(v3(-9.5f,4.5f,-PR-4.5f),mix(ACC,BRIGHT,.5f)*40.f,norm(v3(2.7f,-3.3f,2.8f)),cosf(.5f),cosf(.25f),0,.2f);
    worker(v3(9.5f,0,-PR-4.2f),-.9f,P_TABLET,1);
    robot(v3(3.2f,0,-PR-2.6f),.5f,0,.8f);robot(v3(-PR-3.5f,0,3),1.2f,1,.4f);
    worker(v3(-PR-2.f,0,6.5f),HPI*1.1f,P_STAND,2);
    // a control post by the near railing
    {V3 c=v3(-1.5f,0,-PR-1.9f);pen(M_PANEL,STEEL2,.2f);penPar=9;box(c+v3(0,.5f,0),v3(.22f,.5f,.14f));hazard(c+v3(0,.1f,-.14f),v3(0,0,-1),.22f,.1f,.06f);
     V3 n=norm(v3(0,0,-1));screen(c+v3(0,1.25f,0),n,.3f,.2f,CYAN,.6f);pen(M_PLAIN,DARK*1.3f);cyl(c+v3(0,1,0),c+v3(0,1.2f,.02f),.03f);
     plate(c+v3(0,.75f,-.14f),n,"rm -f",.14f,.05f);beacon(c+v3(.15f,1.0f,0),ACC,1.5f,.08f);}
    // drain channel, drums, cones of light
    for(V3 q:{v3(-13,0,-PR-6),v3(12.5f,0,-PR-3),v3(-PR-7,0,9),v3(PR+9,0,-4)})pole_lamp(q,7.5f,norm(v3(-q.x,0,-q.z))*2.2f+v3(0,.3f,0),mix(ACC,BRIGHT,.4f),120);
    for(int i=0;i<6;i++){float x=14.5f+(i%3)*.8f,z=-PR-7.5f-(i/3)*.85f;pen(M_TANK,mix(BROWN,DFG,.2f+.4f*R.f())*.45f,.3f,.2f);penPar=.3f;cyl(v3(x,0,z),v3(x,.9f,z),.3f);pen(M_PLAIN,PALE*.6f,.3f);cyl(v3(x,.9f,z),v3(x,.93f,z),.27f);}
    {pen(M_TANK,STEEL2,.3f,.2f);penPar=3;pipe_run({v3(-30,.35f,-PR-9),v3(-11.5f,.35f,-PR-9),v3(-11.5f,.35f,-PR-3.4f)},.18f,3);valve(v3(-16,.35f,-PR-9),UP,.17f);}
    // ---------- the plant behind, mostly dark
    gantry(v3(-40,0,PR+24),v3(40,0,PR+24),15,6,260);
    backdrop(R,-420,420,PR+34,560,[](float,float){return true;},.8f,.6f);
    backdrop(R,PR+42,300,-80,PR+30,[](float,float){return true;},.6f,.5f);
    for(V3 q:{v3(-180,0,330),v3(120,0,420),v3(300,0,260)})cooling_tower(q,32,100);
    for(float x:{-24.f,22.f})stack(v3(x,0,PR+30),1.3f,46,.04f);
    lamp(v3(-60,50,-70),mix(ACC,CYAN,.5f)*5200.f,norm(v3(0,0,0)-v3(-60,50,-70)),cosf(.5f),cosf(.25f),1,3.f);
}
