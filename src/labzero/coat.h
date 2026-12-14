// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The lab coat, worn open: a thin tailored shell with a cut front edge,
// notched lapels, patch pockets, a back belt and vent, pressed creases that
// deepen toward the hem, rolled sleeves and a folded collar. Below the waist
// the shell follows the `tail` direction, so the same coat hangs, floats or
// streams behind a sprint.
namespace model {
struct CoatPose {
    V tail{0,-1,0};          // skirt direction in chest space
    float flare=1,curl=0,wave=0,open=1,lift=0;
    bool pocketed[2]={false,false};
};
inline float tri(float x){x*=.15915494f;x-=floorf(x);return fabsf(x-.5f)*4-1;}
namespace tailor {
constexpr float waist=-66,length=222;
const Outline lapel={{-2,84},{14,88},{26,62},{15,48},{25,43},{3,-30},{-2,-36}};
}
// Half-width of the open front at chest height y, or at t along the skirt.
inline float frontGap(float y,float t,const CoatPose& c){
    if(y>-14)return 14+(y+14)*.4f+3*c.open;
    if(y>tailor::waist)return 14+3*c.open+14*c.open*sat((-14-y)/50);
    return 14+17*c.open+(14*c.open+12*c.flare)*t;
}
inline Hit coatShell(V p,const CoatPose& c){
    using namespace tailor;
    V q=p;float s=0;
    float tx=c.tail.x/-c.tail.y,tz=c.tail.z/-c.tail.y,stretch=1/-c.tail.y;
    if(p.y<waist){
        s=(waist-p.y)*stretch;
        float ease=s*s/(s+40);                      // the skirt leaves the waist gradually
        q.x-=tx*ease+c.curl*s*s*.001f;q.z-=tz*ease;
    }
    float t=s/length;
    float rx,rz;
    if(p.y>=waist){
        float u=sat((p.y-waist)/78);u=u*u*(3-2*u);
        rx=51+10*u;rz=67+27*u;
    }else{
        rx=51+(5+13*c.flare)*t;rz=67+(3+15*c.flare)*t;
    }
    float th=atan2f(q.z,q.x),ath=fabsf(th);
    float amp=(.018f+.085f*c.flare*t+.09f*c.wave*t)*sat(s/60);
    float fold=amp*(.62f*tri(th*5+1.1f+c.wave*t*3)+.38f*tri(th*9+.4f-c.wave*t*5));
    if(p.y>waist)fold+=.012f*tri(p.y*.21f+ath*2)*sat((60-p.y)/40)*sat((ath-.5f)*3); // waist drag lines
    float n=2.6f;
    float e=powf(powf(fabsf(q.x)/rx,n)+powf(fabsf(q.z)/rz,n),1/n);
    float d=(e-1-fold)*min(rx,rz);
    float az=fabsf(q.z);
    // raised tailoring
    float bump=0;
    if(q.x>0&&p.y>-40){
        float l=poly(lapel,az-frontGap(p.y,0,c),p.y);
        bump=max(bump,2.3f*sat(-l*2.5f));
    }
    float deg=ath*57.29578f;
    if(s>42&&s<118&&deg>28&&deg<96){               // patch pockets with a top band
        float edge=min(min(s-42,118-s),min(deg-28,96-deg)*1.1f);
        bump=max(bump,1.5f*sat(edge*2)+(s<56?.9f*sat(edge*2):0)-(fabsf(s-56)<.8f?.7f:0));
        int side=q.z>0?0:1;
        if(c.pocketed[side])bump+=7*sat(edge/9)*sat((s-46)/20);
    }
    if(q.z>0&&p.y>4&&p.y<40&&deg>24&&deg<58){       // chest pocket, near side
        float edge=min(min(p.y-4,40-p.y),min(deg-24,58-deg)*1.2f);
        bump=max(bump,1.3f*sat(edge*2));
    }
    if(deg>118&&fabsf(p.y-waist-4)<9)bump=max(bump,1.7f*sat((9-fabsf(p.y-waist-4))*2)); // back belt
    // stitched seams: side, centre back, yoke, hem
    float seam=1e9f;
    seam=min(seam,fabsf(deg-90)*.9f);
    if(q.x<0&&s<70)seam=min(seam,az);
    if(q.x<0&&p.y>waist)seam=min(seam,fabsf(p.y-52+.1f*az));
    seam=min(seam,fabsf(length-s-9));
    bump-=.55f*sat(1-seam*1.2f);
    float outer=d-1.5f-bump,inner=-d-1.3f;
    float shell=max(outer,inner);
    // shoulder slope, neck opening, hem, front edge, back vent
    shell=max(shell,p.y-(85-.15f*az));
    if(p.y>58)shell=max(shell,27-l2(q.x-3,q.z));
    float hem=length*(1+.02f*tri(th*3+.7f)*c.flare)+c.lift*t*sat(-q.x/40)*40;
    shell=max(shell,s-hem);
    if(q.x>0)shell=max(shell,frontGap(p.y,t,c)-az);
    else if(s>74)shell=max(shell,1.2f+10*c.flare*sat((s-74)/190)-az);
    return H(shell,outer>inner?CLOTH:LINING);
}
// Sleeve from the shoulder to a rolled cuff on the forearm. `rel` is the forearm frame in upper-arm space.
inline Hit sleeve(V p,const F& rel,float upper,float cuff){
    V f=rel.in(p);
    float w1=2.2f*tri(p.y*.3f+1.5f*atan2f(p.z,p.x))*sat(1-(p.y+upper)/46)*sat(.25f+p.x/22);
    float a=taper(p,upper,31,25)-w1;
    float w2=2.f*tri(f.y*.34f-1.5f*atan2f(f.z,f.x))*sat(1+f.y/40)*sat(.25f+f.x/22);
    float b=taper(f,cuff+8,25,23.5f)-w2;
    float d=min(a,b);
    float roll=fabsf(f.y+cuff-8)<8?2.4f:0;                 // the rolled band
    if(fabsf(f.y+cuff-16)<.7f)roll=1.6f;
    float outer=d-1.4f-roll,inner=-d-1.2f;
    float shell=max(max(outer,inner),-(f.y+cuff));
    return H(shell,outer>inner?CLOTH:LINING);
}
inline void coat(Rig& rig,F ch,const CoatPose& c,F upper[2],F fore[2],float cuff=62){
    V t=c.tail*(1/-c.tail.y);
    float reach=tailor::length*(1+max(fabsf(t.x),fabsf(t.z)))*.6f+110;
    rig.add(ch,{t.x*tailor::length*.45f,-130,t.z*tailor::length*.45f},{reach+60,235,reach+40},
        [c](V p){return coatShell(p,c);},.5f);
    // collar: a stand with a folded leaf, open at the throat
    rig.add(ch,{0,88,0},{52,30,52},[](V p){
        V q=p-V{2,0,0};
        float r=l2(q.x,q.z),az=fabsf(q.z);
        float rise=7*sat(-q.x/30);                               // higher at the nape
        float stand=max(fabsf(r-(27+(98-p.y)*.25f))-1.3f,max(p.y-(101+rise),80-p.y));
        float leaf=max(fabsf(r-(29.5f+(101+rise-p.y)*.8f))-1.3f,max(p.y-(102.5f+rise),(76+rise*.4f+(q.x>0?az*.25f:0))-p.y));
        float d=min(stand,leaf);
        if(q.x>0)d=max(d,18+(p.y+14)*.4f-az);
        return H(d,CLOTH);
    },.75f);
    for(int s=0;s<2;s++){
        F rel;rel.o=upper[s].in(fore[s].o);
        rel.a=upper[s].dir(fore[s].a);rel.b=upper[s].dir(fore[s].b);rel.c=upper[s].dir(fore[s].c);
        float ul=len(fore[s].o-upper[s].o);
        V mid=rel.o*.5f+rel.vec({0,-cuff*.5f,0})*.5f;
        float g=ul*.5f+cuff*.5f+40;
        rig.add(upper[s],mid,{g,g+10,g},[rel,ul,cuff](V p){return sleeve(p,rel,ul,cuff);},.8f);
    }
    // buttons on the near front edge, pens in the chest pocket
    rig.add(ch,{58,-20,16},{12,50,14},[](V p){
        float d=1e9f;
        for(float y:{8.f,-22.f,-52.f}){
            float u=sat((y-tailor::waist)/78);u=u*u*(3-2*u);
            d=min(d,chamCylX(p-V{51+10*u+1.2f,y,16.5f},3.6f,1.3f,.8f));
        }
        return H(d,GRAPH);
    });
    rig.add(ch,{52,36,40},{16,22,16},[](V p){
        Hit h=H(capsule(p,{50.5f,26,33},{51.5f,49,33},1.9f),STEEL);
        h=U(h,H(capsule(p,{48.5f,26,40},{49.5f,47,40},1.9f),GRAPH));
        h=U(h,H(capsule(p,{49.2f,47,40},{49.5f,50,40},2.f),ICEDIM));
        return h;
    });
}
}
