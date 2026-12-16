// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The railway kit: rails, sleepers and points, line lamps, signals, overhead
// wires, platforms and canopies, brick buildings, an electric locomotive,
// coaches, goods wagons, a shunter, travellers and rain. Sizes are in metres.
#pragma once
#include "kit.h"

enum {M_RAIL=M_SCENE,M_WIN,M_WAGON,M_BRICK,M_GLASSROOF,M_BOARD,M_RAINDROP,M_PAVE,M_RIBBED,M_GRASS,M_BALLAST,M_SCENE2};
static const float RT=.29f,GAUGE=.75f;       // rail top above the ballast, half the track gauge
static const V3 WARM=mix(BRIGHT_YELLOW,ORANGE,.22f),HEADC=mix(FOREGROUND,BRIGHT_YELLOW,.2f);
static const V3 X={1,0,0},Z={0,0,1},NX={-1,0,0},NZ={0,0,-1};

// the 5 x 7 letters drawn as strokes: distance (in cells) from x,y to the lines that join neighbouring dots
static inline float glyph_dist(const char*s,int n,float x,float y){
    auto bit=[&](int cx,int cy)->bool{if(cx<0||cy<0||cy>=7)return false;int gi=cx/6,c=cx%6;if(gi>=n||c>=5)return false;return (FONT[glyph_id(s[gi])][cy]>>(4-c))&1;};
    int ix=floorf(x),iy=floorf(y);float best=9;static const int D[4][2]={{1,0},{0,1},{1,1},{1,-1}};
    for(int b=-1;b<=1;b++)for(int a=-2;a<=1;a++){int cx=ix+a,cy=iy+b;if(!bit(cx,cy))continue;float px=x-(cx+.5f),py=y-(cy+.5f);best=fminf(best,px*px+py*py);
        for(int k=0;k<4;k++){int nx=cx+D[k][0],ny=cy+D[k][1];if(!bit(nx,ny))continue;if(k>=2&&(bit(cx+D[k][0],cy)||bit(cx,cy+D[k][1])))continue;
            float ex=D[k][0],ey=D[k][1];float t=sat((px*ex+py*ey)/(ex*ex+ey*ey));float qx=px-ex*t,qy=py-ey*t;best=fminf(best,qx*qx+qy*qy);}}
    return sqrtf(best);
}
static void rail_surf(const Prim&pr,const Hit&h,V3 p,V3 rd,float dist,Surf&s){
    float u,v,hu,hv;face_uv(pr,h,u,v,hu,hv);float fw=dist*.0005f;s.emis={0,0,0};
    switch(pr.mat){
    case M_RAIL:{
        if(h.face%3==1&&h.n.y>0){float run=.8f+.4f*n2(h.lp.x*.7f+pr.seed,h.lp.z*60.f);s.alb=FG*.30f*run;s.refl=.55f;s.rough=.03f;}
        else{s.alb=mix(BROWN,ORANGE,.3f)*.2f*(.6f+.8f*n2(p.x*20+p.z*3,p.y*40));s.refl=.03f+.1f*WET;s.rough=.5f;}
    }break;
    case M_WIN:{ // a window pane with the lit inside painted on it
        float ed=fminf(hu-fabsf(u),hv-fabsf(v));s.alb=BG*.08f;s.refl=.3f;s.rough=0;
        if(pr.type==BOX&&hu<.02f)break;
        if(ed<.03f){s.alb=ed<.012f?PALE*1.1f:INK*3.f;s.refl=.12f;s.rough=.3f;break;}
        float nv=v/hv;float Lk=pr.par;
        if(Lk>0){
            float g=.5f+.5f*sm(-1,1,nv);float strip=sm(.78f,.84f,nv)*1.1f;float rack=(nv>.5f&&nv<.58f)?.5f:1.f;float sil=0;
            int ns=std::max(1,int(hu*2/.62f));float pw=2*hu/ns;int si=floorf((u+hu)/pw);float du=(u+hu)-(si+.5f)*pw;
            if(hv>.3f){float top=-.06f-sq(du)*3.f;sil=sm(.22f,.2f,fabsf(du))*sm(top+.01f,top-.01f,v);                    // seat back
                if(h2(si,pr.seed)<.5f){float hx=du-.05f*(h2(si+3,pr.seed)-.5f),hy=v-.12f;sil=fmaxf(sil,sm(.105f,.09f,sqrtf(hx*hx+hy*hy*.85f)));
                    sil=fmaxf(sil,sm(.2f,.17f,fabsf(hx))*sm(.02f,-.0f,v));}}
            float curt=(fabsf(u)>hu-.13f)?.45f+.2f*sinf(u*150.f):1.f;
            float tint=h2(pr.seed,17);V3 c=mix(WARM,FG,.15f+.3f*tint);
            s.emis=c*(Lk*(.8f*g*rack*(1-.88f*sil)*curt+.6f*strip*curt));
        }else if(Lk<0){ // a cab: dim, with the desk glow and a driver
            float desk=sm(-.55f,-.8f,nv);float hx=u-hu*.3f,hy=v+hv*.1f;float drv=fr(-Lk)>.4f?sm(.12f,.1f,sqrtf(hx*hx+hy*hy))+sm(.24f,.2f,fabsf(hx))*sm(-.02f,-.06f,hy):0.f;Lk=-floorf(-Lk+.01f);
            s.emis=(mix(BBLU,FG,.3f)*.16f+BYEL*(.5f*desk))*(-Lk)*(1-.85f*sat(drv));
        }
    }break;
    case M_WAGON:{
        float uu=u+hu,vv=v+hv;float rib=line_mask(uu,pr.par>0?pr.par:1.1f,.07f,fw);float grime=sm(.3f,.75f,fbm2(uu*1.2f+pr.seed,vv*.6f,4));
        float streak=sm(.4f,.8f,fbm2(uu*3.f+pr.seed,vv*.2f,3))*.35f;float chip=sm(.62f,.75f,fbm2(uu*9.f,vv*9.f+pr.seed,3));
        s.alb=pr.col*(1-.5f*grime)*(1-.35f*rib)*(1-streak)*(.8f+.4f*h2(int(uu/2.2f),pr.seed))*(1+.8f*chip*grime);s.refl=.06f+.15f*WET;s.rough=.35f;
        if(pr.type==BOX&&rib>0&&fw<.02f)s.n=norm(s.n+(h.face%3==0?pr.Wv:pr.U)*(.5f*rib*((fr(uu/(pr.par>0?pr.par:1.1f)+.5f)>.5f)?1.f:-1.f)));
    }break;
    case M_RIBBED:{ // bellows, corrugated sheet
        float w=pr.par>0?pr.par:.08f;float k=fr((h.face%3==1?h.lp.z:(h.face%3==0?h.lp.z:h.lp.x))/w);float m=mixf(fabsf(k-.5f)*2,.5f,sm(.2f,.6f,fw/w));
        s.alb=pr.col*(.35f+1.1f*m);s.rough=.6f;s.refl=.03f;
    }break;
    case M_BRICK:{
        float bw=.5f,bh=.16f;float uu=u+hu,vv=v+hv;int cj=floorf(vv/bh);float off=(cj&1)*.5f*bw;int ci=floorf((uu+off)/bw);
        float seam=fw<.02f?fmaxf(line_mask(uu+off,bw,.025f,fw),line_mask(vv,bh,.025f,fw)):.25f;
        s.alb=pr.col*(.75f+.5f*h2(ci,cj))*(1-.45f*seam)*(1-.4f*sm(.4f,.8f,fbm2(uu*.5f,vv*.15f+pr.seed,3)));
        if(h.face%3!=1){float cw=2.6f,chh=3.2f;float fu=fr(uu/cw),fv=fr(vv/chh);int wi=floorf(uu/cw),wj=floorf(vv/chh);
            if(fu>.28f&&fu<.72f&&fv>.26f&&fv<.8f&&vv<2*hv-.4f){
                if(fu>.3f&&fu<.7f&&fv>.3f&&fv<.78f){bool lit=h3(wi,wj,pr.seed)<pr.par;float mull=fmaxf(line_mask(fu-.3f,.2f,.02f,fw/cw),line_mask(fv-.3f,.24f,.02f,fw/chh));
                    if(lit){s.alb=BG*.1f;V3 c=mix(BYEL,ORANGE,h3(wi,wj,3)*.6f);if(h3(wi,wj,5)<.12f)c=mix(BBLU,FG,.3f);
                        float blind=h3(wi,wj,11)<.35f?sm(.45f,.5f,fv)*.6f+.4f:1.f;
                        s.emis=c*((1.3f+1.2f*h3(wi,wj,9))*(1-.8f*mull)*(.6f+.4f*sm(.3f,.6f,fv))*blind);}else{s.alb=BG*.25f;s.refl=.4f;s.rough=.0f;}}
                else s.alb=mix(MUTED,FG,.4f)*.45f;}} // stone surround
    }break;
    case M_GLASSROOF:{
        float rib=fmaxf(line_mask(h.lp.x,1.2f,.06f,fw),line_mask(h.lp.z,3.f,.1f,fw));
        float dirt=.6f+.6f*fbm2(h.lp.x*1.5f+pr.seed,h.lp.z*.5f,3);
        s.alb=mix(BG*.25f,STEEL,rib);s.emis=h.face%3==1?WARM*(pr.par*dirt*(1-.9f*rib)):v3(0,0,0);s.refl=.2f*(1-rib);s.rough=.05f;
    }break;
    case M_BOARD:{ // a name board: light box (par2 in refl slot > 0) or painted enamel
        const std::string&st=strings[(int)pr.par];int n=st.size();
        float cell=fminf(2*hu*.84f/(n*6-1),2*hv*.62f/7.f);float x=(u+(n*6-1)*cell*.5f)/cell,y=(3.5f*cell-v)/cell;
        float ed=fminf(hu-fabsf(u),hv-fabsf(v));bool face=pr.type==BOX&&hu>.05f&&hv>.05f&&h.face%3!=1;
        float lit=pr.cutA;s.refl=.08f;s.rough=.3f;
        if(!face||ed<.035f){s.alb=STEEL*1.3f;s.refl=.2f;break;}
        float ink=0;if(x>-1&&y>-1&&y<8&&x<n*6+1){float aa=fminf(.3f,fw/cell*.8f+.015f);ink=1-sm(.45f-aa,.45f+aa,glyph_dist(st.c_str(),n,x,y));}
        float bd=ed-.035f;float bw=cell*.32f;ink=fmaxf(ink,sm(bw*.9f,bw,bd)*sm(bw*2.f,bw*1.9f,bd)*(1-sm(.5f,1.5f,fw/bw)));
        if(lit>0){float tube=.86f+.14f*cosf(v/hv*PI*1.5f);float mott=.93f+.1f*n2(u*6.f+pr.seed,v*6.f);
            s.emis=mix(FG,BYEL,.3f)*(lit*(1-.97f*ink)*tube*mott);s.alb=BG*.15f;}
        else{float chip=sm(.6f,.72f,fbm2(u*7.f+pr.seed,v*7.f,3))*sm(.3f,.0f,ed);s.alb=mix(mix(pr.col,FG*.7f,ink),BROWN*.3f,chip)*(.9f+.2f*n2(u*30.f,v*30.f));s.refl=.25f;s.rough=.2f;}
    }break;
    case M_RAINDROP:{s.alb=pr.col;s.emis=pr.col*.012f;s.refl=0;s.rough=.6f;}break;
    case M_PAVE:{
        if(!(h.face%3==1&&h.n.y>0)){s.alb=pr.col*.7f*(.8f+.4f*fbm2(u*2.f,v*2.f,3))*(1-.4f*sm(.4f,.8f,fbm2(u*1.5f+pr.seed,v*.2f,3)));s.rough=.7f;s.refl=.02f;break;}
        float sz=pr.par>0?pr.par:.6f;int ci=floorf(p.x/sz),cj=floorf(p.z/sz+(ci&1)*.5f);
        float jx=fabsf(fr(p.x/sz+.5f)-.5f)*sz,jz=fabsf(fr(p.z/sz+(ci&1)*.5f+.5f)-.5f)*sz;float joint=1-sm(.006f,.012f+fw,fminf(jx,jz));
        float tone=.8f+.4f*h2(ci,cj+pr.seed);float st=fbm2(p.x*.9f,p.z*.9f,4);float speck=.92f+.16f*n2(p.x*60.f,p.z*60.f);
        float pud=sm(.52f,.6f,fbm2(p.x*.5f+3,p.z*.3f,3))*WET;
        s.alb=pr.col*tone*(.75f+.5f*st)*speck*(1-.55f*joint)*(1-.35f*WET);
        s.refl=mixf(.04f+.12f*WET*(1-joint),.5f,pud);s.rough=mixf(.4f-.28f*WET,.0f,pud);
        if(pud>.5f&&RAINING>0&&dist<60){for(int k=0;k<2;k++){float cs=.4f+.25f*k;int i=floorf(p.x/cs+k*.37f),j=floorf(p.z/cs+k*.61f);
            float cx=(i-k*.37f+.2f+.6f*h2(i+k*77,j))*cs,cz=(j-k*.61f+.2f+.6f*h2(j+31,i+k*77))*cs;float ph=h2(i*3+k,j*5+2);float r0=ph*cs*.42f;
            float dx=p.x-cx,dz=p.z-cz;float dd=sqrtf(dx*dx+dz*dz)+1e-5f;float w=expf(-sq((dd-r0)/.012f))*(1-ph)*RAINING;s.n=norm(s.n+v3(dx/dd,0,dz/dd)*(w*.22f*sinf((dd-r0)*260.f)));}}
    }break;
    case M_BALLAST:{V3 n=s.n;float k=ballast_tone(p,fw,n);if(h.face%3==1)s.n=n;s.alb=mix(MUTED,BROWN,.3f)*.34f*k*(.8f+.4f*fbm2(p.x*.3f,p.z*.07f,3));s.refl=.03f+.05f*RAINING;s.rough=.5f;if(RAINING>0)s.alb=s.alb*.76f;}break;
    case M_GRASS:{ // rough grass on a hillside
        float a=fbm2(p.x*.35f,p.z*.35f,4),b=n2(p.x*5.f,p.z*5.f),c=n2(p.x*23.f+p.y*9.f,p.z*23.f);float tuft=sm(.55f,.8f,n2(p.x*2.2f,p.z*2.2f))*sm(.3f,.7f,c);
        s.alb=mix(mix(GREEN,BG,.62f),mix(YELLOW,BROWN,.6f),sm(.4f,.7f,a))*(.16f+.2f*b)*(.7f+.6f*c)*(1+.7f*tuft);s.rough=.9f;s.refl=0;
        if(dist<80)s.n=norm(s.n+v3(n2(p.x*11.f,p.z*11.f)-.5f,0,n2(p.x*11.f+7,p.z*11.f+3)-.5f)*.5f);
    }break;
    default:break;
    }
}
static void rail_init(){kit_init();USER_SURF=rail_surf;}
static inline float yaw_to(V3 f){return atan2f(-f.x,f.z);}
static void place(size_t i0,size_t l0,V3 pos,float yaw){rotY(i0,v3(0,0,0),yaw);move(i0,pos);rotY_lights(l0,v3(0,0,0),yaw);for(size_t i=l0;i<lights.size();i++)lights[i].pos+=pos;}
static void glowball(V3 p,V3 col,float r,float em,float I,float rng=0){pen(M_GLOW,BG);penEmis=col*fminf(em,7.f);sph(p,r);if(I>0){int i=lamp(p,col*I,v3(0,-1,0),-2,-2,0,.05f);if(rng>0)lights[i].range=rng;}}
static void board(V3 c,V3 n,float hw,float hh,const char*txt,float lit,V3 bg=LBG*.5f,float thick=.07f){
    pen(M_BOARD,bg,.1f,.3f);penPar=str_id(txt);int i=wbox(c-n*thick,n,hw,hh,thick);prims[i].cutA=lit;
    if(lit>0)lamp(c+n*(.6f+hw*.4f),mix(FG,BYEL,.3f)*(lit*hw*hh*2.2f),n,-.1f,.5f,0,hw*.4f);
}

// ---------- track
static void rail_piece(V3 a,V3 b,int detail){
    pen(M_RAIL,FG,.75f,.03f);beam(a+v3(0,RT-.025f,0),b+v3(0,RT-.025f,0),.025f,.036f);
    pen(M_PLAIN,mix(BROWN,ORANGE,.3f)*.28f,.03f,.6f);
    if(detail){beam(a+v3(0,.2f,0),b+v3(0,.2f,0),.05f,.009f);beam(a+v3(0,.14f,0),b+v3(0,.14f,0),.012f,.07f);}
    else beam(a+v3(0,.19f,0),b+v3(0,.19f,0),.07f,.02f);
}
// lays one line; real sleepers and clips between z0 and z1 (the rest is painted on the ballast)
static void lay_track(Track&t,float z0,float z1){
    t.s0=fmaxf(z0,t.zs);t.s1=fminf(z1,t.ze);float z=t.zs;
    while(z<t.ze){bool near_=z>z0-30&&z<z1+30;float step=near_?1.f:(z<z1+500?4.f:20.f);
        float x=track_x(t,z),x2=track_x(t,z+step),x3=track_x(t,z+30);if(fabsf(x3-x)<1e-4f&&fabsf(x2-x)<1e-4f&&z+30<t.ze&&!(z<z1&&z+30>z0))step=30;
        float zn=fminf(z+step,t.ze);float xn=track_x(t,zn);
        V3 a={x,0,z},b={xn,0,zn};V3 d=norm(b-a);V3 sd={d.z,0,-d.x};
        for(int s=-1;s<=1;s+=2)rail_piece(a+sd*(s*GAUGE)-d*.01f,b+sd*(s*GAUGE)+d*.01f,near_);
        z=zn;}
    for(int k=ceilf(t.s0/.65f);k*.65f<t.s1;k++){float zz=k*.65f;float x=track_x(t,zz);V3 d=norm(v3(track_x(t,zz+.5f)-x,0,.5f));V3 sd={d.z,0,-d.x};V3 c={x,0,zz};
        penSeed=k*7;pen(M_PLAIN,mix(MUTED,FG,.2f)*.3f,.03f,.6f);beam(c-sd*1.3f+v3(0,.045f,0),c+sd*1.3f+v3(0,.045f,0),.06f,.125f);
        if(len(c-cam.pos)<60){pen(M_BALLAST,BG,.03f,.5f);boxF(c+d*.325f+v3(0,.04f,0),v3(1.36f,.045f,.21f),sd,UP,d);}
        if(len(c-cam.pos)<45){pen(M_PLAIN,PALE*.8f,.3f,.3f);for(int s=-1;s<=1;s+=2)for(int e=-1;e<=1;e+=2){V3 q=c+sd*(s*GAUGE+e*.1f)+v3(0,.12f,0);boxF(q,v3(.03f,.02f,.05f),sd,UP,d);cyl(q+v3(0,.02f,0),q+v3(0,.045f,0),.016f);}}}
}
// low lamp beside the line, in the colour of its branch: one per commit
static void commit_lamp(V3 p,V3 col,float I=14){
    float d=len(p-cam.pos);float r=fmaxf(.075f,d*.0011f);
    if(d<140){pen(M_PLAIN,DARK*1.3f,.1f);cyl(p,p+v3(0,.5f,0),.04f);cyl(p,p+v3(0,.04f,0),.11f);box(p+v3(0,.6f,0),v3(.1f,.1f,.1f));pen(M_PLAIN,DARK,.1f);box(p+v3(0,.71f,0),v3(.13f,.012f,.13f));
        pen(M_GLOW,BG);penEmis=col*5.5f;for(int k=0;k<4;k++){float a=k*HPI;cyl(p+v3(cosf(a)*.1f,.6f,sinf(a)*.1f),p+v3(cosf(a)*.112f,.6f,sinf(a)*.112f),.07f);}
        lamp(p+v3(0,.75f,0),col*I,v3(0,-1,0),-2,-2,0,.05f);}
    else{pen(M_GLOW,BG);penEmis=col*fminf(8.f,55*sq(.075f/r)*6.f);sph(p+v3(0,.6f,0),r);}
}
static void commit_lamps(const Track&t,float z0,float z1,float sp,float side=1.6f,float phase=0){
    for(float z=ceilf((fmaxf(z0,t.zs)+3)/sp)*sp+phase;z<fminf(z1,t.ze)-3;z+=sp)commit_lamp(v3(track_x(t,z)+side,0,z),t.col);
}
// point machine with its rods, where a line leaves another
static void point_machine(V3 q,float side){
    pen(M_PANEL,mix(MUTED,BG,.3f)*.6f,.2f,.3f);penPar=.3f;box(q+v3(side*1.75f,.2f,0),v3(.24f,.16f,.5f));
    pen(M_PLAIN,PALE*.8f,.3f,.2f);box(q+v3(side*1.75f,.37f,0),v3(.26f,.012f,.52f));bolts(q+v3(side*1.75f,.385f,0),UP,.18f,6,.014f);
    pen(M_PLAIN,STEEL*1.3f,.3f,.2f);for(float dz:{-.12f,.12f})cyl(q+v3(side*1.5f,.17f,dz),q+v3(-side*.8f,.17f,dz),.02f);
    pen(M_HAZ,PAINT);penPar=.05f;box(q+v3(side*1.75f,.2f,.505f),v3(.24f,.1f,.004f));
    glowball(q+v3(side*1.75f,.46f,-.3f),BBLU,.03f,40,2);
    // hand lever with its weight and a small lantern
    V3 b=q+v3(side*2.5f,0,.2f);pen(M_PLAIN,DARK*1.4f,.2f);box(b+v3(0,.06f,0),v3(.16f,.06f,.3f));cyl(b+v3(0,.1f,0),b+v3(0,1.05f,.28f),.022f);
    pen(M_PLAIN,FG*.5f,.2f);cyl(b+v3(0,.62f,.153f),b+v3(0,.75f,.19f),.07f);pen(M_PLAIN,INK*3,.2f);sph(b+v3(0,1.07f,.285f),.04f);
}
// switch stand: a lantern on a post that shows which way the points lie
static void switch_lantern(V3 p,V3 col,float I=10){
    pen(M_PLAIN,DARK*1.4f,.2f,.3f);box(p+v3(0,.05f,0),v3(.22f,.05f,.22f));bolts(p+v3(0,.1f,0),UP,.2f,4,.02f);rcone(p,p+v3(0,1.25f,0),.05f,.035f);
    pen(M_PLAIN,INK*3.f,.15f,.3f);box(p+v3(0,1.45f,0),v3(.13f,.2f,.13f));pen(M_PLAIN,DARK*1.2f,.2f);box(p+v3(0,1.67f,0),v3(.17f,.02f,.17f));cyl(p+v3(0,1.69f,0),p+v3(0,1.8f,0),.05f);sph(p+v3(0,1.8f,0),.055f);
    for(int k=0;k<4;k++){float a=k*HPI;V3 n=v3(cosf(a),0,sinf(a));pen(M_PLAIN,PALE*.8f,.3f,.2f);cyl(p+v3(0,1.45f,0)+n*.13f,p+v3(0,1.45f,0)+n*.15f,.1f);pen(M_GLOW,BG);penEmis=(k%2?FG*.6f:col)*6;cyl(p+v3(0,1.45f,0)+n*.15f,p+v3(0,1.45f,0)+n*.16f,.08f);}
    lamp(p+v3(0,1.9f,0),col*I,v3(0,-1,0),-2,-2,0,.05f);
    pen(M_PLAIN,FG*.55f,.1f,.4f);{size_t j=prims.size();box(p+v3(0,1.05f,.045f),v3(.16f,.16f,.006f));rotA(j,p+v3(0,1.05f,.045f),Z,PI*.25f);}
}
// ---------- signals
// a head with n lenses facing yaw; lens number `on` shows col
static void sig_head(V3 c,float yaw,int n,int on,V3 col,float I=14){
    size_t i0=prims.size(),l0=lights.size();float hh=.2f+.19f*n;
    pen(M_PLAIN,INK*2.5f,.05f,.5f);box(v3(0,0,0),v3(.27f,hh,.07f));
    pen(M_PLAIN,FG*.45f,.05f,.5f);for(int s=-1;s<=1;s+=2){box(v3(s*.262f,0,.071f),v3(.012f,hh,.002f));box(v3(0,s*(hh-.012f),.071f),v3(.27f,.012f,.002f));}
    for(int i=0;i<n;i++){float y=(n-1)*.19f-i*.38f;
        pen(M_PLAIN,INK*2.f,.1f,.4f);cyl(v3(0,y,.07f),v3(0,y,.12f),.14f);
        tube(v3(0,y,.1f),v3(0,y,.33f),.148f);
        if(i==on){pen(M_GLOW,BG);penEmis=col*8;}else pen(M_PLAIN,INK*1.2f,.35f,.0f);
        cyl(v3(0,y,.12f),v3(0,y,.135f),.105f);
        if(i==on&&I>0)lamp(v3(0,y,.55f),col*I,v3(0,0,1),-.3f,.5f,0,.05f);}
    place(i0,l0,c,yaw);
}
static void signal_post(V3 p,float h,float yaw,int n,int on,V3 col,const char*num="s 14",float I=14){
    V3 f={-sinf(yaw),0,cosf(yaw)},r={cosf(yaw),0,sinf(yaw)};
    pen(M_PLAIN,STEEL*1.2f,.15f,.3f);rcone(p,p+v3(0,h,0),.085f,.065f);cyl(p,p+v3(0,.05f,0),.2f);bolts(p+v3(0,.05f,0),UP,.16f,6);
    pen(M_PLAIN,DARK*1.4f,.2f);ladder(p-f*.1f,h-.1f,r,-f,h>5);
    pen(M_GRATE,STEEL*1.2f,.1f);boxF(p-f*.45f+v3(0,h-.9f,0),v3(.4f,.02f,.3f),r,UP,f);
    pen(M_PLAIN,STEEL*1.1f,.2f);for(int s=-1;s<=1;s+=2){cyl(p-f*.72f+r*(s*.4f)+v3(0,h-.9f,0),p-f*.72f+r*(s*.4f)+v3(0,h+.1f,0),.016f);}cyl(p-f*.72f-r*.4f+v3(0,h+.1f,0),p-f*.72f+r*.4f+v3(0,h+.1f,0),.016f);
    float hh=.2f+.19f*n;sig_head(p+f*.14f+v3(0,h+hh*.4f,0),yaw,n,on,col,I);
    pen(M_LABEL,PALE*1.5f);penPar=str_id(num);boxF(p+f*.1f+v3(0,h-hh*.6f-.25f,0),v3(.2f,.1f,.006f),r,UP,f);
    pen(M_PANEL,mix(MUTED,BG,.3f)*.6f,.15f,.35f);penPar=.5f;boxF(p+r*.65f+v3(0,.55f,0),v3(.3f,.55f,.2f),r,UP,f);                // relay cabinet
    pen(M_PLAIN,PALE*.8f,.3f);boxF(p+r*.65f+f*.205f+v3(.0f,.6f,0),v3(.012f,.06f,.01f),r,UP,f);
}
// ---------- overhead line
static inline float wire_r(V3 p,float r0){return fmaxf(r0,len(p-cam.pos)*.00042f);}
static void insulator(V3 a,V3 b,float r=.05f){V3 d=b-a;pen(M_PLAIN,mix(BROWN,RED,.3f)*.4f,.3f,.15f);cyl(a,b,r*.45f);for(int i=1;i<=4;i++){V3 q=a+d*(i/5.f);cyl(q-norm(d)*.008f,q+norm(d)*.008f,r);}}
// mast beside the line at p, arm reaching over the track by `reach` towards +x (negative: -x)
static void cat_mast(V3 p,float reach,float h=7.6f){
    float s=reach>0?1:-1;pen(M_PLAIN,STEEL*1.15f,.15f,.3f);column(p,h,.1f,0);
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);V3 a=p+v3(s*.12f,6.9f,0),e=p+v3(reach,6.55f,0);
    insulator(a,a+norm(e-a)*.5f);pen(M_PLAIN,STEEL*1.3f,.25f,.3f);cyl(a+norm(e-a)*.5f,e,.028f);
    V3 a2=p+v3(s*.12f,5.5f,0),e2=p+v3(reach*.8f,6.5f,0);insulator(a2,a2+norm(e2-a2)*.5f);pen(M_PLAIN,STEEL*1.3f,.25f,.3f);cyl(a2+norm(e2-a2)*.5f,e2,.024f);
    cyl(p+v3(reach*.55f,6.1f,0),p+v3(reach+s*.25f,5.62f,0),.014f);cyl(p+v3(reach,6.55f,0),p+v3(reach,6.72f,0),.014f); // steady arm, wire clamp
    pen(M_LABEL,PALE*1.3f);penPar=str_id("km 4");wbox(p+v3(0,1.8f,-.11f),NZ,.09f,.06f,.003f);
}
// portal over several lines: masts at xa and xb, drop tubes over each track x
static void cat_portal(float z,float xa,float xb,std::initializer_list<float> xs,float h=8.2f){
    pen(M_PLAIN,STEEL*1.15f,.15f,.3f);column(v3(xa,0,z),h,.11f,0);pen(M_PLAIN,STEEL*1.15f,.15f,.3f);column(v3(xb,0,z),h,.11f,0);
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);truss(v3(xa,h-.9f,z),v3(xb,h-.9f,z),.8f,.035f);
    for(float x:xs){pen(M_PLAIN,STEEL*1.2f,.2f,.3f);cyl(v3(x-.5f,h-.9f,z),v3(x-.5f,6.4f,z),.03f);insulator(v3(x-.5f,6.4f,z),v3(x-.5f,5.95f,z));pen(M_PLAIN,STEEL*1.3f,.25f,.3f);cyl(v3(x-.5f,5.75f,z),v3(x+.25f,5.62f,z),.014f);cyl(v3(x,h-.9f,z),v3(x,6.72f,z),.014f);}
}
// messenger and contact wire with droppers over a line
static void cat_wire(const Track&t,float z0,float z1,float span){
    pen(M_PLAIN,mix(BROWN,ORANGE,.4f)*.3f,.4f,.2f);
    for(float z=z0;z<z1-1;z+=span){float zb=fminf(z+span,z1);int n=8;V3 prev,pc;
        for(int k=0;k<=n;k++){float f=k/(float)n;float zz=mixf(z,zb,f);float x=track_x(t,zz);V3 q=v3(x,6.72f-.75f*4*f*(1-f),zz),c=v3(x,5.6f,zz);
            if(k){cyl(prev,q,wire_r(q,.011f));cyl(pc,c,wire_r(c,.012f));if(k<n&&len(c-cam.pos)<160)cyl(q,c,.006f);}prev=q;pc=c;}}
}

// ---------- rolling stock. Every vehicle is built around the origin, standing
// on the rail top at y = 0, its front towards +z; seat() puts it on a line.
struct Liv{V3 body,stripe,roof;};
static void seat(size_t i0,size_t l0,const Track&t,float zc,float L,int facing,float lift=0){
    float a=zc-(L*.5f-3),b=zc+(L*.5f-3);V3 pa=v3(track_x(t,a),0,a),pb=v3(track_x(t,b),0,b);V3 d=norm(pb-pa)*(float)facing;place(i0,l0,(pa+pb)*.5f+v3(0,RT+lift,0),yaw_to(d));
}
static void wheelset(float z,float r){
    for(int s=-1;s<=1;s+=2){
        pen(M_PLAIN,PALE*.75f,.4f,.2f);cyl(v3(s*.68f,r,z),v3(s*.82f,r,z),r);cyl(v3(s*.655f,r,z),v3(s*.68f,r,z),r+.03f);
        pen(M_PLAIN,DARK*1.5f,.1f,.4f);cyl(v3(s*.82f,r,z),v3(s*.83f,r,z),r*.8f);
        pen(M_PLAIN,STEEL*1.3f,.2f,.3f);cyl(v3(s*.82f,r,z),v3(s*.86f,r,z),r*.34f);bolts(v3(s*.86f,r,z),X,r*.55f,8,.016f);}
    pen(M_PLAIN,STEEL,.2f,.3f);cyl(v3(-.68f,r,z),v3(.68f,r,z),.085f);
}
static void bogie(float zc,float wb,bool motor,float r=.46f){
    for(float dz:{-wb*.5f,wb*.5f}){wheelset(zc+dz,r);
        for(int s=-1;s<=1;s+=2){
            pen(M_PANEL,STEEL2*1.1f,.2f,.3f);penPar=9;box(v3(s*1.0f,r,zc+dz),v3(.09f,.15f,.15f));                         // axle box
            pen(M_PLAIN,PALE*.9f,.35f,.2f);cyl(v3(s*1.09f,r,zc+dz),v3(s*1.115f,r,zc+dz),.11f);bolts(v3(s*1.115f,r,zc+dz),X,.075f,4,.012f);
            pen(M_TREAD,INK*4.f,.05f);for(float e:{-.3f,.3f})cyl(v3(s*1.0f,r+.1f,zc+dz+e),v3(s*1.0f,r+.34f,zc+dz+e),.07f);  // coil springs
            pen(M_PLAIN,DARK*1.5f,.1f,.4f);box(v3(s*.75f,r+.02f,zc+dz+(dz>0?1:-1)*(r+.09f)),v3(.07f,.13f,.045f));           // brake block
            if(motor){pen(M_PLAIN,PALE*.7f,.2f);cyl(v3(s*.9f,r+.3f,zc+dz+(dz>0?1:-1)*(r+.2f)),v3(s*.78f,.12f,zc+dz+(dz>0?1:-1)*(r+.12f)),.016f);}} // sand pipe
        if(motor){pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(-.5f,r+.05f,zc+dz*.45f),v3(.5f,r+.05f,zc+dz*.45f),.3f);}}
    for(int s=-1;s<=1;s+=2){
        pen(M_PLAIN,STEEL*1.15f,.15f,.35f);box(v3(s*1.0f,r+.4f,zc),v3(.06f,.07f,wb*.5f+.45f));box(v3(s*1.0f,r+.2f,zc),v3(.055f,.14f,wb*.5f-.42f));
        pen(M_PLAIN,INK*3.5f,.05f,.5f);cyl(v3(s*.92f,r+.47f,zc),v3(s*.92f,r+.68f,zc),.2f);pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(s*.92f,r+.68f,zc),v3(s*.92f,r+.71f,zc),.23f); // air spring
        pen(M_PLAIN,PALE*.9f,.35f,.2f);cyl(v3(s*1.08f,r+.25f,zc+.5f),v3(s*1.08f,r+.75f,zc+.95f),.03f);cyl(v3(s*1.08f,r+.4f,zc+.62f),v3(s*1.08f,r+.75f,zc+.95f),.045f); // damper
        pen(M_LABEL,PALE*1.2f);penPar=str_id("b2");box(v3(s*1.062f,r+.4f,zc-.4f),v3(.003f,.04f,.1f));}
    pen(M_PLAIN,STEEL,.15f,.35f);box(v3(0,r+.35f,zc),v3(.95f,.09f,.22f));
}
static void buffers(float z,float s,bool hoses=true){
    pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,1.05f,z-s*.07f),v3(1.36f,.2f,.07f));
    for(int k=-1;k<=1;k+=2){pen(M_PLAIN,STEEL*1.3f,.2f,.3f);cyl(v3(k*.88f,1.05f,z),v3(k*.88f,1.05f,z+s*.36f),.07f);cyl(v3(k*.88f,1.05f,z),v3(k*.88f,1.05f,z+s*.16f),.105f);bolts(v3(k*.88f,1.05f,z+s*.01f),Z,.15f,4,.016f);
        pen(M_PLAIN,PALE*.8f,.35f,.2f);cyl(v3(k*.88f,1.05f,z+s*.36f),v3(k*.88f,1.05f,z+s*.40f),.225f);}
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);box(v3(0,1.05f,z+s*.08f),v3(.07f,.1f,.09f));rcone(v3(0,1.0f,z+s*.16f),v3(0,1.13f,z+s*.24f),.04f,.03f);
    pen(M_PLAIN,PALE*.7f,.3f,.2f);ring(v3(0,.9f,z+s*.2f),X,.12f,.02f,10);cyl(v3(0,.76f,z+s*.2f),v3(0,.6f,z+s*.2f),.03f);
    if(hoses)for(int k=-1;k<=1;k+=2){pen(M_PLAIN,INK*3.5f,.05f,.5f);V3 a=v3(k*.42f,.95f,z+s*.02f),b=v3(k*.44f,.66f,z+s*.1f),c=v3(k*.5f,.56f,z+s*.24f),d=v3(k*.56f,.66f,z+s*.32f);
        rcone(a,b,.028f,.028f);rcone(b,c,.028f,.028f);rcone(c,d,.028f,.028f);pen(M_PLAIN,k>0?RED*.6f:PALE,.3f,.2f);sph(d,.04f);cyl(a+v3(0,.0f,0),a+v3(k*.07f,.06f,0),.012f);}
}
// curved roof made of flat strips; yb = eaves height, rise = crown above the eaves
static void arc_roof(float z0,float z1,float yb,float hw,float rise,V3 col,int n=7){
    float R=(hw*hw+rise*rise)/(2*rise),cy=yb+rise-R,a0=asinf(hw/R);float seg=2*R*sinf(a0/n);
    for(int i=0;i<n;i++){float a=-a0+(i+.5f)*2*a0/n;penSeed+=3;pen(M_PANEL,col,.15f,.3f);penPar=2.2f;
        boxF(v3((R-.03f)*sinf(a),cy+(R-.03f)*cosf(a),(z0+z1)*.5f),v3(seg*.5f+.004f,.03f,(z1-z0)*.5f),v3(cosf(a),-sinf(a),0),v3(sinf(a),cosf(a),0),Z);}
    pen(M_PLAIN,col*.9f,.1f,.4f);for(int k=0;k<5;k++){float y0=yb+rise*k/5.f,y1=yb+rise*(k+1)/5.f;float w=sqrtf(fmaxf(R*R-sq(y1-cy),0));box(v3(0,(y0+y1)*.5f,(z0+z1)*.5f),v3(w,(y1-y0)*.5f,(z1-z0)*.5f-.012f));}
}
static void pantograph(float z0,bool up,float sgn){
    pen(M_PLAIN,STEEL*1.2f,.2f,.3f);box(v3(0,4.10f,z0),v3(.5f,.025f,.75f));
    for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)insulator(v3(a*.45f,3.88f,z0+b*.65f),v3(a*.45f,4.08f,z0+b*.65f),.06f);
    float yh=up?5.56f-RT:4.42f;V3 piv=v3(0,4.16f,z0-sgn*.6f),knee=v3(0,4.16f+(yh-4.16f)*.47f+(up?0:.02f),z0+sgn*(up?.85f:1.0f)),head=v3(0,yh,z0-sgn*.05f);
    pen(M_PLAIN,mix(RED,BROWN,.4f)*.55f,.25f,.25f);cyl(v3(-.3f,4.16f,piv.z),v3(.3f,4.16f,piv.z),.035f);rcone(piv,knee,.045f,.035f);
    for(int a=-1;a<=1;a+=2)rcone(knee,head+v3(a*.42f,-.04f,0),.028f,.02f);
    pen(M_PLAIN,PALE*.8f,.3f,.2f);cyl(piv+v3(.12f,0,sgn*.25f),mix(knee,head,.25f)+v3(.1f,0,0),.012f);sph(knee,.05f);
    cyl(v3(-.42f,yh-.04f,head.z),v3(.42f,yh-.04f,head.z),.02f);
    for(float dz:{-.17f,.17f}){pen(M_PLAIN,INK*3.5f,.2f,.3f);box(v3(0,yh-.012f,head.z+dz),v3(.62f,.012f,.03f));pen(M_PLAIN,PALE*.8f,.3f,.2f);
        for(int a=-1;a<=1;a+=2){rcone(v3(a*.62f,yh-.012f,head.z+dz),v3(a*.86f,yh-.16f,head.z+dz),.016f,.012f);cyl(v3(a*.3f,yh-.04f,head.z),v3(a*.3f,yh-.02f,head.z+dz),.01f);}}
}
// electric locomotive, 18 m. head: 0 lamps off, 1 on, 2 on with beams that cut the mist. tail: red lamps at the back
static const float LOCO_L=18;
static void eloco(const Liv&lv,int seed,int head,bool panto_up=true,const char*num="e 402",float beamI=5200){
    const float H=LOCO_L*.5f;penSeed=seed*977;
    pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,1.03f,0),v3(1.37f,.12f,H-.1f));
    bogie(-5.3f,2.9f,true,.5f);bogie(5.3f,2.9f,true,.5f);
    // under the floor: transformer, tanks, boxes
    pen(M_PANEL,STEEL2*.9f,.15f,.35f);penPar=.9f;box(v3(0,.56f,0),v3(1.15f,.36f,1.5f));
    for(int k=-1;k<=1;k+=2){vent(v3(k*1.15f,.6f,0),v3(k,0,0),1.2f,.26f);
        pen(M_TANK,PALE*.7f,.3f,.2f);penPar=.4f;cyl(v3(k*.95f,.62f,-2.9f),v3(k*.95f,.62f,-1.75f),.21f);
        pen(M_PANEL,STEEL*1.3f,.15f,.35f);penPar=.5f;box(v3(k*.95f,.6f,2.35f),v3(.3f,.28f,.55f));plate(v3(k*1.25f,.66f,2.35f),v3(k,0,0),"bat",.12f,.05f);
        pen(M_PLAIN,INK*3.f,.1f);cyl(v3(k*1.2f,.88f,-3.6f),v3(k*1.2f,.88f,3.6f),.02f);}
    // body
    penSeed=seed*977+5;pen(M_PANEL,lv.body,.25f,.02f);penPar=1.5f;box(v3(0,2.375f,0),v3(1.45f,1.225f,H-.45f));
    arc_roof(-H+.5f,H-.5f,3.6f,1.45f,.26f,lv.roof);
    for(int k=-1;k<=1;k+=2){V3 n=v3(k,0,0);
        for(float z=-4.2f;z<=4.3f;z+=2.1f)vent(v3(k*1.45f,3.02f,z),n,.78f,.3f);
        pen(M_PLAIN,lv.stripe,.25f,.15f);box(v3(k*1.453f,1.36f,0),v3(.004f,.09f,H-.02f));box(v3(k*1.453f,2.58f,0),v3(.004f,.025f,H-1.9f));
        pen(M_LABEL,PALE*1.5f);penPar=str_id(num);box(v3(k*1.455f,2.05f,-1.2f*k),v3(.004f,.17f,.62f));
        plate(v3(k*1.45f,1.72f,3.0f*k),n,"25 kv",.2f,.06f);hazard(v3(k*1.45f,1.72f,2.3f*k),n,.12f,.06f,.04f);
        pen(M_PLAIN,PALE*.9f,.4f,.15f);cyl(v3(k*1.47f,1.58f,-5.2f),v3(k*1.47f,1.58f,5.2f),.012f);}
    for(int s=-1;s<=1;s+=2){float zf=s*H;
        penSeed=seed*977+11+s;pen(M_PANEL,lv.body,.25f,.02f);penPar=3;box(v3(0,1.75f,zf-s*.26f),v3(1.44f,.6f,.26f));
        {size_t j0=prims.size();pen(M_PANEL,lv.body*.92f,.25f,.02f);penPar=3;box(v3(0,2.975f,zf-s*.25f),v3(1.41f,.625f,.25f));
            for(int k=-1;k<=1;k+=2){penSeed=seed+k+s*2;pen(M_WIN,BG,.35f,0);penPar=(k*s>0)?-1.5f:-1;box(v3(k*.67f,3.03f,zf+s*.004f),v3(.6f,.4f,.006f));
                pen(M_PLAIN,INK*3.f,.1f);rcone(v3(k*.67f-.32f,2.66f,zf+s*.016f),v3(k*.67f+.2f,3.3f,zf+s*.016f),.012f,.008f);}
            pen(M_PLAIN,INK*3.f,.1f,.4f);box(v3(0,2.58f,zf+s*.004f),v3(1.3f,.02f,.008f));
            rotA(j0,v3(0,2.35f,zf),X,-s*.33f);}
        // lamps: two low, one high; red markers
        V3 fw={0,0,(float)s};bool white=s>0&&head>0;bool red=s<0;
        for(int k=-1;k<=1;k+=2){pen(M_PLAIN,PALE*.9f,.4f,.15f);cyl(v3(k*.92f,1.66f,zf-s*.02f),v3(k*.92f,1.66f,zf+s*.035f),.16f);
            pen(M_GLOW,BG);penEmis=HEADC*(white?(head>1?130.f:70.f):.6f);cyl(v3(k*.92f,1.66f,zf+s*.035f),v3(k*.92f,1.66f,zf+s*.045f),.125f);
            pen(M_PLAIN,INK*3.f,.2f);cyl(v3(k*1.22f,1.66f,zf-s*.02f),v3(k*1.22f,1.66f,zf+s*.03f),.085f);
            pen(M_GLOW,BG);penEmis=BRED*(red?30.f:.25f);cyl(v3(k*1.22f,1.66f,zf+s*.03f),v3(k*1.22f,1.66f,zf+s*.04f),.06f);
            if(red)lamp(v3(k*1.22f,1.66f,zf+s*.4f),BRED*7,fw,-.2f,.5f,0,.05f);
            if(white){if(head>1)lamp(v3(k*.92f,1.66f,zf+.25f),HEADC*beamI,norm(v3(k*.03f,-.045f,1)),cosf(.15f),cosf(.05f),1,.12f);
                else lamp(v3(k*.92f,1.66f,zf+.3f),HEADC*260,norm(v3(0,-.1f,1)),cosf(.6f),cosf(.2f),0,.15f);}}
        pen(M_PLAIN,PALE*.9f,.4f,.15f);cyl(v3(0,2.18f,zf-s*.02f),v3(0,2.18f,zf+s*.03f),.12f);pen(M_GLOW,BG);penEmis=HEADC*(white?(head>1?80.f:50.f):.5f);cyl(v3(0,2.18f,zf+s*.03f),v3(0,2.18f,zf+s*.04f),.09f);
        if(white)lamp(v3(0,2.0f,zf+1.2f),HEADC*22.f,v3(0,-.4f,1),-.3f,.5f,0,.4f);                              // glow on the buffer beam and track
        pen(M_PLAIN,lv.stripe,.25f,.15f);box(v3(0,1.36f,zf+s*.004f),v3(1.44f,.09f,.006f));
        pen(M_LABEL,PALE*1.5f);penPar=str_id(num);box(v3(0,1.98f,zf+s*.004f),v3(.34f,.085f,.005f));
        buffers(zf,s);
        {size_t j=prims.size();pen(M_PLAIN,DARK*1.6f,.15f,.3f);box(v3(0,.46f,zf+s*.1f),v3(1.3f,.22f,.025f));pen(M_HAZ,PAINT);penPar=.1f;box(v3(0,.46f,zf+s*.128f),v3(1.3f,.08f,.004f));rotA(j,v3(0,.68f,zf+s*.1f),X,s*.3f);}
        for(int k=-1;k<=1;k+=2){V3 n=v3(k,0,0);float zd=zf-s*1.75f;
            pen(M_PANEL,lv.body*.82f,.25f,.02f);penPar=4;box(v3(k*1.455f,2.2f,zd),v3(.006f,1.0f,.36f));
            penSeed=seed+7*k+s;pen(M_WIN,BG,.35f,0);penPar=-1;box(v3(k*1.463f,2.9f,zd),v3(.004f,.3f,.24f));penPar=s>0?-1.5f:-1;box(v3(k*1.455f,2.98f,zf-s*.93f),v3(.005f,.33f,.3f));
            pen(M_PLAIN,PALE*.9f,.4f,.15f);for(float e:{-.46f,.46f}){cyl(v3(k*1.5f,1.35f,zd+e),v3(k*1.5f,2.95f,zd+e),.017f);for(float y:{1.35f,2.95f})cyl(v3(k*1.45f,y,zd+e),v3(k*1.5f,y,zd+e),.012f);}
            cyl(v3(k*1.47f,2.2f,zd+.25f),v3(k*1.49f,2.2f,zd+.25f),.03f);
            pen(M_GRATE,STEEL*1.3f,.15f);box(v3(k*1.36f,.78f,zd),v3(.14f,.02f,.32f));box(v3(k*1.4f,.45f,zd),v3(.12f,.02f,.3f));pen(M_PLAIN,STEEL,.2f);for(float e:{-.3f,.3f})box(v3(k*1.44f,.62f,zd+e),v3(.02f,.2f,.015f));
            pen(M_PLAIN,INK*3,.3f,.1f);boxF(v3(k*1.52f,3.25f,zf-s*.62f),v3(.012f,.09f,.06f),X,UP,Z);cyl(v3(k*1.45f,3.25f,zf-s*.62f),v3(k*1.52f,3.25f,zf-s*.62f),.01f);}  // mirror
        // roof ends: horns, lamp for the cab
        pen(M_PLAIN,PALE*.8f,.35f,.2f);for(float kx:{-.5f,-.36f})rcone(v3(kx,3.93f,zf-s*1.6f),v3(kx,3.95f,zf-s*1.25f),.025f,.06f);
        lamp(v3(0,3.0f,zf-s*.9f),mix(BBLU,FG,.4f)*1.2f,v3(0,-1,0),-2,-2,0,.3f);
    }
    // roof gear
    pantograph(-5.0f,false,-1);pantograph(5.0f,panto_up,1);
    pen(M_PLAIN,mix(BROWN,ORANGE,.5f)*.5f,.4f,.2f);cyl(v3(.45f,4.2f,-4.2f),v3(.45f,4.2f,4.2f),.022f);for(float z=-3.6f;z<=3.7f;z+=1.8f)insulator(v3(.45f,3.9f,z),v3(.45f,4.18f,z),.05f);
    pen(M_LOUVRE,STEEL*1.2f,.1f);penPar=.07f;for(float z:{-2.3f,0.f,2.3f})box(v3(-.35f,3.98f,z),v3(.6f,.11f,.8f));
    pen(M_PANEL,STEEL2,.15f,.35f);penPar=.6f;box(v3(.55f,3.97f,1.2f),v3(.22f,.1f,.45f));insulator(v3(.55f,4.07f,1.2f),v3(.55f,4.35f,1.2f),.07f);
    pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(-.9f,3.8f,H-2.3f),v3(-.9f,4.5f,H-2.3f),.008f);
}
// passenger coach, 24 m. light: how bright the inside is. dest: the word on its small side display
static const float COACH_L=24;
static void coach(const Liv&lv,int seed,float light,const char*dest,V3 destcol,bool tail=false){
    const float H=COACH_L*.5f;Rng R{(uint32_t)seed*7919u+3};penSeed=seed*613;
    pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,.99f,0),v3(1.34f,.09f,H-.3f));
    bogie(-(H-3.5f),2.5f,false);bogie(H-3.5f,2.5f,false);
    for(int i=0;i<7;i++){float z=-5.4f+i*1.8f;float w=.25f+.3f*R.f(),hh=.18f+.14f*R.f();int k=i%2?1:-1;
        if(R.f()<.3f){pen(M_TANK,PALE*.7f,.3f,.2f);penPar=.4f;cyl(v3(k*.85f,.62f,z-.6f),v3(k*.85f,.62f,z+.6f),.2f);}
        else{pen(M_PANEL,STEEL2*(.8f+.4f*R.f()),.15f,.35f);penPar=.5f;box(v3(k*(1.2f-w),.9f-hh,z),v3(w,hh,.7f));if(R.f()<.5f)vent(v3(k*1.2f,.9f-hh,z),v3(k,0,0),.4f,hh*.6f);}}
    pen(M_PLAIN,INK*3.f,.1f);for(int k=-1;k<=1;k+=2)cyl(v3(k*1.15f,.86f,-6.5f),v3(k*1.15f,.86f,6.5f),.022f);
    // body: lower panel, dark core, upper panel; pillars and recessed panes between
    penSeed=seed*613+1;pen(M_PANEL,lv.body,.25f,.02f);penPar=2.0f;box(v3(0,1.565f,0),v3(1.42f,.485f,H-.35f));
    penSeed=seed*613+2;pen(M_PANEL,lv.body,.25f,.02f);penPar=2.0f;box(v3(0,3.25f,0),v3(1.42f,.25f,H-.35f));
    pen(M_PLAIN,INK*2.f,.05f,.5f);box(v3(0,2.525f,0),v3(1.36f,.475f,H-.4f));
    arc_roof(-H+.35f,H-.35f,3.5f,1.42f,.42f,lv.roof);
    float za=H-2.95f;int n=int(2*za/1.95f);float pw=2*za/n;
    for(int k=-1;k<=1;k+=2){V3 nn=v3(k,0,0);
        for(int i=0;i<n;i++){float zc=-za+(i+.5f)*pw;penSeed=seed*31+i*2+(k>0);pen(M_WIN,BG,.3f,0);penPar=light*(.75f+.5f*R.f())*(R.f()<.08f?.25f:1.f);box(v3(k*1.375f,2.525f,zc),v3(.008f,.43f,pw*.5f-.12f));}
        pen(M_PLAIN,lv.body*.95f,.25f,.02f);for(int i=0;i<=n;i++){float zp=-za+i*pw;box(v3(k*1.395f,2.525f,zp),v3(.025f,.475f,.135f));}
        for(int s=-1;s<=1;s+=2){box(v3(k*1.395f,2.525f,s*(H-1.65f)),v3(.025f,.475f,1.3f));
            float zd=s*(H-1.55f);penSeed=seed*5+k+s;pen(M_PANEL,lv.stripe,.25f,.02f);penPar=4;box(v3(k*1.426f,2.02f,zd),v3(.006f,.93f,.43f));
            pen(M_PLAIN,INK*3.f,.05f);box(v3(k*1.428f,2.02f,zd),v3(.006f,.93f,.008f));
            penSeed=seed+k*3+s;pen(M_WIN,BG,.3f,0);penPar=light*.8f;for(float e:{-.215f,.215f})box(v3(k*1.435f,2.55f,zd+e),v3(.004f,.37f,.15f));
            pen(M_PLAIN,PALE*.9f,.4f,.15f);for(float e:{-.52f,.52f})cyl(v3(k*1.46f,1.5f,zd+e),v3(k*1.46f,2.6f,zd+e),.015f);
            pen(M_GRATE,STEEL*1.3f,.15f);box(v3(k*1.3f,.78f,zd),v3(.17f,.02f,.45f));
            pen(M_GLOW,BG);penEmis=ORANGE*(light>0?9.f:.2f);box(v3(k*1.425f,3.1f,zd),v3(.006f,.03f,.08f));
            if(s>0&&dest){pen(M_SIGN,DBG*.25f,.1f,.3f);penPar=str_id(dest);penEmis=destcol*(light>0?5.f:.0f);box(v3(k*1.424f,2.72f,zd-1.25f),v3(.012f,.12f,.5f));}
            if(light>0)lamp(v3(k*1.9f,2.4f,zd),WARM*(9*light),v3(k,-.6f,0),-.2f,.6f,0,.3f);}
        pen(M_PLAIN,lv.stripe,.25f,.15f);box(v3(k*1.423f,1.95f,0),v3(.004f,.05f,H-2.1f));box(v3(k*1.423f,3.06f,0),v3(.004f,.02f,H-.4f));
        pen(M_LABEL,PALE*1.4f);{char b[8];snprintf(b,8,"c %d",40+seed%50);penPar=str_id(b);}box(v3(k*1.424f,1.4f,k*(za-.8f)),v3(.004f,.07f,.22f));
        if(light>0)for(float f=-.75f;f<.8f;f+=.5f)lamp(v3(k*2.2f,2.5f,za*f),WARM*(26*light),v3(k,-.45f,0),-.2f,.6f,0,.8f);
        (void)nn;}
    for(int s=-1;s<=1;s+=2){float zf=s*(H-.35f);
        pen(M_RIBBED,INK*4.f,.03f,.6f);penPar=.09f;box(v3(0,2.15f,zf+s*.12f),v3(.72f,1.05f,.2f));
        pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,2.15f,zf+s*.33f),v3(.78f,1.1f,.02f));
        buffers(zf+s*.0f,s,false);
        if(tail&&s<0)for(int k=-1;k<=1;k+=2){pen(M_GLOW,BG);penEmis=BRED*30;cyl(v3(k*1.1f,1.5f,zf),v3(k*1.1f,1.5f,zf-.03f),.07f);lamp(v3(k*1.1f,1.5f,zf-.4f),BRED*8,v3(0,0,-1),-.2f,.5f,0,.05f);}}
    pen(M_LOUVRE,STEEL*1.2f,.1f);penPar=.07f;for(float z:{-5.5f,5.5f})box(v3(0,3.98f,z),v3(.75f,.09f,1.3f));
    pen(M_PLAIN,lv.roof*1.2f,.2f);for(float z=-9;z<=9.1f;z+=3)if(fabsf(fabsf(z)-5.5f)>1.6f)cyl(v3(0,3.9f,z),v3(0,3.99f,z),.14f);
}
// goods wagons, 13 m
static const float WAGON_L=13;
static void wagon_frame(float H){
    pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,.96f,0),v3(1.3f,.11f,H-.25f));for(int k=-1;k<=1;k+=2){pen(M_PLAIN,STEEL,.15f);box(v3(k*.6f,.75f,0),v3(.05f,.12f,H-2.6f));}
    bogie(-(H-2.3f),1.8f,false,.43f);bogie(H-2.3f,1.8f,false,.43f);buffers(H-.25f,1,false);buffers(-(H-.25f),-1,false);
    pen(M_PLAIN,PALE*.7f,.3f);cyl(v3(1.32f,1.2f,H-.6f),v3(1.5f,1.2f,H-.6f),.012f);ring(v3(1.5f,1.2f,H-.6f),X,.16f,.014f,10);   // hand brake
}
static void boxcar(V3 col,int seed,const char*code="kx 204"){
    const float H=WAGON_L*.5f;wagon_frame(H);penSeed=seed*613;
    pen(M_WAGON,col,.06f,.4f);penPar=.9f;box(v3(0,2.45f,0),v3(1.4f,1.38f,H-.3f));arc_roof(-H+.25f,H-.25f,3.83f,1.42f,.28f,col*.7f,5);
    for(int k=-1;k<=1;k+=2){penSeed=seed*613+k;pen(M_WAGON,col*1.15f,.06f,.4f);penPar=.45f;box(v3(k*1.43f,2.4f,.3f),v3(.03f,1.25f,1.25f));
        pen(M_PLAIN,STEEL*1.3f,.2f);box(v3(k*1.45f,3.7f,0),v3(.03f,.04f,2.8f));box(v3(k*1.45f,1.12f,0),v3(.03f,.04f,2.8f));
        pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(k*1.47f,2.2f,-.7f),v3(k*1.47f,2.6f,-.7f),.015f);
        plate(v3(k*1.4f,1.5f,-3.6f*k),v3(k,0,0),code,.42f,.09f);pen(M_PLAIN,FG*.4f,.05f);box(v3(k*1.403f,1.9f,3.9f*k),v3(.003f,.2f,.3f));}
    pen(M_PLAIN,DARK*1.4f,.2f);ladder(v3(.9f,1.05f,H-.3f),2.9f,X,Z);
}
static void tanker(V3 col,int seed,const char*code="tk 77"){
    const float H=WAGON_L*.5f;wagon_frame(H);penSeed=seed*613;
    pen(M_TANK,col,.25f,.15f);penPar=2.3f;cyl(v3(0,2.5f,-(H-1.3f)),v3(0,2.5f,H-1.3f),1.38f);pen(M_TANK,col*.9f,.25f,.15f);penPar=50;for(int s=-1;s<=1;s+=2)ell(v3(0,2.5f,s*(H-1.3f)),v3(1.375f,1.375f,.5f));
    pen(M_PLAIN,STEEL*1.2f,.2f);for(float z:{-3.2f,3.2f}){box(v3(0,1.25f,z),v3(1.1f,.2f,.25f));}
    pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(0,3.85f,0),v3(0,4.15f,0),.42f);cyl(v3(0,4.15f,0),v3(0,4.2f,0),.47f);bolts(v3(0,4.2f,0),UP,.4f,10,.02f);
    pen(M_GRATE,STEEL*1.2f,.1f);box(v3(0,3.9f,0),v3(.5f,.02f,2.2f));pen(M_PLAIN,STEEL*1.1f,.2f);railing(v3(.5f,3.9f,-2.2f),v3(.5f,3.9f,2.2f),.8f,false);railing(v3(-.5f,3.9f,-2.2f),v3(-.5f,3.9f,2.2f),.8f,false);
    pen(M_PLAIN,DARK*1.4f,.2f);ladder(v3(1.39f,1.05f,1.8f),2.9f,Z,X);
    for(int k=-1;k<=1;k+=2){plate(v3(k*1.38f,2.5f,-2.2f*k),v3(k,0,0),code,.4f,.09f);hazard(v3(k*1.38f,2.5f,-3.4f*k),v3(k,0,0),.2f,.2f,.07f);}
    pen(M_PLAIN,STEEL2,.2f);cyl(v3(0,1.15f,0),v3(0,.7f,0),.12f);valve(v3(0,.7f,0),X,.1f);
}
static void flatcar(int seed,Rng&R){
    const float H=WAGON_L*.5f;wagon_frame(H);
    V3 cs[]={mix(RED,BG,.45f)*.45f,mix(BLUE,BG,.5f)*.45f,mix(GREEN,BG,.4f)*.45f,mix(YELLOW,BG,.4f)*.5f,mix(MAGENTA,BG,.5f)*.45f,mix(CYAN,BG,.4f)*.45f};
    for(int i=0;i<2;i++){float z=-H*.5f+i*H+(i?-.1f:.1f);penSeed=(seed*2+i)*31;V3 c=cs[int(R.f()*6)];pen(M_WAGON,c,.08f,.4f);penPar=.28f;box(v3(0,2.37f,z),v3(1.22f,1.3f,3.02f));
        pen(M_PLAIN,c*.7f,.15f);for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)box(v3(a*1.2f,2.37f,z+b*3.0f),v3(.05f,1.32f,.05f));
        pen(M_PLAIN,PALE*.8f,.3f);for(float x:{-.3f,.3f})cyl(v3(x,1.6f,z+3.03f),v3(x,3.2f,z+3.03f),.02f);
        plate(v3(1.22f,3.2f,z+1.8f),X,i?"box 7":"box 3",.3f,.08f);plate(v3(-1.22f,3.2f,z-1.8f),NX,i?"box 7":"box 3",.3f,.08f);}
}
// small diesel shunter, 9 m
static const float SHUNT_L=9;
static void shunter(const Liv&lv,int seed,bool lit=true){
    const float H=SHUNT_L*.5f;penSeed=seed*311;
    pen(M_PLAIN,DARK*1.3f,.1f,.4f);box(v3(0,1.0f,0),v3(1.38f,.14f,H-.2f));
    for(float z:{-2.3f,0.f,2.3f})wheelset(z,.55f);
    for(int k=-1;k<=1;k+=2){pen(M_PLAIN,STEEL*1.2f,.2f);box(v3(k*.99f,.72f,0),v3(.04f,.2f,3.3f));pen(M_PLAIN,RED*.5f,.3f,.2f);box(v3(k*.9f,.42f,0),v3(.025f,.05f,2.45f));for(float z:{-2.3f,0.f,2.3f})cyl(v3(k*.86f,.42f,z),v3(k*.95f,.42f,z),.07f);
        pen(M_GRATE,STEEL*1.2f,.1f);box(v3(k*1.2f,1.15f,1.0f),v3(.2f,.015f,3.0f));pen(M_PLAIN,PALE,.3f,.2f);railing(v3(k*1.38f,1.15f,-1.9f),v3(k*1.38f,1.15f,4.0f),.95f,false);
        pen(M_GRATE,STEEL*1.3f,.15f);for(float y:{.35f,.7f})box(v3(k*1.3f,y,-3.1f),v3(.16f,.02f,.3f));}
    pen(M_PANEL,lv.body,.25f,.02f);penPar=1.1f;box(v3(0,2.0f,1.3f),v3(.95f,.86f,2.7f));
    for(int k=-1;k<=1;k+=2){for(float z:{-.2f,1.3f,2.8f})vent(v3(k*.95f,2.1f,z),v3(k,0,0),.6f,.45f);pen(M_PLAIN,lv.stripe,.25f,.15f);box(v3(k*.953f,1.35f,1.3f),v3(.004f,.06f,2.7f));}
    vent(v3(0,2.0f,4.0f),Z,.7f,.6f);pen(M_PLAIN,STEEL2,.2f,.3f);cyl(v3(.3f,2.86f,2.6f),v3(.3f,3.5f,2.6f),.13f);cyl(v3(.3f,3.5f,2.6f),v3(.3f,3.56f,2.6f),.16f);
    pen(M_PANEL,lv.body,.25f,.02f);penPar=1.4f;box(v3(0,1.9f,-2.75f),v3(1.35f,.76f,1.2f));box(v3(0,3.45f,-2.75f),v3(1.35f,.14f,1.2f));
    pen(M_PLAIN,INK*2,.05f);box(v3(0,3.0f,-2.75f),v3(1.28f,.33f,1.13f));
    for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2){pen(M_PLAIN,lv.body*.95f,.25f,.02f);box(v3(a*1.31f,3.0f,-2.75f+b*1.16f),v3(.04f,.33f,.04f));}
    penSeed=seed;for(int k=-1;k<=1;k+=2){pen(M_WIN,BG,.3f,0);penPar=lit?-2.5f:0;box(v3(k*1.33f,3.0f,-2.75f),v3(.006f,.3f,1.1f));box(v3(0,3.0f,-2.75f+k*1.18f),v3(1.26f,.3f,.006f));}
    arc_roof(-4.1f,-1.4f,3.59f,1.42f,.16f,lv.roof,5);
    pen(M_LABEL,PALE*1.5f);penPar=str_id("d 9");for(int k=-1;k<=1;k+=2)box(v3(k*1.355f,2.0f,-2.75f),v3(.004f,.14f,.36f));
    for(int s=-1;s<=1;s+=2){float zf=s*(H-.2f);pen(M_HAZ,PAINT);penPar=.12f;box(v3(0,1.05f,zf+s*.005f),v3(1.38f,.2f,.006f));buffers(zf,s,true);
        for(int k=-1;k<=1;k+=2){pen(M_PLAIN,PALE*.9f,.4f);V3 q=s>0?v3(k*.6f,2.6f,4.02f):v3(k*.9f,2.3f,-3.97f);cyl(q-v3(0,0,s*.03f),q+v3(0,0,s*.03f),.1f);pen(M_GLOW,BG);penEmis=HEADC*(lit?70.f:.5f);cyl(q+v3(0,0,s*.03f),q+v3(0,0,s*.04f),.075f);
            if(lit)lamp(q+v3(0,0,s*.4f),HEADC*70,v3(0,-.2f,s),cosf(.7f),cosf(.2f),0,.1f);}}
    if(lit){beacon(v3(-.6f,3.74f,-2.75f),ORANGE,3.f,.08f);lamp(v3(0,2.8f,-2.75f),WARM*2.5f,v3(0,-1,0),-2,-2,0,.3f);}
}

// ---------- stations and buildings
static const float PLAT_H=.95f;
// platform slab between x0 and x1; edges: 1 = track on the low-x side, 2 = on the high-x side
static void platform(float x0,float x1,float z0,float z1,int edges){
    float xc=(x0+x1)*.5f,zc=(z0+z1)*.5f,hw=(x1-x0)*.5f,hz=(z1-z0)*.5f;
    penSeed=int(x0*7+z0);pen(M_PAVE,mix(MUTED,FG,.25f)*.5f,.05f,.4f);penPar=.6f;box(v3(xc,PLAT_H*.5f-.03f,zc),v3(hw-.1f,PLAT_H*.5f-.03f,hz));
    for(int s=-1;s<=1;s+=2){float xe=s<0?x0:x1;bool tr=(edges&(s<0?1:2));
        pen(M_STONE,mix(MUTED,FG,.35f)*.55f,.05f);penPar=1.2f;box(v3(xe-s*.2f,PLAT_H*.5f,zc),v3(.2f,PLAT_H*.5f,hz));
        if(tr){pen(M_PLAIN,FG*.6f,.1f,.4f);box(v3(xe-s*.08f,PLAT_H+.002f,zc),v3(.05f,.003f,hz));
            pen(M_PLAIN,mix(YELLOW,MUTED,.35f)*.5f,.1f,.4f);for(float z=z0;z<z1;z+=.4f)box(v3(xe-s*.7f,PLAT_H-.022f,fminf(z+.19f,z1)),v3(.2f,.008f,.19f));}}
    pen(M_STONE,mix(MUTED,FG,.25f)*.45f,.05f);penPar=1.2f;for(int s=-1;s<=1;s+=2){size_t j=prims.size();box(v3(xc,PLAT_H*.5f-.03f,s<0?z0-2.4f:z1+2.4f),v3(hw,.03f,2.45f));rotA(j,v3(xc,PLAT_H-.03f,s<0?z0:z1),X,s*-.19f*-1.f);} // end ramps
}
static void pendant(V3 top,float drop,V3 col,float I){
    pen(M_PLAIN,DARK*1.3f,.2f);cyl(top,top-v3(0,drop,0),.012f);V3 q=top-v3(0,drop,0);dome(q-v3(0,.2f,0),v3(.3f,.2f,.3f));cyl(q-v3(0,.03f,0),q,.05f);
    pen(M_GLOW,BG);penEmis=col*26;sph(q-v3(0,.2f,0),.085f);lamp(q-v3(0,.45f,0),col*I,v3(0,-1,0),.05f,.75f,0,.15f);
}
// canopy on a row of columns along z at x; arm = how far the roof reaches each side
static void canopy(float x,float z0,float z1,float armL,float armR,float I=170,float h=4.3f){
    float y0=PLAT_H;
    for(float z=z0;z<=z1+.01f;z+=6){
        pen(M_PLAIN,mix(LBG,MUTED,.4f)*.5f,.2f,.3f);rcone(v3(x,y0,z),v3(x,y0+h,z),.11f,.08f);cyl(v3(x,y0,z),v3(x,y0+.5f,z),.15f);cyl(v3(x,y0,z),v3(x,y0+.05f,z),.22f);cyl(v3(x,y0+h-.3f,z),v3(x,y0+h-.2f,z),.14f);cyl(v3(x,y0+1.1f,z),v3(x,y0+1.14f,z),.13f);
        ibeam(v3(x-armL,y0+h+.12f,z),v3(x+armR,y0+h+.12f,z),.11f,.07f);
        for(int s=-1;s<=1;s+=2){float a=s<0?armL:armR;cyl(v3(x,y0+h-1.f,z),v3(x+s*a*.55f,y0+h,z),.035f);ring(v3(x+s*.38f,y0+h-.38f,z),Z,.2f,.02f,12);}
        if(z+6<=z1+.01f){pendant(v3(x-armL*.5f,y0+h,z+3),.7f,WARM,I);pendant(v3(x+armR*.5f,y0+h,z+3),.7f,WARM,I);}}
    pen(M_PLAIN,mix(LBG,MUTED,.4f)*.5f,.2f,.3f);for(float dx:{-armL,-armL*.5f,0.f,armR*.5f,armR})beam(v3(x+dx,y0+h+.28f,z0-.8f),v3(x+dx,y0+h+.28f,z1+.8f),.05f,.04f);
    penSeed=int(z0);pen(M_GLASSROOF,BG,.25f,.05f);penPar=.035f;box(v3(x+(armR-armL)*.5f,y0+h+.36f,(z0+z1)*.5f),v3((armL+armR)*.5f+.25f,.025f,(z1-z0)*.5f+1.f));
    // valance boards along the edges
    for(int s=-1;s<=1;s+=2){float xe=x+(s<0?-armL-.25f:armR+.25f);pen(M_PLAIN,mix(LBG,MUTED,.3f)*.55f,.1f,.4f);box(v3(xe,y0+h+.2f,(z0+z1)*.5f),v3(.02f,.2f,(z1-z0)*.5f+1.f));
        for(float z=z0-1;z<z1+1;z+=.3f)box(v3(xe,y0+h-.06f,z+.15f),v3(.018f,.07f,.11f));}
}
static void bench(V3 p,float yaw){size_t i0=prims.size();
    pen(M_PLAIN,mix(BROWN,ORANGE,.3f)*.5f,.1f,.4f);for(int i=0;i<4;i++)box(v3(0,.45f,-.17f+i*.11f),v3(.9f,.015f,.045f));for(int i=0;i<3;i++)box(v3(0,.6f+i*.13f,-.24f-i*.03f),v3(.9f,.05f,.012f));
    pen(M_PLAIN,DARK*1.5f,.2f,.3f);for(float x:{-.75f,.75f}){box(v3(x,.22f,0),v3(.025f,.22f,.2f));box(v3(x,.65f,-.25f),v3(.025f,.25f,.025f));box(v3(x,.02f,0),v3(.04f,.02f,.26f));}
    rotY(i0,v3(0,0,0),yaw);move(i0,p);}
static void bin(V3 p){pen(M_PERF,STEEL2,.2f,.3f);cyl(p,p+v3(0,.8f,0),.22f);pen(M_PLAIN,DARK*1.5f,.2f);cyl(p+v3(0,.8f,0),p+v3(0,.84f,0),.24f);cyl(p+v3(0,.84f,0),p+v3(0,.86f,0),.12f);}
// two-faced clock hanging from above, faces looking along +-z
static void hang_clock(V3 c,float r,float drop){
    pen(M_PLAIN,DARK*1.4f,.2f,.3f);cyl(c+v3(0,r+drop,0),c+v3(0,r,0),.025f);cyl(c+v3(0,r,0),c+v3(0,r+.1f,0),.07f);
    pen(M_PLAIN,STEEL*1.3f,.25f,.3f);cyl(c-v3(0,0,.1f),c+v3(0,0,.1f),r+.05f);
    for(int s=-1;s<=1;s+=2){pen(M_CLOCK,BG);int id=cyl(c+v3(0,0,s*.1f),c+v3(0,0,s*.115f),r);Prim&p=prims[id];p.Wv={0,1,0};p.Vv=norm(cross(p.Wv,p.U));
        lamp(c+v3(0,0,s*(r+.3f)),mix(BYEL,FG,.5f)*(CLOCK_GLOW*r*r*5.f),v3(0,0,s),-.2f,.5f,0,r*.5f);}
}
static void trolley(V3 p,float yaw,Rng&R){size_t i0=prims.size();
    pen(M_PLAIN,STEEL*1.3f,.2f,.3f);box(v3(0,.36f,0),v3(.45f,.02f,.8f));for(int a=-1;a<=1;a+=2){for(int b=-1;b<=1;b+=2){pen(M_TREAD,INK*3,.03f);cyl(v3(a*.4f,.12f,b*.6f),v3(a*.46f,.12f,b*.6f),.12f);}
        pen(M_PLAIN,PALE,.3f,.2f);cyl(v3(a*.42f,.36f,-.78f),v3(a*.42f,1.05f,-.9f),.016f);}cyl(v3(-.42f,1.05f,-.9f),v3(.42f,1.05f,-.9f),.018f);
    V3 cs[]={mix(BROWN,ORANGE,.3f)*.5f,mix(RED,BG,.4f)*.5f,mix(BLUE,BG,.5f)*.5f,mix(GREEN,BG,.4f)*.5f,mix(YELLOW,BROWN,.4f)*.5f};float y=.38f;
    for(int i=0;i<4;i++){float w=.28f+.14f*R.f(),l=.4f+.3f*R.f(),hh=.1f+.1f*R.f();pen(M_PLAIN,cs[int(R.f()*5)],.12f,.35f);boxY(v3((R.f()-.5f)*.15f,y+hh,(R.f()-.5f)*.3f),v3(w,hh,l),(R.f()-.5f)*.5f);y+=2*hh;if(i==1)y=.38f+.0f*(y),y+=.0f;}
    rotY(i0,v3(0,0,0),yaw);move(i0,p);}
static void house(V3 c,V3 hsz,float lit,int seed,V3 col,bool chimney=true){penSeed=seed*211;pen(M_BRICK,col,.03f,.6f);penPar=lit;box(c+v3(0,hsz.y,0),hsz);
    pen(M_RIBBED,mix(BG,MUTED,.4f)*.5f,.1f,.5f);penPar=.35f;beam(c+v3(-hsz.x-.35f,2*hsz.y-.1f,0),c+v3(0,2*hsz.y+hsz.x*.55f,0),.1f,hsz.z+.35f);beam(c+v3(hsz.x+.35f,2*hsz.y-.1f,0),c+v3(0,2*hsz.y+hsz.x*.55f,0),.1f,hsz.z+.35f);
    pen(M_BRICK,col*.9f,.03f,.6f);penPar=0;for(int s=-1;s<=1;s+=2)for(int k=0;k<5;k++){float f0=k/5.f,f1=(k+1)/5.f;box(c+v3(0,2*hsz.y+hsz.x*.55f*(f0+f1)*.5f,s*(hsz.z-.1f)),v3(hsz.x*(1-f1),hsz.x*.055f,.1f));}
    if(chimney){pen(M_BRICK,col*.8f);penPar=0;box(c+v3(hsz.x*.4f,2*hsz.y+hsz.x*.5f,hsz.z*.3f),v3(.35f,.9f,.35f));}}
// signal box: brick base, glazed working floor, outside stair, name board on the track side (n)
static void signal_box(V3 c,V3 n,const char*name,float lit=1){
    V3 r=wright(n);float yaw=yaw_to(n);size_t i0=prims.size(),l0=lights.size();
    penSeed=77;pen(M_BRICK,mix(BROWN,ORANGE,.3f)*.5f,.03f,.6f);penPar=0;box(v3(0,1.9f,0),v3(4.2f,1.9f,2.4f));
    pen(M_PLAIN,mix(LBG,MUTED,.4f)*.5f,.15f,.4f);box(v3(0,3.9f,0),v3(4.35f,.12f,2.55f));box(v3(0,6.1f,0),v3(4.5f,.1f,2.7f));
    pen(M_PLAIN,INK*2,.05f);box(v3(0,5.0f,0),v3(4.1f,1.0f,2.3f));
    for(int i=0;i<7;i++){float x=-3.6f+i*1.2f;penSeed=i;pen(M_WIN,BG,.3f,0);penPar=lit*.9f;box(v3(x,5.0f,2.32f),v3(.54f,.9f,.008f));box(v3(x,5.0f,-2.32f),v3(.54f,.9f,.008f));}
    for(int k=-1;k<=1;k+=2)for(int i=0;i<3;i++){penSeed=20+i+k;pen(M_WIN,BG,.3f,0);penPar=lit*.9f;box(v3(k*4.12f,5.0f,-1.4f+i*1.4f),v3(.008f,.9f,.62f));}
    pen(M_PLAIN,mix(LBG,MUTED,.4f)*.6f,.15f,.4f);for(int i=0;i<=7;i++){float x=-4.2f+i*1.2f;for(int s=-1;s<=1;s+=2)box(v3(x,5.0f,s*2.36f),v3(.06f,1.0f,.06f));}
    pen(M_RIBBED,mix(BG,MUTED,.4f)*.5f,.1f,.5f);penPar=.35f;for(int s=-1;s<=1;s+=2)beam(v3(0,6.2f,s*3.0f),v3(0,7.5f,0),.07f,4.7f);
    pen(M_PLAIN,mix(BG,MUTED,.4f)*.45f,.1f);for(int k=0;k<5;k++){float f1=(k+1)/5.f,f0=k/5.f;for(int s=-1;s<=1;s+=2)box(v3(s*4.45f,6.2f+1.3f*(f0+f1)*.5f,0),v3(.06f,.13f,2.7f*(1-f1)));}
    stairs(v3(8.5f,0,-2.9f),v3(4.4f,3.9f,-2.9f),.9f);
    pen(M_PLAIN,STEEL*1.2f,.2f);cyl(v3(2.2f,7.2f,.5f),v3(2.2f,8.6f,.5f),.12f);
    for(float x:{-2.5f,0.f,2.5f})lamp(v3(x,5.6f,0),WARM*(38*lit),v3(0,-1,0),-2,-2,0,.6f);
    for(float x:{-3.f,3.f})lamp(v3(x,5.2f,3.6f),WARM*(30*lit),v3(0,-.4f,1),-.2f,.6f,0,.8f);
    place(i0,l0,c,yaw);
    board(c+n*2.44f+v3(0,3.25f,0),n,1.5f,.34f,name,0,LBG*.6f,.03f);(void)r;
}
static void buffer_stop(V3 p){pen(M_PLAIN,mix(RED,BG,.4f)*.5f,.1f,.4f);box(p+v3(0,1.05f+RT,0),v3(1.25f,.2f,.12f));pen(M_HAZ,PAINT);penPar=.12f;box(p+v3(0,1.05f+RT,-.125f),v3(1.25f,.2f,.004f));
    pen(M_PLAIN,STEEL*1.1f,.2f);for(int s=-1;s<=1;s+=2){beam(p+v3(s*GAUGE,RT,2.2f),p+v3(s*GAUGE,1.05f+RT,.1f),.07f,.05f);cyl(p+v3(s*GAUGE,RT,.1f),p+v3(s*GAUGE,1.2f+RT,.1f),.05f);}
    glowball(p+v3(0,1.5f+RT,0),BRED,.07f,40,8);pen(M_PLAIN,DARK,.2f);cyl(p+v3(0,1.25f+RT,0),p+v3(0,1.45f+RT,0),.02f);}
// tall mast with a bank of floodlights aimed at a point
static void flood_mast(V3 b,float h,V3 aim,float I,float co,float ci,int hero=1){
    pen(M_PLAIN,STEEL*1.1f,.15f);mast(b,h,1.4f);V3 top=b+v3(0,h+.6f,0);V3 d=norm(aim-top);V3 r=norm(cross(d,UP));
    pen(M_PLAIN,STEEL,.2f);box(top-v3(0,.5f,0),v3(1.0f,.06f,1.0f));
    for(int j=0;j<2;j++)for(int i=-2;i<=2;i++){V3 p=top+r*(i*.62f)+v3(0,j*.62f,0);pen(M_PLAIN,DARK*1.2f,.2f);sph(p-d*.08f,.27f);pen(M_GLOW,BG);penEmis=mix(BYEL,FG,.45f)*420;sph(p+d*.1f,.2f);}
    lamp(top+d*1.0f,mix(BYEL,FG,.4f)*I,d,cosf(co),cosf(ci),hero,1.2f);
    glowball(b+v3(0,h+2.2f,0),BRED,.09f,40,0);
}
// lamp post for yards and platforms
static void yard_lamp(V3 p,float h,V3 arm,float I,V3 col=WARM){
    pen(M_PLAIN,STEEL*1.2f,.15f,.3f);rcone(p,p+v3(0,h,0),.09f,.055f);cyl(p,p+v3(0,.4f,0),.13f);cyl(p,p+v3(0,.03f,0),.2f);V3 top=p+v3(0,h,0),e=top+arm;cyl(top,e,.035f);sph(top,.055f);
    V3 an=norm(v3(arm.x,0,arm.z));pen(M_PLAIN,DARK*1.2f,.2f);boxF(e+an*.2f,v3(.13f,.045f,.32f),cross(UP,an),UP,an);
    pen(M_GLOW,BG);penEmis=col*28;boxF(e+an*.2f-v3(0,.05f,0),v3(.1f,.012f,.26f),cross(UP,an),UP,an);
    lamp(e+an*.2f-v3(0,.3f,0),col*I,v3(arm.x*.08f,-1,arm.z*.08f),.42f,.85f,0,.2f);
}

// ---------- people
// A traveller in a long coat, about 1.75 m, feet at p, facing yaw. kind: 0 hat, 1 bare head, 2 hood; bag: 0 none, 1 case in hand, 2 backpack; umbrella colour if umb
static void traveller(V3 feet,float yaw,int seed,int bag=0,bool umb=false){
    size_t i0=prims.size();Rng R{(uint32_t)seed*2654435761u+11};
    V3 coats[]={mix(MUTED,BG,.3f)*.55f,mix(BROWN,BG,.3f)*.6f,mix(LBG,MUTED,.3f)*.7f,mix(RED,BG,.55f)*.5f,mix(GREEN,BG,.55f)*.5f,mix(YELLOW,BROWN,.5f)*.5f,mix(MAGENTA,BG,.55f)*.5f};
    V3 coat=coats[int(R.f()*7)],trou=mix(BG,MUTED,.3f)*.45f,skin=mix(BROWN,FOREGROUND,.5f)*.6f,scarf=coats[int(R.f()*7)]*1.4f;int kind=int(R.f()*3);float st=(R.f()-.5f)*.25f;
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 hip=v3(sd*.09f,.9f,0),knee=v3(sd*.1f,.5f,sd*st*.5f+.02f),ank=v3(sd*.11f,.1f,sd*st);
        pen(M_CLOTH,trou,0,.7f);rcone(hip,knee,.085f,.065f);rcone(knee,ank,.064f,.052f);
        pen(M_PLAIN,INK*2.5f,.1f,.3f);rcone(ank+v3(0,-.04f,-.04f),ank+v3(sd*.02f,-.055f,.16f),.05f,.042f);}
    pen(M_CLOTH,coat,0,.7f);rcone(v3(0,.62f,0),v3(0,1.05f,0),.215f,.17f);ell(v3(0,1.26f,0),v3(.19f,.25f,.125f));rcone(v3(-.16f,1.43f,0),v3(.16f,1.43f,0),.075f,.075f);
    pen(M_CLOTH,coat*.8f,0,.7f);for(int i=0;i<3;i++)sph(v3(.03f,1.05f+i*.13f,.125f),.012f);rcone(v3(0,.62f,.19f),v3(0,1.4f,.115f),.008f,.008f);
    V3 el[2],wr[2];for(int k=0;k<2;k++){float sd=k?-1:1;el[k]=v3(sd*.24f,1.15f,-.02f);wr[k]=v3(sd*.24f,.9f,.06f);}
    if(umb){el[0]=v3(.25f,1.18f,.08f);wr[0]=v3(.2f,1.32f,.22f);}
    if(bag==1){wr[1]=v3(-.26f,.86f,.02f);}
    for(int k=0;k<2;k++){float sd=k?-1:1;V3 sh=v3(sd*.21f,1.42f,0);pen(M_CLOTH,coat,0,.7f);rcone(sh,el[k],.062f,.052f);rcone(el[k],wr[k],.05f,.042f);pen(M_PLAIN,skin,.02f,.5f);sph(wr[k]+norm(wr[k]-el[k])*.04f,.04f);}
    pen(M_CLOTH,scarf,0,.7f);cyl(v3(0,1.47f,0),v3(0,1.55f,0),.075f);box(v3(.05f,1.36f,.12f),v3(.035f,.12f,.012f));
    V3 hc=v3(0,1.655f,.01f);pen(M_PLAIN,skin,.02f,.5f);ell(hc,v3(.08f,.1f,.09f));
    if(kind==0){pen(M_PLAIN,mix(BG,MUTED,.3f)*.5f,.05f,.5f);cyl(hc+v3(0,.045f,0),hc+v3(0,.055f,0),.16f);cyl(hc+v3(0,.05f,0),hc+v3(0,.14f,0),.092f);pen(M_PLAIN,coat*.6f);cyl(hc+v3(0,.055f,0),hc+v3(0,.075f,0),.094f);}
    else if(kind==1){pen(M_PLAIN,mix(BROWN,BG,.4f)*.35f,.05f,.5f);ell(hc+v3(0,.03f,-.02f),v3(.087f,.09f,.095f));}
    else{pen(M_CLOTH,coat,0,.7f);ell(hc+v3(0,.015f,-.025f),v3(.1f,.115f,.105f));}
    if(bag==1){pen(M_PLAIN,mix(BROWN,ORANGE,.3f)*.5f,.12f,.35f);box(v3(-.28f,.48f,.02f),v3(.08f,.24f,.2f));pen(M_PLAIN,PALE,.3f);box(v3(-.28f,.73f,.02f),v3(.012f,.02f,.07f));for(float z:{-.12f,.16f})box(v3(-.28f,.48f,z),v3(.083f,.24f,.01f));}
    if(bag==2){pen(M_CLOTH,scarf*.6f,0,.7f);ell(v3(0,1.25f,-.17f),v3(.15f,.2f,.09f));}
    if(umb){pen(M_PLAIN,PALE*.8f,.3f);cyl(v3(.2f,1.25f,.24f),v3(.2f,2.1f,.24f),.01f);V3 uc=coats[int(R.f()*7)]*1.2f;pen(M_CLOTH,uc*.7f,.0f,.6f);dome(v3(.2f,1.9f,.24f),v3(.6f,.26f,.6f));
        pen(M_PLAIN,PALE*.7f,.3f);for(int i=0;i<8;i++){float a=i*PI/4;cyl(v3(.2f,2.05f,.24f),v3(.2f+cosf(a)*.6f,1.9f,.24f+sinf(a)*.6f),.004f);}}
    rotY(i0,v3(0,0,0),yaw);move(i0,feet);
}
// where the raised hand of a worker in the pointing pose is, and a hand lamp to put there
static V3 point_hand(V3 feet,float yaw){float c=cosf(yaw),sn=sinf(yaw);return feet+v3(.35f*c-.52f*sn,1.6f,.35f*sn+.52f*c);}
static void hand_lamp(V3 p,V3 col,float I){pen(M_PLAIN,DARK*1.5f,.2f);cyl(p+v3(0,-.02f,0),p+v3(0,.0f,0),.05f);cyl(p+v3(0,-.17f,0),p+v3(0,-.15f,0),.05f);ring(p+v3(0,.04f,0),X,.04f,.006f,8);
    pen(M_GLOW,BG);penEmis=col*18;cyl(p+v3(0,-.15f,0),p+v3(0,-.02f,0),.04f);lamp(p+v3(0,-.08f,0),col*I,v3(0,-1,0),-2,-2,0,.04f);}
// rain: thin streaks in a box, lit by whatever lamp is near. fov = vertical field of view in degrees
static void rain(V3 c,V3 half,int n,uint32_t seed,V3 fall,float fov){
    Rng R{seed};float px=tanf(fov*PI/360.f)*2/2160.f;fall=norm(fall);pen(M_RAINDROP,FG*.7f,0,.6f);
    for(int i=0;i<n;i++){V3 p=c+v3((R.f()*2-1)*half.x,(R.f()*2-1)*half.y,(R.f()*2-1)*half.z);float d=dot(p-cam.pos,cam.fwd);float L=.3f+.5f*R.f();if(d<1.2f)continue;
        cyl(p,p+fall*L,fmaxf(.0008f,d*px*.42f));}
}
