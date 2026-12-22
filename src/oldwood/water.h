// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace falls_detail {

// A fall can also be built frozen: the same strands, cast in ice.
static int jetMat=FOAM;
// Colour of the ledges a fall strikes; black selects the default grey.
static V ledgeTone{};
// How much the thin sheet tears open as it falls, showing the rock behind.
static float tear=0;
// Scales the number of loose filaments and droplets round each chute.
static float fray=1;
// A short fall runs through the life of a long one in less time: it is
// white and broken before it lands.
static float ageScale=1;
// Height of a small fall. Its strands bend, break and fray in proportion to
// it; zero leaves them at the size of the great fall.
static float stature=0;

// The surveyed edge of the rock sill is also the first row of the falling
// water mesh. Within each notch the current has its own speed and direction.
static V sill(float x) {
    float z=.167f*signedN({x*1.77f,7,2})+.038f*sinf(x*8.83f)-.041f*x*x;
    float y=.057f*signedN({x*3,8,4})+.013f*sinf(x*21.8f);
    return cataract+V{x,y,z};
}

// A bead occupies part of the shutter interval along its ballistic path.
// Use a short elliptical footprint, keeping the tips round at the silhouette.
static float dropScale=1;   // droplets shrink with a small fall seen close
static void bead(V p,V velocity,float radius,V color) {
    radius*=dropScale;
    V along=norm(X*velocity.x+cam.up*dot(velocity,cam.up));
    V u=norm(cross(along,cam.forward))*radius;
    V v=along*(radius*(1.15f+std::min(2.1f,len(velocity)*.09f)));
    V last=p+u;
    for(int j=1;j<=8;j++){
        float a=j*TAU/8;
        V next=p+u*cosf(a)+v*sinf(a);
        tri(p,last,next,color,FOAM);
        last=next;
    }
}

struct Jet {
    V source;
    float width,across,forward,duration,phase;
    bool tributary;
    V at(float t,float u)const {
        V p=tributary?source+X*(u*width):sill(source.x-cataract.x+u*width);
        float angle=phase+u*1.81f;
        float curl=signedN({u*3.3f,t*6.8f,phase});
        float flutter=signedN({u*15.f,t*15.f,phase});
        // The narrow neck accelerates and then aerates. Eddies thrown
        // from both banks pull the sides into separate fingers.
        float neck=sm(0,.27f,t);
        float spread=width*u*(-.24f*neck+.19f*t*t);
        float drag=1-.24f*t;
        float x=across*t+1.46f*t*t+spread
                +neck*(.083f*sinf(phase+t*7)+.033f*curl)
                +t*(.19f*sinf(angle+3*t)+.116f*curl+.032f*flutter);
        float z=forward*drag*t+neck*(.118f*cosf(4*angle+t*6)+.058f*curl)
                +t*(.28f*curl+.039f*flutter);
        float drop=.51f*t+15.7f*t*t;
        x+=waterSway*sm(.4f,3.f,drop)*(.11f*sinf(phase*3+u*2.9f+drop*.62f)+.05f*sinf(phase+u*7.3f+drop*1.47f));
        if(stature>0){
            float d=drop/stature,g=sm(.03f,.3f,d);
            x+=g*stature*(.017f*sinf(phase*3+u*2.9f+d*9)+.008f*sinf(phase*5+u*7.3f+d*21));
        }
        return p+V{x,-drop,z};
    }
    // This colour travels along a strand. The deeply folded core is cool
    // and dark. Air entrained in the outer water scatters more sky light.
    V tint(float t,float u)const {
        float side=u+.077f*sinf(phase+t*9);
        V q={side*5.71f/waterGrain,phase,t*14.3f/waterGrain};
        float fine=signedN(q*V{5,1,1.7f});
        float vein=signedN(q)+.41f*fine;
        float edge=sm(.44f,1,fabsf(u));
        float band=sm(.11f,.71f,vein+.26f*edge);
        float ta=t*ageScale;
        float churn=sm(.155f,1.13f,ta)*.59f+.15f*sm(.135f,0,ta);
        float air=sat(.09f+.43f*edge+.49f*band+churn+(tributary?.15f:0));
        V tint=mix(WDEEP*.24f,mix(WDEEP,WLIGHT,.62f),air);
        return tint*std::max(.38f,.75f+.22f*vein+.35f*band+.14f*edge);
    }
    void body()const {
        // Enough columns to carry the colour of every vein, however narrow the chute.
        int n=std::max(96,int(2*width/.013f)),m=std::max(48,int(duration*113));
        std::vector<V> last(n+1);
        for(int j=0;j<=m;j++){
            V prev{},old{};
            for(int i=0;i<=n;i++){
                float u=2.f*i/n-1.f;
                float t=duration*j/m;
                float s=sm(.02f,.32f,t);
                // Time-of-flight varies at the tail where the stream breaks
                // up, well below the point where it meets its splash cloud.
                if(duration>1)t*=1+.095f*sm(.81f,1.09f,t)*signedN({u*19,phase,5});
                float fray=.084f*signedN({t*24,phase,u})+.034f*signedN({t*48,phase,u*3});
                float strand=u+fray*s*sq(u)*u;
                V p=at(t,strand);
                if(j&&i){
                    float hole=signedN({strand*4.3f+phase,t*5.1f,phase*3})+.5f*signedN({strand*11,t*13,phase});
                    float k=tear*sm(.06f,.55f,t)*sm(.3f,.12f,width);
                    if(k<=0||hole>-1.25f+1.9f*k)quad(old,last[i],p,prev,tint(t,strand),jetMat);
                }
                old=last[i];last[i]=prev=p;
            }
        }
    }
    void filaments(int count)const {
        // On a small fall the strands are cut to its height, not to the clock.
        float cut=stature>0?1/ageScale:1,part=stature>0?std::clamp(stature/13,.03f,1.f):1;
        for(int i=0;i<count;i++){
            bool outer=ri(3)==0;
            float u=outer?rnd(.81f,1.09f)*(ri(2)?1:-1):rnd(-.99f,.99f);
            float a=rnd(0,duration*.96f);
            float b=std::min(duration,a+rnd(.016f,.194f)*cut/(1+1.84f*a));
            float w=rnd(.0022f,.023f)*(outer?.69f:1)*waterGrain/sqrtf(ageScale);
            float phase0=rnd(0,TAU),distance=rnd(.02f,.27f)*part;
            float drift=rnd(-.05f,.05f)+(outer?u*rnd(.02f,.29f):0);
            drift*=part;
            float base=rnd(.43f,1.31f);
            V tone=mix(WDEEP,WLIGHT,rnd(.13f,.84f))*base;
            auto pointAt=[&](float f) {
                float t=mix(a,b,f),wave=sinf(f*7/ageScale+phase0)/ageScale;
                V p=at(t,u+.044f*wave);
                float bend=stature>0?.006f*stature*sinf(f*8+phase0)*sm(0,.4f,f):0;
                return p+V{drift*f+bend+.014f*wave,.014f*wave,distance*(.39f+f*.61f)}
                        *sm(0,.093f,t);
            };
            V prev=pointAt(0),lw{};
            for(int j=1;j<=14;j++){
                float f=j/14.f;
                V p=pointAt(f);
                V r=X*(w*sinf(f*PI)*(.89f+.29f*cosf(12*f+phase0)));
                quad(prev-lw,prev+lw,p+r,p-r,tone*(.7f+.42f*sinf(f*PI)),jetMat);
                prev=p;lw=r;
            }
            if(outer&&i%2&&jetMat==FOAM){
                V v=(pointAt(1)-pointAt(.85f))/std::max(.012f,(b-a)*.15f);
                for(int j=0;j<5;j++){
                    float f=rnd(.0006f,.023f);
                    V p=prev+v*f-Y*(15.7f*f*f)+X*rnd(-.026f,.026f);
                    bead(p,v,rnd(.0023f,.011f),tone*rnd(.71f,1.17f));
                }
            }
        }
    }
    void run()const {
        body();
        filaments(int((91+(width+.19f)*750*duration)*fray*(stature>0?ageScale:sqrtf(ageScale))));
        // A displaced packet of droplets inherits almost the same velocity.
        // Clustering leaves large, transparent gaps between fans of spray.
        for(int i=0;jetMat==FOAM&&i<int((41+(width+.11f)*171*duration)*fray);i++){
            float u=(ri(2)?1:-1)*rnd(.74f,1.04f);
            float t=duration*rnd(.016f,.91f);
            V p=at(t,u);
            V velocity=(at(t+.004f,u)-p)/.004f;
            V thrown=V{u*rnd(.14f,2.7f),rnd(-.42f,.69f),rnd(-.6f,1.82f)}*(stature>0?std::clamp(stature/8,.1f,1.f):1);
            V color=mix(WDEEP,WLIGHT,rnd())*rnd(.38f,1.53f);
            for(int j=0;j<13;j++){
                float life=rnd(.004f,.16f);
                V v=velocity+thrown+axis(rnd(0,TAU))*rnd(0,.69f);
                V atTime=p+v*life-Y*(15.7f*sq(life));
                bead(atTime,v,rnd(.0017f,.009f),color*rnd(.71f,1.28f));
            }
        }
    }
};

// Arcs of diverted water at a sill or point of impact. Beyond the breakup
// time each ribbon separates into a fan of ballistic droplets.
static void fountain(V center,float reach,float span,int count) {
    for(int i=0;i<count;i++){
        float t=rnd(-1.f,1.f);
        float rheave=sm(.38f,.47f,span);
        V start=center+V{span*t,rnd(-.074f,.092f)+rheave*(.098f*sinf(9*t)-.072f),
                         span*rnd(-.4f,.68f)};
        V direction=axis(rnd(-.75f,PI+.75f));
        float lift=rnd(.2f,1.0f)*(1-.52f*fabsf(t));
        V velocity=(direction*rnd(.22f,.94f)+Y*lift)*reach;
        float duration=velocity.y/15.7f;
        float split=duration*rnd(.14f,1.08f);
        V tone=mix(WLIGHT,WDEEP,rnd(.1f,.61f))*rnd(.69f,1.67f);
        V last=start,edge{};
        float r=rnd(.0031f,.0197f);
        for(int j=1;j<=10;j++){
            float f=j/10.f;
            float s=split*f;
            V p=start+velocity*s-Y*(15.7f*s*s);
            V width=norm(cross(p-last,Z))*(r*sinf(PI*f));
            quad(last-edge,last+edge,p+width,p-width,tone,FOAM);
            last=p;edge=width;
        }
        for(int k=0;k<8;k++){
            float s=split+rnd(.003f,.187f);
            V v=velocity+axis(rnd(0,TAU))*(reach*rnd(.013f,.083f));
            bead(start+v*s-Y*(15.7f*s*s),v-Y*(31.4f*s),rnd(.002f,.012f),tone);
        }
    }
}

// Cantilevered, stacked beds beneath the two flanking chutes. Side streams
// divide again at the toe of the ledge and rejoin the main spray further down.
static void ledge(V impact,float sign) {
    V stone=dot(ledgeTone,one)>0?ledgeTone*.8f:mix(MUTED,BROWN,.18f)*.77f;
    for(int j=0;j<3;j++){
        V p=impact+V{sign*.29f,-1.42f+.389f*j,-2.3f+.23f*j};
        boulder(p,{1.18f+.16f*j,.49f,2.63f},stone*rnd(.63f,1.2f),sign*.069f,9);
    }
    for(int j=0;j<12;j++){
        V p=impact+V{sign*rnd(-.47f,1.5f),rnd(-1.79f,-.66f),rnd(-1.37f,-.4f)};
        boulder(p,{rnd(.19f,.6f),rnd(.28f,.82f),rnd(.26f,.74f)},stone*rnd(.51f,1.4f),rnd(-.46f,.46f),7);
    }
    boulder(impact-Y*.32f,{.85f,.318f,.64f},stone,.137f,10);
    for(int j=0;j<21;j++){
        V p=impact+V{rnd(-.79f,.84f),-.176f,rnd(-.53f,.45f)};
        float r=rnd(.061f,.194f);
        boulder(p,{r,r,r*1.2f},stone*rnd(.68f,1.14f),rnd(0,TAU),6);
    }
    fountain(impact+Z*.31f,5.93f,.48f,397);
    fountain(impact+Z*.52f,3.87f,.61f,234);
    for(int j=0;j<6;j++){
        float offset=(j-2.5f)*.238f+.083f*sinf(4.3f*j+sign);
        V p=impact+X*offset+Z*(.47f+.089f*cosf(j*4+sign))-Y*.07f;
        float r=j==2?.197f:j==4?.146f:rnd(.031f,.078f);
        // A shallower, fast radial run over the rock joins each
        // secondary fall to the point where its parent stream lands.
        auto skim=[&](float t,float u){
            V origin=impact+X*(.23f*offset);
            return mix(origin,p,t)+Y*((.087f+.021f*sinf(11*u))*sinf(PI*t))
                +X*(r*u*mix(.54f,1.f,t));
        };
        for(int k=0;k<10;k++)for(int i=0;i<12;i++){
            float t=k*.1f,u=i/6.f-1.f,v=(i+1)/6.f-1.f;
            V tint=mix(WDEEP,WLIGHT,.36f+.24f*cosf(11*u+4*t));
            quad(skim(t,u),skim(t,v),skim(t+.1f,v),skim(t+.1f,u),tint,FOAM);
        }
        Jet runoff{p,r,sign*.13f+offset*rnd(.38f,1.85f),rnd(1.74f,2.97f),1.08f,rnd(0,TAU),true};
        runoff.run();
    }
}

static void channel(const Isle &a) {
    float R=a.radius,L=R*a.aspect;
    // Recess lip stones under the bed to keep the channel continuous. The
    // stone sill below is built independently, following the notches.
    auto recess=[&](V &p){
        V q=p-a.center;
        if(q.z<.48f*L)return;
        float s=sm(.48f,.22f,fabsf(q.x-a.river(.944f))/R);
        float front=L*(.837f+.027f*signedN(q*.72f));
        p.z-=s*std::max(0.f,q.z-front);
        p.y-=s*sm(.55f,.82f,q.z/L)*std::max(0.f,q.y+.044f*R);
    };
    for(auto &f:faces){recess(f.a);recess(f.b);recess(f.c);}
    auto river=[&](float t,float u) {
        float z=L*t,x=a.river(t)+u*a.breadth(t);
        float lip=sm(.616f,.944f,t);
        V p=a.center+V{x,R*(.0025f+.002f*(1-lip)*signedN({x*3.4f,2,z*9.3f})),z};
        return p+(sill(u*a.breadth(.944f))-cataract-X*(u*a.breadth(.944f)))*lip;
    };
    for(int i=0;i<338;i++){
        float t0=mix(-.91f,.944f,i/338.f),t1=mix(-.91f,.944f,(i+1)/338.f);
        for(int j=0;j<123;j++){
            float u=-1.047f+j*(2.094f/123),v=u+2.094f/123;
            V p=river(t0,u);
            float rip=noise(p*V{3,1,4});
            V col=mix(WDEEP*.25f,CYAN,sm(.39f,1,rip)*.64f+.25f*sq(u));
            float glint=sm(.69f,.94f,rip+.15f*sq(u)+.14f*signedN(p*14.f));
            quad(p,river(t0,v),river(t1,v),river(t1,u),mix(col,WLIGHT*1.38f,glint),WATER);
        }
    }
    for(int i=0;i<85;i++){
        float t=rnd(-.82f,.91f),side=rnd()>.5f?1:-1;
        float x=a.river(t)+a.breadth(t)*rnd(.8f,1.14f)*side;
        float r=rnd(.057f,.31f);
        boulder(a.surface(x,t*L)+Y*.08f,V{r,r*.72f,r*.91f},a.rock*rnd(.55f,1.32f),rnd(0,TAU));
    }
    for(int j=-8;j<=8;j++){
        V p=sill(j*.344f);
        boulder(p+V{0,-.53f,rnd(-.64f,-.42f)},{.46f,.47f,.74f},a.rock*rnd(.57f,.87f),rnd(-.16f,.16f),7);
    }
    // A broken ridge protrudes just above the river in the gaps between
    // branches. Each tip sheds a few glinting foam ribbons.
    for(float x:{-2.57f,-1.71f,-1.28f,.19f,.98f,1.52f,2.46f}){
        V p=sill(x);
        float size=fabsf(x)>2?.38f:fabsf(x)<.5f?.114f:.169f;
        boulder(p-Y*.16f,{size,.28f,.33f},a.rock*rnd(.68f,1.43f),rnd(-.27f,.27f),8);
        fountain(p+Z*.077f,2.68f,size,59);
    }
}

} // namespace falls_detail

static void cascade(const Isle &a) {
    using namespace falls_detail;
    uint32_t before=seed;
    cataract=a.center+V{a.river(.944f),.0025f*a.radius,.944f*a.radius*a.aspect};
    channel(a);
    auto chute=[&](float x,float width,float vx,float vz,float duration,float phase) {
        return Jet{cataract+X*x,width,vx,vz,duration,phase,false};
    };
    Jet left=chute(-2.116f,.362f,-.84f,3.97f,.435f,1.14f);
    Jet right=chute(2.009f,.364f,.29f,3.79f,.561f,4.44f);
    impacts[0]=left.at(left.duration,0);
    impacts[1]=right.at(right.duration,0);
    ledge(impacts[0],-1);ledge(impacts[1],1);
    left.run();right.run();
    chute(-1.483f,.133f,-.64f,3.71f,1.18f,1.73f).run();
    chute(-.503f,.643f,-.44f,5.26f,1.17f,2.91f).run();
    chute(.568f,.332f,.07f,4.96f,1.16f,5.12f).run();
    chute(1.212f,.117f,.31f,3.61f,1.14f,6.51f).run();
    // Preserve the original downstream seed for tree placement.
    seed=before+208160u*0x9e3779b9u;
}
