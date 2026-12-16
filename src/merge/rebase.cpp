// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// rebase: the first stretch of the feat line, with its little train still on
// it, hangs under a gantry crane. It has been cut from the old points and is
// being carried along the main line to new points further on.
#include "rail.h"

static const V3 CRANE=mix(YELLOW,ORANGE,.35f)*.62f;
static void leg_pt(float sx,float cz,float dz,float y,float yg,V3&o){float t=(y-1)/(yg-1);o=v3(sx,y,cz+dz*(1-.72f*t));}
static void crane(float cz,float xL,float xR,float yg,float xh,float ys){
    const float gh=1.9f;
    for(float sx:{xL,xR}){
        pen(M_PANEL,CRANE,.2f,.3f);penPar=1.6f;beam(v3(sx,1.0f,cz-6.6f),v3(sx,1.0f,cz+6.6f),.36f,.3f);
        for(float dz:{-5.6f,5.6f}){V3 a,b;leg_pt(sx,cz,dz,1,yg,a);leg_pt(sx,cz,dz,yg+.2f,yg,b);penSeed+=5;pen(M_PANEL,CRANE,.2f,.3f);penPar=1.4f;beam(a,b,.3f,.27f);
            V3 h0,h1;leg_pt(sx,cz,dz,1.5f,yg,h0);leg_pt(sx,cz,dz,2.7f,yg,h1);pen(M_HAZ,PAINT);penPar=.16f;beam(h0,h1,.31f,.28f);
            pen(M_PLAIN,DARK*1.4f,.15f,.4f);box(v3(sx,.42f,cz+dz),v3(.36f,.24f,1.15f));pen(M_PLAIN,PALE*.75f,.35f,.2f);for(float e:{-.6f,.6f}){cyl(v3(sx-.14f,.47f,cz+dz+e),v3(sx+.14f,.47f,cz+dz+e),.3f);cyl(v3(sx-.2f,.47f,cz+dz+e),v3(sx+.2f,.47f,cz+dz+e),.1f);}
            glowball(v3(sx,.95f,cz+dz+(dz>0?1.3f:-1.3f)),ORANGE,.06f,30,5);}
        for(float y:{5.f,9.f}){V3 a,b;leg_pt(sx,cz,-5.6f,y,yg,a);leg_pt(sx,cz,5.6f,y,yg,b);pen(M_PANEL,CRANE*.95f,.2f,.3f);penPar=1.2f;beam(a,b,.13f,.13f);}
        {V3 a,b,c,d,e,f;leg_pt(sx,cz,-5.6f,1.3f,yg,a);leg_pt(sx,cz,5.6f,5,yg,b);leg_pt(sx,cz,5.6f,1.3f,yg,c);leg_pt(sx,cz,-5.6f,5,yg,d);pen(M_PLAIN,CRANE*.9f,.2f,.3f);cyl(a,b,.05f);cyl(c,d,.05f);
            leg_pt(sx,cz,-5.6f,9,yg,e);leg_pt(sx,cz,5.6f,9,yg,f);cyl(d,f,.05f);cyl(b,e,.05f);}
        beacon(v3(sx,yg+gh+.1f,cz-1.4f),ORANGE,6,.2f);
        for(float dz:{-5.6f,5.6f}){V3 q;leg_pt(sx,cz,dz,6.2f,yg,q);wall_lamp(q+v3(sx<0?-.31f:.31f,0,0),v3(sx<0?-1.f:1.f,0,0),WARM,26);V3 q2;leg_pt(sx,cz,dz,3.4f,yg,q2);plate(q2+v3(sx<0?-.305f:.305f,0,0),v3(sx<0?-1.f:1.f,0,0),dz<0?"rb 1":"10 t",.2f,.09f);}
    }
    // twin girders, ties, walkway
    for(float dz:{-1.45f,1.45f}){penSeed+=7;pen(M_PANEL,CRANE,.2f,.3f);penPar=2.2f;beam(v3(xL-1.6f,yg+gh*.5f,cz+dz),v3(xR+1.6f,yg+gh*.5f,cz+dz),gh*.5f,.28f);
        pen(M_PLAIN,CRANE*.85f,.2f,.3f);beam(v3(xL-1.7f,yg+gh+.04f,cz+dz),v3(xR+1.7f,yg+gh+.04f,cz+dz),.04f,.36f);beam(v3(xL-1.7f,yg-.04f,cz+dz),v3(xR+1.7f,yg-.04f,cz+dz),.04f,.36f);
        for(float x=xL-1;x<xR+1.5f;x+=1.5f)box(v3(x,yg+gh*.5f,cz+dz+(dz<0?-.29f:.29f)),v3(.03f,gh*.5f-.05f,.02f));}
    pen(M_PLAIN,CRANE*.9f,.2f,.3f);for(float x=xL-1;x<xR+1.5f;x+=3)box(v3(x,yg+.25f,cz),v3(.12f,.2f,1.2f));
    for(float x:{xL-1.75f,xR+1.75f}){pen(M_HAZ,PAINT);penPar=.2f;box(v3(x,yg+gh*.5f,cz),v3(.06f,gh*.5f,1.75f));}
    pen(M_GRATE,STEEL*1.2f,.1f);box(v3((xL+xR)*.5f,yg+gh+.1f,cz-2.2f),v3((xR-xL)*.5f+1.4f,.02f,.4f));pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(xL-1.4f,yg+gh+.12f,cz-2.58f),v3(xR+1.4f,yg+gh+.12f,cz-2.58f),1.f,false);
    // trolley with its drum, ropes, hook blocks
    pen(M_PANEL,STEEL2*1.1f,.2f,.3f);penPar=.9f;box(v3(xh,yg+gh+.6f,cz),v3(1.7f,.45f,1.85f));pen(M_PLAIN,PALE*.8f,.3f,.2f);cyl(v3(xh-1.1f,yg+gh+1.35f,cz),v3(xh+1.1f,yg+gh+1.35f,cz),.42f);
    motor(v3(xh+.2f,yg+gh+1.3f,cz+1.2f),X,.25f,.8f);beacon(v3(xh-1.4f,yg+gh+1.05f,cz-1.5f),ORANGE,8,.3f);
    pen(M_PLAIN,INK*4,.2f,.3f);for(float dz:{-7.f,7.f})for(float dx:{-.35f,.35f}){V3 a=v3(xh+dx,yg+gh+.2f,cz+dz*.12f),b=v3(xh+dx,ys+.75f,cz+dz);cyl(a,b,wire_r(b,.02f));}
    for(float dz:{-7.f,7.f}){pen(M_PANEL,CRANE*.9f,.2f,.3f);penPar=.6f;box(v3(xh,ys+.55f,cz+dz),v3(.5f,.25f,.3f));pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(xh-.52f,ys+.6f,cz+dz),v3(xh+.52f,ys+.6f,cz+dz),.2f);}
    // floodlights under the girders
    for(float x=xL+2;x<xR-1;x+=3.6f)for(float dz:{-1.9f,1.9f}){pen(M_PLAIN,DARK*1.3f,.2f);box(v3(x,yg-.2f,cz+dz),v3(.25f,.12f,.2f));pen(M_GLOW,BG);penEmis=mix(BYEL,FG,.45f)*40;box(v3(x,yg-.33f,cz+dz),v3(.2f,.012f,.15f));}
    // the driver's cab under the girder
    {V3 c=v3(xL+2.6f,yg-1.45f,cz-.2f);pen(M_PANEL,CRANE,.2f,.3f);penPar=.8f;box(c+v3(0,-1.02f,0),v3(1.0f,.2f,1.1f));box(c+v3(0,1.2f,0),v3(1.05f,.12f,1.15f));pen(M_PLAIN,INK*2,.05f);box(c+v3(0,.1f,0),v3(.92f,.95f,1.02f));
        for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2){pen(M_PLAIN,CRANE*.9f,.2f,.3f);box(c+v3(a*.96f,.1f,b*1.06f),v3(.05f,1.0f,.05f));}
        for(int k=-1;k<=1;k+=2){penSeed=k+3;pen(M_WIN,BG,.3f,0);penPar=.8f;box(c+v3(k*.97f,.15f,0),v3(.006f,.8f,.98f));box(c+v3(0,.15f,k*1.07f),v3(.88f,.8f,.006f));}
        lamp(c+v3(0,.6f,0),WARM*14,v3(0,-1,0),-2,-2,0,.3f);}
}
static void build_scene(){
    rail_init();
    set_camera(v3(-27.5f,1.45f,23),v3(-5.2f,6.9f,50),47);
    DUSK=.62f;GLOW_DIR=norm(v3(.12f,0,1));CITY_GLOW=.6f;CLOUDS=.9f;
    FOG_S=.0034f;FOG_H=16;FOG_AMB=mix(LBG,BLUE,.3f)*.10f;AMB_SKY=mix(LBG,BLUE,.45f)*.36f;AMB_GND=mix(BG,BLUE,.15f)*.05f;
    EXPOSURE=1.4f;BLOOM=.75f;VOL_NEAR=2;VOL_FAR=320;VOL_STEPS=10;MIST_S=.0055f;MIST_H=7;HAS_STEAM=true;WET=.6f;PUDDLES=.565f;FOG_G=.3f;
    Rng R{808};const float B=-7,G=5.4f;V3 cMain=BBLU,cFeat=mix(MAGENTA,BRIGHT_MAGENTA,.3f)*1.25f,cNew=BGRN;
    const float cz=52,yp=5.3f;
    tracks.push_back({0,{},-600,3000,cMain,0,0});                         // 0 main
    tracks.push_back({0,{{-22,30,B}},-22,30,cFeat,0,0});                   // 1 the old points and the stub that is left
    tracks.push_back({B,{},30,150,MUTED,0,0});                           // 2 the empty bed (no rails)
    tracks.push_back({0,{{84,30,B}},84,116,cNew,0,0});                    // 3 the new points, already laid
    tracks.push_back({B+60,{},116,150,cNew,0,0});                         // 4 (unused)
    tracks.push_back({G,{},-600,3000,ORANGE,0,0});                        // 5 second main
    tracks.push_back({-23.2f,{},-600,400,BYEL,0,0});                      // 6 a siding in front
    lay_track(tracks[0],-10,130);lay_track(tracks[1],-22,30);lay_track(tracks[3],84,116);lay_track(tracks[5],-10,100);lay_track(tracks[6],0,90);commit_lamps(tracks[6],-100,300,9,1.7f,4);
    commit_lamps(tracks[0],-200,1500,11,1.7f,3);commit_lamps(tracks[5],-200,1500,17,1.7f,9);
    commit_lamps(tracks[1],-22,30,7,-1.75f,1);for(float z=86;z<150;z+=6){float x=z<116?track_x(tracks[3],z):B;commit_lamp(v3(x-1.75f,0,z),cNew,11);}
    point_machine(v3(0,0,-21),-1);point_machine(v3(0,0,85),-1);switch_lantern(v3(-2.2f,0,82),cNew,10);
    // the cut end: stop board and red lamp; the two name boards
    buffer_stop(v3(B,0,30.5f));
    sign(v3(B-1.2f,2.9f,32.2f),1.45f,.36f,"old base",1.1f,mix(cFeat,FG,.2f),3.4f,-2.5f);
    sign(v3(B-3.4f,4.6f,104),3.4f,.85f,"new base",.35f,mix(cNew,FG,.2f),5,-3.7f);
    // ---------- the crane and its load
    for(float x:{-14.5f,4.4f+G}){rail_piece(v3(x,-.1f,-30),v3(x,-.1f,190),0);pen(M_STONE,mix(MUTED,FG,.2f)*.45f,.05f);penPar=2.4f;box(v3(x,.03f,80),v3(.55f,.03f,110));}
    crane(cz,-14.5f,4.4f+G,13.4f,B,10.3f);
    sign(v3(-3.2f,13.4f+.95f,cz-1.8f),3.3f,.62f,"rebase",0,BYEL,5.5f);
    // spreader beam and slings
    {pen(M_PANEL,CRANE,.2f,.3f);penPar=1.5f;ibeam(v3(B,10.3f,cz-12.5f),v3(B,10.3f,cz+12.5f),.3f,.24f);for(float e:{-12.4f,12.4f}){pen(M_HAZ,PAINT);penPar=.12f;box(v3(B,10.3f,cz+e),v3(.26f,.33f,.12f));}
        pen(M_PLAIN,PALE*.7f,.35f,.25f);for(float dz=-12;dz<=12.1f;dz+=6)for(int s=-1;s<=1;s+=2){V3 a=v3(B+s*.2f,10.0f,cz+dz),b=v3(B+s*1.34f,yp+.1f,cz+dz);cyl(a,b,wire_r(b,.022f));sph(b,.06f);}}
    // the section of line: rails, sleepers, its lamps, and the little train on it
    for(int s=-1;s<=1;s+=2)rail_piece(v3(B+s*GAUGE,yp,cz-14),v3(B+s*GAUGE,yp,cz+14),1);
    for(float z=cz-13.7f;z<cz+14;z+=.65f){penSeed=int(z*9);pen(M_PLAIN,mix(MUTED,FG,.2f)*.3f,.03f,.6f);box(v3(B,yp+.045f,z),v3(1.3f,.06f,.125f));}
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);for(float dz=-12;dz<=12.1f;dz+=6)box(v3(B,yp-.06f,cz+dz),v3(1.45f,.05f,.14f));
    for(float dz=-12;dz<=12.1f;dz+=4.8f)commit_lamp(v3(B-1.42f,yp-.02f,cz+dz+1.2f),cFeat,12);
    {Liv ls{mix(MAGENTA,BG,.35f)*.62f,FG*.6f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();shunter(ls,5);place(i0,l0,v3(B,yp+RT,cz-8.2f),PI);
        i0=prims.size();l0=lights.size();boxcar(mix(BROWN,BG,.3f)*.55f,6,"feat 1");place(i0,l0,v3(B,yp+RT,cz+3.6f),PI);}
    pen(M_PLAIN,PALE*.7f,.3f);for(float z:{cz-12.9f,cz-3.4f,cz-2.6f,cz+10.3f})for(int s=-1;s<=1;s+=2)cyl(v3(B+s*.9f,yp+RT+1.0f,z),v3(B+s*1.25f,yp+.1f,z+(z<cz-5?(z<cz-10?-.6f:.6f):(z<cz?-.6f:.6f))),.012f); // chains
    // flood lamps that make the shafts
    lamp(v3(B-3.4f,13.0f,cz-1.9f),mix(BYEL,FG,.45f)*3800,norm(v3(.05f,-1,-.12f)),cosf(.62f),cosf(.3f),1,.3f);
    lamp(v3(B+3.6f,13.0f,cz+1.9f),mix(BYEL,FG,.45f)*3400,norm(v3(-.05f,-1,.12f)),cosf(.62f),cosf(.3f),1,.3f);
    lamp(v3(-12,13.0f,cz-1.9f),mix(BYEL,FG,.45f)*420,v3(0,-1,0),cosf(.8f),cosf(.3f),0,.3f);lamp(v3(4,13.0f,cz-1.9f),mix(BYEL,FG,.45f)*420,v3(0,-1,0),cosf(.8f),cosf(.3f),0,.3f);
    // ---------- the gang: tag lines to the corners, lamps, a foreman with the plan
    {V3 cs[]={v3(B-1.4f,yp,cz-13.8f),v3(B-1.4f,yp,cz+13.8f)};V3 ws[]={v3(B-5.6f,0,cz-16.5f),v3(B-6.4f,0,cz+16.5f)};
        for(int i=0;i<2;i++){worker(ws[i],yaw_to(norm(v3(cs[i].x-ws[i].x,0,cs[i].z-ws[i].z))),P_POINT,i,1);pen(M_PLAIN,FG*.5f,.05f,.6f);V3 hnd=ws[i]+v3(0,1.45f,0)+norm(v3(cs[i].x-ws[i].x,0,cs[i].z-ws[i].z))*.45f;V3 prev=hnd;for(int k=1;k<=8;k++){float t=k/8.f;V3 q=mix(hnd,cs[i],t)-v3(0,.9f*4*t*(1-t)*.5f,0);cyl(prev,q,.012f);prev=q;}}
        worker(v3(-18.2f,0,36.5f),-1.0f,P_TABLET,2,1);worker(v3(-17.0f,0,37.8f),-.9f,P_STAND,0,1);worker(v3(-10.5f,0,62),.1f,P_WALK,1,1);
        glowball(v3(-16.7f,1.0f,38.0f),cNew,.05f,30,9);}
    pen(M_PLAIN,mix(MUTED,FG,.2f)*.3f,.03f,.6f);for(int i=0;i<10;i++)beam(v3(-20.6f,.07f+.13f*(i/4),45+i%4*.3f),v3(-18.0f,.07f+.13f*(i/4),44.9f+i%4*.3f),.06f,.125f);
    // two work lights on stands throw their beams up at the load
    for(V3 q:{v3(-17.5f,0,44.5f),v3(-16.5f,0,62)}){V3 aim=v3(B,yp+1.5f,q.z<50?cz-7:cz+7);pen(M_PLAIN,DARK*1.5f,.2f,.3f);for(int k=0;k<3;k++){float a=k*2.1f;cyl(q+v3(cosf(a)*.6f,0,sinf(a)*.6f),q+v3(0,1.2f,0),.022f);}cyl(q+v3(0,1.2f,0),q+v3(0,2.3f,0),.028f);
        V3 d=norm(aim-(q+v3(0,2.4f,0)));V3 r=norm(cross(d,UP));for(int k=-1;k<=1;k+=2){V3 c=q+v3(0,2.4f,0)+r*(k*.26f);pen(M_PLAIN,DARK*1.3f,.2f);boxF(c-d*.06f,v3(.22f,.16f,.06f),r,cross(d,r),d);pen(M_GLOW,BG);penEmis=mix(FG,BBLU,.2f)*45;boxF(c+d*.005f,v3(.19f,.13f,.006f),r,cross(d,r),d);}
        lamp(q+v3(0,2.4f,0)+d*.3f,mix(FG,BBLU,.25f)*2600,d,cosf(.42f),cosf(.2f),1,.2f);pen(M_PLAIN,INK*3,.1f);cyl(q+v3(.3f,.02f,.3f),q+v3(-3,.02f,-4),.02f);}
    // ---------- main line traffic: an express comes by under the crane; wagons on the second main
    {Liv lv{mix(LBG,BLUE,.4f)*.62f,mix(BYEL,ORANGE,.15f)*.75f,mix(MUTED,BG,.4f)*.5f};size_t i0=prims.size(),l0=lights.size();eloco(lv,1,1,true,"e 100");seat(i0,l0,tracks[0],126+LOCO_L*.5f,LOCO_L,-1);
        for(int i=0;i<7;i++){i0=prims.size();l0=lights.size();coach(lv,10+i,1,"main",cMain);seat(i0,l0,tracks[0],126+LOCO_L+.75f+COACH_L*.5f+i*(COACH_L+.75f),COACH_L,-1);}}
    for(float z=-36;z<1300;z+=(z<400?46.f:90.f)){if(fabsf(z+10-cz)<24)continue;cat_mast(v3(G+3.0f,0,z+10),-3.0f);}
    cat_wire(tracks[0],-26,1300,46);
    signal_post(v3(2.7f,0,20),4.6f,PI,3,2,BGRN,"s 31",10);signal_post(v3(-2.9f,0,128),4.6f,PI,3,0,BRED,"s 33",10);
    flood_mast(v3(34,0,120),27,v3(6,0,90),2600,.6f,.25f);
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f};int k=20;
        for(int side=-1;side<=1;side+=2)for(float z=side<0?120.f:10.f;z<1800;){float off=side<0?(30+R.f()*10):(26+R.f()*14);float d=6+R.f()*9;int rows=2+int(R.f()*4);
            for(int r=0;r<rows;r++){float w=4+R.f()*6,hh=2.6f+R.f()*R.f()*8;float x=side*(off+r*(15+R.f()*6)+R.f()*4);
                house(v3(x,0,z+d),v3(w,hh,d),.15f+R.f()*.4f,k++,bc[int(R.f()*3)]);if(R.f()<.15f)stack(v3(x+side*9,0,z+d),1.3f,26+R.f()*24,R.f()<.5f?.02f:0);
                if(R.f()<.3f)yard_lamp(v3(x-side*(w+2),0,z+d),6,v3(side*1.2f,.2f,0),110);}
            z+=2*d+3+R.f()*10;}}
}
