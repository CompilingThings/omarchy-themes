// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Picture 3: the round screen of an old oscilloscope drawing a Lissajous
// knot in green phosphor, with its knobs, switches and pilot lamp.

enum { M_PANEL=M_SCENE, M_PHOS, M_KNOB, M_JEWEL, M_BEZEL };
#define SCX (-100.f)
#define SCY 4.f
#define SCR 72.f
#define TRN 1536
static float *TRACE;

// Knobs: x, y, radius, pointer angle (degrees from straight up).
#define NK 6
static const float KN[NK][4]={
    {52,62,21,-48},{150,62,21,72},{36,-28,12.5f,-110},{92,-28,12.5f,20},{148,-28,12.5f,95},{204,-28,12.5f,-30}};
#define NTG 4
static const float TG[NTG][3]={{44,-98,1},{92,-98,-1},{140,-98,1},{-232,-112,1}};

static void traceTex(void) {
    TRACE=calloc((size_t)TRN*TRN,sizeof(float));
    const float sc=TRN/(2.f*SCR);
    for (int g=0; g<48; g++) {
        // The newest sweep and the fading glow of the ones before it, each a
        // little out of step.
        float ph=PI*.5f-g*.0065f, wgt=g==0?1.f:.05f*expf(-g/13.f);
        int N=g==0?24000:9000;
        float sg=(g==0?.3f:.36f)*sc;
        int r=(int)(sg*3.2f);
        for (int i=0; i<N; i++) {
            float t=2.f*PI*i/N;
            float x=49.f*sinf(3.f*t+ph), y=43.f*sinf(2.f*t);
            float u=(x+SCR)*sc, v=(y+SCR)*sc;
            for (int j=-r; j<=r; j++) for (int k=-r; k<=r; k++) {
                int iu=(int)u+k, iv=(int)v+j;
                if (iu<0 || iv<0 || iu>=TRN || iv>=TRN) continue;
                float dx=iu+.5f-u, dy=iv+.5f-v;
                TRACE[iv*TRN+iu]+=wgt*(24000.f/N)*expf(-(dx*dx+dy*dy)/(2.f*sg*sg));
            }
        }
    }
    float mx=0.f;
    for (int i=0; i<TRN*TRN; i++) mx=fmaxf(mx,TRACE[i]);
    // The brightest turning points would swamp the rest: compress.
    for (int i=0; i<TRN*TRN; i++) TRACE[i]=powf(TRACE[i]/(mx*.22f),.62f);
}
static float traceAt(float x, float y) {
    float u=(x+SCR)/(2.f*SCR)*TRN-.5f, v=(y+SCR)/(2.f*SCR)*TRN-.5f;
    if (u<0.f || v<0.f || u>=TRN-1.f || v>=TRN-1.f) return 0.f;
    int iu=(int)u, iv=(int)v;
    float fu=u-iu, fv=v-iv;
    const float *t=TRACE+iv*TRN+iu;
    return mixf(mixf(t[0],t[1],fu),mixf(t[TRN],t[TRN+1],fu),fv);
}

static float mapG(V p) {
    V q=p-v3(SCX,SCY,0);
    float r=len2(q[0],q[1]);
    float cyl=fmaxf(r-(SCR+1.5f),fmaxf(-(q[2]+7.f),q[2]-12.f));
    if (cyl>3.f) return cyl;
    float sph=len(q-v3(0,0,-292.f))-300.f;
    return fmaxf(fmaxf(sph,r-(SCR+1.5f)),-(q[2]+7.f));
}
static float coatG(V p) { (void)p; return 0.f; }

static float mapO(V p) {
    float d=1e9f;
    MI=-1; MQ=p; TD=1e9f;
    V q=p-v3(SCX,SCY,0);
    float r=len2(q[0],q[1]);
    // Panel with a well for the tube.
    float pan=fmaxf(p[2],-(fmaxf(r-(SCR+2.f),-(p[2]+7.6f))));
    U(pan, M_PANEL);
    if (p[2]>12.f) {
        // Nothing stands taller than the bezel plus a knob: a cheap bound.
        if (p[2]>34.f) return fminf(d,p[2]-30.f);
    }
    U(fmaxf(r-(SCR+2.f),p[2]+7.5f), M_PHOS);
    if (r<SCR+26.f) {
        // Bezel: a bakelite ring with a nickel lip and four screws.
        float ring=len2(fmaxf(fabsf(r-(SCR+11.f))-7.5f,0.f),fmaxf(fabsf(p[2]-6.f)-6.5f,0.f))-2.5f;
        ring=fmaxf(ring,-(len2(r-(SCR+11.f),p[2]-15.f)-1.1f));
        U(ring, M_BEZEL);
        U(len2(fmaxf(fabsf(r-(SCR+1.6f))-.6f,0.f),fmaxf(fabsf(p[2]-7.5f)-6.5f,0.f))-.9f, M_STEEL);
        float a=atan2f(q[1],q[0])+PI*.25f, sec=PI*.5f;
        a-=sec*floorf(a/sec+.5f);
        V s=v3(r*cosf(a)-(SCR+11.f),r*sinf(a),p[2]-15.f);
        float sc=sdCylZ(s,3.1f,.9f,.5f);
        sc=fmaxf(sc,-sdBox(s-v3(0,0,1.f),v3(.42f,4.f,.7f)));
        U(sc, M_STEEL);
    }
    for (int i=0; i<NK; i++) {
        V l=p-v3(KN[i][0],KN[i][1],0);
        float R=KN[i][2], rl=len2(l[0],l[1]);
        if (rl>R+9.f) { B(rl-R-7.f); continue; }
        l=rotZ(l,KN[i][3]*PI/180.f);
        float a=atan2f(l[0],l[1]);
        int nf=R>15.f?18:12;
        float h=R>15.f?17.f:14.f;
        float rr=R-.045f*R*(.5f+.5f*cosf(a*nf));
        float body=fmaxf(rl-rr-.02f*(h-l[2])*0.f, fabsf(l[2]-(3.f+h*.5f))-h*.5f)*.8f;
        body=smax(body,len2(rl,l[2]-3.f-h+R*1.9f)-R*2.02f,1.2f);
        float skirt=sdCylZ(l-v3(0,0,1.6f),R+5.f,1.6f,.9f);
        float kd=fminf(body,skirt);
        if (kd<d) { d=kd; MID=M_KNOB; MI=i; MQ=l; }
        if (kd<TD) TD=kd;
        U(sdCylZ(l-v3(0,0,3.f+h),R*.5f,.7f,.5f), M_BRASS);
    }
    for (int i=0; i<NTG; i++) {
        V l=p-v3(TG[i][0],TG[i][1],0);
        float rl=len2(l[0],l[1]);
        if (rl>16.f) { B(rl-13.f); continue; }
        // Hex nut, collar and bat lever.
        float a=atan2f(l[1],l[0]), sec=PI/3.f;
        a-=sec*floorf(a/sec+.5f);
        float hex=fmaxf(rl*cosf(a)-7.2f,fabsf(l[2]-1.4f)-1.4f);
        U(hex, M_STEEL);
        U(sdCylZ(l-v3(0,0,3.6f),4.6f,3.f,.8f), M_STEEL);
        U(sdCone(l,v3(0,0,5.f),v3(0,TG[i][2]*8.5f,21.f),1.9f,3.1f), M_STEEL);
    }
    {
        // Pilot lamp: a brass ring round a faceted jewel.
        V l=p-v3(215.f,62.f,0);
        float rl=len2(l[0],l[1]);
        if (rl>17.f) B(rl-14.f);
        else {
            float ring=len2(fmaxf(fabsf(rl-9.5f)-1.6f,0.f),fmaxf(fabsf(l[2]-2.5f)-2.5f,0.f))-1.f;
            U(ring, M_BRASS);
            float j=len(v3(l[0],l[1],(l[2]-2.f)*1.25f))-8.2f;
            if (j<d) { d=j; MID=M_JEWEL; MQ=l; }
            if (j<TD) TD=j;
        }
        // Two binding posts.
        for (int i=0; i<2; i++) {
            V b=p-v3(188.f+34.f*i,-98.f,0);
            float rb=len2(b[0],b[1]);
            if (rb>12.f) { B(rb-9.f); continue; }
            float a=atan2f(b[1],b[0]);
            float kn=6.2f+.28f*cosf(a*20.f);
            float post=fmaxf(rb-kn,fabsf(b[2]-11.f)-5.f)*.85f;
            post=fminf(post,sdCylZ(b-v3(0,0,4.f),3.2f,4.f,.4f));
            post=fminf(post,sdCylZ(b-v3(0,0,17.f),2.2f,1.6f,.8f));
            U(post, M_BRASS);
            U(sdCylZ(b-v3(0,0,1.2f),8.6f,1.2f,.6f), M_BAKE);
        }
    }
    {
        // Screws in the panel corners.
        V s=v3(fabsf(p[0]-10.f)-262.f,fabsf(p[1])-136.f,p[2]);
        float sc=sdCylZ(s,4.2f,1.1f,.8f);
        sc=fmaxf(sc,-sdBox(s-v3(0,0,1.3f),v3(5.f,.55f,.8f)));
        U(sc, M_STEEL);
    }
    return d;
}

// Cream paint on the panel: scales round the knobs, numerals, frames.
static float marks(float x, float y, float fw) {
    float m=0.f, e=.12f+fw;
    for (int i=0; i<NK; i++) {
        float lx=x-KN[i][0], ly=y-KN[i][1], R=KN[i][2];
        float rl=len2(lx,ly);
        if (rl>R+26.f || rl<R+5.f) continue;
        float a=atan2f(lx,ly)*180.f/PI;
        int big=R>15.f;
        float step=big?27.f:45.f;
        if (fabsf(a)>135.f+step*.5f) continue;
        float k=floorf(a/step+.5f);
        float da=(a-k*step)*PI/180.f*rl;
        float tick=fmaxf(fabsf(da)-.32f,fabsf(rl-(R+9.5f))-2.2f);
        m=fmaxf(m,1.f-sm(-e,e,tick));
        if (big) {
            // Minor ticks and a numeral per major tick.
            float k2=floorf(a/(step/3.f)+.5f);
            float da2=(a-k2*step/3.f)*PI/180.f*rl;
            m=fmaxf(m,1.f-sm(-e,e,fmaxf(fabsf(da2)-.18f,fabsf(rl-(R+8.4f))-1.1f)));
            int dg=(int)(k+5.f);
            if (dg>=0 && dg<=9) {
                float ta=k*step*PI/180.f;
                float cx=sinf(ta)*(R+18.5f), cy=cosf(ta)*(R+18.5f);
                float D=digtex(dg,(lx-cx)*DIG_H/6.f,(ly-cy)*DIG_H/6.f)*6.f/DIG_H;
                m=fmaxf(m,1.f-sm(-e,e,D-.36f));
            }
        } else m=fmaxf(m,1.f-sm(-e,e,fabsf(len2(lx,ly)-(R+13.4f))-.16f+(fabsf(a)>135.f?9.f:0.f)));
    }
    // Thin frames group the controls.
    float f1=fabsf(sdBox2(x-121.f,y-62.f,116.f,50.f)-5.f)-.3f;
    float f2=fabsf(sdBox2(x-121.f,y+28.f,116.f,34.f)-5.f)-.3f;
    float f3=fabsf(sdBox2(x-121.f,y+98.f,116.f,26.f)-5.f)-.3f;
    float f=fminf(f1,fminf(f2,f3));
    // Frames break where a scale crosses them.
    m=fmaxf(m,(1.f-sm(-e,e,f)));
    // Position marks beside the switches.
    for (int i=0; i<NTG; i++) {
        float lx=x-TG[i][0], ly=fabsf(y-TG[i][1])-15.f;
        m=fmaxf(m,1.f-sm(-e,e,len2(lx,ly)-1.3f));
    }
    return m;
}

static void matO(V p, V n, float fw, Mat *m) {
    if (partMat(MID,p,MQ,n,fw,m)) return;
    switch (MID) {
    case M_PANEL: {
        // Wrinkle enamel.
        float k=1.f-sm(.2f,.5f,fw*1.1f);
        V w=p*1.1f;
        V g=v3(noise3(w)-.5f,noise3(w+v3(5,9,3))-.5f,0);
        float tone=fbm(p*.02f,3,fw*.02f);
        m->alb=mixv(BACKGROUND,LIGHTER_BACKGROUND,.4f)*.9f; (void)tone; m->rough=.5f; m->f0=.04f;
        m->nrm=norm(n+g*(.14f*k));
        if (p[2]>-.2f) {
            float mk=marks(p[0],p[1],fw*.7f);
            m->alb=mixv(m->alb,FOREGROUND*.62f,mk);
            m->nrm=norm(mixv(m->nrm,n,mk));
        }
        break;
    }
    case M_PHOS: {
        float x=p[0]-SCX, y=p[1]-SCY, r=len2(x,y);
        float t=traceAt(x,y);
        // Graticule: lit from the edge, so the lines glow faintly.
        float gx=fabsf(x-12.f*floorf(x/12.f+.5f)), gy=fabsf(y-12.f*floorf(y/12.f+.5f));
        float e=.1f+fw;
        float line=1.f-sm(-e,e,fminf(gx,gy)-.11f);
        float tx=fabsf(x-2.4f*floorf(x/2.4f+.5f)), ty=fabsf(y-2.4f*floorf(y/2.4f+.5f));
        line=fmaxf(line,(1.f-sm(-e,e,fmaxf(tx-.09f,fabsf(y)-1.5f))));
        line=fmaxf(line,(1.f-sm(-e,e,fmaxf(ty-.09f,fabsf(x)-1.5f))));
        line*=1.f-sm(60.f,62.f,fmaxf(fabsf(x),fabsf(y)*1.24f));
        float edge=1.f-sm(SCR-9.f,SCR-1.f,r);
        m->alb=mixv(MUTED,GREEN,.3f)*(.2f*edge+.03f); m->rough=.9f;
        m->emit=(mixv(GREEN,BRIGHT_GREEN,.25f)*(t*2.3f)+FOREGROUND*(sq(t)*.22f))*edge
               +mixv(ACCENT,YELLOW,.3f)*(line*(.10f+.10f*sm(20.f,62.f,r)));
        break;
    }
    case M_KNOB: {
        m->alb=C_BAKE; m->rough=.09f; m->f0=.05f;
        if (MI>=0) {
            // Pointer line on the skirt and up the side.
            float e=.1f+fw;
            float ln=fmaxf(fabsf(MQ[0])-.5f,-MQ[1]+KN[MI][2]*.55f);
            m->alb=mixv(m->alb,FOREGROUND*.7f,1.f-sm(-e,e,ln));
        }
        break;
    }
    case M_BEZEL: m->alb=C_BAKE*.9f; m->rough=.1f; m->f0=.05f; break;
    case M_JEWEL: {
        // Cut facets: each catches the lamp behind differently.
        float a=atan2f(MQ[1],MQ[0]), r=len2(MQ[0],MQ[1]);
        float ring=floorf(r/2.7f);
        float nseg=ring<1.f?1.f:6.f*ring;
        float f=floorf((a/(2.f*PI)+.5f)*nseg+.5f*ring);
        float h=hash3((int)f,(int)ring,3);
        float fa=((f-.5f*ring+.5f)/nseg-.5f)*2.f*PI;
        V fn=norm(v3(cosf(fa)*ring*.3f,sinf(fa)*ring*.3f,1.f));
        m->nrm=norm(mixv(n,fn,.6f));
        m->alb=ACCENT*.25f; m->rough=.05f; m->f0=.08f;
        m->emit=mixv(ACCENT,C_HOT,h*.6f)*(1.3f+3.2f*h)*(1.f-.5f*sm(4.f,8.5f,r));
        break;
    }
    }
}

static V glowSeg(V ro, V rd, float t1) { (void)ro; (void)rd; (void)t1; return v3(0,0,0); }
static V env(V ro, V rd, int primary) {
    (void)ro; (void)primary;
    float h=rd[1];
    V c=mixv(DARK_BACKGROUND*.5f,DARKER_BACKGROUND*.3f,sm(-.2f,.6f,h));
    // A dim warm lamp somewhere behind the viewer.
    float w=fmaxf(dot(rd,norm(v3(.5f,.35f,.8f))),0.f);
    return c+BROWN*(.5f*powf(w,14.f));
}

static void setup(void) {
    partColours();
    digits();
    traceTex();
    camera(v3(-265.f,34.f,300.f),v3(-28.f,9.f,0.f),34.f,0.f);
    AMB_UP=BACKGROUND*.16f; AMB_DN=DARKER_BACKGROUND*.16f;
    rect(v3(480,460,330),v3(60,0,0),150,200,FOREGROUND*17.f,20.f);
    RLight *wnd=rect(v3(-560,330,640),v3(SCX,SCY,0),170,120,FOREGROUND*8.f,10.f);
    wnd->panes=3;
    rect(v3(-140,-420,300),v3(40,0,0),200,60,mixv(FOREGROUND,ACCENT,.5f)*6.f,18.f);
    point(v3(SCX,SCY,26.f),GREEN*1.3f,22.f);
    point(v3(215.f,62.f,16.f),ACCENT*3.f,7.f);
    GLASS_WOB=.004f;
    GLASS_ABS=v3(.012f,.008f,.012f);
    BLOOM=1.15f;
}
