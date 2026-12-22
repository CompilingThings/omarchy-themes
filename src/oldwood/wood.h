// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Old-growth timber and what lives on it: giant trunks whose bark is
// furrowed in the mesh itself, buttresses that run out into gnarled,
// forking roots, fallen logs, moss cushions, bracket fungi, toadstools,
// hanging lichen, fine ferns, wood sorrel and a broken canopy overhead.
namespace wood {

static V barkWarm,barkPale,barkDeep,mossDeep,mossLit,lichenTone,capA,capB,capPale,fernLo,fernHi;
static float (*land)(float,float)=nullptr;   // the ground roots creep over

static V spline(const std::vector<V> &k,float u){
    int n=int(k.size())-1;
    u=std::clamp(u,0.f,float(n));
    int i=std::min(int(u),n-1);
    V a=k[std::max(0,i-1)],b=k[i],c=k[i+1],d=k[std::min(n,i+2)];
    float t=u-i;
    V m=(c-a)*.5f,e=(d-b)*.5f;
    return mix(b,c,cubic(t))+(m*(1-t)-e*t)*(t*(1-t));
}
static float spline(const std::vector<float> &k,float u){
    int n=int(k.size())-1;
    u=std::clamp(u,0.f,float(n));
    int i=std::min(int(u),n-1);
    float a=k[std::max(0,i-1)],b=k[i],c=k[i+1],d=k[std::min(n,i+2)];
    float t=u-i;
    float m=(c-a)*.5f,e=(d-b)*.5f;
    return mix(b,c,cubic(t))+(m*(1-t)-e*t)*(t*(1-t));
}

// A closed band of quads round an axis, with a smooth normal at every
// vertex taken from its neighbours.
static void skin(const std::vector<V> &pos,const std::vector<V> &ctr,const std::vector<V> &col,int nu,int nv,int mat){
    std::vector<V> nor(pos.size());
    auto at=[&](int i,int j)->size_t{return size_t(j)*nu+size_t((i%nu+nu)%nu);};
    for(int j=0;j<=nv;j++)for(int i=0;i<nu;i++){
        V du=pos[at(i+1,j)]-pos[at(i-1,j)];
        V dv=pos[at(i,std::min(nv,j+1))]-pos[at(i,std::max(0,j-1))];
        V n=norm(cross(du,dv));
        if(dot(n,pos[at(i,j)]-ctr[j])<0)n=-n;
        nor[at(i,j)]=n;
    }
    for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
        size_t a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
        V tone=(col[a]+col[b]+col[c]+col[d])*.25f;
        geology::record(pos[a],pos[b],pos[c],nor[a],nor[b],nor[c],tone,mat);
        geology::record(pos[c],pos[d],pos[a],nor[c],nor[d],nor[a],tone,mat);
    }
}

// A limb swept along a bent path: a root, a log, a dead branch. Ridges of
// bark run along it, wander, and break into plates; burls swell it.
struct Shape {
    float tall0=1,tall1=1;      // upright stretch of the section, start and end
    float furrow=.11f,lump=.14f,twist=.5f,burl=.22f;
    int q=2,mat=ROOT;
    V col{},dark{};
    bool cut=false;             // a broken start that shows the heartwood
    float salt=0,detail=1;
    float fine=1;               // more, narrower ridges
};
static void sweep(const std::vector<V> &k,const std::vector<float> &rad,const Shape &s){
    int n=int(k.size())-1;
    float length=0,big=0;
    for(int i=0;i<n;i++)length+=len(k[i+1]-k[i]);
    for(float r:rad)big=std::max(big,r);
    float pitch=(s.q>=3?.032f:s.q==2?.06f:s.q==1?.15f:.5f)/s.detail;
    // Close to the lens the mesh is fine enough to show no facets.
    if(s.q>=2){
        float close=1e9f;
        for(V p:k)close=std::min(close,len(p-cam.eye));
        pitch=std::min(pitch,std::max(.014f,.0026f*close));
    }
    int nu=std::clamp(int(TAU*big*std::max(1.f,.5f*(s.tall0+1))/pitch),s.q<=0?7:12,s.q>=2?520:240);
    int nv=std::clamp(int(length/(pitch*1.7f)),n*3,s.q>=2?1200:520);
    int ridges=std::max(12,int(s.fine*TAU*big/(.075f+.1f*big)+.5f));
    std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1);
    V x{};
    for(int j=0;j<=nv;j++){
        float u=float(n)*j/nv,f=float(j)/nv;
        V c=spline(k,u),t=norm(spline(k,u+.03f)-spline(k,u-.03f));
        if(j==0){
            V side=cross(t,Y);
            if(len(side)<.25f)side=cross(t,X);
            x=norm(side);
        }else x=norm(x-t*dot(x,t));
        V y=cross(x,t);
        float R=std::max(.004f,spline(rad,u)),tall=mix(s.tall0,s.tall1,sm(0,.6f,f));
        float L=f*length;
        float swell=1+s.burl*sm(.6f,.9f,noise(V{L*.55f/std::max(.4f,big),s.salt,3}))+.07f*signedN(V{L*1.9f,s.salt,9});
        ctr[j]=c;
        for(int i=0;i<nu;i++){
            float phi=TAU*i/nu,ca=cosf(phi),sa=sinf(phi);
            V w=V{ca*2.2f,L*.24f,sa*2.2f}+one*s.salt;
            float warp=1.1f*signedN(w)+.45f*signedN(w*2.6f);
            float slant=L*(.05f+.1f/(big+.5f));
            float tt=ridges*phi/TAU+warp+L*s.twist*.15f+slant;
            float tri=fabsf(2*(tt-floorf(tt))-1);
            float tb=ridges*phi/TAU-.8f*warp-slant+.37f+.9f*signedN(w*1.3f+one*17);
            float trib=fabsf(2*(tb-floorf(tb))-1);
            float ridge=std::min(sm(.02f,.3f,tri),.25f+.75f*sm(0,.25f,trib));
            float plate=sm(.7f,.9f,noise(V{ca*3.1f,L*1.3f,sa*3.1f}+one*(s.salt+4)));
            ridge*=1-.4f*plate;
            float yc=L*(.9f/(.3f*big+.3f))+9.7f*value(uint32_t(int(floorf(tt))+4096)*2654435761u)+.6f*signedN(w*3.1f);
            ridge*=1-.7f*sm(.06f,0,fabsf(yc-floorf(yc)-.5f))*sm(.25f,.55f,noise(w*2.3f+one*31));
            // Fine strings of bark between the main furrows.
            float t3=ridges*3*phi/TAU+2.3f*warp+L*.21f;
            float string=sm(0,.3f,fabsf(2*(t3-floorf(t3))-1));
            ridge*=.82f+.18f*string;
            float lumpN=signedN(V{ca*1.1f+s.salt,L*.4f/std::max(.3f,big),sa*1.1f})
                       +.45f*signedN(V{ca*2.3f,L*1.1f/std::max(.3f,big),sa*2.3f+s.salt});
            float rr=R*swell*(1+s.lump*lumpN)-s.furrow*R*(1-ridge)*(.7f+.6f*noise(w*.6f));
            rr=std::max(rr,R*.25f);
            pos[size_t(j)*nu+i]=c+(x*ca+y*(sa*tall))*rr;
            col[size_t(j)*nu+i]=mix(s.dark,s.col,(s.fine>1.2f?.72f:.3f)+(s.fine>1.2f?.28f:.7f)*ridge)*(1+.22f*lumpN+.2f*signedN(c*.9f+V{ca,sa,0}));
        }
    }
    skin(pos,ctr,col,nu,nv,s.mat);
    auto heartwood=[&](V c,V t,size_t at){
        // Splintered heartwood, paler than the bark, in rough rings.
        const int rings=9;
        std::vector<V> edge(pos.begin()+at,pos.begin()+at+nu),prev=edge;
        for(int g=1;g<=rings;g++){
            float f=1-float(g)/rings;
            V tone=mix(mix(barkPale,FOREGROUND,.35f)*1.45f,mix(barkPale,barkWarm,.5f)*1.25f,.5f+.5f*sinf(g*2.1f+s.salt))*(g==1?.55f:1);
            for(int i=0;i<nu;i++){
                V in=g==rings?c-t*.02f:c+(edge[i]-c)*f-t*(.05f*big*(value(grid(i/3,g,7))-.3f));
                V in2=g==rings?in:c+(edge[(i+1)%nu]-c)*f-t*(.05f*big*(value(grid((i+1)/3,g,7))-.3f));
                quad(prev[i],prev[(i+1)%nu],in2,in,tone*(.92f+.16f*value(grid(i/2,g,3))),STONE);
                prev[i]=in;
            }
        }
    };
    if(s.cut)heartwood(k[0],norm(k[1]-k[0]),0);
    float tip=rad.back();
    if(s.cut&&tip>.3f)heartwood(k[n],norm(k[n-1]-k[n]),size_t(nv)*nu);
    else if(tip>.03f){
        V c=k[n];
        for(int i=0;i<nu;i++)tri(c,pos[size_t(nv)*nu+i],pos[size_t(nv)*nu+(i+1)%nu],s.dark,STONE);
    }
}

// Several roots twisted round each other along one path.
static void braid(const std::vector<V> &k,const std::vector<float> &rad,int strands,float turns,Shape s){
    int n=int(k.size())-1;
    const int m=16;
    for(int g=0;g<strands;g++){
        std::vector<V> kk;std::vector<float> rr;
        float phase=TAU*g/strands+rnd(-.4f,.4f),thick=rnd(.42f,.62f),wob=rnd(0,TAU);
        for(int i=0;i<=m;i++){
            float f=float(i)/m,u=f*n;
            V c=spline(k,u),t=norm(spline(k,u+.05f)-spline(k,u-.05f));
            V side=norm(cross(t,Y)+V{.001f,0,0}),up=cross(side,t);
            float R=spline(rad,u);
            float a=phase+turns*TAU*f+.5f*sinf(f*7+wob);
            float off=R*(.52f+.12f*sinf(f*11+wob));
            kk.push_back(c+(side*cosf(a)+up*sinf(a))*off);
            rr.push_back(R*thick*(1+.15f*sinf(f*9+wob*2)));
        }
        s.salt+=7.3f;
        sweep(kk,rr,s);
    }
}

// A cushion of moss: a low dome with a lumpy outline.
static void cushion(V p,V r,V tone,int q=2){
    float near=len(p-cam.eye);
    int nu=q>=2?(near<5?110:near<9?64:near<22?34:22):10,nv=q>=2?(near<5?34:near<9?20:near<22?11:7):3;
    std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1,p-Y*r.y);
    float salt=rnd(0,50);
    for(int j=0;j<=nv;j++){
        float v=float(j)/nv,e=mix(-.25f,PI/2-.04f,v);
        for(int i=0;i<nu;i++){
            float a=TAU*i/nu;
            V d=axis(a);
            float lump=1+.2f*signedN(V{d.x*1.7f+salt,v*2,d.z*1.7f})+.1f*signedN(V{d.x*4.1f,v*5+salt,d.z*4.1f});
            pos[size_t(j)*nu+i]=p+V{d.x*r.x*cosf(e)*lump,r.y*sinf(e)*(.8f+.2f*lump),d.z*r.z*cosf(e)*lump};
            col[size_t(j)*nu+i]=tone*(.85f+.3f*v)*(1+.08f*signedN(V{d.x*2+salt,v*2,d.z*2}));
        }
    }
    skin(pos,ctr,col,nu,nv,MOSS);
}

// A water-worn stone: a smooth lump, flattened, a little lopsided.
static void cobble(V p,V r,V tone,int q=2){
    float near=len(p-cam.eye);
    int nu=q>=2?(near<5?110:near<9?64:30):12,nv=q>=2?(near<5?54:near<9?32:15):6;
    std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1,p);
    float salt=rnd(0,50),turn=rnd(0,TAU);
    for(int j=0;j<=nv;j++){
        float v=float(j)/nv,e=mix(-PI/2+.05f,PI/2-.05f,v);
        for(int i=0;i<nu;i++){
            float a=TAU*i/nu;
            V d=axis(a+turn);
            V n3={d.x*cosf(e),sinf(e),d.z*cosf(e)};
            float lump=1+.16f*signedN(n3*1.3f+one*salt)+.07f*signedN(n3*3.1f+one*salt);
            float flatTop=e>0?powf(sinf(e)+.001f,.8f):sinf(e);
            pos[size_t(j)*nu+i]=p+V{n3.x*r.x*lump,flatTop*r.y*lump,n3.z*r.z*lump};
            col[size_t(j)*nu+i]=tone*(1+.05f*signedN(n3*1.6f+one*salt));
        }
    }
    skin(pos,ctr,col,nu,nv,CLIFF);
}

// One of the great trees. The column leans a little, flares to the
// ground and throws out buttresses; the bark is cut into ridges that
// wander, fork and break into plates.
struct Giant {
    V base;float r,H;int q;
    float yaw=0,lean=0,salt=0,flare=.85f,furrow=.1f,twist=.02f;
    float detailTop=30;         // modelled finely up to here
    struct Fin{float a,amp,w,h,phase;};
    std::vector<Fin> fins;
    V tone{};
    Giant(V b,float radius,float height,int quality):base(b),r(radius),H(height),q(quality){
        yaw=rnd(0,TAU);lean=rnd(-.5f,.5f);salt=rnd(0,90);
        tone=mix(barkWarm,barkPale,rnd(0,.35f))*rnd(.85f,1.15f);
        int n=6+ri(4);
        float a0=rnd(0,TAU);
        for(int i=0;i<n;i++)
            fins.push_back({a0+TAU*(i+rnd(-.3f,.3f))/n,rnd(.25f,.5f),rnd(.085f,.13f),rnd(.6f,1.3f),rnd(0,TAU)});
    }
    V centre(float y)const{
        float f=y/H;
        return base+Y*y+axis(yaw)*(lean*H*.05f*f*f)+axis(yaw+2)*(.22f*r*sinf(f*5));
    }
    float body(float y)const{
        return r*(1+flare*expf(-std::max(0.f,y+.4f*r)/(1.15f*r)))*(1-.5f*sat(y/H));
    }
    int ridges()const{return std::max(9,int(TAU*r/(.11f*r+.14f)+.5f));}
    float radius(float a,float y,float *ridgeOut=nullptr)const{
        V d=axis(a);
        float R=body(y);
        R*=1+.07f*signedN(V{d.x*1.3f,y*.04f+salt,d.z*1.3f})+.03f*signedN(V{d.x*3.1f,y*.11f,d.z*3.1f+salt});
        float fin=0;
        for(const Fin &f:fins){
            float x=remainderf(a-f.a-.12f*sinf(y*.35f/r*4+f.phase),TAU)/f.w;
            fin+=f.amp*expf(-powf(fabsf(x)+.001f,1.4f))*expf(-std::max(0.f,y+.3f*r)/(f.h*r))*(1+.25f*signedN(V{f.phase,y*.6f/r*3,salt}));
        }
        R+=r*fin;
        V q3=V{d.x*r*.55f,y*.11f,d.z*r*.55f}+one*salt;
        float warp=1.25f*signedN(q3)+.55f*signedN(q3*2.7f);
        float s=ridges()*a/TAU;
        // Two families of furrows lean across each other, so the ridges
        // join and part in long lozenges, as on an old conifer.
        float slant=y*(.07f+.6f/(r+2));
        float t=s+warp+slant*.5f+y*twist;
        float tri=fabsf(2*(t-floorf(t))-1);
        float tb=s-.8f*warp-slant*.5f+.37f+.9f*signedN(q3*1.3f+one*17);
        float trib=fabsf(2*(tb-floorf(tb))-1);
        float ridge=std::min(sm(0,.17f,tri),.2f+.8f*sm(0,.15f,trib));
        // Cross cracks break every ridge into long plates.
        float id=floorf(t);
        float yc=y*(.9f/(.25f*r+.4f))+9.7f*value(uint32_t(int(id)+4096)*2654435761u)+.6f*signedN(q3*3.1f);
        float crack=sm(.05f,0,fabsf(yc-floorf(yc)-.5f))*sm(.25f,.55f,noise(q3*2.3f+one*31));
        ridge*=1-.75f*crack;
        // Stringy fibres split the back of every ridge.
        float t2=s*3+1.7f*signedN(q3*1.9f+one*5)+.5f;
        float tri2=fabsf(2*(t2-floorf(t2))-1);
        ridge*=.74f+.26f*sm(0,.45f,tri2);
        float plate=sm(.72f,.9f,noise(V{d.x*r*1.4f,y*.9f,d.z*r*1.4f}+one*salt));
        ridge*=1-.45f*plate;
        float depth=furrow*r*(.7f+.6f*noise(q3*.8f));
        if(ridgeOut)*ridgeOut=ridge;
        return R-depth*(1-ridge);
    }
    V surface(float a,float y)const{return centre(y)+axis(a)*radius(a,y);}
    void trunk()const{
        int N=ridges();
        int nu=q>=3?N*18:q==2?N*10:q==1?N*5:q==0?N*2:16;
        nu=std::min(nu,1400);
        float step=q>=3?.09f:q==2?.16f:q==1?.5f:q==0?1.6f:6;
        std::vector<float> ys;
        for(float y=-.6f*r-1;y<H;){
            ys.push_back(y);
            float grow=y<detailTop?1+std::max(0.f,y)*.03f:6;
            y+=step*grow;
        }
        ys.push_back(H);
        int nv=int(ys.size())-1;
        std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1);
        V deep=barkDeep*(dot(tone,one)/dot(barkWarm,one));
        #pragma omp parallel for schedule(dynamic,4)
        for(int j=0;j<=nv;j++){
            float y=ys[j];
            ctr[j]=centre(y);
            for(int i=0;i<nu;i++){
                float a=TAU*i/nu,ridge;
                float R=radius(a,y,&ridge);
                V p=ctr[j]+axis(a)*R;
                float streak=noise(V{cosf(a)*3+salt,y*.05f,sinf(a)*3});
                V c=mix(tone,barkPale*(dot(tone,one)/dot(barkPale,one))*1.15f,sm(.5f,.85f,streak)*.6f);
                pos[size_t(j)*nu+i]=p;
                col[size_t(j)*nu+i]=mix(deep,c,.05f+.95f*ridge)*(1+.16f*signedN(p*.6f));
            }
        }
        skin(pos,ctr,col,nu,nv,BARK);
    }
    // Roots leave each buttress, creep over the ground in humps, fork
    // and dive. `skip` keeps a sector clear (for water, or a hand-laid root).
    void root(V from,float ang,float R,float reach,int depth,float tall,int rq)const{
        const int n=8;
        std::vector<V> k{from};
        std::vector<float> rr{R};
        struct Fork{V p;float a,R,reach;};
        std::vector<Fork> forks;
        V p=from;
        float bend=rnd(-.35f,.35f);
        for(int i=1;i<=n;i++){
            float f=float(i)/n;
            ang+=bend*.5f+rnd(-.45f,.45f)*(.35f+f);
            p+=axis(ang)*(reach/n*rnd(.8f,1.2f));
            float Ri=R*powf(std::max(.002f,1-f),.75f)*rnd(.85f,1.12f)+.03f;
            float g=land?land(p.x,p.z):base.y;
            float y=g+Ri*(.25f+.55f*rnd(-.5f,1.f));
            if(i==1)y=std::max(y,mix(from.y,g+Ri*.5f,.6f));
            if(i==n){y=g-Ri*2-.3f;Ri*=.4f;}
            p.y=y;
            k.push_back(p);rr.push_back(Ri);
            if(depth>0&&i>=2&&i<n&&rnd()<.62f)
                forks.push_back({p-Y*Ri*.2f,ang+(rnd()<.5f?-1:1)*rnd(.5f,1.2f),Ri*.62f,reach*(1-f)*rnd(.6f,.95f)+R*2.2f});
        }
        Shape s;
        s.tall0=tall;s.q=rq;s.col=tone;s.dark=barkDeep;s.salt=rnd(0,40);s.furrow=.085f;s.lump=.2f;s.burl=.42f;s.twist=1.4f;
        sweep(k,rr,s);
        if(rq>=2)for(int i=1;i<n-1;i++){
            // Moss pads sit on the back of every hump.
            for(int g=0;g<2;g++){
                if(rnd()<.45f){rnd();continue;}
                float f=rnd();
                V c=mix(k[i],k[i+1],f);
                float R=mix(rr[i],rr[i+1],f);
                if(len(c-cam.eye)>60){rnd();continue;}
                cushion(c+Y*(R*.82f),{R*rnd(.5f,.85f),R*rnd(.18f,.3f)+.02f,R*rnd(.4f,.7f)},mix(mossDeep,mossLit,rnd(.2f,.9f)));
            }
        }
        for(const Fork &f:forks)root(f.p,f.a,f.R,f.reach,depth-1,1,rq);
    }
    void roots(const std::vector<float> &skip={},float skipHalf=.5f)const{
        if(q<1)return;
        for(const Fin &f:fins){
            bool off=false;
            for(float s:skip)if(fabsf(remainderf(f.a-s,TAU))<skipHalf)off=true;
            if(off)continue;
            float y0=r*(.25f+.5f*f.amp);
            V from=centre(y0)+axis(f.a)*(body(y0)*.8f);
            root(from,f.a,r*(.11f+.16f*f.amp),r*rnd(2.6f,4.4f),q>=2?2:1,1.6f,q);
            // A lesser root leaves the trunk beside it.
            float a2=f.a+rnd(.25f,.5f)*(rnd()<.5f?-1:1);
            bool off2=false;
            for(float s:skip)if(fabsf(remainderf(a2-s,TAU))<skipHalf)off2=true;
            if(off2)continue;
            V from2=centre(r*.2f)+axis(a2)*(body(r*.2f)*.85f);
            root(from2,a2,r*rnd(.07f,.12f),r*rnd(1.8f,3.2f),q>=2?1:0,1.3f,std::min(q,2));
        }
    }
    // The living crown, far overhead: whorls of long limbs, each carrying
    // its own row of fir boughs.
    void crown(float from,int bq,V green)const{
        grove::Tree t(V{0,0,0},1,bq);
        t.bark=tone*.7f;
        int layers=bq>=2?16:bq==1?12:8;
        float a=rnd(0,TAU);
        for(int i=0;i<layers;i++){
            float f=(i+rnd(0,.6f))/layers,y=mix(from,H*.98f,f);
            int limbs=3+ri(3);
            for(int j=0;j<limbs;j++){
                float ang=a+TAU*(j+rnd(-.3f,.3f))/limbs;
                V out=axis(ang),side=axis(ang+PI/2);
                float span=r*mix(3.6f,.9f,powf(f+.001f,1.2f))*rnd(.7f,1.2f);
                V foot=centre(y)+out*(body(y)*.7f);
                float droop=rnd(.1f,.4f),lift=rnd(0,.25f),veer=rnd(-.3f,.3f);
                auto at=[&](float u){
                    return foot+out*(span*u)+Y*(span*(lift*u-droop*u*u+.25f*u*u*u))+side*(span*veer*u*u);
                };
                V c=green*rnd(.75f,1.2f)*(.5f+.55f*f);
                if(bq<=0){t.bough(foot,out,span,f,c);continue;}
                std::vector<V> k;std::vector<float> rr;
                for(int s=0;s<=5;s++){
                    float u=s/5.f;
                    k.push_back(at(u));rr.push_back(span*.026f*(1-.85f*u)+.03f);
                }
                Shape sh;
                sh.q=bq>=2?1:0;sh.col=tone*.7f;sh.dark=barkDeep;sh.furrow=.05f;sh.lump=.1f;sh.burl=.1f;sh.salt=y;
                sweep(k,rr,sh);
                int n=bq>=2?int(span*1.1f)+4:int(span*.5f)+3;
                for(int s=0;s<n;s++){
                    float u=.2f+.8f*(s+rnd(.3f,.9f))/n;
                    float sd=s%2?1:-1;
                    V dir=norm(V{out.x,0,out.z}*rnd(.3f,.9f)+side*(sd*rnd(.5f,1)));
                    t.bough(at(u),dir,span*rnd(.22f,.36f)*(1.15f-.5f*u)+.6f,f,c*rnd(.85f,1.2f));
                }
                t.bough(at(1),out,span*.3f+.5f,f,c*1.1f);
            }
            a+=rnd(.5f,1.9f);
        }
    }
};

// A fine fern: every pinna is a row of small pointed lobes.
static void frondFine(V base,V dir,float length,float lift,float droop,float width,V col,int pairs,int q){
    V flat=norm(V{dir.x,0,dir.z}+V{.0001f,0,0});
    V side=cross(flat,Y);
    float phase=rnd(0,TAU),curl=rnd(-.06f,.06f);
    auto spine=[&](float t){
        return base+(flat*t+Y*(lift*t-droop*t*t))*length+side*(curl*length*t*t+.02f*length*sinf(phase+4*t)*t);
    };
    V prev=spine(0);
    float rib=length*.007f;
    int lobes=q>=2?5:3;
    for(int i=1;i<=pairs;i++){
        float t=float(i)/pairs;
        V p=spine(t);
        V tangent=norm(p-prev);
        V up=norm(cross(side,tangent));
        if(up.y<0)up=-up;
        tube(prev,p,rib*(1.2f-t),rib*(1.2f-t-1.f/pairs),3,col*.72f,LEAF);
        prev=p;
        if(t<.14f)continue;
        float profile=powf(std::max(.002f,1-t),.7f)*sm(.1f,.32f,t)+.04f;
        float w=width*length*profile*rnd(.85f,1.12f);
        for(int s=-1;s<=1;s+=2){
            V out=norm(side*float(s)+tangent*.42f+up*.16f);
            V tip=p+out*w-Y*(w*.2f*rnd(.5f,1.3f));
            V across=norm(cross(out,up));
            V c=col*rnd(.8f,1.2f)*(.7f+.45f*t);
            // A sword fern's pinna: one narrow blade, folded along its
            // midrib, with a small ear at the base on the forward side.
            float hw=w*rnd(.13f,.17f);
            V fold=up*(hw*.35f);
            V a1=mix(p,tip,.22f),a2=mix(p,tip,.62f);
            V l1=a1+across*hw-fold,l2=a2+across*(hw*.78f)-fold,r1=a1-across*(hw*.9f)-fold,r2=a2-across*(hw*.7f)-fold;
            tri(p,l1,a1,c,LEAF);tri(a1,l1,l2,c,LEAF);tri(a1,l2,a2,c,LEAF);tri(a2,l2,tip,c,LEAF);
            V d=c*.8f;
            tri(p,a1,r1,d,LEAF);tri(a1,a2,r1,d,LEAF);tri(r1,a2,r2,d,LEAF);tri(a2,tip,r2,d,LEAF);
            if(lobes>=5)tri(p,p+across*(hw*1.5f)+out*(w*.1f),l1,c*1.08f,LEAF);
        }
    }
}
static void fernFine(V p,float size,V col,int q=2){
    int n=ri(4)+8;
    float a=rnd(0,TAU);
    for(int i=0;i<n;i++){
        float angle=a+TAU*(i+rnd(-.3f,.3f))/n;
        float l=size*rnd(.7f,1.2f);
        frondFine(p,axis(angle),l,rnd(.75f,1.35f),rnd(.6f,1.05f),rnd(.19f,.26f),col*rnd(.82f,1.2f),q>=2?std::clamp(int(18+9*size),22,44):16,q);
    }
    // One or two young fronds still stand upright in the middle.
    for(int i=0;i<2;i++)
        frondFine(p,axis(rnd(0,TAU)),size*rnd(.45f,.7f),rnd(1.5f,2.1f),rnd(.5f,.9f),.2f,mix(col,fernHi,.6f)*1.1f,q>=2?20:12,q);
}
// Ferns by distance: fine up close, plain further off.
static void fern(V p,float size,V col){
    float d=len(p-cam.eye);
    if(d<30)fernFine(p,size,col,d<15?2:1);
    else flora::fern(p,size,col,d<60?2:d<100?1:0);
}

// Wood sorrel: three heart-shaped leaflets on each thin stalk.
static void sorrel(V p,float s,V col,int n){
    for(int i=0;i<n;i++){
        float a=rnd(0,TAU);
        V foot=p+axis(a)*(rnd(0,1.6f)*s);
        V top=foot+Y*(s*rnd(.5f,1.1f))+axis(a)*(s*.2f);
        V w=axis(a+PI/2)*(s*.02f);
        tri(foot-w,foot+w,top,col*.5f,GRASS);
        float a0=rnd(0,TAU),l=s*rnd(.42f,.6f);
        V c=col*rnd(.8f,1.25f);
        for(int k=0;k<3;k++){
            V d=axis(a0+k*TAU/3),e=axis(a0+k*TAU/3+PI/2);
            V lift=Y*(l*rnd(.05f,.3f));
            V notch=top+d*(l*.78f)+lift,left=top+d*l+e*(l*.5f)+lift,right=top+d*l-e*(l*.5f)+lift;
            tri(top,left,notch,c,LEAF);
            tri(top,notch,right,c*.86f,LEAF);
        }
    }
}

// A spire of small bells on a stalk, as a foxglove carries them.
static void bells(V p,float h,V col){
    V lean=axis(rnd(0,TAU))*(h*rnd(0,.18f));
    V top=p+Y*h+lean;
    tube(p,top,h*.014f,h*.006f,4,mix(fernLo,fernHi,.5f)*.8f,LEAF);
    for(int k=0;k<4;k++){
        float a=rnd(0,TAU);
        V d=axis(a),e=axis(a+PI/2);
        float l=h*rnd(.22f,.34f);
        V c=mix(fernLo,fernHi,rnd(.2f,.7f));
        tri(p,p+d*l+e*(l*.3f)+Y*(l*.3f),p+d*l-e*(l*.3f)+Y*(l*.15f),c,LEAF);
    }
    int n=7+ri(6);
    for(int i=0;i<n;i++){
        float f=.4f+.58f*i/n,a=i*2.4f+rnd(-.3f,.3f);
        V o=mix(p,top,f),d=axis(a);
        float s=h*.06f*(1.25f-.5f*f)*rnd(.8f,1.2f);
        V mouth=o+d*(s*1.5f)-Y*(s*1.1f),e=axis(a+PI/2)*(s*.75f);
        V tone=col*rnd(.8f,1.2f);
        tri(o,mouth+e,mouth-e,tone,LEAF);
        tri(o+Y*(s*.5f),mouth+e,mouth+Y*(s*.6f),tone*.8f,LEAF);
        tri(o+Y*(s*.5f),mouth-e,mouth+Y*(s*.6f),tone*.9f,LEAF);
    }
}

// A turned solid, smooth all round: `at` gives a point for the angle and
// for v running from the middle of the top, over the rim, to the middle below.
template<class P,class C>
static void turned(V heart,V up,float thick,int nu,int nv,P at,C tone){
    std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1);
    for(int j=0;j<=nv;j++){
        float v=float(j)/nv;
        ctr[j]=heart+up*(thick*(v<.5f?-1.f:1.f));
        for(int i=0;i<nu;i++){
            float a=TAU*i/nu;
            pos[size_t(j)*nu+i]=at(a,v);col[size_t(j)*nu+i]=tone(a,v);
        }
    }
    skin(pos,ctr,col,nu,nv,CAP);
}
// Shelf fungus on a log or a trunk: a thick, banded plate with a rounded
// lip and a pale underside. Its back half is sunk in the wood.
static void bracket(V p,V out,float s){
    out=norm(V{out.x,0,out.z}+V{.0001f,0,0});
    V side=cross(Y,out);
    float salt=rnd(0,20),droop=rnd(.05f,.2f);
    bool near=len(p-cam.eye)<16;
    const float lip=.6f;        // where the top turns under
    auto wav=[&](float a){return 1+.07f*sinf(a*3+salt)+.05f*sinf(a*7+salt*2)+.02f*sinf(a*17+salt);};
    auto at=[&](float a,float v){
        float r=v<lip?sinf(PI/2*v/lip):cosf(PI/2*(v-lip)/(1-lip));
        float h=v<lip?.17f*cosf(PI/2*v/lip):-.17f*sinf(PI/2*(v-lip)/(1-lip));
        // Growth rings stand up as low ridges on the top.
        if(v<lip)h+=.018f*sinf(r*26+.8f*sinf(a*3+salt))*sm(.15f,.4f,r)*sm(1,.93f,r);
        r=std::max(r,.004f);
        return p+(out*cosf(a)+side*(sinf(a)*1.2f))*(s*r*wav(a))+Y*(s*(h-droop*r*r+.05f*r*sinf(a*4+salt)));
    };
    auto tone=[&](float a,float v){
        if(v>lip+.04f)return capPale*(.6f+.05f*sinf(a*40));
        float r=sinf(PI/2*std::min(v,lip)/lip)+.03f*signedN(V{cosf(a)*3+salt,v*4,sinf(a)*3});
        V c=mix(capB*.55f,capB,sm(.2f,.5f,r));
        c=mix(c,capA,sm(.5f,.74f,r));
        c=mix(c,capPale*1.05f,sm(.84f,.96f,r));
        return c*(.88f+.16f*sinf(r*26));
    };
    turned(p,Y,s,near?120:48,near?44:18,at,tone);
}
// A toadstool: bent stalk, domed cap with a wavy, inrolled rim, pale gills.
static void toadstool(V p,float h,V cap,int q=2){
    V bend=axis(rnd(0,TAU))*(h*rnd(0,.25f));
    float r=h*rnd(.32f,.55f),sr=h*rnd(.05f,.08f);
    float peak=rnd(.45f,.8f),salt=h*97;
    V top=p+Y*h+bend;
    bool near=q>=2&&len(p-cam.eye)<14;
    // The stalk swells towards the foot.
    {
        int nu=near?28:q>=2?12:7,nv=near?24:8;
        std::vector<V> pos(size_t(nu)*(nv+1)),col(pos.size()),ctr(nv+1);
        for(int j=0;j<=nv;j++){
            float f=float(j)/nv;
            ctr[j]=p+Y*(h*(1.04f*f-.1f))+bend*(f*f);
            float w=sr*(.9f+.75f*sq(1-f));
            for(int i=0;i<nu;i++){
                float a=TAU*i/nu;
                pos[size_t(j)*nu+i]=ctr[j]+axis(a)*(w*(1+.05f*sinf(a*5+salt)));
                col[size_t(j)*nu+i]=capPale*(.62f+.3f*f+.06f*sinf(a*9+salt));
            }
        }
        skin(pos,ctr,col,nu,nv,CAP);
    }
    const float lip=.62f;
    auto at=[&](float a,float v){
        float w=1+.035f*sinf(a*3+salt)+.02f*sinf(a*7+salt);
        float e=v<lip?1.75f*v/lip:0;
        float rr=v<lip?sinf(e):mix(sinf(1.75f),.02f,(v-lip)/(1-lip));
        float y=v<lip?cosf(e)-.15f:mix(cosf(1.75f)-.15f,.02f,powf((v-lip)/(1-lip),.6f));
        rr=std::max(rr,.004f);
        return top+axis(a)*(r*rr*w)+Y*(r*peak*y+r*.03f*rr*sinf(a*3+salt));
    };
    auto tone=[&](float a,float v){
        if(v>lip+.02f)return capPale*(.5f+.13f*sinf(a*46));
        float f=v/lip;
        V c=mix(cap*1.12f,cap*.72f,sm(.1f,.9f,f));
        c=mix(c,mix(cap,capPale,.55f),sm(.9f,1,f)*.7f);
        return c*(1+.1f*signedN(V{cosf(a)*f*4+salt,2,sinf(a)*f*4}));
    };
    turned(top,Y,r,near?110:q>=2?36:14,near?48:q>=2?18:9,at,tone);
}

// Old man's beard: pale strands hanging in bunches from a limb.
static void beard(V p,float l,int strands,float spread){
    for(int s=0;s<strands;s++){
        V a=p+V{rnd(-1,1)*spread,rnd(-.05f,.05f),rnd(-1,1)*spread*.6f};
        float lenS=l*powf(rnd(),.7f)+.1f*l,ph=rnd(0,TAU);
        V drift=axis(rnd(0,TAU))*rnd(0,.1f);
        float w0=rnd(.006f,.015f)*(1+l*.06f);
        V col=lichenTone*rnd(.7f,1.25f);
        V prior=a;
        const int n=7;
        for(int i=1;i<=n;i++){
            float t=float(i)/n;
            V q=a+(drift*t-Y*t)*lenS+axis(ph+t*4)*(.02f*lenS*sinf(t*8+ph));
            // Each strand starts and ends in a point.
            float wa=w0*(1.1f-t+1.f/n)*(i==1?.12f:1),wb=w0*(1.02f-t);
            quad(prior-X*wa,prior+X*wa,q+X*wb,q-X*wb,col*(.8f+.3f*t),LEAF);
            if(i<n&&rnd()<.6f){
                V e=q+V{rnd(-1,1)*.08f*lenS,-rnd(.08f,.25f)*lenS,0};
                tri(q-X*wb,q+X*wb,e,col*1.1f,LEAF);
            }
            prior=q;
        }
    }
}

// The roof of the forest, far above the picture: leaf masses that cast
// the shade, with gaps where the sun gets through. A `Gap` opens the roof
// over a chosen place on the ground.
struct Gap{V at;float r;};
static void canopy(float x0,float x1,float z0,float z1,float yLo,float yHi,float cover,
                   const std::vector<Gap> &gaps,V tone,float cell=3){
    auto open=[&](V p,float pad){
        for(const Gap &g:gaps){
            V q=p-sun*((p.y-g.at.y)/sun.y);
            if(hypotf(q.x-g.at.x,q.z-g.at.z)<g.r+pad)return true;
        }
        return false;
    };
    auto pad=[&](V p,float r){
        V u=norm(X+Y*rnd(-.25f,.25f)),v=norm(Z+Y*rnd(-.25f,.25f));
        float a0=rnd(0,TAU);
        V last=p+(u*cosf(a0)+v*sinf(a0))*r;
        V c=tone*rnd(.6f,1.3f);
        for(int k=1;k<=7;k++){
            float a=a0+TAU*k/7;
            V next=p+(u*cosf(a)+v*sinf(a))*(r*rnd(.7f,1.2f));
            tri(p,last,next,c,SHADE);
            last=next;
        }
    };
    for(float z=z0;z<z1;z+=cell)for(float x=x0;x<x1;x+=cell){
        V p={x+rnd(0,cell),rnd(yLo,yHi),z+rnd(0,cell)};
        float n=noise(V{p.x*.045f,3,p.z*.045f})+.4f*noise(V{p.x*.13f,7,p.z*.13f});
        if(n*.72f>cover||open(p,cell*.5f)){rnd();continue;}
        pad(p,cell*rnd(.75f,1.25f));
    }
    // Loose sprays round every gap break its edge into dapples.
    int small=int((x1-x0)*(z1-z0)/(cell*cell)*1.5f);
    for(int i=0;i<small;i++){
        V p={rnd(x0,x1),rnd(yLo,yHi),rnd(z0,z1)};
        if(open(p,-cell*.15f)&&rnd()<.75f){rnd();continue;}
        pad(p,cell*rnd(.12f,.4f));
    }
}

// Open the roof for good: whatever leaf still shades a gap is taken away.
static void openSky(const std::vector<Gap> &gaps,float above){
    for(Face &f:faces){
        if(f.mat!=LEAF&&f.mat!=SHADE)continue;
        V p=(f.a+f.b+f.c)/3;
        if(p.y<above)continue;
        for(const Gap &g:gaps){
            V q=p-sun*((p.y-g.at.y)/sun.y);
            float d=hypotf(q.x-g.at.x,q.z-g.at.z);
            if(d<g.r*(.75f+.5f*value(grid(int(p.x*7),int(p.y*7),int(p.z*7))))){f.b=f.c=f.a;break;}
        }
    }
}

} // namespace wood
