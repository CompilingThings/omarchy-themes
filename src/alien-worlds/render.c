// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <png.h>
#include "common.h"
#include WORLD

// Rotated sampling grids give distinct positions along both axes.
static V expose(int i, int j, int w, int h, int count) {
    V sum = {0};
    for (int s=0; s<count; s++) {
        float u = (s+.5f)/count;
        float t = sample_y(s);
        V c = scene((i-w/2+u)*pixel, (h/2-j-t)*pixel);
        sum += linear(c);
    }
    sum /= (float)count;
    // A short toe, a nearly straight midrange and a shoulder with a
    // continuous slope. Compress the highlights only after integration.
    float radius2 = sq((i+.5f)/w-.5f)+sq((j+.5f)/h-.5f);
    sum *= (1.045f-.56f*sq(radius2));
    for (int k=0; k<3; k++) {
        float a = sum[k]*(1.f-.16f/(1.f+sum[k]*120.f));
        sum[k] = a<.63f ? a : 1.f-.37f/(1.f+(a-.63f)/.37f);
    }
    return display(sum);
}

int main(int argc, char **argv) {
    if (argc!=4) return 2;
    int w=atoi(argv[2]), h=w*9/16, count=atoi(argv[3]);
    if (w<32 || w>8192 || w%32 || (count!=1 && count!=4 && count!=8 && count!=32)) {
        fprintf(stderr,"Use a width divisible by 32 and 1, 4, 8 or 32 samples.\n");
        return 2;
    }
    pixel = 1.f/h;
    samples = count;
    double start = omp_get_wtime();
    fprintf(stderr, "%s  %d x %d  %d spp\n",argv[1],w,h,count);
    unsigned char *rgb=malloc((size_t)w*h*3);
    if (!rgb) return 1;
    setup();
    #pragma omp parallel for schedule(dynamic,2)
    for (int j=0; j<h; j++) for (int i=0; i<w; i++) {
        V c = expose(i,j,w,h,count);
        // Roll off bright stars and sunlit ridges under the status bar.
        // Preserve the colour ratios and fade the effect out below it.
        if (j*pixel < .13f) {
            float peak = fmaxf(c[0],fmaxf(c[1],c[2]));
            if (peak>.165f) {
                float top = .165f+.205f*(1.f-expf(-4.878f*(peak-.165f)));
                c *= mix(1.f,top/peak,sm(.13f,.014f,j*pixel));
            }
        }
        // A shared sub-level offset keeps dark gradients smooth and neutral.
        float d = hash(i+2127,j-1879);
        for (int k=0; k<3; k++) rgb[(j*w+i)*3+k]=(unsigned char)fminf(255.f,c[k]*255.f+d);
    }
    png_image image = { .version=PNG_IMAGE_VERSION, .format=PNG_FORMAT_RGB, .width=w, .height=h };
    if (!png_image_write_to_file(&image,argv[1],0,rgb,0,NULL)) {
        fprintf(stderr,"PNG: %s\n",image.message);
        return 1;
    }
    free(rgb);
    fprintf(stderr,"%s completed in %.2f s\n",WORLD,omp_get_wtime()-start);
    return 0;
}
