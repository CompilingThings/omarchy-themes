// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A continuous world-space cloud bank. Build the billows as smooth unions
// of lobes, erode them, then sweep the extinction volume along the sun
// direction. All distances, including the march step, are in scene units.
static void cloudPlan();
namespace mist {
struct Cell { float d,lit,sky; };
int nx,ny,nz;
float scale;
constexpr V origin{-104,-37,-152};
std::vector<Cell> field;
inline Cell &cell(int x,int y,int z){return field[(z*ny+y)*nx+x];}
static void puff(V p,V r) {
    V q=(p-origin)*scale;
    float h=std::min({r.x,r.y,r.z}),blend=std::min(.95f,h*.38f);
    V a=q-r*scale-one*(scale*2.5f),b=q+r*scale+one*(scale*2.5f);
    for(int k=std::max(0,int(a.z));k<=std::min(nz-1,int(b.z));k++){
        float z=sq((k-q.z)/(r.z*scale));
        for(int j=std::max(0,int(a.y));j<=std::min(ny-1,int(b.y));j++){
            float y=sq((j-q.y)/(r.y*scale))+z;
            for(int i=std::max(0,int(a.x));i<=std::min(nx-1,int(b.x));i++){
                float d=(1-sqrtf(y+sq((i-q.x)/(r.x*scale))))*h;
                auto &v=cell(i,j,k).d;
                float w=sat(.5f+.5f*(d-v)/blend);
                v=mix(v,d,w)+blend*w*(1-w);
            }
        }
    }
}
static void cluster(V c,float r,float height){
    puff(c,{r*1.42f,r*height,r});
    for(int i=0;i<16;i++){
        float s=r*rnd(.27f,.66f);
        V p=c+axis(rnd(0,TAU))*V{1.49f,1,1}*rnd(.32f,.96f)*r+Y*rnd(-.3f,1.f)*r*height;
        puff(p,{s,s*rnd(.67f,1.2f),s});
        for(int l=0;l<13;l++){
            float t=s*rnd(.25f,.63f);
            V v=norm(V{rnd(-1,1),rnd(-.1f,1),rnd(-1,1)});
            puff(p+v*s*.94f,{t,t,t});
        }
    }
}
static constexpr int N=128;
alignas(64) float detail[N*N*N];
inline float tex(V v){
    int x=floorf(v.x),y=floorf(v.y),z=floorf(v.z);
    float s=v.x-x,t=v.y-y,u=v.z-z;
    auto plane=[&](int k){
        auto row=[&](int j){
            float *r=detail+((k&127)*128+(j&127))*128;
            return mix(r[x&127],r[(x+1)&127],s);
        };
        return mix(row(y),row(y+1),t);
    };
    return mix(plane(z),plane(z+1),u);
}
inline float sample(V p,int channel) {
    int x=int(p.x),y=int(p.y),z=int(p.z);
    if(unsigned(x)>=unsigned(nx-1)||unsigned(y)>=unsigned(ny-1)||unsigned(z)>=unsigned(nz-1))return 0;
    float a=p.x-x,b=p.y-y,c=p.z-z;
    auto row=[&](int i,int j){
        Cell *r=&cell(x,i,j);
        if(channel==2)return mix(r[0].sky,r[1].sky,a);
        return channel?mix(r[0].lit,r[1].lit,a):mix(r[0].d,r[1].d,a);
    };
    return mix(mix(row(y,z),row(y+1,z),b),mix(row(y,z+1),row(y+1,z+1),b),c);
}

static void bank(float u,float v,float z,float r){
    V p=cam.at(u,v,z);
    cluster(p,r,1.05f);cluster(p+V{r*.57f,-r*.83f,r*.21f},r*1.34f,.76f);
}
static void fill(){
    seed=scene*7395u+431;
    scale=W<1800?1.65f:3.12f;
    nx=209*scale;ny=77*scale;nz=196*scale;
    field.assign(size_t(nx)*ny*nz,{-4,0,0});
    cloudPlan();
    #pragma omp parallel for
    for(int k=0;k<N*N*N;k++){
        V p={float(k%N),float(k/N%N),float(k/N/N)};
        auto periodic=[&](int n){
            V q=p*(float(n)/N);
            int i=q.x,j=q.y,z=q.z;
            auto corner=[&](int x,int y,int w){return value(grid(x%n,y%n,w%n));};
            auto line=[&](int y,int w){return mix(corner(i,y,w),corner(i+1,y,w),cubic(q.x-i));};
            auto layer=[&](int w){return mix(line(j,w),line(j+1,w),cubic(q.y-j));};
            return mix(layer(z),layer(z+1),cubic(q.z-z))-.5f;
        };
        detail[k]=periodic(8)+.53f*periodic(17)+.29f*periodic(36)+.16f*periodic(78);
    }
    #pragma omp parallel for schedule(dynamic)
    for(int k=0;k<nz;k++)for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
        float &d=cell(i,j,k).d;
        V p=V{float(i),float(j),float(k)}/scale+origin;
        d=std::max(d,look.cloudFloor-p.y+1.72f*tex(p*1.56f));
        if(d<-3.6f){d=-3.6f;continue;}
        if(d<4){
            float q=tex(p*2.53f);
            d+=q*2.32f+tex(p*8.f+one*(q*7))*1.23f;
        }
        d=std::min(4.f,d);
    }
    // Zenith extinction supplies indirect sky light on billows hidden
    // from the sun. Deep pockets receive only the lower multiple scatter.
    #pragma omp parallel for schedule(static)
    for(int k=0;k<nz;k++){
        std::vector<float> column(nx);
        for(int j=ny-1;j>=0;j--)for(int i=0;i<nx;i++){
            auto &c=cell(i,j,k);
            column[i]+=sm(-.43f,.86f,c.d)*(.41f/scale);
            c.sky=1/(1+column[i]);
        }
    }
    // Integrate in light order, along the largest component of the sun.
    // The four upstream cells store optical depths, prior to scattering.
    int ax=fabsf(sun.x)>fabsf(sun.y)?(fabsf(sun.x)>fabsf(sun.z)?0:2):(fabsf(sun.y)>fabsf(sun.z)?1:2);
    float h=ax==0?sun.x:ax==1?sun.y:sun.z;
    V step=sun/fabsf(h);
    int slices=ax==0?nx:ax==1?ny:nz;
    #pragma omp parallel
    for(int k=0;k<slices;k++){
        int r=h>0?slices-1-k:k;
        #pragma omp for schedule(static)
        for(int j=0;j<(ax==2?ny:nz);j++)for(int i=0;i<(ax==0?ny:nx);i++){
            int x=ax==0?r:i,y=ax==1?r:ax==0?i:j,z=ax==2?r:j;
            auto &c=cell(x,y,z);
            V prev=V{float(x),float(y),float(z)}+step;
            if(ax==0)prev.x=r+(h>0?1:-1);
            if(ax==1)prev.y=r+(h>0?1:-1);
            if(ax==2)prev.z=r+(h>0?1:-1);
            // Bilinear filtering within the completed upstream slice.
            int a=ax==0?int(prev.y):int(prev.x),b=ax==2?int(prev.y):int(prev.z);
            float s=(ax==0?prev.y:prev.x)-a,t=(ax==2?prev.y:prev.z)-b;
            auto upstream=[&](int ix,int iz) {
                if(ix<0||iz<0||ix>=(ax==0?ny:nx)||iz>=(ax==2?ny:nz)||!k)return 0.f;
                int n=r+(h>0?1:-1);
                return cell(ax==0?n:ix,ax==1?n:ax==0?ix:iz,ax==2?n:iz).lit;
            };
            float shadow=mix(mix(upstream(a,b),upstream(a+1,b),s),
                             mix(upstream(a,b+1),upstream(a+1,b+1),s),t);
            c.lit=std::min(15.f,shadow+sm(-.44f,1.05f,c.d)*(.84f/scale/fabsf(h)));
        }
    }
}
} // namespace mist

static void weather(){mist::fill();}
struct Vapor { V pos; float rx,ry,gain; V col; float px,py,pz,rw; };
static std::vector<Vapor> vapors;
static void vapor(V p,float rx,float ry,float gain,V col){vapors.push_back({p,rx,ry,gain,col,0,0,0,0});}
static V skyColor(float u,float v) {
    float a=std::hypot((u-sunX)*16/9,v-sunY);
    float g=expf(-a*2.8f)*sm(.012f,.25f,v);
    V c=mix(zenith,horizon,sm(-.02f,.49f,v)*sm(-.24f,.5f,v));
    float band=sm(.0f,.4f,v);
    V s={u*6+scene*8.f,v*21,scene*.71f};
    float tail=signedN(s*.41f);
    float wisps=mist::tex(s*11+Y*(tail*20))+.5f*mist::tex(s*35);
    c+=horizon*(band*look.skyWisps*wisps);
    c+=look.glow*(g*look.glowGain)+look.glow*(look.sunDisk*expf(-a*13));
    if(look.stars>0){
        const float s=544;float x=u*s,y=v*s*9/16;
        uint32_t h=grid(int(floorf(x)),int(floorf(y)),5);
        if(value(h)>.965f){
            float dx=x-floorf(x)-.2f-.6f*value(h+1),dy=y-floorf(y)-.2f-.6f*value(h+2);
            float r=1.f*s/3840,big=value(h+3);
            c+=mix(FOREGROUND,mix(BLUE,YELLOW,value(h+4)),.35f)*(look.stars*(.12f+1.1f*sq(sq(big)))*expf(-(dx*dx+dy*dy)/sq(r*(1+.7f*sq(big)))));
        }
    }
    if(look.aurora>0){
        // Hanging curtains: a sharp hem below, rays that fade upwards, folds along the band.
        for(int k=0;k<3;k++){
            float fold=.055f*sinf(u*(5.2f+1.7f*k)+k*2.1f)+.05f*signedN(V{u*3.1f,k*7.f,2})+.018f*sinf(u*23+k*3);
            float hem=look.auroraY-.115f*k+fold-.1f*(u-.5f)*(k==1?-1:1);
            float h=hem-v;
            if(h<-.03f)continue;
            float bend=u+.016f*signedN(V{u*17,k*3.f,1})+.05f*h;
            float ray=.42f+.38f*noise(V{bend*46,.6f*k,v*1.3f})+.32f*noise(V{bend*131,k*5.f,v*2.1f});
            float tall=.07f+.13f*noise(V{bend*9,k*11.f,4});
            float patch=(.35f+.65f*sm(.2f,.6f,noise(V{u*2.7f+k*3.7f,k*5.f,8})));
            float light=sm(-.012f,.014f,h)*(.75f*expf(-h/tall)+.5f*expf(-h*38))*ray*patch*(k==0?1.f:k==1?.5f:.3f);
            V tint=mix(mix(GREEN,CYAN,.35f)*V{.5f,1.12f,.72f},mix(MAGENTA,BLUE,.35f),sm(.06f,.3f,h));
            c+=tint*(look.aurora*light);
        }
    }
    if(look.moon>0){
        // A pale disc with soft grey seas, a thin halo and a wide veil.
        float mx=(u-look.moonX)*16/9,my=v-look.moonY,m=hypotf(mx,my)/look.moon;
        V q={mx/look.moon,my/look.moon,3};
        float seas=sm(.42f,.7f,noise(q*1.6f+one*5)+.35f*noise(q*4.1f))*sm(1,.5f,m);
        float limb=sqrtf(std::max(0.f,1-m*m));
        V face=look.moonTone*(.72f+.28f*limb)*(1-.3f*seas*look.moonSeas);
        c+=look.moonTone*(.16f*expf(-m*.55f)+.05f*expf(-m*.12f));
        c=mix(c,face,sm(1.04f,.96f,m));
    }
    return c;
}

// The colour of lit mist in a direction of view: what still water shows
// between the reflected trunks.
static V mistGlow(float u,float v){
    float a=sq((u-sunX)*16/9)+sq(v-sunY);
    return mix(haze,look.hazeSun,expf(-look.hazeTight*a))+look.glow*(look.glowGain*.5f*expf(-sqrtf(a)*2.8f));
}
static V atmosphere(V ray,int x,int y,float z,V surface,bool noSky=false){
    using namespace mist;
    float u=(x+.5f)/W,v=(y+.5f)/H;
    float a=sq((u-sunX)*16/9)+sq(v-sunY);
    float forward=expf(-4.f*a);
    bool sky=z>500&&!noSky;
    V back=sky?skyColor(u,v):surface;
    float end=std::min(cam.dist+154,z);
    float tau=fogRate*(.045f*end+std::max(0.f,end-cam.dist*1.04f));
    V air=haze+look.glow*(.06f*forward);
    if(dot(look.hazeSun,one)>0)air=mix(haze,look.hazeSun,expf(-look.hazeTight*a));
    if(!sky)back=mix(air,back,expf(-tau));
    if(look.lowFog>0){
        // Analytic mist that thins exponentially with height.
        float ya=cam.eye.y-look.lowFogY,yb=ya+ray.y*end;
        float dy=yb-ya,hs=look.lowFogScale;
        float column=fabsf(dy)>.01f?hs*(expf(-std::max(-6.f,ya/hs))-expf(-std::max(-6.f,yb/hs)))/dy:expf(-std::max(-6.f,ya/hs));
        float t2=look.lowFog*std::max(0.f,column)*end*len(ray);
        V tint=mix(air,look.lowFogCol,.75f)*(1+.5f*forward);
        back=mix(tint,back,expf(-t2)*(sky?.999f:1.f));
    }
    float start=std::max(12.f,(cam.eye.z-42)/(-ray.z));
    float stop=std::min(end,(cam.eye.z+149)/(-ray.z));
    float step=W<1800?.375f:.1875f;
    start=step*floorf(start/step);
    float T=1;V scatter{};
    float shaft=0;
    if(look.shaft>0){
        const int n=look.shaftFar>40?(W<1800?72:160):(W<1800?31:98);
        float far=std::min(stop,cam.dist+look.shaftFar);
        float near=cam.dist*look.shaftNear;
        if(far>near){
            for(int j=0;j<n;j++){
                V p=cam.eye+ray*mix(near,far,(j+.5f)/n);
                V s=lightMap.project(p);
                float visibility=0;
                for(int k=0;k<5;k++){
                    V offset=disk[k*5]*(look.shaftSoft*lightMap.scale/36.6f);
                    visibility+=sm(-.34f,.42f,lightMap.sample(int(s.x+offset.x),int(s.y+offset.y))-s.z);
                }
                float optical=sample((p-origin)*scale,true);
                float dust=1;
                if(look.shaftDust>0)dust=1+look.shaftDust*(tex(p*3.1f)+.5f*tex(p*9.7f));
                float thin=1;
                if(look.shaftFade>0)thin=expf(-look.shaftFade*mix(near,far,(j+.5f)/n));
                if(look.shaftLow>0)thin*=mix(1.f,expf(-std::max(-2.f,(p.y-look.lowFogY)/look.lowFogScale)),look.shaftLow);
                shaft+=visibility*.2f*expf(-optical*1.53f)*dust*thin;
            }
            shaft*=((far-near)/n)*look.shaft;
        }
    }
    for(float t=start;t<stop&&T>.007f;){
        V p=cam.eye+ray*t,q=(p-origin)*scale;
        float d=sample(q,false);
        if(q.y<0||q.y>ny-2||q.x<1||q.x>nx-2)break;
        if(d<-1.18f){
            float stride=step*std::max(1.f,floorf((-d-.84f)*.57f/step));
            t+=stride;
            continue;
        }
        float ds=std::min(step,stop-t);
        float perturb=tex(p*21.f)*.76f+tex(p*64.f)*.26f;
        float density=sm(-.51f,.97f,d+perturb);
        if(density>.001f){
            float optical=std::max(0.f,sample(q,true)+perturb*.49f);
            float silver=expf(-optical*1.24f);
            float high=sm(-31,7,p.y);
            float ambient=sample(q,2);
            float light=.99f*silver+.37f*expf(-optical*.289f);
            if(look.cloudShadow>0){
                V s=lightMap.project(p);
                float shade=0;
                if(fabsf(s.x-lightMap.n*.5f)<lightMap.n*.5f&&fabsf(s.y-lightMap.n*.5f)<lightMap.n*.5f){
                    for(int j=0;j<8;j++){
                        V offset=disk[j*4]*lightMap.scale*1.02f;
                        shade+=sm(.11f,1.8f,s.z-lightMap.sample(int(s.x+offset.x),int(s.y+offset.y)));
                    }
                }
                light*=1-.109f*shade*look.cloudShadow;
            }
            float mist=1-expf(-fogRate*std::max(0.f,t-cam.dist)*.24f);
            V col=cloudShade*(.16f+.33f*high+.81f*ambient)+cloudTop*(light*(.48f+.83f*forward));
            col=mix(col,air,mist);
            float absorb=1-expf(-ds*density*look.cloudDensity);
            scatter+=col*(T*absorb);T*=1-absorb;
        }
        t+=step;
    }
    V c=scatter+back*T+key*(shaft*(.23f+1.11f*forward));
    int id=0;
    for(auto &m:vapors){
        id++;
        if(z<m.pz-m.rw)continue;
        float dx=(x+.5f-m.px)/m.rx,dy=(y+.5f-m.py)/m.ry;
        float r=dx*dx+dy*dy;
        if(r>5)continue;
        V q={(x+.5f)/H*146,(y+.5f)/H*129,id*7.f};
        float fleck=mist::tex(q)*.43f+mist::tex(q*3.3f)*.22f;
        float fan=mist::tex(q*2.1f)*.25f+mist::tex(q*7.3f)*.13f;
        float w=expf(-r*(1.1f+fleck))*sat(.57f+fleck+fan)*m.gain*sat((z-m.pz+m.rw)/m.rw);
        c=mix(c,m.col*(1+fleck*.6f),sat(w));
    }
    return c;
}
