// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Blossom: six views of flowering stone terraces above a sea of cloud.
namespace blossom {
using namespace terra;

static V stone,stoneWarm,petalA,petalB,leafTone,sprayTone;
// Pigment mixing: pine and gold give the greens this palette has no name for.
static V blend(V a,V b,float t){
    return {powf(a.x,1-t)*powf(b.x,t),powf(a.y,1-t)*powf(b.y,t),powf(a.z,1-t)*powf(b.z,t)};
}
static V tone(V p){
    float band=noise(V{p.x*.04f,p.y*.45f,p.z*.04f});
    return mix(stone,stoneWarm,sm(.4f,.8f,band));
}

// A terrace: a level shelf of rock with a pool let into it. The pool may
// run out through a channel to a lip on the front edge.
struct Step {
    V c;float rx,rz;      // centre at the water level, half extents
    V pc;float prx,prz;   // the pool
    float salt;
    float lipX=1.e9f,lipW=1;   // channel to the front edge, from the pool centre
    float bank=.3f,depth=.9f;
};
static std::vector<Step> steps;
static float wob(float a,float salt){return 1+.07f*sinf(3*a+salt)+.045f*sinf(5*a+2.3f*salt)+.025f*sinf(9*a+salt);}
static float edgeOf(const Step &s,float x,float z){
    float dx=(x-s.c.x)/s.rx,dz=(z-s.c.z)/s.rz;
    return (wob(atan2f(dz,dx),s.salt)-hypotf(dx,dz))*std::min(s.rx,s.rz);
}
// Distance from the water's edge: negative in the pool.
static float shoreOf(const Step &s,float x,float z){
    float dx=(x-s.pc.x)/s.prx,dz=(z-s.pc.z)/s.prz;
    float d=(hypotf(dx,dz)-wob(atan2f(dz,dx),s.salt+4))*std::min(s.prx,s.prz);
    d+=.25f*signedN(V{x*.6f,s.salt,z*.6f});
    if(s.lipX<1.e8f&&z>s.pc.z)d=std::min(d,fabsf(x-s.pc.x-s.lipX)-s.lipW*(.8f+.2f*sinf(z*1.7f+s.salt)));
    return d;
}
static float topOf(const Step &s,float x,float z){
    float d=shoreOf(s,x,z);
    float h=d>0?s.bank*(1-expf(-d*2.2f)):-s.depth*(1-expf(d*1.1f));
    if(d>0)h+=(.12f*signedN(V{x*.35f,s.salt,z*.35f})+.04f*signedN(V{x*1.3f,2,z*1.3f}))*sm(0,.8f,d);
    else h+=.06f*signedN(V{x*.9f,s.salt,z*.9f})*sm(0,-.6f,d);
    return s.c.y+h;
}
static int stepAt(float x,float z){
    int best=-1;
    for(size_t i=0;i<steps.size();i++)
        if(edgeOf(steps[i],x,z)>0&&(best<0||steps[i].c.y>steps[best].c.y))best=int(i);
    return best;
}
static float (*beyond)(float,float)=nullptr;   // ground that is not a terrace
static float land(float x,float z){
    int s=stepAt(x,z);
    float h=s<0?-1.e9f:topOf(steps[s],x,z);
    if(beyond)h=std::max(h,beyond(x,z));
    return h;
}
static bool wetted(V q){
    int s=stepAt(q.x,q.z);
    return s>=0&&fabsf(steps[s].c.y-q.y)<.05f&&topOf(steps[s],q.x,q.z)<q.y&&(!beyond||beyond(q.x,q.z)<q.y);
}
// Behind each fall the cliff is cut back, so the water drops clear.
struct Chase {V lip;float half,foot;};
static std::vector<Chase> chases;
// The stone under the shelves: each stands on a cliff that leans out a
// little as it goes down and steps into ledges.
static float shelfRock(V p){
    float n=.9f*signedN(p*.21f)+.45f*signedN(p*.55f+one*3);
    float d=-1.e9f;
    for(const Step &s:steps){
        float drop=s.c.y-p.y;
        float bench=1.2f*sm(.45f,.75f,noise(V{p.x*.09f,p.y*.33f+s.salt,p.z*.09f}))*sm(1,4,drop);
        float e=edgeOf(s,p.x,p.z)+.11f*drop+n*sm(0,2,drop)+bench;
        float top=s.c.y-.45f-1.4f*sm(.7f,-.3f,shoreOf(s,p.x,p.z))-p.y;
        d=std::max(d,std::min(e,top));
    }
    for(const Chase &c:chases){
        if(p.y>c.lip.y-.25f||p.y<c.foot-3)continue;
        float side=c.half+.5f*n+.06f*(c.lip.y-p.y)-fabsf(p.x-c.lip.x);
        float front=p.z-(c.lip.z-1.2f-.07f*(c.lip.y-p.y)+.4f*n);
        d=std::min(d,-std::min(side,front));
    }
    return d;
}

// Blossom trees: the windswept broadleaf with a crown of pale and deep pink.
static void cherry(V p,float h,int q,float wind,int florets=0,bool coarse=false){
    grove::crownSet=true;
    grove::florets=florets;grove::floretA=petalA;grove::floretB=mix(petalB,::FOREGROUND,.35f)*1.1f;
    float deep=rnd();
    grove::crownLo=mix(petalA,petalB,.3f+.3f*deep)*1.05f;
    grove::crownHi=mix(mix(petalA,petalB,.8f+.2f*deep),::FOREGROUND,.2f)*1.3f;
    grove::bareTwigs=false;grove::floretSize=florets>=20?.034f:.042f;
    if(florets>=20){grove::budCount=9;grove::budScale=.66f;}
    // Trees that stay small in the frame carry fewer, fuller clusters.
    if(coarse){grove::budCount=3;grove::budScale=1.3f;}
    oak(p,h,q,wind);
    grove::crownSet=false;grove::florets=0;grove::bareTwigs=true;grove::budCount=5;grove::budScale=1;
}
// Loose petals: lying flat (lift 0) or turning in the air.
static void petals(V c,float rx,float rz,int n,float lift,float size=1){
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU),r=sqrtf(rnd());
        V p=c+V{cosf(a)*r*rx,rnd(0,lift),sinf(a)*r*rz};
        float s=rnd(.03f,.055f)*size;
        V u=axis(rnd(0,TAU)),v=cross(u,Y);
        if(lift>0){u=norm(u+Y*rnd(-.8f,.8f));v=norm(cross(u,norm(V{rnd(-1,1),rnd(-1,1),rnd(-1,1)})));}
        V col=mix(petalA,petalB,rnd(.35f,1))*rnd(.9f,1.25f);
        if(lift<=0){
            // Lying flat: an oval, broader towards the tip.
            V la=u*s,lb=v*(s*.62f);
            V rim[6]={p-la,p-la*.45f+lb*.8f,p+la*.5f+lb,p+la,p+la*.5f-lb,p-la*.45f-lb*.8f};
            for(int k=0;k<6;k++)tri(p,rim[k],rim[(k+1)%6],col*(k<3?1.f:.92f),LEAF);
            continue;
        }
        // In the air: the same oval folded along its midrib.
        V up=cross(u,v)*(s*.3f),la=u*s,lb=v*(s*.6f);
        for(float side:{-1.f,1.f}){
            V e=lb*side+up;
            tri(p-la,p-la*.4f+e*.85f,p+la*.5f+e,col*(side<0?.88f:1.f),LEAF);
            tri(p-la,p+la*.5f+e,p+la,col*(side<0?.88f:1.f),LEAF);
        }
    }
}
// Petals on still water gather in rafts and leave open lanes between.
static void rafts(const Step &s,int n,float size=1,V clear={},float clearR=0){
    for(int i=0;i<n;i++){
        float x=s.pc.x+rnd(-1.2f,1.2f)*s.prx,z=s.pc.z+rnd(-1.2f,1.5f)*s.prz;
        float d=shoreOf(s,x,z);
        if(d>-.04f||stepAt(x,z)<0)continue;
        // Falling water sweeps the petals away from its foot.
        if(clearR>0&&rnd()<sm(clearR,clearR*.5f,hypotf(x-clear.x,z-clear.z)))continue;
        float raft=noise(V{x*.45f,s.salt,z*.45f})+.5f*noise(V{x*1.3f,3,z*1.3f});
        if(rnd()>sm(.55f,1.05f,raft)+.03f+.5f*sm(-.5f,0,d))continue;
        petals(V{x,s.c.y+.012f,z},.05f,.05f,1,0,size);
    }
}
static void lay(int k,V soilA,V soilB,float step=.3f){
    const Step &s=steps[k];
    Isle &g=*garden;
    float x0=s.c.x-s.rx*1.2f,x1=s.c.x+s.rx*1.2f,z0=s.c.z-s.rz*1.2f,z1=s.c.z+s.rz*1.2f;
    int nx=int((x1-x0)/step)+1,nz=int((z1-z0)/step)+1;
    for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
        float x=x0+i*step,z=z0+j*step;
        if(stepAt(x+step*.5f,z+step*.5f)!=k)continue;
        V a={x,topOf(s,x,z),z},b={x+step,topOf(s,x+step,z),z},c={x+step,topOf(s,x+step,z+step),z+step},d={x,topOf(s,x,z+step),z+step};
        V m=(a+b+c+d)*.25f;
        float sh=shoreOf(s,m.x,m.z);
        float green=sm(.35f,.6f,noise(m*V{.5f,1,.5f}+one*s.salt))*sm(.1f,.5f,sh);
        V col=mix(mix(soilA,soilB,noise(m*1.3f)),g.grassTone(m)*.5f,green);
        quad(a,b,c,d,col,SAND);
    }
}
// Slabs round the rim of a shelf and stones along the water's edge.
static void rim(int k,float size=1,int q=2){
    const Step &s=steps[k];
    int n=int(46*(s.rx+s.rz)/16);
    for(int i=0;i<n;i++){
        float a=TAU*(i+rnd(-.3f,.3f))/n;
        float w=wob(a,s.salt)-.04f;
        V p={s.c.x+cosf(a)*s.rx*w,s.c.y,s.c.z+sinf(a)*s.rz*w};
        if(s.lipX<1.e8f&&sinf(a)>0&&fabsf(p.x-s.pc.x-s.lipX)<s.lipW+.5f)continue;
        if(stepAt(p.x,p.z)!=k||len(p-cam.eye)<5||(p.z>cam.eye.z-5&&fabsf(p.x-cam.eye.x)<14))continue;
        float r=rnd(.5f,1.15f)*size;
        boulder(p+Y*rnd(-.25f,.12f),{r*rnd(1,1.5f),r*rnd(.3f,.5f),r*rnd(.8f,1.2f)},tone(p)*rnd(.7f,1.2f),a+PI/2+rnd(-.3f,.3f),7,CLIFF,q);
    }
    n=int(60*(s.prx+s.prz)/12);
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU),w=wob(a,s.salt+4)*rnd(.93f,1.12f);
        V p={s.pc.x+cosf(a)*s.prx*w,s.c.y,s.pc.z+sinf(a)*s.prz*w};
        if(stepAt(p.x,p.z)!=k||len(p-cam.eye)<5)continue;
        if(s.lipX<1.e8f&&sinf(a)>0&&fabsf(p.x-s.pc.x-s.lipX)<s.lipW+.3f)continue;
        float r=powf(rnd(),2)*.5f*size+.1f;
        p.y=topOf(s,p.x,p.z)+r*.12f;
        boulder(p,{r*rnd(1,1.5f),r*rnd(.4f,.7f),r},tone(p)*rnd(.6f,1.1f),rnd(0,TAU),7,CLIFF,q);
        if(shoreOf(s,p.x,p.z)<0)ripples.push_back({V{p.x,s.c.y,p.z},r*1.3f,.3f,0,.25f});
    }
}
// Grass, ferns and flowers on the banks; quiet rings near the shore.
static void dress(int k,int count,float fernShare=.02f,int flowerEvery=7){
    const Step &s=steps[k];
    Isle &g=*garden;
    for(int i=0;i<count;i++){
        float x=s.c.x+rnd(-1.1f,1.1f)*s.rx,z=s.c.z+rnd(-1.1f,1.1f)*s.rz;
        if(stepAt(x,z)!=k)continue;
        float d=shoreOf(s,x,z);
        if(d<.06f)continue;
        V p={x,topOf(s,x,z),z};
        float lush=sm(.3f,.62f,noise(p*V{.5f,1,.5f}+one*s.salt));
        if(rnd()>.4f+.6f*lush)continue;
        float far=len(p-cam.eye);
        if(rnd()<fernShare)flora::fern(p,rnd(.45f,1.1f),mix(::GREEN,::CYAN,rnd())*rnd(.45f,.6f),far<60?2:1);
        else g.tuft(p,rnd(.08f,.26f)*(1+.6f*sm(.8f,.1f,d))*sm(1,7,far),far<60?7:4,i%flowerEvery==0);
    }
    for(int i=0;i<40;i++){
        float x=s.pc.x+rnd(-1.1f,1.1f)*s.prx,z=s.pc.z+rnd(-1.1f,1.1f)*s.prz;
        float d=shoreOf(s,x,z);
        if(d>-.1f||d<-1.5f||stepAt(x,z)!=k)continue;
        ripples.push_back({V{x,s.c.y,z},rnd(.15f,.35f),rnd(.25f,.6f),0,0});
    }
}
// Fill the pool of a shelf and give it its reflections.
static void fillPool(int k,float reach=2.4f,float back=3.6f,float tall=14){
    const Step s=steps[k];
    V c={s.c.x,s.c.y,s.c.z};
    pond(c,s.rx*1.2f,s.rz*1.2f,wetted,[=](V m){
        return m.y<c.y+tall&&fabsf(m.x-s.pc.x)<s.prx*reach&&m.z<s.pc.z+s.prz*1.3f&&m.z>s.pc.z-s.prz*back;
    });
}
// The water of shelf `k` runs over its lip into the pool `drop` below.
static V lipOf(int k){
    const Step &s=steps[k];
    float x=s.pc.x+s.lipX,z=s.pc.z;
    while(edgeOf(s,x,z+.05f)>.12f)z+=.05f;
    return {x,s.c.y-.03f,z};
}
static V overflow(int k,float drop,float scale,int chutes=7,float throwOut=.4f){
    return spill(lipOf(k),scale,drop,stone,throwOut,chutes);
}

// Roles and the look shared by every picture; each view then sets its
// own camera, sun and air.
static void world(){
    ::BACKGROUND=mix(stock::FOREGROUND,stock::GREEN,.3f)*.6f;
    ::DARKER_BACKGROUND=stock::FOREGROUND*.3f;
    ::FOREGROUND=stock::BACKGROUND;
    ::LIGHT_FOREGROUND=stock::DARK_FOREGROUND;
    ::MUTED=stock::LIGHT_FOREGROUND;
    ::BROWN=mix(stock::BROWN,stock::LIGHT_FOREGROUND,.3f);
    ::GREEN=blend(stock::GREEN,stock::YELLOW,.42f)*1.1f;
    ::CYAN=blend(stock::GREEN,stock::YELLOW,.2f);
    ::BLUE=mix(stock::BLUE,stock::BACKGROUND,.45f);
    ::YELLOW=mix(stock::YELLOW,stock::BACKGROUND,.4f);
    ::ORANGE=mix(stock::ORANGE,stock::BACKGROUND,.25f);
    ::RED=stock::RED;::MAGENTA=stock::MAGENTA;
    WLIGHT=mix(stock::BACKGROUND,stock::YELLOW,.12f)*.93f;
    WDEEP=mix(stock::GREEN,stock::BLUE,.3f)*.6f;
    WSUN=mix(stock::YELLOW,stock::BACKGROUND,.6f)*.45f;
    petalA=mix(stock::RED,stock::CYAN,.45f);
    petalB=mix(stock::CYAN,stock::BACKGROUND,.62f);
    leafTone=blend(stock::GREEN,stock::YELLOW,.34f);
    stone=mix(mix(stock::DARK_FOREGROUND,stock::BLUE,.32f),stock::BROWN,.22f)*.74f;
    stoneWarm=mix(mix(stock::MUTED,stock::BLUE,.12f),stock::BROWN,.3f)*.6f;
    sprayTone=mix(stock::BLUE,::FOREGROUND,.7f)*.8f;

    sun=norm(V{-.62f,.34f,.5f});sunX=.07f;sunY=.4f;
    key=mix(mix(stock::YELLOW,stock::CYAN,.16f),::FOREGROUND,.5f)*3.1f;
    dome=mix(mix(stock::BLUE,stock::MAGENTA,.35f),::FOREGROUND,.45f)*.62f;
    bounce=mix(mix(stock::MAGENTA,stock::GREEN,.4f),::FOREGROUND,.2f)*.3f;
    zenith=mix(mix(stock::BLUE,stock::MAGENTA,.3f),stock::FOREGROUND,.15f)*.56f;
    horizon=mix(mix(stock::YELLOW,stock::CYAN,.38f),::FOREGROUND,.45f)*.95f;
    haze=mix(mix(stock::CYAN,stock::MAGENTA,.45f),::FOREGROUND,.6f)*.6f;
    cloudShade=mix(stock::MAGENTA,stock::BLUE,.5f)*.55f;
    cloudTop=mix(mix(stock::YELLOW,stock::CYAN,.55f),::FOREGROUND,.65f)*.84f;
    fogRate=.009f;look.lightSpan=100;
    look.cloudFloor=-22;look.glow=mix(stock::YELLOW,stock::CYAN,.35f);look.glowGain=.34f;
    look.moss=.95f;look.mossTint=blend(stock::GREEN,stock::YELLOW,.36f)*1.1f;
    look.shaft=.0002f;look.cloudShadow=1;
    look.flowerA=petalA*.8f;look.flowerB=mix(stock::YELLOW,::FOREGROUND,.4f);
    look.topPeak=.17f;look.topShade=.45f;
    look.waterBody=mix(stock::GREEN,stock::BLUE,.35f)*.17f;
    look.bedTone=mix(mix(stock::BLUE,stock::GREEN,.4f),stock::MUTED,.45f)*.75f;
    look.murk=1.5f;look.ripple=.7f;look.swell=.7f;look.skyMirror=.9f;look.poolWarm=.25f;look.fresnel=.3f;
    look.fallBlur=.0016f;
    waterGrain=2.1f;waterSway=1;falls_detail::tear=0;
    fallReach=7;fallSpread=.55f;
    static Isle meadow(V{0,0,0},10,1,1,2);
    garden=&meadow;
    meadow.turf=mix(::GREEN,::CYAN,.4f)*.9f;
    meadow.bright=blend(stock::GREEN,stock::YELLOW,.52f)*1.25f;
    bedLevel=land;
}

// A far echo of the same country: a stepped stack of rock with trees on
// its shelves, standing out of the cloud. `top` is its highest shelf.
// `falls` threads of water run down its near side from shelf to shelf.
static void stack(V top,float r,int tiers,int q,float salt,int falls=0,float trees=1,float cell=0){
    float tierH=r*.55f,h=tiers*tierH;
    V base=top-Y*h;
    auto in=[=](V p){
        float v=(p.y-base.y)/h;
        float a=atan2f(p.z-base.z,p.x-base.x);
        float tier=floorf(v*tiers+.3f*sinf(a*2+salt));
        float rad=r*(1.55f-.3f*tier)*wob(a,salt+3*tier)+r*.08f*signedN(p*(2.2f/r));
        return std::min(rad-hypotf(p.x-base.x,(p.z-base.z)*1.25f),top.y+r*.05f*sinf(a+salt)-p.y);
    };
    Massif m{in,{base.x-r*2.2f,base.y-h*.6f,base.z-r*1.8f},{base.x+r*2.2f,top.y+r*.2f,base.z+r*1.8f},cell>0?cell:r*.15f,.46f,stone,tone,q};
    m.moss=.8f;m.vines=q>=2?.25f:.1f;m.rubble=.5f;m.near=90;m.far=150;m.flowers=.2f;
    m.make();
    // Threads of water first, on the side the low sun reaches; the trees
    // then keep clear of them.
    std::vector<V> wet;
    float a0=PI/2-.75f+.3f*sinf(salt);
    for(int j=0;j<falls;j++){
        V p={base.x,top.y-j*tierH-tierH*.3f,base.z};
        V dir=axis(a0+rnd(-.25f,.25f));dir.z/=1.25f;
        int guard=0;
        while(in(p+dir*.2f)>0&&guard++<400)p+=dir*.2f;
        // Start clear of the outermost slabs, so the water shows.
        V lip=p+dir*(r*.14f)+Y*(tierH*.3f-.35f);
        spill(lip,r*.11f,tierH*rnd(.85f,1.f),stone,.3f,7);
        wet.push_back(lip);
    }
    for(int i=0;i<int(tiers*7*trees);i++){
        float a=rnd(0,TAU),rr=r*rnd(.2f,1.4f);
        V p={base.x+cosf(a)*rr,top.y+r*.2f,base.z+sinf(a)*rr/1.25f};
        int guard=0;
        while(in(p)<0&&guard++<200)p.y-=h*.01f;
        if(guard>=200||guard<2)continue;
        bool clear=true;
        for(V w:wet)if(hypotf(p.x-w.x,p.z-w.z)<r*.5f&&p.y<w.y+1)clear=false;
        if(!clear)continue;
        if(i%4==3)pine(p,r*rnd(.3f,.5f),q-1);else cherry(p-Y*.1f,r*rnd(.28f,.5f),q>=2?2:std::max(0,q-1),rnd()<.5f?1:-1,0,true);
    }
}

// A long stepped ridge between two points, falling away in shelves on
// both flanks, with trees along its crest and benches.
static void ridge(V a,V b,float w,float stepH,int q,float salt,float trees=1){
    V ab=b-a;ab.y=0;
    float L=len(ab);
    V dir=ab/L,side=cross(Y,dir);
    auto in=[=](V p){
        float t=std::clamp(dot(p-a,dir)/L,-.05f,1.05f);
        float crest=mix(a.y,b.y,sat(t))+stepH*floorf(1.6f*signedN(V{t*3.1f,salt,1})+.5f);
        V c=a+dir*(sat(t)*L)+side*(w*1.2f*sinf(t*5+salt)+w*.6f*sinf(t*11+2*salt));
        float lat=hypotf(p.x-c.x,p.z-c.z);
        float tier=floorf((crest-p.y)/stepH+.35f*signedN(V{p.x*.04f,salt,p.z*.04f}));
        float n=signedN(p*(1.3f/w));
        return std::min(w*(1+.62f*std::max(0.f,tier))*(1+.2f*n)-lat,crest-p.y);
    };
    float pad=w*7;
    V lo={std::min(a.x,b.x)-pad,std::min(a.y,b.y)-stepH*7,std::min(a.z,b.z)-pad};
    V hi={std::max(a.x,b.x)+pad,std::max(a.y,b.y)+stepH*2,std::max(a.z,b.z)+pad};
    Massif m{in,lo,hi,stepH*.5f,.46f,stone,tone,q};
    m.moss=.85f;m.vines=.1f;m.rubble=.5f;m.near=90;m.far=150;m.flowers=.2f;
    m.make();
    for(int i=0;i<int(L*.9f*trees);i++){
        float t=rnd();
        V p=a+dir*(t*L)+side*(rnd(-1,1)*w*3.2f);
        p.y=std::max(a.y,b.y)+stepH*2;
        int guard=0;
        while(in(p)<0&&guard++<300)p.y-=stepH*.04f;
        if(guard>=300||guard<2)continue;
        float hgt=stepH*rnd(.7f,1.5f);
        if(i%5==4)pine(p,hgt*1.2f,q-1);else cherry(p-Y*.1f,hgt,std::max(0,q-1),rnd()<.5f?1:-1);
    }
}

// A rocky knoll for an old tree to stand on: three lobes of different
// heights run together. Returns the place on top for its roots.
static V knoll(V at,float r,float h,float salt){
    struct Lobe{V c;float r,h;};
    Lobe lobes[3]={{at,r,h},
                   {at+V{r*.95f*cosf(salt),0,r*.6f*sinf(salt)},r*.8f,h*.55f},
                   {at+V{r*.9f*cosf(salt+2.6f),0,r*.65f*sinf(salt+2.6f)},r*.7f,h*.3f}};
    auto in=[=](V p){
        float n=signedN(p*(1.1f/r)+one*salt)+.5f*signedN(p*(2.7f/r));
        float d=-1.e9f;
        for(const Lobe &l:lobes){
            float a=atan2f(p.z-l.c.z,p.x-l.c.x);
            float rad=l.r*wob(a,salt+l.r)*(1+.16f*n)+.22f*(l.c.y+l.h-p.y);
            d=std::max(d,std::min(rad-hypotf(p.x-l.c.x,(p.z-l.c.z)*1.2f),l.c.y+l.h-p.y));
        }
        return d;
    };
    Massif m{in,{at.x-r*2.6f,at.y-1.2f,at.z-r*2.2f},{at.x+r*2.6f,at.y+h+.4f,at.z+r*2.2f},1.05f,.46f,stone,tone,2};
    m.moss=.8f;m.vines=.25f;m.rubble=.6f;m.near=90;m.far=150;m.flowers=.2f;m.ferns=.15f;m.fernTone=mix(::GREEN,::CYAN,.5f)*.5f;
    m.make();
    // Fallen blocks and ferns round its foot.
    for(int i=0;i<30;i++){
        float a=rnd(0,TAU),d=r*rnd(1.3f,2.3f);
        V p=at+V{cosf(a)*d,rnd(-.1f,.25f),sinf(a)*d/1.25f};
        float s=rnd(.35f,1.f);
        boulder(p,{s*rnd(1,1.5f),s*rnd(.35f,.6f),s*rnd(.8f,1.1f)},tone(p)*rnd(.65f,1.05f),rnd(0,TAU),8,CLIFF,2);
        if(i%2)flora::fern(p+V{rnd(-1,1)*s,s*.3f,s*.7f},rnd(.4f,.9f),mix(::GREEN,::CYAN,rnd())*.55f,2);
    }
    V top=at+Y*(h+.6f);
    for(int i=0;i<200&&in(top)<0;i++)top.y-=.02f;
    return top-Y*.15f;
}

// A low pile of flat slabs, broad at the foot: a rough shore or a tongue
// of rock in a pool. Returns the place on top.
static V slabPile(V at,float rx,float rz,float h,int n){
    for(int i=0;i<n;i++){
        float t=float(i)/n,k=1-.7f*t;
        float a=rnd(0,TAU),d=sqrtf(rnd());
        float r=rnd(.9f,1.9f)*(1-.35f*t)*std::min(1.f,std::min(rx,rz)/2.2f);
        V p=at+V{cosf(a)*d*rx*k,h*t-.1f,sinf(a)*d*rz*k};
        boulder(p,{r*rnd(1.1f,1.6f),r*rnd(.2f,.32f),r*rnd(.8f,1.1f)},tone(p)*rnd(.65f,1.05f),rnd(0,TAU),9,CLIFF,2);
        if(i%3==0)flora::fern(p+V{rnd(-1,1)*r,r*.25f,r*.8f},rnd(.4f,.9f),mix(::GREEN,::CYAN,rnd())*.55f,2);
        for(int g=0;g<int(26*r);g++)
            garden->tuft(p+V{rnd(-1,1)*r*1.1f,r*.24f,rnd(-1,1)*r*.8f},rnd(.07f,.18f),6,g%9==0);
        if(p.y<at.y+.4f)ripples.push_back({V{p.x,at.y,p.z},r*1.5f,.3f,0,.25f});
    }
    boulder(at+Y*h,{1.5f,.26f,1.2f},tone(at)*.85f,rnd(0,TAU),9,CLIFF,2);
    return at+Y*(h+.15f);
}
// Tip everything built since `from` about `pivot`: an old tree leaning
// out over the water.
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

// ---------------------------------------------------------------- 1
namespace spilling {
static float hill(V p){
    // The mountain's shoulder: benches stepping up to the right.
    float n=4*signedN(p*.05f)+1.5f*signedN(p*.15f);
    float d=hypotf(p.x-66,(p.z+44)*.8f);
    float tier=floorf((p.y+26+.4f*n)/6.5f);
    return std::min(46-2.6f*tier+n-d,8+.4f*n-p.y);
}
static void clouds(){
    using namespace mist;
    for(int i=0;i<130;i++){
        float z=rnd(-146,30),x=rnd(-1,1)*(.55f*(cam.dist-z)*cam.span/cam.dist+4);
        if(z>-40&&x>-20)continue;
        cluster({x,look.cloudFloor+4+3*sinf(x*.21f)+1.7f*sinf(z*.29f),z},rnd(3.7f,10),.6f);
    }
    bank(.1f,.5f,112,9);bank(.36f,.52f,150,8);bank(-.03f,.7f,74,6);
}
}
static void spillingPools(){
    using namespace spilling;
    cam.set(9.6f,40,45);cam.eye.x-=1;cam.eye.y+=2.2f;
    cloudScene=clouds;
    // Each shelf sits forward of and below the one before it; the long
    // drop is the middle one.
    steps={
        {{13,8.5f,-21},10,6,{13,0,-20.4f},6.6f,3.8f,1.3f,-3.5f,1.5f},
        {{5,4.5f,-9.6f},11.5f,6.3f,{5,0,-9.2f},7.6f,4.f,2.9f,-3.4f,2.9f},
        {{-1,-4.f,1.5f},13.5f,8.5f,{-1,0,2.3f},9.8f,6.4f,4.4f},
    };
    chases={{lipOf(0),1.9f,steps[1].c.y},{lipOf(1),3.4f,steps[2].c.y}};
    Massif body{shelfRock,{-22,-27,-32},{28,9,14},1.8f,.46f,stone,tone,2};
    body.moss=.75f;body.vines=.3f;body.roots=.25f;body.flowers=.35f;body.near=95;body.far=130;
    body.ferns=.12f;body.fernTone=mix(::GREEN,::CYAN,.5f)*.5f;
    body.make();
    Massif slope{hill,{18,-26,-100},{100,14,0},3.2f,.44f,stone,tone,1};
    slope.moss=.8f;slope.vines=.1f;slope.ledgeTrees=.2f;slope.near=60;slope.far=115;slope.flowers=.3f;
    slope.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    for(int k=0;k<3;k++){
        lay(k,soilA,soilB,.25f);
        rim(k,1,2);
        dress(k,k==2?150000:50000);
    }
    struct C{int step;float x,z,h,wind;int q;};
    for(C c:{C{0,-.5f,-.45f,3.8f,1,2},C{0,.55f,-.3f,4.4f,-1,2},
             C{1,.76f,-.35f,6.4f,-1,2},C{1,-.74f,-.3f,5.f,1,2},
             C{2,-.8f,-.35f,7.2f,1,2},C{2,.84f,.2f,5.f,-1,2}}){
        const Step &s=steps[c.step];
        V p={s.c.x+c.x*s.rx,0,s.c.z+c.z*s.rz};
        p.y=topOf(s,p.x,p.z);
        cherry(p-Y*.15f,c.h,c.q,c.wind);
        petals(p,c.h*.7f,c.h*.5f,int(200*c.h),.03f);
        petals(p+Y*c.h*.35f,c.h*.9f,c.h*.6f,26,c.h*.5f);
    }
    for(int k=0;k<3;k++)rafts(steps[k],k==2?16000:3000,1,V{lipOf(1).x,0,lipOf(1).z+2},k==2?6.5f:0);
    {
        V foot=overflow(0,4,.5f,7);
        plunge(foot+Z*.1f,.9f);
        // The long fall, in the full manner: chutes, ledges and bursts.
        V lip=lipOf(1);
        waterGrain=1.7f;waterSway=.55f;fallSpread=.9f;fallReach=10;look.wet=1.35f;
        cascade(lip,1,8.5f,stone,.42f,.3f);
        V land={lip.x,steps[2].c.y,lip.z+1.9f};
        plunge(land,2.1f,.55f);
    }
    for(int k=0;k<3;k++)fillPool(k);
    // Far echo: more shelves and trees standing out of the cloud.
    stack(V{-44,-1,-76},8,3,1,1);
    stack(V{-20,3,-124},11,3,0,2);
    stack(V{-84,5,-146},14,4,0,3);
    flight(.3f,.2f,.17f,7,80,120,1,::DARKER_BACKGROUND*.7f);
}

// A marker left by walkers: plain stones stacked on a slab, gone mossy.
static void cairn(V p,float s){
    boulder(p+Y*.16f*s,{1.25f*s,.2f*s,1.05f*s},tone(p)*.85f,.3f,8,CLIFF,2);
    float y=.36f*s;
    const float w[]={.66f,.52f,.47f,.8f,.38f,.21f},t[]={.3f,.26f,.24f,.13f,.2f,.14f};
    for(int i=0;i<6;i++){
        y+=t[i]*s;
        V c=p+V{rnd(-.05f,.05f)*s,y,rnd(-.05f,.05f)*s};
        V half={w[i]*s*rnd(.95f,1.1f),t[i]*s,w[i]*s*rnd(.85f,1)};
        boulder(c,half,(i%2?stone:stoneWarm)*rnd(.8f,1.1f),rnd(0,TAU),8,CLIFF,2);
        // A tuft or two in the joints, and a wedge stone under the wide one.
        if(i!=5){
            for(int g=0;g<(i==3?16:5);g++){
                float b=rnd(0,TAU);
                garden->tuft(c+V{cosf(b)*half.x*rnd(.3f,.85f),half.y*.9f,sinf(b)*half.z*rnd(.3f,.85f)},rnd(.04f,.09f)*s,5,false);
            }
        }
        if(i==2)boulder(c+V{half.x*.7f,half.y+.05f*s,half.z*.2f},{.16f*s,.07f*s,.13f*s},tone(c)*.8f,rnd(0,TAU),6,CLIFF,2);
        if(i==3)petals(c+Y*(half.y+.02f),half.x*.8f,half.z*.8f,14,0,.7f);
        y+=t[i]*s*.9f;
    }
    for(int g=0;g<70;g++){
        float b=rnd(0,TAU),d=rnd(.75f,1.2f)*s;
        garden->tuft(p+V{cosf(b)*d,.3f*s,sinf(b)*d*.85f},rnd(.06f,.14f)*s,6,g%6==0);
    }
    flora::fern(p+V{-.9f*s,.3f*s,.5f*s},.6f*s,mix(::GREEN,::CYAN,.5f)*.55f,2);
    flora::fern(p+V{.8f*s,.3f*s,-.5f*s},.5f*s,mix(::GREEN,::CYAN,.3f)*.55f,2);
}

// ---------------------------------------------------------------- 2
namespace petalfall {
static void clouds(){
    using namespace mist;
    for(int i=0;i<150;i++){
        float z=rnd(-146,-34),x=rnd(-1,1)*(.6f*(cam.dist-z)*cam.span/cam.dist+4);
        cluster({x,look.cloudFloor+5+3*sinf(x*.21f)+1.7f*sinf(z*.29f),z},rnd(4,11),.6f);
    }
}
}
static void petalFall(){
    using namespace petalfall;
    cam.set(-2,26,22);cam.eye=V{-1,1.6f,13.8f};
    cloudScene=clouds;
    sun=norm(V{-.5f,.24f,.66f});sunX=.2f;sunY=.42f;look.glowGain=.5f;look.leafGlow=.3f;look.exposure=.88f;
    look.cloudFloor=-12;look.lightSpan=80;fogRate=.011f;
    look.barkMoss=.55f;look.ripple=.8f;look.swell=.55f;look.fresnel=.24f;look.murk=1.1f;
    look.shaft=.0005f;look.shaftNear=.3f;look.shaftFar=30;look.shaftSoft=7;
    steps={
        {{0,0,-.5f},24,15.5f,{-1.5f,0,3.2f},12.5f,8.2f,2.2f},
        {{-19,3.2f,-23},12,6.5f,{-19,0,-22.6f},7,3.6f,5.1f},
    };
    steps[0].depth=1.1f;
    Massif body{shelfRock,{-34,-14,-32},{30,4,10},1.8f,.46f,stone,tone,2};
    body.moss=.8f;body.vines=.3f;body.roots=.25f;body.flowers=.35f;body.near=60;body.far=110;
    body.ferns=.15f;body.fernTone=mix(::GREEN,::CYAN,.5f)*.5f;
    body.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    lay(0,soilA,soilB,.2f);lay(1,soilA,soilB,.3f);
    rim(0,1.1f,2);rim(1,1,2);
    dress(0,240000,.012f);dress(1,20000);
    // The old tree leans out from the right bank; a younger one stands back.
    V root=slabPile(V{6.6f,0,-3.8f},3.8f,2.6f,1.f,34);
    {
        size_t from=faces.size();
        cherry(root-Y*.35f,7.2f,2,-1,34);
        lean(from,root,.36f,.1f);
    }
    petals(V{4,.05f,-2.5f},5.5f,3.f,2200,.03f,.7f);
    // Big stones along the far shore.
    for(int i=0;i<70;i++){
        float x=rnd(-16,16),z=rnd(-9,-3);
        float d=shoreOf(steps[0],x,z);
        if(d<-.3f||d>1.6f)continue;
        V p={x,topOf(steps[0],x,z),z};
        float r=powf(rnd(),1.5f)*1.1f+.2f;
        boulder(p+Y*r*.15f,{r*rnd(1,1.6f),r*rnd(.4f,.7f),r},tone(p)*rnd(.6f,1.05f),rnd(0,TAU),7,CLIFF,2);
        if(i%3==0)flora::fern(p+V{rnd(-1,1),0,rnd(.2f,.8f)}*r,rnd(.5f,1.f),mix(::GREEN,::CYAN,rnd())*.55f,2);
    }
    cherry(V{-21,topOf(steps[1],-21,-23)-.1f,-23},5,2,1,6);
    cherry(V{-13.5f,topOf(steps[1],-13.5f,-24)-.1f,-24},3.6f,2,-1,6);
    cherry(V{19,topOf(steps[0],19,-10)-.1f,-10},4.2f,2,-1,6);
    // Petals coming down, and the rafts they make on the water.
    petals(V{2.5f,.3f,-1.5f},7,5,640,5.f,.95f);
    petals(V{-1,.3f,6},5,3,50,3.f,.7f);
    rafts(steps[0],26000,.62f);
    for(int i=0;i<26;i++){
        float x=rnd(-11,8),z=rnd(-3,10);
        if(shoreOf(steps[0],x,z)>-.5f)continue;
        ripples.push_back({V{x,0,z},rnd(.5f,1.3f),rnd(1.2f,2.8f),0,0});
    }
    // Where petals have just touched down.
    for(V hit:{V{1.2f,0,5.4f},V{-2.2f,0,7.2f},V{3.6f,0,2.2f},V{-.6f,0,1.f},V{-3.4f,0,3.6f}}){
        ripples.push_back({hit,rnd(.6f,.9f),3.4f,0,0});
        petals(hit+Y*.012f,.04f,.04f,1,0,.7f);
    }
    // The cairn on a slab at the water's edge.
    V seat={-5.6f,0,1.2f};
    boulder(seat+Y*.02f,{1.9f,.3f,1.5f},tone(seat)*.8f,.5f,9,CLIFF,2);
    boulder(seat+V{1.7f,-.1f,.8f},{.8f,.26f,.6f},tone(seat)*.9f,2.f,7,CLIFF,2);
    cairn(seat+Y*.2f,1.18f);
    ripples.push_back({seat,2.2f,.5f,0,.3f});
    // Stones and ferns at the near shore.
    for(int i=0;i<60;i++){
        float x=rnd(-12,12),z=rnd(9.5f,13);
        V p={x,topOf(steps[0],x,z),z};
        if(fabsf(x+1)<5.5f)continue;
        float r=powf(rnd(),2)*.5f+.1f;
        boulder(p+Y*r*.1f,{r*rnd(1,1.5f),r*rnd(.45f,.7f),r},tone(p)*rnd(.6f,1),rnd(0,TAU),7,CLIFF,2);
        if(i%2&&shoreOf(steps[0],x,z)>0)flora::fern(p,rnd(.35f,.7f),mix(::GREEN,::CYAN,rnd())*.55f,2);
    }
    fillPool(0,2.3f,4.2f,16);
    stack(V{-40,-2,-90},9,3,1,1);
    stack(V{22,1,-120},11,3,0,2);
    stack(V{-74,3,-140},14,4,0,3);
    flight(.36f,.2f,.14f,5,80,120,1,::DARKER_BACKGROUND*.7f);
}

// ---------------------------------------------------------------- 3
namespace valley {
static void clouds(){
    using namespace mist;
    for(int i=0;i<210;i++){
        float z=rnd(-148,36),x=rnd(-1,1)*(.52f*(cam.dist-z)*cam.span/cam.dist+6);
        if(z>24&&x<-2)continue;
        cluster({x,look.cloudFloor+3+2.5f*sinf(x*.13f)+1.7f*sinf(z*.19f),z},rnd(4,9),.5f);
    }
}
}
static void mistValley(){
    using namespace valley;
    cam.set(4,62,57);
    cloudScene=clouds;
    sun=norm(V{.8f,.2f,.22f});sunX=1.02f;sunY=.37f;
    key=mix(mix(stock::YELLOW,stock::CYAN,.3f),::FOREGROUND,.3f)*5.f;
    dome=mix(mix(stock::BLUE,stock::MAGENTA,.4f),::FOREGROUND,.3f)*.42f;
    look.glowGain=.75f;look.skyWisps=.7f;
    look.cloudFloor=-22;look.lightSpan=330;fogRate=.0062f;
    look.shaft=0;look.cloudShadow=.6f;
    waterGrain=1.8f;fallSpread=.3f;fallReach=6;look.foamGain=1.25f;
    // Near, on the left: the shelf the view is taken from.
    steps={{{-21,-1.5f,36},14,9,{-22,0,35.5f},8,4.6f,2.2f}};
    Massif body{shelfRock,{-40,-16,24},{-4,-1,48},1.6f,.46f,stone,tone,2};
    body.moss=.8f;body.vines=.3f;body.roots=.2f;body.flowers=.35f;body.near=60;body.far=110;
    body.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    lay(0,soilA,soilB,.22f);rim(0,1,2);dress(0,90000);
    {
        V p={-12.5f,0,33.5f};p.y=topOf(steps[0],p.x,p.z);
        cherry(p-Y*.15f,6.2f,2,1,30);
        petals(p,4,3,900,.03f,.8f);
        petals(p+V{2,1,0},5,3,120,4,.8f);
        rafts(steps[0],6000,.8f);
    }
    fillPool(0,2.6f,3,12);
    // The valley: stacks and ridges, nearest first.
    stack(V{17,1.5f,-8},11.5f,4,2,1.7f,3,1.6f);
    stack(V{-11,-4,-34},8,3,2,4.2f,1,1.3f);
    ridge(V{52,4,-70},V{96,9,-112},3.4f,3.6f,1,2.1f);
    stack(V{-44,3,-58},10,4,1,2.6f,0,1.2f);
    ridge(V{-18,2,-88},V{12,7,-132},3.6f,3.8f,1,5.3f);
    stack(V{-72,7,-104},12,4,1,6.1f);
    stack(V{30,3,-128},9,3,0,7.3f);
    ridge(V{-120,10,-150},V{-60,14,-210},5,4.6f,0,3.3f,.5f);
    ridge(V{40,12,-190},V{130,20,-250},6,5,0,8.3f,.5f);
    stack(V{-10,8,-205},13,4,0,9.1f);
    flight(.46f,.26f,.2f,9,70,120,1,::DARKER_BACKGROUND*.7f);
}

// ---------------------------------------------------------------- 4
namespace stair {
static const float water=1,foot=-1.5f,run=.95f,rise=.5f;
static const int count=14;
static float pathX(float z){return .45f*sinf(z*.22f+.4f);}
static float ramp(float z){return std::clamp(1.25f+rise*(foot-z)/run,.2f,1.25f+rise*count);}
// The hillside the stair climbs: banks either side, rising outward.
static float hillside(V p){
    if(p.z>foot+1.f)return -1.e9f;
    float n=.7f*signedN(p*.22f)+.35f*signedN(p*.6f+one*2);
    float off=fabsf(p.x-pathX(p.z));
    float bank=.4f*sm(3.6f,4.4f,off)+2.f*sm(6,14,off)+.8f*sm(.45f,.7f,noise(V{p.x*.13f,3,p.z*.13f}))*sm(4.5f,7,off);
    float top=ramp(p.z)-1.3f+1.1f*sm(3.f,3.6f,off)+bank+n*sm(4,6,off);
    return std::min(top-p.y,p.z+30+n);
}
static float rock(V p){return std::max(shelfRock(p),hillside(p));}
static V onRock(float x,float z){
    V p={x,14,z};
    for(int i=0;i<400&&rock(p)<0;i++)p.y-=.04f;
    return p;
}
// Feet keep the treads and the causeway bare; moss holds the edges.
static float worn(V p){
    float off=fabsf(p.x-pathX(p.z));
    float y=p.z>foot?water+.3f:ramp(p.z)+.2f;
    return 1-.92f*sm(2.9f,1.8f,off+.3f*signedN(p*1.7f))*sm(1.3f,.4f,fabsf(p.y-y));
}
static void clouds(){
    using namespace mist;
    for(int i=0;i<120;i++){
        float z=rnd(-146,-44),x=rnd(-1,1)*(.6f*(cam.dist-z)*cam.span/cam.dist+4);
        cluster({x,look.cloudFloor+5+3*sinf(x*.21f)+1.7f*sinf(z*.29f),z},rnd(4,11),.6f);
    }
}
}
static void stoneStair(){
    using namespace stair;
    cam.set(-4,24,20);cam.eye=V{.3f,3.3f,15.2f};
    cloudScene=clouds;
    sun=norm(V{-.48f,.5f,.42f});sunX=.46f;sunY=.26f;look.glowGain=.6f;
    key=key*1.45f;dome=dome*.78f;
    zenith=mix(stock::BLUE,stock::MAGENTA,.2f)*.62f;look.skyWisps=.2f;look.leafGlow=.25f;
    look.cloudFloor=-6;look.lightSpan=76;fogRate=.013f;
    look.barkMoss=.3f;look.ripple=.7f;look.swell=.5f;look.fresnel=.24f;look.murk=1.2f;
    look.topShade=.6f;
    WLIGHT=mix(stock::BACKGROUND,stock::BLUE,.14f)*.97f;
    look.shaft=.0016f;look.shaftNear=.25f;look.shaftFar=26;look.shaftSoft=4;look.shaftDust=.25f;
    look.moss=1.25f;mossMask=worn;
    falls_detail::fray=.5f;waterGrain=1.1f;fallSpread=.2f;fallReach=1.5f;
    steps={{{0,water,3.5f},20,12,{0,0,4.8f},13,6.6f,2.2f}};
    steps[0].depth=.8f;
    Massif body{rock,{-26,-6,-32},{26,13,16},1.5f,.46f,stone,tone,2};
    body.moss=.85f;body.vines=.3f;body.roots=.2f;body.flowers=.45f;body.near=60;body.far=100;
    body.ferns=.3f;body.fernTone=mix(::GREEN,::CYAN,.5f)*.5f;body.rubble=.7f;
    body.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    lay(0,soilA,soilB,.2f);rim(0,1,2);dress(0,90000,.03f);
    V pale=mix(stone,stoneWarm,.5f)*1.12f;
    // The causeway between the pools: worn slabs with water either side.
    for(float z=10.2f;z>foot-.3f;z-=rnd(1.25f,1.6f)){
        V p={pathX(z)+rnd(-.12f,.12f),water+.02f,z};
        boulder(p,{rnd(1.5f,1.85f),.26f,rnd(.72f,.9f)},pale*rnd(.85f,1.05f),rnd(-.07f,.07f),9,CLIFF,2);
        for(int s=-1;s<=1;s+=2)if(rnd()<.8f){
            float r=rnd(.25f,.5f);
            V q=p+V{s*rnd(1.7f,2.3f),-.12f,rnd(-.5f,.5f)};
            boulder(q,{r*1.3f,r*.6f,r},tone(q)*rnd(.6f,1),rnd(0,TAU),7,CLIFF,2);
            ripples.push_back({V{q.x,water,q.z},r*1.4f,.3f,0,.25f});
        }
        ripples.push_back({V{p.x-1.9f,water,p.z},.5f,.3f,0,.15f});
        ripples.push_back({V{p.x+1.9f,water,p.z},.5f,.3f,0,.15f});
    }
    // The stair: two or three stones to a tread, cheek stones at the sides.
    for(int i=0;i<count;i++){
        float z=foot-run*i,y=1.25f+rise*(i+1);
        V p={pathX(z)+rnd(-.06f,.06f),y-.25f,z-.1f};
        float half=2.8f-.03f*i;
        float cut=rnd(-.6f,.6f);
        boulder(p+V{-half*.5f+cut*.5f,rnd(-.03f,.02f),0},{half*.5f+cut*.5f+.04f,.26f,.66f},pale*rnd(.85f,1.08f),rnd(-.04f,.04f),9,CLIFF,2);
        boulder(p+V{half*.5f+cut*.5f,rnd(-.03f,.02f),0},{half*.5f-cut*.5f+.04f,.26f,.66f},pale*rnd(.85f,1.08f),rnd(-.04f,.04f),9,CLIFF,2);
        for(int s=-1;s<=1;s+=2){
            float r=rnd(.4f,.62f);
            V q=p+V{s*(half+r*.8f),rnd(.0f,.25f),rnd(-.2f,.2f)};
            if(s>0)q.x+=1.2f;
            boulder(q,{r,r*rnd(.45f,.6f),r*rnd(.9f,1.2f)},tone(q)*rnd(.65f,1),rnd(0,TAU),7,CLIFF,2);
            if(i%2==(s>0))flora::fern(q+V{s*.3f,r*.3f,.2f},rnd(.4f,.8f),mix(::GREEN,::CYAN,rnd())*.55f,2);
        }
    }
    // The rill beside it: a thread of water from step to step.
    {
        using falls_detail::Jet;
        for(int i=count-1;i>=-1;i--){
            float z=foot-run*i,y=i<0?water:1.25f+rise*(i+1)-.12f;
            float x=pathX(z)+2.8f+.6f;
            if(i>=0){
                // A lip stone on each step, then the drop to the next.
                boulder(V{x,y-.34f,z-.2f},{.62f,.27f,.68f},tone(V{x,y,z})*.6f,rnd(-.1f,.1f),8,CLIFF,2);
                float drop=i>0?rise:1.25f+rise-water-.12f;
                V lip={x,y,z+.42f};
                lips.push_back(lip);cataract=lip;fallFx=true;
                Jet{lip,.3f,rnd(-.1f,.1f),rnd(.7f,1.1f),sqrtf(drop/15.7f)*.98f,rnd(0,TAU),true}.run();
                Jet{lip+X*rnd(-.2f,.2f),.12f,rnd(-.1f,.1f),rnd(.5f,.9f),sqrtf(drop/15.7f)*.98f,rnd(0,TAU),true}.run();
                if(i>0)falls_detail::fountain(lip+V{0,-rise+.05f,.3f},.9f,.2f,26);
            }else{
                V hit={x,water,z+run+.55f};
                falls_detail::fountain(hit+Y*.04f,1.6f,.3f,120);
                ripples.push_back({hit,.7f,1.4f,.8f,0});
                strikes.push_back(hit);
                vapor(hit+Y*.25f,.9f,.4f,.25f,sprayTone);
            }
        }
    }
    // Two old trees flank the foot of the stair and meet above it; more
    // stand higher up.
    {
        V l=onRock(-5.f,-2.8f),r=onRock(6.1f,-3.6f);
        cherry(l-Y*.2f,7.2f,2,1,22);
        cherry(r-Y*.2f,6.8f,2,-1,22);
        cherry(onRock(-10.5f,-11)-Y*.2f,3.6f,2,1,6);
        cherry(onRock(11.5f,-11.5f)-Y*.2f,3.2f,2,-1,6);
    }
    // Petals lie on every tread and drift down through the light.
    for(int i=0;i<count;i++){
        float z=foot-run*i;
        for(int k=0;k<170;k++){
            float x=rnd(-1,1),zz=rnd(-.6f,.45f);
            if(rnd()>.25f+.75f*sq(x))continue;
            petals(V{pathX(z)+x*2.7f,1.25f+rise*(i+1)+.03f,z-.1f+zz},.02f,.02f,1,0,.75f);
        }
    }
    for(float z=10;z>foot;z-=1.4f)petals(V{pathX(z),water+.3f,z},1.5f,.6f,50,0,.75f);
    petals(V{0,2.4f,-3},6,6,300,5,.8f);
    rafts(steps[0],34000,.7f);
    fillPool(0,2.2f,4.6f,15);
    stack(V{-30,12,-90},9,3,1,1);
    stack(V{24,15,-112},11,3,0,2);
    flight(.62f,.2f,.12f,5,80,120,1,::DARKER_BACKGROUND*.7f);
}

// ---------------------------------------------------------------- 5
namespace firstsun {
static void clouds(){
    using namespace mist;
    for(int i=0;i<190;i++){
        float z=rnd(-146,-26),x=rnd(-1,1)*(.6f*(cam.dist-z)*cam.span/cam.dist+4);
        cluster({x,look.cloudFloor+3+2*sinf(x*.21f)+1.4f*sinf(z*.29f),z},rnd(3.5f,8),.5f);
    }
}
}
static void firstSun(){
    using namespace firstsun;
    cam.set(-3.5f,26,22);cam.eye=V{0,2.6f,15.5f};
    cloudScene=clouds;
    // The sun stands just over the cloud, beside the trunk.
    sunX=.62f;sunY=.47f;
    look.moon=.024f;look.moonX=sunX;look.moonY=sunY;look.moonSeas=0;
    sun=norm(cam.ray(sunX*W,sunY*H));
    V gold=mix(stock::YELLOW,stock::CYAN,.22f);
    key=mix(gold,::FOREGROUND,.3f)*4.4f;
    dome=mix(mix(stock::MAGENTA,stock::BLUE,.45f),::FOREGROUND,.15f)*.3f;
    bounce=mix(stock::MAGENTA,stock::RED,.4f)*.17f;
    zenith=mix(mix(stock::MAGENTA,stock::BLUE,.4f),stock::FOREGROUND,.5f)*.42f;
    horizon=mix(gold,::FOREGROUND,.25f)*.85f;
    haze=mix(mix(gold,stock::CYAN,.3f),::FOREGROUND,.3f)*.48f;
    cloudShade=mix(mix(stock::CYAN,stock::MAGENTA,.35f),gold,.25f)*.5f;
    cloudTop=mix(gold,::FOREGROUND,.45f)*.95f;
    look.moonTone=mix(gold,::FOREGROUND,.6f)*2.6f;
    look.flowerB=mix(stock::YELLOW,::FOREGROUND,.4f)*.6f;
    look.glow=mix(gold,::FOREGROUND,.18f);look.glowGain=.4f;look.sunDisk=.9f;look.skyWisps=.5f;
    look.cloudFloor=-17;look.lightSpan=90;fogRate=.01f;
    look.shaft=.004f;look.shaftNear=.25f;look.shaftFar=30;look.shaftSoft=1.f;look.shaftDust=.3f;
    look.barkMoss=.4f;look.ripple=.9f;look.swell=.7f;look.fresnel=.26f;look.poolWarm=.5f;
    look.topPeak=.1f;look.topShade=.55f;look.bloom=.05f;look.exposure=.87f;look.vignette=1.f;
    look.leafGlow=.55f;
    steps={{{0,0,0},24,15,{1.5f,0,4.2f},10,5.6f,3.3f}};
    Massif body{shelfRock,{-32,-12,-22},{32,1,10},1.8f,.46f,stone,tone,2};
    body.moss=.8f;body.vines=.3f;body.roots=.2f;body.flowers=.35f;body.near=60;body.far=100;
    body.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    lay(0,soilA,soilB,.2f);rim(0,1.1f,2);dress(0,200000,.015f,19);
    // The tree on its knoll, between the camera and the sun.
    V root=knoll(V{-3.2f,0,-5.2f},3.3f,3.3f,5.6f);
    cherry(root,7.2f,2,1,40);
    cherry(V{12.5f,topOf(steps[0],12.5f,-7)-.1f,-7},4.6f,2,-1,14);
    petals(V{-2,.1f,-2},7,4.5f,1300,.03f,.75f);
    petals(V{0,.4f,0},8,6,620,6,.9f);
    rafts(steps[0],30000,.7f);
    // Dark slabs in the foreground, wet at the water's edge.
    struct B{float x,z,r,h;};
    for(B b:{B{-7.4f,4.6f,2.6f,1.3f},B{-5.f,6.f,1.7f,.6f},B{-9.6f,2.4f,2.2f,2.2f},B{-8.4f,3.6f,1.5f,3.f},B{-6.2f,3.2f,1.3f,1.7f},
             B{8.f,5.4f,2.2f,.9f},B{10.2f,3.6f,1.9f,1.8f},B{6.1f,6.8f,1.3f,.4f},B{3.4f,7.5f,.9f,.25f},B{-2.6f,7.4f,1.1f,.3f}}){
        V p={b.x,b.h*.5f-.2f,b.z};
        float y=-.2f;
        // Each is a pile of beds, not one lump.
        for(int k=0;y<b.h;k++){
            float t=rnd(.2f,.36f);
            float w=b.r*(1-.35f*y/std::max(b.h,.1f))*rnd(.8f,1.05f);
            boulder(V{b.x+rnd(-.2f,.2f),y+t,b.z+rnd(-.15f,.15f)},{w,t,w*rnd(.6f,.8f)},tone(p+Y*float(k))*rnd(.7f,.95f),rnd(-.5f,.5f),9,CLIFF,2);
            y+=t*1.8f;
        }
        ripples.push_back({V{b.x,0,b.z},b.r*1.2f,.4f,0,.3f});
        if(b.h>.6f)flora::fern(p+V{b.r*.5f,b.h*.5f,b.r*.5f},rnd(.5f,.9f),mix(::GREEN,::CYAN,rnd())*.5f,2);
        for(int t=0;t<int(60*b.r);t++)
            garden->tuft(V{b.x+rnd(-.7f,.7f)*b.r,y-.08f,b.z+rnd(-.5f,.5f)*b.r},rnd(.08f,.2f),6,false);
    }
    for(int i=0;i<14;i++){
        float x=rnd(-7,9),z=rnd(-.5f,8);
        if(shoreOf(steps[0],x,z)>-.6f)continue;
        ripples.push_back({V{x,0,z},rnd(.4f,1),rnd(.8f,2),0,0});
    }
    fillPool(0,2.6f,4.4f,16);
    stack(V{-48,-4,-84},9,3,1,1);
    stack(V{34,-2,-112},11,3,0,2);
    stack(V{-14,-1,-140},12,4,0,3);
    flight(.3f,.24f,.14f,6,80,120,1,::DARKER_BACKGROUND*.6f);
}

// ---------------------------------------------------------------- 6
namespace moonpool {
static void clouds(){
    using namespace mist;
    for(int i=0;i<190;i++){
        float z=rnd(-146,-30),x=rnd(-1,1)*(.6f*(cam.dist-z)*cam.span/cam.dist+4);
        cluster({x,look.cloudFloor+3+2*sinf(x*.21f)+1.4f*sinf(z*.29f),z},rnd(3.5f,8),.5f);
    }
}
}
static void moonPool(){
    using namespace moonpool;
    cam.set(3.1f,30,22);cam.eye=V{0,2.3f,17};
    cloudScene=clouds;
    look.moon=.034f;look.moonX=.38f;look.moonY=.2f;
    look.flowerA=petalA*.6f;look.flowerB=mix(petalB,::FOREGROUND,.3f)*.55f;
    sunX=look.moonX;sunY=look.moonY;
    sun=norm(cam.ray(sunX*W,sunY*H));
    V silver=mix(::FOREGROUND,stock::BLUE,.3f);
    V iris=mix(stock::MAGENTA,stock::FOREGROUND,.4f),pine=mix(stock::GREEN,stock::BLUE,.35f);
    look.moonTone=mix(::FOREGROUND,stock::BLUE,.12f)*.78f;
    key=silver*2.f;
    dome=mix(iris,pine,.5f)*.34f;
    bounce=mix(iris,pine,.3f)*.16f;
    zenith=mix(stock::FOREGROUND,stock::MAGENTA,.3f)*.24f;
    horizon=mix(mix(pine,stock::BLUE,.5f),stock::MAGENTA,.18f)*.56f;
    haze=mix(mix(pine,iris,.4f),silver,.2f)*.32f;
    cloudShade=mix(iris,pine,.5f)*.26f;
    cloudTop=mix(silver,iris,.3f)*.5f;
    look.glow=silver;look.glowGain=.16f;look.skyWisps=.25f;
    look.cloudFloor=-16;look.lightSpan=90;fogRate=.01f;
    look.shaft=0;look.cloudShadow=.4f;
    look.ripple=.7f;look.swell=1.3f;look.fresnel=.3f;look.poolWarm=0;look.skyMirror=1;
    look.waterBody=mix(pine,stock::FOREGROUND,.3f)*.08f;
    look.topPeak=.3f;look.topShade=.4f;look.bloom=.06f;look.exposure=1.05f;look.vignette=.9f;
    look.leafGlow=.4f;
    steps={{{0,0,2},27,15.5f,{0,0,5},15.5f,8.4f,1.3f}};
    Massif body{shelfRock,{-34,-12,-20},{34,1,11},1.8f,.46f,stone,tone,2};
    body.moss=.8f;body.vines=.3f;body.roots=.2f;body.flowers=.3f;body.near=60;body.far=100;
    body.make();
    V soilA=mix(stone,stock::BROWN,.35f)*.7f,soilB=mix(stone,::GREEN,.3f)*.62f;
    lay(0,soilA,soilB,.22f);rim(0,1.1f,2);dress(0,160000,.015f,15);
    // Trees on the far bank; the nearest stands on a knoll to the right.
    V root=slabPile(V{9.6f,0,-3.4f},5.2f,2.4f,1.1f,40);
    {
        size_t from=faces.size();
        cherry(root-Y*.3f,6.6f,2,-1,40);
        lean(from,root,.16f,.05f);
    }
    V left=slabPile(V{-13.5f,0,-6.5f},4.4f,2.6f,1.5f,36);
    cherry(left-Y*.3f,5.f,2,1,16);
    cherry(V{-20,topOf(steps[0],-20,-5)-.1f,-5},3.8f,2,1,10);
    for(int i=0;i<60;i++){
        float x=rnd(-17,17),z=rnd(-8,-1);
        float d=shoreOf(steps[0],x,z);
        if(d<-.3f||d>1.4f)continue;
        V p={x,topOf(steps[0],x,z),z};
        float r=powf(rnd(),1.5f)*1.f+.2f;
        boulder(p+Y*r*.15f,{r*rnd(1,1.6f),r*rnd(.4f,.7f),r},tone(p)*rnd(.6f,1.05f),rnd(0,TAU),7,CLIFF,2);
    }
    petals(V{7.5f,.05f,-1},5.5f,3,1500,.03f,.75f);
    petals(V{5,.4f,0},6,5,140,5,.8f);
    rafts(steps[0],16000,.7f);
    // Slow rings cross the place where the moon lies on the water.
    {
        V hit=cam.eye+V{sun.x,-sun.y,sun.z}*(cam.eye.y/sun.y);
        for(V o:{V{-1.6f,0,.6f},V{1.9f,0,-.8f},V{.4f,0,2.6f},V{-2.8f,0,-2.2f},V{3.2f,0,2.f},V{-.6f,0,-3.4f}})
            ripples.push_back({hit+o,rnd(1.3f,2.4f),rnd(1.1f,1.9f),0,0});
    }
    fillPool(0,2.2f,4.4f,16);
    stack(V{-44,-3,-84},9,3,1,1);
    stack(V{30,-1,-112},11,3,0,2);
    stack(V{-6,-2,-140},12,4,0,3);
}

static void compose(){
    world();
    switch(scene){
    case 2: petalFall();break;
    case 3: mistValley();break;
    case 4: stoneStair();break;
    case 5: firstSun();break;
    case 6: moonPool();break;
    default: spillingPools();break;
    }
}
} // namespace blossom
static void compose(){blossom::compose();}
