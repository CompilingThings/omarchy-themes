// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "profile.h"
#include <string.h>

static const float bankline=-.076f, fl=1.04f, eye=2.03f;
static const float sunx=.052f, suny=.247f;

static float bend(float z) {
    return 1.21f*sinf(.356f*z+1.56f)+1.67f*sinf(.213f*z-2.89f)+.076f*z;
}

// A joint separates the two closest blocks. The difference of squared
// distances is linear across the face, so broken edges can meet at angles.
typedef struct { float d, edge, seed; } Joint;
static Joint joints(float u,float t,int seed) {
    int x=(int)floorf(u), y=(int)floorf(t);
    float a=6.f, b=6.f, id=0;
    for (int j=y-1; j<=y+1; j++) for (int i=x-1; i<=x+1; i++) {
        float dx=i+.205f+.59f*hash(i+seed,j)-u;
        float dy=j+.205f+.59f*hash(j+35,i-seed)-t;
        float d=dx*dx+dy*dy;
        if (d<a) { b=a; a=d; id=hash(i+78,j+seed); }
        else b=fminf(d,b);
    }
    return (Joint){a,b-a,id};
}

// A thin overhang marks each place where the stream used to flow above
// the present gorge. Meltwater runs down the lip and freezes at night.
typedef struct { float z,span,h,reach,fall; int side; } Shelf;
static const Shelf ledges[]={
    {6.26f,2.43f,3.75f,.64f,1.94f,-1}, {9.14f,.82f,1.18f,.24f,.68f,-1},
    {12.77f,1.79f,4.82f,.54f,.87f,-1}, {16.72f,2.81f,2.83f,.61f,1.21f,-1},
    {6.47f,1.74f,2.05f,.42f,1.43f,1}, {8.31f,2.52f,4.55f,.77f,1.64f,1},
    {11.73f,1.86f,2.62f,.43f,.8f,1}, {19.3f,2.42f,6.87f,.79f,1.46f,1}
};
enum { SHELVES=sizeof(ledges)/sizeof(Shelf) };
static inline float lip_height(const Shelf *s,float z) {
    float u=z-s->z;
    float notch=sm(2.95f,1.8f,s->h);
    return s->h-(.14f+.154f*notch)*s->side*u+(.101f+.13f*notch)*sinf(z*3.26f)
        +.162f*(n2(z*2.67f,s->h)-.5f)+.032f*(n2(14*z,s->z)-.5f);
}
static inline float cornice(float h,float z,int side) {
    float lip=0;
    for(int i=side>0 ? 4:0;i<(side>0 ? SHELVES:4);i++){
        const Shelf *s=&ledges[i];
        float u=fabsf(z-s->z)/s->span;
        if(u>1 || fabsf(h-s->h)>2.f) continue;
        float y=h-lip_height(s,z);
        float shape=sm(1,.31f,u)*(.77f+.36f*n2(z*3.2f,s->h)+.065f*n2(z*18.4f,4));
        float round=.46f+.33f*n2(z*1.87f,s->h);
        float bead=.071f+.066f*n2(13.f*z,s->z);
        // Refrozen runoff makes a rounded apron below the shelf.
        lip+=bead*shape*sm(-.133f,-.019f,y)*sm(.23f,.05f,y);
        y+=sm(.06f,.38f,y)*(.057f*sinf(7*z)+.063f*n2(z*4.92f,5*h));
        lip+=s->reach*shape*(sm(-.16f,.049f,y)*sm(round,.048f,y)-.18f*sm(-.85f,-.25f,y)*sm(.0f,-.24f,y));
    }
    return lip;
}

// Frost collects where runoff has frozen into a rounded lip.
static float rime(float h,float z,int side) {
    float snow=0;
    for(int i=side>0 ? 4:0;i<(side>0 ? SHELVES:4);i++) {
        const Shelf *s=&ledges[i];
        float u=fabsf(z-s->z)/s->span;
        if(u>1 || fabsf(h-s->h)>2.f) continue;
        float y=h-lip_height(s,z);
        float depth=.109f+.114f*n2(z*9.4f,3.f*h);
        snow+=sm(1,.7f,u)*sm(-.12f,-.01f,y)*sm(depth+.18f,depth,y);
    }
    return snow;
}
// A glacier splits into leaning slabs as it rounds each bend. Compressed
// snow bends with the flow, but the polished faces cut across the layers.
static float layer(float h,float z) {
    return h+.33f*sinf(z*.46f+.23f*h)+.39f*n2(.19f*z,.41f*h)
            +.063f*n2(.78f*z,.57f*h);
}
static float shear(float z,float h) {
    return z+.094f*h+.24f*sinf(z*.74f+.39f*h)+.065f*n2(z*1.9f,h*1.6f);
}
static float glacier(float h,float z,int side) {
    float a=z+31.26f*side, b=layer(h,a);
    float u=shear(a,h);
    float bulge=n2(.29f*a+.064f*h,.141f*h+3.2f);
    Joint slab=joints(.61f*u,.148f*h+.041f*a,38);
    Joint blade=joints(1.39f*(u-.212f*h),.24f*h-.043f*a,53);
    float thick=sm(.05f,.26f,slab.edge);
    float ridge=mix(.42f,sm(.12f,.68f,slab.seed),sm(.0f,.12f,slab.edge));
    float cap=7.66f+2.61f*sinf(a*.35f)+3.76f*bulge+
              2.62f*slab.seed*thick+.64f*sm(0,.27f,blade.edge);
    float above=fmaxf(h-cap,0.f);
    if(above>0) {
        float carved=fbm(z*.91f+.36f*a,h*.78f,4);
        above+=sm(0,.76f,above)*(carved-.5f)*1.11f;
    }
    float width=3.57f+.114f*h+.79f*n2(.19f*a,9.2f)+1.89f*(bulge-.5f);
    width+=above*above*1.39f;
    width+=.41f*sm(.27f,.012f,slab.edge)+thick*((slab.seed-.5f)*.63f+.31f*slab.d);
    width+=ridge*(.14f*sm(.24f,.01f,blade.edge)+.19f*sm(.08f,.33f,blade.edge)*(blade.seed-.5f));
    // Smooth facets meet at bevels where the flow has rounded their edges.
    float flute=sinf(5.7f*u-1.45f*h+2.38f*n2(.31f*b,a*2.2f));
    width+=.14f*(n2(2.7f*u+.16f*h,.48f*h)-.5f)+.063f*sqrtf(sq(flute)+.035f);
    width-=.35f*sm(.73f,0,h);
    width+=.15f*sm(.23f,.74f,n2(.33f*a,1.31f*b))+.055f*n2(.81f*a,3*b);
    float glaze=sm(.16f,.88f,n2(.41f*u,.73f*h)+.24f*mix(.5f,blade.seed,sm(.0f,.074f,blade.edge)));
    width+=.036f*fbm(2.1f*u,6.76f*b,3)+(.007f+.029f*glaze)*n2(9.4f*u,2.13f*h);
    width+=.041f*fbm(3.7f*u-1.32f*h,.92f*h,3)*glaze;
    width+=.009f*fbm(17.4f*u,11.6f*h,3)*(.26f+.74f*glaze);
    float polish=u*4.37f+h*.60f+n2(.91f*u,.75f*h);
    width+=.0039f*n2(8.14f*polish,h*3.82f);
    width-=cornice(h,z,side);
    return width+side*bend(z);
}

// Light loses more red than blue as it traverses successive depths of
// compressed ice. Normalise the stock cyan and muted blue at their peaks.
static V deep_ice, thin_ice, pale_ice;
static void absorption(void) {
    V tint=linear(CYAN), cold=linear(MUTED);
    tint/=tint[2];
    cold/=cold[2];
    V layer=tint*tint*tint;
    deep_ice=mix(cold*layer*layer,cold,.19f);
    thin_ice=mix(layer*layer,layer,.21f);
    pale_ice=layer;
}

// Continue the cliffs below the ice for the river reflection.
static float west_bank(float p,float z) { return -glacier(fabsf(p+eye),z,-1); }
static float east_bank(float p,float z) { return -glacier(fabsf(p+eye),z, 1); }

// Cache the shape of the two walls for visibility queries. For each point,
// measure how much of eight vertical arcs of skylight the surrounding ice
// can see. The two other channels describe how far light travels in the ice.
static int scale, width, height, low;
static float *relief[2];
static V *exposure[2], *aperture;
static float *shore[2], *apron[2];
static inline V bilerp(V *field,float z,float h) {
    int i=(int)z, j=(int)h;
    V *p=field+j*width+i;
    return mix(mix(p[0],p[1],z-i),mix(p[width],p[width+1],z-i),h-j);
}

static float coast(int k,float z) {
    float s=fminf(z*scale*8.f,(width-1)*8.f);
    int i=(int)s;
    return mix(shore[k][i],shore[k][i+1],s-i);
}

static float bank(float u,float z) {
    float t=fminf(z*scale,width-2);
    int i=(int)t;
    float r=mix(apron[1][i],apron[1][i+1],t-i)-u;
    float l=mix(apron[0][i],apron[0][i+1],t-i)+u;
    return fminf(r,l);
}

static float edge_of_ice(float u,float z) {
    return fminf(coast(1,z)-u,coast(0,z)+u);
}

// In sunlight coordinates the banks form two running horizons. Sweep
// backwards from the mouth with a ray from each side of the solar disc.
static V window(float h,float z) {
    float t=(h-z*(suny-bankline)/fl)*scale+low;
    if (t>height+low-2 || t<0 || z*scale>width-2) return (V){-80,-80,80,80};
    return bilerp(aperture,z*scale,t);
}

static inline float sunlight(V w,float x) {
    return sm(w[0]-.003f,w[1]+.003f,x)*sm(w[3]+.003f,w[2]-.003f,x);
}

static void trace_cliffs(void) {
    scale=pixel<.001f ? 64 : 28;
    width=scale*66; height=scale*18; low=scale*18;
    for (int k=0; k<=1; k++) {
        relief[k]=malloc((size_t)width*height*sizeof(float));
        exposure[k]=malloc((size_t)width*height*sizeof(V));
        shore[k]=malloc((size_t)width*8*sizeof(float));
        #pragma omp parallel for
        for (int i=0; i<width*8; i++) shore[k][i]=glacier(0,i/(8.f*scale),2*k-1);
        // Wind fills the small breaks in the toe with snow.
        apron[k]=malloc((size_t)width*sizeof(float));
        for (int i=0; i<width; i++) {
            float sum=0, mass=0;
            for (int j=-scale; j<=scale; j++) {
                float w=expf(-3.5f*sq((float)j/scale));
                sum+=w*coast(k,fmaxf(0,(i+j)/(float)scale));
                mass+=w;
            }
            apron[k][i]=sum/mass;
        }
        #pragma omp parallel for
        for (int j=0; j<height; j++) for (int i=0; i<width; i++)
            relief[k][j*width+i]=glacier((float)j/scale,(float)i/scale,2*k-1);
    }
    aperture=malloc((size_t)width*(height+low)*sizeof(V));
    #pragma omp parallel for
    for (int j=0; j<height+low; j++) {
        V horizon={-80,-80,80,80};
        for (int i=width-1; i>=0; i--) {
            float h=j-low+i*(suny-bankline)/fl;
            if (h>=0 && h<height-1) {
                int k=(int)h, at=k*width+i;
                float l=-mix(relief[0][at],relief[0][at+width],h-k);
                float r= mix(relief[1][at],relief[1][at+width],h-k);
                horizon[0]=fmaxf(l,horizon[0]);
                horizon[1]=fmaxf(l,horizon[1]);
                horizon[2]=fminf(r,horizon[2]);
                horizon[3]=fminf(r,horizon[3]);
            }
            aperture[j*width+i]=horizon;
            float a=(sunx+.021f)/(fl*scale), b=(sunx-.021f)/(fl*scale);
            horizon-=(V){a,b,a,b};
        }
    }

    for (int k=0; k<=1; k++) {
        const int side=2*k-1;
        float *map=relief[k];
        #pragma omp parallel for
        for (int j=0; j<height; j++) for (int i=0; i<width; i++) {
            float h=(float)j/scale, z=(float)i/scale, s=map[j*width+i];
            float light=0.f;
            for (int a=-1; a<=1; a++) for (int b=-1; b<=1; b++) {
                if (!a && !b) continue;
                float slope=-3.f;
                for (int t=1; t<scale*4; t*=3) {
                    int u=i+t*a, w=j+t*b;
                    if (u<0 || u>=width || w<0 || w>=height) break;
                    slope=fmaxf(slope,(s-map[w*width+u])*scale/t);
                }
                light+=1.f-slope/sqrtf(a*a+b*b+sq(slope));
            }
            float ao=sm(.09f,1.35f,.125f*light);
            V w=window(h+.03f,z+.114f);
            float x=side*s+.114f*sunx/fl;
            float clear=sunlight(w,x-.012f*side);
            float cover=fmaxf(0,fmaxf(w[0]-x,x-w[3]));
            float blue=expf(-1.27f*cover);
            // Measure the depth of the ice behind this point. A fracture
            // can expose a back face to sunlight just below a dark rim.
            float distance=0, lost=0;
            for(int r=1; r<=16; r++) {
                float step=.061f*r+.0084f*sq(r);
                int u=i+(int)(step*scale), q=j+(int)(step*.71f*scale);
                if(u>=width || q>=height) break;
                float ice=sm(-.17f,.31f,s-map[q*width+u]+step*.21f);
                distance+=ice*(step-lost);
                lost=step;
            }
            exposure[k][j*width+i]=(V){ao,clear,blue,expf(-1.22f*distance)};
        }
        free(relief[k]);
    }
}

// A perspective volume integrates extinction and sunlit ice mist along
// each ray. The base of the canyon contains a denser layer of drift.
enum { FW=448, FH=252, FD=56 };
static V fog[FD][FH+1][FW+1];
static void scatter_air(void) {
    #pragma omp parallel for
    for (int j=0; j<=FH; j++) for (int i=0; i<=FW; i++) {
        float u=(i-FW*.5f)/(FH*fl), t=(.5f-bankline-j/(float)FH)/fl;
        float trans=1, ray=0, drift=0;
        for (int k=0; k<FD; k++) {
            float z=.024f*sq(k), dz=.024f*(2*k-1), x=z*u, h=fmaxf(0,eye+t*z);
            if (k) {
                float sky=sunlight(window(h,z),x);
                float field=n3(v(x*.52f,h*.96f,z*.43f));
                float dust=expf(-1.8f*h)*(.19f+.88f*field);
                float tau=dz*(.002f+sm(3.5f,12.f,z)*(.013f+.011f*field+.064f*dust));
                float scatter=trans*(1.f-expf(-tau));
                ray+=scatter*sky;
                drift+=scatter*dust;
                trans-=scatter;
            }
            fog[k][j][i]=v(trans,ray,drift);
        }
    }
    free(aperture);
}

static V atmosphere(V light,float x,float y,float z) {
    float a=(x*FH+FW*.5f), b=(.5f-y)*FH;
    float t=fminf(FD-1.001f,sqrtf(z/.024f));
    int i=(int)fminf(FW-1,a), j=(int)fminf(FH-1,b), k=(int)t;
    V pair[2];
    for (int p=0;p<2;p++) {
        V (*f)[FW+1]=fog[k+p];
        pair[p]=mix(mix(f[j][i],f[j][i+1],a-i),mix(f[j+1][i],f[j+1][i+1],a-i),b-j);
    }
    V air=mix(pair[0],pair[1],t-k);
    float r=hypotf(x-sunx,y-suny);
    V mist=mix(pale_ice,linear(BRIGHT_BLUE),.29f+.31f*expf(-3.f*r));
    mist*=.23f+.41f*sm(0.f,54.f,z);
    V shafts=mix(linear(BRIGHT_BLUE),linear(FOREGROUND),.48f);
    V c=light*air[0]+mist*(1.f-air[0]);
    c+=shafts*((.12f+.76f*expf(-6.8f*r))*air[1]+.33f*expf(-16.f*r));
    return c+linear(CYAN)*(.15f*air[2]);
}

// Calved blocks lie on a fan of snow. The intersection of several planes
// gives each chunk a chipped edge, a bevel and a different inclination.
static float shard(float u,float z) {
    int i=(int)floorf(u), j=(int)floorf(z);
    float seed=hash(i,j);
    float dx=u-i-.5f, dz=z-j-.5f;
    float a=.57f*hash(i+35,j+1)-.29f, b=.57f*hash(i,j+321)-.29f;
    float rx=.33f+.16f*hash(i+4,j+8), rz=.29f+.19f*hash(i+23,j-19);
    float bevel=.44f+.31f*hash(i+27,j+23);
    float lip=fminf(rx-fabsf(dx),rz-fabsf(dz));
    lip=fminf(lip,.67f*(bevel-fabsf(dx+dz)));
    lip=fminf(lip,.74f*(.57f-.26f*a-fabsf(dx-dz)));
    float top=.127f+.18f*hash(i+56,j+38)+a*dx+b*dz;
    top=fminf(top,.27f-.85f*b*dx+.83f*a*dz);
    top=fminf(top,.089f+.96f*lip);
    return fmaxf(0.f,fminf(top,4.2f*lip))*sq(seed);
}

static float drift(float u,float z) {
    float e=bank(u,z);
    if (e>2.24f || e<-.6f) return -eye-.14f;
    float g=n2(u*1.7f,z*1.7f);
    float big=shard(1.2f*u+.62f*z,1.2f*z-.62f*u);
    float small=shard(4.1f*u-1.33f*z,4.1f*z+1.33f*u);
    float base=.18f*expf(-fmaxf(0,e)*1.84f)*(.58f+.86f*g);
    float rubble=fmaxf(.92f*big,.49f*small);
    rubble=fmaxf(rubble,.166f*shard(11.f*u,11.f*z));
    rubble+=.006f*fbm(u*59.f,z*59.f,3);
    float snow=.084f*(fbm(2.9f*u,3.2f*z,5)-.5f);
    return -eye-.052f+sm(-.6f,-.23f,e)*(base+sm(2.24f,0,e)*(rubble+snow+.077f*g));
}

// The last two ridges are height fields viewed through a very narrow
// opening. Store their elevations along camera slices. The ray interpolates
// the two slopes at the first crossing, even on the edge of a snow cornice.
enum { RIDGE_W=1920, RIDGE_D=442 };
static float peaks[2][RIDGE_D][RIDGE_W+1];
static void mountain_range(void) {
    #pragma omp parallel for collapse(2)
    for (int k=0; k<2; k++) for (int j=0; j<RIDGE_D; j++) {
        float t=j/(RIDGE_D-1.f);
        for (int i=0; i<=RIDGE_W; i++) {
            float x=i/(float)RIDGE_W-.5f;
            float u=16.f*x+k*16.81f, w=2.6f*t+8.35f*k;
            float a=u+.22f*fbm(u*1.2f,w*.8f,5);
            float b=w+.23f*fbm(u+8.1f,w*1.34f,5);
            float sum=0.f, amplitude=.047f, weight=1.f;
            for (int s=0; s<7; s++) {
                float fold=2.f*n2(a,b)-1.f;
                float ridge=1.035f-sqrtf(sq(fold)+.0064f);
                sum+=amplitude*sq(ridge)*weight;
                weight=.51f+.49f*ridge;
                float q=1.81f*a-1.05f*b;
                b=1.05f*a+1.81f*b;
                a=q;
                amplitude*=.455f;
            }
            peaks[k][j][i]=.101f-.041f*k-.61f*sq(t-.56f)+sum;
        }
    }
}

static V ranges(float x,float base,V sky,V air) {
    if (base>.234f || fabsf(x)>.49f) return sky;
    float u=(x+.5f)*RIDGE_W;
    int i=(int)u;
    for (int k=1; k>=0; k--) {
        float prev=-1.f;
        for (int j=0; j<RIDGE_D; j++) {
            float *row=peaks[k][j]+i;
            float e=mix(row[0],row[1],u-i);
            if (e<base || !j) { prev=e; continue; }
            float *last=peaks[k][j-1]+i;
            float t=sat((base-prev)/fmaxf(e-prev,1.e-6f));
            float dx=RIDGE_W*mix(last[1]-last[0],row[1]-row[0],t);
            float dz=(e-prev)*RIDGE_D/.264f;
            V normal=norm(v(-dx,1.f,-dz));
            float diffuse=sat(.12f+.88f*dot(normal,norm(v(.64f,.67f,.15f))));
            float skyLight=.42f+.34f*normal[1]+.24f*normal[0];
            float snow=sm(.17f,.7f,normal[1]);
            V rock=mix(linear(MUTED)*.36f,linear(CYAN)*.81f,.74f*snow+.26f*diffuse);
            V colour=rock+linear(BRIGHT_BLUE)*(.27f*diffuse+.23f*skyLight);
            return mix(air,colour,(.19f+.17f*k)*sm(.021f,.132f,base));
        }
    }
    return sky;
}

static void freeze_drips(void);
static Hit *scree;
static int *offsets;
static void setup(void) {
    absorption();
    freeze_drips();
    mountain_range();
    trace_cliffs();
    scatter_air();
    float detail=fminf(5120.f,2.5f/pixel);
    project(drift,2.7f,40.f,detail,0,bankline,fl);
    // Compact the narrow strips of rubble in place. Most of the image has
    // no foreground blocks, so we need only one large visibility buffer.
    offsets=calloc((size_t)columns*rows,sizeof(int));
    int count=1;
    for (int j=rows/2; j<rows; j++) for (int i=0; i<columns; i++) {
        int p=j*columns+i;
        for (int s=0; s<samples; s++) {
            float z=surface[p*samples+s].z;
            if (z && eye+z*((rows/2-j-sample_y(s))*pixel-bankline)/fl>0) {
                offsets[p]=count;
                memcpy(surface+count,surface+p*samples,sizeof(Hit)*samples);
                count+=samples;
                break;
            }
        }
    }
    scree=realloc(surface,(size_t)count*sizeof(Hit));
    surface=NULL;
    detail=fminf(8100.f,3.75f/pixel);
    project(west_bank,1.6f,84.f,detail,-1,bankline,fl);
    project(east_bank,1.6f,84.f,detail, 1,bankline,fl);
}

static V ice_sky(float x,float y) {
    float r=hypotf(x-sunx,y-suny), a=sm(.56f,.02f,y);
    float cloud=fbm(x*5.f+9.f,15.f*y,8);
    float streak=fbm(x*7.f,36.f*y+cloud*2.f,7);
    float veil=sm(.32f,.81f,.5f*cloud+.5f*streak);
    V c=mix(linear(BACKGROUND),linear(BLUE),.39f*sq(a));
    c+=linear(2.5f*stars(x+93.4f,y))*sm(.16f,.46f,y)*(1.f-.86f*veil);
    c+=linear(CYAN)*((.029f+.148f*a)*sq(veil));
    c+=linear(BRIGHT_BLUE)*(.072f*expf(-56.f*fabsf(r-.122f))*(.32f+.68f*veil));
    c+=linear(BRIGHT_BLUE)*(.19f*expf(-7.f*r))+linear(MAGENTA)*(.43f*expf(-11.f*r));
    c+=linear(FOREGROUND)*(.78f*expf(-23.f*r)+.21f*expf(-140.f*fabsf(r-.016f)));
    c+=linear(BRIGHT_YELLOW)*(8.f*sm(.016f,.0153f,r));
    float base=y-bankline;
    V air=linear(BRIGHT_BLUE)*.56f;
    c=ranges(x,base,c,air);
    return mix(c,air,sm(.139f,.001f,base));
}

// Ice reflects at grazing angles. The rougher, windblown crust spreads
// that highlight over a broader cone than the exposed vitreous blue beds.
static float fresnel(float cosTheta) {
    float g=1.f-sat(cosTheta);
    return .019f+.981f*g*sq(sq(g));
}

// Index narrow tapers by their projected bounds. Each test cuts across
// the taper at the eye ray's height, then corrects for the front radius.
typedef struct { float x,h,z,r,l,turn,seed; } Taper;
enum { TILES=180, ACROSS=320 };
typedef struct { unsigned count; unsigned short ids[80]; } Tapers;
static Taper drops[2048];
static Tapers frost_cells[TILES][ACROSS];
static void freeze_drips(void) {
    int id=0;
    for(int i=0;i<SHELVES;i++) {
        const Shelf *s=&ledges[i];
        float z=s->z-.87f*s->span;
        for(int j=i*211;z<s->z+.86f*s->span;j++) {
            float u=z-s->z;
            float growth=sm(.23f,.83f,n2(4.8f*z,s->h));
            float plume=sm(.21f,.74f,n2(.94f*z,22.31f*s->h));
            float stream=.15f+.85f*sm(.91f,.58f,fabsf(u)/s->span)*(.26f+.31f*growth+.43f*plume);
            float l=s->fall*stream*(.26f+.88f*hash(j,33));
            float r=(.012f+.071f*sqrtf(l))*(.54f+.81f*hash(j+54,1));
            float h=lip_height(s,z)+.069f;
            float x=s->side*(glacier(h-.018f,z,s->side)+r*(.46f*hash(94,j)+.21f));
            float turn=.061f*(hash(65,j)-.5f);
            if(l>.135f && id<2048) {
                drops[id]=(Taper){x,h,z,r,l,turn,TAU*hash(j,56)};
                float left=(x*fl/z)*TILES+ACROSS*.5f;
                float pad=(2.83f*r+.025f*l)*TILES*fl/z;
                float high=(.5f-bankline-(h-eye)*fl/z)*TILES;
                float low=high+TILES*fl*l/z;
                int x0=fmaxf(0,left-pad), x1=fminf(ACROSS-1,left+pad);
                int y0=fmaxf(0,high-pad),y1=fminf(TILES-1,low+pad);
                for(int q=y0;q<=y1;q++) for(int a=x0;a<=x1;a++){
                    Tapers *cell=&frost_cells[q][a];
                    if(cell->count<80) cell->ids[cell->count++]=id;
                }
                id++;
            }
            z+=r*(.84f+1.87f*hash(j,87));
        }
    }
}
static V wall(Hit bank,float x,float y,float altitude);

// A refracted ray leaving an icicle sees the coloured walls around it.
// Reuse the visible cliff field to sample that part of the environment.
static V transmitted(float x,float y) {
    x=fminf(.887f,fmaxf(-.887f,x));
    y=fminf(.498f,fmaxf(-.498f,y));
    Hit ray=*lookup(x,y);
    float h=eye+fabsf(ray.z)*(y-bankline)/fl;
    if(ray.z && h>0) return wall(ray,x,y,h);
    if(y>bankline) return ice_sky(x,y);
    return deep_ice*.12f+thin_ice*.12f;
}

static inline int drip(float x,float y,float limit,V *out) {
    Tapers *cell=&frost_cells[(int)((.5f-y)*TILES)][(int)(x*TILES+ACROSS*.5f)];
    float best=limit, axis=0, fraction=0, phase=0, distance=0;
    float sx=x/fl,sy=(y-bankline)/fl;
    float inv=1.f/sqrtf(1.f+sx*sx);
    for(unsigned k=0;k<cell->count;k++) {
        Taper d=drops[cell->ids[k]];
        float offset=(d.x-d.z*sx)*inv;
        if(fabsf(offset)>d.r*1.55f+.036f*d.l || d.z-d.r*1.55f>=best) continue;
        float z=d.z+sx*offset*inv, hit=limit;
        float eta=0, n=0;
        for(int t=0;t<3;t++) {
            eta=(d.h-eye-sy*z)/d.l;
            if(eta<-.041f || eta>1.012f) break;
            float w=eta*d.l;
            float radius=d.r*(.067f+.76f*(1-eta)+.45f*expf(-8*eta)+.068f*expf(-sq(69*(eta-.976f))));
            float scallop=n2(w*18.f,d.seed+7.f);
            float rib=n2(w*60.f,3.56f*d.seed+7.4f);
            radius*=fmaxf(.001f,sqrtf(sm(1.f,1.f-.106f*d.r/d.l,eta)));
            radius*=.24f+.76f*sm(-.003f,.49f*d.r,w);
            radius*=.89f+.054f*scallop+.033f*rib+.123f*n2(5*eta,1.7f*d.seed);
            float a=offset+w*d.turn+d.r*(.097f*sinf(6*eta+d.seed)+.056f*(scallop-.5f));
            n=-a/radius;
            if(fabsf(n)>1) break;
            hit=d.z+(sx*a-sqrtf(radius*radius-a*a))*inv;
            z=hit;
        }
        if(hit<best && fabsf(n)<=1.f && eta>=0.f && eta<1.f) {
            best=hit;
            fraction=eta;
            axis=n;
            phase=d.seed;
            distance=eta*d.l;
        }
    }
    if(best>=limit) return 0;
    float t=fraction, w=distance;
    float fill=n2(3.12f*axis+24.f*phase,w*10.56f);
    float glaze=fbm(axis*3.f+phase,17*w,4);
    float flute=n2(17.2f*axis+phase,4.3f*w+phase);
    float ripple=n2(axis*.98f+.98f*phase,69*w);
    float a=axis+.115f*(fill-.5f)+.164f*(glaze-.5f)+.071f*(flute-.5f);
    float fres=fresnel(sqrtf(sat(1-sq(a))));
    // The two faces of a cylinder turn the ray through twice the
    // difference between incidence and refraction angles.
    float deviation=2.f*(asinf(fminf(.997f,fmaxf(-.997f,a)))-asinf(a/1.31f));
    float dx=sinf(deviation)*(.19f+.096f*fill);
    float dy=.024f+.08f*(ripple-.5f)+.106f*(glaze-.5f);
    V refraction=transmitted(x-dx,y+dy);
    float shell=sm(.13f,.99f,fabsf(a));
    float air=n2(7.1f*a+phase,39*w);
    float dust=sm(.74f,.89f,air)*sm(.36f,.74f,glaze);
    float glint=sm(.21f,.024f,fabsf(a+.71f+.15f*cosf(phase)));
    glint+=.61f*sm(.10f,.024f,fabsf(a-.21f+.24f*sinf(phase)));
    glint*=.24f+.91f*sm(.34f,.69f,.39f*flute+.43f*ripple+.18f*glaze);
    float wave=sm(.58f,.84f,.64f*flute+.36f*glaze);
    float tip=sm(.87f,1,t);
    V c=refraction*(.39f+.41f*glaze)+deep_ice*(.032f+.067f*shell);
    c+=pale_ice*(.029f+.13f*shell+.21f*wave+.069f*fill);
    c+=linear(BRIGHT_CYAN)*(.81f*glint+.38f*fres+.63f*tip+.23f*dust);
    c*=(.76f+.23f*sm(.06f,.47f,t))*(.94f+.16f*cosf(phase));
    c=atmosphere(c,x,y,best);
    float joint=sm(.019f,.111f+.018f*fill,w)*sm(0,.23f,t);
    if(joint<1.f) c=mix(transmitted(x,y),c,joint);
    *out=c;
    return 1;
}

// Blue light passes through thin parts of the glacier. Bubbles scatter
// it back out of the aged layers, seen at different depths by refraction.
static V wall(Hit bank,float x,float y,float altitude) {
    int side=bank.z<0?-1:1;
    float z=fabsf(bank.z), h=fabsf(altitude), a=z+31.26f*side;
    V p=v(x*z/fl,h,z);
    V light=bilerp(exposure[side>0],fminf(z*scale,width-2),fminf(h*scale,height-2));
    float ao=light[0],sun=light[1],through=light[2],thin=light[3];
    float flip=altitude<0 ? -1.f : 1.f;
    V N=norm(v(-side,-bank.du*flip,-bank.dz));
    V E=norm(v(-x,(bankline-y)*flip,-fl));
    V L=norm(v(sunx,suny-bankline,fl));
    float u=shear(a,h);
    Joint slab=joints(.61f*u,.148f*h+.041f*a,38);
    Joint blade=joints(1.39f*(u-.212f*h),.24f*h-.043f*a,53);
    float crevice=sm(.212f,.008f,slab.edge);
    float lip=sm(.11f,.012f,fabsf(slab.edge-.121f));
    float core=sm(.19f,.01f,blade.edge);
    float cusp=sm(.072f,.002f,fabsf(blade.edge-.116f));
    float depth=n3(p*.65f+v(7.81f,4.91f,-.45f));
    float frost=fbm3(p*9.6f,4);
    float facet=n3(p*38.f);
    float polished=sm(.17f,.78f,.35f*slab.seed+.36f*depth+.29f*blade.seed);
    float cosIn=sat(dot(N,E));
    V R=refl(-E,N);
    float eta=1.f/1.31f;
    V T=-eta*E+(eta*cosIn-sqrtf(1.f-eta*eta*(1.f-sq(cosIn))))*N;
    float fall=(.72f*thin+.24f*through);
    float crown=sm(.05f,7.9f,h);
    float diffuse=(.42f+.58f*crown)*(.33f+.67f*ao);
    float spread=sm(.36f,.94f,thin+.37f*ao);
    float lightpath=.051f+.31f*fall+.12f*spread+.12f*through;
    float scattering=(.39f+.61f*depth)*(.32f+.68f*ao);
    // Walls of the deeper clefts are lit by an exposed sheet behind them.
    float slit=sm(.08f,.0f,blade.edge)*sm(.17f,.71f,slab.seed);
    V c=linear(BACKGROUND)*.81f;
    c+=deep_ice*(.036f+scattering*lightpath+.044f*crown);
    c+=thin_ice*(.13f*fall*ao+.082f*spread)*(.37f+.63f*depth);
    c+=thin_ice*((.21f*lip+.066f*cusp+.13f*slit)*(.22f+.78f*ao)+.37f*crevice*(.13f+depth));
    c+=pale_ice*(.048f*slit+.16f*sq(crevice)*depth+.13f*sun*sat(dot(N,L)));
    c*=1.f-.45f*core*(1-slit);

    float b=layer(h,a)+.045f*p[0]+.031f*(frost-.5f);
    b+=.29f*sm(.03f,.34f,slab.edge)*(slab.seed-.5f)+.092f*n3(.74f*p);
    b+=.17f*sm(.075f,.26f,blade.edge)*(blade.seed-.5f);
    float strata=0, milk=0;
    for(int i=0;i<3;i++) {
        float d=(.011f+.117f*i*i)*(1.26f-.58f*depth);
        V q=p+d*T;
        float l=b+(q[1]-h)+.096f*(q[2]-z)+.092f*slab.seed;
        float mass=n2(.31f*a,.98f*l);
        float seam=n2(.94f*a,8.83f*l+1.73f*mass);
        float bands=n2(1.57f*a,31.7f*l+1.97f*mass);
        float line=sm(.61f,.85f,bands)*sm(.25f,.76f,seam);
        float score=sm(.728f,.861f,seam+.093f*(bands-.5f));
        strata+=(.113f*line+.083f*score)*(.49f+.73f*d);
        milk+=sm(.51f,.86f,mass*.52f+seam*.31f+.17f*bands)*(.145f-.037f*i);
    }
    float crystals=sm(.54f,.78f,.6f*facet+.4f*n3(p*115.f));
    float age=sm(.23f,.76f,depth*.54f+.23f*slab.seed+.23f*frost);
    float air=(strata*(.63f+crystals)+milk)*(.12f+.88f*age);
    c+=mix(pale_ice,linear(BRIGHT_CYAN),.33f)*air*(.46f+.82f*diffuse);
    float inside=n3(p*57.f+T*3.9f);
    float vesicle=sm(.75f,.89f,inside)*(1-.59f*sm(.86f,.94f,inside));
    c+=linear(BRIGHT_CYAN)*vesicle*sm(.043f,.18f,air)*.13f;

    // Tilted glass seams and hairline cracks catch light below the skin.
    V q=p+T*(.055f+.096f*depth);
    float t=q[2]+.44f*q[0]+.144f*q[1]+.022f*(frost-.5f);
    Joint split=joints(.99f*t,.33f*q[1]-.16f*q[0],-5);
    float fault=sm(.015f,.0f,split.edge)*sm(.27f,.69f,depth);
    float edge=sm(.0041f,.0003f,fabsf(split.edge-.014f))*split.seed*sm(.43f,.7f,frost);
    c*=1-.33f*fault;
    c+=linear(BRIGHT_CYAN)*edge*(.13f*polished+.061f*age);

    // The reflected sky is cut by the opposite lips of the gorge. A long
    // slit in the reflection marks the gap above the illuminated river.
    float sky=R[1]-.52f*fabsf(R[0])+.153f*R[2]+.098f*crown;
    float width=.16f+.267f*(1-polished);
    float overhead=sm(.106f-width,.106f+width,sky);
    float opening=sm(.65f,.99f,R[2])*(.46f+.54f*overhead);
    float streak=sm(width+.036f,0.f,fabsf(sky-.118f));
    V dome=linear(BRIGHT_BLUE)*(.09f+.62f*overhead+.54f*opening);
    dome+=linear(BRIGHT_CYAN)*(.38f*streak+.19f*sq(overhead));
    float rim=fresnel(cosIn)*(1.f-.42f*sm(17.f,31.f,z));
    c=mix(c,dome*(.42f+.94f*ao),rim*(.62f+.38f*polished));
    float spec=sat(dot(R,L));
    float sheen=powf(spec,54.f+91.f*polished)+4.f*powf(spec,370.f+840.f*polished);
    c+=linear(FOREGROUND)*(.62f*sun*sheen);
    c+=linear(BRIGHT_CYAN)*(.049f*sq(streak)*polished+.062f*sq(overhead)*sq(ao));
    float iridescence=(.18f+.83f*polished)*(.33f+.67f*ao);
    c+=linear(BRIGHT_BLUE)*(.041f+.19f*sq(fall)+.06f*overhead)*iridescence;
    // Finer melt flutes reflect the same narrow slit of light.
    float flute=.057f*n3(p*v(12.f,2.f,23.f));
    float slip=n3((p+flute)*v(42.f,3.7f,32.f));
    float etch=sm(.69f,.92f,slip)*sm(.26f,.68f,facet+.27f*frost);
    c+=linear(BRIGHT_CYAN)*(.081f*etch+.074f*sq(frost))*sq(overhead);
    c*=.88f+.20f*frost-.08f*depth;
    c+=pale_ice*(.034f+.072f*fall)*sm(.17f,.77f,frost+.34f*depth);
    // Powder settles on upward-facing ledges. Below a ledge the vertical
    // icicles and the dark overhang remain clear.
    float grain=n3(p*157.f);
    float slope=N[1]+.25f*(frost-.5f)+.087f*(facet-.5f)+.051f*(grain-.5f);
    float crest=rime(h,z,side);
    float powder=sm(.47f,.84f,slope+.48f*crest);
    float snow=fmaxf(powder,.58f*crest*sm(.15f,.72f,.61f*frost+.39f*facet));
    float lea=sm(.36f,.61f,slope)*sm(.43f,.72f,frost*.69f+facet*.31f);
    V snowLight=mix(pale_ice,linear(BRIGHT_CYAN),.14f+.59f*ao)*
        ((.31f+.78f*diffuse+.39f*sun)*(.68f+.32f*ao)*(.74f+.29f*grain+.24f*facet));
    float high=sm(.16f,1.f,h+.12f*(frost-.5f));
    c=mix(c,snowLight,sat(snow+.48f*lea)*(.093f+.91f*high)*(1-.72f*sm(18,32,z)));
    c+=thin_ice*((1.f-high)*(.08f*sq(overhead)+.04f*fall));
    c*=1.f-.25f*expf(-4*h);
    return atmosphere(c,x,y,z);
}

static V floor_ice(float x,float y);

static V blocks(Hit rubble,float x,float y,float h) {
    float z=rubble.z, u=x*z/fl;
    V N=norm(v(-rubble.du,1.f,-rubble.dz));
    float edge=edge_of_ice(u,z);
    float shade=0;
    for (int a=-1; a<=1; a++) for (int b=-1; b<=1; b++) if (a||b) {
        float height=drift(u+.126f*a,z+.126f*b)+eye;
        shade+=sm(.015f,.18f,height-h);
    }
    float ao=(1.f-.124f*shade)*sm(-.01f,.21f,edge+h);
    float light=sat(dot(N,norm(v(.27f,.49f,1.f))));
    float frost=fbm3(v(u,h,z)*32.f,4);
    float rough=n3(v(u,h,z)*143.f);
    float raised=sm(.54f,1.14f,N[1]+.53f*(frost-.5f)-.74f*h);
    float scatter=sat(4.91f*h+.28f*edge);
    V ice=mix(deep_ice*.86f,pale_ice,sm(.17f,.75f,scatter));
    V c=mix(ice,mix(pale_ice,linear(BRIGHT_CYAN),.18f),.87f*raised);
    c*=.58f+.89f*sm(.27f,.93f,N[1]);
    c*=ao*(.029f+.16f*N[1]+.27f*light)*(.24f+.97f*scatter)*(.75f+.42f*frost);
    float rim=fresnel(dot(N,norm(v(-x,bankline-y,-fl))));
    c+=deep_ice*(.017f+.16f*sq(scatter))*(1.f-.57f*raised);
    c+=linear(CYAN)*(.011f+.35f*rim)*ao*(.57f+.52f*frost);
    c+=linear(BRIGHT_BLUE)*(.15f*sm(.52f,.91f,.61f*frost+.39f*rough)*scatter);
    c*=.82f+.17f*rough;
    V I=norm(v(x,y-bankline,fl));
    float shine=powf(sat(dot(refl(I,N),norm(v(sunx,suny-bankline,fl)))),34);
    c+=linear(BRIGHT_BLUE)*shine*(.079f+.37f*rim)*ao;
    float clear=sm(.42f,.84f,n2(4*u,4*z)+.12f*edge+.24f*(frost-.5f));
    V inside=deep_ice*(.081f+.26f*light)+thin_ice*(.042f+.19f*sq(N[1]));
    c=mix(c,inside*(.52f+ao),clear*.52f);
    c+=linear(BRIGHT_CYAN)*(.51f*sq(rim)*clear*ao+.061f*raised*sq(frost));
    c=atmosphere(c,x,y,z);
    if(h<.052f) c=mix(c,floor_ice(x,y),.62f*sm(.052f,0,h));
    return c;
}

// Flattened ice bubbles appear in small, rising groups. Each depth is
// sampled along the refracted ray. The rim is brightest at grazing angles.
static V trapped_air(V p,V T,float far) {
    V c=v(0,0,0);
    for(int i=0;i<5;i++) {
        float d=.017f+.034f*i;
        V q=p+T*(d/-T[1]);
        float u=q[0]*2.72f+q[2]*.93f, w=q[2]*2.72f-.93f*q[0];
        int a=floorf(u), b=floorf(w);
        float f=hash(a,b+357);
        if(f<.51f) continue;
        float threshold=.47f+.13f*hash(a,b+88);
        float cover=sm(threshold-.089f,threshold+.14f,n2(q[0]*1.54f,q[2]*2.12f));
        if(cover<=0) continue;
        float px=u-a-.3f-.4f*hash(a+5,b),pz=w-b-.3f-.4f*hash(a,b+18);
        for(int k=0;k<6;k++) {
            int id=a+73*k+17*i;
            float du=px+(hash(id,b)-.5f)*(.071f+.095f*k);
            float dz=pz+(hash(id,b-8)-.5f)*(.055f+.078f*k);
            float radius=(.11f+.89f*f)*(.023f+.13f*sq(hash(id,b+27)))/(1+.63f*k);
            float dist=(du*du+dz*dz)/sq(radius);
            if(dist>1.32f) continue;
            float rim=sm(.37f,.83f,dist)*sm(1.28f,.98f,dist);
            float shine=expf(-18.f*(sq(du/radius+.19f)+sq(dz/radius-.51f)));
            float disc=sm(.94f,.38f,dist);
            float glow=(.44f*rim+.22f*disc+.58f*shine)*cover*(1-.143f*i)*(.63f+.48f*hash(a+822,b));
            c+=mix(linear(BRIGHT_CYAN),pale_ice,i*.16f)*(glow*far);
        }
    }
    return c;
}

static V floor_ice(float x,float y) {
    float z=fl*eye/(bankline-y), u=x*z/fl;
    if (z>83.f) return linear(BRIGHT_BLUE)*.56f;
    float frost=fbm(u*3.34f,z*7.66f,7);
    float rough=fbm(u*22.8f,z*32.7f,5);
    float ice=fbm(u*1.7f+11.3f,.86f*z,5);
    float dx=(.016f*(rough-.5f)+.026f*(ice-.5f))*frost;
    float dy=.022f*(frost-.5f)+.017f*(rough-.5f);
    float ripple=n2(u*7.1f+ice,z*70.f);
    dy+=(ripple-.5f)*.015f;
    float px=fminf(.888f,fmaxf(-.888f,x+dx)), py=fmaxf(-.499f,y+dy);
    Hit mirror=*lookup(px,py);
    float ht=eye+fabsf(mirror.z)*(py-bankline)/fl;
    V reflected=mirror.z ? wall(mirror,px,py,ht) : ice_sky(px,2*bankline-py);
    float strain=n2(3.2f*u+2.15f*z,2.44f*z-1.73f*u);
    float fx=u+.163f*ice+.027f*frost+.008f*rough+.031f*(strain-.5f);
    float fz=z+.19f*fbm(u,z,4)+.021f*rough-.049f*(strain-.5f);
    Joint joint=joints(.71f*fx+.21f*fz,.54f*fz-.18f*fx,7);
    float line=joint.edge;
    float hair=joints(2.74f*fx+.41f*fz,1.7f*fz,-6).edge;
    float tension=n2(u*1.4f,z*1.7f);
    // A second set of fine joints branches from the open fractures.
    // Stressed ice also splits below the surface at a slight angle.
    float strength=sm(.43f,.68f,tension*.64f+.23f*frost+.13f*ice);
    float thick=.003f+.012f*sm(.29f,.72f,ice+.23f*(rough-.5f)+.24f*(strain-.5f));
    float seam=sm(thick,.0005f,line)*strength;
    float split=joints(fx*4.8f-fz*1.4f,fz*3.2f+fx*2.3f,18).edge;
    float forks=sm(.024f,.001f,split)*sm(.28f,.02f,line)*sm(.34f,.66f,rough);
    float sub=joints(.71f*fx+.21f*fz+.015f*rough,.54f*fz-.18f*fx+.031f*frost,7).edge;
    float buried=sm(.026f,.003f,sub)*strength;
    float detail=sm(.024f,0.f,hair)*sm(.38f,.73f,ice)*sm(.5f,.72f,frost);
    float edge=fmaxf(0,edge_of_ice(u,z));
    float crust=fbm(u*139.f,z*71.f,3);
    float drift=.33f*ice+.49f*frost+.18f*crust+.47f*expf(-edge*1.34f);
    float snowy=sm(.66f,.86f,drift);
    V p=v(u,0,z), I=norm(v(u,-eye,z));
    V T=I/1.31f;
    T[1]=-sqrtf(1-sq(T[0])-sq(T[2]));
    V base=linear(BACKGROUND)+deep_ice*(.052f+.21f*ice);
    base+=thin_ice*(.038f+.069f*sq(ice));
    base+=trapped_air(p,T,sm(17,6,z));
    base+=linear(BLUE)*(.048f*frost+.029f*rough);
    float reflection=fresnel(eye/sqrtf(z*z+u*u+eye*eye));
    V c=mix(base,reflected,reflection*(.71f+.21f*ice));
    float glare=expf(-25.f*fabsf(x-sunx)-6.8f*fabsf(2.f*bankline-y-suny));
    c+=linear(FOREGROUND)*(.13f*glare*(.21f+frost+.32f*ripple));
    float volume=0;
    for(int k=1;k<=5;k++){
        float d=k*.028f/-T[1];
        float a=fx+d*(T[0]+.19f),b=fz+d*T[2];
        float fissure=joints(.71f*a+.21f*b,.54f*b-.18f*a,7).edge;
        volume+=sm(.024f,.003f,fissure)*(1-k*.133f);
    }
    c+=pale_ice*(volume*.146f*strength*sm(22.f,6.f,z));
    c+=linear(BRIGHT_CYAN)*((.038f*expf(-line*32.f)*tension+.68f*seam+.23f*detail+.26f*forks+.083f*buried)*sm(22.f,6.f,z));
    c=mix(c,linear(CYAN)*(.09f+.18f*rough+.21f*ice),sat(snowy*(.48f+.64f*rough)));
    float air=sm(.63f,.88f,n2(172.f*u,172.f*z))*sm(.49f,.77f,.5f*rough+.5f*tension);
    c+=linear(BRIGHT_CYAN)*(.22f*sm(9.f,5.f,z)*air*(.24f+.76f*sm(.29f,.01f,line)));
    c*=1.f-.57f*expf(-edge*3.1f);
    return mix(atmosphere(c,x,y,z),linear(BRIGHT_BLUE)*.56f,sm(46.f,79.f,z));
}

static V scene(float x,float y) {
    Hit *ray=lookup(x,y);
    int p=ray-surface, at=offsets[p/samples];
    if (at) {
        Hit rubble=scree[at+p%samples];
        float h=eye+rubble.z*(y-bankline)/fl;
        if (rubble.z && h>0.f && (!ray->z || rubble.z<fabsf(ray->z)))
            return display(blocks(rubble,x,y,h));
    }
    float h=eye+fabsf(ray->z)*(y-bankline)/fl;
    V melt;
    if(drip(x,y,ray->z?fabsf(ray->z):100.f,&melt)) return display(melt);
    if (ray->z && h>=0) return display(wall(*ray,x,y,h));
    if (y>=bankline) return display(ice_sky(x,y));
    return display(floor_ice(x,y));
}
