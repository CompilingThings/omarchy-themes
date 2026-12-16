// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The factory construction kit shared by the six pictures: colours, sky, wet
// ground, steam, and builders for belts, text blocks, signs, railings, ladders,
// pipes, tanks, lamps, workers and maintenance robots. Sizes are in metres.
#pragma once
#include "mats.h"
#include "palette.h"

static const V3 BG=BACKGROUND,DBG=DARK_BACKGROUND,LBG=LIGHTER_BACKGROUND,ACC=ACCENT,BRIGHT=BRIGHT_FOREGROUND,DFG=DARK_FOREGROUND;
static const V3 STEEL=BROWN*.30f,STEEL2=mix(BROWN,DFG,.25f)*.40f,DARK=BROWN*.19f,PALE=mix(BROWN,FOREGROUND,.45f)*.5f;
static const float HPI=PI*.5f;
static const V3 UP={0,1,0};

// ---------- hooks the renderer asks for
struct Plume{V3 b;float r,h,s;V3 drift;};
static std::vector<Plume> plumes;
static float MIST_S=0,MIST_H=2.f;            // ground mist
static float (*USER_STEAM)(V3)=nullptr;
static float (*GROUND_PAINT)(V3,float)=nullptr; // painted markings, 0..1 (negative = dark marking)
static void (*USER_SURF)(const Prim&,const Hit&,V3,V3,float,Surf&)=nullptr;
static float PUDDLES=.5f,SKY_GLOW=.55f;static bool STARS=true;

static V3 sky(V3 d){
    float y=fmaxf(d.y,0);V3 c=mix(LBG*SKY_GLOW,DBG*.12f,sm(0,.45f,y));
    float cl=fbm2(d.x/(y+.12f)*1.3f+3,d.z/(y+.12f)*1.3f,5);c+=LBG*(.35f*sm(.5f,.8f,cl)*sm(.0f,.2f,y)*(1-sm(.3f,.9f,y)));
    if(STARS){V3 q=d*380.f;int i=floorf(q.x),j=floorf(q.y),k=floorf(q.z);if(h3(i,j,k)>.9985f&&y>.25f){V3 f={fr(q.x)-.5f,fr(q.y)-.5f,fr(q.z)-.5f};c+=CYAN*(.6f*sm(.3f,.0f,len(f))*h3(k,i,j));}}
    return c;
}
static float ground_y(float,float){return 0;}
static void ground_surf(V3 p,float dist,Surf&s){
    float fw=dist*.0005f;
    float jx=fabsf(fr(p.x/6.f+.5f)-.5f)*6.f,jz=fabsf(fr(p.z/6.f+.5f)-.5f)*6.f;float jd=fminf(jx,jz);
    float joint=1-sm(.012f,.02f+fw,jd);
    float pud=sm(PUDDLES-.03f,PUDDLES+.05f,fbm2(p.x*.07f+5,p.z*.07f,4));
    float dirt=fbm2(p.x*.6f,p.z*.6f,4);
    float crack=(1-sm(.0f,.006f+fw*.5f,fabsf(fbm2(p.x*.21f+9,p.z*.21f,3)-.5f)*1.6f))*sm(.56f,.68f,n2(p.x*.05f,p.z*.05f+3));
    float tyre=sm(.55f,.8f,fbm2(p.x*.12f,p.z*3.f,2))*sm(.5f,.7f,n2(p.x*.03f+8,p.z*.03f))*.3f;
    float stain=sm(.5f,.75f,fbm2(p.x*.25f+40,p.z*.25f,4));
    s.alb=mix(BROWN,BG,.5f)*(.34f+.45f*dirt)*(1-.6f*joint)*(1-.7f*crack)*(1-tyre)*(1-.3f*stain)*(.93f+.14f*n2(p.x*25.f,p.z*25.f));
    if(GROUND_PAINT){float m=GROUND_PAINT(p,fw);float wear=sm(.25f,.6f,fbm2(p.x*2.2f,p.z*2.2f,3));
        if(m>0)s.alb=mix(s.alb,PAINT*.75f,m*wear*.85f);else if(m<0)s.alb=mix(s.alb,INK*2.f,-m*wear*.85f);}
    s.refl=mixf(.06f,.8f,pud);s.rough=mixf(.035f,.0f,pud);
    if(pud<.5f&&dist<120){float a=n2(p.x*7,p.z*7)-.5f,b=n2(p.x*7+31,p.z*7+17)-.5f;s.n=norm(v3(a*.02f,1,b*.02f));}
}
static float steam(V3 p){
    float d=0;
    for(const Plume&q:plumes){float y=p.y-q.b.y;if(y<0||y>q.h)continue;float k=y/q.h;
        float cx=q.b.x+q.drift.x*k*k,cz=q.b.z+q.drift.z*k*k;float r=q.r*(1+2.2f*k);
        float dx=p.x-cx,dz=p.z-cz;float g=(dx*dx+dz*dz)/(r*r);if(g>4)continue;
        float n=fbm3(v3(p.x*.2f,p.y*.13f-q.b.x,p.z*.2f)*(3.f/fmaxf(q.r,3.f)+.35f),3);
        d+=q.s*expf(-g*1.4f)*sm(.25f,.7f,n)*sm(0,.06f,k)*(1-k)*(1-k);}
    if(MIST_S>0&&p.y<MIST_H*5){float n=fbm3(v3(p.x*.09f,p.y*.3f,p.z*.09f),3);d+=MIST_S*expf(-fmaxf(p.y,0)/MIST_H)*sm(.3f,.7f,n);}
    if(USER_STEAM)d+=USER_STEAM(p);
    return d;
}
static void plume(V3 base,float r,float h,float s,V3 drift=v3(-6,0,3)){plumes.push_back({base,r,h,s,drift});HAS_STEAM=true;}
static void post_pixel(V3&,float,float){}
enum {M_PIT=M_USER,M_CLOCK,M_SCENE};
static float CLOCK_HOUR=4,CLOCK_MIN=0,CLOCK_GLOW=5.5f;
static void surface(const Prim&pr,const Hit&h,V3 p,V3 rd,float dist,Surf&s){
    if(pr.mat<M_USER){std_surface(pr,h,p,rd,dist,s);return;}
    float fw=dist*.0005f;
    if(pr.mat==M_PIT){ // inside wall of the pit: h.lp.y = depth below the rim
        float dep=h.lp.y,u=h.lp.x,R=pr.h.x;float ang=u/R;
        float pw=2*PI*R/24,ph=3.f;float su=fabsf(fr(u/pw+.5f)-.5f)*pw,sv=fabsf(fr(dep/ph+.5f)-.5f)*ph;float sd=fminf(su,sv);
        float seam=1-sm(.012f,.02f+fw,sd);float rib=1-sm(.07f,.09f+fw,fabsf(fr(u/pw)-.5f)*pw);
        float streak=sm(.3f,.75f,fbm2(u*1.6f,dep*.12f,4));float tone=.75f+.5f*h2(int(floorf(u/pw+.5f)),int(floorf(dep/ph+.5f)));
        float riv=0;if(fw<.02f){float d=sqrtf(sq(sd-.07f)+sq((fr((su<sv?dep:u)/.25f)-.5f)*.25f));riv=1-sm(.016f,.022f,d);}
        s.alb=pr.col*tone*(1-.55f*streak)*(1-.7f*seam)*(1+.35f*rib)*(1+.8f*riv)*(.9f+.2f*n2(u*30.f,dep*30.f));s.refl=.1f*(1-streak);s.rough=.3f;
        float rd_=fr((dep-2.2f)/6.f+.5f)-.5f;int ri=int(floorf((dep-2.2f)/6.f+.5f));
        if(fabsf(rd_)*6.f<.09f&&dep>1){int sg=int(floorf((ang+PI)/(2*PI)*36));bool on=h2(sg,ri)>.2f&&fr((ang+PI)/(2*PI)*36)>.08f;s.emis=ACC*((on?2.6f:.06f)*expf(-dep/40.f));s.alb=s.alb*.3f;}
        else if(fabsf(rd_)*6.f<.2f&&dep>1)s.alb=s.alb*.5f;
        if(dep<.5f){float k=fr((u+dep)/.5f);s.alb=mix(INK*1.5f,PAINT,k<.5f?1.f:0.f)*(.8f+.3f*n2(u*20,dep*20));} // warning band at the lip
        // ladder painted by its rungs
        float lu=fabsf(u-R*1.1f);if(lu<.26f&&dep>.5f){float rail=fabsf(lu-.22f)<.025f?1.f:0.f;float rung=fabsf(fr(dep/.3f)-.5f)<.07f?1.f:0.f;if(rail>0||rung>0)s.alb=PALE*1.2f;}
        return;
    }
    if(pr.mat==M_CLOCK){
        s.alb=BG*.2f;if(h.face!=1){s.alb=STEEL*(.8f+.4f*n2(h.lp.x*8,h.lp.y*30));s.refl=.2f;s.rough=.3f;return;}
        float x=-h.lp.x,y=h.lp.z;float R=pr.h.x;float r=sqrtf(x*x+y*y)/R;float ang=atan2f(x,y); // 0 = up
        float tick=0;
        float a12=fr(ang/(2*PI)*12+.5f)-.5f;if(r>.80f&&r<.92f&&fabsf(a12)*r<.065f)tick=1;
        float a60=fr(ang/(2*PI)*60+.5f)-.5f;if(r>.88f&&r<.92f&&fabsf(a60)*r<.1f)tick=1;
        // numerals 1..12, own 5x7 font
        {int k=int(floorf(ang/(2*PI)*12+.5f));k=((k%12)+12)%12;int num=k==0?12:k;float ca=k*2*PI/12;float cxn=sinf(ca)*.66f*R,cyn=cosf(ca)*.66f*R;
         char b[3];int n=snprintf(b,3,"%d",num);float cell=R*.021f;float gx=(x-cxn)/cell+(n*6-1)*.5f,gy=(cyn-y)/cell+3.5f;
         if(gx>=0&&gy>=0&&gy<7&&gx<n*6)tick=fmaxf(tick,text_mask(b,n,gx,gy/7.f));}
        auto hand=[&](float ha,float l,float w,float tail){float cs=cosf(ha),sn=sinf(ha);float al=(x*sn+y*cs)/R,pe=(x*cs-y*sn)/R;float ww=w*(1-.55f*sat(al/l));return (al>-tail&&al<l&&fabsf(pe)<ww)?1.f:0.f;};
        float hd=fmaxf(hand(2*PI*((CLOCK_HOUR+CLOCK_MIN/60.f)/12),.5f,.04f,.12f),hand(2*PI*CLOCK_MIN/60.f,.78f,.026f,.16f));if(r<.055f)hd=1;
        float rim=r>.955f?1.f:0.f;float ringl=(r>.935f&&r<.945f)?1.f:0.f;
        // the works behind the frosted glass: faint shadows of gear wheels
        float sh=0;{static const float G[5][4]={{-.27f,-.22f,.30f,26},{.24f,-.33f,.19f,16},{.13f,.23f,.27f,22},{-.31f,.30f,.15f,12},{.40f,.02f,.12f,10}};
            for(int k=0;k<5;k++){float gx=x/R-G[k][0],gy=y/R-G[k][1];float d=sqrtf(gx*gx+gy*gy),a=atan2f(gy,gx)+k;float rr=G[k][2]*(1+.07f*(sinf(a*G[k][3])>0?1.f:-1.f));
                if(d<rr){bool rimg=d>G[k][2]*.72f,hub=d<G[k][2]*.22f,spoke=fabsf(fr(a/(2*PI)*5)-.5f)<.07f/fmaxf(d/G[k][2],.2f)*.5f;if(rimg||hub||spoke)sh=fmaxf(sh,.5f+.5f*(k&1));}}}
        float track=(r>.74f&&r<.748f)?1.f:0.f;
        float g=(1-.94f*fmaxf(fmaxf(tick,hd),fmaxf(ringl,track)))*(1-.12f*sh)*(1-.85f*rim)*(.86f+.22f*fbm2(x*.5f,y*.5f,3))*(1-.25f*sm(.2f,1.f,r));
        s.emis=mix(CYAN,BRIGHT,.6f)*(g*CLOCK_GLOW);if(rim>0){s.alb=STEEL*1.2f;s.refl=.2f;}return;
    }
    if(USER_SURF)USER_SURF(pr,h,p,rd,dist,s);
}
static void kit_init(){
    GLOW_A=ACC;GLOW_B=BRIGHT;GLOW_C=DFG;WHITE_TINT=BRIGHT;INK=DARKER_BACKGROUND*.35f;PAINT=mix(CYAN,BRIGHT,.3f)*.7f;
    LIGHT_CUT=.05f;AMB_SKY=LBG*.10f;AMB_GND=BG*.04f;
    FOG_S=.004f;FOG_H=32;FOG_G=.55f;FOG_ALB=mix(ACC,BRIGHT,.4f);FOG_AMB=LBG*.2f;T_FAR=2500;AO_DIST=4;VOL_STEPS=8;VOL_FAR=300;
}

// ---------- small parts
static int boxF(V3 c,V3 h,V3 U,V3 V,V3 W){Prim p=base();p.type=BOX;p.c=c;p.h=h;p.U=U;p.Vv=V;p.Wv=W;prims.push_back(p);return prims.size()-1;}
// box that sits on a wall at c, the wall facing along n (level); half width, height, depth
static int wbox(V3 c,V3 n,float hw,float hh,float hd){return boxF(c+n*hd,v3(hw,hh,hd),cross(UP,n),UP,n);}
static inline V3 wright(V3 n){return cross(n,UP);} // to the viewer's right when looking at a wall that faces n
static inline V3 perp(V3 a){return norm(cross(a,fabsf(a.y)>.9f?v3(1,0,0):UP));}
static void glow(V3 col){pen(M_GLOW,BG);penEmis=col;}
static void bolts(V3 c,V3 ax,float r,int n,float br=.016f){V3 e1=perp(ax),e2=cross(ax,e1);for(int i=0;i<n;i++){float a=(i+.5f)*2*PI/n;V3 q=c+e1*(cosf(a)*r)+e2*(sinf(a)*r);cyl(q-ax*.02f,q+ax*.02f,br);}}
static void ring(V3 c,V3 ax,float r,float tr,int n=20){ax=norm(ax);V3 e1=perp(ax),e2=cross(ax,e1);V3 prev=c+e1*r;for(int i=1;i<=n;i++){float a=i*2*PI/n;V3 q=c+e1*(cosf(a)*r)+e2*(sinf(a)*r);cyl(prev,q,tr);sph(q,tr);prev=q;}}
static void flange(V3 c,V3 ax,float r){cyl(c-ax*.03f,c+ax*.03f,r*1.4f);if(r>=.09f)bolts(c,ax,r*1.22f,r>.2f?12:8,fminf(.022f,r*.11f));}
static void pipe(V3 a,V3 b,float r,float every=4.f){
    cyl(a,b,r);V3 d=b-a;float L=len(d);d=d/L;for(float t=every*.5f;t<L-.2f;t+=every)flange(a+d*t,d,r);
}
static void pipe_run(std::initializer_list<V3> pts,float r,float every=4.f){const V3*p=pts.begin();for(size_t i=0;i+1<pts.size();i++){pipe(p[i],p[i+1],r,every);if(i)sph(p[i],r*1.03f);}}
static void valve(V3 c,V3 stem,float r=.16f){
    V3 km=penCol;sph(c,r*.75f);cyl(c,c+stem*(r*2.2f),r*.16f);V3 w=c+stem*(r*2.2f);
    penCol=PALE;ring(w,stem,r,r*.13f,14);V3 e1=perp(stem),e2=cross(stem,e1);for(int i=0;i<3;i++){float a=i*2*PI/3;V3 q=e1*cosf(a)+e2*sinf(a);cyl(w,w+q*r,r*.09f);}sph(w,r*.2f);penCol=km;
}
// H-section post with a bolted foot
static void column(V3 p,float h,float w=.11f,float yaw=0){
    boxY(p+v3(0,h*.5f,0),v3(.012f,h*.5f,w),yaw);V3 r={cosf(yaw),0,sinf(yaw)},f={-sinf(yaw),0,cosf(yaw)};
    for(int s=-1;s<=1;s+=2)boxY(p+f*(s*w)+v3(0,h*.5f,0),v3(w*.8f,h*.5f,.012f),yaw);
    boxY(p+v3(0,.012f,0),v3(w*1.7f,.012f,w*1.7f),yaw);for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2){V3 q=p+r*(a*w*1.3f)+f*(b*w*1.3f);cyl(q,q+v3(0,.05f,0),.018f);}
}
static void ibeam(V3 a,V3 b,float hh,float w){beam(a,b,hh,.01f);beam(a+v3(0,hh,0),b+v3(0,hh,0),.012f,w);beam(a-v3(0,hh,0),b-v3(0,hh,0),.012f,w);}
static void railing(V3 a,V3 b,float h=1.1f,bool toe=true){
    V3 d=b-a;float L=len(d);int n=std::max(1,int(L/1.5f+.5f));V3 u=d/L;V3 km=penCol;int kmat=penMat;
    for(int i=0;i<=n;i++){V3 p=a+d*(float(i)/n);cyl(p,p+v3(0,h,0),.022f);cyl(p,p+v3(0,.012f,0),.06f);sph(p+v3(0,h,0),.03f);}
    cyl(a+v3(0,h,0),b+v3(0,h,0),.027f);cyl(a+v3(0,h*.62f,0),b+v3(0,h*.62f,0),.018f);cyl(a+v3(0,h*.3f,0),b+v3(0,h*.3f,0),.018f);
    if(toe){pen(M_PLAIN,km*.9f,.1f);beam(a+v3(0,.06f,0),b+v3(0,.06f,0),.06f,.005f);}penCol=km;penMat=kmat;(void)u;
}
// ladder on a wall: base at the foot, side = along the rungs, out = away from the wall
static void ladder(V3 base,float hgt,V3 side,V3 out={0,0,0},bool cage=false){
    V3 a=base-side*.22f+out*.18f,b=base+side*.22f+out*.18f;cyl(a,a+v3(0,hgt+1.f,0),.025f);cyl(b,b+v3(0,hgt+1.f,0),.025f);
    for(float y=.3f;y<hgt;y+=.3f)cyl(a+v3(0,y,0),b+v3(0,y,0),.014f);
    for(float y=1.5f;y<hgt;y+=3.f){cyl(a+v3(0,y,0),a+v3(0,y,0)-out*.18f,.014f);cyl(b+v3(0,y,0),b+v3(0,y,0)-out*.18f,.014f);}
    if(cage&&dot(out,out)>.5f&&hgt>4){for(float y=2.4f;y<hgt+.9f;y+=.9f){V3 c=base+out*.18f+v3(0,y,0);V3 prev=c-side*.34f;for(int i=1;i<=8;i++){float t=i*PI/8;V3 q=c-side*(.34f*cosf(t))+out*(.62f*sinf(t));cyl(prev,q,.011f);prev=q;}}
        for(int i=1;i<8;i+=2){float t=i*PI/8;V3 q=base+out*.18f-side*(.34f*cosf(t))+out*(.62f*sinf(t));cyl(q+v3(0,2.4f,0),q+v3(0,hgt+.6f,0),.01f);}}
}
static void cable_tray(V3 a,V3 b,float w=.36f,int nc=5){
    V3 d=b-a;float L=len(d);V3 u=d/L,s=norm(cross(u,UP));V3 kc=penCol;
    for(int k=-1;k<=1;k+=2)beam(a+s*(k*w*.5f)+v3(0,.04f,0),b+s*(k*w*.5f)+v3(0,.04f,0),.04f,.004f);
    for(float t=.15f;t<L;t+=.3f)cyl(a+u*t-s*(w*.5f),a+u*t+s*(w*.5f),.008f);
    for(int i=0;i<nc;i++){float o=((i+.5f)/nc-.5f)*w*.8f;float r=.012f+.012f*h1(penSeed+i);penCol=i%3==0?PALE*.7f:INK*3.f;cyl(a+s*o+v3(0,.01f+r,0),b+s*o+v3(0,.01f+r,0),r);}
    penCol=kc;
}
// junction box on a wall
static void jbox(V3 c,V3 n,float hw,float hh,float hd=.09f,int led=2,const char*label=nullptr){
    V3 r=wright(n);pen(M_PANEL,STEEL*1.2f,.15f,.35f);penPar=3;wbox(c,n,hw,hh,hd);
    pen(M_PLAIN,STEEL*1.5f,.15f);wbox(c+n*(hd*2),n,hw*.9f,hh*.9f,.006f);   // door
    pen(M_PLAIN,PALE,.3f,.2f);wbox(c+n*(hd*2+.012f)+r*(hw*.7f),n,.012f,.05f,.012f); // handle
    for(int i=0;i<led;i++){glow((i?ACC:BRIGHT)*6.f);wbox(c+n*(hd*2+.012f)-r*(hw*.6f-i*.05f)+v3(0,hh*.65f,0),n,.012f,.012f,.006f);}
    if(label){pen(M_LABEL,PALE*1.3f);penPar=str_id(label);wbox(c+n*(hd*2+.012f)+v3(0,hh*.2f,0),n,hw*.55f,fminf(.05f,hh*.2f),.003f);}
    pen(M_PLAIN,DARK*1.2f,.2f);cyl(c+n*hd-v3(0,hh,0),c+n*hd-v3(0,hh+.5f+.8f*h1(penSeed),0),.018f);cyl(c+n*hd-v3(0,hh,0)+r*.05f,c+n*hd-v3(0,hh+.9f,0)+r*.05f,.014f);
}
static void vent(V3 c,V3 n,float hw,float hh){pen(M_LOUVRE,STEEL*1.3f,.1f);penPar=.06f;wbox(c,n,hw,hh,.04f);}
static void plate(V3 c,V3 n,const char*txt,float hw,float hh){pen(M_LABEL,PALE*1.4f);penPar=str_id(txt);wbox(c,n,hw,hh,.005f);}
static void hazard(V3 c,V3 n,float hw,float hh,float sw=.12f){pen(M_HAZ,PAINT);penPar=sw;wbox(c,n,hw,hh,.006f);}
static void screen(V3 c,V3 n,float hw,float hh,V3 col,float lit=1){
    pen(M_SCREEN,STEEL*1.3f);penEmis=col*4.f;wbox(c,n,hw,hh,.03f);
    if(lit>0)lamp(c+n*.5f,col*(hw*hh*14.f*lit),n,-.1f,.6f,0,hw*.5f);
}
// caged bulkhead lamp on a wall
static void wall_lamp(V3 c,V3 n,V3 col,float inten){
    V3 r=wright(n);pen(M_PLAIN,DARK,.2f);wbox(c,n,.09f,.13f,.03f);glow(col*22.f);boxF(c+n*.09f,v3(.06f,.1f,.05f),cross(UP,n),UP,n);
    pen(M_PLAIN,DARK*1.3f,.2f);for(int i=-1;i<=1;i++){cyl(c+n*.15f+r*(i*.045f)-v3(0,.11f,0),c+n*.15f+r*(i*.045f)+v3(0,.11f,0),.005f);}
    for(float y:{-.11f,0.f,.11f})cyl(c+n*.15f-r*.07f+v3(0,y,0),c+n*.15f+r*.07f+v3(0,y,0),.005f);
    wbox(c+v3(0,.14f,0),n,.11f,.012f,.11f); // hood
    lamp(c+n*.32f-v3(0,.05f,0),col*inten,norm(n-v3(0,.9f,0)),-.2f,.6f,0,.08f);
}
// strip light from a to b
static void tube_light(V3 a,V3 b,V3 col,float inten,V3 down={0,-1,0}){
    V3 d=b-a;float L=len(d);pen(M_PLAIN,DARK,.2f);V3 s=norm(cross(d,down));
    V3 m=(a+b)*.5f;boxF(m-down*.035f,v3(L*.5f+.03f,.02f,.06f),d/L,down,s);
    glow(col*16.f);cyl(a,b,.022f);int n=std::max(1,int(L/1.6f+.5f));
    for(int i=0;i<n;i++)lamp(a+d*((i+.5f)/n)+down*.12f,col*(inten/n),down,-.1f,.5f,0,L/n*.3f);
}
static void pole_lamp(V3 p,float h,V3 arm,V3 col,float inten){
    pen(M_PLAIN,DARK*1.3f,.2f,.3f);rcone(p,p+v3(0,h,0),.10f,.06f);cyl(p,p+v3(0,.5f,0),.15f);cyl(p,p+v3(0,.03f,0),.24f);bolts(p+v3(0,.03f,0),UP,.2f,6);
    V3 top=p+v3(0,h,0);V3 e=top+arm;cyl(top,e,.04f);sph(top,.06f);
    V3 an=norm(v3(arm.x,0,arm.z));pen(M_PLAIN,DARK,.2f);boxF(e+an*.2f,v3(.14f,.05f,.34f),cross(UP,an),UP,an);
    glow(col*28.f);boxF(e+an*.2f-v3(0,.055f,0),v3(.11f,.012f,.28f),cross(UP,an),UP,an);
    lamp(e+an*.2f-v3(0,.3f,0),col*inten,v3(arm.x*.08f,-1,arm.z*.08f),.25f,.8f,0,.2f);
}
// warning beacon on a short stem
static void beacon(V3 p,V3 col,float inten,float stem=.25f){
    pen(M_PLAIN,DARK*1.2f,.2f);cyl(p,p+v3(0,stem,0),.02f);cyl(p+v3(0,stem,0),p+v3(0,stem+.04f,0),.06f);
    glow(col*30.f);cyl(p+v3(0,stem+.04f,0),p+v3(0,stem+.13f,0),.045f);sph(p+v3(0,stem+.13f,0),.045f);
    pen(M_PLAIN,DARK,.2f);for(int i=0;i<4;i++){float a=i*HPI;cyl(p+v3(cosf(a)*.055f,stem+.04f,sinf(a)*.055f),p+v3(cosf(a)*.03f,stem+.2f,sinf(a)*.03f),.004f);}
    if(inten>0)lamp(p+v3(0,stem+.35f,0),col*inten,v3(0,-1,0),-2,-2,0,.12f);
}
// dot-matrix sign. yaw turns it; hang>0 = hung on rods of that length, hang<0 = on stub legs
static void sign(V3 c,float hw,float hh,const char*txt,float yaw,V3 col,float glw,float hang=0){
    pen(M_SIGN,DBG*.25f,.1f,.3f);penPar=str_id(txt);penEmis=col*glw;boxY(c,v3(hw,hh,.10f),yaw);
    V3 n={-sinf(yaw),0,cosf(yaw)};if(dot(n,cam.pos-c)<0)n=-n;V3 r={cosf(yaw),0,sinf(yaw)};
    lamp(c+n*1.6f,col*(glw*hw*hh*1.1f),n,-.1f,.5f,0,hw*.5f);
    pen(M_PLAIN,DARK,.2f);boxY(c-n*.16f,v3(hw*.92f,hh*.85f,.06f),yaw);
    for(int s=-1;s<=1;s+=2){V3 q=c+r*(s*hw*.8f)-n*.12f;if(hang>0)cyl(q+v3(0,hh,0),q+v3(0,hh+hang,0),.03f);else if(hang<0)cyl(q-v3(0,hh,0),q-v3(0,hh-hang,0),.05f);}
    pen(M_PLAIN,DARK,.2f);cyl(c-n*.2f-r*(hw*.5f),c-n*.2f-r*(hw*.5f)-v3(0,hh+.4f,0),.02f); // feed cable
}
// a block of text. base = centre of its underside; returns the first primitive index
static size_t crate(V3 base_,V3 sz,float yaw,float glw,V3 tint,bool lit=true){
    size_t i0=prims.size();pen(M_CRATE,DFG*.5f,.12f,.1f);penEmis=tint*glw;boxY(base_+v3(0,sz.y*.5f,0),sz*.5f,yaw);
    if(lit&&glw>.3f)lamp(base_+v3(0,sz.y+.25f,0),tint*(glw*3.6f*sz.x*sz.z),v3(0,-1,0),-2,-2,0,.3f);
    return i0;
}
// a tumbling block: centre, size, turn axis and angle
static void crate_tumble(V3 c,V3 sz,V3 ax,float ang,float glw,V3 tint,bool lit=true){
    size_t i0=prims.size();pen(M_CRATE,DFG*.5f,.12f,.1f);penEmis=tint*glw;box(c,sz*.5f);rotA(i0,c,ax,ang);
    if(lit&&glw>.3f)lamp(c+v3(0,sz.y*.9f,0),tint*(glw*3.6f*sz.x*sz.z),v3(0,-1,0),-2,-2,0,.3f);
}
// catwalk with grating, stringers, railings; legs down to the ground if asked
static void catwalk(V3 a,V3 b,float w,bool legs=true,int rails=3){
    V3 d=norm(b-a);V3 side=norm(cross(d,UP))*(w*.5f);
    pen(M_GRATE,STEEL*1.2f,.15f,.3f);beam(a-v3(0,.02f,0),b-v3(0,.02f,0),.02f,w*.5f);
    pen(M_PLAIN,STEEL,.2f,.3f);beam(a+side-v3(0,.12f,0),b+side-v3(0,.12f,0),.10f,.02f);beam(a-side-v3(0,.12f,0),b-side-v3(0,.12f,0),.10f,.02f);
    float L=len(b-a);for(float t=.6f;t<L;t+=1.2f)beam(a+d*t-side-v3(0,.1f,0),a+d*t+side-v3(0,.1f,0),.04f,.02f);
    pen(M_PLAIN,STEEL*1.1f,.2f,.3f);if(rails&1)railing(a+side*.96f,b+side*.96f);if(rails&2)railing(a-side*.96f,b-side*.96f);
    if(legs)for(float t=0;t<=L+.01f;t+=6){V3 p=a+d*fminf(t,L);if(p.y>1){pen(M_PLAIN,STEEL,.2f);column(v3(p.x+side.x,0,p.z+side.z),p.y-.2f,.07f);column(v3(p.x-side.x,0,p.z-side.z),p.y-.2f,.07f);
        cyl(v3(p.x+side.x,p.y*.35f,p.z+side.z),p-side-v3(0,.25f,0),.025f);}}
}
static void stairs(V3 a,V3 b,float w){ // a = foot, b = top landing edge
    V3 d=b-a;V3 f=norm(v3(d.x,0,d.z));V3 side=norm(cross(f,UP))*(w*.5f);int n=std::max(2,int(d.y/.19f));
    pen(M_GRATE,STEEL*1.2f,.15f);for(int i=1;i<=n;i++){V3 p=a+d*(float(i)/n);beam(p-side-f*.13f,p+side-f*.13f,.015f,.13f);}
    pen(M_PLAIN,STEEL,.2f);beam(a+side,b+side,.10f,.012f);beam(a-side,b-side,.10f,.012f);
    pen(M_PLAIN,STEEL*1.1f,.2f);railing(a+side,b+side,1.05f,false);railing(a-side,b-side,1.05f,false);
}
// electric motor along ax
static void motor(V3 c,V3 ax,float r,float L){
    ax=norm(ax);pen(M_PLAIN,STEEL2,.2f,.3f);cyl(c-ax*(L*.5f),c+ax*(L*.5f),r);
    for(float t=-L*.38f;t<L*.4f;t+=L*.075f)cyl(c+ax*t,c+ax*(t+L*.03f),r*1.08f);
    pen(M_PLAIN,STEEL*1.3f,.2f);cyl(c+ax*(L*.5f),c+ax*(L*.5f+.05f),r*.9f);cyl(c-ax*(L*.5f+.12f),c-ax*(L*.5f),r*1.02f);
    pen(M_PLAIN,PALE,.4f,.15f);cyl(c+ax*(L*.5f),c+ax*(L*.5f+.25f),r*.2f);
    V3 s=perp(ax);pen(M_PANEL,STEEL*1.2f,.15f);penPar=5;boxF(c+UP*(r+.05f),v3(L*.18f,.06f,r*.5f),ax,UP,cross(ax,UP));
    pen(M_PLAIN,INK*3.f,.1f);cyl(c+UP*(r+.05f)-ax*(L*.18f),c+UP*(r+.05f)-ax*(L*.18f+.1f),.02f);cyl(c+UP*(r+.05f)-ax*(L*.28f),c-UP*(r+.3f)-ax*(L*.32f),.014f);
    pen(M_PLAIN,PALE,.4f,.2f);bolts(c+ax*(L*.5f+.05f),ax,r*.7f,6,.012f);
    pen(M_PLAIN,DARK,.2f);boxF(c-UP*(r+.02f),v3(L*.4f,.03f,r*1.1f),ax,UP,cross(ax,UP));(void)s;
}
// conveyor from a to b (top surface): frame, legs, guide rails, bearing stubs, lit edge strips
static void belt(V3 a,V3 b,float w,int detail,float lit=1){
    V3 d=b-a;float L=len(d);V3 u=d/L;V3 side=norm(cross(u,UP));
    pen(M_BELT,v3(.016f,.02f,.026f),.08f,.3f);beam(a-v3(0,.03f,0),b-v3(0,.03f,0),.03f,w*.5f);
    if(detail){pen(M_PLAIN,v3(.012f,.015f,.02f),.03f,.5f);beam(a-v3(0,.42f,0),b-v3(0,.42f,0),.012f,w*.46f);}
    pen(M_PANEL,STEEL*1.1f,.25f,.3f);penPar=1.2f;
    for(int s=-1;s<=1;s+=2){V3 o=side*(s*(w*.5f+.07f));beam(a+o-v3(0,.2f,0),b+o-v3(0,.2f,0),.2f,.035f);}
    if(lit>0){glow(ACC*(2.6f*lit));for(int s=-1;s<=1;s+=2){V3 o=side*(s*(w*.5f+.112f));beam(a+o-v3(0,.05f,0),b+o-v3(0,.05f,0),.014f,.008f);}}
    pen(M_PLAIN,STEEL*.9f,.15f,.3f);
    int nt=std::max(1,int(L/5.f));
    for(int i=0;i<=nt;i++){V3 p=a+d*(float(i)/nt);if(p.y<.9f)continue;
        for(int s=-1;s<=1;s+=2){V3 o=side*(s*(w*.5f+.07f));V3 ft=v3(p.x+o.x*1.2f,0,p.z+o.z*1.2f);
            if(detail)column(ft,p.y-.4f,.05f,atan2f(side.z,side.x));else cyl(ft,p+o-v3(0,.4f,0),.06f);}
        V3 o=side*(w*.5f+.07f);cyl(p-o*1.2f-v3(0,.55f,0),p+o*1.2f-v3(0,.55f,0),.04f);
        if(detail&&p.y>1.6f){cyl(v3(p.x-o.x*1.2f,.25f,p.z-o.z*1.2f),p+o*1.2f-v3(0,.6f,0),.022f);cyl(v3(p.x+o.x*1.2f,.25f,p.z+o.z*1.2f),p-o*1.2f-v3(0,.6f,0),.022f);}
    }
    if(detail){
        pen(M_PLAIN,PALE*.8f,.4f,.15f);for(float t=.45f;t<L;t+=.9f)for(int s=-1;s<=1;s+=2){V3 p=a+u*t-v3(0,.12f,0)+side*(s*(w*.5f+.105f));cyl(p,p+side*(s*.035f),.045f);cyl(p,p+side*(s*.055f),.018f);}
        pen(M_PLAIN,PALE*.7f,.3f,.2f);for(int s=-1;s<=1;s+=2){V3 o=side*(s*(w*.5f-.02f));cyl(a+o+v3(0,.22f,0),b+o+v3(0,.22f,0),.016f);for(float t=.3f;t<L;t+=1.8f){V3 p=a+u*t+side*(s*(w*.5f+.07f));cyl(p,p+v3(0,.22f,0)-side*(s*.09f),.012f);}}
        pen(M_PLAIN,INK*3.f,.1f);cyl(a+side*(w*.5f+.12f)-v3(0,.34f,0),b+side*(w*.5f+.12f)-v3(0,.34f,0),.016f);
        for(float t=2;t<L;t+=4){glow((h1(penSeed)<.8f?CYAN:BRIGHT)*5.f);V3 p=a+u*t+side*(w*.5f+.112f)-v3(0,.25f,0);boxF(p,v3(.03f,.03f,.012f),u,UP,side);}
        pen(M_PLAIN,PALE*.6f,.3f,.2f);for(V3 e:{a,b}){cyl(e-side*(w*.5f+.04f)-v3(0,.2f,0),e+side*(w*.5f+.04f)-v3(0,.2f,0),.19f);}
    }
}
static void stack(V3 p,float r,float h,float pl){
    pen(M_TANK,STEEL,.1f,.4f);penPar=5;cyl(p,p+v3(0,h,0),r);cyl(p+v3(0,h,0),p+v3(0,h+.5f,0),r*1.12f);cyl(p,p+v3(0,2.5f,0),r*1.3f);
    glow(CYAN*14);for(int i=0;i<3;i++){float a=i*2.1f;sph(p+v3(cosf(a)*r*1.15f,h+.9f,sinf(a)*r*1.15f),.14f);}
    for(float f:{.55f,.8f}){glow(ACC*7);for(int i=0;i<4;i++){float a=i*HPI+.4f;sph(p+v3(cosf(a)*(r+.08f),h*f,sinf(a)*(r+.08f)),.1f);}}
    pen(M_PLAIN,DARK*1.3f);ladder(p+v3(r,0,0),h,v3(0,0,1),v3(1,0,0),h<40);
    if(pl>0)plume(p+v3(0,h,0),r*1.6f,h*.9f+25,pl);
}
// storage tank with dome, banded shell, caged ladder, top rail, level gauge, manhole
static void tank(V3 p,float r,float h,int detail=0,V3 front={0,0,-1}){
    pen(M_TANK,PALE*.8f,.15f,.3f);penPar=2.6f;cyl(p,p+v3(0,h,0),r);cyl(p,p+v3(0,.35f,0),r*1.03f);
    pen(M_TANK,STEEL,.1f);penPar=50;dome(p+v3(0,h,0),v3(r,r*.32f,r));cyl(p+v3(0,h-.08f,0),p+v3(0,h+.04f,0),r*1.015f);
    V3 sd=cross(UP,front);
    pen(M_PLAIN,DARK*1.2f,.2f);ladder(p+front*r,h,sd,front,detail>0);
    for(int i=0;i<12;i++){float a=i*2*PI/12;cyl(p+v3(cosf(a)*r,h,sinf(a)*r),p+v3(cosf(a)*r,h+1.f,sinf(a)*r),.025f);}
    if(detail){ring(p+v3(0,h+1.f,0),UP,r,.025f,32);ring(p+v3(0,h+.55f,0),UP,r,.018f,32);}
    glow(CYAN*8);boxF(p+front*(r+.03f)+sd*.9f+v3(0,h*.6f,0),v3(.4f,.05f,.03f),sd,UP,front);
    if(detail){
        V3 g=p+front*(r+.04f)-sd*1.1f; // level gauge
        pen(M_PLAIN,DARK,.2f);boxF(g+v3(0,h*.45f,0),v3(.06f,h*.3f,.03f),sd,UP,front);
        int n=int(h*.6f/.22f);for(int i=0;i<n;i++){glow((i<n*.62f?ACC:DFG*.15f)*5.f);boxF(g+front*.035f+v3(0,h*.15f+.11f+i*.22f,0),v3(.035f,.07f,.006f),sd,UP,front);}
        pen(M_PLAIN,STEEL2,.2f,.3f);V3 m=p+front*r+sd*2.2f*fminf(1.f,r/3.f)+v3(0,1.3f,0);V3 mn=norm(m-p-v3(0,1.3f,0));m=p+v3(0,1.3f,0)+mn*r; // manhole
        cyl(m-mn*.1f,m+mn*.12f,.36f);pen(M_PLAIN,PALE*.8f,.3f);cyl(m+mn*.12f,m+mn*.15f,.4f);bolts(m+mn*.15f,mn,.34f,12,.02f);
    }
}
static void shed(V3 c,V3 hsz,float lit,int seed){ // far factory building with window bands
    penSeed=seed*131;pen(M_WINDOWS,mix(BROWN,BG,.4f)*.45f,.05f,.5f);penPar=lit;penEmis={1.8f,0,0};box(c+v3(0,hsz.y,0),hsz);
    pen(M_PANEL,BROWN*.25f,.1f);penPar=2;box(c+v3(0,2*hsz.y+.3f,0),v3(hsz.x+.3f,.3f,hsz.z+.3f));
    Rng r{(uint32_t)seed*977u+5};
    for(int i=0;i<3+int(hsz.x*.3f);i++){float x=(r.f()-.5f)*1.7f*hsz.x,z=(r.f()-.5f)*1.7f*hsz.z;float s=.6f+r.f()*1.6f;
        if(r.f()<.5f){pen(M_PANEL,BROWN*.28f,.1f);penPar=1;box(c+v3(x,2*hsz.y+.6f+s*.5f,z),v3(s,s*.5f,s*.8f));}
        else{pen(M_TANK,BROWN*.3f,.2f);cyl(c+v3(x,2*hsz.y+.5f,z),c+v3(x,2*hsz.y+1.5f+3*s,z),.3f+.2f*s);}}
    glow(ACC*10);sph(c+v3(hsz.x-.3f,2*hsz.y+.9f,-hsz.z+.3f),.12f);
}
// lattice between two parallel chords
static void truss(V3 a,V3 b,float h,float r=.07f){
    V3 d=b-a;float L=len(d);int n=std::max(2,int(L/(h*1.1f)));V3 up={0,h,0};
    cyl(a,b,r);cyl(a+up,b+up,r);
    for(int i=0;i<n;i++){V3 p=a+d*(float(i)/n),q=a+d*(float(i+1)/n);cyl(p,p+up,r*.7f);if(i&1)cyl(p,q+up,r*.6f);else cyl(p+up,q,r*.6f);}
    cyl(b,b+up,r*.7f);
}
static void mast(V3 base_,float h,float w){
    for(int i=0;i<4;i++){float sx=(i&1)?1:-1,sz=(i&2)?1:-1;cyl(base_+v3(sx*w,0,sz*w),base_+v3(sx*w*.45f,h,sz*w*.45f),.09f);}
    int n=h/(w*1.6f);V3 c[4]={v3(-1,0,-1),v3(1,0,-1),v3(1,0,1),v3(-1,0,1)};
    for(int k=0;k<n;k++){float y0=h*k/n,y1=h*(k+1)/n;float w0=w*(1-.55f*y0/h),w1=w*(1-.55f*y1/h);
        for(int i=0;i<4;i++){V3 p=c[i],q=c[(i+1)%4];
            cyl(base_+v3(p.x*w0,y0,p.z*w0),base_+v3(q.x*w1,y1,q.z*w1),.04f);cyl(base_+v3(p.x*w1,y1,p.z*w1),base_+v3(q.x*w1,y1,q.z*w1),.04f);}}
}
// pipe bridge across a line, with hanging lamps
static void gantry(V3 a,V3 b,float y,int lampsn,float inten=330.f){
    V3 d=norm(b-a);V3 s=norm(cross(d,UP))*1.2f;pen(M_PLAIN,DARK*1.2f,.15f,.3f);
    for(V3 e:{a,b}){cyl(e-s,e-s+v3(0,y+1.6f,0),.14f);cyl(e+s,e+s+v3(0,y+1.6f,0),.14f);for(float yy=2;yy<y;yy+=3)cyl(e-s+v3(0,yy,0),e+s+v3(0,yy+3,0),.05f);}
    truss(a-s+v3(0,y,0),b-s+v3(0,y,0),1.6f,.08f);truss(a+s+v3(0,y,0),b+s+v3(0,y,0),1.6f,.08f);
    pen(M_TANK,STEEL2*.9f,.3f,.2f);penPar=4;
    for(int i=0;i<4;i++){V3 o=s*(-.67f+i*.43f)+v3(0,y+.35f+.02f*i,0);pipe(a-d*2+o,b+d*2+o,.14f+.05f*(i&1),6);}
    for(int i=0;i<lampsn;i++){V3 q=mix(a,b,(i+.5f)/lampsn)+v3(0,y,0);pen(M_PLAIN,DARK);cyl(q,q-v3(0,.9f,0),.025f);dome(q-v3(0,1.12f,0),v3(.3f,.2f,.3f));
        glow(BRIGHT*24);cyl(q-v3(0,1.13f,0),q-v3(0,1.11f,0),.24f);lamp(q-v3(0,1.4f,0),mix(ACC,BRIGHT,.75f)*inten,v3(0,-1,0),.35f,.85f,0,.2f);}
}
static void floodbank(V3 c,V3 dir,float w){
    V3 r=norm(cross(dir,UP));
    for(int j=0;j<2;j++)for(int i=-2;i<=2;i++){V3 p=c+r*(i*w)+v3(0,j*w,0);pen(M_PLAIN,DARK);sph(p-dir*.1f,w*.42f);glow(BRIGHT*900);sph(p+dir*.12f,w*.33f);}
}

// ---------- people and robots
enum {P_STAND,P_RAIL,P_WALK,P_TABLET,P_POINT};
// A worker about 1.78 m tall, feet at p, facing yaw (0 = +z). Helmet with a small
// lamp, ear defenders, jacket with bright bands, tool belt, boots.
static void worker(V3 feet,float yaw,int pose=P_STAND,int seed=0,float lampk=1){
    size_t i0=prims.size();size_t l0=lights.size();
    float lean=pose==P_RAIL?.12f:pose==P_TABLET?.05f:pose==P_WALK?.04f:0;float cl=cosf(lean),sl=sinf(lean);
    auto T=[&](float x,float y,float z){float dy=y-.95f;return v3(x,.95f+dy*cl-z*sl,z*cl+dy*sl);};
    V3 jacket=(seed%3==0?mix(DFG,ACC,.35f)*.55f:seed%3==1?mix(BROWN,FOREGROUND,.3f)*.5f:DFG*.5f);
    V3 trou=mix(BG,BROWN,.3f)*.5f,boot=INK*2.5f,skin=mix(BROWN,FOREGROUND,.5f)*.6f,band=mix(CYAN,BRIGHT,.5f);
    V3 knee[2],ank[2];
    if(pose==P_WALK){knee[0]=v3(.10f,.52f,.17f);ank[0]=v3(.10f,.085f,.30f);knee[1]=v3(-.10f,.49f,-.10f);ank[1]=v3(-.10f,.13f,-.32f);}
    else if(pose==P_RAIL){knee[0]=v3(.11f,.50f,.10f);ank[0]=v3(.115f,.085f,.10f);knee[1]=v3(-.105f,.5f,-.03f);ank[1]=v3(-.125f,.085f,-.13f);}
    else{knee[0]=v3(.105f,.5f,.02f);ank[0]=v3(.12f,.085f,-.01f);knee[1]=v3(-.10f,.5f,.035f);ank[1]=v3(-.14f,.085f,.07f);}
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 hip=v3(sd*.095f,.93f,0);
        pen(M_CLOTH,trou,.0f,.7f);rcone(hip,knee[k],.09f,.068f);rcone(knee[k],ank[k]+v3(0,.12f,0),.066f,.055f);
        pen(M_PLAIN,boot,.08f,.3f);cyl(ank[k]+v3(0,-.02f,0),ank[k]+v3(0,.16f,0),.06f);
        V3 fd=norm(v3(sd*.12f,0,1));bool heel=ank[k].y>.1f;V3 toe=ank[k]+fd*.17f+v3(0,heel?-.085f:-.045f,0);
        rcone(ank[k]+v3(0,-.035f,0)-fd*.03f,toe,.052f,.042f);
        if(!heel){boxF(ank[k]+fd*.07f+v3(0,-.075f,0),v3(.052f,.011f,.135f),cross(UP,fd),UP,fd);}
        pen(M_PLAIN,band*.6f,.05f);penEmis=band*.05f;{V3 sd_=norm(ank[k]+v3(0,.12f,0)-knee[k]);cyl(knee[k]+sd_*.2f,knee[k]+sd_*.24f,.0635f);} // shin band
        pen(M_PLAIN,INK*4.f,.1f,.4f);ell(knee[k]+v3(0,-.01f,.045f),v3(.058f,.075f,.04f));                                  // knee pad
        pen(M_CLOTH,trou*1.15f,.0f,.7f);{V3 th=mix(hip,knee[k],.55f);box(th+v3(sd*.082f,0,0),v3(.016f,.075f,.06f));}
    }
    pen(M_CLOTH,trou,.0f,.7f);ell(v3(0,.98f,0),v3(.168f,.13f,.122f));
    pen(M_PLAIN,boot*1.5f,.1f);ell(T(0,1.06f,0),v3(.172f,.032f,.128f));                       // belt
    pen(M_PANEL,STEEL*1.2f,.1f);penPar=9;box(T(.185f,.99f,-.02f),v3(.035f,.075f,.07f));box(T(-.17f,1.0f,-.09f),v3(.05f,.05f,.03f)); // pouches
    pen(M_CLOTH,jacket,.0f,.7f);
    ell(T(0,1.27f,0),v3(.195f,.25f,.122f));ell(T(0,1.10f,0),v3(.182f,.12f,.128f));rcone(T(-.165f,1.445f,0),T(.165f,1.445f,0),.078f,.078f);
    ell(T(0,1.5f,-.005f),v3(.08f,.04f,.075f));
    pen(M_PLAIN,band*.7f,.05f);penEmis=band*.07f;ell(T(0,1.19f,0),v3(.198f,.02f,.126f));ell(T(0,1.31f,0),v3(.203f,.02f,.128f));
    // fall-arrest harness: crossed straps on the back and chest, a ring between the shoulders, a name patch
    pen(M_PLAIN,INK*3.5f,.08f,.4f);
    for(int fb=-1;fb<=1;fb+=2)for(int dg=-1;dg<=1;dg+=2){V3 prev;for(int i=0;i<=8;i++){float t=i/8.f;float x=dg*mixf(-.135f,.125f,t),y=mixf(1.455f,1.10f,t);
        float q=1-sq(x/.20f)-sq((y-1.27f)/.25f);float z=fb*(sqrtf(fmaxf(q,0.02f))*.126f+.006f);if(y<1.16f)z=fb*.133f*sqrtf(fmaxf(1-sq(x/.186f),.05f));V3 p=T(x,y,z);if(i)rcone(prev,p,.013f,.013f);prev=p;}}
    pen(M_PLAIN,PALE*1.2f,.4f,.15f);{V3 p=T(0,1.285f,-.134f);ring(p,v3(0,sl,-cl),.022f,.005f,10);}
    pen(M_LABEL,PALE*1.5f);penPar=str_id(seed%2?"ops 12":"ops 04");{V3 w=v3(0,sl,-cl);boxF(T(0,1.385f,-.118f),v3(.07f,.022f,.004f),v3(1,0,0),cross(v3(1,0,0),w)*-1.f,w);}
    pen(M_PLAIN,skin,.02f,.5f);cyl(T(0,1.47f,0),T(0,1.58f,.005f),.047f);
    float hd=pose==P_TABLET?.035f:pose==P_RAIL?.02f:0;V3 hc=T(0,1.655f-hd*.3f,.012f+hd);
    ell(hc,v3(.082f,.105f,.094f));
    pen(M_PLAIN,BRIGHT*.5f,.25f,.15f);dome(hc+v3(0,.035f,0),v3(.113f,.097f,.128f));cyl(hc+v3(0,.028f,0),hc+v3(0,.038f,0),.128f);ell(hc+v3(0,.033f,.115f),v3(.085f,.008f,.06f));
    ell(hc+v3(0,.085f,0),v3(.018f,.05f,.115f));
    pen(M_PLAIN,INK*3.f,.1f);for(int k=0;k<2;k++){float sd=k?-1:1;cyl(hc+v3(sd*.075f,-.02f,-.005f),hc+v3(sd*.112f,-.02f,-.005f),.042f);}
    rcone(hc+v3(-.1f,0,-.005f),hc+v3(-.1f,.06f,-.005f),.012f,.012f);rcone(hc+v3(.1f,0,-.005f),hc+v3(.1f,.06f,-.005f),.012f,.012f);
    if(lampk>0){pen(M_PLAIN,INK*3.f,.1f);box(hc+v3(0,.075f,.118f),v3(.028f,.02f,.018f));glow(BRIGHT*(14.f*lampk));box(hc+v3(0,.075f,.137f),v3(.02f,.013f,.003f));}
    V3 el[2],wr[2];
    for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.245f,1.17f,-.03f);wr[k]=T(sd*.25f,.93f,.05f);}
    if(pose==P_RAIL)for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.26f,1.2f,.06f);wr[k]=v3(sd*.23f,1.135f,.40f);}
    if(pose==P_TABLET)for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.25f,1.17f,.03f);wr[k]=T(sd*.125f,1.13f,.27f);}
    if(pose==P_POINT){el[0]=T(.31f,1.43f,.2f);wr[0]=T(.35f,1.53f,.46f);}
    if(pose==P_WALK){el[0]=T(.245f,1.18f,-.11f);wr[0]=T(.25f,.95f,-.17f);el[1]=T(-.245f,1.19f,.09f);wr[1]=T(-.24f,1.0f,.24f);}
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 sh=T(sd*.215f,1.44f,0);
        pen(M_CLOTH,jacket,.0f,.7f);rcone(sh,el[k],.064f,.052f);rcone(el[k],wr[k],.05f,.041f);
        V3 fd=norm(wr[k]-el[k]);pen(M_PLAIN,band*.7f,.05f);penEmis=band*.07f;cyl(wr[k]-fd*.07f,wr[k]-fd*.035f,.044f);
        pen(M_PLAIN,boot*1.6f,.05f,.5f);rcone(wr[k],wr[k]+fd*.075f,.04f,.034f);}
    if(pose==P_TABLET){pen(M_PLAIN,INK*3.f,.2f);V3 c=T(0,1.125f,.32f);V3 w=norm(v3(0,.8f,-.6f));boxF(c,v3(.12f,.085f,.007f),v3(-1,0,0),cross(w,v3(-1,0,0)),w);
        pen(M_SCREEN,INK*3.f);penEmis=CYAN*3.f;penSeed+=seed;boxF(c+w*.008f,v3(.108f,.073f,.002f),v3(-1,0,0),cross(w,v3(-1,0,0)),w);lamp(c+w*.2f,CYAN*.5f,w,-.2f,.5f,0,.05f);}
    pen(M_PANEL,INK*4.f,.1f);penPar=9;box(T(.1f,1.36f,.125f),v3(.03f,.045f,.018f));cyl(T(.115f,1.4f,.125f),T(.115f,1.5f,.125f),.005f); // radio
    rotY(i0,v3(0,0,0),yaw);move(i0,feet);
    if(lampk>0){V3 f={-sinf(yaw),0,cosf(yaw)};lamp(feet+v3(0,1.73f,0)+f*.3f,BRIGHT*(1.2f*lampk),norm(f-v3(0,.45f,0)),.3f,.8f,0,.03f);}
    for(size_t i=l0;i<lights.size()-(lampk>0?1:0);i++){Light&l=lights[i];float cs=cosf(yaw),sn=sinf(yaw);auto rv=[&](V3 a){return v3(a.x*cs-a.z*sn,a.y,a.x*sn+a.z*cs);};l.pos=rv(l.pos)+feet;l.dir=rv(l.dir);}
}
// A small tracked maintenance robot with an arm, a camera head and a beacon; about 1 m tall.
static void robot(V3 p,float yaw,int seed=0,float reach=.5f){
    size_t i0=prims.size();size_t l0=lights.size();
    for(int s=-1;s<=1;s+=2){float x=s*.27f;
        pen(M_TREAD,INK*3.f,.02f,.6f);box(v3(x,.12f,0),v3(.07f,.12f,.36f));cyl(v3(x-.07f,.12f,.36f),v3(x+.07f,.12f,.36f),.12f);cyl(v3(x-.07f,.12f,-.36f),v3(x+.07f,.12f,-.36f),.12f);
        pen(M_PLAIN,PALE*.7f,.3f,.2f);for(float z:{-.36f,-.12f,.12f,.36f}){cyl(v3(x+s*.07f,.12f,z),v3(x+s*.082f,.12f,z),.075f);cyl(v3(x+s*.07f,.12f,z),v3(x+s*.095f,.12f,z),.025f);}
        pen(M_PANEL,STEEL2,.15f);penPar=9;box(v3(x,.265f,0),v3(.09f,.012f,.42f));}
    pen(M_PANEL,STEEL2*1.2f,.2f,.3f);penPar=.5f;box(v3(0,.24f,0),v3(.2f,.11f,.4f));
    pen(M_HAZ,PAINT);penPar=.045f;box(v3(0,.2f,.405f),v3(.2f,.05f,.008f));box(v3(0,.2f,-.405f),v3(.2f,.05f,.008f));
    pen(M_LABEL,PALE*1.4f);penPar=str_id(seed%2?"r-07":"r-12");boxF(v3(.201f,.26f,-.1f),v3(.09f,.035f,.003f),v3(0,0,1),UP,v3(1,0,0));
    pen(M_PLAIN,STEEL*1.3f,.2f,.3f);cyl(v3(0,.35f,.1f),v3(0,.44f,.1f),.16f);bolts(v3(0,.44f,.1f),UP,.13f,8,.012f);
    V3 sh=v3(0,.52f,.1f),elb=v3(0,.52f+.42f*cosf(reach*.6f),.1f-.2f+.3f*reach),wr=elb+v3(0,-.18f-.1f*reach,.36f);
    pen(M_PLAIN,PALE*.9f,.25f,.25f);cyl(v3(-.09f,.52f,.1f),v3(.09f,.52f,.1f),.07f);cyl(elb-v3(.07f,0,0),elb+v3(.07f,0,0),.055f);
    pen(M_PLAIN,STEEL2*1.4f,.2f,.3f);for(int s=-1;s<=1;s+=2){rcone(sh+v3(s*.06f,0,0),elb+v3(s*.05f,0,0),.035f,.028f);}
    rcone(elb,wr,.04f,.03f);pen(M_PLAIN,PALE,.5f,.1f);cyl(sh+v3(0,.02f,-.09f),mix(sh,elb,.7f)+v3(0,0,-.05f),.014f); // piston
    pen(M_PLAIN,INK*3.f,.1f);sph(wr,.04f);V3 gd=norm(wr-elb);V3 gs=v3(1,0,0);for(int s=-1;s<=1;s+=2)rcone(wr+gs*(s*.035f),wr+gd*.11f+gs*(s*.018f),.012f,.008f);
    pen(M_PLAIN,INK*3.f,.1f);cyl(sh+v3(.1f,0,0),elb+v3(.085f,.02f,0),.008f);                    // hose
    pen(M_PLAIN,STEEL*1.2f,.2f);cyl(v3(-.11f,.35f,-.22f),v3(-.11f,.92f,-.22f),.02f);
    pen(M_PANEL,STEEL2*1.3f,.2f);penPar=9;box(v3(-.11f,.98f,-.19f),v3(.085f,.06f,.08f));
    pen(M_PLAIN,INK*3.f,.3f,.1f);cyl(v3(-.11f,.98f,-.11f),v3(-.11f,.98f,-.085f),.045f);glow(mix(ACC,BRIGHT,.5f)*30.f);cyl(v3(-.11f,.98f,-.085f),v3(-.11f,.98f,-.08f),.028f);
    lamp(v3(-.11f,.98f,.0f),mix(ACC,BRIGHT,.5f)*3.5f,norm(v3(0,-.35f,1)),.4f,.85f,0,.03f);
    pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(.13f,.35f,-.3f),v3(.15f,1.15f,-.34f),.005f);glow(CYAN*20);sph(v3(.15f,1.15f,-.34f),.014f);
    beacon(v3(.1f,.35f,-.2f),ACC,.6f,.06f);
    glow(CYAN*6);for(int i=0;i<3;i++)box(v3(.201f,.2f,.2f+i*.05f),v3(.003f,.012f,.012f));
    rotY(i0,v3(0,0,0),yaw);move(i0,p);
    for(size_t i=l0;i<lights.size();i++){Light&l=lights[i];float cs=cosf(yaw),sn=sinf(yaw);auto rv=[&](V3 a){return v3(a.x*cs-a.z*sn,a.y,a.x*sn+a.z*cs);};l.pos=rv(l.pos)+p;l.dir=rv(l.dir);}
}

// ---------- the wider plant, out into the haze. keep(x,z) = false leaves a place empty
template<class F> static void backdrop(Rng&R,float x0,float x1,float z0,float z1,F keep,float lit=1,float plumek=1){
    int k=0;
    for(float x=x0;x<x1;x+=26+R.f()*10){
        float z=z0+R.f()*20;
        while(z<z1){float w=7+R.f()*11,d=9+R.f()*20,hh=3+R.f()*R.f()*15;if(R.f()<.1f)hh+=14;float t=R.f();float cz=z+d;k++;
            float r1=R.f(),r2=R.f(),r3=R.f(),r4=R.f(),r5=R.f(),r6=R.f();
            if(keep(x,cz)&&keep(x-w,cz-d)&&keep(x+w,cz+d)&&keep(x-w,cz+d)&&keep(x+w,cz-d)){
            if(t<.42f)shed(v3(x+(r1-.5f)*4,0,cz),v3(w,hh,d),(.08f+r2*.3f)*lit,k);
            else if(t<.66f){int n=1+int(r1*3);for(int i=0;i<n;i++)tank(v3(x-6+i*9.f,0,cz),3.5f+r2*1.5f,12+r3*18);}
            else if(t<.82f){stack(v3(x,0,cz),1.6f+r1*1.4f,35+r2*45,(r5<.5f?.028f:0.f)*plumek);shed(v3(x+9,0,cz),v3(5,3+r3*4,6),.6f*lit,k);}
            else{belt(v3(x-10,3.2f,z+2),v3(x-10,3.2f,z+2*d),2.4f,0,.7f*lit);if(lit>.3f)for(float zz=z+3;zz<z+2*d;zz+=3.4f)if(R.f()<.7f)crate(v3(x-10,3.2f,zz),v3(1.5f,1.f,1.2f),0,1.2f,mix(ACC,BRIGHT,R.f()),false);}
            if(r4<.6f*lit)pole_lamp(v3(x-w-2,0,cz),9+r6*4,v3(1.8f,.3f,0),mix(ACC,BRIGHT,r6*.6f),160);
            }
            z+=2*d+6+R.f()*14;}
    }
}
static void cooling_tower(V3 q,float rr,float hh){
    pen(M_TANK,mix(BROWN,BG,.3f)*.4f,.03f,.6f);penPar=9;
    for(int i=0;i<14;i++){float f0=i/14.f,f1=(i+1)/14.f;float fm=(f0+f1)*.5f;float r=rr*(.62f+.38f*sq((fm-.72f)/.72f));cyl(q+v3(0,hh*f0,0),q+v3(0,hh*f1,0),r);}
    glow(CYAN*30);for(int i=0;i<8;i++){float a=i*PI/4;sph(q+v3(cosf(a)*rr*.66f,hh+.5f,sinf(a)*rr*.66f),.5f);}
}

// the pit: a real hole in the ground with a lined shaft, kerb, rim lights, beacons and a railing
static float PIT_LAMP=46.f; // strength of the lamps down the shaft
static void pit(V3 c,float R,float depth,float gap0=9,float gap1=9,int nb=8){
    HOLE_C=c;HOLE_R=R;
    pen(M_PIT,mix(BROWN,BG,.3f)*.6f,.1f,.4f);tube(c+v3(0,.02f,0),c-v3(0,depth,0),R);
    pen(M_GLOW,v3(0,0,0));penEmis=DFG*.002f;cyl(c-v3(0,depth+.5f,0),c-v3(0,depth,0),R);
    for(int k=0;k<4;k++){float dk=2.2f+6*k;for(int i=0;i<6;i++){float a=i*PI/3+k*.5f;lamp(c+v3(cosf(a)*(R-.5f),-dk,sinf(a)*(R-.5f)),ACC*(PIT_LAMP*expf(-dk/40.f)),v3(0,-1,0),-2,-2,0,.3f);}}
    int n=std::max(24,int(2*PI*R/.9f));n-=n%8;float seg=PI*(R+.3f)/n;
    for(int i=0;i<n;i++){float a=(i+.5f)*2*PI/n;V3 q=c+v3(cosf(a)*(R+.3f),0,sinf(a)*(R+.3f));
        penSeed=i*7+3;pen(M_STONE,mix(BROWN,BG,.3f)*.75f,.05f);penPar=1.4f;boxY(q+v3(0,.22f,0),v3(.3f,.22f,seg-.012f),a);
        pen(M_HAZ,PAINT);penPar=.14f;boxY(q+v3(0,.447f,0),v3(.3f,.008f,seg-.012f),a);
        glow(ACC*(i%2?7.f:2.f));boxY(c+v3(cosf(a)*(R-.012f),-.08f,sinf(a)*(R-.012f)),v3(.012f,.03f,seg*.72f),a);
        if(i%(n/nb)==0){beacon(q+v3(0,.455f,0),mix(ACC,BRIGHT,.3f),9.f,.5f);}
    }
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);int m=n/2;
    for(int i=0;i<m;i++){float a=i*2*PI/m,b=(i+1)*2*PI/m;if(a>=gap0&&a<gap1)continue;railing(c+v3(cosf(a)*(R+1.5f),0,sinf(a)*(R+1.5f)),c+v3(cosf(b)*(R+1.5f),0,sinf(b)*(R+1.5f)),1.15f,false);}
}
// boxes, vents, conduit and status lights scattered on a wall. c centre, n outward
static void greeble(V3 c,V3 n,float hw,float hh,int cnt,Rng&R){
    V3 r=wright(n);
    for(int i=0;i<cnt;i++){float u=(R.f()*2-1)*hw,v=(R.f()*2-1)*hh;float t=R.f();V3 p=c+r*u+UP*v;
        if(t<.3f)jbox(p,n,.2f+R.f()*.35f,.25f+R.f()*.4f,.06f+R.f()*.08f,1+int(R.f()*2));
        else if(t<.5f)vent(p,n,.3f+R.f()*.5f,.25f+R.f()*.35f);
        else if(t<.75f){float l=1+R.f()*(hh+v);pen(M_TANK,mix(BROWN,DFG,R.f()*.4f)*.38f,.3f,.2f);penPar=2;float rr=.04f+R.f()*.06f;cyl(p+n*(rr+.03f),p+n*(rr+.03f)-UP*l,rr);
            pen(M_PLAIN,PALE*.7f,.2f);for(float y=.3f;y<l;y+=1.1f)wbox(p-UP*y,n,rr+.03f,.02f,rr+.035f);}
        else if(t<.85f)hazard(p,n,.4f+R.f()*.6f,.07f,.07f);
        else{glow((R.f()<.6f?ACC:CYAN)*7);int m=3+int(R.f()*5);for(int k=0;k<m;k++)wbox(p+r*(k*.12f),n,.03f,.03f,.02f);}
    }
}
// small electric tug with a block or two on its bed
static void cart(V3 p,float yaw,int lit,Rng&R){
    size_t i0=prims.size();size_t l0=lights.size();
    pen(M_PANEL,PALE*.9f,.2f,.3f);penPar=.8f;box(v3(0,.62f,0),v3(1.5f,.3f,.8f));box(v3(-.75f,1.45f,0),v3(.6f,.55f,.74f));
    pen(M_HAZ,PAINT);penPar=.09f;box(v3(0,.42f,.805f),v3(1.5f,.09f,.006f));box(v3(0,.42f,-.805f),v3(1.5f,.09f,.006f));box(v3(1.505f,.5f,0),v3(.006f,.15f,.8f));
    pen(M_PLAIN,INK*2.f,.4f,.03f);box(v3(-.14f,1.55f,0),v3(.012f,.3f,.6f));box(v3(-.75f,1.55f,.745f),v3(.4f,.3f,.006f));box(v3(-.75f,1.55f,-.745f),v3(.4f,.3f,.006f));
    for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2){V3 c=v3(a*1.f,.35f,b*.72f);pen(M_TREAD,INK*3.f,.03f);cyl(c-v3(0,0,.13f),c+v3(0,0,.13f),.35f);pen(M_PLAIN,PALE*.8f,.3f);cyl(c+v3(0,0,b*.13f),c+v3(0,0,b*.14f),.18f);}
    glow(BRIGHT*(lit?60.f:.5f));for(int b=-1;b<=1;b+=2)sph(v3(1.5f,.75f,b*.55f),.09f);
    if(lit)lamp(v3(1.8f,.8f,0),BRIGHT*420,norm(v3(1,-.12f,0)),.8f,.95f,0,.1f);
    beacon(v3(-.75f,2.0f,0),ACC,2.f,.1f);
    for(int i=0;i<2;i++){pen(M_CRATE,DFG*.5f,.12f,.1f);penEmis=mix(ACC,BRIGHT,R.f())*(R.f()<.6f?1.3f:.15f);boxY(v3(.6f,.92f+.5f+i*1.02f,0),v3(.75f,.5f,.6f),.1f*i);}
    rotY(i0,v3(0,0,0),yaw);move(i0,p);
    for(size_t i=l0;i<lights.size();i++){Light&l=lights[i];float cs=cosf(yaw),sn=sinf(yaw);auto rv=[&](V3 a){return v3(a.x*cs-a.z*sn,a.y,a.x*sn+a.z*cs);};l.pos=rv(l.pos)+p;l.dir=rv(l.dir);}
}
