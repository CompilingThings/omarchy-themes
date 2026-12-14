// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Lights the traced robot per pixel: scene lamps with soft shadows, a sky and
// floor bounce with ambient occlusion, GGX highlights, one mirror bounce for
// the polished parts, and the glowing optics. The result is a premultiplied
// linear-light sprite in camera space.
namespace model {
struct Lamp {V dir,power;float sharp;};       // camera space: x right, y up, z to the viewer
struct Lobe {V dir,power;float width;};       // a bright shape seen in reflections
struct Look {
    double height;                            // sole to ear tip in 3840-wide pixels
    vector<Lamp> lamps;
    V sky,floor;                              // ambient from above and from below
    vector<Lobe> env;
    V haze;double veil;                       // air between the viewer and the robot
    double cloth=1;                           // coat exposure trim
    double crease=.55;                        // depth of the pressed creases
};
struct Surface {V albedo,f0;float rough;bool metal;V emit;};
inline Surface surface(Mat m){
    const V graphite=blend(slate,cold,.16)*1.5;
    switch(m){
        case CREAM:  return {silk*.74,{.05,.05,.05},.24,false,{}};
        case GRAPH:  return {graphite*.5,blend(slate,blend(cold,silk,.5),.2)*1.15,.34,true,{}};
        case STEEL:  return {{},blend(cold,silk,.55)*.82,.17,true,{}};
        case CLOTH:  return {blend(silk,cold,.04)*.66,{.02,.02,.02},.8,false,{}};
        case LINING: return {blend(silk,slate,.45)*.4,{.02,.02,.02},.85,false,{}};
        case ICE:    return {{},{.04,.04,.04},.2,false,cold*4.2};
        case ICEDIM: return {cold*.08,{.04,.04,.04},.3,false,cold*.75};
        case PINK:   return {rose*.4,{.045,.045,.045},.3,false,rose*.17};
        case GLASS:  return {ink*.6,{.07,.08,.09},.06,false,{}};
        case RUBBER: return {slate*.55,{.03,.03,.03},.6,false,{}};
        case PAPER:  return {silk*.8,{.02,.02,.02},.9,false,{}};
        case SCREEN: return {ink,{.05,.05,.05},.1,false,blend(cold,silk,.25)*1.7};
        case INKED:  return {slate*.9,{.03,.03,.03},.7,false,{}};
        default:     return {silk,{.04,.04,.04},.5,false,{}};
    }
}
struct Shader {
    const Rig& rig;const Look& look;F cam;    // cam axes: model-space directions of camera x, y, z
    vector<Lamp> lamps;                       // in model space
    Shader(const Rig& r,const Look& l,F c):rig(r),look(l),cam(c){
        for(auto q:l.lamps)lamps.push_back({unit(cam.vec(q.dir)),q.power,q.sharp});
    }
    V env(V r)const{
        V c{dp(r,cam.a),dp(r,cam.b),dp(r,cam.c)};
        V e=blend(look.floor,look.sky,smooth(-.35,.45,c.y))*1.15;
        for(auto& l:look.env){
            float d=dp(c,unit(l.dir));
            e+=l.power*float(exp((d-1)/l.width));
        }
        return e;
    }
    static float ggx(float nh,float a){float a2=a*a,d=nh*nh*(a2-1)+1;return a2/(float(PI)*d*d);}
    // Pressed-cotton creases: ridged noise, stretched along the hang of the cloth.
    static float lattice(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffff)/65535.f;}
    static float noise(V p){
        int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);float u=p.x-x,v=p.y-y,w=p.z-z;
        u=u*u*(3-2*u);v=v*v*(3-2*v);w=w*w*(3-2*w);
        auto L=[&](int i,int j,int k){return lattice(x+i,y+j,z+k);};
        float a=lerp(lerp(L(0,0,0),L(1,0,0),u),lerp(L(0,1,0),L(1,1,0),u),v);
        float b=lerp(lerp(L(0,0,1),L(1,0,1),u),lerp(L(0,1,1),L(1,1,1),u),v);
        return lerp(a,b,w);
    }
    static float crease(V p){
        V q{p.x*.045f,p.y*.013f,p.z*.045f};
        float a=1-fabsf(2*noise(q)-1),b=1-fabsf(2*noise(q*2.3+V{7,3,1})-1);
        return a*a*1.5f+b*b*.5f;
    }
    V shade(V p,V n,Mat m,V view,int depth)const{
        Surface s=surface(m);
        if(m==CLOTH){
            const float e=.7f;float c=crease(p);
            V g{crease(p+V{e,0,0})-c,crease(p+V{0,e,0})-c,crease(p+V{0,0,e})-c};
            g=g*(1/e);g=g-n*dp(g,n);
            n=unit(n-g*look.crease);
        }
        float nv=max(.02f,dp(n,view));
        // ambient occlusion from the distance field along the normal
        float ao=1,w=.9f;
        for(float h:{2.5f,6.f,13.f,28.f,56.f}){
            float d=rig.at(p+n*h,h).d;
            ao-=w*max(0.f,h-d)/h*.38f;w*=.72f;
        }
        ao=clamp(ao,0.f,1.f);ao*=ao;
        float up=dp(n,cam.b);
        V ambient=blend(look.floor,look.sky,.5f+.5f*up)*ao;
        V diffuse,spec;
        float rough=s.rough,a=rough*rough;
        for(auto& l:lamps){
            float nl=dp(n,l.dir);
            float wrap=m==CLOTH||m==LINING?.18f:0;
            float lit=max(0.f,(nl+wrap)/(1+wrap));
            if(lit<=0)continue;
            float soft=1;
            rig.trace(p+n*.35f,l.dir,.2f,900,nullptr,l.sharp,&soft);
            soft=soft*soft*(3-2*soft);
            if(soft<=0)continue;
            diffuse+=l.power*(lit*soft);
            if(nl<=0)continue;
            V h=unit(l.dir+view);
            float nh=max(0.f,dp(n,h)),vh=max(0.f,dp(view,h));
            float k=a*.5f,g=1/((nv*(1-k)+k)*(nl*(1-k)+k)*4);
            V fr=s.f0+(V{1,1,1}-s.f0)*powf(1-vh,5);
            spec+=l.power*fr*(min(ggx(nh,max(a,.02f)),40.f)*g*nl*soft);
        }
        V fr=s.f0+(V{1,1,1}-s.f0)*(powf(1-nv,5)*(1-rough*.7f));
        V r=n*(2*dp(n,view))-view;
        V mirror;
        float so=clamp(ao+nv*.4f,0.f,1.f);
        bool sharp=rough<.3f&&depth==0&&!proof;
        if(sharp||(rough<.3f&&depth==0&&m!=CLOTH)){
            Hit h;
            float t=rig.trace(p+n*.4f,r,.3f,700,&h);
            if(t>0){
                V q=p+n*.4f+r*t;
                mirror=shade(q,rig.normal(q),Mat(h.m),-r,1);
            }else mirror=env(r);
        }else mirror=env(r)*so;
        if(rough>.3f){ // rough reflectors see a blurred surrounding
            V wide=blend(look.floor,look.sky,.5f+.5f*dp(r,cam.b))*1.15;
            mirror=blend(mirror,wide*so,min(1.f,(rough-.3f)*1.7f));
        }
        spec+=mirror*fr;
        V rgb=s.metal?s.albedo*(ambient+diffuse)*.35+spec:s.albedo*(ambient+diffuse)+spec;
        if(m==CLOTH){
            float sheen=powf(1-nv,3.2f);
            rgb+=(ambient+diffuse*.6)*s.albedo*(sheen*.5f);
            rgb=rgb*look.cloth;
        }
        return rgb+s.emit;
    }
};
// The traced character, premultiplied linear RGBA.
struct Sprite {
    int w=0,h=0;double res=1,ax=0,ay=0;       // pixels per model unit, anchor in pixels
    vector<float> px;
    cairo_surface_t* surface=nullptr;
    void trace(const Rig& rig,const Look& look,F cam,double density,int grid){
        res=density;
        float lo[3]={1e9,1e9,1e9},hi[3]={-1e9,-1e9,-1e9};
        for(auto& q:rig.parts)for(int i=0;i<8;i++){
            V c=cam.in(q.f.out({i&1?q.hi.x:q.lo.x,i&2?q.hi.y:q.lo.y,i&4?q.hi.z:q.lo.z}));
            lo[0]=min(lo[0],c.x);lo[1]=min(lo[1],c.y);lo[2]=min(lo[2],c.z);
            hi[0]=max(hi[0],c.x);hi[1]=max(hi[1],c.y);hi[2]=max(hi[2],c.z);
        }
        ax=ceil(-lo[0]*res)+2;ay=ceil(hi[1]*res)+2;
        w=int(ax+ceil(hi[0]*res))+2;h=int(ay+ceil(-lo[1]*res))+2;
        px.assign(size_t(w)*h*4,0);
        Shader sh(rig,look,cam);
        float zf=hi[2]+20,zb=lo[2]-20;
        V dir=-cam.c;
        #pragma omp parallel for schedule(dynamic,4)
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float acc[4]={0,0,0,0};
            for(int j=0;j<grid;j++)for(int i=0;i<grid;i++){
                // rotated grid
                double u=(i+.5+(j+.5)/grid-.5)/grid,v=(j+.5-(i+.5)/grid+.5)/grid;
                u-=floor(u);v-=floor(v);
                V o=cam.out({(x+u-ax)/res,(ay-y-v)/res,zf});
                Hit hit;
                float t=rig.trace(o,dir,0,zf-zb,&hit);
                if(t<0)continue;
                V p=o+dir*t;
                V c=sh.shade(p,rig.normal(p),Mat(hit.m),cam.c,0);
                c=blend(c,look.haze,look.veil);
                acc[0]+=c.x;acc[1]+=c.y;acc[2]+=c.z;acc[3]+=1;
            }
            float* d=&px[(size_t(y)*w+x)*4];
            for(int k=0;k<4;k++)d[k]=acc[k]/(grid*grid);
        }
        surface=cairo_image_surface_create_for_data((unsigned char*)px.data(),CAIRO_FORMAT_RGBA128F,w,h,w*16);
    }
    // Paint with the sole anchor at the current origin; user units are model units, y down.
    void paint()const{
        save();scale(1/res,1/res);translate(-ax,-ay);
        cairo_set_source_surface(cr,surface,0,0);
        cairo_pattern_set_filter(cairo_get_source(cr),CAIRO_FILTER_GOOD);
        cairo_paint(cr);restore();
    }
};
}
