// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// sort: inside the sort tower, looking up the crane aisle. Racks on both
// sides hold the blocks by size, big at the bottom, small at the top; the
// stacker crane is putting one away.
#include "kit.h"

static const float AX=3.0f,RD=1.7f,BAY=3.2f,Z0=-19.2f,TOP=47.f;static const int NB=17;
static void build_scene(){
    kit_init();
    set_camera(v3(1.25f,1.5f,-12.5f),v3(-.7f,21,9),54);
    FOG_S=.0022f;FOG_H=400;FOG_AMB=LBG*.05f;AMB_SKY=LBG*.04f;AMB_GND=BG*.05f;DET_MAX=600;LIGHT_CUT=.07f;
    EXPOSURE=1.0f;BLOOM=1.0f;VOL_NEAR=1;VOL_FAR=70;VOL_STEPS=6;STARS=false;SKY_GLOW=.15f;TOP_CALM=.6f;
    Rng R{9};V3 X={1,0,0},Z={0,0,1};
    float z1=Z0+NB*BAY;
    // ---------- shell of the tower
    pen(M_PANEL,STEEL*.8f,.05f,.5f);penPar=2.4f;
    box(v3(AX+RD+.5f,TOP*.5f,(Z0+z1)*.5f),v3(.15f,TOP*.5f,(z1-Z0)*.5f+1));box(v3(-AX-RD-.5f,TOP*.5f,(Z0+z1)*.5f),v3(.15f,TOP*.5f,(z1-Z0)*.5f+1));
    box(v3(0,TOP*.5f,z1+.8f),v3(AX+RD+.6f,TOP*.5f,.15f));
    // far wall: a tall louvre with light behind it, and pipes
    for(float y=4;y<TOP-3;y+=5.2f){vent(v3(0,y,z1+.65f),v3(0,0,-1),1.9f,2.1f);glow(mix(ACC,BRIGHT,.3f)*.07f);wbox(v3(0,y,z1+.64f),v3(0,0,-1),1.75f,1.95f,.002f);}
    pen(M_TANK,STEEL2,.3f,.2f);penPar=3;for(float x:{-2.6f,-2.3f,2.4f})pipe(v3(x,0,z1+.45f),v3(x,TOP,z1+.45f),.11f,3);
    // roof: trusses, purlins, lit roof lights
    pen(M_PLAIN,STEEL*.9f,.2f);for(float z=Z0+1.6f;z<z1;z+=6.4f){truss(v3(-AX-RD-.4f,TOP-2.2f,z),v3(AX+RD+.4f,TOP-2.2f,z),1.6f,.06f);}
    pen(M_PANEL,STEEL*.6f,.05f);penPar=2;box(v3(0,TOP+.1f,(Z0+z1)*.5f),v3(AX+RD+.7f,.1f,(z1-Z0)*.5f+1));
    for(float z=Z0+4.8f;z<z1;z+=6.4f){glow(mix(ACC,BRIGHT,.5f)*5.f);box(v3(0,TOP-.03f,z),v3(1.5f,.02f,.9f));pen(M_PLAIN,DARK);for(float o:{-.5f,.5f})box(v3(o,TOP-.06f,z),v3(.02f,.03f,.9f));
        lamp(v3(0,TOP-1.2f,z),mix(ACC,BRIGHT,.6f)*260.f,v3(0,-1,0),cosf(.55f),cosf(.25f),1,.6f);}
    // ---------- racks
    std::vector<float> ly;std::vector<float> lf;{float y=.35f;for(int l=0;y<TOP-4.5f;l++){float f=fmaxf(.42f,1.32f-.062f*l);ly.push_back(y);lf.push_back(f);y+=1.0f*f+.85f;}}
    int NL=ly.size();char buf[8];
    for(int sd=-1;sd<=1;sd+=2){
        float xf=sd*AX,xb=sd*(AX+RD);V3 nf=v3(-sd,0,0); // nf = towards the aisle
        pen(M_PANEL,mix(BROWN,DFG,.3f)*.5f,.2f,.3f);
        for(int b=0;b<=NB;b++){float z=Z0+b*BAY;penPar=.5f;penSeed=b*7+sd;box(v3(xf+sd*.05f,TOP*.5f-1.5f,z),v3(.05f,TOP*.5f-1.5f,.04f));box(v3(xb-sd*.05f,TOP*.5f-1.5f,z),v3(.05f,TOP*.5f-1.5f,.04f));
            if(b%2==0){pen(M_PLAIN,STEEL,.2f);for(float y=0;y<TOP-6;y+=3.2f){cyl(v3(xf+sd*.08f,y,z),v3(xb-sd*.08f,y+1.6f,z),.02f);cyl(v3(xb-sd*.08f,y+1.6f,z),v3(xf+sd*.08f,y+3.2f,z),.02f);}pen(M_PANEL,mix(BROWN,DFG,.3f)*.5f,.2f,.3f);}}
        for(int l=0;l<NL;l++){float y=ly[l],f=lf[l];
            pen(M_PLAIN,PALE*1.1f,.25f,.25f);box(v3(xf+sd*.035f,y-.07f,(Z0+z1)*.5f),v3(.035f,.07f,(z1-Z0)*.5f));pen(M_PLAIN,PALE*.7f,.2f);box(v3(xb-sd*.035f,y-.07f,(Z0+z1)*.5f),v3(.035f,.07f,(z1-Z0)*.5f));
            pen(M_GRATE,STEEL*1.2f,.1f);box(v3((xf+xb)*.5f,y-.015f,(Z0+z1)*.5f),v3(RD*.5f-.05f,.015f,(z1-Z0)*.5f));
            // strip light under the beam above, a lamp every second bay
            if(l+1<NL){float yl=ly[l+1]-.17f;glow(mix(ACC,BRIGHT,.6f)*1.9f);cyl(v3(xf+sd*.1f,yl,Z0+.1f),v3(xf+sd*.1f,yl,z1-.1f),.016f);
                for(int b=(l&1);b<NB;b+=2)lamp(v3(xf+sd*.12f,yl-.08f,Z0+(b+.5f)*BAY),mix(ACC,BRIGHT,.5f)*(1.7f+2.2f*f),v3(0,-1,0),-2,-2,0,.3f);}
            for(int b=0;b<NB;b++){float zc=Z0+(b+.5f)*BAY;
                snprintf(buf,8,"%c%02d",'a'+l%26,b+1);pen(M_LABEL,PALE*1.5f);penPar=str_id(buf);wbox(v3(xf,y-.07f,zc-BAY*.32f),nf,.15f*fminf(1.f,f+.3f),.045f,.003f);
                glow((h3(l,b,sd)<.8f?ACC:BRIGHT)*5.f);wbox(v3(xf,y-.07f,zc+BAY*.4f),nf,.015f,.015f,.004f);
                int n=std::max(1,int((BAY-.25f)/(1.5f*f+.12f)));float w=1.5f*f,dp=fminf(1.2f*f,RD-.25f);
                for(int k=0;k<n;k++){if(h3(l*31+k,b,sd+5)<.12f)continue;float zz=zc+((k+.5f)/n-.5f)*(BAY-.25f);
                    penSeed=l*977+b*31+k*7+sd;pen(M_CRATE,DFG*.5f,.12f,.1f);penEmis=mix(ACC,BRIGHT,h3(l,b*5+k,sd+2)*.8f)*(1.0f+.7f*h3(l+3,b*5+k,sd));
                    box(v3(xf+sd*(.1f+dp*.5f),y+.5f*f,zz),v3(dp*.5f,.5f*f,w*.5f));}
            }
        }
        // sprinkler main and drops, cable riser
        pen(M_TANK,STEEL2,.3f,.2f);penPar=3;pipe(v3(xf-sd*.0f+sd*.2f,TOP-4.2f,Z0),v3(xf+sd*.2f,TOP-4.2f,z1),.05f,3.2f);
        pen(M_PLAIN,STEEL*1.2f);size_t i0=prims.size();cable_tray(v3(0,0,0),v3(TOP-4,0,0),.3f,5);rotA(i0,v3(0,0,0),Z,HPI);rotA(i0,v3(0,0,0),UP,sd>0?HPI:-HPI);move(i0,v3(xf-sd*.02f,0,Z0+BAY*2+.4f));
    }
    // ---------- the stacker crane
    {
        float cz=-1.2f,cy=9.2f;
        pen(M_PANEL,PALE*.75f,.2f,.3f);penPar=1.2f;box(v3(.0f,TOP*.5f-1.2f,cz+.9f),v3(.28f,TOP*.5f-1.2f,.36f));
        pen(M_PLAIN,PALE*.9f,.4f,.15f);for(float o:{-.2f,.2f})box(v3(o,TOP*.5f-1.2f,cz+.52f),v3(.03f,TOP*.5f-1.2f,.03f)); // guide rails
        pen(M_PLAIN,DARK*1.3f);ladder(v3(.29f,0,cz+.9f),TOP-3,Z,X,true);
        pen(M_PLAIN,STEEL,.2f);ibeam(v3(0,TOP-2.6f,Z0),v3(0,TOP-2.6f,z1),.18f,.12f);                 // top rail
        pen(M_PLAIN,INK*3,.1f);for(float o:{-.09f,.09f})cyl(v3(o,cy+1.2f,cz+.45f),v3(o,TOP-3,cz+.45f),.012f); // hoist ropes
        // carriage
        pen(M_PANEL,STEEL2*1.2f,.2f,.3f);penPar=.9f;box(v3(0,cy,cz-.55f),v3(1.5f,.09f,1.0f));box(v3(0,cy+.65f,cz+.42f),v3(.5f,.65f,.06f));
        pen(M_PLAIN,STEEL,.2f);for(float o:{-1.44f,1.44f})box(v3(o,cy-.16f,cz-.55f),v3(.05f,.09f,1.f));for(float o:{-1.5f,.4f})box(v3(0,cy-.16f,cz+o),v3(1.5f,.09f,.05f));
        pen(M_HAZ,PAINT);penPar=.09f;box(v3(0,cy-.02f,cz-1.56f),v3(1.5f,.11f,.008f));box(v3(1.508f,cy-.02f,cz-.55f),v3(.008f,.11f,1.f));box(v3(-1.508f,cy-.02f,cz-.55f),v3(.008f,.11f,1.f));
        pen(M_PLAIN,PALE,.4f,.15f);for(float o:{-.2f,.2f})for(float yy:{cy+.2f,cy+1.1f}){cyl(v3(o-.05f,yy,cz+.5f),v3(o+.05f,yy,cz+.5f),.07f);}  // guide wheels
        // forks reaching into the rack on the -x side, with the block
        pen(M_PLAIN,PALE*.9f,.35f,.2f);for(float o:{-.95f,-.25f}){box(v3(-2.0f,cy+.13f,cz+o),v3(2.45f,.035f,.09f));box(v3(-.6f,cy+.2f,cz+o),v3(.9f,.035f,.11f));}
        penSeed=4242;crate(v3(-2.35f,cy+.165f,cz-.6f),v3(.95f,.78f,1.15f),0,2.9f,BRIGHT);
        // operator stand on the +x side
        pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(.35f,cy+.09f,cz-1.5f),v3(1.45f,cy+.09f,cz-1.5f),1.1f);railing(v3(1.45f,cy+.09f,cz-1.5f),v3(1.45f,cy+.09f,cz+.3f),1.1f);
        worker(v3(.75f,cy+.09f,cz-.75f),HPI,P_TABLET,2);
        V3 pn=norm(v3(-1,0,-.3f));screen(v3(1.25f,cy+1.15f,cz+.1f),pn,.22f,.16f,CYAN,.5f);pen(M_PLAIN,DARK*1.3f);cyl(v3(1.3f,cy+.09f,cz+.15f),v3(1.3f,cy+1.f,cz+.15f),.025f);
        // under the carriage: work lamps, drive, cable chain, sign
        for(float o:{-1.1f,1.1f}){pen(M_PLAIN,DARK);cyl(v3(o,cy-.34f,cz-1.2f),v3(o,cy-.25f,cz-1.2f),.1f);glow(BRIGHT*40);cyl(v3(o,cy-.345f,cz-1.2f),v3(o,cy-.34f,cz-1.2f),.075f);
            lamp(v3(o,cy-.6f,cz-1.2f),mix(ACC,BRIGHT,.7f)*120.f,norm(v3(-o*.15f,-1,-.25f)),cosf(.5f),cosf(.2f),1,.08f);}
        pen(M_PLAIN,STEEL*1.2f,.2f);for(float o:{-1.f,-.35f,.3f,.95f})box(v3(o,cy-.14f,cz-.55f),v3(.03f,.06f,.98f));for(float o:{-1.1f,-.5f,.1f})box(v3(0,cy-.2f,cz+o),v3(1.44f,.03f,.03f));
        pen(M_PLAIN,PALE*.9f,.4f,.15f);for(float ox:{-1.3f,1.3f})for(float oz:{-1.35f,.2f}){cyl(v3(ox-.06f,cy-.3f,cz+oz),v3(ox+.06f,cy-.3f,cz+oz),.09f);pen(M_PLAIN,STEEL,.2f);box(v3(ox,cy-.22f,cz+oz),v3(.08f,.08f,.03f));pen(M_PLAIN,PALE*.9f,.4f,.15f);}
        for(float o=-1.3f;o<1.35f;o+=.325f){glow((fabsf(o)>1.2f?BRIGHT:ACC)*9.f);box(v3(o,cy-.1f,cz-1.57f),v3(.035f,.02f,.006f));}
        pen(M_LABEL,PALE*1.5f);penPar=str_id("crane 1 - 800 kg");box(v3(-.45f,cy-.255f,cz-1.0f),v3(.5f,.004f,.07f));
        motor(v3(.6f,cy-.4f,cz+.05f),X,.17f,.5f);pen(M_PANEL,STEEL2,.2f);penPar=9;box(v3(-.5f,cy-.4f,cz-.1f),v3(.35f,.15f,.3f));
        pen(M_PLAIN,INK*3,.1f);{V3 prev=v3(-1.2f,cy-.25f,cz+.3f);for(int i=1;i<=14;i++){float t=i/14.f;V3 q=v3(-1.2f-.9f*sinf(t*PI),cy-.25f-6.5f*sinf(t*PI*.5f),cz+.3f+.25f*t);cyl(prev,q,.03f);sph(q,.03f);prev=q;}}
        beacon(v3(-1.3f,cy+.09f,cz-1.4f),ACC,5,.25f);
        {size_t i0=prims.size();size_t l0=lights.size();sign(v3(0,cy-.72f,cz-1.62f),1.25f,.42f,"sort -n",0,BRIGHT,5.5f,.22f);
         V3 pv=v3(0,cy-.3f,cz-1.62f);rotA(i0,pv,X,.38f);}
    }
    // ---------- a service bridge across the aisle, far up
    {float y=27.6f,z=Z0+12*BAY;catwalk(v3(-AX,y,z),v3(AX,y,z),1.1f,false,3);robot(v3(-1.2f,y,z),HPI,1);
     pen(M_HAZ,PAINT);penPar=.1f;box(v3(0,y-.12f,z-.58f),v3(AX,.1f,.006f));
     for(float o:{-2.f,2.f}){glow(BRIGHT*14);box(v3(o,y-.25f,z),v3(.12f,.015f,.12f));lamp(v3(o,y-.5f,z),mix(ACC,BRIGHT,.6f)*26.f,v3(0,-1,0),.2f,.8f,0,.1f);}}
    {float y=37.5f,z=Z0+5*BAY;catwalk(v3(-AX,y,z),v3(AX,y,z),1.0f,false,3);worker(v3(.9f,y,z),PI,P_RAIL,1);}
    lamp(v3(0,3,-9),ACC*14.f,v3(0,1,0),-2,-2,0,1);
    lamp(v3(.6f,2.5f,-9.5f),mix(ACC,BRIGHT,.6f)*260.f,norm(v3(-.6f,6.3f,8.2f)),cosf(.45f),cosf(.2f),0,.3f); // a floor lamp aimed at the carriage
}
