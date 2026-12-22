// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "trees.h"

namespace geology {
// Only weathered stone needs an interpolated normal. A sparse table avoids
// storing three vectors on every blade, branch and plank in the scene.
struct Shading { uint32_t a,b,c,face; };
static std::vector<std::vector<Shading>> pages;
static uint32_t pack(V n){
    auto channel=[](float t){return uint32_t(512.f+511.f*t+.5f);};
    return channel(n.x)|(channel(n.y)<<10)|(channel(n.z)<<20);
}
static V unpack(uint32_t n){
    return V{float(n&1023),float((n>>10)&1023),float(n>>20)}*(1.f/511)-one*(512.f/511);
}
static void record(V a,V b,V c,V na,V nb,V nc,V col,int mat){
    if(mat==CLIFF){
        size_t page=faces.size()>>10;
        if(pages.size()<=page)pages.resize(page+1);
        if(pages[page].empty())pages[page].resize(1024);
        auto &entry=pages[page][faces.size()&1023];
        entry={pack(na),pack(nb),pack(nc),pack(norm(cross(b-a,c-a)))};
    }
    tri(a,b,c,col,mat);
}
} // namespace geology

static V karstNormal(int id,V p,V normal){
    using namespace geology;
    size_t page=id>>10;
    if(page>=pages.size()||pages[page].empty())return normal;
    const auto &s=pages[page][id&1023];
    if(!s.face)return normal;
    // Banks are excavated after the stone has been formed. Fade out the
    // original normal wherever excavation has rotated the face.
    float facing=dot(unpack(s.face),normal);
    float weight=sm(.922f,.999f,fabsf(facing));
    if(weight<=0)return normal;
    const Face &f=faces[id];
    V b=f.b-f.a,c=f.c-f.a,q=p-f.a;
    float area=dot(normal,cross(b,c));
    if(fabsf(area)<1.e-10f)return normal;
    float u=sat(dot(normal,cross(q,c))/area);
    float v=sat(dot(normal,cross(b,q))/area);
    V n=unpack(s.a)*sat(1-u-v)+unpack(s.b)*u+unpack(s.c)*v;
    if(facing<0)n=-n;
    return norm(mix(normal,n,.91f*weight*sm(.28f,.75f,dot(n,normal))));
}

// Each solid starts as a chipped polygon in plan. Quadratic arcs remove
// material from the corners and a sequence of inset rings rolls over both
// broken edges. Wide stones have eroded parting planes through their sides.
static void boulder(V p,V r,V color,float angle,int n=7,int mat=CLIFF,int quality=2){
    const uint32_t salt=seed;
    V u=axis(angle),v=axis(angle+PI/2);
    float lx=rnd(-.19f,.19f),lz=rnd(-.12f,.12f);
    float taper=rnd(-.19f,.17f);
    struct Corner {V x;float bevel,top,base,lean,grain,chip;};
    Corner c[12];
    // The random stream for placement is independent of the tessellation.
    for(int i=0;i<n;i++){
        float t=TAU*(i+rnd(-.23f,.23f))/n;
        V x=u*(cosf(t)*rnd(.89f,1.14f)*r.x)+v*(sinf(t)*rnd(.87f,1.16f)*r.z);
        c[i]={x,rnd(.107f,.316f),rnd(.78f,1.05f),rnd(.73f,1.08f),
              rnd(-.119f,.119f),rnd(.86f,1.09f),rnd(.69f,1.36f)};
    }
    const float scale=std::max({r.x,r.y,r.z});
    int lod=quality<0?0:quality==0?1:quality==1?2:3;
    if(n<=5||mat==GRASS||scale<.34f)lod=std::min(lod,1);
    if(n==6||scale<.74f)lod=std::min(lod,2);
    if(scale<.12f)lod=0;
    int cuts=lod==0?1:lod==1?2:lod==2?3:5;
    int count=n*cuts;
    struct Level {float y,width,tint,gap;};
    Level level[18];
    int rows=0;
    auto section=[&](float height,float width,float tone,float gap=0){
        level[rows++]={height,width,tone,gap};
    };
    if(lod>=2)section(-.986f,.43f,.71f);
    section(-.94f,.76f,.73f);
    if(lod)section(-.84f,.922f,.8f);
    section(-.64f,.989f,.84f);
    // Soft beds recess into the face. The depth varies around each joint
    // so that the strata break off as the rock meets its neighbour.
    float shift=.36f*(value(salt+71)-.5f);
    auto parting=[&](float h,float depth){
        section(h-.094f,1.012f,.97f);
        section(h-.015f,.99f,.61f,depth);
        section(h+.048f,1.004f,.78f,depth*.19f);
        section(h+.13f,1.018f,1.05f);
    };
    bool layered=lod>=2&&value(salt+56)>.25f;
    if(lod==3&&layered){
        parting(-.29f+shift,.091f);
        parting(.27f+shift,.135f);
    }else if(layered)parting(shift*1.7f,.129f);
    else if(lod>=2)section(shift,1.023f,.98f);
    section(.65f,.986f,.99f);
    if(lod)section(.856f,.943f,1.06f);
    section(.956f,.798f,1.08f);
    if(lod>=2)section(.997f,.465f,1.01f);

    struct Sample {V pos,normal;float weather;};
    Sample ring[18][60];
    float phase=value(salt+54)*TAU;
    float thickness=std::min(1.f,r.y/std::max(.01f,std::min(r.x,r.z)));
    float bevelScale=std::max(.24f,thickness);
    for(int i=0;i<n;i++){
        Corner &a=c[(i+n-1)%n],&b=c[i],&d=c[(i+1)%n];
        V first=mix(b.x,a.x,b.bevel),last=mix(b.x,d.x,b.bevel);
        for(int k=0;k<cuts;k++){
            float t=cuts==1?.5f:std::min(1.f,float(k)/(cuts==5?3:cuts-1));
            int j=i*cuts+k;
            V planar=mix(mix(first,b.x,t),mix(b.x,last,t),t);
            if(k==4)planar=mix(b.x,d.x,.52f);
            auto blend=[&](float firstValue,float midValue,float lastValue){
                if(k==4)return mix(midValue,lastValue,.52f);
                return midValue+b.bevel*((firstValue-midValue)*sq(1-t)+(lastValue-midValue)*sq(t));
            };
            float lean=blend(a.lean,b.lean,d.lean);
            float top=blend(a.top,b.top,d.top),base=blend(a.base,b.base,d.base);
            float grain=blend(a.grain,b.grain,d.grain);
            V dir=norm(planar);
            float dent=.55f+.45f*sinf(phase+dot(dir,u)*3.f+dot(dir,v)*1.72f);
            float slope=lx*dot(dir,u)+lz*dot(dir,v);
            float chip=thickness*(blend(a.chip,b.chip,d.chip)-.83f);
            float wind=signedN(p*.84f+planar*1.31f);
            float vein=sm(.75f,.95f,value(salt+j*113u));
            for(int h=0;h<rows;h++){
                auto &l=level[h];
                float y=l.y;
                float rim=sm(.53f,.96f,fabsf(y));
                float erosion=lod>=2?signedN((p+planar+Y*(r.y*y))*2.1f):0;
                float edge=(1-l.width)*bevelScale*(1+chip*.52f);
                float width=1-edge+(taper+lean)*y;
                width-=l.gap*(.18f+.99f*dent)*bevelScale;
                width+=.038f*wind+.024f*erosion;
                width-=vein*(.028f+.041f*thickness)*(1-rim*.53f);
                float height=y*(y>0?top:base)+slope*l.width;
                height+=.054f*wind+.039f*erosion*(1-rim*.62f);
                if(lod>=2&&(h==0||h==rows-1)){
                    width*=.55f;
                    height=mix(y,height,.57f);
                }
                V offset=planar*width+Y*(height*r.y);
                ring[h][j].pos=p+offset;
                ring[h][j].weather=grain*(1-.16f*vein+.12f*wind+.056f*erosion);
            }
        }
    }

    V bottom=p-Y*r.y,top=p+Y*r.y;
    for(int h=0;h<rows;h++)for(int j=0;j<count;j++){
        Sample &s=ring[h][j];
        V next=h+1==rows?top:ring[h+1][j].pos;
        V prev=h==0?bottom:ring[h-1][j].pos;
        V rise=norm(s.pos-prev)+norm(next-s.pos);
        V along=norm(s.pos-ring[h][(j+count-1)%count].pos)+norm(ring[h][(j+1)%count].pos-s.pos);
        s.normal=norm(cross(rise,along));
    }
    for(int j=0;j<count;j++){
        int k=(j+1)%count;
        const Sample &a=ring[0][j],&b=ring[0][k];
        const Sample &f=ring[rows-1][j],&g=ring[rows-1][k];
        geology::record(bottom,a.pos,b.pos,-Y,a.normal,b.normal,color*.71f,mat);
        geology::record(top,g.pos,f.pos,Y,g.normal,f.normal,color,mat);
        for(int h=1;h<rows;h++){
            auto &l=ring[h-1][j],&m=ring[h][j],&o=ring[h][k],&e=ring[h-1][k];
            V col=color*(.25f*(l.weather+m.weather+o.weather+e.weather)*level[h].tint);
            geology::record(l.pos,m.pos,o.pos,l.normal,m.normal,o.normal,col,mat);
            geology::record(o.pos,e.pos,l.pos,o.normal,e.normal,l.normal,col,mat);
        }
    }
}

static void tendril(V p,V d,float h,float r,int order,bool moss){
    int n=order==2?19:order==1?12:7;
    V col=moss?mix(GREEN,CYAN,rnd())*rnd(.18f,.52f):mix(BROWN,BACKGROUND,rnd(.04f,.69f));
    V bend=axis(rnd(0,TAU));
    float phase=rnd(0,TAU);
    V prior=p;
    for(int i=1;i<=n;i++){
        float t=float(i)/n;
        float w=r*(1.06f-t);
        V detail=axis(phase+t*8.3f)*(.018f*sinf(t*12+phase));
        V q=p+(d*t-Y*t*t*.72f+bend*(sinf(t*7+phase)*t*.068f)+detail+axis(rnd(0,TAU))*.0054f)*h;
        if(order>=1){
            if(false){
                V middle=mix(prior,q,.5f)+Y*(.18f*h/(n*n));
                tube(prior,middle,w+r/n,w+.5f*r/n,9,col,WOOD);
                tube(middle,q,w+.5f*r/n,w,9,col,WOOD);
                if(i<n)ball(q,one*w,8,col,WOOD);
            }else tube(prior,q,w+r/n,w,order+3,col,WOOD);
        }
        else quad(prior-X*(w+r/n),prior+X*(w+r/n),q+X*w,q-X*w,col,WOOD);
        if(order&&i>2&&i<n-1&&rnd()<.24f)
            tendril(q,axis(rnd(0,TAU))*rnd(.13f,.48f)-Y*.41f,h*rnd(.19f,.49f),w*.73f,order-1,moss);
        if(moss){
            for(int j=0;j<5;j++){
                V stem=mix(prior,q,rnd());
                V v=axis(rnd(0,TAU)),u=cross(Y,v);
                float s=(r*1.38f+w)*rnd(.42f,1.38f);
                V end=stem+(v-Y*1.12f)*s;
                V middle=stem+(v*.58f-Y*.32f)*s;
                V left=middle-u*(s*.38f),right=middle+u*(s*.32f);
                V vein=middle+Y*.19f*s;
                V tone=col*rnd(.65f,1.38f);
                tri(stem,left,vein,tone*.78f,LEAF);
                tri(stem,right,vein,tone*.89f,LEAF);
                tri(end,left,vein,tone,LEAF);
                tri(end,right,vein,tone*1.17f,LEAF);
                if(j==1||j==3){
                    V twig=stem+(v*.99f+u*.7f-Y*.4f)*s;
                    tri(stem,twig,left,tone*.76f,LEAF);
                    tri(twig,twig-Y*s*.71f,left,tone,LEAF);
                }
            }
        }
        prior=q;
    }
}

struct Isle {
    V center;
    float radius,thick,aspect;
    int quality;
    float salt;
    bool stream=false,rocky=false;
    float keel=1,vines=1,cover=1,flare=0,flat=1,bloom=1;
    V pool{};float poolRx=0,poolRz=0;   // an optional basin in the turf
    float basin(V p)const{return poolRx>0?1-sqrtf(sq((p.x-pool.x)/poolRx)+sq((p.z-pool.z)/poolRz)):-1;}
    V turf,rock,bright{};   // `bright` replaces the sunlit grass tone when set
    Isle(V c,float r,float t,float depth,int q):center(c),radius(r),thick(t),aspect(depth),quality(q){
        salt=rnd(1,101);
        turf=mix(GREEN,CYAN,rnd(.07f,.6f))*rnd(.53f,.91f);
        rock=mix(MUTED,BROWN,rnd(.16f,.66f))*rnd(.72f,1.3f);
    }
    float river(float z)const{return radius*(.03f+.22f*sinf(z*4.7f+.65f)+.065f*sinf(z*9.4f));}
    float breadth(float z)const{return radius*(.119f+.024f*cosf(z*6.2f)+.049f*sm(.36f,.68f,z));}
    float rim(float angle)const{
        V u=axis(angle);
        float r=1+.168f*signedN(u*2.4f+Y*salt)+.074f*signedN(u*6+Z*salt)+.038f*signedN(u*15+X*salt);
        return stream?mix(r,.936f,sm(.61f,.902f,u.z)):r;
    }
    float level(float x,float z)const{
        V p={x/radius,salt,z/(radius*aspect)};
        float r=len(V{p.x,0,p.z});
        float h=(.126f*signedN(p*2.44f)+.033f*signedN(p*8.9f)+.013f*signedN(p*21))*sm(.23f,.87f,r)*flat;
        if(poolRx>0)h-=.05f*sm(-.12f,.1f,basin(center+V{x,0,z}));
        if(stream){
            float d=(fabsf(x-river(p.z))-breadth(p.z))/radius;
            h=mix(-.049f,.038f+fabsf(h)*1.61f,sm(-.04f,.081f,d));
        }
        return h*radius;
    }
    V surface(float x,float z)const{return center+V{x,level(x,z),z};}
    V polar(float angle,float f=1)const{
        V p=axis(angle)*(f*rim(angle)*radius);
        return surface(p.x,p.z*aspect);
    }
    V place(float x,float z)const{return surface(radius*x,radius*z*aspect);}
    bool riverBed(V p,float margin)const{
        float z=(p.z-center.z)/(radius*aspect);
        return stream&&fabsf(p.x-center.x-river(z))<breadth(z)+radius*margin;
    }
    V cliff(float a,float t)const{
        V p=polar(a);
        V shape=axis(a)*3.6f+V{salt,t*5,3.4f};
        float b=1-.18f*t*keel-.76f*keel*powf(t,1.56f)+flare*t*t+.116f*signedN(shape)*sm(0,.2f,t);
        float y=-t*thick*(1+.133f*signedN(axis(a)*2.39f+Y*salt));
        return center+(p-center)*V{b,1-t,b}+V{.14f*radius*t*keel,y,.13f*radius*t*keel};
    }
    V grassTone(V p)const{
        float m=noise(p*.76f);
        return mix(turf*.56f,dot(bright,one)>0?bright:mix(GREEN,YELLOW,.22f),sm(.14f,.94f,m));
    }
    void tuft(V p,float h,int n,bool flowers=false)const{
        V color=grassTone(p)*rnd(.74f,1.25f);
        V bud=mix(look.flowerA,look.flowerB,rnd());
        for(int i=0;i<n;i++){
            V v=axis(rnd(0,TAU)),u=cross(v,Y);
            V b=p+v*(rnd()*h*.63f)-Y*(h*.27f);
            float size=rnd(.49f,1.51f)*h;
            V top=b+(Y+v*rnd(.16f,.75f)+X*.28f)*size;
            V w=u*(h*rnd(.039f,.115f));
            V mid=mix(top,b,.5f)+Y*.12f*size;
            V c=color*rnd(.68f,1.28f);
            tri(b-w,b+w,mid+w*.7f,c*.68f,GRASS);
            tri(mid+w*.7f,mid-w*.7f,b-w,c*.83f,GRASS);
            tri(mid-w*.7f,mid+w*.7f,top,c,GRASS);
            if(flowers&&i<2){
                V tip=top+Y*.39f*h;
                tri(b-w*.42f,b+w*.42f,tip,c,GRASS);
                // A round head, the same from every side.
                float r=h*.12f;
                V head=tip+Y*r*.6f;
                for(int j=0;j<5;j++){
                    V a=head+axis(j*TAU/5+.3f)*r,b2=head+axis((j+1)*TAU/5+.3f)*r;
                    tri(head+Y*r*.8f,a,b2,bud*(1.52f-.07f*j),LEAF);
                    tri(head-Y*r*.6f,b2,a,bud*1.05f,LEAF);
                }
            }
        }
    }
    void make(){
        int q=quality;
        int n=q==2?288:q==1?130:q==0?61:28;
        int m=q==2?99:q==1?47:q==0?17:6;
        for(int i=0;i<n;i++){
            float a=i*TAU/n,b=(i+1)*TAU/n;
            V l=center,r=center;
            for(int j=1;j<=m;j++){
                V s=polar(a,float(j)/m),t=polar(b,float(j)/m);
                if(basin((l+r+t+s)*.25f)<.04f)quad(l,r,t,s,rocky?mix(rock,turf*.57f,noise(t*1.7f)):grassTone(t)*.59f,rocky?CLIFF:GRASS);
                l=s;r=t;
            }
            int steps=q==2?38:q==1?21:9;
            for(int j=1;j<=steps;j++){
                float k=float(j)/steps;
                V s=cliff(a,k),t=cliff(b,k);
                quad(l,r,t,s,rock*mix(.76f,.29f,k),CLIFF);
                l=s;r=t;
            }
            tri(l,r,center-Y*thick,rock*.53f,CLIFF);
        }
        // Broad jointed masses taper to hanging keels. Offset plate-like
        // seams and fragments subdivide the larger stone formations.
        int spines=q>=1?44:q==0?33:19;
        for(int i=0;i<spines;i++){
            float a=TAU*(i+rnd(-.45f,.45f))/spines;
            float s=radius*rnd(.072f,.215f);
            V out=axis(a);
            V color=rock*rnd(.42f,1.06f);
            float angle=a+rnd(-.52f,.52f);
            for(float t=rnd(.081f,.17f);t<1.04f;){
                V p=cliff(a,std::min(.99f,t));
                float h=thick*rnd(.053f,.246f);
                float r=s*(1.09f-.44f*t);
                p+=out*rnd(-.52f,.16f)*r;
                if(!riverBed(p,.01f)||p.y<center.y-.14f*thick){
                    h=std::min(h,(center.y-p.y)+radius*(rocky?.083f:.001f));
                    if(h>0)boulder(p,{r*.89f,h,r*1.08f},color*rnd(.78f,1.19f),angle,q>=1?7:5,CLIFF,q);
                }
                t+=rnd(.109f,.247f);
            }
        }
        int count=q==2?1200:q==1?448:q==0?101:19;
        for(int i=0;i<count;i++){
            float a=rnd(0,TAU),t=sq(rnd())*.97f+.024f;
            V p=cliff(a,t);
            if(riverBed(p,.023f)&&t<.36f)continue;
            float r=radius*rnd(.016f,.102f)*(1.14f-.56f*t);
            p+=axis(a)*r*rnd(-.06f,.51f);
            float h=r*rnd(.19f,.83f);
            if(t<.18f)h*=.66f;
            V col=rock*rnd(.51f,1.42f);
            boulder(p,{r,h,r*rnd(1.14f,2.14f)},col,a+rnd(-.31f,.31f),6,CLIFF,q);
            if(q>0&&rnd()<.36f&&t<.43f){
                boulder(p+Y*h*.73f,{r*.83f,h*.39f,r*1.37f},turf*rnd(.17f,.46f),a,6,GRASS,q);
                if(q==2){
                    uint32_t save=seed;
                    for(int j=0;j<14;j++){
                        V offset=axis(a)*rnd(.36f,.87f)*r+axis(a+PI/2)*rnd(-.85f,.85f)*r;
                        tuft(p+offset+Y*h*.89f,rnd(.08f,.32f)*r,5);
                        if(j%3==0){
                            V tuftRoot=p+offset+Y*h*.92f;
                            float size=rnd(.055f,.16f)*r;
                            boulder(tuftRoot,{size,size*.64f,size*1.49f},turf*rnd(.24f,.51f),a,5,GRASS,-1);
                        }
                    }
                    seed=save;
                }
                if(q==2)tendril(p+axis(a)*r*.88f,axis(a)*.18f-Y*.34f,r*rnd(.68f,2.7f),r*.069f,1,true);
            }
        }
        for(int i=0;i<int(vines*(q==2?155:q==1?63:q==0?18:3));i++){
            float a=rnd(0,TAU),t=rnd(.05f,.96f);
            V p=cliff(a,t);
            if(riverBed(p,.035f))continue;
            bool root=i%3==0||t>.6f;
            float h=thick*rnd(.079f,root?.52f:.29f);
            tendril(p,axis(a)*rnd(.08f,.43f)-Y*.24f,h,radius*rnd(.0026f,.012f),q<1?0:root?q:1,!root);
        }
        int ground=int(cover*(q==2?12600:q==1?2400:q==0?330:52));
        for(int i=0;i<ground;i++){
            float a=rnd(0,TAU),k=sqrtf(rnd());
            V p=polar(a,k);
            if(riverBed(p,-.016f))continue;
            if(basin(p)>-.03f){rnd();rnd();continue;}
            float h=radius*(q<=0?.039f:rnd(.008f,.027f));
            float cluster=noise(p*1.34f+Y*salt);
            if(i<ground/(rocky?4:16)){
                float r=h*rnd(.62f,rocky?4.2f:1.57f);
                if(k<.65f)r*=.45f;
                boulder(p,{r,r*rnd(.48f,1.11f),r*.82f},rock*rnd(.6f,1.68f),a,5,CLIFF,q);
            } else if(!rocky||cluster<.41f){
                tuft(p,h*(.38f+cluster*1.42f),q>0?ri(6)+5:3,q==2&&cluster>.63f&&rnd()<.24f*bloom);
            }
        }
    }
};
