// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A continuous world-space cloud bank. Build the billows as smooth unions
// of lobes, erode them, then sweep the extinction volume along the sun
// direction. All distances, including the march step, are in scene units.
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

static void fill(){
    seed=scene*7395u+431;
    scale=W<1800?1.65f:3.12f;
    nx=209*scale;ny=77*scale;nz=196*scale;
    field.assign(size_t(nx)*ny*nz,{-4,0,0});
    // The lower stratus deck, a gap around the hero and higher banks
    // positioned so the silhouette reads against open atmosphere.
    for(int i=0;i<(scene==4?174:114);i++){
        float z=scene==4?rnd(-57,34):rnd(-144,25);
        float x=rnd(-1,1)*(.55f*(cam.dist-z)*cam.span/cam.dist+4);
        float r=scene==4?rnd(3,8.45f):rnd(3.7f,10.5f);
        float y=-22+3*sinf(x*.21f+scene)+1.75f*sinf(z*.29f);
        if(scene==1)y+=4;
        if(scene==6)y-=5;
        if(scene==4)y+=1.5f;
        if(z>-8&&scene!=4)y-=std::max(0.f,8-.32f*fabsf(x));
        cluster({x,y,z},r,.66f);
    }
    for(int i=0;i<48&&scene!=4;i++){
        float z=rnd(-141,-49),x=rnd(-1,1)*.52f*(cam.dist-z)*cam.span/cam.dist;
        float h=2.43f*sinf(x*.21f)+3.1f*sinf(scene*2+x*.073f);
        float y=scene==1?-6.f:scene==2?-11.f:scene==3?-18.f:scene==6?-24.f:-14.f;
        cluster({x,y+h,z},rnd(3,9.25f),rnd(.47f,1.13f));
    }
    auto bank=[](float u,float v,float z,float r){
        V p=cam.at(u,v,z);
        cluster(p,r,1.05f);cluster(p+V{r*.57f,-r*.83f,r*.21f},r*1.34f,.76f);
    };
    if(scene==1){
        bank(1.04f,.62f,83,7);bank(-.039f,.502f,102,9);
        cluster(cataract+V{1.3f,-15.28f,2.5f},3.26f,.91f);
        bank(.39f,.919f,69,4.9f);
    }
    if(scene==2){
        bank(-.03f,.502f,155,6.5f);bank(1.0f,.43f,206,9.2f);
        bank(.798f,.86f,139,5.38f);bank(.05f,.959f,99,4.6f);
    }
    if(scene==3){
        bank(.97f,.48f,114,9);bank(-.04f,.54f,92,6);
        for(int i=0;i<16;i++){
            float u=rnd(.0f,.472f);
            cluster(cam.at(u,.923f+.076f*cosf(u*21),rnd(56,72)),rnd(1.8f,4.23f),.67f);
        }
    }
    if(scene==5){
        bank(.926f,.39f,117,8.7f);bank(.034f,.54f,112,8.1f);
        bank(.465f,.819f,97,6.8f);
    }
    if(scene==6){bank(.036f,.51f,121,10);bank(1.03f,.51f,114,9);}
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
        d=std::max(d,-25.f-p.y+1.72f*tex(p*1.56f));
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
static V skyColor(float u,float v) {
    float a=std::hypot((u-sunX)*16/9,v-sunY);
    float g=expf(-a*2.8f)*sm(.012f,.25f,v);
    V c=mix(zenith,horizon,sm(-.02f,.49f,v)*sm(-.24f,.5f,v));
    float band=sm(.0f,.4f,v);
    V s={u*6+scene*8.f,v*21,scene*.71f};
    float tail=signedN(s*.41f);
    float wisps=mist::tex(s*11+Y*(tail*20))+.5f*mist::tex(s*35);
    c+=horizon*(band*.38f*wisps);
    if(scene==6){
        c+=BLUE*(.15f*g);
        float rad=.059f;
        if(a<rad+.0015f){
            float limb=sqrtf(sat(1-sq(a/rad)));
            V surface={(u-sunX)*16/9/rad,(v-sunY)/rad,limb};
            float seas=mist::tex(surface*31)+.36f*mist::tex(surface*104);
            float rock=1-.43f*sm(.01f,.32f,seas)+.087f*signedN(surface*56);
            for(int k=0;k<156;k++){
                V p=norm(V{value(k*7+1)-.5f,value(k*7+2)-.5f,value(k*7+3)*.65f});
                float r=.014f+.14f*powf(value(k*7+4),5);
                float d=len(p-surface)/r;
                rock+=.14f*expf(-sq((d-1)*5))-.19f*sm(.96f,.77f,d);
            }
            c=mix(c,FOREGROUND*(rock*(.91f+.91f*limb)),sm(rad+.5f/H,rad-.5f/H,a));
        }
        for(int l=0;l<3;l++){
            float scale=(l==0?24:l==1?59:131);
            float x=u*scale*16/9,y=v*scale;
            int i=floorf(x),j=floorf(y);
            uint32_t h=grid(i,j,l);
            float f=value(h+49);
            if(f<.85f)continue;
            float d=(sq(x-i-.1f-.8f*value(h+51))+sq(y-j-.1f-.8f*value(h+57)))/sq(scale);
            float r2=sq((l==0?.00074f:l==1?.00051f:.00034f))+.1f/sq(float(H));
            c+=mix(BLUE,FOREGROUND,value(h+33))*(sq((f-.85f)*5.1f)*sm(.55f,.21f,v)*sm(.019f,.093f,v)*sm(rad,rad+.015f,a)*
                (expf(-d/r2)*2.23f+expf(-.068f*d/r2)*.063f));
        }
    }else{
        V glow=scene==2||scene==3?ORANGE:YELLOW;
        c+=glow*g*(scene==2?.194f:scene==3?.228f:scene==1?.117f:.066f);
        if(scene==3){
            c+=YELLOW*(.65f*expf(-a*16)+3.2f*sm(.029f,.028f,a));
        }
        if(scene==5)c+=YELLOW*(.39f*expf(-a*9.3f));
    }
    return c;
}

static V atmosphere(V ray,int x,int y,float z,V surface){
    using namespace mist;
    float u=(x+.5f)/W,v=(y+.5f)/H;
    float a=sq((u-sunX)*16/9)+sq(v-sunY);
    float forward=expf(-4.f*a);
    bool sky=z>500;
    V back=sky?skyColor(u,v):surface;
    float end=std::min(cam.dist+154,z);
    float tau=fogRate*(.045f*end+std::max(0.f,end-cam.dist*1.04f));
    V air=haze+(scene==6?BLUE*.029f:scene==2?ORANGE*.058f:scene==3?ORANGE*.104f:YELLOW*.059f)*forward;
    if(!sky)back=mix(air,back,expf(-tau));
    // The march stops at the actual scene depth, even within an island
    // silhouette. Empty cells allow a conservative longer stride.
    float start=std::max(12.f,(cam.eye.z-42)/(-ray.z));
    float stop=std::min(end,(cam.eye.z+149)/(-ray.z));
    // The backlit daylight banks have especially long, grazing paths.
    // Keep their near-surface samples on common depth planes, including
    // at the end of an empty-space skip.
    float step=W<1800?.375f:.1875f;
    start=step*floorf(start/step);
    float T=1;V scatter{};
    // Integrate the direct beam in the intervening air. Both suspended
    // rock and cloud lobes cast shadows through this layer.
    float shaft=0;
    if(scene!=6&&scene!=2){
        const int n=W<1800?31:98;
        float far=std::min(stop,cam.dist+25);
        float near=cam.dist*.64f;
        if(far>near){
            for(int j=0;j<n;j++){
                V p=cam.eye+ray*mix(near,far,(j+.5f)/n);
                V s=lightMap.project(p);
                float visibility=0;
                for(int k=0;k<5;k++){
                    V offset=disk[k*5]*9.f;
                    visibility+=sm(-.34f,.42f,lightMap.sample(int(s.x+offset.x),int(s.y+offset.y))-s.z);
                }
                float optical=sample((p-origin)*scale,true);
                shaft+=visibility*.2f*expf(-optical*1.53f);
            }
            shaft*=((far-near)/n)*(scene==5?.00051f:.00023f);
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
            if(scene==4||scene==1){
                V s=lightMap.project(p);
                float shade=0;
                if(fabsf(s.x-lightMap.n*.5f)<lightMap.n*.5f&&fabsf(s.y-lightMap.n*.5f)<lightMap.n*.5f){
                    int count=scene==4?32:8;
                    for(int j=0;j<count;j++){
                        V offset=scene==4?disk[j]*lightMap.scale*1.76f:disk[j*4]*lightMap.scale*1.02f;
                        shade+=sm(.11f,1.8f,s.z-lightMap.sample(int(s.x+offset.x),int(s.y+offset.y)));
                    }
                    shade*=8.f/count;
                }
                light*=1-.109f*shade;
            }
            float mist=1-expf(-fogRate*std::max(0.f,t-cam.dist)*.24f);
            V col=cloudShade*(.16f+.33f*high+.81f*ambient)+cloudTop*(light*(.48f+.83f*forward));
            col=mix(col,air,mist);
            float absorb=1-expf(-ds*density*1.33f);
            scatter+=col*(T*absorb);T*=1-absorb;
        }
        t+=step;
    }
    V c=scatter+back*T+key*(shaft*(.23f+1.11f*forward));
    if(scene==1){
        V b=cam.project(cataract);
        float h=(y+.5f-b.y)/H;
        if(h>0&&z>b.z-10){
            float dx=(x+.5f-b.x)/H-.11f*h;
            V q={dx*146,h*129,12};
            float fleck=mist::tex(q)*.43f+mist::tex(q*3.3f)*.22f;
            float puff=sm(.207f,.629f,h+fleck*.24f)*sm(.139f+.39f*h,.022f+.136f*h,fabsf(dx)+fleck*.041f);
            puff=std::max(puff,sm(.42f,.704f,h+fleck*.13f)*sm(.45f,.24f,fabsf(dx)));
            float plume=0;
            for(V hit:impacts){
                V ledge=cam.project(hit);
                float lx=(x+.5f-ledge.x)/H,ly=(y+.5f-ledge.y)/H;
                float r=sq(lx/.095f)+sq((ly+.023f)/.063f);
                float fan=mist::tex(q*2.1f)*.25f+mist::tex(q*7.3f)*.13f;
                plume+=expf(-r*(1.1f+fleck))*sat(.57f+fleck+fan);
                plume+=.64f*expf(-sq(lx/.063f)-sq((ly+fan*.028f)/.022f));
            }
            V vapor=mix(BLUE,FOREGROUND,.39f)*(.39f+fleck*.32f)*mix(1.f,.31f,sm(.512f,.78f,h));
            c=mix(c,vapor,sat(puff+.47f*plume));
            // Only droplets in the spray scatter the dispersed arc.
            float arc=hypotf(dx+.185f,h-.811f);
            float bow=(.411f-arc)/.037f;
            V rainbow=mix(mix(RED,ORANGE,sm(0,.24f,bow)),YELLOW,sm(.24f,.43f,bow));
            rainbow=mix(rainbow,CYAN,sm(.43f,.6f,bow));
            rainbow=mix(rainbow,BLUE,sm(.6f,.82f,bow));
            rainbow=mix(rainbow,MAGENTA,sm(.81f,1.19f,bow));
            float mask=sm(-.23f,.22f,bow)*sm(1.13f,.71f,bow)*sm(.38f,.06f,fabsf(dx));
            c+=rainbow*rainbow*(.103f*mask*sat(.21f+puff+.66f*plume+fleck));
        }
    }
    if(scene==2){
        V b=cam.project(beacon);
        float dx=(x+.5f-b.x)/H,dy=(y+.5f-b.y)/H-dx*.09f;
        if(dx>0&&z>b.z-dx*14){
            float f=dy/(dx*.097f+.007f);
            float edge=sm(1.42f,.43f,fabsf(f));
            float w=.89f+.55f*mist::tex(V{dx*69,dy*72,9})+.22f*signedN({dx*8,dy*132,0})+.06f*signedN({dx*14,dy*371,1});
            float through=sm(0,1,T);
            float falloff=mix(.65f,1.f,through)*(.83f+.17f*sm(.77f,.14f,dx));
            c+=YELLOW*(falloff*w*edge*(.35f+.68f*expf(-2*f*f))*expf(-dx*2.17f)*1.75f);
        }
        c+=YELLOW*(2.45f*expf(-61*sqrtf(dx*dx+dy*dy)));
    }
    if(scene==3){
        V b=cam.project(chimney);
        float h=(b.y-y-.5f)/H;
        if(h>0&&h<.39f&&z>b.z-1){
            float dx=(x+.5f-b.x)/H+h*(.16f+1.31f*h);
            float w=.005f+h*.17f;
            V q={dx*229,h*142,1};
            dx+=w*(sinf(h*47)*.5f+mist::tex(q*1.14f+Y*7)*1.35f);
            float smoke=expf(-sq(dx/w))*sm(.32f,.01f,h)*(.6f+.37f*mist::tex(q*3.7f));
            c=mix(c,FOREGROUND*.76f,smoke);
        }
    }
    return c;
}
