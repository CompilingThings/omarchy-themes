// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Picture 4: tiers of valves in a rack, running off into the dark.

enum { M_CHASSIS=M_SCENE, M_RAIL, M_TAG };
#define PX 52.f
#define PZ 64.f
#define PY 196.f
#define NROW 12
#define NTIER 1
#define NCOL 24

typedef struct { int k, r, t; V l; } Cell;
static inline Cell fold(V p) {
    Cell c;
    c.k=(int)floorf(p[0]/PX+.5f); if (c.k<0) c.k=0;
    c.r=(int)clampf(floorf(-p[2]/PZ+.5f),0.f,NROW-1.f);
    c.t=(int)clampf(floorf(p[1]/PY+.5f),0.f,NTIER-1.f);
    c.l=v3(p[0]-PX*c.k,p[1]-PY*c.t,p[2]+PZ*c.r);
    return c;
}
// How far the next cell's contents can be: keeps steps inside the lattice honest.
static inline float cellGap(V l) {
    return fminf(fminf(fabsf(PX*.5f-fabsf(l[0])),fabsf(PZ*.5f-fabsf(l[2]))),fabsf(PY*.5f-fabsf(l[1])))+5.f;
}
static inline float heatOf(int k, int r, int t) {
    float h=hash3(k,r*7+3,t*13+5);
    return h<.07f ? .04f : .85f+.8f*hash3(k+9,r,t);
}
static float mapG(V p) {
    Cell c=fold(p);
    return fminf(valveG(c.l),cellGap(c.l));
}
static float coatG(V p) { return valveCoat(fold(p).l); }

static float mapO(V p) {
    Cell c=fold(p);
    V l=c.l;
    MQ=l; MI=c.k+100*c.r+1000*c.t;
    float d=cellGap(l);
    MID=M_CHASSIS; TD=1e9f;
    // One long chassis under every row.
    float zc=(NROW-1)*PZ*.5f;
    V s=v3(p[0]-5000.f,l[1]+46.f,p[2]+zc);
    float ch=sdRBox(s,v3(5046.f,20.f,zc+36.f),2.f);
    U(ch, M_CHASSIS);
    if (ch<8.f) {
        U(sdBox(v3(l[0],l[1]+44.f,p[2]-36.4f),v3(10.f,6.f,.5f)), M_TAG);
        U(sdCylZ(v3(fabsf(l[0])-18.f,l[1]+44.f,p[2]-36.2f),2.2f,.7f,.4f), M_BRASS);
        U(sdBox(v3(p[0]-5000.f,l[1]+26.f,p[2]-35.f),v3(5046.f,.9f,1.6f))-.4f, M_NICKEL);
        // Copper bus bars between the rows, bolted down beside every valve.
        float zb=fabsf(l[2])-PZ*.5f;
        U(sdBox(v3(p[0]-5000.f,l[1]+24.6f,zb),v3(5046.f,1.1f,3.6f))-.3f, M_COPPER);
        U(sdCylY(v3(fabsf(l[0])-PX*.5f,l[1]+22.6f,zb),2.5f,1.2f,.5f), M_BRASS);
    }
    float rr=len2(l[0],l[2]);
    if (rr<23.f && l[1]>-27.f) {
        if (l[1]<3.f) {
            U(valveBase(l), M_BAKE);
            U(sdCylY(l-v3(0,-24.6f,0),21.5f,1.5f,.6f), M_CERAM);
        } else UP(valveO(l));
    } else if (l[1]>-27.f) B(fmaxf(rr-21.5f,.5f));
    return d;
}

static void matO(V p, V n, float fw, Mat *m) {
    int k=MI%100, r=(MI/100)%10, t=MI/1000;
    HEAT=heatOf(k,r,t);
    if (partMat(MID,p,MQ,n,fw,m)) return;
    switch (MID) {
    case M_CHASSIS: {
        V w=p*.45f;
        float kk=1.f-sm(.2f,.5f,fw*.45f);
        m->alb=mixv(DARKER_BACKGROUND,MUTED,.14f)*.75f; m->rough=.2f; m->f0=.05f;
        m->nrm=norm(n+v3(noise3(w)-.5f,noise3(w+v3(3,7,1))-.5f,noise3(w+v3(5,9,3))-.5f)*(.2f*kk));
        break;
    }
    case M_RAIL: m->metal=1; m->alb=MUTED*.8f; m->rough=.34f; break;
    case M_TAG: {
        // Enamel tag with the valve's number.
        int num=11+k+30*r+((t*7)%10)*3;
        float e=.06f+fw, mk=0.f;
        for (int i=0; i<2; i++) {
            int dg=i?(num/10)%10:num%10;
            float D=digtex(dg,(MQ[0]+(i?-3.4f:3.4f)*-1.f)*DIG_H/7.5f,(MQ[1]+44.f)*DIG_H/7.5f)*7.5f/DIG_H;
            mk=fmaxf(mk,1.f-sm(-e,e,D-.5f));
        }
        float rim=1.f-sm(-e,e,fabsf(sdBox2(MQ[0],MQ[1]+44.f,8.6f,4.6f))-.25f);
        m->alb=mixv(FOREGROUND*.6f,C_BAKE,fmaxf(mk,rim)); m->rough=.12f; m->f0=.06f;
        break;
    }
    }
}

static V glowSeg(V ro, V rd, float t1) { (void)ro; (void)rd; (void)t1; return v3(0,0,0); }
static V env(V ro, V rd, int primary) { (void)ro; (void)rd; (void)primary; return FOGC; }

static void setup(void) {
    partColours();
    digits();
    camera(v3(-130.f,150.f,190.f),v3(300.f,12.f,-150.f),36.f,0.f);
    AMB_UP=BACKGROUND*.12f; AMB_DN=DARKER_BACKGROUND*.12f;
    FOG=.0011f; FOGC=mixv(DARKER_BACKGROUND,BROWN,.1f)*.5f;
    rect(v3(500,420,300),v3(350,40,-200),600,24,FOREGROUND*10.f,8.f);
    RLight *wnd=rect(v3(150,700,250),v3(250,0,-150),380,200,FOREGROUND*3.4f,14.f);
    wnd->panes=4;
    rect(v3(-500,160,-500),v3(200,40,-200),30,300,mixv(FOREGROUND,ACCENT,.35f)*9.f,8.f);
    RLight *fill=rect(v3(-300,200,500),v3(100,80,0),200,200,FOREGROUND*1.6f,30.f);
    fill->spec=0.f;
    for (int r=0; r<NROW; r++) for (int k=0; k<NCOL; k++) {
        float h=heatOf(k,r,0);
        V o=v3(k*PX,0,-r*PZ);
        if (r<6) point(o+v3(0,60.f,0),ACCENT*(9.f*h),2.5f);
        point(o+v3(0,77.f,1.f),C_HOT*(22.f*h),2.f);
    }
    GLASS_WOB=0.f; BRANCH_FAR=.008f;
}
