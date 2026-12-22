// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Oldwood: six views of an ancient forest of giant trees.
namespace oldwood {
using namespace terra;
using wood::Giant;
using wood::Shape;
using wood::Gap;

static V stone,stoneWarm,soilA,soilB;
static V tone(V p){
    float band=noise(V{p.x*.07f,p.y*.5f,p.z*.07f});
    return mix(stone,stoneWarm,sm(.35f,.8f,band));
}
static float land(float x,float z){return wood::land(x,z);}

// The brook runs towards the viewer in level reaches, dropping over a
// weir of slabs from each to the next.
struct Weir{float z,drop;};
struct Brook {
    float top=0,depth=.7f;
    float step=.6f,run=5;   // how abruptly the bed, and how gently the banks, come down at a weir
    std::vector<Weir> weirs;
    float level(float z)const{float y=top;for(const Weir &w:weirs)if(z>w.z)y-=w.drop;return y;}
    float bed(float z)const{float y=top-depth;for(const Weir &w:weirs)y-=w.drop*sm(w.z,w.z+step,z);return y;}
    float bank(float z)const{float y=top;for(const Weir &w:weirs)y-=w.drop*sm(w.z-.4f*run/5,w.z+run,z);return y;}
};
static Brook brook;
static bool dryLand=false;   // a picture without water
static bool wetted(V q){
    return fabsf(brook.level(q.z)-q.y)<.05f&&land(q.x,q.z)<q.y;
}
static bool underWater(V p,float pad=.04f){return !dryLand&&p.y<brook.level(p.z)+pad;}

// Where the great trunks stand: x, radius, z.
static std::vector<V> stems;
static bool clearOf(float x,float z,float pad=1){
    for(V s:stems)if(hypotf(x-s.x,z-s.z)<s.y*pad)return false;
    return true;
}

// The forest floor: a smooth skin of soil, needle litter and moss.
static void floorMesh(float x0,float x1,float z0,float z1,float step){
    int nx=int((x1-x0)/step)+1,nz=int((z1-z0)/step)+1;
    auto P=[&](float x,float z){return V{x,land(x,z),z};};
    auto N=[&](float x,float z){
        float e=step*.5f;
        return norm(V{land(x-e,z)-land(x+e,z),2*e,land(x,z-e)-land(x,z+e)});
    };
    for(int k=0;k<nz;k++)for(int i=0;i<nx;i++){
        float x=x0+i*step,z=z0+k*step;
        V a=P(x,z),b=P(x+step,z),c=P(x+step,z+step),d=P(x,z+step);
        V m=(a+b+c+d)*.25f;
        V col=mix(soilA,soilB,noise(m*.8f)+.3f*signedN(m*2.7f));
        V na=N(x,z),nb=N(x+step,z),nc=N(x+step,z+step),nd=N(x,z+step);
        geology::record(a,b,c,na,nb,nc,col,FLOOR);
        geology::record(c,d,a,nc,nd,na,col,FLOOR);
    }
}

// Everything small that grows on the floor: moss tufts, ferns, sorrel,
// a few flowers; thinning with distance.
// `nearTuft`/`nearFern` keep the lens clear; `fine` scales the moss for a close view.
static void carpet(int count,float x0,float x1,float z0,float z1,float fernShare,float reach=85,float nearTuft=4.5f,float nearFern=7,float fine=1,int flowerEvery=61){
    Isle &g=*garden;
    for(int i=0;i<count;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        V p={x,land(x,z),z};
        float d=len(p-cam.eye);
        if(d>reach||d<nearTuft||underWater(p)||!clearOf(x,z,.55f)){rnd();continue;}
        if(d>40&&i%2){rnd();continue;}
        float patch=noise(V{x*.16f,9,z*.16f}),patch2=noise(V{x*.4f,4,z*.4f});
        float pick=rnd();
        if(pick<fernShare*(.25f+1.5f*patch)){
            if(d<nearFern)continue;
            V c=mix(wood::fernLo,wood::fernHi,rnd(.1f,.9f))*rnd(.8f,1.15f);
            wood::fern(p-Y*.03f,rnd(.7f,1.9f)*(.7f+.6f*patch),c);
        }else if(pick<.2f&&patch2>.66f&&d<45){
            wood::sorrel(p,rnd(.09f,.16f)*(.5f+.5f*fine),mix(::GREEN,::YELLOW,rnd(.02f,.2f))*rnd(.4f,.62f),d<22?9:5);
        }else{
            float h=rnd(.035f,.11f)*(.6f+.9f*patch2)*mix(1.f,fine,sm(14,5,d));
            g.tuft(p,h,d<30?7:d<55?5:3,i%flowerEvery==0&&patch>.45f);
        }
    }
}

// Mossy stones: flat slabs with split beds, scattered or along a line.
static void slab(V p,float r,float flat=.42f,int q=2){
    boulder(p,{r*rnd(1,1.5f),r*flat*rnd(.8f,1.2f),r*rnd(.8f,1.15f)},tone(p)*rnd(.62f,1.15f),rnd(0,TAU),q>=2?8:6,CLIFF,q);
}
static void stonesAlong(int n,float z0,float z1,float spread,float (*course)(float),float big=1){
    for(int i=0;i<n;i++){
        float z=rnd(z0,z1),x=course(z)+rnd(-1,1)*spread;
        V p={x,land(x,z),z};
        if(!clearOf(x,z,.7f))continue;
        float r=(powf(rnd(),2.4f)*1.3f+.12f)*big;
        float d=len(p-cam.eye);
        if(d<6)continue;
        slab(p+Y*r*.12f,r,rnd(.4f,.62f),d<60?2:1);
        if(!dryLand&&p.y<brook.level(z)+.1f&&p.y+r*.5f>brook.level(z))
            ripples.push_back({V{p.x,brook.level(z),p.z},r*1.3f,.35f,0,.3f});
    }
}

// The rock step a fall drops over: bedded slabs under the lip, blocks on
// both flanks, and more slabs along the terrace to either side.
static void weirRock(float z,float cx,float hw,float level,float drop,float wide=14,float size=1){
    for(int k=0;k<4;k++){
        float y=level-.42f-k*drop/4.2f;
        for(int j=0;j<3;j++){
            V p={cx+(j-1)*hw*.72f+rnd(-.3f,.3f),y+rnd(-.08f,.08f),z-.55f-k*.12f+rnd(-.12f,.12f)};
            boulder(p,{hw*rnd(.42f,.6f),drop/7+.12f,rnd(.8f,1.1f)},tone(p)*rnd(.55f,.95f),rnd(-.15f,.15f),8,CLIFF,2);
        }
    }
    for(float side:{-1.f,1.f}){
        for(int k=0;k<7;k++){
            float f=k/6.f;
            V p={cx+side*(hw+.5f+rnd(0,.9f)+f*.5f),level-drop*(1-f)+.1f+rnd(-.1f,.25f),z+rnd(-.7f,.5f)+(1-f)*.6f};
            float r=rnd(.7f,1.25f)*size;
            slab(p,r,rnd(.4f,.55f));
        }
        int n=int(wide*1.6f);
        for(int k=0;k<n;k++){
            float x=cx+side*(hw+1.6f+rnd(0,wide)),zz=z+rnd(-.2f,4.2f);
            float r=rnd(.6f,1.7f)*size;
            V p={x,land(x,zz)+r*rnd(-.05f,.25f),zz};
            if(clearOf(x,zz,.75f))slab(p,r,rnd(.36f,.5f));
        }
    }
}

// Dress a swept limb (a root arch, a fallen log): moss cushions and small
// plants along its back, rootlets, creepers and lichen beneath.
static void garnish(const std::vector<V> &k,const std::vector<float> &rad,float tall,float moss,float ferns,float hang,int q=2){
    int n=int(k.size())-1;
    float length=0;
    for(int i=0;i<n;i++)length+=len(k[i+1]-k[i]);
    Isle &g=*garden;
    int count=int(length*9*moss);
    for(int i=0;i<count;i++){
        float u=rnd(.02f,.98f)*n;
        V c=wood::spline(k,u),t=norm(wood::spline(k,u+.05f)-wood::spline(k,u-.05f));
        float R=wood::spline(rad,u);
        V side=norm(cross(t,Y)+V{.001f,0,0});
        float off=rnd(-.55f,.55f);
        V top=c+Y*(R*tall*sqrtf(1-off*off)*.96f)+side*(R*off);
        if(underWater(top))continue;
        float cr=std::min(R,.8f);
        if(i%7==0)wood::cushion(top-Y*cr*.08f,{cr*rnd(.3f,.6f),cr*rnd(.1f,.2f)+.03f,cr*rnd(.25f,.5f)},mix(wood::mossDeep,wood::mossLit,rnd(.2f,.9f)),q);
        else g.tuft(top-Y*.02f,rnd(.05f,.13f),6,false);
    }
    for(int i=0;i<int(length*ferns);i++){
        float u=rnd(.05f,.95f)*n;
        V c=wood::spline(k,u);
        float R=wood::spline(rad,u);
        V top=c+Y*(R*tall*.9f);
        if(underWater(top))continue;
        wood::fern(top,rnd(.5f,1.1f),mix(wood::fernLo,wood::fernHi,rnd(.2f,.9f)));
    }
    for(int i=0;i<int(length*hang);i++){
        float u=rnd(.08f,.92f)*n;
        V c=wood::spline(k,u);
        float R=wood::spline(rad,u);
        V under=c-Y*(R*tall*.85f)+V{rnd(-.4f,.4f)*R,0,rnd(-.4f,.4f)*R};
        float room=under.y-std::max(land(under.x,under.z),dryLand?-1.e9f:brook.level(under.z));
        if(room<.8f)continue;
        float l=std::min(room*.85f,rnd(.8f,3.2f));
        if(i%3==0)wood::beard(under,l,8,R*.5f);
        else tendril(under,axis(rnd(0,TAU))*.1f-Y*.3f,l,rnd(.015f,.04f),i%3==1?2:1,i%3==2);
    }
}

// A fallen trunk lying over the ground between two points.
static void fallenLog(V a,V b,float r0,float r1,float sag,int q,float fungi=1,bool broken=true){
    std::vector<V> k;std::vector<float> rad;
    const int n=6;
    for(int i=0;i<=n;i++){
        float f=float(i)/n;
        V p=mix(a,b,f);
        p.y+=sag*sinf(PI*f)+.08f*r0*sinf(f*9+a.x);
        k.push_back(p);rad.push_back(mix(r0,r1,f)*(1+.05f*sinf(f*13+a.z)));
    }
    Shape s;
    s.q=q;s.col=mix(wood::barkWarm,wood::barkPale,.3f)*.9f;s.dark=wood::barkDeep;s.salt=a.x*3+b.z;
    s.furrow=.035f;s.lump=.06f;s.burl=.2f;s.cut=broken;s.fine=1.6f;
    wood::sweep(k,rad,s);
    garnish(k,rad,1,1.1f,.35f,0,q);
    V along=norm(b-a),side=norm(cross(along,Y));
    for(int i=0;i<int(len(b-a)*2.2f*fungi);i++){
        float u=rnd(.04f,.96f)*n;
        V c=wood::spline(k,u);
        float R=wood::spline(rad,u);
        float sgn=rnd()<.7f?1:-1;
        if(dot(side*sgn,cam.eye-c)<0)sgn=-sgn;
        float e=rnd(-.5f,.75f);
        V at=c+side*(sgn*R*cosf(e)*.93f)+Y*(R*sinf(e)*.93f);
        int tiers=1+ri(3);
        float size=rnd(.16f,.42f)*sqrtf(R);
        for(int t=0;t<tiers;t++)
            wood::bracket(at+Y*(t*size*.42f)+along*(rnd(-.2f,.2f)*size),side*sgn+along*rnd(-.3f,.3f),size*(1-.18f*t));
    }
}
// Flower spires in a drift, pink and cream.
static void drift(V c,float spread,int n,float size=1){
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU),d=spread*sqrtf(rnd());
        V p={c.x+cosf(a)*d,0,c.z+sinf(a)*d*.6f};
        p.y=land(p.x,p.z)-.02f;
        if(underWater(p,.1f)||!clearOf(p.x,p.z,.7f))continue;
        wood::bells(p,rnd(.7f,1.5f)*size,mix(look.flowerA,look.flowerB,rnd()<.25f?1.f:rnd(0,.3f))*rnd(.85f,1.1f));
    }
}
// Toadstools in a loose troop.
static void troop(V c,float spread,int n,V cap,float size=1){
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU),d=spread*sqrtf(rnd());
        V p={c.x+cosf(a)*d,0,c.z+sinf(a)*d};
        p.y=land(p.x,p.z);
        if(underWater(p,.1f))continue;
        wood::toadstool(p,rnd(.14f,.4f)*size,cap*rnd(.8f,1.2f),len(p-cam.eye)<25?2:1);
    }
}

// A great tree set on the ground, with its roots.
static Giant plant(float x,float z,float r,float H,int q,const std::vector<float> &skip={},float detailTop=26){
    Giant g(V{x,land(x,z)-.12f*r,z},r,H,q);
    g.detailTop=detailTop;g.flare=.5f;
    g.trunk();g.roots(skip);
    stems.push_back({x,r*1.5f,z});
    return g;
}
// Places the sun must reach: no far trunk may lay its shadow there.
static std::vector<Gap> clearings;
static bool shades(float x,float z,float r,float H){
    V flat={-sun.x,0,-sun.z};
    float L=H*len(flat)/sun.y;
    flat=norm(flat);
    for(const Gap &g:clearings){
        V d={g.at.x-x,0,g.at.z-z};
        float t=std::clamp(dot(d,flat),0.f,L);
        if(len(d-flat*t)<g.r*.8f+r)return true;
    }
    return false;
}
// The crowd of trunks behind, thinning into the fog; the corridor of
// the brook is left open.
static void farGiants(int n,float z0,float z1,float gapX,float (*course)(float),float H=75){
    for(int i=0;i<n;i++){
        float z=rnd(z0,z1),x=rnd(-1,1)*(.62f*(cam.eye.z-z)*cam.span/cam.dist+10);
        float r=rnd(1.5f,3.7f);
        if(course&&fabsf(x-course(z))<gapX+.03f*fabsf(z))continue;
        if(!clearOf(x,z,2.2f)||shades(x,z,r,H))continue;
        float d=cam.eye.z-z;
        Giant g(V{x,land(x,z)-.12f*r,z},r,H,d<70?1:0);
        g.flare=.5f;g.detailTop=d<70?24:0;
        g.trunk();
        if(d<60)g.roots();
        stems.push_back({x,r*1.5f,z});
        if(d<150)g.crown(H*rnd(.55f,.65f),1,mix(::GREEN,::CYAN,rnd(.2f,.7f))*.5f);
    }
}
// Young firs and vine maples under the giants.
static void understory(int n,float z0,float z1,float gapX,float (*course)(float),float maples=.4f){
    for(int i=0;i<n;i++){
        float z=rnd(z0,z1),x=rnd(-1,1)*(.58f*(cam.eye.z-z)*cam.span/cam.dist+6);
        if(course&&fabsf(x-course(z))<gapX)continue;
        if(!clearOf(x,z,1.25f))continue;
        V p={x,land(x,z)-.15f,z};
        float d=cam.eye.z-z;
        int q=d<45?2:d<80?1:0;
        if(rnd()<maples){
            grove::crownSet=true;
            grove::crownLo=mix(::GREEN,::CYAN,.3f)*.62f;grove::crownHi=mix(::GREEN,::YELLOW,.4f)*1.05f;
            oak(p,rnd(3.5f,7),q,rnd()<.5f?1:-1);
            grove::crownSet=false;
        }else pine(p,rnd(2.5f,9),d<55?2:1);
    }
}

static void aimSun(V dir){
    sun=norm(dir);
    V q=cam.project(cam.eye+sun*1000);
    if(q.z>0){sunX=q.x/W;sunY=q.y/H;}
    else{sunX=sun.x<0?-.4f:1.4f;sunY=-.4f;}
}
// Fog lying between the trunks in low banks.
static float fogY=-6,fogZ0=-140,fogZ1=-16;
static int fogCount=36;
static void fogBanks(){
    using namespace mist;
    for(int i=0;i<fogCount;i++){
        float z=rnd(fogZ0,fogZ1),x=rnd(-1,1)*(.55f*(cam.eye.z-z)*cam.span/cam.dist+4);
        cluster({x,fogY+rnd(-1.5f,2.5f),z},rnd(7,13),rnd(.1f,.18f));
    }
}

// Roles and the look shared by every picture; each view then sets its
// own camera, sun and air.
static void world(){
    ::BACKGROUND=stock::BACKGROUND;::DARKER_BACKGROUND=stock::DARKER_BACKGROUND;
    ::FOREGROUND=stock::FOREGROUND;::LIGHT_FOREGROUND=stock::LIGHT_FOREGROUND;::MUTED=stock::MUTED;
    ::RED=stock::RED;::YELLOW=stock::YELLOW;::ORANGE=stock::ORANGE;::GREEN=stock::GREEN;
    ::CYAN=stock::CYAN;::BLUE=stock::BLUE;::MAGENTA=stock::MAGENTA;::BROWN=stock::BROWN;
    // The falling water of Sky Isles: cream, teal, and gold where the sun is.
    WLIGHT=stock::FOREGROUND;WDEEP=stock::BLUE;WSUN=stock::YELLOW;
    waterGrain=1.5f;waterSway=.5f;falls_detail::tear=0;
    fallReach=6;fallSpread=.6f;look.wet=1.2f;look.fallAge=2.2f;

    stone=mix(stock::MUTED,stock::BROWN,.3f)*1.05f;
    stoneWarm=mix(stock::MUTED,stock::BROWN,.62f)*1.1f;
    soilA=mix(stock::BROWN,stock::BACKGROUND,.35f)*.62f;
    soilB=mix(stock::BROWN,stock::ORANGE,.25f)*.5f;
    wood::barkWarm=mix(stock::BROWN,stock::ORANGE,.2f)*1.08f;
    wood::barkPale=mix(stock::BROWN,stock::FOREGROUND,.3f)*.9f;
    wood::barkDeep=mix(stock::BROWN,stock::DARKER_BACKGROUND,.6f)*.42f;
    wood::mossDeep=mix(stock::GREEN,stock::CYAN,.3f)*.36f;
    wood::mossLit=mix(stock::GREEN,stock::YELLOW,.25f)*.7f;
    wood::lichenTone=mix(stock::GREEN,stock::FOREGROUND,.5f)*.62f;
    wood::capA=mix(stock::ORANGE,stock::YELLOW,.3f)*.95f;
    wood::capB=mix(stock::BROWN,stock::ORANGE,.45f);
    wood::capPale=stock::FOREGROUND*.9f;
    wood::fernLo=mix(stock::GREEN,stock::CYAN,.45f)*.42f;
    wood::fernHi=mix(stock::GREEN,stock::YELLOW,.2f)*.62f;

    key=mix(stock::YELLOW,stock::FOREGROUND,.35f)*3.3f;
    dome=mix(stock::BLUE,stock::GREEN,.4f)*.46f;
    bounce=mix(stock::GREEN,stock::BROWN,.35f)*.26f;
    zenith=mix(mix(stock::GREEN,stock::YELLOW,.25f),stock::BACKGROUND,.45f)*.5f;
    horizon=mix(mix(stock::YELLOW,stock::GREEN,.3f),stock::FOREGROUND,.4f)*.85f;
    haze=mix(stock::BLUE,stock::GREEN,.3f)*.34f;
    look.hazeSun=mix(mix(stock::YELLOW,stock::GREEN,.25f),stock::FOREGROUND,.4f)*.72f;
    cloudShade=mix(stock::BLUE,stock::GREEN,.4f)*.42f;
    cloudTop=mix(stock::YELLOW,stock::FOREGROUND,.45f)*.8f;
    fogRate=.008f;
    look.cloudFloor=-1000;look.cloudDensity=.2f;look.cloudShadow=1;
    look.glow=mix(stock::YELLOW,stock::FOREGROUND,.4f);look.glowGain=.3f;look.skyWisps=.08f;
    look.moss=1.8f;look.mossTint=mix(stock::GREEN,stock::CYAN,.2f)*.82f;look.barkMoss=1;
    look.mossFade=7;look.floorMoss=.62f;
    look.shaft=.04f;look.shaftNear=1.15f;look.shaftFar=75;look.shaftSoft=5;look.shaftDust=.35f;look.shaftFade=.018f;
    look.lightSpan=170;
    look.flowerA=mix(stock::MAGENTA,stock::FOREGROUND,.35f);look.flowerB=stock::FOREGROUND;
    look.waterBody=mix(stock::BLUE,stock::BACKGROUND,.55f)*.3f;
    look.bedTone=mix(stock::MUTED,stock::BROWN,.45f)*1.5f;
    look.murk=.85f;look.ripple=.8f;look.swell=.6f;look.skyMirror=.9f;look.fresnel=.12f;
    look.sunBed=1;look.pebbles=1;look.shoreLine=.07f;
    look.lowFog=.0022f;look.lowFogY=-6;look.lowFogScale=6;
    look.lowFogCol=mix(mix(stock::GREEN,stock::BLUE,.4f),stock::FOREGROUND,.4f)*.5f;
    look.exposure=1;look.topPeak=.05f;look.topShade=.8f;look.fallBlur=.0014f;look.bloom=.045f;
    look.leafGlow=.2f;
    static Isle meadow(V{0,0,0},10,1,1,2);
    garden=&meadow;
    meadow.turf=mix(stock::GREEN,stock::CYAN,.4f)*.52f;
    meadow.bright=mix(stock::GREEN,stock::YELLOW,.12f)*.7f;
    cloudScene=fogBanks;
    stems.clear();clearings.clear();
}

// Fill the reach of the brook that holds `z` and give it reflections.
static void fillReach(float z,float cx,float rx,float z0,float z1,float tall=18){
    float level=brook.level(z);
    V c={cx,level,.5f*(z0+z1)};
    float rz=.5f*(z1-z0);
    pond(c,rx,rz,wetted,[=](V m){
        return m.y<level+tall&&fabsf(m.x-cx)<rx*1.6f&&m.z<z1+2&&m.z>z0-rz*1.6f;
    });
}

// ---------------------------------------------------------------- 1
namespace rootbridge {
static float course(float z){return .9f*sinf(z*.13f+.4f)+.35f*sinf(z*.37f);}
static float half(float z){return 2.5f+2.8f*expf(-sq((z-7)/8))+.3f*sinf(z*.5f);}
static float terrain(float x,float z){
    float c=course(z),d=fabsf(x-c),hw=half(z);
    float n=1.1f*signedN(V{x*.09f,3,z*.09f})+.4f*signedN(V{x*.27f,5,z*.27f})+.1f*signedN(V{x*.9f,7,z*.9f});
    float bank=brook.bank(z)+.75f+.1f*d+1.8f*sm(7,24,d)+.8f*n*sm(.5f,6,d-hw);
    float bed=brook.bed(z)+.2f*signedN(V{x*.6f,1,z*.6f})-.7f*expf(-(sq(z+1.5f)+sq(x-c))/9);
    return mix(bed,bank,sm(hw*.7f,hw+1.5f,d));
}
}
static void rootBridge(){
    using namespace rootbridge;
    cam.set(-5,30,24);cam.eye=V{-1.6f,-2.f,20.5f};
    aimSun(V{-.34f,.82f,-.46f});
    brook.top=1.4f;brook.weirs={{-24,1.4f},{-4,4.4f}};
    wood::land=terrain;bedLevel=terrain;
    clearings={{V{1,2,-2},7},{V{-9,-2,9},4.5f},{V{-4,2,-30},3.2f},{V{6,-3,12},3.5f},{V{-17,1,-14},2.6f},{V{7,2,-46},3.4f},{V{-10,2,-52},3},{V{-22,2,-34},2.6f},{V{16,2,-22},2.2f},
               {V{-2,2,-70},4},{V{-28,2,-64},3.6f},{V{20,2,-80},4},{V{-12,2,-96},5},{V{8,2,-115},5},{V{-36,2,-110},5},{V{34,2,-120},5}};
    look.mossLine=-3;look.lowFogY=-4;fogY=-2;look.exposure=1.12f;look.rootMoss=.16f;
    floorMesh(-34,34,-46,24,.22f);
    floorMesh(-150,150,-190,-46,3);
    // The hero: its buttress on the brook side becomes the bridge.
    float hx=9.6f,hz=-7.5f;
    Giant hero(V{hx,terrain(hx,hz)-.5f,hz},4.2f,78,3);
    hero.flare=.5f;hero.detailTop=15;hero.lean=.25f;hero.yaw=.4f;
    hero.fins={{PI*.93f,.5f,.16f,1.3f,0},{PI*.55f,.42f,.1f,1.1f,1},{PI*.2f,.4f,.11f,.9f,2},{-PI*.3f,.45f,.1f,1.f,3},{-PI*.68f,.4f,.12f,.9f,4},{PI*1.24f,.36f,.1f,.9f,5},{PI*.75f,.3f,.09f,.8f,6},{PI*1.5f,.3f,.09f,.8f,7}};
    hero.trunk();hero.roots({PI*.93f,PI*1.22f,PI*.62f},.55f);
    stems.push_back({hx,6.2f,hz});
    Shape arch;
    arch.q=3;arch.col=hero.tone;arch.dark=wood::barkDeep;arch.furrow=.085f;arch.lump=.24f;arch.burl=.4f;arch.fine=.62f;
    {
        std::vector<V> k{{6.4f,3.2f,-6.4f},{4.3f,4.5f,-4.6f},{1.4f,5.1f,-2.6f},{-2.2f,4.1f,-.6f},{-5.2f,1.5f,1.1f},{-7.3f,-1.4f,2.6f},{-9.4f,-4.8f,4.2f}};
        std::vector<float> r{1.45f,1.25f,1.05f,.95f,.9f,.8f,.4f};
        arch.tall0=1.15f;arch.salt=3;
        wood::braid(k,r,4,1.2f,arch);
        garnish(k,r,1.12f,1.3f,.5f,1.6f,2);
    }
    {
        std::vector<V> k{{6.6f,1.2f,-4.2f},{4.6f,2.2f,-2.1f},{1.9f,3.f,.2f},{-1.3f,2.2f,2.2f},{-4.2f,-.4f,3.9f},{-6.4f,-3.f,5.2f},{-7.8f,-5.4f,6.2f}};
        std::vector<float> r{.85f,.72f,.62f,.54f,.48f,.4f,.18f};
        arch.tall0=1.1f;arch.salt=11;
        wood::braid(k,r,3,.9f,arch);
        garnish(k,r,1.1f,1.1f,.3f,1.2f,2);
    }
    {
        // A thin root strays between the two and joins the lower one.
        std::vector<V> k{{4.4f,4.3f,-4.5f},{2.7f,3.5f,-2.5f},{.6f,2.9f,-.6f},{-1.2f,2.2f,1.5f},{-2.7f,1.f,3.f}};
        std::vector<float> r{.3f,.27f,.24f,.2f,.14f};
        arch.tall0=1;arch.salt=23;arch.q=2;
        wood::sweep(k,r,arch);
    }
    plant(-12.5f,-20,3.5f,74,2,{-.1f},18);
    plant(21,-33,3.3f,76,2,{},18);
    plant(-25,-2,3.1f,72,2,{},14);
    farGiants(120,-150,-38,6,course);
    farGiants(60,-230,-150,0,nullptr);
    // The step the fall drops over, and stones down the brook.
    weirRock(-4,course(-4),2.7f,brook.level(-5),4.4f,15);
    weirRock(-24,course(-24),2.6f,brook.level(-25),1.4f,10);
    stonesAlong(150,-44,21,6,course,1);
    stonesAlong(60,-2,19,3.6f,course,.8f);
    fallenLog(V{-15,terrain(-15,13)+.7f,13},V{-6.2f,terrain(-6.2f,8)+.5f,8},.95f,.7f,.1f,3);
    troop(V{-9,0,12.5f},1.6f,9,wood::capA*.9f);
    troop(V{6.5f,0,13},1.3f,6,mix(stock::RED,stock::BROWN,.35f));
    drift(V{-9.5f,0,9},2.6f,12);drift(V{7.6f,0,8},1.8f,7,.9f);drift(V{-14,0,-8},3,9);
    understory(40,-90,-14,5,course,.5f);
    carpet(380000,-34,34,-46,23,.024f);
    {
        // The fall, in the manner of Silverfall, and a small one upstream.
        waterGrain=1.15f;sillStones=.7f;
        V lip={course(-4),brook.level(-5)-.03f,-3.95f};
        V foot=spill(lip,1.42f,4.4f,stone,.42f,4);
        spill(lip+X*2.3f,.55f,4.4f,stone,.36f,4);
        cataract=lip;
        plunge(foot+Z*.1f,1.5f,.7f);
        waterGrain=1.7f;
        V lip2={course(-24),brook.level(-25)-.03f,-23.95f};
        V foot2=spill(lip2,.95f,1.4f,stone,.4f,7);
        vapor(foot2+Y*.3f,2.2f,.7f,.3f,::FOREGROUND*(dome*.9f+key*.2f));
    }
    for(int i=0;i<26;i++)ripples.push_back({V{course(8)+rnd(-5,5),brook.level(0),rnd(0,20)},rnd(.2f,.45f),rnd(.2f,.5f),0,0});
    wood::canopy(-150,110,-260,10,44,58,.86f,clearings,mix(::GREEN,::CYAN,.4f)*.25f);
    wood::openSky(clearings,20);
    fillReach(0,0,16,-4,24,20);
    flight(.36f,.2f,.14f,4,34,60,.5f,::DARKER_BACKGROUND*.8f);
}

// Bare roots laid along a bank where the brook has undercut it.
static void bankRoots(float z0,float z1,float side,int count,float (*course)(float),float (*half)(float),V tone){
    for(int i=0;i<count;i++){
        float za=rnd(z0,z1),lenZ=rnd(3,8),off=rnd(.1f,1.3f),h0=rnd(.05f,1.3f),ph=rnd(0,TAU);
        std::vector<V> k;std::vector<float> r;
        float R=rnd(.09f,.3f);
        const int n=6;
        for(int j=0;j<=n;j++){
            float f=float(j)/n,z=za+lenZ*(f-.5f);
            float x=course(z)+side*(half(z)+off+.35f*sinf(f*7+ph));
            float y=std::max(land(x,z)+R*.2f,brook.level(z)+h0+.35f*sinf(f*5+ph*2));
            if(j==0||j==n)y=land(x+side*.8f,z)-R;
            k.push_back({j==0||j==n?x+side*.8f:x,y,z});
            r.push_back(R*(1-.5f*fabsf(2*f-1)));
        }
        Shape s;
        s.q=len(k[3]-cam.eye)<30?2:1;s.col=tone;s.dark=wood::barkDeep;s.salt=rnd(0,50);s.furrow=.08f;s.lump=.25f;s.burl=.4f;
        wood::sweep(k,r,s);
    }
}
// Fallen leaves afloat: small ovals in the autumn tones of a vine maple.
static void floaters(V c,float rx,float rz,int n){
    for(int i=0;i<n;i++){
        V p={c.x+rnd(-1,1)*rx,c.y+.012f,c.z+rnd(-1,1)*rz};
        if(land(p.x,p.z)>p.y-.05f)continue;
        float s=rnd(.07f,.13f);
        V u=axis(rnd(0,TAU)),v=cross(u,Y);
        V col=mix(mix(stock::YELLOW,stock::ORANGE,rnd()),stock::RED,rnd(0,.35f))*rnd(.7f,1.05f);
        V la=u*s,lb=v*(s*.55f);
        V rim[6]={p-la,p-la*.4f+lb,p+la*.5f+lb*.8f,p+la,p+la*.5f-lb*.8f,p-la*.4f-lb};
        for(int k=0;k<6;k++)tri(p,rim[k],rim[(k+1)%6],col*(k<3?1.f:.85f),LEAF);
        ripples.push_back({p,s*2.2f,.25f,0,0});
    }
}

// What has fallen on the moss: maple leaves in autumn tones, and twigs.
static void litter(int n,float x0,float x1,float z0,float z1,float size=1){
    for(int i=0;i<n;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        V p={x,land(x,z)+.012f*size,z};
        if(underWater(p,.02f)||!clearOf(x,z,.6f))continue;
        V u=axis(rnd(0,TAU)),v=cross(u,Y);
        if(i%6==0){
            float l=rnd(.2f,.7f)*size;
            tube(p-u*l+Y*.01f,p+u*l+Y*(.01f+rnd(0,.06f)*size),.014f*size,.008f*size,5,mix(wood::barkDeep,wood::barkWarm,rnd(.3f,.8f)),WOOD);
            continue;
        }
        float s=rnd(.06f,.11f)*size;
        u=norm(u+Y*rnd(-.25f,.25f));v=norm(v+Y*rnd(-.25f,.25f));
        V col=mix(mix(stock::YELLOW,stock::ORANGE,rnd()),stock::RED,rnd(0,.4f))*rnd(.55f,.95f);
        V la=u*s,lb=v*(s*.6f);
        V rim[6]={p-la,p-la*.4f+lb,p+la*.5f+lb*.8f,p+la,p+la*.5f-lb*.8f,p-la*.4f-lb};
        for(int k=0;k<6;k++)tri(p+Y*(s*.12f),rim[k],rim[(k+1)%6],col*(k<3?1.f:.82f),LEAF);
    }
}
// Cushions of moss heaped over the floor.
static void mounds(int n,float x0,float x1,float z0,float z1,float lo,float hi){
    for(int i=0;i<n;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1);
        V p={x,land(x,z),z};
        if(underWater(p,.03f)||!clearOf(x,z,.6f)||len(p-cam.eye)<1.8f)continue;
        if(noise(V{x*.5f,2,z*.5f})<.42f)continue;
        float r=rnd(lo,hi);
        wood::cushion(p-Y*r*.12f,{r*rnd(.9f,1.4f),r*rnd(.3f,.55f),r*rnd(.8f,1.2f)},mix(wood::mossDeep,wood::mossLit,rnd(.15f,.95f)),len(p-cam.eye)<25?2:1);
    }
}

// ---------------------------------------------------------------- 2
namespace steps {
static float course(float z){return 2.3f*sinf(z*.2f+1.1f)+.4f*sinf(z*.53f);}
static float half(float z){return 3.f+.35f*sinf(z*.6f)+1.5f*expf(-sq((z-8)/7));}
static float terrain(float x,float z){
    float c=course(z),d=fabsf(x-c),hw=half(z);
    float n=.9f*signedN(V{x*.1f,3,z*.1f})+.35f*signedN(V{x*.3f,5,z*.3f})+.1f*signedN(V{x*.9f,7,z*.9f});
    float bank=brook.bank(z)+.7f+.2f*d+1.4f*sm(7,22,d)+.7f*n*sm(.5f,5,d-hw);
    float bed=brook.bed(z)+.16f*signedN(V{x*.7f,1,z*.7f});
    return mix(bed,bank,sm(hw*.75f,hw+1.1f,d));
}
}
static void streamSteps(){
    using namespace steps;
    cam.set(-9,24,19);cam.eye=V{.5f,1.5f,15.5f};
    aimSun(V{.22f,.84f,-.46f});
    brook.top=11;brook.depth=.6f;brook.weirs={{-31,2.f},{-23,2.2f},{-15.5f,2.2f},{-8.5f,2.4f},{-2,2.2f}};
    wood::land=terrain;bedLevel=terrain;
    clearings={{V{-3.1f,1.2f,6.6f},1.9f},{V{-5.6f,1.5f,4.5f},1.6f},{V{.5f,0,7},2.8f},{V{-1.5f,0,1},2.2f},{V{1.5f,2,-4},3.2f},{V{-2,5,-11},3.6f},{V{1,8,-19},4},{V{-1,10,-28},4.5f},
               {V{-12,8,-6},2.4f},{V{8.5f,4,-3},2.6f},{V{-9,8,-16},2.5f},{V{2,11,-44},4},
               {V{-5,11,-60},3.5f},{V{9,11,-72},4},{V{-14,11,-88},4.5f},{V{3,11,-105},5},{V{22,11,-95},4.5f},{V{-26,11,-70},4}};
    look.mossLine=2;look.mossFade=9;look.lowFogY=6;fogY=9;fogZ0=-120;fogZ1=-36;look.exposure=1.06f;
    look.shaft=.04f;look.shaftNear=1.4f;
    floorMesh(-30,30,-50,17,.2f);
    floorMesh(-150,150,-190,-50,3);
    auto tree=[&](float x,float z,float r,int q){
        Giant g(V{x,terrain(x,z)-.2f*r,z},r,76,q);
        g.flare=.5f;g.detailTop=22+terrain(x,z);
        g.trunk();g.roots();
        stems.push_back({x,r*1.5f,z});
        return g;
    };
    Giant a=tree(-9.2f,-5,3.4f,3),b=tree(9.6f,-12,3.8f,3);
    tree(-10.5f,-23,3.1f,2);tree(9.4f,-29,3,2);tree(-16,6,2.8f,2);tree(15,3,2.9f,2);
    farGiants(110,-150,-36,6,course);
    farGiants(50,-230,-150,0,nullptr);
    struct Spill{float dx,scale;int chutes;};
    const std::vector<std::vector<Spill>> plan={{{0,.95f,9}},{{-1.3f,.6f,7},{1.7f,.5f,5}},{{.2f,1.f,9}},{{-1.6f,.5f,5},{1.2f,.66f,7}},{{-1.5f,.62f,7},{1.6f,.6f,7}}};
    for(size_t i=0;i<brook.weirs.size();i++){
        Weir w=brook.weirs[i];
        float cx=course(w.z),level=brook.level(w.z-.5f);
        weirRock(w.z,cx,2.9f,level,w.drop,5,.72f);
        waterGrain=i>=3?1.2f:1.6f;sillStones=.6f;
        for(const Spill &sp:plan[i]){
            V lip={cx+sp.dx,level-.03f,w.z+.05f};
            V foot=spill(lip,sp.scale,w.drop,stone,.38f,sp.chutes);
            if(i==4)plunge(foot+Z*.1f,sp.scale*1.5f,.5f);
            else vapor(foot+Y*.25f,2*sp.scale,.6f,.3f,::FOREGROUND*(dome*.9f+key*.2f));
        }
        if(plan[i].size()>1){
            // A mossy block parts the water.
            V p={cx+.5f*(plan[i][0].dx+plan[i][1].dx),level+.05f,w.z-.3f};
            slab(p,.6f,.6f);slab(p+V{.1f,.3f,-.4f},.4f,.5f);
            wood::fern(p+Y*.45f,.7f,wood::fernHi*.8f);
        }
    }
    // The sunlit bank stays free of stones.
    stems.push_back({-2.4f,2.7f,6.6f});
    stonesAlong(200,-48,15,5.5f,course,.9f);
    stonesAlong(70,-1,14,3.3f,course,.7f);
    stems.pop_back();
    for(float side:{-1.f,1.f}){
        bankRoots(-34,14,side,26,course,half,a.tone);
    }
    understory(36,-90,-20,6,course,.6f);
    carpet(360000,-30,30,-50,16,.016f,85,3.6f,5.5f);
    floaters(V{course(6),brook.level(0),6},4,7,46);
    // A sunlit troop of toadstools and a few bells on the near bank.
    for(V q:{V{-2.75f,.42f,7.1f},V{-2.3f,.3f,7.3f},V{-3.05f,.27f,7.5f},V{-2.5f,.2f,7.7f},V{-3.4f,.36f,6.7f},V{-2.05f,.18f,7.6f},V{-3.7f,.22f,7.2f}})
        wood::toadstool(V{q.x,terrain(q.x,q.z),q.z},q.y,wood::capA*rnd(.85f,1.1f));
    drift(V{-4.1f,0,6.2f},.9f,7,.8f);
    drift(V{7.5f,0,5},2.2f,10);drift(V{-7,0,7},2,7,.9f);drift(V{6,0,-6},2,6);
    for(int i=0;i<22;i++)ripples.push_back({V{course(6)+rnd(-4,4),brook.level(0),rnd(0,14)},rnd(.2f,.45f),rnd(.2f,.5f),0,0});
    wood::canopy(-110,130,-260,16,54,68,.88f,clearings,mix(::GREEN,::CYAN,.4f)*.25f);
    wood::openSky(clearings,26);
    fillReach(0,course(6),13,-2,17,20);
    flight(.62f,.14f,.1f,3,34,60,.5f,::DARKER_BACKGROUND*.8f);
}

// ---------------------------------------------------------------- 3
static float rolling(float x,float z){
    return -2+.9f*signedN(V{x*.07f,3,z*.07f})+.3f*signedN(V{x*.25f,5,z*.25f});
}
// A dead limb high on a trunk, hung with lichen.
static void snag(const Giant &g,float y,float ang,float l,float beardLen){
    V out=axis(ang),from=g.centre(y)+out*(g.body(y)*.7f);
    std::vector<V> k;std::vector<float> r;
    float R=l*rnd(.035f,.05f),bend=rnd(-.3f,.3f);
    for(int i=0;i<=5;i++){
        float f=i/5.f;
        V p=from+out*(g.body(y)*.3f+l*f)+Y*(l*(.22f*f-.3f*f*f)+.1f*l*sinf(f*6+ang))+axis(ang+PI/2)*(l*bend*f*f);
        k.push_back(p);r.push_back(R*(1-.8f*f)+.02f);
    }
    Shape s;
    s.q=2;s.col=g.tone*.8f;s.dark=wood::barkDeep;s.salt=y;s.furrow=.14f;s.lump=.2f;s.burl=.4f;s.mat=ROOT;
    wood::sweep(k,r,s);
    for(int i=1;i<=5;i++)if(beardLen>0){
        wood::beard(k[i]-Y*r[i],beardLen*rnd(.5f,1.2f),26,.3f);
        wood::beard(mix(k[i-1],k[i],.5f)-Y*r[i],beardLen*rnd(.3f,.8f),18,.25f);
    }
}
static void cathedral(){
    cam.set(-56,60,30);cam.eye=V{0,1.2f,6};
    aimSun(V{-.2f,.86f,-.47f});
    dryLand=true;wood::land=rolling;bedLevel=nullptr;
    look.mossLine=-2;look.mossFade=22;look.lightSpan=150;
    look.lowFog=.0012f;look.lowFogY=-2;look.lowFogScale=30;fogRate=.004f;fogCount=0;
    look.shaft=.04f;look.shaftNear=.3f;look.shaftFar=95;look.shaftSoft=3;look.shaftDust=.5f;look.shaftFade=.008f;
    zenith=mix(stock::BLUE,stock::FOREGROUND,.15f)*.5f;
    horizon=mix(stock::BLUE,stock::FOREGROUND,.25f)*.55f;
    dome=mix(stock::BLUE,stock::FOREGROUND,.15f)*.6f;bounce=mix(stock::ORANGE,stock::BROWN,.45f)*.5f;
    look.glow=mix(stock::YELLOW,stock::FOREGROUND,.3f);look.glowGain=.36f;look.sunDisk=.4f;look.skyWisps=.15f;
    look.hazeSun=mix(stock::YELLOW,stock::FOREGROUND,.35f)*.36f;look.exposure=.9f;look.topShade=.6f;look.topPeak=.08f;
    key=mix(stock::YELLOW,stock::ORANGE,.25f)*3.6f;
    haze=mix(stock::BLUE,stock::GREEN,.4f)*.3f;
    look.leafGlow=.55f;look.vignette=1;look.fineNeedles=true;
    struct T{float x,z,r;int q;};
    V leaf=mix(stock::GREEN,stock::CYAN,.35f)*.62f;
    std::vector<Giant> near;
    for(T t:{T{-8.5f,-4,3.5f,3},T{8,-9,3.9f,3},T{-2.5f,-21,3.2f,3},T{15,-25,3,2},T{-17,-17,3.3f,2},T{4,-38,3.4f,2},
             T{-12,-38,3,2},T{21,-6,3.2f,2},T{-23,0,3.1f,2},T{26,-40,3.2f,1},T{-28,-36,3,1},T{-6,-55,3.4f,1},T{14,-58,3,1}}){
        Giant g(V{t.x,rolling(t.x,t.z)-.5f,t.z},t.r,rnd(74,88),t.q);
        g.flare=.5f;g.detailTop=g.H;g.lean*=.6f;
        g.trunk();
        g.crown(g.H*rnd(.52f,.6f),t.q>=2?2:1,leaf*rnd(.8f,1.2f));
        stems.push_back({t.x,t.r*1.5f,t.z});
        near.push_back(g);
    }
    for(int i=0;i<70;i++){
        float a=rnd(0,TAU),d=rnd(48,130);
        float x=cosf(a)*d,z=-18+sinf(a)*d;
        if(!clearOf(x,z,2.5f)||z>24)continue;
        Giant g(V{x,rolling(x,z)-.5f,z},rnd(2,3.6f),rnd(70,90),d<80?1:0);
        g.flare=.5f;g.detailTop=g.H;
        g.trunk();
        g.crown(g.H*rnd(.5f,.6f),1,leaf*rnd(.7f,1.2f));
        stems.push_back({x,g.r*1.5f,z});
    }
    // Dead limbs with their beards of lichen, lowest first.
    snag(near[0],13,.2f,6,3.2f);snag(near[0],22,-.9f,5,2.4f);snag(near[0],30,1.2f,4,2);
    snag(near[1],16,PI+.5f,7,3.6f);snag(near[1],25,PI-.6f,5,2.6f);snag(near[1],36,2.2f,4,2);
    snag(near[2],19,1.3f,5,2.6f);snag(near[2],27,2.4f,4.5f,2.2f);snag(near[3],22,PI,5,2.4f);snag(near[4],24,0,5,2.4f);
    snag(near[5],26,1.9f,5,2.2f);snag(near[6],28,.9f,5,2.2f);
    // Vine maples reach into the bottom of the view.
    grove::crownSet=true;
    grove::crownLo=mix(::GREEN,::CYAN,.3f)*.7f;grove::crownHi=mix(::GREEN,::YELLOW,.4f)*1.15f;
    for(V p:{V{-15,0,-30},V{17,0,-40},V{1,0,-48},V{-26,0,-24},V{27,0,-22}})oak(V{p.x,rolling(p.x,p.z),p.z},rnd(9,13),2,p.x<0?1:-1);
    grove::crownSet=false;
    clearings={{V{1,30,-18},7},{V{-10,30,-30},4},{V{12,30,-36},4.5f},{V{-3,30,-46},5},{V{-20,30,-10},3.5f},{V{20,30,-16},3.5f}};
    wood::openSky(clearings,34);
    flight(.4f,.3f,.1f,3,46,60,.3f,::DARKER_BACKGROUND*.7f);
}

// ---------------------------------------------------------------- 4
namespace nook {
static float course(float z){return .6f+1.1f*sinf(z*.42f+.5f);}
static float half(float z){return .55f+.12f*sinf(z*1.3f)+1.25f*expf(-sq((z-5.8f)/2.1f));}
static float terrain(float x,float z){
    float c=course(z),d=fabsf(x-c),hw=half(z);
    float n=.5f*signedN(V{x*.14f,3,z*.14f})+.2f*signedN(V{x*.45f,5,z*.45f})+.05f*signedN(V{x*1.6f,7,z*1.6f});
    float bank=brook.bank(z)+.3f+.05f*d+n*sm(.2f,3,d-hw)+.9f*sm(8,25,d);
    float bed=brook.bed(z)+.04f*signedN(V{x*2,1,z*2});
    return mix(bed,bank,sm(hw*.6f,hw+.6f,d));
}
}
static void fernFloor(){
    using namespace nook;
    cam.set(6,10,10);cam.eye=V{.3f,1.3f,10.4f};
    aimSun(V{.72f,.46f,-.52f});
    brook.top=.1f;brook.depth=.2f;brook.weirs={{-2.5f,.3f},{2.6f,.5f}};brook.step=.1f;brook.run=1.6f;
    wood::land=terrain;bedLevel=terrain;
    look.mossLine=0;look.mossFade=5;look.lowFogY=0;look.lowFogScale=5;look.lowFog=.0018f;fogRate=.006f;
    fogCount=0;look.rootMoss=.75f;look.lightSpan=52;
    look.shaft=.05f;look.shaftNear=.6f;look.shaftFar=80;look.shaftSoft=3;look.leafGlow=.5f;look.floorMoss=.75f;
    look.murk=1.6f;look.swell=.25f;look.ripple=.5f;look.pebbleScale=2.6f;look.exposure=.9f;look.shoreLine=.1f;
    key=key*.74f;falls_detail::dropScale=.4f;sillStones=0;lipSheet=false;
    fallReach=1.2f;fallSpread=.18f;
    floorMesh(-13,13,-22,10.4f,.07f);
    floorMesh(-60,60,-110,-22,1.2f);
    // The fallen log across the middle distance, the rill passing under it.
    V la={-3.4f,terrain(-3.4f,2.4f)+.95f,2.4f},lb={7,terrain(7,-10)+.8f,-10};
    {
        std::vector<V> k;std::vector<float> rad;
        const int n=6;
        for(int i=0;i<=n;i++){
            float f=float(i)/n;
            V p=mix(la,lb,f);
            p.y+=.07f*sinf(f*9);
            k.push_back(p);rad.push_back(mix(1.15f,.85f,f)*(1+.04f*sinf(f*13)));
        }
        Shape s;
        s.q=3;s.detail=2.2f;s.col=mix(wood::barkWarm,wood::barkPale,.3f)*.9f;s.dark=wood::barkDeep;s.salt=5;
        s.furrow=.014f;s.lump=.08f;s.burl=.2f;s.cut=true;s.fine=1.3f;
        wood::sweep(k,rad,s);
        Isle &g=*garden;
        for(int i=0;i<2600;i++){
            float u=rnd(.02f,.98f)*n,off=rnd(-.8f,.45f);
            V c=wood::spline(k,u);
            float R=wood::spline(rad,u);
            V across=norm(cross(lb-la,Y));
            if(across.z<0)across=-across;
            V top=c+Y*(R*sqrtf(1-off*off)*.97f)+across*(R*off);
            if(i%9==0)wood::cushion(top-Y*R*.06f,{R*rnd(.2f,.45f),R*rnd(.07f,.14f)+.02f,R*rnd(.18f,.36f)},mix(wood::mossDeep,wood::mossLit,rnd(.2f,.9f)),2);
            else g.tuft(top-Y*.01f,rnd(.02f,.055f),6,false);
        }
        for(int i=0;i<9;i++){
            float u=rnd(.06f,.94f)*n;
            V c=wood::spline(k,u);
            wood::fernFine(c+Y*wood::spline(rad,u)*.9f,rnd(.5f,.95f),mix(wood::fernLo,wood::fernHi,rnd(.3f,.9f)),2);
        }
        // Shelves of fungus on the side that faces us, and a few on top.
        for(int i=0;i<22;i++){
            float u=(i+rnd(.1f,.9f))/22*n;
            V c=wood::spline(k,u);
            float R=wood::spline(rad,u),e=rnd(-.3f,.75f);
            V across=norm(cross(lb-la,Y));
            if(across.z<0)across=-across;
            V at=c+across*(R*cosf(e)*.94f)+Y*(R*sinf(e)*.94f);
            if(fabsf(at.x-course(at.z))<1.1f&&e<0)continue;
            int tiers=1+ri(3);
            float size=rnd(.2f,.46f);
            for(int t=0;t<tiers;t++)wood::bracket(at+Y*(t*size*.45f)+X*(rnd(-.25f,.25f)*size),across+X*rnd(-.3f,.3f),size*(1-.2f*t));
        }
    }
    Giant big(V{9.5f,terrain(9.5f,-11)-.4f,-11},3.4f,76,3);
    big.flare=.5f;big.detailTop=14;big.trunk();big.roots();stems.push_back({9.5f,5,-11});
    Giant left(V{-12,terrain(-12,-15)-.4f,-15},3,76,2);
    left.flare=.5f;left.detailTop=14;left.trunk();left.roots();stems.push_back({-12,4.5f,-15});
    farGiants(160,-150,-24,3,nullptr);
    // The rill: two small spills between stones.
    waterGrain=.8f;waterSway=.2f;falls_detail::fray=.2f;
    for(size_t i=0;i<brook.weirs.size();i++){
        Weir w=brook.weirs[i];
        float cx=course(w.z),level=brook.level(w.z-.3f);
        for(int k=0;k<14;k++){
            float sd=k%2?1:-1,r=rnd(.12f,.3f);
            V p={cx+sd*(half(w.z)+.34f+rnd(.0f,.5f)),level-rnd(0,w.drop)+.05f,w.z+rnd(-.35f,.12f)};
            wood::cobble(p,{r*rnd(1,1.5f),r*rnd(.5f,.8f),r},tone(p)*rnd(.75f,1.25f));
        }
        for(int k=0;k<3;k++){
            V p={cx+(k-1)*.34f,level-.2f-k*.03f,w.z-.42f};
            boulder(p,{.36f,.12f,.3f},tone(p)*rnd(.55f,.9f),rnd(-.2f,.2f),8,CLIFF,2);
        }
        V lip={cx,level-.012f,w.z+.02f};
        V foot=spill(lip,i==1?.3f:.22f,w.drop,stone,.3f,9);
        for(float x:{-.3f,-.08f,.13f,.33f}){
            falls_detail::fountain(foot+V{x,.01f,.03f},1.35f,.11f,70);
            ripples.push_back({foot+V{x,0,.05f+.04f*sinf(x*20)},.085f+.02f*sinf(x*31),.6f,.8f,0});
        }
        ripples.push_back({foot+Z*.5f,.5f,.5f,0,0});
    }
    for(int i=0;i<260;i++){
        float z=rnd(-20,9),x=course(z)+rnd(-1,1)*rnd(.4f,2.2f);
        V p={x,terrain(x,z),z};
        float r=powf(rnd(),2.2f)*.32f+.03f;
        if(len(p-cam.eye)<1.6f)continue;
        bool inFall=false;
        for(const Weir &w:brook.weirs)if(fabsf(z-w.z)<.7f&&fabsf(x-course(z))<1)inFall=true;
        if(inFall)continue;
        wood::cobble(p+Y*r*.2f,{r*rnd(1,1.5f),r*rnd(.5f,.8f),r*rnd(.8f,1.2f)},tone(p)*rnd(.75f,1.3f));
        if(p.y<brook.level(z)+.03f&&p.y+r*.5f>brook.level(z))ripples.push_back({V{p.x,brook.level(z),p.z},r*1.3f,.3f,0,.25f});
    }
    // The ferns the picture is about, placed by hand; the light comes through them.
    struct F{float x,z,s;};
    for(F f:{F{-3.3f,7.7f,1.8f},F{-5.2f,6.f,2.5f},F{-2.2f,5.8f,1.f},F{-7.6f,1.f,2.6f},F{4.6f,4.4f,2.f},F{6.2f,2.f,2.6f},F{3.6f,1.2f,1.2f},
             F{8.2f,-1.6f,2.4f},F{-5.4f,8.2f,1.1f},F{5.4f,7.6f,1.1f},F{-8.5f,-5,2.8f},F{-4,-6.5f,2.4f},F{-1,-9,2.6f},F{10,-6,2.6f}}){
        V p={f.x,terrain(f.x,f.z)-.04f,f.z};
        wood::fernFine(p,f.s,mix(wood::fernLo,wood::fernHi,rnd(.45f,.95f)),2);
    }
    for(V t:{V{-1.95f,.3f,5.5f},V{-1.6f,.24f,5.75f},V{-1.42f,.31f,5.2f},V{-1.1f,.17f,5.5f},V{-2.25f,.16f,5.9f},V{-1.75f,.13f,6.05f},V{-.95f,.12f,5.85f}})
        wood::toadstool(V{t.x,terrain(t.x,t.z),t.z},t.y,wood::capA*rnd(.85f,1.1f));
    troop(V{3.2f,0,-.8f},.7f,8,mix(stock::RED,stock::ORANGE,.35f)*.9f,.85f);
    troop(V{-5.6f,0,.2f},.7f,6,wood::capB*1.1f,.8f);
    troop(V{2.3f,0,6.6f},.3f,4,mix(stock::RED,stock::BROWN,.2f),.5f);
    understory(26,-80,-16,2,nullptr,.6f);
    mounds(2600,-12,12,-14,10,.12f,.42f);
    litter(900,-10,10,-8,10,.8f);
    carpet(620000,-13,13,-22,10,.0015f,60,1.5f,9,.3f,37);
    carpet(90000,-45,45,-70,-22,.03f,85);
    clearings={{V{-4.6f,1,6},1.8f},{V{4.8f,0,3},1.6f},{V{-2.2f,1,1.6f},1.7f},{V{1.3f,0,4.6f},1.1f},{V{5,1,-4},1.6f},{V{-9,0,-12},3},{V{6,0,-20},4},{V{-4,0,-34},5},{V{12,0,-40},5},{V{-2.5f,0,7},1}};
    wood::canopy(-110,60,-220,0,46,60,.86f,clearings,mix(::GREEN,::CYAN,.4f)*.25f);
    wood::openSky(clearings,20);
    fillReach(5,course(5.5f),5,2.6f,10.6f,6);
    fillReach(0,course(0),3,-2.5f,2.6f,5);
}

// ---------------------------------------------------------------- 5
namespace glade {
static float terrain(float x,float z){
    float n=1.2f*signedN(V{x*.05f,3,z*.05f})+.5f*signedN(V{x*.15f,5,z*.15f})+.12f*signedN(V{x*.6f,7,z*.6f});
    float h=std::max(.1f,.9f+n)+2.4f*sm(30,75,hypotf(x,z+14));
    float d=hypotf((x+2)/14,(z-15)/8)+.13f*signedN(V{x*.25f,1,z*.25f});
    return mix(-1.7f,h,sm(.7f,1.3f,d));
}
// A limb or body drawn through round sections: x, y along and up, z the radius.
static void loft(V o,V f,V sd,float s,const std::vector<V> &k,float flat,V col){
    const int nu=28,per=9;
    std::vector<V> c;std::vector<float> r;
    for(V q:k){c.push_back(o+(f*q.x+Y*q.y)*s);r.push_back(q.z*s);}
    int n=int(k.size())-1,nv=n*per;
    std::vector<V> pos(size_t(nu)*(nv+1)),tone(pos.size()),ctr(nv+1);
    for(int j=0;j<=nv;j++){
        float u=float(j)/per;
        V m=wood::spline(c,u),t=norm(wood::spline(c,u+.05f)-wood::spline(c,u-.05f)),up=norm(cross(sd,t));
        float R=std::max(.004f*s,wood::spline(r,u));
        if(j==0||j==nv)R*=.35f;
        ctr[j]=m;
        for(int i=0;i<nu;i++){
            float a=TAU*i/nu;
            V d=up*cosf(a)+sd*(sinf(a)*flat);
            pos[size_t(j)*nu+i]=m+d*R;
            tone[size_t(j)*nu+i]=col*(.85f+.3f*sat(.5f+.5f*d.y));
        }
    }
    wood::skin(pos,ctr,tone,nu,nv,CAP);
}
// A stag, far off and still: a quiet shape in profile, head up.
static void deer(V at,float s,float face,V col){
    V f=axis(face),sd=axis(face+PI/2);
    auto P=[&](float x,float y,float z){return at+(f*x+Y*y+sd*z)*s;};
    loft(at,f,sd,s,{{-.5f,.9f,.05f},{-.47f,.94f,.13f},{-.36f,.965f,.185f},{-.18f,.97f,.185f},{.02f,.95f,.185f},{.2f,.93f,.21f},
                    {.34f,.98f,.2f},{.43f,1.1f,.145f},{.5f,1.25f,.105f},{.55f,1.4f,.083f},{.585f,1.51f,.078f},{.65f,1.575f,.076f},
                    {.74f,1.56f,.058f},{.84f,1.52f,.038f},{.9f,1.495f,.028f}},.74f,col);
    for(float e:{-1.f,1.f}){
        float z=.085f*e,g=.035f*e;
        loft(at+sd*(z*s),f,sd,s,{{.27f+g,.92f,.1f},{.26f+g,.76f,.075f},{.245f+g,.62f,.046f},{.26f+g,.42f,.032f},{.265f+g,.36f,.03f},{.25f+g,.2f,.02f},{.25f+g,.09f,.022f},{.275f+g,.0f,.026f}},.8f,col*.92f);
        loft(at+sd*(z*s),f,sd,s,{{-.36f-g,.95f,.15f},{-.33f-g,.79f,.12f},{-.3f-g,.64f,.07f},{-.37f-g,.5f,.042f},{-.435f-g,.41f,.034f},{-.42f-g,.24f,.021f},{-.405f-g,.09f,.022f},{-.38f-g,.0f,.026f}},.8f,col*.92f);
        // Ear, held out and back.
        V r=P(.6f,1.6f,.05f*e),tip=P(.5f,1.71f,.17f*e);
        tri(r,P(.515f,1.63f,.1f*e),tip,col*1.1f,STONE);tri(r,tip,P(.585f,1.69f,.1f*e),col*.9f,STONE);
        // Antlers: one curved beam each, tines rising from its front.
        const V b[7]={{.63f,1.64f,.035f},{.57f,1.75f,.08f},{.5f,1.87f,.13f},{.49f,1.98f,.165f},{.54f,2.08f,.175f},{.61f,2.15f,.165f},{.68f,2.19f,.145f}};
        for(int i=0;i<6;i++)tube(P(b[i].x,b[i].y,b[i].z*e),P(b[i+1].x,b[i+1].y,b[i+1].z*e),s*(.02f-.0028f*i),s*(.0172f-.0028f*i),8,col*.85f,STONE);
        struct Tine{int i;float x,y;};
        for(Tine t:{Tine{0,.13f,.07f},Tine{2,.13f,.12f},Tine{3,.11f,.15f},Tine{4,.02f,.13f}}){
            V m=b[t.i];
            V a=P(m.x,m.y,m.z*e),q=P(m.x+t.x*.65f,m.y+t.y*.35f,m.z*e),z1=P(m.x+t.x,m.y+t.y,m.z*e*.95f);
            tube(a,q,s*.013f,s*.01f,6,col*.85f,STONE);tube(q,z1,s*.01f,s*.003f,6,col*.85f,STONE);
        }
    }
    // The short tail.
    loft(at,f,sd,s,{{-.49f,1.0f,.03f},{-.545f,.95f,.036f},{-.565f,.86f,.016f}},.7f,col*1.3f);
}
}
static void fogGlade(){
    using namespace glade;
    cam.set(5,46,36);cam.eye=V{2,5.5f,37};
    aimSun(V{-.3f,.4f,-.87f});
    brook.top=-.4f;brook.weirs.clear();
    wood::land=terrain;bedLevel=terrain;
    look.mossLine=1;look.mossFade=7;look.lowFogY=1;look.lowFogScale=5;look.lowFog=.0012f;fogRate=.0035f;
    fogCount=0;
    look.shaft=.09f;look.shaftNear=.2f;look.shaftFar=95;look.shaftSoft=1.6f;
    haze=mix(mix(stock::GREEN,stock::YELLOW,.3f),stock::BLUE,.3f)*.36f;
    look.lowFogCol=mix(mix(stock::YELLOW,stock::GREEN,.4f),stock::FOREGROUND,.3f)*.55f;look.shaftDust=.4f;look.shaftFade=.012f;look.shaftLow=.5f;
    look.glowGain=.6f;look.sunDisk=.5f;look.leafGlow=.5f;look.floorMoss=.8f;
    look.hazeSun=mix(mix(stock::YELLOW,stock::ORANGE,.2f),stock::FOREGROUND,.35f)*1.1f;
    look.exposure=.95f;look.swell=2.4f;look.ripple=1;look.murk=1.3f;look.fresnel=.3f;look.mistMirror=.85f;look.skyMirror=1;
    look.flowerA=mix(stock::MAGENTA,stock::FOREGROUND,.25f);look.flowerB=mix(stock::YELLOW,stock::FOREGROUND,.5f);
    floorMesh(-48,48,-70,36,.3f);
    floorMesh(-170,170,-220,-70,3.5f);
    // The ring of giants round the clearing; two stand close as a frame.
    for(V t:{V{-21,3.4f,19},V{24,3.6f,15}}){
        Giant g(V{t.x,terrain(t.x,t.z)-.4f,t.z},t.y,76,3);
        g.flare=.5f;g.detailTop=20;g.trunk();g.roots();stems.push_back({t.x,t.y*1.5f,t.z});
    }
    int placed=0;
    for(int i=0;i<400&&placed<120;i++){
        float a=rnd(0,TAU),d=rnd(27,140);
        float x=cosf(a)*d*1.15f,z=-14+sinf(a)*d;
        if(z>6||!clearOf(x,z,2.4f))continue;
        float r=rnd(1.8f,3.8f),dz=cam.eye.z-z;
        Giant g(V{x,terrain(x,z)-.12f*r,z},r,rnd(70,84),dz<75?2:dz<110?1:0);
        g.flare=.5f;g.detailTop=dz<75?22:0;
        g.trunk();
        if(dz<85)g.roots();
        if(dz>70&&dz<150)g.crown(g.H*rnd(.5f,.6f),1,mix(::GREEN,::CYAN,rnd(.2f,.7f))*.5f);
        stems.push_back({x,r*1.5f,z});
        placed++;
    }
    fallenLog(V{-26,terrain(-26,-2)+.8f,-2},V{-12,terrain(-12,4)+.7f,4},1.2f,.9f,.1f,2,.8f);
    for(int i=0;i<60;i++){
        float x=rnd(-30,30),z=rnd(-40,26);
        if(!clearOf(x,z,1)||terrain(x,z)<0)continue;
        V p={x,terrain(x,z),z};
        float r=powf(rnd(),2)*1.5f+.25f;
        slab(p+Y*r*.1f,r,rnd(.45f,.65f));
    }
    stonesAlong(40,6,22,13,[](float){return -3.f;},.7f);
    understory(40,-90,-12,0,nullptr,.5f);
    carpet(520000,-48,48,-70,33,.012f,95,4,9,1,23);
    troop(V{8,0,22},1.4f,7,wood::capA);
    drift(V{-9,0,1},5,26);drift(V{12,0,-2},4.5f,20);drift(V{3,0,-9},5,18);drift(V{-20,0,10},3,10);drift(V{19,0,8},3,10);
    deer(V{9,terrain(9,-17),-17},1.9f,2.75f,mix(stock::BROWN,stock::DARKER_BACKGROUND,.45f)*.55f);
    for(int i=0;i<30;i++)ripples.push_back({V{-2+rnd(-11,11),brook.top,15+rnd(-6,6)},rnd(.2f,.5f),rnd(.2f,.5f),0,0});
    {
        float level=brook.top;
        pond(V{-2,level,15},19,12,wetted,[=](V m){
            return m.y<level+40&&fabsf(m.x+2)<34&&m.z<29&&(m.z>-10||(m.y>3&&m.z>-90));
        });
    }
    flight(.6f,.3f,.16f,5,50,80,.6f,::DARKER_BACKGROUND*.8f);
}

// ---------------------------------------------------------------- 6
namespace ravine {
static float mid(float z){return 2.5f*sinf(z*.045f+.5f);}
static float course(float z){return mid(z)+1.4f*sinf(z*.13f);}
static float half(float z){return 2.4f+.4f*sinf(z*.4f);}
static float rimY(float x,float z){
    float side=x<mid(z)?8.6f:10.6f;
    return side+1.1f*signedN(V{x*.06f,2,z*.06f})+.3f*signedN(V{x*.2f,4,z*.2f})+.05f*std::max(0.f,fabsf(x-mid(z))-15);
}
static float gapAt(float y,float z,float n){return 5.5f+.42f*(y+16)+n;}
static const float headZ=-66;
static float terrain(float x,float z){
    float m=mid(z),dm=fabsf(x-m);
    float c=course(z),d=fabsf(x-c),hw=half(z);
    float n=.6f*signedN(V{x*.12f,3,z*.12f})+.2f*signedN(V{x*.4f,5,z*.4f});
    float bank=brook.bank(z)+.6f+.22f*d+n*sm(.3f,4,d-hw);
    float bed=brook.bed(z)+.2f*signedN(V{x*.6f,1,z*.6f});
    float floor=mix(bed,bank,sm(hw*.7f,hw+1.4f,d));
    float rim=rimY(x,z);
    float edge=gapAt(rim,z,0);
    return mix(floor,rim,sm(edge-2.5f,edge-1,dm));
}
static float rock(V p){
    float n=1.5f*signedN(p*.07f)+.7f*signedN(p*.19f+one*3);
    float m=mid(p.z);
    float side=fabsf(p.x-m)-gapAt(p.y,p.z,n);
    // The headwall: the upper valley ends in a step the brook falls over.
    float head=(headZ+1.5f*n-.12f*(p.y+14))-p.z;
    float notch=std::min(2.6f-fabsf(p.x-course(headZ)),p.y-(brook.top-1.2f));
    if(p.y<brook.top+1.5f)side=std::max(side,std::min(head,-notch));
    return std::min(side,rimY(p.x,p.z)-p.y);
}
}
static void fallenGiant(){
    using namespace ravine;
    cam.set(13,42,40);cam.eye=V{-4,16,46};
    aimSun(V{.1f,.15f,-.98f});
    sunX=.56f;sunY=.2f;
    brook.top=-1;brook.depth=.7f;brook.weirs={{headZ,13.f},{-22,1.3f},{6,1.1f}};
    wood::land=terrain;bedLevel=terrain;
    // Dusk: the last warm light down the ravine, blue shade everywhere else.
    key=mix(stock::ORANGE,stock::RED,.25f)*2.3f;
    dome=mix(stock::BLUE,stock::FOREGROUND,.2f)*.5f;look.floorMoss=.3f;
    bounce=mix(stock::BLUE,stock::MAGENTA,.3f)*.14f;
    zenith=mix(stock::BACKGROUND,stock::BLUE,.25f)*.42f;
    horizon=mix(stock::ORANGE,stock::MAGENTA,.4f)*.62f;
    haze=mix(mix(stock::BLUE,stock::MAGENTA,.25f),stock::BACKGROUND,.4f)*.3f;
    look.hazeSun=mix(stock::ORANGE,stock::MAGENTA,.35f)*.42f;look.hazeTight=4;
    look.glow=mix(stock::ORANGE,stock::YELLOW,.35f);look.glowGain=.4f;look.sunDisk=.2f;look.skyWisps=.3f;
    cloudShade=mix(stock::BLUE,stock::MAGENTA,.3f)*.2f;cloudTop=mix(stock::ORANGE,stock::MAGENTA,.3f)*.5f;
    look.lowFog=.0024f;look.lowFogY=-14;look.lowFogScale=7;look.lowFogCol=mix(stock::BLUE,stock::MAGENTA,.25f)*.3f;
    fogRate=.0045f;fogCount=0;
    look.shaft=.0055f;look.shaftNear=.75f;look.fallAge=1;look.shaftFar=110;look.shaftSoft=4;
    look.mossLine=9;look.mossFade=9;look.moss=1.6f;look.exposure=1.38f;look.rootMoss=.12f;look.topShade=.72f;look.vignette=1;
    look.skyMirror=1.1f;look.fresnel=.3f;look.pebbles=.5f;look.leafGlow=.35f;look.mistMirror=.6f;look.topShade=.55f;
    waterGrain=1.8f;waterSway=1;fallReach=16;fallSpread=1;
    floorMesh(-60,60,-64,40,.5f);
    floorMesh(-150,150,-200,-64,3);
    for(float side:{-1.f,1.f}){
        Massif wall{rock,{side<0?-46.f:2.f,-17,-100},{side<0?-2.f:46.f,13.5f,40},2.1f,.46f,stone,tone,2};
        wall.moss=.85f;wall.vines=.3f;wall.roots=.4f;wall.rubble=.6f;wall.flowers=.1f;wall.near=62;wall.far=105;
        wall.ferns=.16f;wall.fernTone=wood::fernLo*1.2f;wall.capFloor=1.e9f;
        wall.make();
    }
    {
        Massif head{rock,{-10,-17,-100},{10,3,headZ+6},2.1f,.46f,stone,tone,1};
        head.moss=.8f;head.vines=.2f;head.near=40;head.far=140;head.capFloor=1.e9f;
        head.make();
    }
    // The fallen giant, corner to corner, its root plate on the near rim.
    V la={-17,9.9f,14.5f},lb={19,12.1f,-14};
    std::vector<V> k;std::vector<float> rad;
    const int n=7;
    for(int i=0;i<=n;i++){
        float f=float(i)/n;
        V p=mix(la,lb,f);
        p.y+=-.5f*sinf(PI*f)+.12f*sinf(f*8);
        k.push_back(p);rad.push_back(mix(2.1f,1.5f,f)*(1+.04f*sinf(f*12)));
    }
    Shape s;
    s.q=3;s.col=mix(wood::barkWarm,wood::barkPale,.25f);s.dark=wood::barkDeep;s.salt=8;s.furrow=.085f;s.lump=.035f;s.burl=.1f;s.fine=1.21f;
    wood::sweep(k,rad,s);
    garnish(k,rad,1,1.5f,.7f,1.4f,2);
    V along=norm(lb-la);
    for(int i=0;i<11;i++){
        // The torn roots stand in a wheel at the butt end.
        float a=TAU*(i+rnd(-.3f,.3f))/11;
        V sd=norm(cross(along,Y)),up=cross(sd,along);
        V out=sd*cosf(a)+up*sinf(a);
        std::vector<V> rk;std::vector<float> rr;
        float l=rnd(2.6f,4.6f),R=rnd(.45f,.8f);
        V p=la+along*.6f;
        for(int j=0;j<=5;j++){
            float f=j/5.f;
            V q=p+out*(l*f+1.2f)-along*(1.2f*f+.9f*sinf(f*3+a))+cross(out,along)*(.5f*l*f*f*sinf(a*3));
            rk.push_back(q);rr.push_back(R*(1-.85f*f)+.04f);
        }
        Shape rs=s;rs.q=2;rs.salt=a*9;rs.furrow=.08f;rs.lump=.25f;rs.burl=.4f;rs.tall0=1.3f;
        wood::sweep(rk,rr,rs);
        if(sinf(a)<.2f)wood::beard(rk[4],rnd(1,2.2f),8,.2f);
    }
    for(int i=0;i<10;i++){
        // Saplings have taken root in the moss along its back.
        float u=rnd(.12f,.92f)*n;
        V c=wood::spline(k,u);
        float R=wood::spline(rad,u);
        V top=c+Y*(R*.92f)+cross(along,Y)*(R*rnd(-.3f,.3f));
        if(i%4==3){
            grove::crownSet=true;
            grove::crownLo=mix(::GREEN,::CYAN,.3f)*.6f;grove::crownHi=mix(::GREEN,::YELLOW,.4f);
            oak(top-Y*.1f,rnd(2.6f,3.8f),2,i%2?1:-1);
            grove::crownSet=false;
        }else pine(top-Y*.12f,rnd(1.6f,4.6f),2);
    }
    // Trees along both rims; the nearest frame the view.
    struct T{float x,z,r;int q;};
    for(T t:{T{-22,7,3.5f,3},T{25,-2,3.4f,2},T{-25,-14,3.2f,2},T{-23,-36,3,2},T{24,-26,3.2f,2},T{27,-50,3,1},T{-26,-58,3.2f,1},
             T{-34,24,3.3f,2},T{34,12,3,2}}){
        Giant g(V{t.x,terrain(t.x,t.z)-.4f,t.z},t.r,78,t.q);
        g.flare=.5f;g.detailTop=terrain(t.x,t.z)+20;g.trunk();g.roots();
        stems.push_back({t.x,t.r*1.5f,t.z});
    }
    int placed=0;
    for(int i=0;i<500&&placed<110;i++){
        float z=rnd(-220,20),x=rnd(-1,1)*(.6f*(cam.eye.z-z)*cam.span/cam.dist+16);
        bool upper=z<headZ-4;
        if(!upper&&fabsf(x-mid(z))<gapAt(rimY(x,z),z,0)+4)continue;
        if(upper&&fabsf(x-course(z))<7+.07f*(headZ-z))continue;
        if(!clearOf(x,z,2.3f))continue;
        float r=rnd(1.8f,3.6f),dz=cam.eye.z-z;
        Giant g(V{x,terrain(x,z)-.12f*r,z},r,rnd(70,84),dz<80?1:0);
        g.flare=.5f;g.detailTop=dz<80?terrain(x,z)+18:0;
        g.trunk();
        if(dz>60&&dz<160&&fabsf(x-mid(z))>26)g.crown(g.H*rnd(.45f,.6f),1,mix(::GREEN,::CYAN,rnd(.3f,.7f))*.42f);
        stems.push_back({x,r*1.5f,z});
        placed++;
    }
    // The brook far below: a long fall at the head of the ravine, small steps after it.
    {
        V lip={course(headZ),brook.top-.03f,headZ+.7f};
        cascade(lip,1.5f,13,stone,.5f,1);
        plunge(V{lip.x,brook.level(headZ+1),lip.z+2.4f},3,.9f);
    }
    for(size_t i=1;i<brook.weirs.size();i++){
        Weir w=brook.weirs[i];
        float cx=course(w.z),level=brook.level(w.z-.5f);
        weirRock(w.z,cx,2.3f,level,w.drop,2);
        V foot=spill(V{cx,level-.03f,w.z+.05f},.85f,w.drop,stone,.4f,7);
        vapor(foot+Y*.3f,2,.6f,.3f,::FOREGROUND*(dome*.9f+key*.2f));
    }
    stonesAlong(220,-62,30,5,course,1.2f);
    // Broken stone and ferns cover the banks beside the water.
    stonesAlong(520,-62,26,7.5f,course,.75f);
    carpet(90000,-13,13,-62,30,.05f,90,5,7);
    carpet(300000,-60,60,-64,40,.035f,90,5,7);
    for(int i=0;i<3;i++){
        float z0=i==0?headZ:brook.weirs[i].z,z1=i==2?40:brook.weirs[i+1].z;
        fillReach(z0+1,course(.5f*(z0+z1)),9,z0,z1,26);
    }
    flight(.5f,.16f,.2f,5,70,110,.7f,::DARKER_BACKGROUND*.6f);
}

static void compose(){
    world();
    switch(scene){
    case 2: streamSteps();break;
    case 3: cathedral();break;
    case 4: fernFloor();break;
    case 5: fogGlade();break;
    case 6: fallenGiant();break;
    default: rootBridge();break;
    }
}
} // namespace oldwood
static void compose(){oldwood::compose();}
