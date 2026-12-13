// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "base.h"
#include "light.h"
#include "weather.h"
#include "landscape.h"
#include "water.h"
#include "boughs.h"
#include "scenes.h"

static constexpr int tile=24;
struct Projected {
    V a,b,c;
    float inv;
    int x0,x1,y0,y1;
};
static std::vector<Projected> projected;
static std::vector<std::vector<int>> bins;
static int nx,ny;
static std::vector<V> exposed;
static std::vector<float> spray;
static std::vector<unsigned char> closeFocus;
static float subX[32],subY[32];
static void prepare(){
    nx=(W+tile-1)/tile;ny=(H+tile-1)/tile;
    bins.resize(nx*ny);
    projected.resize(faces.size());
    for(int i=0;i<int(faces.size());i++){
        auto &f=faces[i];auto &p=projected[i];
        V a=cam.project(f.a),b=cam.project(f.b),c=cam.project(f.c);
        if(std::min({a.z,b.z,c.z})<.1f)continue;
        int x0=std::max(0,int(std::min({a.x,b.x,c.x}))),x1=std::min(W-1,int(std::max({a.x,b.x,c.x})));
        int y0=std::max(0,int(std::min({a.y,b.y,c.y}))),y1=std::min(H-1,int(std::max({a.y,b.y,c.y})));
        if(x1<x0||y1<y0)continue;
        a.z=1/a.z;b.z=1/b.z;c.z=1/c.z;
        b-=a;c-=a;
        float det=b.x*c.y-c.x*b.y;
        if(fabsf(det)<.00001f)continue;
        p={a,b,c,1/det,x0,x1,y0,y1};
        for(int y=y0/tile;y<=y1/tile;y++)
            for(int x=x0/tile;x<=x1/tile;x++)bins[y*nx+x].push_back(i);
    }
    for(int i=0;i<spp;i++){
        int jump=spp==32?13:spp==16?7:spp==8?3:spp==6?5:1;
        subX[i]=(i+.5f)/spp;subY[i]=((i*jump+spp/2)%spp+.5f)/spp;
    }
    for(int k=0;k<64;k++){
        disk[k]=V{cosf(k*2.399963f),sinf(k*2.399963f),0}*sqrtf(((k*17)%31+1.f)/31);
    }
}

// Multisample the silhouette, depth and subpixel details. All the samples
// covering the same primitive in a pixel share its BRDF evaluation.
template<bool depthOnly>
static void drawTile(int index) {
    int X0=index%nx*tile,Y0=index/nx*tile;
    int X1=std::min(X0+tile,W),Y1=std::min(Y0+tile,H);
    int count=depthOnly?1:spp;
    alignas(64) float invz[tile*tile*32];
    int id[tile*tile*32];
    std::fill_n(invz,tile*tile*count,0.f);
    if(!depthOnly)std::fill_n(id,tile*tile*count,-1);
    for(int k:bins[index]){
        auto &p=projected[k];
        int x0=std::max(X0,p.x0),x1=std::min(X1-1,p.x1);
        int y0=std::max(Y0,p.y0),y1=std::min(Y1-1,p.y1);
        V a=p.a,b=p.b,c=p.c;
        float du=c.y*p.inv,dv=-b.y*p.inv,eu=-c.x*p.inv,ev=b.x*p.inv;
        float pu=.5f*(fabsf(du)+fabsf(eu)),pv=.5f*(fabsf(dv)+fabsf(ev));
        for(int y=y0;y<=y1;y++){
            float ry=y+.5f-a.y;
            for(int x=x0;x<=x1;x++){
                float rx=x+.5f-a.x;
                float u=rx*du+ry*eu,v=rx*dv+ry*ev;
                int j=((y-Y0)*tile+x-X0)*count;
                if(depthOnly){
                    if(u>=0&&v>=0&&u+v<=1)invz[j]=std::max(invz[j],a.z+u*b.z+v*c.z);
                }else{
                    if(u < -pu||v < -pv||u+v>1+pu+pv)continue;
                    #pragma omp simd
                    for(int s=0;s<count;s++){
                        float xx=subX[s]-.5f,yy=subY[s]-.5f;
                        float w=u+xx*du+yy*eu,t=v+xx*dv+yy*ev;
                        float z=a.z+w*b.z+t*c.z;
                        if(w>=0&&t>=0&&w+t<=1&&z>invz[j+s]){
                            invz[j+s]=z;id[j+s]=k;
                        }
                    }
                }
            }
        }
    }
    for(int y=Y0;y<Y1;y++)for(int x=X0;x<X1;x++){
        int j=((y-Y0)*tile+x-X0)*count;
        if(depthOnly){
            frontDepth[y*W+x]=invz[j]>0?1/invz[j]:1.e4f;
            continue;
        }
        V ray=cam.ray(x+.5f,y+.5f),acc{};
        // The common case is a single depth layer. Split mixed silhouettes
        // before integrating mist, so far clouds do not bleed across them.
        int hit[32],qty[32],num=0,empty=0;
        float zs[32],sx[32],sy[32];
        for(int s=0;s<count;s++){
            int h=id[j+s];
            if(h<0){empty++;continue;}
            int f=0;while(f<num&&hit[f]!=h)f++;
            if(f==num){hit[f]=h;qty[f]=0;sx[f]=sy[f]=zs[f]=0;num++;}
            qty[f]++;zs[f]+=invz[j+s];sx[f]+=subX[s];sy[f]+=subY[s];
        }
        if(empty)acc+=atmosphere(ray,x,y,1.e4f,{})*empty;
        V sum[3]={};float weight[3]={},depth[3]={};
        int groups=0;
        for(int i=0;i<num;i++){
            auto &f=faces[hit[i]];
            if(f.mat==FOAM)spray[y*W+x]+=float(qty[i])/count;
            V d=cam.ray(x+sx[i]/qty[i],y+sy[i]/qty[i]);
            float z=qty[i]/zs[i];
            if(!closeFocus.empty()&&z<(scene==3?24.f:22.f))closeFocus[y*W+x]=1;
            V N=norm(cross(f.b-f.a,f.c-f.a));
            if(dot(N,d)>0)N=-N;
            if(f.mat==CLIFF)N=karstNormal(hit[i],cam.eye+d*z,N);
            float occ=occlusion(N,d,x,y,z);
            V c=illuminate(f,N,d,z,occ);
            int l=0;while(l<groups&&l<2&&fabsf(depth[l]-z*weight[l])>weight[l]*3)l++;
            groups=std::max(groups,l+1);
            weight[l]+=qty[i];depth[l]+=z*qty[i];sum[l]+=c*qty[i];
        }
        for(int l=0;l<groups;l++)
            acc+=atmosphere(ray,x,y,depth[l]/weight[l],sum[l]/weight[l])*weight[l];
        exposed[y*W+x]=acc/count;
    }
}

static float shoulder(float x) {
    return x*(1.62f*x+.16f)/(x*(1.59f*x+.61f)+.18f);
}
static void finish(const char *path) {
    // A shallow circle of confusion in front of the focus plane. Extend
    // edges a few pixels onto the background, without defocusing the house.
    if(scene==3||scene==5){
        std::vector<V> copy=exposed;
        int r=std::max(1,int(W*(scene==3?.00145f:.00082f)));
        #pragma omp parallel for schedule(dynamic,4)
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=y*W+x;
            V sum{};float weight=0;bool active=false;
            for(int j=-r;j<=r;j++)for(int k=-r;k<=r;k++){
                float w=sat(r+.4f-sqrtf(float(j*j+k*k)));
                if(!w)continue;
                int t=std::clamp(y+j,0,H-1)*W+std::clamp(x+k,0,W-1);
                active|=closeFocus[t]!=0;
                sum+=copy[t]*w;weight+=w;
            }
            if(active)exposed[i]=sum/weight;
        }
    }
    for(auto &f:fireflies){
        V p=cam.project(f.pos);
        int x=int(p.x),y=int(p.y);
        if(unsigned(x)>=unsigned(W)||unsigned(y)>=unsigned(H))continue;
        if(frontDepth[y*W+x]<p.z-f.range*1.4f)continue;
        float r=std::max(.47f,f.range*cam.focal/p.z),ext=7*r;
        for(int j=std::max(0,int(y-ext));j<std::min(H,int(y+ext+1));j++)
            for(int i=std::max(0,int(x-ext));i<std::min(W,int(x+ext+1));i++){
                float d=(sq(i+.5f-p.x)+sq(j+.5f-p.y))/sq(r);
                exposed[j*W+i]+=f.col*(.115f*expf(-.41f*d)+.019f*expf(-.091f*d));
            }
    }
    if(scene==1){
        // Average along projected trajectories during a short shutter
        // interval. Only the spray contributes to this moving layer.
        V b=cam.project(cataract);
        std::vector<V> before=exposed;
        #pragma omp parallel for
        for(int i=0;i<W*H;i++){
            int x=i%W,y=i/W;
            float h=(y-b.y)/H;
            if(h<-.041f||fabsf(x-b.x)>.42f*H)continue;
            float speed=sm(0,.26f,h);
            float shift=.044f+.12f*speed+(x-b.x)/H*.46f;
            float radius=H*(.00105f+.00331f*speed);
            for(V p:impacts){
                V t=cam.project(p);
                radius*=.31f+.69f*sm(.023f,.114f,hypotf(t.x-x,t.y-y)/H);
            }
            V c{};float sum=0,coverage=0;
            for(int j=-int(radius);j<=int(radius);j++){
                int n=i+W*j+int(roundf(j*shift));
                if(unsigned(n)>=unsigned(W*H))continue;
                float w=1-sq(j/std::max(radius,.01f));
                float spread=.22f*sm(1200,3600,W);
                c+=(before[n]*(1-2*spread)+(before[std::max(0,n-1)]+before[std::min(W*H-1,n+1)])*spread)*w;
                coverage+=w*spray[n];
                sum+=w;
            }
            float w=std::max(spray[i],sm(0,.21f,coverage/sum)*(.56f+.44f*sm(.008f,.084f,h)));
            exposed[i]=mix(before[i],c/sum,.79f*w);
        }
    }
    std::vector<V> bloom(exposed.size());
    // Downsample a pyramid in linear radiance, then reconstruct diffusion
    // with several different angular radii.
    int w=W,h=H;
    std::vector<V> a=exposed;
    for(auto &c:a)c*=sat((std::max({c.x,c.y,c.z})-.24f)*1.38f);
    for(int l=1;l<=8;l++){
        int u=(w+1)/2,v=(h+1)/2;
        std::vector<V>b(u*v);
        #pragma omp parallel for
        for(int i=0;i<u*v;i++){
            int x=(i%u)*2,y=(i/u)*2;
            V s{};
            for(int j=-1;j<=2;j++)for(int k=-1;k<=2;k++){
                float f=(j==0||j==1?3:1)*(k==0||k==1?3:1);
                s+=a[std::clamp(y+j,0,h-1)*w+std::clamp(x+k,0,w-1)]*f;
            }
            b[i]=s/64;
        }
        w=u;h=v;a.swap(b);
        float radius=float(1<<l)/W;
        if(radius<.0007f)continue;
        #pragma omp parallel for
        for(int i=0;i<W*H;i++){
            float x=std::clamp(((i%W)+.5f)/(1<<l)-.5f,0.f,w-1.001f);
            float y=std::clamp(((i/W)+.5f)/(1<<l)-.5f,0.f,h-1.001f);
            int q=int(y)*w+int(x);
            V c=mix(mix(a[q],a[q+1],x-int(x)),mix(a[q+w],a[q+w+1],x-int(x)),y-int(y));
            bloom[i]+=c*(scene==6?.068f:.035f);
        }
    }
    std::vector<unsigned char> rgb(size_t(W)*H*3);
    #pragma omp parallel for
    for(int i=0;i<W*H;i++){
        float u=(i%W+.5f)/W,v=(i/W+.5f)/H;
        float vignette=1-.84f*(sq(u-.5f)+sq(v-.5f));
        V c=(exposed[i]+bloom[i])*vignette*(.54f+.46f*sm(.0f,.22f,v));
        float peak=std::max({c.x,c.y,c.z});
        if(peak>.048f)c*=mix((.048f+.044f*(1-expf(-22*(peak-.048f))))/peak,1.f,sm(.015f,.164f,v));
        auto convert=[](float t){
            float mapped=sat(shoulder(std::max(0.f,t)));
            return 255.f*sat(mapped<=.0031308f?12.92f*mapped:1.055f*powf(mapped,1/2.4f)-.055f);
        };
        exposed[i]={convert(c.x),convert(c.y),convert(c.z)};
    }
    // Carry the rounding residual into neighbours in a serpentine pass.
    // Preserve the mean of sub-level gradients without random grain.
    for(int y=0;y<H;y++){
        int dir=(y&1)?-1:1;
        for(int k=0;k<W;k++){
            int x=dir>0?k:W-1-k,i=y*W+x;
            V c=exposed[i];
            auto code=[](float x){return (unsigned char)std::clamp(int(x+.5f),0,255);};
            auto out=rgb.data()+3*i;
            out[0]=code(c.x);out[1]=code(c.y);out[2]=code(c.z);
            V e=(c-V{float(out[0]),float(out[1]),float(out[2])})/16;
            if(k+1<W)exposed[i+dir]+=e*7;
            if(y+1<H){
                if(k)exposed[i+W-dir]+=e*3;
                exposed[i+W]+=e*5;
                if(k+1<W)exposed[i+W+dir]+=e;
            }
        }
    }
    FILE *out=fopen(path,"wb"); if(!out)exit(1);
    png_structp p=png_create_write_struct(PNG_LIBPNG_VER_STRING,nullptr,nullptr,nullptr);
    png_infop info=png_create_info_struct(p);
    png_init_io(p,out);
    png_set_IHDR(p,info,W,H,8,PNG_COLOR_TYPE_RGB,0,0,0);
    png_set_sRGB(p,info,PNG_sRGB_INTENT_PERCEPTUAL);
    png_set_compression_level(p,3);
    png_write_info(p,info);
    for(int y=0;y<H;y++)png_write_row(p,rgb.data()+y*W*3);
    png_write_end(p,nullptr);png_destroy_write_struct(&p,&info);fclose(out);
}
int main(int argc,char **argv){
    if(argc!=5)return 2;
    scene=atoi(argv[2]);W=atoi(argv[3]);H=W*9/16;spp=atoi(argv[4]);
    if(W<640||W>3840||W%16||scene<1||scene>6||spp<1||spp>32)return 2;
    double start=omp_get_wtime();
    auto log=[&](const char* msg){fprintf(stderr,"[%d] %s %.2f s\n",scene,msg,omp_get_wtime()-start);};
    seed=248061u+391u*scene;
    faces.reserve(2000000);
    compose();
    fprintf(stderr,"%s  %d x %d  %d spp  %zu triangles\n",argv[1],W,H,spp,faces.size());
    lightMap.create();prepare();
    frontDepth.resize(W*H);exposed.resize(W*H);
    if(scene==1)spray.resize(W*H);
    if(scene==3||scene==5)closeFocus.resize(W*H);
    #pragma omp parallel for schedule(dynamic,4)
    for(int i=0;i<nx*ny;i++)drawTile<true>(i);
    log("geometry");
    weather();
    log("cloud field");
    #pragma omp parallel for schedule(dynamic,1)
    for(int i=0;i<nx*ny;i++)drawTile<false>(i);
    log("radiance");
    finish(argv[1]);
    log("complete");
}
