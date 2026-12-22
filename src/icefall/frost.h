// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Winter: fields of snow, mountains, frozen falls, icicles and laden pines.
namespace frost {

static V snow,ice,rock,rockWarm;
static V stoneTone(V p){return mix(rock,rockWarm,sm(.4f,.85f,noise(V{p.x*.06f,p.y*.45f,p.z*.06f})));}

using Field=std::function<float(float,float)>;

// A height field with a normal at every corner, so the snow lies smooth.
// `pick` chooses the surface of each patch.
static void field(const Field &h,float x0,float x1,float z0,float z1,float step,
                  const std::function<int(V,V,V&)> &pick){
    int nx=int((x1-x0)/step)+1,nz=int((z1-z0)/step)+1,w=nx+3;
    std::vector<float> y(size_t(w)*(nz+3));
    #pragma omp parallel for
    for(int k=0;k<nz+3;k++)for(int i=0;i<w;i++)y[size_t(k)*w+i]=h(x0+(i-1)*step,z0+(k-1)*step);
    auto at=[&](int i,int k){return y[size_t(k+1)*w+i+1];};
    auto P=[&](int i,int k){return V{x0+i*step,at(i,k),z0+k*step};};
    auto N=[&](int i,int k){return norm(V{at(i-1,k)-at(i+1,k),2*step,at(i,k-1)-at(i,k+1)});};
    for(int k=0;k<nz;k++)for(int i=0;i<nx;i++){
        V a=P(i,k),b=P(i+1,k),c=P(i+1,k+1),d=P(i,k+1);
        V na=N(i,k),nb=N(i+1,k),nc=N(i+1,k+1),nd=N(i,k+1);
        V col;
        int mat=pick((a+b+c+d)*.25f,norm(na+nb+nc+nd),col);
        geology::record(a,b,c,na,nb,nc,col,mat);
        geology::record(c,d,a,nc,nd,na,col,mat);
    }
}
static int allSnow(V p,V,V &col){col=snow*(.95f+.07f*noise(p*.3f));return SNOW;}
static void drifts(const Field &h,float x0,float x1,float z0,float z1,float step){field(h,x0,x1,z0,z1,step,allSnow);}

// Mountains: sharp ridges running down from each summit, snow on every
// slope that can hold it and bare rock where it is too steep.
struct Summit{float x,z,r,h;};
static float ridges(float x,float z,float salt){
    float s=0,a=1,f=1,carry=1;
    for(int i=0;i<5;i++){
        float n=1-fabsf(signedN(V{x*f+salt,i*3.7f,z*f}));
        n*=n;
        s+=a*n*carry;carry=sat(n*1.5f);
        a*=.5f;f*=2.07f;
    }
    return s;
}
static void mountains(const std::vector<Summit> &tops,float base,float x0,float x1,float z0,float z1,float step,float rough=.62f){
    // Shoulders and lesser peaks join the summits into one range.
    std::vector<Summit> all=tops;
    for(const Summit &t:tops)for(int i=0;i<4;i++){
        float a=i*1.7f+rnd(0,1.2f),d=t.r*rnd(.34f,.62f);
        all.push_back({t.x+d*cosf(a),t.z+.7f*d*sinf(a),t.r*rnd(.5f,.72f),t.h*rnd(.48f,.74f)});
    }
    Field h=[=](float x,float z){
        float best=0;
        for(const Summit &t:all){
            float wx=x+.12f*t.r*signedN(V{x*2.1f/t.r,t.x,z*2.1f/t.r}),wz=z+.12f*t.r*signedN(V{x*2.1f/t.r,t.x+9,z*2.1f/t.r});
            float d=hypotf(wx-t.x,wz-t.z)/t.r;
            if(d<1)best=std::max(best,t.h*powf(1-d,1.06f));
        }
        float r=ridges(x*.021f,z*.021f,tops[0].x*.1f);
        return base-1.5f+best*(1-rough*.6f+rough*r*.68f);
    };
    field(h,x0,x1,z0,z1,step,[&](V p,V n,V &col){
        (void)n;
        col=snow*(.93f+.08f*noise(p*.2f));return int(PEAK);
    });
}

// Icicles grow from a line; the longest hang where most water arrives.
static void icicle(V p,float l,float r,V col){
    const int n=7,sides=7;
    float phase=rnd(0,TAU),lean=rnd(-.02f,.02f);
    V prev=p+Y*r*1.2f;float pr=r*1.25f;
    for(int i=1;i<=n;i++){
        float t=float(i)/n;
        V q=p-Y*(l*t)+axis(phase)*(lean*l*t*t);
        float qr=r*powf(1-t,.8f)*(1+.13f*sinf(t*17+phase));
        tube(prev,q,pr,qr,sides,col*(.92f+.16f*t),ICE);
        prev=q;pr=qr;
    }
}
static void icicles(V a,V b,int n,float longest,float radius,V col){
    float s1=rnd(0,TAU);
    for(int i=0;i<n;i++){
        float t=(i+rnd())/n;
        V p=mix(a,b,t)+V{rnd(-1,1),0,rnd(-1,1)}*(radius*1.6f);
        float swell=.45f+.35f*sinf(t*9+s1)+.2f*sinf(t*23+2*s1);
        float l=longest*(.06f+.94f*powf(rnd(),1.8f)*sat(swell))*(.4f+.6f*sqrtf(sinf(PI*sat(t))));
        icicle(p,l,radius*rnd(.45f,1.f)*(.45f+.55f*sqrtf(l/longest)),col*rnd(.88f,1.12f));
    }
}

// A frozen fall: a body of organ pipes under one skin. Some pipes reach the
// ground and swell there, others end in the air as spears.
struct Pipe{float x,w,top,bottom,tip,out;};
struct Organ {
    float x0,x1,top,foot;
    std::function<float(float,float)> face;   // z of the rock behind
    float bulge=1.6f;
    int pipes=22,spears=12;
    std::vector<Pipe> list;
    void plan(float grounded=.62f){
        float w=x1-x0,h=top-foot;
        for(int i=0;i<pipes;i++){
            float x=mix(x0+.03f*w,x1-.03f*w,(i+rnd(.1f,.9f))/pipes);
            bool g=rnd()<grounded;
            list.push_back({x,w*rnd(.038f,.1f),top+.1f,g?foot-.6f:foot+h*rnd(.22f,.72f),g?0:h*rnd(.07f,.19f),0});
        }
        for(int i=0;i<spears;i++){
            float x=mix(x0+.1f*w,x1-.1f*w,rnd());
            bool g=rnd()<.5f;
            float t=foot+h*rnd(.5f,.88f);
            list.push_back({x,w*rnd(.03f,.075f),t,g?foot-.6f:t-h*rnd(.15f,.34f),g?0:h*rnd(.05f,.12f),w*rnd(.05f,.12f)});
        }
    }
    float thick(float x,float y)const{
        float u=(x-x0)/(x1-x0),h=top-foot;
        float edge=sqrtf(sat(sinf(PI*sat(u))));
        float t=.28f*edge*sm(foot-1.5f,foot+2,y)*sm(top+.2f,top-.4f,y)*(.7f+.6f*noise(V{x*2.3f,y*.3f,5}));
        for(const Pipe &p:list){
            float wander=.25f*p.w*sinf(y*.55f+p.x*5);
            float dx=(x-p.x-wander)/p.w;
            if(fabsf(dx)>=1||y>p.top||y<p.bottom)continue;
            float f=(y-p.bottom)/(p.top-p.bottom);
            float prof=1-.25f*f+.13f*sinf(p.x*7+y*1.3f)+.08f*sinf(y*3.1f+p.x*3)+.04f*sinf(y*7.3f+p.x*11);
            if(p.tip>0)prof*=powf(sat((y-p.bottom)/p.tip),.6f);
            else prof*=1+.9f*sm(foot+.17f*h,foot,y);
            prof*=sqrtf(sat((p.top-y)/((p.out>0?.16f:.05f)*h)));
            float d=p.w*prof*sqrtf(1-dx*dx)*(1+.08f*sinf(dx*13+y*.4f))+p.out*sqrtf(sat(prof))*(1-.5f*dx*dx);
            t=std::max(t,d)+.18f*std::min(t,d);
        }
        return t;
    }
    V at(float x,float y,float *th=nullptr)const{
        float t=thick(x,y);
        if(th)*th=t;
        return {x,y,face(x,y)+t*bulge};
    }
    void make(V col,int nx=460,int ny=560){
        float xa=x0-.6f,xb=x1+.6f,ya=foot-.7f,yb=top+.1f;
        int w=nx+1;
        std::vector<V> pos(size_t(w)*(ny+1)),nor(pos.size());
        std::vector<float> th(pos.size());
        #pragma omp parallel for
        for(int k=0;k<=ny;k++)for(int i=0;i<=nx;i++)
            pos[size_t(k)*w+i]=at(mix(xa,xb,float(i)/nx),mix(yb,ya,float(k)/ny),&th[size_t(k)*w+i]);
        #pragma omp parallel for
        for(int k=0;k<=ny;k++)for(int i=0;i<=nx;i++){
            V du=pos[size_t(k)*w+std::min(nx,i+1)]-pos[size_t(k)*w+std::max(0,i-1)];
            V dv=pos[size_t(std::max(0,k-1))*w+i]-pos[size_t(std::min(ny,k+1))*w+i];
            nor[size_t(k)*w+i]=norm(cross(du,dv));
        }
        for(int k=0;k<ny;k++)for(int i=0;i<nx;i++){
            size_t a=size_t(k)*w+i,b=a+1,d=a+w,c=d+1;
            if(std::max({th[a],th[b],th[c],th[d]})<.07f)continue;
            V m=(pos[a]+pos[c])*.5f;
            V tone=col*(.88f+.24f*noise(m*V{1.9f,.3f,1}));
            geology::record(pos[a],pos[d],pos[c],nor[a],nor[d],nor[c],tone,ICE);
            geology::record(pos[c],pos[b],pos[a],nor[c],nor[b],nor[a],tone,ICE);
        }
        // Real spears under each pipe that stops short, and a fringe along the lip.
        for(const Pipe &p:list)if(p.tip>0){
            float y=p.bottom+p.tip*.8f,z=face(p.x,p.bottom)+(p.out+p.w*.45f)*bulge;
            icicles(V{p.x-p.w*.7f,y,z},V{p.x+p.w*.7f,y,z},8,p.tip*1.7f,p.w*.13f,col);
        }
    }
};

// A smooth cushion of snow, a little uneven, sagging over what it lies on.
static void pillow(V p,V r,int n=40){
    int m=n/3;
    float salt=rnd(0,50);
    auto at=[&](int i,int j){
        float a=TAU*i/n,b=float(j)/m;
        V d=axis(a);
        float w=1+.11f*signedN(d*1.4f+one*salt)+.05f*signedN(d*3.3f+one*salt);
        float out=sinf(b*PI*.62f)/sinf(PI*.5f),up=cosf(b*PI*.62f);
        return p+V{d.x*r.x*w*out,r.y*(up+.07f*signedN(V{d.x*out*2,salt,d.z*out*2})),d.z*r.z*w*out};
    };
    V tone=snow*rnd(.95f,1.02f);
    auto nor=[&](int i,int j){
        if(j==0)return Y;
        V k=cross(at(i,j+1)-at(i,j-1),at(i+1,j)-at(i-1,j));
        k=norm(k);
        return dot(k,at(i,j)-p+Y*.2f*r.y)<0?-k:k;
    };
    for(int j=0;j<m;j++)for(int i=0;i<n;i++){
        V a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
        V na=nor(i,j),nb=nor(i+1,j),nc=nor(i+1,j+1),nd=nor(i,j+1);
        if(j)geology::record(a,b,c,na,nb,nc,tone,SNOW);
        geology::record(c,d,a,nc,nd,na,tone,SNOW);
    }
}
// A stone with its cap of snow.
static void capped(V p,float r,float flat=.62f,int q=2){
    float a=rnd(0,TAU),rx=r*rnd(.9f,1.25f),ry=r*flat*rnd(.95f,1.45f),rz=r*rnd(.85f,1.15f);
    boulder(p,{rx,ry,rz},stoneTone(p)*rnd(.7f,1.15f),a,8,CLIFF,q);
    // The cap follows the longer side of the stone.
    float c=fabsf(cosf(a)),s=fabsf(sinf(a)),deep=std::max(.42f*ry,.27f*r);
    pillow(p+Y*(ry*.74f),{(rx*c+rz*s)*.74f,deep*rnd(.95f,1.35f),(rx*s+rz*c)*.74f},r<.3f?18:r<.7f?28:44);
}
// A fir with snow on its boughs.
static void fir(V p,float h){
    float d=len(p-cam.eye);
    pine(p-Y*.02f*h,h,d<62?2:d<95?1:0);
}
} // namespace frost
