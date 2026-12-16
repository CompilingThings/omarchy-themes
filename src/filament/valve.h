// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Picture 1: one radio valve close up - anode, grids, micas, getter and the
// glowing heater behind the glass.

enum { M_CHASSIS=M_SCENE, M_SOCKET };

static float mapG(V p) { return valveG(p); }
static float coatG(V p) { return valveCoat(p); }

static float mapO(V p) {
    MQ=p; MI=0;
    float d=1e9f;
    TD=1e9f;
    U(p[1]+30.f, M_CHASSIS);
    if (p[1]<3.f) {
        U(valveBase(p), M_BAKE);
        float s=sdCylY(p-v3(0,-27.f,0),22.5f,3.f,1.f);
        s=fmaxf(s,-sdCylY(p-v3(0,-25.f,0),18.2f,3.f,.3f));
        U(s, M_SOCKET);
        V b=v3(fabsf(p[0])-29.f,p[1]+29.6f,p[2]);
        U(sdCylY(b,3.2f,.9f,.5f), M_BRASS);
    } else UP(valveO(p));
    return d;
}

static void matO(V p, V n, float fw, Mat *m) {
    if (partMat(MID,p,MQ,n,fw,m)) return;
    switch (MID) {
    case M_CHASSIS: {
        // Smooth dark enamel.
        V w=p*.55f;
        float k=1.f-sm(.2f,.5f,fw*.55f);
        V g=v3(noise3(w)-.5f,0,noise3(w+v3(5,9,3))-.5f);
        m->alb=mixv(DARKER_BACKGROUND,MUTED,.12f)*.7f; m->rough=.16f; m->f0=.05f;
        (void)g; (void)k;
        break;
    }
    case M_SOCKET: m->alb=FOREGROUND*.5f; m->rough=.3f; m->f0=.06f; break;
    }
}

static V glowSeg(V ro, V rd, float t1) { (void)ro; (void)rd; (void)t1; return v3(0,0,0); }

static struct { V d; float r; V c; } BOKEH[64];
static int nBokeh;
static V env(V ro, V rd, int primary) {
    (void)ro; (void)primary;
    float h=fabsf(rd[1]);
    V c=mixv(BACKGROUND*.5f,DARKER_BACKGROUND*.5f,sm(-.05f,.5f,h));
    // Other valves, far behind and out of focus: discs of warm light.
    for (int i=0; i<nBokeh; i++) {
        float ct=dot(rd,BOKEH[i].d);
        if (ct<.97f) continue;
        float a=acosf(fminf(ct,1.f));
        float e=1.f-sm(BOKEH[i].r*.93f,BOKEH[i].r,a);
        c+=BOKEH[i].c*(e*(.8f+.2f*sm(BOKEH[i].r*.55f,BOKEH[i].r,a)));
    }
    return c;
}

static void setup(void) {
    partColours();
    camera(v3(-78.f,54.f,172.f),v3(-13.f,61.5f,0.f),19.5f,0.f);
    AMB_UP=BACKGROUND*.2f; AMB_DN=DARKER_BACKGROUND*.2f;
    rect(v3(-360,150,-110),v3(0,60,0),38,230,FOREGROUND*11.f,8.f);
    rect(v3(330,120,-160),v3(0,60,0),40,220,FOREGROUND*14.f,8.f);
    RLight *fill=rect(v3(-330,330,330),v3(0,60,0),160,160,FOREGROUND*3.2f,20.f);
    fill->spec=0.f;
    RLight *wnd=rect(v3(-40,480,160),v3(0,60,0),240,110,FOREGROUND*5.f,10.f);
    wnd->panes=3;
    point(v3(0,60.f,0),ACCENT*10.f,2.5f);
    point(v3(0,77.f,1.f),C_HOT*26.f,2.f);
    point(v3(0,42.5f,1.f),C_HOT*26.f,2.f);
    FADE0=500.f; FADE1=2200.f;
    GLASS_WOB=.003f;
    // Each far valve: a few overlapping discs, heater low, glass glint high.
    static const float bx[5]={.02f,.13f,.25f,.63f,.72f}, bi[5]={.5f,1.f,.6f,.8f,.45f};
    for (int v=0; v<5; v++) for (int k=0; k<6; k++) {
        float az=bx[v]+.022f*(hash1(v*31+k*7)-.5f), el=.0f+.035f*k*(.6f+.8f*hash1(v*31+k*7+1))-.05f;
        BOKEH[nBokeh].d=norm(v3(sinf(az),el,-cosf(az)));
        BOKEH[nBokeh].r=.016f+.014f*hash1(v*31+k*7+2);
        V col=k<4?mixv(ACCENT,C_HOT,hash1(v*31+k*7+3)):(k==4?YELLOW:FOREGROUND);
        BOKEH[nBokeh].c=col*(bi[v]*(k<4?.16f:.07f)*(.4f+.6f*hash1(v*31+k*7+4)));
        nBokeh++;
    }
}
