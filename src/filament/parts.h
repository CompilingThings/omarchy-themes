// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Parts shared by the pictures: the stroke numerals, the Nixie tube, the
// radio valve, and the materials they are made of.

enum {
    M_NONE, M_DIGIT, M_DIGLIT, M_MESH, M_BACK, M_ROD, M_CERAM, M_LEAD, M_BAKE, M_BRASS,
    M_NICKEL, M_PLATE, M_CATH, M_HEAT, M_MICA, M_COPPER, M_STEEL, M_SCENE
};

// ------------------------------------------------------------- numerals
// Each numeral is a few strokes. A table of distances to the strokes makes
// both the metal shape and the gas glow around it cheap to look up.
#define DT_W 336
#define DT_H 544
#define DT_SC .085f   // mm per cell
#define DIG_H 38.f    // numeral height, mm
static float *DTEX[10];
static float SX[10][3][100], SY[10][3][100];
static int SN[10][3];

static void pl(int d, int s, float x, float y) {
    SX[d][s][SN[d][s]]=(x-.28f)*DIG_H; SY[d][s][SN[d][s]]=(y-.5f)*DIG_H; SN[d][s]++;
}
static void arc(int d, int s, float cx, float cy, float rx, float ry, float a0, float a1, int n) {
    for (int i=0; i<=n; i++) {
        float a=(a0+(a1-a0)*i/n)*PI/180.f;
        pl(d,s,cx+rx*cosf(a),cy+ry*sinf(a));
    }
}
static void digits(void) {
    arc(0,0,.28f,.5f,.25f,.5f,0,360,72);
    pl(1,0,.13f,.79f); pl(1,0,.30f,1); pl(1,0,.30f,0);
    arc(2,0,.28f,.72f,.26f,.28f,165,-50,36); pl(2,0,.02f,0); pl(2,0,.56f,0);
    pl(3,0,.04f,1); pl(3,0,.52f,1); pl(3,0,.26f,.60f); arc(3,0,.26f,.30f,.28f,.30f,90,-150,40);
    pl(4,0,.44f,0); pl(4,0,.44f,1); pl(4,0,0,.30f); pl(4,0,.56f,.30f);
    pl(5,0,.50f,1); pl(5,0,.10f,1); pl(5,0,.07f,.555f); arc(5,0,.27f,.32f,.29f,.32f,133.6f,-150,44);
    arc(6,0,.28f,.30f,.26f,.30f,0,360,56);
    for (int i=0; i<=24; i++) {
        float t=i/24.f, a=(1-t)*(1-t), b=2*t*(1-t), c=t*t;
        pl(6,1,a*.46f+b*.05f+c*.02f, a*1.f+b*.88f+c*.30f);
    }
    pl(7,0,.02f,1); pl(7,0,.56f,1); pl(7,0,.22f,0);
    arc(8,0,.28f,.765f,.205f,.235f,0,360,48); arc(8,1,.28f,.265f,.26f,.265f,0,360,56);
    // Nine is six turned upside down.
    for (int s=0; s<2; s++) for (int i=0; i<SN[6][s]; i++) {
        SX[9][s][i]=-SX[6][s][i]; SY[9][s][i]=-SY[6][s][i];
    }
    SN[9][0]=SN[6][0]; SN[9][1]=SN[6][1];
    for (int d=0; d<10; d++) {
        DTEX[d]=malloc(sizeof(float)*DT_W*DT_H);
        #pragma omp parallel for
        for (int j=0; j<DT_H; j++) for (int i=0; i<DT_W; i++) {
            float x=(i-DT_W*.5f)*DT_SC, y=(j-DT_H*.5f)*DT_SC, best=1e9f;
            for (int s=0; s<3; s++) for (int k=0; k+1<SN[d][s]; k++) {
                float ax=SX[d][s][k], ay=SY[d][s][k], bx=SX[d][s][k+1]-ax, by=SY[d][s][k+1]-ay;
                float h=clampf(((x-ax)*bx+(y-ay)*by)/(bx*bx+by*by+1e-12f),0.f,1.f);
                float dx=x-ax-bx*h, dy=y-ay-by*h;
                best=fminf(best,dx*dx+dy*dy);
            }
            DTEX[d][j*DT_W+i]=sqrtf(best);
        }
    }
}
// Distance from (x,y) mm to the strokes of numeral d.
static inline float digtex(int d, float x, float y) {
    float u=x/DT_SC+DT_W*.5f, v=y/DT_SC+DT_H*.5f;
    float cu=clampf(u,0.f,DT_W-1.001f), cv=clampf(v,0.f,DT_H-1.001f);
    int iu=(int)cu, iv=(int)cv;
    float fu=cu-iu, fv=cv-iv;
    const float *t=DTEX[d]+iv*DT_W+iu;
    float a=mixf(mixf(t[0],t[1],fu),mixf(t[DT_W],t[DT_W+1],fu),fv);
    return a+len2(u-cu,v-cv)*DT_SC;
}

// -------------------------------------------------------------- Nixie
// Local frame: y up, glass from y=-2 to y=72, numerals face +z.
static const int NIX_ORDER[10]={1,6,2,7,5,0,4,9,8,3};   // front to back
#define NIX_Z0 3.6f
#define NIX_DZ .8f
#define NIX_CY 32.f
static inline float nixieBody(V p) { return sdCylY(p-v3(0,34,0),15.f,36.f,9.f); }
static float nixieG(V p) {
    float body=nixieBody(p);
    if (body>6.f) return body-1.f;
    float tip=sdCone(p,v3(0,69.f,0),v3(0,74.5f,0),2.6f,1.5f);
    float outer=smin(body,tip,3.f);
    return fmaxf(outer,-(body+1.1f));
}
static float nixieO(V p, int lit) {
    float r=len2(p[0],p[2]);
    float bd=fmaxf(r-13.6f, fabsf(p[1]-33.f)-29.6f);
    if (bd>1.f) { PARTB=1; return bd; }
    PARTB=0;
    float d=1e9f;
    U(sdCylY(p-v3(0,9.f,0),12.9f,.3f,.1f), M_CERAM);
    U(sdCylY(p-v3(0,56.f,0),12.9f,.3f,.1f), M_CERAM);
    U(fmaxf(len2(fabsf(p[0])-12.f,p[2]+2.f)-.45f, fabsf(p[1]-32.5f)-24.f), M_ROD);
    U(sdBox(p-v3(0,32.5f,-5.4f),v3(11.6f,21.5f,.12f)), M_BACK);
    {
        float mr=len2(p[0],p[2]+2.f);
        float sh=fabsf(mr-12.f)-.06f;
        float yb=fabsf(p[1]-32.5f)-21.5f;
        float ds=fmaxf(fmaxf(sh,yb),-(p[2]+2.f));
        if (ds<.35f) {
            float e=hexEdge(atan2f(p[0],p[2]+2.f)*12.f, p[1], 1.4f)-.052f;
            e=fminf(e, 20.6f-fabsf(p[1]-32.5f));
            ds=fmaxf(ds,e);
        }
        U(ds, M_MESH);
    }
    for (int k=0; k<10; k++) {
        float dz=fabsf(p[2]-(NIX_Z0-NIX_DZ*k))-.09f;
        if (dz<d) {
            int g=NIX_ORDER[k];
            float d2=digtex(g,p[0],p[1]-NIX_CY)-.3f;
            float dd=fminf(fmaxf(d2,dz),0.f)+len2(fmaxf(d2,0.f),fmaxf(dz,0.f));
            U(dd, g==lit ? M_DIGLIT : M_DIGIT);
        }
    }
    {
        float a=atan2f(p[2],p[0]), sec=2.f*PI/11.f;
        a-=sec*floorf(a/sec+.5f);
        U(fmaxf(len2(r*cosf(a)-8.5f,r*sinf(a))-.3f, fabsf(p[1]-6.f)-3.3f), M_LEAD);
    }
    return d;
}
// Neon glow around the lit numeral, for a ray given in the tube's frame.
static float nixieGlow(V ro, V rd, float t1, int lit) {
    if (lit<0) return 0.f;
    int k=0;
    while (NIX_ORDER[k]!=lit) k++;
    float zk=NIX_Z0-NIX_DZ*k;
    if (fabsf(rd[2])<.02f) return 0.f;
    float t=(zk-ro[2])/rd[2];
    if (t<=0.f || t>t1+.7f) return 0.f;
    float x=ro[0]+rd[0]*t, y=ro[1]+rd[1]*t-NIX_CY;
    if (fabsf(x)>14.f || fabsf(y)>23.f) return 0.f;
    float D=digtex(lit,x,y);
    float g=expf(-sq(D/.68f))+.16f*expf(-D/1.5f)+.05f*expf(-D/5.f);
    g*=sm(-.7f,.5f,t1-t);
    return g*fminf(1.f/fabsf(rd[2]),2.5f);
}

// -------------------------------------------------------------- valve
// Local frame: y up, base top at y=0, glass up to y=90.
static inline float valveBody(V p) {
    float neck=sdCylY(p-v3(0,20,0),14.5f,24.f,6.f);
    float bulb=sdCylY(p-v3(0,60,0),19.f,30.f,15.f);
    return smin(neck,bulb,12.f);
}
static float valveG(V p) {
    float body=valveBody(p);
    if (body>4.f) return body-.5f;
    float g=fmaxf(body,-(body+1.2f));
    float pinch=sdRBox(p-v3(0,13.5f,0),v3(8.5f,3.2f,2.2f),1.6f);
    float flare=sdCone(p,v3(0,-2.f,0),v3(0,10.5f,0),7.f,4.2f);
    return fminf(g,smin(pinch,flare,2.5f));
}
static float valveCoat(V p) {
    // Getter flash: a mirror film on the inside of the dome.
    float body=valveBody(p);
    if (body>-.6f || p[1]<74.f) return 0.f;
    float n=noise3(p*.22f)+.5f*noise3(p*.6f);
    return sm(78.5f,84.5f,p[1]+2.6f*n-.25f*fabsf(p[0]));
}
#define VCY 60.f
static float valveO(V p) {
    float r=len2(p[0],p[2]);
    float bd=fmaxf(r-17.6f, fabsf(p[1]-51.5f)-37.f);
    if (bd>1.f) { PARTB=1; return bd; }
    PARTB=0;
    float d=1e9f;
    V q=p-v3(0,VCY,0);
    float ax=fabsf(q[0]), ay=fabsf(q[1]);
    // Anode: a pressed box with ribs, a window, and side seams.
    float rib=.45f*(sm(1.f,.55f,fabsf(ay-4.4f))+sm(1.f,.55f,fabsf(ay-10.6f)));
    float pb=sdRBox(q,v3(10.f,18.f,6.f),1.5f)-rib;
    {
        float sh=fmaxf(fabsf(pb)-.2f, ay-13.f);
        float win=sdBox2(q[0],q[1],1.5f,7.6f)-1.3f;
        sh=fmaxf(sh,-win);
        U(sh, M_PLATE);
        float fl=sdBox(v3(ax-12.2f,q[1],q[2]),v3(2.4f,13.f,.22f));
        float hy=q[1]-8.f*floorf(q[1]/8.f+.5f);
        fl=fmaxf(fl,-(len2(ax-12.8f,hy)-.95f));
        U(fl, M_PLATE);
    }
    if (pb<1.2f) {
        // Cathode sleeve and the two wire grids around it.
        U(fmaxf(len2(fmaxf(ax-.55f,0.f),q[2])-.8f, ay-14.6f), M_CATH);
        float y1=q[1]-.75f*floorf(q[1]/.75f+.5f);
        float s1=len2(fmaxf(ax-2.3f,0.f),q[2])-1.55f;
        U(fmaxf(len2(s1,y1)-.055f, ay-13.6f), M_COPPER);
        float y2=q[1]-1.05f*floorf(q[1]/1.05f+.5f);
        float s2=len2(fmaxf(ax-4.6f,0.f),q[2])-2.8f;
        U(fmaxf(len2(s2,y2)-.065f, ay-13.6f), M_NICKEL);
    }
    U(fmaxf(len2(ax-3.85f,q[2])-.42f, fabsf(q[1]-2.f)-17.6f), M_COPPER);
    U(fmaxf(len2(ax-7.4f,q[2])-.42f, ay-16.4f), M_NICKEL);
    U(fmaxf(len2(ax-12.6f,fabsf(q[2])-0.f)-.5f, ay-16.f), M_NICKEL);
    // Mica spacers with teeth that touch the glass.
    {
        float a=atan2f(p[2],p[0]);
        float t=a*7.f/PI;
        float c=1.f-2.f*fabsf(t-floorf(t+.5f));
        float rm=15.2f+2.2f*c*sqrtf(c);
        float my=fminf(fabsf(q[1]+14.5f),fabsf(q[1]-14.5f));
        U(fmaxf((r-rm)*.6f, my-.17f), M_MICA);
    }
    // Copper radiator on the control-grid rods, heater loops, getter ring.
    U(sdBox(q-v3(0,18.2f,0),v3(4.9f,1.5f,.14f)), M_COPPER);
    {
        float h=fminf(sdSeg(v3(ax,q[1],q[2]),v3(.42f,14.6f,0),v3(.42f,16.4f,0),.13f),
                      len2(len2(q[0],q[1]-16.4f)-.42f,q[2])-.13f+(q[1]<16.4f?9.f:0.f));
        U(h, M_HEAT);
        float h2=fminf(sdSeg(v3(ax,q[1],q[2]),v3(.42f,-14.6f,0),v3(.42f,-17.6f,0),.13f),
                       sdSeg(v3(ax,q[1],q[2]),v3(.42f,-17.6f,0),v3(1.6f,-20.f,0),.13f));
        U(h2, M_HEAT);
    }
    U(sdTorusY(q-v3(0,22.6f,0),5.2f,.42f), M_NICKEL);
    U(sdSeg(q,v3(5.2f,22.6f,0),v3(7.4f,16.f,0),.3f), M_NICKEL);
    // Leads fan from the glass pinch up to the rods.
    if (p[1]<47.f) {
        static const float tx[7]={-12.6f,-7.4f,-3.85f,1.6f,3.85f,7.4f,12.6f};
        for (int i=0; i<7; i++) {
            float x0=(i-3)*2.3f;
            V a=v3(x0,9.f,0), b=v3(x0,22.f,0), c=v3(tx[i],40.f,(i&1)?.0f:0.f), e=v3(tx[i],45.5f,0);
            U(fminf(fminf(sdSeg(p,a,b,.3f),sdSeg(p,b,c,.3f)),sdSeg(p,c,e,.3f)), M_LEAD);
        }
    }
    return d;
}
// Bakelite base with a nickel collar, below the valve's glass.
static float valveBase(V p) {
    float b=sdCylY(p-v3(0,-13.f,0),17.2f,13.f,1.6f);
    return fmaxf(b,-(sdCylY(p-v3(0,0,0),14.6f,2.5f,.2f)));
}

// ---------------------------------------------------------- materials
static V C_BRASS, C_COPPER, C_NICKEL, C_HOT, C_BAKE;
static _Thread_local float HEAT = 1.f;   // brightness of every glowing part
static void partColours(void) {
    C_BRASS=mixv(mixv(YELLOW,BROWN,.36f),LIGHT_FOREGROUND,.22f)*.92f;
    C_COPPER=mixv(ACCENT,FOREGROUND,.25f)*.9f;
    C_NICKEL=LIGHT_FOREGROUND*1.25f;
    C_HOT=mixv(ACCENT,YELLOW,.45f);
    C_BAKE=mixv(DARKER_BACKGROUND,BROWN,.1f)*.5f;
    COATC=LIGHT_FOREGROUND*.95f;
    GLASS_ABS=v3(.0035f,.0030f,.0032f);
}
// Fills m for the shared ids; returns 0 if the id belongs to the scene.
static int partMat(int id, V p, V q, V n, float fw, Mat *m) {
    (void)n;
    switch (id) {
    case M_DIGIT: m->metal=1; m->alb=LIGHT_FOREGROUND*.42f; m->rough=.42f; return 1;
    case M_DIGLIT: m->alb=v3(0,0,0); m->emit=C_HOT*(9.f*HEAT); m->rough=.6f; return 1;
    case M_MESH: m->metal=1; m->alb=MUTED*.42f; m->rough=.4f; return 1;
    case M_BACK: m->alb=mixv(DARK_BACKGROUND,MUTED,.25f)*.8f; m->rough=.75f; return 1;
    case M_ROD: case M_NICKEL: m->metal=1; m->alb=C_NICKEL; m->rough=.2f; return 1;
    case M_STEEL: m->metal=1; m->alb=C_NICKEL*.8f; m->rough=.06f; return 1;
    case M_CERAM: m->alb=FOREGROUND*.62f; m->rough=.55f; return 1;
    case M_LEAD: m->metal=1; m->alb=mixv(C_COPPER,MUTED,.4f); m->rough=.3f; return 1;
    case M_BAKE: m->alb=C_BAKE; m->rough=.07f; m->f0=.05f; return 1;
    case M_BRASS: {
        m->metal=1; m->alb=C_BRASS; m->rough=.09f;
        return 1;
    }
    case M_COPPER: m->metal=1; m->alb=C_COPPER; m->rough=.22f; return 1;
    case M_PLATE: {
        float g=fbm(p*3.1f,3,fw*3.1f);
        m->metal=1; m->alb=LIGHT_FOREGROUND*(.36f+.07f*g); m->rough=.42f;
        return 1;
    }
    case M_CATH: {
        float h=expf(-sq((q[1]-VCY)/10.f));
        m->alb=FOREGROUND*.5f; m->rough=.8f;
        m->emit=mixv(ACCENT,C_HOT,h)*((.5f+2.2f*h)*HEAT);
        return 1;
    }
    case M_HEAT: m->alb=v3(0,0,0); m->emit=C_HOT*(16.f*HEAT); return 1;
    case M_MICA: {
        float g=fbm(v3(p[0]*.5f,p[1]*3.f,p[2]*.5f),3,fw);
        m->alb=mixv(LIGHT_FOREGROUND,BROWN,.25f+.2f*g)*.5f; m->rough=.16f; m->f0=.09f;
        return 1;
    }
    }
    return 0;
}

// Lacquered walnut, grain along x.
static V wood(V p, float fw) {
    // Growth rings round a trunk axis that runs a little off the x axis.
    V w=v3(p[0]*.035f,p[1]*.2f,p[2]*.2f);
    float wob=fbm(w,4,fw*.2f)-.5f;
    float ax=p[1]+.06f*p[0]+38.f, az=p[2]*.7f+.03f*p[0]-90.f;
    float g=len2(ax,az)*.62f+7.f*wob;
    float f=g-floorf(g);
    // Each ring darkens slowly and ends on a sharp line.
    float aa=fminf(fw*.62f*2.f,.5f);
    float ring=sm(0.f,.82f,f)*(1.f-sm(.9f-aa,.9f+aa*.3f+.06f,f));
    float fib=fbm(v3(p[0]*.22f,p[1]*4.5f,p[2]*4.5f),5,fw*4.5f);
    float pore=sm(.60f,.72f,fbm(v3(p[0]*.8f,p[1]*11.f,p[2]*11.f),3,fw*11.f));
    float fig=fbm(v3(p[0]*.05f+wob*2.f,p[1]*.08f,p[2]*.08f),3,fw*.08f);
    V c=mixv(BROWN*.42f,BROWN*.07f,ring*.8f);
    c=mixv(c,mixv(BROWN,YELLOW,.22f)*.5f,.4f*sq(fib)*(1.f-ring*.6f));
    c*=.72f+.55f*fig;
    return c*(1.f-.6f*pore*(.4f+.6f*ring));
}
// Dark polished bench top: mirror-like, with slow waves in the lacquer.
static void benchMat(V p, V n, float fw, Mat *m) {
    float g=fbm(v3(p[0]*.006f,7.f,p[2]*.05f),4,fw*.05f);
    float s=fbm(v3(p[0]*.04f,3.f,p[2]*1.3f),4,fw*1.3f);
    m->alb=mixv(DARKER_BACKGROUND*.35f,mixv(DARK_BACKGROUND,BROWN,.3f)*.5f,.55f*g+.45f*s);
    m->rough=.05f; m->f0=.05f;
    V w=v3(p[0]*.015f,0,p[2]*.11f);
    m->nrm=norm(n+v3(noise3(w)-.5f,0,noise3(w+v3(9,4,2))-.5f)*.006f);
}
