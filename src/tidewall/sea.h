// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The open sea. Its surface is a real mesh, raised by trains of swell
// that bend round the rocks, steepen over the shallows and break. Every
// pixel then works out its own slope from the same waves, and from that
// the sky and the stacks mirrored in it, the green light inside a wave
// face, the glitter of the sun, and the foam: solid where water is beaten
// against stone or a crest falls over, torn into lace as it drifts away.
namespace sea {

static bool on=false;
static float level=0;

// One train of swell travelling along (dx,dz).
struct Train {
    float dx,dz,len,amp;
    float sharp=1.7f;   // how peaked the crests are
    float warp=1;       // how far the crest lines wander
    float white=0;      // share of crests that break
    float bend=1.6f;    // lag of the crest over the shallows round a rock
    float shoal=.35f;   // growth in height over the same shallows
    float skew=.45f;    // how much steeper the front is than the back
};
static std::vector<Train> trains;
static float chop=1;          // short wind waves
static float rings=1;         // swell thrown back from the rocks
static float reach=7;         // width of the foam belt round each rock
static float churn=1;         // how much of that belt is white
static float glitter=1;       // strength of the sun path
static float rough=.05f;      // slope of the ripples too small to draw
static float mirror=1;        // strength of mirrored stacks and sky
static float lace=.55f;          // scale of the foam cells
static float seaSky=.3f;      // how much of the far sea is mirrored sky
static float sunSlope=3;        // contrast of sunlit and shaded faces of the swell
static float sunlit=.1f;        // sunlight scattered back out of the water
static float streak=0;        // loose foam lines far from any rock
static V deep,shallow,milk,glow;
// Where the sea runs out on a beach: 1 in open water, 0 at the strand.
static float (*hush)(float,float)=nullptr;
// Foam left by a wave that has just run over a place.
struct Wash { V pos; float rx,rz,gain; };
static std::vector<Wash> washes;

// Distance from any point of the sea to the nearest rock at the waterline.
struct Shore {
    float x0,z0,cell;int nx=0,nz=0;
    std::vector<float> d;
    float at(float x,float z)const{
        float fx=(x-x0)/cell,fz=(z-z0)/cell;
        int i=int(floorf(fx)),j=int(floorf(fz));
        if(i<0||j<0||i>=nx-1||j>=nz-1)return 60;
        float a=fx-i,b=fz-j;
        const float *r=&d[size_t(j)*nx+i];
        return mix(mix(r[0],r[1],a),mix(r[nx],r[nx+1],a),b);
    }
    void survey(){
        cell=.25f;x0=-170;z0=-230;
        nx=int(340/cell);nz=int((cam.eye.z+16-z0)/cell);
        d.assign(size_t(nx)*nz,1.e4f);
        for(auto &f:faces){
            int m=f.mat&255;
            if(f.mat>255||(m!=CLIFF&&m!=STONE&&m!=SAND))continue;
            float lo=std::min({f.a.y,f.b.y,f.c.y}),hi=std::max({f.a.y,f.b.y,f.c.y});
            if(lo>level+.12f||hi<level-.5f)continue;
            int i0=int((std::min({f.a.x,f.b.x,f.c.x})-x0)/cell),i1=int((std::max({f.a.x,f.b.x,f.c.x})-x0)/cell);
            int j0=int((std::min({f.a.z,f.b.z,f.c.z})-z0)/cell),j1=int((std::max({f.a.z,f.b.z,f.c.z})-z0)/cell);
            for(int j=std::max(0,j0);j<=std::min(nz-1,j1);j++)
                for(int i=std::max(0,i0);i<=std::min(nx-1,i1);i++)d[size_t(j)*nx+i]=0;
        }
        // Two sweeps carry the distance outward from the stone.
        const float a=cell,b=cell*1.4142f;
        auto relax=[&](int i,int j,int di,int dj,float w){
            int x=i+di,y=j+dj;
            if(x<0||y<0||x>=nx||y>=nz)return;
            float &v=d[size_t(j)*nx+i];
            v=std::min(v,d[size_t(y)*nx+x]+w);
        };
        for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){relax(i,j,-1,0,a);relax(i,j,0,-1,a);relax(i,j,-1,-1,b);relax(i,j,1,-1,b);}
        for(int j=nz-1;j>=0;j--)for(int i=nx-1;i>=0;i--){relax(i,j,1,0,a);relax(i,j,0,1,a);relax(i,j,1,1,b);relax(i,j,-1,1,b);}
        for(auto &v:d)v=std::min(v,60.f);
    }
} shore;

// A sheet of foam opens in round holes of every size; as it thins, the
// holes run together and only threads between them are left. Returns how
// far the point is from the nearest hole, in units of that hole's radius.
static float holes(float x,float z,float salt,float skip=0){
    int ix=int(floorf(x)),iz=int(floorf(z));
    float m=9;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        uint32_t h=grid(ix+i,iz+j,int(salt));
        float cx=ix+i+value(h),cz=iz+j+value(h+0x9e3779b9u);
        float r=.3f+.55f*value(h+0x3c6ef372u);
        if(value(h+0x51ed270bu)<skip)continue;   // thick foam: fewer cells open at all
        m=std::min(m,hypotf(x-cx,z-cz)/r);
    }
    return m;
}

struct Info { float d=60,crest=0,trail=0,lift=0,band=0; };
// Height of the surface above the still level. `foot` is the size of the
// smallest thing that can be shown there; shorter waves fade out before
// they can break up into steps. `fine` adds the ripples that only shade.
static float height(float x,float z,float foot,bool fine,Info *info=nullptr){
    float d=shore.at(x,z);
    float h=0,crest=0,trail=0,total=.001f,band=0;
    float along0=z,across0=x;
    for(size_t i=0;i<trains.size();i++){
        const Train &t=trains[i];
        float along=x*t.dx+z*t.dz,across=z*t.dx-x*t.dz;
        if(!i){along0=along;across0=across;}
        float keep=sm(.6f,.2f,foot/t.len);
        if(keep<=0){if(!i)band=.4f;continue;}
        float salt=7.f*i+1;
        float wander=1.5f*signedN(V{across/(3.2f*t.len),salt,along/(5*t.len)})+.45f*signedN(V{across/t.len,salt+3,along/(2.2f*t.len)});
        float theta=TAU*along/t.len+t.warp*wander+t.bend*expf(-d/(.45f*t.len));
        // The front of each swell is steeper than its back.
        float c=.5f+.5f*cosf(theta+t.skew*(1-cosf(theta)));
        float set=.5f+.75f*noise(V{across/(2.4f*t.len),salt+5,along/(3.3f*t.len)})+.3f*noise(V{across/(.9f*t.len),salt+6,along/(1.7f*t.len)});
        float grow=1+t.shoal*expf(-d/(.35f*t.len));
        h+=t.amp*set*grow*keep*(2*powf(c,t.sharp)-.8f);
        total+=t.amp;
        float brk=0;
        if(t.white>0){
            // `white` is the share of the crest line that is breaking; the
            // broken water stands up as a roll on the crest.
            brk=sm(1.5f-1.1f*t.white,1.75f-1.1f*t.white,set*grow+.3f*signedN(V{across*.6f/t.len,salt+9,along*.25f/t.len}))*keep;
            h+=t.amp*.3f*brk*sm(.75f,.97f,c);
        }
        if(info&&!i){
            // Old foam rides on the back of each swell.
            float th=theta-TAU*floorf(theta/TAU);
            band=mix(.4f,expf(-(TAU-th)/2.4f)+.25f*sm(.5f,.0f,th),keep);
        }
        if(info&&t.white>0){
            float th=theta-TAU*floorf(theta/TAU);
            crest=std::max(crest,brk*std::max(sm(.88f,.98f,c),sm(.75f,.1f,th)*sm(.6f,.85f,c)));
            trail=std::max(trail,brk*expf(-(TAU-th)/1.25f)*.85f);
        }
    }
    auto keepLen=[&](float l){return sm(.6f,.2f,foot/l);};
    h+=chop*(.12f*signedN(V{across0*.3f,1,along0*.47f})*keepLen(2.2f)+.055f*signedN(V{across0*.72f,2,along0*1.15f})*keepLen(.9f));
    if(fine){
        h+=chop*(.03f*signedN(V{across0*1.7f,3,along0*2.7f})*keepLen(.4f)+.012f*signedN(V{across0*4.3f,4,along0*6.9f})*keepLen(.16f)
                 +.0045f*signedN(V{across0*11,5,along0*17})*keepLen(.06f));
    }
    if(d<16&&rings>0)h+=rings*.075f*sinf(d*2.4f+1.6f*signedN(V{x*.21f,9,z*.21f}))*expf(-d/4.2f)*sm(0,.5f,d)*keepLen(2.6f);
    if(hush){
        float k=hush(x,z);
        h=h*k-(1-k)*.22f;crest*=k;trail*=k;
    }
    if(info){info->d=d;info->crest=crest;info->trail=trail;info->lift=h/total;info->band=band;}
    return h;
}

// The scene as a flat sea would mirror it, gathered by the renderer.
static std::vector<V> mirrored;
static int horizonRow=0;
static V reflection(float x,float y,float sx,float sz,float blur,float dist){
    float k=cam.focal*.3f*(.12f+.88f*sat(dist/40));
    float dx=std::clamp(-sx*k*.5f,-.04f*W,.04f*W),dy=std::clamp(sz*k,-.1f*H,.1f*H);
    float spread=std::min(.06f*H,blur*k);
    V c{};
    const float off[5]={-1,-.45f,0,.45f,1},wt[5]={.12f,.24f,.28f,.24f,.12f};
    for(int i=0;i<5;i++){
        float fx=std::clamp(x+dx*(1+.25f*off[i]),0.f,W-1.001f);
        float fy=std::clamp(y+dy+spread*(off[i]+2.2f),horizonRow+1.f,H-1.001f);
        int ix=int(fx),iy=int(fy);float a=fx-ix,b=fy-iy;
        const V *r=&mirrored[size_t(iy)*W+ix];
        c+=mix(mix(r[0],r[1],a),mix(r[W],r[W+1],a),b)*wt[i];
    }
    return c;
}

static V shade(V p,V E,int px,int py,float dist){
    float along=dist*dist/(cam.focal*std::max(.6f,cam.eye.y-level)),across=dist/cam.focal;
    float foot=std::max(across,std::min(.5f*along,across*14));
    Info w;
    float h=height(p.x,p.z,foot,true,&w);
    float e=std::max(.035f,foot*.7f);
    float hx=(height(p.x+e,p.z,foot,true)-h)/e,hz=(height(p.x,p.z+e,foot,true)-h)/e;
    V n=norm(V{-hx,1,-hz});
    float d=w.d;
    float lit=visibleSun(V{p.x,level+.45f,p.z},Y,sun.y);
    // Foam. `cover` runs from a few loose threads to solid white.
    float drift=signedN(V{p.x*.11f,5,p.z*.11f}),patch=noise(V{p.x*.27f,8,p.z*.27f});
    float rows=.3f+.8f*w.band;
    float beaten=sm(1.1f,.15f,d+.6f*signedN(V{p.x*.5f,3,p.z*.5f}))*churn;
    float belt=powf(sm(reach,.0f,d+.3f*reach*drift),.75f)*(.3f+.62f*sm(.2f,.75f,patch))*(.55f+.45f*rows)*churn;
    float torn=sm(.2f,.75f,noise(V{p.x*.9f,4,p.z*.9f})+.4f*noise(V{p.x*2.6f,6,p.z*2.6f})-.15f);
    float cover=std::max({beaten,belt,w.crest*(.5f+.5f*torn),w.trail*(.45f+.55f*patch)});
    if(hush){
        // The last of each wave: a thin line of lace along the strand.
        float k=hush(p.x,p.z);
        cover=std::max(cover,sm(.16f,.03f,k)*(.45f+.5f*patch)+.5f*sm(.3f,.22f,k)*sm(.18f,.22f,k)*patch);
    }
    for(const Wash &s:washes){
        float q=sq((p.x-s.pos.x)/s.rx)+sq((p.z-s.pos.z)/s.rz);
        if(q<4)cover=std::max(cover,s.gain*expf(-q*1.2f)*(.6f+.4f*patch)*(.55f+.45f*rows));
    }
    const Train &t0=trains[0];
    float al=p.x*t0.dx+p.z*t0.dz,ac=p.z*t0.dx-p.x*t0.dz;
    if(streak>0){
        // Wind rows: long thin lines of old foam lying along the swell.
        float row=sm(.62f,.9f,noise(V{ac*.55f,2,al*.045f})+.3f*noise(V{ac*1.7f,4,al*.12f}));
        cover=std::max(cover,streak*.32f*row*sm(.3f,.6f,noise(V{p.x*.06f,6,p.z*.06f})));
    }
    // Even the thickest foam keeps its small holes.
    cover=std::min(sat(cover),.88f);
    // Beaten water stays pale and full of air long after the white has gone.
    float aired=sat(cover-.75f*std::max(w.crest,w.trail));
    float foam=0,body3=1;
    if(cover>.01f){
        // The holes are drawn out along the crests.
        V q=V{ac,0,al*1.8f}+V{signedN(V{p.x*.3f,1,p.z*.3f}),0,signedN(V{p.x*.3f,7,p.z*.3f})}*1.1f
                           +V{signedN(V{p.x*1.1f,2,p.z*1.1f}),0,signedN(V{p.x*1.1f,8,p.z*1.1f})}*.34f
                           +V{signedN(V{p.x*3.3f,3,p.z*3.3f}),0,signedN(V{p.x*3.3f,9,p.z*3.3f})}*.09f;
        float skip=.75f*sm(.55f,.9f,cover);
        float s1=.5f/lace,s2=1.35f/lace,s3=3.7f/lace;
        float open=1.42f*powf(1-cover,.8f);     // radius of the holes
        float resolved=sm(.5f,.15f,foot*s2),fineOk=sm(.5f,.15f,foot*s3);
        float m1=holes(q.x*s1,q.z*s1,11,skip),m2=holes(q.x*s2+3,q.z*s2+5,23,skip);
        float a=sm(open*.94f-.03f,open*1.06f+.03f,m1);
        float b=sm(open*.8f-.04f,open*.92f+.04f,m2);
        float c3=mix(1.f,sm(open*.55f-.05f,open*.7f+.05f,holes(q.x*s3+1,q.z*s3+9,37,skip)),fineOk);
        float sharpFoam=std::max(a*(.35f+.65f*b),.85f*b*sm(.15f,.5f,cover))*(.5f+.5f*c3);
        // Too far to tell the holes apart: the same share of white, drawn
        // out into the streaks a low eye sees.
        float share=sm(1.2f,.25f,open);
        float lines=noise(V{ac*.5f,3,al*.32f})+.5f*noise(V{ac*1.3f,6,al*.8f})*sm(.5f,.15f,foot*.8f);
        float farFoam=sat(share*(.35f+1.1f*sm(.35f,1.05f,lines)));
        foam=mix(farFoam,sharpFoam,resolved);
        // Thick in the middle of a raft, thin and grey at its torn edge.
        body3=mix(1.f,.72f+.28f*sat(.5f*(m1-open)+.6f*(m2-open*.8f)),resolved);
    }
    // The body of the water: dark offshore, clearer over the shallows, and
    // lit from inside where a crest stands up between the eye and the sun.
    float shallows=expf(-d/6)*.55f;
    V eh=norm(V{E.x,0,E.z}+V{0,0,1.e-4f}),sh=norm(V{sun.x,0,sun.z}+V{0,0,1.e-4f});
    float against=.5f-.5f*dot(eh,sh);
    float thin=sm(.3f,1.1f,w.lift)*(.35f+.65f*sat(dot(n,eh)*3))*(.3f+.7f*against)*(.35f+.65f*lit)*sm(.5f,.08f,foot);
    V body=mix(deep,shallow,sat(.1f+shallows+.25f*sat(w.lift)));
    body=mix(body,milk,sat(1.25f*aired)*.75f);
    // Faces turned to the sun scatter more of it back: this is what draws
    // the swell when the sea is seen from above.
    float tilt=std::clamp(1+sunSlope*(dot(n,sun)-sun.y)*sm(.6f,.1f,foot),.25f,2.2f);
    V light=dome*1.15f+key*(.22f*lit*sat(sun.y*3)*tilt);
    body=body*light+mix(deep,shallow,.6f)*key*(sunlit*lit*sat(sun.y*2.5f)*tilt)+glow*key*(.24f*thin);
    float facing=sat(dot(n,E));
    float fres=std::min(.02f+.98f*powf(1-facing,5),mix(1.f,seaSky,sm(.02f,.5f,foot)));
    // Far off the small waves cannot be told apart: they only widen the
    // streak that each mirrored thing leaves.
    float unresolved=rough*(1+2.2f*sm(.02f,.6f,foot));
    if(hush)unresolved*=.2f+.8f*hush(p.x,p.z);   // flat water by the strand mirrors cleanly
    V mir=reflection(px+.5f,py+.5f,hx,hz,unresolved,dist)*mirror;
    V c=mix(body,mir,sat(fres));
    // The sun on the water: a path of glints, wide when the sea is rough.
    V half=norm(E+sun);
    float nh=sat(dot(n,half)),t2=(1-nh*nh)/std::max(1.e-4f,nh*nh);
    float s2=sq(rough)+sq(.5f*unresolved);
    float D=expf(-t2/s2)/(PI*s2*sq(sq(nh))+1.e-5f);
    float spark=.6f+.8f*sm(.5f,.9f,noise(V{p.x*7,3,p.z*11}))*sm(.4f,.1f,foot*7);
    c+=key*(glitter*.012f*std::min(D,60.f)*spark*lit*(.3f+.7f*fres*4));
    if(foam>0){
        float bubbles=(.82f+.18f*noise(V{p.x*9,1,p.z*9})*sm(.4f,.1f,foot*9))*(.86f+.14f*noise(V{p.x*.9f,2,p.z*.9f}));
        float shadeIn=.72f+.28f*sat(.5f+2.2f*(hx*sun.x+hz*sun.z)*-1);
        V white=FOREGROUND*(dome*.95f+horizon*.34f+bounce*.2f+key*(.26f*lit*sat(sun.y*3+.15f)))*(bubbles*shadeIn*body3);
        c=mix(c,white,sat(foam));
    }
    return c;
}

// Build the surface as a grid laid out on the screen, so its triangles
// stay a few pixels wide from the nearest swell to the horizon.
static void mesh(){
    const int cols=1500,rows=640;
    float vh=.5f+cam.forward.y*cam.focal/(cam.up.y*H);   // the horizon, as a share of the height
    auto hit=[&](float u,float v,float &t){
        V r=cam.ray(u*W,v*H);
        t=r.y<-1.e-5f?(level-cam.eye.y)/r.y:1.e9f;
        return cam.eye+r*std::min(t,5.e4f);
    };
    float vfar=vh;
    {   // the row whose water lies 900 away
        float lo=vh,hi=1.5f;
        for(int i=0;i<40;i++){float m=.5f*(lo+hi),t;hit(.5f,m,t);if(t>900)lo=m;else hi=m;}
        vfar=hi;
    }
    float v1=std::max(1.3f,vfar+.05f);
    std::vector<V> last(cols+1),row(cols+1);
    for(int j=-1;j<=rows;j++){
        // Rows crowd towards the horizon, where each covers more water.
        float s=j<0?0:powf(float(j)/rows,1.35f);
        float v=j<0?vh+1.e-4f:mix(vfar,v1,s);
        for(int i=0;i<=cols;i++){
            float u=-.22f+1.44f*i/cols,t;
            V p=hit(u,v,t);
            if(j>=0){
                float dist=len(p-cam.eye);
                float foot=3*std::max(dist/cam.focal*(W/1500.f),std::min(4.f,.5f*dist*dist/(cam.focal*std::max(.6f,cam.eye.y-level))*(H/900.f)));
                p.y=level+height(p.x,p.z,foot,false)*sm(420,120,dist);
            }else p.y=level;
            row[i]=p;
        }
        if(j>=0)for(int i=0;i<cols;i++)quad(last[i],last[i+1],row[i+1],row[i],deep,SEA);
        last.swap(row);
    }
}

// Call once, when everything that stands in or by the sea is built.
static void fill(float lvl){
    on=true;level=lvl;look.tide=lvl;
    shore.survey();
    size_t n=faces.size();
    for(size_t i=0;i<n;i++){
        Face f=faces[i];
        if(f.mat>255||f.mat==FOAM||f.mat==SPRAY||f.mat==GRASS||f.mat==GLOW||f.mat==SEA||f.mat==POOL||f.mat==SAND)continue;
        float y=(f.a.y+f.b.y+f.c.y)/3;
        if(y<lvl-.1f||y>lvl+90)continue;
        f.a.y=2*lvl-f.a.y;f.b.y=2*lvl-f.b.y;f.c.y=2*lvl-f.c.y;
        f.mat|=MIRROR;
        faces.push_back(f);
    }
    mesh();
}

} // namespace sea
