// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "pixels.h"

namespace city {
struct Air {
    int bands[7], far, farSide, mid, midSide, near, nearSide, edge, pane, cool;
};
constexpr Air weather[]={
    {{LIGHTER_BACKGROUND,SELECTION,DENIM,COBALT,AZURE,BLUE,ICE},
      COBALT,DENIM,SELECTION,PETROL,LIGHTER_BACKGROUND,BACKGROUND,AZURE,TEAL,BLUE},
    {{LIGHTER_BACKGROUND,INDIGO,MUTED,SLATE,IRIS,LILAC,BRIGHT_MAGENTA},
      SLATE,MUTED,INDIGO,DENIM,SELECTION,LIGHTER_BACKGROUND,LILAC,SLATE,BRIGHT_MAGENTA},
    {{BACKGROUND,LIGHTER_BACKGROUND,SELECTION,COBALT,TEAL,CYAN,ICE},
      COBALT,DENIM,PETROL,SELECTION,LIGHTER_BACKGROUND,BACKGROUND,CYAN,TEAL,BRIGHT_CYAN},
    {{BACKGROUND,LIGHTER_BACKGROUND,SELECTION,DENIM,MUTED,SLATE,DARK_FOREGROUND},
      DENIM,INDIGO,SELECTION,LIGHTER_BACKGROUND,BACKGROUND,DARK_BACKGROUND,DARK_FOREGROUND,MUTED,BLUE}
};

// A bank of cloud has a dark flat bottom, eroded top, lit lip and detached scud.
void cloud(int x,int y,int w,int rise,int top,int bottom,int lip) {
    int elevation=0;
    for (int i=0;i<w;) {
        int step=rnd(3,14);
        double f=std::sin(3.14159*i/w);
        elevation=std::clamp(elevation+rnd(-3,4),int(f*rise*.3),int(f*rise));
        int edge=y-rnd(0,1);
        box(x+i,edge-elevation,step,elevation+1,top);
        if (elevation>3) box(x+i,edge-1,step,rnd(2,3),bottom);
        if (chance(24)) box(x+i-rnd(1,9),edge+2,rnd(6,step+14),1,lip);
        i+=step;
    }
    for(int i=0;i<4;i++) box(x+rnd(-w/6,w),y+rnd(3,6),rnd(4,w/3),1,bottom);
}

void mast(int x,int y,int h,int shade,int air) {
    box(x,y-h,1,h,shade);
    if (h>12) {
        box(x-1,y-h/2,3,h/2,shade);
        line(x-2,y-3,x+2,y-3,shade);
        box(x,y-h+5,1,3,air);
    }
    box(x,y-h-1,1,2,RED);
}

// Four depth planes, different window pitches, service floors, half-lit offices,
// corner strips, penthouses and roof plant. The closest blocks mask the bases.
void block(int x,int y,int w,int base,int layer,const Air &a) {
    int z=std::min(layer,2);
    int wall[]={a.far,a.mid,a.near,BACKGROUND};
    int side[]={a.farSide,a.midSide,a.nearSide,INK};
    int glass[]={a.edge,a.pane,MUTED,DENIM};
    int lit[]={a.bands[6],a.cool,a.cool,ICE};
    int c=wall[layer],d=side[layer], rim=glass[layer], cold=lit[layer];
    int e=x+w-1;
    int kind=rnd(0,7), shadow=rnd(2,w/3);
    int face=x+w-shadow, m=x+(w-shadow)/2;
    rect(x,y,e,base,c);
    rect(face,y,e,base,d);
    if(chance(60)) box(x,y,1,rnd(4,base-y),rim);
    if(kind==3 || kind==6) {
        // Terraced crown
        for(int k=1;k<=2;k++) {
            int j=x+k*w/7, n=w-2*k*w/7;
            box(j,y-k*4,n,4,c);
            box(j+n-shadow/2,y-k*4,shadow/2,4,d);
            if (chance(64)) box(j,y-k*4,n-shadow/2,1,rim);
        }
        if (chance(68)) mast(m,y-8,rnd(6,18),d,rim);
    } else {
        for(int k=0;k<rnd(1,4);k++) {
            int j=rnd(x+1,e-3),h=rnd(1,4+z);
            box(j,y-h,rnd(2,std::min(e-j,6)),h,c);
            if(chance(14)) box(j,y-h-1,2,1,ROSE);
        }
        if(chance(31)) mast(rnd(x+2,e-2),y,rnd(5,11+z*5),d,rim);
    }
    if (kind==2 || kind==4) {
        box(x,y,w,2,d);
        box(x,y+1,face-x,1,layer==0 ? rim:pick({cold,ROSE,a.edge}));
    }
    if (kind==0 && z>0) {
        box(x+1,y,1,base-y,pick({a.edge,ROSE,rim}));
        box(face-2,y,1,base-y,rim);
    }
    int pitch=layer<2?3:4, step=layer==0?3:rnd(3,4+layer/2);
    if(kind==2 || kind==5) step++;
    int warm=chance(30)?YELLOW:ORANGE;
    int tint=chance(68)?cold:warm;
    int occupancy=rnd(38,89);
    for(int j=y+3,row=0;j<base-1;j+=step,row++) {
        if(row%8==7 && kind>=4) {
            box(x,j,w,1,d);
            if(chance(52)) box(x,j-1,face-x,1,rim);
            continue;
        }
        if(chance(12)) continue;
        int hour=chance(22)?tint:rim;
        if(kind==1 || kind==5) box(x+1,j,face-x-2,step-2,d);
        for(int i=x+(kind==0?3:1);i<=e-1;i+=pitch) {
            if (i==face-1 || i==face || chance(i>face?56:100-occupancy)) continue;
            int hue=hour;
            if (chance(24+layer*5)) hue=chance(78)?tint:pick({warm,cold,CREAM});
            if (layer==0 && hue==warm) hue=a.bands[5];
            if (layer>0 && hue==rim && chance(28)) hue=glass[layer-1];
            int ww=kind==7 || kind==6 ? 1:pitch-1;
            int hh=ww==1 ? 2:step>=5 && kind!=5 ? 2:1;
            if (kind==4 && i+pitch<face-1 && chance(33)) ww=pitch;
            box(i,j,std::min(e-i,ww),hh,hue);
        }
    }
}
}

void sky(int horizon,int style,int s) {
    auto old=state;
    seed(s);
    const auto &a=city::weather[style];
    int h=std::max(8,horizon);
    rect(0,0,W-1,H-1,a.bands[0]);
    for(int k=1;k<=6;k++) {
        int y=h*(k*15-3)/100;
        // Long wind-sheared shapes, with small patches of two-ink hatching.
        int phase=rnd(0,800);
        for(int x=0;x<W;) {
            int w=rnd(9,34), mid=x+w/2;
            double p=mid+phase;
            int y0=y+int(7*std::cos(p/63)+4*std::sin(p/31))+rnd(-2,2);
            box(x,y0,w,H-y0,a.bands[k]);
            int len=rnd(6,27);
            if(chance(75)) box(x-rnd(0,14),y0-2,len,1,a.bands[k]);
            if(chance(48)) box(x+rnd(0,8),y0+1,len,1,a.bands[k-1]);
            if(chance(29)) {
                for(int j=0;j<3;j++) for(int i=j;i<w-j;i+=2)
                    dot(x+i,y0-j-1,a.bands[k]);
            }
            x+=w;
        }
    }
    if(style!=3) for(int k=0;k<39;k++) {
        int x=rnd(0,W-1), y=rnd(10,h*4/10);
        if(chance(12)) {
            box(x-1,y,3,1,DARK_FOREGROUND);
            box(x,y-1,1,3,DARK_FOREGROUND);
            dot(x,y,FOREGROUND);
        } else box(x,y,2,1,chance(65)?MUTED:DARK_FOREGROUND);
    }
    for(int k=2;k<6;k++) {
        int x=rnd(-190,8);
        while(x<W) {
            int y=h*(k*15+rnd(0,9))/100;
            int w=rnd(70,214);
            city::cloud(x,y,w,rnd(5,14),a.bands[k-1],a.bands[k],a.bands[k+1]);
            x+=w+rnd(50,215);
        }
    }
    state=old;
}

void skyline(int base,int height,int style,int s) {
    auto old=state;
    seed(s);
    for(int layer=0;layer<4;layer++) {
        int widths[]={12,19,28,37};
        int maxh[]={73,93,70,26};
        int minw=widths[layer];
        int phase=rnd(0,315);
        for(int x=-rnd(0,minw);x<W;) {
            int w=rnd(minw*2/3,minw*3/2);
            double group=std::sin((x+phase)/53.0)+.48*std::sin((x+phase)/26.0);
            int h=height*(rnd(maxh[layer]/2,maxh[layer])*std::clamp(.83+.18*group,.52,1.04))/100;
            if(layer==1 && chance(13)) h=rnd(height*8/10,height);
            city::block(x,base-std::max(5,h),w,base,layer,city::weather[style]);
            x+=w-rnd(1,w/4);
        }
    }
    state=old;
}
