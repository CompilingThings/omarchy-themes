// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "geometry.h"

namespace knot {
Mesh mesh;
constexpr float floorY=-3.52f,offset=.382f;
V point(float t){
    V q={sinf(t)+2*sinf(2*t),cosf(t)-2*cosf(2*t),-1.13f*sinf(3*t)};
    // Stretch along the viewing axis to keep the swept lobes clear at all three crossings.
    return rz(ry(rx(q,.18f),-.28f),.38f)*V(1,1,1.19f);
}

void setupFloor();
void setup(){
    constexpr int steps=1280,sides=256;
    mesh.grid(steps,sides,[](int i,int j){
        float t=TAU*(i%steps)/steps,phi=TAU*(j%sides)/sides;
        V p=point(t),a=point(t-.002f),b=point(t+.002f);
        V tangent=norm(b-a),lateral=norm(cross(tangent,{0,0,1}));
        V n=lateral*cosf(phi)+cross(tangent,lateral)*sinf(phi);
        float r=.611f+.106f*sinf(3*t+.48f)+.035f*cosf(2*t);
        float slope=(.318f*cosf(3*t+.48f)-.070f*sinf(2*t))*.004f/len(b-a);
        V normal=n*sqrtf(1-sq(slope))-tangent*slope;
        return Vertex{p+r*normal,normal,{}};
    });
    mesh.build();
    setupFloor();
}

// Film studio with black flags, feathered strip lights and a graduating silk.
// Finite planes give the lights parallax in the nested reflections.
float box(float x,float y,float width,float height,float feather){
    return sm(width+feather,width-feather,fabsf(x))*sm(height+feather,height-feather,fabsf(y));
}
// A seamless cyclorama. A curved diffuser wraps around the back and fades
// into an angled charcoal flag. Its reflection has no hard horizon.
V cove(V p,V d){
    V h=norm(d+p*.062f);
    float a=h.y+.19f*h.x-.11f*h.z;
    float wrap=expf(-sq((a-.18f)*2.7f))*(.39f+.61f*sm(.3f,-.65f,h.z));
    float silk=expf(-sq((a+.50f)*3.7f))*sm(-.60f,.49f,h.z);
    float gold=expf(-sq((a+.18f)*4.5f))*sm(-.25f,.89f,h.x);
    return FOREGROUND*(.009f+.37f*wrap+.22f*silk)+mix(ACCENT,ORANGE,.38f)*(.40f*gold);
}

V studio(V p,V d,float blur){
    float u=sm(-.3f,.8f,d.y);
    float flag=sm(.055f,.21f,fabsf(d.y-.41f+.22f*d.x));
    V light=cove(p,d)*(.27f+.73f*u)*(.21f+.79f*flag);
    if(d.y>.12f){
        V q=p+d*((6.5f-p.y)/d.y);
        float x=q.x+.28f*q.z,z=q.z-.28f*q.x;
        float ramp=sm(-5,6,z);
        light+=FOREGROUND*(.24f*expf(-.018f*(sq(x+3)+sq(z-1))));
        light+=BRIGHT_CYAN*(box(x+3,z-1,2.35f,7,.38f+blur)*(.25f+4.1f*ramp));
        light+=BRIGHT_CYAN*(box(x+.14f,z-1,.125f,6,.09f+blur)*3.3f);
        light+=mix(ACCENT,ORANGE,.43f)*(box(x-5,z+1,1.1f,7,.34f+blur)*(.15f+3.3f*(1-ramp)));
    }
    if(fabsf(d.x)>.15f){
        V q=p+d*((copysignf(7,d.x)-p.x)/d.x);
        float z=q.z+.16f*q.y;
        if(d.x<0){
            light+=FOREGROUND*(2.2f*box(z-4,q.y-1.8f,1.6f,4.5f,.6f+blur)*sm(6,2,z)
                              +6*box(z+3.1f,q.y-1.35f,.28f,5,.175f+blur));
        }else{
            light+=mix(ACCENT,ORANGE,.43f)*(box(z+2,q.y-1,1.35f,4.8f,.29f+blur)*(1+6*sm(-.6f,-3.35f,z))
                           +2.7f*box(z+.06f,q.y-1,.12f,4.7f,.045f+blur));
            light+=BRIGHT_CYAN*(.88f*box(z-6,q.y-2,.85f,5,.65f+blur));
        }
    }
    if(fabsf(d.z)>.12f){
        V q=p+d*((copysignf(8,d.z)-p.z)/d.z);
        if(d.z>0){
            float a=q.x+.29f*q.y,b=q.y-.29f*q.x;
            light+=BRIGHT_CYAN*(1.47f*box(a-4.6f,b-.2f,1.55f,5.8f,.7f+blur)*sm(-5,4,b)
                             +.92f*box(a-.35f,b-4.9f,4.6f,.96f,.19f+blur)*sm(4,-4,a));
        }
        float y=q.y-.18f*q.x;
        if(d.z<0){
            light+=BRIGHT_CYAN*(box(q.x+1,y-3.5f,6,.32f,.16f+blur)*3.55f);
            light+=mix(ACCENT,ORANGE,.43f)*(box(q.x-1,y+.85f,5.4f,.48f,.2f+blur)*1.15f);
        }else{
            light+=FOREGROUND*(.85f*box(q.x+3,y-1.5f,2,4.4f,.5f+blur)*sm(-1,-5,q.x)
                         +.20f*expf(-.04f*(sq(q.x-3)+sq(y+2))));
        }
    }
    light+=mix(ACCENT,ORANGE,.3f)*(.33f*expf(-28*sq(d.y+.065f)-10*sq(d.x-.45f))*sm(.1f,.6f,d.z));
    return light;
}

// Trace from the floor towards the overhead scrim. Cache visibility
// independently of the lens so the floor works inside reflections too.
constexpr int sw=252,sh=192;
float visibility[sh+1][sw+1];
void setupShadow(){
    int count=width<1500?48:256;
    std::vector<V> light;
    for(int s=0;s<count;s++){
        float r=sqrtf((s+.5f)/count),a=s*2.39996323f;
        light.emplace_back(8.6f*r*cosf(a)-1.55f,6.5f,11.f*r*sinf(a)+1.1f);
    }
    #pragma omp parallel for schedule(dynamic,1)
    for(int j=0;j<=sh;j++)for(int i=0;i<=sw;i++){
        V p((i-sw/2)/14.f,floorY,(j-sh/2)/14.f);
        int open=0;
        for(V q:light)open+=mesh.intersect<true>(Ray(p,q-p)).id<0;
        visibility[j][i]=open/float(count);
    }
    float tmp[sh+1][sw+1];
    for(int pass=0;pass<11;pass++){
        for(int j=0;j<=sh;j++)for(int i=0;i<=sw;i++)
            tmp[j][i]=.25f*(visibility[j][max(i-1,0)]+2*visibility[j][i]+visibility[j][min(i+1,sw)]);
        for(int j=0;j<=sh;j++)for(int i=0;i<=sw;i++)
            visibility[j][i]=.25f*(tmp[max(j-1,0)][i]+2*tmp[j][i]+tmp[min(j+1,sh)][i]);
    }
}
float floorVisibility(float x,float z){
    float u=x*14+sw/2,v=z*14+sh/2;
    if(u<=0||u>=sw||v<=0||v>=sh)return 1;
    int i=u,j=v;
    auto row=[&](int k){return mix(visibility[k][i],visibility[k][i+1],u-i);};
    return mix(1.f,mix(row(j),row(j+1),v-j),sm(0,28,min(min(u,sw-u),min(v,sh-v))));
}
V floorLight(V p){
    float x=p.x,z=p.z;
    float halo=expf(-sq((x+.55f)*.165f)-sq((z+2.8f)*.27f));
    float occlusion=.066f+.934f*floorVisibility(x,z);
    return (DARKER_BACKGROUND*(.9f+1.2f*sm(7,-5,z))+FOREGROUND*(.089f*halo)
        +ACCENT*(.081f*expf(-sq((x-3)*.4f)-sq((z+1)*.46f))))*occlusion;
}

// A low white bounce board and a broad warm card lie below the lower
// tangent lines. Their reflections graduate into a soft central flag.
V bounce(V p,V d,float spread){
    V h=norm(d+.053f*p);
    float y=h.z-.26f*h.x, x=h.x+.26f*h.z;
    float front=sm(-.08f,.85f,y);
    float rim=expf(-sq((y+.62f)*5.4f));
    float white=box(x+.36f,y-.22f,.49f,.29f,.068f+spread*.018f)*sm(.52f,-.17f,y);
    float gold=box(x-.61f,y-.26f,.28f,.49f,.16f+spread*.033f)*sm(-.28f,.80f,y);
    float black=sm(.031f,.216f,fabsf(y-.46f-.28f*x));
    return FOREGROUND*(.003f+black*(.24f*front*sm(1.25f,-.26f,x)+.24f*rim+.73f*white*sm(.86f,-.61f,x)))
        +mix(ACCENT,ORANGE,.52f)*(.55f*gold+.48f*expf(-sq((x-.41f)*12.f)-sq((y-.37f)*3.f)));
}

V trace(V o,V d,Hit first){
    V thru=1,col;
    for(int j=0;j<9;j++){
        Hit h=j ? mesh.intersect(Ray(o,d)):first;
        if(h.id<0){
            V light=studio(o,d,.021f+.101f*j*j);
            if(d.y<0){
                V p=o+d*((floorY-o.y)/d.y);
                V lower=floorLight(p)+bounce(o,d,j);
                light=mix(light,lower,sm(.045f,.42f,-d.y));
            }
            return col+thru*light;
        }
        V n=norm(mesh.interp(h,&Vertex::n));
        if(dot(n,d)>0)n=-n;
        float f=fifth(sat(1+dot(n,d)));
        thru*=mix(.82f,1.f,f)*(j==0?1.f:j==1?.83f:.52f);
        col+=thru*BACKGROUND*(.14f+.1f*n.y);
        o=o+d*h.t+n*.00025f;
        d=refl(d,n);
    }
    return col+thru*BACKGROUND;
}

// A mirror view of the lower lobes convolved by the rough floor. The cone
// broadens with distance from the virtual point of contact.
constexpr int fw=480,fh=200;
V mirror[fh][fw],scratch[fh][fw];
V eye={0,1.45f,17.6f};
V direction(float x,float y){
    return norm(rx({(x-offset)*8.22f,(y-.012f)*8.22f,-17.6f},-.093f));
}
void setupFloor(){
    setupShadow();
    #pragma omp parallel for
    for(int j=0;j<fh;j++)for(int i=0;i<fw;i++){
        V d=direction((i-fw*.5f)/400+offset,-.265f-j/400.f);
        V p=eye+d*((floorY-eye.y)/d.y);
        d.y=-d.y;
        Hit h=mesh.intersect(Ray(p,d));
        if(h.id>=0)mirror[j][i]=low(1.f,trace(p,d,h));
    }
    for(int pass=0;pass<2;pass++){
        #pragma omp parallel for
        for(int j=0;j<fh;j++)for(int i=0;i<fw;i++){
            float sigma=(pass?1.25f:.75f)*(4.3f+.104f*fabsf(j-56));
            V sum;float total=0;
            for(int k=int(-3*sigma);k<=3*sigma;k++){
                float weight=expf(-.5f*sq(k/sigma));
                sum+=weight*(pass?scratch[clamp(j+k,0,fh-1)][i]:mirror[j][clamp(i+k,0,fw-1)]);
                total+=weight;
            }
            (pass?mirror:scratch)[j][i]=sum/total;
        }
    }
}

V sample(float x,float y,int s){
    V d=direction(x,y);
    float a=s*2.39996323f,r=.018f*sqrtf((s+.5f)/samples);
    V shift=V(cosf(a),sinf(a),0)*r,origin=eye+shift;
    d=norm(d*17.15f-shift);
    Hit h=mesh.intersect(Ray(origin,d));
    if(h.id!=-1){
        V c=trace(origin,d,h);
        float mist=sm(15,21,h.t);
        return mix(c,BACKGROUND,mist*.12f);
    }
    float halo=expf(-sq((x-offset)*2.5f)-sq((y+.07f)*3.6f));
    V back=DARKER_BACKGROUND*(.77f+halo*4.6f)+ACCENT*(.012f*halo*sm(.1f,.65f,x));
    float b=expf(-sq((x-.02f)*1.48f)-sq((y-.33f*x+.03f)*4.95f));
    back+=FOREGROUND*(.023f*b);
    if(d.y>-.104f)return back;
    V p=origin+d*((floorY-origin.y)/d.y);
    float u=(x-offset)*400+fw*.5f,v=(-y-.265f)*400;
    V highlight;
    if(u>=0 && u<fw-1 && v>=0 && v<fh-1){
        int i=u,j=v;
        highlight=mix(mix(mirror[j][i],mirror[j][i+1],u-i),
                      mix(mirror[j+1][i],mirror[j+1][i+1],u-i),v-j);
    }
    float sweep=expf(-sq((p.z+1.5f+p.x*.18f)*.49f)-sq((p.x+6.4f)*.19f));
    return mix(back,floorLight(p)+highlight*.21f+FOREGROUND*(.023f*sweep),sm(-21,-2.7f,p.z));
}
}
