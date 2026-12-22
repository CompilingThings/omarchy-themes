// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Hollow: six views of a limestone cavern, its hidden lake and the
// openings in its roof.
namespace hollow {
using namespace terra;

static V limestone,deepBlue,shine,mistCol,sunTint,fernTone;

// Roles and the look shared by every picture; each view then sets its
// own camera, sun and air.
static void world(){
    ::BACKGROUND=stock::LIGHTER_BACKGROUND;
    ::DARKER_BACKGROUND=stock::DARKER_BACKGROUND;
    ::FOREGROUND=stock::FOREGROUND;
    ::LIGHT_FOREGROUND=stock::DARK_FOREGROUND;
    ::MUTED=stock::MUTED;
    ::BROWN=stock::BROWN;
    ::GREEN=stock::GREEN;
    ::CYAN=mix(stock::GREEN,stock::CYAN,.3f);
    ::BLUE=mix(stock::CYAN,stock::FOREGROUND,.45f);
    ::YELLOW=stock::YELLOW;::ORANGE=stock::ORANGE;::RED=stock::RED;::MAGENTA=stock::MAGENTA;
    deepBlue=mix(stock::BLUE,stock::CYAN,.45f);
    limestone=mix(stock::MUTED,stock::BROWN,.6f)*1.15f;
    shine=mix(stock::CYAN,stock::BRIGHT_CYAN,.5f);
    sunTint=mix(mix(stock::YELLOW,stock::ORANGE,.3f),stock::LIGHT_FOREGROUND,.5f);
    mistCol=mix(deepBlue,stock::FOREGROUND,.5f)*.36f;
    fernTone=mix(stock::GREEN,::CYAN,.5f);

    sun=norm(V{-.25f,.9f,.35f});sunX=.55f;sunY=-.1f;
    key=sunTint*5.8f;
    dome=mix(deepBlue,stock::FOREGROUND,.3f)*.95f;
    bounce=mix(mix(deepBlue,stock::GREEN,.4f),stock::YELLOW,.3f)*.3f;
    haze=mix(deepBlue,stock::MUTED,.4f)*.2f;
    zenith=horizon=haze;
    cloudShade=haze;cloudTop=stock::FOREGROUND*.5f;
    fogRate=.006f;
    look.cloudFloor=-1000;look.glow=stock::YELLOW;look.glowGain=0;look.skyWisps=0;
    look.enclosed=true;
    look.moss=1.5f;look.mossTint=mix(stock::GREEN,stock::CYAN,.12f)*.8f;
    look.shaft=.006f;look.shaftNear=.3f;look.shaftFar=60;look.shaftSoft=10;look.shaftDust=.7f;look.shaftSteps=2;
    look.lightSpan=150;
    look.ambientFloor=.26f;look.ambientShade=mix(deepBlue,stock::FOREGROUND,.5f);
    look.flowerA=stock::FOREGROUND;look.flowerB=mix(stock::BRIGHT_CYAN,stock::FOREGROUND,.5f);
    look.waterBody=mix(mix(deepBlue,stock::GREEN,.3f),stock::BACKGROUND,.4f)*.16f;look.ripple=.55f;look.skyMirror=.5f;
    look.lowFog=.01f;look.lowFogScale=3.5f;look.lowFogCol=mix(deepBlue,stock::FOREGROUND,.4f)*.34f;
    look.exposure=1.25f;look.topPeak=.07f;look.topShade=.5f;look.bloom=.06f;look.vignette=.7f;
    look.fallBlur=.0028f;look.wet=.7f;
    static Isle moss(V{0,-10,0},10,1,1,2);
    garden=&moss;
    moss.turf=mix(stock::GREEN,stock::CYAN,.12f)*.7f;
}

// Dripstone grows in rings: a stack of thin rounded beds, widest at the
// root. `dir` is -1 for a stalactite and +1 for a stalagmite.
static void dripstone(V root,float length,float radius,float dir,V col,int q){
    float y=-radius*.4f,last=radius*1.3f;
    while(y<length){
        float t=sat(y/length);
        float r=std::min(last*1.04f,radius*(.1f+.9f*powf(1-t,.8f))*rnd(.8f,1.18f));
        last=r;
        float h=std::max(r*rnd(.3f,.85f),length*.022f);
        V p=root+Y*(dir*(y+h))+V{rnd(-1,1),0,rnd(-1,1)}*(r*.24f);
        boulder(p,{r,h*1.2f,r*rnd(.85f,1.1f)},col*rnd(.68f,1.12f),rnd(0,TAU),r>radius*.3f?7:6,CLIFF,r>.25f?q:q-1);
        y+=h*1.7f;
    }
}
// A column where the two have met: thick at both ends, with a waist.
static void column(V foot,float height,float radius,V col,int q){
    float y=-radius*.3f;
    while(y<height+radius*.3f){
        float t=sat(y/height);
        float r=radius*(.5f+.5f*sq(2*t-1)+.25f*sq(sq(2*t-1)))*rnd(.86f,1.16f);
        float h=r*rnd(.28f,.5f);
        V p=foot+Y*(y+h)+V{rnd(-1,1),0,rnd(-1,1)}*(r*.12f);
        boulder(p,{r,h*1.2f,r*rnd(.85f,1.1f)},col*rnd(.68f,1.12f),rnd(0,TAU),7,CLIFF,q);
        y+=h*1.7f;
    }
}
template<class C>
static V roofOver(C cave,float x,float z,float from){
    V q={x,from,z};
    for(int i=0;i<160&&cave(q)<0;i++)q.y+=.2f;
    return q;
}
// The ground above the cave: a lid that follows the rock, with openings
// wherever the cave breaks through.
template<class C>
static void lid(C cave,float y,float x0,float x1,float z0,float z1,float step=1){
    for(float x=x0;x<x1;x+=step)for(float z=z0;z<z1;z+=step){
        V m={x+step*.5f,y-.6f,z+step*.5f};
        if(cave(m)<0&&cave(m+X*step)<0&&cave(m-X*step)<0&&cave(m+Z*step)<0&&cave(m-Z*step)<0)continue;
        quad(V{x,y,z},V{x+step,y,z},V{x+step,y,z+step},V{x,y,z+step},limestone,STONE);
    }
}

// ---------------------------------------------------------------- 1
namespace vault {
static const float lake=-10;
static const V holeAt{4,0,-12.5f},hole2{-13,0,-33},isletAt{14.5f,0,-19.5f};
static float roofY(float x,float z){
    return 9+5.5f*sm(-20,-42,z)-1.3f*sm(-8,18,z)+1.3f*signedN(V{x*.11f,3,z*.11f});
}
static float cave(V p){
    float n=2.2f*signedN(p*.07f)+1.2f*signedN(p*.19f+one*5)+.5f*signedN(p*.45f);
    float hw=31-.3f*std::max(0.f,p.z+6);
    float top=roofY(p.x,p.z);
    float cav=1-sqrtf(sq(p.x/hw)+sq(std::max(0.f,p.y+3)/(top+3))+sq(std::max(0.f,-(p.z+14))/33));
    float d=-cav*14+n;
    // A side passage leads off at the back left; a low gallery runs
    // behind the back wall.
    float tunnel=1-sqrtf(sq((p.x+21)/9)+sq((p.y+5)/8)+sq((p.z+52)/18));
    d=std::min(d,-tunnel*8+.5f*n);
    // A buttress of the back wall stands under the far rim of the opening.
    float bay=1-sqrtf(sq((p.x-6)/11.5f)+sq((p.z+34.5f)/13.5f))+.03f*(p.y-12.5f);
    d=std::max(d,bay*10+.6f*n);
    float gallery=1-sqrtf(sq((p.x+12)/13)+sq((p.y+.5f)/4.2f)+sq((p.z+52)/11));
    d=std::min(d,-gallery*5+.3f*n);
    if(p.y>top-9){
        float hole=8.3f+1.7f*signedN(p*.4f)+.4f*n-hypotf(p.x-holeAt.x,p.z-holeAt.z);
        d=std::min(d,-hole);
        float second=4.8f+1.2f*signedN(p*.4f+one*3)-hypotf(p.x-hole2.x,p.z-hole2.z);
        d=std::min(d,-second);
    }
    return d;
}
static float land(float x,float z){
    float h=-12.6f+5.6f*sm(8,18,-x+.25f*z)+5.f*sm(9,19,x+.3f*z-4)+4*sm(-40,-47,z);
    h+=5.2f*expf(-(sq(x-isletAt.x)/30+sq(z-isletAt.z)/16));
    h+=3.6f*sm(-49,-56,z)*sm(14,8,fabsf(x+12));
    h+=4.4f*expf(-(sq(x-hole2.x-5)/40+sq(z-hole2.z+7)/26));
    h+=.5f*signedN(V{x*.21f,4,z*.21f})+.16f*signedN(V{x*.8f,6,z*.8f});
    return h;
}
}
static void skylightFall(){
    using namespace vault;
    cam.set(-4,40,50);cam.eye.y-=3;
    look.lowFogY=lake;
    fogRate=.009f;look.fogStart=1.36f;look.lowFog=.004f;look.fresnel=.04f;
    look.foamSun=1.4f;look.foamShade=.62f;look.lakeGlint=.5f;look.fallBlur=.0005f;sunX=3;look.shaft=.015f;look.shaftSoft=8;look.shaftDust=1.2f;look.glowHalo=.4f;
    Isle &moss=*garden;
    skylights.push_back({V{9,-3,-19},one*1.f,24});
    skylights.push_back({V{hole2.x+5,-5,hole2.z-8},one*.7f,13});
    skylights.push_back({V{-12,-6,-54},mix(shine,one,.3f)*.5f,12});

    Massif walls{cave,{-42,-13,-78},{42,14,28},3.4f,.42f,limestone,nullptr,2};
    walls.moss=.45f;walls.vines=.2f;walls.flowers=.2f;walls.roots=.4f;walls.rubble=.5f;walls.near=66;walls.far=100;
    walls.ferns=.14f;walls.fernTone=fernTone*.5f;
    walls.solid=true;
    walls.make();
    lid(cave,14,-90,90,-90,90,1);
    auto floor=[&](V p){
        float m=noise(p*.3f);
        return mix(limestone*.6f,moss.turf*.42f,sm(.3f,.7f,m+.2f*sm(lake,lake+2.5f,p.y)));
    };
    ground(land,-42,42,-78,50,.6f,floor,CLIFF);
    seed=1101;
    for(int i=0;i<900;i++){
        float x=rnd(-38,38),z=rnd(-50,46);
        V p={x,land(x,z),z};
        if(p.y<lake-.5f||cave(p+Y)>0)continue;
        float r=powf(rnd(),3)*(z>8?.9f:1.7f)+.1f;
        boulder(p+Y*r*.12f,{r*rnd(.9f,1.5f),r*rnd(.45f,.8f),r*rnd(.8f,1.3f)},limestone*rnd(.6f,1.25f),rnd(0,TAU),7,CLIFF,z>-30?2:1);
    }
    seed=1102;
    for(int i=0;i<90000;i++){
        float x=rnd(-38,38),z=rnd(-50,46);
        V p={x,land(x,z),z};
        if(p.y<lake+.05f||cave(p+Y)>0)continue;
        float lit=expf(-(sq(x-isletAt.x)+sq(z-isletAt.z))/60)+.6f*expf(-(sq(x-hole2.x)+sq(z-hole2.z))/40);
        float d=len(p-cam.eye);
        if(i%22==0)flora::fern(p,rnd(.7f,1.9f),mix(::GREEN,::CYAN,rnd())*(.4f+.25f*lit),d<70?2:1);
        else moss.tuft(p,rnd(.08f,.3f)*(1+lit),d<70?6:4,lit>.3f&&i%5==0);
    }
    oak(V{isletAt.x+1.4f,land(isletAt.x+1.4f,isletAt.z)-.2f,isletAt.z},5.2f,2,1);
    // Bedded slabs ring the islet and step down into the water.
    for(int i=0;i<26;i++){
        float a=rnd(0,TAU),d=rnd(.55f,1.05f);
        V p={isletAt.x+cosf(a)*5.4f*d,0,isletAt.z+sinf(a)*4*d};
        p.y=std::max(lake-.3f,land(p.x,p.z)-.3f);
        float r=rnd(.7f,1.7f);
        boulder(p,{r*rnd(1,1.5f),r*rnd(.32f,.5f),r},limestone*rnd(.7f,1.2f),rnd(0,TAU),8,CLIFF,2);
    }
    // Steps of mossy slab on the near shore carry the first toadstools.
    seed=1103;
    struct S{float x,z,r,up;};
    for(S t:{S{-8.6f,23,2.7f,.0f},S{-11.3f,19.5f,2.4f,.7f},S{-6.2f,27.5f,2.f,-.3f},S{-12.5f,24.5f,2.6f,1.3f},S{9.8f,25,2.2f,-.2f},S{12.8f,21,2.4f,.6f}}){
        V c={t.x,land(t.x,t.z)+t.up,t.z};
        boulder(c,{t.r*1.15f,.55f,t.r*.85f},limestone*rnd(.8f,1.05f),rnd(-.4f,.4f),9,CLIFF,2);
        boulder(c+V{rnd(-.5f,.5f),.6f,rnd(-.3f,.3f)},{t.r*.7f,.3f,t.r*.6f},moss.turf*.3f,rnd(-.4f,.4f),7,GRASS,2);
        float top=c.y+.85f;
        for(int k=0;k<60;k++)moss.tuft(c+V{rnd(-1,1)*t.r*.7f,.82f,rnd(-1,1)*t.r*.5f},rnd(.08f,.2f),6,k%7==0);
        flora::colony(V{c.x+rnd(-.6f,.6f),0,c.z+rnd(-.3f,.5f)},rnd(.55f,.8f),9,shine,3.f,3,[=](float,float){return top;},1.3f);
        for(int k=0;k<3;k++)flora::fern(c+V{rnd(-1,1)*t.r,.3f,rnd(.2f,1)*t.r*.8f},rnd(.8f,1.5f),fernTone*rnd(.4f,.6f),2);
    }
    seed=1104;
    struct M{float x,z,s;int n;};
    for(M m:{M{-14,8,.42f,6},M{15.5f,13,.42f,6},
             M{19,4,.36f,5},M{-19,-4,.36f,5},M{-15,-37,.4f,6},M{-22,-41,.3f,5},M{18.5f,-17.5f,.2f,4},M{24,-8,.3f,4},
             M{-24,-15,.3f,4},M{-6,-55,.4f,6},M{-16,-56,.4f,6},M{-11,-58,.36f,5},M{-20,-52,.3f,5}})
        flora::colony(V{m.x,0,m.z},m.s*1.5f,m.n+2,shine,3.f,len(V{m.x,0,m.z}-cam.eye)<60?2:1,land);
    // Roots and creepers hang through the openings; dripstone elsewhere.
    seed=1105;
    for(int i=0;i<40;i++){
        float a=rnd(0,TAU),r=rnd(4.2f,5.6f);
        V p=roofOver(cave,hole2.x+r*cosf(a),hole2.z+r*sinf(a),4)-Y*.3f;
        tendril(p,axis(a+PI)*rnd(.02f,.2f)-Y*.3f,rnd(3,10),rnd(.03f,.08f),2,i%3==0);
    }
    for(int i=0;i<130;i++){
        float a=i*TAU/130+rnd(-.05f,.05f),r=rnd(6.6f,9.4f);
        V p=roofOver(cave,holeAt.x+r*cosf(a),holeAt.z+r*sinf(a),3)-Y*.3f;
        if(p.y>13)continue;
        bool root=i%3!=0;
        tendril(p,axis(a+PI)*rnd(.02f,.3f)-Y*.3f,rnd(3,root?15.f:9.f),rnd(.04f,.12f),2,!root);
    }
    for(int i=0;i<260;i++){
        float x=rnd(-32,32),z=rnd(-58,20);
        if(hypotf(x-holeAt.x,z-holeAt.z)<12||hypotf(x-hole2.x,z-hole2.z)<7)continue;
        V p=roofOver(cave,x,z,-2);
        if(p.y<-1||p.y>20)continue;
        float l=rnd(1.2f,7.f)*(.35f+noise(V{x*.2f,1,z*.2f}));
        dripstone(p+Y*.5f,l,l*rnd(.1f,.17f)+.2f,-1,limestone*rnd(.7f,1.f),len(p-cam.eye)<70?2:1);
    }
    // Columns stand in the lake and along the gallery.
    struct C{float x,z,r;};
    for(C c:{C{-13,-21,1.5f},C{-23,-28,1.2f},C{-9,-44,1.1f},C{25,-30,1.4f},C{-17,-46,.9f},C{-22,-47,.8f},C{-4,-47,.8f}}){
        V top=roofOver(cave,c.x,c.z,-4);
        float base=std::min(lake-.6f,land(c.x,c.z)-.4f);
        column(V{c.x,base,c.z},top.y-base+.6f,c.r,limestone*rnd(.75f,1.f),2);
    }
    seed=1106;
    // The fall pours over the far rim of the opening.
    V lip={holeAt.x+.5f,13.6f,holeAt.z};
    for(int i=0;i<80&&cave(lip-Z*.6f)<0;i++)lip.z-=.2f;

    curtain(lip,1.25f,lip.y-lake,limestone,.42f,7.5f,12.5f);
    V foot={lip.x+3.f,lake,lip.z+2.4f};
    impacts[0]=impacts[1]=foot;
    plunge(foot,2.6f,1.3f);
    V lightMist=mix(sunTint,::BLUE,.4f)*.8f;
    vapor(foot+V{.5f,1.3f,1},6,1.7f,.6f,lightMist);
    vapor(foot+V{-3,.8f,2},5,1.1f,.3f,mistCol*2);
    vapor(foot+Y*3.2f+X*.8f,4.2f,2.6f,.16f,lightMist);
    // Light thrown back from the sunlit islet and the foot of the fall.
    point(V{isletAt.x-2,lake+3,isletAt.z+2},mix(stock::YELLOW,stock::GREEN,.3f)*2.2f,30,false);
    point(V{hole2.x+5,lake+2,hole2.z-7},mix(stock::YELLOW,stock::GREEN,.3f)*.8f,16,false);
    point(V{-12,-3,-55},shine*2.6f,17,false);
    flood(lake,[](V p){return true;});
}


// Stones, ferns and turf scattered over whatever ground stands clear of
// the water. `lit` says how much daylight a place gets, 0 to 1.
template<class C,class L,class F>
static void dress(C cave,L land,float lake,float x0,float x1,float z0,float z1,int stones,int plants,F lit,float reach=70){
    Isle &moss=*garden;
    for(int i=0;i<stones;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        V p={x,land(x,z),z};
        if(p.y<lake-.5f||cave(p+Y)>0)continue;
        float r=powf(rnd(),3)*1.5f+.1f;
        boulder(p+Y*r*.12f,{r*rnd(.9f,1.5f),r*rnd(.45f,.8f),r*rnd(.8f,1.3f)},limestone*rnd(.6f,1.25f),rnd(0,TAU),7,CLIFF,len(p-cam.eye)<reach?2:1);
    }
    for(int i=0;i<plants;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        V p={x,land(x,z),z};
        if(p.y<lake+.05f||cave(p+Y)>0)continue;
        float l=lit(p),d=len(p-cam.eye);
        if(i%22==0)flora::fern(p,rnd(.7f,1.9f),mix(::GREEN,::CYAN,rnd())*(.4f+.25f*l),d<reach?2:1);
        else moss.tuft(p,rnd(.08f,.3f)*(1+l),d<reach?6:4,l>.3f&&i%5==0);
    }
}
// Dripstone under the whole roof, thickest where the stone is wettest.
template<class C,class K>
static void drips(C cave,float x0,float x1,float z0,float z1,int n,float longest,float from,K keep,float reach=70){
    for(int i=0;i<n;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        float l=rnd(.2f,1.f)*longest*(.35f+noise(V{x*.2f,1,z*.2f}));
        if(!keep(x,z))continue;
        V p=roofOver(cave,x,z,from);
        if(cave(p)<0)continue;
        dripstone(p+Y*.5f,l,l*rnd(.1f,.17f)+.2f,-1,limestone*rnd(.7f,1.f),len(p-cam.eye)<reach?2:1);
    }
}
// Roots and leafy creepers hanging from the rim of an opening.
template<class C>
static void hang(C cave,V hole,float r0,float r1,int n,float longest,float from,float thick=1){
    for(int i=0;i<n;i++){
        float a=i*TAU/n+rnd(-.05f,.05f),r=rnd(r0,r1);
        V p=roofOver(cave,hole.x+r*cosf(a),hole.z+r*sinf(a),from)-Y*.3f;
        if(cave(p+Y*.6f)<0)continue;
        bool root=i%3!=0;
        tendril(p,axis(a+PI)*rnd(.02f,.3f)-Y*.3f,rnd(.2f,root?1.f:.6f)*longest,rnd(.04f,.12f)*thick,2,!root);
    }
}

// ---------------------------------------------------------------- 2
namespace strand {
static const float lake=-10;
static const V holeAt{10,0,-90};
static float mid(float z){return 5*sinf(z*.03f+.5f)+6*sm(-40,-90,z);}
static float span(float z){return 25+7*sm(-62,-92,z)+3*signedN(V{z*.04f,2,1});}
static float roofY(float x,float z){
    return 1+2.6f*signedN(V{x*.05f,1,z*.05f})+1.4f*signedN(V{x*.13f,2,z*.13f})+9.5f*sm(-18,-78,z);
}
static float cave(V p){
    float n=2.f*signedN(p*.07f)+1.1f*signedN(p*.19f+one*5)+.5f*signedN(p*.45f);
    float top=roofY(p.x,p.z);
    float cav=1-sqrtf(sq((p.x-mid(p.z))/span(p.z))+sq(std::max(0.f,p.y-lake+2)/(top-lake+2))+sq(std::max(0.f,-(p.z+92))/30));
    float d=-cav*12+n;
    float bay=1-sqrtf(sq((p.x-holeAt.x-2)/11.5f)+sq((p.z-holeAt.z+22)/13.5f))+.03f*(p.y-14.5f);
    d=std::max(d,bay*10+.6f*n);
    if(p.y>top-9){
        float hole=8.3f+1.7f*signedN(p*.4f)+.4f*n-hypotf(p.x-holeAt.x,p.z-holeAt.z);
        d=std::min(d,-hole);
    }
    return d;
}
// The near shore: steps of bedded stone rising to the left of the view.
static float bankTop(float x,float z){
    float t=sm(2.4f,-4.2f,x+.2f*z+1.1f*signedN(V{x*.3f,5,z*.3f}));
    t*=sm(-15,-9,z)*sm(13.5f,9,z);
    return lake-.55f+2.35f*t;
}
static const float bankCell=1.05f,bankFlat=.33f,bankLow=-11.1f;
static float bankGround(float x,float z){
    float cy=bankCell*bankFlat;
    return bankLow+(floorf((bankTop(x,z)-bankLow)/cy)+.95f)*cy;
}
static float land(float x,float z){
    float e=fabsf(x-mid(z))/span(z);
    float h=-12.5f+4.2f*sm(.72f,.97f,e)+4*sm(-112,-122,z);
    h+=4.2f*expf(-(sq(x-holeAt.x-9)/30+sq(z-holeAt.z+7)/16));
    h+=2.9f*expf(-(sq(x-8)/14+sq(z+31)/9))+3.1f*expf(-(sq(x+7)/10+sq(z+52)/12))+2.8f*expf(-(sq(x-16)/9+sq(z+60)/14));
    h+=.4f*signedN(V{x*.21f,4,z*.21f})+.14f*signedN(V{x*.8f,6,z*.8f});
    return std::max(h,bankTop(x,z)-1.1f);
}
}
static void mushroomShore(){
    using namespace strand;
    cam.set(-2.5f,12.5f,14);cam.eye.y-=8.55f;
    look.lowFogY=lake;look.lightSpan=250;
    fogRate=.0034f;look.fogStart=1.5f;look.lowFog=.002f;look.fresnel=.03f;
    look.shaft=.02f;look.shaftNear=2;look.shaftFar=140;look.shaftSoft=8;look.shaftDust=1.2f;sunX=3;
    look.foamSun=1.4f;look.foamShade=.62f;look.fallBlur=.0004f;look.glowHalo=.3f;look.lakeGlint=1.1f;look.ripple=.5f;
    look.ambientFloor=.46f;look.exposure=1.25f;look.bloom=.045f;
    Isle &moss=*garden;
    skylights.push_back({V{holeAt.x+5,-3,holeAt.z-7},one*1.f,40});
    seed=2101;
    Massif walls{cave,{-46,-13,-132},{46,16,30},3.6f,.42f,limestone,nullptr,2};
    walls.moss=.4f;walls.vines=.05f;walls.flowers=.1f;walls.roots=.4f;walls.rubble=.5f;walls.near=45;walls.far=80;
    walls.solid=true;
    walls.make();
    lid(cave,16,-110,110,-150,60,1.5f);
    seed=2102;
    Massif bank{[](V p){return bankTop(p.x,p.z)-p.y;},{-13,bankLow,-15},{5,-7.3f,14},bankCell,bankFlat,limestone*1.05f,nullptr,2};
    bank.moss=.8f;bank.vines=.25f;bank.roots=.1f;bank.flowers=0;bank.rubble=.75f;bank.ferns=.16f;bank.fernTone=fernTone*.5f;
    bank.make();
    auto floor=[&](V p){
        float m=noise(p*.3f);
        return mix(limestone*.6f,moss.turf*.42f,sm(.3f,.7f,m+.2f*sm(lake,lake+2.5f,p.y)));
    };
    ground(land,-46,46,-132,30,.6f,floor,CLIFF);
    seed=2103;
    dress(cave,land,lake,-44,44,-124,-16,700,30000,[](V p){return expf(-(sq(p.x-holeAt.x-9)+sq(p.z-holeAt.z+7))/70);},40);
    // The colony: a few great caps over a crowd of small ones.
    seed=2104;
    struct G{float x,z,h,r,lx,lz;};
    for(G g:{G{-2.7f,3.4f,1.75f,.84f,.2f,.1f},G{-1.05f,1.9f,1.02f,.5f,-.1f,.15f},G{-4.1f,.6f,1.35f,.64f,-.2f,0},G{-.2f,4.7f,.62f,.31f,.08f,.05f},
             G{-2.2f,-1.6f,1.15f,.55f,.15f,-.1f},G{-5.f,-3.4f,1.6f,.74f,.1f,.2f},G{.45f,.3f,.52f,.27f,.06f,0},G{-3.4f,5.6f,.8f,.38f,-.12f,.1f},
             G{-6.4f,1.5f,1.f,.48f,.1f,0},G{-1.6f,-5.5f,1.3f,.6f,-.15f,.1f},G{-7.5f,-7,1.5f,.7f,.1f,.1f},G{-3.6f,-9.5f,1.1f,.5f,0,.1f}}){
        V b={g.x,bankGround(g.x,g.z),g.z};
        float d=len(b-cam.eye);
        flora::glowcap(b,g.h,g.r,V{g.lx,0,g.lz},shine*rnd(.9f,1.1f),1.05f,d<18?4:3);
        point(b+Y*(g.h*.9f),shine*(2.4f*g.r+.9f),g.r*9+2.5f);
        int kids=int(5+g.r*9);
        for(int k=0;k<kids;k++){
            float a=rnd(0,TAU),dd=g.r*rnd(.9f,2.6f);
            V c={g.x+cosf(a)*dd,0,g.z+sinf(a)*dd};
            c.y=bankGround(c.x,c.z);
            if(c.y<lake+.1f)continue;
            float hh=g.h*rnd(.12f,.42f);
            flora::glowcap(c,hh,hh*rnd(.4f,.6f),axis(rnd(0,TAU))*hh*rnd(0,.25f),shine*rnd(.85f,1.15f),rnd(.85f,1.1f),d<12&&hh>.3f?4:3);
        }
    }
    // Small ones stand on stones in the shallows and along the far shores.
    seed=2105;
    struct S{float x,z,r;};
    for(S t:{S{2.3f,6.6f,.75f},S{3.6f,2.4f,.55f},S{1.7f,-3.5f,.9f},S{5.4f,-8,.8f},S{-.3f,8.4f,.6f},S{9,-22,1.2f},S{-2,-30,1.3f}}){
        V c={t.x,lake-.05f,t.z};
        boulder(c,{t.r*1.2f,.24f,t.r*.9f},limestone*rnd(.8f,1.f),rnd(0,TAU),9,CLIFF,2);
        float top=c.y+.2f;
        flora::colony(V{c.x,0,c.z},t.r*.42f,7,shine,2.2f,3,[=](float,float){return top;},1.2f);
        for(int k=0;k<24;k++)moss.tuft(c+V{rnd(-1,1)*t.r*.7f,.2f,rnd(-1,1)*t.r*.5f},rnd(.05f,.12f),6,false);
    }
    flora::fern(V{3.3f,lake+.1f,8.6f},1.5f,fernTone*.45f,2);
    flora::fern(V{-4.6f,bankGround(-4.6f,7.5f),7.5f},1.6f,fernTone*.45f,2);
    flora::fern(V{-6,bankGround(-6,3.5f),3.5f},1.9f,fernTone*.5f,2);
    flora::fern(V{-3.2f,bankGround(-3.2f,-3.6f),-3.6f},1.3f,fernTone*.5f,2);
    flora::fern(V{-1.4f,bankGround(-1.4f,7.6f),7.6f},1.1f,fernTone*.5f,2);
    for(S t:{S{-.9f,6.4f,.2f},S{.2f,3.2f,.17f},S{-2.6f,8.4f,.22f}}){
        auto stand=[](float x,float z){return bankGround(x,z);};
        flora::colony(V{t.x,0,t.z},t.r,6,shine,2.f,3,stand,1.5f);
    }
    seed=2106;
    struct M{float x,z,s;int n;};
    for(M m:{M{8,-31,.4f,7},M{-7,-52,.4f,7},M{16,-60,.36f,6},M{-19,-26,.4f,6},M{22,-20,.4f,6},M{-21,-44,.34f,5},M{25,-44,.34f,5},
             M{-24,-70,.34f,5},M{4,-78,.3f,5},M{30,-76,.3f,5}})
        flora::colony(V{m.x,0,m.z},m.s*1.5f,m.n+2,shine,3.f,1,land);
    seed=2107;
    hang(cave,holeAt,6.6f,9.4f,110,15,3);
    drips(cave,-40,40,-120,20,330,5.f,-6,[](float x,float z){return hypotf(x-holeAt.x,z-holeAt.z)>12;},40);
    struct C{float x,z,r;};
    for(C c:{C{2,-38,1.25f},C{-8,-54,1.3f},C{17,-62,1.1f},C{-17,-84,1.4f},C{-2,-100,1.2f},C{34,-92,1.2f},C{-15,-30,1.f}}){
        V top=roofOver(cave,c.x,c.z,-6);
        float base=std::min(lake-.6f,land(c.x,c.z)-.4f);
        column(V{c.x,base,c.z},top.y-base+.6f,c.r,limestone*rnd(.75f,1.f),1);
    }
    seed=2108;
    oak(V{holeAt.x+10,land(holeAt.x+10,holeAt.z-7)-.2f,holeAt.z-7},5.2f,1,1);
    V lip={holeAt.x+.5f,15.6f,holeAt.z};
    for(int i=0;i<80&&cave(lip-Z*.6f)<0;i++)lip.z-=.2f;
    curtain(lip,1.25f,lip.y-lake,limestone,.42f,7.5f,12.5f);
    V foot={lip.x+3.f,lake,lip.z+2.4f};
    plunge(foot,2.6f,1.3f);
    V lightMist=mix(sunTint,::BLUE,.4f)*.8f;
    vapor(foot+V{.5f,1.4f,1},6,1.7f,.6f,lightMist*1.2f);
    vapor(foot+Y*3.4f+X*.8f,4.2f,2.8f,.16f,lightMist*1.2f);
    // Mist lies on the water between the shore and the fall.
    vapor(V{-12,lake+.7f,-40},22,.9f,.2f,mistCol*1.5f);
    vapor(V{14,lake+.6f,-62},26,.8f,.22f,mistCol*1.7f);
    point(V{holeAt.x+6,lake+3,holeAt.z-4},mix(stock::YELLOW,stock::GREEN,.3f)*2.2f,34,false);
    flood(lake,[](V p){return true;});
}

// ---------------------------------------------------------------- 3
namespace well {
static const float lidY=11;
static float rim(V p){return 13.4f+1.7f*signedN(p*.33f)+.9f*signedN(p*.8f+one*2)-hypotf(p.x*.92f,p.z*1.08f);}
static float cave(V p){
    if(p.y>lidY+.5f*signedN(V{p.x*.2f,1,p.z*.2f}))return -1;
    float n=1.7f*signedN(p*.09f)+.9f*signedN(p*.23f+one*5)+.4f*signedN(p*.5f);
    float R=hypotf(p.x,p.z);
    float roof=3.2f-.0048f*R*R+.8f*signedN(V{p.x*.15f,4,p.z*.15f});
    float d=std::max(p.y-roof,R-36)+n;
    if(p.y>roof-4)d=std::min(d,-rim(p));
    return d;
}
}
static void rootCurtain(){
    using namespace well;
    cam.set(-56,35,31);cam.eye+=V{0,7,5};
    sun=norm(V{-.52f,.72f,-.42f});
    {V s=cam.project(cam.eye+sun*500);sunX=s.x/W;sunY=s.y/H;}
    look.glowGain=.25f;V sunAt{sunX,sunY,0};sunX=3;
    V azure=mix(stock::BLUE,stock::CYAN,.55f);
    zenith=mix(azure,stock::FOREGROUND,.2f)*.5f;horizon=mix(azure,stock::FOREGROUND,.38f)*.52f;
    look.glow=sunTint;look.skyWisps=.6f;
    grove::crownSet=grove::needleSet=true;
    grove::crownLo=mix(stock::GREEN,stock::CYAN,.12f)*.8f;grove::crownHi=mix(stock::BRIGHT_GREEN,stock::YELLOW,.25f)*1.15f;
    grove::needleLo=mix(stock::GREEN,stock::CYAN,.3f)*.6f;grove::needleHi=mix(stock::BRIGHT_GREEN,stock::GREEN,.5f);
    key=sunTint*6.6f;
    haze=mix(deepBlue,stock::MUTED,.4f)*.24f;
    fogRate=.004f;look.lowFog=0;look.lightSpan=120;
    look.shaft=.016f;look.shaftCeil=1.5f;look.vineGain=1.5f;look.shaftNear=.1f;look.shaftFar=40;look.shaftSoft=4;look.shaftDust=1.5f;look.shaftSteps=3;
    look.ambientFloor=.4f;look.exposure=1.08f;look.topShade=.62f;look.topPeak=.05f;look.bloom=.07f;
    Isle &moss=*garden;
    moss.bright=mix(stock::GREEN,stock::YELLOW,.3f);
    skylights.push_back({V{0,4,0},mix(sunTint,one,.5f)*1.5f,20});
    skylights.push_back({V{-10,-14,12},one*.5f,22});
    skylights.push_back({V{0,22,0},one*1.6f,30});
    seed=3101;
    Massif roof{cave,{-40,-9,-40},{40,lidY+2.2f,26},1.35f,.4f,limestone,nullptr,2};
    roof.moss=.6f;roof.vines=.05f;roof.flowers=.3f;roof.roots=.45f;roof.rubble=.55f;roof.near=46;roof.far=70;
    roof.ferns=.2f;roof.fernTone=fernTone*.55f;roof.ledgeTrees=0;
    roof.solid=true;
    roof.make();
    // The ground outside, beyond the built rim.
    for(float x=-200;x<200;x+=20)for(float z=-200;z<200;z+=20){
        if(x>=-40&&x<40&&z>=-40&&z<20)continue;
        quad(V{x,lidY-1,z},V{x+20,lidY-1,z},V{x+20,lidY-1,z+20},V{x,lidY-1,z+20},limestone,STONE);
    }
    // Trees lean in over the opening from every side.
    seed=3102;
    for(int i=0;i<40;i++){
        float a=i*TAU/40+rnd(-.06f,.06f);
        V p=axis(a)*rnd(14.8f,18)*V{1.09f,1,.93f};
        if(rim(V{p.x,lidY-1,p.z})>-.6f)p=p*1.15f;
        p.y=lidY+.3f;
        if(i%3==0)oak(p-Y*.3f,rnd(4.5f,7.5f),2,rnd()<.5f?1:-1);
        else pine(p-Y*.2f,rnd(5,10),2);
    }
    seed=3103;
    for(int i=0;i<5200;i++){
        float a=rnd(0,TAU),r=rnd(12.5f,20);
        V p=axis(a)*r;
        if(rim(V{p.x,lidY-1,p.z})>-.3f)continue;
        p.y=lidY+.55f;
        if(i%40==0)flora::fern(p,rnd(.7f,1.5f),fernTone*rnd(.5f,.7f),2);
        else moss.tuft(p,rnd(.15f,.5f),6,i%6==0);
    }
    // Ferns lean out from the lip into the light.
    seed=3108;
    for(int i=0;i<150;i++){
        float a=i*TAU/150+rnd(-.03f,.03f);
        V p={0,0,0};
        float r=8;
        for(;r<19;r+=.1f){p=axis(a)*r;p.y=lidY-rnd(.2f,2.4f);if(rim(p)<0)break;}
        if(r>=19)continue;
        flora::fern(p-axis(a)*.25f,rnd(.9f,2.1f),mix(stock::GREEN,stock::BRIGHT_GREEN,rnd())*rnd(.6f,.85f),2);
    }
    // The curtain itself: long roots from the rim, creepers in leaf.
    seed=3104;
    for(int i=0;i<150;i++){
        float a=i*TAU/150+rnd(-.03f,.03f);
        V p={0,0,0};
        float r=6;
        for(;r<19;r+=.15f){p=axis(a)*r;p.y=lidY-rnd(.6f,6.5f);if(rim(p)<0)break;}
        if(r>=19)continue;
        bool root=i%5<3;
        float l=root?rnd(5,21):rnd(3,12);
        if(root)flora::root(p,l,rnd(.05f,.14f),2,mix(::BROWN,::BACKGROUND,rnd(.04f,.6f)));
        else tendril(p,axis(a+PI)*rnd(.05f,.35f)-Y*.3f,l,rnd(.04f,.13f),2,true);
    }
    hang(cave,V{0,0,0},14,16,50,11,-6,.9f);
    seed=3105;
    drips(cave,-30,30,-34,22,240,5.5f,-8,[](float x,float z){return hypotf(x,z)>17;},60);
    // Leaves come down turning through the light; birds cross the opening.
    seed=3106;
    V leaf=mix(stock::GREEN,stock::YELLOW,.45f)*.8f;
    for(int i=0;i<150;i++){
        float t=rnd();
        V c=V{rnd(-6,6),lidY,rnd(-6,6)}-sun*(rnd(0,34)/sun.y)*t+V{rnd(-3,3),0,rnd(-3,3)};
        flora::leafFall(c,c+one*.01f,1,i%4==0?mix(stock::ORANGE,stock::YELLOW,.5f)*.8f:leaf,rnd(.1f,.2f));
    }
    flight(.5f,.46f,.26f,7,58,84,.75f,stock::DARKER_BACKGROUND+stock::MUTED*.25f);
    // Toadstools find the damp ledges even here.
    seed=3107;
    for(int i=0;i<26;i++){
        float a=rnd(0,TAU),r=rnd(15,32);
        V p=axis(a)*r;
        p=roofOver(cave,p.x,p.z,-9);
        if(p.y>2.5f)continue;
        float top=p.y;
        flora::colony(p-Y*.9f,rnd(.3f,.5f),5,shine,2.2f,1,[=](float,float){return top-rnd(.6f,1.4f);},1.4f);
    }
}

// ---------------------------------------------------------------- 4
namespace mere {
static const float lake=-10;
static const V holeA{-20,0,-44},holeB{25,0,-78};
static float roofY(float x,float z){
    return 3.5f+3.4f*signedN(V{x*.04f,1,z*.04f})+1.8f*signedN(V{x*.11f,2,z*.11f})+.03f*std::max(0.f,-z-40);
}
static float plan(float x,float z){return sqrtf(sq(x/74)+sq(std::max(0.f,-(z+30))/128));}
static float cave(V p){
    float n=2.f*signedN(p*.07f)+1.1f*signedN(p*.19f+one*5)+.5f*signedN(p*.45f);
    float top=roofY(p.x,p.z);
    float d=std::max(p.y-top,(plan(p.x,p.z)-1)*42+.35f*(p.y-lake))+n;
    if(p.y>top-4){
        d=std::min(d,-(8.2f+1.6f*signedN(p*.4f)+.4f*n-hypotf(p.x-holeA.x,p.z-holeA.z)));
        d=std::min(d,-(9.6f+1.6f*signedN(p*.4f+one*3)+.4f*n-hypotf(p.x-holeB.x,p.z-holeB.z)));
    }
    return d;
}
struct Eyot{float x,z,r,h;};
static const Eyot eyots[]={{-7.5f,23,3.2f,.75f},{10.5f,26,2.4f,.7f},{-1,-3,2.6f,.8f},{14,-9,2.6f,.9f},{-16,-50,6,2.2f},{29,-84,6.5f,2},{8,-16,3,.8f},{-30,-12,4,1.1f},{22,4,3.2f,.9f},
                           {-2,-66,3.4f,.9f},{44,-52,5,1.4f},{-48,-48,5,1.3f},{5,-112,5,1.1f},{-52,-104,6,1.5f},{62,-90,6,1.4f},{-12,-140,7,1.6f}};
static float land(float x,float z){
    float h=-12.3f+5*sm(.82f,1.02f,plan(x,z));
    for(auto &e:eyots)h+=(2.3f+e.h)*expf(-(sq(x-e.x)+sq(z-e.z))/sq(e.r));
    h+=.35f*signedN(V{x*.21f,4,z*.21f})+.12f*signedN(V{x*.8f,6,z*.8f});
    return h;
}
}
static void stillLake(){
    using namespace mere;
    cam.set(-3.6f,46,40);cam.eye.y-=6.1f;
    key=sunTint*4.4f;
    look.lowFogY=lake;look.lightSpan=330;
    fogRate=.0042f;look.fogStart=.6f;look.lowFog=.003f;look.lowFogScale=2.6f;look.fresnel=.03f;
    look.shaft=.03f;look.shaftNear=.8f;look.shaftFar=150;look.shaftSoft=9;look.shaftDust=1.2f;sunX=3;
    look.ripple=.3f;look.glowHalo=.35f;look.lakeGlint=1;
    look.ambientFloor=.5f;look.exposure=1.42f;
    Isle &moss=*garden;
    V lightA={holeA.x+3.5f,0,holeA.z-5},lightB={holeB.x+3.5f,0,holeB.z-5};
    skylights.push_back({V{lightA.x,-4,lightA.z},one*1.f,40});
    skylights.push_back({V{lightB.x,-4,lightB.z},one*1.f,46});
    seed=4101;
    Massif walls{cave,{-84,-13,-172},{84,8,34},4.2f,.4f,limestone,nullptr,2};
    walls.moss=.4f;walls.vines=.03f;walls.flowers=.1f;walls.roots=.4f;walls.rubble=.5f;walls.near=60;walls.far=110;
    walls.solid=true;
    walls.make();
    lid(cave,8,-130,130,-200,80,2);
    auto floor=[&](V p){
        float m=noise(p*.3f);
        return mix(limestone*.6f,moss.turf*.42f,sm(.3f,.7f,m+.2f*sm(lake,lake+2.5f,p.y)));
    };
    ground(land,-84,84,-172,44,.7f,floor,CLIFF);
    auto lit=[&](V p){return expf(-(sq(p.x-lightA.x)+sq(p.z-lightA.z))/60)+expf(-(sq(p.x-lightB.x)+sq(p.z-lightB.z))/70);};
    seed=4102;
    dress(cave,land,lake,-80,80,-165,34,1500,120000,lit,60);
    // Stalagmite islets: beds of stone at the waterline, spires on top.
    seed=4103;
    int id=0;
    for(auto &e:eyots){
        int q=len(V{e.x,lake,e.z}-cam.eye)<70?2:1;
        for(int i=0;i<int(7+e.r*3);i++){
            float a=rnd(0,TAU),d=rnd(.2f,1.f)*e.r;
            V p={e.x+cosf(a)*d,0,e.z+sinf(a)*d*.8f};
            p.y=std::max(lake-.25f,land(p.x,p.z)-.3f);
            float r=rnd(.5f,1.5f)*(.5f+e.r*.12f);
            boulder(p,{r*rnd(1,1.5f),r*rnd(.3f,.5f),r},limestone*rnd(.7f,1.2f),rnd(0,TAU),8,CLIFF,q);
        }
        int spires=id<2?2:int(2+e.r*.8f);
        for(int i=0;i<spires;i++){
            float a=rnd(0,TAU),d=rnd(0,.55f)*e.r;
            V p={e.x+cosf(a)*d,0,e.z+sinf(a)*d*.8f};
            p.y=land(p.x,p.z)-.3f;
            float l=rnd(1.2f,4.2f)*(.6f+e.h*.5f)*(id<2?.5f:1);
            dripstone(p,l,l*rnd(.13f,.2f)+.2f,1,limestone*rnd(.75f,1.05f),q);
        }
        id++;
    }
    // Columns where the roof and the floor have met.
    seed=4104;
    struct C{float x,z,r;};
    for(C c:{C{15.5f,13,2.1f},C{-27,-14,1.7f},C{9,-18,1.4f},C{-3.5f,-68,1.5f},C{-12,-6,1.2f},C{30,-22,1.6f},C{-40,-30,1.5f},C{4,-40,1.3f},C{41,-50,1.8f},C{-46,-50,1.7f},C{3,-110,1.6f},
             C{-50,-104,1.9f},C{60,-88,1.8f},C{-14,-138,2},C{20,-150,1.8f},C{-34,-128,1.6f},C{52,-134,1.8f},C{-64,-70,1.6f},C{70,-30,1.6f}}){
        V top=roofOver(cave,c.x,c.z,-6);
        float base=std::min(lake-.6f,land(c.x,c.z)-.4f);
        column(V{c.x,base,c.z},top.y-base+.6f,c.r,limestone*rnd(.75f,1.f),len(V{c.x,0,c.z}-cam.eye)<80?2:1);
    }
    seed=4105;
    drips(cave,-76,76,-160,30,620,7,-6,[](float x,float z){return hypotf(x-holeA.x,z-holeA.z)>11&&hypotf(x-holeB.x,z-holeB.z)>12;},60);
    hang(cave,holeA,6,8.4f,70,11,-3);
    hang(cave,holeB,7,9.6f,80,12,-3);
    // Green where the light comes down.
    seed=4106;
    look.foamSun=1;
    oak(V{-16,land(-16,-50)-.25f,-50},4.6f,2,-1);
    oak(V{29.5f,land(29.5f,-84)-.25f,-84},5.5f,2,1);
    for(int i=0;i<60;i++){
        bool b=i%2;
        V c=b?V{29,0,-84}:V{-16,0,-50};
        V p=c+axis(rnd(0,TAU))*rnd(0,5)*V{1,1,.8f};
        p.y=land(p.x,p.z);
        if(p.y<lake+.1f)continue;
        flora::fern(p,rnd(.8f,1.8f),fernTone*rnd(.5f,.7f),b?1:2);
    }
    seed=4107;
    struct M{float x,z,s;int n;};
    for(M m:{M{-7.8f,23.2f,.62f,10},M{-6.2f,21.8f,.4f,7},M{10.3f,26,.4f,8},M{-1,-3,.4f,7},M{14,-9,.4f,7},M{8,-16,.5f,8},M{-30,-12,.5f,8},M{22,4,.5f,8},M{-2,-66,.5f,7},M{44,-52,.5f,7},
             M{-48,-48,.5f,7},M{5,-112,.5f,7},M{-52,-104,.5f,6},M{62,-90,.5f,6},M{-12,-140,.5f,6},M{-66,-20,.5f,6},M{68,-12,.5f,6},
             M{-60,-128,.5f,6},M{40,-150,.5f,6}})
        flora::colony(V{m.x,0,m.z},m.s*1.5f,m.n+2,shine,3.f,len(V{m.x,0,m.z}-cam.eye)<50?3:1,land);
    // Mist lies in long sheets on the water.
    V lightMist=mix(sunTint,::BLUE,.4f)*.7f;
    vapor(V{lightA.x,lake+1.6f,lightA.z},11,2.2f,.25f,lightMist);
    vapor(V{lightB.x,lake+1.8f,lightB.z},13,2.6f,.25f,lightMist);
    vapor(V{-34,lake+1.2f,-30},22,1.5f,.14f,mistCol*1.6f);
    vapor(V{30,lake+1.2f,-40},24,1.6f,.14f,mistCol*1.6f);
    vapor(V{-6,lake+1.8f,-96},36,2.6f,.16f,mistCol*1.9f);
    vapor(V{44,lake+2,-130},40,3,.14f,mistCol*2.1f);
    vapor(V{-50,lake+2,-120},40,3,.14f,mistCol*2.1f);
    point(V{lightA.x,lake+5,lightA.z},mix(stock::YELLOW,stock::GREEN,.3f)*3,40,false);
    point(V{lightB.x,lake+5,lightB.z},mix(stock::YELLOW,stock::GREEN,.3f)*3,44,false);
    flood(lake,[](V p){return true;});
}

// ---------------------------------------------------------------- 5
namespace eyot {
static const float lake=-10;
static const V holeAt{-8.6f,0,10.f};
static float knoll(float x,float z){
    float e=hypotf((x-.4f)/7.4f,z/4.6f)+.1f*signedN(V{x*.5f,3,z*.5f});
    float h=-1.3f+2.2f*sm(1.02f,.6f,e)+2.5f*expf(-(sq((x+2.6f)/2.5f)+sq((z+.9f)/2.1f)))+1.1f*expf(-(sq((x-3.3f)/2.6f)+sq((z+.3f)/2.2f)));
    return lake+h+.14f*signedN(V{x*.9f,1,z*.9f});
}
static const float cell=.92f,flat=.36f,low=-11.2f;
static float top(float x,float z){
    float cy=cell*flat;
    return low+(floorf((knoll(x,z)-low)/cy)+.95f)*cy;
}
static float cave(V p){
    float n=2.f*signedN(p*.07f)+1.1f*signedN(p*.19f+one*5)+.5f*signedN(p*.45f);
    float roof=9+2*signedN(V{p.x*.07f,1,p.z*.07f});
    float cav=1-sqrtf(sq(p.x/46)+sq(std::max(0.f,p.y+12)/(roof+12))+sq((p.z+6)/40));
    float d=-cav*14+n;
    if(p.y>roof-9)d=std::min(d,-(7.3f+1.4f*signedN(p*.4f)+.4f*n-hypotf((p.x-holeAt.x)*.8f,p.z-holeAt.z)));
    return d;
}
static float land(float x,float z){
    float e=sqrtf(sq(x/46)+sq((z+6)/40));
    float h=-12.5f+4.6f*sm(.74f,.98f,e);
    h+=2.6f*expf(-(sq(x+17)/20+sq(z+14)/12))+2.5f*expf(-(sq(x-19)/16+sq(z+19)/14));
    h+=.4f*signedN(V{x*.21f,4,z*.21f})+.14f*signedN(V{x*.8f,6,z*.8f});
    return std::max(h,knoll(x,z)-1.2f);
}
}
static void fernIsland(){
    using namespace eyot;
    cam.set(2.5f,19.5f,21);cam.eye.y-=8.2f;
    sun=norm(V{-.36f,.84f,.4f});sunX=3;
    look.lowFogY=lake;look.lightSpan=58;
    fogRate=.009f;look.fogStart=1.15f;look.lowFog=.004f;look.fresnel=.03f;
    look.shaft=.015f;look.shaftNear=.2f;look.shaftFar=30;look.shaftSoft=7;look.shaftDust=1.3f;look.topShade=.78f;
    look.ripple=.45f;look.glowHalo=.35f;look.foamSun=1.6f;look.fallBlur=.0005f;
    look.ambientFloor=.5f;look.exposure=1.12f;look.shaftSoft=12;
    Isle &moss=*garden;
    moss.bright=mix(stock::GREEN,stock::YELLOW,.3f);
    skylights.push_back({V{0,-7,0},one*1.f,13});
    seed=5101;
    Massif walls{cave,{-52,-13,-52},{52,12,36},4.f,.42f,limestone,nullptr,2};
    walls.moss=.4f;walls.vines=.16f;walls.roots=.4f;walls.rubble=.5f;walls.near=40;walls.far=70;
    walls.solid=true;
    walls.make();
    lid(cave,12,-110,110,-110,90,1.5f);
    seed=5102;
    Massif isle{[](V p){return knoll(p.x,p.z)-p.y;},{-9,low,-6.5f},{10,-5,6.5f},cell,flat,limestone*1.08f,nullptr,2};
    isle.moss=.9f;isle.vines=.4f;isle.roots=.35f;isle.flowers=.8f;isle.rubble=.8f;isle.ferns=.3f;isle.fernTone=fernTone*.6f;
    isle.make();
    auto floor=[&](V p){
        float m=noise(p*.3f);
        return mix(limestone*.6f,moss.turf*.42f,sm(.3f,.7f,m+.2f*sm(lake,lake+2.5f,p.y)));
    };
    ground(land,-52,52,-52,30,.5f,floor,CLIFF);
    seed=5103;
    dress(cave,land,lake,-48,48,-48,-9,500,24000,[](V p){return 0.f;},50);
    // The garden: turf, flowers and ferns on every step, a tree on top.
    seed=5104;
    for(int i=0;i<26000;i++){
        float x=rnd(-7.5f,8.6f),z=rnd(-5,5);
        V p={x,top(x,z),z};
        if(p.y<lake+.12f)continue;
        if(knoll(x,z)-knoll(x+.25f,z)>.2f||knoll(x,z)-knoll(x,z+.25f)>.2f)continue;
        if(i%70==0)flora::fern(p,rnd(.7f,1.6f),fernTone*rnd(.5f,.75f),2);
        else moss.tuft(p,rnd(.1f,.3f),7,i%4==0);
    }
    oak(V{2.9f,top(2.9f,-.5f)-.15f,-.5f},5.4f,2,1);
    for(int i=0;i<9;i++){
        float a=rnd(0,TAU);
        V p={2.9f+cosf(a)*rnd(.5f,1.1f),0,-.5f+sinf(a)*rnd(.4f,.9f)};
        p.y=top(p.x,p.z)+.1f;
        tendril(p,axis(a)*.5f-Y*.12f,rnd(1.2f,2.6f),rnd(.05f,.09f),2,false);
    }
    // The spring rises under the knoll and comes down its front in steps:
    // a glassy sheet on each slab, a short white fall from each lip.
    seed=5105;
    {
        using falls_detail::Jet;
        fallFx=true;falls_detail::ledgeTone=limestone;falls_detail::fray=.3f;look.foamShade=1.05f;look.sprayReach=.1f;
        const int steps=3;
        V c0={-1.9f,lake+2.75f,2.35f};
        cataract=c0+V{0,.3f,.8f};
        for(int k=0;k<steps;k++){
            seed=5105+31*k;
            V c=c0+V{.34f*k,-.92f*k,1.02f*k};
            float w=1.05f+.12f*k;
            boulder(c,{w*1.25f,.3f,.9f},limestone*rnd(.85f,1.05f),rnd(-.08f,.08f),9,CLIFF,2);
            boulder(c+V{-w*1.2f,.25f,-.1f},{.5f,.34f,.7f},limestone*rnd(.7f,.9f),rnd(0,TAU),8,CLIFF,2);
            boulder(c+V{w*1.25f,.22f,.0f},{.46f,.3f,.66f},limestone*rnd(.7f,.9f),rnd(0,TAU),8,CLIFF,2);
            // The sheet: thin, dark and bright by turns as it runs to the lip.
            float top=c.y+.315f;
            for(int i=0;i<64;i++)for(int j=0;j<40;j++){
                float u0=-1+2*i/64.f,u1=-1+2*(i+1)/64.f,v0=j/40.f,v1=(j+1)/40.f;
                auto at=[&](float u,float v){
                    float edge=1-.25f*sq(u)*v;
                    return V{c.x+u*w*.72f*edge,top+.012f*sinf(9*u+5*v+k)-.07f*sq(sq(v)),c.z-.75f+1.77f*v};
                };
                V m=at((u0+u1)/2,(v0+v1)/2);
                float rip=noise(m*V{5,1,2.2f}+one*k)+.4f*noise(m*V{17,1,6}+one*k);
                V col=mix(mix(::BLUE*.3f,::CYAN,.4f),::FOREGROUND*1.1f,sm(.8f,1.15f,rip+.25f*v0*v0));
                quad(at(u0,v0),at(u1,v0),at(u1,v1),at(u0,v1),col,WATER);
            }
            V lip={c.x,top-.06f,c.z+1.01f};
            float drop=k+1<steps?.92f-.02f:top-lake;
            float t=sqrtf(drop/15.7f);
            // Two chutes side by side; they never overlap, so neither
            // shows through the other.
            Jet{lip-X*(w*.31f),w*.3f,-.05f,.55f,t,1.3f+k,true}.run();
            Jet{lip+X*(w*.31f),w*.3f,.08f,.66f,t,3.1f+k,true}.run();
            V hit=lip+V{0,-drop,.62f*t+.1f};
            impacts[k?1:0]=hit;
            if(k+1<steps)falls_detail::fountain(hit+Y*.06f,2.3f,w*.5f,130);
            else{
                plunge(V{hit.x,lake,hit.z},.6f,.5f);
                vapor(V{hit.x,lake+.4f,hit.z+.3f},1.7f,.55f,.34f,mix(sunTint,::BLUE,.4f)*.8f);
            }
        }
        // Where it wells up: a dark crack with ferns leaning over it.
        boulder(c0+V{0,.75f,-.9f},{1.5f,.36f,.8f},limestone*.8f,.1f,9,CLIFF,2);
        for(int i=0;i<5;i++)flora::fern(c0+V{rnd(-1.5f,1.5f),1.05f,rnd(-1.1f,-.5f)},rnd(.8f,1.4f),fernTone*rnd(.55f,.75f),2);
        for(int i=0;i<60;i++)moss.tuft(c0+V{rnd(-1.4f,1.4f),1.08f,rnd(-1.4f,-.4f)},rnd(.1f,.24f),7,i%5==0);
    }
    // Roots reach the water; a few caps glow on the dark side.
    seed=5106;
    for(int i=0;i<60;i++){
        float a=rnd(0,TAU);
        V p={.4f+cosf(a)*7.1f*rnd(.8f,1),0,sinf(a)*4.4f*rnd(.8f,1)};
        p.y=top(p.x,p.z);
        if(p.y<lake+.3f)continue;
        tendril(p,axis(a)*rnd(.2f,.5f)-Y*.3f,rnd(.8f,2.4f),rnd(.02f,.05f),i%4==0?2:1,i%4!=0);
    }
    struct M{float x,z,s;int n;};
    for(M m:{M{7.3f,1.6f,.2f,6},M{-6.6f,-1.8f,.2f,5},M{6.2f,-2.8f,.17f,5}})
        flora::colony(V{m.x,0,m.z},m.s*1.5f,m.n,shine,2.f,3,top,1.2f);
    {
        V c={-3.9f,lake-.05f,10.2f};
        boulder(c,{1.5f,.3f,1.f},limestone*.9f,.3f,9,CLIFF,2);
        boulder(c+V{1.9f,-.1f,.6f},{.8f,.22f,.6f},limestone*.8f,1.3f,8,CLIFF,2);
        float up=c.y+.26f;
        flora::colony(V{c.x,0,c.z},.32f,9,shine,2.4f,3,[=](float,float){return up;},1.4f);
        for(int k=0;k<40;k++)moss.tuft(c+V{rnd(-1,1)*1.1f,.26f,rnd(-1,1)*.7f},rnd(.05f,.13f),6,false);
        flora::fern(c+V{-.9f,.2f,.3f},1.1f,fernTone*.45f,2);
    }
    for(M m:{M{-17,-14,.5f,8},M{19,-19,.5f,8},M{-30,-6,.45f,6},M{32,-8,.45f,6},M{-6,-40,.5f,7},M{12,-41,.5f,6},M{-26,-30,.45f,6},M{30,-30,.45f,6}})
        flora::colony(V{m.x,0,m.z},m.s*1.5f,m.n+2,shine,3.f,1,land);
    seed=5107;
    drips(cave,-44,44,-44,10,260,7,-6,[](float x,float z){return hypotf(x-holeAt.x,z-holeAt.z)>10;},40);
    struct C{float x,z,r;};
    for(C c:{C{-17.5f,-14.5f,1.5f},C{19.5f,-19.5f,1.4f},C{-33,-22,1.5f},C{34,-30,1.6f},C{2,-38,1.5f}}){
        V up=roofOver(cave,c.x,c.z,-6);
        float base=std::min(lake-.6f,land(c.x,c.z)-.4f);
        column(V{c.x,base,c.z},up.y-base+.6f,c.r,limestone*rnd(.75f,1.f),1);
    }
    hang(cave,holeAt,5.6f,8,70,10,-2);
    seed=5108;
    V leaf=mix(stock::GREEN,stock::YELLOW,.45f)*.8f;
    for(int i=0;i<40;i++){
        V c=V{rnd(-5,6),rnd(-9.5f,-2),rnd(-3,4)};
        flora::leafFall(c,c+one*.01f,1,leaf,rnd(.05f,.09f));
    }
    vapor(V{-14,lake+.5f,-16},14,.7f,.2f,mistCol*1.5f);
    vapor(V{16,lake+.5f,-24},16,.7f,.2f,mistCol*1.5f);
    point(V{0,lake+2.5f,1.5f},mix(stock::YELLOW,stock::GREEN,.3f)*1.6f,16,false);
    flood(lake,[](V p){return true;});
}

// ---------------------------------------------------------------- 6
namespace adit {
static const float river=-10;
static const V holeAt{9,0,-150};
static float centre(float z){return 3.f*sinf(z*.043f+.9f)+1.2f*sinf(z*.105f)-.5f;}
static float wide(float z){return 12.5f+1.8f*signedN(V{z*.07f,3,2})+30*sm(-112,-142,z);}
static float roofY(float x,float z){
    return -1.6f+1.8f*signedN(V{x*.09f,1,z*.07f})+1.1f*signedN(V{x*.2f,2,z*.2f})+11*sm(-110,-140,z);
}
static float cave(V p){
    float n=1.1f*signedN(p*.08f)+.7f*signedN(p*.2f+one*5)+.4f*signedN(p*.47f);
    float top=roofY(p.x,p.z);
    float cav=1-sqrtf(sq((p.x-centre(p.z))/wide(p.z))+sq(sq(std::max(0.f,p.y-river+1.5f)/(top-river+1.5f)))+sq(std::max(0.f,-(p.z+150))/34));
    float d=-cav*9+n;
    if(p.y>top-8)d=std::min(d,-(9+1.6f*signedN(p*.4f)+.4f*n-hypotf(p.x-holeAt.x,p.z-holeAt.z)));
    return d;
}
static float land(float x,float z){
    float e=(x-centre(z))/wide(z);
    float shelf=.24f+.07f*sinf(z*.16f)+.05f*signedN(V{z*.3f,7,1});
    float h=-11.8f+2.5f*sm(shelf-.09f,shelf+.02f,-e)+.6f*sm(.4f,.7f,-e)+1.6f*sm(.8f,.98f,-e)+2.6f*sm(.72f,.9f,e)+2*sm(.9f,1,e);
    h+=.22f*signedN(V{x*.3f,4,z*.3f})+.1f*signedN(V{x*.9f,6,z*.9f});
    h+=3.2f*expf(-(sq(x-holeAt.x-3)/60+sq(z-holeAt.z+5)/40));
    return h;
}
}
static void deepPassage(){
    using namespace adit;
    cam.set(1.5f,17,21);cam.eye.y-=8.2f;cam.eye.x+=centre(21)-1.6f;
    V moon=mix(shine,stock::FOREGROUND,.32f);
    key=moon*5.2f;
    haze=mix(deepBlue,shine,.45f)*.34f;zenith=horizon=haze;
    look.lowFogY=river;look.lightSpan=380;
    fogRate=.0082f;look.fogStart=.8f;look.lowFog=.005f;look.lowFogScale=2.2f;look.lowFogCol=mix(deepBlue,shine,.5f)*.4f;look.fresnel=.03f;
    look.shaft=.03f;look.shaftNear=3;look.shaftFar=170;look.shaftSoft=10;look.shaftDust=1;sunX=3;
    look.ripple=.6f;look.glowHalo=.35f;look.lakeGlint=1.3f;
    look.ambientFloor=.46f;look.exposure=1.4f;look.vignette=.8f;
    Isle &moss=*garden;
    skylights.push_back({V{holeAt.x+3,-3,holeAt.z-5},mix(shine,one,.3f)*1.3f,44});
    seed=6101;
    Massif walls{cave,{-52,-13,-190},{52,13,28},2.7f,.42f,limestone,nullptr,2};
    walls.moss=.4f;walls.vines=0;walls.flowers=.05f;walls.roots=.5f;walls.rubble=.6f;walls.near=42;walls.far=75;
    walls.ferns=.07f;walls.fernTone=fernTone*.45f;
    walls.solid=true;
    walls.make();
    // The near bank is laid in thin beds like the walls.
    seed=6111;
    Massif bank{[](V p){float e=(p.x-centre(p.z))/wide(p.z);return e<.1f?land(p.x,p.z)+.25f-p.y:-1.f;},{-16,-11.2f,-34},{4,-8.2f,24},1.15f,.3f,limestone*1.05f,nullptr,2};
    bank.moss=.75f;bank.vines=.1f;bank.roots=.1f;bank.flowers=0;bank.rubble=.7f;bank.ferns=.1f;bank.fernTone=fernTone*.45f;
    bank.make();
    lid(cave,13,-120,120,-230,60,2);
    auto floor=[&](V p){
        float m=noise(p*.3f);
        return mix(limestone*.6f,moss.turf*.42f,sm(.3f,.7f,m+.2f*sm(river,river+2.5f,p.y)));
    };
    ground(land,-52,52,-190,28,.45f,floor,CLIFF);
    seed=6102;
    dress(cave,land,river,-50,50,-180,4,1500,70000,[](V p){return .5f*expf(-(sq(p.x-holeAt.x-3)+sq(p.z-holeAt.z+5))/200);},36);
    // Stepping stones and fallen blocks in the stream.
    seed=6103;
    for(int i=0;i<34;i++){
        float z=rnd(-100,2),x=centre(z)+rnd(-.35f,.7f)*wide(z);
        if(land(x,z)>river-.3f)continue;
        float r=rnd(.35f,1.1f);
        boulder(V{x,river-r*.12f,z},{r*rnd(1,1.5f),r*rnd(.3f,.5f),r},limestone*rnd(.7f,1.1f),rnd(0,TAU),8,CLIFF,z>-40?2:1);
    }
    // Dripstone: curtains overhead, columns standing along the left bank.
    seed=6104;
    drips(cave,-46,46,-176,22,900,5.2f,-9,[](float x,float z){return hypotf(x-holeAt.x,z-holeAt.z)>12;},36);
    struct C{float z,e,r;};
    for(C c:{C{6.5f,-.62f,.8f},C{-3,.8f,.9f},C{-10,-.34f,.75f},C{-25,.76f,.8f},C{-30,-.6f,.9f},C{-47,-.32f,1.f},C{-55,.74f,.9f},C{-70,-.5f,1},
             C{-84,.7f,1},C{-97,-.4f,1.1f},C{-120,-.3f,1.4f},C{-134,.4f,1.5f},C{-150,-.5f,1.6f},C{-160,.1f,1.6f}}){
        float x=centre(c.z)+c.e*wide(c.z);
        V up=roofOver(cave,x,c.z,-8);
        float base=std::min(river-.6f,land(x,c.z)-.4f);
        column(V{x,base,c.z},up.y-base+.6f,c.r,limestone*rnd(.75f,1.f),c.z>-50?2:1);
    }
    for(int i=0;i<70;i++){
        float z=rnd(-140,14),e=rnd(-.9f,.9f),x=centre(z)+e*wide(z);
        V p={x,land(x,z)-.3f,z};
        if(p.y<river-.2f||cave(p+Y)>0)continue;
        float l=rnd(.6f,2.6f);
        dripstone(p,l,l*rnd(.14f,.2f)+.15f,1,limestone*rnd(.75f,1.05f),z>-40?2:1);
    }
    // A chain of lights along the bank shows the way on.
    seed=6105;
    for(int i=0;i<24;i++){
        float z=12.5f-i*5.f-rnd(0,2);
        float e=-(.3f+.07f*sinf(z*.16f))-rnd(.02f,.22f);
        float x=centre(z)+e*wide(z);
        float s=(i%3==0?.7f:.46f)*rnd(.85f,1.15f);
        auto stand=[](float x,float z){return land(x,z)+.3f;};
        flora::colony(V{x,0,z},s*(1+.012f*std::max(0.f,-z)),i%3==0?11:7,shine,3.2f,z>-18?3:z>-60?2:1,stand,1.5f);
    }
    {
        auto stand=[](float x,float z){return land(x,z)+.3f;};
        flora::colony(V{centre(7)-.3f*wide(7)-1.2f,0,7.5f},.95f,13,shine,3.4f,4,stand,1.5f);
        flora::colony(V{centre(1)-.27f*wide(1)-.4f,0,1.5f},.8f,11,shine,3.2f,4,stand,1.5f);
    }
    for(int i=0;i<12;i++){
        float z=-6-i*9-rnd(0,5);
        float x=centre(z)+rnd(.74f,.84f)*wide(z);
        flora::colony(V{x,0,z},.5f,7,shine,3.f,z>-30?2:1,land,1.5f);
    }
    for(int i=0;i<16;i++){
        V p={holeAt.x+rnd(-26,26),0,holeAt.z+rnd(-22,22)};
        flora::colony(p,.5f,7,shine,3.f,1,land,1.6f);
    }
    seed=6106;
    hang(cave,holeAt,7.4f,10,70,14,0);
    oak(V{holeAt.x+3,land(holeAt.x+3,holeAt.z-5)-.2f,holeAt.z-5},7,1,1);
    for(int i=0;i<30;i++){
        float z=rnd(-80,-14);
        V p=roofOver(cave,centre(z)+rnd(-.5f,.5f)*wide(z),z,-9);
        tendril(p-Y*.2f,axis(rnd(0,TAU))*.1f-Y*.3f,rnd(1,3),rnd(.02f,.04f),1,true);
    }
    // Mist over the water thickens toward the far chamber.
    vapor(V{centre(-36),river+.5f,-36},9,.6f,.2f,mistCol*1.7f);
    vapor(V{centre(-68),river+.6f,-68},11,.8f,.24f,mistCol*2.2f);
    vapor(V{centre(-104),river+.8f,-104},16,1.2f,.28f,mix(shine,stock::FOREGROUND,.4f)*.4f);
    vapor(V{holeAt.x,river+2,holeAt.z+8},30,3.5f,.3f,mix(shine,stock::FOREGROUND,.4f)*.5f);
    point(V{holeAt.x+3,river+4,holeAt.z-3},moon*2.2f,46,false);
    flood(river,[](V p){return true;});
}

static void compose(){
    world();
    switch(scene){
    case 1: skylightFall();break;
    case 2: mushroomShore();break;
    case 3: rootCurtain();break;
    case 4: stillLake();break;
    case 5: fernIsland();break;
    case 6: deepPassage();break;
    }
}
} // namespace hollow
static void compose(){hollow::compose();}
