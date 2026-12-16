// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Computed surfaces: painted steel with seams and rivets, text blocks,
// dot-matrix signs, belts, gratings, tanks, concrete, hazard stripes, louvres,
// name plates, screens. Nothing is read from a file.
#pragma once
#include "engine.h"

enum {M_PLAIN=0,M_PANEL,M_WINDOWS,M_CRATE,M_SIGN,M_BELT,M_GRATE,M_GLOW,M_TANK,M_STONE,
      M_HAZ,M_LOUVRE,M_LABEL,M_SCREEN,M_PERF,M_TREAD,M_CLOTH,M_USER=24};
static std::vector<std::string> strings;
static int str_id(const char*s){strings.push_back(s);return strings.size()-1;}
static V3 GLOW_A={.5f,.8f,1},GLOW_B={.9f,.95f,1},GLOW_C={.3f,.5f,.8f};
static V3 INK={.01f,.012f,.015f},PAINT={.5f,.6f,.7f}; // dark and light marking colours, set from the palette
static float WET=.0f; // 0..1: how much rain sheen steel gets

// face coordinates in metres, u to the viewer's right, v up; hu,hv half sizes
static inline void face_uv(const Prim&pr,const Hit&h,float&u,float&v,float&hu,float&hv){
    int ax=h.face%3;bool neg=h.face>=3;
    if(pr.type!=BOX){u=h.lp.x;v=h.lp.y;hu=pr.h.x*PI;hv=pr.h.y*.5f;v-=hv;return;}
    if(ax==0){u=neg?-h.lp.z:h.lp.z;v=h.lp.y;hu=pr.h.z;hv=pr.h.y;}
    else if(ax==2){u=neg?h.lp.x:-h.lp.x;v=h.lp.y;hu=pr.h.x;hv=pr.h.y;}
    else{u=h.lp.x;v=h.lp.z;hu=pr.h.x;hv=pr.h.z;}
}
static inline float line_mask(float x,float period,float width,float fw){ // 1 on lines
    float d=fabsf(fr(x/period+.5f)-.5f)*period;return 1-sm(width*.5f,width*.5f+fw+1e-4f,d);
}
// made-up neutral words for the lines of text on blocks and screens
static const char*TOK[]={"ok","run","id","get","put","log","0x3f","true","null","set","if","for","end","in","out","sum","key","val","42","7",
    "done","next","a=1","x+y","i<n","row","col","tmp","buf","len","0","1","::","--","x=0","n+1"};
static inline char line_char(int seed,int row,int col){
    int ind=(h3(row,seed,9)<.3f)?2:0;if(col<ind)return ' ';int pos=ind;int maxlen=6+int(13*h3(row,seed,3));if(col>=maxlen)return ' ';
    for(int k=0;k<10;k++){const char*t=TOK[hsh((uint32_t)seed*131u+row*17u+k*7u)%36u];int L=strlen(t);if(col<pos+L)return t[col-pos];pos+=L;if(col==pos)return ' ';pos++;}
    return ' ';
}
// lines of text in a u,v box (0..1, v down); returns ink coverage. cols x rows characters.
static inline float text_lines(int seed,float nu,float nv,int cols,int rows,float fwu,float fwv=0){
    if(nu<0||nu>=1||nv<0||nv>=1)return 0;
    float flat=sm(.7f,1.5f,fwv*rows*9.f);if(flat>=1)return .17f; // rows too fine to tell apart: one even tone
    float x=nu*cols,y=nv*rows;int ci=int(x),ri=int(y);float fx=fr(x)*6.f,fy=fr(y)*9.f-1.f;
    char c=line_char(seed,ri,ci);if(c==' ')return .17f*flat;
    float far_=sm(.9f,1.7f,fwu*cols*6.f);float bar=(fy>=0&&fy<7)?.42f:0; // too far to read: an even bar
    if(far_>=1)return mixf(bar,.17f,flat);
    float g=(fy<0||fy>=7||fx>=5)?0.f:(float)((FONT[glyph_id(c)][int(fy)]>>(4-int(fx)))&1);
    return mixf(mixf(g,bar,far_),.17f,flat);
}

static void std_surface(const Prim&pr,const Hit&h,V3 p,V3 rd,float dist,Surf&s){
    float u,v,hu,hv;face_uv(pr,h,u,v,hu,hv);float fw=dist*.0005f;
    float fwg=fw/fmaxf(fabsf(dot(h.n,rd)),.1f); // footprint of a pixel on a surface seen at a slant
    // a small bevel on every box edge: it catches the light and reads as a crisp edge
    float edge=0;
    if(pr.type==BOX&&pr.mat!=M_GLOW&&pr.mat!=M_SCREEN){
        float hx[3]={pr.h.x,pr.h.y,pr.h.z},l[3]={h.lp.x,h.lp.y,h.lp.z};V3 ax[3]={pr.U,pr.Vv,pr.Wv};int a=h.face%3;
        float be=fminf(.012f,fminf(hx[(a+1)%3],hx[(a+2)%3])*.3f);
        if(be>fw*.6f){for(int q=1;q<3;q++){int k=(a+q)%3;float dd=hx[k]-fabsf(l[k]);if(dd<be){float t=1-dd/be;s.n=s.n+ax[k]*((l[k]>0?1.f:-1.f)*t*.9f);edge=fmaxf(edge,t);}}
            if(edge>0)s.n=norm(s.n);}
    }
    switch(pr.mat){
    case M_PLAIN:{
        float g=fbm2(u*3.f+pr.seed,v*3.f,3);bool wall=pr.type!=BOX||h.face%3!=1;
        float streak=wall?sm(.45f,.8f,fbm2(u*4.f+pr.seed,v*.3f,3))*.3f:0;float scr=sm(.80f,.9f,n2(u*2.f+pr.seed,v*90.f))*sm(.4f,.6f,n2(u*.7f,v*.7f+pr.seed))*.5f;
        float chip=0;if(pr.type==BOX){float ed=fminf(hu-fabsf(u),hv-fabsf(v));chip=sm(.5f,.72f,fbm2(u*14.f+pr.seed,v*14.f,3))*(1-sm(.0f,.05f,ed));}
        s.alb=pr.col*(.8f+.4f*g)*(1-streak)*(1+scr)*(.94f+.12f*n2(u*70.f,v*70.f))*(1+.6f*edge)*(1+.9f*chip);
        if(WET>0){float w=sm(.45f,.7f,fbm2(u*1.3f+pr.seed*.7f,v*.4f,3))*WET;s.refl=mixf(pr.refl,.22f,w);s.rough=mixf(pr.rough,.03f,w);}
    }break;
    case M_PANEL:{
        float pw=pr.par>0?pr.par:1.5f;float ph=pr.type==BOX?pw*1.6f:pw*1.2f;
        float uu=u+hu,vv=v+hv;int ci=floorf(uu/pw+.5f),cj=floorf(vv/ph+.5f);
        float su=fabsf(fr(uu/pw+.5f)-.5f)*pw,sv=fabsf(fr(vv/ph+.5f)-.5f)*ph;float sd=fminf(su,sv);
        float seam=1-sm(.005f,.009f+fw,sd);
        float tone=.8f+.4f*h3(ci,cj,pr.seed);
        bool wall=pr.type!=BOX||h.face%3!=1;
        float streak=wall?sm(.35f,.75f,fbm2(uu*2.5f+pr.seed,vv*.25f,3))*.45f:sm(.4f,.8f,fbm2(uu*.9f+pr.seed,vv*.9f,3))*.3f;
        float blot=sm(.55f,.8f,fbm2(uu*.4f+pr.seed*3.1f,vv*.4f,4));
        float wear=sm(.5f,.8f,fbm2(uu*5.f,vv*5.f+pr.seed,3))*(1-sm(.0f,.10f,sd));
        float fine=.92f+.16f*n2(uu*60.f,vv*14.f);
        float riv=0,lip=0;
        if(fw<.012f){
            float d1=sqrtf(sq(su-.045f)+sq((fr(vv/.18f)-.5f)*.18f)),d2=sqrtf(sq(sv-.045f)+sq((fr(uu/.18f)-.5f)*.18f));
            float dr=fminf(d1,d2);riv=1-sm(.011f,.015f+fw,dr);
            if(riv>0){V3 t1=pr.type==BOX?(h.face%3==0?pr.Wv:pr.U):pr.U;s.n=norm(s.n+v3(0,1,0)*(.5f*riv*sat((dr)/.012f))+t1*.0f);}
            lip=(sd>.009f&&sd<.016f+fw)?1.f:0.f;
        }else riv=.12f*(1-sm(.03f,.07f,sd));
        s.alb=pr.col*(tone*fine*(1-streak)*(1-.35f*blot)*(1-.75f*seam)*(1+.7f*riv)*(1+.25f*lip)*(1+.5f*wear)*(1+.6f*edge));
        s.refl=pr.refl*(1-streak)*(1-seam);s.rough=pr.rough+.2f*blot;
        if(WET>0){float w=sm(.4f,.7f,fbm2(uu*1.1f+pr.seed*.7f,vv*.3f,3))*WET*(1-seam);s.refl=mixf(s.refl,.25f,w);s.rough=mixf(s.rough,.03f,w);}
    }break;
    case M_WINDOWS:{
        float cw=3.2f,chh=3.4f;if(pr.type!=BOX){cw=2.4f;}
        float uu=u+hu,vv=v+hv;int ci=floorf(uu/cw),cj=floorf(vv/chh);float fu=fr(uu/cw),fv=fr(vv/chh);
        bool isface=h.face%3!=1;s.emis={0,0,0};
        float tone=.85f+.3f*h3(ci/3,cj,pr.seed);s.alb=pr.col*tone*(1-.4f*sm(.4f,.8f,fbm2(uu*1.5f,vv*.2f+pr.seed,3)));
        bool bandrow=pr.par>=.9f||h2(cj*3+1,pr.seed*13)>.62f;
        if(isface&&fw<.06f){float seam=fmaxf(line_mask(uu,cw*.5f,.03f,fw),line_mask(vv,chh,.04f,fw));s.alb=s.alb*(1-.45f*seam);}
        if(isface&&bandrow&&fu>.12f&&fu<.88f&&fv>.3f&&fv<.82f&&vv<2*hv-.5f){
            float r=h3(ci,cj,pr.seed*7+1);float rowlit=h2(cj,pr.seed*13);
            float lit=(r<pr.par*(.4f+1.2f*rowlit))?1:0;
            float mull=fmaxf(line_mask(fu-.12f,.76f/3,.035f,fw/cw),line_mask(fv-.3f,.52f/2,.03f,fw/chh));
            if(lit>0){float k=h3(ci,cj,pr.seed*3+5);V3 c=k<.5f?GLOW_A:k<.8f?GLOW_B:GLOW_C;
                float in=.6f+.8f*h3(ci,cj,pr.seed+91);float sh=.55f+.45f*sm(.3f,.8f,fv)*n2(uu*3,vv*3);
                float blind=h3(ci,cj,77)<.3f?(fr(fv*40)<.5f?.35f:1.f):1.f;
                s.emis=c*(pr.emis.x*in*sh*blind*(1-mull));s.alb=s.alb*.3f;}
            else{s.alb=pr.col*.25f;s.refl=.35f;s.rough=.03f;}
            if(mull>.5f){s.alb=pr.col*.5f;s.refl=.05f;}
        }
    }break;
    case M_CRATE:{ // a block of text: steel frame, dark glass, lit lines
        float nu=(u+hu)/(2*hu),nv=(v+hv)/(2*hv);
        float eu=fminf(nu,1-nu)*2*hu,ev=fminf(nv,1-nv)*2*hv;float ed=fminf(eu,ev);
        float fwd=fminf(.07f,.12f*fminf(hu,hv)*2);
        s.alb=pr.col*.22f;float g=.02f;s.refl=.12f;s.rough=.0f;
        if(ed<fwd){ // frame
            float corner=(fmaxf(eu,ev)<fwd*2.6f)?1.f:0.f;float bolt=0;
            if(corner>0&&fw<.01f){float d=sqrtf(sq(eu-fwd*.5f)+sq(ev-fwd*.5f));float d2=sqrtf(sq(fmaxf(eu,ev)-fwd*1.9f)+sq(fminf(eu,ev)-fwd*.5f));bolt=1-sm(.009f,.013f,fminf(d,d2));}
            float scr=.85f+.3f*n2(u*50.f+pr.seed,v*50.f);
            s.alb=pr.col*(1.15f+.35f*corner)*scr*(1+.8f*bolt)*(1+.7f*edge);g=.0f;s.refl=.2f;s.rough=.25f;
            if(ed>fwd-.006f)s.alb=s.alb*.35f; // shadow line where the glass sits in
        }else{
            int cols=std::min(19,std::max(6,int(hu*2*12.5f))),rows=std::min(7,std::max(3,int(hv*2*8.f)));float m=fwd/(2*hu)+.07f,mv=fwd/(2*hv)+.09f;
            float t=text_lines(pr.seed*7+h.face,(nu-m)/(1-2*m),((1-nv)-mv)/(1-2*mv),cols,rows,fwg/(2*hu*(1-2*m)),fwg/(2*hv*(1-2*mv)));
            if(t>0)g=t*(1.f+.7f*(h3(int((1-nv)*rows),pr.seed,5+h.face)<.18f));
        }
        s.emis=pr.emis*g;
    }break;
    case M_SIGN:{
        const std::string&st=strings[(int)pr.par];int n=st.size();
        float nu=(u+hu)/(2*hu),nv=(v+hv)/(2*hv);s.alb=pr.col;s.emis={0,0,0};
        float cell=fminf(2*hu*.86f/(n*6-1),2*hv*.7f/7.f);
        float x=(u+(n*6-1)*cell*.5f)/cell,y=(3.5f*cell-v)/cell;
        float ed=fminf(fminf(nu,1-nu)*hu,fminf(nv,1-nv)*hv)*2;float fr_=fminf(.09f,.12f*hv);
        if(ed<fr_){s.alb=pr.col*3.f*(1+.6f*edge);s.refl=.2f;s.rough=.3f;
            if(fw<.012f){float su=fminf(nu,1-nu)*2*hu,sv=fminf(nv,1-nv)*2*hv;float along=su<sv?v:u;float d=sqrtf(sq(ed-fr_*.5f)+sq((fr(along/.3f)-.5f)*.3f));s.alb=s.alb*(1+.9f*(1-sm(.010f,.014f,d)));}}
        else if(h.face%3!=1&&x>=-1&&y>=-1&&y<8&&x<n*6){
            float m=(x>=0&&y>=0&&y<7)?text_mask(st.c_str(),n,x,y/7.f):0;float dx=fr(x)-.5f,dy=fr(y)-.5f;float dot_=1-sm(.30f,.46f,sqrtf(dx*dx+dy*dy));
            dot_=mixf(dot_,.55f,sm(.25f,.5f,fwg/cell));
            s.emis=pr.emis*(m*dot_)+pr.emis*(.012f*dot_);s.alb=pr.col*(.6f+.6f*dot_);
        }
    }break;
    case M_BELT:{
        float along=h.lp.x+pr.h.x,across=h.lp.z;
        float chev=line_mask(along+fabsf(across)*.6f,1.2f,.07f,fw);
        float rib=fw<.01f?line_mask(along,.06f,.012f,fw)*.25f:.05f;
        float scuff=sm(.45f,.75f,fbm2(along*.8f+pr.seed,across*4.f,3));
        float edgeband=sm(pr.h.z-.09f,pr.h.z-.07f,fabsf(across));
        s.alb=pr.col*(.8f+.4f*n2(along*5,across*5))*(1+.9f*chev)*(1-rib)*(1+.8f*scuff)*(1+1.2f*edgeband);s.rough=mixf(.12f,.4f,scuff);s.refl=mixf(.10f,.03f,scuff);
    }break;
    case M_GRATE:{
        float a=line_mask(h.lp.x,.10f,.022f,fw),b=line_mask(h.lp.z,.035f,.008f,fw);float m=mixf(fmaxf(a,b),.42f,sm(.006f,.02f,fwg));
        if(pr.type==BOX&&h.face%3!=1)m=1;
        s.alb=pr.col*(.12f+1.2f*m)*(1+.5f*edge);s.refl=pr.refl*m;
    }break;
    case M_TANK:{
        float uu=u,vv=h.lp.y;float bp=pr.par>0?pr.par:3.f;float band=line_mask(vv,bp,.10f,fw);float seam=line_mask(uu,2.4f,.012f,fw)*(1-band);
        float streak=sm(.5f,.85f,fbm2(uu*4.5f+pr.seed,vv*.07f,3))*(bp<40?.3f+.7f*(1-fr(vv/bp)):1.f); // runs start under each band
        float riv=0;if(fw<.012f&&bp<40){float bd=fabsf(fr(vv/bp+.5f)-.5f)*bp;float d=sqrtf(sq(bd-.03f)+sq((fr(uu/.16f)-.5f)*.16f));riv=(1-sm(.010f,.014f,d));
            float sdv=fabsf(fr(uu/2.4f+.5f)-.5f)*2.4f;float d2=sqrtf(sq(sdv-.04f)+sq((fr(vv/.16f)-.5f)*.16f));riv=fmaxf(riv,1-sm(.010f,.014f,d2));}
        float fine=.93f+.14f*n2(uu*50.f,vv*9.f);
        s.alb=pr.col*(1-.5f*streak)*(1+.45f*band)*(1-.6f*seam)*(1+.8f*riv)*fine*(.85f+.3f*n2(uu*.3f,vv*.3f+pr.seed));
        s.refl=pr.refl*(1-.7f*streak);
        if(WET>0){float w=sm(.4f,.7f,fbm2(uu*1.1f+pr.seed*.7f,vv*.25f,3))*WET;s.refl=mixf(s.refl,.25f,w);s.rough=mixf(s.rough,.03f,w);}
    }break;
    case M_STONE:{ // cast concrete: board lines, tie holes, stains
        float bw=pr.par>0?pr.par:2.4f,bh=bw*.5f;float uu=u+hu,vv=v+hv;int cj=floorf(vv/bh);int ci=floorf(uu/bw);
        float seam=fmaxf(line_mask(uu,bw,.012f,fw),line_mask(vv,bh,.012f,fw));
        float tone=.85f+.3f*h3(ci,cj,pr.seed);
        float st=fbm3(p*.6f,4);float streak=sm(.42f,.8f,fbm2(uu*.9f+pr.seed,vv*.08f,4));
        float tie=0;if(fw<.02f){float d=sqrtf(sq((fr(uu/bw)-.5f)*bw*.999f-bw*.3f)+sq((fr(vv/bh)-.5f)*bh));tie=1-sm(.022f,.03f,d);}
        float pit=n3(p*9.f);
        s.alb=pr.col*(tone*(.7f+.6f*st)*(1-.5f*streak)*(1-.5f*seam)*(1-.6f*tie)*(.9f+.2f*pit)*(1+.5f*edge));s.rough=.8f;s.refl=.02f;
    }break;
    case M_HAZ:{ // warning stripes
        float w=pr.par>0?pr.par:.18f;float k=fr((u+v)/(2*w));float m=sm(.5f-fw/w,.5f+fw/w,fabsf(k-.5f)*2);
        float chip=sm(.5f,.7f,fbm2(u*9.f+pr.seed,v*9.f,3));
        s.alb=mix(INK*1.5f,PAINT,m)*(1-.45f*chip)*(.85f+.3f*n2(u*30.f,v*30.f))*(1+.4f*edge);s.refl=.06f;s.rough=.4f;
    }break;
    case M_LOUVRE:{ // slatted vent
        float sp=pr.par>0?pr.par:.07f;float k=fr((v+hv)/sp);float eu=fminf(hu-fabsf(u),hv-fabsf(v));
        if(eu<.035f||(pr.type==BOX&&h.face%3==1)){s.alb=pr.col*1.2f*(1+.6f*edge);}
        else if(fwg>sp*.5f){s.alb=pr.col*.45f;}
        else{s.alb=pr.col*(k<.3f?.06f:.5f+.9f*k);if(k>=.3f)s.n=norm(s.n+v3(0,.7f,0));}
        s.refl=.05f;
    }break;
    case M_LABEL:{ // small name plate with dark letters
        const std::string&st=strings[(int)pr.par];int n=st.size();
        float cell=fminf(2*hu*.84f/(n*6-1),2*hv*.62f/7.f);float x=(u+(n*6-1)*cell*.5f)/cell,y=(3.5f*cell-v)/cell;
        float ed=fminf(hu-fabsf(u),hv-fabsf(v));
        s.alb=pr.col*(.9f+.2f*n2(u*40.f,v*40.f))*(1+.4f*edge);s.refl=.1f;s.rough=.3f;
        if(ed<fminf(.012f,hv*.18f))s.alb=s.alb*.45f;
        if(h.face%3!=1&&x>=0&&y>=0&&y<7&&x<n*6){float m=fw/cell>.9f?.35f:text_mask(st.c_str(),n,x,y/7.f);s.alb=mix(s.alb,INK,m);}
    }break;
    case M_SCREEN:{ // status screen with lines of text
        float nu=(u+hu)/(2*hu),nv=(v+hv)/(2*hv);float ed=fminf(hu-fabsf(u),hv-fabsf(v));
        s.alb=INK;s.refl=.15f;s.rough=.03f;s.emis=pr.emis*.035f;
        if(ed<.025f){s.alb=pr.col;s.emis={0,0,0};s.refl=.1f;s.rough=.3f;break;}
        if(pr.type==BOX&&h.face%3==1)break;
        int rows=std::max(3,int(hv*2/.075f)),cols=std::max(8,int(hu*2/.036f));
        float t=text_lines(pr.seed*3+1,(nu-.06f)/.88f,((1-nv)-.08f)/.84f,cols,rows,fw/(2*hu));
        float bar=(1-nv)<.07f?.5f:0;
        s.emis=pr.emis*(.035f+fmaxf(t,bar))*(.9f+.1f*sinf(v*900.f));
    }break;
    case M_PERF:{ // skin of a perforated drum
        float fine=.9f+.2f*n2(u*40.f,v*40.f);float streak=sm(.4f,.8f,fbm2(u*.35f+pr.seed,v*5.f,3));float blot=sm(.5f,.8f,fbm2(u*.8f,v*.8f+pr.seed,4));
        float scr=sm(.72f,.86f,n2(u*1.5f,v*140.f+pr.seed))*.6f; // rub marks run around the drum
        float sec=line_mask(u,pr.h.x*2*PI/8,.014f,fw);float weld=fw<.02f?line_mask(u-.03f,pr.h.x*2*PI/8,.03f,fw)*(.5f+.5f*n2(v*60.f,u)):0;
        float em=fminf(h.lp.y,pr.h.y-h.lp.y);float bolt=0;if(pr.cutD>0&&fw<.012f){float d=sqrtf(sq(em-pr.cutD*.5f)+sq((fr(u/.2f)-.5f)*.2f));bolt=1-sm(.016f,.02f,d);}
        s.alb=pr.col*fine*(1-.4f*streak)*(1-.3f*blot)*(1+scr)*(1-.6f*sec)*(1+.5f*weld)*(1+.9f*bolt);s.refl=pr.refl*(1-.5f*blot);s.rough=pr.rough+.15f*blot;
        if(pr.cut&&fw<.02f){int n=std::max(1,(int)roundf(2*PI*pr.h.x/pr.cutA));float pu=2*PI/n;int j=floorf(h.lp.y/pr.cutB);float a=h.lp.x/pr.h.x/pu+((j&1)?.5f:0.f);
            float du=(fr(a)-.5f)*pu*pr.h.x,dv=(fr(h.lp.y/pr.cutB)-.5f)*pr.cutB;float d=pr.cut==1?sqrtf(du*du+dv*dv)-pr.cutC:fmaxf(fabsf(du)-pr.cutC,fabsf(dv)-pr.cutB*.36f);
            if(d<.012f&&h.lp.y>pr.cutD&&h.lp.y<pr.h.y-pr.cutD)s.alb=s.alb*1.9f;} // pressed rim of each hole
    }break;
    case M_TREAD:{ // tyre or track
        float k=line_mask(u+fabsf(v)*.5f,.07f,.03f,fw);if(fw>.03f)k=.4f;if(pr.type!=BOX&&h.face==1)k=.3f;
        s.alb=pr.col*(.5f+1.1f*k);s.rough=.6f;s.refl=.02f;
    }break;
    case M_CLOTH:{ // workwear
        float w=.9f+.2f*n2(p.x*260.f,p.y*260.f+p.z*260.f);float fold=.62f+.76f*fbm3(p*v3(16,6,16),3);
        s.alb=pr.col*w*fold;s.rough=.7f;s.refl=.0f;
    }break;
    default:break;
    }
}
