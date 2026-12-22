// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <functional>

// Land-building tools: rock masses stacked from bedded slabs, smooth far
// cliffs, open ground, still water with true reflections, and full falls.
namespace terra {

static Isle *garden;   // supplies turf colours and grass tufts everywhere

// A rock mass of any shape. `in` is positive inside the stone. Slabs are
// laid in staggered horizontal courses wherever the mass meets open air,
// so arches, cave roofs, cliffs and pinnacles all weather the same way.
struct Massif {
    std::function<float(V)> in;
    V lo,hi;
    float cell=2.2f,flat=.55f;
    V rock;
    std::function<V(V)> tone;
    int quality=2,mat=CLIFF;
    float moss=.3f,vines=.15f,rubble=.6f,roots=.3f,flowers=.2f;
    float near=75,far=125;
    float ledgeTrees=0;
    float ferns=0;V fernTone{};   // ferns rooted in the open joints
    float capFloor=-1e9f;
    V cap{};int capMat=GRASS;   // snow or turf on the ledges
    bool solid=false;   // the mass continues beyond its box (caves)
    void make(){
        float cx=cell,cy=cell*flat;
        int nx=int(ceilf((hi.x-lo.x)/cx)),ny=int(ceilf((hi.y-lo.y)/cy)),nz=int(ceilf((hi.z-lo.z)/cx));
        std::vector<char> g(size_t(nx)*ny*nz);
        auto P=[&](int i,int j,int k){
            float ox=value(grid(j,7,1))-.5f,oz=value(grid(j,9,2))-.5f;
            return lo+V{(i+.5f+ox)*cx,(j+.5f)*cy,(k+.5f+oz)*cx};
        };
        auto G=[&](int i,int j,int k)->bool{
            if(i<0||j<0||k<0||i>=nx||j>=ny||k>=nz)return solid;
            return g[(size_t(k)*ny+j)*nx+i]!=0;
        };
        for(int k=0;k<nz;k++)for(int j=0;j<ny;j++)for(int i=0;i<nx;i++)
            g[(size_t(k)*ny+j)*nx+i]=in(P(i,j,k))>0;
        for(int k=0;k<nz;k++)for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            if(!G(i,j,k))continue;
            bool top=!G(i,j+1,k),under=!G(i,j-1,k),left=!G(i-1,j,k),right=!G(i+1,j,k);
            bool front=!G(i,j,k+1),back=!G(i,j,k-1);
            bool open=top||under||left||right||front||back;
            V p=P(i,j,k);
            if(!open){
                // One hidden course behind the face closes any chink.
                bool second=!G(i,j+2,k)||!G(i,j-2,k)||!G(i-2,j,k)||!G(i+2,j,k)||!G(i,j,k+2)||
                            !G(i+1,j,k+1)||!G(i-1,j,k+1)||!G(i+1,j+1,k)||!G(i-1,j+1,k)||!G(i,j+1,k+1)||!G(i,j-1,k+1);
                if(second)box(p,X*cx*.56f,Y*cy*.56f,Z*cx*.56f,rock*.28f,mat);
                continue;
            }
            p+=V{rnd(-.13f,.13f)*cx,rnd(-.1f,.1f)*cy,rnd(-.13f,.13f)*cx};
            float d=len(p-cam.eye);
            int q=quality-(d>near)-(d>far);
            if(!(top||under||left||right||front))q-=2;
            V r={cx*rnd(.7f,1.02f),cy*rnd(.6f,.92f),cx*rnd(.7f,1.02f)};
            float pick=rnd();
            if(pick<.2f){if(rnd()<.5f)r.x*=1.5f;else r.z*=1.4f;}
            else if(pick<.34f){r.x*=1.7f;r.z*=1.5f;r.y*=1.75f;}
            else if(pick<.44f){r.y*=.62f;r.x*=1.25f;}
            V base=tone?tone(p):rock;
            V col=base*rnd(.62f,1.28f);
            float a=rnd(-.5f,.5f);
            boulder(p,r,col,a,q>=1?7:5,mat,q);
            if(q<0)continue;
            V dirs[3]={-X,X,Z};bool exposed[3]={left,right,front};
            for(int s=0;s<3;s++){
                if(!exposed[s])continue;
                V dir=dirs[s];
                float reach=s==2?r.z:r.x;
                int extra=q>=1?2:1;
                for(int e=0;e<extra;e++)if(rnd()<rubble){
                    float sz=cx*rnd(.2f,.46f);
                    V p2=p+dir*(reach*rnd(.62f,.95f))+Y*cy*rnd(-.5f,.5f)+cross(dir,Y)*cx*rnd(-.5f,.5f);
                    boulder(p2,{sz*rnd(.9f,1.7f),sz*rnd(.36f,.75f),sz*rnd(.9f,1.7f)},base*rnd(.55f,1.35f),rnd(0,TAU),6,mat,q);
                }
                if(q>=1&&ferns>0&&rnd()<ferns)
                    flora::fern(p+dir*reach*rnd(.8f,1.f)+Y*r.y*rnd(-.6f,.9f)+cross(dir,Y)*cx*rnd(-.5f,.5f),cx*rnd(.4f,1.f),fernTone*rnd(.8f,1.2f),q);
                if(q>=1&&rnd()<vines){
                    bool root=rnd()<roots;
                    V start=p+dir*reach*.92f+Y*r.y*rnd(-.2f,.8f)+cross(dir,Y)*cx*rnd(-.4f,.4f);
                    tendril(start,dir*rnd(.08f,.4f)-Y*.3f,cy*rnd(1.6f,root?7.f:4.4f),cx*rnd(.006f,.022f),root?q:1,!root);
                }
            }
            if(under&&q>=1&&rnd()<vines*1.4f){
                bool root=rnd()<roots;
                tendril(p-Y*r.y*.9f+V{rnd(-.5f,.5f)*cx,0,rnd(-.2f,.6f)*cx},axis(rnd(0,TAU))*.12f-Y*.3f,
                        cy*rnd(2.f,root?8.f:5.f),cx*rnd(.006f,.02f),root?q:1,!root);
            }
            if(top&&q>=1&&p.y>capFloor&&rnd()<moss){
                V turf=garden->turf;
                if(capMat!=GRASS){
                    boulder(p+Y*r.y*.8f,{r.x*.9f,std::min(r.y*.5f,cx*.22f),r.z*.92f},cap,a,8,capMat,q);
                    if(ledgeTrees>0&&rnd()<ledgeTrees)pine(p+Y*r.y*.9f,cx*rnd(.9f,2.4f),q-1);
                    continue;
                }
                boulder(p+Y*r.y*.93f,{r.x*.86f,r.y*.08f,r.z*.86f},turf*rnd(.26f,.4f),a,7,SAND,q);
                // Enough tufts to hide the mat, however big the slab.
                int n=q==2?std::max(46,int(110*r.x*r.z)):10;
                for(int t=0;t<n;t++){
                    V o=p+V{rnd(-.8f,.8f)*r.x,r.y*1.0f,rnd(-.8f,.8f)*r.z};
                    garden->tuft(o,std::min(.3f,cx*rnd(.06f,.2f)),q==2?6:4,rnd()<flowers*.4f);
                }
                if(ledgeTrees>0&&rnd()<ledgeTrees)
                    pine(p+Y*r.y*.9f,cx*rnd(.9f,2.4f),q-1);
            }
        }
    }
};

// Open ground as a height field with a colour for every patch.
static void ground(const std::function<float(float,float)> &h,float x0,float x1,float z0,float z1,
                   float step,const std::function<V(V)> &col,int mat){
    int nx=int((x1-x0)/step)+1,nz=int((z1-z0)/step)+1;
    for(int k=0;k<nz;k++)for(int i=0;i<nx;i++){
        float x=x0+i*step,z=z0+k*step;
        V a={x,h(x,z),z},b={x+step,h(x+step,z),z},c={x+step,h(x+step,z+step),z+step},d={x,h(x,z+step),z+step};
        V m=(a+b+c+d)*.25f;
        quad(a,b,c,d,col(m),mat);
    }
}

// Still water. Everything is cut off at the waterline, then the part of the
// world near the lake is repeated upside down beneath it as its reflection.
static void flood(float level,const std::function<bool(V)> &mirrored){
    look.waterLevel=level;
    size_t n=faces.size();
    for(size_t i=0;i<n;i++){
        Face &f=faces[i];
        V *v[3]={&f.a,&f.b,&f.c};
        int below=(f.a.y<level)+(f.b.y<level)+(f.c.y<level);
        if(!below)continue;
        if(below==3){f.b=f.c=f.a;continue;}
        // Rotate so the lone vertex is first.
        bool lone=below==2;
        int s=0;
        for(int k=0;k<3;k++)if((v[k]->y>=level)==lone)s=k;
        V p=*v[s],q=*v[(s+1)%3],r=*v[(s+2)%3];
        V pq=mix(p,q,(level-p.y)/(q.y-p.y)),pr=mix(p,r,(level-p.y)/(r.y-p.y));
        if(lone){f.a=p;f.b=pq;f.c=pr;}
        else{
            f.a=pq;f.b=q;f.c=r;
            Face extra=f;extra.a=pq;extra.b=r;extra.c=pr;
            faces.push_back(extra);
        }
    }
    n=faces.size();
    for(size_t i=0;i<n;i++){
        Face f=faces[i];
        if(f.mat==GLOW&&false)continue;
        V m=(f.a+f.b+f.c)/3;
        if(!mirrored(m))continue;
        f.a.y=2*level-f.a.y;f.b.y=2*level-f.b.y;f.c.y=2*level-f.c.y;
        f.mat|=MIRROR;
        faces.push_back(f);
    }
}

// A raised pool: register its surface and copy what stands around it,
// upside down, beneath the water.
static void basinMirror(V c,float rx,float rz,float salt){
    pools.push_back({c,rx,rz,salt});
    int tag=MIRROR|(int(pools.size())<<10);
    size_t n=faces.size();
    // Nothing solid may stand between the surface and its reflection.
    for(size_t i=0;i<n;i++){
        Face &f=faces[i];
        if(f.mat>255)continue;
        V m=(f.a+f.b+f.c)/3;
        if(m.y>c.y-.03f||m.y<c.y-10||fabsf(m.x-c.x)>rx*1.02f||m.z>c.z+rz*.9f||m.z<c.z-rz*3.4f)continue;
        if(std::max({f.a.y,f.b.y,f.c.y})>c.y+.25f)continue;
        f.b=f.c=f.a;
    }
    for(size_t i=0;i<n;i++){
        Face f=faces[i];
        if(f.mat>255)continue;
        V m=(f.a+f.b+f.c)/3;
        if(std::min({f.a.y,f.b.y,f.c.y})<c.y||m.y>c.y+13)continue;
        if(sq((m.x-c.x)/(rx*2.4f))+sq((m.z-c.z)/(rz*3.2f))>1)continue;
        f.a.y=2*c.y-f.a.y;f.b.y=2*c.y-f.b.y;f.c.y=2*c.y-f.c.y;
        f.mat|=tag;
        faces.push_back(f);
    }
}

// A smooth cliff skin for distant walls. The bedding, joints and colour
// bands are drawn by the stone shader, so far rock reads as weathered
// stone rather than as separate blocks.
static void bluff(const std::function<V(float,float)> &s,int nu,int nv,const std::function<V(V)> &tone){
    std::vector<V> pos(size_t(nu+1)*(nv+1)),nor(pos.size());
    auto at=[&](int i,int j)->size_t{return size_t(j)*(nu+1)+i;};
    for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)pos[at(i,j)]=s(float(i)/nu,float(j)/nv);
    for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
        V du=pos[at(std::min(nu,i+1),j)]-pos[at(std::max(0,i-1),j)];
        V dv=pos[at(i,std::min(nv,j+1))]-pos[at(i,std::max(0,j-1))];
        nor[at(i,j)]=norm(cross(du,dv));
    }
    for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
        size_t a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
        V col=tone((pos[a]+pos[b]+pos[c]+pos[d])*.25f);
        V flip=dot(nor[a],cross(pos[b]-pos[a],pos[c]-pos[a]))<0?-one:one;
        geology::record(pos[a],pos[b],pos[c],nor[a]*flip,nor[b]*flip,nor[c]*flip,col,CLIFF);
        geology::record(pos[c],pos[d],pos[a],nor[c]*flip,nor[d]*flip,nor[a]*flip,col,CLIFF);
    }
}

// A butte: a cap of cliffs with one bench, standing on a skirt of talus.
static void mesa(V c,float r,float h,const std::function<V(V)> &tone,int nu=140,int nv=46){
    auto s=[&](float u,float v){
        float a=TAU*u;
        V dir=axis(a);
        float broad=1+.2f*signedN(dir*1.3f+c*.07f)+.08f*signedN(dir*3.7f+c*.03f);
        float warp=signedN(V{dir.x*2.3f,v*1.7f,dir.z*2.3f}+c*.05f);
        float gully=.06f*signedN(V{dir.x*5+warp,v*1.4f,dir.z*5-warp})+.025f*signedN(V{dir.x*17+2*warp,v*4,dir.z*17})+.008f*signedN(V{dir.x*55,v*13,dir.z*55});
        float talus=1.15f*sq(1-sm(0,.46f,v));
        float bench=.13f*sm(.74f,.7f,v)+.07f*sm(.9f,.87f,v);
        float R=r*(broad*(.82f+bench-.05f*v)+talus+gully*sm(.3f,.5f,v));
        float y=c.y+h*(v+(.05f*signedN(dir*2.1f+c*.05f)+.02f*signedN(dir*7+c*.03f))*sm(.7f,1,v));
        return V{c.x+dir.x*R,y,c.z+dir.z*R*.8f};
    };
    bluff(s,nu,nv,tone);
    V top={c.x,c.y+h,c.z};
    for(int i=0;i<nu;i++)tri(top,s(float(i)/nu,1),s(float(i+1)/nu,1),tone(top),CLIFF);
}

// A full fall over a rock lip: two short flanking chutes that strike
// ledges and split, four long chutes between them, spray along the sill
// and at the foot. `scale` widens or narrows the whole group.
static void cascade(V lip,float scale,float height,V stone,float throwOut=.55f,float veil=1){
    using namespace falls_detail;
    fallFx=true;
    cataract=lip;lips.push_back(lip);
    ledgeTone=stone;
    float T=(-.51f+sqrtf(.2601f+62.8f*height))/31.4f;
    auto chute=[&](float x,float width,float vx,float vz,float duration,float phase){
        return Jet{cataract+X*(x*scale),width*scale,vx,vz*throwOut,duration,phase,false};
    };
    Jet left=chute(-2.116f,.362f,-.84f,3.97f,.435f,1.14f);
    Jet right=chute(2.009f,.364f,.29f,3.79f,.561f,4.44f);
    impacts[0]=left.at(left.duration,0);
    impacts[1]=right.at(right.duration,0);
    strikes.push_back(impacts[0]);strikes.push_back(impacts[1]);
    ledge(impacts[0],-1);ledge(impacts[1],1);
    left.run();right.run();
    // Long chutes side by side make the body of the fall: broad ropes in
    // the middle, veils between them, thin trickles at the flanks.
    chute(-1.483f,.133f,-.64f,3.71f,T*1.01f,1.73f).run();
    chute(-.503f,.643f,-.44f,5.26f,T,2.91f).run();
    chute(.568f,.332f,.07f,4.96f,T*.995f,5.12f).run();
    chute(1.212f,.117f,.31f,3.61f,T*.98f,6.51f).run();
    // Thinner veils between the ropes give the fall body without closing its gaps.
    chute(-1.02f,.2f*veil,-.5f,4.4f,T*.99f,.63f).run();
    chute(.05f,.24f*veil,-.15f,4.2f,T*1.005f,3.77f).run();
    chute(1.62f,.2f*veil,.38f,4.3f,T*.97f,4.9f).run();
    for(int j=-8;j<=8;j++){
        V p=sill(j*.344f*scale);
        boulder(p+V{0,-.53f,rnd(-.64f,-.42f)},{.46f,.47f,.74f},stone*rnd(.57f,.87f),rnd(-.16f,.16f),7);
    }
    for(float x:{-2.57f,-1.71f,-1.28f,.19f,.98f,1.52f,2.46f}){
        V p=sill(x*scale);
        float size=fabsf(x)>2?.38f:fabsf(x)<.5f?.114f:.169f;
        boulder(p-Y*.16f,{size,.28f,.33f},stone*rnd(.68f,1.43f),rnd(-.27f,.27f),8);
        fountain(p+Z*.077f,2.68f,size,59);
    }
    // The stream slides over the rim as one smooth glassy sheet before
    // it breaks up into the chutes.
    {
        const int nx=96,ny=22;
        auto sheet=[&](int a,int b){
            float u=(float(a)/nx-.5f)*2*2.75f*scale;
            float s=float(b)/ny;
            V base=sill(u);
            float back=2.6f*(1-std::min(1.f,s/.72f)),over=std::max(0.f,(s-.72f)/.28f);
            float ripple=.012f*sinf(u*9+s*14)+.008f*sinf(u*23-s*9);
            return base+V{0,.045f+ripple*(1-over)-.16f*over*over,-back+.14f*over};
        };
        for(int a=0;a<nx;a++)for(int b=0;b<ny;b++){
            V p=sheet(a,b);
            float rip=noise(p*V{3,1,4});
            V col=mix(BLUE*.3f,CYAN*.6f,sm(.39f,1,rip)*.64f);
            float glint=sm(.66f,.94f,rip+.14f*signedN(p*14.f));
            quad(p,sheet(a+1,b),sheet(a+1,b+1),sheet(a,b+1),mix(col,FOREGROUND*1.2f,glint),WATER);
        }
        for(int k=0;k<26;k++){
            V p=sill((k/25.f-.5f)*2*3.f*scale)+V{rnd(-.2f,.2f),-.1f,rnd(-2.4f,-.3f)};
            float sz=rnd(.25f,.5f);
            if(k%2==0)boulder(p,{sz,sz*.7f,sz},stone*rnd(.5f,.8f),rnd(0,TAU),7);
        }
    }
    // A round bloom of spray hangs over each ledge the water strikes.
    V bloomTone=FOREGROUND*(dome*.9f+key*.22f);
    for(V hit:impacts){
        fountain(hit+Z*.4f,4.6f*sqrtf(scale),.5f*scale,int(520*scale));
        vapor(hit+V{0,.35f,.5f},1.3f*scale,.9f*scale,.42f,bloomTone);
        vapor(hit+V{0,.9f,.6f},2.f*scale,1.3f*scale,.1f,bloomTone);
    }
}

// A raised pool whose outline the ground decides. Whatever `reflects`
// accepts is copied upside down beneath the surface; the copy is seen
// only through this pool.
static void pond(V c,float rx,float rz,bool (*shape)(V),const std::function<bool(V)> &reflects){
    pools.push_back({c,rx,rz,0,shape});
    int tag=MIRROR|(int(pools.size())<<10);
    size_t n=faces.size();
    Pool &pool=pools.back();
    pool.first=n;
    for(size_t i=0;i<n;i++){
        Face f=faces[i];
        if(f.mat>255||f.mat==SHADE)continue;
        // Whatever floats on the surface has no reflection to show.
        if(std::max({f.a.y,f.b.y,f.c.y})<c.y+.03f)continue;
        if(!reflects((f.a+f.b+f.c)/3))continue;
        f.a.y=2*c.y-f.a.y;f.b.y=2*c.y-f.b.y;f.c.y=2*c.y-f.c.y;
        f.mat|=tag;
        faces.push_back(f);
        pool.from.push_back(uint32_t(i));
    }
}

static float sillStones=1;   // size of the stones along the lip of a small fall
static bool lipSheet=true;   // the glassy slide over the rim
// A small fall from one pool into the next: the long chutes and veils of
// the full fall, without the flanking ledges. Returns where it lands.
static V spill(V lip,float scale,float height,V stone,float throwOut=.4f,int chutes=7){
    using namespace falls_detail;
    fallFx=true;
    cataract=lip;lips.push_back(lip);
    float T=(-.51f+sqrtf(.2601f+62.8f*height))/31.4f;
    ageScale=std::clamp(1.1f/T,1.f,3.2f);stature=height;
    auto chute=[&](float x,float width,float vx,float vz,float duration,float phase){
        return Jet{cataract+X*(x*scale),width*scale,vx*.6f,vz*throwOut,duration,phase,false};
    };
    struct C{float x,w,vx,vz,t,phase;};
    const C plan[]={{-.503f,.643f,-.44f,5.26f,1,2.91f},{.568f,.332f,.07f,4.96f,.995f,5.12f},
                    {-1.483f,.133f,-.64f,3.71f,1.01f,1.73f},{1.212f,.117f,.31f,3.61f,.98f,6.51f},
                    {-1.02f,.2f,-.5f,4.4f,.99f,.63f},{.05f,.24f,-.15f,4.2f,1.005f,3.77f},{1.62f,.2f,.38f,4.3f,.97f,4.9f},
                    {-2.05f,.26f,-.7f,3.9f,.99f,1.14f},{2.1f,.22f,.3f,3.8f,.985f,4.44f}};
    for(int i=0;i<chutes&&i<9;i++){
        const C &c=plan[i];
        chute(c.x,c.w,c.vx,c.vz,T*c.t,c.phase).run();
    }
    float k=sqrtf(scale)*sillStones;
    float reach=chutes>7?2.6f:chutes>4?2.f:1.2f;
    for(int j=-8;j<=8&&sillStones>0;j++){
        if(fabsf(j*.344f)>reach+.4f)continue;
        V p=sill(j*.344f*scale);
        boulder(p+V{0,-.53f*k,rnd(-.64f,-.42f)*k},{.46f*k,.47f*k,.74f*k},stone*rnd(.57f,.87f),rnd(-.16f,.16f),7);
    }
    for(float x:{-2.57f,-1.71f,-1.28f,.19f,.98f,1.52f,2.46f}){
        if(fabsf(x)>reach+.5f||sillStones<=0)continue;
        V p=sill(x*scale);
        float size=(fabsf(x)>2?.38f:fabsf(x)<.5f?.114f:.169f)*k;
        boulder(p-Y*.16f*k,{size,.28f*k,.33f*k},stone*rnd(.68f,1.43f),rnd(-.27f,.27f),8);
        fountain(p+Z*.077f,2.68f*k,size,int(59*k));
    }
    // The pool slides over the rim as one smooth glassy sheet before it
    // breaks up into the chutes.
    if(lipSheet){
        const int nx=96,ny=14;
        float half=(reach+.25f)*scale;
        auto sheet=[&](int a,int b){
            float u=(float(a)/nx-.5f)*2*half;
            float s=float(b)/ny;
            V base=sill(u);
            float back=.9f*k*(1-std::min(1.f,s/.6f)),over=std::max(0.f,(s-.6f)/.4f);
            float ripple=.012f*sinf(u*9+s*14)+.008f*sinf(u*23-s*9);
            return base+V{0,.03f+ripple*(1-over)-.16f*over*over,-back+.14f*over};
        };
        for(int a=0;a<nx;a++)for(int b=0;b<ny;b++){
            V p=sheet(a,b);
            float rip=noise(p*V{3,1,4});
            V col=mix(WDEEP*.5f,mix(WDEEP,WLIGHT,.5f),sm(.39f,1,rip)*.64f);
            float glint=sm(.66f,.94f,rip+.14f*signedN(p*14.f));
            quad(p,sheet(a+1,b),sheet(a+1,b+1),sheet(a,b+1),mix(col,WLIGHT*1.1f,glint),WATER);
        }
    }
    V foot=chute(0,.3f,-.2f,4.6f,T,3).at(T,0);
    ageScale=1;stature=0;
    foot.y=lip.y-height;
    strikes.push_back(foot);
    return foot;
}

// The foot of a fall in still water: a boiling mound, spray thrown off
// it, foam drifting out into lace, swell rings, and a cloud of mist that
// rises and catches the light.
static void plunge(V foot,float r,float mist=1){
    using namespace falls_detail;
    V bloomTone=FOREGROUND*(dome*.9f+key*.22f);
    for(int i=0;i<110;i++){
        float a=rnd(0,TAU),d=r*sqrtf(rnd())*1.15f;
        V p=foot+V{cosf(a)*d*1.3f,0,sinf(a)*d*.75f};
        float s=r*rnd(.14f,.4f)*(1.2f-.55f*d/r);
        ball(p-Y*s*.35f,V{s*1.3f,s*.75f,s},10,mix(BLUE,FOREGROUND,rnd(.55f,.95f)),FOAM);
    }
    fountain(foot+Y*.1f,5.6f*sqrtf(r/2.4f),r*.8f,int(1100*r/2.4f));
    fountain(foot+V{-r*.5f,.1f,.2f},3.8f*sqrtf(r/2.4f),r*.35f,int(360*r/2.4f));
    fountain(foot+V{r*.55f,.1f,.15f},4.1f*sqrtf(r/2.4f),r*.35f,int(360*r/2.4f));
    ripples.push_back({foot+Z*r*.2f,r*1.15f,1.6f,1,0});
    strikes.push_back(foot);
    vapor(foot+Y*r*.3f,r*1.9f,r*.7f,.6f*mist,bloomTone);
    vapor(foot+V{.2f*r,r*1.1f,0},r*1.5f,r*1.1f,.2f*mist,bloomTone);
    vapor(foot+V{.1f*r,r*2.4f,0},r*1.3f,r*1.6f,.07f*mist,bloomTone);
    vapor(foot+V{-r*1.6f,r*.5f,r*.6f},r*1.5f,r*.6f,.2f*mist,bloomTone);
    vapor(foot+V{r*1.7f,r*.45f,r*.5f},r*1.3f,r*.55f,.16f*mist,bloomTone);
}

} // namespace terra

static void (*cloudScene)()=nullptr;
static void cloudPlan(){if(cloudScene)cloudScene();}
