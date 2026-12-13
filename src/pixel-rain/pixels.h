// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>
#include <vector>

constexpr int W=640, H=360;
// Palette indices. In addition to the stock colours we have a small ink,
// atmospheric and emissive ramp. See render.cpp for their mixing ratios.
enum : int {
    DARKER_BACKGROUND, DARK_BACKGROUND, BACKGROUND, LIGHTER_BACKGROUND,
    SELECTION, MUTED, DARK_FOREGROUND, FOREGROUND, LIGHT_FOREGROUND,
    BRIGHT_FOREGROUND, RED, YELLOW, ORANGE, GREEN, CYAN, BLUE, MAGENTA,
    BROWN, BRIGHT_RED, BRIGHT_YELLOW, BRIGHT_GREEN, BRIGHT_CYAN,
    BRIGHT_BLUE, BRIGHT_MAGENTA,
    INK, DENIM, SLATE, INDIGO, IRIS, LILAC, PLUM, ROSE, WINE, RUST, CREAM,
    PETROL, TEAL, ICE, COBALT, AZURE, COUNT
};
// INK between dark_background & background, DENIM between selection & muted,
// SLATE between muted & dark_foreground, INDIGO (deep blue violet),
// IRIS (dusky periwinkle), LILAC (light violet), PLUM (deep purple),
// ROSE (dusky pink), WINE (dark red), RUST (muted orange), CREAM (peach white),
// PETROL (very dark teal), TEAL (mid teal), ICE (pale cyan),
// COBALT (deep blue), AZURE (mid blue).

struct Pt {int x,y;};
uint8_t pixels[H][W];
int get(int x,int y);
void dot(int x,int y,int c);
void rect(int x1,int y1,int x2,int y2,int c);  // inclusive corners
void box(int x,int y,int w,int h,int c);       // width and height
void line(int x1,int y1,int x2,int y2,int c);
void path(std::initializer_list<Pt> points,int c);
void poly(std::initializer_list<Pt> points,int c); // filled
void oval(int x,int y,int rx,int ry,int c);       // filled, centre
void wire(int x1,int y1,int x2,int y2,int sag,int c);
void seed(uint32_t s);
int rnd(int lo,int hi);   // inclusive
bool chance(int pct);     // 0..100
int pick(std::initializer_list<int> choices);
void sky(int horizon,int style,int s);  // styles 0 blue, 1 violet-pink, 2 teal, 3 rain
void skyline(int base,int height,int style,int s); // base inclusive, height to tallest roof, sky styles

inline int get(int x,int y) {
    return pixels[std::clamp(y,0,H-1)][std::clamp(x,0,W-1)];
}
inline void dot(int x,int y,int c) {
    if ((unsigned)x<W && (unsigned)y<H) pixels[y][x]=c;
}
void rect(int x1,int y1,int x2,int y2,int c) {
    if (x2<x1) std::swap(x2,x1);
    if (y2<y1) std::swap(y2,y1);
    x1=std::max(x1,0); x2=std::min(x2,W-1);
    if (x2<x1) return;
    for(int y=std::max(0,y1);y<=std::min(y2,H-1);y++)
        std::fill(pixels[y]+x1,pixels[y]+x2+1,c);
}
void box(int x,int y,int w,int h,int c) {
    if(w>0 && h>0) rect(x,y,x+w-1,y+h-1,c);
}
void line(int x,int y,int u,int v,int c) {
    int dx=std::abs(u-x), sx=x<u?1:-1, dy=-std::abs(v-y), sy=y<v?1:-1, e=dx+dy;
    while(true) {
        dot(x,y,c);
        if (x==u && y==v) return;
        int t=e*2;
        if (t>=dy) {e+=dy;x+=sx;}
        if (t<=dx) {e+=dx;y+=sy;}
    }
}
void path(std::initializer_list<Pt> points,int c) {
    if(points.size()==0) return;
    Pt a=*points.begin();
    for(Pt b:points) {line(a.x,a.y,b.x,b.y,c);a=b;}
}
void poly(std::initializer_list<Pt> points,int c) {
    if(points.size()==0) return;
    std::vector<int> hits;
    int lo=H,hi=-1;
    for(Pt p:points) {lo=std::min(lo,p.y);hi=std::max(hi,p.y);}
    for(int y=std::max(0,lo);y<=std::min(H-1,hi);y++) {
        hits.clear();
        Pt a=points.begin()[points.size()-1];
        for(Pt b:points) {
            if((a.y<=y && y<b.y) || (b.y<=y && y<a.y))
                hits.push_back(std::lround(a.x+double(y-a.y)*(b.x-a.x)/(b.y-a.y)));
            a=b;
        }
        std::sort(hits.begin(),hits.end());
        for(size_t i=1;i<hits.size();i+=2) rect(hits[i-1],y,hits[i],y,c);
    }
    path(points,c);
    Pt a=*points.begin(),b=points.begin()[points.size()-1];
    line(a.x,a.y,b.x,b.y,c);
}
void oval(int x,int y,int rx,int ry,int c) {
    if(ry<1) {rect(x-rx,y,x+rx,y,c);return;}
    for(int i=-ry;i<=ry;i++) {
        int r=std::floor((rx+.5)*std::sqrt(1-std::pow(i/(ry+.5),2)));
        rect(x-r,y+i,x+r,y+i,c);
    }
}
void wire(int x1,int y1,int x2,int y2,int sag,int c) {
    int n=std::max(1,std::abs(x2-x1)),a=x1,b=y1;
    for(int i=1;i<=n;i++) {
        double t=i/double(n);
        int x=x1+(x2>x1?i:-i),y=std::lround(y1+(y2-y1)*t+4*sag*t*(1-t));
        line(a,b,x,y,c);a=x;b=y;
    }
}

static uint32_t state=71;
void seed(uint32_t s) {state=s?s:71;}
int rnd(int lo,int hi) {
    state^=state<<13; state^=state>>17; state^=state<<5;
    return hi>lo ? lo+int(state%(hi-lo+1)) : lo;
}
bool chance(int pct) {return rnd(0,99)<pct;}
int pick(std::initializer_list<int> choices) {
    return choices.begin()[rnd(0,int(choices.size())-1)];
}
