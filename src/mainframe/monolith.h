// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_GAIN .82f
#define SCATTER_LAST_WEIGHT .26f
static const float eye=1.06f, height=5.52f;
static const float tx=2.08f,tz=8.14f;
static const float ca=.9367497f,sa=.35f;
static inline float fract(float x) { return x-floorf(x); }
static inline float centred(float x) { return fabsf(fract(x+.5f)-.5f); }
static inline float gauss(float x) { return expf(-x*x); }
static inline float glint(float x) { return 1.f/(1.f+x*x); }
static inline float rim(float x,float b,float r) { return sm(r,0.f,fabsf(x-b)); }

// The terminal is an armoured vault. A single ceramic spindle sits inside
// an annular recess on the front. All dimensions are in object space.
static inline float strip(float d,float r) {
    return sm(1.13f*r,.82f*r,fabsf(d));
}
static V spindle(float x,float y,V base) {
    float r=sqrtf(x*x+y*y),a=atan2f(y,x)/TAU+.5f;
    if(r>.584f) return base;
    float f=sm(.578f,.518f,r);
    V c=mix(base,DARK_BACKGROUND+.057f*BLUE*glint((r-.39f)*18.f),f);
    float az=sinf(TAU*a-.65f);
    float edge=.31f+.69f*sq(az);
    c+=BRIGHT_BLUE*(edge*(.34f*rim(r,.532f,.012f)+.085f*rim(r,.476f,.013f)));
    float mounts=centred(8*a+.5f);
    c*=1.f-.74f*strip(mounts,.021f)*sm(.29f,.34f,r);
    float index=centred(96*a);
    float band=sm(.464f,.454f,r)*sm(.411f,.417f,r);
    c+=BLUE*(band*(.058f+.49f*strip(index,.11f))*(.5f+edge));
    c+=CYAN*(1.26f*strip(r-.393f,.009f)*sm(.034f,.047f,mounts));
    c+=BRIGHT_CYAN*(1.77f*strip(r-.325f,.005f)*sm(.07f,.08f,centred(a*3-.14f)));
    c+=GREEN*(.234f*glint((r-.343f)*14.f));
    // A lozenge cut through the central boss, reflected in the water.
    float jewel=fabsf(x)+.69f*fabsf(y);
    float side=sm(-.004f,.004f,x+.036f);
    c+=ORANGE*(.087f*glint(r*5.f)+2.23f*strip(jewel-.162f,.016f));
    c+=mix(GREEN,BRIGHT_CYAN,side)*((.9f+2.6f*side)*sm(.101f,.094f,jewel));
    c+=FOREGROUND*(rim(r,.242f,.006f)*.32f);
    return c;
}
static V feeds(float x,float y,int side) {
    // Parallel paths diverge as they reach the relay. Each bend is a
    // 45-degree chamfer with a different lead-in on each board.
    int flip=x>0;
    float t=fabsf(x),a=fabsf(y-3.85f);
    float b=y<3.85f?a:1.92f*a;
    float control=side?.17f:.14f;
    V c={0};
    for(int g=0;g<(side?1:2);g++) {
        float center=control+g*.287f;
        float h=hash(g+2*flip,91+side);
        float k=.59f+h*.65f;
        float shift=sat((b-k)/.183f)*.183f;
        float ret=sat((b-1.67f-.46f*h)/.116f)*.116f;
        float last=sat((b-2.5f-.41f*h)/.193f)*.193f;
        float j=(flip?-.054f:.046f)+(g?1.f:-1.f)*(ret+last*.49f-shift);
        float d=side?t-center+.076f*(sat((b-1.07f)*14)-sat((b-1.76f)*14)):
                     t-center-.66f*j;
        if(fabsf(d)>.11f) continue;
        float lane=d/.032f;
        int i=floorf(lane+.5f);
        float v=centred(lane);
        float pin=hash(i+g*7,15*flip+side+66);
        float gate=sm(.101f,.088f,fabsf(d));
        float packet=glint((b-.82f-2.53f*pin)*4.1f);
        V enamel=pin>.58f?CYAN:BLUE;
        if(!side && g==0 && i==0) enamel=ORANGE;
        float live=(i==0 || (pin>.74f && i!=1))?1.f:.047f;
        float strength=side?.36f:g?.61f:1.23f;
        float width=i==0?.22f:.114f;
        c+=enamel*(gate*strength*live*(.28f+1.36f*packet)*
                   (strip(v,width)+.09f*glint(d*22.f)));
        c+=BLUE*(.064f*rim(v,.27f,.11f)*gate);
    }
    return c;
}
static V inscription(float x,float y,float half,int side) {
    float u=x+half,a=fabsf(x);
    float e=fminf(half-a,fminf(y,height-y));
    float s=y+.13f*side+.082f*sm(.14f,.34f,a);
    float slab=centred((s+.21f)*.76f)/.76f;
    float k=hash((int)floorf((s+.21f)*.76f+.5f),side);
    float groove=centred((u+.037f)*2.76f)/2.76f;
    float joint=fminf(groove,slab);
    float spec=.3f+.7f*sq(sinf(.97f*y+.41f*side));
    V c=BACKGROUND*.77f+BLUE*((.023f+.03f*side)*spec*(.76f+.39f*k));
    c*=1.f-.89f*strip(joint,.012f);
    c+=BLUE*(.086f*rim(joint,.014f,.005f)*spec+.14f*rim(e,.024f,.011f));
    c+=BRIGHT_BLUE*(.47f*rim(e,.007f,.005f)*(.12f+.87f*spec));
    if(!side) c+=CYAN*(.31f*rim(x,half-.015f,.006f)*glint((y-3.85f)*.64f));
    if(y<.128f) return c*.51f+CYAN*(.78f*rim(y,.104f,.007f));
    if(e<.049f) return c;
    // Recessed service plates, fasteners and louvres. The plates wrap
    // around the narrow face while the heavier conduits enter the dial.
    if(side || a>.483f) {
        float plate=side?centred((u+.041f)*4.1f)/4.1f:fabsf(a-.539f);
        float slot=fmaxf(plate-(side?.068f:.045f),.128f-slab);
        c*=1.f-.68f*sm(.004f,-.004f,slot);
        c+=BLUE*(.084f*strip(slot,.0042f));
        c+=BLUE*(.061f*strip(centred(y*36.f),.16f)*sm(.0f,-.01f,slot));
        float fastener=sqrtf(sq(plate-.04f)+sq(slab-.082f));
        c+=LIGHT_FOREGROUND*(rim(fastener,.014f,.005f)*.17f);
    }
    float supply=sm(.122f,.17f,y)*sm(height-.045f,height-.09f,y);
    c+=feeds(x,y,side)*supply;
    c+=mix(CYAN,ORANGE,x>0?.04f:.93f)*(.92f*strip(half-a-.081f,.006f)*
         (.36f+.64f*glint((y-3.f)*.9f))*sm(.023f,.05f,slab));
    if(!side) {
        // Broad central guide, dark inlay, lit terminal nodes and branches.
        float lead=fabsf(x+.043f-.132f*sat((y-.99f)/.132f)+.076f*sat((y-2.46f)/.076f));
        float path=rim(lead,.021f,.005f)+strip(lead,.007f);
        c+=GREEN*((.34f+1.49f*glint((y-2.07f)*3.4f))*path*supply);
        c+=CYAN*(.18f*glint(lead*37.f)*supply);
        for(int i=0;i<3;i++) {
            float at=.51f+i*1.13f;
            float dir=i==1?-1.f:1.f;
            float d=fabsf(y-at-.27f*sat((dir*x-.138f)/.27f));
            c+=BLUE*(.57f*rim(d,.017f,.005f)*sm(.04f,.15f,dir*x));
            float r=sqrtf(sq(x*dir-.428f)+sq(y-at-.27f));
            c+=BRIGHT_CYAN*(.9f*rim(r,.035f,.006f)+1.26f*strip(r,.009f));
        }
        c=spindle(x,y-3.85f,c);
    }
    return c;
}
static V tower(float dx,float dy,float origin,float *distance) {
    float u=ca*dx+sa,w=ca-sa*dx;
    float xu=ca*tx+sa*tz,xw=ca*tz-sa*tx;
    float t1=(xu-.675f)/u,t2=(xw-.341f)/w;
    float t=fmaxf(t1,t2),y=origin+dy*t;
    int side=t1>t2;
    float a=side?(xw-w*t):(u*t-xu),half=side?.341f:.675f;
    if(t<=0 || y<0 || y>height || fabsf(a)>half) return v(0,0,0);
    *distance=t;
    V c=inscription(a,y,half,side);
    return c+ORANGE*(.053f*expf(-y*2.73f));
}

// The basin is a clipped height mesh. Fractures use distance to the
// bisectors of adjacent basalt cells rather than painted crack lines.
#define NX 4096
#define NZ 2560
#define SCALE 160.f
static float basin[NZ][NX];
static inline float rock(float x,float z,float *value) {
    int i=floorf(x),j=floorf(z);
    float d1=20,d2=20;
    for(int a=i-1;a<=i+1;a++) for(int b=j-1;b<=j+1;b++) {
        float d=sq(x-a-.06f-.88f*hash(a,b))+sq(z-b-.06f-.88f*hash(a+521,b));
        if(d<d1) { d2=d1; d1=d; *value=hash(a,b+103); }
        else if(d<d2) d2=d;
    }
    return sqrtf(d2)-sqrtf(d1);
}
#include "peaks.h"
static void setup(void) {
    range_map();
    #pragma omp parallel for
    for(int j=0;j<NZ;j++) for(int i=0;i<NX;i++) {
        float x=(i-NX/2)/SCALE,z=j/SCALE+1.4f;
        float value=0,fine=0;
        float d=rock(2.8f*x+.78f*z,3.3f*z-.78f*x,&value);
        float b=rock(x*10-z*4,x*4+z*10,&fine);
        float bank=sm(.14f,1.26f,fabsf(x-.244f*z+.13f*sinf(z*2.f)));
        float shelves=.102f*(n2(x*.62f+2.1f,z*.61f)-.54f);
        float terrain=.181f*(n2(x*.87f,z*.87f)-.61f)+(.107f+shelves)*bank-.042f;
        float relief=.091f*sq(value)+.027f*fine+.028f*facet(9*x,9*z)+.005f*facet(57*z,57*x);
        float h=terrain+relief*sm(.004f,.098f,d)-.018f*sm(.057f,0,b);
        h-=.036f*sm(.68f,.063f,bank);
        h+=.004f*(.51f-tooth(facet(x*97.f,z*88.f)));
        float trail=sqrtf(sq((x-.39f)*1.21f)+sq(z-6.42f));
        h=mix(h,.153f+.007f*(fine-.5f),sm(.56f,.23f,trail));
        basin[j][i]=h*sm(12,9,z);
    }
}
static inline float ground(float x,float z) {
    x=x*SCALE+NX/2;
    z=(z-1.4f)*SCALE;
    int i=floorf(x),j=floorf(z);
    if(i<0 || i>=NX-1 || j<0 || j>=NZ-1) return 0;
    float *p=&basin[j][i];
    return mix(mix(p[0],p[1],x-i),mix(p[NX],p[NX+1],x-i),z-j);
}
static V shore(float dx,float dy,float *range) {
    float t=-eye/dy;
    float water=t;
    if(t<16.f) {
        t=fmaxf(1.51f,-(eye-.32f)/dy);
        for(int i=0;i<905 && t<water;i++) {
            float d=eye+t*dy-ground(dx*t,t);
            if(d<0) {
                float a=t-.0062f,b=t;
                for(int j=0;j<7;j++) {
                    float s=(a+b)*.5f;
                    if(eye+s*dy<ground(dx*s,s)) b=s; else a=s;
                }
                t=(a+b)*.5f;
                break;
            }
            t+=.0061f;
        }
    }
    t=fminf(t,water);
    *range=t;
    float x=t*dx,z=t,y=eye+t*dy;
    float dxz=x-tx, dzz=z-tz;
    float dist=sqrtf(dxz*dxz+dzz*dzz);
    float pool=1.f/(.42f+.45f*dist+.26f*dist*dist);
    V eyeRay=norm(v(dx,dy,1));
    if(y<.00001f) {
        float wob=n2(13*x+3*z,z*46)-.5f;
        float ripple=n2(x*5,z*31)-.5f;
        float fx=dx+.0028f*ripple+.00055f*wob;
        float fy=-dy+.007f*wob+.018f*ripple;
        float r=0;
        V reflection=tower(fx,fy,-eye,&r);
        float F=.025f+.975f*powf(1.f+eyeRay[1],5.f);
        float spot=glint((fx-.26f)*11.f);
        V sky=BLUE*(.052f+.047f*ripple)+CYAN*(spot*.043f);
        V c=DARK_BACKGROUND*.8f+(r>0?reflection*.61f:sky)*F;
        return (c+CYAN*(pool*.042f+.012f*spot))*(.21f+.79f*sm(.47f,1.16f,dist));
    }
    float left=ground(x-.005f,z),right=ground(x+.005f,z);
    float back=ground(x,z-.005f),front=ground(x,z+.005f);
    V N=norm(v(left-right,.01f,back-front));
    float occ=0.f,sky=0.f;
    V dir=norm(v(-dxz,.01f,-dzz));
    for(int i=1;i<7;i++) {
        float step=.014f*i*i;
        float h=ground(x+dir[0]*step,z+dir[2]*step);
        occ=fmaxf(occ,(h-y)/step);
        sky+=sat((ground(x-dir[0]*step,z-dir[2]*step)-y)/step);
    }
    float visibility=sm(1.85f,.012f,occ);
    float ao=(1.f-.078f*sky)*(.41f+.59f*sm(-.003f,.026f,y));
    float shad=fabsf((x-.39f)-.98f*(z-6.42f));
    ao*=1.f-.94f*sm(.12f,.015f,shad)*sm(5.98f,6.34f,z)*sm(6.49f,6.35f,z);
    V c=LIGHTER_BACKGROUND*(.33f+.26f*N[1]);
    V L=norm(v(-dxz,1.74f-y,-dzz));
    V H=norm(L-eyeRay);
    float noH=sat(dot(N,H)),noV=sat(-dot(eyeRay,N)),noL=sat(dot(L,N));
    float D=.056f/(PI*sq(1.f-.944f*sq(noH)));
    float F=.061f+.939f*powf(1.f-sat(dot(-eyeRay,H)),5.f);
    float brdf=D*F/(4*(.15f+.85f*noL)*(.15f+.85f*noV));
    c+=mix(CYAN,ORANGE,.38f)*(pool*(.17f+brdf)*noL*visibility);
    c+=BLUE*(.024f*N[1]+.126f*powf(sat(refl(eyeRay,N)[2]),24.f));
    c+=ORANGE*(.018f*pool);
    c+=CYAN*((.009f+.074f*pool)*sq(1.f-noV)*(.51f+.49f*N[1]));
    c+=BLUE*(.042f*glint((y-.007f)*277.f)*(.45f+.55f*N[1]));
    c+=BRIGHT_BLUE*(.019f*gauss((x-.51f)*4.5f)*gauss((z-6.57f)*7.f)*sat(N[1]));
    return c*ao;
}

// A field of individual points, with diffraction on the brightest ones.
// Integrate the gaussian footprint over a pixel in the wider proofs too.
static V firmament(float x,float y,float band) {
    V c={0};
    for(int i=0;i<4;i++) {
        float g=i==0 ? 13.f : i==1 ? 39.f : i==2 ? 94.f : 172.f;
        float u=x*g+31*i,w=y*g;
        int a=floorf(u),b=floorf(w);
        float k=hash(a,b);
        if(k<(i==0?.76f:i==1?.67f-.22f*band:1.f-.031f-.73f*band)) continue;
        float dx=(fract(u)-.12f-.76f*hash(a+71,b))/g;
        float dy=(fract(w)-.12f-.76f*hash(a,b+1))/g;
        float size=(.00088f/(1.f+1.7f*i))*(.57f+.57f*k);
        float r=sq(size)+.14f*sq(pixel);
        float f=expf(-(dx*dx+dy*dy)/r)*sq(size)/r;
        if(i==0 && k>.87f) {
            f+=.11f*expf(-2.e5f*(dx*dx+dy*dy));
            f+=.26f*(gauss(dx*4320.f)*gauss(dy*281)+gauss(dy*4320.f)*gauss(dx*277));
        }
        c+=mix(BLUE,FOREGROUND,hash(a-524,b))*(f*sq(k)*(i==0?2.4f:.86f));
    }
    return c;
}
static V moon(float x,float y,V sky);
static V night(float x,float y) {
    float t=y-x*.57f-.614f;
    float u=x+y*.57f;
    float a=n2(u*6,t*9);
    float b=n2(25*u-7*t,15*t+4*u);
    float dust=gauss((t+.077f*(a-.5f)+.027f*(b-.5f))*11.4f);
    V c=DARKER_BACKGROUND*.9f+BLUE*(.008f*gauss(y*3.f)+.039f*sq(dust)*(.29f+1.08f*a*b));
    c+=BLUE*(.162f*gauss(y*6.1f));
    c+=CYAN*(.029f*gauss(y*13.f));
    c+=firmament(x,y,dust)*sm(.026f,.14f,y);
    c=moon(x,y,c);
    return c;
}
static V surveyor(float x,float y,V c,float d);
static V scene(float x,float y) {
    float den=.9904f-.1381f*y;
    float dx=x/den,dy=(.9904f*y+.1381f)/den;
    float d=0;
    V c=tower(dx,dy,eye,&d);
    if(d==0) {
        if(dy>-.11f) {
            c=night(dx,dy);
            if(dy<.24f) c=ridge(dx,dy,c);
        }
        if(dy<-.005f) {
            float range=0;
            V land=shore(dx,dy,&range);
            c=mix(c,land,sm(-.021f,-.101f,dy));
            d=range;
        } else d=1.e4f;
    }
    float offset=dx-tx/tz;
    float haze=gauss((dy+.07f)*9.f);
    float fog=sm(2.7f,19.f,d)*haze;
    float layer=dy+.055f+.014f*(n2(dx*5.1f,34.f)-.5f);
    float mist=gauss(layer*24.f)*sm(7.8f,16.f,d);
    c=mix(c,BLUE*.139f+ORANGE*(.035f*gauss(offset*4)),.46f*mist);
    c+=BLUE*(.048f*fog*(.72f+.38f*n2(dx*6,dy*55)));
    c+=CYAN*((.037f*gauss(offset*5.7f)*gauss((dy-.12f)*2.5f)
        +.053f*gauss(offset*2.5f)*haze)*sm(3,12,d));
    c+=BRIGHT_GREEN*(.031f*gauss((dy+.128f)*143.f)*gauss(offset*6.f));
    c=surveyor(dx,dy,c,d);
    return c;
}

// A sliver of ice reflected in the upper atmosphere. The crater rims
// perturb the normal on the sphere, including at the terminator.
static V moon(float x,float y,V sky) {
    float a=(x+.534f)/.071f,b=(y-.345f)/.069f;
    float r=sqrtf(a*a+b*b);
    V air=BLUE*(.063f*glint(r*.48f)+.064f*glint((r-1)*4.f)*sat(-a*.6f+b*.4f));
    if(r>=1.f) return sky+air;
    float z=sqrtf(fmaxf(0.f,1.f-r*r));
    float g=a+.12f*z,h=b-.087f*z;
    V n=v(a,b,z);
    for(int k=0;k<3;k++) {
        float scale=k==0?4.f:k==1?13.f:41.f;
        float u=g*scale+13.6f*k,w=h*scale;
        int i=floorf(u),j=floorf(w);
        float rad=hash(i,j+11)*.345f;
        float du=fract(u)-.365f-.27f*hash(i,j);
        float dv=fract(w)-.365f-.27f*hash(i+12,j);
        float d=sqrtf(du*du+dv*dv);
        float depth=gauss((d-rad)*31.f)-.62f*gauss((d-rad+.044f)*19.f);
        n+=v(du,dv,0)*(.78f*depth);
    }
    float sun=sat(dot(norm(n),v(-.564f,.362f,-.742f)));
    float plain=n2(8*g,8*h);
    float frost=.52f+.34f*plain+.14f*n2(35*h,35*g);
    V c=BLUE*(.009f+.011f*plain+.036f*sq(1-z)+.035f*fmaxf(0.f,.69f*(n[0]-a)+.78f*(n[1]-b)));
    c+=LIGHT_FOREGROUND*(2.52f*sun*frost);
    c+=BRIGHT_CYAN*(.27f*rim(r,1.f,.018f)*sat(-a+.64f*b));
    return c+air;
}

// Model the silhouette at the scale of a single visitor. Components are
// tapered capsules with rim light from the vault and cold light from above.
static float suit(float x,float y,float a,float b,float c,float d,float w,float r) {
    float u=x-a,v=y-b,k=c-a,l=d-b;
    float t=sat((u*k+v*l)/fmaxf(.000001f,k*k+l*l));
    return sqrtf(sq(u-t*k)+sq(v-t*l))-mix(w,r,t);
}
static V surveyor(float x,float y,V c,float d) {
    const float depth=6.42f;
    if(d<depth-.036f) return c;
    x=(x*depth-.39f)/.24f;
    y=(eye+y*depth-.154f)/.24f;
    if(fabsf(x)>.27f || y<-.03f || y>1.02f) return c;
    float suitD=suit(x,y,-.011f,.742f,-.018f,.482f,.116f,.081f);
    float rimD=0;
    for(int i=-1;i<=1;i+=2) {
        float knee=i*.066f+.017f;
        float boot=i*.091f;
        suitD=fminf(suitD,suit(x,y,i*.046f,.464f,knee,.26f,.053f,.041f));
        suitD=fminf(suitD,suit(x,y,knee,.26f,boot,.062f,.038f,.032f));
        suitD=fminf(suitD,suit(x,y,boot,.028f,boot+.04f,.019f,.035f,.023f));
        float wrist=.147f*i+.025f;
        suitD=fminf(suitD,suit(x,y,.098f*i,.733f,.147f*i,.61f,.044f,.033f));
        suitD=fminf(suitD,suit(x,y,.147f*i,.61f,wrist,.486f,.034f,.026f));
        suitD=fminf(suitD,suit(x,y,wrist,.48f,wrist,.443f,.026f,.019f));
    }
    float head=suit(x,y,.019f,.906f,.014f,.872f,.077f,.066f);
    float pack=fmaxf(fabsf(x+.044f)-.074f,fabsf(y-.666f)-.105f);
    rimD=fminf(head,fminf(suitD,pack));
    if(rimD>0) return c;
    V fabric=DARK_BACKGROUND+BLUE*(.006f+.017f*sat(.5f-x*3.f));
    fabric+=mix(BLUE,CYAN,sm(-.08f,.06f,x))*(.29f*rim(rimD,0,.014f));
    if(head<0) fabric+=CYAN*(.36f*sm(.03f,.066f,x)*gauss((y-.917f)*39));
    if(pack<0) {
        fabric=BACKGROUND+BLUE*(.064f*rim(pack,0,.012f));
        fabric+=FOREGROUND*(1.17f*strip(y-.728f,.007f)*strip(x+.048f,.042f));
    }
    return fabric;
}
