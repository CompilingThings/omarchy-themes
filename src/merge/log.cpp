// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// log: the whole history from a hill at night. Every line that ever left main
// and came back is there, each with its own colour of lamps, with stations
// where lines join, trains under way, towns and a river, out to the horizon.
#include "rail.h"

static std::vector<int> zbin[64];static const float ZB=110;
static inline float river_x(float z){return 430*sinf(z*.0011f+.9f)+150*sinf(z*.0033f)+330;}
static void log_ground(V3 p,float dist,Surf&s){
    float fw=dist*.0005f;s.n={0,1,0};
    float dmin=1e9f;int bi=int((p.z+400)/ZB);if(bi>=0&&bi<64)for(int ti:zbin[bi]){const Track&t=tracks[ti];if(p.z<t.zs-2||p.z>t.ze+2)continue;float d=fabsf(p.x-track_x(t,p.z));if(d<dmin)dmin=d;}
    // fields: a patchwork, hedges between, fine tilth
    float a=.42f;float u=(p.x*cosf(a)+p.z*sinf(a))/150.f+.3f*fbm2(p.x*.002f,p.z*.002f,3)*3,v=(-p.x*sinf(a)+p.z*cosf(a))/95.f+.3f*fbm2(p.x*.002f+9,p.z*.002f,3)*3;
    int ci=floorf(u),cj=floorf(v);float id=h2(ci,cj),id2=h2(ci+31,cj+17);
    float ed=fminf(fminf(fr(u),1-fr(u))*150,fminf(fr(v),1-fr(v))*95);float hedge=1-sm(2.f,4.f+fw*2,ed);
    V3 fa=mix(GREEN,BG,.6f)*.42f,fb=mix(YELLOW,BROWN,.55f)*.30f,fc=mix(LBG,MUTED,.3f)*.46f;V3 f=id<.4f?fa:id<.72f?fb:fc;
    float fur=dist<900?.85f+.3f*n2((id2<.5f?p.x:p.z)*1.6f,(id2<.5f?p.z:p.x)*.05f):1.f;
    s.alb=f*(.7f+.6f*id2)*fur*(.8f+.4f*fbm2(p.x*.02f,p.z*.02f,4));s.alb=mix(s.alb,mix(GREEN,BG,.75f)*.12f,hedge);s.refl=.02f;s.rough=.8f;
    // the track bed shows as a pale band in the moonlight
    float bal=1-sm(2.2f,3.4f+fw,dmin);if(bal>0){s.alb=mix(s.alb,mix(MUTED,FG,.25f)*.36f*(.85f+.3f*n2(p.x*3,p.z*3)),bal);}
    // the river
    float rd=fabsf(p.x-river_x(p.z))-(16+8*sinf(p.z*.004f));if(rd<3){float w=1-sm(0,3,rd);float bank=sm(-2.f,0.f,rd);
        s.alb=mix(s.alb,mix(LBG,BG,.5f)*.12f,w);s.refl=mixf(s.refl,.62f,w*(1-bank*.6f));s.rough=mixf(s.rough,0,w);
        if(w>.5f){float e1=n2(p.x*.7f,p.z*.25f)-.5f,e2=n2(p.x*.7f+31,p.z*.25f+17)-.5f;s.n=norm(v3(e1*.03f,1,e2*.03f));}}
}
static void far_train(const Track&t,float z,int n,int dir,V3 body){
    for(int i=-1;i<n;i++){float L=i<0?LOCO_L:COACH_L;float zc=z+dir*(i<0?0.f:(LOCO_L*.5f+.75f+COACH_L*.5f+i*(COACH_L+.75f)));size_t i0=prims.size(),l0=lights.size();
        pen(M_PLAIN,body,.2f,.3f);box(v3(0,2.3f,0),v3(1.45f,1.5f,L*.5f-.3f));
        if(i>=0){pen(M_GLOW,BG);penEmis=WARM*2.6f;for(int k=-1;k<=1;k+=2)for(float e=-.44f;e<.45f;e+=.11f)box(v3(k*1.46f,2.55f,e*L),v3(.01f,.4f,L*.04f));}
        else{pen(M_GLOW,BG);penEmis=HEADC*40;for(int k=-1;k<=1;k+=2)sph(v3(k*.9f,1.7f,L*.5f),.3f);lamp(v3(0,2,L*.5f+6),HEADC*900,norm(v3(0,-.12f,1)),cosf(.5f),cosf(.15f),0,.5f);}
        seat(i0,l0,t,zc,L,-dir);}
}
static void station(V3 c,float len,int seed,Rng&R,bool near_){
    for(int s=-1;s<=1;s+=2){float x=c.x+s*4.2f;pen(M_STONE,mix(MUTED,FG,.25f)*.5f,.05f);penPar=1.2f;box(v3(x,.5f,c.z),v3(1.9f,.5f,len*.5f));
        pen(M_PLAIN,mix(LBG,MUTED,.4f)*.5f,.1f,.4f);box(v3(x,5.1f,c.z),v3(2.2f,.08f,len*.36f));for(float z=-len*.34f;z<=len*.35f;z+=len*.17f){cyl(v3(x,1,c.z+z),v3(x,5.1f,c.z+z),.12f);
            pen(M_GLOW,BG);penEmis=WARM*14;sph(v3(x,4.7f,c.z+z+len*.085f),.22f+len*.0f);pen(M_PLAIN,mix(LBG,MUTED,.4f)*.5f,.1f,.4f);}
        for(float z=-len*.3f;z<=len*.31f;z+=len*.3f)lamp(v3(x,4.4f,c.z+z),WARM*340,v3(0,-1,0),-.2f,.6f,0,.5f);
        for(float z=-len*.48f;z<=len*.49f;z+=len*.16f){pen(M_GLOW,BG);penEmis=WARM*12;sph(v3(x+s*1.5f,4.2f,c.z+z),.2f);}}
    house(v3(c.x+(seed%2?1:-1)*13.5f,0,c.z),v3(4.2f,3.6f+2*R.f(),len*.22f),.7f,seed,mix(BROWN,ORANGE,.3f)*.5f);
    for(int i=0;i<3;i++){glowball(v3(c.x+(seed%2?1:-1)*(8+i*1.2f),6.5f+i*.3f,c.z-len*.3f),i==0?BGRN:BRED,.22f,14,0);}
    if(near_)for(int i=0;i<8;i++)traveller(v3(c.x+(R.f()<.5f?-1:1)*(3.2f+R.f()*1.6f),1.0f,c.z+(R.f()-.5f)*len*.7f),R.f()*6.28f,seed*9+i,int(R.f()*3));
}
static void build_scene(){
    rail_init();GROUND_USER=log_ground;
    set_camera(v3(-30,60.2f,-66),v3(16,0,600),42);
    DUSK=.16f;GLOW_DIR=norm(v3(-.35f,0,1));CITY_GLOW=1;MOON_DIR=norm(v3(.36f,.2f,1));MOON_R=.016f;CLOUDS=.6f;HILLS=1.3f;SUN_ON=true;SUN_DIR=MOON_DIR;SUN_COL=mix(BBLU,FG,.5f)*.55f;SUN_SOFT=.02f;
    FOG_S=.00034f;FOG_H=120;FOG_AMB=mix(LBG,BLUE,.3f)*.16f;AMB_SKY=mix(LBG,BLUE,.4f)*.20f;AMB_GND=BG*.02f;LIGHT_CUT=.02f;
    EXPOSURE=1.35f;BLOOM=1.15f;VOL_NEAR=40;VOL_FAR=1500;VOL_STEPS=4;T_FAR=9000;AO_DIST=4;
    Rng R{90210};const float S=34,RL=130;
    V3 cols[]={BGRN,BYEL,mix(MAGENTA,BRIGHT_MAGENTA,.3f)*1.3f,ORANGE*1.15f,BRED,BRIGHT_CYAN,mix(BLUE,FG,.3f),YELLOW*1.2f,mix(RED,MAGENTA,.5f)*1.3f};
    // ---------- the graph: main down the middle, branches that leave and come back
    struct Ln{int lane;float a,b;};std::vector<Ln> ln;
    tracks.push_back({0,{},-400,6200,BBLU,0,0});ln.push_back({0,-400,6200});
    for(int it=0;it<30000&&tracks.size()<420;it++){
        int pi=R.f()<.25f?0:int(R.f()*ln.size());Ln P=ln[pi];if(P.b-P.a<200)continue;
        float u=R.f();float z0=pi==0?-90+6000*powf(u,2.1f):P.a+(P.b-P.a)*u;if(z0<-120)continue;
        int dl=(R.f()<.5f?-1:1)*(1+int(R.f()*R.f()*9));int lane=P.lane+dl;if(abs(lane)>2+int(fmaxf(z0,0)*.03f)||abs(lane)>64)continue;
        float rl=70*abs(dl)+60;float L=2*rl+140+R.f()*R.f()*(500+z0*.8f);float z1=z0+L;bool back=z1<P.b-10&&R.f()<.8f;if(!back)z1=fminf(z1,6200);
        float sa=z0+rl,sb=back?z1-rl:z1;if(sb-sa<60)continue;
        bool clash=false;for(size_t k=0;k<ln.size();k++)if(ln[k].lane==lane&&!(sb+60<ln[k].a||sa-60>ln[k].b)){clash=true;break;}
        if(clash)continue;
        Track t{P.lane*S,{{z0,rl,dl*S}},z0,z1,cols[int(R.f()*9)],0,0};if(back)t.r.push_back({z1-rl,rl,-dl*S});
        tracks.push_back(t);ln.push_back({lane,sa,sb});
    }
    for(size_t i=0;i<tracks.size();i++){const Track&t=tracks[i];for(int b=std::max(0,int((t.zs+400)/ZB));b<=std::min(63,int((t.ze+400)/ZB));b++)zbin[b].push_back(i);}
    for(Track&t:tracks){Track c=t;c.ze=fminf(c.ze,1500);if(c.ze>c.zs+5)lay_track(c,1e8f,1e8f+1);}
    // lamps: one string per line
    for(size_t i=0;i<tracks.size();i++){const Track&t=tracks[i];float z=fmaxf(t.zs,-150)+R.f()*10;
        while(z<t.ze){V3 p=v3(track_x(t,z)+2.2f,0,z);float d=len(p-cam.pos);float r=fmaxf(.2f,d*.00062f);pen(M_GLOW,BG);penEmis=t.col*((i==0?9.f:6.5f)/(1+d/2600.f));sph(p+v3(0,1.2f,0),r*(i==0?1.2f:1.f));if(i==0)sph(p+v3(-4.4f,1.2f,5),r*1.2f);
            if(d<420&&int(z)%3==0)lamp(p+v3(0,1.6f,0),t.col*60,v3(0,-1,0),-2,-2,0,.2f);
            z+=11+d*.012f;}}
    // ---------- stations where lines join or end, signals at the points
    for(size_t i=1;i<tracks.size();i++){const Track&t=tracks[i];bool back=t.r.size()>1;float zs=back?t.ze+40:t.ze-50;if(zs<60||zs>5200)continue;
        float d=zs+66;if(R.f()<(d<1500?.75f:.45f)){float x=track_x(back?tracks[0]:t,zs);if(back)x=t.x0;station(v3(x,0,zs),70+R.f()*50,int(i),R,d<330);}
        glowball(v3(t.x0+3.5f,5,t.zs-6),R.f()<.6f?BGRN:BRED,fmaxf(.2f,(t.zs+66)*.0007f),14,0);}
    station(v3(0,0,150),120,1,R,true);station(v3(0,0,620),110,2,R,false);station(v3(-2*S,0,330),90,3,R,true);station(v3(3*S,0,410),90,4,R,false);
    // ---------- trains under way
    {V3 bodies[]={mix(LBG,BLUE,.4f)*.5f,mix(RED,BROWN,.4f)*.4f,mix(MAGENTA,BG,.4f)*.5f,mix(YELLOW,BROWN,.45f)*.5f};
        for(int i=0;i<46;i++){int ti=i<5?0:int(R.f()*tracks.size());const Track&t=tracks[ti];float z=t.zs+140+R.f()*(t.ze-t.zs-320);if(t.ze-t.zs<400||z<40)continue;far_train(t,z,3+int(R.f()*5),R.f()<.5f?1:-1,bodies[int(R.f()*4)]);}
        far_train(tracks[0],250,7,1,bodies[0]);far_train(tracks[0],70,6,-1,bodies[1]);}
    // ---------- towns, farms, a road with its lamps
    {V3 bc[]={mix(BROWN,ORANGE,.25f)*.45f,mix(BROWN,MUTED,.5f)*.45f,mix(MUTED,BG,.3f)*.5f};int k=50;
        for(int i=0;i<95;i++){float z=120+5600*powf(R.f(),1.5f);float x=(R.f()*2-1)*(300+z*.62f);int n=2+int(R.f()*R.f()*16);bool ok=true;
            for(int ti:zbin[std::min(63,int((z+400)/ZB))])if(fabsf(track_x(tracks[ti],z)-x)<60)ok=false;if(fabsf(x-river_x(z))<70)ok=false;if(!ok)continue;
            for(int j=0;j<n;j++){float hx=x+(R.f()-.5f)*(30+n*9),hz=z+(R.f()-.5f)*(30+n*9);float w=4+R.f()*5,d=5+R.f()*6,hh=2.4f+R.f()*R.f()*5;house(v3(hx,0,hz),v3(w,hh,d),.25f+R.f()*.5f,k++,bc[int(R.f()*3)],z<900);
                if(R.f()<.5f)glowball(v3(hx+w+3,6,hz),WARM,fmaxf(.25f,(z+66)*.0007f),12,z<700?120.f:0.f);}
            if(n>9){stack(v3(x+n*4,0,z+20),1.6f,30+R.f()*30,0);}}
        // a road that crosses the plain
        for(float x=-2600;x<2600;x+=38){float z=900+.22f*x+60*sinf(x*.004f);glowball(v3(x,7,z),mix(WARM,ORANGE,.3f),fmaxf(.25f,(z+66)*.0007f),10,0);}
        for(float x=-1500;x<1900;x+=30){float z=330-.12f*x+30*sinf(x*.006f);glowball(v3(x,7,z),mix(WARM,ORANGE,.3f),fmaxf(.22f,(z+66)*.0007f),10,fabsf(x)<500?90.f:0.f);}}
    // ---------- the hill in front: grass, the surveyor with a lantern, the board, telegraph poles
    {V3 hc=v3(-30,-62,-78);V3 hr=v3(250,120,112);pen(M_GRASS,BG,0,.9f);ell(hc,hr);
        auto hy=[&](float x,float z){float q=1-sq((x-hc.x)/hr.x)-sq((z-hc.z)/hr.z);return hc.y+hr.y*sqrtf(fmaxf(q,0));};
        V3 w=v3(-25.6f,0,-54.6f);w.y=hy(w.x,w.z)-.03f;worker(w,-.12f,P_STAND,1,0);
        V3 lt=v3(-24.7f,0,-54.9f);lt.y=hy(lt.x,lt.z);pen(M_PLAIN,DARK*1.5f,.2f);cyl(lt,lt+v3(0,.05f,0),.09f);cyl(lt+v3(0,.3f,0),lt+v3(0,.34f,0),.1f);for(int k=0;k<4;k++){float a=k*HPI;cyl(lt+v3(cosf(a)*.07f,0,sinf(a)*.07f),lt+v3(cosf(a)*.07f,.3f,sinf(a)*.07f),.006f);}
        pen(M_GLOW,BG);penEmis=WARM*14;cyl(lt+v3(0,.06f,0),lt+v3(0,.28f,0),.055f);lamp(lt+v3(0,.4f,0),WARM*5,v3(0,-1,0),-2,-2,0,.05f);
        V3 sp=v3(-22.9f,0,-53.2f);sp.y=hy(sp.x,sp.z)-.1f;pen(M_PLAIN,mix(BROWN,BG,.3f)*.5f,.05f,.6f);cyl(sp,sp+v3(0,2.1f,0),.06f);board(sp+v3(0,1.75f,-.07f),norm(v3(-.25f,0,-1)),.62f,.24f,"log",0,LBG*.6f,.02f);
        for(int i=0;i<7;i++){V3 b=v3(-52-i*3.f,0,-52+i*17.f);b.y=hy(b.x,b.z)-.2f;V3 nb=v3(-52-(i+1)*3.f,0,-52+(i+1)*17.f);nb.y=hy(nb.x,nb.z)-.2f;
            pen(M_PLAIN,mix(BROWN,BG,.5f)*.35f,.05f,.6f);rcone(b,b+v3(0,8.2f,0),.13f,.09f);for(float y:{7.3f,7.9f}){cyl(b+v3(-.9f,y,-.15f),b+v3(.9f,y,.15f),.045f);for(float dx:{-.8f,-.3f,.3f,.8f})cyl(b+v3(dx,y,dx*.16f),b+v3(dx,y+.12f,dx*.16f),.03f);}
            if(i<6)for(float y:{7.42f,8.02f})for(float dx:{-.8f,-.3f,.3f,.8f}){V3 prev=b+v3(dx,y,dx*.16f);for(int k=1;k<=6;k++){float t=k/6.f;V3 q=mix(b,nb,t)+v3(dx,y-.7f*4*t*(1-t),dx*.16f);cyl(prev,q,wire_r(q,.008f));prev=q;}}}}
}
