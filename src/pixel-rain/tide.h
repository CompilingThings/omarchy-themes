// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

namespace tide {
// Two exposure levels for the backs and faces of little waves.
int reflection(int color, bool glint, bool river) {
    switch (color) {
    case DARKER_BACKGROUND: case DARK_BACKGROUND:
        return glint ? DARK_BACKGROUND : DARKER_BACKGROUND;
    case INK: case BACKGROUND: return glint ? BACKGROUND : INK;
    case LIGHTER_BACKGROUND: case SELECTION:
        return glint ? LIGHTER_BACKGROUND : BACKGROUND;
    case DENIM: case PETROL: case INDIGO: case COBALT:
        return glint ? color : LIGHTER_BACKGROUND;
    case MUTED: case SLATE: case DARK_FOREGROUND:
        return glint ? DENIM : SELECTION;
    case RED: case BRIGHT_RED:
        return glint ? RED : ROSE;
    case ROSE: case PLUM:
        return glint ? PLUM : INDIGO;
    case WINE: case BROWN: case RUST:
        return glint ? WINE : BACKGROUND;
    case BRIGHT_YELLOW: case YELLOW: case ORANGE: case CREAM:
        return glint ? (color == CREAM ? BRIGHT_YELLOW : color) : RUST;
    case GREEN: case BRIGHT_GREEN: return glint ? GREEN : TEAL;
    case BRIGHT_CYAN: case CYAN: case ICE:
        return glint ? CYAN : TEAL;
    case TEAL: return glint ? TEAL : PETROL;
    case MAGENTA: case BRIGHT_MAGENTA: case LILAC:
        return glint ? MAGENTA : IRIS;
    case IRIS: return glint ? IRIS : INDIGO;
    case FOREGROUND: case LIGHT_FOREGROUND: case BRIGHT_FOREGROUND:
        return glint ? (river ? LILAC : ICE) : (river ? IRIS : CYAN);
    default: return glint ? AZURE : COBALT;
    }
}

// Each facet sees a strip of the shore. Longer, more displaced strips
// near the camera give the water depth without adding a noise texture.
// An optional matte clips a second pass to a boat or bridge pier.
struct Matte {
    uint8_t original[H][W];
    Matte() {
        for(int y=0; y<H; ++y) std::copy_n(pixels[y],W,original[y]);
    }
    // Temporarily paint the boat on clear film. Otherwise, where the
    // foreground and background share an ink, the reflected hull has gaps.
    void clear() {
        for(auto& row:pixels) std::fill_n(row,W,COUNT);
    }
    void composite() {
        for(int y=0;y<H;++y) for(int x=0;x<W;++x) {
            if(pixels[y][x]==COUNT) pixels[y][x]=original[y][x];
            else original[y][x]=COUNT;
        }
    }
};
void reflect(int y, bool river, int left=0, int right=W-1,
             const Matte* matte=nullptr, int foreshorten=100) {
    for(int j=y+1;j<H;++j) {
        int d=j-y;
        int a=1+d/(river ? 15:24);
        int x=left;
        while(x<=right) {
            int n=std::min(right+1-x,rnd(10,34)+a*4);
            int dx=rnd(-a,a);
            int sy=std::clamp(y-d*100/foreshorten-rnd(-a,a),0,y);
            bool glint=chance(34);
            bool ripple=d>6 && chance(river ? 8+d/4 : 5+d/7);
            int skip=river ? 3+d/40 : 2+d/80;
            int val=-1;
            for(int i=x;i<x+n;++i) {
                int sx=std::clamp(i+dx,0,W-1);
                int color=get(sx,sy);
                if(matte && matte->original[sy][sx]==color) {
                    if(!river) val=-1;
                    continue;
                }
                if(i==x || (i-x)%skip==0 || val<0) {
                    val=reflection(color,glint,river);
                    if(river && d>3 && chance(80)) {
                        if(color==ORANGE || color==CREAM || color==YELLOW || color==BRIGHT_YELLOW)
                            val=glint?WINE:PLUM;
                        if(color==RED || color==BRIGHT_RED || color==MAGENTA || color==BRIGHT_MAGENTA ||
                           color==CYAN || color==BRIGHT_CYAN || color==ICE || color==LILAC)
                            val=glint?MUTED:INDIGO;
                    }
                    if(!river && !matte) {
                        if(val==TEAL) val=PETROL;
                        if(val==CYAN || val==ICE) val=TEAL;
                        if(d>51 && (val==ORANGE || val==YELLOW || val==BRIGHT_YELLOW)) val=WINE;
                    }
                    if(ripple) val=glint ? LIGHTER_BACKGROUND : BACKGROUND;
                }
                dot(i,j,val);
            }
            x+=n;
        }
        if(d<3) continue;
        for(int k=0;k<(right-left)/116;++k) {
            int i=rnd(left,right);
            int len=rnd(4,7+a*4);
            int c=get(i,j);
            if (c==DARKER_BACKGROUND || c==DARK_BACKGROUND) {
                if(chance(45)) box(i,j,len,1,BACKGROUND);
            } else if(chance(62)) box(i,j,len,1,chance(65) ? LIGHTER_BACKGROUND : DENIM);
        }
    }
}

// Broken shafts under the brightest lamps, widening on the way in.
void shaft(int x,int y,int length,int width,int core,int body,int edge) {
    for(int i=1;i<=length && y+i<H;i+=rnd(1,4)) {
        int r=1+i*width/length;
        int start=x+rnd(-r,r);
        int l=rnd(2,r+3);
        int c=chance(i*90/length) ? edge : chance(40) ? core : body;
        if(chance(22)) box(start+rnd(-r-3,r+3),y+i,3,1,edge);
        box(start-l/2,y+i,l,1,c);
    }
}

void gull(int x,int y,int size,int c) {
    path({{x-size,y-1},{x-2,y-1},{x,y+1},{x+2,y-1},{x+size,y-2}},c);
    box(x-1,y,3,1,c);
}
}
