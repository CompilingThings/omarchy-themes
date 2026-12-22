// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Icefall: six views of one frozen valley under a glacier.
namespace icefall {
using namespace terra;
using namespace frost;

static void aimSun(V dir){
    sun=norm(dir);
    V q=cam.project(cam.eye+sun*1000);
    if(q.z>0){sunX=q.x/W;sunY=q.y/H;}
    else{sunX=sun.x<0?-.4f:1.4f;sunY=-.4f;}
}
static void look3(float pitch,float width,float dist,V eye){cam.set(pitch,width,dist);cam.eye=eye;}

// Banks of cloud, set by each view.
static float cloudY0=-4,cloudY1=8,cloudZ0=-146,cloudZ1=-112;
static int cloudCount=0;
static void clouds(){
    using namespace mist;
    for(int i=0;i<cloudCount;i++){
        float z=rnd(cloudZ0,cloudZ1);
        cluster({rnd(-1,1)*(.6f*(cam.eye.z-z)*cam.span/cam.dist+8),rnd(cloudY0,cloudY1),z},rnd(5,11),rnd(.4f,.7f));
    }
}

static void world(){
    ::BACKGROUND=stock::BACKGROUND;::DARKER_BACKGROUND=stock::DARKER_BACKGROUND;
    ::FOREGROUND=stock::FOREGROUND;::LIGHT_FOREGROUND=stock::LIGHT_FOREGROUND;::MUTED=stock::MUTED;
    ::RED=stock::RED;::YELLOW=stock::YELLOW;::ORANGE=stock::ORANGE;::GREEN=stock::GREEN;
    ::CYAN=stock::CYAN;::BLUE=stock::BLUE;::MAGENTA=stock::MAGENTA;::BROWN=stock::BROWN;
    WLIGHT=stock::FOREGROUND;WDEEP=stock::BLUE*.8f;WSUN=stock::YELLOW;
    waterGrain=1.5f;waterSway=.5f;falls_detail::tear=0;fallReach=3;fallSpread=.6f;

    snow=stock::FOREGROUND*.92f;
    ice=mix(stock::FOREGROUND,stock::CYAN,.42f);
    rock=mix(stock::MUTED,stock::BLUE,.12f)*.72f;
    rockWarm=mix(stock::MUTED,stock::BROWN,.6f)*.95f;

    key=mix(stock::YELLOW,stock::FOREGROUND,.35f)*2.5f;
    dome=mix(stock::BLUE,stock::CYAN,.25f)*.62f;
    bounce=mix(stock::BLUE,stock::FOREGROUND,.35f)*.3f;
    zenith=mix(stock::BLUE,stock::BACKGROUND,.45f)*.8f;
    horizon=mix(stock::BLUE,stock::FOREGROUND,.55f)*.75f;
    haze=mix(stock::BLUE,stock::FOREGROUND,.3f)*.55f;
    cloudShade=mix(stock::BLUE,stock::MUTED,.5f)*.8f;cloudTop=mix(stock::FOREGROUND,stock::YELLOW,.3f)*1.05f;
    fogRate=.0045f;
    look.moss=0;look.snow=1;look.leafSnow=.92f;look.wet=.5f;look.sparkle=.9f;
    look.iceDeep=mix(stock::BLUE,stock::CYAN,.45f)*.5f;look.iceBlue=.5f;
    look.peakRock=rock*.95f;look.peakWarm=mix(rock,rockWarm,.4f)*.9f;
    look.cloudFloor=-1000;look.skyWisps=.22f;
    look.glow=mix(stock::YELLOW,stock::ORANGE,.25f);look.glowGain=.4f;look.sunDisk=.4f;
    look.shaft=0;look.lightSpan=110;look.topPeak=.14f;look.topShade=.4f;look.exposure=.9f;
    look.flowerA=look.flowerB=stock::FOREGROUND;
    look.waterBody=mix(stock::BLUE,stock::BACKGROUND,.45f)*.3f;look.bedTone=mix(stock::MUTED,stock::BROWN,.4f)*.6f;
    look.ripple=.8f;look.skyMirror=.8f;look.mirrorGain=.85f;look.shoreLine=.15f;look.fresnel=.12f;
    look.lowFogCol=mix(stock::FOREGROUND,stock::BLUE,.4f)*.6f;look.lowFogScale=5;
    grove::needleSet=true;
    grove::needleLo=mix(stock::GREEN,stock::BACKGROUND,.6f)*.42f;grove::needleHi=mix(stock::GREEN,stock::CYAN,.45f)*.5f;
    cloudScene=clouds;
    static Isle turf(V{},10,1,1,2);
    garden=&turf;
}
static Massif cliffs(const std::function<float(V)> &in,V lo,V hi,float cell,float near=85){
    Massif m{in,lo,hi,cell,.58f,rock,stoneTone,2};
    m.moss=.62f;m.cap=snow;m.capMat=SNOW;m.vines=0;m.near=near;m.far=near*1.7f;m.rubble=.5f;
    return m;
}
// Dry stems that stand out of the snow beside the water.
static void stems(const Field &land,const Field &wet,int n,float x0,float x1,float z0,float z1,float tall=.7f){
    for(int i=0;i<n;i++){
        float x=rnd(x0,x1),z=rnd(z0,z1),d=wet(x,z);
        if(d<.3f||rnd()>sm(5,1,d)*sm(.35f,.7f,noise(V{x*.4f,2,z*.4f})))continue;
        flora::reeds(V{x,land(x,z)-.05f,z},rnd(.35f,1)*tall,5,mix(stock::BROWN,stock::YELLOW,rnd(.1f,.5f))*.75f);
    }
}

// 1. The frozen fall on its dark cliff, a melt stream winding away below.
namespace frozenfall {
static const V pool{13.5f,0,-2.5f};
static float streamZ(float x){return 2.5f+.2f*(pool.x-x)+2.4f*sinf(x*.19f+.6f);}
static float wet(float x,float z){
    float d=hypotf(x-pool.x,(z-pool.z)*1.1f)-6.2f;
    if(x<pool.x+2)d=std::min(d,fabsf(z-streamZ(x))*.93f-(1.6f+.5f*sinf(x*.45f)+.04f*(pool.x-x))+6*sm(pool.x-4,pool.x+2,x));
    return d;
}
static float face(float x,float y){return -8-.03f*sq(x-17)-.14f*(21-y);}
static float cliff(V p){
    float n=1.8f*signedN(p*.12f)+.8f*signedN(p*.33f+one*2);
    float f=face(p.x,p.y)+n-p.z-3.4f*sm(8.2f,10,p.x)*sm(19.8f,18,p.x);
    float top=21+.7f*signedN(V{p.x*.15f,1,p.z*.15f})-p.y;
    float left=p.x+3.5f+n+.2f*p.y;
    return std::min({f,top,left});
}
static float land(float x,float z){
    float d=wet(x,z);
    float h=-.7f+1.5f*sm(-.3f,3.4f,d)+.035f*std::max(0.f,d-3);
    h+=2.4f*expf(-(sq(x-14)/26+sq(z-face(14,0)-.5f)/5))+.5f*signedN(V{x*.11f,2,z*.11f})*sm(0,6,d)+.22f*signedN(V{x*.4f,4,z*.4f})*sm(0,3,d);
    h+=3.f*sm(6,0,z-face(x,3))*sm(-6,0,x)*sm(-1,3,d)+.9f*sm(8,22,z);
    return h+3.f*sm(-14,-40,z)*sm(2,-8,x);
}
}
static void frozenFall(){
    using namespace frozenfall;
    look3(1.5f,52,58,V{0,11.6f,58});
    aimSun(V{-.8f,.27f,.36f});sunX=.03f;sunY=.36f;
    look.lightSpan=120;look.fineNeedles=true;bedLevel=land;look.lowFog=.003f;look.lowFogY=0;look.exposure=.62f;look.iceBlue=.72f;zenith=mix(stock::BLUE,stock::BACKGROUND,.25f)*V{.7f,.88f,1.05f};dome=mix(stock::BLUE,stock::CYAN,.15f)*V{.5f,.62f,.78f};
    cloudCount=26;cloudY0=8;cloudY1=17;cloudZ0=-140;cloudZ1=-100;
    Massif wall=cliffs(cliff,{-8,-2,-34},{52,24,-2},2.7f);
    wall.ledgeTrees=.05f;wall.make();
    mountains({{-70,-190,70,62},{-22,-240,80,70},{48,-250,95,66},{-130,-180,60,52}},4,-150,110,-300,-110,.75f);
    drifts(land,-64,60,-44,46,.15f);
    drifts([](float x,float z){return land(x,z)+.02f*(-44-z);},-260,260,-300,-44,5);
    Organ fall{9.5f,18.5f,21.1f,0,face};
    fall.face=[](float x,float y){return face(x,y)-.9f;};
    fall.plan();fall.make(ice);
    icicles(V{8.5f,20.8f,face(12,20)+.4f},V{19.5f,20.8f,face(16,20)+.4f},150,5.4f,.17f,ice);
    icicles(V{20.5f,17,face(24,17)+2.3f},V{33,18,face(30,18)+2.3f},90,2.8f,.12f,ice);
    icicles(V{-1,16,face(2,16)+2.4f},V{8,17,face(6,17)+2.4f},70,2.6f,.12f,ice);
    for(int i=0;i<60;i++)
        pillow({mix(8.f,20.f,rnd()),21.1f+rnd(-.15f,.25f),face(14,21)+rnd(-2.6f,.5f)},V{rnd(.7f,1.5f),rnd(.3f,.5f),rnd(.7f,1.2f)});
    for(int i=0;i<14;i++){
        float a=rnd(0,PI),r=rnd(1,5.2f),s=rnd(.7f,1.5f);
        pillow({14+r*cosf(a)*1.25f,rnd(-.2f,.3f),face(14,0)+1.6f+r*sinf(a)*.7f},V{s*1.4f,s*.5f,s});
    }
    for(int i=0;i<620;i++){
        float x=rnd(-44,22),z=(x<pool.x-4?streamZ(x):pool.z)+rnd(-1,1)*rnd(1,8),d=wet(x,z);
        if(d<-.5f||d>3.5f)continue;
        float r=powf(rnd(),2.5f)*1.1f+.14f;
        capped({x,land(x,z)+r*.12f,z},r);
    }
    struct P{float x,z,h;};
    for(P t:{P{-17,-4,13},P{-12.5f,-7,9.5f},P{-22.5f,-6,11},P{-27,-2,8},P{-8.5f,-5,5.6f},P{-31,-9,9.5f},P{-20,16,7.5f},P{-9,18,4.6f},P{24.5f,12,5.5f},P{-36,-4,7}})
        fir({t.x,land(t.x,t.z),t.z},t.h);
    for(int i=0;i<170;i++){
        float x=rnd(-80,-2),z=rnd(-96,-16);
        fir({x,land(x,z)+(z<-44?.02f*(-44-z):0),z},rnd(4,11));
    }
    for(int i=0;i<60;i++){
        float x=rnd(-2,50),z=rnd(-30,-12);
        if(cliff(V{x,20,z})<1.2f)continue;
        fir({x,21+.7f*signedN(V{x*.15f,1,z*.15f}),z},rnd(2.5f,7));
    }
    stems(land,wet,16000,-42,24,-8,22,.8f);
    V breath=mix(stock::FOREGROUND,stock::BLUE,.4f)*.6f;
    vapor(V{pool.x,1,pool.z+1},6,1.6f,.3f,breath);
    flood(0,[](V p){return p.z>-70;});
    flight(.3f,.2f,.14f,5,80,120,1,stock::BACKGROUND*.8f);
}

// 2. Inside the glacier, looking out along the stream that cut the cave.
namespace icecave {
static const float mouth=-30;
static float axisX(float z){return 2.4f*sinf(z*.085f+.4f);}
static float brookX(float z){return axisX(z)+1.5f*sinf(z*.21f+1);}
static float wet(float x,float z){return fabsf(x-brookX(z))-(1.7f+.5f*sinf(z*.37f))-.5f*sm(-28,-50,z);}
static float land(float x,float z){
    float d=wet(x,z);
    float h=-.55f+1.1f*sm(-.4f,2.6f,d)+.16f*signedN(V{x*.5f,1,z*.5f})*sm(0,2,d);
    float out=sm(mouth+2,mouth-14,z);
    h+=out*(.03f*std::max(0.f,d)+.5f*signedN(V{x*.1f,3,z*.1f})*sm(0,8,d)+.35f);
    return h+.045f*sq(std::max(0.f,fabsf(x-axisX(z))-4.5f))*(1-out);
}
// Meltwater and wind hollow the walls into shallow bowls with sharp rims.
static float bowls(V p){
    float best=9;
    int ix=int(floorf(p.x)),iy=int(floorf(p.y)),iz=int(floorf(p.z));
    for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++){
        uint32_t h=grid(ix+a,iy+b,iz+c);
        V q={ix+a+value(h),iy+b+value(h+1),iz+c+value(h+2)};
        best=std::min(best,dot(p-q,p-q));
    }
    return best;
}
static V wall(float u,float v){
    float a=PI*(1.14f-1.28f*u),z=mix(19.f,mouth,v)+2.6f*(noise(V{u*7,1,2})-.5f)*sm(.8f,1,v);
    V d={cosf(a),sinf(a),0};
    float wide=7.4f+1.1f*sinf(z*.16f+1)+1.3f*sm(.7f,1,v),tall=6.6f+1.1f*sinf(z*.23f)+1.8f*sm(.6f,1,v);
    V p={axisX(z)+d.x*wide,d.y*tall,z};
    float r=.9f*signedN(p*.21f+one*3);
    float b=bowls(p*V{.42f,.42f,.27f}),fine=bowls(p*V{1.25f,1.25f,.8f}+one*4);
    r+=-1.25f*std::min(b,.8f)-.15f*std::min(fine,.7f)+.05f*signedN(p*3.1f);
    return p+d*(r+.5f);
}
static V glow(V p,V n){
    // Daylight soaks in from the mouth and through the thin roof near it.
    float near=expf(-std::max(0.f,p.z-mouth)/15.f);
    float crack=expf(-sq((p.z+9+.5f*(p.x-2))/3.4f))*sm(1,6,p.y);
    float s=1.05f*near+.7f*crack+.24f;
    s*=.42f+.7f*noise(p*V{.35f,.35f,.22f}+one*6)+.4f*noise(p*V{1.3f,1.3f,.6f}+one*2);
    // The bowls that face the daylight catch more of it.
    s*=std::max(.3f,.98f-.2f*n.z);
    V c=mix(stock::BLUE*V{.42f,.75f,1.05f},stock::CYAN*V{.72f,1,1.1f},sm(.1f,.85f,s));
    return mix(c,stock::FOREGROUND,.75f*sm(.8f,1.9f,s))*(s*.72f);
}
}
static void iceCave(){
    using namespace icecave;
    look3(-1.5f,46,34,V{.6f,1.75f,14.5f});
    aimSun(V{.03f,.095f,-1});
    look.lightSpan=95;bedLevel=land;iceLight=glow;look.iceBlue=.75f;look.iceDeep=mix(stock::BLUE,stock::BACKGROUND,.2f)*.55f;
    look.ambientPos=V{0,3,-42};look.ambientRange=26;look.ambientFloor=1.1f;look.ambientShade=mix(stock::BLUE,stock::FOREGROUND,.45f)*1.25f;
    look.snow=0;look.leafSnow=0;fogRate=.0025f;horizon=mix(stock::YELLOW,stock::FOREGROUND,.45f)*1.15f;haze=mix(stock::FOREGROUND,stock::BLUE,.35f)*.75f;look.exposure=1.1f;look.topPeak=.3f;look.topShade=.25f;
    look.shaft=.0009f;look.shaftNear=.3f;look.shaftFar=26;look.shaftSoft=14;look.glowGain=.55f;
    {
        const int nu=560,nv=720;
        std::vector<V> pos(size_t(nu+1)*(nv+1)),nor(pos.size());
        #pragma omp parallel for
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)pos[size_t(j)*(nu+1)+i]=wall(float(i)/nu,float(j)/nv);
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            size_t w=nu+1;
            V du=pos[j*w+std::min(nu,i+1)]-pos[j*w+std::max(0,i-1)],dv=pos[std::min(nv,j+1)*w+i]-pos[std::max(0,j-1)*w+i];
            nor[j*w+i]=norm(cross(du,dv));
        }
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            size_t w=nu+1,a=j*w+i,b=a+1,d=a+w,c=d+1;
            V n=cross(pos[b]-pos[a],pos[d]-pos[a]);
            float s=dot(n,nor[a])<0?-1:1;
            V tone=ice*(.85f+.25f*noise(pos[a]*.6f));
            geology::record(pos[a],pos[b],pos[c],nor[a]*s,nor[b]*s,nor[c]*s,tone,ICE);
            geology::record(pos[c],pos[d],pos[a],nor[c]*s,nor[d]*s,nor[a]*s,tone,ICE);
        }
        // The glacier above the mouth, so no sky light falls straight in.
        for(int i=9;i<51;i++){
            float u=i/60.f;
            V a=wall(u,1),b=wall(u+1/60.f,1);
            quad(a,b,b+V{0,16,3},a+V{0,16,3},ice*.8f,ICE);
        }
        quad(V{-40,14,mouth},V{40,14,mouth},V{40,14,40},V{-40,14,40},ice,SHADE);
        quad(V{-30,-2,mouth+7},V{30,-2,mouth+7},V{30,15,mouth+7},V{-30,15,mouth+7},ice,SHADE);
        quad(V{-14,0,30},V{14,0,30},V{14,14,30},V{-14,14,30},ice,SHADE);
        for(int i=2;i<27;i++){
            V a=wall(.16f+.68f*i/29.f,.995f),b=wall(.16f+.68f*(i+1)/29.f,.995f);
            icicles(a,b,5,rnd(.7f,2.2f),.09f,ice);
        }
    }
    field(land,-14,14,mouth-2,19,.09f,[](V p,V n,V &col){
        (void)n;
        col=mix(stoneTone(p),stock::LIGHT_FOREGROUND,.22f)*(.9f+.8f*noise(p*5));return int(CLIFF);
    });
    drifts(land,-90,90,-130,mouth-2,.5f);
    drifts([](float x,float z){return land(x,z);},-240,240,-280,-130,4);
    mountains({{-26,-215,58,25},{24,-240,62,31},{85,-220,60,34},{-95,-220,64,34}},0,-190,190,-285,-130,.9f);
    for(int i=0;i<3400;i++){
        float z=rnd(mouth-10,13),x=brookX(z)+rnd(-1,1)*rnd(1.2f,6.5f),d=wet(x,z);
        float r=powf(rnd(),4.f)*.62f+.035f;
        if(d<-.9f||(z>9&&r>.3f)||len(V{x,0,z}-V{cam.eye.x,0,cam.eye.z})<3.2f)continue;
        V p={x,land(x,z)+r*.12f,z};
        if(z<mouth-1)capped(p,r);
        else boulder(p,{r*rnd(.9f,1.4f),r*rnd(.45f,.7f),r*rnd(.8f,1.2f)},mix(stoneTone(p),stock::LIGHT_FOREGROUND,.2f)*rnd(.8f,1.5f),rnd(0,TAU),8,CLIFF,2);
        if(d<.2f&&r>.2f)ripples.push_back({V{x,0,z},r*1.2f,.12f,0,0});
    }
    for(int i=0;i<150;i++){
        float x=rnd(-60,60),z=rnd(-125,-46);
        if(wet(x,z)<5+.05f*(-46-z))continue;
        fir({x,land(x,z),z},rnd(4,10));
    }
    flood(0,[](V p){return p.z>-70;});
    flight(.52f,.36f,.05f,3,70,90,.5f,stock::BACKGROUND*.7f);
}

// A block of glacier ice, cut by flat breaks.
static void berg(V p,V r,int facets=15,int nu=72,bool block=false){
    std::vector<V> n(facets);std::vector<float> d(facets);
    for(int i=0;i<facets;i++){
        float y=1-2*(i+.5f)/facets,a=i*2.399963f+rnd(-.4f,.4f);
        n[i]=norm(V{cosf(a)*sqrtf(1-y*y),y+rnd(-.2f,.2f),sinf(a)*sqrtf(1-y*y)});
        d[i]=rnd(.62f,1.05f);
        if(block){
            // Upright faces all round and a broken, slightly tilted top.
            a=TAU*(i+rnd(-.3f,.3f))/(facets-3);
            n[i]=i<facets-3?norm(V{cosf(a),rnd(-.1f,.16f),sinf(a)}):norm(V{rnd(-.4f,.4f),1,rnd(-.4f,.5f)});
            d[i]=i<facets-3?rnd(.72f,1.f):rnd(.86f,1.1f);
        }
    }
    int nv=nu/2;
    float salt=rnd(0,90);
    auto at=[&](int i,int j){
        float a=TAU*(i%nu)/nu,b=PI*(float(j)/nv-.5f);
        V q={cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b)};
        // A soft minimum over the breaks keeps their edges slightly worn.
        float s=0;
        for(int k=0;k<facets;k++){float c=dot(q,n[k]);if(c>.05f)s+=powf(c/d[k],48);}
        float t=powf(std::max(s,1.e-9f),-1/48.f);
        t*=1+.045f*signedN(q*3.1f+one*salt)+.022f*signedN(q*V{9,4,9}+one*salt)+.008f*signedN(q*V{25,9,25}+one*salt);
        return p+q*r*t;
    };
    std::vector<V> pos(size_t(nu+1)*(nv+1)),nor(pos.size());
    size_t w=nu+1;
    for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)pos[j*w+i]=at(i,j);
    for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
        V du=pos[j*w+(i+1)%nu]-pos[j*w+(i+nu-1)%nu],dv=pos[std::min(nv,j+1)*w+i]-pos[std::max(0,j-1)*w+i];
        V m=cross(dv,du);
        nor[j*w+i]=dot(m,m)<1.e-12f?norm(pos[j*w+i]-p):norm(m);
        if(dot(nor[j*w+i],pos[j*w+i]-p)<0)nor[j*w+i]=-nor[j*w+i];
    }
    V tone=ice*rnd(.86f,1.05f);
    for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
        size_t a=j*w+i,b=a+1,d2=a+w,c=d2+1;
        auto put=[&](size_t x,size_t y,size_t z){
            if(dot(cross(pos[y]-pos[x],pos[z]-pos[x]),nor[x])<0)std::swap(y,z);
            geology::record(pos[x],pos[y],pos[z],nor[x],nor[y],nor[z],tone,ICE);
        };
        put(a,b,c);put(c,d2,a);
    }
}

// 3. The glacier's front, breaking into its lake at sunrise.
namespace glacierlake {
static float front(float x){return -46+5*sinf(x*.045f+1)+3*signedN(V{x*.09f,2,1});}
static float shore(float x,float z){return std::min({z-13-.35f*(x+6)+2.2f*signedN(V{x*.17f,1,z*.17f}),60.f});}
static float land(float x,float z){
    float d=shore(x,z);
    float h=-1.2f+1.9f*sm(-2,3,d)+.05f*std::max(0.f,d-2)+.35f*signedN(V{x*.22f,2,z*.22f})*sm(-1,4,d);
    float side=std::max(sm(52,74,fabsf(x+4)-.12f*(z+46)),0.f);
    return h+side*(9+4*signedN(V{x*.05f,3,z*.05f}));
}
}
static void glacierLake(){
    using namespace glacierlake;
    look3(4,56,52,V{0,9.5f,40});
    aimSun(V{.72f,.2f,-.12f});sunX=1.08f;sunY=.34f;
    key=mix(stock::ORANGE,stock::YELLOW,.45f)*2.7f;
    dome=mix(stock::BLUE,stock::MAGENTA,.2f)*.62f;
    zenith=mix(stock::BLUE,stock::BACKGROUND,.35f)*.72f;horizon=mix(stock::ORANGE,stock::MAGENTA,.35f)*.72f;
    haze=mix(stock::BLUE,stock::MAGENTA,.35f)*.5f;
    look.glow=mix(stock::ORANGE,stock::YELLOW,.3f);look.glowGain=.5f;
    cloudCount=16;cloudY0=20;cloudY1=27;cloudTop=mix(stock::ORANGE,stock::FOREGROUND,.4f);
    look.lightSpan=170;look.iceBlue=.85f;look.iceDeep=mix(stock::BLUE,stock::CYAN,.55f)*V{.36f,.62f,.8f};
    // Old ice glows blue from inside, most of all low in the wall and in its clefts.
    iceLight=[](V p,V n){return mix(stock::BLUE,stock::CYAN,.5f)*V{.45f,.9f,1.15f}*((.10f+.16f*sm(11,0,p.y))*(1-.6f*sat(n.y))*(.5f+noise(p*V{.3f,.15f,.3f})));};
    look.snow=.75f;bedLevel=land;look.swell=.8f;look.exposure=.95f;
    look.waterBody=mix(stock::BLUE,stock::CYAN,.4f)*.16f;
    // Rows of tall blocks, higher and more broken towards the front.
    for(int k=0;k<17;k++)for(int i=0;i<44;i++){
        float x=-74+3.45f*(i+.5f*(k&1))+rnd(-.9f,.9f),z=front(x)-k*3.3f+rnd(-1,1);
        if(fabsf(x+4)-.12f*(z+46)>62)continue;
        float top=11.5f+3.5f*signedN(V{x*.07f,1,z*.07f})+rnd(-2.4f,1.8f)*sm(9,0,k)+.42f*k;
        if(k==0)top*=rnd(.35f,1);
        berg({x,top*.3f,z},V{rnd(2.1f,3.5f),top*.72f,rnd(2.1f,3.3f)},9+ri(3),k<4?84:40,true);
    }
    drifts([](float x,float z){return 15+.17f*(-98-z)+1.4f*signedN(V{x*.08f,1,z*.08f})+1.1f*sinf(z*.55f+2*signedN(V{x*.06f,3,2}));},-90,90,-190,-97,.9f);
    mountains({{-62,-205,70,50},{58,-215,74,56},{-2,-280,90,60},{140,-220,70,50},{-140,-220,76,52}},6,-180,180,-330,-110,.75f);
    drifts(land,-110,110,-100,46,.4f);
    struct B{float x,z,rx,ry;};
    for(B b:{B{-17,-13,5.4f,4.6f},B{15,-22,6.4f,4.2f},B{27,-9,3.4f,2.4f},B{-31,-25,4.4f,3.4f},B{3,-6,1.9f,1.1f},B{-5,-30,3,2},B{37,-28,4,3.6f}})
        berg({b.x,b.ry*.22f,b.z},V{b.rx,b.ry,b.rx*rnd(.7f,.95f)},12,150);
    for(int i=0;i<330;i++){
        float x=rnd(-50,50),z=rnd(-42,14);
        if(shore(x,z)>-1.2f)continue;
        float s=.16f+1.1f*powf(rnd(),4);
        if(noise(V{x*.09f,4,z*.13f})<.42f)continue;
        berg({x,s*.05f,z},V{s*1.3f,s*.42f,s},11,s>.5f?40:20);
    }
    for(int i=0;i<420;i++){
        float x=rnd(-36,40),z=rnd(4,32),d=shore(x,z);
        if(d<-1||d>5)continue;
        float r=powf(rnd(),2.8f)*1.f+.1f;
        capped({x,land(x,z)+r*.1f,z},r);
    }
    stems(land,shore,3000,-34,34,8,32,.6f);
    flood(0,[](V p){return p.z>-110&&p.y<24;});
    flight(.42f,.27f,.12f,6,70,95,.8f,stock::BACKGROUND*.8f);
}

// 4. A frozen lake: clear black ice, its cracks running to the far shore.
namespace clearice {
static float shore(float x,float z){
    float far=-34-z+4*signedN(V{x*.06f,2,1}),right=x-14-.42f*(16-z)+2.4f*signedN(V{x*.1f,4,z*.16f});
    return std::max(far,right);
}
static float land(float x,float z){
    float d=shore(x,z);
    return -.9f+1.5f*sm(-1.4f,2.6f,d)+.09f*std::max(0.f,d-2)+.7f*signedN(V{x*.12f,2,z*.12f})*sm(0,6,d);
}
}
static void clearIce(){
    using namespace clearice;
    look3(5.5f,54,40,V{-1,2.5f,22});
    aimSun(V{-.33f,.19f,-.9f});
    key=mix(stock::YELLOW,stock::ORANGE,.3f)*2.7f;
    horizon=mix(stock::YELLOW,stock::BLUE,.45f)*.8f;
    look.frozen=1;look.lakeSnow=.3f;look.fresnel=.06f;look.lightSpan=120;look.skyMirror=.85f;
    look.waterBody=mix(stock::BLUE,stock::CYAN,.3f)*.05f;look.exposure=1.12f;
    look.lowFog=.0012f;look.lowFogY=0;look.lowFogScale=2.5f;fogRate=.0024f;haze=mix(stock::BLUE,stock::BACKGROUND,.35f)*.6f;look.lowFogCol=mix(stock::YELLOW,stock::FOREGROUND,.5f)*.55f;look.glowGain=.75f;look.sunDisk=.9f;
    cloudCount=0;
    mountains({{-46,-150,60,50},{10,-185,84,78},{78,-160,66,56},{-120,-175,70,52}},2,-160,160,-250,-72,.75f);
    drifts(land,-80,80,-74,24,.16f);
    drifts([](float x,float z){return land(x,z);},-240,240,-260,-74,4);
    for(int i=0;i<240;i++){
        float x=rnd(-70,70),z=rnd(-72,10),d=shore(x,z);
        if(d<3.2f||len(V{x-cam.eye.x,0,z-cam.eye.z})<15)continue;
        fir({x,land(x,z),z},rnd(3,11)*(d<7?.6f:1));
    }
    for(int i=0;i<340;i++){
        float x=rnd(-46,40),z=rnd(-42,18),d=shore(x,z);
        if(d<-.8f||d>4)continue;
        float r=powf(rnd(),2.6f)*1.2f+.12f;
        capped({x,land(x,z)+r*.1f,z},r);
    }
    capped({-10.5f,.02f,3.5f},1.15f,.6f,3);capped({-12.4f,-.05f,4.6f},.6f,.5f,3);capped({-8.9f,-.04f,4.9f},.34f,.5f,3);
    stems(land,shore,9000,-40,40,-40,20,.8f);
    flood(0,[](V p){return p.z>-200;});
    flight(.6f,.26f,.1f,4,60,80,.6f,stock::BACKGROUND*.8f);
}

// 5. A brook under laden firs, still running between its frozen edges.
namespace snowbrook {
struct Weir{float z,drop;};
static const Weir weirs[]={{-21,1.3f},{-5.5f,2.1f}};
static float course(float z){return 1.6f*sinf(z*.13f+.4f)+.9f*sinf(z*.31f);}
static float level(float z){float y=3.4f;for(Weir w:weirs)if(z>w.z)y-=w.drop;return y;}
static float width(float z){return 2.9f+.6f*sinf(z*.4f+1)+.9f*expf(-sq((z+2.5f)/2.6f));}
static float wet(float x,float z){return fabsf(x-course(z))-width(z);}
static float land(float x,float z){
    float bed=3.4f,bank=3.4f;
    for(Weir w:weirs){bed-=w.drop*sm(w.z,w.z+.5f,z);bank-=w.drop*sm(w.z-1.5f,w.z+4.5f,z);}
    float d=wet(x,z);
    float in=bed-.55f*sm(.2f,-1.2f,d);
    float up=bank+.75f*sm(-.1f,1.1f,d)+.13f*std::max(0.f,d-1)+.55f*signedN(V{x*.2f,3,z*.2f})*sm(.5f,4,d)+.16f*signedN(V{x*.7f,5,z*.7f})*sm(.3f,2,d);
    return mix(in,up,sm(-.15f,.5f,d))+.02f*std::max(0.f,-30-z);
}
static bool holds(V q){return fabsf(level(q.z)-q.y)<.05f&&land(q.x,q.z)<q.y;}
}
static void snowBrook(){
    using namespace snowbrook;
    look3(4.5f,42,34,V{.4f,4.6f,19});
    aimSun(V{.72f,.46f,-.38f});
    bedLevel=land;look.pebbles=.8f;look.sunBed=.6f;look.murk=.8f;look.exposure=.76f;look.lightSpan=80;
    look.shaft=.0007f;look.shaftNear=.45f;look.shaftFar=40;look.fineNeedles=true;look.leafGlow=.12f;look.glowGain=.6f;
    look.mossTint=mix(stock::FOREGROUND,stock::BLUE,.4f)*.5f;
    look.waterBody=mix(stock::BLUE,stock::GREEN,.2f)*.12f;
    haze=mix(stock::BLUE,stock::FOREGROUND,.5f)*.62f;fogRate=.011f;
    drifts(land,-34,34,-60,17,.13f);
    drifts([](float x,float z){return land(x,z);},-120,120,-160,-60,2);
    for(Weir w:weirs){
        float cx=course(w.z),y=level(w.z-1),hw=width(w.z);
        for(int k=0;k<4;k++)for(int j=0;j<4;j++){
            V p={cx+(j-1.5f)*hw*.6f+rnd(-.2f,.2f),y-.4f-k*w.drop/4.2f,w.z-.6f-k*.1f+rnd(-.1f,.1f)};
            boulder(p,{hw*rnd(.36f,.5f),w.drop/7+.12f,rnd(.7f,1)},stoneTone(p)*rnd(.55f,.95f),rnd(-.15f,.15f),8,CLIFF,2);
        }
        for(float s:{-1.f,1.f})for(int k=0;k<9;k++){
            float f=k/8.f,r=rnd(.5f,1.15f);
            capped({cx+s*(hw+.2f+rnd(0,1)+f*.5f),y-w.drop*(1-f)+rnd(-.1f,.3f),w.z+rnd(-.6f,.5f)+(1-f)*.5f},r,rnd(.45f,.62f),3);
        }
        // Ice hangs on both sides of the running water.
        for(float s:{-1.f,1.f}){
            float a=cx+s*(hw*.62f),b=cx+s*(hw+.9f);
            icicles(V{a,y+.02f,w.z+.42f},V{b,y+.25f,w.z+.55f},46,w.drop*.95f,.075f,ice);
            icicles(V{a,y-.1f,w.z+.3f},V{b,y+.1f,w.z+.35f},30,w.drop*.8f,.1f,ice);
        }
    }
    for(int i=0;i<210;i++){
        float z=rnd(-44,11),x=course(z)+rnd(-1,1)*(width(z)+rnd(0,2.2f)),d=wet(x,z);
        float r=powf(rnd(),2.8f)*.72f+.1f;
        if(len(V{x-cam.eye.x,0,z-cam.eye.z})<10.5f||(d<-.8f&&r<.35f)||fabsf(z+4)<2.2f)continue;
        float y=std::max(land(x,z),level(z)-r*.25f);
        capped({x,y+r*.2f,z},r,rnd(.62f,.9f),2);
        if(d<.2f)ripples.push_back({V{x,level(z),z},r*1.35f,.4f,0,.2f});
    }
    // Shelves of ice reach out from the banks over the slow water.
    for(int i=0;i<230;i++){
        float z=rnd(-40,14),s=rnd()<.5f?-1:1,x=course(z)+s*(width(z)+rnd(-.35f,.25f));
        if(fabsf(z+4)<2.6f||fabsf(z+20)<1.6f)continue;
        pillow({x,level(z)+.04f,z},V{rnd(.5f,1.1f),rnd(.05f,.1f),rnd(.6f,1.5f)});
    }
    struct P{float x,z,h;};
    for(P t:{P{-13.5f,-3,13},P{16.5f,2,14.5f},P{-7.5f,-9,10},P{11.5f,-15,9},P{-13.5f,-4,15},P{19,-9,16},P{7.4f,5.f,3.2f},P{-6.8f,7.2f,2.6f},P{-5.6f,-17,8},P{6.4f,-22,9}})
        fir({t.x,land(t.x,t.z),t.z},t.h);
    look.fineNeedles=false;
    // Leave the sun a way in to the brook.
    auto shades=[](float x,float z,float h){
        V flat=norm(V{-sun.x,0,-sun.z});
        float reach=h*hypotf(sun.x,sun.z)/sun.y;
        for(float q:{-22.f,-16.f,-10.f,-5.f,0.f,5.f,10.f}){
            V d={course(q)-x,0,q-z};
            float t=std::clamp(dot(d,flat),0.f,reach);
            if(len(d-flat*t)<2.2f+.18f*h*(1-t/reach))return true;
        }
        return false;
    };
    for(int i=0;i<330;i++){
        float z=rnd(-120,-10),x=rnd(-1,1)*(.6f*(cam.eye.z-z)*cam.span/cam.dist+8);
        float h=rnd(6,17);
        if(wet(x,z)<3.4f+.02f*(-10-z)||shades(x,z,h))continue;
        fir({x,land(x,z),z},h);
    }
    stems(land,wet,9000,-14,14,-20,14,.75f);
    for(int i=1;i>=0;i--){
        Weir w=weirs[i];
        waterGrain=i?1.3f:1.8f;sillStones=.6f;
        V lip={course(w.z),level(w.z-1)-.03f,w.z+.05f};
        V foot=spill(lip,i?1.f:.8f,w.drop,rock,.4f,7);
        falls_detail::fountain(foot+Y*.05f,2.2f,.9f,260);
        ripples.push_back({foot+Z*.3f,1.3f,1.1f,.8f,0});
        vapor(foot+Y*.3f,1.9f,.6f,.3f,stock::FOREGROUND*(dome*.9f+key*.2f));
    }
    const float ends[]={-60,-21,-5.5f,19};
    for(int i=0;i<3;i++){
        float z0=ends[i],z1=ends[i+1],mid=.5f*(z0+z1);
        pond(V{course(mid),level(mid),mid},7,.5f*(z1-z0),holds,[=](V p){return fabsf(p.x-course(p.z))<11&&p.z<z1+1&&p.z>z0-14&&p.y<17;});
    }
    flight(.5f,.2f,.1f,3,40,60,.4f,stock::BACKGROUND*.8f);
}

// 6. Northern lights over the same valley, mirrored in the open lake.
namespace nightvalley {
static float shore(float x,float z){
    float near=z-15+.22f*x+2*signedN(V{x*.15f,1,z*.15f}),far=-30-z-.1f*x+3*signedN(V{x*.08f,5,2});
    return std::max({near,far,fabsf(x)-46+3*signedN(V{1,2,z*.1f})});
}
static float land(float x,float z){
    float d=shore(x,z);
    return -.9f+1.6f*sm(-1.6f,2.4f,d)+.07f*std::max(0.f,d-2)+.6f*signedN(V{x*.12f,2,z*.12f})*sm(0,6,d);
}
static float face(float x,float y){return -36+.05f*sq(x+27)*.4f-.12f*(17-y);}
static float cliff(V p){
    float n=1.7f*signedN(p*.13f)+.8f*signedN(p*.35f+one*2);
    return std::min({face(p.x,p.y)+n-p.z-3.2f*sm(-32.5f,-30.5f,p.x)*sm(-22.f,-24.f,p.x),16+1.2f*signedN(V{p.x*.12f,1,p.z*.12f})-p.y-.25f*std::max(0.f,p.x+20),-12-p.x+n});
}
}
static void tent(V p,float s,float turn){
    V a=axis(turn),b=axis(turn+PI*.5f);
    V cloth=mix(stock::ORANGE,stock::YELLOW,.35f);
    auto q=[&](float u,float y,float v){return p+a*(u*s)+Y*(y*s)+b*(v*s);};
    const int n=36;
    for(int side:{-1,1})for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        auto at=[&](int i2,int j2){
            float u=float(i2)/n*2-1,t=float(j2)/n;
            float sag=.05f*sinf(PI*t)*(1-.4f*u*u);
            return q(u*1.15f,.98f*(1-t)-sag*.5f,side*(.86f*t-sag));
        };
        float t=(j+.5f)/n,u=(i+.5f)/n*2-1;
        float warm=.55f+1.5f*expf(-(sq(u*1.1f)+sq((t-.75f)*1.7f))*1.6f);
        quad(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),cloth*(warm*.62f),GLOW);
    }
    for(float e:{-1.f,1.f}){
        V top=q(e*1.15f,.98f,0),l=q(e*1.15f,0,-.86f),r=q(e*1.15f,0,.86f),m=q(e*1.15f,0,0);
        tri(top,l,m,cloth*.55f,GLOW);tri(top,m,r,cloth*.8f,GLOW);
        tube(top-Y*.02f*s,top+Y*.09f*s,.012f*s,.012f*s,5,stock::BROWN*.4f,WOOD);
    }
    for(int side:{-1,1})for(float e:{-1.f,1.f})
        tube(q(e*1.15f,.98f,0),q(e*1.75f,0,side*.9f),.006f*s,.006f*s,4,stock::MUTED,WOOD);
    point(p+Y*(.7f*s)+Z*(1.1f*s),cloth*1.5f,7*s);
}
static void northernLights(){
    using namespace nightvalley;
    look3(-3.5f,58,46,V{0,4.6f,36});
    aimSun(V{.35f,.55f,.45f});   // the moon, high behind the viewer
    key=mix(stock::BLUE,stock::FOREGROUND,.5f)*.42f;
    dome=mix(stock::GREEN,stock::CYAN,.6f)*.17f;
    bounce=mix(stock::CYAN,stock::BLUE,.5f)*.08f;
    zenith=mix(stock::DARKER_BACKGROUND,stock::BLUE,.05f)*.75f;horizon=mix(stock::BACKGROUND,stock::CYAN,.12f)*1.15f;
    haze=mix(stock::BACKGROUND,stock::CYAN,.2f)*.8f;
    look.glowGain=0;look.sunDisk=0;look.aurora=1.25f;look.auroraY=.37f;look.stars=1.3f;look.skyWisps=.05f;
    look.exposure=.78f;look.topPeak=.6f;look.topShade=.3f;look.lightSpan=130;look.sparkle=.5f;
    look.waterBody=stock::BLUE*.02f;look.skyMirror=.8f;look.swell=.7f;look.fresnel=.3f;
    bedLevel=land;cloudCount=0;
    mountains({{-62,-150,62,32},{6,-200,86,40},{72,-165,64,34},{130,-190,66,36},{-130,-180,66,38}},1,-170,170,-260,-62,.75f);
    drifts(land,-74,74,-64,38,.16f);
    drifts([](float x,float z){return land(x,z);},-240,240,-260,-64,4);
    Massif wall=cliffs(cliff,{-60,-2,-60},{-6,20,-28},2.4f);
    wall.ledgeTrees=.06f;wall.make();
    Organ fall{-31,-23.5f,16.4f,.2f,{},1.5f,19,10};
    fall.face=[](float x,float y){return face(x,y)-.7f;};
    fall.plan(.7f);fall.make(ice);
    icicles(V{-32,16.2f,face(-29,16)+1.6f},V{-22.5f,16.2f,face(-25,16)+1.6f},110,4,.14f,ice);
    for(int i=0;i<40;i++)pillow({rnd(-32,-22),16.4f+rnd(-.1f,.3f),face(-27,16)+rnd(-1.8f,.9f)},V{rnd(.7f,1.4f),rnd(.3f,.5f),rnd(.7f,1.1f)});
    for(int i=0;i<210;i++){
        float x=rnd(-62,66),z=rnd(-62,24),d=shore(x,z);
        if(d<2.6f||cliff(V{x,3,z})>-1.5f||(x>-35&&x<-20&&z<-20)||(z>0&&fabsf(x)<17)||len(V{x-cam.eye.x,0,z-cam.eye.z})<17)continue;
        fir({x,land(x,z),z},rnd(4,11));
    }
    fir({-16.5f,land(-16.5f,17),17},9.5f);fir({-20,land(-20,13),13},7);fir({19,land(19,14),14},11);fir({22.5f,land(22.5f,18),18},8);
    for(int i=0;i<330;i++){
        float x=rnd(-44,44),z=rnd(-36,26),d=shore(x,z);
        if(d<-1||d>4)continue;
        float r=powf(rnd(),2.6f)*1.1f+.12f;
        capped({x,land(x,z)+r*.1f,z},r);
    }
    V camp={-1.2f,0,17.8f};camp.y=land(camp.x,camp.z);
    tent(camp,1.05f,-1.15f);
    stems(land,shore,4000,-30,30,8,26,.6f);
    flood(0,[](V p){return p.z>-240;});
}

static void compose(){
    world();
    switch(scene){
    case 2: iceCave();break;
    case 3: glacierLake();break;
    case 4: clearIce();break;
    case 5: snowBrook();break;
    case 6: northernLights();break;
    default: frozenFall();break;
    }
}
} // namespace icefall
static void compose(){icefall::compose();}
