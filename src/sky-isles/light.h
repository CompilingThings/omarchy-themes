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
        scale=n/63.f;
        u=norm(cross(sun,Y))*scale;
        v=cross(sun,u);
        depth.assign(size_t(n)*n,1.e5f);
        for(auto &f:faces){
            if(f.mat==GLOW||f.mat==FOAM)continue;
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
static float visibleSun(V p,V N,float incidence) {
    float step=1/lightMap.scale;
    V q=lightMap.project(p+N*(1.25f*step));
    int x=int(q.x), y=int(q.y);
    if(x<1||y<1||x>=lightMap.n-1||y>=lightMap.n-1)return 1;
    float delta=0;
    for(int i=0;i<8;i++){
        V s=disk[i*4]*8;
        delta=std::max(delta,q.z-lightMap.sample(int(q.x+s.x),int(q.y+s.y)));
    }
    float radius=1.55f+std::min(16.f,delta*lightMap.scale*.019f);
    if(scene==3)radius+=2.16f*sm(.55f,.04f,fabsf(incidence));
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
                   .17f*noise(q*14)+.28f*sat(normal.y)+.36f*(1-occ)+.22f*split);
    float seam=std::max(joint,split);
    float lamina=signedN(V{q.x*2.8f,bed*24,q.z*2.8f});
    col=mix(col,mix(GREEN,CYAN,.24f)*(.27f+.19f*relief),moss);
    col*=std::max(.1f,1+.28f*strata+.14f*lamina+.16f*drift-.72f*seam);
    float erosion=(.106f*strata+.077f*lamina+.049f*relief);
    V n=bevel+Y*erosion+V{.059f*relief,.028f*relief,.091f*lamina};
    normal=norm(normal+(n-normal*dot(n,normal))*sm(.073f,.006f,footprint));
    if(scene!=1)return 0;
    V d=p-cataract;
    float wet=sm(5.4f,1.4f,fabsf(d.x)+.44f*fabsf(d.z)+.64f*layer)*sm(1.f,-.5f,d.y);
    for(V t:impacts)wet=std::max(wet,sm(3.21f,.86f,len((p-t)*V{1,.62f,1})));
    wet=sm(.18f,.73f,wet+.19f*strata+.098f*relief);
    col*=1-.58f*wet;
    return wet;
}

static V illuminate(const Face &f,V N,V ray,float z,float occ) {
    V col=f.albedo;
    V p=cam.eye+ray*z,E=-norm(ray);
    if(f.mat==GLOW){
        if(scene==3){
            float x=dot(p,cross(N,Y));
            float ripple=.42f*signedN(p*2.6f)+.085f*signedN(p*12);
            float fold=cosf(31.f*x+ripple+1.32f*sinf(12.f*x));
            col*=.96f+.066f*fold+.081f*ripple+.09f*signedN(p*1.57f);
        }
        return col;
    }
    if(f.mat==FOAM) {
        float h=std::max(0.f,cataract.y-p.y);
        V uv={p.x-cataract.x-.077f*h+.07f*sqrtf(h),h*.17f,p.z*.31f};
        float flow=signedN(uv*4.1f)+.45f*signedN(uv*11);
        float froth=sm(.19f,1.07f,flow+.32f*noise(uv*43));
        V water=mix(BLUE,FOREGROUND,sm(-.8f,.43f,flow))*(.31f+.58f*froth);
        // The outer film thickens into pockets of bubbles as it is
        // stretched and torn away from the jet. Scale the eddies with
        // distance below the lip so the upper water stays translucent.
        V curl=uv*V{19,24,8};
        float vorticity=signedN(curl+V{flow*.96f,froth,0})+.42f*signedN(curl*2.73f);
        float bubbles=sm(.08f,.98f,vorticity+.45f*flow)*sm(.09f,2.46f,h);
        V scattered=mix(water,col,.62f+.12f*vorticity);
        scattered=mix(scattered,FOREGROUND,.61f*bubbles);
        float light=sm(3.f,-3.7f,p.x-cataract.x)+flow*.19f;
        float air=sm(.13f,.57f,scattered.y);
        V lightTint=mix(BLUE,FOREGROUND,.67f)*(.61f+.51f*air)+YELLOW*(.37f*light);
        return scattered*lightTint+FOREGROUND*(.091f*sq(air)*(.63f+.55f*light));
    }
    if(f.mat==MASONRY){
        V radius=p-beacon;
        radius.y=0;
        N=norm(norm(radius)+Y*(.039f+.0058f*(beacon.y-p.y)));
    }
    float nl=dot(N,sun),facing=sat(dot(N,E));
    bool leaf=f.mat==LEAF||f.mat==GRASS;
    float wet=0;
    if(f.mat==CLIFF||f.mat==STONE||f.mat==WOOD||f.mat==MASONRY){
        // Weathered strata and pores. Domain tied to object coordinates.
        V s=p*(f.mat==WOOD?V{19,5,19}:V{6,9,6});
        float relief=signedN(s)+.62f*signedN(s*2.43f)+.34f*signedN(s*5.6f);
        col*=1+(f.mat==CLIFF?.16f:.085f)*relief;
        if(scene==3&&f.mat==WOOD){
            float course=dot(p,cross(N,Y));
            V grain={course*2.89f,p.y*44.f+.87f*relief,dot(p,N)*9.f};
            col*=1+.128f*signedN(grain)+.069f*signedN(grain*1.81f);
        }
        if(f.mat==CLIFF){
            wet=schist(p,N,col,occ,relief,z/cam.focal);
            nl=dot(N,sun);facing=sat(dot(N,E));
        }
    }
    if(leaf)occ=mix(occ,1.f,.25f);
    float sky=sat(.45f+.49f*N.y);
    V fill=mix(bounce,dome,sky)*occ;
    float trans=leaf?.39f*sat(-nl)+.093f:0;
    float lit=0;
    if(nl>0||leaf){
        lit=visibleSun(p,nl>=0?N:-N,nl);
    }
    V halfV=norm(E+sun);
    float nh=sat(dot(N,halfV));
    float r=f.mat==METAL?.3f:(f.mat==WATER?.17f:leaf?.58f:.77f);
    r=mix(r,.31f,wet);
    float a2=sq(sq(r));
    float spec=a2/(4*sq(1+(a2-1)*sq(nh))*(facing*(1-r*.5f)+r*.5f));
    float F=(f.mat==METAL?.26f:.032f)+.48f*powf(1-sat(dot(E,halfV)),5);
    if(scene==3&&f.mat==WOOD)F*=.48f;
    V result=col*fill+key*(col*(sat(nl)+trans)+one*(F*spec*sat(nl)))*lit*sqrtf(occ);
    if(wet>0)result+=BLUE*(wet*(.009f+.095f*sq(1-facing))*(.13f+.87f*sky)*occ);
    if(scene==4){
        float shade=sm(.18f,.58f,noise(p*.092f+Y*5.7f)+.14f*signedN(p*.23f));
        result*=.45f+.55f*shade;
    }
    if(scene==2&&z<94)result*=.28f+.72f*sm(69,94,z);
    if(scene==5&&z<25)result*=.141f+.117f*sm(.14f,.75f,noise(p*.69f));
    for(auto &l:lights){
        V d=l.pos-p;float d2=dot(d,d),u=d2/sq(l.range);
        if(u>=1)continue;
        float cosA=dot(d,N)/sqrtf(d2+.00001f);
        result+=l.col*(col*(.21f+sat(cosA)))*(.15f*sq(1-u)/(u+.055f))*sqrtf(occ);
    }
    if(f.mat==WATER){
        float a=powf(1-facing,3);
        V reflected=mix(cloudShade,horizon,sm(-.2f,.65f,2*facing*N.y-E.y));
        result=mix(result,reflected*(.38f+.67f*lit),.18f+.6f*a);
    }
    return result;
}
