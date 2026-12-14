// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The robot's head: a faceted helmet cut from a side outline and a top
// outline, split into ceramic plates over a graphite skull, with recessed
// optics under a slanted brow, a graphite jaw, cheek vents, whisker studs
// and three-segment ears with pink inner panels on steel hinges.
namespace model {
inline Outline mirrored(const Outline& half){ // (x, z>=0) points from front to back
    Outline o=half;
    for(int i=half.size()-1;i>=0;i--)o.push_back({half[i].x,-half[i].y});
    return o;
}
inline float pline(const Outline& v,float x,float y){
    float d=1e18f;
    for(size_t i=0;i+1<v.size();i++){
        float ex=v[i+1].x-v[i].x,ey=v[i+1].y-v[i].y,wx=x-v[i].x,wy=y-v[i].y;
        float t=clamp((wx*ex+wy*ey)/(ex*ex+ey*ey),0.f,1.f),bx=wx-ex*t,by=wy-ey*t;
        d=min(d,bx*bx+by*by);
    }
    return sqrtf(d);
}
namespace skull {
const Outline side={{105,-17},{100,-33},{83,-46},{36,-55},{-20,-51},{-58,-30},{-70,8},{-57,43},{-18,59},{26,54},{66,22},{97,-4}};
const Outline top=mirrored({{107,7},{95,16},{62,29},{26,43},{-20,50},{-56,42},{-72,20}});
const Outline seam={{101,-24},{60,-27},{22,-34},{-6,-31},{-30,-12},{-45,18},{-42,60}};   // face plate / jaw and occiput
const Outline jaw={{106,-24},{60,-27},{22,-34},{-6,-31},{-24,-60},{40,-62},{90,-50},{108,-34}};
const Outline bridge={{58,34},{55,8},{62,-27}};                                          // muzzle plate split
constexpr float ex=22,ey=13,er=18.5f;                                                    // optic centre and bore
inline float solid(V p){return cmax(poly(side,p.x,p.y)+2,poly(top,p.x,p.z)+2,17)-2;}
inline Hit shell(V p){
    float s=solid(p);
    float az=fabsf(p.z);
    // optic bore under a brow that slants down to the nose
    float rx=p.x-ex,ry=p.y-ey;
    float brow=ry*.966f+rx*.259f-8.5f;
    float bore=max(max(l2(rx,ry)-er,brow),36-az);
    float plate=max(s,-bore);
    plate=groove(plate,pline(seam,p.x,p.y),1.15f);
    if(p.y>-27)plate=groove(plate,pline(bridge,p.x,p.y),1.f);
    // bezel groove round the optic
    plate=max(plate,min(1.1f-fabsf(max(l2(rx,ry)-er-4.5f,brow-4.5f)),az-40));
    // cheek vents
    if(p.x>-41&&p.x<-13&&az>40)for(int i=0;i<3;i++){
        float line=(p.y+9+7.5f*i)-.32f*(p.x+27);
        plate=max(plate,min(1.25f-fabsf(line),min(p.x+39,-15-p.x)));
    }
    // philtrum and mouth line
    if(p.x>84&&p.y<-19)plate=groove(plate,p.z,.9f);
    bool lower=poly(jaw,p.x,p.y)<0;
    Hit h=H(plate,lower?GRAPH:CREAM);
    // graphite skull below the plates; the seam behind the optic is lit
    float core=max(s+2.7f,-bore);
    bool lit=p.x<-22&&p.x>-47&&p.y>-16&&p.y<34&&az>30;
    h=U(h,H(core,lit?ICEDIM:GRAPH));
    // optic: steel bezel, dark lens, glowing iris
    float r=l2(rx,ry);
    float bezel=max(max(fabsf(r-16.6f)-1.9f,fabsf(az-40)-3.f),brow+1.5f);
    h=U(h,H(bezel,STEEL));
    float lens=max(sphere({rx,ry,az-24.5f},18.f),brow+1.f);
    Mat iris=r<1.7f?ICE:r<5.2f?GLASS:r<7.2f?ICEDIM:r<11.4f?ICE:GLASS;
    h=U(h,H(lens,iris));
    // nose pad
    h=U(h,H(cbox(rotZ(p-V{100.6,-11.5,0},-.45),{2.2,5.2,6.2},1.6f),PINK));
    // whisker studs
    for(int i=0;i<3;i++){
        V c{float(88-8*i),float(-21-3.5f*(i%2)),float(26+3.2f*i)};
        h=U(h,H(sphere(V{p.x,p.y,az}-c,1.9f),STEEL));
    }
    // ear bearings
    V e{p.x+36,p.y-50,az-25};
    h=U(h,H(chamCylZ(e,12.5f,9,2.5f),GRAPH));
    h=U(h,H(chamCylZ(e-V{0,0,9},6.5f,2.2f,1),STEEL));
    return h;
}
}
// One ear segment: outline in (width, length), pink inlay on the +x face.
struct Blade {Outline rim;float len;};
inline const Blade& blade(int i){
    static const Blade b[3]={
        {{{-11,0},{-20,34},{-25.5f,70},{25.5f,70},{20,34},{11,0}},70},
        {{{-25.5f,0},{-26.5f,36},{-22,71},{22,71},{26.5f,36},{25.5f,0}},71},
        {{{-22,0},{-15,38},{-8,68},{-3,75},{3,75},{8,68},{15,38},{22,0}},75}};
    return b[i];
}
inline Hit earSegment(int i,V p){
    const Blade& b=blade(i);
    float d2=poly(b.rim,p.z,p.y)+1.5f;                  // rounded outline
    float gapL=1.3f-p.y,gapH=p.y-(b.len-1.3f);         // hinge gaps
    float body=max(max(slab(d2-1.5f,p.x+1.5f,5.5f,3),gapL),i<2?gapH:-1e9f);
    float recess=max(max(d2+5.2f,-(p.x-.6f)),max(gapL-3.5f,i<2?gapH+3.5f:-1e9f));
    Hit h=H(max(body,-recess),CREAM);
    float inlay=max(max(d2+5.2f,fabsf(p.x+.3f)-1.6f),max(gapL-3.5f,i<2?gapH+3.5f:-1e9f));
    h=U(h,H(inlay,PINK));
    // graphite spine and steel hinge pin through the gap
    h=U(h,H(max(max(d2+7,fabsf(p.x+2)-2.2f),-p.y-4),GRAPH));
    if(i>0)h=U(h,H(cylZ(p-V{-2,0,0},3.1f,b.rim[0].x<0?-b.rim[0].x-3:10,1),STEEL));
    return h;
}
// tilt: back, splay: outward, twist: opening toward the side; bend: per-segment fold back.
struct EarPose {float tilt=.1f,splay=.12f,twist=.5f,bend1=.06f,bend2=.08f,out=0;};
inline void head(Rig& rig,F hd,const EarPose ear[2],float scale=1.15f){
    rig.add(hd,{14*scale,0,0},V{100,72,62}*scale,[scale](V p){Hit h=skull::shell(p*(1/scale));h.d*=scale;return h;});
    // whiskers: fine steel sensors
    for(int s=0;s<2;s++){
        float sg=s?-1:1;
        rig.add(hd,V{95,-24,36*sg}*scale,V{40,26,34}*scale,[scale,sg](V p){
            p=p*(1/scale);float d=1e9f;
            for(int i=0;i<3;i++){
                V a{float(88-8*i),float(-21-3.5f*(i%2)),sg*float(27+3.2f*i)};
                V b=a+V{float(26-9*i),float(5-9*i),sg*float(40+4*i)};
                d=min(d,capsule(p,a,b,.42f));
            }
            return H(d*scale,STEEL);
        });
    }
    for(int s=0;s<2;s++){
        float sg=s?-1:1;const EarPose& e=ear[s];
        V pivot=hd.out(V{-36,50,25*sg}*scale);
        // local y along the ear, x the open face
        V up=unit(rotX(rotZ(V{0,1,0},e.tilt),sg*e.splay)+V{0,0,sg*e.out});
        V face=rotY(V{1,0,0},-sg*e.twist);
        F f=frame(pivot,hd.vec(up),hd.vec(face));
        f.o=f.out({0,9*scale,0});
        float bend[3]={0,e.bend1,e.bend2};
        for(int i=0;i<3;i++){
            if(i){
                f.o=f.out({0,blade(i-1).len*scale,0});
                V b=axisTurn(f.b,f.c,bend[i]),a=axisTurn(f.a,f.c,bend[i]);
                f.a=a;f.b=b;
            }
            float l=blade(i).len;
            rig.add(f,V{0,l/2,0}*scale,V{12,l/2+6,32}*scale,[i,scale](V p){Hit h=earSegment(i,p*(1/scale));h.d*=scale;return h;});
        }
    }
}
inline void neck(Rig& rig,V base,V pivot,V fwd){
    F f=frame(base,pivot-base,fwd);
    float l=len(pivot-base);
    rig.add(f,{0,l/2,0},{26,l/2+16,26},[l](V p){
        float ribs=1.6f*cosf(p.y*.62f);
        Hit h=H(cylY(p-V{0,l/2,0},15.5f+ribs,l/2+10,1),RUBBER);
        h=U(h,H(chamCylY(p-V{0,l+3,0},19,5,2),GRAPH));
        for(float z:{-13.f,13.f})h=U(h,H(capsule(p,{11,-6,z},{13,l+4,z*.8f},2.6f),STEEL));
        return h;
    });
}
}
