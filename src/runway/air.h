// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The airport kit: a rounded sign alphabet drawn as strokes, lit airport signs,
// wet tarmac with paint, cracks and rubber, edge and inset lights, the control
// tower, hangars, the terminal with jet bridges, masts, windsock, ground
// vehicles, ground crew and rain. Sizes are in metres.
#pragma once
#include "kit.h"

enum {M_ASIGN=M_SCENE,M_FUSE,M_WING,M_NAC,M_FAN,M_RIB,M_WIN,M_TERM,M_RAINDROP,M_SOCK,M_CAB,M_SCENE2};
static const V3 WARM=mix(BRIGHT_YELLOW,ORANGE,.22f),HEADC=mix(FOREGROUND,BRIGHT_YELLOW,.2f);
static const V3 X={1,0,0},Z={0,0,1},NX={-1,0,0},NZ={0,0,-1};
// the pastels used as lamps, in the order they follow each other along a taxiway
static const V3 PASTEL[7]={BLUE,MAGENTA,RED,ORANGE,YELLOW,GREEN,CYAN};

// ---------- the sign alphabet: lower-case letters, figures and a few marks, each
// a handful of straight strokes and arcs with round ends. x-height 5, ascender
// 7.5, descender -2.3 units; every glyph has its own width and side bearings.
struct FSeg{float x0,y0,x1,y1;};
struct FGl{float w,lb,rb;int s0,sn;};
static std::vector<FSeg> fsegs;static FGl fgl[128];static int f_cur=0;
static void fG(char c,float w,float lb,float rb){f_cur=(unsigned char)c;fgl[f_cur]={w,lb,rb,(int)fsegs.size(),0};}
static void fL(float x0,float y0,float x1,float y1){fsegs.push_back({x0,y0,x1,y1});fgl[f_cur].sn++;}
static void fA(float cx,float cy,float rx,float ry,float a0,float a1){int n=std::max(2,(int)ceilf(fabsf(a1-a0)/12.f));float px=0,py=0;
    for(int i=0;i<=n;i++){float a=(a0+(a1-a0)*i/n)*PI/180;float x=cx+rx*cosf(a),y=cy+ry*sinf(a);if(i)fL(px,py,x,y);px=x;py=y;}}
static void font_init(){
    if(!fsegs.empty())return;
    const float S=.8f,O=.5f,D=.3f; // bearings beside a straight stem, a round side, an open or slanted side
    fG(' ',2.6f,0,0);
    fG('a',4.2f,O,S);fA(2.1f,2.5f,2.1f,2.5f,0,360);fL(4.2f,0,4.2f,5);
    fG('b',4.2f,S,O);fL(0,0,0,7.5f);fA(2.1f,2.5f,2.1f,2.5f,0,360);
    fG('c',3.9f,O,D);fA(2.1f,2.5f,2.1f,2.5f,42,318);
    fG('d',4.2f,O,S);fA(2.1f,2.5f,2.1f,2.5f,0,360);fL(4.2f,0,4.2f,7.5f);
    fG('e',4.2f,O,O);fL(0,2.5f,4.2f,2.5f);fA(2.1f,2.5f,2.1f,2.5f,0,318);
    fG('f',3.0f,D,D*.3f);fL(1.2f,0,1.2f,6.0f);fA(2.7f,6.0f,1.5f,1.5f,180,70);fL(0,5,2.8f,5);
    fG('g',4.2f,O,S);fA(2.1f,2.5f,2.1f,2.5f,0,360);fL(4.2f,5,4.2f,-.5f);fA(2.1f,-.5f,2.1f,1.8f,0,-145);
    fG('h',4.0f,S,S);fL(0,0,0,7.5f);fA(2,3,2,2,180,0);fL(4,3,4,0);
    fG('i',0,S,S);fL(0,0,0,5);fL(0,6.9f,0,6.95f);
    fG('j',1.3f,D,S);fL(1.3f,5,1.3f,-.9f);fA(-.1f,-.9f,1.4f,1.4f,0,-110);fL(1.3f,6.9f,1.3f,6.95f);
    fG('k',3.8f,S,D);fL(0,0,0,7.5f);fL(0,1.9f,3.5f,5);fL(1.25f,3.0f,3.8f,0);
    fG('l',1.2f,S,D);fL(0,7.5f,0,1.2f);fA(1.2f,1.2f,1.2f,1.2f,180,270);
    fG('m',6.8f,S,S);fL(0,0,0,5);fA(1.7f,3.3f,1.7f,1.7f,180,0);fL(3.4f,3.3f,3.4f,0);fA(5.1f,3.3f,1.7f,1.7f,180,0);fL(6.8f,3.3f,6.8f,0);
    fG('n',4.0f,S,S);fL(0,0,0,5);fA(2,3,2,2,180,0);fL(4,3,4,0);
    fG('o',4.2f,O,O);fA(2.1f,2.5f,2.1f,2.5f,0,360);
    fG('p',4.2f,S,O);fL(0,5,0,-2.3f);fA(2.1f,2.5f,2.1f,2.5f,0,360);
    fG('q',4.2f,O,S);fA(2.1f,2.5f,2.1f,2.5f,0,360);fL(4.2f,5,4.2f,-2.3f);
    fG('r',2.6f,S,D*.3f);fL(0,0,0,5);fA(2,3,2,2,180,62);
    fG('s',3.7f,O,O);fA(1.85f,3.75f,1.85f,1.25f,25,270);fA(1.85f,1.25f,1.85f,1.25f,90,-155);
    fG('t',3.0f,D,D);fL(1.2f,6.9f,1.2f,1.3f);fA(2.5f,1.3f,1.3f,1.3f,180,285);fL(0,5,2.8f,5);
    fG('u',4.0f,S,S);fL(0,5,0,2);fA(2,2,2,2,180,360);fL(4,0,4,5);
    fG('v',4.2f,D,D);fL(0,5,2.1f,0);fL(2.1f,0,4.2f,5);
    fG('w',6.2f,D,D);fL(0,5,1.55f,0);fL(1.55f,0,3.1f,4.3f);fL(3.1f,4.3f,4.65f,0);fL(4.65f,0,6.2f,5);
    fG('x',3.9f,D,D);fL(0,5,3.9f,0);fL(0,0,3.9f,5);
    fG('y',4.2f,D,D);fL(0,5,2.1f,0);fL(4.2f,5,1.25f,-2.3f);
    fG('z',3.8f,O,O);fL(0,5,3.8f,5);fL(3.8f,5,0,0);fL(0,0,3.8f,0);
    fG('0',4.4f,O,O);fA(2.2f,3.6f,2.2f,3.6f,0,360);
    fG('1',1.8f,O,S);fL(0,5.7f,1.8f,7.2f);fL(1.8f,7.2f,1.8f,0);
    fG('2',4.2f,O,O);fA(2.1f,5.1f,2.1f,2.1f,165,-42);fL(3.66f,3.69f,0,0);fL(0,0,4.2f,0);
    fG('3',4.2f,O,O);fA(2.0f,5.35f,2.0f,1.85f,150,-90);fA(2.0f,1.75f,2.2f,1.75f,90,-150);
    fG('4',4.4f,O,D);fL(3.3f,0,3.3f,7.2f);fL(3.3f,7.2f,0,2.1f);fL(0,2.1f,4.4f,2.1f);
    fG('5',4.2f,O,O);fL(3.8f,7.2f,.6f,7.2f);fL(.6f,7.2f,.3f,3.9f);fA(2.0f,2.3f,2.2f,2.3f,140,-150);
    fG('6',4.2f,O,O);fA(2.1f,2.3f,2.1f,2.3f,0,360);fL(0,2.3f,0,3.6f);fA(2.8f,3.6f,2.8f,3.6f,180,72);
    fG('7',4.2f,O,D);fL(0,7.2f,4.2f,7.2f);fL(4.2f,7.2f,1.5f,0);
    fG('8',4.2f,O,O);fA(2.1f,5.45f,1.75f,1.75f,0,360);fA(2.1f,1.85f,2.1f,1.85f,0,360);
    fG('9',4.2f,O,O);fA(2.1f,4.9f,2.1f,2.3f,0,360);fL(4.2f,4.9f,4.2f,3.6f);fA(1.4f,3.6f,2.8f,3.6f,0,-108);
    fG('-',2.8f,O,O);fL(0,2.9f,2.8f,2.9f);
    fG('.',0,S,S);fL(0,0,0,.05f);
    fG(':',0,S,S);fL(0,.3f,0,.35f);fL(0,4.2f,0,4.25f);
    fG('/',3.2f,D,D);fL(0,-1,3.2f,7.5f);
    fG('>',5.4f,S,S);fL(0,3.2f,5.4f,3.2f);fL(3.0f,5.6f,5.4f,3.2f);fL(3.0f,.8f,5.4f,3.2f);
    fG('<',5.4f,S,S);fL(0,3.2f,5.4f,3.2f);fL(2.4f,5.6f,0,3.2f);fL(2.4f,.8f,0,3.2f);
    fG('^',4.8f,S,S);fL(2.4f,0,2.4f,6.6f);fL(0,4.2f,2.4f,6.6f);fL(4.8f,4.2f,2.4f,6.6f);
    fG('#',4.6f,O,O);fL(1.2f,0,1.8f,6.4f);fL(2.9f,0,3.5f,6.4f);fL(0,2.1f,4.4f,2.1f);fL(.3f,4.4f,4.6f,4.4f);
}
struct Run{std::vector<FSeg> segs;std::vector<float> gx;std::vector<int> gs;float w;};
static std::vector<Run> runs;
// lays a word out once; the id is also a str_id
static int txt_id(const char*s){font_init();int id=str_id(s);runs.resize(id+1);Run&r=runs[id];float x=0;int n=strlen(s);
    for(int i=0;i<n;i++){const FGl&g=fgl[(unsigned char)s[i]];if(i)x+=g.lb;r.gx.push_back(x);r.gs.push_back(r.segs.size());
        for(int k=0;k<g.sn;k++){FSeg q=fsegs[g.s0+k];q.x0+=x;q.x1+=x;r.segs.push_back(q);}x+=g.w;r.w=x;if(i<n-1)x+=g.rb;}
    r.gx.push_back(x+9);r.gs.push_back(r.segs.size());return id;}
// distance from x,y (font units, origin at the left end of the base line) to the strokes of a word
static inline float txt_dist(const Run&r,float x,float y){
    float best=1e9f;int n=(int)r.gx.size()-1;if(y<-4||y>9.5f||x<-2||x>r.w+2)return 9;
    for(int g=0;g<n;g++){if(x<r.gx[g]-1.6f)break;if(x>r.gx[g+1]+1.6f)continue;
        for(int k=r.gs[g];k<r.gs[g+1];k++){const FSeg&q=r.segs[k];float ex=q.x1-q.x0,ey=q.y1-q.y0,px=x-q.x0,py=y-q.y0;float t=sat((px*ex+py*ey)/(ex*ex+ey*ey+1e-9f));float dx=px-ex*t,dy=py-ey*t;best=fminf(best,dx*dx+dy*dy);}}
    return sqrtf(best);
}
static const float TXT_W=.56f; // half the stroke width
// ink coverage of a word centred at u = 0, with its x-height centred at v = 0; sz = metres per unit, fw = pixel size in metres
static inline float txt_cov(int id,float u,float v,float sz,float fw,float bold=1){const Run&r=runs[id];float x=u/sz+r.w*.5f,y=v/sz+2.5f;float aa=fminf(.6f,fw/sz*.75f+.02f);
    float w=TXT_W*bold;return 1-sm(w-aa,w+aa,txt_dist(r,x,y));}
static inline float txt_fit(int id,float hu,float hv,float fill=.8f){const Run&r=runs[id];return fminf(2*hu*fill/(r.w+1.2f),2*hv*.66f/(7.5f+1.2f));}

// ---------- the aeroplanes' paint: one record per aeroplane tells the surfaces where they are on it
struct Jf{V3 o,r,u,f;V3 body,acc,belly;float R,yc,zw0,zw1,wy,znc,nrz,zsw,zd[2],ztitle,zpid,finz,finy,finsz,cabin,k;int title,pid,mark,dead,seed;};
static std::vector<Jf> jf;

// ---------- the ground: a scene says what lies where, this paints it
struct Pave{int kind;float paint;V3 pcol;float rubber,dry,nopud;}; // kind 0 grass, 1 asphalt, 2 concrete slabs
static void (*LAYOUT)(V3,float,Pave&)=nullptr;
static const V3 P_YEL=mix(YELLOW,ORANGE,.12f)*.62f,P_WHT=FOREGROUND*.6f,P_RED=RED*.5f,P_BLK=DARKER_BACKGROUND*.12f;
static float CRACKS=1,SLAB=6.f,RIPPLE=1;
static inline float stripe(float d,float w,float fw){return 1-sm(w*.5f-fw,w*.5f+fw+1e-4f,fabsf(d));}
static inline float dash(float t,float on,float off){float k=fr(t/(on+off))*(on+off);return k<on?1.f:0.f;}
static inline float box_mask(float x,float z,float hx,float hz,float fw){return (1-sm(hx-fw,hx+fw+1e-4f,fabsf(x)))*(1-sm(hz-fw,hz+fw+1e-4f,fabsf(z)));}
// distance to the nearest edge of a cell pattern (cracks), warped so that the lines wander
static inline float crack_d(float x,float y,int&ci,int&cj){
    int i=floorf(x),j=floorf(y);float f1=9,f2=9;
    for(int b=-1;b<=1;b++)for(int a=-1;a<=1;a++){float cx=i+a+h2(i+a,j+b),cy=j+b+h2(j+b+57,i+a+13);float dx=x-cx,dy=y-cy;float d=dx*dx+dy*dy;if(d<f1){f2=f1;f1=d;ci=i+a;cj=j+b;}else if(d<f2)f2=d;}
    return (sqrtf(f2)-sqrtf(f1))*.5f;
}
static void air_ground(V3 p,float dist,Surf&s){
    float fw=dist*.0005f;Pave pv{1,0,{0,0,0},0,0,0};if(LAYOUT)LAYOUT(p,fw,pv);
    V3 vd=p-cam.pos;float hl=sqrtf(vd.x*vd.x+vd.z*vd.z)+1e-4f;float cs=fmaxf(fabsf(vd.y)/sqrtf(hl*hl+vd.y*vd.y),.004f);V3 al={vd.x/hl,0,vd.z/hl},cr={-al.z,0,al.x};
    float near_=1-sm(.004f,.02f,fw),mid=1-sm(.02f,.1f,fw);s.n={0,1,0};
    if(pv.kind==0){ // wet grass
        float a=fbm2(p.x*.35f,p.z*.35f,4),b=n2(p.x*5.f,p.z*5.f),c=n2(p.x*23.f,p.z*23.f);float tuft=sm(.55f,.8f,n2(p.x*2.2f,p.z*2.2f))*sm(.3f,.7f,c);
        s.alb=mix(mix(GREEN,BG,.72f),mix(mix(YELLOW,BROWN,.6f),BG,.5f),sm(.5f,.8f,a))*(.07f+.09f*b)*(.7f+.6f*c*mid)*(1+.7f*tuft*mid);s.rough=.9f;s.refl=0;
        if(dist<80)s.n=norm(s.n+v3(n2(p.x*11.f,p.z*11.f)-.5f,0,n2(p.x*11.f+7,p.z*11.f+3)-.5f)*.5f);
        return;
    }
    float big=fbm2(p.x*.04f+3,p.z*.04f,4),med=fbm2(p.x*.6f,p.z*.6f,3);V3 col;float seal=0,gap=0;
    if(pv.kind==1){ // asphalt: stones in tar, repair patches, sealed cracks
        float agg=n2(p.x*150.f,p.z*150.f),agg2=n2(p.x*53.f+3,p.z*53.f);
        float tone=(.72f+.55f*big)*(.88f+.24f*med)*(1+near_*(.5f*(agg-.5f)+.9f*sm(.74f,.9f,agg2)));
        int pi=floorf(p.x/11.f+.3f),pj=floorf(p.z/17.f);float ph=h2(pi*7+1,pj*3+5);
        if(ph<.22f){float fx=fr(p.x/11.f+.3f),fz=fr(p.z/17.f);float x0=.1f+.3f*h2(pi,pj),x1=x0+.25f+.3f*h2(pi+9,pj),z0=.1f+.4f*h2(pi,pj+9),z1=z0+.2f+.3f*h2(pi+5,pj+5);
            float ex=fminf(fx-x0,x1-fx)*11.f,ez=fminf(fz-z0,z1-fz)*17.f;float e=fminf(ex,ez);if(e>0){tone*=.72f+.5f*h2(pi+3,pj+7);seal=fmaxf(seal,(1-sm(.03f,.05f+fw,e))*mid);}}
        col=mix(mix(BG,MUTED,.5f),BROWN,.06f)*.34f*tone;
        if(CRACKS>0&&fw<.08f){int ci,cj;float wx=p.x+.5f*(n2(p.x*.9f,p.z*.9f)-.5f),wz=p.z+.5f*(n2(p.x*.9f+31,p.z*.9f+7)-.5f);
            float e=crack_d(wx/6.5f,wz/6.5f,ci,cj)*6.5f;float m=sm(.28f,.5f,fbm2(p.x*.05f+11,p.z*.05f,3))*CRACKS;
            seal=fmaxf(seal,(1-sm(.022f,.034f+fw,e+.012f*(n2(p.x*9.f,p.z*9.f)-.5f)))*m*mid);
            float e2=crack_d(wx/1.3f+9,wz/1.3f,ci,cj)*1.3f;float m2=sm(.56f,.7f,fbm2(p.x*.09f+5,p.z*.09f+17,3))*CRACKS;
            gap=fmaxf(gap,(1-sm(.004f,.008f+fw,e2))*m2*near_);}
    }else{ // concrete slabs with sealed joints, broom marks and stains
        float sx=p.x/SLAB,sz=p.z/SLAB;int ci=floorf(sx),cj=floorf(sz);float jx=fabsf(fr(sx+.5f)-.5f)*SLAB,jz=fabsf(fr(sz+.5f)-.5f)*SLAB;float jd=fminf(jx,jz);
        seal=(1-sm(.014f,.022f+fw,jd))*mid;float tone=(.8f+.4f*h2(ci,cj))*(.8f+.4f*big)*(.9f+.2f*med);
        float broom=near_*(.08f*(n2(p.x*400.f,p.z*9.f)-.5f));float pit=near_*.25f*sm(.75f,.9f,n2(p.x*70.f,p.z*70.f));
        float stain=sm(.5f,.8f,fbm2(p.x*.5f+ci*3,p.z*.16f,4))*.3f+(1-sm(.0f,.5f,jd))*.18f;
        col=mix(MUTED,FG,.22f)*.36f*tone*(1+broom-pit)*(1-stain);
        if(CRACKS>0&&fw<.05f&&h2(ci*5+2,cj*7+1)<.3f*CRACKS){int a,b;float e=crack_d(p.x/2.6f+ci,p.z/2.6f+cj*3,a,b)*2.6f;gap=(1-sm(.004f,.008f+fw,e))*near_*sm(.3f,.6f,fbm2(p.x*.3f,p.z*.3f,2));}
        if(h2(ci*3+7,cj*5+3)<.12f){float fx=(fr(sx)-.5f)*SLAB,fz=(fr(sz)-.5f)*SLAB;float d=fmaxf(fabsf(fx)-SLAB*.5f,-99)+fabsf(fz)-SLAB*.5f+1.2f+.2f*n2(p.x*3,p.z*3);if(d>0)col=col*.8f;gap=fmaxf(gap,(1-sm(.004f,.01f+fw,fabsf(d)))*near_);}
    }
    if(pv.rubber>0)col=mix(col,INK*1.6f,sat(pv.rubber)*.82f);
    if(pv.paint>0){float wear=sm(.52f,.74f,fbm2(p.x*2.3f+7,p.z*2.3f,4))*.75f+near_*.3f*sm(.6f,.8f,n2(p.x*37.f,p.z*37.f));
        float m=pv.paint*(1-wear*(1-.5f*pv.paint))*(1-.7f*sat(pv.rubber));col=mix(col,pv.pcol*(.85f+.3f*med),m*.92f);}
    col=mix(col,INK*1.2f,seal*.9f);col=col*(1-.75f*gap);
    // water: a thin film everywhere, standing water in the low places
    float wet=1-pv.dry;float low=fbm2(p.x*.11f+5,p.z*.11f+2,4)+.05f*(n2(p.x*.9f,p.z*.9f)-.5f);if(pv.kind==2)low+=.06f*(1-sm(0,.9f,fminf(fabsf(fr(p.x/SLAB+.5f)-.5f),fabsf(fr(p.z/SLAB+.5f)-.5f))*SLAB));
    float pud=sm(PUDDLES-.035f,PUDDLES+.02f,low)*wet*(1-pv.nopud);
    s.alb=col*(1-.3f*wet)*(1-.5f*pud);
    s.refl=mixf(.016f+.012f*wet+.03f*seal,.11f,pud);s.fres=mixf(.07f*wet+.2f*seal,1.f,pud);s.rough=0;
    // the surface is never quite flat: slopes that the pixel grid can always resolve, so reflections wander but do not sparkle
    float amp=mixf(.0024f,.0016f,pud)*RIPPLE;float La=fmaxf(.6f,14*fw/cs),Lc=fmaxf(.3f,14*fw);float a=dot(p,al),c=dot(p,cr);
    auto slope=[&](float L1,float L2,float ph){float e=floorf(log2f(L1)),t=log2f(L1)-e;float l0=exp2f(e),l1=l0*2;float r=L2/L1;
        return mixf(n2(a/l0+ph,c/(l0*r)+ph*3),n2(a/l1+ph+17,c/(l1*r)+ph*3+5),t)-.5f;};
    float sa=slope(La,Lc,1.3f),sc=slope(La,Lc,47.7f);
    V3 n=v3(0,1,0)+al*(sa*amp*2)+cr*(sc*amp*2);
    if(pud>.5f&&RAINING>0&&dist<90){for(int k=0;k<2;k++){float cz=.45f+.3f*k;int i=floorf(p.x/cz+k*.37f),j=floorf(p.z/cz+k*.61f);
        float cx=(i-k*.37f+.2f+.6f*h2(i+k*77,j))*cz,cy=(j-k*.61f+.2f+.6f*h2(j+31,i+k*77))*cz;float ph=h2(i*3+k,j*5+2);float r0=ph*cz*.42f;
        float dx=p.x-cx,dz=p.z-cy;float dd=sqrtf(dx*dx+dz*dz)+1e-5f;float w=expf(-sq((dd-r0)/.012f))*(1-ph)*RAINING*sm(.03f,.008f,fw);n=n+v3(dx/dd,0,dz/dd)*(w*.2f*sinf((dd-r0)*260.f));}}
    s.n=norm(n);
}

// ---------- surfaces of this theme
static float TERM_LIT=1;
static void air_surf(const Prim&pr,const Hit&h,V3 p,V3 rd,float dist,Surf&s){
    float u,v,hu,hv;face_uv(pr,h,u,v,hu,hv);float fw=dist*.0005f;s.emis={0,0,0};
    switch(pr.mat){
    case M_ASIGN:{ // airport sign panel. cut: 0 yellow letters on black, 1 black on yellow, 2 white on red, 3 dark paint on the prim colour, 4 light paint, 5 pale light box with dark letters
        int id=(int)pr.par;float lit=pr.cutA;int st=pr.cut;bool face=pr.type==BOX&&h.face%3==2&&!(pr.cutC>0&&h.face>=3);
        if(!face){s.alb=st>=3&&st<5?pr.col:DARK*1.2f;s.refl=.15f;s.rough=.3f;break;}
        float sz=pr.cutB>0?pr.cutB:txt_fit(id,hu,hv);float ink=txt_cov(id,u,v-pr.cutD,sz,fw);
        float ed=fminf(hu-fabsf(u),hv-fabsf(v));float tube=.88f+.12f*cosf(v/hv*PI*1.4f);float mott=.94f+.1f*n2(u*5.f+pr.seed,v*5.f);
        float seam=fw<.02f?line_mask(u+hu,fmaxf(.9f,2*hu/roundf(fmaxf(1.f,2*hu/1.2f))),.006f,fw)*.25f:0;
        s.refl=.1f;s.rough=0;s.fres=.6f;
        if(st==0){float bw=fminf(.035f,hv*.09f),bo=fminf(.07f,hv*.16f);float bord=(1-sm(bw*.5f,bw*.5f+fw,fabsf(ed-bo)));float m=fmaxf(ink,bord);
            s.alb=DBG*.06f;s.emis=mix(YELLOW,ORANGE,.1f)*(lit*m*tube*mott)+mix(YELLOW,ORANGE,.1f)*(lit*.006f);}
        else if(st==1){s.alb=DBG*.1f;s.emis=mix(YELLOW,ORANGE,.1f)*(lit*(1-.985f*ink)*tube*mott*(1-seam));}
        else if(st==2){s.alb=DBG*.1f;s.emis=mix(mix(RED,BRIGHT_RED,.5f)*.55f*(1-seam),FOREGROUND*1.25f,ink)*(lit*tube*mott);}
        else if(st==5){s.alb=DBG*.1f;s.emis=mix(FOREGROUND,YELLOW,.25f)*(lit*(1-.975f*ink)*tube*mott*(1-seam));}
        else{float chip=sm(.6f,.74f,fbm2(u*7.f+pr.seed,v*7.f,3))*.5f;V3 tc=st==3?INK*1.5f:FOREGROUND*.62f;s.alb=mix(pr.col*(.85f+.3f*n2(u*3.f+pr.seed,v*3.f)),tc,ink*(1-chip));s.refl=.06f;s.fres=.5f;}
    }break;
    case M_FUSE:{
        const Jf&J=jf[(int)pr.par];V3 q=p-J.o;float lx=dot(q,J.r),ly=dot(q,J.u),lz=dot(q,J.f);float hy=ly-J.yc,R=J.R;float aa=fw*1.2f+.004f;float sd=lx>0?1.f:-1.f;
        float grime=fbm2(lz*.5f+J.seed,hy*1.6f,4),streak=sm(.5f,.85f,fbm2(lz*2.2f+J.seed*3,hy*.22f,3));
        V3 col=mix(J.body,J.belly,sm(-.36f*R+aa,-.42f*R-aa,hy));
        float sw=lz-(J.zsw+hy*1.15f);float acc=sm(aa,-aa,sw);acc=fmaxf(acc,sm(aa,-aa,fabsf(sw-.95f*J.k)-.22f*J.k)*.9f);col=mix(col,J.acc,acc);
        float frames=fw<.03f?line_mask(lz,1.06f,.012f,fw)*.1f+line_mask(hy,R*.47f,.012f,fw)*.07f:0;
        s.refl=.04f;s.rough=0;s.fres=.45f;
        if(J.dead){col=mix(col,mix(MUTED,BROWN,.35f)*.4f,.25f+.45f*sm(.35f,.7f,grime));col=col*(1-.5f*streak);col=mix(col,mix(GREEN,BG,.6f)*.25f,sm(.55f,.75f,fbm2(lz*.7f,hy*2.f+J.seed,4))*sm(.2f*R,.9f*R,hy)*.5f);s.refl=.02f;s.fres=.3f;}
        else col=col*(1-.16f*streak*sm(R*.3f,-R*.5f,hy))*(.93f+.14f*grime);
        col=col*(1-frames);
        // words: the name above the windows near the nose, the number low on the tail
        if(J.title>=0){float tu=sd*(lz-J.ztitle),tv=hy-(J.wy+.92f*J.k);float c=txt_cov(J.title,tu,tv,.118f*J.k,fw);col=mix(col,J.dead?col*.55f:mix(J.acc,BG,.6f)*.4f,c);}
        if(J.pid>=0){float tu=sd*(lz-J.zpid),tv=hy-(J.wy-.95f*J.k);float c=txt_cov(J.pid,tu,tv,.062f*J.k,fw);col=mix(col,INK*2.f,c*.9f);}
        s.alb=col;
        // doors
        for(int k=0;k<2;k++){float dz=fabsf(lz-J.zd[k]),dy=fabsf(hy-(J.wy-.25f))-.98f;float d=fmaxf(dz-.44f,dy);if(fabsf(d)<.012f+aa&&fw<.04f)s.alb=s.alb*(.55f+.45f*sm(0,.012f+aa,fabsf(d)));
            if(d<0){float wd=sqrtf(sq(lz-J.zd[k])+sq((hy-J.wy-.1f)*.8f));if(wd<.1f){s.alb=BG*.1f;s.refl=.3f;}}}
        // cabin windows
        if(lz>J.zw0&&lz<J.zw1&&fabsf(lz-J.zd[0])>.75f&&fabsf(lz-J.zd[1])>.75f){const float pt=.54f;int wi=floorf((lz-J.zw0)/pt);float wz=(lz-J.zw0)-(wi+.5f)*pt,wv=hy-J.wy;
            float d=sqrtf(sq(fmaxf(fabsf(wz)-.05f,0))+sq(fmaxf(fabsf(wv)-.095f,0)))-.075f;float a2=fminf(aa,.09f);float m=sm(a2,-a2,d);
            if(m>0){float hsh_=h2(wi*2+(sd>0),J.seed*7+3);
                if(J.dead){s.alb=mix(s.alb,mix(FG,MUTED,.3f)*.4f*(.8f+.4f*h2(wi,J.seed)),m);}
                else{bool lit=hsh_<J.cabin;float shade_=h2(wi*2+(sd>0),J.seed*5+1);float blind=shade_<.3f?sm(-.02f,.03f,wv-.19f+.5f*shade_):0;
                    V3 c=mix(WARM,FG,.25f+.3f*h2(wi/7,J.seed));float in=(.55f+.45f*sm(-.1f,.1f,wv))*(1-.8f*blind)*(1-.5f*sm(.045f,.02f,fabsf(wz+.02f))*sm(.0f,-.06f,wv)*(h2(wi,J.seed+9)<.4f));
                    V3 e=lit?c*(2.4f*in):BBLU*.02f;s.alb=mix(s.alb,BG*.08f,m);s.emis=e*m;if(m>.5f){s.refl=.2f;}
                    float rim=sm(.03f,.0f,fabsf(d+.012f));s.alb=mix(s.alb,J.body*.5f,rim*(1-m)*.0f);}}}
        // flight deck windows on the nose
        if(lz>J.znc){float qz=(lz-J.znc)/J.nrz,qy=hy/R,qx=fabsf(lx)/R;float lon=atan2f(qx,qz)*57.3f;
            float top=.50f-.0016f*lon,bot=.20f+.0030f*lon+ (lon>52?(lon-52)*.012f:0);
            if(qz>.25f&&lon<76&&qy>bot-.03f&&qy<top+.03f){float post=fminf(fminf(fabsf(lon-1.5f)-1.5f,fabsf(lon-30)-1.6f),fabsf(lon-54)-1.6f);
                float e=fminf(fminf(qy-bot,top-qy)*R,fminf(post,76-lon)*.035f*R);float m=sm(-.01f-aa,.01f+aa,e-.02f);
                V3 g=BG*.06f;s.alb=mix(s.alb*(1-.6f*sm(.06f,.0f,-e+ .0f)*(e<.02f)),g,m);if(m>.5f){s.refl=.14f;s.fres=1;s.emis=J.dead?v3(0,0,0):mix(BBLU,CYAN,.4f)*(.05f*sm(bot,bot+.12f,qy)*sm(top,bot,qy));
                    if(J.dead)s.alb=mix(FG,MUTED,.4f)*.33f;}}
            if(fw<.03f){float rs=fabsf(qz-.80f)*J.nrz;if(rs<.012f+aa)s.alb=s.alb*.75f;}}
    }break;
    case M_WING:{ // cut: 0 wing and tailplane, 1 fin with its mark, 2 parts in the accent colour
        const Jf&J=jf[(int)pr.par];V3 q=p-J.o;float lx=dot(q,J.r),ly=dot(q,J.u),lz=dot(q,J.f);float aa=fw*1.2f+.004f;
        float g=fbm2(lx*.8f+J.seed,lz*.8f,4);float lines=fw<.03f?(line_mask(lx,1.5f*J.k,.012f,fw)+line_mask(lz+lx*.2f,1.1f*J.k,.012f,fw))*.12f:0;
        V3 col=mix(MUTED,FG,.42f)*.5f;if(pr.cut==2)col=J.acc;
        if(pr.cut==1){col=J.acc;float sd=lx>0?1.f:-1.f;float tu=sd*(lz-J.finz),tv=ly-J.finy;float rr=sqrtf(tu*tu+tv*tv)/J.finsz;
            float ringm=sm(aa/J.finsz,-aa/J.finsz,fabsf(rr-1.f)-.085f);float c=J.mark>=0?txt_cov(J.mark,tu,tv,J.finsz*.21f,fw,1.15f):0;col=mix(col,J.dead?col*1.5f:FG*.66f,fmaxf(ringm,c));
            lines+=fw<.03f?line_mask(lz-(J.finz-J.finsz*1.25f)+ (ly-J.finy)*.38f,400,.02f,fw)*.3f:0;}
        s.refl=.06f;s.rough=0;s.fres=.8f;
        if(J.dead){col=mix(col,mix(MUTED,BROWN,.35f)*.4f,.3f+.4f*sm(.35f,.7f,g));s.refl=.02f;s.fres=.3f;}
        s.alb=col*(.88f+.24f*g)*(1-lines);
    }break;
    case M_NAC:{ // engine cowl in the accent colour
        const Jf&J=jf[(int)pr.par];V3 q=p-J.o;float lz=dot(q,J.f),ly=dot(q,J.u);float g=fbm2(lz*1.5f+J.seed,ly*1.5f,3);
        float seam=fw<.03f?line_mask(lz,1.35f*J.k,.014f,fw)*.25f:0;float st=sm(.5f,.85f,fbm2(lz*3.f+pr.seed,ly*.3f,3))*.25f;
        s.alb=mix(J.acc,J.body,.0f)*(.85f+.3f*g)*(1-seam)*(1-st);s.refl=.07f;s.rough=0;s.fres=.8f;
        if(J.dead){s.alb=mix(s.alb,mix(MUTED,BROWN,.35f)*.4f,.5f);s.refl=.02f;s.fres=.3f;}
    }break;
    case M_FAN:{ // the front of an engine: swept blades around a spinner
        s.alb=INK*2.f;s.refl=.03f;s.rough=.4f;if(pr.type!=CYL||h.face!=1)break;
        float x=h.lp.x,z=h.lp.z;float R=pr.h.x;float r=sqrtf(x*x+z*z)/R;float ang=atan2f(z,x);const int N=22;
        float ph=ang*N/(2*PI)+r*2.4f+pr.par;float b=fr(ph);float blade=sm(0,.12f,b)*sm(1,.72f,b);float aa=sm(.3f,1.2f,fw*N/(R*r+.01f));blade=mixf(blade,.5f,aa);
        float tone=(.25f+.75f*sm(.2f,.95f,b))*blade;
        s.alb=mix(MUTED,FG,.5f)*(.08f+.7f*tone)*(.6f+.4f*r);s.refl=.2f*blade;s.rough=.3f;
        s.n=norm(s.n+(pr.Vv*(-sinf(ang))+pr.Wv*cosf(ang))*((b-.5f)*.9f*(1-aa)));
        if(r<.3f)s.alb=INK*3.f;if(r>.975f)s.alb=INK*2.f;
    }break;
    case M_RIB:{ // corrugated sheet; par = pitch
        float w=pr.par>0?pr.par:.25f;float along=pr.type==BOX?(h.face%3==1?h.lp.x:(h.face%3==0?h.lp.z:h.lp.x)):h.lp.x;if(pr.cut==1&&pr.type==BOX)along=h.face%3==1?h.lp.z:h.lp.y;
        float k=fr(along/w);float far_=sm(.15f,.5f,fw/w);float m=mixf(.5f-.5f*cosf(k*2*PI),.5f,far_);
        float st=sm(.4f,.8f,fbm2(u*.6f+pr.seed,v*.12f,4));float rust=sm(.62f,.8f,fbm2(u*.35f+pr.seed*3,v*.5f,4));
        s.alb=mix(pr.col*(.45f+.9f*m)*(1-.4f*st),mix(BROWN,ORANGE,.3f)*.2f,rust*.5f)*(1+.5f*sm(.0f,.03f,0));s.refl=.05f;s.rough=.35f;
        if(far_<1&&pr.type==BOX){V3 t=h.face%3==1?(pr.cut==1?pr.Wv:pr.U):(pr.cut==1?pr.Vv:(h.face%3==0?pr.Wv:pr.U));s.n=norm(s.n+t*(sinf(k*2*PI)*.55f*(1-far_)));}
    }break;
    case M_WIN:{ // a window pane with a lit room painted on it. par: brightness
        float ed=fminf(hu-fabsf(u),hv-fabsf(v));s.alb=BG*.08f;s.refl=.12f;s.rough=0;float Lk=pr.par;
        if(ed<.03f){s.alb=ed<.012f?PALE*1.1f:INK*3.f;s.refl=.05f;break;}
        float nv=v/hv;float g=.45f+.55f*sm(-1,1,nv);float strip=sm(.72f,.8f,nv);float fur=sm(-.3f,-.4f,nv)*sm(.4f,.5f,n2(u*1.3f+pr.seed,3.f));
        V3 c=mix(WARM,FG,.2f+.5f*h2(pr.seed,17));if(h2(pr.seed,5)<.2f)c=mix(BBLU,FG,.4f);
        s.emis=c*(Lk*(.7f*g*(1-.6f*fur)+.8f*strip));
    }break;
    case M_TERM:{ // the terminal's glass front: tall panes between mullions, floors, lit halls inside
        s.alb=BG*.1f;s.refl=.1f;s.rough=0;if(pr.type==BOX&&h.face%3==1){s.alb=mix(MUTED,BG,.4f)*.3f;s.refl=.03f;s.rough=.5f;break;}
        float uu=u+hu,vv=v+hv;const float bay=1.5f,fl=4.2f;float mu=line_mask(uu,bay,.07f,fw),mf=line_mask(vv,fl,.38f,fw),col6=line_mask(uu,bay*6,.36f,fw);
        int bi=floorf(uu/bay),fi=floorf(vv/fl);float fv=fr(vv/fl);
        float hall=.5f+.5f*n2(uu*.07f+fi*9+pr.seed,1.5f);float ceil_=sm(.72f,.86f,fv);float deep=.3f+.7f*sm(.05f,.7f,fv);
        float fig=0;{int ki=floorf(uu/.9f);float kx=(fr(uu/.9f)-.5f)*.9f;if(h2(ki,fi*13+pr.seed)<.3f){float hh=.34f+.06f*h2(ki+5,fi);float py=fv*fl-.4f;float bd=fmaxf(fabsf(kx)-.16f*sm(1.75f,1.2f,py+.0f)-.02f,py-1.45f);float hd=sqrtf(kx*kx+sq(py-1.6f))-.11f;fig=sm(.02f,-.02f,fminf(bd,hd))*sm(.38f,.45f,py);(void)hh;}}
        float sign_=(fi==1&&h2(bi/5,pr.seed)<.35f&&fv>.5f&&fv<.64f&&(bi%5)>0&&(bi%5)<4)?1.f:0.f;
        V3 c=mix(mix(WARM,FG,.5f),mix(BBLU,FG,.5f),sm(.35f,.75f,n2(uu*.03f+pr.seed,fi*.7f)));
        V3 e=c*(pr.par*TERM_LIT*hall*(.5f*deep+1.4f*ceil_)*(1-.75f*fig))+mix(CYAN,GREEN,h2(bi/5,3))*(sign_*2.5f*pr.par);
        float frame=fmaxf(fmaxf(mu,mf),col6);s.emis=e*(1-frame);if(frame>.5f){s.alb=mix(MUTED,FG,.3f)*.3f;s.refl=.05f;s.rough=.3f;}
    }break;
    case M_RAINDROP:{s.alb=pr.col;s.emis=pr.col*.012f;s.refl=0;s.rough=.6f;}break;
    case M_SOCK:{float k=fr(h.lp.y/pr.par*.5f);s.alb=k<.5f?mix(ORANGE,RED,.5f)*.6f:FG*.6f;s.alb=s.alb*(.7f+.6f*fbm3(p*v3(9,9,9),3));s.rough=.7f;s.refl=0;}break;
    case M_CAB:{ // vehicle paint with panel lines
        float g=fbm2(u*2.f+pr.seed,v*2.f,3);float chipm=sm(.66f,.8f,fbm2(u*9.f+pr.seed,v*9.f,3))*(1-sm(0,.12f,fminf(hu-fabsf(u),hv-fabsf(v))));
        float st=sm(.45f,.85f,fbm2(u*3.f+pr.seed,v*.3f,3))*.25f;s.alb=mix(pr.col*(.85f+.3f*g)*(1-st),mix(MUTED,BROWN,.4f)*.3f,chipm);s.refl=.07f;s.rough=0;s.fres=.7f;
    }break;
    default:break;
    }
}
static void air_init(){kit_init();font_init();USER_SURF=air_surf;GROUND_USER=air_ground;
    INK=DARKER_BACKGROUND*.3f;PAINT=P_YEL;GLOW_A=WARM;GLOW_B=mix(FG,BYEL,.4f);GLOW_C=mix(BBLU,FG,.4f);
    DUSK=0;CLOUDS=.7f;HILLS=0;STARS=.6f;CITY_GLOW=.5f;WET=.8f;PUDDLES=.55f;SHIN_MAX=60;
    FOG_ALB=mix(FG,BBLU,.25f);FOG_AMB=mix(LBG,BLUE,.18f)*.07f;AMB_SKY=mix(LBG,BLUE,.3f)*.12f;AMB_GND=mix(BG,MAGENTA,.1f)*.04f;WHITE_TINT=mix(FG,BYEL,.25f)*1.1f;
}
static inline float yaw_to(V3 f){return atan2f(-f.x,f.z);}
static inline V3 fwd_of(float yaw){return v3(-sinf(yaw),0,cosf(yaw));}
static void rotA_lights(size_t l0,V3 pivot,V3 ax,float ang){ax=norm(ax);float cs=cosf(ang),sn=sinf(ang);auto rv=[&](V3 a){return a*cs+cross(ax,a)*sn+ax*(dot(ax,a)*(1-cs));};
    for(size_t i=l0;i<lights.size();i++){Light&l=lights[i];l.pos=pivot+rv(l.pos-pivot);l.dir=rv(l.dir);}}
static void place(size_t i0,size_t l0,V3 pos,float yaw){rotY(i0,v3(0,0,0),yaw);move(i0,pos);rotY_lights(l0,v3(0,0,0),yaw);for(size_t i=l0;i<lights.size();i++)lights[i].pos+=pos;}
static void glowball(V3 p,V3 col,float r,float em,float I,float rng=0){pen(M_GLOW,BG);penEmis=col*fminf(em,7.f);sph(p,r);if(I>0){int i=lamp(p,col*I,v3(0,-1,0),-2,-2,0,.05f);if(rng>0)lights[i].range=rng;}}
static void glass(float k=.9f,float refl=.05f){pen(M_PLAIN,BG,refl,0);penGlass=k;}

// ---------- lights in and beside the pavement
// raised edge light: a coloured glass dome on a short stem
static void edge_light(V3 p,V3 col,float I=9,float h=.32f){
    pen(M_PLAIN,mix(YELLOW,ORANGE,.3f)*.4f,.1f,.4f);cyl(p,p+v3(0,.02f,0),.11f);rcone(p,p+v3(0,h-.09f,0),.03f,.024f);cyl(p+v3(0,h-.1f,0),p+v3(0,h-.06f,0),.05f);
    pen(M_GLOW,BG);penEmis=col*6.5f;cyl(p+v3(0,h-.06f,0),p+v3(0,h,0),.042f);sph(p+v3(0,h,0),.042f);
    lamp(p+v3(0,h+.1f,0),col*I,v3(0,-1,0),-2,-2,0,.05f);
}
// light set flush into the pavement
static void inset_light(V3 p,V3 col,float I=5){
    pen(M_PLAIN,STEEL2*1.2f,.2f,.3f);cyl(p,p+v3(0,.012f,0),.11f);pen(M_GLOW,BG);penEmis=col*6.5f;ell(p+v3(0,.012f,0),v3(.05f,.022f,.05f));
    lamp(p+v3(0,.14f,0),col*I,v3(0,-1,0),-2,-2,0,.04f);
}
// a pair of amber lamps under hoods, beside a holding point
static void guard_light(V3 p,float yaw,int on=0){size_t i0=prims.size(),l0=lights.size();
    pen(M_PLAIN,mix(YELLOW,ORANGE,.3f)*.45f,.1f,.4f);cyl(v3(0,0,0),v3(0,.5f,0),.035f);cyl(v3(0,0,0),v3(0,.02f,0),.14f);pen(M_PLAIN,DARK,.15f,.3f);box(v3(0,.72f,0),v3(.34f,.2f,.09f));
    for(int k=0;k<2;k++){float x=k?-.16f:.16f;pen(M_PLAIN,DARK*.8f,.1f);cyl(v3(x,.72f,.09f),v3(x,.72f,.27f),.13f);bool lit=k==on;pen(M_GLOW,BG);penEmis=mix(YELLOW,ORANGE,.35f)*(lit?7.f:.25f);cyl(v3(x,.72f,.09f),v3(x,.72f,.1f),.105f);
        if(lit)lamp(v3(x,.72f,.6f),mix(YELLOW,ORANGE,.35f)*26,v3(0,-.2f,1),-.2f,.6f,0,.1f);}
    place(i0,l0,p,yaw);}
// row of four slope lights beside a runway (two red, two white)
static void slope_lights(V3 p,V3 across,float yaw){for(int i=0;i<4;i++){V3 q=p+across*(i*2.4f);size_t i0=prims.size(),l0=lights.size();
        pen(M_PLAIN,mix(ORANGE,RED,.4f)*.4f,.1f,.4f);box(v3(0,.42f,0),v3(.42f,.13f,.5f));for(float x:{-.3f,.3f})cyl(v3(x,0,-.3f),v3(x,.3f,-.3f),.025f);cyl(v3(0,0,.3f),v3(0,.3f,.3f),.025f);
        V3 c=i<2?RED:FG;pen(M_GLOW,BG);penEmis=c*7;box(v3(0,.42f,.5f),v3(.3f,.06f,.006f));lamp(v3(0,.5f,.9f),c*30,v3(0,.1f,1),-.2f,.6f,0,.1f);place(i0,l0,q,yaw);}}
// approach bar: a short row of white lamps on a low frame
static void approach_bar(V3 c,V3 across,int n,float sp,float h,V3 col,float I){
    pen(M_PLAIN,mix(YELLOW,ORANGE,.3f)*.4f,.1f,.4f);V3 a=c-across*((n-1)*sp*.5f),b=c+across*((n-1)*sp*.5f);if(h>.5f){cyl(a+v3(0,h,0),b+v3(0,h,0),.03f);for(V3 e:{a,b})cyl(e,e+v3(0,h,0),.035f);}
    for(int i=0;i<n;i++){V3 q=a+across*(i*sp)+v3(0,h,0);pen(M_PLAIN,DARK,.1f);cyl(q,q+v3(0,.1f,0),.05f);pen(M_GLOW,BG);penEmis=col*7;sph(q+v3(0,.13f,0),.05f);lamp(q+v3(0,.3f,0),col*I,v3(0,-1,0),-2,-2,0,.05f);}
}

// ---------- signs
struct Panel{const char*txt;int style;float w;};
// an airport sign: one or more lit panels side by side in a dark housing on short legs. c = centre of the foot line, n = the way it faces
static void asign(V3 c,V3 n,std::initializer_list<Panel> ps,float hh=.45f,float lit=2.2f,float leg=.35f){
    V3 r=wright(n);float W=0;for(const Panel&p:ps)W+=p.w;float x=-W*.5f;V3 m=c+v3(0,leg+hh,0);
    pen(M_PLAIN,DARK*1.1f,.15f,.3f);boxF(m,v3(W*.5f+.05f,hh+.05f,.11f),cross(UP,n),UP,n);
    for(const Panel&p:ps){penSeed=int(x*31)+7;pen(M_ASIGN,DBG*.2f,.1f,0);penPar=txt_id(p.txt);int i=boxF(m+r*(x+p.w*.5f),v3(p.w*.5f-.012f,hh,.118f),cross(UP,n),UP,n);prims[i].cut=p.style;prims[i].cutA=lit;prims[i].cutB=0;prims[i].cutC=0;prims[i].cutD=0;
        V3 lc=p.style==2?mix(RED,FG,.35f):p.style==0?mix(YELLOW,ORANGE,.1f)*.35f:mix(YELLOW,ORANGE,.1f);for(int s=-1;s<=1;s+=2)lamp(m+r*(x+p.w*.5f)+n*(s*(.5f+hh)),lc*(lit*p.w*hh*2.6f),n*float(s),-.15f,.5f,0,p.w*.3f);
        x+=p.w;}
    pen(M_PLAIN,mix(YELLOW,ORANGE,.3f)*.4f,.1f,.4f);int nl=std::max(2,int(W/1.1f)+1);for(int i=0;i<nl;i++){V3 q=c+r*(-W*.5f+.2f+(W-.4f)*i/(nl-1));cyl(q,q+v3(0,leg,0),.035f);cyl(q,q+v3(0,.02f,0),.1f);cyl(q+v3(0,leg*.5f,0),q+v3(0,leg*.5f+.03f,0),.045f);}
}
// a big board on two posts. style as M_ASIGN; one-sided
static int big_board(V3 c,V3 n,float hw,float hh,const char*txt,int style,float lit,float post=0,float sz=0){
    V3 r=wright(n);pen(M_PLAIN,DARK*1.1f,.15f,.3f);{int j=boxF(c-n*.02f,v3(hw+.07f,hh+.07f,.13f),cross(UP,n),UP,n);prims[j].nomir=1;}
    penSeed=int(hw*91);pen(M_ASIGN,DBG*.2f,.1f,0);penPar=txt_id(txt);int i=boxF(c,v3(hw,hh,.125f),cross(UP,n),UP,n);prims[i].nomir=1;prims[i].cut=style;prims[i].cutA=lit;prims[i].cutB=sz;prims[i].cutC=1;prims[i].cutD=0;
    V3 lc=style==2?mix(RED,FG,.35f):style==0?mix(YELLOW,ORANGE,.1f)*.4f:style==5?mix(FG,YELLOW,.25f):mix(YELLOW,ORANGE,.1f);
    if(lit>0)lamp(c+n*(.7f+hw*.35f),lc*(lit*hw*hh*2.4f),n,-.1f,.5f,0,hw*.4f);
    if(post>0){pen(M_PLAIN,STEEL*1.2f,.012f,.5f);for(int s=-1;s<=1;s+=2){V3 q=c+r*(s*hw*.72f)-n*.2f;q.y=0;cyl(q,q+v3(0,c.y+hh,0),.07f*post);cyl(q,q+v3(0,.04f,0),.2f*post);bolts(q+v3(0,.04f,0),UP,.16f*post,6);}
        V3 a=c+r*(-hw*.72f)-n*.2f,b=c+r*(hw*.72f)-n*.2f;for(float y:{-hh*.6f,hh*.6f})cyl(a+v3(0,y,0),b+v3(0,y,0),.03f);}
    return i;
}
// words painted on a wall or a vehicle: a thin plate in the wall's colour
static int painted(V3 c,V3 n,float hw,float hh,const char*txt,V3 bg,bool light=false,float sz=0){
    pen(M_ASIGN,bg,.06f,0);penPar=txt_id(txt);int i=boxF(c,v3(hw,hh,.006f),cross(UP,n),UP,n);prims[i].cut=light?4:3;prims[i].cutA=0;prims[i].cutB=sz;prims[i].cutC=0;prims[i].cutD=0;return i;}

// ---------- steel and buildings
static void arc_roof(V3 c,float hw,float hz,float rise,V3 col,float pitch=.3f,int n=10){ // barrel roof along z, eaves at c.y
    for(int i=0;i<n;i++){float a0=-1+2.f*i/n,a1=-1+2.f*(i+1)/n;auto P=[&](float a){return c+v3(a*hw,rise*(1-a*a),0);};V3 p0=P(a0),p1=P(a1);
        penSeed=i*3+int(c.x);pen(M_RIB,col,.05f,.35f);penPar=pitch;int id=beam(p0,p1,.05f,hz);prims[id].cut=1;}
}
// hangar: ribbed walls, barrel roof, sliding doors part open with light inside. Front faces +z before the turn.
static void hangar(V3 c,float yaw,float hw,float hz,float hh,float open,V3 col,const char*name,int seed){
    size_t i0=prims.size(),l0=lights.size();penSeed=seed*71;
    for(int s=-1;s<=1;s+=2){pen(M_RIB,col,.05f,.35f);penPar=.3f;box(v3(s*hw,hh*.5f,0),v3(.12f,hh*.5f,hz));}
    pen(M_RIB,col*.9f,.05f,.35f);penPar=.3f;box(v3(0,hh*.5f,-hz),v3(hw,hh*.5f,.12f));
    float rise=hw*.32f;arc_roof(v3(0,hh,0),hw+.4f,hz+.5f,rise,col*.85f,.35f,12);
    // gable ends above the doors: strips under the arc
    for(int s=-1;s<=1;s+=2)for(int i=0;i<8;i++){float a0=i/8.f,a1=(i+1)/8.f;float y0=rise*(1-sq(a1));if(y0<.05f)continue;for(int sd=-1;sd<=1;sd+=2){pen(M_RIB,col*.9f,.05f,.35f);penPar=.3f;box(v3(sd*(a0+a1)*.5f*hw,hh+y0*.5f,s*hz),v3((a1-a0)*.5f*hw,y0*.5f,.1f));}}
    // door frame and the sliding leaves
    float dh=hh-.8f;pen(M_PLAIN,STEEL*1.2f,.15f,.3f);box(v3(0,dh+.25f,hz+.05f),v3(hw,.25f,.2f));
    int nl=6;float lw=2*hw/nl;float gap=open*hw;
    for(int i=0;i<nl;i++){float x=-hw+(i+.5f)*lw;float sh=0;if(x>0&&x-lw*.5f<gap)sh=fminf(gap,hw-lw*.5f-x+ (nl/2-1-(i-nl/2))*.0f);if(x<0&&x+lw*.5f>-gap)sh=-fminf(gap,hw-lw*.5f+x);
        float xx=x+sh*1.f;if(fabsf(xx)<gap*.98f)continue;xx=fmaxf(-hw+lw*.5f,fminf(hw-lw*.5f,xx));float zz=hz+.12f+.14f*(i%3);
        penSeed=seed*5+i;pen(M_RIB,col*1.1f,.05f,.35f);penPar=.22f;int id=box(v3(xx,dh*.5f,zz),v3(lw*.5f-.03f,dh*.5f,.05f));prims[id].cut=0;
        penSeed=seed+i;pen(M_WIN,BG,.2f,0);penPar=open>0?.5f:.0f;box(v3(xx,dh*.62f,zz+.052f),v3(lw*.5f-.5f,.55f,.006f));
        pen(M_HAZ,PAINT);penPar=.16f;box(v3(xx,.22f,zz+.052f),v3(lw*.5f-.05f,.2f,.005f));}
    // inside: floor glow, roof trusses, strip lights
    if(open>0){pen(M_PLAIN,STEEL,.15f,.3f);for(float z=-hz+3;z<hz;z+=6)truss(v3(-hw,hh-1.2f,z),v3(hw,hh-1.2f,z),1.1f,.05f);
        for(float z=-hz+4;z<hz-1;z+=8)for(float x=-hw*.6f;x<=hw*.61f;x+=hw*.6f){pen(M_GLOW,BG);penEmis=mix(FG,BYEL,.4f)*9;box(v3(x,hh-1.5f,z),v3(.9f,.04f,.12f));lamp(v3(x,hh-2.f,z),mix(FG,BYEL,.45f)*(hh*hh*2.6f),v3(0,-1,0),-.2f,.6f,0,.6f);}
        pen(M_STONE,mix(MUTED,FG,.3f)*.5f,.05f);penPar=3;box(v3(0,.01f,0),v3(hw-.15f,.012f,hz-.15f));}
    // name over the doors, lamps on the gable, a vent row, a side door
    if(name)painted(v3(0,hh+rise*.42f,hz+.11f),Z,fminf(hw*.4f,3.6f),.75f,name,col*.9f,true);
    for(float x:{-hw*.55f,hw*.55f}){pen(M_PLAIN,DARK,.2f);box(v3(x,hh+.1f,hz+.35f),v3(.3f,.07f,.16f));pen(M_GLOW,BG);penEmis=WARM*20;box(v3(x,hh+.02f,hz+.36f),v3(.25f,.012f,.12f));lamp(v3(x,hh-.4f,hz+.9f),WARM*190,v3(0,-1,.25f),.2f,.8f,0,.3f);}
    glowball(v3(0,hh+rise+.5f,0),BRED,.1f,40,5);pen(M_PLAIN,DARK,.2f);cyl(v3(0,hh+rise,0),v3(0,hh+rise+.45f,0),.03f);
    for(float z=-hz*.6f;z<hz*.7f;z+=hz*.6f){pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(0,hh+rise-.1f,z),v3(0,hh+rise+.5f,z),.4f);dome(v3(0,hh+rise+.5f,z),v3(.55f,.25f,.55f));}
    place(i0,l0,c,yaw);
}
// terminal: a long hall with a glass front towards n, a roof slab that sails out, columns. c = centre of the foot of the front
static void terminal(V3 c,V3 n,float hw,float hh,float depth,int seed,float lit=1.6f){
    V3 r=wright(n);penSeed=seed*37;pen(M_TERM,BG,.12f,0);penPar=lit;boxF(c-n*(depth*.5f)+v3(0,hh*.5f,0),v3(hw,hh*.5f,depth*.5f),cross(UP,n),UP,n);
    pen(M_PANEL,mix(MUTED,FG,.25f)*.45f,.1f,.3f);penPar=2.4f;boxF(c-n*(depth*.5f-1.6f)+v3(0,hh+.45f,0),v3(hw+1.5f,.45f,depth*.5f+2.2f),cross(UP,n),UP,n);
    pen(M_PLAIN,mix(MUTED,FG,.3f)*.5f,.12f,.3f);for(float x=-hw;x<=hw+.1f;x+=9){V3 q=c+r*x+n*2.6f;rcone(q,q+v3(0,hh,0),.28f,.2f);cyl(q,q+v3(0,.5f,0),.4f);}
    for(float x=-hw+4.5f;x<hw;x+=9){V3 q=c+r*x+n*2.f+v3(0,hh-.12f,0);pen(M_GLOW,BG);penEmis=mix(FG,BYEL,.3f)*10;boxF(q,v3(1.6f,.03f,.12f),r,UP,n);lamp(q-v3(0,.5f,0),mix(FG,BYEL,.3f)*130,v3(0,-1,0),-.1f,.6f,0,.6f);}
    Rng R{(uint32_t)seed*91u+3};for(int i=0;i<int(hw/7);i++){V3 q=c+r*((R.f()*2-1)*hw*.9f)-n*(2+R.f()*(depth-4))+v3(0,hh+.9f,0);float sx=1+R.f()*2,sy=.5f+R.f()*1.2f;
        if(R.f()<.6f){pen(M_LOUVRE,STEEL*1.2f,.1f);penPar=.1f;boxF(q+v3(0,sy,0),v3(sx,sy,1+R.f()),cross(UP,n),UP,n);}else{pen(M_TANK,STEEL2,.2f,.3f);penPar=1.2f;cyl(q,q+v3(0,sy*2,0),.5f+R.f()*.5f);}}
}
// jet bridge from a terminal wall at a (height h) out to b: rotunda, two ribbed tunnels, cab with a hood, wheeled column
static void jet_bridge(V3 a,V3 b,float h,int seed){
    V3 d=b-a;d.y=0;float L=len(d);d=d/L;V3 s=cross(UP,d);V3 A=a+v3(0,h,0),B=b+v3(0,h-.25f,0),M=mix(A,B,.52f);penSeed=seed*17;
    pen(M_RIB,mix(MUTED,FG,.35f)*.5f,.06f,.35f);penPar=.22f;int id=beam(A,M,1.25f,1.05f);prims[id].cut=0;id=beam(M-d*.4f,B,1.15f,.95f);prims[id].cut=0;
    for(int k=-1;k<=1;k+=2){pen(M_WIN,BG,.2f,0);penPar=.9f;penSeed=seed+k;beam(A+s*(k*1.06f)+v3(0,.3f,0)+d*.8f,M+s*(k*1.06f)+v3(0,.3f,0)-d*.8f,.35f,.006f);penSeed=seed+k+5;beam(M+s*(k*.96f)+v3(0,.3f,0)+d*.5f,B+s*(k*.96f)+v3(0,.3f,0)-d*1.6f,.32f,.006f);}
    pen(M_PANEL,mix(MUTED,FG,.3f)*.5f,.1f,.3f);penPar=1.2f;cyl(A-v3(0,1.4f,0),A+v3(0,1.5f,0),1.7f);pen(M_PLAIN,STEEL*1.2f,.15f);cyl(v3(A.x,0,A.z),A-v3(0,1.4f,0),.35f);cyl(A+v3(0,1.5f,0),A+v3(0,1.6f,0),1.8f);
    pen(M_PANEL,mix(MUTED,FG,.3f)*.5f,.1f,.3f);penPar=1.2f;cyl(B-v3(0,1.3f,0),B+v3(0,1.35f,0),1.5f);cyl(B+v3(0,1.35f,0),B+v3(0,1.45f,0),1.6f);
    pen(M_RIB,INK*3.f,.03f,.5f);penPar=.12f;id=boxF(B+d*1.5f+s*.0f,v3(.5f,1.2f,1.15f),d,UP,s);prims[id].cut=0; // the hood that meets the door
    V3 col=mix(M,B,.55f);pen(M_PLAIN,STEEL*1.2f,.15f,.3f);for(int k=-1;k<=1;k+=2)cyl(v3(col.x,0,col.z)+s*(k*1.3f)+v3(0,.5f,0),col+s*(k*1.3f)-v3(0,1.2f,0),.12f);beam(col+s*-1.5f-v3(0,1.25f,0),col+s*1.5f-v3(0,1.25f,0),.14f,.14f);
    beam(v3(col.x,.55f,col.z)-s*1.6f,v3(col.x,.55f,col.z)+s*1.6f,.16f,.3f);for(int k=-1;k<=1;k+=2){pen(M_TREAD,INK*3,.03f);V3 w=v3(col.x,.42f,col.z)+s*(k*1.3f);cyl(w-s*.2f,w+s*.2f,.42f);}
    pen(M_HAZ,PAINT);penPar=.14f;boxF(v3(col.x,.55f,col.z)+d*.31f,v3(1.6f,.16f,.004f),s,UP,d);
    glowball(B+v3(0,1.65f,0),mix(YELLOW,ORANGE,.4f),.09f,30,14);
    lamp(M-v3(0,1.6f,0),WARM*60,v3(0,-1,0),-.1f,.5f,0,.4f);
}
// control tower: tapering shaft with a stair core, a gallery, the glazed cab leaning outwards, roof with rail, masts and the turning beacon.
// Returns the centre of the cab floor. cabR = radius of the cab at the sill.
static V3 tower(V3 b,float h,float cabR=5.2f,float lit=1,bool beams=true,float beam_yaw=.6f,unsigned desks=0x2aa,float beamI=1){
    const int N=10;
    // shaft: an octagon-ish column of concrete with board marks, and a slimmer service core beside it
    pen(M_STONE,mix(MUTED,FG,.3f)*.5f,.04f);penPar=2.4f;penSeed=11;rcone(b,b+v3(0,h-5,0),3.3f,2.5f);
    pen(M_STONE,mix(MUTED,FG,.25f)*.45f,.04f);penPar=1.8f;box(b+v3(-3.4f,(h-8)*.5f,0),v3(1.3f,(h-8)*.5f,1.5f));
    for(float y=6;y<h-10;y+=5.5f){penSeed=int(y);pen(M_WIN,BG,.2f,0);penPar=.8f*lit;box(b+v3(-3.4f,y,1.51f),v3(.28f,.7f,.006f));box(b+v3(-4.71f,y,0),v3(.006f,.7f,.28f));}
    pen(M_PLAIN,STEEL*1.2f,.15f,.3f);for(float y=9;y<h-6;y+=9)ring(b+v3(0,y,0),UP,mixf(3.3f,2.5f,y/(h-5))+.03f,.06f,24);
    // base building
    pen(M_PANEL,mix(MUTED,FG,.25f)*.45f,.08f,.35f);penPar=2.2f;box(b+v3(1,2.2f,0),v3(8,2.2f,5.5f));pen(M_PLAIN,STEEL,.1f);box(b+v3(1,4.5f,0),v3(8.3f,.12f,5.8f));
    for(int i=0;i<6;i++){penSeed=40+i;pen(M_WIN,BG,.2f,0);penPar=(i%3?.9f:.15f)*lit;box(b+v3(-5.2f+i*2.4f,2.6f,5.51f),v3(.8f,.8f,.006f));box(b+v3(9.01f,2.6f,-4+i*1.6f),v3(.006f,.8f,.55f));}
    // the flare under the cab and the gallery
    V3 f=b+v3(0,h-5,0);pen(M_STONE,mix(MUTED,FG,.3f)*.5f,.04f);penPar=2;rcone(f,f+v3(0,2.2f,0),2.5f,cabR-.6f);
    pen(M_PANEL,mix(MUTED,FG,.3f)*.5f,.1f,.3f);penPar=1.4f;cyl(f+v3(0,2.2f,0),f+v3(0,3.5f,0),cabR+.5f);
    for(int i=0;i<20;i++){float a=i*2*PI/20;V3 n={cosf(a),0,sinf(a)};pen(M_STONE,mix(MUTED,FG,.35f)*.55f,.04f);penPar=3;beam(f+n*2.45f-v3(0,1.5f,0),f+n*(cabR+.35f)+v3(0,2.3f,0),.16f,.09f);}
    for(int i=0;i<10;i++){float a=(i+.5f)*2*PI/10;V3 n={cosf(a),0,sinf(a)};penSeed=i;pen(M_WIN,BG,.2f,0);penPar=fminf(.5f,.3f*lit);boxF(f+n*(cabR+.5f)+v3(0,2.85f,0),v3(.9f,.3f,.01f),cross(UP,n),UP,n);}
    V3 fl=f+v3(0,3.5f,0);{V3 g=fl-v3(0,1.25f,0);float gr=cabR+1.25f;pen(M_GRATE,STEEL*1.2f,.15f,.3f);cyl(g,g+v3(0,.06f,0),gr);
    pen(M_PLAIN,DARK*1.6f,0,.6f);ring(g+v3(0,1.05f,0),UP,gr-.05f,.03f,40);ring(g+v3(0,.55f,0),UP,gr-.05f,.02f,40);for(int i=0;i<40;i++){float a=i*2*PI/40;V3 q=g+v3(cosf(a),0,sinf(a))*(gr-.05f);cyl(q,q+v3(0,1.05f,0),.022f);}
    for(int i=0;i<10;i++){float a=(i+.5f)*2*PI/10;V3 n={cosf(a),0,sinf(a)};pen(M_PLAIN,STEEL,.15f,.3f);beam(f+n*2.6f+v3(0,.3f,0),g+n*(gr-.2f)-v3(0,.1f,0),.12f,.05f);
        pen(M_GLOW,BG);penEmis=WARM*5;sph(g+n*(cabR+.56f)+v3(0,.9f,0),.05f);lamp(g+n*(cabR+.9f)+v3(0,.8f,0),WARM*7,v3(0,-1,0),-2,-2,0,.05f);}}
    // cab: sill wall, leaning panes of real glass between slim posts, a deep roof
    const float sillH=.5f,paneH=3.3f,lean=.26f;float Rt=cabR+paneH*lean;
    pen(M_PANEL,mix(MUTED,FG,.35f)*.5f,.1f,.3f);penPar=1.1f;cyl(fl,fl+v3(0,sillH,0),cabR-.02f);
    pen(M_PLAIN,INK*3,.05f,.4f);cyl(fl+v3(0,sillH-.02f,0),fl+v3(0,sillH,0),cabR-.3f); // floor seen from below is hidden; desk top level
    for(int i=0;i<N;i++){float a0=i*2*PI/N,a1=(i+1)*2*PI/N,am=(a0+a1)*.5f;V3 n0={cosf(a0),0,sinf(a0)},nm={cosf(am),0,sinf(am)};
        V3 p0=fl+n0*cabR+v3(0,sillH,0),p1=fl+n0*Rt+v3(0,sillH+paneH,0);pen(M_PLAIN,DARK*1.3f,.2f,.3f);rcone(p0,p1,.07f,.07f);
        float ap=cosf(PI/N);V3 cm=fl+nm*((cabR+Rt)*.5f*ap)+v3(0,sillH+paneH*.5f,0);V3 up=norm(nm*(lean*ap)+v3(0,1,0)),tn=cross(UP,nm),nn=cross(up,tn);
        glass(.88f,.06f);boxF(cm,v3((cabR+Rt)*.5f*sinf(PI/N)-.05f,paneH*.5f*sqrtf(1+sq(lean*ap)),.012f),tn,up,nn);
        pen(M_PLAIN,DARK*1.3f,.2f,.3f);V3 q0=fl+n0*cabR+v3(0,sillH,0),q1=fl+v3(cosf(a1),0,sinf(a1))*cabR+v3(0,sillH,0);cyl(q0,q1,.05f);
        V3 t0=fl+n0*Rt+v3(0,sillH+paneH,0),t1=fl+v3(cosf(a1),0,sinf(a1))*Rt+v3(0,sillH+paneH,0);cyl(t0,t1,.06f);}
    V3 rf=fl+v3(0,sillH+paneH,0);pen(M_PANEL,mix(MUTED,FG,.3f)*.5f,.1f,.3f);penPar=1.6f;cyl(rf,rf+v3(0,.7f,0),Rt+.55f);pen(M_PLAIN,STEEL,.1f,.4f);cyl(rf+v3(0,.7f,0),rf+v3(0,.78f,0),Rt+.7f);
    pen(M_PLAIN,INK*2.5f,.03f,.5f);cyl(rf-v3(0,.05f,0),rf,Rt-.1f); // dark ceiling
    // inside: a ring desk with screens, ceiling down-lights kept dim so the eyes outside stay dark-adapted
    if(lit>0){V3 fy=fl+v3(0,sillH,0);pen(M_PLAIN,mix(MUTED,BG,.3f)*.4f,.1f,.4f);
        for(int i=0;i<N;i++){if(!((desks>>i)&1))continue;float am=(i+.5f)*2*PI/N;V3 nm={cosf(am),0,sinf(am)};V3 tn=cross(UP,nm);V3 dc=fy+nm*(cabR-.8f)+v3(0,.3f,0);pen(M_PLAIN,mix(MUTED,BG,.3f)*.4f,.1f,.4f);boxF(dc,v3(1.35f,.04f,.42f),tn,UP,nm);boxF(dc-v3(0,.42f,0)-nm*.3f,v3(1.3f,.4f,.05f),tn,UP,nm);
            for(int k=-1;k<=1;k++){if((i*3+k+9)%4==0)continue;V3 sc=dc+tn*(k*.8f)+nm*.22f+v3(0,.32f,0);V3 sn=norm(-nm+v3(0,.25f,0));penSeed=i*9+k;pen(M_SCREEN,INK*3);V3 scol=(i+k)%3==0?GREEN:(i+k)%3==1?BBLU:mix(YELLOW,ORANGE,.3f);penEmis=scol*2.6f;boxF(sc,v3(.3f,.2f,.015f),cross(UP,sn),cross(sn,cross(UP,sn)),sn);
                lamp(sc+sn*.35f,scol*(1.6f*lit),sn,-.2f,.5f,0,.1f);}}
        for(int i=0;i<5;i++){float a=i*2*PI/5+.3f;V3 q=rf+v3(cosf(a)*(cabR-2.2f),-.06f,sinf(a)*(cabR-2.2f));pen(M_GLOW,BG);penEmis=WARM*5;cyl(q,q+v3(0,.02f,0),.14f);lamp(q-v3(0,.3f,0),WARM*(18*lit),v3(0,-1,0),-.1f,.7f,0,.15f);}
        lamp(fy+v3(0,1.2f,0),mix(WARM,FG,.3f)*(26*lit),v3(0,-1,0),-2,-2,0,.5f);
    }
    // roof: rail, masts, aerials, a dish, and the beacon that sweeps a green and a white shaft
    V3 top=rf+v3(0,.78f,0);pen(M_PLAIN,DARK*1.6f,0,.6f);ring(top+v3(0,1.0f,0),UP,Rt+.6f,.028f,36);for(int i=0;i<18;i++){float a=i*2*PI/18;V3 q=top+v3(cosf(a),0,sinf(a))*(Rt+.6f);cyl(q,q+v3(0,1.0f,0),.022f);}
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);mast(top+v3(-2.2f,0,1),5.2f,.42f);glowball(top+v3(-2.2f,5.5f,1),BRED,.11f,40,7);
    for(int i=0;i<4;i++){float a=i*1.7f+.4f;V3 q=top+v3(cosf(a)*3.4f,0,sinf(a)*3.4f);pen(M_PLAIN,PALE*.9f,.2f,.3f);rcone(q,q+v3(0,3.2f+i*.8f,0),.03f,.012f);if(i&1){for(float y=1.2f;y<2.6f;y+=.35f)cyl(q+v3(-.4f,y,0),q+v3(.4f,y,0),.01f);}}
    {V3 q=top+v3(2.6f,0,-1.6f);pen(M_PLAIN,STEEL2,.2f,.3f);cyl(q,q+v3(0,1.6f,0),.09f);pen(M_PLAIN,PALE,.2f,.3f);size_t j=prims.size();dome(q+v3(0,1.9f,0),v3(.9f,.35f,.9f));rotA(j,q+v3(0,1.9f,0),v3(1,0,.4f),2.1f);}
    {V3 q=top;pen(M_PANEL,STEEL*1.3f,.15f,.3f);penPar=1;cyl(q,q+v3(0,1.5f,0),.6f);pen(M_PLAIN,DARK,.2f);cyl(q+v3(0,1.5f,0),q+v3(0,1.62f,0),.75f);cyl(q+v3(0,2.5f,0),q+v3(0,2.62f,0),.75f);
        for(int i=0;i<6;i++){float a=i*PI/3;cyl(q+v3(cosf(a)*.7f,1.6f,sinf(a)*.7f),q+v3(cosf(a)*.7f,2.5f,sinf(a)*.7f),.02f);}
        V3 bc=q+v3(0,2.06f,0);V3 d1=norm(v3(cosf(beam_yaw),-.045f,sinf(beam_yaw)));
        pen(M_PLAIN,DARK*1.2f,.2f);cyl(bc-d1*.5f,bc+d1*.5f,.3f);
        pen(M_GLOW,BG);penEmis=mix(FG,GREEN,.1f)*7;cyl(bc+d1*.5f,bc+d1*.52f,.26f);penEmis=mix(GREEN,CYAN,.2f)*7;cyl(bc-d1*.52f,bc-d1*.5f,.26f);
        if(beams){lamp(bc+d1*.8f,mix(FG,BYEL,.15f)*(5200*beamI),d1,cosf(.085f),cosf(.035f),1,.25f);V3 d2=norm(v3(-d1.x,d1.y,-d1.z));lamp(bc+d2*.8f,mix(GREEN,CYAN,.2f)*(4200*beamI),d2,cosf(.085f),cosf(.035f),1,.25f);}
    }
    return fl+v3(0,sillH,0);
}
// lattice mast with red lamps and aerials
static void radio_mast(V3 b,float h,float w=1.0f){pen(M_PLAIN,mix(RED,MUTED,.5f)*.4f,.12f,.4f);mast(b,h,w);for(float f:{.5f,1.f})glowball(b+v3(0,h*f+.3f,0),BRED,.12f,40,8);
    pen(M_PLAIN,PALE*.8f,.2f);for(int i=0;i<3;i++){float y=h*(.62f+.12f*i);cyl(b+v3(-w*.9f,y,0),b+v3(w*.9f,y,0),.02f);for(int s=-1;s<=1;s+=2)cyl(b+v3(s*w*.9f,y-.5f,0),b+v3(s*w*.9f,y+.5f,0),.025f);}}
// windsock on a pole, blowing along dir, lit from above
static void windsock(V3 b,V3 dir,float h=6.5f){
    pen(M_PLAIN,mix(ORANGE,RED,.4f)*.45f,.1f,.4f);rcone(b,b+v3(0,h,0),.07f,.045f);cyl(b,b+v3(0,.03f,0),.22f);V3 t=b+v3(0,h,0);dir=norm(dir);
    pen(M_PLAIN,PALE,.2f);ring(t+dir*.12f,dir,.42f,.015f,14);for(int i=0;i<4;i++){float a=i*HPI;V3 e1=perp(dir),e2=cross(dir,e1);cyl(t,t+dir*.12f+(e1*cosf(a)+e2*sinf(a))*.42f,.008f);}
    V3 p0=t+dir*.12f;float r0=.42f;int n=7;for(int i=0;i<n;i++){float f1=(i+1.f)/n;V3 p1=t+dir*(.12f+2.9f*f1)+v3(0,-.75f*f1*f1,0);float r1=.42f-.24f*f1;pen(M_SOCK,FG,0,.7f);penPar=.83f;penSeed=i;
        size_t j=prims.size();rcone(p0,p1,r0,r1);prims[j].mat=M_PLAIN;prims[j].col=(i&1)?FG*.62f:mix(ORANGE,RED,.45f)*.62f;prims[j].refl=0;p0=p1;r0=r1;}
    pen(M_PLAIN,DARK,.2f);cyl(t,t+v3(0,.9f,0),.02f);dome(t+v3(0,.85f,0),v3(.2f,.12f,.2f));lamp(t+v3(0,.75f,0)+dir*.3f,WARM*40,norm(dir*.6f-v3(0,1,0)),.2f,.8f,0,.1f);glowball(t+v3(0,1.02f,0),BRED,.05f,30,2);
}
// tall mast with a bank of floodlights aimed at a point
static void flood_mast(V3 b,float h,V3 aim,float I,float co,float ci,int hero=1){
    pen(M_PLAIN,STEEL*1.1f,.15f);rcone(b,b+v3(0,h,0),.32f,.16f);cyl(b,b+v3(0,.6f,0),.42f);V3 top=b+v3(0,h+.6f,0);V3 d=norm(aim-top);V3 r=norm(cross(d,UP));
    pen(M_PLAIN,STEEL,.2f);boxF(top-v3(0,.3f,0),v3(1.9f,.05f,.5f),r,UP,cross(r,UP));ring(top-v3(0,.9f,0),UP,.9f,.025f,16);
    for(int j=0;j<2;j++)for(int i=-2;i<=2;i++){V3 p=top+r*(i*.7f)+v3(0,j*.6f-.1f,0);pen(M_PLAIN,DARK*1.2f,.2f);boxF(p-d*.1f,v3(.26f,.2f,.12f),r,cross(d,r),d);pen(M_GLOW,BG);penEmis=mix(BYEL,FG,.5f)*7;boxF(p+d*.03f,v3(.22f,.16f,.012f),r,cross(d,r),d);}
    lamp(top+d*1.0f,mix(BYEL,FG,.45f)*I,d,cosf(co),cosf(ci),hero,1.2f);
    glowball(b+v3(0,h+1.6f,0),BRED,.09f,40,0);
}
static void apron_lamp(V3 p,float h,V3 arm,float I,V3 col=WARM){
    pen(M_PLAIN,STEEL*1.2f,.15f,.3f);rcone(p,p+v3(0,h,0),.1f,.06f);cyl(p,p+v3(0,.4f,0),.14f);cyl(p,p+v3(0,.03f,0),.22f);V3 top=p+v3(0,h,0),e=top+arm;cyl(top,e,.04f);sph(top,.06f);
    V3 an=norm(v3(arm.x,0,arm.z));pen(M_PLAIN,DARK*1.2f,.2f);boxF(e+an*.2f,v3(.15f,.05f,.36f),cross(UP,an),UP,an);
    pen(M_GLOW,BG);penEmis=col*7;boxF(e+an*.2f-v3(0,.055f,0),v3(.12f,.012f,.3f),cross(UP,an),UP,an);
    lamp(e+an*.2f-v3(0,.3f,0),col*I,v3(arm.x*.08f,-1,arm.z*.08f),.42f,.85f,0,.2f);
}
// chain-link fence with posts and barbed top
static void fence(V3 a,V3 b,float h=2.4f){V3 d=b-a;float L=len(d);int n=std::max(1,int(L/3+.5f));pen(M_PLAIN,STEEL2,.2f,.3f);
    for(int i=0;i<=n;i++){V3 p=a+d*(float(i)/n);cyl(p,p+v3(0,h+.3f,0),.035f);}for(float y:{.08f,h*.5f,h})cyl(a+v3(0,y,0),b+v3(0,y,0),.012f);
    pen(M_GRATE,STEEL2*.8f,.1f,.3f);V3 u=d/L;boxF((a+b)*.5f+v3(0,h*.5f,0),v3(L*.5f,h*.5f,.004f),u,UP,cross(u,UP));prims.back().glass=.72f;prims.back().mat=M_PLAIN;prims.back().col=BG;prims.back().refl=.0f;
    for(float y:{h+.12f,h+.25f})cyl(a+v3(0,y,0),b+v3(0,y,0),.006f);
}
// cone, chock
static void cone(V3 p){pen(M_PLAIN,mix(ORANGE,RED,.4f)*.6f,.05f,.4f);box(p+v3(0,.015f,0),v3(.18f,.015f,.18f));rcone(p+v3(0,.03f,0),p+v3(0,.62f,0),.13f,.025f);pen(M_PLAIN,FG*.7f,.05f);penEmis=FG*.03f;cyl(p+v3(0,.3f,0),p+v3(0,.4f,0),.085f);}
static void chock(V3 p,float yaw){pen(M_HAZ,PAINT);penPar=.06f;size_t j=prims.size();hull({v3(-.2f,0,-.14f),v3(.2f,0,-.14f),v3(-.2f,0,.14f),v3(.2f,0,.14f),v3(-.2f,.2f,-.04f),v3(.2f,.2f,-.04f)});prims[j].mat=M_PLAIN;prims[j].col=mix(YELLOW,ORANGE,.3f)*.5f;rotY(j,v3(0,0,0),yaw);move(j,p);}

// a paper tag on a string: hangs from p, faces n
static void tag(V3 p,V3 n,const char*txt,float w=.5f,float drop=.5f,float tilt=.12f){
    V3 r=wright(n);V3 c=p-v3(0,drop+w*.3f,0)+r*(tilt*w);pen(M_PLAIN,mix(BROWN,FG,.3f)*.5f,0,.6f);cyl(p,c+v3(0,w*.26f,0)-r*(w*.78f),.006f);
    size_t j=prims.size();painted(c,n,w,w*.34f,txt,mix(YELLOW,FG,.45f)*.62f,false);painted(c-n*.014f,-n,w,w*.34f,txt,mix(YELLOW,FG,.45f)*.62f,false);
    pen(M_PLAIN,PALE,.3f,.2f);ring(c-r*(w*.8f)+n*.008f,n,.035f,.008f,10);rotA(j,c,n,-tilt);}
enum {C_STAND,C_STOP,C_WALK,C_WAVE,C_SIT,C_LOOK,C_HOLD};
// ---------- vehicles (built around the origin, front towards +z)
static void crew(V3 feet,float yaw,int pose=C_STAND,int seed=0,V3 vest=mix(YELLOW,GREEN,.25f)*.62f,float wandI=0,V3 wandc=RED);
static void wheel(V3 c,float r,float w,V3 hub=PALE){pen(M_TREAD,INK*3.2f,.03f,.5f);cyl(c-v3(w*.5f,0,0),c+v3(w*.5f,0,0),r);pen(M_PLAIN,INK*2.6f,.03f,.5f);for(int s=-1;s<=1;s+=2)ell(c+v3(s*w*.5f,0,0),v3(w*.12f,r*.94f,r*.94f));
    pen(M_PLAIN,hub,.25f,.25f);for(int s=-1;s<=1;s+=2){cyl(c+v3(s*(w*.5f+.012f),0,0),c+v3(s*(w*.5f+.03f),0,0),r*.58f);bolts(c+v3(s*(w*.5f+.03f),0,0),X,r*.36f,6,r*.05f);cyl(c+v3(s*(w*.5f+.03f),0,0),c+v3(s*(w*.5f+.06f),0,0),r*.2f);}}
// rotating amber beacon
static void amber(V3 p,float I=60,V3 col=mix(YELLOW,ORANGE,.45f)){pen(M_PLAIN,DARK,.2f);cyl(p,p+v3(0,.05f,0),.09f);pen(M_GLOW,BG);penEmis=col*7;cyl(p+v3(0,.05f,0),p+v3(0,.17f,0),.07f);sph(p+v3(0,.17f,0),.07f);if(I>0)lamp(p+v3(0,.4f,0),col*I,v3(0,-1,0),-2,-2,0,.1f);}
// low tow tractor: slab body with chamfered ends over big wheels, grille, exhaust, rails, steps, a glazed cab with
// a driver, work lamps, hazard skirts. name is painted on both sides. head: 0 off, 1 lamps, 2 lamps with shafts
static void tug(V3 pos,float yaw,V3 col,const char*name,int head=2,bool driver=true,float beamI=1500){
    size_t i0=prims.size(),l0=lights.size();penSeed=int(pos.x*13+pos.z*7);const float W=1.2f,L=2.7f;
    // body: lower skirt, deck, chamfered nose and tail
    pen(M_PANEL,col,.08f,.3f);penPar=.9f;box(v3(0,.78f,0),v3(W,.26f,L-.5f));pen(M_CAB,col,.08f,0);
    hull({v3(-W,.52f,L-.5f),v3(W,.52f,L-.5f),v3(-W,1.04f,L-.5f),v3(W,1.04f,L-.5f),v3(-W+.12f,.56f,L),v3(W-.12f,.56f,L),v3(-W+.12f,.9f,L),v3(W-.12f,.9f,L)});
    hull({v3(-W,.52f,-L+.5f),v3(W,.52f,-L+.5f),v3(-W,1.04f,-L+.5f),v3(W,1.04f,-L+.5f),v3(-W+.1f,.56f,-L),v3(W-.1f,.56f,-L),v3(-W+.1f,.96f,-L),v3(W-.1f,.96f,-L)});
    pen(M_CAB,col*.8f,.08f,0);box(v3(0,1.2f,-1.35f),v3(W-.12f,.17f,1.0f));                           // engine cover
    pen(M_PLAIN,INK*2.4f,.03f,.6f);box(v3(0,.47f,0),v3(W-.1f,.09f,L-.3f));                            // under-frame
    for(int s=-1;s<=1;s+=2){for(float z:{1.6f,-1.6f}){pen(M_PLAIN,INK*1.6f,.02f,.7f);box(v3(s*(W-.2f),.7f,z),v3(.22f,.36f,.72f));                  // wheel arches
            wheel(v3(s*(W-.22f),.56f,z),.56f,.44f,mix(col,FG,.35f));pen(M_CAB,col*.9f,.08f,0);box(v3(s*(W+.01f),1.07f,z),v3(.05f,.035f,.8f));}
        pen(M_LOUVRE,col*.7f,.05f);penPar=.06f;box(v3(s*(W-.115f),1.2f,-1.35f),v3(.01f,.12f,.8f));
        pen(M_HAZ,PAINT);penPar=.11f;box(v3(s*(W+.004f),.6f,0),v3(.004f,.075f,.86f));
        pen(M_PLAIN,PALE,.3f,.2f);for(float z:{-2.25f,-.45f})cyl(v3(s*(W-.2f),1.37f,z),v3(s*(W-.2f),1.72f,z),.016f);cyl(v3(s*(W-.2f),1.72f,-2.25f),v3(s*(W-.2f),1.72f,-.45f),.016f);
        pen(M_GRATE,STEEL*1.2f,.15f,.3f);box(v3(s*(W+.14f),.42f,.75f),v3(.13f,.015f,.28f));pen(M_PLAIN,STEEL,.2f);for(float z:{.5f,1.0f})cyl(v3(s*(W+.02f),.6f,z),v3(s*(W+.26f),.42f,z),.014f);}
    pen(M_PLAIN,STEEL2*.9f,.2f,.3f);cyl(v3(.75f,1.37f,-2.2f),v3(.75f,2.25f,-2.2f),.055f);cyl(v3(.75f,2.25f,-2.2f),v3(.75f,2.4f,-2.28f),.065f);        // exhaust
    pen(M_PLAIN,INK*3,.05f,.5f);box(v3(-.2f,1.4f,-1.6f),v3(.3f,.03f,.2f));cyl(v3(-.2f,1.4f,-1.6f),v3(-.2f,1.47f,-1.6f),.1f);
    // bumpers with rubber blocks and stripes, hitches
    pen(M_HAZ,PAINT);penPar=.12f;box(v3(0,.73f,L+.004f),v3(W-.14f,.16f,.004f));box(v3(0,.76f,-L-.004f),v3(W-.12f,.18f,.004f));
    pen(M_PLAIN,INK*2,.02f,.7f);for(int s=-1;s<=1;s+=2){box(v3(s*.75f,.6f,L+.05f),v3(.14f,.1f,.05f));box(v3(s*.75f,.6f,-L-.05f),v3(.14f,.1f,.05f));}
    pen(M_PLAIN,STEEL*1.3f,.2f,.3f);for(float z:{L+.08f,-L-.08f}){box(v3(0,.5f,z),v3(.13f,.08f,.09f));cyl(v3(0,.38f,z),v3(0,.66f,z),.028f);}
    // cab: sill, posts, roof with a visor, real glass, door lines, mirrors, wiper
    float cz=.85f,ch=.62f;pen(M_CAB,col,.08f,0);box(v3(0,1.2f,cz),v3(W-.1f,.17f,.85f));box(v3(0,1.37f+2*ch+.045f,cz-.03f),v3(W-.08f,.045f,.93f));
    pen(M_PLAIN,INK*3,.1f,.3f);for(int s=-1;s<=1;s+=2)for(float z:{cz-.8f,cz+.8f})box(v3(s*(W-.15f),1.37f+ch,z),v3(.045f,ch,.045f));for(int s=-1;s<=1;s+=2)box(v3(s*(W-.15f),1.37f+ch,cz-.05f),v3(.03f,ch,.03f));
    glass(.86f,.06f);box(v3(0,1.37f+ch,cz+.81f),v3(W-.2f,ch-.03f,.008f));box(v3(0,1.37f+ch,cz-.81f),v3(W-.2f,ch-.03f,.008f));for(int s=-1;s<=1;s+=2)box(v3(s*(W-.14f),1.37f+ch,cz),v3(.008f,ch-.03f,.76f));
    pen(M_PLAIN,INK*3,.1f,.3f);for(int s=-1;s<=1;s+=2){cyl(v3(s*(W-.1f),1.9f,cz+.8f),v3(s*(W+.22f),1.95f,cz+.86f),.012f);box(v3(s*(W+.25f),1.95f,cz+.86f),v3(.07f,.11f,.012f));}
    cyl(v3(.1f,1.42f,cz+.825f),v3(.5f,1.9f,cz+.825f),.008f);
    pen(M_PLAIN,INK*3,.05f,.5f);box(v3(0,1.5f,cz+.55f),v3(W-.25f,.12f,.14f));                          // dash
    pen(M_GLOW,BG);penEmis=mix(GREEN,CYAN,.5f)*1.6f;box(v3(-.45f,1.55f,cz+.405f),v3(.16f,.05f,.004f));penEmis=mix(YELLOW,ORANGE,.5f)*1.2f;box(v3(.1f,1.55f,cz+.405f),v3(.1f,.04f,.004f));
    lamp(v3(-.3f,1.75f,cz+.2f),mix(GREEN,FG,.5f)*.9f,v3(0,0,-1),-2,-2,0,.1f);
    pen(M_PLAIN,INK*3,.05f,.5f);cyl(v3(-.45f,1.45f,cz+.42f),v3(-.45f,1.72f,cz+.28f),.018f);ring(v3(-.45f,1.74f,cz+.27f),v3(0,.4f,-1),.16f,.015f,12);
    if(driver){size_t j=prims.size();size_t lj=lights.size();crew(v3(0,0,0),0,C_SIT,0,INK*3.5f,0,RED);for(size_t q=j;q<prims.size();q++)prims[q].c.y-=0;move(j,v3(-.45f,1.0f,cz-.28f));(void)lj;}
    // lamps: head, work lamps on the roof, tail, two amber beacons
    amber(v3(.6f,2.7f,cz-.3f),70);amber(v3(-.6f,2.7f,cz-.3f),0);
    for(int s=-1;s<=1;s+=2){pen(M_PLAIN,INK*3,.2f);cyl(v3(s*.78f,.82f,L-.03f),v3(s*.78f,.82f,L+.02f),.12f);pen(M_GLOW,BG);penEmis=HEADC*(head?7.f:.1f);cyl(v3(s*.78f,.82f,L+.02f),v3(s*.78f,.82f,L+.035f),.095f);
        pen(M_PLAIN,INK*3,.2f);box(v3(s*.7f,2.74f,cz+.75f),v3(.1f,.06f,.06f));pen(M_GLOW,BG);penEmis=HEADC*(head?4.f:.1f);box(v3(s*.7f,2.74f,cz+.812f),v3(.08f,.045f,.004f));
        pen(M_GLOW,BG);penEmis=RED*4;box(v3(s*.9f,.92f,-L-.006f),v3(.1f,.05f,.006f));lamp(v3(s*.9f,.92f,-L-.4f),RED*5,v3(0,0,-1),-.2f,.5f,0,.1f);
        if(head)lamp(v3(s*.78f,.82f,L+.4f),HEADC*(head>1?beamI:120.f),norm(v3(s*.04f,-.07f,1)),cosf(.3f),cosf(.1f),head>1,.1f);}
    if(name){painted(v3(W+.006f,.86f,-.05f),X,.95f,.13f,name,col,true);painted(v3(-W-.006f,.86f,-.05f),NX,.95f,.13f,name,col,true);}
    pen(M_LABEL,PALE*1.3f);penPar=str_id("r 13");box(v3(.45f,.62f,L+.01f),v3(.2f,.07f,.004f));
    pen(M_PLAIN,INK*3,.1f,.3f);for(int s=-1;s<=1;s+=2){cyl(v3(s*(W-.1f),1.5f,cz+.3f),v3(s*(W-.1f),1.8f,cz+.3f),.012f);box(v3(s*(W-.09f),1.4f,cz-.05f),v3(.004f,.6f,.004f));}
    place(i0,l0,pos,yaw);
}
// fuel truck: cab, oval tank with bands, reel cabinet, amber beacon
static void fuel_truck(V3 pos,float yaw,V3 col,const char*name=nullptr){
    size_t i0=prims.size(),l0=lights.size();penSeed=int(pos.x*3+pos.z*11);
    pen(M_PLAIN,DARK*1.2f,.1f,.4f);box(v3(0,.75f,-.6f),v3(1.0f,.12f,4.4f));
    for(int s=-1;s<=1;s+=2)for(float z:{3.0f,-2.2f,-3.5f})wheel(v3(s*1.02f,.5f,z),.5f,.34f);
    pen(M_CAB,col,.08f,0);box(v3(0,1.35f,3.3f),v3(1.2f,.5f,.95f));hull({v3(-1.2f,1.85f,2.35f),v3(1.2f,1.85f,2.35f),v3(-1.2f,1.85f,4.25f),v3(1.2f,1.85f,4.25f),v3(-1.15f,2.75f,2.35f),v3(1.15f,2.75f,2.35f),v3(-1.15f,2.75f,3.75f),v3(1.15f,2.75f,3.75f)});
    pen(M_WIN,BG,.3f,0);penPar=.12f;boxF(v3(0,2.3f,4.02f),v3(1.0f,.4f,.006f),X,norm(v3(0,.9f,-.5f)),norm(v3(0,.5f,.9f)));for(int s=-1;s<=1;s+=2){penSeed=s+3;box(v3(s*1.19f,2.3f,3.1f),v3(.006f,.34f,.55f));}
    penSeed=9;pen(M_TANK,mix(MUTED,FG,.45f)*.55f,.1f,.25f);penPar=1.6f;size_t j=prims.size();cyl(v3(0,2.0f,2.1f),v3(0,2.0f,-4.7f),1.12f);prims[j].Vv=UP;prims[j].Wv=norm(cross(prims[j].U,UP))*-1.f;
    pen(M_PLAIN,mix(MUTED,FG,.45f)*.5f,.1f,.25f);ell(v3(0,2.0f,2.1f),v3(1.12f,1.12f,.28f));ell(v3(0,2.0f,-4.7f),v3(1.12f,1.12f,.28f));
    pen(M_PLAIN,STEEL*1.2f,.15f,.3f);for(float z:{1.0f,-1.4f,-3.6f}){cyl(v3(0,3.1f,z),v3(0,3.2f,z),.3f);}box(v3(0,3.14f,-1.3f),v3(.25f,.02f,3.2f));
    pen(M_CAB,col,.08f,0);box(v3(0,1.25f,-4.2f),v3(1.15f,.45f,.75f));pen(M_HAZ,PAINT);penPar=.13f;box(v3(0,.85f,-4.96f),v3(1.15f,.14f,.004f));
    if(name){painted(v3(1.125f,2.05f,-1.3f),X,1.5f,.3f,name,mix(MUTED,FG,.45f)*.55f);}
    for(int s=-1;s<=1;s+=2){pen(M_GLOW,BG);penEmis=HEADC*5;cyl(v3(s*.85f,1.1f,4.25f),v3(s*.85f,1.1f,4.27f),.11f);lamp(v3(s*.85f,1.1f,4.6f),HEADC*70,norm(v3(0,-.1f,1)),.6f,.9f,0,.1f);pen(M_GLOW,BG);penEmis=RED*4;box(v3(s*.95f,1.0f,-4.97f),v3(.1f,.05f,.006f));}
    amber(v3(0,2.76f,3.0f),50);
    place(i0,l0,pos,yaw);
}
// baggage cart (open, with cases) and a string of them
static void bag_cart(V3 pos,float yaw,Rng&R){size_t i0=prims.size();
    pen(M_PLAIN,STEEL*1.3f,.15f,.3f);box(v3(0,.55f,0),v3(.75f,.04f,1.4f));for(int s=-1;s<=1;s+=2)for(float z:{-1.35f,1.35f}){cyl(v3(s*.72f,.55f,z),v3(s*.72f,1.75f,z),.025f);}for(int s=-1;s<=1;s+=2){cyl(v3(s*.72f,1.75f,-1.35f),v3(s*.72f,1.75f,1.35f),.02f);cyl(v3(-.72f,1.75f,s*1.35f),v3(.72f,1.75f,s*1.35f),.02f);}
    pen(M_PLAIN,mix(MUTED,BG,.3f)*.5f,.05f,.5f);box(v3(0,1.77f,0),v3(.78f,.015f,1.42f));
    for(int s=-1;s<=1;s+=2)for(float z:{-.95f,.95f}){pen(M_TREAD,INK*3,.03f);cyl(v3(s*.6f,.2f,z),v3(s*.74f,.2f,z),.2f);}pen(M_PLAIN,STEEL,.2f);cyl(v3(0,.45f,1.4f),v3(0,.4f,2.1f),.025f);
    V3 cs[]={mix(BLUE,BG,.45f)*.5f,mix(RED,BG,.45f)*.5f,mix(GREEN,BG,.45f)*.5f,mix(YELLOW,BROWN,.4f)*.5f,mix(MAGENTA,BG,.45f)*.5f,INK*4};
    for(int k=0;k<2;k++){float y=.6f;for(int i=0;i<3;i++){float w=.5f+.18f*R.f(),l=.3f+.25f*R.f(),hh=.1f+.08f*R.f();pen(M_PLAIN,cs[int(R.f()*6)],.08f,.4f);boxY(v3((R.f()-.5f)*.2f,y+hh,(k?-.65f:.65f)+(R.f()-.5f)*.2f),v3(w,hh,l),(R.f()-.5f)*.3f);y+=2*hh;}}
    rotY(i0,v3(0,0,0),yaw);move(i0,pos);}
// mobile stairs
static void air_stairs(V3 pos,float yaw,float top=3.4f){size_t i0=prims.size();
    pen(M_PLAIN,STEEL*1.3f,.15f,.3f);box(v3(0,.45f,0),v3(.8f,.08f,2.6f));for(int s=-1;s<=1;s+=2)for(float z:{-1.9f,1.9f}){pen(M_TREAD,INK*3,.03f);cyl(v3(s*.7f,.25f,z),v3(s*.86f,.25f,z),.25f);}
    stairs(v3(0,.5f,-2.4f),v3(0,top,2.0f),1.3f);pen(M_GRATE,STEEL*1.2f,.15f);box(v3(0,top,2.6f),v3(.65f,.02f,.6f));pen(M_PLAIN,STEEL*1.2f,.2f);for(int s=-1;s<=1;s+=2){railing(v3(s*.65f,top,2.0f),v3(s*.65f,top,3.2f));cyl(v3(s*.6f,.5f,2.4f),v3(s*.6f,top,2.6f),.04f);}
    rotY(i0,v3(0,0,0),yaw);move(i0,pos);}

// ---------- people
// Ground crew, 1.80 m, feet at the given point, facing yaw (0 = +z). Tapered limbs, boots with soles, a jacket with a
// hem, collar and bright bands, a cap with ear defenders, gloved hands with thumbs. Poses are given by the elbows and wrists.

static void hand(V3 w,V3 d,V3 side,V3 col,bool fist){ // w wrist, d along the fingers, side towards the thumb
    V3 n=norm(cross(d,side));pen(M_PLAIN,col,.03f,.5f);size_t j=prims.size();ell(v3(0,0,0),v3(.042f,.05f,.02f));prims[j].U=side;prims[j].Vv=d;prims[j].Wv=n;prims[j].c=w+d*.05f;
    if(fist){for(int i=0;i<4;i++){V3 k=w+d*.085f+side*((i-1.5f)*.02f);rcone(k,k+n*.035f-d*.01f,.011f,.01f);rcone(k+n*.035f-d*.01f,k+n*.03f-d*.045f,.01f,.009f);}rcone(w+d*.03f+side*.04f,w+d*.07f+side*.035f+n*.03f,.012f,.01f);}
    else{for(int i=0;i<4;i++){V3 k=w+d*.095f+side*((i-1.5f)*.02f);rcone(k,k+d*(.055f+.012f*(i==1||i==2))+n*.006f,.0105f,.008f);}rcone(w+d*.035f+side*.04f,w+d*.085f+side*.065f,.012f,.009f);}
}
static void wand(V3 w,V3 d,V3 col,float I){pen(M_PLAIN,INK*3,.1f,.4f);cyl(w-d*.05f,w+d*.1f,.019f);pen(M_GLOW,BG);penEmis=col*6.5f;rcone(w+d*.1f,w+d*.5f,.024f,.02f);if(I>0)lamp(w+d*.32f,col*I,v3(0,-1,0),-2,-2,0,.08f);}
static bool CREW_PLAIN=false; // shirt sleeves and a headset instead of the bright vest, cap and ear defenders
static void crew(V3 feet,float yaw,int pose,int seed,V3 vest,float wandI,V3 wandc){
    size_t i0=prims.size(),l0=lights.size();Rng R{(uint32_t)seed*747796405u+77u};const bool plain=CREW_PLAIN;
    V3 jacket=plain?vest:seed%3==0?mix(BLUE,BG,.55f)*.42f:seed%3==1?mix(MUTED,BG,.3f)*.45f:mix(BROWN,BG,.4f)*.45f,trou=mix(BG,MUTED,.35f)*.36f,boot=INK*2.6f,skin=mix(BROWN,FOREGROUND,.5f)*.55f,band=FOREGROUND*.8f,glove=plain?skin:pose==C_STOP||pose==C_WAVE?mix(ORANGE,YELLOW,.3f)*.5f:INK*4;
    float sit=pose==C_SIT?1:0;float hipY=sit?.52f:.94f;float lean=pose==C_WALK?.05f:pose==C_SIT?-.04f:pose==C_STOP?-.03f:0;float cl=cosf(lean),sl=sinf(lean);
    auto T=[&](float x,float y,float z){float dy=y-.94f;return v3(x,hipY+dy*cl-z*sl,z*cl+dy*sl);};
    // legs
    V3 knee[2],ank[2];
    if(pose==C_WALK){knee[0]=v3(.095f,.51f,.16f);ank[0]=v3(.095f,.09f,.27f);knee[1]=v3(-.095f,.49f,-.08f);ank[1]=v3(-.095f,.14f,-.32f);}
    else if(sit){knee[0]=v3(.11f,.54f,.42f);ank[0]=v3(.11f,.09f,.40f);knee[1]=v3(-.11f,.54f,.42f);ank[1]=v3(-.12f,.09f,.46f);}
    else{float st=pose==C_STOP?.045f:.03f;knee[0]=v3(.10f+st,.5f,.025f);ank[0]=v3(.12f+st*1.6f,.09f,-.01f);knee[1]=v3(-.10f-st,.5f,.03f);ank[1]=v3(-.125f-st*1.6f,.09f,.03f);}
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 hip=v3(sd*.092f,hipY-.02f,0);
        pen(M_CLOTH,trou,0,.7f);rcone(hip,knee[k],.092f,.066f);rcone(knee[k],ank[k]+v3(0,.1f,0),.064f,.05f);sph(knee[k]+v3(0,0,.012f),.064f);
        pen(M_CLOTH,trou*1.12f,0,.7f);{V3 th=mix(hip,knee[k],.5f);ell(th+v3(sd*.075f,0,0),v3(.02f,.085f,.06f));}                // thigh pocket
        if(!plain){pen(M_PLAIN,band*.6f,.05f);penEmis=band*.035f;V3 dn=norm(ank[k]+v3(0,.1f,0)-knee[k]);cyl(knee[k]+dn*.22f,knee[k]+dn*.265f,.058f);}
        V3 fd=norm(v3(sd*.14f,0,1));bool heel=ank[k].y>.11f;V3 a=ank[k];
        pen(M_PLAIN,boot,.1f,.3f);rcone(a+v3(0,.1f,0),a+v3(0,-.01f,0),.054f,.058f);V3 toe=a+fd*.17f+v3(0,heel?-.09f:-.045f,0);rcone(a+v3(0,-.03f,0)-fd*.02f,toe,.05f,.04f);sph(toe+fd*.01f,.041f);
        if(!heel){pen(M_PLAIN,INK*1.5f,.03f,.6f);boxF(a+fd*.065f+v3(0,-.078f,0),v3(.05f,.012f,.14f),cross(UP,fd),UP,fd);}
    }
    // trunk: hips, waist, chest, shoulders; the jacket hangs over the belt
    pen(M_CLOTH,trou,0,.7f);ell(v3(0,hipY+.03f,sit?.03f:0),v3(.165f,.12f,.12f));
    float tw=plain?.86f:1;pen(M_CLOTH,jacket,0,.7f);rcone(T(0,1.0f,0),T(0,1.14f,0),.178f*tw,.158f*tw);if(!plain)ell(T(0,.97f,.0f),v3(.188f,.075f,.134f));ell(T(0,1.3f,0),v3(.188f*tw,.22f,.118f*tw));ell(T(0,1.12f,.005f),v3(.17f*tw,.13f,.118f*tw));
    if(plain){pen(M_PLAIN,INK*3,.03f,.5f);ell(T(0,1.03f,0),v3(.16f,.025f,.112f));pen(M_CLOTH,vest*.6f,0,.7f);rcone(T(0,1.44f,.1f),T(0,1.2f,.108f),.018f,.012f);}
    rcone(T(-.165f,1.475f,-.005f),T(.165f,1.475f,-.005f),.07f,.07f);ell(T(0,1.44f,.03f),v3(.15f,.08f,.085f));
    pen(M_CLOTH,jacket*.85f,0,.7f);rcone(T(0,1.0f,.165f),T(0,1.45f,.115f),.009f,.009f);                                       // zip flap
    // the bright vest: front and back panels, two bands
    if(!plain){pen(M_CLOTH,vest,0,.7f);penEmis=vest*.02f;ell(T(0,1.29f,.0f),v3(.196f,.215f,.126f));ell(T(0,1.13f,.004f),v3(.178f,.12f,.126f));
    pen(M_PLAIN,band*.8f,.05f);penEmis=band*.06f;ell(T(0,1.2f,.002f),v3(.2f,.022f,.13f));ell(T(0,1.33f,0),v3(.2f,.022f,.131f));
    for(int s=-1;s<=1;s+=2){V3 a=T(s*.1f,1.5f,.0f);rcone(T(s*.105f,1.34f,.118f),a+v3(0,.0f,.06f),.022f,.022f);rcone(T(s*.105f,1.34f,-.118f),a+v3(0,0,-.06f),.022f,.022f);}}
    pen(M_CLOTH,jacket*1.1f,0,.7f);cyl(T(0,1.49f,0),T(0,1.57f,.004f),.064f);ell(T(0,1.5f,-.07f),v3(.1f,.06f,.06f));                 // collar and folded hood
    // neck and head
    pen(M_PLAIN,skin,.02f,.5f);cyl(T(0,1.5f,.005f),T(0,1.61f,.012f),.046f);
    float nod=pose==C_LOOK?-.1f:pose==C_SIT?.03f:0;V3 hc=T(0,1.69f,.018f+nod*.2f);
    ell(hc,v3(.076f,.104f,.09f));ell(hc+v3(0,-.05f,.035f),v3(.058f,.06f,.055f));rcone(hc+v3(0,.0f,.086f),hc+v3(0,-.03f,.098f),.011f,.014f);
    for(int s=-1;s<=1;s+=2)ell(hc+v3(s*.076f,-.005f,0),v3(.012f,.028f,.018f));
    if(plain){V3 hair=seed%3==0?mix(BROWN,BG,.5f)*.3f:seed%3==1?INK*3:mix(BROWN,YELLOW,.3f)*.35f;pen(M_PLAIN,hair,.03f,.6f);dome(hc+v3(0,.012f,-.012f),v3(.082f,.1f,.096f));ell(hc+v3(0,.0f,-.05f),v3(.074f,.085f,.06f));
        pen(M_PLAIN,INK*3.2f,.1f,.4f);for(int s=-1;s<=1;s+=2)cyl(hc+v3(s*.072f,-.01f,-.004f),hc+v3(s*.094f,-.01f,-.004f),.03f);rcone(hc+v3(.085f,-.02f,.0f),hc+v3(.055f,-.06f,.08f),.005f,.005f);
        V3 prev;for(int i=0;i<=8;i++){float a=i*PI/8;V3 q=hc+v3(cosf(a)*.088f,.0f+sinf(a)*.112f,-.004f);if(i)rcone(prev,q,.006f,.006f);prev=q;}}
    else{pen(M_PLAIN,mix(BG,MUTED,.3f)*.4f,.03f,.6f);dome(hc+v3(0,.03f,-.004f),v3(.083f,.085f,.097f));ell(hc+v3(0,.045f,.075f),v3(.07f,.012f,.065f)); // cap and peak
    pen(M_PLAIN,INK*3.2f,.1f,.4f);for(int s=-1;s<=1;s+=2)cyl(hc+v3(s*.07f,-.01f,-.004f),hc+v3(s*.108f,-.01f,-.004f),.043f);
    {V3 prev;for(int i=0;i<=8;i++){float a=i*PI/8;V3 q=hc+v3(cosf(a)*.098f,.0f+sinf(a)*.118f,-.004f);if(i)rcone(prev,q,.008f,.008f);prev=q;}}}
    // arms
    V3 el[2],wr[2],hd[2];
    for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.25f,1.2f,-.03f);wr[k]=T(sd*.265f,.95f,.05f);hd[k]=v3(0,-1,.15f);}
    if(pose==C_STOP){el[0]=T(.3f,1.68f,.06f);wr[0]=T(.1f,1.92f,.1f);hd[0]=norm(v3(-.62f,.78f,0));el[1]=T(-.3f,1.68f,.06f);wr[1]=T(-.1f,1.92f,.16f);hd[1]=norm(v3(.62f,.78f,0));}
    if(pose==C_WAVE){el[0]=T(.34f,1.52f,.06f);wr[0]=T(.42f,1.8f,.1f);hd[0]=norm(v3(.2f,1,0));}
    if(pose==C_WALK){el[0]=T(.245f,1.2f,-.1f);wr[0]=T(.25f,.97f,-.15f);el[1]=T(-.245f,1.21f,.08f);wr[1]=T(-.24f,1.01f,.22f);}
    if(pose==C_SIT)for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.25f,1.18f,.06f);wr[k]=T(sd*.16f,1.1f,.33f);hd[k]=v3(0,-.2f,1);}
    if(pose==C_LOOK)for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=T(sd*.24f,1.42f,.16f);wr[k]=hc+v3(sd*.06f,-.01f,.15f);hd[k]=v3(-sd*.5f,.3f,.3f);}
    if(pose==C_HOLD){el[1]=T(-.26f,1.22f,.1f);wr[1]=T(-.2f,1.2f,.34f);hd[1]=v3(0,.3f,1);}
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 sh=T(sd*.2f,1.465f,-.005f);
        pen(M_CLOTH,jacket,0,.7f);sph(sh,.074f);rcone(sh,el[k],.066f,.054f);rcone(el[k],wr[k],.052f,.04f);sph(el[k],.054f);
        V3 fd=norm(wr[k]-el[k]);if(!plain){pen(M_PLAIN,band*.8f,.05f);penEmis=band*.05f;cyl(wr[k]-fd*.085f,wr[k]-fd*.05f,.0445f);}pen(M_CLOTH,jacket*1.15f,0,.7f);cyl(wr[k]-fd*.02f,wr[k]+fd*.005f,.043f);
        V3 d=norm(hd[k]);V3 side=norm(cross(d,cross(v3(sd,0,0),d))+v3(0,0,.01f));bool grip=(pose==C_STOP)||(pose==C_WAVE&&k==0)||(wandI>0&&pose!=C_STOP&&k==0);
        hand(wr[k],grip?fd:d,grip?norm(cross(fd,cross(d,fd))+v3(0,0,.01f)):side,glove,grip);
        if(pose==C_STOP||(pose==C_WAVE&&k==0))wand(wr[k]+fd*.06f,d,wandc,wandI);
        else if(wandI>0&&k==0)wand(wr[k]+fd*.06f,norm(v3(0,-1,.25f)),wandc,wandI*.6f);
    }
    if(pose==C_LOOK){pen(M_PLAIN,INK*3,.1f,.3f);for(int s=-1;s<=1;s+=2)cyl(hc+v3(s*.033f,-.005f,.08f),hc+v3(s*.033f,-.005f,.2f),.026f);}
    if(!plain){pen(M_PANEL,INK*4.f,.1f);penPar=9;box(T(.11f,1.38f,.128f),v3(.028f,.045f,.016f));cyl(T(.125f,1.42f,.128f),T(.125f,1.53f,.128f),.005f);} // radio
    if(sit){pen(M_PLAIN,INK*3,.05f,.5f);box(v3(0,.42f,-.02f),v3(.22f,.04f,.22f));box(v3(0,.78f,-.24f),v3(.2f,.3f,.035f));cyl(v3(0,.05f,0),v3(0,.4f,0),.035f);for(int i=0;i<5;i++){float a=i*2*PI/5;cyl(v3(0,.06f,0),v3(cosf(a)*.28f,.04f,sinf(a)*.28f),.02f);}}
    rotY(i0,v3(0,0,0),yaw);move(i0,feet);rotY_lights(l0,v3(0,0,0),yaw);for(size_t i=l0;i<lights.size();i++)lights[i].pos+=feet;(void)R;
}
// rain: thin streaks in a box, lit by whatever lamp is near. fov = vertical field of view in degrees
static void rain(V3 c,V3 half,int n,uint32_t seed,V3 fall,float fov){
    Rng R{seed};float px=tanf(fov*PI/360.f)*2/2160.f;fall=norm(fall);pen(M_RAINDROP,FG*.4f,0,.6f);
    for(int i=0;i<n;i++){V3 p=c+v3((R.f()*2-1)*half.x,(R.f()*2-1)*half.y,(R.f()*2-1)*half.z);float d=dot(p-cam.pos,cam.fwd);float L=.3f+.5f*R.f();if(d<4.5f)continue;
        cyl(p,p+fall*L,fmaxf(.0008f,d*px*.42f));}
}
