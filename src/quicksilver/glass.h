// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Two passes through the same dielectric. Narrow lights are traced forwards
// to recover their caustics, then the camera sees them through the lenses.
namespace glass {
const V white=BRIGHT_CYAN/BRIGHT_CYAN.x;
const V honey=ACCENT/ACCENT.x, copper=mix(honey,ORANGE/ORANGE.x,.28f);
inline V vexp(V v){return {expf(v.x),expf(v.y),expf(v.z)};}
inline V vlog(V v){return {logf(v.x),logf(v.y),logf(v.z)};}
// log-transmittance per unit of optical path, in the palette's linear RGB.
const V caramel=vlog(.91f*copper);
struct Ball {
    V c;
    float r,ior;
    V absorption;
    Ball(float x,float z,float r,float i,V a):c(x,r,z),r(r),ior(i),absorption(a){}
};
const Ball balls[]={
    {.74f, .01f,1.14f,1.535f,.61f*caramel},
    {-1.03f,.63f,.735f,1.515f,-.037f*white},
    {2.02f,-1.08f,.53f,1.58f,-.66f*white},
    {1.89f,.95f,.315f,1.54f,-.16f*white},
    {-2.255f,.43f,.265f,1.57f,3.2f*caramel},
    {-.655f,1.59f,.155f,1.54f,3.4f*caramel},
};
constexpr int count=sizeof(balls)/sizeof(Ball);
const V up(0,1,0),right(1,0,0),front(0,.425f,.90519335f);
const V eye=V(0,.73f,0)+9*front,vertical=cross(front,right);
// Decentre the film without changing incidence through the lenses. The main
// sphere sits over the left third while the two foci point into the frame.
inline V camera(float x,float y){return norm(4.22f*(vertical*(y-.008f)-right*(x+.186f))-9*front);}

int intersect(V o,V d,int skip,float& t){
    int id=-1;
    t=1e6f;
    for(int i=0;i<count;i++)if(i!=skip){
        const Ball& b=balls[i];
        V v=b.c-o;
        float l=dot(v,d);
        if(l<=0 || l>t+b.r)continue;
        float r2=sq(b.r)-len2(v-l*d);
        if(r2<0)continue;
        float u=l-sqrtf(r2);
        if(u<t){t=u;id=i;}
    }
    return id;
}

// Incidence and chord length repeat at every successive internal reflection.
struct Chord {
    float ci,ct,F;
    V d,n,transmit;
    Chord(const Ball& b,V normal,V in){
        n=normal;
        ci=sat(-dot(n,in));
        ct=sqrtf(1-(1-ci*ci)/sq(b.ior));
        float rs=(ci-b.ior*ct)/(ci+b.ior*ct);
        float rp=(b.ior*ci-ct)/(b.ior*ci+ct);
        F=.5f*(rs*rs+rp*rp);
        d=in/b.ior+(ci/b.ior-ct)*n;
        transmit=vexp((2*b.r*ct)*b.absorption);
    }
    void traverse(const Ball& b,V &p,V &out){
        n=norm(n+2*ct*d);
        p=b.c+b.r*n;
        out=norm(b.ior*d+(ci-b.ior*ct)*n);
        d=norm(d-2*ct*n);
    }
};

// Both the flux buffer and the rough reflection use a tent reconstruction
// over prefiltered linear samples. No dithering or stochastic post effects.
struct Map {
    int w=0,h=0;
    std::vector<V> data;
    void init(int a,int b){w=a;h=b;data.assign(w*h,V());}
    V& at(int x,int y){return data[y*w+x];}
    V read(float x,float y){
        x=clamp(x,0.f,w-1.001f); y=clamp(y,0.f,h-1.001f);
        int u=x,v=y;
        return mix(mix(at(u,v),at(u+1,v),x-u),mix(at(u,v+1),at(u+1,v+1),x-u),y-v);
    }
    void filter(int passes){
        std::vector<V> a(w*h);
        while(passes--){
            #pragma omp parallel for
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                a[y*w+x]=.0625f*(at(max(0,x-2),y)+at(min(w-1,x+2),y)
                    +4*(at(max(0,x-1),y)+at(min(w-1,x+1),y))+6*at(x,y));
            }
            #pragma omp parallel for
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                at(x,y)=.0625f*(a[max(0,y-2)*w+x]+a[min(h-1,y+2)*w+x]
                    +4*(a[max(0,y-1)*w+x]+a[min(h-1,y+1)*w+x])+6*a[y*w+x]);
            }
        }
    }
};
Map caustic;
constexpr float extent=10;
void deposit(Map &m,V p,V d,V energy){
    if(d.y>=-.001f)return;
    V q=p-d*(p.y/d.y);
    float x=(q.x/extent+.5f)*m.w,y=(q.z/extent+.5f)*m.w;
    if(x<1 || x>=m.w-1 || y<1 || y>=m.h-1)return;
    int u=x,v=y;
    x-=u;y-=v;
    m.at(u,v)+=energy*((1-x)*(1-y));m.at(u+1,v)+=energy*(x*(1-y));
    m.at(u,v+1)+=energy*((1-x)*y);m.at(u+1,v+1)+=energy*(x*y);
}
void forward(Map &m,V p,V d,int i,V energy,int depth){
    const Ball &b=balls[i];
    Chord c(b,norm(p-b.c),d);
    V power=energy*(sq(1-c.F)*c.transmit);
    for(int j=0;j<(depth?1:2);j++){
        c.traverse(b,p,d);
        float t;
        int k=intersect(p,d,i,t);
        if(k<0)deposit(m,p,d,power);
        else if(depth<2)forward(m,p+d*t,d,k,power,depth+1);
        power*=c.F*c.transmit;
    }
}

// Two close lamps have flags to throw crescents across the stage. The two
// distant strips put smaller, brighter foci inside those crescents.
struct Beam {V pos,energy;float radius;};
const Beam beams[]={
    {{1.35f,2.42f,-1.01f},3.4f*white,.005f},
    {{-.76f,1.65f,-.50f},.46f*white,.011f},
    {{3.42f,6.8f,-5.8f},2.86f*white,.64f},
    {{5.8f,6.8f,-4.7f},2.3f*honey,.16f},
};
void focus(){
    int n=width<1440?640:1920;
    caustic.init(n,n);
    constexpr int lamps=sizeof(beams)/sizeof(Beam);
    std::array<Map,lamps> maps;
    #pragma omp parallel for
    for(int l=0;l<lamps;l++){
        auto& m=maps[l];
        m.init(n,n);
        Beam light=beams[l];
        for(int i=0;i<count;i++){
            const Ball &b=balls[i];
            V dir=norm(b.c-light.pos);
            V axis=norm(balls[l==1?1:0].c-light.pos);
            V side=norm(cross(axis,up));
            V flag=.36f*side-.93f*cross(axis,side);
            V u=norm(cross(dir,up)),v=cross(dir,u);
            float area=sq(2*b.r*n/extent);
            int N=int(area*(n<1000?24:68));
            V flux=light.energy*(area/N);
            // Sample solid angle and emitter with a 4-D additive recurrence
            // using powers of 1/g, g^5 = 1 + g. Each lamp owns its buffer.
            for(uint32_t j=1;j<=uint32_t(N);j++){
                auto unit=[&](uint32_t a){return float(j*a)*0x1p-31f-1;};
                float x=unit(3679390609u),y=unit(3152041523u);
                if(x*x+y*y>=1)continue;
                float a=unit(2700274806u),h=unit(2313257605u);
                V o=light.pos+light.radius*(a*u+h*v);
                if(l>=2)o=light.pos+light.radius*(a*(.83f*u-.56f*v)+h*(.16f*u+.24f*v));
                // k*r is the tangent of the half-angle subtended by the
                // ball. Correct the sampling density by cos(theta)^3.
                float k=1/sqrtf(len2(b.c-o)-sq(b.r));
                V d=norm(norm(b.c-o)+k*b.r*(x*u+y*v));
                float t;
                float w=dot(d,dir);
                float spot=l>=2?1.8f*sm(1.25f,.06f,a*a+h*h):sm(.72f,.84f,dot(d,axis))*
                    mix(.043f,1.f,sm(.09f,.41f,dot(d,flag)));
                if(spot>0 && intersect(o,d,-1,t)==i)
                    forward(m,o+t*d,d,i,flux*(sq(k*w)*w*spot),0);
            }
        }
    }
    #pragma omp parallel for
    for(int k=0;k<n*n;k++)for(auto& m:maps)caustic.data[k]+=m.data[k];
    caustic.filter(n<1000?1:3);
}

struct Card {
    V center,n,u,v,gain;
    float edge;
    float diffuser;
    Card(V p,float w,float h,float tilt,V rgb,float softness,float drop=0):
        center(p),n(norm(p-V(0,1,0))),gain(rgb),edge(softness),diffuser(drop/h){
        V a=norm(cross(up,n)),b=cross(n,a);
        u=(a*cosf(tilt)+b*sinf(tilt))/w;
        v=(b*cosf(tilt)-a*sinf(tilt))/h;
    }
    V light(V p,V d,float spread)const{
        float g=dot(n,d);
        if(g<=.03f)return 0;
        V q=p-center;
        q-=d*(dot(n,q)/g);
        float x=dot(q,u),y=dot(q,v);
        float a=edge+spread*len(u),b=edge+spread*len(v);
        float value=sm(1+a,1-a,fabsf(x))*sm(1+b,1-b,fabsf(y));
        value*=sat(.75f+.33f*x+.18f*y);
        // One frame carries a graduated diffuser just below its lamp.
        if(diffuser>0 && y<-1)
            value+=.095f*sm(-2,-2.8f,y)*sq(sat(1+y/diffuser))*sm(1,.18f,fabsf(x));
        return gain*value;
    }
};
const Card rig[]={
    {{-2.15f,4.2f,1.4f},2.68f,.155f,.25f,31*white,.13f},
    {{-2.55f,3.70f,1.5f},2.75f,.034f,.25f,15*white,.29f,1.82f},
    {{-3.1f,1.46f,-.17f},.26f,1.03f,-.31f,4.1f*white,.23f},
    {{4.0f,2.54f,1.20f},.092f,1.27f,.34f,13.5f*honey,.14f},
    {{6.6f,3.2f,-4.6f},.6f,3.5f,-.11f,32*white,.06f},
    {{-5.5f,1.5f,-6.6f},1.65f,2.85f,.03f,10.3f*white,.5f},
    {{.75f,4.8f,-7.4f},5.8f,1.35f,.17f,1.4f*white,.85f},
    {{2.75f,.4f,-6.8f},1.45f,1.8f,-.18f,7.2f*copper,.68f},
    {{-.28f,.15f,-6.8f},2.05f,1.04f,-.28f,.89f*white,.88f},
    {{-.35f,.08f,-5.9f},2.61f,.043f,.13f,2.95f*white,.59f},
    {{4.85f,4.2f,1.45f},1.84f,2.97f,-.19f,1.58f*copper,.36f},
    {{-4.8f,2.6f,-3.15f},1.61f,3.6f,-.16f,2.4f*white,.73f},
};
V studio(V p,V d,float spread=0){
    // A curved silk around the head and a warm bounce near the floor.
    float arc=d.y+.45f*d.x-.4f*d.z;
    float silk=sm(.92f,.938f,arc)*sm(1.19f,.89f,arc)*sm(-.25f,.54f,d.x);
    V c=white*(.003f+.091f*sq(sat(d.y))+2.2f*silk)
       +copper*(.34f*sq(sat(d.x))*expf(-sq((d.y-.18f)*2.4f)));
    for(auto& box:rig)c+=box.light(p,d,spread);
    if(!spread)for(auto& light:beams){
        V v=light.pos-p;
        float t=dot(d,v);
        if(t<0)continue;
        float r2=len2(v-t*d)/sq(.045f+min(.1f,light.radius));
        if(r2<10)c+=white*(5*expf(-1.f*r2));
    }
    return c;
}

Map mirrors[7];
V mirror(float x,float y,float blur){
    float l=clamp(log2f(blur*mirrors[0].h),0.f,5.999f);
    int k=l;
    auto read=[&](Map &m){return m.read((x+1)*m.h-.5f,(y+.5f)*m.h-.5f);};
    return mix(read(mirrors[k]),read(mirrors[k+1]),l-k);
}
V stage(V p,V d,bool primary,float x,float y){
    float a=1,b=1,sky=1;
    V dir=norm(beams[0].pos-p),dir2=norm(beams[1].pos-p);
    for(auto& ball:balls){
        V l=ball.c-p;
        float dist2=len2(l);
        // Exact projected solid angle above a horizontal receiving surface.
        sky*=1-ball.r*ball.r*ball.r/(dist2*sqrtf(dist2));
        auto visible=[&](V axis){
            float t=dot(axis,l);
            if(t<0)return 1.f;
            float r=sqrtf(len2(l-t*axis))-ball.r,h=.17f*t;
            return sm(-h,h,r);
        };
        a*=visible(dir);b*=visible(dir2);
    }
    float r=sq(p.x*.28f)+sq(p.z*.39f);
    float key=expf(-.74f*r-sq((p.x*.7f+p.z)*.65f));
    float kick=expf(-.6f*r-sq((p.x*.75f-p.z+.85f)*.9f));
    V c=white*(.0018f+.004f*expf(-r)+.018f*a*key)
       +copper*(.017f*b*kick);
    c+=white*(.058f*expf(-sq((p.x+2.15f)*.26f)-sq((p.z+3.27f-.36f*p.x)*.79f)));
    c+=copper*(.025f*expf(-sq((p.x+3.1f)*.36f)-sq((p.z-.35f-.15f*p.x)*.80f)));
    c+=honey*(.043f*expf(-sq((p.x-1.28f)*1.07f)-sq((p.z+2.19f)*1.55f)));
    float t=caustic.w/extent;
    if(fabsf(p.x)<4.99f && fabsf(p.z)<4.99f){
        c+=caustic.read((p.x+5)*t,(p.z+5)*t)*sm(5,4,max(fabsf(p.x),fabsf(p.z)));
    }
    float fres=.013f+.17f*powf(sat(1+d.y),5);
    if(primary)c+=fres*mix(.96f,.002f,sm(2.f,-.4f,p.z))*mirror(x,y,.0025f+.007f*sky);
    else c+=fres*studio(p,V(d.x,-d.y,d.z),.45f)*.08f;
    c*=sm(-.04f,.82f,sky);
    return c;
}

V trace(V o,V d,int skip,float w,int depth,float x=0,float y=0){
    float t;
    int i=intersect(o,d,skip,t);
    if(i<0){
        if(d.y>-.0001f)return studio(o,d);
        V p=o-(o.y/d.y)*d;
        V color=stage(p,d,depth==0,x,y);
        if(depth==0)return mix(color,white*.004f,sm(3,11,len(p)));
        float f=sm(4,9,len(p));
        return f>0?mix(color,studio(o,d),f):color;
    }
    if(depth>=7)return white*.04f;
    const Ball& ball=balls[i];
    V p=o+t*d;
    Chord c(ball,norm(p-ball.c),d);
    V result;
    if(w*c.F>.00008f)result+=c.F*trace(p,refl(d,c.n),i,w*c.F,depth+1);
    V decay=sq(1-c.F)*c.transmit;
    for(int j=0;j<6 && decay.x*w>.00008f;j++){
        c.traverse(ball,p,d);
        result+=decay*trace(p,d,i,decay.x*w,depth+1);
        decay*=c.F*c.transmit;
    }
    return result;
}

std::vector<V> aperture;
void setup(){
    for(int s=0;s<samples;s++){
        float angle=2.39996323f*s,r=.021f*sqrtf((s+.5f)/samples);
        aperture.push_back(r*(right*cosf(angle)+vertical*sinf(angle)));
    }
    focus();
    // Only the camera sees the rough slab directly. Use the reflected
    // camera's radiance pyramid to integrate a widening specular lobe.
    int h=width<1440?384:960;
    auto &m=mirrors[0];
    m.init(2*h,h);
    V reflected=V(eye.x,-eye.y,eye.z);
    #pragma omp parallel for schedule(dynamic,1)
    for(int j=0;j<h;j++)for(int i=0;i<2*h;i++){
        V d=camera((i+.5f)/h-1,(j+.5f)/h-.5f);
        d.y=-d.y;
        float t;
        m.at(i,j)=intersect(reflected,d,-1,t)<0?0:trace(reflected,d,-1,.085f,1);
    }
    for(int l=1;l<7;l++){
        Map &a=mirrors[l-1],&b=mirrors[l];
        a.filter(1);
        b.init(a.w/2,a.h/2);
        for(int j=0;j<b.h;j++)for(int i=0;i<b.w;i++){
            b.at(i,j)=.25f*(a.at(2*i,2*j)+a.at(2*i+1,2*j)+a.at(2*i,2*j+1)+a.at(2*i+1,2*j+1));
        }
    }
}
V sample(float x,float y,int s){
    V d=camera(x,y),lens=aperture[s];
    return trace(eye+lens,norm(d*8.5f+dot(front,d)*lens),-1,1,0,x,y);
}
}
