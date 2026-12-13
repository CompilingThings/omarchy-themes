// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "tide.h"

namespace soundings {
// Pools of work light, painted over the receiving materials. Keep the
// difference between the deep shadows, plane edges and illuminated metal.
int amber(int c,int step) {
    if(step<1 || c==COUNT) return c;
    switch(c) {
    case DARKER_BACKGROUND: case DARK_BACKGROUND:
        return step==1 ? INK : step==2 ? LIGHTER_BACKGROUND : PLUM;
    case INK: case BACKGROUND:
        return step==1 ? INDIGO : step==2 ? PLUM : WINE;
    case LIGHTER_BACKGROUND: case SELECTION: case DENIM: case PETROL:
        return step==1 ? PLUM : step==2 ? WINE : BROWN;
    case DARK_FOREGROUND: case SLATE: case MUTED:
        return step==1 ? WINE : step==2 ? RUST : ORANGE;
    case COBALT: case TEAL:
        return step==1 ? MUTED : step==2 ? PLUM : WINE;
    case CYAN: case BRIGHT_CYAN: return step==1 ? AZURE : IRIS;
    case INDIGO: case PLUM: return step==1 ? WINE : BROWN;
    case WINE: case BROWN: return step==1 ? BROWN : RUST;
    case RUST: case ROSE: return step==1 ? RUST : ORANGE;
    default: return c;
    }
}
void spill(int x,int y,int w,int h,int strength=3) {
    for(int v=-h;v<=h;++v) for(int u=-w;u<=w;++u) {
        double dist=std::sqrt(double(u*u)/(w*w)+double(v*v)/(h*h));
        double energy=strength*(1.-dist);
        if(energy<=0) continue;
        // A little two-ink hatching at the light's fringe.
        int t=int(energy+(((x+u+y+v)&1)?.41:.59));
        if(t>0) dot(x+u,y+v,amber(get(x+u,y+v),t));
    }
}

void signal(int x,int y) {
    for(int j=-5;j<=5;++j) for(int i=-5;i<=5;++i) {
        int r=i*i+j*j;
        int c=get(x+i,y+j);
        if(c==COUNT || r>22) continue;
        if(r<10) dot(x+i,y+j,c<SELECTION ? PLUM : WINE);
        else if(r<15 || !((i+j)&1)) dot(x+i,y+j,INDIGO);
    }
    box(x-1,y-1,3,3,ROSE);
    box(x-2,y,5,1,RED);
    box(x,y-1,1,2,CREAM);
}

// The cranes share their ironwork. The smaller ones have paid out more
// cable and hold their jibs closer to the vertical.
struct Crane {
    int x,y,scale;
    bool near;
    Pt at(int u,int v) const {
        return {x+(u*scale+50)/100,y-(v*scale+50)/100};
    }
    void pin(int u,int v,int w,int h,int color) const {
        Pt p=at(u,v),q=at(u+w-1,v-h+1);
        rect(p.x,p.y,q.x,q.y,color);
    }
    void spar(int u,int v,int a,int b,int width,int color) const {
        Pt p=at(u,v),q=at(a,b);
        bool steep=std::abs(u-a)<std::abs(v-b);
        for(int k=0;k<std::max(1,width*scale/100);k++)
            line(p.x+(steep?k:0),p.y+(steep?0:k),q.x+(steep?k:0),q.y+(steep?0:k),color);
    }
    void draw() const {
        int black=near ? DARK_BACKGROUND : SELECTION;
        int face=near ? BACKGROUND : DENIM;
        int shine=near ? SLATE : TEAL;
        int light=near ? ORANGE : ICE;
        for(int u : {-17,12}) {
            spar(u,65,u+u,0,10,black);
            spar(u+3,65,u*2+3,0,5,face);
            spar(u+9,65,u*2+9,0,1,shine);
            spar(u,60,u+u,15,2,shine);
        }
        spar(-23,24,21,58,5,black);
        spar(25,24,-13,58,5,black);
        spar(-23,24,21,58,1,shine);
        pin(-20,61,48,8,black);
        pin(-22,55,53,1,shine);
        pin(-19,80,42,19,black);
        pin(-11,79,33,16,face);
        for(int i=-9;i<20;i+=4) pin(i,78,1,11,black);
        pin(-46,85,90,7,black);
        pin(-43,80,84,1,shine);
        pin(-43,104,45,19,black);
        pin(-36,103,32,15,face);
        pin(-44,104,41,1,shine);
        for(int i=-33;i<-20;i+=2) pin(i,99,1,7,black);
        pin(-20,99,11,5,black);
        pin(-19,98,8,3,near ? WINE : TEAL);
        pin(-18,98,6,1,light);
        pin(-38,112,8,8,black);
        pin(-37,114,2,3,RED);
        // Counterweight, sheaves and the triangular A-frame.
        pin(-51,98,11,11,black);
        for(int i : {89,92,95}) pin(-50,i,9,1,DENIM);
        spar(-31,105,-10,151,5,black);
        spar(-10,151,20,88,6,black);
        spar(-7,150,23,88,1,shine);
        spar(-18,125,3,125,3,black);
        spar(-45,97,-8,152,1,black);
        spar(-41,99,-7,152,1,black);
        pin(-12,154,9,4,black);
        pin(-10,158,3,3,BRIGHT_RED);
        pin(-5,115,15,3,black);

        int reach=near ? 153 : 123;
        int rise=near ? 165 : 177;
        for(int i=0;i<=1;++i) {
            spar(-5,153-i*3,reach-6,rise-i*2,1,black);
            spar(-4,149-i*3,reach/2+10,(rise+106)/2-i*2,1,black);
        }
        int end=reach-11;
        spar(15,103,end,rise,4,black);
        spar(15,104,end,rise+1,1,shine);
        spar(17,88,reach,rise-5,4,black);
        spar(18,85,reach,rise-8,1,shine);
        for(int i=0;i<12;++i) {
            int ax=15+(end-15)*i/12, ay=103+(rise-103)*i/12;
            int bx=17+(reach-17)*i/12, by=88+(rise-93)*i/12;
            spar(ax,ay,bx,by,2,black);
            spar(bx,by,15+(end-15)*(i+1)/12,103+(rise-103)*(i+1)/12,2,face);
        }
        spar(end-8,rise-4,reach,rise-5,6,black);
        pin(reach-8,rise+1,11,7,black);
        pin(reach-5,rise+4,3,3,RED);
        pin(reach-7,rise-6,7,3,shine);

        int stop=near ? 91 : 82;
        for(int cable : {reach-6,reach-2}) spar(cable,rise-6,cable,stop,1,black);
        pin(reach-8,stop,9,7,black);
        pin(reach-7,stop-2,7,2,near ? RUST : TEAL);
        spar(reach-4,stop-7,reach-4,stop-11,2,black);
        pin(reach-4,stop-11,5,2,black);
        pin(reach,stop-9,2,3,black);
        // Cab and the outer walk with railings and a tiny inspection lamp.
        pin(23,94,25,17,black);
        pin(26,91,21,7,face);
        for(int i=0;i<3;++i) {
            pin(26+i*7,92,5,6,near ? RUST : TEAL);
            pin(26+i*7,92,5,3,light);
        }
        pin(22,95,27,1,shine);
        pin(27,82,20,1,shine);
        for(int u=-47;u<48;u+=9) pin(u,90,1,6,face);
        pin(-47,90,95,1,face);
        pin(-49,86,102,1,shine);
        pin(43,77,4,2,light);
        if(near) {
            for(int i=0;i<34;i+=4) pin(-23,51-i,6,1,shine);
            spar(-24,52,-24,20,1,black);
            spar(-18,52,-18,20,1,black);
            pin(51,85,1,10,black);
            pin(48,77,6,3,RUST);
            pin(49,77,4,2,CREAM);
            // Jib splice plates and corner catches. Rise and run are
            // measured along the actual lower chord.
            for(int i : {2,5,8,10}) {
                int a=17+(reach-17)*i/12,b=88+(rise-93)*i/12;
                pin(a-2,b+3,6,5,face);
                spar(a-3,b+1,a+2,b+4,1,shine);
                pin(a,b+1,2,1,DARK_FOREGROUND);
                int u=15+(end-15)*i/12,v=103+(rise-103)*i/12;
                spar(u-4,v-2,u+2,v+1,1,FOREGROUND);
                pin(u,v-2,2,2,SLATE);
            }
            pin(-10,147,4,2,SLATE);
            spar(-26,109,-12,144,1,MUTED);
            for(int i=0;i<5;++i) pin(-13+3*i,137-6*i,4,1,MUTED);
            pin(-41,102,3,12,DENIM);
            pin(-6,99,2,10,SELECTION);
            pin(-6,101,3,2,SLATE);
            pin(-34,102,13,1,MUTED);
            pin(-18,97,1,4,INK);
            pin(-16,99,1,5,INK);
            pin(-18,95,7,1,PLUM);
            pin(-22,91,16,1,SELECTION);
            pin(-43,83,18,1,SLATE);
            pin(27,93,9,1,CREAM);
            pin(33,89,3,2,WINE);
            pin(31,87,5,2,INK);
            pin(27,84,13,1,RUST);
            pin(29,82,6,1,BRIGHT_YELLOW);
            for(int i=0;i<3;++i) pin(-12+i*8,76,3,1,DENIM);
            for(int i=0;i<4;++i) {
                pin(-41+7*i,88,3,1,SLATE);
                pin(-44+7*i,88,3,1,SELECTION);
            }
            // A snatch block, side plates and the two railings.
            pin(reach-9,stop,2,5,MUTED);
            pin(reach-6,stop-2,4,1,ORANGE);
            pin(reach-5,stop-5,3,1,SLATE);
            pin(reach-9,rise,2,4,SLATE);
            pin(reach-8,rise-3,7,1,DENIM);
            Pt p=at(reach-4,rise+3),q=at(-9,157);
            signal(p.x,p.y);
            signal(q.x,q.y);
            Pt lamp=at(51,77);
            spill(lamp.x,lamp.y,16,12);
        }
    }
};

void crate(int x,int y,int w,int c) {
    int edge=c==PETROL ? TEAL:RUST;
    int front=w-w/4, side=w-front;
    int hi=w>10 ? 2:1;
    box(x,y,w,w,DARK_BACKGROUND);
    box(x+1,y+hi,front-1,w-hi-1,c);
    box(x+front,y+1,side,w-2,c==PETROL ? DENIM:PLUM);
    box(x+1,y,front,hi,edge);
    box(x,y+hi,1,w-hi-1,edge);
    box(x+front-1,y+hi,1,w-hi-1,SELECTION);
    for(int i=y+hi+2;i<y+w-1;i+=3) {
        box(x+1,i,front-2,1,c==BROWN ? WINE : INK);
        box(x+front,i-1,side,1,BACKGROUND);
    }
    line(x+1,y+w-2,x+front-2,y+hi,edge);
    if(w>10) {
        line(x+2,y+w-2,x+front-2,y+hi+1,PLUM);
        box(x+2,y,front-4,1,c==PETROL?CYAN:YELLOW);
        box(x+2,y+hi+1,3,2,PLUM);
        box(x+front+1,y,1,w-1,INK);
        box(x+1,y+w-2,front-2,1,WINE);
    }
}

void forklift(int x,int y) {
    box(x+4,y-14,2,15,INK);
    box(x+5,y-13,1,10,WINE);
    box(x+1,y-2,7,1,DARK_BACKGROUND);
    box(x+7,y-10,8,1,INK);
    box(x+12,y-11,5,1,ROSE);
    line(x+8,y-10,x+6,y-5,DARK_BACKGROUND);
    line(x+14,y-10,x+15,y-5,DARK_BACKGROUND);
    box(x+6,y-5,12,5,INK);
    box(x+7,y-4,10,2,WINE);
    box(x+10,y-5,7,1,RUST);
    box(x+11,y-7,2,2,BROWN);
    for(int k : {x+7,x+15}) {
        oval(k,y-1,2,2,DARKER_BACKGROUND);
        box(k-1,y-2,2,2,SELECTION);
    }
}

void bay(int x,int roof,int w,bool open) {
    int half=w/2;
    int ridge=roof-w/5;
    poly({{x,roof},{x+half,ridge},{x+w,roof},{x+w,206},{x,206}},BACKGROUND);
    poly({{x+half,ridge},{x+half+22,ridge-3},{x+w+22,roof-3},
          {x+w,roof}},SELECTION);
    box(x+w,roof-2,20,206-roof+2,INK);
    line(x+half,ridge,x+half+22,ridge-3,MUTED);
    line(x+w,roof,x+w+21,roof-3,MUTED);
    for(int i=4;i<20;i+=4) {
        line(x+half+i,ridge-i/8,x+w+i,roof-i/8,DENIM);
        box(x+w+i,roof+1,1,201-roof,LIGHTER_BACKGROUND);
    }
    for(int d=0;d<3;++d)
        path({{x-2,roof+d},{x+half,ridge+d},{x+w+1,roof+d}},d?INK:SLATE);
    box(x+half-6,ridge+5,13,5,SELECTION);
    for(int i=0;i<5;i+=2) box(x+half-5,ridge+5+i,11,1,INK);
    for(int i=x+4;i<x+w-3;i+=4)
        box(i,roof+1,1,204-roof,LIGHTER_BACKGROUND);
    box(x+1,roof,w-2,1,INK);
    for(int i=x+6;i<x+w-6;i+=5) {
        int c=pick({ORANGE,BRIGHT_YELLOW,RUST,WINE});
        box(i,roof+3,4,4,c);
        box(i,roof+5,4,1,BROWN);
    }
    box(x+4,roof+8,w-7,1,INK);
    int l=x+w/5,r=x+w*4/5;
    int lintel=roof+12;
    rect(l-3,lintel-1,r+3,206,DARK_BACKGROUND);
    if(open) {
        rect(l,lintel,r,205,ORANGE);
        rect(l+2,lintel+1,r-4,202,BRIGHT_YELLOW);
        rect(l,lintel,r,lintel+2,RUST);
        box(l+3,lintel+3,r-l-7,2,CREAM);
        // Thin framing, piled pallets and a parked forklift.
        for(int i=l+6;i<r-3;i+=10) {
            box(i,lintel+5,1,196-lintel,RUST);
            line(i,lintel+10,i+4,lintel+5,RUST);
        }
        box(l,199,r-l,6,RUST);
        box(l+1,lintel+6,3,200-lintel-6,RUST);
        box(l+4,lintel+8,r-l-8,1,ORANGE);
        for(int i=r-5;i>=l+8;i-=9)
            box(i,lintel+5,2,3,BROWN);
        // Brass spill on the pavement.
        poly({{l,204},{r,204},{r+6,207},{l-4,207}},RUST);
        box(l+12,205,r-l-13,2,BRIGHT_YELLOW);
        if(w>50) {
            crate(r-10,189,8,BROWN);
            crate(r-10,197,8,WINE);
            crate(r-15,199,6,WINE);
            box(l+3,205,20,2,WINE);
            forklift(l+2,204);
            box(l+26,205,7,1,RUST);
        } else {
            box(l+3,lintel+5,1,6,BROWN);
            for(int j=0;j<2;++j) {
                box(l+5+j*6,196,5,9,WINE);
                box(l+5+j*6,196,4,2,RUST);
                box(l+5+j*6,200,5,1,INK);
            }
            crate(r-8,197,8,BROWN);
            box(l+8,204,9,1,RUST);
        }
    } else {
        rect(l,lintel,r,206,LIGHTER_BACKGROUND);
        for(int i=lintel+1;i<205;i+=3) box(l,i,r-l,1,INK);
        poly({{l+6,lintel},{r-6,lintel},{r,197},{l,197}},WINE);
        for(int j=lintel+2;j<197;j+=2) box(l+4,j,r-l-7,1,BROWN);
        box(l+4,202,r-l-6,3,RUST);
        box(l+7,202,r-l-12,1,ORANGE);
        box(l+6,204,r-l-11,1,WINE);
        box(l+5,196,2,8,DARK_BACKGROUND);
        box(r-7,196,2,8,DARK_BACKGROUND);
        if(w>50) {
            for(int j=0;j<2;++j) {
                int y=191+j*7;
                box(r-14,y,10,7,PLUM);
                box(r-13,y,8,1,RUST);
                box(r-13,y+2,5,2,INK);
                box(r-7,y,1,6,RUST);
                box(r-6,y+1,2,6,BACKGROUND);
                box(r-13,y+5,6,1,WINE);
            }
        }
    }
    box(l-4,lintel-3,r-l+9,3,INK);
    for(int i : {l-1,r-3}) {
        spill(i+2,lintel,11,9);
        box(i-2,lintel-2,9,3,RUST);
        box(i-1,lintel-2,7,2,BRIGHT_YELLOW);
        box(i,lintel-2,5,1,CREAM);
    }
    if(w>44) {
        box(x+3,192,4,7,RUST);
        box(x+3,195,4,1,WINE);
        box(x+1,187,8,2,INK);
        box(x+w-8,192,6,12,INK);
        box(x+w-7,193,3,5,RUST);
        box(x+w-5,193,1,4,BROWN);
    }
    if(w>=55) {
        crate(x+w-10,198,8,WINE);
        crate(x+w-4,199,7,BROWN);
        if(w!=66) crate(x+w-9,192,6,BROWN);
    } else {
        box(x+w-9,199,6,6,PETROL);
        box(x+w-9,199,6,1,TEAL);
        box(x+w-9,203,6,1,DENIM);
    }
}

void flood(int x,int top,int w,int color) {
    box(x,top,2,207-top,DARK_BACKGROUND);
    if(color!=ICE) {
        box(x+1,top+1,1,34,DENIM);
        for(int j=top+12;j<202;j+=16) box(x-1,j,4,2,BACKGROUND);
        spill(x,top,19,14,3);
        spill(x,top+16,16,24,2);
        box(x-4,top+3,11,1,RUST);
        box(x+1,top+4,1,13,RUST);
    } else {
        for(int j=-6;j<=17;++j) for(int i=-10;i<=10;++i) {
            int d=2*i*i+(j<0 ? 4*j*j : j*j);
            if(d>145 || (d>109 && ((x+i+j)&1))) continue;
            int c=get(x+i,top+j);
            if(c==DARK_BACKGROUND || c==INK || c==BACKGROUND)
                dot(x+i,top+j,d<46 ? DENIM : PETROL);
            else if(c==PETROL || c==SELECTION || c==MUTED || c==DENIM)
                dot(x+i,top+j,d<46 ? TEAL : COBALT);
        }
        box(x+1,top+3,1,13,TEAL);
        box(x+1,top+3,1,4,CYAN);
    }
    box(x-2,top+3,6,1,SLATE);
    box(x-w/2-1,top-1,w+2,4,BACKGROUND);
    box(x-w/2,top,w,2,color);
    box(x-w/2-5,top,w+10,1,color);
    box(x-1,top-1,3,3,BRIGHT_FOREGROUND);
}

void container(int x,int y,int w,int h,int c,int d) {
    box(x,y,w,h,c);
    box(x,y,w,1,d);
    box(x,y+h-1,w,1,BACKGROUND);
    for(int i=2;i<w-1;i+=3) box(x+i,y+2,1,h-4,INK);
    box(x+w-7,y+2,4,2,d);
}

void docks() {
    rect(0,201,639,211,INK);
    rect(0,204,639,206,SELECTION);
    for(int i=0;i<31;++i) {
        int x=rnd(272,639);
        for(int j=0;j<rnd(1,3);++j)
            container(x,195-8*j,22,8,pick({PETROL,PLUM,BACKGROUND,DENIM}),pick({RUST,MUTED,TEAL}));
    }
    for(int i : {318,357,415,489,566,611}) flood(i,rnd(166,185),6,ICE);
    bay(-28,157,75,false);
    bay(61,164,66,true);
    bay(138,169,56,false);
    bay(198,174,47,true);
    bay(248,176,39,false);
    // The west sheds share a furnace stack. The cold store has a raised
    // clerestory and a service ladder at the hip of the roof.
    box(24,116,7,35,INK);
    box(25,117,2,30,DENIM);
    box(23,115,9,4,DARK_BACKGROUND);
    box(23,115,9,1,MUTED);
    for(int j=0;j<3;++j) box(24,126+j*8,7,2,DARK_BACKGROUND);
    box(31,131,5,20,BACKGROUND);
    box(30,130,7,3,INK);
    box(30,130,7,1,SLATE);
    box(85,144,34,9,INK);
    box(85,146,34,6,SELECTION);
    for(int i=0;i<6;++i) box(87+4*i,147,3,4,i%3==0?RUST:WINE);
    box(83,143,38,2,DARK_BACKGROUND);
    box(83,143,38,1,SLATE);
    line(127,161,127,203,DENIM);
    line(131,161,131,203,DENIM);
    for(int j=0;j<11;++j) box(127,162+4*j,5,1,MUTED);
    for(int i : {174,185}) {
        int y=149+(i-174)/3;
        box(i,y,6,9,INK);
        box(i+1,y,2,8,DENIM);
        box(i-1,y,8,3,DARK_BACKGROUND);
        box(i-1,y,8,1,SLATE);
    }
    flood(51,138,10,BRIGHT_YELLOW);
    flood(134,156,8,BRIGHT_YELLOW);
    flood(282,162,6,ORANGE);
    rect(0,207,639,211,DARK_BACKGROUND);
    for(int i=0;i<W;i+=rnd(14,24)) {
        box(i,206,3,5,INK);
        box(i+2,206,1,5,DENIM);
        box(i+4,208,rnd(3,10),1,SELECTION);
        if(chance(45)) {
            box(i-1,203,5,2,DARK_BACKGROUND);
            box(i,205,3,2,DARK_BACKGROUND);
            box(i-1,203,4,1,SLATE);
        }
    }
}

// Distant portal cranes, behind the nearer warehouses.
void gantry(int x,int y,int span,int c) {
    int l=x-span/4;
    int r=x+span/4;
    for(int j : {l,r}) {
        box(j,y,5,210-y,c);
        line(j,y+5,j-11,211,c);
        line(j,y+6,j-11,210,c);
    }
    for(int i=0;i<2;++i) {
        line(l+1+i,y-22,l-8+i,y,c);
        line(l+1+i,y-22,l+8+i,y,c);
    }
    line(l+2,y-21,r+span/3,y,c);
    line(l+2,y-21,l-span/3,y,c);
    line(l+2,y-18,r+span/4,y,c);
    box(l-span/3,y,span+span/5,4,c);
    box(l-3,y-23,9,3,c);
    box(l,y-24,3,2,ROSE);
    box(l+20,y+4,12,6,c);
    box(l+26,y+5,5,2,ICE);
    box(l-21,y+4,1,29,c);
    box(l-18,y+4,1,29,c);
    box(l-22,y+32,6,2,c);
    box(l-23,y,2,2,RED);
}

void fender(int x,int y,int r) {
    oval(x,y,r,r+1,DARKER_BACKGROUND);
    oval(x,y,r-1,r,MUTED);
    oval(x,y+1,r-1,r,BACKGROUND);
    oval(x,y,r-2,r-1,DARKER_BACKGROUND);
    oval(x,y+1,r-3,r-2,PLUM);
    oval(x,y,r-3,r-3,INK);
    if(r>=5) {
        line(x-2,y-r,x-r+2,y-r+2,SLATE);
        box(x-r+1,y-2,1,4,DENIM);
        box(x+r-1,y-2,1,3,SELECTION);
        box(x+1,y+r-1,3,1,PETROL);
        box(x-2,y-r+3,4,1,SELECTION);
    }
}

void mast() {
    // Stay cables in silhouette over the bay.
    line(345,229,426,86,DARK_BACKGROUND);
    line(358,234,426,100,INK);
    line(496,223,426,87,BACKGROUND);
    wire(426,85,557,156,20,INK);
    wire(426,87,557,162,26,BACKGROUND);
    wire(426,114,493,201,10,DARK_BACKGROUND);
    line(430,136,530,229,BACKGROUND);
    line(427,125,420,195,BACKGROUND);
    line(427,117,384,226,BACKGROUND);
    line(555,160,580,241,DARK_BACKGROUND);
    box(424,77,4,114,DARK_BACKGROUND);
    box(424,83,1,100,SLATE);
    box(427,120,2,71,INK);
    box(425,67,2,16,INK);
    box(424,72,4,2,SLATE);
    box(424,65,4,3,ROSE);
    box(425,65,2,2,BRIGHT_RED);
    for(int y : {92,122,144}) {
        int w=y==92?10:17;
        box(426-w,y,2*w,3,DARK_BACKGROUND);
        box(426-w,y,2*w,1,SLATE);
        for(int k : {-1,1}) {
            line(426+k*w,y+2,426,y+13,DARK_BACKGROUND);
            box(425+k*(w-2),y-4,2,5,BACKGROUND);
        }
    }
    for(int y=125;y<177;y+=5) box(428,y,5,1,INK);
    box(432,124,1,56,DARK_BACKGROUND);
    box(412,118,4,2,ICE);
    box(438,118,4,2,RED);
    box(430,92,1,30,INK);
    box(437,93,1,29,INK);
    // A faded swallowtail caught on a slack halyard.
    poly({{427,80},{435,79},{442,81},{453,80},{448,84},{450,88},
          {442,89},{436,86},{427,87}},WINE);
    poly({{427,80},{435,79},{442,81},{453,80},{448,82},{442,84},{434,81},{427,83}},RED);
    box(427,84,6,2,ORANGE);
    box(435,82,3,4,ROSE);
    path({{429,83},{433,82},{438,84},{443,85},{449,83}},ROSE);
    line(440,81,442,84,ORANGE);
    box(425,83,1,12,ROSE);
    box(424,125,1,21,TEAL);
    box(427,143,1,15,MUTED);
    box(424,151,1,11,SLATE);
    box(409,122,9,1,CYAN);
    box(437,122,6,1,ROSE);
    box(428,143,4,1,DENIM);
}

void wheelhouse() {
    // Funnel and exhaust.
    box(464,172,19,58,INK);
    box(467,170,8,47,LIGHTER_BACKGROUND);
    box(465,181,18,13,PLUM);
    box(465,181,14,11,ROSE);
    box(465,181,6,11,RED);
    box(463,170,22,4,DARK_BACKGROUND);
    box(463,170,21,1,SLATE);
    box(477,160,4,10,INK);
    box(477,160,1,10,MUTED);
    box(476,159,6,2,BACKGROUND);
    box(476,159,5,1,SLATE);
    box(477,164,3,1,DENIM);
    box(467,175,2,34,MUTED);
    box(468,180,3,14,RED);
    box(467,181,2,10,ORANGE);
    box(473,181,9,2,WINE);
    box(479,181,1,12,PLUM);
    for(int i : {177,194,207}) {
        box(465,i,19,1,DARK_BACKGROUND);
        box(467,i,8,1,SLATE);
    }
    box(475,195,2,11,BACKGROUND);
    box(480,194,2,8,SELECTION);

    // Main deckhouse. The open companionway makes a small pool of light.
    rect(400,208,474,251,DARK_BACKGROUND);
    rect(404,211,468,249,SELECTION);
    rect(405,220,458,246,INDIGO);
    rect(411,221,418,244,WINE);
    poly({{419,218},{438,218},{456,246},{413,246}},WINE);
    for(int x : {405,419,446,458,467}) {
        box(x,218,1,25,LIGHTER_BACKGROUND);
        box(x+1,232,1,7,PLUM);
    }
    box(408,220,11,1,MUTED);
    box(413,221,5,1,PLUM);
    box(446,219,17,2,LIGHTER_BACKGROUND);
    box(447,234,13,1,BACKGROUND);
    box(456,240,12,1,DENIM);
    rect(425,219,442,246,BACKGROUND);
    rect(427,220,440,245,RUST);
    rect(429,220,440,245,BRIGHT_YELLOW);
    box(434,220,5,25,ORANGE);
    box(429,221,11,2,CREAM);
    box(430,224,2,7,CREAM);
    box(431,238,10,7,RUST);
    box(428,239,5,7,WINE);
    for(int y : {239,243}) box(434,y,7,1,BROWN);
    box(428,245,18,1,BRIGHT_YELLOW);
    box(423,220,2,25,RUST);
    box(426,218,15,1,ORANGE);
    box(428,224,2,8,ORANGE);
    box(430,231,3,1,WINE);
    box(437,222,2,14,RUST);
    box(433,225,3,4,YELLOW);
    box(434,238,6,1,BROWN);
    box(444,225,2,14,BACKGROUND);
    box(444,224,2,4,RUST);
    box(444,238,2,2,ROSE);
    box(407,236,1,7,SLATE);
    spill(433,222,19,19,2);
    for(int i : {407,448,458}) {
        box(i,223,9,10,BACKGROUND);
        box(i+1,224,7,8,i==407 ? ORANGE : RUST);
        box(i+1,224,7,3,i==407 ? CREAM : BRIGHT_YELLOW);
        box(i+4,224,1,8,WINE);
    }
    oval(416,239,6,6,BACKGROUND);
    oval(416,238,5,5,ROSE);
    oval(416,237,5,5,RED);
    box(411,236,11,3,CREAM);
    box(415,232,3,11,CREAM);
    oval(416,238,3,3,WINE);
    oval(416,238,2,2,INDIGO);
    // Service stairs to the upper deck.
    poly({{472,209},{484,209},{505,247},{475,247}},INK);
    for(int j=0;j<9;++j) {
        int x=476+j*2,y=217+j*4;
        box(x,y,11,2,INK);
        box(x,y,10,1,SLATE);
        box(x+7,y,3,1,FOREGROUND);
        if(j%3==0) box(x,y-7,1,7,BACKGROUND);
    }
    line(475,209,494,245,DARK_BACKGROUND);
    line(484,209,503,245,DARK_FOREGROUND);
    line(475,210,484,210,DARK_BACKGROUND);
    rect(392,211,485,217,DARK_BACKGROUND);
    box(393,211,92,2,MUTED);
    box(401,213,58,1,DARK_FOREGROUND);
    box(424,216,17,2,RUST);
    box(427,216,11,2,CREAM);
    poly({{394,184},{462,184},{458,210},{399,210}},SLATE);
    poly({{398,187},{458,187},{455,206},{401,206}},BACKGROUND);
    // Sloping glazing, blinds and the shadow of the helm.
    for(int i : {400,414,428,442}) {
        int b=i==400 ? 3 : 0;
        poly({{i,189},{i+11,189},{i+11,202},{i+b,202}},BRIGHT_YELLOW);
        poly({{i,189},{i+11,189},{i+11,192},{i,192}},CREAM);
        box(i+3,196,8,7,ORANGE);
        box(i+6,189,1,5,RUST);
        box(i+1,203,10,1,WINE);
    }
    box(402,200,8,3,WINE);
    path({{404,200},{406,197},{409,197},{411,199}},BROWN);
    box(434,194,2,8,BROWN);
    box(444,199,10,4,RUST);
    box(449,196,5,6,BROWN);
    // Helmsman, binocular shelf and the reflected pool from a chart lamp.
    box(416,200,10,3,WINE);
    oval(421,196,2,3,BROWN);
    box(419,195,2,3,RUST);
    box(416,194,7,1,WINE);
    box(419,193,5,2,WINE);
    box(418,196,2,1,RUST);
    box(418,198,2,2,ORANGE);
    box(420,199,4,3,WINE);
    box(422,198,2,2,BROWN);
    line(414,201,418,200,BROWN);
    line(415,202,420,200,WINE);
    box(413,201,2,1,RUST);
    box(433,194,5,2,ORANGE);
    box(432,195,7,1,CREAM);
    box(431,200,9,2,RUST);
    box(434,202,7,1,BROWN);
    box(444,194,3,3,CREAM);
    box(445,197,1,5,RUST);
    box(449,201,5,1,WINE);
    for(int i : {402,415,430,444}) {
        box(i,188,7,1,RUST);
        box(i+1,204,6,1,BROWN);
    }
    box(399,207,59,2,DENIM);
    box(405,207,31,1,DARK_FOREGROUND);
    box(388,180,80,6,DARK_BACKGROUND);
    box(388,180,80,2,MUTED);
    box(389,181,37,1,FOREGROUND);
    box(397,184,53,1,RUST);
    for(int i=399;i<461;i+=12) box(i,173,1,7,BACKGROUND);
    box(398,173,64,1,INK);
    box(398,177,64,1,INK);
    box(408,167,4,13,DARK_BACKGROUND);
    box(399,166,23,3,BACKGROUND);
    box(399,166,22,1,FOREGROUND);
    line(401,150,401,173,INK);
    line(450,147,450,178,DARK_BACKGROUND);
    line(452,159,452,179,BACKGROUND);
    oval(444,172,5,6,SELECTION);
    box(438,170,12,2,DARK_FOREGROUND);
    box(392,172,6,8,DARK_BACKGROUND);
    box(391,171,8,4,RUST);
    box(390,171,6,4,BRIGHT_YELLOW);
    box(388,172,7,2,CREAM);
    box(383,172,16,1,CREAM);
    box(461,180,6,4,WINE);
    box(462,180,4,2,BRIGHT_RED);
    box(417,180,24,1,DARK_FOREGROUND);
    box(399,185,16,1,PLUM);
    box(428,184,12,1,ORANGE);
    box(399,207,16,1,RUST);
    box(425,207,16,1,PLUM);
    box(455,210,7,1,PLUM);
    box(393,178,11,1,RUST);
    box(406,211,7,1,RUST);
    box(424,211,25,1,WINE);
    box(428,214,10,1,ROSE);
    box(432,216,7,1,BRIGHT_YELLOW);
    box(444,215,5,2,PLUM);
    spill(392,173,16,16);
    spill(462,182,13,11);
    spill(431,214,16,7);
}

void tackle() {
    // After kingpost, running blocks and net hauler.
    line(510,231,555,159,DARK_BACKGROUND);
    line(511,231,556,159,DARK_BACKGROUND);
    line(555,159,560,249,DARK_BACKGROUND);
    line(554,159,559,249,INK);
    for(int i=0;i<5;++i) line(517+i,245,553+i,157,i==0 ? SLATE : DARK_BACKGROUND);
    for(int i=0;i<4;++i) line(519+i,223,589+i,181,i==0 ? MUTED : INK);
    line(554,157,592,181,INK);
    line(554,157,588,181,INK);
    box(551,156,9,6,INK);
    box(554,154,3,3,RED);
    box(583,182,9,4,DARK_BACKGROUND);
    for(int i : {585,590}) box(i,184,1,35,DARK_BACKGROUND);
    box(584,218,8,4,INK);
    path({{587,222},{587,226},{590,226},{591,224}},DARK_BACKGROUND);
    for(int i : {512,522}) {
        oval(i,237,9,9,DARK_BACKGROUND);
        oval(i,237,7,7,MUTED);
        oval(i,238,7,6,DENIM);
        oval(i,237,5,5,INK);
        oval(i,237,3,3,SELECTION);
        box(i-4,230,7,1,FOREGROUND);
        box(i-5,233,2,3,SLATE);
        box(i-1,236,2,2,MUTED);
    }
    for(int i=0;i<4;++i) wire(535+i*5,203-i*3,562+i*4,191-i*3,25+i*4,INK);
    for(int i : {0,1}) {
        wire(545+i*2,194,576+i*2,186,42,TEAL);
        wire(545+i*2,194,576+i*2,186,47,INK);
    }
    for(int i=0;i<6;++i) {
        int x=548+i*5;
        int y=219+int(std::sin(.7*i)*9);
        oval(x,y,2,3,WINE);
        box(x-1,y-2,3,3,ORANGE);
    }
    crate(548,228,15,BROWN);
    crate(565,232,12,PETROL);
    box(583,182,6,1,SLATE);
    box(584,218,7,1,RUST);
    box(585,219,3,1,YELLOW);
    box(536,201,4,2,TEAL);
    box(556,164,2,8,MUTED);
    line(539,194,550,166,TEAL);
    line(555,201,573,190,TEAL);
    line(573,190,579,187,MUTED);
    line(530,215,541,209,RUST);
    box(529,216,8,2,ORANGE);
    box(530,216,4,1,CREAM);
    box(528,218,1,9,DARK_BACKGROUND);
    spill(533,216,17,21,3);
}

void paintwork() {
    // Tide scours the paint away at the waterline. Wide streaks follow
    // seams and the facets reflected from the sheds across the harbour.
    poly({{333,237},{352,237},{364,264},{351,259},{343,253}},DENIM);
    poly({{342,255},{357,257},{374,268},{348,264}},SELECTION);
    line(335,241,344,257,SLATE);
    line(345,261,359,264,MUTED);
    line(345,247,361,249,SELECTION);
    box(347,244,8,1,MUTED);
    box(354,252,5,2,MUTED);
    box(355,256,11,1,DENIM);
    path({{350,262},{373,265},{405,265}},LIGHTER_BACKGROUND);
    line(365,255,377,260,DENIM);
    box(362,254,5,1,SLATE);
    box(371,263,13,1,DENIM);
    box(390,261,7,1,DENIM);
    for(int i=0;i<4;++i) {
        int y=261+2*i;
        box(416+4*i,y,35-7*i,1,PLUM);
        box(423+2*i,y,10-2*i,1,WINE);
    }
    poly({{415,249},{444,249},{441,256},{435,261},{422,260}},INDIGO);
    box(421,251,17,2,PLUM);
    box(423,254,8,2,WINE);
    box(437,256,5,1,PLUM);
    box(425,258,13,1,PLUM);
    box(441,263,9,1,DENIM);
    box(414,266,21,1,INDIGO);
    box(465,265,20,1,LIGHTER_BACKGROUND);
    box(475,262,23,1,SELECTION);
    box(491,264,12,2,INDIGO);
    box(534,262,8,1,PETROL);
    box(539,264,21,1,DENIM);
    box(547,266,11,1,PETROL);
    box(530,262,14,1,LIGHTER_BACKGROUND);
    line(568,265,576,261,PETROL);
    path({{349,269},{373,274},{424,274}},WINE);
    box(369,275,27,1,ROSE);
    box(374,275,11,1,RUST);
    box(398,276,13,1,WINE);
    box(433,272,14,1,WINE);
    box(436,275,28,1,BACKGROUND);
    box(446,274,41,1,INDIGO);
    box(471,273,6,1,WINE);
    box(475,271,16,1,WINE);
    box(485,271,8,1,ROSE);
    box(507,276,23,1,BACKGROUND);
    box(526,275,15,1,INDIGO);
    line(543,272,566,271,INDIGO);
    box(555,273,9,1,INK);
    box(515,270,11,1,WINE);
    box(528,269,19,1,WINE);
    box(531,270,10,1,ROSE);
    box(533,272,14,1,WINE);
    box(510,274,9,1,INDIGO);
    box(536,274,7,1,SELECTION);
    box(544,275,13,1,INDIGO);
    line(554,276,563,275,PETROL);
    line(562,274,570,268,SELECTION);
    box(558,272,4,1,PLUM);
    box(550,270,8,1,DENIM);
    path({{354,272},{373,277},{390,277}},BROWN);
}

void deckLamp() {
    // Search beam falling away over the bows. Only the foreground haze
    // carries the pale light, with the quay still visible through it.
    for(int i=2;i<67;++i) {
        int y=172+i;
        int x=390-7*i/6;
        int width=3+i/4;
        for(int j=-width;j<=width;++j) {
            int v=std::abs(j)*12/width+i/9+std::max(0,i-53)/3;
            if(v>=14 || (v>10 && ((x+j+y)&1))) continue;
            int c=get(x+j,y);
            switch(c) {
            case DARK_BACKGROUND: case DARKER_BACKGROUND: case INK:
                c=v<=5 ? DENIM : v<10 ? INDIGO : LIGHTER_BACKGROUND;
                break;
            case BACKGROUND: case LIGHTER_BACKGROUND: case SELECTION: case PETROL:
                c=v<=6 ? MUTED : v<10 ? DENIM : INDIGO;
                break;
            case TEAL: case DENIM: case COBALT: c=v<=7 ? DARK_FOREGROUND : MUTED; break;
            case INDIGO: case PLUM: case WINE: c=v<=7 ? SLATE : MUTED; break;
            case MUTED: case SLATE: c=v<=7 ? IRIS : DARK_FOREGROUND; break;
            default: break;
            }
            dot(x+j,y,c);
        }
    }
    line(389,174,385,177,ROSE);
    line(389,173,386,176,CREAM);
    spill(388,173,16,13,3);
    box(309,238,15,1,SLATE);
    box(314,239,7,1,ROSE);
    box(303,241,9,1,WINE);
    box(311,243,8,1,ORANGE);
    box(307,244,11,1,RUST);
    box(295,246,16,1,PLUM);
    box(305,249,11,1,WINE);
    box(310,252,7,1,RUST);
    box(313,257,6,1,WINE);
}

void trawler() {
    tide::Matte mask;
    mask.clear();
    mast();
    wheelhouse();
    tackle();
    // Fo'c'sle winch and guard rails.
    for(int i=343;i<405;i+=10) box(i,222+(i-343)/4,1,14,DARK_BACKGROUND);
    for(int y : {222,227}) line(341,y,406,y+16,DARK_BACKGROUND);
    box(365,229,19,9,INK);
    oval(375,231,6,5,SELECTION);
    oval(375,231,4,4,DARK_BACKGROUND);
    box(349,217,3,17,DARK_BACKGROUND);
    box(348,217,5,2,SLATE);
    for(int x=474;x<581;x+=13) box(x,234,1,14,INK);
    box(474,234,110,1,BACKGROUND);
    box(474,240,111,1,INK);
    // Narrow boot stripe and a flared bow catching cool sky.
    poly({{322,226},{366,231},{414,246},{586,244},{582,264},
          {563,280},{370,280},{344,270}},DARKER_BACKGROUND);
    poly({{327,230},{365,235},{412,248},{583,246},{578,263},
          {565,275},{364,275},{345,268}},BACKGROUND);
    poly({{328,230},{355,235},{359,251},{392,275},{364,274},{344,267}},LIGHTER_BACKGROUND);
    poly({{566,246},{583,246},{578,264},{565,275},{541,275},{562,261}},INK);
    poly({{343,264},{383,270},{571,268},{562,277},{368,277},{347,270}},PLUM);
    poly({{344,265},{383,270},{499,269},{455,271},{372,273},{347,269}},ROSE);
    paintwork();
    path({{323,226},{366,231},{414,246},{585,244}},FOREGROUND);
    path({{326,228},{367,233},{414,248},{582,246}},MUTED);
    path({{331,231},{368,236},{411,250},{581,248}},DENIM);
    path({{327,230},{339,255},{346,266}},MUTED);
    box(336,234,11,4,SLATE);
    box(337,235,9,3,DARKER_BACKGROUND);
    line(342,237,344,242,DARKER_BACKGROUND);
    path({{341,238},{343,244},{347,244},{349,240}},INK);
    for(int i : {361,376,391,408,459,474,535,550}) {
        int y=i<406 ? 241+(i-360)/4 : 254;
        box(i,y,9,5,INK);
        box(i+1,y+1,7,2,DARKER_BACKGROUND);
        box(i+1,y+4,6,1,DENIM);
    }
    for(int i=381;i<577;i+=17) {
        int y=254+rnd(0,3);
        box(i,y,1,11,INK);
        if(chance(48)) box(i+1,y+2,1,6,LIGHTER_BACKGROUND);
    }
    path({{348,218},{353,218},{353,220}},SLATE);
    line(349,224,372,230,RUST);
    box(371,225,8,1,MUTED);
    box(376,228,5,1,SLATE);
    box(376,231,2,2,SLATE);
    box(377,234,4,1,WINE);
    box(474,235,12,1,MUTED);
    box(526,234,16,1,RUST);
    box(535,240,9,1,WINE);
    box(528,245,23,1,ORANGE);
    spill(533,239,19,22,2);
    // Rope bumpers, paint wear beneath scuppers, reflected cabin light.
    box(421,246,25,2,RUST);
    box(426,246,13,1,ORANGE);
    box(428,251,9,1,WINE);
    box(427,254,5,2,PLUM);
    for(int x : {389,412,452,509,526,568}) {
        int y=x==389 ? 253 : 257+x%6;
        int r=x==526 ? 5 : x==389 || x==568 ? 6 : x==452 ? 8 : 7;
        int hinge=x==389 ? 238 : 245;
        line(x-4,hinge,x-1,y-r,MUTED);
        line(x+4,hinge,x+1,y-r,DARKER_BACKGROUND);
        fender(x,y,r);
        if(x==452 || x==412 || x==526) {
            box(x-3,y-r,5,1,RUST);
            box(x-2,y-r,3,1,ORANGE);
            box(x-3,y+r-1,3,1,WINE);
            box(x+1,y-r-2,2,2,PLUM);
        }
    }
    for(int i : {482,490}) box(i,238,2,33,INK);
    for(int y=239;y<=269;y+=5) box(482,y,10,1,MUTED);
    box(481,240,2,29,DENIM);
    box(490,244,2,9,SLATE);
    box(491,254,1,4,MUTED);
    box(482,269,10,1,SLATE);
    mask.composite();
    signal(426,66);
    signal(555,155);
    tide::reflect(280,false,318,594,&mask,68);
    box(366,280,197,3,DARKER_BACKGROUND);
    box(358,281,22,1,MUTED);
    box(351,283,14,1,DENIM);
    box(555,280,18,1,SLATE);
    box(566,282,13,1,DENIM);
    for(int x=372;x<566;x+=rnd(14,32)) {
        box(x,280,rnd(7,23),1,PLUM);
        box(x-4,282,rnd(3,13),1,LIGHTER_BACKGROUND);
    }
    box(369,278,11,1,ROSE);
    box(378,281,7,1,ROSE);
    tide::shaft(431,281,72,14,ORANGE,RUST,WINE);
}

void tug() {
    tide::Matte mask;
    mask.clear();
    box(40,192,9,32,DARK_BACKGROUND);
    box(38,191,13,3,INK);
    box(40,198,9,5,ROSE);
    box(42,198,3,5,RED);
    box(41,194,1,21,MUTED);
    box(41,198,1,4,ORANGE);
    box(42,204,6,1,PLUM);
    box(40,191,9,1,SLATE);
    box(48,192,3,2,RUST);
    box(37,185,2,8,INK);
    box(37,185,2,1,SLATE);
    box(62,172,2,36,DARK_BACKGROUND);
    box(60,171,5,3,INK);
    box(61,169,3,2,RED);
    box(56,180,14,1,INK);
    line(63,182,89,217,INK);
    line(63,182,22,218,INK);
    box(61,172,1,17,DENIM);
    box(49,187,9,2,DARK_BACKGROUND);
    box(50,187,6,1,FOREGROUND);
    box(53,188,2,5,INK);
    box(59,183,9,1,SLATE);
    box(57,184,1,8,DARK_BACKGROUND);
    box(67,185,1,7,DARK_BACKGROUND);
    box(73,180,1,12,DARK_BACKGROUND);
    box(70,185,1,7,BACKGROUND);
    box(50,194,26,27,INK);
    box(53,195,21,20,MUTED);
    box(48,192,31,3,DARK_BACKGROUND);
    box(51,191,24,1,SLATE);
    box(51,197,24,8,DARK_BACKGROUND);
    for(int x=52;x<75;x+=6) {
        box(x,198,4,6,ORANGE);
        box(x,198,4,2,CREAM);
    }
    box(52,200,1,4,RUST);
    box(58,202,4,2,RUST);
    box(66,198,1,4,BROWN);
    box(70,201,2,3,WINE);
    box(72,202,2,2,BROWN);
    box(48,194,30,1,WINE);
    box(52,195,9,1,RUST);
    box(58,206,12,1,DENIM);
    box(72,206,5,1,ROSE);
    box(46,207,35,2,SELECTION);
    box(58,210,6,9,INK);
    box(60,211,3,8,RUST);
    box(67,211,4,4,ORANGE);
    box(69,211,1,4,BROWN);
    // Towing winch, towing posts, handles and a coaming ahead of the cab.
    box(18,209,22,8,INK);
    box(21,209,7,2,DENIM);
    for(int i : {25,33}) {
        oval(i,212,4,4,BACKGROUND);
        oval(i,212,3,3,MUTED);
        oval(i,213,3,2,DENIM);
        oval(i,212,2,2,DARK_BACKGROUND);
    }
    box(45,208,4,9,PLUM);
    box(43,211,7,1,MUTED);
    box(44,214,5,1,SLATE);
    box(77,206,1,10,SLATE);
    box(79,210,10,5,BACKGROUND);
    box(79,209,8,2,SLATE);
    box(86,208,4,1,RUST);
    box(93,206,2,9,BACKGROUND);
    box(92,206,4,1,MUTED);
    for(int x=16;x<96;x+=10) box(x,213,1,9,DARK_BACKGROUND);
    box(15,214,81,1,DARK_BACKGROUND);
    poly({{10,218},{63,218},{107,213},{96,230},{87,234},{21,234}},DARKER_BACKGROUND);
    poly({{13,221},{62,221},{103,216},{96,229},{21,229}},PETROL);
    poly({{65,221},{103,216},{95,226},{88,227}},SELECTION);
    poly({{83,220},{103,216},{98,222},{93,225}},TEAL);
    box(16,222,54,1,SELECTION);
    box(28,225,17,1,TEAL);
    box(18,229,78,1,BACKGROUND);
    box(28,230,42,1,INK);
    box(22,233,29,1,SELECTION);
    path({{10,218},{63,218},{107,213}},SLATE);
    path({{17,227},{72,227},{98,225}},CYAN);
    path({{69,219},{99,215},{104,215}},ICE);
    for(int i : {17,48,67,93}) {
        int h=i==93 ? 217 : 222;
        box(i,h,5,2,DARK_BACKGROUND);
        box(i,h+2,4,1,TEAL);
    }
    box(51,218,15,1,RUST);
    box(61,218,4,1,ORANGE);
    for(int i : {26,37,60,79,90}) {
        int y=i==37 ? 226 : i<76 ? 224 : 221;
        int radius=i==79 ? 5:4;
        line(i-2,y-7,i,y-4,INK);
        fender(i,y,radius);
        box(i-1,y-radius,3,1,i==60 ? RUST : SLATE);
    }
    box(73,192,6,2,ROSE);
    box(74,191,4,2,CREAM);
    box(76,195,1,10,RUST);
    // Light only the solid boat surfaces.
    spill(75,193,12,9);
    spill(62,214,10,11);
    mask.composite();
    signal(62,170);
    tide::reflect(234,false,3,113,&mask);
    tide::shaft(62,234,71,5,BRIGHT_YELLOW,RUST,WINE);
    box(13,234,32,1,DENIM);
    box(21,236,8,1,TEAL);
    box(70,234,28,1,SLATE);
    box(89,233,16,1,TEAL);
    box(97,232,8,1,CYAN);
    wire(-5,214,27,219,7,DARK_BACKGROUND);
    wire(103,214,141,205,8,INK);
}

void jetty() {
    poly({{397,359},{639,303},{639,359}},DARKER_BACKGROUND);
    poly({{430,359},{639,312},{639,359}},INK);
    int plank=0;
    for(int x=440;x<670;x+=24,++plank) {
        int y=359-(x-430)*47/209;
        int n=plank%3;
        line(x+12,y+2,x+31+5*n,y+7+n,BACKGROUND);
        line(x+29,y+1,x+42+3*n,y+4+n,LIGHTER_BACKGROUND);
        line(x+41,y+7,x+77,y+16,BACKGROUND);
        line(x+23,y+3,x+46,y+9,DARK_BACKGROUND);
        line(x+57,y+12,x+75+2*n,y+17,DARK_BACKGROUND);
        box(x+18,y+1,3,1,DENIM);
        line(x,y,x+123,y+32,DARKER_BACKGROUND);
        line(x+6,y,x+124,y+30,BACKGROUND);
        box(x+24,y+4,20,1,BACKGROUND);
    }
    // Reflections lie in the hollows between wet planks.
    path({{529,344},{546,348},{561,348},{573,351}},SELECTION);
    path({{551,348},{558,351},{570,352},{576,354}},INDIGO);
    path({{544,347},{551,347},{556,348}},PLUM);
    path({{569,354},{585,358},{598,358}},SELECTION);
    path({{551,337},{557,336},{561,337},{569,338},{583,342}},LIGHTER_BACKGROUND);
    line(544,340,562,344,PLUM);
    line(549,340,557,342,WINE);
    line(458,355,478,359,PLUM);
    box(578,356,9,1,DENIM);
    box(590,358,7,1,INDIGO);
    line(604,349,639,357,SELECTION);
    line(604,348,616,351,DENIM);
    line(623,339,639,343,PETROL);
    box(630,336,8,1,TEAL);
    line(397,359,639,303,DENIM);
    line(407,359,639,306,LIGHTER_BACKGROUND);
    for(int i=0;i<6;++i) {
        line(445+2*i,352,460+2*i,348,WINE);
        line(555+2*i,326,571+2*i,322,RUST);
        line(591+2*i,317,607+2*i,313,WINE);
    }
    for(int x : {507,608}) {
        int y=359-(x-430)*47/209+7;
        oval(x+4,y+5,24,5,DARKER_BACKGROUND);
        oval(x,y,15,5,BACKGROUND);
        box(x-14,y-3,29,5,DARKER_BACKGROUND);
        box(x-9,y-20,18,20,DARKER_BACKGROUND);
        box(x-8,y-19,4,17,SELECTION);
        box(x+5,y-19,2,18,INK);
        oval(x,y-19,13,5,DARKER_BACKGROUND);
        oval(x,y-22,13,4,MUTED);
        oval(x+2,y-21,11,4,LIGHTER_BACKGROUND);
        box(x-8,y-25,12,1,DARK_FOREGROUND);
        box(x-6,y-26,9,1,SLATE);
        box(x-11,y-24,6,1,x==507 ? RUST : TEAL);
        box(x-8,y-21,12,1,SELECTION);
        box(x-7,y-23,8,1,DENIM);
        box(x+5,y-21,4,1,DENIM);
        box(x-12,y-18,4,2,PLUM);
        box(x-8,y-16,3,1,WINE);
        box(x-7,y-2,10,1,BACKGROUND);
        box(x-3,y,12,1,INK);
        box(x-14,y-2,5,1,DENIM);
        for(int u : {-11,10}) {
            box(x+u,y-3,2,3,INK);
            box(x+u,y-3,2,1,SLATE);
        }
        for(int j=0;j<3;++j) {
            line(x-10,y-13+j*3,x+9,y-10+j*3,PLUM);
            line(x-10,y-14+j*3,x-1,y-13+j*3,RUST);
            line(x-1,y-13+j*3,x+7,y-12+j*3,WINE);
            box(x-6+j,y-13+j*3,4,1,BROWN);
        }
    }
    for(int j=0;j<3;++j) {
        wire(339,235+j,498,338+j,16,j==0?SLATE:DARKER_BACKGROUND);
    }
    for(int i=1;i<157;i+=4) {
        double f=i/159.;
        int x=339+i,y=int(235.5+103*f+64*f*(1-f));
        line(x,y+2,x+1,y+1,(i<36 || i>135) ? PLUM : SELECTION);
        if(i>66 && i<119) line(x,y,x+1,y,WINE);
        if(i>78 && i<110) dot(x+1,y,RUST);
    }
    // For the steep aft line sample by height, including the thin glint.
    // Its catenary is parameterised by y = 70t + 16t(1-t).
    for(int i=0;i<=70;++i) {
        double f=(86-std::sqrt(86*86-64.*i))/32.;
        int x=int(574.5+26*f);
        box(x,244+i,3,1,DARKER_BACKGROUND);
        dot(x,244+i,i<57 ? SLATE : WINE);
        if(i%4<=1) dot(x+1,244+i,SELECTION);
    }
    line(600,314,604,315,RUST);
    box(603,316,5,1,PLUM);
}

void haze() {
    auto air=city::weather[2];
    air.far=TEAL;
    air.farSide=COBALT;
    air.mid=COBALT;
    air.midSide=DENIM;
    air.near=PETROL;
    air.nearSide=SELECTION;
    air.bands[6]=CYAN;
    air.cool=CYAN;
    auto prev=state;
    seed(117);
    for(int z=0;z<3;++z) {
        for(int x=-6;x<W;) {
            int w=rnd(10+z*5,17+z*8);
            int roof=rnd(108,143)+z*19;
            if(x>360 && x<475) roof+=20;
            city::block(x,roof,w,208,z,air);
            x+=w-rnd(0,3);
        }
    }
    state=prev;
}

void scud() {
    // The wind is carrying thin streaks of low cloud in from the bay.
    path({{13,69},{30,69},{31,68},{62,68},{65,67},{71,67}},DENIM);
    box(18,71,14,1,COBALT);
    box(56,70,8,1,COBALT);
    box(76,68,12,1,DENIM);
    path({{224,53},{244,53},{246,52},{258,52},{262,51},{282,51}},SELECTION);
    box(229,55,11,1,COBALT);
    box(241,54,13,1,DENIM);
    box(256,55,4,1,DENIM);
    path({{331,99},{351,99},{354,98},{389,98},{393,97},{396,97}},COBALT);
    box(339,100,22,1,TEAL);
    box(347,102,15,1,CYAN);
    box(374,100,20,1,COBALT);
    box(403,99,11,1,COBALT);
    path({{453,55},{479,55},{481,56},{495,56},{498,57},{532,57}},SELECTION);
    box(469,58,35,1,COBALT);
    box(482,59,15,1,DENIM);
    box(501,60,19,1,DENIM);
    box(588,46,29,1,DENIM);
    box(598,47,38,1,SELECTION);
    box(594,49,14,1,COBALT);
}

void reflections() {
    // Port lamps throw relatively steady columns across the sheltered
    // basin, punctuated by the long facets of an occasional swell.
    tide::reflect(211,false);
    for(int x : {10,51,82,102,134,165,206,232,282}) {
        tide::shaft(x,211,rnd(61,134),9,ORANGE,RUST,WINE);
    }
    for(int x : {318,357,415,489,566,611})
        tide::shaft(x,211,rnd(57,112),8,ICE,CYAN,TEAL);
    for(int x : {135,222,285}) {
        int k=x==222 ? 9 : 4;
        int endpoint=x==222 ? 114 : x==135 ? 66 : 84;
        for(int d=3;d<endpoint;d+=1+rnd(0,1+d/23)) {
            int w=k+k*d/60;
            int l=rnd(2,w+1), pos=x-l/2+rnd(-w/2,w/2);
            int c=d<19 ? ORANGE : d<29 ? RUST : d<69 ? WINE : PLUM;
            box(pos,211+d,l,1,c);
            if(d<24 && l>5) box(pos+2,211+d,l-4,1,BRIGHT_YELLOW);
            if(d>40 && chance(42)) box(pos-6,212+d,l+3,1,INDIGO);
        }
    }
    for(int i=0;i<7;++i) {
        int y=282+i*11+rnd(-4,4);
        int x=rnd(16,281);
        int size=rnd(24,57);
        box(x,y,size,1,LIGHTER_BACKGROUND);
        box(x+4,y+1,size/2,1,DENIM);
        box(x-11,y-1,14,1,INDIGO);
        box(x+size-7,y+1,12,1,PETROL);
    }
}

void joinFacets() {
    // A reflected stay sometimes just touches a wavelet. Merge the
    // resulting isolated cell into the longer of the adjacent strokes.
    for(int y=239;y<H-1;++y) for(int x=2;x<W-2;++x) {
        if(y<286 && x>=317 && x<595) continue;
        int c=get(x,y);
        if(c==get(x-1,y) || c==get(x+1,y) || c==get(x,y-1) || c==get(x,y+1))
            continue;
        int side=get(x+1,y)==get(x+2,y) ? 1 : -1;
        dot(x,y,get(x+side,y));
    }
}
}

void port() {
    using namespace soundings;
    seed(1439);
    sky(158,2,726);
    scud();
    haze();
    gantry(604,123,98,PETROL);
    gantry(362,158,64,DENIM);
    Crane{308,205,42,false}.draw();
    Crane{221,205,68,false}.draw();
    Crane{55,204,99,true}.draw();
    tide::gull(293,64,5,ICE);
    tide::gull(303,60,4,FOREGROUND);
    tide::gull(329,73,5,ICE);
    docks();
    reflections();
    tug();
    deckLamp();
    trawler();
    joinFacets();
    jetty();
}
