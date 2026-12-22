// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Tidewall: six views of a wild coast of sea stacks and rock arches.
namespace tidewall {
using namespace terra;

static V stone,stoneWarm,stoneCool,sprayTone,leafTone;
static const float seaLevel=0;

// Bedded stone: warm and cool beds a few slabs thick, darker low down.
static V tone(V p){
    float bed=noise(V{p.x*.035f,p.y*.38f,p.z*.035f})+.3f*signedN(V{p.x*.11f,p.y*1.1f,p.z*.11f});
    V c=mix(stoneCool,stoneWarm,sm(.3f,.75f,bed));
    c=mix(c,stone,sm(.55f,.2f,fabsf(bed-.55f)*3));
    return c;
}

// A sea stack: a column with a wave-cut notch at its foot, ledges where
// harder beds stand out, and a flat top.
struct Stack { V c;float r,h,salt;float taper=.3f,squash=1.15f,lean=0; };
static float stackIn(const Stack &s,V p){
    float t=(p.y-s.c.y)/s.h;
    V q=p-s.c;
    q.x-=s.lean*s.h*t;
    float a=atan2f(q.z,q.x);
    float n=signedN(p*(1.2f/s.r)+one*s.salt)+.5f*signedN(p*(3.1f/s.r)+one*s.salt);
    float lobes=1+.14f*sinf(2*a+s.salt)+.08f*sinf(3*a+2.1f*s.salt)+.05f*sinf(5*a+s.salt);
    float ledge=.1f*sm(.35f,.65f,noise(V{s.salt,p.y*(2.6f/s.r),1}));
    float notch=.16f*sm(.2f*s.r,.0f,fabsf(p.y-s.c.y-.12f*s.r));
    float rad=s.r*(lobes*(1-s.taper*t)+ledge-notch+.13f*n);
    float top=s.c.y+s.h+.06f*s.r*signedN(V{p.x*(1.5f/s.r),s.salt,p.z*(1.5f/s.r)});
    return std::min(rad-hypotf(q.x,q.z*s.squash),top-p.y);
}
static Massif stackRock(const Stack &s,float cell,int q,float flat=.46f){
    float w=s.r*1.6f+fabsf(s.lean)*s.h;
    Massif m{[s](V p){return stackIn(s,p);},{s.c.x-w,s.c.y-1.6f,s.c.z-w},{s.c.x+w,s.c.y+s.h+1,s.c.z+w},cell,flat,stone,tone,q};
    m.capFloor=s.c.y+std::max(5.f,s.h*.45f);
    m.moss=.7f;m.vines=.06f;m.roots=0;m.flowers=.5f;m.rubble=.55f;m.near=85;m.far=140;
    return m;
}
// Where a thing may stand on top of a rock: the highest stone under (x,z).
static V onTop(const std::function<float(V)> &in,float x,float z,float from){
    V p={x,from,z};
    for(int i=0;i<4000&&in(p)<0;i++)p.y-=.02f;
    return p;
}

// Drop points onto the stone that is really there: the highest face over
// each, however the slabs came to lie.
static void settle(std::vector<V> &pts){
    std::vector<std::vector<int>> cells(64*64);
    auto cell=[](float x,float z){return std::clamp(int(z+32),0,63)*64+std::clamp(int(x+32),0,63);};
    for(size_t i=0;i<pts.size();i++){cells[cell(pts[i].x,pts[i].z)].push_back(int(i));pts[i].y=-1.e9f;}
    for(const Face &f:faces){
        if(f.mat!=CLIFF)continue;
        float x0=std::min({f.a.x,f.b.x,f.c.x}),x1=std::max({f.a.x,f.b.x,f.c.x});
        float z0=std::min({f.a.z,f.b.z,f.c.z}),z1=std::max({f.a.z,f.b.z,f.c.z});
        if(x1<-32||x0>32||z1<-32||z0>32)continue;
        float det=(f.b.x-f.a.x)*(f.c.z-f.a.z)-(f.c.x-f.a.x)*(f.b.z-f.a.z);
        if(fabsf(det)<1.e-9f)continue;
        for(int cz=int(z0+32);cz<=int(z1+32);cz++)for(int cx=int(x0+32);cx<=int(x1+32);cx++){
            if(cx<0||cz<0||cx>63||cz>63)continue;
            for(int i:cells[cz*64+cx]){
                V &q=pts[i];
                float u=((q.x-f.a.x)*(f.c.z-f.a.z)-(f.c.x-f.a.x)*(q.z-f.a.z))/det;
                float v=((f.b.x-f.a.x)*(q.z-f.a.z)-(q.x-f.a.x)*(f.b.z-f.a.z))/det;
                if(u<0||v<0||u+v>1)continue;
                q.y=std::max(q.y,f.a.y+u*(f.b.y-f.a.y)+v*(f.c.y-f.a.y));
            }
        }
    }
}

// Tip everything built since `from` about `pivot`: a tree bent by the wind.
static void lean(size_t from,V pivot,float sideways,float forward){
    float c=cosf(sideways),s=sinf(sideways),c2=cosf(forward),s2=sinf(forward);
    auto turn=[&](V &v){
        V q=v-pivot;
        q={q.x*c-q.y*s,q.x*s+q.y*c,q.z};
        q={q.x,q.y*c2-q.z*s2,q.y*s2+q.z*c2};
        v=pivot+q;
    };
    for(size_t i=from;i<faces.size();i++){turn(faces[i].a);turn(faces[i].b);turn(faces[i].c);}
}
static void bentTree(V p,float h,int q,float wind,float tip=.22f,bool close=false){
    size_t from=faces.size();
    grove::crownSet=true;
    grove::crownLo=leafTone*.5f;grove::crownHi=mix(leafTone,stock::YELLOW,.1f)*.95f;
    if(close){grove::budCount=9;grove::budScale=.66f;}
    oak(p,h,q,wind);
    grove::crownSet=false;grove::budCount=5;grove::budScale=1;
    lean(from,p,-wind*tip,0);
}
// Sea pinks seen close: a round pink head on a bare stalk above a cushion of leaves.
static void thrift(V p,float h){
    V lean=V{rnd(-.25f,.25f),1,rnd(-.25f,.25f)}*h;
    V head=p+lean;
    V w=X*(h*.02f);
    V stalk=garden->grassTone(p)*.7f;
    tri(p-w,p+w,head,stalk,GRASS);
    V a=look.flowerA,b=look.flowerB;
    float r=h*rnd(.09f,.13f);
    V c=mix(a,b,rnd()*.6f)*1.15f;
    ball(head,V{r,r*.8f,r},9,c,LEAF);
    for(int i=0;i<5;i++){
        V d=norm(V{rnd(-1,1),rnd(.1f,1),rnd(-1,1)});
        V q=head+d*r*.95f,u=norm(cross(d,X))*r*.42f,v=cross(d,norm(u))*r*.42f;
        tri(q-u,q+u,q+v+d*r*.2f,mix(c,stock::BACKGROUND,.35f),LEAF);
    }
}

// White water thrown up where a swell meets rock: a sheaf of jets, each a
// bundle of thousands of short streaks that thin out and scatter as they
// rise and fall over, droplets beyond them, and a cloud of fine spray
// through it all. `dir` leans the whole burst.
static void spray(V p,V velocity,float radius,V color){
    V along=norm(X*velocity.x+cam.up*dot(velocity,cam.up));
    V u=norm(cross(along,cam.forward))*radius;
    V v=along*(radius*(1.15f+std::min(2.1f,len(velocity)*.09f)));
    V last=p+u;
    for(int j=1;j<=6;j++){
        float a=j*TAU/6;
        V next=p+u*cosf(a)+v*sinf(a);
        tri(p,last,next,color,SPRAY);
        last=next;
    }
}
static void streak(V q,V vel,float half,float w,V tone){
    V a=q-vel*half-Y*(15.7f*half*half),b=q+vel*half-Y*(15.7f*half*half);
    V side=norm(cross(b-a,cam.forward))*w;
    V m=q+side*0;
    tri(a,m-side,m+side,tone,SPRAY);
    tri(m-side,b,m+side,tone,SPRAY);
}
static void burst(V p,float reach,float span,int count,float gain=1,V dir={},float depth=.6f){
    // Seen from far off the streaks are drawn bolder, or they would vanish.
    float size=sqrtf(reach/14)*std::clamp(len(p-cam.eye)/30,1.f,2.2f);
    int jets=12+count/20;
    float top=sq(reach*.8f)/62.8f;
    for(int j=0;j<jets;j++){
        float t=rnd(-1,1);
        V start=p+X*(span*t*.85f)+Z*(span*depth*rnd(-1,1));
        // One jet in three is a low one, thrown outward: the skirt of the burst.
        bool low=j%3==2;
        float lift=low?rnd(.16f,.4f):(1-.5f*t*t)*rnd(.45f,1.f);
        V v=(Y*lift+X*((low?.5f:.3f)*t+rnd(-.14f,.14f))+Z*rnd(-.1f,low?.4f:.24f)+dir)*reach;
        float T=v.y/31.4f*rnd(1.f,1.5f)*(low?1.3f:1);
        float spread=rnd(.05f,.14f)*reach;
        int n=int(rnd(1300,2600)*gain*size);
        for(int k=0;k<n;k++){
            float f=rnd(),tt=T*f;
            // The bundle opens out as it goes; a few strays leave it early.
            V off=V{rnd(-1,1),rnd(-.5f,.5f),rnd(-1,1)}*(spread*(rnd()<.12f?2.2f:1)*rnd());
            V vel=v+off;
            V q=start+vel*tt-Y*(15.7f*tt*tt);
            if(q.y<p.y-.1f)continue;
            V vq=vel-Y*(31.4f*tt);
            float half=rnd(.002f,.008f)*size*(1+f);
            float w=rnd(.006f,.02f)*size*(1.4f-.9f*f);
            streak(q,vq,half,w,one*rnd(.78f,1.12f));
        }
        for(int k=0;k<n/6;k++){
            float tt=T*rnd(.5f,1.3f);
            V vel=v+V{rnd(-1,1),rnd(-.5f,.8f),rnd(-1,1)}*(spread*1.5f);
            V q=start+vel*tt-Y*(15.7f*tt*tt);
            if(q.y<p.y)continue;
            spray(q,(vel-Y*(31.4f*tt))*.3f,rnd(.003f,.009f)*size,one*rnd(.8f,1.15f));
        }
        float tm=T*.5f;
        V mid=start+v*tm-Y*(15.7f*tm*tm);
        vapor(mid,(span*.24f+spread*T*.6f),(top*.26f+span*.1f)*std::max(.4f,lift),.6f*gain,sprayTone);
    }
    for(int i=0;i<4;i++){
        float f=(i+.5f)/4;
        vapor(p+V{rnd(-.4f,.4f)*span,top*f*.8f,0},span*(1.15f-.4f*f)*rnd(.8f,1.1f),top*.22f+span*.14f,(.8f-.45f*f)*gain,sprayTone);
    }
    sea::washes.push_back({p,span*2.2f,span*1.8f,.8f});
}

// Low wet rocks awash in the swell.
static void skerry(V c,float rx,float rz,float h,int n,float size=1){
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU),d=sqrtf(rnd());
        float t=1-d;
        float r=rnd(.7f,1.7f)*size*(.6f+.6f*t);
        V p=c+V{cosf(a)*d*rx,h*t*rnd(.3f,1)-.25f,sinf(a)*d*rz};
        boulder(p,{r*rnd(1.1f,1.7f),r*rnd(.28f,.5f),r*rnd(.8f,1.2f)},tone(p)*rnd(.6f,1.f),rnd(0,TAU),8,CLIFF,2);
    }
}

// Far stacks, headlands and arches standing in haze.
static void farStack(V c,float r,float h,float salt,int q=1,bool tree=true){
    Stack s{c,r,h,salt,.25f,1.2f,0};
    Massif m=stackRock(s,r*.2f,q);
    m.vines=0;m.near=20;m.far=300;m.moss=.85f;
    m.make();
    if(tree){
        auto in=[s](V p){return stackIn(s,p);};
        for(int i=0;i<3;i++){
            V p=onTop(in,c.x+rnd(-.4f,.4f)*r,c.z+rnd(-.3f,.3f)*r,c.y+h+2);
            if(i==0)oak(p-Y*.2f,r*rnd(.5f,.7f),1,-1);
            for(int k=0;k<40;k++)garden->tuft(p+V{rnd(-1,1)*r*.5f,rnd(0,.3f),rnd(-1,1)*r*.4f},r*rnd(.05f,.1f),5);
        }
    }
}

// Roles and the look shared by every picture; each view then sets its
// own camera, sun and air.
static void world(){
    using namespace stock;
    V paper=stock::BACKGROUND,ink=stock::FOREGROUND;
    ::BACKGROUND=mix(ink,stock::BLUE,.2f)*.55f;
    ::DARKER_BACKGROUND=ink*.3f;
    ::FOREGROUND=paper;
    ::LIGHT_FOREGROUND=stock::MUTED;
    ::MUTED=mix(stock::DARK_FOREGROUND,ink,.5f);
    ::BROWN=mix(mix(stock::BROWN,stock::YELLOW,.3f),::MUTED,.4f);
    ::GREEN=mix(mix(stock::GREEN,stock::YELLOW,.32f),stock::DARK_FOREGROUND,.3f);
    ::CYAN=mix(mix(stock::CYAN,stock::GREEN,.5f),stock::MUTED,.15f);
    ::BLUE=mix(mix(stock::BLUE,stock::CYAN,.35f),paper,.6f);
    ::YELLOW=mix(stock::YELLOW,paper,.5f);
    ::ORANGE=mix(stock::ORANGE,paper,.35f);
    ::RED=stock::RED;::MAGENTA=stock::MAGENTA;
    V ocean=mix(stock::BLUE,stock::CYAN,.55f);
    WLIGHT=mix(paper,stock::YELLOW,.06f)*.94f;
    WDEEP=mix(mix(stock::CYAN,stock::BLUE,.3f),paper,.25f)*.62f;
    WSUN=mix(stock::YELLOW,paper,.7f)*.4f;
    stone=mix(stock::DARK_FOREGROUND,mix(stock::BROWN,stock::YELLOW,.38f),.42f)*.74f;
    stoneWarm=mix(mix(stock::DARK_FOREGROUND,stock::YELLOW,.42f),stock::BROWN,.2f)*.9f;
    stoneCool=mix(mix(stock::DARK_FOREGROUND,ink,.3f),stock::BROWN,.2f)*.72f;
    sprayTone=mix(::BLUE,paper,.75f)*.86f;
    leafTone=mix(mix(stock::GREEN,stock::YELLOW,.22f),stock::FOREGROUND,.22f);

    sun=norm(V{-.85f,.42f,-.12f});sunX=-.08f;sunY=.2f;
    key=mix(::YELLOW,paper,.6f)*3.1f;
    dome=mix(::BLUE,paper,.55f)*.56f;
    bounce=mix(ocean,paper,.4f)*.4f;
    zenith=mix(ocean,ink,.35f)*.62f;
    horizon=mix(::BLUE,paper,.6f)*.85f;
    haze=mix(::BLUE,paper,.4f)*.6f;
    cloudShade=mix(::BLUE,::MUTED,.45f)*.62f;
    cloudTop=mix(paper,::YELLOW,.16f)*.86f;
    fogRate=.006f;
    look.cloudFloor=-1000;look.glow=mix(::YELLOW,paper,.5f);look.glowGain=.2f;
    look.moss=.75f;look.shaft=.00012f;look.cloudShadow=0;
    look.flowerA=mix(stock::MAGENTA,paper,.3f);look.flowerB=mix(stock::MAGENTA,paper,.75f);
    look.topPeak=.2f;look.topShade=.42f;look.exposure=1;
    look.lightSpan=110;look.skyMirror=.95f;look.lichenGain=.75f;
    look.weed=mix(mix(stock::GREEN,stock::BROWN,.6f),stock::YELLOW,.15f)*.3f;look.weedGain=.75f;
    look.barnacle=mix(paper,stock::DARK_FOREGROUND,.45f)*.8f;
    look.lichenA=mix(stock::YELLOW,paper,.2f)*.8f;
    look.lichenB=mix(mix(stock::YELLOW,stock::ORANGE,.5f),paper,.1f)*.7f;
    waterGrain=1.6f;waterSway=.6f;falls_detail::tear=0;
    fallReach=4;fallSpread=.5f;
    look.fallBlur=.0018f;

    sea::deep=mix(mix(stock::BLUE,stock::CYAN,.5f),ink,.3f)*.2f;
    sea::shallow=mix(stock::CYAN,stock::GREEN,.18f)*.46f;
    sea::milk=mix(mix(stock::CYAN,stock::GREEN,.1f),paper,.58f)*.74f;
    sea::glow=mix(mix(stock::CYAN,stock::GREEN,.3f),paper,.12f)*.7f;

    static Isle lawn(V{0,0,0},10,1,1,2);
    garden=&lawn;
    lawn.turf=mix(::GREEN,::CYAN,.3f)*.85f;
    lawn.bright=mix(mix(stock::GREEN,stock::YELLOW,.45f),paper,.2f)*.82f;
}

static void cumulus(){
    using namespace mist;
    for(int i=0;i<26;i++){
        float x=rnd(-100,100),z=rnd(-146,-112);
        cluster({x,rnd(2,11)+8*sm(30,90,fabsf(x+20)),z},rnd(5,11),rnd(.5f,.95f));
    }
    bank(.06f,.44f,170,10);bank(.33f,.5f,196,7);bank(.99f,.36f,178,12);
}

// ---------------------------------------------------------------- 1
namespace arch {
static float rock(V p){
    V q=p-V{13,0,-4};
    float n=2.2f*signedN(p*.11f)+1.f*signedN(p*.31f+one*3);
    float waist=1+.14f*sm(8,2,p.y)-.08f*sm(11,18,p.y);
    float body=(1-sqrtf(sq(q.x/((15.5f+n)*waist))+sq(q.z/((6.6f+.5f*n)*waist))))*7;
    float top=17.2f+1.4f*signedN(V{p.x*.17f,2,p.z*.2f})-2.2f*sm(19,27,p.x)-1.5f*sm(2,-3,p.x);
    float d=std::min(body,top-p.y);
    float hole=1-sqrtf(sq((p.x-8.6f-.25f*n)/8.2f)+sq((p.y+.5f)/12.6f));
    return std::min(d,-hole*5);
}
}
static void theArch(){
    using namespace arch;
    cam.set(-3.6f,48,52);cam.eye=V{0,6.f,51.6f};
    cloudScene=cumulus;
    sea::trains={{.22f,.975f,13,.42f,2.2f,1.5f,.18f},{-.5f,.866f,7.3f,.2f,1.6f,1.4f,.08f},{.7f,.71f,4.1f,.08f,1.3f,1.3f,0}};
    sea::chop=1;sea::reach=8;

    static Isle top(V{15,17.f,-4.2f},10.5f,1.8f,.56f,2);
    top.keel=.25f;top.cover=.75f;top.vines=.5f;
    top.rock=stone;top.turf=garden->turf;top.bright=garden->bright;
    Massif hero{rock,{-4,-1.6f,-12.5f},{30,22,4},2.5f,.44f,stone,tone,2};
    hero.capFloor=7;hero.moss=.62f;hero.vines=.14f;hero.roots=.1f;hero.flowers=.5f;hero.near=90;hero.far=140;
    hero.make();
    top.make();
    bentTree(top.place(.25f,.1f)-Y*.2f,6.2f,2,-1);
    bentTree(top.place(-.5f,-.2f)-Y*.15f,3.6f,2,-1);
    oak(top.place(.74f,-.3f)-Y*.15f,3.1f,1,-1);
    for(int i=0;i<1100;i++){
        V p=top.place(rnd(-.9f,.9f),rnd(.1f,.95f));
        top.tuft(p,rnd(.1f,.34f),6,i%3==0);
    }
    Stack pin{{-15,0,-15},3.6f,19,3.7f,.3f,1.2f,.04f};
    Massif needle=stackRock(pin,1.5f,2,.5f);
    needle.make();
    {
        auto in=[pin](V p){return stackIn(pin,p);};
        V p=onTop(in,pin.c.x+pin.lean*pin.h,pin.c.z,26);
        bentTree(p-Y*.2f,3.f,2,-1);
        for(int i=0;i<300;i++){
            float a=rnd(0,TAU),r=rnd(0,2.3f);
            garden->tuft(p+V{r*cosf(a),rnd(0,.25f),r*sinf(a)*.8f},rnd(.1f,.3f),6,i%4==0);
        }
    }
    farStack(V{-44,0,-92},6.5f,17,1.3f);
    farStack(V{-27,0,-128},5.5f,12,4.1f,1,false);
    farStack(V{-66,0,-120},9,21,2.2f);
    farStack(V{6,0,-150},7,15,5.2f,0,false);
    skerry(V{-17,0,24},7,4.f,1.1f,24);
    skerry(V{20,0,13},5,2.6f,.9f,12);
    sea::fill(seaLevel);
    burst(V{1.2f,.1f,2.3f},21,1.8f,300,.9f);
    burst(V{17,.1f,3.6f},17,2.4f,260,.8f);
    burst(V{-15,.1f,-10.6f},15,1.8f,180,.8f);
    sea::washes.push_back({V{8.5f,0,3},5,9,.9f});sea::washes.push_back({V{6,0,14},7,6,.7f});
    flight(.2f,.3f,.2f,7,70,105,.55f,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 2
static void needleStack(){
    cam.set(-6,60,58);cam.eye=V{0,8,57};
    cloudScene=[]{
        using namespace mist;
        for(int i=0;i<30;i++){
            float x=rnd(-104,-34),z=rnd(-146,-124);
            cluster({x,rnd(3,9)+.14f*(-34-x),z},rnd(5,10),rnd(.5f,.8f));
        }
    };
    // A low sun behind the viewer's right shoulder: gold on the stone,
    // long shadows, a deep sky opposite.
    sun=norm(V{.74f,.2f,.5f});sunX=1.3f;sunY=.4f;
    V paper=stock::BACKGROUND,gold=mix(stock::YELLOW,stock::ORANGE,.3f);
    key=mix(gold,paper,.3f)*3.7f;
    dome=mix(mix(stock::BLUE,stock::CYAN,.2f),paper,.42f)*.5f;
    bounce=mix(mix(stock::BLUE,stock::CYAN,.5f),paper,.3f)*.36f;
    zenith=mix(mix(stock::BLUE,stock::CYAN,.3f),stock::FOREGROUND,.3f)*.66f;
    horizon=mix(mix(gold,stock::MAGENTA,.35f),paper,.6f)*.9f;
    haze=mix(mix(gold,stock::BLUE,.6f),paper,.5f)*.62f;
    cloudShade=mix(mix(stock::BLUE,::MUTED,.5f),paper,.2f)*.6f;
    cloudTop=mix(paper,gold,.4f)*.95f;
    look.glow=mix(gold,paper,.5f);look.glowGain=.12f;look.lightSpan=120;look.skyWisps=.16f;look.skyScale=.62f;
    sea::trains={{.3f,.954f,15,.5f,2.3f,1.5f,.3f},{-.45f,.893f,8.1f,.2f,1.6f,1.4f,.12f},{.75f,.66f,4.3f,.08f,1.3f,1.3f,0}};
    sea::rings=2.4f;sea::reach=10;look.tideWet=3.3f;
    for(auto &t:sea::trains){t.bend=2.8f;t.shoal=.6f;}
    sea::deep=mix(mix(stock::BLUE,stock::CYAN,.45f),stock::FOREGROUND,.2f)*.3f;sea::shallow=sea::shallow*1.3f;sea::seaSky=.22f;sea::sunlit=.22f;

    Stack pin{{-7,0,0},4.6f,24,2.4f,.36f,1.1f,.035f};
    Massif needle=stackRock(pin,1.9f,2,.48f);
    needle.vines=.1f;needle.capFloor=11;
    needle.make();
    auto in=[pin](V p){return stackIn(pin,p);};
    {
        V p=onTop(in,pin.c.x+pin.lean*pin.h+.3f,pin.c.z,27);
        bentTree(p-Y*.25f,4.4f,2,-1,.2f);
        for(int i=0;i<700;i++){
            float a=rnd(0,TAU),r=rnd(0,3.f);
            V q=onTop(in,p.x+r*cosf(a),p.z+r*sinf(a)*.8f,27);
            if(q.y<21)continue;
            garden->tuft(q,rnd(.1f,.32f),6,i%4==0);
        }
    }
    // Fallen blocks at its foot break the swell.
    skerry(V{-12,0,4.5f},3.2f,2.4f,1.7f,10,1.1f);
    skerry(V{-2,0,4},2.6f,2,1.1f,7);
    skerry(V{24,0,30},7,3.2f,1.1f,16,1.1f);
    farStack(V{-50,0,-64},7,17,1.3f);
    farStack(V{-84,0,-100},10,22,2.2f);
    farStack(V{-26,0,-130},6,12,4.1f,1,false);
    farStack(V{31,0,-84},4.6f,17,3.3f);
    farStack(V{50,0,-120},10,11,5.2f,1,false);
    farStack(V{78,0,-100},7,20,6.6f,1);
    sea::fill(seaLevel);
    burst(V{-12.2f,.1f,6.8f},19,2.2f,300,.8f,V{-.08f,0,.05f});
    burst(V{-3.5f,.1f,5.8f},13,1.8f,220,.6f);
    burst(V{23,.1f,32.5f},10,2,160,.5f);
    sea::washes.push_back({V{-7,0,7},9,5,.95f});
    flight(.56f,.24f,.2f,8,50,90,.6f,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 3
namespace surf {
// A dark cliff with a reef of flat beds stepping down from its foot
// towards the viewer and the open water on the left.
static float reef(V p){
    float n=1.1f*signedN(p*.2f)+.4f*signedN(p*.6f+one*4);
    // the cliff
    V q=p-V{-2,0,-8};
    float wall=std::min((1-sqrtf(sq(q.x/(10.5f+n))+sq(q.z/(5.2f+.5f*n))))*6+.1f*(13-p.y)*.3f,14+1.2f*signedN(V{p.x*.2f,2,p.z*.2f})-p.y);
    // the reef
    float s=(p.x+5.5f)*.42f+(11.5f-p.z)*.36f+.5f*n;
    float top=.55f+.85f*std::clamp(floorf(s*.62f),0.f,4.f);
    float edge=std::min({p.x+6.5f+1.2f*sinf(p.z*.45f)+.5f*n,12.2f+1.1f*sinf(p.x*.5f)-p.z+.4f*n,p.z+6});
    float shelf=std::min(edge+.45f*floorf(p.y/.85f)*0,top-p.y);
    return std::max(wall,shelf);
}
}
static void surfBurst(){
    using namespace surf;
    cam.set(-2.5f,34,26);cam.eye=V{-.5f,3.1f,29};
    cloudScene=[]{
        using namespace mist;
        for(int i=0;i<14;i++){
            float x=rnd(-90,90),z=rnd(-146,-124);
            cluster({x,rnd(4,9),z},rnd(4,7),rnd(.35f,.55f));
        }
    };
    // Against the light: the sun stands ahead, high and to the left.
    sun=norm(V{-.4f,.52f,-.76f});sunX=.2f;sunY=-.12f;
    V paper=stock::BACKGROUND;
    key=mix(::YELLOW,paper,.6f)*3.6f;
    dome=mix(::BLUE,paper,.5f)*.64f;
    look.glow=mix(::YELLOW,paper,.6f);look.glowGain=.36f;look.lightSpan=74;look.exposure=.92f;
    look.shaft=.0004f;look.shaftNear=.3f;look.shaftFar=30;
    sea::trains={{.55f,.835f,11,.5f,2.4f,1.3f,.42f},{-.3f,.954f,6.3f,.16f,1.6f,1.4f,.2f},{.8f,.6f,3.3f,.07f,1.3f,1.3f,0}};
    sea::reach=7;sea::glitter=1.7f;sea::lace=.42f;sea::churn=.72f;
    waterGrain=1.7f;waterSway=.3f;fallReach=2.4f;fallSpread=.36f;falls_detail::necking=-1.2f;WLIGHT=WLIGHT*.97f;WDEEP=mix(stock::CYAN,stock::BLUE,.3f)*.58f;look.lamina=.45f;look.laminaFreq=9;
    look.moss=.3f;look.tideWet=3.4f;

    Massif rocks{reef,{-14,-1.6f,-14},{24,16,13.5f},1.3f,.42f,stone,tone,2};
    rocks.capFloor=8;rocks.moss=.6f;rocks.vines=.05f;rocks.rubble=.5f;rocks.near=60;rocks.far=100;rocks.flowers=.4f;
    rocks.make();
    bentTree(onTop(reef,-3,-8,17)-Y*.2f,3.6f,2,-1,.24f);
    skerry(V{-10.5f,0,12},2.6f,1.6f,.8f,8,.8f);
    skerry(V{5.5f,0,14.6f},5,1.2f,.5f,10,.7f);
    farStack(V{-34,0,-64},6,18,1.3f);
    farStack(V{-64,0,-110},9,20,2.2f,1,false);
    farStack(V{40,0,-100},10,22,3.2f);
    // Water from the last wave still runs off the beds in little falls.
    struct F{float x,s;};
    for(F f:{F{3.2f,.5f},F{7.6f,.62f},F{.4f,.36f},F{11.6f,.5f},F{14.6f,.4f}}){
        // Find the front edge of the reef here, and the bed that ends at it.
        float z=6;
        while(z<16&&reef(V{f.x,.3f,z})>0)z+=.05f;
        V lip=onTop(reef,f.x,z-.9f,6)+V{0,-.03f,0};
        lip.z=z+.35f;
        spill(lip,f.s,lip.y,stone,.32f,7);
        sea::washes.push_back({V{lip.x,0,lip.z+1.1f},2.2f*f.s+1,1.3f,.8f});
        burst(V{lip.x,.05f,lip.z+.75f},4.5f*sqrtf(lip.y),.9f*f.s+.3f,60,.5f);
    }
    sea::fill(seaLevel);
    // The wave that has just struck the corner of the reef.
    burst(V{-7.2f,.2f,4.6f},25,2.5f,640,1,V{.0f,.05f,.0f},.5f);
    burst(V{-8.8f,.2f,6.6f},14,3.f,300,.7f,V{-.1f,0,.06f},.5f);
    burst(V{-5,.2f,12.2f},7,2.f,200,.5f);
    sea::washes.push_back({V{-8,0,11},6,5,.85f});
    flight(.74f,.2f,.14f,5,60,100,.6f,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 4
namespace pool {
static const float top=1.6f,water=1.38f;
static const V pc{-.5f,water,8.5f};
static const float prx=10.5f,prz=5.f;
static float wob(float a){return 1+.1f*sinf(3*a+1.3f)+.06f*sinf(5*a+2.9f)+.03f*sinf(9*a);}
// Distance from the pool's edge: negative over the water.
static float basin(float x,float z){
    float dx=(x-pc.x)/prx,dz=(z-pc.z)/prz;
    return (hypotf(dx,dz)-wob(atan2f(dz,dx)))*std::min(prx,prz)+.35f*signedN(V{x*.5f,3,z*.5f});
}
static float bed(float x,float z){
    float b=basin(x,z);
    return water-.85f*(1-expf(std::min(0.f,b)*.9f))+.05f*signedN(V{x*1.3f,5,z*1.3f})+.5f*sm(-.5f,.4f,b);
}
static float shelf(V p){
    float n=1.2f*signedN(p*.17f)+.5f*signedN(p*.5f+one*2);
    float sea=p.z+8.5f+1.6f*sinf(p.x*.21f)+n;
    float h=top+.22f*signedN(V{p.x*.3f,1,p.z*.3f})+.9f*sm(11,22,p.x)+.7f*sm(-13,-23,p.x)-1.15f*sm(.5f,-1.2f,basin(p.x,p.z));
    h-=.8f*floorf(3*sm(4.5f,0,sea));
    return std::min(sea,h-p.y);
}
static bool wet(V q){return basin(q.x,q.z)<.7f;}

// Seaweed: a bunch of flat, wavy, forked ribbons that lie where they fall.
static void wrack(V p,float size,int n,V col,float lie=1){
    for(int i=0;i<n;i++){
        V dir=axis(rnd(0,TAU)),side=cross(dir,Y);
        float l=size*rnd(.5f,1.2f),w=size*rnd(.02f,.045f),ph=rnd(0,TAU);
        V c=col*rnd(.7f,1.3f);
        V prev=p,pw=side*w*.4f;
        int seg=9;
        for(int j=1;j<=seg;j++){
            float t=float(j)/seg;
            V q=p+dir*(l*t)+side*(l*.12f*sinf(ph+5*t))+Y*(size*(1-lie)*.5f*sinf(PI*t)+.012f*sinf(ph+9*t));
            V qw=side*(w*(.5f+.8f*sinf(PI*sqrtf(t))));
            quad(prev-pw,prev+pw,q+qw,q-qw,c*(.8f+.3f*sinf(ph+7*t)),LEAF);
            if(j==seg-3&&i%2==0){
                // a short fork
                V f=q+(dir+side*rnd(-1,1))*(l*.3f);
                tri(q-qw,q+qw,f,c*.9f,LEAF);
            }
            prev=q;pw=qw;
        }
    }
}
static void limpet(V p,float r,V col){
    V apex=p+Y*r*.55f+V{rnd(-.2f,.2f)*r,0,rnd(-.2f,.2f)*r};
    for(int i=0;i<12;i++){
        float a=TAU*i/12,b=TAU*(i+1)/12;
        tri(apex,p+axis(a)*r*(i%2?1.f:.93f),p+axis(b)*r*((i+1)%2?1.f:.93f),col*(i%2?1.f:.72f),STONE);
    }
}
static void mussels(V p,float size,int n){
    for(int i=0;i<n;i++){
        V c=p+V{rnd(-1,1),0,rnd(-1,1)}*size+Y*rnd(.01f,.05f);
        float s=rnd(.05f,.085f);
        V col=mix(stock::FOREGROUND,stock::BLUE,rnd(.04f,.16f))*rnd(.2f,.34f);
        size_t from=faces.size();
        ball(c,V{s*.5f,s*.42f,s*1.15f},8,col,METAL);
        float a=rnd(0,TAU),ca=cosf(a),sa=sinf(a);
        for(size_t k=from;k<faces.size();k++)for(V *v:{&faces[k].a,&faces[k].b,&faces[k].c}){
            V q=*v-c;*v=c+V{q.x*ca-q.z*sa,q.y,q.x*sa+q.z*ca};
        }
    }
}
// A turret shell lying on its side: whorls shrinking to a point, banded.
static void whelk(V p,float size,V col,float turn){
    V ax=norm(axis(turn)+Y*.12f),u=norm(cross(ax,Y)),v=cross(ax,u);
    float R=size*.34f;
    V base=p+Y*R*.9f-ax*size*.35f;
    const int rings=18,sides=10;
    auto ring=[&](int j,int i){
        float t=float(j)/rings,a=TAU*i/sides;
        float r=R*(1-t)*(1+.16f*sinf(t*4.5f*TAU+a))*sm(-.02f,.08f,t)+R*.02f;
        return base+ax*(size*1.5f*t)+(u*cosf(a)+v*sinf(a))*r;
    };
    for(int j=0;j<rings;j++)for(int i=0;i<sides;i++){
        float band=.72f+.28f*sm(-.2f,.5f,sinf(float(j)/rings*4.5f*TAU+TAU*i/sides));
        quad(ring(j,i),ring(j,i+1),ring(j+1,i+1),ring(j+1,i),col*band*(i%2?1.f:.94f),STONE);
    }
}
// A fan shell lying open side down.
static void cockle(V p,float r,V col,float turn){
    V hinge=p-axis(turn)*r*.7f+Y*r*.08f;
    for(int i=0;i<11;i++){
        float a=turn+(i-5.5f)*.24f,b=turn+(i-4.5f)*.24f;
        V pa=hinge+axis(a)*r*1.5f*(1-.03f*sq(i-5.f)*.3f)-Y*r*.06f,pb=hinge+axis(b)*r*1.5f*(1-.03f*sq(i-4.f)*.3f)-Y*r*.06f;
        V mid=hinge+axis((a+b)*.5f)*r*.8f+Y*r*.3f;
        V c=col*(i%2?1.f:.8f);
        tri(hinge,pa,mid,c*.9f,STONE);tri(hinge,mid,pb,c,STONE);
        tri(mid,pa,pb,c*1.05f,STONE);
    }
}
static void starfish(V p,float r,V col,float turn){
    for(int k=0;k<5;k++){
        float a=turn+TAU*k/5+rnd(-.12f,.12f);
        V d=axis(a),s=cross(d,Y);
        float bend=rnd(-.25f,.25f);
        V prev=p;float pw=r*.26f;
        for(int j=1;j<=7;j++){
            float t=j/7.f;
            V q=p+d*(r*t)+s*(r*bend*t*t)+Y*(r*.02f);
            float w=r*.26f*(1-t*.86f);
            V hump=Y*(r*.13f*(1-t*.7f));
            V c=col*rnd(.9f,1.1f);
            quad(prev-s*pw,prev+hump,q+hump*.9f,q-s*w,c*.85f,STONE);
            quad(prev+hump,prev+s*pw,q+s*w,q+hump*.9f,c*1.05f,STONE);
            prev=q;pw=w;
        }
    }
    ball(p+Y*r*.08f,V{r*.3f,r*.14f,r*.3f},8,col*1.05f,STONE);
}
}
static void tidePool(){
    using namespace pool;
    cam.set(7.5f,30,24);cam.eye=V{0,6.2f,24.6f};
    cloudScene=[]{
        using namespace mist;
        for(int i=0;i<20;i++){
            float x=rnd(-100,100),z=rnd(-146,-120);
            cluster({x,rnd(4,10)+3*sm(20,80,fabsf(x)),z},rnd(5,9),rnd(.45f,.7f));
        }
    };
    sun=norm(V{-.7f,.55f,.25f});sunX=.0f;sunY=.1f;
    look.lightSpan=90;look.tideWet=1.3f;look.moss=.3f;look.lichenGain=.7f;look.weedGain=.4f;look.barnacle=mix(look.barnacle,stoneWarm,.4f)*.5f;look.lamina=.4f;look.laminaFreq=8;
    sea::trains={{.1f,.995f,12,.2f,2.f,1.3f,.12f},{-.5f,.866f,6.3f,.09f,1.5f,1.4f,0},{.7f,.71f,3.6f,.04f,1.3f,1.3f,0}};
    sea::reach=6;sea::chop=.7f;
    look.waterBody=mix(stock::CYAN,stock::BLUE,.25f)*.1f;
    look.bedTone=mix(mix(stock::YELLOW,stock::BACKGROUND,.55f),stock::DARK_FOREGROUND,.35f)*.8f;
    look.murk=1.2f;look.ripple=.45f;look.swell=.35f;look.fresnel=.16f;look.skyMirror=.95f;look.poolWarm=0;
    bedLevel=bed;

    Massif rocks{shelf,{-30,-1.6f,-11},{30,4,26},.66f,.5f,stone*.85f,[](V p){return mix(tone(p),stoneWarm,.3f)*(.4f+.3f*noise(p*.4f));},2};
    rocks.capFloor=1e9f;rocks.moss=0;rocks.vines=0;rocks.rubble=.45f;rocks.near=50;rocks.far=90;
    rocks.make();
    // The floor of the pool.
    ground([](float x,float z){return std::min(bed(x,z),water-.02f)-1.5f*sm(.5f,1.2f,basin(x,z));},pc.x-prx*1.4f,pc.x+prx*1.4f,pc.z-prz*1.5f,pc.z+prz*1.5f,.25f,[](V m){return look.bedTone*(.8f+.3f*noise(m*2));},SAND);
    // Stones standing in it, and loose ones round its edge.
    for(int i=0;i<46;i++){
        float a=rnd(0,TAU),k=rnd(.55f,1.12f);
        V p={pc.x+cosf(a)*prx*k*wob(a),0,pc.z+sinf(a)*prz*k*wob(a)};
        float r=powf(rnd(),1.6f)*.55f+.12f;
        p.y=std::max(bed(p.x,p.z),water-.3f)+r*.1f;
        boulder(p,{r*rnd(1,1.5f),r*rnd(.35f,.6f),r},tone(p)*rnd(.6f,1.05f),rnd(0,TAU),8,CLIFF,2);
        if(basin(p.x,p.z)<0)ripples.push_back({V{p.x,water,p.z},r*1.3f,.25f,0,.2f});
    }
    V weedA=mix(mix(stock::GREEN,stock::BROWN,.62f),stock::FOREGROUND,.25f)*.3f;
    V weedB=mix(stock::BROWN,stock::FOREGROUND,.2f)*.4f;
    V weedC=mix(mix(stock::GREEN,stock::YELLOW,.15f),stock::BROWN,.5f)*.3f;
    for(int i=0;i<90;i++){
        float a=rnd(0,TAU),k=rnd(.86f,1.1f);
        V p={pc.x+cosf(a)*prx*k*wob(a),0,pc.z+sinf(a)*prz*k*wob(a)};
        float b=basin(p.x,p.z);
        p.y=b<0?water+.012f:std::max(water+.02f,top-.3f);
        if(b>=0)p=onTop(shelf,p.x,p.z,top+1.5f)+Y*.02f;
        V col=i%5==0?weedB:i%3==0?weedC:weedA;
        wrack(p,rnd(.7f,1.5f),16+ri(14),col,b<0?1:.8f);
    }
    // Small life on the stone by the water.
    V shellA=mix(stock::BACKGROUND,stock::YELLOW,.32f)*.56f,shellB=mix(stock::BACKGROUND,mix(stock::MAGENTA,stock::ORANGE,.5f),.34f)*.54f;
    {
        std::vector<V> spots;
        for(int i=0;i<520;i++){
            float x=rnd(-14,13),z=rnd(1.5f,16.5f);
            float b=basin(x,z);
            if(b<.15f||b>5.5f||noise(V{x*.5f,7,z*.5f})<.42f)continue;
            spots.push_back({x,0,z});
        }
        settle(spots);
        for(size_t i=0;i<spots.size();i++){
            V p=spots[i];
            if(p.y<water)continue;
            if(i%4==0)mussels(p,.2f,9+ri(8));
            else limpet(p,rnd(.05f,.1f),mix(shellA,stock::DARK_FOREGROUND,rnd(.3f,.7f))*.85f);
        }
    }
    struct S{float x,z,r,t;int kind;};
    std::vector<S> finds={S{.3f,14.9f,.36f,.4f,0},S{-6.4f,14.7f,.3f,1.9f,0},S{3.1f,14.9f,.22f,2,1},S{1.5f,15.3f,.15f,1,2},S{-1.f,15.f,.18f,4,1},S{5.2f,14.4f,.16f,3,2},
             S{-5.6f,14.3f,.17f,5,2},S{8.4f,6.2f,.26f,1.3f,0},S{-2.2f,15.5f,.12f,2.2f,2},S{.5f,14.6f,.13f,.6f,1},S{-7.f,15,.2f,3.3f,1},
             S{4.3f,15.5f,.3f,2.1f,0},S{6.8f,15,.14f,.2f,2},S{-4.4f,15.3f,.12f,1.2f,2},S{-10.5f,9,.24f,2.6f,0},S{2.4f,14.3f,.1f,.9f,2}};
    std::vector<V> at;
    for(const S &q:finds)at.push_back({q.x,0,q.z});
    settle(at);
    for(size_t i=0;i<finds.size();i++){
        const S &q=finds[i];
        V p=at[i];
        if(p.y<water)continue;
        if(q.kind==0)starfish(p+Y*.015f,q.r*1.35f,mix(stock::ORANGE,stock::YELLOW,.25f)*.85f,q.t);
        else if(q.kind==1)whelk(p,q.r,mix(shellA,shellB,.5f),q.t);
        else cockle(p+Y*.01f,q.r,mix(shellA,shellB,rnd()),q.t);
    }
    for(int i=0;i<10;i++){
        float x=pc.x+rnd(-.8f,.8f)*prx,z=pc.z+rnd(-.7f,.7f)*prz;
        if(basin(x,z)>-.6f)continue;
        ripples.push_back({V{x,water,z},rnd(.25f,.6f),rnd(.3f,.7f),0,0});
    }
    // The coast behind: a headland on the right, a stack standing off it.
    Stack big{{8,0,-40},5.6f,13.5f,1.7f,.3f,1.15f,.02f};
    Massif m=stackRock(big,2.2f,2,.46f);m.make();
    {
        auto in=[big](V p){return stackIn(big,p);};
        V p=onTop(in,big.c.x+.5f,big.c.z,28);
        bentTree(p-Y*.2f,3.8f,2,-1);
        for(int i=0;i<500;i++){
            float a=rnd(0,TAU),r=rnd(0,4.f);
            V q=onTop(in,p.x+r*cosf(a),p.z+r*sinf(a)*.8f,28);
            if(q.y>10.5f)garden->tuft(q,rnd(.1f,.32f),6,i%4==0);
        }
    }
    Stack slim{{-19,0,-58},3.2f,9,5.1f,.3f,1.2f,-.03f};
    Massif m2=stackRock(slim,1.5f,1,.48f);m2.make();
    farStack(V{-62,0,-112},11,13,1.3f);
    farStack(V{56,0,-76},17,13,2.6f,1,false);
    pond(V{pc.x,water,pc.z},prx*1.3f,prz*1.35f,wet,[](V m){return m.y<60&&m.z<pc.z+prz*1.2f;});
    sea::fill(seaLevel);
    burst(V{8,.1f,-33.8f},10,2,160,.6f);
    burst(V{-5,.1f,-9.8f},7,2.4f,140,.5f);
    burst(V{12,.1f,-9.6f},6,2,100,.4f);
    flight(.36f,.2f,.2f,6,70,110,.6f,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 5
namespace clifftop {
static const float rim=40;
// The edge of the land: it runs away ahead of the viewer, who stands on
// it, in a row of headlands and bays.
static float coast(float z){return 3+.21f*(62-z)+7*sinf(z*.05f+.6f)+2.5f*sinf(z*.13f);}
static float crown(float x,float z){return rim+1.2f*signedN(V{x*.06f,1,z*.06f})+.025f*(x-coast(z));}
static float land(V p){
    float n=2.6f*signedN(p*.07f)+1.1f*signedN(p*.19f+one*5);
    float lean=.15f*(rim-p.y);
    float x=p.x-coast(p.z)+lean+n*sm(rim,rim-6,p.y);
    return std::min(x,crown(p.x,p.z)-p.y);
}
static void gull(V p,float scale,V c,V tipTone){
    float bank=rnd(-.6f,.6f);
    V across=(X*cosf(bank)+Y*sinf(bank))*scale,up=(Y*cosf(bank)-X*sinf(bank))*scale;
    V line=norm(Z+X*rnd(-.9f,.9f))*scale;
    ball(p,V{.10f,.091f,.25f}*scale,6,c);
    for(int dir:{-1,1}){
        float lift=.1f+.2f*rnd();
        V elbow=p+across*(dir*.42f)+up*lift,wrist=p+across*(dir*.74f)+up*(lift*.8f)-line*.08f;
        V tip=p+across*(dir*1.08f)+up*(lift*.25f-.06f)-line*.3f;
        V edge=elbow-line*.24f-up*.03f,back=wrist-line*.2f-up*.02f;
        quad(p+line*.16f,elbow,edge,p-line*.2f,c);
        quad(elbow,wrist,back,edge,c);
        tri(wrist,tip,back,tipTone);
        tri(p,p-line*.18f,p-line*.56f+across*dir*.18f,c);
    }
}
}
static void cliffTop(){
    using namespace clifftop;
    cam.set(14,52,40);cam.eye=V{0,rim+6,64};
    cloudScene=[]{
        using namespace mist;
        for(int i=0;i<22;i++){
            float x=rnd(-100,100),z=rnd(-146,-116);
            cluster({x,rnd(4,10)+6*sm(20,80,fabsf(x+30)),z},rnd(5,10),rnd(.45f,.8f));
        }
    };
    sun=norm(V{-.72f,.5f,.1f});sunX=-.05f;sunY=.05f;
    look.lightSpan=230;look.skyWisps=.6f;fogRate=.0024f;haze=mix(mix(stock::BLUE,stock::CYAN,.3f),stock::BACKGROUND,.35f)*.5f;
    look.flowerA=mix(stock::MAGENTA,stock::BACKGROUND,.15f);look.flowerB=mix(stock::MAGENTA,stock::BACKGROUND,.5f);
    sea::trains={{.7f,.714f,14,.42f,2.2f,1.5f,.15f},{.25f,.968f,8.1f,.2f,1.6f,1.4f,.06f},{.95f,.31f,4.3f,.08f,1.3f,1.3f,0}};
    sea::reach=12;sea::streak=0;sea::rings=1.6f;sea::lace=.8f;sea::sunlit=.2f;sea::sunSlope=5;

    Massif cliff{[](V p){return std::min(land(p),37-p.z);},{-14,-1.6f,-150},{112,rim+3,38},3.4f,.44f,stone,tone,2};
    cliff.capFloor=rim-9;cliff.moss=1;cliff.vines=.08f;cliff.flowers=.5f;cliff.near=75;cliff.far=125;cliff.rubble=.5f;
    cliff.make();
    // Close to the viewer the beds are thinner, so no slab fills the view.
    Massif brink{[](V p){return std::min(land(p),p.z-35);},{-14,rim-24,35},{44,rim+3,72},1.75f,.46f,stone,tone,2};
    brink.capFloor=rim-9;brink.moss=1;brink.vines=.1f;brink.flowers=.5f;brink.near=75;brink.far=125;brink.rubble=.55f;
    brink.make();
    Massif foot{[](V p){return std::min({land(p),p.z-35,rim-21-p.y});},{-14,-1.6f,35},{44,rim-20,72},3.4f,.44f,stone,tone,1};
    foot.capFloor=1e9f;foot.vines=0;foot.near=40;foot.far=125;foot.rubble=.5f;
    foot.make();
    // Turf on the top, thick with grass and sea pinks near the viewer.
    {
        float step=.5f;
        for(float z=-150;z<72;z+=step)for(float x=-10;x<112;x+=step){
            V m={x+step*.5f,rim-2.5f,z+step*.5f};
            if(land(m)<1.4f||len(m-cam.eye)>130)continue;
            auto h=[&](float a,float b){return crown(a,b)+.08f;};
            V a={x,h(x,z),z},b={x+step,h(x+step,z),z},c={x+step,h(x+step,z+step),z+step},d={x,h(x,z+step),z+step};
            quad(a,b,c,d,garden->grassTone(m)*.5f,GRASS);
        }
        for(int i=0;i<700000;i++){
            float z=cam.eye.z+3-powf(rnd(),1.7f)*150,x=coast(z)+powf(rnd(),1.4f)*70;
            V m={x,rim-2.5f,z};
            float in=land(m);
            float far=len(m-cam.eye);
            if(in<(far<45?-1.5f:.9f))continue;
            if(far>100||rnd()>sm(105,12,far)+.04f)continue;
            V p={x,crown(x,z)+.08f,z};
            // Out on the broken edge the grass grows on whatever slab is there.
            if(in<1.6f){
                p=onTop(land,x,z,rim+3);
                if(p.y<rim-3.5f||rnd()<.35f)continue;
            }
            float lush=noise(V{x*.3f,4,z*.3f});
            float pinks=sm(.55f,.8f,noise(V{x*.16f,9,z*.16f})+.3f*noise(V{x*.6f,2,z*.6f}));
            bool flower=rnd()<.012f+.2f*pinks;
            garden->tuft(p,rnd(.1f,.3f)*(1+.8f*sm(.5f,.9f,lush))*(1+far*.012f),far<40?7:4,flower&&far>=38);
            if(flower&&far<38)for(int k=0;k<1+ri(2);k++)thrift(p+V{rnd(-.15f,.15f),0,rnd(-.15f,.15f)},rnd(.3f,.5f));
        }
    }
    auto lawn=[&](float off,float z){float x=coast(z)+off;return V{x,crown(x,z)-.25f,z};};
    bentTree(lawn(6.5f,55),6.4f,2,-1,.3f,true);
    bentTree(lawn(11,20),5.5f,2,1,.26f);
    bentTree(lawn(14,-24),5,1,1,.26f);
    bentTree(lawn(10,-70),5,1,1,.26f);
    // The line of stacks the sea has cut off from the cliff.
    struct K{float z,x,r,h,salt;int q;};
    for(K k:{K{36,-13,5.f,31,1.3f,2},K{4,-22,4.6f,28,2.9f,2},K{-30,-12,5,25,4.4f,2},K{-58,-34,5.6f,23,5.7f,1},K{-96,-16,6,21,7.1f,1},K{-132,-44,7,19,8.2f,1},K{-70,-70,6,16,9.9f,1}}){
        float x=k.x;
        Stack s{{x,0,k.z},k.r,k.h,k.salt,.26f,1.1f,0};
        Massif m=stackRock(s,k.q==2?2.3f:2.8f,k.q,.46f);
        m.capFloor=k.h*.55f;m.near=85;m.far=150;
        m.make();
        auto in=[s](V p){return stackIn(s,p);};
        for(int i=0;i<(k.q==2?1800:600);i++){
            float a=rnd(0,TAU),r=sqrtf(rnd())*k.r*.9f;
            V q=onTop(in,x+r*cosf(a),k.z+r*sinf(a)*.85f,k.h+2);
            if(q.y>k.h-2.5f)garden->tuft(q,rnd(.12f,.4f),k.q==2?6:4,i%7==0);
        }
        if(k.z>-40)bentTree(onTop(in,x+.5f,k.z,k.h+2)-Y*.2f,k.r*.62f,k.q-1,1,.25f);
        sea::washes.push_back({V{x-1,0,k.z+2},k.r*2.2f,k.r*2.f,.9f});
    }
    skerry(V{-28,0,24},5,3,1.2f,12,1.2f);
    skerry(V{-40,0,-16},4,3,1,8,1.2f);
    skerry(V{coast(50)-6,0,50},4,3,1.4f,9,1.3f);
    sea::fill(seaLevel);
    burst(V{-17,.1f,39.5f},12,2.6f,220,.7f);burst(V{-26,.1f,7.5f},12,2.6f,220,.7f);burst(V{-16,.1f,-26},12,2.6f,200,.7f);
    burst(V{-29,.1f,26},8,2.4f,120,.5f);
    // Birds wheel below the viewer, over the water.
    for(int j=0;j<12;j++){
        float z=rnd(-20,44);
        gull(V{rnd(-34,-2),rnd(12,34),z},rnd(.5f,.85f),::FOREGROUND*.92f,::DARKER_BACKGROUND);
    }
}

// ---------------------------------------------------------------- 6
namespace dusk {
// A far arch on the skyline.
static float gate(V p){
    V q=p-V{24,0,-96};
    float n=1.6f*signedN(p*.1f);
    float body=(1-sqrtf(sq(q.x/(15+n))+sq(q.z/5.5f)))*7;
    float d=std::min(body,12.5f+.8f*signedN(V{p.x*.2f,3,1})-1.8f*sm(4,13,q.x)-p.y);
    float hole=1-sqrtf(sq((q.x+4.5f)/5.6f)+sq((p.y+.5f)/8.2f));
    return std::min(d,-hole*5);
}
// The water's edge on the sand in front of the viewer.
static const float film=.09f;
static float strand(float x){return 15-.17f*x+1.5f*sinf(x*.16f+1)+.7f*sinf(x*.43f);}
static float calm(float x,float z){return sm(strand(x)-.3f,strand(x)-10,z);}
static bool sandy(V q){return q.z>strand(q.x)+.75f*signedN(V{q.x*.33f,2,1})+.3f*signedN(V{q.x*1.1f,4,q.z*.3f});}
static float sandBed(float x,float z){return film-.015f+.012f*(z-strand(x));}
}
static void lastLight(){
    cam.set(-4.5f,48,52);cam.eye=V{0,4.2f,51.6f};
    cloudScene=[]{
        using namespace mist;
        for(int i=0;i<46;i++){
            float x=rnd(-100,100),z=rnd(-146,-112);
            V c={x,rnd(15,30),z};
            float r=rnd(3,6);
            puff(c,{r*rnd(2.4f,4.5f),r*.3f,r});
            puff(c+V{r*1.5f,r*.2f,0},{r*2,r*.24f,r*.8f});
        }
    };
    // The sun is going under the sea, ahead and a little to the right.
    sunX=.505f;sunY=.628f;
    sun=norm(cam.ray(sunX*W,sunY*H));
    V paper=stock::BACKGROUND,ink=stock::FOREGROUND;
    V ember=mix(stock::ORANGE,stock::YELLOW,.55f),rose=mix(stock::MAGENTA,stock::ORANGE,.6f);
    V slate=mix(mix(stock::CYAN,stock::BLUE,.4f),ink,.32f)*.8f;
    key=mix(ember,paper,.15f)*3.f;
    dome=mix(slate,paper,.1f)*.34f;
    bounce=mix(mix(ember,rose,.4f),ink,.5f)*.2f;
    zenith=slate*.5f;
    horizon=mix(mix(ember,stock::YELLOW,.5f),paper,.2f)*1.02f;
    haze=mix(mix(ember,rose,.2f),slate,.4f)*.52f;
    cloudShade=mix(slate,ink,.3f)*.34f;
    cloudTop=mix(ember,rose,.12f)*1.15f;
    look.glow=mix(mix(ember,stock::YELLOW,.4f),paper,.15f);look.glowGain=.8f;look.sunDisk=.45f;look.skyWisps=.3f;look.skyScale=.74f;
    look.moon=.016f;look.moonX=sunX;look.moonY=sunY;look.moonSeas=0;look.moonTone=mix(ember,paper,.5f)*1.9f;
    look.exposure=.75f;look.topPeak=.14f;look.topShade=.5f;look.vignette=1.f;look.lightSpan=120;
    look.flowerA=look.flowerA*.45f;look.flowerB=look.flowerB*.45f;
    look.cloudDensity=.8f;
    fogRate=.006f;
    sea::deep=mix(slate,stock::CYAN,.2f)*.11f;
    sea::shallow=mix(mix(stock::CYAN,slate,.5f),ember,.4f)*.42f;
    sea::milk=mix(mix(stock::CYAN,slate,.4f),paper,.35f)*.4f;
    sea::glow=mix(ember,stock::CYAN,.4f)*.5f;
    sea::trains={{.12f,.993f,12,.15f,1.8f,1.2f,0},{-.5f,.866f,6.3f,.07f,1.5f,1.4f,0},{.7f,.71f,3.3f,.03f,1.3f,1.3f,0}};
    sea::chop=.7f;sea::reach=2.2f;sea::churn=.26f;sea::glitter=11;sea::rough=.085f;sea::seaSky=.8f;sea::sunlit=0;

    Stack a{{-21,0,-6},5.f,16.5f,2.2f,.3f,1.1f,.03f};
    Massif ma=stackRock(a,2,2,.48f);ma.make();
    Stack b{{17,0,-22},5.4f,14,3.9f,.28f,1.15f,-.02f};
    Massif mb=stackRock(b,2.f,2,.46f);mb.make();
    Stack c{{-40,0,-44},4,13,5.3f,.3f,1.2f,0};
    Massif mc=stackRock(c,1.9f,1,.48f);mc.make();
    for(const Stack *s:{&a,&b}){
        Stack k=*s;
        auto in=[k](V p){return stackIn(k,p);};
        V p=onTop(in,k.c.x+k.lean*k.h,k.c.z,k.h+3);
        bentTree(p-Y*.2f,s==&a?4.4f:3.4f,2,-1,.26f);
        for(int i=0;i<500;i++){
            float an=rnd(0,TAU),r=rnd(0,k.r*.7f);
            V q=onTop(in,p.x+r*cosf(an),p.z+r*sinf(an)*.8f,k.h+3);
            if(q.y>k.h-3)garden->tuft(q,rnd(.1f,.3f),6,i%5==0);
        }
    }
    Massif far{dusk::gate,{6,-1.6f,-104},{44,15,-88},2.4f,.46f,stone,tone,1};
    far.moss=.8f;far.vines=0;far.near=20;far.far=300;
    far.make();
    farStack(V{-66,0,-104},9,18,2.2f);
    farStack(V{66,0,-130},8,12,4.1f,1,false);
    farStack(V{-12,0,-140},6,10,6.1f,0,false);
    // Wet sand in front: a film of water that mirrors the sky and the stacks.
    {
        using namespace dusk;
        sea::hush=calm;
        bedLevel=sandBed;
        look.bedTone=mix(mix(stock::YELLOW,stock::BROWN,.45f),stock::DARK_FOREGROUND,.45f)*.5f;
        look.waterBody=look.bedTone*.3f;
        look.murk=1;look.ripple=.25f;look.swell=.3f;look.fresnel=.3f;look.poolGlint=.5f;look.skyMirror=.95f;look.poolWarm=0;look.mirrorGain=1;
        ground([](float x,float z){return std::min(film-.02f,sandBed(x,z))-.5f*sm(strand(x)+.2f,strand(x)-2.5f,z);},-46,46,3,32,.5f,
               [](V m){return look.bedTone*(.8f+.3f*noise(m*2));},SAND);
        // Stones left standing on the sand.
        struct B{float x,z,r;};
        for(B q:{B{13,21,1.5f},B{15.8f,19.6f,1.f},B{11.2f,22.8f,.6f},B{-17,22,1.2f},B{-14.6f,23.4f,.55f},B{2.5f,24.5f,.4f},B{24,17.5f,1.3f}}){
            boulder(V{q.x,q.r*.22f,q.z},{q.r*rnd(1.1f,1.5f),q.r*rnd(.36f,.5f),q.r*rnd(.8f,1.f)},tone(V{q.x,3,q.z})*rnd(.6f,.9f),rnd(-.5f,.5f),9,CLIFF,2);
            if(q.r>.9f)boulder(V{q.x+q.r*.9f,q.r*.1f,q.z+q.r*.4f},{q.r*.5f,q.r*.2f,q.r*.4f},tone(V{q.x,5,q.z})*rnd(.6f,.9f),rnd(-.5f,.5f),8,CLIFF,2);
            ripples.push_back({V{q.x,film,q.z},q.r*1.3f,.5f,0,.35f});
        }
        // Lobes of the last wave sliding back down the sand.
        for(float x=-44;x<44;x+=rnd(1.6f,3.2f)){
            float r=rnd(.7f,1.5f);
            ripples.push_back({V{x,film,strand(x)+r*rnd(.2f,.8f)},r,.25f,rnd(.5f,.95f),0});
        }
        pond(V{0,film,30},70,28,sandy,[](V m){return m.y<70&&m.z<31;});
    }
    sea::fill(seaLevel);
    flight(.34f,.34f,.2f,7,60,100,.55f,::DARKER_BACKGROUND*.4f);
}

static void compose(){
    world();
    switch(scene){
    case 2: needleStack();break;
    case 3: surfBurst();break;
    case 4: tidePool();break;
    case 5: cliffTop();break;
    case 6: lastLight();break;
    default: theArch();break;
    }
}
} // namespace tidewall
static void compose(){tidewall::compose();}
