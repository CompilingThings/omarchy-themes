// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <cstring>
#include "base.h"
#include "light.h"
#include "weather.h"
#include "landscape.h"
#include "water.h"
#include "plants.h"
#include "terrain.h"
#include "frost.h"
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
static float subX[32],subY[32];
static void prepare(){
    nx=(W+tile-1)/tile;ny=(H+tile-1)/tile;
    bins.resize(nx*ny);
    projected.resize(faces.size());
    for(int i=0;i<int(faces.size());i++){
        auto &f=faces[i];auto &p=projected[i];
        if(f.mat==SHADE)continue;   // casts shade, is never seen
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

// The lake is a plane mirror: take the shaded reflection, then lay ripples
// and the colour of the water body over it.
static std::vector<V> warp;   // per pixel: reflection shift in x and y, weight
// Still water. `c` is the reflected colour already shaded. The surface is
// a height field of slow swell plus rings from every registered
// disturbance; its slope tilts the fresnel term and the glints here, and
// is stored so the reflection itself can be bent after the frame is done.
// High frequencies fade with distance so nothing aliases into steps.
static float cellEdge(V p,float &pair){
    int ix=int(floorf(p.x)),iz=int(floorf(p.z));
    float d1=9,d2=9;uint32_t h1=0,h2=0;
    for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){
        uint32_t h=grid(ix+a,iz+b,91);
        float d=hypotf(p.x-(ix+a+.1f+.8f*value(h)),p.z-(iz+b+.1f+.8f*value(h+1)));
        if(d<d1){d2=d1;h2=h1;d1=d;h1=h;}else if(d<d2){d2=d;h2=h;}
    }
    pair=value(h1^h2);
    return d2-d1;
}
// Clear black ice. Cracks are sheets that go down from the surface, so they
// are looked up again at every depth along the bent line of sight; bubbles
// froze in stacks on their way up.
static V clearIce(V c,V ps,V E,int px,int py,float dist){
    float pixel=dist/cam.focal;
    V in=V{-E.x,0,-E.z}*(1/(1.31f*sqrtf(1-(1-sq(E.y))/1.716f)));
    float sunny=visibleSun(ps,Y,sun.y);
    V lightIn=dome*.9f+key*(.05f+.5f*sunny);
    float veil=noise(ps*V{.21f,1,.34f}+one*3),haze1=noise(ps*V{.9f,1,1.4f}+one*8);
    V under=look.waterBody*(.7f+.7f*veil)+look.iceDeep*lightIn*(.05f+.1f*sq(haze1));
    // Short kinks, no long bends: ice breaks in nearly straight runs.
    V warp2={.13f*signedN(ps*V{.9f,1,.9f})+.05f*signedN(ps*V{3.1f,1,3.1f}),0,.13f*signedN(ps*V{.9f,1,.9f}+one*5)+.05f*signedN(ps*V{3.1f,1,3.1f}+one*8)};
    float white=0;
    const int layers=9;
    for(int k=0;k<layers;k++){
        float down=.5f*sq((k+.2f)/layers);
        V q=ps+in*down;
        float pair;
        float ragged=.05f*signedN(V{q.x*2.3f,down*4,q.z*2.3f});
        float e=cellEdge(q*.17f+warp2*.25f,pair);
        // Each deeper look-up is as wide as the step to it, so a sheet has no rungs.
        float next=.5f*sq((k+1.2f)/layers)-down,spread=k?.62f*next*len(in):0;
        float w=std::max({.0022f,pixel*.17f*.8f,.17f*spread});
        if(pair>.3f)white+=sm(w*2.f,w*.3f,fabsf(e+ragged*.1f-.004f))*(k==0?.62f:.085f*(1-.8f*float(k)/layers))*(.45f+.75f*noise(q*1.7f));
        if(k<4){
            float f=cellEdge(q*.71f+warp2*.6f,pair);
            float v=std::max({.004f,pixel*.71f*.8f,.71f*spread});
            if(pair>.62f)white+=(k==0?.34f:.07f)*sm(v*2.f,v*.3f,fabsf(f+ragged*.2f-.004f))*sm(.4f,.1f,pixel*4)*(1-.22f*k);
        }
        // Flat bubbles, a few large and many small, in loose colonies.
        V b=q*(k%2?2.1f:3.7f)+V{k*3.1f,0,k*1.7f};
        uint32_t h=grid(int(floorf(b.x)),int(floorf(b.z)),k*13+3);
        if(k>0&&value(h)>.6f){
            float r=.08f+.24f*sq(value(h+1));
            float d=hypotf(b.x-floorf(b.x)-.5f-.18f*signedN(b*.0f+one*(h&7)),b.z-floorf(b.z)-.5f);
            float colony=sm(.5f,.72f,noise(q*V{.28f,1,.28f}+one*21));
            white+=.42f*colony*sm(r,r*.8f,d)*(.45f+.55f*sm(r*.55f,r,d))*sm(.5f,.12f,pixel*4)*(1-.09f*k);
        }
    }
    V pale=mix(FOREGROUND,CYAN,.3f)*(dome*1.15f+key*(.04f+.16f*sunny));
    under=mix(under,pale,sat(white));
    float bump=signedN(ps*V{.8f,1,1.1f});
    V n=norm(V{.006f*bump+.0035f*signedN(ps*V{4.1f,1,4.7f}),1,.006f*signedN(ps*V{.9f,1,.7f}+one*4)});
    float fres=look.fresnel+(1-look.fresnel)*powf(1-sat(dot(n,E)),4);
    c=mix(under,c,sat(fres)*(1-.45f*sat(white)));
    float nh=sat(dot(n,norm(E+sun)));
    c+=key*((.5f*powf(nh,1400.f)+.05f*powf(nh,130.f))*sunny);
    // Dry snow blown over the ice in long tongues.
    float blow=.55f*noise(ps*V{.13f,1,.42f}+one*2)+.3f*noise(ps*V{.5f,1,1.6f}+one*6)+.15f*noise(ps*V{2.3f,1,6.1f});
    float cover=sm(.03f,.12f,blow-(.86f-.5f*look.lakeSnow));
    float film=.24f*sm(-.09f,.06f,blow-(.86f-.5f*look.lakeSnow));
    V snow=FOREGROUND*.86f*(dome*.95f+key*(sat(sun.y+.1f*signedN(ps*V{1.1f,1,3.7f}))*sunny+.03f));
    c=mix(c,snow,sat(cover+film*(1-cover)));
    if(px>=0)warp[py*W+px]=V{n.x*cam.focal*.12f,-n.z*cam.focal*.12f,1-sat(cover+white)};
    return c;
}
static V waterSurface(V c,V ps,V E,int px,int py,float dist){
    if(look.frozen>0)return clearIce(c,ps,E,px,py,dist);
    float pixel=dist/cam.focal;
    V g{};
    auto wave=[&](float fx,float fz,float amp,float phase){
        float keep=sm(.45f,.12f,pixel*hypotf(fx,fz));
        if(keep<=0)return;
        float a=ps.x*fx+ps.z*fz+phase+1.3f*sinf(ps.x*fz*.31f-ps.z*fx*.27f+phase);
        float s=amp*keep*cosf(a);
        g.x+=s*fx;g.z+=s*fz;
    };
    wave(.31f,.9f,.0042f,0);wave(-.47f,1.5f,.0026f,1.3f);wave(1.1f,2.6f,.0012f,2.1f);
    wave(-1.9f,4.7f,.0006f,.7f);wave(3.1f,8.3f,.00028f,4.2f);
    g*=look.swell;
    float foam=0;
    V ring{};
    for(const Ripple &s:ripples){
        V d=ps-s.pos;
        if(fabsf(d.y)>.4f)continue;
        d.y=0;
        float dd=len(d);
        if(dd>s.radius*7)continue;
        V dir=d/(dd+1.e-4f);
        float k=6.5f/s.radius;
        float keep=sm(.45f,.12f,pixel*k);
        float env=expf(-dd/(s.radius*1.7f))*sm(0,.25f*s.radius,dd);
        V wave=dir*(s.strength*.03f*env*keep*cosf(dd*k));
        g+=wave;ring+=wave;
        if(s.foam>0){
            // A boil of white water that drifts outward and tears into lace.
            float q=dd/s.radius;
            float r1=1-fabsf(2*noise(ps*V{1.5f,1,1.5f}+s.pos)-1),r2=1-fabsf(2*noise(ps*V{3.9f,1,3.9f}+one*5)-1);
            float r3=1-fabsf(2*noise(ps*V{9.5f,1,9.5f})-1);
            float lace=sm(.74f,.94f,.5f*r1+.34f*r2+.16f*mix(.6f,r3,keep));
            float patch=sm(.5f,.75f,noise(ps*V{.6f,1,.6f}+s.pos*.3f));
            float solid=sm(1.75f,1.05f,q+.5f*(noise(ps*V{2.3f,1,2.3f})-.5f));
            foam=std::max(foam,s.foam*std::max(solid,lace*sm(5.f,1.3f,q)*(.45f+.55f*patch)));
        }
        if(s.edge>0){
            float line=sm(.16f*s.radius+.04f,0,fabsf(dd-s.radius*1.04f))*sm(.3f,.7f,noise(ps*V{5,1,5}+s.pos));
            foam=std::max(foam,s.edge*line);
        }
    }
    g*=look.ripple;
    V n=norm(V{-g.x,1,-g.z});
    float fres=look.fresnel+(1-look.fresnel)*powf(1-sat(dot(n,E)),4);
    // Under the surface: sand and pebbles in the shallows, the colour of
    // the water body where it is deep.
    V under=look.waterBody;
    float depth=1.e3f;
    // Sunlight that reaches this patch of water through the trees.
    float sunny=look.sunBed>0?visibleSun(ps,Y,sun.y):1;
    if(bedLevel){
        depth=ps.y-bedLevel(ps.x,ps.z);
        // The bed is seen where the bent line of sight meets it.
        V pb=ps;
        if(look.pebbles>0){
            V in=E*-1.f;
            float run=std::min(2.5f,std::max(0.f,depth)/std::max(.3f,E.y)*.7f);
            pb=ps+V{in.x,0,in.z}*run+V{g.x,0,g.z}*(6*std::max(0.f,depth));
            depth=.5f*(depth+ps.y-bedLevel(pb.x,pb.z));
        }
        float fine=sm(.4f,.1f,pixel*9);
        float grit=noise(pb*V{2.1f,1,2.1f})+.5f*noise(pb*V{7,1,7})*fine;
        float pebble=sm(.6f,.82f,noise(pb*V{3.3f,5,3.3f}+one*3))*fine;
        float caustic=sm(.55f,.9f,noise(pb*V{1.7f,2,2.3f}+V{g.x,0,g.z}*40))*fine;
        V bed=look.bedTone*(.6f+.3f*grit)*(1-.45f*pebble);
        if(look.pebbles>0){
            // Rounded stones of several tones, dark in the gaps between.
            float sc=(4.6f+2.2f*noise(pb*V{.5f,1,.5f}+one*3))*look.pebbleScale,keep=sm(.5f,.18f,pixel*sc)*sm(.3f,.6f,noise(pb*V{.8f,1,.8f}+one*11)+.25f*sm(.9f,.2f,depth));
            float qx=pb.x*sc+.35f*signedN(pb*V{1.3f,1,1.3f}),qz=pb.z*sc+.35f*signedN(pb*V{1.3f,1,1.3f}+one*7);
            int ix=int(floorf(qx)),iz=int(floorf(qz));
            float d1=9,d2=9;uint32_t id=0;
            for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){
                uint32_t h=grid(ix+a,iz+b,77);
                float fx=ix+a+.15f+.7f*value(h),fz=iz+b+.15f+.7f*value(h+1);
                float d=hypotf(qx-fx,qz-fz);
                if(d<d1){d2=d1;d1=d;id=h;}else if(d<d2)d2=d;
            }
            float size=.36f+.3f*value(id+5),in=d1/size;
            float body=sm(1.05f,.8f,in)*sm(.0f,.1f,d2-d1);
            float pick=value(id+2),shade=.7f+.45f*value(id+3);
            V stoneTone=pick<.42f?look.bedTone*.8f:pick<.72f?mix(look.bedTone,MUTED,.6f)*.95f:pick<.9f?mix(look.bedTone,BROWN,.7f)*.85f:mix(look.bedTone,FOREGROUND,.4f);
            // Each stone is a low dome: lit on top, dark where it meets the sand.
            float dome=sqrtf(std::max(0.f,1-in*in));
            V cobble=stoneTone*shade*(.5f+.6f*dome);
            V sand=bed*(.62f+.2f*noise(pb*V{19,1,19})*keep);
            bed=mix(bed,mix(sand,cobble,body),look.pebbles*keep);
        }
        bed*=1+.35f*caustic*(look.sunBed>0?2.4f*sunny:1.f);
        if(look.pebbles>0){
            // Moss runs on under the edge of the water, and the bank darkens it.
            float shore=sm(.32f,.05f,depth+.12f*(noise(ps*V{1.9f,1,1.9f})-.5f));
            bed=mix(bed,mix(look.mossTint,BROWN,.3f)*(.2f+.16f*grit),shore);
            fres*=1-.75f*shore;
        }
        float clear=expf(-std::max(0.f,depth)*look.murk);
        V bedLight=dome*.8f+key*mix(.2f,.05f+.85f*sunny,sat(look.sunBed));
        under=mix(look.waterBody*(look.sunBed>0?.55f+.6f*sunny:1.f),bed*bedLight,clear);
    }
    c=mix(under,c,sat(fres));
    // The near face of each ring mirrors darker sky, the far face brighter.
    c*=1+std::clamp(look.ringShade*look.ripple*(ring.x*E.x+ring.z*E.z),-.3f,.3f);
    // A thin bright line where the water climbs the shore.
    if(depth<.07f)c+=mix(horizon,key,.35f)*(.1f*look.shoreLine*sm(.07f,.01f,depth)*sm(-.3f,.0f,depth));
    V half=norm(E+sun);
    float nh=sat(dot(n,half));
    c+=key*((.45f*powf(nh,900.f)+.03f*powf(nh,90.f))*look.ripple*sm(.5f,.05f,pixel*4)*sunny);
    if(foam>0){
        V white=FOREGROUND*(dome*.85f+key*.2f)*(.78f+.22f*noise(ps*V{6,1,6}));
        c=mix(c,white,sat(foam));
    }
    for(auto &l:lights){
        V dl=l.pos-ps;float d2=dot(dl,dl),u=d2/sq(l.range);
        if(u<1)c+=l.col*look.waterBody*(.5f*sq(1-u)/(u+.055f));
    }
    if(px>=0){
        float k=cam.focal*.34f*(.12f+.88f*sat(dist/42));
        warp[py*W+px]=V{-g.x*k*.5f,g.z*k,1-sat(foam*1.5f)};
    }
    return c;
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
    // Each pool is a window: its own reflected copy shows only through it,
    // and nothing under its surface shows at all.
    alignas(64) float planeInv[tile*tile];
    int planeId[tile*tile];
    bool anyPool=false;
    if(!pools.empty())for(int y=Y0;y<Y1;y++)for(int x=X0;x<X1;x++){
        V ray=cam.ray(x+.5f,y+.5f);
        int id=-1;float best=1.e9f;
        if(ray.y<-1.e-4f)for(size_t k=0;k<pools.size();k++){
            float t=(pools[k].c.y-cam.eye.y)/ray.y;
            if(t>0&&t<best&&pools[k].holds(cam.eye+ray*t)){id=int(k);best=t;}
        }
        int j=(y-Y0)*tile+x-X0;
        planeId[j]=id;planeInv[j]=id>=0?1/best:0;
        anyPool|=id>=0;
    }
    for(int k:bins[index]){
        auto &p=projected[k];
        int owner=faces[k].mat>>10;
        if(owner&&!anyPool)continue;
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
                float lo=0,hi=1.e9f;
                if(anyPool){
                    int pj=(y-Y0)*tile+x-X0;
                    if(owner){
                        if(planeId[pj]!=owner-1)continue;
                        hi=planeInv[pj]*.9998f;
                    }else if(planeId[pj]>=0)lo=planeInv[pj]*.9998f;
                }
                if(depthOnly){
                    float z=a.z+u*b.z+v*c.z;
                    if(u>=0&&v>=0&&u+v<=1&&z>lo&&z<hi)invz[j]=std::max(invz[j],z);
                }else{
                    if(u < -pu||v < -pv||u+v>1+pu+pv)continue;
                    #pragma omp simd
                    for(int s=0;s<count;s++){
                        float xx=subX[s]-.5f,yy=subY[s]-.5f;
                        float w=u+xx*du+yy*eu,t=v+xx*dv+yy*ev;
                        float z=a.z+w*b.z+t*c.z;
                        if(w>=0&&t>=0&&w+t<=1&&z>invz[j+s]&&z>lo&&z<hi){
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
        auto skyMirror=[&](V dir){
            V far=cam.project(cam.eye+V{dir.x,-dir.y,dir.z}*900);
            V c=skyColor(far.x/W,std::clamp(far.y/H,.02f,.98f));
            if(look.mistMirror>0)c=mix(c,mistGlow(far.x/W,far.y/H),look.mistMirror);
            return mix(c,horizon,look.poolWarm)*look.skyMirror;
        };
        int basin=-1;float basinT=1.e9f;
        if(anyPool){
            int pj=(y-Y0)*tile+x-X0;
            basin=planeId[pj];
            if(basin>=0)basinT=1/planeInv[pj];
        }
        // Samples of this pixel that show open water. Only a pixel that is
        // all water has its reflection bent afterwards; a petal or a stone
        // edge in it would otherwise be drawn twice.
        int wetSamples=0;
        if(empty){
            if(basin>=0){
                V c=waterSurface(skyMirror(ray),cam.eye+ray*basinT,-norm(ray),x,y,basinT);
                acc+=atmosphere(ray,x,y,basinT,c,true)*empty;
                wetSamples+=empty;
            }else if(look.waterLevel>-1.e8f&&ray.y<-1.e-4f){
                wetSamples+=empty;
                // Open water with nothing mirrored in it shows the sky.
                float tw=(look.waterLevel-cam.eye.y)/ray.y;
                V E=-norm(ray);
                V c=waterSurface(skyMirror(ray),cam.eye+ray*tw,E,x,y,tw);
                acc+=atmosphere(ray,x,y,tw,c,true)*empty;
            }else acc+=atmosphere(ray,x,y,1.e4f,{})*empty;
        }
        V sum[3]={};float weight[3]={},depth[3]={};
        int groups=0;
        for(int i=0;i<num;i++){
            auto &f=faces[hit[i]];
            int mat=f.mat&255;
            bool mirror=(f.mat&MIRROR)!=0;
            if(mat==FOAM&&!mirror)spray[y*W+x]+=float(qty[i])/count;
            V d=cam.ray(x+sx[i]/qty[i],y+sy[i]/qty[i]);
            float z=qty[i]/zs[i];
            V N=norm(cross(f.b-f.a,f.c-f.a));
            if(dot(N,d)>0)N=-N;
            if(rounded(mat)&&!mirror)N=karstNormal(hit[i],cam.eye+d*z,N);
            float occ=occlusion(N,d,x,y,z);
            V p=cam.eye+d*z,E=-norm(d);
            V c;
            int owner=f.mat>>10;
            if(basin>=0&&z>basinT*1.0002f){
                // Seen through the surface of a pool.
                float wy=pools[basin].c.y;
                if(mirror&&owner==basin+1){
                    Face g=f;g.mat=mat;
                    V pr=p,Nr=N,Er=E;
                    pr.y=2*wy-p.y;Nr.y=-N.y;Er.y=-E.y;
                    if(rounded(mat)){
                        // The reflected stone weathers like the stone itself.
                        const Pool &w=pools[basin];
                        size_t k=size_t(hit[i])-w.first;
                        if(k<w.from.size())Nr=karstNormal(int(w.from[k]),pr,Nr);
                    }
                    c=illuminate(g,Nr,pr,Er,z,mix(occ,1.f,.5f))*look.mirrorGain;
                    c=mix(c,skyMirror(d),look.poolSheen);
                }else{
                    c=skyMirror(d);
                    if(!mirror&&look.pebbles>0){
                        // A gentle bank running on below the edge hides what
                        // would be mirrored there: show the bank, not the sky.
                        float shallow=sm(1.3f,.6f,wy-p.y);
                        if(shallow>0)c=mix(c,illuminate(f,N,p,E,z,occ)*.7f,shallow);
                    }
                }
                c=waterSurface(c,cam.eye+d*basinT,E,x,y,basinT);
                z=basinT;wetSamples+=qty[i];
            }else if(mirror&&owner){
                c=BACKGROUND*.05f;
            }else if(mirror){
                float wy=look.waterLevel;
                float tw=(wy-cam.eye.y)/d.y;
                Face g=f;g.mat=mat;
                V pr=p,Nr=N,Er=E;
                pr.y=2*wy-p.y;Nr.y=-N.y;Er.y=-E.y;
                c=illuminate(g,Nr,pr,Er,z,mix(occ,1.f,.5f))*look.mirrorGain;
                c=mix(haze,c,expf(-fogRate*1.2f*(z-tw)));
                c=waterSurface(c,cam.eye+d*tw,E,x,y,tw);
                z=tw;wetSamples+=qty[i];
            }else c=illuminate(f,N,p,E,z,occ);
            int l=0;while(l<groups&&l<2&&fabsf(depth[l]-z*weight[l])>weight[l]*3)l++;
            groups=std::max(groups,l+1);
            weight[l]+=qty[i];depth[l]+=z*qty[i];sum[l]+=c*qty[i];
        }
        for(int l=0;l<groups;l++)
            acc+=atmosphere(ray,x,y,depth[l]/weight[l],sum[l]/weight[l],true)*weight[l];
        if(wetSamples<count)warp[y*W+x].z=0;
        exposed[y*W+x]=acc/count;
    }
}

static float shoulder(float x) {
    return x*(1.62f*x+.16f)/(x*(1.59f*x+.61f)+.18f);
}
static void finish(const char *path) {
    {
        // A pixel without a finite value would spread through the bloom.
        size_t bad=0;
        auto finite=[](float f){uint32_t u;memcpy(&u,&f,4);return (u&0x7f800000u)!=0x7f800000u;};
        for(auto &c:exposed)if(!(finite(c.x)&&finite(c.y)&&finite(c.z))){c=V{};bad++;}
        if(bad)fprintf(stderr,"%zu pixels were not finite\n",bad);
    }
    for(auto &f:flora::glows){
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
    if(look.fallBlur>0){
        // Average falling water along its path during a short shutter
        // interval. Only the spray contributes to this moving layer.
        std::vector<V> before=exposed;
        #pragma omp parallel for
        for(int i=0;i<W*H;i++){
            float radius=H*look.fallBlur;
            V c{};float sum=0,coverage=0;
            for(int j=-int(radius);j<=int(radius);j++){
                int n=i+W*j;
                if(unsigned(n)>=unsigned(W*H))continue;
                float w=1-sq(j/std::max(radius,.01f));
                c+=before[n]*w;
                coverage+=w*spray[n];
                sum+=w;
            }
            if(coverage<=0)continue;
            float w=std::max(spray[i],sm(0,.21f,coverage/sum)*.8f);
            exposed[i]=mix(before[i],c/sum,.79f*w);
        }
    }
    {
        // Bend the reflections by the slope of the water that carries them.
        std::vector<V> still=exposed;
        #pragma omp parallel for schedule(dynamic,8)
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            V w=warp[y*W+x];
            if(w.z<=0)continue;
            float sx=std::clamp(x+w.x,0.f,W-1.001f),sy=std::clamp(y+w.y,0.f,H-1.001f);
            int ix=int(sx),iy=int(sy);
            float fx=sx-ix,fy=sy-iy;
            int q=iy*W+ix;
            if(warp[q].z<=0||warp[q+1].z<=0||warp[q+W].z<=0||warp[q+W+1].z<=0)continue;
            V c=mix(mix(still[q],still[q+1],fx),mix(still[q+W],still[q+W+1],fx),fy);
            exposed[y*W+x]=mix(still[y*W+x],c,w.z);
        }
    }
    std::vector<V> bloom(exposed.size());
    // Downsample a pyramid in linear radiance, then reconstruct diffusion
    // with several different angular radii.
    int w=W,h=H;
    std::vector<V> a=exposed;
    for(auto &c:a)c*=sat((std::max({c.x,c.y,c.z})*look.exposure-.24f)*1.38f);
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
            bloom[i]+=c*look.bloom;
        }
    }
    std::vector<unsigned char> rgb(size_t(W)*H*3);
    #pragma omp parallel for
    for(int i=0;i<W*H;i++){
        float u=(i%W+.5f)/W,v=(i/W+.5f)/H;
        float vignette=1-look.vignette*(sq(u-.5f)+sq(v-.5f));
        V c=(exposed[i]+bloom[i])*(look.exposure*vignette*(1-look.topShade+look.topShade*sm(.0f,.22f,v)));
        float peak=std::max({c.x,c.y,c.z}),knee=look.topPeak;
        if(peak>knee)c*=mix((knee+.92f*knee*(1-expf(-(1.06f/knee)*(peak-knee))))/peak,1.f,sm(.015f,.164f,v));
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
    if(spp!=32&&spp!=16&&spp!=8&&spp!=6&&spp!=4)return 2;
    double start=omp_get_wtime();
    auto log=[&](const char* msg){fprintf(stderr,"[%d] %s %.2f s\n",scene,msg,omp_get_wtime()-start);};
    seed=248061u+391u*scene;
    faces.reserve(2000000);
    compose();
    fprintf(stderr,"%s  %d x %d  %d spp  %zu triangles\n",argv[1],W,H,spp,faces.size());
    lightMap.create();prepare();
    frontDepth.resize(W*H);exposed.resize(W*H);
    spray.resize(W*H);warp.assign(size_t(W)*H,V{});
    for(auto &m:vapors){
        V q=cam.project(m.pos);
        float f=cam.focal/q.z;
        m.px=q.x;m.py=q.y;m.pz=q.z;
        m.rw=m.rx;
        m.rx=std::max(1.f,m.rx*f);m.ry=std::max(1.f,m.ry*f);
    }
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
