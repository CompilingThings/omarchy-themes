// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "geometry.h"

namespace ribbons {
// Uniform cubic B-splines carry two fields, the spine and the accumulated
// axial twist. Construct the cross-section normal to the direction of travel.
struct Control {V p; float twist;};
const Control copper[]={
    {{-13,-.71f,-.7f},.45f}, {{-8.85f,.6f,-.6f},1.6f},
    {{-4.2f,-1.64f,-.5f},2.29f},{{-2.35f,-1.48f,.62f},3.24f},
    {{-.41f,1.87f,.24f},4.28f},{{2.76f,2.05f,-.96f},5.87f},
    {{3.27f,-.67f,-1.15f},7.04f},{{1.14f,-2.12f,-.64f},7.96f},
    {{-.54f,-.69f,1.48f},8.55f},{{.95f,-.09f,2.06f},9.36f},
    {{3.19f,1.07f,1.03f},11.44f},{{5.63f,1.41f,.31f},12.49f},
    {{8.1f,1.26f,-2.2f},13.8f},{{10.2f,.8f,-1},14.1f}
};
const Control silver[]={
    {{-12.9f,.5f,-3},-.8f}, {{-9.3f,.34f,-3},-.42f},
    {{-4.37f,1.71f,-2.92f},.84f},{{-2.57f,2.16f,-1.96f},2.24f},
    {{-1.23f,.28f,-2.1f},3.58f},{{-.28f,-1.77f,-2.84f},5.32f},
    {{1.32f,-2.42f,-3.2f},6.35f},{{5.28f,.48f,-2.14f},7.91f},
    {{7.3f,-.41f,-1.87f},8.77f},{{10,.96f,-1},9.1f}
};
const Control ink[]={
    {{-13,-1.4f,-5},-.8f},{{-10.2f,-1.06f,-4.62f},.32f},
    {{-4.4f,.15f,-4.91f},2.21f},{{-1.92f,-.67f,-4.6f},3.42f},
    {{1.37f,1.79f,-4.64f},5.02f},{{3.4f,1.15f,-4.9f},6.32f},
    {{7.42f,-.63f,-4.78f},7.27f},{{10,-.96f,-4.2f},8.1f}
};
struct Strip {
    const Control *path;
    int spans;
    float breadth;
    V albedo;
    V pos(float t,float v) const{
        t=clamp(t,.00001f,spans-.00001f);
        int i=int(t);
        float a=t-i,b=1-a;
        float weight[]={sq(b)*b/6,(4-6*sq(a)+3*sq(a)*a)/6,
                        (4-6*sq(b)+3*sq(b)*b)/6,sq(a)*a/6};
        float dw[]={-.5f*sq(b),1.5f*sq(a)-2*a,2*b-1.5f*sq(b),.5f*sq(a)};
        V p,tangent;
        float twist=0;
        for(int k=0;k<4;k++){
            p+=path[i+k].p*weight[k];
            tangent+=path[i+k].p*dw[k];
            twist+=path[i+k].twist*weight[k];
        }
        tangent=norm(tangent);
        V flat=norm(cross(V(0,0,1),tangent));
        V weft=flat*cosf(twist)+cross(tangent,flat)*sinf(twist);
        float roll=.165f*sq(v)*sinf(1.7f*t+.3f)+.033f*sinf(6*v+t*2.2f)+.005f*sinf(13*v+.87f*t);
        return p+(v*weft+roll*cross(tangent,weft))*breadth;
    }
};
const Strip cloth[]={
    {copper,11,.69f,mix(ACCENT,YELLOW,.43f)},
    {silver,7,.739f,FOREGROUND*.35f},
    {ink,5,.99f,BACKGROUND}
};
constexpr int rows=768,cols=64;
Mesh mesh;
V warp[3][rows+1][cols+1];
const V lights[]={
    norm({-.52f,.75f,.53f}),
    norm({.81f,.54f,-.17f}),
    norm({-.64f,-.7f,.28f})
};

// Bake the soft visibility into cloth coordinates, before adding the fine
// filament highlights. Use the same aperture points at every vertex.
constexpr int su=256,sv=24;
V exposure[3][su+1][sv+1];
void bake(){
    int count=width<1500?12:96;
    #pragma omp parallel for collapse(2) schedule(dynamic,1)
    for(int id=0;id<3;id++)for(int i=0;i<=su;i++)for(int j=0;j<=sv;j++){
        float t=cloth[id].spans*i/float(su),v=2.f*j/sv-1;
        V p=cloth[id].pos(t,v);
        V light;
        for(int l=0;l<3;l++){
            V d=lights[l],a=norm(cross(d,V(0,0,1))),b=cross(d,a);
            for(int s=0;s<count;s++){
                float r=sqrtf((s+.5f)/count),theta=s*2.39996323f;
                V dir=d+r*(cosf(theta)*.49f*a+sinf(theta)*.31f*b);
                if(mesh.intersect<true>(Ray(p+.0011f*dir,dir)).id<0)light[l]+=1;
            }
        }
        exposure[id][i][j]=light/float(count);
    }
    for(int k=0;k<3;k++)for(int pass=0;pass<3;pass++){
        V temp[su+1][sv+1];
        auto &e=exposure[k];
        for(int i=0;i<=su;i++)for(int j=0;j<=sv;j++)
            temp[i][j]=.25f*(e[max(0,i-1)][j]+2*e[i][j]+e[min(su,i+1)][j]);
        for(int i=0;i<=su;i++)for(int j=0;j<=sv;j++)
            e[i][j]=.25f*(temp[i][max(0,j-1)]+2*temp[i][j]+temp[i][min(sv,j+1)]);
    }
}
V visibility(int id,float u,float v){
    float x=u*su,y=(v+1)*(.5f*sv);
    int i=clamp(int(x),0,su-1),j=clamp(int(y),0,sv-1);
    auto &a=exposure[id];
    return mix(mix(a[i][j],a[i+1][j],x-i),mix(a[i][j+1],a[i+1][j+1],x-i),y-j);
}
void setup(){
    for(int k=0;k<3;k++){
        const Strip &r=cloth[k];
        mesh.grid(rows,cols,[&](int i,int j){
            float u=float(i)/rows,t=u*r.spans,v=2.f*j/cols-1;
            V du=norm(r.pos(t+.002f,v)-r.pos(t-.002f,v));
            V dv=r.pos(t,v+.002f)-r.pos(t,v-.002f);
            warp[k][i][j]=du;
            return Vertex{r.pos(t,v),norm(cross(du,dv)),{u,v,float(k)}};
        });
    }
    mesh.build();
    bake();
}
V tangent(int id,float u,float v){
    float x=u*rows,y=(v+1)*(.5f*cols);
    int i=clamp(int(x),0,rows-1),j=clamp(int(y),0,cols-1);
    auto &a=warp[id];
    return norm(mix(mix(a[i][j],a[i+1][j],x-i),mix(a[i][j+1],a[i+1][j+1],x-i),y-j));
}

V satin(V p,V d,V n,V uv){
    int k=int(uv.z+.5f);
    V t=tangent(k,uv.x,uv.y);
    if(dot(n,d)>0)n=-n;
    V b=cross(n,t);
    float facing=sat(-dot(d,n));
    V vis=visibility(k,uv.x,uv.y);
    V dye=cloth[k].albedo;
    float v=uv.y*cloth[k].breadth;
    float edge=cloth[k].breadth-fabsf(v);
    float hem=sm(.022f,.016f,edge)+.8f*sm(.006f,.002f,fabsf(edge-.031f));
    float warpPhase=TAU*v/.0083f+.18f*sinf(321*uv.x+5*v);
    float weft=cosf(warpPhase);
    float phase=TAU*uv.x*cloth[k].spans*264+.4f*cosf(16*v);
    float weave=cosf(phase+weft*1.26f);
    float shine=.5f+.5f*sinf(2*phase+warpPhase*.25f);
    float piping=expf(-sq((edge-.011f)*132));
    b=norm(b);
    n=norm(n+b*(piping*(edge-.011f)*53.f+.019f*weft));
    b=cross(n,t);
    V thread=mix(dye,BRIGHT_CYAN,k==0?.041f:k==1?.143f:.050f);
    V c=dye*(.009f+.10f*fifth(1-facing));
    for(int l=0;l<3;l++){
        V ld=lights[l],h=norm(ld-d);
        float nl=dot(ld,n);
        float aniso=expf(-sq(dot(h,t)/.125f)-sq(dot(h,b)/.45f));
        float silk=expf(-sq(dot(h,t)/.061f)-sq(dot(h,b)/.62f));
        float velvet=expf(-6*sq(dot(h,n)))*sq(1-facing);
        V radiance=(l==1?mix(BRIGHT_CYAN,ACCENT,.46f):BRIGHT_CYAN);
        float intensity=(l==0?1.33f:l==1?2.11f:.71f);
        float diff=.105f*sat(nl)+.012f*sat(-nl);
        V refl=thread*((.88f*aniso+1.84f*silk)*sm(-.26f,.34f,nl)+.41f*velvet);
        c+=radiance*intensity*(vis[l]*.95f+.05f)*(dye*diff+refl);
    }
    // Long covered lantern and a softer reflector at right. The
    // satin spreads both lights along the densely woven weft.
    V high=norm(V(.65f,1.4f,.3f)-p*.14f-d);
    V side=norm(V(1.13f,-.6f,.67f)-p*.18f-d);
    float sideFill=expf(-sq(dot(side,t)*5.94f)-sq(dot(side,b)*1.84f));
    float silkFill=expf(-sq(dot(high,t)*5.04f)-sq(dot(high,b)*2.16f));
    float grad=sm(-.38f,.73f,dot(n,lights[1]));
    c+=thread*(silkFill*.52f+sideFill*.53f)*(.12f+.88f*grad)*(.35f+.65f*vis.y);
    c+=mix(FOREGROUND,ACCENT,.52f)*(.043f*sq(1-facing)*vis.y);
    if(k==1){
        V rear=norm(V(.17f,1.4f,.48f)-d);
        c+=FOREGROUND*(.85f*expf(-sq(dot(rear,t)*10.57f)-sq(dot(rear,b)*2.32f))
                    *sm(.26f,-1.6f,p.y)*(.17f+.83f*vis.x));
    }
    // Four warp floats, one binding point. Adjacent warp ends shift the
    // binding point by two picks. Keep the tighter selvedge in plain weave.
    float bind=sm(.64f,.99f,cosf(.20f*phase-.40f*warpPhase));
    float relief=sm(-.96f,-.36f,weft);
    c*=1+.12f*((relief-.72f)*(1-bind)+bind*(weave-.24f));
    c*=1+.012f*cosf(37*v+3.1f*uv.x)+.017f*cosf(419*v+.72f*uv.x);
    c*=1+.10f*weft+.034f*weave+.054f*(shine-.5f);
    c*=1+hem*(.56f+.33f*weave+.23f*cosf(phase*.5f)*weft);
    float glint=.7f*sq(sat(dot(b,lights[0])))+.56f*sq(sat(dot(-b,lights[1])));
    c+=thread*(glint*hem*(.55f+shine*.45f)+.30f*sm(.0045f,0,edge));
    if(k==0)c*=.31f+.91f*sm(-.75f,.99f,p.z);
    V edgeLight=norm(V(-.72f,.32f,-.62f)-d);
    float graze=sq(1-facing);
    float back=expf(-sq(dot(edgeLight,t)/.18f)-sq(dot(edgeLight,b)/.59f));
    c+=thread*(.42f*graze+.047f)*(back*1.89f+.24f);
    c+=thread*(.33f+.54f*hem)*expf(-sq(dot(t,norm(V(-.74f,.15f,.4f)-d))/.113f)
                                      -sq(dot(b,norm(V(-.74f,.15f,.4f)-d))/.54f));
    return c*(.049f+2.15f*expf(-sq((p.x-1.26f)*.387f)-sq(p.y*.44f))+.125f*expf(-sq((p.x+3.52f)*.61f)));
}

V sample(float x,float y,int s){
    float angle=s*2.39996323f,r=.021f*sqrtf((s+.5f)/samples);
    V lens=V(cosf(angle),sinf(angle),0)*r;
    V eye=lens+V(0,0,18),dir=norm(V((x-.172f)*6,y*6,-18)-lens*(18.f/16.68f));
    Hit h=mesh.intersect(Ray(eye,dir));
    float halo=expf(-sq((x-.36f)*2.54f)-sq(y*2.9f));
    float sweep=expf(-sq((x+.14f)*1.48f)-sq((y-.18f*x+.055f)*4.42f));
    V back=DARKER_BACKGROUND*.8f+BACKGROUND*halo*2.25f+mix(FOREGROUND,ACCENT,.25f)*(.016f*sweep);
    if(h.id<0)return back;
    V n=norm(mesh.interp(h,&Vertex::n)),uv=mesh.interp(h,&Vertex::uv);
    V p=eye+dir*h.t;
    V col=satin(p,dir,n,uv);
    return mix(col,back,.32f*sm(-1,-5,p.z));
}
}
