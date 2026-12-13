// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Wind waves span too many octaves for a single height grid. Split the
// gravity and capillary spectrum into four overlapping frequency bands.
// A point in each band stores elevation and the two surface derivatives.
enum { NSEA=1024, WRAP=NSEA-1 };
typedef struct { float re, im; } Wave;
typedef struct {
    float extent, longest, shortest, rms, angle, spread;
    V (*value)[NSEA];
} SeaBand;
static SeaBand seaBand[]={
    {163.2f,12.4f,1.18f,.115f, .31f,.47f,NULL},
    { 34.7f,1.46f,.227f,.078f,-.22f,.53f,NULL},
    {  7.3f,.287f,.046f,.069f, .41f,.68f,NULL},
    {  1.83f,.057f,.011f,.062f,-.47f,.82f,NULL}
};
static Wave turn[NSEA/2];

// Inverse Fourier synthesis along a row. The energy is set in slope
// units after the second transform, so no division by N is needed here.
static void transform(Wave *p) {
    for(int i=1,j=0;i<NSEA;i++) {
        unsigned bit=NSEA/2;
        while(j&bit) { j^=bit; bit>>=1; }
        j^=bit;
        if(j>i) {
            Wave t=p[i];
            p[i]=p[j];
            p[j]=t;
        }
    }
    for(int half=1;half<NSEA;half*=2) {
        int step=NSEA/(half*2);
        for(int i=0;i<NSEA;i+=half*2) for(int j=0;j<half;j++) {
            Wave a=p[i+j],b=p[i+j+half],w=turn[j*step];
            float x=w.re*b.re-w.im*b.im, y=w.im*b.re+w.re*b.im;
            p[i+j]=(Wave){a.re+x,a.im+y};
            p[i+j+half]=(Wave){a.re-x,a.im-y};
        }
    }
}

static void spectrum(int band) {
    SeaBand *b=seaBand+band;
    float bottom=b->extent/b->longest,top=b->extent/b->shortest;
    float ax=sinf(b->angle),az=cosf(b->angle);
    Wave (*a)[NSEA]=malloc(sizeof(*a)*NSEA);
    b->value=malloc(sizeof(*b->value)*NSEA);
    if(!a || !b->value) abort();
    for(int j=0;j<NSEA;j++) {
        float z=j>NSEA/2?j-NSEA:j;
        for(int i=0;i<NSEA;i++) {
            float x=i>NSEA/2?i-NSEA:i;
            float r2=x*x+z*z;
            float r=sqrtf(r2);
            if(r<.46f*bottom || r>1.27f*top) {
                a[j][i]=(Wave){0,0};
                continue;
            }
            float side=(x*az-z*ax)/(b->spread*r);
            float amplitude=expf(-.5f*sq(side)-sq(bottom/r))/r2;
            amplitude*=sm(1.27f*top,.67f*top,r);
            float theta=TAU*hash(i+74*band,j+384);
            a[j][i]=(Wave){amplitude*cosf(theta),amplitude*sinf(theta)};
        }
        transform(a[j]);
    }
    // Block the transpose to keep the second pass contiguous.
    Wave (*transposed)[NSEA]=malloc(sizeof(*transposed)*NSEA);
    if(!transposed) abort();
    for(int j=0;j<NSEA;j+=16) for(int i=0;i<NSEA;i++)
        for(int k=j;k<j+16;k++) transposed[i][k]=a[k][i];
    for(int i=0;i<NSEA;i++) transform(transposed[i]);
    for(int j=0;j<NSEA;j+=16) for(int i=0;i<NSEA;i++)
        for(int k=j;k<j+16;k++) a[k][i]=transposed[i][k];
    free(transposed);
    double energy=0;
    float scale=.5f*NSEA/b->extent;
    for(int j=0;j<NSEA;j++) for(int i=0;i<NSEA;i++) {
        float dx=(a[j][(i+1)&WRAP].re-a[j][(i-1)&WRAP].re)*scale;
        float dz=(a[(j+1)&WRAP][i].re-a[(j-1)&WRAP][i].re)*scale;
        b->value[j][i]=v(dx,dz,a[j][i].re);
        energy+=dx*dx+dz*dz;
    }
    free(a);
    float gain=b->rms*NSEA/sqrt(energy);
    for(int j=0;j<NSEA;j++) for(int i=0;i<NSEA;i++) b->value[j][i]*=gain;
}
static void build_sea(void) {
    for(int i=0;i<NSEA/2;i++) turn[i]=(Wave){cosf(TAU*i/NSEA),sinf(TAU*i/NSEA)};
    #pragma omp parallel for
    for(int k=0;k<4;k++) spectrum(k);
}

static inline V waves(int k,float x,float z) {
    float scale=NSEA/seaBand[k].extent;
    float u=scale*x,w=scale*z;
    int i=floorf(u),j=floorf(w);
    V *a=seaBand[k].value[j&WRAP],*b=seaBand[k].value[(j+1)&WRAP];
    return mix(mix(a[i&WRAP],a[(i+1)&WRAP],u-i),
               mix(b[i&WRAP],b[(i+1)&WRAP],u-i),w-j);
}

// Hermite interpolation for the two displaced bands. Continuous slopes
// matter most where an almost flat surface catches the disc of the moon.
static float displacement(int k,float u,float z) {
    float cell=seaBand[k].extent/NSEA;
    u/=cell; z/=cell;
    int i=floorf(u),j=floorf(z);
    u-=i; z-=j;
    V *a=seaBand[k].value[j&WRAP],*b=seaBand[k].value[(j+1)&WRAP];
    V p=a[i&WRAP],q=a[(i+1)&WRAP],r=b[i&WRAP],s=b[(i+1)&WRAP];
    V t=mix(mix(p,q,cubic(u)),mix(r,s,cubic(u)),cubic(z));
    float dx=mix(mix(p[0],-q[0],u),mix(r[0],-s[0],u),cubic(z));
    float dz=mix(mix(p[1],-r[1],z),mix(q[1],-s[1],z),cubic(u));
    return t[2]+cell*(dx*u*(1-u)+dz*z*(1-z));
}

// A shoaling group crosses the long swell from the right. The broad face
// is smooth except along a short section where the advancing lip spills.
static inline float lip_z(float x) {
    return 10.42f+.37f*x+.47f*cosf(x*.85f)+.14f*sinf(x*1.62f);
}
static inline float breaker(float x) {
    return sm(.57f,4.97f,x)*sm(12.2f,7.6f,x)*(.81f+.17f*cosf(1.24f*x-.39f)+.088f*sinf(3.53f*x)+.039f*cosf(7.03f*x));
}
static inline float large_waves(float u,float z) {
    float width=sm(-2.4f,4.5f,u)*(.62f+.38f*sm(12.9f,6.7f,u));
    float d=z-lip_z(u);
    float swell=.21f*sinf(.29f*z+.11f*u+1.7f)+.128f*cosf(.46f*z-.18f*u+.41f);
    float crest=breaker(u);
    float q=.5f*(d+sqrtf(.7f+d*d));
    float face=expf(-sq((d-.35f*q)*.339f));
    swell+=width*(1.41f*face-.42f*expf(-sq((d+4.3f)*.34f)));
    float spill=d+.057f*sinf(4.73f*u+sinf(8.26f*u))+.081f*waves(2,u,9)[0];
    swell+=crest*(.27f*expf(-sq(d*1.15f))+.137f*expf(-sq(spill*4.3f)));
    // Two slower swells behind it, crossing the gap below the rocks.
    swell+=width*(1.02f*expf(-sq((z-22.4f+.38f*u+.42f*cosf(.91f*u))*.45f))
                 -.42f*expf(-sq((z-18.1f+.27f*u)*.51f)));
    return swell;
}
static float surf(float u,float z) {
    // Beyond the stacks the footprint swallows the little waves first.
    // Retain the long swells right out to the aerial horizon.
    float distant=0;
    if(z>118.f) distant=.61f*waves(0,u,z)[2]+.086f*sinf(.62f*z-.31f*u);
    if(z>=213.f) return distant*sm(820.f,320.f,z)-cam;
    float large=large_waves(u,z);
    float slow=displacement(0,u+.14f*large,z+.22f*large);
    float short_wave=displacement(1,u+.29f*slow,z+.33f*large-.42f*slow);
    float swell=large+(slow+short_wave)*(.79f+.38f*sm(-5.f,6.f,u));
    if(z>118.f) swell=mix(swell,distant,sm(118.f,213.f,z));
    return swell-cam;
}
