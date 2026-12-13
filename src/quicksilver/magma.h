// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A suspended, tearing melt. Coordinates are measured in picture heights.
#pragma once
namespace magma {

struct Bead {
    V center;
    float radius;
    V axis{};
    float pull=0,bend=0,bound=0;
};
static Bead drops[] = {
    {{-.649f,.278f,-.07f},.032f}, {{-.608f,.231f,-.055f},.0071f},
    {{-.704f,.329f,-.33f},.011f}, {{-.661f,.227f,-.15f},.0031f},
    {{-.443f,.315f, .07f},.014f}, {{-.395f,.375f,-.41f},.004f},
    {{-.605f,.147f, .05f},.011f}, {{-.625f,.145f,.05f},.003f},
    {{-.577f,-.116f,.188f},.046f}, {{-.499f,-.078f,.17f},.006f},
    {{-.595f,-.201f,.46f},.005f}, {{-.330f,-.336f,.66f},.013f},
    {{-.371f,-.281f,.42f},.004f}, {{-.193f,-.302f,.22f},.005f},
    {{ .010f,-.328f,-.11f},.019f}, {{ .044f,-.366f,-.2f},.004f},
    {{ .088f,-.358f,-.12f},.003f}, {{.204f,-.261f,.07f},.005f},
    {{ .276f,-.263f,.09f},.016f}, {{.316f,-.297f,.10f},.007f},
    {{ .549f,-.048f,.182f},.055f}, {{.649f,-.014f,.045f},.008f},
    {{ .694f,.032f,-.04f},.004f}, {{.428f,-.013f,.149f},.006f},
    {{ .202f,-.047f,.15f},.012f}, {{.228f,-.032f,.14f},.004f},
    {{ .164f,.122f,-.21f},.029f}, {{.115f,.057f,-.16f},.007f},
    {{ .238f,.167f,-.32f},.014f}, {{.267f,.196f,-.5f},.004f},
    {{.010f,.246f,-.12f},.006f}, {{-.048f,.245f,.06f},.011f},
};
static std::vector<V> lenses[3];
static std::vector<std::vector<const Bead*>> rows;
void setup(){
    for(int level=0;level<3;level++){
        int rays=samples*(1<<(2*level));
        for(int i=0;i<rays;i++){
            float angle=i*2.39996323f;
            lenses[level].push_back(V(cosf(angle),sinf(angle),0)*(.0021f*sqrtf((i+.5f)/rays)));
        }
    }
    rows.resize(height+1);
    for(auto &b:drops) {
        b.axis=norm(b.center-V(-.184f,-.173f,.041f));
        if(b.center.x<-.45f) b.axis=-b.axis;
        if(b.center.x<-.45f && b.center.y<0)b.axis=norm(V(.56f,.69f,.31f));
        if(b.center.x>.48f) b.axis=norm(V(.82f,.422f,.25f));
        b.pull=.291f+.118f*sinf(b.radius*724);
        b.bend=.075f*sinf(b.radius*576);
        // Bound the elongated axis using the minimum axial compression
        // and maximum radial oscillation, allowing for the lateral bend.
        b.bound=1.027f*(.94f+.047f)/(1-b.pull);
        for(int y=0;y<=height;++y)
            if(fabsf(.5f-y*pixel-b.center.y)<b.radius*b.bound+.0021f+pixel)
                rows[y].push_back(&b);
    }
}

inline float weld(float a,float b,float k){
    return min(a,b) - .25f/k*sq(max(0.f,k-fabsf(b-a)));
}
// Distance to the skin swept by a droplet changing radius along a ligament.
inline float ligament(V p,V a,V b,float ra,float rb){
    V n=b-a;
    float h2=len2(n), r=rb-ra;
    V u=p-a;
    float v=dot(u,n)/h2;
    // Minimize distance to the centreline minus the interpolated radius.
    float t=sat(v+r*sqrtf(len2(u-v*n)/(h2*(h2-r*r))));
    return len(u-t*n) - (ra+t*r);
}

inline float metal(V p){
    float d=len(p-V(-.225f,.018f,-.016f))-.245f;
    d=weld(d,len(p-V(-.095f,-.057f,.008f))-.165f,.171f);
    d=weld(d,len(p-V(-.265f,-.125f,.006f))-.122f,.118f);
    {
        float l=ligament(p,{-.309f,.051f,-.012f},{-.454f,.219f,-.028f},.117f,.020f);
        l=weld(l,ligament(p,{-.413f,.183f,-.025f},{-.511f,.242f,-.041f},.022f,.004f),.028f);
        l=weld(l,len(p-V(-.541f,.248f,-.043f))-.042f,.040f);
        d=weld(d,l,.079f);
    }
    {
        float l=ligament(p,{-.092f,-.041f,.053f},{.111f,-.132f,.057f},.120f,.029f);
        l=weld(l,ligament(p,{.081f,-.124f,.057f},{.277f,-.148f,.064f},.031f,.002f),.027f);
        l=weld(l,len(p-V(.327f,-.123f,.069f))-.093f,.079f);
        d=weld(d,l,.128f);
    }
    return d;
}

inline float surface(V p){
    float d=metal(p);
    if(d>.028f) return d-.009f;
    // Transverse capillary modes under extension.
    float u=dot(p,{.873f,-.459f,.164f});
    float v=dot(p,{.457f,.887f,.076f});
    d+=.0041f*sinf(31*u+1.4f*sinf(37*v+10*p.z))*sinf(24*v+30*p.z);
    d+=.0026f*sinf(48*v+15*u+16*p.z)*cosf(38*p.z-24*u);
    return d;
}

inline V gradient(V p){
    constexpr float e=.000069f;
    constexpr V u(e,0,0), v(0,e,0), w(0,0,e);
    return norm(V(surface(p+u)-surface(p-u), surface(p+v)-surface(p-v), surface(p+w)-surface(p-w)));
}

inline float march(V p,V d,float limit,float eps){
    float t=0;
    for(int i=0;i<154 && t<limit;++i) {
        float a=surface(p+d*t);
        if(a<eps) return t;
        t+=a*.86f;
    }
    return 2.f;
}

// Subdivide a contracting skin in its material coordinates. Each border
// is a bisector between independent nucleation sites. Return its slope
// as well as the distance so even hairline fractures catch the lights.
struct Border { float gap; V normal; float tone; };
inline Border border(V p,unsigned seed){
    int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));
    V f=p-V(x,y,z);
    unsigned h=x*0x8DA6B343u+y*0xD8163841u+z*0xCB1AB31Fu+seed;
    float a=8;
    unsigned cell=0;
    V da;
    V sites[27];
    int count=0;
    for(int k=-1;k<=1;++k) for(int j=-1;j<=1;++j) for(int i=-1;i<=1;++i){
        unsigned s=h+i*0x8DA6B343u+j*0xD8163841u+k*0xCB1AB31Fu;
        s^=s>>16; s*=0x7feb352du; s^=s>>15; s*=0x846ca68bu; s^=s>>16;
        V w=f-V(i,j,k)-.121f-(.758f/255)*V(s&255,(s>>8)&255,(s>>16)&255);
        sites[count++]=w;
        float d=len2(w);
        if(d<a){ da=w; a=d; cell=s; }
    }
    // The second closest site can jump at a triple junction. Instead,
    // take the shortest distance to any bounding plane of this plate.
    float g=.44f;
    V normal;
    for(V w:sites){
        float d=len2(w)-a;
        V u=w-da;
        if(len2(u)==0 || d*d>4*g*g*len2(u))continue;
        float m=1/len(u);
        g=.5f*m*d;
        normal=u*m;
    }
    return {g,normal,(cell>>24)*(2.f/255)-1};
}

// Apply shear along the direction of extension, carrying its Jacobian
// to map the edges of the oxide back to world space for shading.
struct Flow {
    V q,X,Y,Z;
    inline void distort(V k,V a,float o){
        float u=dot(q,k)+o;
        q+=a*sinf(u);
        V g=cosf(u)*(X*k.x+Y*k.y+Z*k.z);
        X+=a.x*g; Y+=a.y*g; Z+=a.z*g;
    }
    inline V world(V n) const { return X*n.x+Y*n.y+Z*n.z; }
};

// Smooth variation in local cooling rate, with the gradient used to
// bevel freshly exposed metal. One lattice is sampled per feature scale.
struct Rate { float value; V slope; };
inline float defect(unsigned h){
    h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;
    return (h>>8)*0x1p-23f-1;
}
inline Rate cooling(V p){
    constexpr unsigned A=0x95e1779bu,B=0x673a6795u,C=0x369bd115u;
    V i(floorf(p.x),floorf(p.y),floorf(p.z));
    unsigned k=int(i.x)*A+int(i.y)*B+int(i.z)*C;
    V x=p-i,s=x*x*(3-2*x);
    float a=defect(k),b=defect(k+A),c=defect(k+B),d=defect(k+A+B);
    float e=defect(k+C),f=defect(k+C+A),g=defect(k+C+B),h=defect(k+C+A+B);
    float ab=mix(a,b,s.x),cd=mix(c,d,s.x),ef=mix(e,f,s.x),gh=mix(g,h,s.x);
    float abcd=mix(ab,cd,s.y),efgh=mix(ef,gh,s.y);
    V grad(mix(mix(b-a,d-c,s.y),mix(f-e,h-g,s.y),s.z),
           mix(cd-ab,gh-ef,s.z),efgh-abcd);
    return {mix(abcd,efgh,s.z),6*x*(1-x)*grad};
}

struct Skin { V normal,emission; float rough,metallic,solid,tone,depth,wall; };
inline V radiant(float t) {
    float t2=t*t;
    V c=mix(BRIGHT_YELLOW,ACCENT,.035f+.169f*sm(.67f,1.14f,t));
    c=mix(c,GREEN,sm(1.06f,1.35f,t)*.72f);
    c+=FOREGROUND*(.25f*sm(1.12f,1.39f,t));
    return 5.65f*t2*t2*t2*c;
}

inline Skin state(V p,V n,float radius) {
    if(radius>0){
        // Newly detached metal is hottest where it has just torn away.
        float u=dot(p,{14.1f,71.3f,35.3f})+1.16f*sinf(63*p.y-21*p.x+n.z*4);
        float t=.743f+.164f*n.z-.347f*n.y+.068f*sinf(radius*577)+.10f*sinf(p.x*22+n.y*4+n.z);
        t+=.066f*sinf(u)+.039f*sinf(2.2f*u+n.y*4.7f);
        t+=sm(.446f,.531f,p.x)*(.102f*n.x-.034f);
        if(t>1.151f)t=1.151f+.096f*(1-expf(-(t-1.151f)/.096f));
        n=norm(n+.047f*V(cosf(27*p.y-u),sinf(u),.0f));
        return {n,radiant(t),.038f,.452f,0,0,0,0};
    }
    V x(.887f,-.456f,.069f),y(.453f,.857f,-.244f),z(.06f,.12f,.8f);
    Flow f{{dot(p,x),dot(p,y),dot(p,z)},x,y,z};
    f.distort({12,21,-6},{.009f,.012f,-.006f},1.1f);
    f.distort({3,16,21},{-.012f,.010f,.009f},3.7f);
    f.distort({24,-19,26},{.006f,-.004f,.003f},.7f);
    f.distort({61,49,-27},{-.003f,.002f,.003f},5.8f);
    V q=f.q;
    float flow=sm(.168f,.346f,fabsf(p.x+.196f));
    float heat=.24f+.121f*sinf(dot(q,{11,-21,5})-1.1f)+.11f*sinf(dot(q,{-13,-25,27})-2.4f)
                +.069f*sinf(dot(q,{28,57,39})+.8f)-.12f*n.y;
    float tear=expf(-sq((q.y+.099f-.245f*q.x+.024f*sinf(q.x*24+1.2f))/.055f));
    heat+=.30f*flow+.49f*tear;
    heat+=.35f*expf(-sq((p.x+.473f)/.071f)-sq((p.y-.221f)/.060f));
    heat+=.18f*sm(.006f,.214f,p.x);
    f.distort({-106,87,40},{.0014f,.00061f,-.00096f},3.2f);
    f.distort({193,104,-138},{-.00056f,.00086f,-.00034f},6.1f);
    V aspect(.84f-flow*.45f,1.04f,1.13f);
    // Local inclusions notch each edge. Carry the gradients of these
    // irregularities into the bevels of the fractured plates.
    for(float scale:{94.f,289.f,733.f}){
        V at=f.q*scale;
        Rate i=cooling(at),j=cooling(at+V(1.23f,5.81f,3.19f));
        f.q+=V(i.value,j.value,-.61f*i.value+.4f*j.value)*(.292f/scale);
        V a=f.world(i.slope)*.292f,b=f.world(j.slope)*.292f;
        f.X+=a; f.Y+=b; f.Z+=-.61f*a+.4f*b;
    }
    V v=f.q*aspect;
    Border plate=border(v*11.9f,1228);
    Border chip=border(v*36.7f,7349);
    Border shard=border(v*121.47f,9724);
    Rate pool=cooling(v*28.1f),scale=cooling(v*124.3f),grain=cooling(v*451.7f);
    heat+=.14f*pool.value+.071f*scale.value+.036f*grain.value;
    // Contraction opens up the joints before the interior breaks through.
    float stress=sm(-.05f,.92f,heat);
    float w=(.012f+.043f*stress+.093f*sq(tear))*(1+.49f*scale.value+.28f*grain.value);
    float a=plate.gap-w+.009f*chip.tone+.006f*shard.tone;
    float b=chip.gap-(.009f+.064f*stress)*sm(-.46f,.21f,pool.value+.51f*scale.value+.31f*grain.value);
    float c=shard.gap-.062f*stress;
    float molten=sm(.62f,.77f,heat+.10f*plate.tone+.041f*chip.tone);
    float primary=1-sm(-.005f,.005f,a);
    float secondary=(1-sm(-.012f,.012f,b))*sm(.26f,.61f,heat+.16f*pool.value);
    float tertiary=(1-sm(-.027f,.027f,c))*sm(.47f,.68f,heat+.22f*scale.value);
    float solid=(1-primary)*(1-secondary)*(1-tertiary)*(1-molten);
    float edge=1-sm(-.01f,.056f,a);
    float vein=1-sm(-.01f,.096f,b);
    float line=1-sm(-.01f,.122f,c);
    float t=.815f+.214f*stress+.053f*tear+.127f*pool.value+.073f*scale.value+.017f*grain.value;
    t+=.153f*sm(0.f,-.019f,a)*(1-molten);
    t-=.093f*max(secondary,tertiary)*(1-primary)*(1-.55f*molten);
    float current=cooling(V(23*v.x,133*(f.q.y-.25f*f.q.x),44*f.q.z)).value;
    t+=max(molten,.57f*primary)*(.068f*current+.071f*sm(.145f,.02f,fabsf(current))-.031f);
    if(t>1.092f)t=1.092f+.113f*(1-expf(-(t-1.092f)/.113f));
    float wall=(1-molten)*(1-primary)*sm(.054f,.0f,a);
    float charred=.532f*edge+.114f*vein+.051f*line;
    float glow=sm(.41f,.89f,heat);
    V emission=mix(radiant(t),radiant(.064f+.388f*glow+charred*(.81f+.37f*stress)),solid);
    float branch=sm(.284f,.042f,a)*sm(-.105f,.397f,heat+.32f*scale.value+.26f*grain.value);
    float fissure=sm(.027f,.002f,chip.gap);
    emission+=radiant(.754f+.235f*branch)*(branch*fissure*solid);
    // Steep walls facing the liquid, then a broken series of smaller
    // faults, facets and fine hammering in the cooling metal.
    V slope=plate.normal*(edge*1.65f)+chip.normal*(vein*.56f)+shard.normal*(line*.25f);
    slope+=.10f*pool.slope+.143f*scale.slope+.078f*grain.slope;
    Rate pore=cooling(p*591.3f);
    float hollow=sm(-.32f,-.79f,pore.value+.19f*grain.value);
    slope=(f.world(slope*aspect)+(.039f+.237f*hollow)*pore.slope)*solid;
    slope+=.025f*pool.slope;
    V micro=norm(n-slope+n*dot(n,slope));
    float tone=.48f*plate.tone+.19f*chip.tone+.08f*shard.tone+.16f*pool.value+.11f*grain.value;
    tone=clamp(tone-.58f*hollow-.37f*sm(.088f,.04f,a),-1.f,1.f);
    float depth=.0039f*mix(sm(.064f,-.001f,a),1.f,molten);
    return {micro,emission,.031f+(.20f+.064f*tone+.09f*hollow)*solid,
            mix(.069f+.248f*molten,.077f,solid),solid,tone,depth,wall};
}

// Strip banks, flags and a warm grazing bounce in the dark studio.
inline float strip(V d,V c,V x,float sx,float sy,float r) {
    float u=dot(d,c);
    if(u<=0)return 0;
    float a=fabsf(dot(d,x)/u), b=fabsf(dot(d,cross(x,c))/u);
    return (1-sm(sx-r,sx+r,a))*(1-sm(sy-r,sy+r,b))*min(1.f,sy/r)*min(1.f,sx/r);
}
inline V studio(V p,V d,float rough){
    float a=.013f+rough*2.2f;
    V c=FOREGROUND*(.006f+.22f*sq(max(0.f,d.y)));
    V x=norm(V(1,.37f,.06f));
    V k=norm(cross(V(.18f,0,1),x)-p*.42f);
    c+=BRIGHT_CYAN*strip(d,k,x,1.38f,.122f,a+.029f)*5.64f;
    V panel=norm(V(-.48f,.77f,.41f)-p*.09f);
    V frame=norm(cross(panel,V(.20f,1,.17f)));
    float sweep=strip(d,panel,frame,.64f,.43f,a+.24f)*sq(sat(dot(panel,d)));
    c+=mix(FOREGROUND,ACCENT,.31f)*(.86f*sweep);
    V e=norm(V(-.97f,.24f,-.37f)-p*.72f);
    c+=FOREGROUND*strip(d,e,norm(cross(e,V(0,0,1))),1.48f,.107f,a)*3.84f;
    V left=norm(V(-.47f,.11f,-.88f)-p*.31f);
    c+=mix(ACCENT,FOREGROUND,.20f)*strip(d,left,norm(cross(left,V(0,0,1))),.98f,.041f,a)*1.84f;
    V h=norm(V(.63f,.3f,.79f)-p*.83f);
    c+=FOREGROUND*strip(d,h,norm(cross(h,V(0,1,0))),.21f,.16f,.12f+a)*.19f;
    c+=ACCENT*strip(d,norm(V(.67f,-.32f,-.70f)),norm(V(.43f,.9f,0)),1.92f,.198f,a+.095f)*4.35f;
    V rim=norm(V(.48f,.41f,-.92f)-p*.42f);
    c+=FOREGROUND*strip(d,rim,norm(cross(V(0,1,0),rim)),1.18f,.112f,a)*4.4f;
    c+=ACCENT*strip(d,norm(V(-.41f,-.82f,.43f)),norm(V(.88f,-.44f,0)),1.18f,.052f,a)*2.1f;
    V low=norm(V(-.24f,-.88f,-.52f)-p*.52f);
    V lx=norm(cross(low,V(-.24f,.29f,-1)));
    c+=mix(FOREGROUND,ACCENT,.14f)*strip(d,low,lx,1.72f,.21f,a+.21f)*.74f;
    c+=FOREGROUND*strip(d,low,lx,.77f,.018f,a)*.84f;
    return c;
}

inline V light(V p,V n,V eye,float radius) {
    Skin m=state(p,n,radius);
    // Follow the camera ray through each split until it meets the far
    // wall or the receding melt. Approximate the curved shell locally
    // by its tangent plane, limiting the footprint at the silhouette.
    if(!radius && m.depth>.000025f) {
        float mu=sqrtf(sq(dot(n,eye))+.17f);
        float t=0;
        for(int i=0;i<13;i++){
            float gap=m.depth-t*mu;
            if(gap<.000025f)break;
            float prev=t;
            t+=min(.00103f,gap/mu);
            m=state(p+t*eye,n,0);
            float overlap=t*mu-m.depth;
            if(overlap>.000025f){
                t=mix(prev,t,gap/(gap+overlap));
                m=state(p+t*eye,n,0);
                break;
            }
        }
    }
    // At grazing angles an increasingly wide projected footprint
    // averages the fine oxide slopes. Transfer these into roughness.
    float aperture=sm(.018f,.29f,-dot(n,eye));
    m.normal=norm(mix(n,m.normal,aperture));
    m.rough+=.084f*(1-aperture);
    if(radius>0)m.rough+=.011f+.045f*sm(.022f,.004f,radius);
    float f=max(0.f,-dot(m.normal,eye));
    float grazing=sq(sq(1-f))*(1-f);
    float F=mix(m.metallic,.95f,grazing);
    V d=refl(eye,m.normal);
    V reflected=studio(p,d,m.rough)*(radius>0?.84f:1.f);
    reflected*=mix(V(1),ACCENT,(radius>0?.388f:.655f)*(1-m.solid));
    V start=p+n*.00045f;
    float t=march(start,d,.75f,.00012f);
    if(t<.75f) {
        V h=start+d*t;
        V heat;
        float coverage=sm(.75f,.57f,t);
        if(radius>0){
            // The angular footprint of a convex bead covers many of the
            // oxide plates. Integrate the broad exposed band in its place.
            // A grazing ray covers less of the parent silhouette.
            coverage*=sm(.0f,.41f,-dot(gradient(h),d));
            float band=expf(-sq((h.y+.065f+.29f*h.x)/.107f));
            float molten=sm(-.21f,.30f,h.x);
            heat=mix(ACCENT,BRIGHT_YELLOW,.61f)*(.16f+1.38f*band+1.01f*molten);
        }else heat=state(h,gradient(h),0).emission;
        reflected=mix(reflected,(.012f*ACCENT+heat)*(.8f/(1+4*t)),coverage);
    }
    float wrap=sm(-.5f,.75f,n.y);
    float access=1;
    if(radius==0){
        // Sample the macro form for visibility, never the conservative
        // step length used by the ray marcher.
        access=.26f+.42f*sat((metal(p+n*.077f)-.009f)/.077f)
                    +.32f*sat((metal(p+n*.177f)-.009f)/.177f);
    }
    if(!radius) reflected*=.18f+.82f*max(m.solid,sm(.0f,.265f,p.x));
    V c=m.emission*(1-F*.68f)+reflected*F*access*(1-.86f*m.wall);
    c+=radiant(.694f+.16f*sm(-.78f,.3f,m.normal.y))*m.wall;
    V key=norm(V(-.47f,.84f,.31f));
    float diffuse=.18f+1.24f*sq(sat(dot(m.normal,key)))+.147f*wrap;
    c+=FOREGROUND*(.025f+.019f*m.tone)*diffuse*m.solid*access;
    float bounce=sq(sat(dot(m.normal,norm(V(.55f,-.72f,.06f)))));
    c+=mix(BRIGHT_YELLOW,ACCENT,.47f)*.083f*bounce*m.solid*access;
    c+=ACCENT*((.0012f+.017f*(1-wrap))*(1-F));
    if(radius>0) {
        V h=V(-.194f,-.065f,.02f)-p;
        c+=mix(BRIGHT_YELLOW,ACCENT,.21f)*(.088f*sq(max(0.f,dot(n,norm(h))))/(.015f+len2(h)));
    }
    return c;
}

// Recoiling drops have asymmetric, oscillating profiles in flight.
inline float beadField(V p,const Bead &b) {
    float u=dot(p,b.axis);
    V w=p-b.axis*u;
    float pull=sm(.5f,-1.37f,u);
    V offset=V(-b.axis.y,b.axis.x,0)*(b.bend*sq(u));
    float d=len((w+offset)*(1.023f+.141f*pull)+b.axis*u*(1-b.pull*pull));
    return d-.94f-.047f*sinf(5*u+b.radius*322)*cosf(3.5f*w.z+2*w.y);
}

// Closed-form integral through a finite hot haze around a tear.
// The foreground shell occludes the back of each scattering volume.
inline float haze(V p,V c,float r){
    V u=(p-c)/r;
    return expf(-sq(u.x)-sq(u.y))*sm(1.35f,-1.35f,u.z);
}

V integrate(float x,float y,V delta) {
    V focus(x,y,.15f);
    V eye=norm(V(0,0,-1)-delta);
    V a=focus-.23f*eye;
    float t=2;
    if(x>-.62f&&x<.45f&&y>-.28f&&y<.315f) t=march(a,eye,.73f,.000014f);
    const Bead* bead=nullptr;
    V normal;
    for(auto b:rows[clamp(int((.5f-y)*height),0,height)]) {
        V u=b->center-a;
        float r=b->radius;
        if(fabsf(u.x)>r*b->bound+.0021f)continue;
        float h=dot(u,eye);
        if(len2(u-eye*h)>sq(b->bound*r))continue;
        V q=(eye*h-u)/r;
        float d=-b->bound;
        for(int i=0;i<64 && d<b->bound && h+d*r<t;++i){
            V v=q+eye*d;
            float e=beadField(v,*b);
            if(e<.00013f) {
                constexpr V j(.001f,0,0),k(0,.001f,0),l(0,0,.001f);
                normal=norm(V(beadField(v+j,*b)-beadField(v-j,*b),
                              beadField(v+k,*b)-beadField(v-k,*b),
                              beadField(v+l,*b)-beadField(v-l,*b)));
                t=h+d*r;bead=b;break;
            }
            d+=e*.72f;
        }
    }
    V p=a+eye*t;
    V c;
    if(bead) c=light(p,normal,eye,bead->radius);
    else if(t<.73f) c=light(p,gradient(p),eye,0);
    else {
        c=DARKER_BACKGROUND*(.70f+.31f*y);
        c+=BACKGROUND*(1.13f*expf(-4*sq(x-.294f)-12*sq(y+.263f+.21f*x)));
        c+=BACKGROUND*(1.25f*expf(-6*sq(x+.24f)-5*sq(y-.19f)));
        c+=mix(BRIGHT_YELLOW,ACCENT,.23f)*(.022f*expf(-9*sq(x+.12f)-20*sq(y+.112f+.31f*x)));
    }
    float scatter=.051f*haze(p,{-.448f,.213f,-.011f},.123f)
                 +.13f*haze(p,{.184f,-.143f,.074f},.096f)
                 +.024f*haze(p,{.505f,-.058f,.151f},.123f)
                 +.008f*haze(p,{-.191f,-.019f,.226f},.142f);
    c+=mix(BRIGHT_YELLOW,ACCENT,.34f)*scatter;
    return c;
}

// A defocused pinpoint can image the aperture itself. Refine the lens
// quadrature inside conservative bounds on the projections of the drops.
V sample(float x,float y,int s) {
    x+=.106f;
    int level=0;
    for(auto b:rows[clamp(int((.5f-y)*height),0,height)]){
        if(sq(x-b->center.x)+sq(y-b->center.y)>sq(b->radius*b->bound+.0021f))continue;
        int need=(b->radius<.023f || fabsf(b->center.z-.15f)>.25f)?2:1;
        level=max(level,need);
    }
    int n=1<<(2*level);
    V sum;
    for(int j=0;j<n;j++){
        int i=samples==32?(s*11+j*7)%samples:s;
        sum+=integrate(x,y,lenses[level][i+j*samples]);
    }
    return sum/float(n);
}
} // namespace magma
