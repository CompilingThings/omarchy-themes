// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Picture 5: a bench top - a valve and two Nixies on a breadboard, a knife
// switch, a coil, a spare valve and cloth-covered wire between brass posts.

enum { M_TOP=M_SCENE, M_BOARD, M_WIND, M_FORMER, M_CLOTH, M_SLATE };
static const V VA={-72.f,44.f,-18.f,0.f};       // standing valve
static const V VB={-80.f,19.4f,106.f,0.f};     // spare valve on its side
static const V NX[2]={{22.f,23.2f,-26.f,0.f},{68.f,23.2f,-26.f,0.f}};
static const int NLIT[2]={2,6};
static const V SW={88.f,0.f,108.f,0.f};
static const V COIL={176.f,0.f,-58.f,0.f};
#define SWYAW (-18.f*PI/180.f)
#define VBYAW (12.f*PI/180.f)
static V GLOWC;

// ------------------------------------------------------------- the wires
#define WSEG 44
#define NW 4
static V WA[NW*WSEG], WB[NW*WSEG];
static float WS[NW*WSEG+1];
static struct { V c; float r; int s0, s1; } WCH[NW*WSEG/4+4];
static int nWch, nWs;
#define WR 2.5f
static void wire(const float (*cp)[3], int n) {
    // Catmull-Rom curve through the points.
    float s=0.f;
    V prev={0};
    for (int i=0; i<=WSEG; i++) {
        float u=(float)i/WSEG*(n-1);
        int k=(int)u; if (k>n-2) k=n-2;
        float t=u-k;
        V p[4];
        for (int j=0; j<4; j++) {
            int q=k-1+j; q=q<0?0:(q>n-1?n-1:q);
            p[j]=v3(cp[q][0],cp[q][1],cp[q][2]);
        }
        V c=((p[1]*2.f)+(p[2]-p[0])*t+(p[0]*2.f-p[1]*5.f+p[2]*4.f-p[3])*(t*t)
            +(p[1]*3.f-p[0]-p[2]*3.f+p[3])*(t*t*t))*.5f;
        if (i>0) { WA[nWs]=prev; WB[nWs]=c; WS[nWs]=s; s+=len(c-prev); nWs++; }
        prev=c;
    }
}
static void wires(void) {
    static const float w0[][3]={{-125,27,65},{-140,22,80},{-160,3.2f,110},{-140,2.6f,146},{-60,2.6f,151},
        {20,2.6f,142},{40,3.5f,132},{48,7,123},{53.8f,9.5f,119.1f}};
    static const float w1[][3]={{142,9.5f,-58},{128,4,-36},{150,2.6f,0},{160,2.6f,40},{156,2.6f,76},
        {138,5,92},{122.2f,9.5f,96.9f}};
    static const float w2[][3]={{125,27,-65},{128,32,-88},{150,26,-112},{196,16,-108},{214,10,-84},{210,9.5f,-60}};
    static const float w3[][3]={{-125,27,-65},{-140,30,-70},{-168,12,-62},{-186,2.6f,-30},{-182,2.6f,10},
        {-200,2.6f,44},{-236,2.6f,52},{-262,2.6f,30}};
    wire(w0,9); wire(w1,7); wire(w2,6); wire(w3,8);
    for (int s=0; s<nWs; s+=4) {
        V c=v3(0,0,0);
        for (int i=s; i<s+4; i++) c+=WA[i]+WB[i];
        c/=8.f;
        float r=0.f;
        for (int i=s; i<s+4; i++) r=fmaxf(r,fmaxf(len(WA[i]-c),len(WB[i]-c)));
        WCH[nWch].c=c; WCH[nWch].r=r+WR; WCH[nWch].s0=s; WCH[nWch].s1=s+4; nWch++;
    }
}
static inline float wireD(V p, float d, int *best) {
    for (int c=0; c<nWch; c++) {
        if (len(p-WCH[c].c)-WCH[c].r>d) continue;
        for (int i=WCH[c].s0; i<WCH[c].s1; i++) {
            float w=sdSeg(p,WA[i],WB[i],WR);
            if (w<d) { d=w; if (best) *best=i; }
        }
    }
    return d;
}

// ------------------------------------------------------------ the scene
static inline V spare(V p) {
    V q=rotY(p-VB,VBYAW);
    return v3(-q[1],q[0]+32.f,q[2]);
}
static float mapG(V p) {
    float d=1e9f;
    if (p[1]>16.f) {
        d=fminf(d,valveG(p-VA));
        d=fminf(d,nixieG(p-NX[p[0]>45.f]));
    }
    if (p[1]<42.f && p[2]>60.f && p[0]<0.f) d=fminf(d,valveG(spare(p)));
    else d=fminf(d,fmaxf(len(p-VB)-75.f,2.f));
    return d;
}
static float coatG(V p) {
    return fmaxf(valveCoat(p-VA),valveCoat(spare(p)));
}
// A brass binding post standing at the origin of l.
static float post(V l) {
    float r=len2(l[0],l[2]);
    if (r>9.f) return r-7.f;
    float a=atan2f(l[2],l[0]);
    float nut=fmaxf(r-(5.2f+.22f*cosf(a*22.f)),fabsf(l[1]-9.f)-3.2f)*.85f;
    float d=fminf(nut,sdCylY(l-v3(0,3.f,0),6.6f,1.3f,.6f));
    d=fminf(d,sdCylY(l-v3(0,7.f,0),2.2f,8.f,.6f));
    return d;
}
static float mapO(V p) {
    float d=1e9f;
    MI=0; MQ=p; TD=1e9f;
    U(p[1], M_TOP);
    // Breadboard with a post in each corner.
    {
        float b=sdRBox(p-v3(0,9,0),v3(140,9,80),1.6f);
        if (b>6.f) B(b);
        else {
            U(b, M_BOARD);
            U(post(v3(fabsf(p[0])-125.f,p[1]-18.f,fabsf(p[2])-65.f)), M_BRASS);
            // Brass strips screwed to the board carry the current.
            float st=sdBox(p-v3(-98.f,18.3f,65.f),v3(27.f,.5f,3.4f));
            st=fminf(st,sdBox(p-v3(-72.f,18.3f,38.f),v3(3.4f,.5f,30.f)));
            st=fminf(st,sdBox(p-v3(45.f,18.3f,-65.f),v3(80.f,.5f,3.4f)));
            st=fminf(st,sdBox(v3(fabsf(p[0]-45.f)-23.f,p[1]-18.3f,p[2]+55.f),v3(3.4f,.5f,10.f)));
            U(st-.25f, M_BRASS);
            V sc=v3(p[0]+72.f,p[1]-19.2f,fabsf(p[2]-38.f)-22.f);
            float scr=fminf(sdCylY(sc,2.2f,.5f,.4f),sdCylY(v3(fabsf(p[0]-45.f)-52.f,p[1]-19.2f,p[2]+65.f),2.2f,.5f,.4f));
            U(scr, M_BRASS);
        }
    }
    // Standing valve in a ceramic socket.
    {
        V l=p-VA;
        float r=len2(l[0],l[2]);
        if (r>25.f || p[1]>140.f) B(fmaxf(r-23.f,p[1]-138.f));
        else {
            if (l[1]<3.f) {
                U(valveBase(l), M_BAKE);
                float s=sdCylY(l-v3(0,-23.5f,0),22.5f,2.5f,1.f);
                U(s, M_CERAM);
            } else {
                int m_=MID;
                float vd=valveO(l);
                if (!PARTB && vd<TD) TD=vd;
                if (vd<d) { d=vd; MQ=l; MI=1; } else MID=m_;
            }
        }
    }
    // Two Nixies in brass collars.
    {
        int k=p[0]>45.f;
        V q=p-NX[k];
        float r=len2(q[0],q[2]);
        if (r>22.f || p[1]>100.f) B(fmaxf(r-20.f,p[1]-98.f));
        else {
            float c=sdCylY(q-v3(0,-2.f,0),19.f,3.2f,.9f);
            c=fminf(c,sdCylY(q-v3(0,1.6f,0),17.f,1.f,.45f));
            c=fmaxf(c,-(len2(r-19.f,q[1]+2.f)-.55f));
            c=fmaxf(c,-sdCylY(q-v3(0,.2f,0),15.3f,3.4f,.1f));
            U(c, M_BRASS);
            U(sdCylY(q-v3(0,-4.2f,0),15.3f,.8f,.1f), M_BAKE);
            int m_=MID;
            float nd=nixieO(q,NLIT[k]);
            if (!PARTB && nd<TD) TD=nd;
            if (nd<d) { d=nd; MQ=q; MI=10+k; } else MID=m_;
        }
    }
    // Spare valve lying on the bench, cold.
    {
        float bd=len(p-VB)-75.f;
        if (bd>3.f) B(bd);
        else {
            V l=spare(p);
            if (l[1]<3.f) {
                float vb=valveBase(l);
                if (vb<d) { d=vb; MID=M_BAKE; MI=2; MQ=l; }
                if (vb<TD) TD=vb;
                // Pins and the keyed spigot under the base.
                float a=atan2f(l[2],l[0]), sec=PI/4.f, r=len2(l[0],l[2]);
                a-=sec*floorf(a/sec+.5f);
                U(fmaxf(len2(r*cosf(a)-8.6f,r*sinf(a))-1.15f,fabsf(l[1]+30.f)-5.f), M_NICKEL);
                U(sdCylY(l-v3(0,-30.f,0),3.8f,5.f,1.f), M_BAKE);
            } else {
                int m_=MID;
                float vd=valveO(l);
                if (!PARTB && vd<TD) TD=vd;
                if (vd<d) { d=vd; MI=2; MQ=l; } else MID=m_;
            }
        }
    }
    // Coil on a bakelite foot with two posts.
    {
        V l=p-COIL;
        float r=len2(l[0],l[2]);
        if (r>50.f || p[1]>112.f) B(fmaxf(r-48.f,p[1]-110.f));
        else {
            U(sdCylY(l-v3(0,3.f,0),44.f,3.f,1.2f), M_BAKE);
            U(sdCylY(l-v3(0,52.f,0),26.f,47.f,.6f), M_FORMER);
            U(sdCylY(l-v3(0,52.f,0),27.4f,37.f,.9f), M_WIND);
            U(sdCylY(l-v3(0,101.f,0),28.5f,2.6f,1.2f), M_BAKE);
            U(sdCylY(l-v3(0,105.f,0),5.f,3.f,1.f), M_BRASS);
            U(post(v3(fabsf(l[0])-34.f,l[1]-6.f,l[2])), M_BRASS);
        }
    }
    // Knife switch.
    {
        V q=rotY(p-SW,SWYAW);
        float bd=sdBox(q-v3(8.f,28.f,0),v3(70.f,34.f,20.f));
        if (bd>4.f) B(bd);
        else {
            U(sdRBox(q-v3(0,4.f,0),v3(46.f,4.f,17.f),1.4f), M_SLATE);
            float ax=fabsf(q[0])-26.f;
            U(sdRBox(v3(ax,q[1]-15.f,fabsf(q[2])-2.5f),v3(5.f,8.f,.8f),.3f), M_BRASS);
            U(sdCylY(v3(fabsf(q[0])-36.f,q[1]-8.f,q[2]),3.4f,1.6f,.6f), M_BRASS);
            U(post(v3(fabsf(q[0])-36.f,q[1]-8.f,q[2])*1.25f)/1.25f, M_BRASS);
            V b=rotZ(q-v3(-26.f,17.f,0),-34.f*PI/180.f);
            U(sdRBox(b-v3(29.f,0,0),v3(33.f,3.6f,1.1f),.5f), M_COPPER);
            U(sdCylZ(b,2.3f,4.6f,.5f), M_BRASS);
            U(sdCylX(b-v3(74.f,0,0),5.6f,12.f,2.4f), M_BAKE);
            U(sdCylX(b-v3(62.5f,0,0),4.4f,1.6f,.5f), M_BRASS);
        }
    }
    {
        int bi=-1;
        float w=wireD(p,d,&bi);
        if (w<d) { d=w; MID=M_CLOTH; MI=bi; }
        if (w<TD) TD=w;
    }
    return d;
}

static void matO(V p, V n, float fw, Mat *m) {
    HEAT=MI==2?0.f:1.f;
    if (MID!=M_CLOTH && partMat(MID,p,MQ,n,fw,m)) return;
    switch (MID) {
    case M_TOP: {
        // Planks along x.
        float iz=floorf(p[2]/130.f+.3f);
        V c=wood(v3(p[0]+211.f*iz,p[2]-130.f*iz+40.f*iz,p[1]+37.f*iz-420.f),fw);
        float seam=fabsf(p[2]-130.f*(iz-.3f)-65.f);
        seam=sm(.5f+fw,1.6f+fw,65.f-seam);
        m->alb=mixv(c*1.7f,mixv(BROWN,YELLOW,.15f)*.35f,.25f)*(.3f+.7f*seam);
        m->rough=.2f; m->f0=.045f;
        break;
    }
    case M_BOARD: m->alb=wood(v3(p[0],p[2],p[1]-300.f)*1.2f+v3(50,20,90),fw*1.2f)*1.5f; m->rough=.09f; m->f0=.045f; break;
    case M_SLATE: m->alb=mixv(DARKER_BACKGROUND,MUTED,.2f)*.6f; m->rough=.14f; m->f0=.05f; break;
    case M_FORMER: m->alb=mixv(BROWN,FOREGROUND,.35f)*.5f; m->rough=.7f; break;
    case M_WIND: {
        float k=1.f-sm(.2f,.5f,fw/1.1f);
        float ph=p[1]/1.1f*2.f*PI;
        m->metal=1; m->alb=mixv(C_COPPER,BROWN,.2f)*(.72f+.12f*k*cosf(ph)); m->rough=.2f;
        m->nrm=norm(n+v3(0,.8f*k*sinf(ph),0));
        break;
    }
    case M_CLOTH: {
        // Braided cotton: two sets of strands cross over and under.
        int i=MI, wi=i/WSEG;
        V a=WA[i], b=WB[i], t=norm(b-a);
        float h=clampf(dot(p-a,t),0.f,len(b-a));
        float s=WS[i]+h;
        V r=p-(a+t*h);
        V b1=norm(cross(t,fabsf(t[1])>.9f?v3(1,0,0):v3(0,1,0))), b2=cross(b1,t);
        float th=atan2f(dot(r,b2),dot(r,b1));
        float u1=s/4.6f+th*8.f/(2.f*PI), u2=s/4.6f-th*8.f/(2.f*PI);
        float f1=u1-floorf(u1), f2=u2-floorf(u2);
        int top=((int)floorf(u1)+(int)floorf(u2))&1;
        float c=top?f1:f2, o=top?f2:f1;
        float k=1.f-sm(.25f,.6f,fw/.9f);
        float prof=sinf(PI*c)*(.55f+.45f*sinf(PI*o));
        static const int base[NW]={0,1,2,0};
        V main_=base[wi]==0?mixv(ACCENT,BROWN,.35f)*.55f:(base[wi]==1?FOREGROUND*.42f:mixv(BROWN,DARKER_BACKGROUND,.3f)*.7f);
        V trc=base[wi]==0?FOREGROUND*.5f:(base[wi]==1?BROWN*.8f:YELLOW*.55f);
        int strand=((int)floorf(top?u1:u2)%8+8)%8;
        V col=(top && strand==0) || (!top && strand==4) ? trc : main_;
        float fib=fbm(p*2.2f,3,fw*2.2f);
        m->alb=col*mixf(.8f,(.35f+.85f*prof),k)*(.8f+.4f*fib); m->rough=.9f; m->f0=.03f;
        V g=(top?b1*cosf(th)+b2*sinf(th):t)*((c-.5f)*-.9f*k);
        m->nrm=norm(n+(cross(t,n)*(top?1.f:-1.f)+t)*((c-.5f)*-.5f*k));
        (void)g;
        break;
    }
    }
}

static V glowSeg(V ro, V rd, float t1) {
    float g=0.f;
    for (int k=0; k<2; k++) {
        float ox=ro[0]-NX[k][0], oz=ro[2]-NX[k][2];
        float b=ox*rd[0]+oz*rd[2], a=rd[0]*rd[0]+rd[2]*rd[2];
        if (b*b-a*(ox*ox+oz*oz-sq(15.f))<0.f) continue;
        g+=nixieGlow(ro-NX[k],rd,t1,NLIT[k]);
    }
    return GLOWC*g;
}
static V env(V ro, V rd, int primary) {
    (void)ro; (void)primary;
    return mixv(BACKGROUND*.45f,DARKER_BACKGROUND*.45f,sm(-.1f,.5f,fabsf(rd[1])));
}

static void setup(void) {
    partColours();
    digits();
    wires();
    camera(v3(26.f,182.f,318.f),v3(-12.f,36.f,-4.f),36.f,0.f);
    AMB_UP=BACKGROUND*.2f; AMB_DN=DARKER_BACKGROUND*.2f;
    GLOWC=mixv(ACCENT,C_HOT,.2f)*4.6f;
    rect(v3(-420,420,-160),v3(0,20,0),150,150,FOREGROUND*4.5f,25.f);
    rect(v3(480,260,-300),v3(0,30,0),40,240,FOREGROUND*10.f,10.f);
    RLight *wnd=rect(v3(120,620,260),v3(0,0,0),240,110,FOREGROUND*3.2f,12.f);
    wnd->panes=3;
    point(VA+v3(0,60.f,0),ACCENT*10.f,2.5f);
    point(VA+v3(0,77.f,1.f),C_HOT*26.f,2.f);
    point(VA+v3(0,42.5f,1.f),C_HOT*26.f,2.f);
    point(VA+v3(0,50.f,0),ACCENT*1.5f,16.f);
    for (int k=0; k<2; k++) point(NX[k]+v3(0,32.f,7.f),ACCENT*6.f,8.f);
    FADE0=700.f; FADE1=1800.f;
}
