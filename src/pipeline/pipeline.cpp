// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// pipeline: the whole data factory at night, seen from the high deck.
// cat joins three feeds, grep sieves, sort racks by size, tee copies to the
// file tanks, the rejects go to /dev/null, and cron keeps the time.
#include "kit.h"

static const float BY=3.2f; // belt top
static V3 PITC={31,0,57};static const float PITR=11.f;
static float paint(V3 p,float fw){
    float lane=0;for(float lx:{-7.5f,7.5f,13.f,19.f})lane=fmaxf(lane,(1-sm(.09f,.11f+fw,fabsf(p.x-lx)))*((lx>10)?(fr(p.z/6.f)<.5f?1.f:0.f):1.f));
    float d=sqrtf(sq(p.x-PITC.x)+sq(p.z-PITC.z));if(d<PITR+6)lane=0;
    if(d>PITR+2.2f&&d<PITR+3.f){float a=atan2f(p.z-PITC.z,p.x-PITC.x);lane=fr(a*(PITR+2.6f)/1.2f)<.5f?1.f:0.f;}
    return lane;
}
static void wash(V3 p,V3 out){pen(M_PLAIN,DARK);box(p+out*.35f,v3(.18f,.08f,.18f));cyl(p,p+out*.35f,.03f);glow(BRIGHT*18);box(p+out*.35f-v3(0,.09f,0),v3(.12f,.02f,.12f));
    lamp(p+out*.4f-v3(0,.3f,0),mix(ACC,BRIGHT,.6f)*240.f,norm(v3(0,-1,0)-out*.22f),.55f,.9f,0,.1f);}

static void build_scene(){
    kit_init();
    set_camera(v3(72,30,-6),v3(-1,14.5f,45),47);
    FOG_S=.0034f;FOG_H=32;FOG_AMB=LBG*.15f;DET_MAX=10;
    VOL_NEAR=20;VOL_FAR=400;VOL_STEPS=8;EXPOSURE=1.5f;BLOOM=1.0f;AO_DIST=5;GROUND_PAINT=paint;PUDDLES=.62f;WET=.5f;
    Rng R{4242};
    V3 X={1,0,0},Z={0,0,1};

    // ================= main line
    V3 A1={0,BY,420};
    belt(v3(0,BY,15),v3(0,BY,36.2f),2.6f,1);belt(v3(0,BY,43.8f),v3(0,BY,62),2.6f,1);belt(v3(0,BY,74),v3(0,BY,90),2.6f,1);belt(v3(0,BY,100),A1,2.6f,1);
    {float z=16.5f;int k=0;while(z<410){float s=1;V3 tint=mix(ACC,BRIGHT,R.f()*.7f);
        bool gone=false;
        if(z>35.5f&&z<44){z=44.6f;continue;}
        if(z>61&&z<74){z=74.8f;continue;}
        if(z>89&&z<100){z=101.f;continue;}
        if(z>44){if(h1(k*31+7)<.45f)gone=true;}             // after grep: only matches go on
        if(z>74){s=.6f+.8f*sat((z-74)/160.f);gone=false;}   // after sort: by size
        float yaw=(z>74)?0:(R.f()-.5f)*.5f;
        if(!gone)crate(v3((z>74?0:(R.f()-.5f)*.5f),BY,z),v3(1.5f*s,1.0f*s,1.2f*s),yaw,1.5f,tint);
        z+=(z>74)?1.2f*s+1.3f:3.1f;k++;}
    }
    catwalk(v3(4.2f,BY-.3f,17),v3(4.2f,BY-.3f,300),1.4f);
    for(float z=30;z<400;z+=16)pole_lamp(v3(-5.6f,0,z),8.5f,v3(2.2f,.3f,0),mix(ACC,BRIGHT,.35f),110);
    stairs(v3(6.3f,0,21.f),v3(6.3f,BY-.3f,26),1.1f);

    // ================= cat : three feeds joined into one stream
    {
        V3 c={0,0,7};
        pen(M_PANEL,STEEL2,.12f,.35f);penPar=1.6f;box(c+v3(0,8,0),v3(6.5f,8,7));
        pen(M_PANEL,STEEL*1.2f,.12f,.35f);penPar=1.2f;box(c+v3(0,18.2f,0),v3(5,2.2f,5.2f));box(c+v3(0,21.5f,1),v3(3,1.2f,3));
        pen(M_PANEL,STEEL,.1f);penPar=2;box(c+v3(0,16.15f,0),v3(6.9f,.18f,7.4f));
        glow(mix(ACC,BRIGHT,.5f)*5);box(c+v3(0,BY+1.2f,7.03f),v3(2.0f,1.5f,.05f));lamp(c+v3(0,BY+1.5f,8.5f),ACC*260,v3(0,-.2f,1),-2,-2,0,1.f);
        pen(M_PANEL,STEEL,.1f);box(c+v3(0,BY+3.1f,7.5f),v3(2.6f,.25f,.7f));
        pen(M_WINDOWS,BROWN*.35f,.05f);penPar=.95f;penEmis={2.6f,0,0};box(c+v3(6.6f,13.6f,0),v3(.25f,1.7f,6.4f));
        sign(c+v3(6.95f,8.6f,0),4.6f,1.9f,"cat",-HPI,BRIGHT,4.5f);
        hazard(c+v3(6.5f,.5f,0),X,6.9f,.3f,.3f);
        const char*nm[3]={"a","b","c"};
        for(int i=0;i<3;i++){V3 t={-8.f+8*i,0,-21.f-(i==1?3.f:0)};tank(t,3.3f,15+2*(i%2),1,X);
            sign(t+v3(3.45f,8,0),1.2f,1.1f,nm[i],-HPI,CYAN,4);
            V3 a=t+v3(0,6,3.4f),b=c+v3(-3.f+i*3.f,17.2f,-5.3f);belt(a,b,1.4f,0,.8f);
            for(int k=0;k<5;k++){float f=(k+.4f)/5;V3 pp=mix(a,b,f);pen(M_CRATE,DFG*.5f);penEmis=mix(ACC,BRIGHT,R.f())*1.4f;V3 dd=norm(b-a);beam(pp+v3(0,.45f,0)-dd*.6f,pp+v3(0,.45f,0)+dd*.6f,.4f,.5f);}
        }
        pen(M_PLAIN,DARK*1.3f,.2f);ladder(c+v3(6.5f,0,-5.5f),16,Z,X,true);ladder(c+v3(3,16.2f,-5.2f),4,X,v3(0,0,-1));
        catwalk(c+v3(7.6f,4.6f,-7),c+v3(7.6f,4.6f,7),1.2f);
        pen(M_PLAIN,STEEL*1.1f);railing(c+v3(-6.5f,16.33f,-7),c+v3(6.5f,16.33f,-7));railing(c+v3(6.5f,16.33f,-7),c+v3(6.5f,16.33f,7));railing(c+v3(6.5f,16.33f,7),c+v3(-6.5f,16.33f,7));
        pen(M_TANK,STEEL2,.3f,.2f);penPar=3;
        for(int i=0;i<5;i++){float x=-5.5f+i*.9f;pipe_run({c+v3(x,0,-7.35f),c+v3(x,6+i*1.1f,-7.35f),c+v3(6.3f,6+i*1.1f,-7.35f)},.16f,3);}
        for(int i=0;i<4;i++){pipe(c+v3(6.8f,1+i*.5f,-6.5f),c+v3(6.8f,1+i*.5f,6.8f),.15f,3);}
        pen(M_PLAIN,STEEL*1.2f);cable_tray(c+v3(6.72f,7.2f,-7),c+v3(6.72f,7.2f,7),.36f,5);
        greeble(c+v3(6.5f,3.2f,0),X,6.3f,1.6f,22,R);greeble(c+v3(0,4,-7),v3(0,0,-1),6,3.5f,20,R);
        greeble(c+v3(5,18.2f,0),X,5,1.6f,12,R);
        screen(c+v3(3.8f,2.6f,-7.0f),v3(0,0,-1),.9f,.6f,CYAN);screen(c+v3(6.5f,2.4f,4),X,.8f,.5f,CYAN);
        stack(c+v3(-3,20,-2),.7f,9,.12f);stack(c+v3(-2.5f,20,3),.5f,6,.1f);
        worker(c+v3(7.6f,4.6f,2),-HPI,P_RAIL,0);worker(c+v3(2,16.33f,6.3f),0,P_STAND,1);
        for(float z=1.5f;z<13;z+=2.75f)wash(v3(6.5f,15.7f,z),X);for(float x=-5;x<6;x+=2.5f)wash(v3(x,15.7f,0),v3(0,0,-1));
    }
    for(float z=91.5f;z<99;z+=2.4f)wash(v3(4.5f,9.7f,z),X);
    for(float z=64;z<73;z+=3)wash(v3(6.3f,7.0f,z),X);
    for(float z=36.5f;z<44;z+=2.4f)wash(v3(6.2f,10.8f,z),X);
    // ================= grep : glowing sieve drum, rejects go down a chute
    {
        float z=40;
        pen(M_PANEL,STEEL2,.12f,.35f);penPar=1.4f;
        for(float dz:{-3.9f,3.9f})for(int sx=-1;sx<=1;sx+=2)box(v3(sx*4.9f,5.6f,z+dz),v3(.8f,5.6f,.7f));
        box(v3(0,12.4f,z),v3(6.2f,1.3f,4.8f));pen(M_PANEL,STEEL,.1f);penPar=2;box(v3(0,11.0f,z),v3(6.5f,.15f,5.1f));
        V3 dc=v3(0,BY+3.5f,z);
        pen(M_PERF,STEEL2*1.3f,.3f,.2f);tube(dc-v3(0,0,3.2f),dc+v3(0,0,3.2f),3.4f,1,.5f,.5f,.16f,.2f);
        glow(mix(ACC,BRIGHT,.5f)*.55f);tube(dc-v3(0,0,3.1f),dc+v3(0,0,3.1f),2.9f);pen(M_PLAIN,STEEL);for(int i=0;i<3;i++){float a=i*2.1f+.5f;cyl(dc-v3(cosf(a)*3.4f,sinf(a)*3.4f,3.25f),dc+v3(cosf(a)*3.4f,sinf(a)*3.4f,-3.25f),.09f);}
        pen(M_PANEL,PALE*.9f,.3f,.2f);penPar=.7f;for(float dz:{-3.4f,3.15f})tube(dc+v3(0,0,dz),dc+v3(0,0,dz+.25f),3.5f);
        pen(M_PLAIN,PALE*.8f,.3f);for(float dz:{-3.4f,-3.15f,3.15f,3.4f})ring(dc+v3(0,0,dz),Z,3.5f,.05f,40);
        lamp(v3(0,BY+3.3f,z-6.5f),ACC*220,v3(0,0,-1),-2,-2,0,1);lamp(v3(7.5f,BY+3,z),mix(ACC,BRIGHT,.5f)*320,v3(1,0,0),-2,-2,0,1);lamp(v3(-7.5f,BY+3,z),ACC*200,v3(1,0,0),-2,-2,0,1);
        sign(v3(6.35f,12.5f,z),3.6f,1.05f,"grep",-HPI,BRIGHT,4.5f);
        screen(v3(5.7f,2.4f,z-3.9f),X,.6f,.5f,CYAN);hazard(v3(5.7f,.4f,z-3.9f),X,.7f,.25f,.2f);hazard(v3(5.7f,.4f,z+3.9f),X,.7f,.25f,.2f);
        pen(M_PLAIN,DARK*1.3f);ladder(v3(5.7f,0,z+3.9f),13.7f,Z,X,true);pen(M_PLAIN,STEEL*1.1f);railing(v3(-6.2f,13.7f,z-4.8f),v3(6.2f,13.7f,z-4.8f));railing(v3(6.2f,13.7f,z-4.8f),v3(6.2f,13.7f,z+4.8f));
        stack(v3(-4.5f,13.7f,z+1),.55f,7,.04f);greeble(v3(6.2f,12.4f,z),X,4.5f,1.f,6,R);
        // reject chute to a cross belt that runs to the pit
        pen(M_PANEL,STEEL*1.1f,.2f);penPar=1;beam(v3(3.4f,BY+2.0f,z+4.2f),v3(9,2.4f,z+7),.08f,1.f);
        V3 a=v3(9,2.2f,z+8),b=v3(PITC.x-PITR+2.5f,2.2f,PITC.z-2);belt(a,b,1.8f,1,.5f);
        for(int i=0;i<6;i++){V3 p=mix(a,b,(i+.3f)/6.f);crate(v3(p.x,2.2f,p.z),v3(1.4f,.95f,1.1f),R.f()*3,.18f,DFG);}
        V3 dir=norm(b-a);
        for(int i=0;i<4;i++){float f=(i+.6f)/4.f;V3 p=b+dir*(1.f+4.2f*f)+v3(0,.5f-f*f*4.5f,0);crate_tumble(p,v3(1.4f,.95f,1.1f),v3(dir.z,.2f,-dir.x),.5f+1.9f*f,.18f,DFG,false);}
    }
    // ================= /dev/null : the pit
    {
        V3 c=PITC;pit(c,PITR,120,3.3f,3.9f,8);
        pen(M_PLAIN,DARK*1.2f,.15f);V3 sc=c+v3(-4,0,PITR+3.5f);V3 tc=norm(v3(cam.pos.x-sc.x,0,cam.pos.z-sc.z));float yaw=atan2f(tc.z,tc.x)+HPI;V3 r={cosf(yaw),0,sinf(yaw)};
        column(sc-r*5,8.6f,.14f,yaw);column(sc+r*5,8.6f,.14f,yaw);
        sign(sc+v3(0,7.3f,0),5.6f,1.1f,"/dev/null",yaw,ACC,6);
        plume(c+v3(0,-2,0),PITR*.6f,60,.13f);
        worker(c+v3(-PITR-2.3f,0,-7),2.2f,P_STAND,0);worker(c+v3(5,0,-PITR-2.3f),.2f,P_RAIL,1);worker(c+v3(6.2f,0,-PITR-2.7f),-.6f,P_TABLET,2);worker(c+v3(PITR+2.5f,0,3),HPI,P_POINT,3);
        robot(c+v3(PITR+3.5f,0,-4),2.5f,0);robot(c+v3(-2,0,-PITR-4),-.4f,1);
    }
    // ================= sort : open tower of shelves, small on top
    {
        float z=68;float hw=5,hd=5.5f;int lev=8;float lh=3.6f;float base_=BY+4.5f;
        pen(M_PANEL,STEEL2,.12f,.35f);penPar=1.4f;
        for(int sx=-1;sx<=1;sx+=2)box(v3(sx*5.4f,3.6f,z),v3(.9f,3.6f,hd+.3f));box(v3(0,7.45f,z),v3(6.3f,.45f,hd+.3f));
        greeble(v3(6.3f,3.6f,z),X,5,2.6f,14,R);hazard(v3(6.3f,.4f,z),X,5.6f,.3f,.3f);
        pen(M_PLAIN,STEEL*.9f,.2f,.3f);
        for(int sx=-1;sx<=1;sx+=2)for(int sz=-1;sz<=1;sz+=2){cyl(v3(sx*hw,7.9f,z+sz*hd),v3(sx*hw,base_+lev*lh,z+sz*hd),.16f);}
        for(int sx=-1;sx<=1;sx+=2)for(float dz:{-1.8f,1.8f})cyl(v3(sx*hw,7.9f,z+dz),v3(sx*hw,base_+lev*lh,z+dz),.08f);
        for(int l=0;l<=lev;l++){float y=base_+l*lh-.2f;pen(M_GRATE,STEEL*1.1f,.15f);box(v3(0,y,z),v3(hw+.1f,.07f,hd+.1f));
            pen(M_PLAIN,STEEL*.9f);if(l<lev){for(int sz=-1;sz<=1;sz+=2){cyl(v3(-hw,y,z+sz*hd),v3(hw,y+lh,z+sz*hd),.045f);cyl(v3(hw,y,z+sz*hd),v3(-hw,y+lh,z+sz*hd),.045f);}
                cyl(v3(hw,y,z-hd),v3(hw,y+lh,z+hd),.04f);}
            if(l<lev){
                float s=1.25f-.11f*l;int nx=int(9.2f/(1.5f*s+.25f)),nz=int(10.2f/(1.2f*s+.25f));
                for(int i=0;i<nx;i++)for(int k=0;k<nz;k++){if(h3(i,k,l)<.14f)continue;float x=-4.6f+(i+.5f)*9.2f/nx,zz=z-5.1f+(k+.5f)*10.2f/nz;
                    pen(M_CRATE,DFG*.5f,.1f);penEmis=mix(ACC,BRIGHT,h3(i,k,l+9)*.8f)*(1.1f+.5f*l/lev);box(v3(x,y+.07f+.5f*s,zz),v3(.75f*s,.5f*s,.6f*s));}
                lamp(v3(0,y+2.2f,z-hd-1.5f),mix(ACC,BRIGHT,.4f)*110,v3(0,0,-1),-2,-2,0,2);lamp(v3(hw+1.5f,y+2.2f,z),mix(ACC,BRIGHT,.4f)*110,v3(1,0,0),-2,-2,0,2);
            }
        }
        // the stacker crane on the near face
        pen(M_PLAIN,STEEL,.2f);column(v3(hw+1.3f,0,z+2),base_+lev*lh,.12f);column(v3(hw+1.3f,0,z+4),base_+lev*lh,.12f);
        pen(M_PANEL,PALE*.8f,.2f);penPar=1;box(v3(hw+1.3f,base_+3.5f*lh,z+3),v3(.9f,1.1f,1.1f));pen(M_HAZ,PAINT);penPar=.15f;box(v3(hw+2.21f,base_+3.5f*lh-.9f,z+3),v3(.01f,.15f,1.1f));
        beacon(v3(hw+1.3f,base_+3.5f*lh+1.1f,z+3),ACC,6,.1f);
        sign(v3(hw+.3f,base_+lev*lh+1.8f,z),3.9f,1.25f,"sort",-HPI,BRIGHT,4.5f);
        pen(M_PLAIN,STEEL*1.1f);railing(v3(-hw,base_+lev*lh-.1f,z-hd),v3(hw,base_+lev*lh-.1f,z-hd));railing(v3(hw,base_+lev*lh-.1f,z-hd),v3(hw,base_+lev*lh-.1f,z+hd));
        glow(CYAN*16);sph(v3(hw,base_+lev*lh+.4f,z+hd),.15f);sph(v3(-hw,base_+lev*lh+.4f,z+hd),.15f);
        worker(v3(2,base_+lev*lh-.13f,z-4),PI,P_RAIL,2);
    }
    // ================= tee : one copy goes on, one climbs to the file tanks
    {
        float z=95;
        pen(M_PANEL,STEEL2,.12f,.35f);penPar=1.4f;box(v3(0,5,z),v3(4.5f,5,5));box(v3(-3,11.3f,z),v3(3.5f,1.3f,3.5f));
        pen(M_WINDOWS,BROWN*.35f,.05f);penPar=.95f;penEmis={2.4f,0,0};box(v3(4.6f,3.4f,z),v3(.2f,1.7f,4.6f));
        sign(v3(4.75f,7.8f,z),2.8f,1.1f,"tee",-HPI,BRIGHT,4.5f);
        lamp(v3(0,BY+1.4f,z+6.5f),ACC*200,v3(0,0,1),-2,-2,0,1);
        V3 a=v3(-4.5f,9.5f,z),b=v3(-42,21,z+22);belt(a,b,1.8f,1,.9f);
        for(int i=0;i<9;i++){V3 p=mix(a,b,(i+.5f)/9.f);V3 dd=norm(b-a);pen(M_CRATE,DFG*.5f);penEmis=mix(ACC,BRIGHT,R.f()*.6f)*1.5f;beam(p+v3(0,.5f,0)-dd*.7f,p+v3(0,.5f,0)+dd*.7f,.45f,.55f);}
        for(int i=0;i<4;i++){V3 t=v3(-46-i*9.5f,0,z+24+(i%2)*9);tank(t,4.2f,20+3*(i%3),1,X);}
        sign(v3(-41.6f,13,z+24),3.6f,1.f,"out.log",-HPI,CYAN,5);
        stack(v3(2,10,z+2),.6f,8,.04f);greeble(v3(4.5f,7,z),X,4.5f,2.f,8,R);
    }
    // ================= cron : the clock tower
    {
        V3 c={-98,0,196};float h=80;V3 tocam=norm(v3(cam.pos.x-c.x,0,cam.pos.z-c.z));float yw=atan2f(tocam.z,tocam.x)+HPI;
        pen(M_STONE,mix(BROWN,BG,.35f)*.55f,.05f);penPar=3;boxY(c+v3(0,h*.5f,0),v3(7,h*.5f,7),yw);
        pen(M_PANEL,STEEL,.1f);penPar=2;boxY(c+v3(0,h+1,0),v3(8.2f,1,8.2f),yw);boxY(c+v3(0,h*.66f,0),v3(7.5f,.5f,7.5f),yw);boxY(c+v3(0,5,0),v3(9.5f,5,9.5f),yw);
        pen(M_PLAIN,DARK*1.3f);cyl(c+v3(0,h+2,0),c+v3(0,h+20,0),.3f);glow(BRIGHT*40);sph(c+v3(0,h+20.3f,0),.4f);
        V3 dc=c+v3(0,h-11,0)+tocam*7.05f;pen(M_CLOCK,BG);CLOCK_HOUR=3;CLOCK_MIN=45;CLOCK_GLOW=4.2f;int id=cyl(dc,dc+tocam*.6f,9.2f);
        {Prim&p=prims[id];p.Wv={0,1,0};p.Vv=norm(cross(p.Wv,p.U));}
        lamp(dc+tocam*6,mix(CYAN,BRIGHT,.5f)*30,tocam,-2,-2,0,4);
        sign(c+v3(0,h-25.5f,0)+tocam*7.2f,4.6f,1.5f,"cron",yw,BRIGHT,8);
        glow(ACC*5);for(int i=0;i<7;i++){penEmis=ACC*(h1(i*7)<.6f?5.f:.3f);V3 p=c+v3(0,13+i*5.6f,0)+tocam*7.05f;boxY(p,v3(.5f,1.3f,.05f),yw);}
    }
    // ================= gantries over the main line, with hanging lamps
    for(float z:{25.f,54.f,82.f,110.f,150.f,200.f,260.f,330.f})gantry(v3(-20,0,z),v3(z<80?13.f:22.f,0,z),17,4);

    // ================= floodlight masts
    {
        V3 m1={-66,0,66};pen(M_PLAIN,DARK*1.2f,.2f);mast(m1,46,3.2f);V3 aim=norm(v3(14,0,58)-(m1+v3(0,47,0)));floodbank(m1+v3(0,47,0),aim,1.1f);
        lamp(m1+v3(0,47.5f,0)+aim*1.2f,mix(CYAN,BRIGHT,.7f)*26000.f,aim,cosf(.42f),cosf(.2f),1,1.5f);
        V3 m2={64,0,170};pen(M_PLAIN,DARK*1.2f,.2f);mast(m2,52,3.f);V3 aim2=norm(v3(PITC.x-8,0,PITC.z+10)-(m2+v3(0,53,0)));floodbank(m2+v3(0,53,0),aim2,1.f);
        lamp(m2+v3(0,53.5f,0)+aim2*1.2f,mix(ACC,BRIGHT,.6f)*4500.f,aim2,cosf(.5f),cosf(.22f),1,1.5f);
        lamp(v3(150,80,-90),mix(ACC,CYAN,.5f)*10000.f,norm(v3(0,0,40)-v3(150,80,-90)),cosf(.6f),cosf(.3f),1,6.f);
    }
    // ================= near yard
    {
        for(V3 o:{v3(14,0,6),v3(26,0,-2),v3(40,0,8),v3(16,0,24),v3(44,0,26),v3(52,0,44),v3(12,0,74),v3(34,0,84)}){float yaw=(R.f()-.5f)*.5f;int nx=2+int(R.f()*3),nz=2+int(R.f()*2);V3 ax={cosf(yaw),0,sinf(yaw)},az={-sinf(yaw),0,cosf(yaw)};
            for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){int n=int(R.f()*3.6f);V3 q=o+ax*(i*1.9f)+az*(j*1.6f);if(n){pen(M_PLAIN,STEEL);boxY(q+v3(0,.1f,0),v3(.9f,.1f,.75f),yaw);}
                for(int k=0;k<n;k++){crate(q+v3(0,.2f+k*1.02f,0),v3(1.5f,1.f,1.2f),yaw+(R.f()-.5f)*.06f,(R.f()<.12f?1.0f:.09f),mix(DFG,ACC,R.f()),false);}}}
        for(int i=0;i<24;i++){float x=10+R.f()*30,z=-10+R.f()*40;pen(M_TANK,mix(BROWN,DFG,R.f()*.5f)*.4f,.3f,.2f);penPar=.45f;cyl(v3(x,0,z),v3(x,1.1f,z),.38f);}
        for(V3 q:{v3(16,0,2),v3(17,0,30),v3(30,0,18),v3(48,0,34),v3(22,0,78),v3(40,0,86),v3(56,0,62),v3(58,0,10)})pole_lamp(q,9,v3(-2,.3f,.3f),mix(ACC,BRIGHT,.4f),190);
        pen(M_TANK,STEEL2,.3f,.2f);penPar=3;for(int i=0;i<3;i++)pipe(v3(8.5f+i*.5f,.4f+.02f*i,-60),v3(8.5f+i*.5f,.4f,36),.2f,5);
        cart(v3(22,0,14),2.3f,1,R);cart(v3(30,0,40),-.4f,0,R);cart(v3(14,0,84),1.9f,1,R);
        worker(v3(19,0,10),1,P_TABLET,0);worker(v3(19.9f,0,10.7f),2.6f,P_STAND,1);worker(v3(8,0,31),-HPI,P_WALK,2);worker(v3(27,0,26),2.5f,P_WALK,3);worker(v3(33,0,38),1,P_POINT,4);
        worker(v3(4.2f,BY-.3f,52),HPI,P_RAIL,5);worker(v3(4.3f,BY-.3f,82),0,P_WALK,6);worker(v3(4.1f,BY-.3f,27),PI,P_WALK,7);worker(v3(4.1f,BY-.3f,120),0,P_WALK,8);
        robot(v3(12,0,44),.6f,0);robot(v3(24,0,60),-1.2f,1);
    }
    // ================= the watcher's deck in the foreground
    {
        V3 fh=norm(v3(cam.fwd.x,0,cam.fwd.z)),rt=cam.right;float y=cam.pos.y-5.6f;
        V3 c=cam.pos+fh*10.5f+rt*9.6f;c.y=y-1.2f;float yaw=atan2f(rt.z,rt.x);
        pen(M_GRATE,STEEL*1.2f,.15f);boxY(c,v3(3.6f,.03f,2.2f),yaw);
        pen(M_PLAIN,STEEL*1.1f,.2f);V3 a=c-rt*3.6f+fh*2.2f,b=c+rt*3.6f+fh*2.2f;railing(a+v3(0,.03f,0),b+v3(0,.03f,0),1.15f);railing(a+v3(0,.03f,0),a-fh*4.4f+v3(0,.03f,0),1.15f);
        pen(M_PANEL,STEEL,.2f);penPar=1;beam(a-v3(0,.22f,0),b-v3(0,.22f,0),.2f,.06f);beam(a-v3(0,.22f,0),a-fh*4.4f-v3(0,.22f,0),.2f,.06f);
        pen(M_HAZ,PAINT);penPar=.1f;beam(a-v3(0,.22f,0)+fh*.065f,b-v3(0,.22f,0)+fh*.065f,.1f,.004f);
        for(float t=-3.f;t<3.4f;t+=1.2f){pen(M_PLAIN,STEEL);beam(c+rt*t-fh*2.2f-v3(0,.1f,0),c+rt*t+fh*2.2f-v3(0,.1f,0),.06f,.03f);}
        for(float t:{-3.f,3.f}){V3 p=c+rt*t+fh*1.8f;pen(M_PLAIN,STEEL);column(v3(p.x,0,p.z),p.y-.3f,.14f,yaw);}
        // a control post with a small screen, and a cable tray along the rail
        V3 cp=c-rt*.2f+fh*1.95f;pen(M_PANEL,STEEL2,.2f);penPar=9;boxY(cp+v3(0,.55f,0),v3(.2f,.55f,.12f),yaw);
        screen(cp+v3(0,1.25f,0)-fh*.0f,-fh,.3f,.2f,CYAN,.4f);pen(M_PLAIN,DARK*1.3f);cyl(cp+v3(0,1.05f,0),cp+v3(0,1.2f,0),.03f);
        beacon(a+v3(0,1.2f,0),ACC,1.5f,.12f);
        V3 wp=c-rt*1.7f+fh*1.72f;worker(wp+v3(0,.03f,0),atan2f(-fh.x,fh.z),P_RAIL,0,.5f);
        lamp(c+v3(0,2.3f,0)-fh*3,ACC*22,v3(0,-1,0),-2,-2,0,.3f);
    }
    // ================= the wider plant out into the haze
    backdrop(R,-640,300,-240,620,[](float x,float cz){return !((x>-34&&x<95&&cz>-60&&cz<150)||(x>-95&&x<-30&&cz>90&&cz<150)||(x>-20&&x<30)||(x>-115&&x<-80&&cz>175&&cz<220)||(x>-80&&x<-50&&cz>50&&cz<84)||(x>40&&x<110&&cz<60)||(x>50&&x<80&&cz>155&&cz<185));});
    for(int i=0;i<12;i++){float x=-760+R.f()*500,z=-200+R.f()*800;float r=16+R.f()*10;pen(M_TANK,BROWN*.3f,.05f);penPar=8;cyl(v3(x,0,z),v3(x,48+R.f()*30,z),r);}
    for(float x:{-70.f,-140.f,-230.f}){pen(M_PLAIN,DARK*1.2f);truss(v3(x,22,-200),v3(x,22,560),1.8f,.1f);for(float z=-200;z<560;z+=40){cyl(v3(x,0,z),v3(x,22,z),.2f);}
        pen(M_TANK,STEEL2*.9f,.3f,.2f);penPar=4;pipe(v3(x+.5f,22.4f,-200),v3(x+.5f,22.4f,560),.3f,8);pipe(v3(x-.5f,22.4f,-200),v3(x-.5f,22.4f,560),.22f,8);}
    plume(v3(-12,0,30),3,24,.07f);plume(v3(14,0,66),2.5f,20,.06f);plume(v3(30,0,12),2.2f,18,.05f);plume(v3(-8,0,80),3,24,.07f);plume(v3(8,0,24),2,14,.05f);
    for(V3 q:{v3(-351,0,150),v3(-300,0,330),v3(-150,0,380),v3(-430,0,20),v3(-240,0,-60),v3(-40,0,470)})cooling_tower(q,30+R.f()*8,95+R.f()*20);
}
