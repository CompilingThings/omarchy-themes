// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Redrock: six views of one sandstone canyon and its river oasis.
namespace redrock {
using namespace terra;

static V sandstone,mistCol;
static V tone(V p){
    float band=noise(V{p.x*.03f,p.y*.42f,p.z*.03f});
    return mix(sandstone,mix(mix(stock::ORANGE,stock::YELLOW,.4f),stock::MUTED,.3f)*.72f,sm(.45f,.75f,band));
}
static V farTone(V p){return tone(p)*(.9f+.2f*noise(p*.07f));}

// Roles and the look shared by every picture; each view then sets its
// own camera, sun and air.
static void world(){
    ::BACKGROUND=mix(stock::BLUE,stock::LIGHT_FOREGROUND,.5f);
    ::DARKER_BACKGROUND=stock::FOREGROUND;
    ::FOREGROUND=stock::BACKGROUND;
    ::LIGHT_FOREGROUND=stock::MUTED;
    ::MUTED=stock::DARK_FOREGROUND;
    ::BROWN=mix(stock::BROWN,stock::ORANGE,.38f);
    ::GREEN=mix(stock::GREEN,stock::YELLOW,.12f);
    ::CYAN=mix(stock::CYAN,stock::GREEN,.6f);
    ::BLUE=mix(stock::CYAN,stock::MUTED,.3f);
    ::YELLOW=mix(stock::YELLOW,stock::BACKGROUND,.4f);
    WLIGHT=mix(stock::BACKGROUND,mix(stock::YELLOW,stock::ORANGE,.25f),.38f)*.98f;
    WDEEP=mix(stock::CYAN,stock::BLUE,.2f)*.66f;
    WSUN=mix(stock::YELLOW,stock::ORANGE,.3f);
    ::ORANGE=mix(stock::ORANGE,stock::BACKGROUND,.22f);
    ::RED=stock::RED;::MAGENTA=stock::MAGENTA;
    sandstone=mix(mix(mix(stock::ORANGE,stock::RED,.4f),stock::BROWN,.5f),stock::DARK_FOREGROUND,.2f)*.95f;
    mistCol=mix(mix(stock::CYAN,stock::BACKGROUND,.5f),::FOREGROUND,.6f)*.75f;

    sun=norm(V{-.72f,.33f,.42f});sunX=.04f;sunY=.3f;
    key=mix(mix(stock::ORANGE,stock::YELLOW,.55f),::FOREGROUND,.35f)*3.3f;
    dome=mix(::BACKGROUND,::FOREGROUND,.35f)*.62f;
    bounce=mix(mix(stock::ORANGE,stock::RED,.4f),::BACKGROUND,.4f)*.3f;
    zenith=mix(stock::BLUE,stock::LIGHT_FOREGROUND,.45f)*.42f;
    horizon=mix(mix(stock::ORANGE,stock::YELLOW,.5f),::FOREGROUND,.5f)*.74f;
    haze=mix(mix(stock::ORANGE,stock::MAGENTA,.25f),::FOREGROUND,.5f)*.52f;
    cloudShade=mix(stock::MAGENTA,::MUTED,.6f)*.5f;
    cloudTop=mix(stock::ORANGE,::FOREGROUND,.45f)*.9f;
    fogRate=.0078f;look.lightSpan=110;
    look.cloudFloor=-1000;look.skyWisps=.6f;look.glow=mix(stock::ORANGE,stock::YELLOW,.5f);look.glowGain=.3f;
    look.moss=.42f;look.mossTint=mix(stock::GREEN,stock::CYAN,.2f)*.8f;
    look.strata=.6f;
    look.bandA=mix(mix(stock::RED,stock::BROWN,.5f),stock::DARK_FOREGROUND,.2f);
    look.bandB=mix(mix(stock::ORANGE,stock::YELLOW,.35f),stock::MUTED,.3f);
    look.shaft=.00016f;
    look.flowerA=mix(stock::MAGENTA,::FOREGROUND,.3f);look.flowerB=mix(stock::YELLOW,::FOREGROUND,.3f);
    look.topPeak=.16f;look.topShade=.46f;
    look.waterBody=mix(stock::CYAN,stock::GREEN,.45f)*.1f;look.ripple=1;look.skyMirror=.7f;
    look.bedTone=mix(mix(stock::ORANGE,stock::YELLOW,.45f),stock::BROWN,.35f)*.7f;
    look.lowFog=.004f;look.lowFogScale=9;look.lowFogCol=mix(stock::ORANGE,::FOREGROUND,.5f)*.6f;
    look.fallBlur=.0028f;
    static Isle oasis(V{0,-10,0},10,1,1,2);
    garden=&oasis;
    oasis.turf=mix(::GREEN,::CYAN,.3f)*.75f;
}

// The far canyon: two receding walls with benches and talus, and a few
// buttes standing clear of them.
static void backdrop(float floorY,float leftEdge,float rightEdge,float nearZ,float height=26,bool buttes=true){
    for(int side=-1;side<=1;side+=2){
        float edge=side<0?leftEdge:rightEdge;
        auto wall=[=](float u,float v){
            float z=mix(nearZ,-330.f,u);
            float n=7*signedN(V{z*.021f,side*3.f,1})+3*signedN(V{z*.07f,side*5.f,v*1.3f})+1.1f*signedN(V{z*.23f,v*4,side*2.f});
            float talus=16*sq(1-sm(0,.4f,v));
            float bench=5.5f*sm(.66f,.61f,v)+2.5f*sm(.86f,.83f,v);
            float h=height*(1+.25f*signedN(V{z*.016f,side*1.f,7}));
            float x=edge+side*(-talus-bench+n+.1f*(nearZ-z)+8*v);
            return V{x,floorY+h*v,z};
        };
        bluff(wall,260,44,farTone);
        // The plateau behind the rim.
        for(int i=0;i<260;i++){
            V a=wall(i/260.f,1),b=wall((i+1)/260.f,1);
            quad(a,b,b+X*(side*200.f),a+X*(side*200.f),farTone(a),CLIFF);
        }
    }
    if(!buttes)return;
    mesa(V{-18,floorY,-190},13,31,farTone);
    mesa(V{24,floorY,-235},18,38,farTone);
    mesa(V{-66,floorY,-250},24,44,farTone);
    mesa(V{6,floorY,-300},9,34,farTone);
}

// ---------------------------------------------------------------- 1
namespace arch {
static const float riverLevel=-10;

static float riverX(float z){return 3.5f+4.2f*sinf(z*.062f+.4f)+1.6f*sinf(z*.17f)-.1f*std::min(0.f,z)*sinf(z*.021f);}
static float land(float x,float z){
    float d=fabsf(x-riverX(z))-(3.3f+.9f*sinf(z*.21f)+.6f*sm(-8,14,z));
    float pool=len(V{x-19.5f,0,z-7.5f})-3.6f;
    d=std::min(d,pool);
    d=std::min(d,std::max(fabsf(z-7.5f+.18f*(x-14))-1.6f,std::max(x-19.5f,riverX(z)-x)));
    float h=-.75f+1.5f*sm(-.4f,3.2f,d)+.045f*std::max(0.f,d-3)+.5f*sm(8,30,d);
    h+=.22f*signedN(V{x*.19f,1,z*.19f})*sm(0,5,d)+.05f*signedN(V{x*.9f,2,z*.9f});
    return riverLevel+h;
}
static float archRock(V p){
    float n=1.6f*signedN(p*.13f)+.8f*signedN(p*.37f+one*4);
    float slab=4.3f+.5f*n+1.8f*sm(1,-10,p.y)-fabsf(p.z+3.2f);
    float top=10.2f+.9f*signedN(V{p.x*.2f,1,p.z*.2f})+.04f*(p.x-5)-p.y;
    float left=p.x+15.5f+.5f*n-.9f*sm(-4,-10,p.y);
    float d=std::min({slab,top,left});
    float hole=1-sqrtf(sq((p.x-4.5f-.3f*n)/12.8f)+sq((p.y-riverLevel)/17.2f));
    return std::min(d,-hole*6);
}
// Canyon walls step back in benches. `side` is -1 for the left wall.
static float wallRock(V p,float side,float edge,float height){
    float n=5*signedN(p*.035f+one*side)+2*signedN(p*.11f);
    float bench=2.5f*floorf((p.y-riverLevel)/9+.3f*signedN(p*.05f));
    float face=side*(p.x-edge)-n-bench-.12f*(p.y-riverLevel)+.1f*std::min(0.f,p.z+40);
    return std::min(face,height+.4f*n-p.y);
}
}
static void archOasis(){
    using namespace arch;
    cam.set(-2,50,56);cam.eye.x+=2.5f;
    look.lowFogY=riverLevel;
    Isle &oasis=*garden;

    Massif arch{archRock,{-19,-11.5f,-10.5f},{40,13,4.5f},2.6f,.44f,sandstone,tone,2};
    arch.moss=.2f;arch.vines=.26f;arch.roots=.12f;arch.flowers=.35f;arch.near=90;
    arch.make();
    backdrop(riverLevel,-34,40,-22);
    // Sand and gravel give way to turf along the water.
    auto wet=[](V p){
        float d=fabsf(p.x-riverX(p.z));
        return sm(19,7,d+3*signedN(p*.2f))*sm(-70,-20,p.z-fabsf(p.x)*.2f+30);
    };
    V sand=mix(mix(stock::ORANGE,stock::YELLOW,.45f),::FOREGROUND,.25f)*.62f;
    auto soil=[&](V p){
        float g=wet(p);
        return mix(sand*(.85f+.3f*noise(p*.4f)),oasis.grassTone(p)*.55f,sm(.3f,.7f,g));
    };
    ground(land,-70,70,-60,cam.eye.z,.8f,soil,SAND);
    ground(land,-220,220,-300,-60,6,soil,SAND);
    ground(land,-220,-70,-60,cam.eye.z,5,soil,SAND);
    ground(land,70,220,-60,cam.eye.z,5,soil,SAND);
    for(int i=0;i<90000;i++){
        float z=rnd(-58,30),x=riverX(z)+rnd(-1,1)*rnd(3,24);
        V p={x,land(x,z),z};
        if(p.y<riverLevel+.08f||archRock(p+Y*.5f)>0)continue;
        float g=wet(p),d=len(p-cam.eye);
        if(rnd()>g+.03f)continue;
        float size=rnd(.1f,.34f)*(1+.5f*sm(1.2f,.2f,p.y-riverLevel));
        if(p.y<riverLevel+.5f&&i%7==0)flora::reeds(p,rnd(1.1f,2.3f),d<70?16:7,mix(::GREEN,::YELLOW,rnd(.1f,.5f))*.6f);
        else oasis.tuft(p,size,d<60?7:4,i%9==0);
    }
    for(int i=0;i<520;i++){
        float z=rnd(-60,34),x=rnd(-40,48);
        if(i<300){x=rnd(-17,30);z=rnd(-9,5)+rnd(-3,3);}
        V p={x,land(x,z),z};
        if(p.y<riverLevel+.1f||archRock(p+Y*.5f)>0)continue;
        float r=powf(rnd(),4)*1.9f+.06f;
        boulder(p+Y*r*.1f,{r*rnd(.9f,1.6f),r*rnd(.4f,.75f),r*rnd(.8f,1.3f)},tone(p)*rnd(.6f,1.2f),rnd(0,TAU),6,CLIFF,len(p-cam.eye)<70?2:1);
    }
    // Date palms on both banks, and a far green strip up the canyon.
    struct P{float x,z,h;int q;float lean;};
    for(P t:{P{-16.5f,6,12.5f,2,-.6f},P{-12.5f,4.5f,9.f,2,.8f},P{-20.5f,3,10.f,2,-1},P{-8.5f,9.5f,6.6f,2,1},
             P{-23,9,7.5f,2,-1},P{-3.5f,-11,7.5f,1,1},P{-12,-14,9,1,-1},P{12.5f,12,5.2f,2,1},P{23.5f,9.5f,6.f,2,-.7f},
             P{20,-13,8,1,1},P{-25,-9,8,1,1}})
        flora::palm(V{t.x,land(t.x,t.z)-.2f,t.z},t.h,t.lean,t.q);
    for(int i=0;i<38;i++){
        float z=rnd(-150,-30),x=riverX(z)+rnd(-1,1)*rnd(5,13);
        if(archRock(V{x,riverLevel+1,z})>-2)continue;
        flora::palm(V{x,land(x,z)-.2f,z},rnd(6,11),rnd()<.5f?1:-1,z>-48?2:1);
    }
    for(int i=0;i<160;i++){
        float z=rnd(-20,26),x=riverX(z)+rnd(-1,1)*rnd(4,15);
        V p={x,land(x,z),z};
        if(p.y<riverLevel+.25f||archRock(p+Y*.5f)>0)continue;
        flora::fern(p,rnd(.6f,1.3f),mix(::GREEN,::CYAN,rnd())*.5f,len(p-cam.eye)<64?2:1);
    }
    // Hanging gardens: seep lines under the span feed ferns and long vines.
    for(int i=0;i<150;i++){
        V p={rnd(-15,28),rnd(-6,9),rnd(-1,2.5f)};
        if(archRock(p)<0)continue;
        V q=p;int guard=0;
        while(archRock(q+Z*.3f)>0&&guard++<40)q+=Z*.3f;
        bool roots=i%5==0;
        if(i%3==0)flora::fern(q-Z*.1f,rnd(.5f,1.1f),mix(::GREEN,::CYAN,rnd())*.55f,2);
        else tendril(q,Z*rnd(.1f,.3f)-Y*.3f+X*rnd(-.1f,.1f),rnd(1.8f,5.5f),rnd(.02f,.06f),roots?2:1,!roots);
    }
    // The fall off the rim of the right-hand pier, in separate chutes.
    V lip={19.6f,9.6f,2.6f};
    falls_detail::tear=0;look.wet=1.3f;waterGrain=1.8f;
    cascade(lip,.5f,lip.y-riverLevel,sandstone,.5f);
    V foot={lip.x,riverLevel,lip.z+2.2f};
    plunge(foot,1.5f);
    bedLevel=arch::land;
    for(int i=0;i<90;i++){
        float z=rnd(-30,30),x=riverX(z)+rnd(-1,1)*5;
        if(land(x,z)>riverLevel-.05f||land(x,z)<riverLevel-.5f)continue;
        ripples.push_back({V{x,riverLevel,z},rnd(.18f,.4f),rnd(.3f,.7f),0,0});
    }
    flood(riverLevel,[](V p){return p.z>-80&&fabsf(p.x)<60;});
    flight(.3f,.2f,.16f,6,70,110,1,::DARKER_BACKGROUND*.8f);
}

// ---------------------------------------------------------------- 2
namespace rim {
static const float pool=-6.f,top=4.5f;
static float rock(V p){
    float n=1.2f*signedN(p*.16f)+.6f*signedN(p*.43f+one*4);
    float face=-1.6f+.8f*n-p.z-.1f*(top-p.y)+1.4f*sm(-2,-7,p.y);
    float notch=.9f*sm(1.6f,3,p.x)*sm(9.6f,8.2f,p.x);
    float crown=top+.6f*signedN(V{p.x*.25f,1,p.z*.25f})-notch-p.y;
    float left=p.x+7.5f+n+.12f*(p.y-pool);
    return std::min({face,crown,left});
}
static float land(float x,float z){
    float d=hypotf((x-5.6f)*.72f,(z-5.5f)*.8f)-7.4f+1.2f*signedN(V{x*.3f,3,z*.3f});
    float h=-.9f+1.6f*sm(-.4f,2.6f,d)+.05f*std::min(6.f,std::max(0.f,d-2));
    h+=.2f*signedN(V{x*.4f,1,z*.4f})*sm(0,3,d);
    h-=6.5f*sm(-10.5f,-17,x+.25f*z)+3.6f*sm(15,24,z);
    return pool+h;
}
}
static void rimfall(){
    using namespace rim;
    cam.set(6,28,38);cam.eye.x+=3;cam.eye.y-=1.5f;
    look.lowFogY=pool-6;look.wet=1;
    fogRate=.0085f;
    Isle &oasis=*garden;
    Massif cliff{rock,{-10,pool-2.5f,-13},{24,top+2,1.5f},1.75f,.46f,sandstone,tone,2};
    cliff.moss=.42f;cliff.vines=.3f;cliff.roots=.15f;cliff.flowers=.4f;cliff.near=90;
    cliff.make();
    backdrop(pool-6.5f,-62,70,-40,12,false);
    // The arch of the first picture, far down the canyon.
    Massif echo{[](V p){
        V q=(p-V{-46,pool-6.5f+10,-118})*(1/1.05f)+V{4.5f,0,-3.2f};
        return arch::archRock(q);
    },{-70,pool-9,-132},{-14,pool+18,-108},3.1f,.44f,sandstone,tone,1};
    echo.moss=.2f;echo.vines=0;echo.near=20;echo.far=500;echo.rubble=.3f;
    echo.make();
    auto soil=[&](V p){
        V sand=mix(mix(stock::ORANGE,stock::YELLOW,.45f),::FOREGROUND,.25f)*.6f;
        float g=sm(9,2,hypotf(p.x-5.6f,p.z-2.5f)-6+2*signedN(p*.3f));
        return mix(sand*(.85f+.3f*noise(p*.4f)),oasis.grassTone(p)*.55f,g);
    };
    ground(land,-34,34,-14,cam.eye.z,.4f,soil,SAND);
    ground(land,-260,260,-340,-14,7,soil,SAND);
    ground(land,-260,-34,-14,cam.eye.z,6,soil,SAND);
    for(int i=0;i<60000;i++){
        float x=rnd(-15,24),z=rnd(-1,22);
        V p={x,land(x,z),z};
        if(p.y<pool+.06f||rock(p+Y*.4f)>0)continue;
        float d=(p.y-pool)*4;
        if(rnd()>sm(8,1,d))continue;
        if(d<1.3f&&i%6==0)flora::reeds(p,rnd(.8f,1.8f),14,mix(::GREEN,::YELLOW,rnd(.1f,.5f))*.6f);
        else if(i%60==0)flora::fern(p,rnd(.5f,1.1f),mix(::GREEN,::CYAN,rnd())*.5f,2);
        else oasis.tuft(p,rnd(.08f,.26f),7,i%8==0);
    }
    for(int i=0;i<260;i++){
        float x=rnd(-12,22),z=rnd(-1,14);
        V p={x,land(x,z),z};
        if(rock(p+Y*.4f)>0)continue;
        float r=powf(rnd(),3)*1.3f+.08f;
        boulder(p+Y*r*.1f,{r*rnd(.9f,1.6f),r*rnd(.4f,.75f),r*rnd(.8f,1.3f)},tone(p)*rnd(.6f,1.1f),rnd(0,TAU),7,CLIFF,2);
    }
    // Hanging plants on the wet rock either side of the water.
    for(int i=0;i<420;i++){
        V p={rnd(-7,22),rnd(pool+1,top),-6};
        if(fabsf(p.x-5.6f)<3.2f&&i%4)continue;
        V q=p;int guard=0;
        while(rock(q)>0&&guard++<60)q+=Z*.2f;
        if(guard<2)continue;
        float near=sm(10,3,fabsf(p.x-5.6f));
        if(rnd()>.25f+.75f*near)continue;
        if(i%3==0)flora::fern(q-Z*.15f,rnd(.45f,1.f),mix(::GREEN,::CYAN,rnd())*.55f,2);
        else tendril(q,Z*rnd(.1f,.3f)-Y*.3f+X*rnd(-.1f,.1f),rnd(1.2f,4.5f),rnd(.02f,.05f),i%5==0?2:1,i%5!=0);
    }
    for(int i=0;i<900;i++){
        float x=rnd(-7,22);
        if(fabsf(x-5.6f)<3)continue;
        V p={x,top+.75f,rnd(-2.6f,-.6f)};
        for(int g=0;g<30&&rock(p)<0;g++)p.y-=.1f;
        oasis.tuft(p,rnd(.12f,.4f),7,i%5==0);
    }
    
    for(float x:{-15.f,-11.5f,-19.f,-23.5f,-13.f}){
        float z=6+3*sinf(x);
        flora::palm(V{x,land(x,z)-.2f,z},rnd(6,9.5f),rnd()<.5f?1:-1,2);
    }
    for(int i=0;i<40;i++){
        float z=rnd(-150,-20),x=-30+rnd(-1,1)*14-.1f*z;
        flora::palm(V{x,land(x,z)-.2f,z},rnd(5,10),rnd()<.5f?1:-1,z>-60?1:0);
    }
    V lip={5.6f,top-.82f,-.55f};
    falls_detail::tear=0;look.wet=1.3f;waterGrain=1.5f;
    cascade(lip,1.f,lip.y-pool,sandstone,.7f);
    V foot={lip.x,pool,lip.z+3.3f};
    plunge(foot,2.5f);
    bedLevel=rim::land;
    // Stones stand wet in the pool; foam gathers round them.
    for(int i=0;i<60;i++){
        float a=rnd(0,PI),r=rnd(3.2f,9.5f);
        V p={foot.x+cosf(a)*r*1.25f,pool+rnd(-.2f,.02f),foot.z+sinf(a)*r};
        if(land(p.x,p.z)>pool-.15f)continue;
        float sz=rnd(.25f,.85f);
        boulder(p,{sz*rnd(1,1.6f),sz*rnd(.4f,.7f),sz},sandstone*rnd(.45f,.7f),rnd(0,TAU),7,CLIFF,2);
        ripples.push_back({V{p.x,pool,p.z},sz*1.25f,.35f,0,r<6.5f?.9f:.35f});
    }
    flood(pool,[](V p){return p.z>-40&&p.x>-12;});
    flight(.2f,.22f,.14f,6,80,120,1,::DARKER_BACKGROUND*.8f);
}

// ---------------------------------------------------------------- 3
namespace slot {
static const float sandY=-4.5f;
static float centre(float z,float y){
    float bend=sm(26,-6,z);
    return bend*(3.1f*sinf(z*.062f+y*.05f-.2f)+1.2f*sinf(z*.17f+1.3f)-1.f)+.12f*y*sinf(z*.05f);
}
// Half the gap between the walls. Floods have scooped the stone into
// long hollows; near the top the walls almost touch.
static float gap(float z,float y){
    float w=2.3f+.9f*sinf(y*.36f+z*.1f)+.8f*signedN(V{z*.16f,y*.3f,2})+.34f*signedN(V{z*.45f,y*.9f,5});
    // Flood-cut ribs follow the bedding; scallops pock the faces between.
    float flow=y*1.9f+1.6f*sinf(z*.23f)+2.2f*signedN(V{z*.11f,y*.12f,9});
    float rib=sinf(flow);
    w+=.3f*rib*fabsf(rib)+.11f*sinf(flow*3.1f+z*.6f)+.05f*sinf(flow*7.3f+1.4f*sinf(z*1.1f));
    float pock=noise(V{z*.6f,y*.8f,4});
    w+=.3f*sm(.62f,.9f,pock);
    w*=sm(20,5,y)+.07f;
    w+=1.3f*sm(sandY+4.5f,sandY-.4f,y)+1.1f*sm(8,30,z);
    if(y>4.5f)w=std::max(w,2.6f*expf(-sq((z+5)/4.5f))*sm(4.5f,9,y));
    if(y>5)w=std::max(w,2.4f*expf(-sq((z+34)/5))*sm(5,10,y));
    return w;
}
static float rock(V p){return fabsf(p.x-centre(p.z,p.y))-gap(p.z,p.y);}
static float land(float x,float z){
    float c=centre(z,sandY);
    float h=.5f*signedN(V{x*.3f,2,z*.21f})+.12f*signedN(V{x*1.1f,4,z*.8f})+.08f*fabsf(x-c);
    h-=.75f*expf(-sq((x-c-.5f*sinf(z*.3f))/1.6f))*sm(-.75f,.1f,sinf(z*.17f+.6f));
    return sandY+h;
}
}
static void slotCanyon(){
    using namespace slot;
    cam.set(3,20,30);
    cam.eye.x+=centre(30,0);cam.eye.y-=2.3f;
    sun=norm(V{.13f,.97f,-.2f});sunX=.56f;sunY=.1f;
    V gold=mix(stock::ORANGE,stock::YELLOW,.55f);
    V cool=mix(stock::BLUE,stock::MAGENTA,.35f);
    key=mix(gold,::FOREGROUND,.4f)*5.4f;
    // Sky light from the slit overhead is cool; light thrown back by the
    // sunlit stone is red deepening to gold near the beam.
    dome=mix(cool,::FOREGROUND,.3f)*.62f;
    bounce=mix(stock::RED,stock::ORANGE,.45f)*.72f;
    zenith=horizon=mix(gold,::FOREGROUND,.5f)*.5f;
    haze=mix(mix(stock::RED,stock::BROWN,.5f),cool,.3f)*.3f;
    fogRate=.011f;look.lightSpan=96;look.skyWisps=0;look.glowGain=0;
    look.moss=.1f;look.strata=.7f;look.joints=.4f;look.lamina=.5f;look.laminaFreq=5;
    look.shaft=.0075f;look.shaftNear=.2f;look.shaftFar=40;look.shaftSoft=5;look.shaftDust=1.1f;
    look.lowFog=0;
    look.ambientPos=V{centre(5,0),1,5};look.ambientRange=24;look.ambientFloor=.62f;
    look.ambientShade=mix(cool,::FOREGROUND,.15f)*2.1f;
    look.exposure=1.15f;look.topPeak=.08f;look.topShade=.6f;look.bloom=.05f;look.vignette=.7f;
    look.waterBody=mix(stock::BROWN,cool,.4f)*.1f;look.ripple=.45f;look.skyMirror=.6f;look.fresnel=.45f;
    Isle &oasis=*garden;
    // Water-smoothed walls as two flowing skins, closed over at the top.
    for(int side=-1;side<=1;side+=2){
        auto skin=[=](float u,float v){
            float z=mix(-66.f,34.f,u),y=mix(sandY-1.5f,23.f,v);
            return V{centre(z,y)+side*gap(z,y),y,z};
        };
        bluff(skin,1100,420,tone);
        for(int i=0;i<420;i++){
            V a=skin(i/420.f,1),b=skin((i+1)/420.f,1);
            quad(a,b,b+X*(side*60.f),a+X*(side*60.f),sandstone,CLIFF);
        }
    }
    // Harder beds stand out of the skin as ledges.
    for(int i=0;i<420;i++){
        float z=rnd(-58,24),y=rnd(sandY,12);
        float side=rnd()<.5f?-1:1;
        float bed=noise(V{2,y*.55f,z*.03f});
        if(bed<.6f)continue;
        float r=rnd(.5f,1.6f);
        V p={centre(z,y)+side*(gap(z,y)+r*rnd(.35f,.8f)),y,z};
        V half={r*rnd(1.f,1.4f),r*rnd(.16f,.32f),r*rnd(1.2f,2.4f)};
        boulder(p,half,tone(p)*rnd(.7f,1.15f),rnd(-.3f,.3f),8,CLIFF,2);
        // Flood sand lies on every shelf.
        boulder(p+Y*half.y*.9f-X*side*.1f,{half.x*.8f,half.y*.3f,half.z*.82f},mix(mix(stock::ORANGE,stock::YELLOW,.4f),::FOREGROUND,.2f)*.6f,rnd(-.3f,.3f),7,SAND,1);
    }
    V sand=mix(mix(stock::ORANGE,stock::YELLOW,.4f),::FOREGROUND,.2f)*.6f;
    auto soil=[&](V p){return sand*(.8f+.3f*noise(p*.5f));};
    ground(land,-22,22,-68,cam.eye.z,.3f,soil,SAND);
    for(int i=0;i<300;i++){
        float z=rnd(-50,26),x=centre(z,sandY)+rnd(-1,1)*4.5f;
        V p={x,land(x,z),z};
        if(rock(p+Y*.5f)>.2f)continue;
        float r=powf(rnd(),3)*.8f+.05f;
        boulder(p+Y*r*.1f,{r*rnd(.9f,1.6f),r*rnd(.45f,.8f),r*rnd(.8f,1.3f)},tone(p)*rnd(.6f,1.1f),rnd(0,TAU),7,CLIFF,2);
    }
    // Chockstones wedged where the walls pinch.
    struct C{float z,y,s;};
    for(C c:{C{-3,5.2f,1},C{-9,8.5f,.8f},C{-17,3.6f,.7f},C{-26,5.5f,1},C{12,7.6f,.8f},C{-6,2.2f,.45f}}){
        V p={centre(c.z,c.y),c.y,c.z};
        float w=gap(c.z,c.y);
        boulder(p,{w+.5f,(.6f+.5f*c.s)*std::min(1.6f,w*.6f+.4f),1.2f+c.s},sandstone*.85f,rnd(-.4f,.4f),9,CLIFF,2);
        boulder(p+V{w*.3f,.7f*c.s+.3f,.3f},{w*.45f,.35f,.6f},sandstone*.7f,1.4f,8,CLIFF,2);
        boulder(p+Y*(.75f*c.s+.25f),{w*.6f,.12f,.9f},mix(mix(stock::ORANGE,stock::YELLOW,.4f),::FOREGROUND,.2f)*.6f,.2f,7,SAND,1);
    }
    // A little green where the light and the water meet.
    for(int i=0;i<9000;i++){
        float z=rnd(-22,20),x=centre(z,sandY)+rnd(-1,1)*3.4f;
        V p={x,land(x,z),z};
        if(p.y<sandY-.3f||rock(p+Y*.5f)>-.2f)continue;
        float lit=expf(-sq((z-5)/6));
        if(rnd()>.05f+.5f*lit)continue;
        if(i%40==0)flora::fern(p,rnd(.4f,.9f),mix(::GREEN,::CYAN,rnd())*.6f,2);
        else oasis.tuft(p,rnd(.06f,.2f),6,i%9==0);
    }
    {
        float z=3.5f,x=centre(z,sandY)+1.5f;
        boulder(V{x,land(x,z)-.1f,z},{1.3f,.5f,1.f},sandstone*.8f,.3f,8,CLIFF,2);
        oak(V{x,land(x,z)+.25f,z},3.4f,2,-1);
    }
    for(int i=0;i<16;i++){
        float z=rnd(-44,6),y=rnd(1,9);
        float side=rnd()<.5f?-1:1;
        V p={centre(z,y)+side*(gap(z,y)-.05f),y,z};
        tendril(p,X*(-side*.2f)-Y*.3f,rnd(1.5f,3.5f),rnd(.02f,.04f),2,i%2==0);
    }
    point(V{centre(4,-2)+1,-2.5f,4},gold*2.6f,13);
    point(V{centre(-10,1),1,-10},mix(stock::RED,stock::ORANGE,.5f)*1.2f,16);
    point(V{centre(-34,-2),-2,-34},gold*1.6f,14);
    bedLevel=slot::land;look.murk=2.2f;look.swell=.6f;
    for(int i=0;i<14;i++){
        float z=rnd(-8,22);
        ripples.push_back({V{centre(z,sandY)+rnd(-1,1),sandY-.3f,z},rnd(.2f,.5f),rnd(.3f,.6f),0,0});
    }
    flood(sandY-.3f,[](V p){return p.z>-62;});
}

// ---------------------------------------------------------------- 4
namespace spring {
static const float level=-3.2f;
static float shore(float x,float z){
    float a=atan2f((z-8.5f)/9.f,x/14.f);
    float r=hypotf(x/14.f,(z-8.5f)/9.f);
    return (r-(1+.12f*sinf(3*a+1)+.07f*sinf(7*a)))*7;
}
static float wallZ(float x,float y){return -27-.012f*sq(x-6)-.16f*(y-level);}
static float rock(V p){
    float n=1.8f*signedN(p*.11f)+.8f*signedN(p*.3f+one*2);
    // Two benches break the face and carry plants.
    n+=2.6f*sm(level+4.6f,level+3.6f,p.y)+1.8f*sm(level+9.2f,level+8.4f,p.y);
    return std::min(wallZ(p.x,p.y)+n-p.z,level+13+1.5f*signedN(V{p.x*.1f,1,p.z*.1f})-p.y);
}
static float land(float x,float z){
    float d=shore(x,z);
    float front=sm(12,17,z)*sm(13,6,fabsf(x));
    float h=-.8f+mix(1.5f,1.02f,front)*sm(-.4f,3,d)+.035f*std::max(0.f,d-3)*(1-front);
    h+=.35f*signedN(V{x*.16f,1,z*.16f})*sm(0,5,d)*(1-front)+.06f*signedN(V{x*.8f,2,z*.8f});
    h+=2.2f*sm(8,0,z-wallZ(x,level));
    return level+h;
}
}
static void palmSpring(){
    using namespace spring;
    cam.set(1,31,40);
    sun=norm(V{.72f,.4f,.3f});sunX=1.02f;sunY=.25f;
    fogRate=.0052f;
    key=mix(mix(stock::ORANGE,stock::YELLOW,.6f),::FOREGROUND,.35f)*3.9f;
    dome=mix(::BACKGROUND,::FOREGROUND,.4f)*.6f;
    look.lowFogY=level;look.lowFog=.0016f;
    look.shaft=.0006f;look.shaftNear=.35f;look.shaftFar=40;look.shaftSoft=7;look.shaftDust=.3f;
    look.lightSpan=96;look.ripple=.8f;look.skyMirror=.8f;
    look.waterBody=mix(stock::CYAN,stock::GREEN,.4f)*.12f;
    Isle &oasis=*garden;
    Massif wall{rock,{-48,level-2,-44},{60,level+15,-18},2.7f,.44f,sandstone,tone,2};
    wall.moss=.55f;wall.vines=.34f;wall.flowers=.5f;wall.near=95;wall.far=140;
    wall.ferns=.3f;wall.fernTone=mix(::GREEN,::CYAN,.5f)*.5f;
    wall.make();
    backdrop(level-1,-150,160,-60,40);
    auto soil=[&](V p){
        V sand=mix(mix(stock::ORANGE,stock::YELLOW,.45f),::FOREGROUND,.25f)*.6f;
        float g=sm(20,7,shore(p.x,p.z)+4*signedN(p*.15f));
        return mix(sand*(.85f+.3f*noise(p*.4f)),oasis.grassTone(p)*.55f,g);
    };
    ground(land,-44,44,-30,cam.eye.z,.4f,soil,SAND);
    ground(land,-260,260,-340,-30,7,soil,SAND);
    ground(land,-260,-44,-30,cam.eye.z,6,soil,SAND);
    ground(land,44,260,-30,cam.eye.z,6,soil,SAND);
    for(int i=0;i<200000;i++){
        float x=rnd(-36,36),z=rnd(-24,26);
        V p={x,land(x,z),z};
        float d=shore(x,z);
        if(p.y<level+.06f||rock(p+Y*.5f)>0)continue;
        if(rnd()>sm(19,5,d+4*signedN(p*.15f)))continue;
        float far=len(p-cam.eye);
        if(d<1.6f&&i%7==0&&(z<11||fabsf(x)>12))flora::reeds(p,rnd(1.f,2.4f),far<60?16:8,mix(::GREEN,::YELLOW,rnd(.1f,.5f))*.6f);
        else if(i%90==0)flora::fern(p,rnd(.6f,1.4f),mix(::GREEN,::CYAN,rnd())*.5f,far<56?2:1);
        else oasis.tuft(p,rnd(.1f,.34f)*(z>14?.6f:1),far<56?7:4,i%7==0);
    }
    for(int i=0;i<300;i++){
        float x=rnd(-34,34),z=rnd(-24,24);
        V p={x,land(x,z),z};
        float d=shore(x,z);
        if(d<-2.5f||rock(p+Y*.5f)>0||(d>6&&i%3))continue;
        float r=powf(rnd(),3)*1.5f+.08f;
        boulder(p+Y*r*.1f,{r*rnd(.9f,1.6f),r*rnd(.4f,.75f),r*rnd(.8f,1.3f)},tone(p)*rnd(.6f,1.1f),rnd(0,TAU),7,CLIFF,2);
    }
    struct P{float x,z,h,lean;int q;};
    for(P t:{P{-11.5f,-2.5f,11.f,-.7f,2},P{-7,-5.5f,8.5f,.8f,2},P{-16.5f,1,12.5f,-1,2},P{-19.5f,8,9.5f,-1,2},
             P{10.f,-3,10.f,1,2},P{15.5f,1.5f,12.f,.7f,2},P{5.5f,-6.5f,7.5f,-.8f,2},P{19.5f,7,9,1,2},
             P{-1.5f,-4.5f,6.5f,.5f,2},P{-3,-11,9.5f,-.6f,2},P{-13.5f,-7,7,1,2},P{13,-9,8.5f,-1,2},
             P{-17.5f,14,4.2f,-1,2},P{17,15.5f,3.4f,1,2},
             P{-24,-8,10,1,1},P{25,-10,11,-1,1},P{-28,2,8,-1,1},P{29,6,9,1,1},P{-33,-14,9,1,1},P{34,-15,10,-1,1}})
        flora::palm(V{t.x,land(t.x,t.z)-.2f,t.z},t.h*(fabsf(t.x)>14&&t.z>-5?.62f:.86f),t.lean,t.q);
    // Lily pads drift on the still side of the pool.
    for(int i=0;i<160;i++){
        float x=rnd(-13,13),z=rnd(0,17);
        if(shore(x,z)>-1.2f)continue;
        if(noise(V{x*.3f,5,z*.3f})<.5f)continue;
        V c={x,level+.012f,z};
        float r=rnd(.16f,.34f),a0=rnd(0,TAU);
        V col=mix(::GREEN,::CYAN,rnd())*rnd(.4f,.6f);
        for(int k=0;k<9;k++)tri(c,c+axis(a0+k*.66f)*r,c+axis(a0+(k+1)*.66f)*r,col*(k%2?1.f:.9f),LEAF);
        if(i%2==0)ripples.push_back({c,r*1.5f,.3f,0,0});
    }
    bedLevel=spring::land;
    for(int i=0;i<120;i++){
        float x=rnd(-16,16),z=rnd(-2,19);
        float d=shore(x,z);
        if(d>-.15f||d<-1.6f)continue;
        ripples.push_back({V{x,level,z},rnd(.2f,.45f),rnd(.3f,.7f),0,0});
    }
    flood(level,[](V p){return p.z>-80;});
    flight(.28f,.2f,.14f,6,80,120,1,::DARKER_BACKGROUND*.8f);
}

// ---------------------------------------------------------------- 5
namespace dusk {
static const float valley=-42;
static float riverX(float z){return -16+13*sinf(z*.024f+.4f)+5*sinf(z*.06f);}
static float ledge(V p){
    float n=1.6f*signedN(p*.12f)+.7f*signedN(p*.33f);
    float crown=-9.5f+3.2f*sm(-8,-30,p.x)+1.2f*sm(22,36,p.x)+.5f*n-p.y;
    float edge=p.z-(17+5*sinf(p.x*.09f+1)+n)+.25f*(p.y+10);
    return std::min(crown,edge);
}
static float land(float x,float z){
    float d=fabsf(x-riverX(z))-(8+3*sinf(z*.05f));
    float h=-1+1.8f*sm(-.5f,5,d)+.02f*std::max(0.f,d-5)+1.2f*signedN(V{x*.03f,1,z*.03f})*sm(0,20,d);
    return valley+h;
}
// The cap of a butte: stepped cliffs of bedded stone above the talus.
static float cap(V p,V c,float r,float h){
    float dx=p.x-c.x,dz=(p.z-c.z)*1.2f;
    float rad=hypotf(dx,dz),v=(p.y-c.y)/h;
    V dir=V{dx,0,dz}/(rad+.001f);
    float broad=1+.24f*signedN(dir*1.3f+c*.07f)+.11f*signedN(dir*3.7f+c*.03f);
    float fins=.1f*signedN(V{dir.x*6,v*1.3f,dir.z*6}+c*.05f)+.04f*signedN(V{dir.x*15,v*3,dir.z*15});
    float step=.17f*sm(.7f,.64f,v)+.1f*sm(.88f,.84f,v)+.22f*sm(.5f,.42f,v);
    float R=r*(broad*(.74f+step)+fins);
    float top=c.y+h*(1+.05f*signedN(dir*2.1f+c*.05f)+.03f*signedN(V{p.x*.15f,1,p.z*.15f}));
    return std::min(R-rad,top-p.y);
}
static void butte(V c,float r,float h,int quality,float cell){
    Massif m{[=](V p){return cap(p,c,r,h);},{c.x-r*1.5f,c.y+h*.3f,c.z-r*1.3f},{c.x+r*1.5f,c.y+h*1.12f,c.z+r*1.3f},
             cell,.5f,sandstone,tone,quality};
    m.moss=.12f;m.vines=0;m.rubble=.75f;m.near=600;m.far=900;m.flowers=0;
    m.make();
    // Talus: a smooth apron of scree with fallen blocks on it.
    auto apron=[=](float u,float v){
        V dir=axis(TAU*u);
        float broad=1+.24f*signedN(dir*1.3f+c*.07f)+.11f*signedN(dir*3.7f+c*.03f);
        float R=r*(broad*(.96f+1.25f*sq(1-v))+.07f*signedN(V{dir.x*9,v*2,dir.z*9}+c*.1f));
        return V{c.x+dir.x*R,c.y+h*.46f*v,c.z+dir.z*R/1.2f};
    };
    auto scree=[](V p){return mix(sandstone,mix(stock::ORANGE,stock::BROWN,.5f),.4f)*(.62f+.2f*noise(p*.2f));};
    bluff(apron,quality>=2?360:160,quality>=2?60:30,scree);
    int blocks=quality>=2?260:70;
    for(int i=0;i<blocks;i++){
        V p=apron(rnd(),sq(rnd())*.95f);
        float s=cell*rnd(.12f,.55f)*(i%9==0?1.8f:1);
        boulder(p+Y*s*.2f,{s*rnd(.8f,1.5f),s*rnd(.4f,.8f),s*rnd(.8f,1.3f)},tone(p)*rnd(.6f,1.1f),rnd(0,TAU),7,CLIFF,quality);
    }
}
}
static void mesaDusk(){
    using namespace dusk;
    cam.set(5,64,72);
    sun=norm(V{-.82f,.2f,.1f});sunX=.12f;sunY=.56f;
    key=mix(stock::ORANGE,stock::RED,.22f)*3.5f;
    dome=mix(stock::BLUE,stock::MAGENTA,.3f)*.32f;
    bounce=mix(stock::MAGENTA,stock::BLUE,.5f)*.17f;
    zenith=mix(stock::BLUE,stock::FOREGROUND,.55f)*.5f;
    horizon=mix(mix(stock::ORANGE,stock::RED,.35f),stock::YELLOW,.3f)*.9f;
    haze=mix(mix(stock::ORANGE,stock::MAGENTA,.35f),stock::BLUE,.22f)*.44f;
    cloudShade=mix(stock::MAGENTA,stock::BLUE,.5f)*.3f;
    cloudTop=mix(stock::ORANGE,stock::RED,.3f)*.9f;
    fogRate=.0046f;look.lightSpan=380;
    look.glow=mix(stock::ORANGE,stock::YELLOW,.4f);look.glowGain=.6f;look.skyWisps=1.1f;
    look.lowFog=.0026f;look.lowFogY=valley;look.lowFogScale=14;
    look.lowFogCol=mix(mix(stock::ORANGE,stock::MAGENTA,.3f),::FOREGROUND,.25f)*.55f;
    look.shaft=0;look.moss=.2f;look.strata=.7f;
    look.waterBody=mix(stock::BLUE,stock::FOREGROUND,.5f)*.25f;look.ripple=.5f;look.swell=.6f;look.skyMirror=1.5f;look.fresnel=.8f;
    look.poolWarm=.75f;
    look.topPeak=.07f;look.topShade=.5f;look.exposure=1.08f;
    Isle &oasis=*garden;
    Massif rim{ledge,{-52,-24,8},{52,-3,44},2.5f,.44f,sandstone,tone,2};
    rim.moss=.45f;rim.vines=.1f;rim.flowers=.5f;rim.near=110;rim.far=160;
    rim.make();
    for(int i=0;i<9000;i++){
        V p={rnd(-46,46),-4,rnd(18,40)};
        if(ledge(p-Y*6)<0)continue;
        for(int g=0;g<80&&ledge(p)<0;g++)p.y-=.1f;
        oasis.tuft(p+Y*.3f,rnd(.12f,.42f),6,i%6==0);
    }
    oak(V{-21,-6.6f,25},7.5f,2,1);
    oak(V{30,-8.4f,27},3.8f,2,-1);
    auto soil=[&](V p){
        V sand=mix(mix(stock::ORANGE,stock::RED,.3f),stock::BROWN,.3f)*.6f;
        float g=sm(26,8,fabsf(p.x-riverX(p.z))+7*signedN(p*.04f));
        return mix(sand*(.85f+.3f*noise(p*.1f)),mix(::GREEN,::CYAN,.3f)*.3f,g*.85f);
    };
    ground(land,-320,320,-520,20,2.5f,soil,SAND);
    // Buttes of stacked strata, nearest first; haze takes the far ones.
    butte(V{40,valley,-84},24,60,2,7.f);
    butte(V{13,valley,-60},5.6f,42,2,3.4f);
    butte(V{-92,valley,-100},15,40,2,5.5f);
    butte(V{96,valley,-170},36,64,1,10);
    butte(V{-22,valley,-250},26,52,1,9);
    butte(V{-140,valley,-250},46,62,1,12);
    butte(V{58,valley,-320},32,54,1,11);
    // Life in the valley: palms along the river, mist lying on the water.
    for(int i=0;i<260;i++){
        float z=rnd(-300,-40),x=riverX(z)+(rnd()<.5f?-1:1)*rnd(11,22);
        flora::palm(V{x,land(x,z)-.2f,z},rnd(5,9.5f),rnd()<.5f?1:-1,z>-150?1:0);
    }
    V mistTone=mix(mix(stock::ORANGE,stock::MAGENTA,.3f),::FOREGROUND,.45f)*.5f;
    for(float z:{-70.f,-105.f,-140.f,-185.f,-240.f})
        vapor(V{riverX(z)+rnd(8,16),valley+3.f,z},18+.05f*-z,2.f,.2f,mistTone);
    flood(valley,[](V p){return p.z<0&&p.z>-330&&p.y<valley+16;});
    flight(.47f,.3f,.13f,7,80,110,.75f,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 6
namespace alcove {
static const float pool=-5.6f;
// The wall runs away from the camera to the left; `reach` is the distance
// out from it, under the roof.
static float wallX(float z){return 3+.72f*z+1.6f*sinf(z*.21f);}
static float rock(V p){
    float n=1.f*signedN(p*.17f)+.45f*signedN(p*.45f+one*3);
    float reach=wallX(p.z)-p.x;
    float hollow=3.2f*sm(pool-2,pool+5,p.y)*sm(6.5f,1,p.y);
    float wall=-reach-hollow+n;
    float roofY=4.3f+.3f*std::max(0.f,reach)+.6f*signedN(V{p.x*.2f,2,p.z*.2f});
    float roof=std::min(p.y-roofY,11.5f+2*signedN(V{p.z*.15f,5,1})-reach+n);
    float d=std::max(wall,roof);
    return std::min(d,p.z+15.5f+.35f*(p.y-pool)+n);
}
static float land(float x,float z){
    float reach=wallX(z)-x;
    float d=fabsf(reach-7.2f-1.2f*sinf(z*.3f))-(4.2f+.8f*sinf(z*.5f+1))+2.5f*sm(-6,-11,z)+2*sm(16,20,z);
    float h=-.7f+1.2f*sm(-.1f,1.6f,d)+.03f*std::min(20.f,std::max(0.f,d))+.16f*signedN(V{x*.5f,3,z*.5f})*sm(17,11,reach);
    h-=5.f*sm(14,24,reach)+1.6f*sm(18,30,z);
    return pool+h;
}
static V roof(float x,float z){
    V q={x,-1,z};
    for(int i=0;i<140&&rock(q)<0;i++)q.y+=.1f;
    return q;
}
}
static void hangingGarden(){
    using namespace alcove;
    cam.set(-1.5f,25,33);cam.eye.x-=2;
    sun=norm(V{-.5f,.6f,.62f});sunX=-.05f;sunY=.3f;
    key=mix(mix(stock::ORANGE,stock::YELLOW,.6f),::FOREGROUND,.4f)*3.9f;
    V shadeTint=mix(mix(stock::CYAN,stock::BLUE,.4f),::FOREGROUND,.35f);
    dome=shadeTint*.34f;
    bounce=mix(mix(stock::GREEN,stock::YELLOW,.4f),::FOREGROUND,.3f)*.3f;
    fogRate=.008f;look.lightSpan=84;
    look.moss=1.85f;look.mossTint=mix(stock::GREEN,stock::CYAN,.3f)*.75f;look.strata=.5f;
    look.lowFogY=pool-5;look.lowFog=.004f;
    look.shaft=.0009f;look.shaftNear=.3f;look.shaftFar=30;look.shaftSoft=8;look.shaftDust=.3f;
    look.ambientPos=V{-12,-1,10};look.ambientRange=22;look.ambientFloor=.5f;look.ambientShade=shadeTint*1.3f;
    look.waterBody=mix(stock::CYAN,stock::GREEN,.5f)*.1f;look.ripple=.7f;look.skyMirror=.6f;
    look.topPeak=.05f;look.topShade=.78f;look.wet=1.25f;
    Isle &oasis=*garden;
    Massif cave{rock,{-26,pool-2,-17},{26,11,22},2.1f,.44f,sandstone,tone,2};
    cave.moss=.5f;cave.vines=.3f;cave.roots=.2f;cave.flowers=.55f;cave.rubble=.5f;cave.near=80;
    cave.ferns=.95f;cave.fernTone=mix(::GREEN,::CYAN,.5f)*.55f;
    cave.make();
    backdrop(pool-5.5f,-80,110,-36,34);
    auto soil=[&](V p){
        V sand=mix(mix(stock::ORANGE,stock::YELLOW,.45f),::FOREGROUND,.25f)*.55f;
        float reach=wallX(p.z)-p.x;
        float g=sm(13,5,reach+2*signedN(p*.3f));
        return mix(sand*(.85f+.3f*noise(p*.07f)),mix(::GREEN,::CYAN,.3f)*(.3f+.12f*noise(p*.05f)),g);
    };
    ground(land,-40,30,-18,cam.eye.z,.3f,soil,SAND);
    ground(land,-110,30,-90,-18,.45f,soil,SAND);
    ground(land,-110,-40,-18,cam.eye.z,.45f,soil,SAND);
    ground(land,-260,260,-340,-90,7,soil,SAND);
    // The seep line: ferns root in every joint of the wet wall.
    for(int i=0;i<5200;i++){
        float z=rnd(-14,20);
        V p={wallX(z)-8,rnd(pool+.5f,6.5f),z};
        if(rock(p)>0)continue;
        int guard=0;
        while(rock(p)<0&&guard++<140)p.x+=.1f;
        if(guard>=140)continue;
        float band=sm(.3f,.7f,noise(V{p.z*.22f,p.y*.6f,3}))+.6f*sm(1,-5,p.y);
        if(rnd()>band)continue;
        if(i%3==0)flora::fern(p-X*.1f,rnd(.6f,1.9f),mix(::GREEN,::CYAN,rnd())*rnd(.45f,.62f),2);
        else if(i%3==1)oasis.tuft(p-X*.05f,rnd(.1f,.3f),7,i%4==1);
        else tendril(p,-X*rnd(.1f,.3f)-Y*.3f+Z*rnd(-.1f,.1f),rnd(1.f,3.6f),rnd(.02f,.045f),1,true);
    }
    // Creepers hang from the underside, well inside the lip, so the top
    // of the picture stays plain rock.
    for(int i=0;i<150;i++){
        float z=rnd(-12,18);
        V p=roof(wallX(z)-rnd(1.5f,8.5f),z);
        if(p.y>8)continue;
        tendril(p-Y*.2f,axis(rnd(0,TAU))*.1f-Y*.3f,rnd(1.2f,4.5f),rnd(.02f,.05f),2,i%4!=0);
    }
    for(int i=0;i<60000;i++){
        float z=rnd(-14,24),x=wallX(z)-rnd(0,22);
        V p={x,land(x,z),z};
        if(p.y<pool+.05f||rock(p+Y*.4f)>0)continue;
        float reach=wallX(z)-x;
        if(rnd()>sm(14,5,reach+2*signedN(p*.3f))+.04f)continue;
        if(reach<9&&p.y<pool+.5f&&i%5==0)flora::reeds(p,rnd(.6f,1.5f),12,mix(::GREEN,::YELLOW,rnd(.1f,.4f))*.6f);
        else if(i%40==0)flora::fern(p,rnd(.5f,1.2f),mix(::GREEN,::CYAN,rnd())*.55f,2);
        else oasis.tuft(p,rnd(.08f,.26f),7,i%6==0);
    }
    for(int i=0;i<260;i++){
        float z=rnd(-14,22),x=wallX(z)-rnd(0,20);
        V p={x,land(x,z),z};
        if(rock(p+Y*.4f)>0)continue;
        float r=powf(rnd(),3)*1.1f+.07f;
        boulder(p+Y*r*.1f,{r*rnd(.9f,1.6f),r*rnd(.45f,.8f),r*rnd(.8f,1.3f)},tone(p)*rnd(.55f,1.f),rnd(0,TAU),7,CLIFF,2);
    }
    // The seep curtain: water leaves the lip of the overhang in thin
    // strands that break into beads, and rings spread where they land.
    using falls_detail::Jet;
    using falls_detail::bead;
    look.foamGain=.95f;
    fallFx=true;
    cataract=roof(wallX(6)-9.6f,6);
    impacts[0]=impacts[1]=V{cataract.x,pool,cataract.z};
    for(int i=0;i<90;i++){
        float z=mix(-8.f,17.f,(i+rnd(.1f,.9f))/90)+1.5f*signedN(V{i*.7f,1,2});
        float reach=9.5f+.7f*sinf(z*.6f)+rnd(-.3f,.3f);
        float x=wallX(z)-reach;
        V top=roof(x,z);
        if(top.y>9.5f)continue;
        float bottom=std::max(pool,land(x,z));
        bool thick=noise(V{z*.45f,3,1})>.55f;
        V tone2=mix(::BLUE,::FOREGROUND,rnd(.4f,.9f));
        // Each seep is a few threads side by side: whole near the lip,
        // then breaking into dashes and beads as they gather speed.
        for(int th=0;th<(thick?4:1);th++){
            float sx=x+rnd(-.14f,.14f)*(th?1:0),sz=z+rnd(-.1f,.1f)*(th?1:0);
            float fall=top.y-bottom,w0=rnd(.005f,.011f)*(thick?1.3f:1),whole=rnd(.25f,.6f),phase=rnd(0,TAU);
            for(float d=0;d<fall;){
                float f=d/fall,seg=rnd(.12f,.4f)*(1+2*f);
                bool gap=f>whole&&rnd()<.25f+.5f*(f-whole);
                if(!gap){
                    float wa=w0*(1-.55f*f),sway=.02f*sinf(phase+d*2.1f);
                    V a={sx+sway,top.y-d,sz},b2={sx+.02f*sinf(phase+(d+seg)*2.1f),top.y-std::min(fall,d+seg),sz};
                    V m=mix(a,b2,.45f),col=tone2*rnd(.6f,1.15f);
                    float head=d<.01f?1:.25f;
                    quad(a-X*wa*head,a+X*wa*head,m+X*wa,m-X*wa,col,FOAM);
                    tri(m-X*wa,m+X*wa,b2,col*.9f,FOAM);
                }
                d+=seg*(gap?.7f:1);
            }
            for(int k=0;k<(thick?10:7);k++){
                float y=mix(top.y,bottom,powf(rnd(),.5f));
                bead(V{sx+rnd(-.1f,.1f),y,sz+rnd(-.08f,.08f)},-Y*sqrtf(31.4f*(top.y-y))*.35f,rnd(.008f,.02f),::FOREGROUND*rnd(.9f,1.5f));
            }
        }
        if(bottom<=pool+.02f){
            V hit={x,pool+.012f,z+.1f};
            falls_detail::fountain(hit,thick?1.9f:1.3f,.07f,thick?30:12);
            ripples.push_back({hit,thick?.42f:.26f,thick?1.1f:.7f,thick?.35f:0,0});
        }
        // Dark wet streaks down the rock where each seep emerges.
        if(i%2==0)tendril(top+X*rnd(.3f,1.5f),X*.05f-Y*.3f,rnd(.8f,2.2f),rnd(.02f,.04f),1,true);
    }
    vapor(V{wallX(5)-9.5f,pool+.5f,5},7,.8f,.22f,mistCol*.8f);
    for(int i=0;i<12;i++){
        float z=rnd(-34,6),x=wallX(z)-rnd(17,34);
        flora::palm(V{x,land(x,z)-.2f,z},rnd(5.5f,9.5f),rnd()<.5f?1:-1,2);
    }
    for(int i=0;i<40;i++){
        float z=rnd(-150,-45),x=-34+rnd(-1,1)*16-.12f*z;
        flora::palm(V{x,land(x,z)-.2f,z},rnd(5,10),rnd()<.5f?1:-1,1);
    }
    look.fallBlur=.0012f;bedLevel=alcove::land;
    flood(pool,[](V p){return p.z>-40;});
}

static void compose(){
    world();
    switch(scene){
    case 1: archOasis();break;
    case 2: rimfall();break;
    case 3: slotCanyon();break;
    case 4: palmSpring();break;
    case 5: mesaDusk();break;
    case 6: hangingGarden();break;
    }
}
} // namespace redrock
static void compose(){redrock::compose();}
