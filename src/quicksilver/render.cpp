// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <png.h>
#include "common.h"
#include WORLD

// Approximate lens scattering with a pyramid of separable low-pass filters.
// Subpixel sample positions never change between pixels, crops or threads.
struct Frame {
    int w,h;
    std::vector<V> v;
    Frame(int w,int h):w(w),h(h),v(w*h){}
    V &at(int x,int y){return v[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}

    Frame smaller(){
        Frame tmp((w+1)/2,h),dst(tmp.w,(h+1)/2);
        #pragma omp parallel for
        for(int y=0;y<h;y++)for(int x=0;x<tmp.w;x++){
            int k=2*x;
            tmp.at(x,y)=(at(k-1,y)+at(k+2,y)+3*(at(k,y)+at(k+1,y)))*.125f;
        }
        #pragma omp parallel for
        for(int y=0;y<dst.h;y++)for(int x=0;x<tmp.w;x++){
            int k=2*y;
            dst.at(x,y)=(tmp.at(x,k-1)+tmp.at(x,k+2)+3*(tmp.at(x,k)+tmp.at(x,k+1)))*.125f;
        }
        return dst;
    }
    V fetch(float x,float y){
        int i=floorf(x),j=floorf(y);
        return mix(mix(at(i,j),at(i+1,j),x-i),mix(at(i,j+1),at(i+1,j+1),x-i),y-j);
    }
};

// Quantize the smooth sweeps with an ordered 8 x 8 screen. The same
// fractional threshold for R, G and B keeps neutral metal neutral.
static float threshold(int x,int y){
    int rank=0;
    for(int bit=0;bit<3;bit++){
        rank=4*rank+2*((x^y)&1)+(y&1);
        x>>=1;
        y>>=1;
    }
    return (rank+.5f)/64;
}
static uint8_t film(float a,float rounding){
    a=max(a,0.f);
    // A soft shoulder preserves the colour of bright metal below clipping.
    float t=a/(.72f+.98f*a);
    float result=t<.0031308f?12.92f*t:1.055f*powf(t,1/2.4f)-.055f;
    return uint8_t(255*sat(result)+rounding);
}

int main(int argc,char **argv){
    if(argc!=5)return 2;
    width=atoi(argv[2]); height=width*9/16; pixel=1.f/height; samples=atoi(argv[3]);
    int x0=0,y0=0,w=width,h=height;
    if(*argv[4] && sscanf(argv[4],"%d,%d,%d,%d",&x0,&y0,&w,&h)!=4)return 2;
    if(width<32 || width>8192 || width%16 || samples<1 || samples>1024 ||
       x0<0 || y0<0 || w<1 || h<1 || x0+w>width || y0+h>height)return 2;
    const double start=omp_get_wtime();
    fprintf(stderr,"%s  %d × %d  %d spp\n",argv[1],w,h,samples);
    Frame image(w,h);
    SCENE_NS::setup();
    std::vector<float> dx(samples),dy(samples);
    for(int s=0;s<samples;s++){
        int k=samples==4?3:samples==8?3:samples==16?7:samples==32?13:samples==64?25:1;
        dx[s]=(s+.5f)/samples;
        dy[s]=((s*k+samples/4)%samples+.5f)/samples;
    }
    #pragma omp parallel for schedule(dynamic,1)
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        V sum;
        for(int s=0;s<samples;s++){
            float x=(x0+i-width/2.f+dx[s])*pixel,y=(height/2.f-y0-j-dy[s])*pixel;
            sum+=SCENE_NS::sample(x,y,s);
        }
        image.at(i,j)=sum/float(samples);
    }
    int levels=max(2,int(roundf(log2f(height*.062f))));
    std::vector<Frame> pyramid;
    for(int l=0;l<levels;l++)pyramid.push_back((l?pyramid.back():image).smaller());
    std::vector<uint8_t> rgb(w*h*3);
    #pragma omp parallel for
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        float x=(x0+i+.5f-width/2.f)*pixel,y=(y0+j+.5f-height/2.f)*pixel;
        V glow;
        for(int l=0;l<levels;l++){
            float r=1.f/(2<<l);
            glow+=pyramid[l].fetch((i+.5f)*r-.5f,(j+.5f)*r-.5f);
        }
        V c=mix(image.at(i,j),glow/float(levels),.04f);
        c*=1.f-.28f*sat(.95f*x*x+1.4f*y*y);
        float peak=max(c.x,max(c.y,c.z));
        if(y<-.396f && peak>.070f){
            float ceiling=.070f+.09f*(1-expf((.070f-peak)/.09f));
            c*=mix(1.f,ceiling/peak,sm(-.396f,-.485f,y));
        }
        float rounding=threshold(x0+i,y0+j);
        for(int a=0;a<3;a++)rgb[(j*w+i)*3+a]=film(c[a],rounding);
    }
    FILE *f=fopen(argv[1],"wb");
    if(!f){perror(argv[1]);return 1;}
    png_structp png=png_create_write_struct(PNG_LIBPNG_VER_STRING,nullptr,nullptr,nullptr);
    png_infop info=png_create_info_struct(png);
    if(!png || !info || setjmp(png_jmpbuf(png)))return 1;
    png_init_io(png,f);
    png_set_IHDR(png,info,w,h,8,PNG_COLOR_TYPE_RGB,0,0,0);
    png_set_sRGB(png,info,PNG_sRGB_INTENT_PERCEPTUAL);
    png_set_compression_level(png,4);
    png_write_info(png,info);
    for(int j=0;j<h;j++)png_write_row(png,&rgb[j*w*3]);
    png_write_end(png,info);
    png_destroy_write_struct(&png,&info);
    if(fclose(f))return 1;
    fprintf(stderr,"%.2f s elapsed including setup and PNG\n",omp_get_wtime()-start);
}
