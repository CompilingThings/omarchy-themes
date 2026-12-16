// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Picture 2: a Tesla coil throwing arcs from its top ring to a brass ball.

enum { M_WOOD=M_SCENE, M_FLOOR, M_WIND, M_CAGE, M_CHASSIS, M_SPUN };
#define CX (-170.f)
static const V TIP={30.f,549.f,42.f,0.f};
static const V BALL={430.f,330.f,40.f,0.f};

// ------------------------------------------------------------- the arcs
#define MAXSEG 6000
#define MAXPOLY 400
static V SA[MAXSEG], SB[MAXSEG];
static float SU[MAXSEG];
static int SP_[MAXSEG];
static int nSeg, nPoly;
static float PW[MAXPOLY], PI_[MAXPOLY], PFADE[MAXPOLY];
static struct { V c; float r; int s0, s1; } CH[MAXSEG/4];
static int nCh;
static uint32_t rs=7u;
static float rnd(void) { rs=hashu(rs+0x9e3779b9U); return rs*(1.f/4294967296.f); }
static V rvec(void) {
    for (;;) {
        V v=v3(rnd()*2-1,rnd()*2-1,rnd()*2-1);
        float l=dot(v,v);
        if (l>.05f && l<1.f) return v/sqrtf(l);
    }
}
static V PT[600];
static void midpoint(int i0, int i1, float disp) {
    if (i1-i0<2) return;
    int im=(i0+i1)/2;
    V a=PT[i0], b=PT[i1];
    PT[im]=(a+b)*.5f+rvec()*(disp*len(b-a));
    midpoint(i0,im,disp*.92f); midpoint(im,i1,disp*.92f);
}
static void bolt(V a, V b, int lev, float w, float I, float fade, int kids) {
    if (nPoly>=MAXPOLY) return;
    int n=1<<lev;
    PT[0]=a; PT[n]=b;
    midpoint(0,n,.21f);
    V pts[600];
    memcpy(pts,PT,sizeof(V)*(n+1));
    int id=nPoly++;
    PW[id]=w; PI_[id]=I; PFADE[id]=fade;
    for (int i=0; i<n && nSeg<MAXSEG; i++) {
        SA[nSeg]=pts[i]; SB[nSeg]=pts[i+1]; SU[nSeg]=(i+.5f)/n; SP_[nSeg]=id; nSeg++;
    }
    float L=len(b-a);
    for (int k=0; k<kids && lev>3; k++) {
        float u=.08f+.8f*rnd();
        int i=(int)(u*n);
        V dir=norm(norm(pts[i+1]-pts[i>4?i-4:0])+rvec()*.85f);
        float l=L*(.16f+.34f*rnd())*(1.f-.5f*u);
        bolt(pts[i],pts[i]+dir*l,lev-2>3?lev-2:3,fmaxf(w*.62f,.45f),I*.42f*(1.f-fade*.6f*u),1.f,kids>3?2:1);
    }
}
static void arcs(void) {
    V end=BALL+norm(TIP-BALL+v3(0,30,20))*32.f;
    bolt(TIP,end,7,1.5f,1.f,0.f,7);
    bolt(TIP,end+v3(4,-9,6),7,1.0f,.55f,0.f,3);
    static const float dir[9][4]={
        {.55f,.24f,.3f,330}, {.9f,.2f,-.5f,300}, {.3f,.3f,.8f,250}, {.95f,-.05f,.5f,280},
        {-.2f,.42f,.5f,210}, {.7f,.3f,-.7f,260}, {.2f,.2f,1.f,190}, {.6f,-.5f,.6f,200}, {1.f,.3f,.1f,420}};
    for (int i=0; i<9; i++) {
        V d=norm(v3(dir[i][0],dir[i][1],dir[i][2]));
        // Streamers leave from the breakout point and from the ring's rim.
        V from=i<5||i==8 ? TIP : v3(CX,545.f,0)+norm(v3(d[0],0,d[2]))*181.f;
        bolt(from,from+d*dir[i][3],6,1.05f,.6f,1.f,4);
    }
    for (int s=0; s<nSeg; ) {
        int e=s+1;
        while (e<nSeg && e-s<6 && SP_[e]==SP_[s]) e++;
        V c=v3(0,0,0);
        for (int i=s; i<e; i++) c+=SA[i]+SB[i];
        c/=2.f*(e-s);
        float r=0.f;
        for (int i=s; i<e; i++) r=fmaxf(r,fmaxf(len(SA[i]-c),len(SB[i]-c)));
        CH[nCh].c=c; CH[nCh].r=r+16.f*PW[SP_[s]]; CH[nCh].s0=s; CH[nCh].s1=e; nCh++;
        s=e;
    }
    // The arcs light the room.
    V lc=mixv(MAGENTA,FOREGROUND,.35f);
    for (int s=0; s<nSeg; s+=5) {
        int id=SP_[s];
        if (PW[id]<.9f) continue;
        point(SA[s],lc*(PI_[id]*(1.f-.7f*PFADE[id]*SU[s])*.9f),40.f);
    }
}
static _Thread_local float bestD[MAXPOLY], bestU[MAXPOLY];
static _Thread_local int touched[MAXPOLY], nTouched;
static V glowSeg(V ro, V rd, float t1) {
    nTouched=0;
    for (int c=0; c<nCh; c++) {
        V oc=CH[c].c-ro;
        float tca=dot(oc,rd), R=CH[c].r;
        if (tca<-R || tca>t1+R) continue;
        if (dot(oc,oc)-tca*tca>R*R) continue;
        int id=SP_[CH[c].s0];
        for (int i=CH[c].s0; i<CH[c].s1; i++) {
            V v=SB[i]-SA[i], w0=ro-SA[i];
            float b=dot(rd,v), cc=dot(v,v), dd=dot(rd,w0), e=dot(v,w0);
            float den=cc-b*b;
            float s=den>1e-7f ? clampf((e-b*dd)/den,0.f,1.f) : 0.f;
            float t=clampf(b*s-dd,0.f,t1);
            s=clampf((e+b*t)/cc,0.f,1.f);
            float D=len(w0+rd*t-v*s);
            int k;
            for (k=0; k<nTouched; k++) if (touched[k]==id) break;
            if (k==nTouched) { touched[nTouched++]=id; bestD[id]=1e9f; }
            if (D<bestD[id]) { bestD[id]=D; bestU[id]=SU[i]+(s-.5f)*(SU[i+1<nSeg?i+1:i]-SU[i]); }
        }
    }
    V col={0};
    for (int k=0; k<nTouched; k++) {
        int id=touched[k];
        float x=bestD[id]/PW[id];
        if (x>16.f) continue;
        float I=PI_[id]*(1.f-PFADE[id]*sm(.1f,1.f,bestU[id])*.93f);
        float core=expf(-x*x*1.3f);
        float halo=.20f/(1.f+.5f*x*x)*sq(1.f-x/16.f);
        col+=FOREGROUND*(core*I*9.f)+mixv(MAGENTA,BRIGHT_MAGENTA,.4f)*((halo+core*.5f)*I*7.f);
    }
    return col;
}

// ------------------------------------------------------------ the scene
static inline int vcell(float x) {
    int k=(int)floorf((x-95.f)/55.f+.5f);
    return k<0?0:(k>2?2:k);
}
static float mapG(V p) {
    if (p[1]<50.f || p[1]>180.f || p[2]<240.f || p[2]>320.f) {
        float b=sdBox(p-v3(150,115,280),v3(80,60,24));
        return fmaxf(b,1.f);
    }
    return valveG(p-v3(95.f+55.f*vcell(p[0]),80.f,280.f));
}
static float coatG(V p) { return valveCoat(p-v3(95.f+55.f*vcell(p[0]),80.f,280.f)); }

static float mapO(V p) {
    float d=1e9f;
    MI=0; MQ=p; TD=1e9f;
    U(p[1], M_FLOOR);
    // Cage of bars behind everything.
    if (p[2]<-860.f) {
        float xm=p[0]-80.f*floorf(p[0]/80.f+.5f), ym=p[1]-80.f*floorf(p[1]/80.f+.5f);
        float bars=fminf(len2(xm,p[2]+900.f),len2(ym,p[2]+903.f))-2.6f;
        float xp=p[0]-560.f*floorf(p[0]/560.f+.5f);
        U(bars, M_CAGE);
        U(sdBox2(xp,p[2]+905.f,14.f,14.f)-2.f, M_CHASSIS);
    } else B(p[2]+880.f);
    V q=p-v3(CX,0,0);
    float rc=len2(q[0],q[2]);
    float bound=fmaxf(rc-312.f,p[1]-592.f);
    if (bound>4.f) B(bound);
    else {
        U(sdRBox(q-v3(0,20,0),v3(215,20,215),3.f), M_WOOD);
        U(sdRBox(q-v3(0,37.f,0),v3(217,1.2f,217),.6f), M_BRASS);
        float a=atan2f(q[2],q[0]);
        if (p[1]<95.f) {
            // Primary: a flat spiral of copper tube on six bakelite arms.
            float rr=rc-16.f*a/(2.f*PI);
            float fr=rr-16.f*floorf(rr/16.f+.5f);
            float sp=len2(fr,q[1]-76.f)-4.4f;
            U(fmaxf(sp,fmaxf(rc-198.f,78.f-rc)), M_COPPER);
            float sec=PI/3.f, a2=a-sec*floorf(a/sec+.5f);
            V s=v3(rc*cosf(a2)-137.f,q[1]-56.f,rc*sinf(a2));
            U(sdRBox(s,v3(68.f,16.f,5.f),1.5f), M_BAKE);
        } else B(p[1]-84.f);
        if (rc<70.f) {
            U(sdCylY(q-v3(0,280,0),50.f,222.f,1.f), M_WIND);
            U(sdCylY(q-v3(0,52,0),60.f,8.f,2.5f), M_BAKE);
            U(sdCylY(q-v3(0,504,0),56.f,5.f,2.f), M_BAKE);
            U(sdCylY(q-v3(0,516,0),14.f,14.f,2.f), M_BRASS);
        } else B(rc-62.f);
        if (p[1]>480.f) {
            U(sdTorusY(q-v3(0,545,0),140.f,42.f), M_SPUN);
            U(sdCylY(q-v3(0,545,0),104.f,2.5f,1.f), M_SPUN);
            U(sdCone(p,v3(8.f,546.f,36.f),TIP,3.2f,.7f), M_BRASS);
        } else B(500.f-p[1]);
    }
    // Brass ball on a stand: where the big arc lands.
    {
        V b=p-BALL;
        float lb=fmaxf(len2(b[0],b[2])-75.f,b[1]-34.f);
        if (lb>4.f) B(lb);
        else {
            U(sdSphere(b,32.f), M_BRASS);
            U(sdCylY(p-v3(BALL[0],150.f,BALL[2]),5.5f,152.f,1.f), M_BRASS);
            U(sdCylY(p-v3(BALL[0],302.f,BALL[2]),9.f,5.f,2.f), M_BRASS);
            U(sdCylY(p-v3(BALL[0],9.f,BALL[2]),66.f,9.f,4.f), M_BAKE);
            U(sdCylY(p-v3(BALL[0],20.f,BALL[2]),22.f,5.f,2.f), M_BRASS);
        }
    }
    // Driver chassis with three valves.
    {
        float cb=sdBox(p-v3(150,90,280),v3(100,92,62));
        if (cb>4.f) B(cb);
        else {
            U(sdRBox(p-v3(150,27,280),v3(96,27,56),2.5f), M_CHASSIS);
            U(sdRBox(p-v3(150,54.4f,280),v3(90,.6f,50),.3f), M_BRASS);
            V l=p-v3(95.f+55.f*vcell(p[0]),80.f,280.f);
            MQ=l;
            if (l[1]<3.f) {
                U(valveBase(l), M_BAKE);
                U(sdCylY(l-v3(0,-24.5f,0),21.f,1.6f,.6f), M_CERAM);
            } else UP(valveO(l));
            // Knobs on the front.
            float kx=p[0]-150.f; kx=kx-60.f*clampf(floorf(kx/60.f+.5f),-1.f,1.f);
            V kp=v3(kx,p[1]-27.f,p[2]-336.f);
            U(sdCylZ(kp,11.f,7.f,2.f), M_BAKE);
            U(sdCylZ(kp-v3(0,0,5.5f),6.f,2.f,.6f), M_BRASS);
        }
    }
    return d;
}

static void matO(V p, V n, float fw, Mat *m) {
    if (partMat(MID,p,MQ,n,fw,m)) return;
    switch (MID) {
    case M_WOOD: m->alb=wood(p,fw); m->rough=.085f; m->f0=.045f; break;
    case M_FLOOR: {
        benchMat(p,n,fw,m);
        // Large stone tiles with fine joints.
        float jx=fabsf(p[0]-400.f*floorf(p[0]/400.f+.5f)), jz=fabsf(p[2]-400.f*floorf(p[2]/400.f+.5f));
        float j=sm(1.2f+fw,2.6f+fw,fminf(200.f-jx,200.f-jz));
        m->alb*=.35f+.65f*j; m->rough=mixf(.6f,.05f,j);
        break;
    }
    case M_WIND: {
        // Close-wound enamelled copper.
        float k=1.f-sm(.2f,.5f,fw/2.2f);
        float ph=p[1]/2.2f*2.f*PI;
        float tone=fbm(v3(p[0]*.02f,p[1]*.012f,p[2]*.02f),3,fw*.02f);
        m->metal=1; m->alb=mixv(C_COPPER,BROWN,.35f)*(.62f+.2f*tone+.1f*k*cosf(ph)); m->rough=.2f;
        m->nrm=norm(n+v3(0,.8f*k*sinf(ph),0));
        break;
    }
    case M_SPUN: {
        // Spun aluminium: fine turning marks run round the ring.
        V q=p-v3(CX,545.f,0);
        float rc=len2(q[0],q[2]);
        float a=atan2f(q[1],rc-140.f);
        float k=1.f-sm(.2f,.5f,fw/1.6f);
        float g=noise3(v3(a*42.f*.6f,3.f,7.f))+.5f*noise3(v3(a*42.f*1.7f,9.f,1.f));
        V rad=v3(q[0],0,q[2])/(rc+1e-3f);
        V tang=rad*(-sinf(a))+v3(0,cosf(a),0);
        m->metal=1; m->alb=C_NICKEL*(.8f+.06f*g*k); m->rough=.06f;
        m->nrm=norm(n+tang*((g-.75f)*.022f*k));
        break;
    }
    case M_CAGE: m->metal=1; m->alb=MUTED*.5f; m->rough=.5f; break;
    case M_CHASSIS: {
        V w=p*.5f;
        float k=1.f-sm(.2f,.5f,fw*.5f);
        m->alb=mixv(DARKER_BACKGROUND,MUTED,.12f)*.7f; m->rough=.18f; m->f0=.05f;
        m->nrm=norm(n+v3(noise3(w)-.5f,noise3(w+v3(3,7,1))-.5f,noise3(w+v3(5,9,3))-.5f)*(.18f*k));
        break;
    }
    }
}

static V env(V ro, V rd, int primary) {
    (void)ro; (void)primary;
    float h=fabsf(rd[1]);
    return mixv(DARK_BACKGROUND*.55f,DARKER_BACKGROUND*.35f,sm(0.f,.5f,h));
}

static void setup(void) {
    partColours();
    arcs();
    camera(v3(190.f,200.f,1180.f),v3(125.f,372.f,0.f),38.f,0.f);
    AMB_UP=BACKGROUND*.1f; AMB_DN=DARKER_BACKGROUND*.1f;
    rect(v3(-900,500,500),v3(-170,300,0),120,400,FOREGROUND*2.6f,25.f);
    rect(v3(-430,1150,-650),v3(-170,300,0),200,200,FOREGROUND*8.f,15.f);
    rect(v3(-420,330,900),v3(-170,300,0),16,330,FOREGROUND*10.f,5.f);
    for (int k=0; k<3; k++) {
        point(v3(95.f+55.f*k,140.f,280.f),ACCENT*9.f,2.5f);
        point(v3(95.f+55.f*k,157.f,280.f),C_HOT*5.f,2.f);
        point(v3(95.f+55.f*k,160.f,280.f),ACCENT*1.2f,14.f);
    }
    FADE0=1500.f; FADE1=5000.f; RFADE0=420.f; RFADE1=820.f;
    BLOOM=1.25f;
}
