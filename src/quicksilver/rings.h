// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Balance. A compression arch of turned bearings seated in two thrust rings.
namespace rings {
struct Ring {
    V p, axis, out;
    float h, ro, ri, bead;
    int finish;
};
constexpr int K=4, N=2*K+1;
static Ring pieces[N];
static V white, copper;
constexpr float gate=.320f;
static V eye, front, above;
static void bake();

struct Panel {
    V c, right, up, n, power;
    float w,h,penumbra,fall;
};
static std::vector<Panel> panels;

static void panel(V c,V u,V power,float w,float h,float penumbra,float fall){
    V n=norm(c-V(0,1.8f,0));
    V r=norm(cross(u,n));
    panels.push_back({c,r,cross(n,r),n,power,w,h,penumbra,fall});
}

void setup(){
    white=BRIGHT_CYAN/BRIGHT_CYAN.x;
    copper=mix(ACCENT,YELLOW,.59f);
    copper/=copper.x;
    copper=mix(copper,white,.014f);
    float turn=-.39f;
    V east(cosf(turn),0,sinf(turn)),sky(0,1,0),axis=cross(east,sky);
    // The finish is a surface treatment on a common alloy. Use the swept
    // section for weight, including the four fillets on the corners.
    // Use the thrust polygon to choose the slope of each line of centres.
    // The normals then carry the loads without a torque on any roller.
    float radius[K]={.410f,.465f,.540f,.680f};
    int finish[K]={2,0,2,1};
    float h=.222f, bead=.024f, thrust=.253f;
    for(int side:{-1,1}){
        V right=side*east, p;
        float load=0;
        for(int j=0;j<K;j++){
            float r=radius[j];
            if(j) p+=norm(thrust*right-load*sky)*(r+radius[j-1]);
            float bore=.693f*r;
            pieces[K+j*side]={p,axis,east,h,r,bore,bead,finish[j]};
            float area=2*h*(r-bore)-(4-PI)*bead*bead;
            load+=area*(r+bore)*(j?1.f:.5f)/(2*h*(1-sq(.693f)));
        }

        // The two outer fillets of the end roller touch the rounded inside
        // edge of the seat, front and back. Offset their centre lines along
        // the common normal by the sum of their fillet radii.
        float seat=.156f, lip=.018f, inset=.149f;
        float a=atan2f(load,thrust), c=cosf(a), s=sinf(a), r=radius[K-1];
        float x=inset+(r-bead)*c, z=h-bead;
        V normal=norm(V(c,-s,c*z/x));
        float bore=hypotf(x,z)*(1+(lip+bead)*normal.x/x)-lip;
        float rise=seat-lip+(r-bead)*s-(lip+bead)*normal.y;
        for(int j=0;j<K;j++)pieces[K+j*side].p.y+=rise-p.y;
        pieces[K+K*side]={p-inset*right+sky*(seat*.5f-p.y),
                          sky,east,seat*.5f,.624f,bore,lip,1};
    }
    V target(-1.475f,1.63f,0);
    eye=target+V(0,2.33f,15.7f);
    front=norm(target-eye);
    above=cross(V(1,0,0),front);

    // The large sources have silk diffusion and a graduated flag on one side.
    panel(V(-6,5,4),sky,white*3.8f,1.48f,5.30f,.034f,1.f);
    panel(V(-1,9,1),V(0,0,1),white*4.3f,4.8f,1.5f,.025f,-.9f);
    panel(V(-3,4,-5),sky,white*4.5f,1.74f,3.6f,.043f,1.f);
    panel(V(-3,7,-5),sky,white*6.5f,.28f,7.f,.012f,.22f);
    panel(V(5,3,-3),sky,copper*8.1f,1.48f,4.5f,.036f,.18f);
    panel(V(3,3,-5),sky,copper*8.1f,.23f,4.5f,.027f,.56f);
    panel(V(-.4f,1.34f,-4.5f),V(1,-.044f,0),copper*2.25f,.27f,3.42f,.034f,.82f);
    panel(V(1,0,6),V(0,0,1),white*.55f,3.f,.37f,.03f,1.f);
    panel(V(-1,3,8),sky,white*.64f,2.3f,5.f,.13f,1.f);
    panel(V(-8,3,-1),sky,white*3.26f,.37f,5.1f,.04f,-.67f);
    V wall(.76f,0,.65f), strip(.65f,0,-.76f);
    auto card=[=](float x,float y,float tilt,V power,float w,float h,float fade){
        V up=norm(sky+tilt*strip);
        panels.push_back({6*wall+x*strip+y*sky,cross(up,wall),up,wall,power,w,h,.026f,fade});
    };
    card(-1.95f,.80f,.83f,white*5.f,.27f,3.5f,-.81f);
    card(-3.19f,.10f,-.2f,copper*8.f,.12f,2.45f,.36f);
    card(.32f,2.f,.22f,white*6.f,.20f,2.f,.74f);
    card(1.82f,1.3f,.50f,white*5.f,.32f,2.45f,1.f);
    card(3.32f,.5f,-.4f,white*6.f,.18f,3.5f,-.3f);
    card(5.24f,1.f,.02f,white*1.6f,1.37f,4.f,-1.f);
    bake();
}

struct Hit {
    float t;
    int id;
    V normal, radial;
    float z,r,rounding;
};

// Solve the intersection of a finite cylinder with a coaxial bore.
// Only rays near the rim need an iterative solve for the rolled edge.
static bool segment(Hit &hit,int id,V o,V d,float z0,float dz,float t,float end){
    if(t<.00004f || t>=hit.t || t>end) return false;
    const Ring &b=pieces[id];
    end=min(end,hit.t);
    float r=0,z=0,nz=0,nr=0;
    V radial;
    for(int j=0;j<10;j++){
        z=z0+t*dz;
        V lateral=(o+d*t)-b.axis*z;
        r=len(lateral);
        radial=lateral/r;
        float side=2*r>b.ri+b.ro?1:-1;
        float a=max(0.f,fabsf(z)-b.h+b.bead);
        float c=max(0.f,side>0?r-b.ro+b.bead:b.ri-r+b.bead);
        float l=sqrtf(a*a+c*c);
        if(l<.00001f) return false;
        nz=copysignf(a/l,z);
        nr=side*c/l;
        float error=l-b.bead;
        if(error<.000003f) break;
        float slope=nz*dz+nr*dot(radial,d);
        if(slope>-.00001f) return false;
        t-=error/slope;
        if(t>end || j==9) return false;
    }
    hit={t,id,b.axis*nz+radial*nr,radial,z,r,2*fabsf(nr*nz)};
    return true;
}

static Hit closest(V p,V d){
    Hit hit={1000,-1,V(),V(),0,0,0};
    for(int i=0;i<N;i++){
        const Ring &b=pieces[i];
        V o=p-b.p;
        float along=dot(o,d);
        if(along>b.ro+b.h || -along>hit.t+b.ro+b.h ||
           len2(o)-along*along>sq(b.ro)+sq(b.h)) continue;
        float z=dot(o,b.axis),dz=dot(d,b.axis);
        float inv=1.f/(fabsf(dz)<1e-8f?1e-8f:dz);
        float lo=-z*inv-b.h*fabsf(inv),hi=-z*inv+b.h*fabsf(inv);
        if(hi<0 || lo>=hit.t) continue;
        V k=d-dz*b.axis, l=o-z*b.axis;
        float q=max(1e-14f,len2(k)),m=dot(k,l),s=len2(l);
        float span=m*m-q*(s-sq(b.ro));
        if(span<=0) continue;
        float root=sqrtf(span);
        lo=max(lo,(-m-root)/q);
        hi=min(hi,(-m+root)/q);
        if(hi<0 || lo>hi || lo>=hit.t) continue;
        span=m*m-q*(s-sq(b.ri));
        if(span>0){
            root=sqrtf(span);
            if(segment(hit,i,o,d,z,dz,lo,min(hi,(-m-root)/q))) continue;
            lo=max(lo,(-m+root)/q);
        }
        segment(hit,i,o,d,z,dz,lo,hi);
    }
    return hit;
}

// Integrate each reflected rectangular emitter against the two principal
// widths of a brushed metal lobe in its local frame.
static V studio(V p,V d,V tangent,float rough,float anis){
    float sweep=d.y+.21f*d.x-.32f;
    V c=white*(.004f+.025f*sq(sat(d.y+.04f))+.076f*expf(-7*sq(sweep)));
    c+=white*.064f*expf(-48*sq(d.y+.19f-.39f*d.z));
    V spread=norm(cross(d,tangent));
    for(auto &l:panels){
        float m=dot(d,l.n);
        if(m<.08f) continue;
        float t=dot(l.c-p,l.n)/m;
        V delta=(p-l.c)+d*t;
        float x=dot(delta,l.right),y=dot(delta,l.up);
        float bl=(l.penumbra+rough)*t;
        float dx=bl+t*anis*fabsf(dot(spread,l.right)),dy=bl+t*anis*fabsf(dot(spread,l.up));
        if(fabsf(x)>l.w+dx || fabsf(y)>l.h+dy) continue;
        float sx=sm(-dx,dx,x+l.w)-sm(-dx,dx,x-l.w);
        float sy=sm(-dy,dy,y+l.h)-sm(-dy,dy,y-l.h);
        float grad=sat(.97f-.49f*fabsf(l.fall)+.5f*l.fall*x/l.w);
        float floorBounce=.49f+.51f*sm(-bl,.06f+bl,p.y+t*d.y);
        c+=l.power*(floorBounce*sx*sy*(.012f+.98f*sq(grad))*sat(.9f+.48f*y/l.h));
    }
    return c;
}

static float outside(V p,const Ring &b){
    V o=p-b.p;
    float z=dot(o,b.axis);
    float r=len(o-b.axis*z);
    float a=max(0.f,fabsf(z)-b.h+b.bead);
    float c=max(0.f,max(r-b.ro,b.ri-r)+b.bead);
    return sqrtf(a*a+c*c)-b.bead;
}

static float hash(uint32_t k){
    k^=k>>15;
    k*=0x32f61abdu;
    k^=k>>13;
    k*=0x846ca68bu;
    k^=k>>16;
    return float(k)*0x1p-31f-1;
}

// Vary the depth of the turned tool marks along their circumference.
static float lathe(float u,float t,int periods){
    float v=(t/TAU+.5f)*periods;
    int i=floorf(u),j=floorf(v);
    float a=sm(0,1,u-i),b=sm(0,1,v-j);
    uint32_t k=i+365927u*(j%periods),l=i+365927u*((j+1)%periods);
    return mix(mix(hash(k),hash(k+1),a),mix(hash(l),hash(l+1),a),b);
}

struct Light {
    V reflection;
    float visible=0;
    Light operator+(const Light &b) const{return {reflection+b.reflection,visible+b.visible};}
    Light operator*(float t) const{return {reflection*t,visible*t};}
};
struct Layer {
    int w,h;
    std::vector<Light> values;
    Light &at(int i,int j){
        if(i<0) i+=w;
        if(i>=w) i-=w;
        return values[i+w*clamp(j,0,h-1)];
    }
    Light read(float u,float v){
        float x=u*w-.5f, y=v*h-.5f;
        int i=floorf(x),j=floorf(y);
        float f=x-i,g=y-j;
        return (at(i,j)*(1-f)+at(i+1,j)*f)*(1-g)+
               (at(i,j+1)*(1-f)+at(i+1,j+1)*f)*g;
    }
    void smooth(float sigma,bool around){
        std::vector<Light> target(values.size());
        int n=int(3*sigma+.5f);
        std::vector<float> weights(2*n+1);
        float norm=0;
        for(int k=-n;k<=n;k++)
            norm+=(weights[n+k]=expf(-.5f*sq(k/sigma)));
        for(int j=0;j<h;j++) for(int i=0;i<w;i++){
            Light value;
            for(int k=-n;k<=n;k++) value=value+at(around?i+k:i,around?j:j+k)*weights[n+k];
            target[i+w*j]=value*(1/norm);
        }
        values.swap(target);
    }
};
static Layer layers[N][8];

static V reflection(V origin,V ray,Hit hit,float blur,int limit){
    V throughput=white, radiance;
    for(int bounce=0;bounce<limit;bounce++){
        const Ring &b=pieces[hit.id];
        V p=origin+ray*hit.t, n=hit.normal;
        V tangent=cross(b.axis,hit.radial);
        float ao=1;
        for(int j=max(0,hit.id-1);j<=min(N-1,hit.id+1);j++)
            if(j!=hit.id) ao*=.009f+.991f*sm(.004f,.215f,outside(p,pieces[j]));
        ao*=.16f+.84f*sm(0,.172f,p.y);

        bool lid=fabsf(dot(n,b.axis))>.7f,inside=dot(n,hit.radial)<-.2f;
        float chamfer=sm(.004f,.34f,hit.rounding);
        V f0=b.finish==2?copper*.91f:b.finish==1?white*.162f:FOREGROUND*1.34f;
        float rough=b.finish==1?.054f:.033f;
        float anis=b.finish==1?.052f:.123f;
        if(lid) {rough=.018f;anis=.134f;}
        if(inside) { rough+=.048f; f0*=.67f; }
        float mu=sat(-dot(n,ray));
        bool camera=!bounce && !blur;
        float t=0;
        if(camera){
            float pos=lid?hit.r:hit.z;
            V around=cross(n,tangent);
            t=atan2f(dot(hit.radial,cross(b.axis,b.out)),dot(hit.radial,b.out));
            float phase=pos*400+40*hit.id;
            float line=lathe(phase,t,41)+.67f*lathe(phase*.44f,t,13)+.32f*lathe(phase*.16f,t,8);
            float weight=(1-chamfer)*(b.finish==1?.38f:1.f);
            line*=weight;
            f0*=1+.148f*line;
            rough*=1+.26f*line;
            float dist=lid ? hit.r-b.ri : b.h-fabsf(hit.z);
            float groove=dist-(lid?.05f:.048f);
            bool face=lid && b.axis.y==0;
            if(face){
                // A shallow crown on the turned land fans out the reflection.
                float slope=-.063f*(2*sat((dist-b.bead)/(b.ro-b.ri-2*b.bead))-1);
                n=norm(n+around*(slope*(1-chamfer)));
            }
            if(face || (!lid && !inside)){
                float shoulder=sm(.003f,-.005f,groove);
                rough=mix(rough,.012f,shoulder);
                anis*=1-shoulder;
                V polish=b.finish==2?copper*(face?.65f:1.f):white*(face?.58f:.75f);
                f0=mix(f0,polish,shoulder);
            }
            if(!inside){
                float g=groove/.0045f;
                float cut=expf(-g*g)*(1-chamfer);
                float slope=copysignf(.255f,hit.z);
                n=norm(n+around*(slope*g*cut));
                f0*=1-.72f*cut;
                rough+=.061f*cut;
            }
            n=norm(n+around*(.008f*line));
        }
        V response=mix(mix(f0,b.finish==2?copper:white*.85f,chamfer),white,powf(1-mu,5));
        // The reflected direction sweeps twice as fast as the normal.
        // Filter the rolled rim over one sample's footprint, including the
        // extra foreshortening at grazing incidence.
        float spread=camera?min(.26f,2*gate*hit.t*pixel/(sqrtf(samples)*b.bead*max(.1f,mu))):0;
        rough=mix(rough,.016f+spread,chamfer);
        anis*=1-chamfer;
        V r=refl(ray,n);
        V env=studio(p,r,tangent,rough+blur,anis);
        radiance+=throughput*response*ao*(.0045f+.019f*sq(sat(n.y)));
        throughput*=response;
        origin=p+n*.00024f;
        if(camera){
            int surf=lid?(hit.z<0?2:3):inside;
            float z=lid ? (hit.r-b.ri-b.bead)/(b.ro-b.ri-2*b.bead):.5f+.5f*hit.z/(b.h-b.bead);
            Light l=layers[hit.id][surf].read(t/TAU+.5f,sat(z));
            if(chamfer>0){
                int roll=4+(hit.z>0?1:0)+(hit.r<(b.ro+b.ri)*.5f?2:0);
                float arc=atan2f(fabsf(dot(hit.normal,b.axis)),fabsf(dot(hit.normal,hit.radial)));
                Light q=layers[hit.id][roll].read(t/TAU+.5f,arc*(2/PI));
                l=l*(1-chamfer)+q*chamfer;
            }
            radiance+=throughput*(l.reflection+env*l.visible)*(.003f+.997f*ao);
            break;
        }
        ray=r;
        hit=closest(origin,ray);
        if(hit.id<0){
            radiance+=throughput*env*(.38f+.62f*ao);
            break;
        }
        float haze=min(.85f,.06f+rough+blur);
        radiance+=throughput*env*haze*ao;
        throughput*=.94f-haze;
        blur+=rough+.5f*anis;
    }
    return radiance;
}

static Layer floorGloss,floorSatin;

// Integrate the view-dependent part of the interreflections on the four
// developable surfaces and four quarter-circle fillets of each piece. This
// avoids point-sampling the image of a distant polished lip in a rough bore.
static void bake(){
    #pragma omp parallel for schedule(dynamic,1)
    for(int id=0;id<8*N;id++){
        bool rim=(id%8)>=4;
        int w=width>=2000?(rim?1344:896):448,h=width>=2000?(rim?144:96):48;
        int count=width>=2000?(rim?6:28):(rim?2:6);
        Layer &map=layers[id/8][id%8];
        map.w=w;map.h=h;
        map.values.resize(w*h);
        const Ring &b=pieces[id/8];
        bool lid=(id%4)>=2;
        bool bore=(id%4)==1;
        float r=b.finish==1?.085f:.044f;
        if(lid)r+=.016f;
        if(bore)r+=.053f;
        float lathe=b.finish==1?.025f:.086f;
        if(rim) { r=.021f;lathe=0; }
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            float angle=TAU*((i+.5f)/w-.5f),v=(j+.5f)/h;
            V radial=cosf(angle)*b.out+sinf(angle)*cross(b.axis,b.out);
            V tangent=cross(b.axis,radial);
            float z=lid?(id%4==2?-b.h:b.h):(2*v-1)*(b.h-b.bead);
            float radius=lid?mix(b.ri+b.bead,b.ro-b.bead,v):bore?b.ri:b.ro;
            V n=lid?(z<0?-b.axis:b.axis):bore?-radial:radial;
            if(rim){
                float c=cosf(v*.5f*PI),s=sinf(v*.5f*PI);
                float sign=id%2?1:-1;
                z=sign*(b.h-b.bead*(1-s));
                radius=lid?b.ri+b.bead*(1-c):b.ro-b.bead*(1-c);
                n=radial*(lid?-c:c)+b.axis*(s*sign);
            }
            V p=b.p+radial*radius+b.axis*z;
            V inc=norm(p-eye);
            if(dot(n,inc)>.12f) continue;
            V center=refl(inc,n);
            V across=norm(cross(center,tangent));
            V along=cross(center,across);
            Light value;
            float rotation=PI*hash(i+w*j);
            for(int k=0;k<count;k++){
                float a=rotation+2.39996323f*k;
                float disk=sqrtf((k+.5f)/count);
                V d=norm(center+(across*((r+lathe)*cosf(a))+along*(r*sinf(a)))*disk);
                V o=p+n*.00034f;
                Hit hit=closest(o,d);
                if(hit.id<0) value.visible+=1;
                else value.reflection+=reflection(o,d,hit,r+.54f*lathe,3);
            }
            map.at(i,j)=value*(1.f/count);
        }
        map.smooth(max(1.9f,w*(rim?.0017f:lid?.0061f:.0036f)),true);
        map.smooth(max(1.65f,h*(rim?.013f:lid?.078f:.046f)),false);
    }
    // Project the mirrored camera onto the studio floor and integrate its
    // reflection at two cone widths. The footprint grows away from contact.
    int res=width>=2000?1152:512;
    floorGloss.w=floorGloss.h=res;
    floorGloss.values.resize(res*res);
    V mirror(eye.x,-eye.y,eye.z);
    #pragma omp parallel for schedule(dynamic,2)
    for(int j=0;j<res;j++)for(int i=0;i<res;i++){
        V p=V(i+.5f,0,j+.5f)*(12.f/res)-V(6,0,5);
        V d=norm(p-mirror);
        Hit hit=closest(p,d);
        if(hit.id>=0){
            V light=reflection(p,d,hit,.13f+.05f*hit.t,3);
            floorGloss.at(i,j).reflection=light*(.19f*expf(-.92f*hit.t));
        }
    }
    floorGloss.smooth(.0023f*res,true);
    floorGloss.smooth(.0035f*res,false);
    floorSatin=floorGloss;
    floorSatin.smooth(.007f*res,true);
    floorSatin.smooth(.010f*res,false);
}

static V floorLight(V p){
    float shadow=0,foot=1;
    for(int i=0;i<N;i++){
        const Ring &b=pieces[i];
        float scale=b.ro*.87f+b.p.y*.5f;
        V dx=p-b.p;
        shadow+=sq(b.ro)/(sq(1+(sq(dx.x)+sq(dx.z))/sq(scale))*sq(scale));
        if(i==0 || i==N-1) foot*=sm(.0f,.13f,outside(p,b));
    }
    V light=white*(.004f+.027f*expf(-.064f*sq(p.x+2)-.10f*sq(p.z+2)));
    light+=white*.058f*expf(-1.3f*sq(.3f*p.x+p.z+2.1f)-.27f*sq(p.x+2));
    light+=copper*.069f*expf(-.75f*sq(p.x-3.4f)-.12f*sq(p.z+1));
    light*=1.f/(1+1.45f*shadow);
    float u=(p.x+6)/12,v=(p.z+5)/12;
    if(u>0 && u<1 && v>0 && v<1){
        float mask=sm(.5f,.40f,max(fabsf(u-.5f),fabsf(v-.5f)));
        light+=mask*mix(floorGloss.read(u,v).reflection,floorSatin.read(u,v).reflection,foot);
    }
    return light*(.23f+.77f*foot);
}

V sample(float x,float y,int s){
    V d=norm(front+(gate*x)*V(1,0,0)+(gate*y)*above);
    float angle=s*2.39996323f;
    float rad=sqrtf((s+.5f)/samples);
    float u=cosf(angle)*rad,v=sinf(angle)*rad;
    V offset=(V(u,0,0)+v*above)*.010f;
    V origin=eye+offset;
    d=norm(d*(15.65f/dot(d,front))-offset);
    Hit hit=closest(origin,d);
    if(hit.id>=0) return reflection(origin,d,hit,0,5);
    V fog=BACKGROUND*.36f+white*.018f*expf(-4*sq(x+.03f)-11*sq(y-.013f+.18f*x));
    fog+=copper*.023f*expf(-24*sq(x-.58f)-15*sq(y+.1f));
    float t=origin.y/max(.00001f,-d.y);
    float vis=sm(33,17,t);
    if(vis==0) return fog;
    return mix(fog,floorLight(origin+d*t),vis);
}
}
