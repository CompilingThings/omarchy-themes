// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Parallel sunlight, sampled over a disk whose projected radius grows
// with the separation of the receiver from its nearest occluders.
struct SunMap {
    int n;
    float scale;
    V u,v;
    std::vector<float> depth;
    V project(V p)const{return {n*.5f+dot(p,u),n*.5f+dot(p,v),-dot(p,sun)};}
    float sample(int x,int y)const{
        return unsigned(x)<unsigned(n)&&unsigned(y)<unsigned(n)?depth[y*n+x]:1e5f;
    }
    void create(){
        n=W<1800?2304:6144;
        scale=n/look.lightSpan;
        u=norm(cross(sun,Y))*scale;
        v=cross(sun,u);
        depth.assign(size_t(n)*n,1.e5f);
        for(auto &f:faces){
            if(f.mat==GLOW||f.mat==FOAM||f.mat==BED||(f.mat&MIRROR))continue;
            V a=project(f.a),b=project(f.b),c=project(f.c);
            int l=std::max(0,int(std::min({a.x,b.x,c.x}))),r=std::min(n-1,int(std::max({a.x,b.x,c.x})));
            int t=std::max(0,int(std::min({a.y,b.y,c.y}))),d=std::min(n-1,int(std::max({a.y,b.y,c.y})));
            b-=a;c-=a;
            float det=b.x*c.y-b.y*c.x;
            if(fabsf(det)<.00001f)continue;
            float inv=1/det;
            for(int j=t;j<=d;j++){
                float y=j+.5f-a.y;
                for(int i=l;i<=r;i++){
                    float x=i+.5f-a.x;
                    float s=(x*c.y-y*c.x)*inv,w=(y*b.x-x*b.y)*inv;
                    if(s>=0&&w>=0&&s+w<=1){
                        float &z=depth[j*n+i];
                        z=std::min(z,a.z+b.z*s+c.z*w);
                    }
                }
            }
        }
    }
} lightMap;
static V disk[64];
static float visibleSun(V p,V N,float incidence,float lift=1.25f) {
    float step=1/lightMap.scale;
    V q=lightMap.project(p+N*(lift*step));
    int x=int(q.x), y=int(q.y);
    if(x<1||y<1||x>=lightMap.n-1||y>=lightMap.n-1)return 1;
    float delta=0;
    for(int i=0;i<8;i++){
        V s=disk[i*4]*8;
        delta=std::max(delta,q.z-lightMap.sample(int(q.x+s.x),int(q.y+s.y)));
    }
    float radius=1.55f+std::min(16.f,delta*lightMap.scale*.019f);
    float slope=1/(.07f+fabsf(incidence));
    float dx=dot(N,lightMap.u)*step*step*slope;
    float dy=dot(N,lightMap.v)*step*step*slope;
    float lit=0;
    int m=W<1800?12:32;
    for(int i=0;i<m;i++){
        float sx=q.x+disk[i].x*radius,sy=q.y+disk[i].y*radius;
        float bias=(int(sx)+.5f-q.x)*dx+(int(sy)+.5f-q.y)*dy;
        float dz=lightMap.sample(int(sx),int(sy))-q.z-std::clamp(bias,-.055f,.055f);
        lit+=sat(.9f+dz*lightMap.scale*.69f);
    }
    return lit/m;
}
std::vector<float> frontDepth;
// Multi-scale solid-angle obscurance and contact darkening.
static float occlusion(V N,V ray,int ix,int iy,float z) {
    float proj=z/cam.focal;
    float total=0, radius=std::min(200.f,2.6f/proj);
    int m=W<1800?16:48;
    for(int k=0;k<m;k++){
        float r=1+radius*sq((k+.5f)/m);
        V d=disk[k]*r;
        int x=int(ix+.5f+d.x),y=int(iy+.5f+d.y);
        if(unsigned(x)>=unsigned(W)||unsigned(y)>=unsigned(H))continue;
        float dz=frontDepth[y*W+x]-z;
        if(fabsf(dz)>3.f)continue;
        V diff=(X*(x-ix)-cam.up*(y-iy))*((dz+z)/cam.focal)+ray*dz;
        float l2=dot(diff,diff);
        total+=std::max(0.f,dot(N,diff)/sqrtf(l2+sq(proj)*.8f)-.065f)/(1+.42f*l2);
    }
    return expf((-3.45f/m)*total);
}

// Intersection of two sets of joints with curved sediment beds. Compute
// a bevel normal and a damp recess on each side of a broken seam.
static bool fallFx=false;
// Where feet or water keep the stone clean: scales the moss, 0 to 1.
static float (*mossMask)(V)=nullptr;
// How far the damp reaches below and beside each lip.
static float fallReach=30,fallSpread=1;
static float schist(V p,V &normal,V &col,float occ,float relief,float footprint){
    V q=p+V{11,3,7};
    float drift=signedN(q*.45f), layer=signedN(q*1.35f);
    float grain=relief*.014f;
    float bed=q.y*.92f+q.x*.082f+q.z*.051f+drift*.24f+layer*.078f+grain;
    float fold=bed+.061f*signedN(q*3.2f);
    float strata=signedN({q.x*.69f,bed*5.4f,q.z*.69f});
    float ledge=fold-floorf(fold+.5f);
    float width=std::max(.0065f,footprint*.88f);
    float flake=sm(.14f,.51f,noise(q*1.18f));
    float split=sm(.027f+width,.001f,fabsf(ledge))*flake;
    float face=.24f*sm(.098f,.01f,fabsf(ledge))*copysignf(1.f,ledge)*flake;
    V axisA=norm(V{.73f,.17f,.68f}),axisB=norm(V{-.54f,.24f,.84f});
    V bevel=Y*face;
    float joint=0;
    for(V plane:{axisA,axisB}){
        float x=dot(q,plane)*.46f+.17f*drift+.024f*layer+.006f*relief;
        float boundary=x-floorf(x+.5f);
        float jagged=sm(.3f,.65f,noise(q*.69f+plane*4.1f));
        joint=std::max(joint,jagged*sm(.009f+width*.53f,0,fabsf(boundary)));
        bevel+=plane*(copysignf(.41f,boundary)*jagged*sm(.026f,.002f,fabsf(boundary)));
    }
    float moss=sm(.63f,.95f,.56f*noise(q*.92f)+.37f*noise(q*3.8f)+
                   .17f*noise(q*14)+.28f*sat(normal.y)+.36f*(1-occ)+.22f*split)*sat(look.moss);
    if(look.moss>1)moss=std::max(moss,sm(.5f,.85f,.6f*noise(q*.7f)+.3f*noise(q*2.9f)+.3f*sat(normal.y)+.3f*(1-occ))*(look.moss-1));
    if(mossMask)moss*=mossMask(p);
    float seam=std::max(joint,split)*look.joints;
    float lamina=signedN(V{q.x*2.8f,bed*24,q.z*2.8f});
    if(look.strata>0){
        // Sedimentary colour bands follow the same beds as the relief.
        float band=noise(V{q.x*.05f,bed*1.9f,q.z*.05f})+.35f*signedN(V{3,bed*6.3f,1});
        V tone=mix(look.bandA,look.bandB,sm(.25f,.8f,band));
        col=mix(col,tone*(.3f+.9f*dot(col,one)/(dot(tone,one)+.01f)),look.strata);
    }
    if(look.lamina>0){
        // Thin, crisp bedding lines that follow every fold of the surface.
        float f=bed*look.laminaFreq+.12f*signedN(q*V{.3f,1,.3f});
        float line=fabsf(f-floorf(f)-.5f);
        float thin=sm(.44f-.5f*width*look.laminaFreq,.5f,line)*(.5f+.5f*noise(q*.9f));
        float wide=sm(.2f,.8f,noise(V{q.x*.11f,bed*3.1f,q.z*.11f}));
        col*=1-look.lamina*(thin*.55f+.3f*wide);
    }
    V mossTint=dot(look.mossTint,one)>0?look.mossTint:mix(GREEN,CYAN,.24f);
    col=mix(col,mossTint*(.27f+.19f*relief),moss);
    col*=std::max(.1f,1+.28f*strata+.14f*lamina+.16f*drift-.72f*seam);
    float erosion=(.106f*strata+.077f*lamina+.049f*relief);
    V n=bevel+Y*erosion+V{.059f*relief,.028f*relief,.091f*lamina};
    normal=norm(normal+(n-normal*dot(n,normal))*sm(.073f,.006f,footprint));
    if(look.snow>0){
        float cover=sm(.5f,.8f,normal.y+.22f*drift+.1f*layer-.5f*seam)*look.snow;
        col=mix(col,FOREGROUND*(.86f+.05f*relief),sat(cover));
    }
    if(!fallFx)return 0;
    float wet=0;
    for(V c:lips){
        V d=p-c;
        if(d.y>1||d.y<-fallReach)continue;
        wet=std::max(wet,sm(5.4f*fallSpread,1.4f*fallSpread,fabsf(d.x)+.44f*fabsf(d.z)+.64f*layer*fallSpread)*sm(1.f,-.5f,d.y));
    }
    for(V t:strikes)wet=std::max(wet,sm(3.21f*fallSpread,.86f*fallSpread,len((p-t)*V{1,.62f,1})));
    wet=sm(.18f,.73f,wet+.19f*strata+.098f*relief)*look.wet;
    col*=1-.58f*wet;
    return wet;
}

static V skyColor(float u,float v);
static V illuminate(const Face &f,V N,V p,V E,float z,float occ) {
    V col=f.albedo;
    int mat=f.mat&255;
    if(mat==GLOW)return col;
    if(mat==FOAM) {
        // The lip this water left: the nearest one above it.
        V source=cataract;float best=1.e9f;
        for(V c:lips){
            if(c.y<p.y-.6f)continue;
            float d=sq(p.x-c.x)+sq(p.z-c.z)+.02f*sq(c.y-p.y);
            if(d<best){best=d;source=c;}
        }
        float h=fallFx?std::max(0.f,source.y-p.y):1.6f;
        float side=sun.x<0?1:-1;
        V uv=V{p.x-source.x-.077f*h+.07f*sqrtf(h),p.y*-.17f,p.z*.31f}*(1/waterGrain);
        float flow=signedN(uv*4.1f)+.45f*signedN(uv*11);
        float froth=sm(.19f,1.07f,flow+.32f*noise(uv*43));
        V water=mix(WDEEP,WLIGHT,sm(-.8f,.43f,flow))*(.31f+.58f*froth);
        V curl=uv*V{19,24,8};
        float vorticity=signedN(curl+V{flow*.96f,froth,0})+.42f*signedN(curl*2.73f);
        float bubbles=sm(.08f,.98f,vorticity+.45f*flow)*sm(.09f,2.46f,h*sq(look.fallAge));
        V scattered=mix(water,col,.62f+.12f*vorticity);
        scattered=mix(scattered,WLIGHT,.61f*bubbles);
        float light=(fallFx?sm(3.f,-3.7f,(p.x-source.x)*side):.5f)+flow*.19f;
        float air=sm(.13f,.57f,scattered.y);
        V lightTint=mix(WDEEP,WLIGHT,.67f)*(.61f+.51f*air)+WSUN*(.37f*light);
        V c=scattered*lightTint+WLIGHT*(.091f*sq(air)*(.63f+.55f*light));
        // Under trees the fall is bright only where a beam finds it.
        if(look.sunBed>0){
            float s=visibleSun(p,sun,1);
            c=c*mix(V{.66f,.76f,.8f},V{1.14f,1.1f,1.f},s);
        }
        return c*look.foamGain;
    }
    if(mat==POOL){
        // A shallow basin: the sky above, broken by slow rings and by the
        // shadows of whatever stands on the bank.
        float rip=signedN(p*V{1.1f,1,2.3f})+.5f*signedN(p*V{3.3f,1,6.1f})+.25f*signedN(p*V{9,1,15});
        V n=norm(Y+(X*signedN(p*V{2.1f,3,3.7f})+Z*signedN(p*V{1.7f,5,4.3f}))*(.035f*look.ripple));
        V d=-E;
        V r=d-n*(2*dot(d,n));
        V far=cam.project(cam.eye+V{r.x,r.y,r.z}*900);
        V skyC=skyColor(far.x/W,std::clamp(.36f+.3f*far.y/H,.02f,.98f))*look.skyMirror;
        float shade=visibleSun(p,Y,sun.y);
        skyC=mix(skyC,horizon*look.skyMirror,look.poolWarm);
        float fres=.5f+.5f*powf(1-sat(E.y),3);
        V c=mix(look.waterBody*(.5f+.5f*shade),skyC*(.62f+.38f*shade)*(1+.07f*rip*look.ripple),fres);
        float glint=sm(.75f,1.f,.5f+.4f*rip)*look.ripple;
        return c+key*(.012f*glint*shade)+col*(.2f*shade);
    }
    float nl=dot(N,sun),facing=sat(dot(N,E));
    bool leaf=mat==LEAF||mat==GRASS;
    float wet=0;
    if(mat==CLIFF||mat==STONE||mat==WOOD){
        V s=p*(mat==WOOD?V{19,5,19}:V{6,9,6});
        float relief=signedN(s)+.62f*signedN(s*2.43f)+.34f*signedN(s*5.6f);
        col*=1+(mat==CLIFF?.16f:.085f)*relief;
        if(mat==CLIFF){
            wet=schist(p,N,col,occ,relief,z/cam.focal);
            nl=dot(N,sun);facing=sat(dot(N,E));
        }
        if(mat==WOOD&&look.barkMoss>0){
            // Deep vertical furrows in old bark, drawn per pixel.
            V bn=N;
            float flatness=sm(.35f,.75f,fabsf(bn.y));
            V s1=mix(V{1.9f,.16f,1.9f},V{1.5f,1.5f,1.5f},flatness);
            auto bark=[&](V q){return signedN(q*s1)+.55f*signedN(q*s1*2.47f)+.3f*signedN(q*s1*5.8f);};
            float g=bark(p);
            float furrow=sm(-.05f,-.7f,g);
            float plates=sm(.8f,.95f,noise(p*V{2.3f,1.3f,2.3f}));
            col*=1+.32f*g-.62f*furrow-.3f*plates;
            V t=norm(cross(N,Y)+V{.001f,0,0});
            N=norm(N+t*(.75f*(bark(p+t*.07f)-bark(p-t*.07f)))+Y*(.12f*signedN(p*V{9,3.f,9})));
            nl=dot(N,sun);facing=sat(dot(N,E));
            float m=sm(.5f,.8f,.5f*noise(p*.55f)+.3f*noise(p*2.3f)+.22f*noise(p*9)+.5f*sat(bn.y)+.25f*(1-occ)-.25f*furrow)*look.barkMoss;
            V tint=dot(look.mossTint,one)>0?look.mossTint:mix(GREEN,CYAN,.24f);
            col=mix(col,tint*(.34f+.14f*relief+.1f*signedN(p*31)),sat(m));
        }
        if(mat==WOOD&&look.snow>0)col=mix(col,FOREGROUND*.85f,sm(.45f,.8f,N.y)*look.snow);
    }
    float velvet=0;
    if(mat==BARK||mat==ROOT||mat==MOSS||mat==FLOOR){
        // Old wood and the forest floor. The furrows are modelled; here
        // come the fibres between them, and the moss that settles on
        // every ledge, in every hollow and low on every trunk.
        V bn=N;
        float px=z/cam.focal;
        float f1=sm(.5f,.16f,px*23),f2=sm(.5f,.16f,px*9);
        float fine=(signedN(p*23)+.5f*signedN(p*57)*sm(.5f,.16f,px*57))*f1;
        float m=1;
        if(mat!=MOSS){
            float base=.5f*noise(p*.47f+one*9)+.3f*noise(p*1.9f)+.2f*noise(p*7.3f)*f2+.1f*signedN(p*17)*f1;
            float low=sm(look.mossFade,0,p.y-look.mossLine);
            if(mat==BARK)m=sm(.6f,.84f,1.15f*base+.42f*sat(bn.y)+.45f*(1-occ)+.26f*low-.26f);
            else if(mat==ROOT)m=sm(.48f,.8f,.75f*base+.7f*sat(bn.y)+.1f*low-.2f+look.rootMoss+.12f*signedN(p*5.3f)*f2);
            else m=sm(.3f,.72f,base+look.floorMoss-.5f);
            m*=sat(look.barkMoss);
        }
        float bare=1-m;
        if(mat==BARK){
            float fibre=(signedN(p*V{21,1.7f,21})+.5f*signedN(p*V{47,3.1f,47})*sm(.5f,.16f,px*47))*f1*bare;
            col*=1+.24f*fibre+.07f*fine;
            V t=norm(cross(N,Y)+V{.001f,0,0});
            N=norm(N+t*(.42f*fibre)+Y*(.08f*fine*bare));
        }else if(mat==ROOT){
            float knot=(signedN(p*7.3f)+.5f*signedN(p*17)*f1)*f2*bare;
            col*=1+.18f*knot+.08f*fine;
            N=norm(N+V{signedN(p*19+one*3),signedN(p*19+one*11),signedN(p*19+one*23)}*(.2f*f1*bare));
        }else if(mat==FLOOR){
            float litter=(signedN(p*9)+.6f*signedN(p*31)*f1)*f2;
            col*=1+.22f*litter*bare;
            N=norm(N+V{signedN(p*13+one*3),0,signedN(p*13+one*17)}*(.22f*f2));
        }
        if(m>0){
            // A dense pile: gentle tones at arm's length, grain close up.
            float tuft=.6f*noise(p*2.3f)+.4f*noise(p*9)*f2+.3f*fine;
            V deep=look.mossTint*.5f,bright=mix(look.mossTint,YELLOW,.22f)*1.05f;
            V mc=mat==MOSS?col*(.85f+.3f*sm(.2f,.9f,tuft)):mix(deep,bright,.3f+.42f*sm(.2f,.9f,tuft));
            mc*=.82f+.3f*sat(bn.y);
            col=mix(col,mc*(1+.1f*fine),m);
            V fuzz=V{signedN(p*15+one*5),signedN(p*15+one*13),signedN(p*15+one*29)}*f1
                  +V{signedN(p*41),signedN(p*41+one*7),signedN(p*41+one*19)}*(.5f*sm(.5f,.16f,px*41));
            N=norm(N+fuzz*(.6f*m));
            velvet=m;
        }
        nl=dot(N,sun);facing=sat(dot(N,E));
    }
    if(mat==SAND){
        float dune=signedN(p*V{.9f,.9f,2.7f})+.5f*signedN(p*V{3.1f,2,7});
        float grit=signedN(p*23)+.6f*signedN(p*61);
        col*=1+.1f*dune+.05f*grit;
        N=norm(N+V{.05f*grit,0,.09f*dune});
        nl=dot(N,sun);
    }
    if(mat==SNOW){
        float drift=signedN(p*.8f)+.5f*signedN(p*2.3f);
        float grit=signedN(p*17);
        N=norm(N+V{.11f*drift,0,.08f*signedN(p*1.4f+one*7)}+V{signedN(p*5.3f),0,signedN(p*4.7f+one*9)}*.045f+one*(.012f*grit));
        col*=1+.03f*drift;
        nl=dot(N,sun);facing=sat(dot(N,E));
    }
    if(mat==PEAK){
        // Snow lies where the slope can hold it; the edge is broken up at every scale the pixel can show.
        float px=z/cam.focal,f1=sm(.5f,.15f,px*1.7f),f2=sm(.5f,.15f,px*5.1f);
        float strata=signedN(V{p.x*.11f,p.y*.62f+.12f*p.x,p.z*.11f});
        float hold=N.y+.15f*signedN(p*.27f)+.11f*signedN(p*.83f)*f1+.08f*signedN(p*2.3f)*f1+.05f*signedN(p*6.1f)*f2+.07f*strata;
        float white=sm(.51f,.60f,hold);
        V stone=mix(look.peakRock,look.peakWarm,sm(.3f,.8f,.5f+.5f*strata))*(.75f+.35f*signedN(p*V{.7f,2.1f,.7f})*f1+.25f*signedN(p*V{2.2f,5.3f,2.2f})*f2);
        col=mix(stone,col*(1+.03f*signedN(p*.6f)),white);
        N=norm(N+V{signedN(p*.9f),.4f*signedN(p*.9f+one*3),signedN(p*.9f+one*7)}*(.2f*f1*(1-.65f*white))+V{signedN(p*3.1f),0,signedN(p*3.1f+one*5)}*(.2f*f2*(1-.8f*white)));
        nl=dot(N,sun);facing=sat(dot(N,E));
    }
    float crystal=0;
    if(mat==SNOW&&look.sparkle>0){
        // Single crystals flash where they happen to face the sun.
        float px=z/cam.focal,s=22;
        V c={floorf(p.x*s),floorf(p.y*s),floorf(p.z*s)};
        uint32_t h=grid(int(c.x),int(c.y),int(c.z));
        if(value(h+9)>.985f){
            V q=p*s-c-V{.3f+.4f*value(h),.3f+.4f*value(h+1),.3f+.4f*value(h+2)};
            crystal=look.sparkle*sm(.2f,.03f,len(q))*sm(.35f,.08f,px*s);
        }
    }
    float foam=0;
    if(mat==SEA){
        // Shore distance and wave height arrive per patch; the foam and
        // the small chop are drawn per pixel so no patch outline shows.
        float s=col.x,crest=col.y;
        float chop=noise(p*V{.9f,1,1.6f})+.5f*noise(p*V{2.7f,1,4.1f});
        float fine=noise(p*V{6.1f,1,8.3f})+.5f*noise(p*V{15,1,19});
        float lace=noise(p*V{.33f,1,.5f});
        foam=sm(1.02f,1.3f,chop*.6f+.2f*crest+.3f*lace+.2f*fine)*.85f;
        foam=std::max(foam,sm(.3f,.72f,s*1.25f+.42f*(chop-.75f)+.2f*(fine-.75f)));
        float rings=sm(.42f,.5f,fabsf(fmodf(s*3.1f+lace*1.2f+7,1.f)-.5f))*sm(.02f,.3f,s)*sm(.55f,.95f,fine);
        foam=std::max(foam,.7f*rings);
        col=mix(look.seaDeep,look.seaShallow,sat(.16f+.3f*crest+.6f*s))*(.55f+.55f*chop);
        col=mix(col,FOREGROUND*.92f,foam);
        N=norm(N+(X*signedN(p*V{3.3f,1,5.1f})+Z*signedN(p*V{2.9f,1,4.3f}+one*3))*(.1f*(1-foam)));
        nl=dot(N,sun);facing=sat(dot(N,E));
        mat=WATER;
    }
    float iceRim=0;
    if(mat==ICE){
        float streak=signedN(p*V{5,.45f,5})+.5f*signedN(p*V{13,1.1f,13});
        float crack=sm(.82f,.97f,noise(p*V{2.1f,2.6f,2.1f})+.2f*streak);
        // Air makes ice white; where it is dense and thick it turns blue.
        float dense=sat(look.iceBlue*(.35f+.9f*noise(p*V{.55f,.3f,.55f}+one*13)+1.1f*(1-occ))-.16f*streak);
        col=mix(col,look.iceDeep,dense);
        col*=1+.16f*streak-.22f*crack;
        N=norm(N+(X*signedN(p*V{9,1,9})+Z*signedN(p*V{8,1.3f,7}+one*4))*.16f);
        nl=dot(N,sun);facing=sat(dot(N,E));
        iceRim=sq(1-facing);
        if(look.snow>0)col=mix(col,FOREGROUND*.9f,sm(.5f,.8f,N.y)*look.snow);
    }
    if(leaf)occ=mix(occ,1.f,.25f);
    if(leaf&&look.snow>0){
        float s=sm(.12f,.5f,N.y+.25f*signedN(p*3.1f))*look.snow*look.leafSnow;
        col=mix(col,FOREGROUND*.88f,s);
        if(s>.5f)leaf=false;
    }
    if(mat==CLIFF||mat==SAND||mat==STONE||mat==WOOD||mat==BARK||mat==ROOT||mat==FLOOR||mat==MOSS){
        // A dark wet band wherever stone or soil stands in the water.
        for(const Pool &w:pools){
            if(p.y<w.c.y-.05f||p.y>w.c.y+.4f||fabsf(p.x-w.c.x)>w.rx*1.1f||fabsf(p.z-w.c.z)>w.rz*1.1f)continue;
            float band=sm(w.c.y+.2f+.12f*noise(p*V{3,1,3}),w.c.y+.015f,p.y);
            col*=1-.42f*band;
        }
    }
    float sky=sat(.45f+.49f*N.y);
    V fill=mix(bounce,dome,sky)*occ;
    if(look.ambientRange>0){
        V d=p-look.ambientPos;
        float a=expf(-dot(d,d)/sq(look.ambientRange));
        fill=mix(fill*look.ambientShade*look.ambientFloor,fill,a);
    }
    float trans=leaf?.39f*sat(-nl)+.093f:mat==ICE?.5f*sat(-nl)+.16f:mat==SNOW?.12f:mat==CAP?.3f*sat(-nl)+.06f:velvet*.07f;
    float lit=0;
    bool thin=leaf||mat==ICE||mat==SNOW||mat==CAP;
    if(nl>0||thin){
        // Smooth snow in low sun: start the look-up higher, or the edge of the light turns ragged.
        lit=visibleSun(p,nl>=0?N:-N,nl,mat==SNOW?4.5f:1.25f);
        if(mat==SNOW)lit*=sm(0,.12f,nl);
        if(leaf&&nl<0)lit=std::max(lit,look.leafGlow);
    }
    V halfV=norm(E+sun);
    float nh=sat(dot(N,halfV));
    float r=mat==METAL?.3f:(mat==WATER?.17f:mat==ICE?.24f:leaf?.58f:.77f);
    r=mix(r,.31f,wet);
    float a2=sq(sq(r));
    float spec=a2/(4*sq(1+(a2-1)*sq(nh))*(facing*(1-r*.5f)+r*.5f));
    float F=(mat==METAL?.26f:mat==ICE?.06f:.032f)+.48f*powf(1-sat(dot(E,halfV)),5);
    V result=col*fill+key*(col*(sat(nl)+trans)+one*(F*spec*sat(nl)))*lit*sqrtf(occ);
    if(mat==ICE)result+=mix(dome,FOREGROUND,.5f)*(iceRim*(iceLight?.05f:.22f)*occ);
    if(mat==ICE&&iceLight)result+=iceLight(p,N)*(.35f+.65f*occ);
    if(crystal>0)result+=key*(crystal*lit*sat(nl*3));
    // Moss is velvet: its pile catches light along every edge.
    if(velvet>0)result+=col*(dome+key*(.5f*lit))*(velvet*.45f*sq(1-facing)*occ);
    if(wet>0)result+=BLUE*(wet*(.009f+.095f*sq(1-facing))*(.13f+.87f*sky)*occ);
    for(auto &l:lights){
        V d=l.pos-p;float d2=dot(d,d),u=d2/sq(l.range);
        if(u>=1)continue;
        float cosA=dot(d,N)/sqrtf(d2+.00001f);
        result+=l.col*(col*(.21f+sat(cosA)))*(.15f*sq(1-u)/(u+.055f))*sqrtf(occ);
    }
    if(mat==WATER){
        float a=powf(1-facing,3);
        V reflected=mix(cloudShade,horizon,sm(-.2f,.65f,2*facing*N.y-E.y));
        result=mix(result,reflected*((.38f+.67f*lit)*look.waterReflect),(.18f+.6f*a)*(1-foam));
    }
    return result;
}
