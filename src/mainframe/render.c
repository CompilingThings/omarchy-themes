// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <png.h>
#include "common.h"
#include WORLD
#ifndef SCATTER_GAIN
#define SCATTER_GAIN 1.f
#endif
#ifndef SCATTER_LAST_WEIGHT
#define SCATTER_LAST_WEIGHT 1.f
#endif

// A pyramid of overlapping tent filters approximates a camera's wide PSF.
// Keep the HDR values through all the convolutions and composite only once.
typedef struct { int w,h; V *p; } Frame;
static Frame frame(int w,int h) {
    V *p=calloc((size_t)w*h,sizeof(V));
    if(!p) { perror("frame"); exit(1); }
    return (Frame){w,h,p};
}
static inline V get(Frame f,int i,int j) {
    i=i<0?0:i>=f.w?f.w-1:i;
    j=j<0?0:j>=f.h?f.h-1:j;
    return f.p[j*f.w+i];
}
static inline V row4(Frame f,int i,int j) {
    return (get(f,i-1,j)+get(f,i+2,j)+3.f*(get(f,i,j)+get(f,i+1,j)))*.125f;
}
static void scatter(Frame a,int level) {
    static const float weights[]={.096f,.077f,.065f,.051f,.039f,.028f,.020f,.012f};
    Frame b=frame((a.w+1)/2,(a.h+1)/2);
    #pragma omp parallel for
    for(int j=0;j<b.h;j++) for(int i=0;i<b.w;i++) {
        int x=2*i,y=2*j;
        b.p[j*b.w+i]=(row4(a,x,y-1)+row4(a,x,y+2)
                      +3.f*(row4(a,x,y)+row4(a,x,y+1)))*.125f;
    }
    if(level<7 && b.w>2 && b.h>2) scatter(b,level+1);
    #pragma omp parallel for
    for(int j=0;j<a.h;j++) for(int i=0;i<a.w;i++) {
        int x=i/2,y=j/2,xx=x+(i%2?1:-1),yy=y+(j%2?1:-1);
        V z=(9.f*get(b,x,y)+3.f*(get(b,xx,y)+get(b,x,yy))+get(b,xx,yy))*.0625f;
        if(level==7 || b.w<=2 || b.h<=2) z*=SCATTER_LAST_WEIGHT;
        a.p[j*a.w+i]=a.p[j*a.w+i]*weights[level]+z;
    }
    free(b.p);
}
static inline float maximum(V a) { return fmaxf(a[0],fmaxf(a[1],a[2])); }
static V develop(V color,float x,float y) {
    color*=1.f-.27f*sq(.95f*x*x+1.35f*y*y);
    float m=maximum(color);
    if (m<=0) return v(0,0,0);
    // Hue-preserving shoulder with a gradual fade towards the bright swatch.
    float l= m<.18f ? m : 1.f-.82f/(1.f+(m-.18f)/.82f*1.35f);
    color=mix(color/m,FOREGROUND,sm(.75f,5.f,m)*.75f)*l;
    float top=sm(.116f,.013f,.5f-y);
    if(l>.023f) color*=mix(1.f,(.023f+.052f*(1.f-expf(-19.f*(l-.023f))))/l,top);
    return color;
}
// Ordered rounding for 8-bit output. All three channels use the same
// sublevel threshold so neutral gradients stay neutral.
static float quantizer(int x,int y) {
    int rank=0;
    for(int b=0;b<3;b++) {
        int i=(x>>b)&1,j=(y>>b)&1;
        rank=4*rank+2*(i^j)+j;
    }
    return (rank+.5f)/64.f;
}
static int save_png(const char *path,uint8_t *rgb,int w,int h) {
    FILE *fp=fopen(path,"wb");
    if(!fp) { perror(path); return 1; }
    png_structp png=png_create_write_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
    png_infop info=png_create_info_struct(png);
    if(setjmp(png_jmpbuf(png))) return 1;
    png_init_io(png,fp);
    png_set_IHDR(png,info,w,h,8,PNG_COLOR_TYPE_RGB,PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT,PNG_FILTER_TYPE_DEFAULT);
    png_set_sRGB(png,info,PNG_sRGB_INTENT_PERCEPTUAL);
    png_set_compression_level(png,4);
    png_write_info(png,info);
    for(int j=0;j<h;j++) png_write_row(png,(png_bytep)(rgb+j*w*3));
    png_write_end(png,info);
    png_destroy_write_struct(&png,&info);
    return fclose(fp)!=0;
}
int main(int argc,char **argv) {
    if(argc!=5) return 2;
    int W=atoi(argv[2]),H=W*9/16;
    samples=atoi(argv[3]);
    if (W<32 || W>3840 || W%16 || samples<1 || samples>256 || (samples&(samples-1))) return 2;
    pixel=1.f/H;
    int x=0,y=0,w=W,h=H;
    if(*argv[4] && sscanf(argv[4],"%d,%d,%d,%d",&x,&y,&w,&h)!=4) return 2;
    if(x<0 || y<0 || w<=0 || h<=0 || x+w>W || y+h>H) return 2;
    int i0=x<64?0:x-64, j0=y<64?0:y-64;
    int i1=x+w+64>W?W:x+w+64, j1=y+h+64>H?H:y+h+64;
    double start=omp_get_wtime();
    fprintf(stderr,"%s %dx%d %d spp\n",argv[1],w,h,samples);
    Frame a=frame(i1-i0,j1-j0),glare=frame(a.w,a.h);
    setup();
    // Stratify each axis, rotating a low-discrepancy lattice about the pixel.
    int step=samples==4?3:samples==8?3:samples==16?7:samples==32?13:samples==64?23:47;
    #pragma omp parallel for schedule(dynamic,2)
    for(int j=0;j<a.h;j++) for(int i=0;i<a.w;i++) {
        V c={0};
        for(int s=0;s<samples;s++) {
            sample_id=s;
            float u=(s+.5f)/samples;
            float t=(((s*step+samples/2)&(samples-1))+.5f)/samples;
            if(samples==4) {
                static const float shift[4]={.375f,.875f,.125f,.625f};
                t=shift[s];
            }
            V z=scene((i+i0-W/2+u)*pixel,(H/2-j-j0-t)*pixel);
            for(int k=0;k<3;k++) c[k]+=fmaxf(z[k],0.f);
        }
        c/=(float)samples;
        a.p[j*a.w+i]=c;
        glare.p[j*a.w+i]=c*sm(.022f,.24f,maximum(c));
    }
    int level=0;
    while(level<4 && (W<<level)<3000) level++;
    scatter(glare,level);
    uint8_t *rgb=malloc((size_t)3*w*h);
    if(!rgb) return 1;
    #pragma omp parallel for
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) {
        int p=(j+y-j0)*a.w+i+x-i0;
        V c=develop(a.p[p]+glare.p[p]*SCATTER_GAIN,(i+x+.5f-W/2)*pixel,(H/2-j-y-.5f)*pixel);
        float rounding=quantizer(i+x,j+y);
        for(int k=0;k<3;k++) {
            float l=sat(c[k]);
            float srgb=l<.0031308f ? 12.92f*l : 1.055f*powf(l,1.f/2.4f)-.055f;
            rgb[(j*w+i)*3+k]=(uint8_t)(255.f*srgb+rounding);
        }
    }
    int rc=save_png(argv[1],rgb,w,h);
    free(a.p); free(glare.p); free(rgb);
    fprintf(stderr,"%s completed in %.2f s\n",WORLD,omp_get_wtime()-start);
    return rc;
}
