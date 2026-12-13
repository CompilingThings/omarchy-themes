// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_GAIN .67f
#define SCATTER_LAST_WEIGHT .075f
// An accelerating left turn. Cross sections are disks in z-slices, with
// centre (-bend*z*z,0,z). Bracket the *front* solution of the quartic even
// when the ray passes out through one wall and back in around the bend.
static const float bend=.0113f;
static inline float frac(float x) { return x-floorf(x); }
static inline float cyc(float x) { return fabsf(frac(x+.5f)-.5f); }
static inline float peak(float x) { return 1.f/(1.f+x*x); }
static inline float gauss(float x) { return expf(-x*x); }
static inline float radius2(float u,float w,float z) {
    return sq(z)*(sq(u+bend*z)+w*w);
}
static float crossing(float u,float w,float r) {
    float low=0,high=25;
    float det=u*u-8*w*w;
    if(u<0 && det>0) {
        float d=sqrtf(det),p=(-3*u-d)/(4.f*bend);
        if(radius2(u,w,p)>r*r) high=p;
        else low=(-3*u+d)/(4.f*bend);
    }
    for(int i=0;i<19;i++) {
        float t=(low+high)*.5f;
        if(radius2(u,w,t)<r*r) low=t;
        else high=t;
    }
    return (low+high)*.5f;
}
static float phase(float u,float w,float z) {
    return atan2f(w,u+bend*z)/TAU+.5f+.0085f*z-.00032f*z*z;
}

// Exposure integral for a moving packet with a flat core and finite shutter.
// The difference of two ramp primitives is the overlap of two intervals.
static inline float streak(float position,float width,float speed) {
    float d=cyc(position);
    return fmaxf(0,fminf(2*fminf(width,speed),width+speed-d))/(2*speed);
}
static inline float sheen(float d,float alpha) { return sq(peak(d/alpha)); }
static inline float trim(float x,float w) { return sm(w*1.12f,w*.78f,fabsf(x)); }
static const float clearance=.819f, first=1.34f, pitch=1.94f, lip=.183f;

// The transverse window lights are reflected in the bead-blasted metal.
// Each sees only the illuminated arc above it, occluded at the frame.
static float lightfield(float a,float z) {
    float az=TAU*a;
    return .14f+.75f*sq(sinf(az-.24f))+.42f*sq(cosf(az*3.f+z*.47f));
}
static V panels(float a,float z) {
    float s=24.f*a;
    int id=(int)floorf(s)%24;
    float u=frac(s)-.5f,x=fabsf(u);
    float span=.46f+.95f*hash(id,658);
    float b=(z-first)/span+hash(id,3);
    int j=floorf(b);
    float v0=frac(b)-.5f,y=fabsf(v0);
    float h=hash(id,j+13),m=hash(j,id+150);
    float gap=fminf((.5f-x)*.2618f,(.5f-y)*span);
    float ring=cyc((z-first-.5f*lip)/pitch)*pitch;
    float ao=.12f+.88f*sm(.07f,.326f,ring);
    float fresnel=.06f+.94f*powf(1.f-sat(1.f/z),5.f);
    float skylight=lightfield(a,z);
    float bounce=peak((ring-.29f)*9.f)*skylight;
    float varnish=peak((u+.31f-.10f*h)*12.f)+.74f*peak((u-.45f)*32.f);
    V c=BACKGROUND*(.38f+1.8f*h)+BLUE*(.016f*skylight+.021f*bounce);
    c+=BLUE*((fresnel+.29f)*(.022f+varnish*.149f)*skylight);
    c*=.11f+.89f*sm(.0005f,.0059f,gap);
    c+=BRIGHT_BLUE*((.029f+.058f*h)*sheen(gap-.0046f,.0009f)*skylight);
    c*=ao;
    // Indented secondary rail. The long edge catches the arch light.
    c*=1.f-.82f*trim(x-.428f,.014f);
    c+=BLUE*(.069f*sheen(x-.444f,.0018f)*ao*skylight);
    c+=BLUE*(.029f*sheen(x-.390f,.0023f)*ao);
    c+=BLUE*(.044f*sheen(x-.402f,.006f)*skylight);
    float dist=fmaxf(x-.309f,(y-.34f)*span*3.82f);
    if(m>.79f) {
        float glass=sm(.012f,-.018f,dist);
        c*=1.f-.79f*glass;
        c+=BLUE*(.056f*sheen(dist,.01f)*ao);
        float k=(u+.5f)*31.f;
        float tail=hash((int)k+id*51,j+5);
        float amount=sm(.31f,.21f,cyc(k))*sm(tail*.3f,tail*.3f-.019f,v0+.261f);
        c+=mix(BLUE,CYAN,h*.49f)*(glass*(.006f+.09f*amount*sq(h))*sm(11,3,z));
        if(v0>.201f && v0<.256f && x<.26f)
            c+=CYAN*(.13f*sm(.39f,.32f,cyc(17.f*s))*sm(.18f,.24f,v0));
    } else if(m>.624f) {
        float width=.146f+.16f*h,period=23.f+19.f*hash(id,233);
        float vent=sm(width,width-.012f,x)*sm(.26f,.248f,y);
        float phase=cyc(period*z);
        c*=1.f-.89f*vent*trim(phase,.34f);
        c+=BLUE*(.046f*vent*sheen(phase-.376f,.023f)*ao*skylight);
        c+=BLUE*(.009f*vent*trim(phase,.26f)*(.6f+.4f*sinf(28*u)));
        c+=BLUE*(vent*.062f*(.52f+u)*trim(cyc(period*z+.33f),.071f)*ao);
    } else if(m>.24f) {
        c*=1.f-.5f*trim(dist,.011f);
        c+=BLUE*(.019f*sheen(dist-.022f,.008f)*skylight);
        float d=sqrtf(sq(x-.263f)+sq((y-.27f)*span*3.82f));
        c*=1.f-.87f*trim(d,.021f);
        c+=BRIGHT_BLUE*(.097f*sheen(d-.022f,.003f)*ao);
    }
    c+=BLUE*(.065f*peak(cyc(a-.965f)*59)*ao*(.26f+varnish));
    c+=CYAN*(.042f*peak(cyc(a-.451f)*76)*ao*(.23f+varnish));
    if(h>.73f) {
        V swatch=id%4==0?CYAN:BLUE;
        float d=u-.374f;
        c+=swatch*((.063f*peak(d*43.f)+.33f*trim(d,.007f))*sm(.341f,.31f,y)*ao);
    }
    return c;
}

// Interior of a collar and its end cap. The inset rail is blue on the
// upper half and lit by the passing data streams near the lower wall.
static V collar(float a,float d,int j,int cap) {
    float sector=36*a;
    float joint=cyc(sector),s=frac(sector)-.5f;
    int segment=(int)floorf(sector)%36;
    float h=hash(segment,j+563),b=hash(segment,14);
    float light=lightfield(a,(j+1)*pitch);
    float edge=fminf(d,1.f-d);
    float ao=sm(.015f,.064f,joint)*sm(.005f,.044f,edge);
    float side=cap?.66f:1.06f;
    float brushed=1.f-.12f*sm(.46f,.13f,cyc(23*d));
    V c=BACKGROUND*.45f+BLUE*((.011f+.023f*h)*light*brushed*(.25f+.75f*ao)*side);
    float fillet=.076f*sheen(edge-.061f,.012f)+.029f*sheen(joint-.042f,.009f);
    c+=BRIGHT_BLUE*((fillet+.046f*sheen(d-.29f,.044f))*light*side);
    float splash=peak(cyc(a-.467f)*38)+.69f*peak(cyc(a-.924f)*54);
    c+=mix(BLUE,CYAN,.38f)*(.111f*splash*(.38f+light)*peak((d-.79f)*4.6f));
    c+=BLUE*(.135f*sheen(d-.886f,.012f)*light*(.36f+.64f*h));
    c*=.4f+.6f*sm(.005f,.16f,edge);
    float slot=cap?.32f:.73f;
    c*=1.f-.78f*trim(d-slot,.086f);
    c+=BLUE*(.22f*sheen(d-slot+.084f,.009f)*light);
    float lamp=sm(.036f,.071f,joint)*(.037f+.74f*sm(.58f,.86f,b));
    V color=(segment+j)%7==0?GREEN:b>.85f?BRIGHT_CYAN:BLUE;
    c+=color*(lamp*(.87f*trim(d-slot,.027f)+.11f*peak((d-slot)*6.8f))*side);
    float fillet2=trim(d-.137f,.012f)+trim(d-.95f,.016f);
    c*=1.f-.79f*fillet2;
    c+=BRIGHT_BLUE*(.119f*sheen(d-.152f,.0023f)*light*side);
    c+=BLUE*(.14f*sheen(d-.925f,.0039f)*sm(.16f,.27f,joint)*light);
    float stamp=fmaxf((fabsf(s)-.156f),fabsf(d-.432f)-.083f);
    c*=1.f-.54f*trim(stamp,.006f);
    c+=BLUE*(.054f*sheen(stamp-.009f,.0032f));
    c+=BLUE*(.087f*sheen(joint-.061f,.0041f)*ao*side);
    float bolt=sqrtf(sq(joint-.129f)+sq((d-.52f)*1.24f));
    c*=1.f-.89f*trim(bolt,.043f);
    c+=BRIGHT_BLUE*((.133f+.11f*sm(.48f,.57f,d))*sheen(bolt-.047f,.006f)*light*side);
    if(bolt<.043f) {
        float dx=(joint-.129f),dy=(d-.52f)*1.24f;
        float hex=fmaxf(fabsf(dy),.8660254f*fabsf(dx)+.5f*fabsf(dy));
        float facing=sat(.49f+(dy-.71f*dx)*13.f);
        float face=trim(bolt,.035f);
        V screw=LIGHTER_BACKGROUND+BLUE*((.045f+.15f*facing)*light*side);
        screw+=FOREGROUND*(.29f*facing*sheen(bolt-.032f,.0026f));
        screw*=1.f-.93f*trim(hex,.014f);
        screw+=BLUE*((1.f-facing)*.097f*sheen(hex-.015f,.0016f));
        c=mix(c,screw,face);
    }
    c+=BLUE*(.067f*sheen(d-.452f,.005f)*sm(.178f,.228f,joint));
    if(h>.68f && cap) {
        float vane=sm(.276f,.251f,fabsf(s))*trim(d-.773f,.105f);
        c*=1.f-vane*.83f*trim(cyc(16*s),.255f);
    }
    return c;
}

// A sparse bundle on a helix. Keep separate velocity, exposure length and
// angular width so that a longer packet doesn't become a thicker stroke.
static V pulse(float a,float z,int bundle) {
    static const float axis[]={.459f,.945f,.269f,.669f,.117f,.418f};
    float angle=frac(a-axis[bundle]+.5f)-.5f;
    if(fabsf(angle)>.026f) return v(0,0,0);
    float gain=bundle==0?1.f:bundle==1?.73f:bundle==2?.67f:.46f;
    V hue=bundle==0?ORANGE:bundle==1?CYAN:bundle==2?BLUE:bundle==4?GREEN:BLUE;
    V c={0};
    int count=bundle==0?5:bundle==1?3:2;
    for(int k=0;k<count;k++) {
        float h=hash(k+12,bundle);
        float d=angle-(k-(count-1)*.5f)*.0048f-.0014f*h;
        float w=.00016f+.00037f*sq(h);
        float t=z/(3.72f+h*3.1f)+hash(k+148,bundle);
        float speed=.14f+.136f*h;
        float energy=streak(t,.089f,speed);
        float intensity=.038f+.29f*(k==1)+energy*(1.25f+2.4f*h);
        float line=trim(d,w);
        float corona=peak(d/(3.3f*w));
        V tint=k==1 && bundle<2?BRIGHT_CYAN:hue;
        c+=tint*(gain*intensity*(line+.134f*corona+.022f*peak(d/.0055f)));
    }
    return c*sm(.026f,.017f,fabsf(angle))*sm(9.f,2.3f,z);
}
static void setup(void) {}
static V scene(float x,float y) {
    float u=(x+.168f)*.966f-(y-.027f)*.2585f;
    float w=(x+.168f)*.2585f+(y-.027f)*.966f;
    float z=crossing(u,w,1.f),a=phase(u,w,z);
    V c=panels(a,z);
    float zr=crossing(u,w,clearance);
    // Rotate each joint with its local wall section.
    if(zr>=first) {
        int j=(int)floorf((zr-first)/pitch);
        float s=zr-first-j*pitch;
        if(s<lip) {
            c=collar(phase(u,w,zr),s/lip,j,0);
            c+=BLUE*(.064f*sheen(s/lip-.032f,.012f)*sm(2.f,4.f,zr));
            z=zr;
        }
    }
    int index=(int)ceilf((zr-first)/pitch);
    float front=first+index*pitch;
    if(front>0 && front<z) {
        float r=sqrtf(radius2(u,w,front));
        if(r>=clearance && r<=1.f) {
            c=collar(phase(u,w,front),(r-clearance)/(1.f-clearance),index,1);
            z=front;
        }
    }
    float core=sqrtf(sq(u+.207f)+sq(w*.92f));
    float mids=sm(.23f,.62f,sqrtf(x*x+1.42f*y*y));
    float trans=expf(-.018f*z-.018f*sq(z));
    V fog=mix(BLUE,CYAN,.86f*sm(.134f,.022f,core));
    c=c*(trans*(.55f+.36f*mids))+fog*((1.f-trans)*(.014f+.128f*peak(core*18)));
    c+=BRIGHT_CYAN*(1.38f*peak(core*199)+.076f*peak(w*445.f)*peak((u+.207f)*15.f));
    // The near and middle groups flow at different distances from the lens.
    for(int k=0;k<2;k++) {
        float radius=k?.734f:.551f;
        float t=crossing(u,w,radius);
        if(t>=z) continue;
        float frontality=(sq(u+bend*t)+w*w+bend*t*(u+bend*t))*sq(t/radius);
        float ph=phase(u,w,t)+(k?-.009f:.014f)*t;
        V trail={0};
        for(int b=k*3;b<(k+1)*3;b++) trail+=pulse(ph,t,b);
        c+=sm(.499f,.404f,y)*trail*((.155f+.845f*mids)*sm(.024f,.48f,frontality));
    }
    return c;
}
