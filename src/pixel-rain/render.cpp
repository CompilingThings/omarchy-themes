// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <png.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include "pixels.h"
#include "skyline.h"
#include SCENE_FILE

static png_color colors[COUNT];

static void load_inks() {
    // Stock accents and surfaces, then a short set of shared transition inks.
    #include "stock.h"
    auto mix=[](int ink,int a,int b,int percent) {
        auto channel=[&](int x,int y) {
            return uint8_t((x*(100-percent)+y*percent+50)/100);
        };
        png_color l=colors[a],r=colors[b];
        colors[ink]={channel(l.red,r.red),channel(l.green,r.green),channel(l.blue,r.blue)};
    };
    mix(INK,DARK_BACKGROUND,BACKGROUND,50);
    mix(DENIM,SELECTION,MUTED,50);
    mix(SLATE,MUTED,DARK_FOREGROUND,50);
    mix(INDIGO,LIGHTER_BACKGROUND,MAGENTA,13);
    mix(IRIS,DARK_FOREGROUND,MAGENTA,21);
    mix(LILAC,DARK_FOREGROUND,BRIGHT_MAGENTA,62);
    mix(PLUM,SELECTION,RED,17);
    mix(ROSE,MUTED,RED,61);
    mix(WINE,LIGHTER_BACKGROUND,BRIGHT_RED,28);
    mix(RUST,BROWN,BRIGHT_YELLOW,45);
    mix(CREAM,BRIGHT_FOREGROUND,BRIGHT_YELLOW,40);
    mix(PETROL,BACKGROUND,CYAN,20);
    mix(TEAL,PETROL,BRIGHT_CYAN,38);
    mix(ICE,BRIGHT_FOREGROUND,BRIGHT_CYAN,27);
    mix(COBALT,SELECTION,BRIGHT_BLUE,17);
    mix(AZURE,MUTED,BRIGHT_BLUE,48);
}

static void save(const char *name,int x,int y,int w,int h,int scale) {
    FILE *f=std::fopen(name,"wb");
    if (!f) throw std::runtime_error(name);
    auto p=png_create_write_struct(PNG_LIBPNG_VER_STRING,nullptr,nullptr,nullptr);
    auto info=png_create_info_struct(p);
    png_init_io(p,f);
    png_set_IHDR(p,info,w*scale,h*scale,8,PNG_COLOR_TYPE_PALETTE,
                 PNG_INTERLACE_NONE,PNG_COMPRESSION_TYPE_DEFAULT,PNG_FILTER_TYPE_DEFAULT);
    png_set_PLTE(p,info,colors,COUNT);
    png_write_info(p,info);
    std::vector<uint8_t> row(w*scale);
    for(int j=y;j<y+h;j++) {
        for(int i=0;i<w;i++) {
            if (get(x+i,j)>=COUNT) throw std::runtime_error("Invalid ink");
            std::fill_n(row.data()+i*scale,scale,get(x+i,j));
        }
        for (int dy=0;dy<scale;dy++) png_write_row(p,row.data());
    }
    png_write_end(p,info);
    png_destroy_write_struct(&p,&info);
    if (std::fclose(f)) throw std::runtime_error(name);
}

int main(int argc,char** argv) {
    auto start=std::chrono::steady_clock::now();
    load_inks();
    SCENE_FUNC();
    bool proof=argc==5;
    save(argv[1],0,0,W,H,proof?1:6);
    if (proof) {
        int x=std::clamp(std::atoi(argv[3])-100,0,W-200);
        int y=std::clamp(std::atoi(argv[4])-60,0,H-120);
        save(argv[2],x,y,200,120,6);
    }
    double dt=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::fprintf(stderr,"%s   %.3f s   1 sample/grid cell\n",argv[1],dt);
}
