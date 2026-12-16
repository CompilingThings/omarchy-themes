// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Front end: samples each pixel (more samples where the picture is busy),
// adds the lens glow around bright parts, tone-maps and writes the PNG.
// usage: render out.png width [x0,y0,w,h crop in full-size pixels]

#include <png.h>
#include "core.h"
#include "palette.h"
#include "parts.h"
#include SCENE

static inline float tone1(float x) {
    // Straight up to a, then a soft shoulder: dark palette colours pass unchanged.
    const float a=.55f;
    return x<a ? x : a+(1.f-a)*(1.f-expf(-(x-a)/(1.f-a)));
}
static inline float srgb(float x) {
    x=clampf(x,0.f,1.f);
    return x<.0031308f ? 12.92f*x : 1.055f*powf(x,1.f/2.4f)-.055f;
}
static inline float tl(V c) { float l=lum(c); return l/(1.f+l); }

// Sixteen well-spread positions; the first four are spread on their own.
static const float SP[16][2]={
    {.375f,.125f},{.875f,.375f},{.125f,.625f},{.625f,.875f},
    {.125f,.125f},{.625f,.125f},{.875f,.125f},{.125f,.375f},
    {.375f,.375f},{.625f,.375f},{.375f,.625f},{.625f,.625f},
    {.875f,.625f},{.125f,.875f},{.375f,.875f},{.875f,.875f}};

static void blur(float *img, int w, int h, float *tmp) {
    static const float k[5]={.0625f,.25f,.375f,.25f,.0625f};
    for (int pass=0; pass<2; pass++) {
        #pragma omp parallel for
        for (int y=0; y<h; y++) for (int x=0; x<w; x++) for (int c=0; c<3; c++) {
            float s=0.f;
            for (int i=-2; i<=2; i++) {
                int xx=x+i; xx=xx<0?0:(xx>=w?w-1:xx);
                s+=k[i+2]*img[(y*w+xx)*3+c];
            }
            tmp[(y*w+x)*3+c]=s;
        }
        #pragma omp parallel for
        for (int y=0; y<h; y++) for (int x=0; x<w; x++) for (int c=0; c<3; c++) {
            float s=0.f;
            for (int i=-2; i<=2; i++) {
                int yy=y+i; yy=yy<0?0:(yy>=h?h-1:yy);
                s+=k[i+2]*tmp[(yy*w+x)*3+c];
            }
            img[(y*w+x)*3+c]=s;
        }
    }
}
static inline float bsp(float t, int i) {
    switch (i) {
    case 0: return (1.f-t)*(1.f-t)*(1.f-t)/6.f;
    case 1: return (3.f*t*t*t-6.f*t*t+4.f)/6.f;
    case 2: return (-3.f*t*t*t+3.f*t*t+3.f*t+1.f)/6.f;
    default: return t*t*t/6.f;
    }
}
// Smooth (cubic B-spline) lookup in a small image, u and v in 0..1.
static V cubic(const float *img, int w, int h, float u, float v) {
    float x=u*w-.5f, y=v*h-.5f;
    int ix=(int)floorf(x), iy=(int)floorf(y);
    float fx=x-ix, fy=y-iy;
    V s={0};
    for (int j=0; j<4; j++) {
        int yy=iy-1+j; yy=yy<0?0:(yy>=h?h-1:yy);
        float wy=bsp(fy,j);
        for (int i=0; i<4; i++) {
            int xx=ix-1+i; xx=xx<0?0:(xx>=w?w-1:xx);
            float ww=wy*bsp(fx,i);
            const float *q=img+(yy*w+xx)*3;
            s+=v3(q[0],q[1],q[2])*ww;
        }
    }
    return s;
}

int main(int argc, char **argv) {
    if (argc<3) return 2;
    int W=atoi(argv[2]), H=W*9/16;
    if (W<64 || W>7680 || W%16) { fprintf(stderr,"Use a width divisible by 16.\n"); return 2; }
    int x0=0, y0=0, w=W, h=H;
    if (argc>3 && argv[3][0]) {
        if (sscanf(argv[3],"%d,%d,%d,%d",&x0,&y0,&w,&h)!=4) return 2;
        // Crops are given in 3840-wide pixels.
        float s=W/3840.f;
        x0=(int)(x0*s); y0=(int)(y0*s); w=(int)(w*s); h=(int)(h*s);
        if (x0<0 || y0<0 || w<1 || h<1 || x0+w>W || y0+h>H) return 2;
    }
    double start=omp_get_wtime();
    setup();
    PIXANG=2.f*CAM.tan/H;
    size_t n=(size_t)w*h;
    float *acc=calloc(n*3,sizeof(float)), *lo=malloc(n*sizeof(float)), *hi=malloc(n*sizeof(float));
    unsigned char *cnt=calloc(n,1), *more=calloc(n,1);
    if (!acc || !lo || !hi || !cnt || !more) return 1;
    int stages[3][2]={{0,4},{4,16},{16,16+EXTRA}};
    long total=0;
    for (int st=0; st<3; st++) {
        long work=0;
        if (st>0) {
            // More samples where a pixel, or its neighbours, disagree.
            float th=st==1 ? .014f : .11f;
            #pragma omp parallel for reduction(+:work)
            for (int y=0; y<h; y++) for (int x=0; x<w; x++) {
                float a=1e9f, b=-1e9f;
                for (int j=-1; j<=1; j++) for (int i=-1; i<=1; i++) {
                    int xx=x+i, yy=y+j;
                    if (xx<0 || yy<0 || xx>=w || yy>=h) continue;
                    size_t q=(size_t)yy*w+xx;
                    if (i==0 && j==0) { a=fminf(a,lo[q]); b=fmaxf(b,hi[q]); }
                    else {
                        V c=v3(acc[q*3],acc[q*3+1],acc[q*3+2])/(float)cnt[q];
                        float l=tl(c*EXPOSURE);
                        a=fminf(a,l); b=fmaxf(b,l);
                    }
                }
                more[(size_t)y*w+x]=(b-a)>th;
                work+=more[(size_t)y*w+x];
            }
            if (stages[st][1]==stages[st][0]) break;
        } else work=(long)n;
        #pragma omp parallel for schedule(dynamic,2)
        for (int y=0; y<h; y++) for (int x=0; x<w; x++) {
            size_t q=(size_t)y*w+x;
            if (st>0 && !more[q]) continue;
            int gx=x+x0, gy=y+y0;
            float rx=hash3(gx,gy,11), ry=hash3(gx,gy,23);
            V s={0};
            float a=st?lo[q]:1e9f, b=st?hi[q]:-1e9f;
            for (int k=stages[st][0]; k<stages[st][1]; k++) {
                float ux, uy;
                if (k<16) { ux=SP[k][0]; uy=SP[k][1]; }
                else {
                    // Further samples: a golden-ratio lattice, shifted per pixel.
                    ux=(k-16+.5f)/EXTRA+rx; ux-=floorf(ux);
                    uy=(k-16)*.61803399f+ry; uy-=floorf(uy);
                }
                float lr=sqrtf((k+.5f)/(16.f+EXTRA)), la=k*2.3999632f+rx*6.2831853f;
                float sx=((gx+ux)/W*2.f-1.f), sy=(1.f-(gy+uy)/H*2.f);
                V c=radiance(sx,sy,lr*cosf(la),lr*sinf(la));
                // One wild sample must not leave a bright dot.
                float m=fmaxf(c[0],fmaxf(c[1],c[2]));
                if (m>FIREFLY) c*=FIREFLY/m;
                if (!(m>=0.f)) c=v3(0,0,0);
                s+=c;
                float l=tl(c*EXPOSURE);
                a=fminf(a,l); b=fmaxf(b,l);
            }
            acc[q*3]+=s[0]; acc[q*3+1]+=s[1]; acc[q*3+2]+=s[2];
            cnt[q]+=stages[st][1]-stages[st][0];
            lo[q]=a; hi[q]=b;
        }
        total+=work*(stages[st][1]-stages[st][0]);
        fprintf(stderr,"stage %d: %ld pixels, %.1f s\n",st,work,omp_get_wtime()-start);
    }
    #pragma omp parallel for
    for (size_t q=0; q<n; q++) {
        float k=EXPOSURE/cnt[q];
        acc[q*3]*=k; acc[q*3+1]*=k; acc[q*3+2]*=k;
    }
    // Lens glow: the picture blurred at six sizes, each half the last one's
    // resolution, laid back over the sharp picture.
    {
        static const float wt[6]={.050f,.040f,.032f,.026f,.020f,.016f};
        int lw=w, lh=h;
        float *cur=malloc(n*3*sizeof(float)), *tmp=malloc(n*3*sizeof(float));
        float *lev[6]; int lws[6], lhs[6];
        memcpy(cur,acc,n*3*sizeof(float));
        float fac=1.f;
        for (int l=0; l<6; l++) {
            // Sizes are tied to the full 3840-wide picture, so proofs match.
            float want=(float)(2<<l)*W/3840.f;
            while (fac*2.f<=want+1e-3f && lw>16 && lh>16) {
                int nw=lw/2, nh=lh/2;
                #pragma omp parallel for
                for (int y=0; y<nh; y++) for (int x=0; x<nw; x++) for (int c=0; c<3; c++)
                    tmp[(y*nw+x)*3+c]=.25f*(cur[((2*y)*lw+2*x)*3+c]+cur[((2*y)*lw+2*x+1)*3+c]
                        +cur[((2*y+1)*lw+2*x)*3+c]+cur[((2*y+1)*lw+2*x+1)*3+c]);
                memcpy(cur,tmp,(size_t)nw*nh*3*sizeof(float));
                lw=nw; lh=nh; fac*=2.f;
            }
            blur(cur,lw,lh,tmp);
            lev[l]=malloc((size_t)lw*lh*3*sizeof(float));
            memcpy(lev[l],cur,(size_t)lw*lh*3*sizeof(float));
            lws[l]=lw; lhs[l]=lh;
        }
        #pragma omp parallel for
        for (int y=0; y<h; y++) for (int x=0; x<w; x++) {
            size_t q=(size_t)y*w+x;
            float u=(x+.5f)/w, v=(y+.5f)/h;
            V g={0};
            float ws=0.f;
            for (int l=0; l<6; l++) { g+=cubic(lev[l],lws[l],lhs[l],u,v)*wt[l]; ws+=wt[l]; }
            float k=BLOOM*ws;
            acc[q*3]=acc[q*3]*(1.f-k)+g[0]*BLOOM;
            acc[q*3+1]=acc[q*3+1]*(1.f-k)+g[1]*BLOOM;
            acc[q*3+2]=acc[q*3+2]*(1.f-k)+g[2]*BLOOM;
        }
        for (int l=0; l<6; l++) free(lev[l]);
        free(cur); free(tmp);
    }
    unsigned char *rgb=malloc(n*3);
    #pragma omp parallel for
    for (int y=0; y<h; y++) for (int x=0; x<w; x++) {
        size_t q=(size_t)y*w+x;
        int gx=x+x0, gy=y+y0;
        float u=(gx+.5f)/W-.5f, v=(gy+.5f)/H-.5f;
        float vig=1.f-VIGNETTE*sm(.04f,.5f,u*u+v*v);
        // Keep the strip under the status bar calm.
        float bar=mixf(.72f,1.f,sm(0.f,.07f,(gy+.5f)/H));
        // Two hashes make a triangular dither one step wide: no banding.
        float d=hash3(gx,gy,5)+hash3(gx,gy,9)-.5f;
        for (int c=0; c<3; c++) {
            float val=srgb(tone1(acc[q*3+c]*vig*bar))*255.f+d;
            rgb[q*3+c]=(unsigned char)clampf(val,0.f,255.f);
        }
    }
    png_image image={.version=PNG_IMAGE_VERSION,.format=PNG_FORMAT_RGB,.width=(png_uint_32)w,.height=(png_uint_32)h};
    if (!png_image_write_to_file(&image,argv[1],0,rgb,0,NULL)) {
        fprintf(stderr,"PNG: %s\n",image.message);
        return 1;
    }
    fprintf(stderr,"%s  %d x %d  %.1f samples per pixel  %.1f s\n",argv[1],w,h,(double)total/n,omp_get_wtime()-start);
    return 0;
}
