// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "tide.h"

namespace crossing {
// Longitudinal sections meet on the water's horizon. Heights above
// the track are given at the scale of the driving cab.
int Y(int x,int h=0) {
    return 261-std::lround((835+x)*(80+h)/1320.);
}
void strip(int l,int r,int base,int top,int color) {
    for(int x=l;x<=r;++x) rect(x,Y(x,top),x,Y(x,base),color);
}
void railLine(int l,int r,int h,int color) {
    line(l,Y(l,h),r,Y(r,h),color);
}
void brace(int a,int bottom,int b,int top,int width,int color) {
    for(int j=0;j<width;++j) line(a+j,Y(a,bottom),b+j,Y(b,top),color);
}

void catenary() {
    railLine(-1,640,64,BACKGROUND);
    int prev=-110;
    for(int pole : {48,251,552,1000}) {
        int m=Y(pole,79);
        wire(prev,Y(prev,79),pole,m,(pole+835)/93,BACKGROUND);
        for(int i=1;i<7;++i) {
            int x=prev+(pole-prev)*i/7;
            int y=Y(x,79)+(pole+835)*4*i*(7-i)/(93*49);
            if(y<Y(x,64)) line(x,y,x,Y(x,64),INDIGO);
        }
        prev=pole;
        if(pole>640) break;
        int foot=Y(pole);
        rect(pole-2,m-11,pole+1,foot,DARK_BACKGROUND);
        line(pole-2,m-11,pole-2,foot,MUTED);
        rect(pole+1,m-7,pole+2,foot,INK);
        for(int j=m-5;j<foot;j+=11) {
            box(pole-3,j,7,2,BACKGROUND);
            box(pole-3,j,2,1,SLATE);
        }
        path({{pole-23,m+13},{pole,m-1},{pole-4,m+16},{pole-26,m+16}},DARK_BACKGROUND);
        line(pole-19,m+12,pole,m+1,DARK_BACKGROUND);
        line(pole-4,m+1,pole+7,m+1,INK);
        for(int j=-4;j<4;j+=2) box(pole-9+j,m+4-j/2,2,4,BACKGROUND);
        box(pole-1,m-13,2,3,SLATE);
        if(pole==552) {
            for(int i=0;i<2;++i) {
                wire(251,Y(251,69+i*2),552,Y(552,69+i*2),11+i,BACKGROUND);
                wire(552,Y(552,69+i*2),665,Y(665,69+i*2)+12,3+i,INK);
            }
            box(pole-6,m+10,15,3,DARK_BACKGROUND);
            box(pole+3,m+14,5,15,INK);
            box(pole+5,m+15,2,10,MUTED);
            box(pole-9,m+14,5,6,DARK_BACKGROUND);
            box(pole-3,foot-9,8,10,DARKER_BACKGROUND);
        }
    }
}

// A coach in elevation. Coupled cars diminish in size down the line.
void car(int l,int r,bool motor) {
    auto x=[=](int dx){return l+(r-l)*dx/188;};
    auto band=[&](int a,int b,int low,int hi,int c){strip(x(a),x(b),low,hi,c);};

    // Bellows, suspension boxes, bogies and the shadowed running gear.
    band(-6,188,9,40,DARKER_BACKGROUND);
    band(-6,-2,24,32,INK);
    for(int d : {13,144}) {
        band(d-4,d+34,3,9,DARKER_BACKGROUND);
        for(int hub : {d+4,d+26}) {
            int k=x(hub), y=Y(k,4), radius=Y(k,0)-y;
            oval(k,y,radius,radius,DARKER_BACKGROUND);
            oval(k,y,radius-1,radius-1,BACKGROUND);
            box(k-1,y-1,3,2,DARK_BACKGROUND);
        }
        band(d+7,d+22,4,6,LIGHTER_BACKGROUND);
        band(d+10,d+18,5,6,SELECTION);
        band(d-3,d+2,7,7,SLATE);
    }
    for(int d=50;d<140;d+=24) {
        band(d,d+20,4,9,DARK_BACKGROUND);
        band(d,d+1,5,8,DENIM);
        band(d+4,d+17,5,7,BACKGROUND);
    }

    // Car shell, roof ridge, vents and electric equipment.
    band(0,188,11,43,INDIGO);
    band(2,188,40,45,DARK_FOREGROUND);
    band(4,188,45,46,FOREGROUND);
    band(4,188,44,44,IRIS);
    band(2,188,39,41,DENIM);
    for(int d : {15,68,125}) {
        band(d,d+34,47,49,INK);
        band(d+3,d+29,48,50,DENIM);
        band(d+3,d+29,50,50,SLATE);
        for(int i=4;i<26;i+=4) band(d+i,d+i+1,48,49,BACKGROUND);
    }
    if(motor) {
        brace(x(29),48,x(12),56,2,DARKER_BACKGROUND);
        brace(x(12),56,x(27),63,2,DARKER_BACKGROUND);
        brace(x(29)+4,48,x(12)+6,56,1,INK);
        brace(x(12)+6,56,x(27)+2,63,1,INK);
        band(19,39,63,64,DARKER_BACKGROUND);
        band(20,37,64,64,MUTED);
        band(5,39,47,48,BACKGROUND);
    }
    band(1,188,21,38,INK);
    band(1,188,19,20,SLATE);
    band(1,188,13,18,PLUM);
    band(1,188,16,17,ROSE);
    band(1,188,18,18,RED);
    band(1,188,10,12,SELECTION);
    band(1,188,10,10,SLATE);

    for(int d : {6,89,171}) {
        band(d-1,d+12,11,39,BACKGROUND);
        band(d,d+11,12,38,MUTED);
        band(d,d+11,12,13,SLATE);
        band(d+5,d+6,13,39,LIGHTER_BACKGROUND);
        for(int i : {d+1,d+7}) {
            band(i,i+3,25,36,BACKGROUND);
            band(i+1,i+2,27,35,chance(60) ? YELLOW : ORANGE);
            band(i,i+3,17,18,ROSE);
        }
        band(d-1,d+12,9,10,INK);
        band(d-1,d+12,10,10,DARK_FOREGROUND);
        band(d+4,d+7,40,41,chance(30) ? BRIGHT_YELLOW : LILAC);
    }

    // Different compartments have their own curtains, riders and pools
    // of lamplight. Keep heads a cluster even on the farthest carriage.
    for(int d : {22,38,54,70,105,121,137,153}) {
        bool dim=chance(16);
        int floor=dim ? RUST : ORANGE;
        int wall=dim ? ORANGE : BRIGHT_YELLOW;
        int lit=dim ? YELLOW : CREAM;
        band(d,d+13,24,36,wall);
        band(d+1,d+12,35,37,lit);
        band(d,d+13,24,26,floor);
        band(d+12,d+13,25,36,RUST);
        if(chance(28)) band(d,d+2,25,36,RUST);
        if(chance(60)) band(d+6,d+6,33,34,RUST);
        if(chance(30)) band(d,d+13,33,34,lit);
        if(chance(76)) {
            int p=d+rnd(3,9), h=chance(40) ? 30 : 27;
            int c=chance(56) ? WINE : PLUM;
            int k=x(p);
            oval(k,Y(k,h+1),1,2,c);
            band(p-2,p+2,24,h-1,c);
            // Some riders are standing at the straps, others look out.
            if((d+l)%3==0) {
                box(k-2,Y(k,h+2),2,2,c);
                box(k-1,Y(k,h+3),3,1,BROWN);
                band(p-3,p-2,24,h-2,c);
            } else {
                box(k+1,Y(k,h+1),2,1,c);
                band(p+2,p+3,24,h-2,c);
            }
            if(chance(48)) band(d+1,d+3,24,27,WINE);
        }
        band(d,d+13,23,23,SLATE);
    }
    band(31,49,40,41,INK);
    band(32,43,40,41,BRIGHT_YELLOW);
    band(123,132,13,14,DARK_FOREGROUND);
}

void head() {
    int x=458,y=Y(458,46);
    auto p=[=](int dx,int dy){return Pt{x+dx,y+dy};};
    poly({p(-1,0),p(21,1),p(28,5),p(33,19),p(33,33),p(30,38),
          p(5,40),p(0,36)},SLATE);
    poly({p(1,2),p(22,3),p(27,6),p(31,18),p(31,32),p(5,33),p(1,27)},INK);
    poly({p(3,10),p(25,11),p(28,21),p(27,23),p(5,23)},COBALT);
    poly({p(5,11),p(16,11),p(8,22),p(6,22)},AZURE);
    poly({p(21,11),p(24,11),p(16,22),p(14,22)},TEAL);
    // Driver in profile, caught against reflected sky.
    box(x+12,y+15,3,4,INDIGO);
    box(x+12,y+15,4,1,INK);
    box(x+11,y+19,5,4,INDIGO);
    box(x+9,y+21,3,2,INDIGO);
    path({p(17,10),p(18,23),p(20,23),p(19,10)},DARK_BACKGROUND);
    path({p(10,22),p(16,17),p(14,18)},INK);
    path({p(24,22),p(27,18)},INK);
    box(x+6,y+5,16,4,DARKER_BACKGROUND);
    box(x+9,y+6,5,2,YELLOW);
    box(x+16,y+6,4,2,ORANGE);
    line(x+1,y+1,x+22,y+2,BRIGHT_FOREGROUND);
    poly({p(0,28),p(6,28),p(32,27),p(32,35),p(5,36),p(0,33)},ROSE);
    path({p(0,28),p(6,28),p(32,27)},RED);
    path({p(5,34),p(31,33)},PLUM);
    for(int a : {5,26}) {
        int b=a==5 ? 28 : 27;
        box(x+a-2,y+b-3,9,6,ROSE);
        box(x+a-1,y+b-2,7,4,BRIGHT_YELLOW);
        box(x+a-3,y+b-1,11,1,CREAM);
        box(x+a+1,y+b-3,2,5,CREAM);
        box(x+a,y+b-2,5,3,BRIGHT_FOREGROUND);
    }
    line(x+6,y+36,x+30,y+35,FOREGROUND);
    poly({p(1,35),p(7,38),p(31,37),p(29,41),p(7,42),p(2,40)},BACKGROUND);
    box(x+12,y+36,13,6,DARKER_BACKGROUND);
    box(x+15,y+37,6,3,SELECTION);
    box(x+15,y+37,5,1,MUTED);
    box(x+6,y+39,3,1,IRIS);
    box(x+27,y+38,3,1,IRIS);
}

void beam() {
    // The bright part of the cast grazes the bottom of the office blocks.
    // Blend it in discrete ramps so the buildings stay visible through it.
    int y=Y(458,46)+26;
    for(int i=0;i<45;++i) {
        int x=490+i,h=1+i/11;
        for(int j=-h;j<=h;++j) {
            int shade=i+std::abs(j)*5;
            if(shade>45) continue;
            int c=get(x,y+j);
            if(c==DARK_BACKGROUND || c==BACKGROUND || c==PETROL || c==DENIM || c==SELECTION)
                c=shade<20 ? RUST : shade<32 ? WINE : PLUM;
            else if(c==BLUE || c==ICE || c==AZURE || c==SLATE || c==MUTED)
                c=shade<16 ? CREAM : LILAC;
            dot(x,y+j,c);
        }
    }
    box(489,y,21,1,CREAM);
    box(489,y,9,1,BRIGHT_FOREGROUND);
    railLine(495,548,0,ROSE);
    railLine(503,527,0,ORANGE);
}

void girders() {
    // The shadow on the far truss shows between members of the near one.
    int start=-70;
    for(int end : {69,247,481,791}) {
        int span=end-start;
        int foot=-40;
        strip(start,end,-36,-31,BACKGROUND);
        for(int i=0;i<8;i++) {
            int a=start+span*i/8, b=start+span*(i+1)/8;
            brace(a+14,-11,b+14,-35,3,INK);
            brace(a+15,-35,b+15,-11,3,INK);
            strip(a+13,a+15,-36,-11,BACKGROUND);
        }
        for(int i=0;i<8;i++) {
            int a=start+span*i/8, b=start+span*(i+1)/8;
            int width=2+span/100;
            brace(a,-12,b,foot+3,width,DARKER_BACKGROUND);
            brace(a,foot+3,b,-12,width,DARKER_BACKGROUND);
            brace(a,-12,b,foot+3,1,SELECTION);
            brace(a,foot+3,b,-12,1,DENIM);
            strip(a-1,a+width-1,foot+2,-10,DARKER_BACKGROUND);
            railLine(a-3,a+width+3,-33,BACKGROUND);
            line(a-1,Y(a,-12),a-1,Y(a,-36),MUTED);
            int h=Y(a,-34);
            poly({{a-4,h-2},{a+width+4,h-2},{a+width+8,h+5},{a-8,h+5}},INK);
            box(a-2,h,2,1,DENIM);
            box(a+width,h,2,1,DENIM);
        }
        strip(start,end,foot,foot+4,DARKER_BACKGROUND);
        railLine(start,end,foot+4,MUTED);
        railLine(start,end,foot+2,BACKGROUND);
        start=end;
    }
    strip(0,639,-12,-1,DARKER_BACKGROUND);
    railLine(0,639,0,IRIS);
    railLine(0,639,-2,DENIM);
    strip(0,639,-9,-6,INK);
    railLine(0,639,-6,SELECTION);
    railLine(0,639,-12,BACKGROUND);
    for(int x=0;x<W;x+=8+x/108) {
        strip(x,x+1,-11,-4,DENIM);
        strip(x+2,x+3,-11,-4,DARKER_BACKGROUND);
        strip(x,x+3,-2,-1,BACKGROUND);
        strip(x,x+1,-4,-4,SLATE);
        strip(x,x+1,-10,-10,MUTED);
    }
    // Narrow service walk and its two rails.
    for(int x=0;x<W;x+=16+x/64) {
        strip(x,x+1,-5,7,DARKER_BACKGROUND);
        box(x,Y(x,7),2,1,MUTED);
    }
    railLine(0,639,6,DARK_BACKGROUND);
    railLine(0,639,3,BACKGROUND);
    // Pools of window light on the rails. Pick up the same warm ink as
    // the compartment above, broken by the ties and suspension boxes.
    for(int x=0;x<490;x++) {
        int c=get(x,Y(x,34));
        if(c==BRIGHT_YELLOW || c==ORANGE || c==CREAM || c==YELLOW) {
            if(x%8!=0) dot(x,Y(x,1),x%8<4?RUST:WINE);
            if(x%11<7) dot(x,Y(x,-2),PLUM);
            if((x/11)%2==0) dot(x,Y(x,-6),WINE);
        }
    }
    for(int x:{86,178,304,361,420,506,587}) {
        int y=Y(x,-11);
        box(x-5,y-2,10,3,BACKGROUND);
        box(x-4,y,8,1,MUTED);
        box(x-2,y+1,4,2,ROSE);
        box(x-1,y+1,2,1,CREAM);
        for(int i=0;i<=9;i++) {
            int u=x+i/3;
            for(int j=-4-i/2;j<=4+i/2;j++) {
                int c=get(u+j,y+i+3);
                if(c==DARKER_BACKGROUND || c==INK) dot(u+j,y+i+3,i<4?PLUM:SELECTION);
                if(c==DENIM || c==SELECTION) dot(u+j,y+i+3,i<4?RUST:PLUM);
            }
        }
    }
}

void pier(int x,int w,int bottom) {
    int top=Y(x,-40);
    int l=x-w, r=x+w;
    tide::Matte mask;
    rect(l-6,top,r+8,top+6,DARKER_BACKGROUND);
    rect(l-4,top+5,r+6,top+10,DARK_BACKGROUND);
    rect(l,top+8,r,bottom,INK);
    rect(r-6,top+8,r+3,bottom,BACKGROUND);
    line(r+3,top+8,r+3,bottom,SLATE);
    for(int y=top+11;y<bottom-6;y+=5) {
        box(l,y,w*2+3,1,DARK_BACKGROUND);
        for(int i=l+(y%2)*5;i<r-6;i+=10) box(i,y,1,5,DARK_BACKGROUND);
        box(r-6,y+1,9,1,SELECTION);
        if(chance(47)) box(r-6,y+2,rnd(2,6),1,SELECTION);
    }
    rect(l-3,bottom-6,r+6,bottom,DARKER_BACKGROUND);
    box(r-5,bottom-6,12,1,DENIM);
    box(l-6,top+4,2*w+14,1,SELECTION);
    box(r-2,top+4,11,1,DARK_FOREGROUND);
    for(int a : {l,r-3}) {
        box(a,top-4,5,5,BACKGROUND);
        box(a,top-3,3,2,MUTED);
    }
    line(l+4,top+9,l+4,bottom-8,SELECTION);
    line(l+8,top+9,l+8,bottom-8,SELECTION);
    for(int y=top+9;y<bottom-7;y+=3) box(l+4,y,5,1,SELECTION);
    box(l-3,bottom-8,15,2,BACKGROUND);
    box(l-3,bottom-8,15,1,MUTED);
    box(l-3,bottom-12,1,4,DENIM);
    box(l+11,bottom-12,1,4,DENIM);
    box(l-3,bottom-12,15,1,DENIM);
    box(l+11,bottom-12,3,2,ROSE);
    box(r-4,top+5,7,5,INK);
    box(r-3,top+6,5,3,ROSE);
    box(r-2,top+6,3,2,BRIGHT_RED);
    for(int j=0;j<10;j++) {
        int u=j<5?r+1:r+2;
        box(u-3,top+8+j,5,1,j<4?WINE:PLUM);
        if(j<6) box(u,top+8+j,1,1,ROSE);
    }
    for(int j=bottom-19;j<bottom-3;j+=4) {
        box(l+1,j,2,1,MUTED);
        box(r-9,j-2,6,1,SELECTION);
    }
    box(l+1,bottom-2,w+2,1,INDIGO);
    tide::reflect(bottom,true,l-9,r+10,&mask);
    tide::shaft(r-1,bottom,24,5,RED,ROSE,PLUM);
    box(l-9,bottom+1,w*2+20,1,DARK_BACKGROUND);
    box(l-13,bottom+1,7,1,MUTED);
    box(r+5,bottom,11,1,SLATE);
}

void tender() {
    // A river shuttle just entering the pool of warm light under the lead car.
    // Water struck by the bow goes silver, then picks up the lights astern.
    for(int i=0;i<8;i++) {
        int x=rnd(274,330), y=291+(340-x)/6+rnd(-2,3);
        box(x,y,rnd(12,26),1,i%2?INDIGO:SLATE);
        box(x-3,y+1,rnd(4,16),1,i%2?COBALT:MUTED);
    }
    path({{280,303},{296,301},{316,298},{331,294},{349,293}},AZURE);
    path({{297,306},{319,300},{335,298},{352,295}},MUTED);
    box(280,304,13,1,COBALT);
    box(311,299,9,1,FOREGROUND);
    tide::Matte mask;
    mask.clear();
    poly({{327,283},{370,283},{396,279},{387,290},{381,293},
          {335,293},{330,290}},DARKER_BACKGROUND);
    poly({{329,285},{367,285},{393,281},{386,289},{378,291},
          {335,291}},INDIGO);
    poly({{330,287},{376,287},{390,284},{384,290},{334,291}},BACKGROUND);
    line(331,289,362,289,ROSE);
    line(362,289,386,287,WINE);
    path({{328,283},{370,283},{395,279}},SLATE);
    path({{363,283},{384,281},{395,279}},BLUE);
    box(336,286,3,4,DARKER_BACKGROUND);
    box(376,285,3,4,DARKER_BACKGROUND);
    // Low passenger saloon, a stairwell, railing and raised wheelhouse.
    box(335,273,42,11,DARK_BACKGROUND);
    box(337,275,38,7,PLUM);
    for(int x=338;x<=370;x+=6) {
        int c=x==350 || x==356?RUST:BRIGHT_YELLOW;
        box(x,276,4,5,c);
        box(x,276,4,1,CREAM);
        if(x!=356 && x!=368) box(x+1,279,2,2,WINE);
    }
    box(332,272,47,2,INK);
    box(333,272,44,1,SLATE);
    box(337,282,38,1,RUST);
    box(357,263,18,10,DARK_BACKGROUND);
    box(359,264,15,6,COBALT);
    box(359,265,4,4,RUST);
    box(365,265,4,4,ORANGE);
    box(371,264,3,5,ICE);
    box(355,262,22,2,BACKGROUND);
    box(358,262,18,1,IRIS);
    box(348,254,1,18,INK);
    box(345,259,8,1,BACKGROUND);
    box(347,253,3,2,BRIGHT_RED);
    box(348,253,1,2,CREAM);
    line(348,259,334,272,BACKGROUND);
    line(350,259,357,267,DARK_BACKGROUND);
    box(339,269,6,3,DARK_BACKGROUND);
    box(340,269,4,1,RED);
    box(376,268,2,3,ICE);
    for(int x:{329,333,380,385,390}) box(x,x<=333?278:276,1,6,SELECTION);
    line(329,278,335,278,SLATE);
    line(376,278,391,275,MUTED);
    box(390,275,3,1,ICE);
    path({{334,272},{345,272},{346,271},{356,271}},BLUE);
    box(358,262,19,1,AZURE);
    box(360,261,7,1,ICE);
    box(358,269,12,1,RUST);
    box(361,266,2,3,PLUM);
    box(367,267,2,2,BROWN);
    box(333,273,4,2,COBALT);
    line(348,260,344,268,SLATE);
    box(330,282,3,1,BRIGHT_RED);
    box(342,284,16,1,RUST);
    box(332,286,4,1,ROSE);
    box(365,285,6,1,TEAL);
    box(362,275,1,7,BROWN);
    box(347,278,1,3,WINE);
    box(377,273,2,2,CREAM);
    box(384,278,5,1,TEAL);
    mask.composite();
    tide::reflect(293,true,325,397,&mask,92);
    for(int x:{340,346,354,365,371}) {
        for(int h=7;h<25;h+=rnd(2,4)) {
            int y=293+h, a=x+rnd(-3,3);
            box(a-2,y,rnd(3,7),1,h==7?WINE:h<18?RUST:ROSE);
            if(chance(42)) box(a,y,rnd(2,4),1,h<16?ORANGE:YELLOW);
        }
    }
    box(326,294,56,1,INK);
    box(331,293,19,1,SLATE);
    line(370,293,385,292,TEAL);
    line(388,289,395,287,ICE);
    line(382,293,391,290,BLUE);
    box(375,294,12,1,AZURE);
    box(315,295,18,1,SLATE);
    box(324,294,12,1,ICE);
    box(333,296,16,1,AZURE);
    box(320,297,8,1,BLUE);
    box(397,290,4,1,IRIS);
    line(380,294,393,290,CYAN);
    box(395,289,3,1,ICE);
    line(383,296,393,295,COBALT);
    box(330,296,8,1,SLATE);
    box(299,302,8,1,AZURE);
    box(332,300,12,1,WINE);
    box(340,303,7,1,RUST);
}

// On a wind-ruffled river the visible image is broken into narrow shelves.
// Each shelf sees a different elevation on the train. Keep the spacing of
// the actual glass and doors, narrowing the image at the more distant end.
void expressReflection() {
    auto old=state;
    seed(3807);
    for(int y=286;y<360;++y) {
        int slope=rnd(-2,2), swell=rnd(-3,3);
        for(int a=-9;a<504;) {
            int len=rnd(21,51);
            int shift=slope+rnd(-2,2);
            int bend=swell+rnd(-2,1);
            int illumination=rnd(0,99);
            if(illumination<9) { a+=len; continue; }
            for(int i=0;i<len;i++) {
                int x=a+i;
                if(x<0||x>497) continue;
                int mid=261+int(.67*(261-Y(x,30)));
                int distance=y-mid;
                if(distance<-23 || distance>20) continue;
                bool core=std::abs(distance)<=6;
                int u=std::clamp(x+(core?shift/2:shift*2),0,491);
                int sy=Y(u,31)-int(.66*distance)+(core?bend/2:bend*2);
                int c=get(u,sy);
                bool bulb=c==BRIGHT_FOREGROUND || c==CREAM;
                bool light=bulb || c==ORANGE || c==YELLOW || c==BRIGHT_YELLOW;
                int col;
                if(light) {
                    col=illumination>70?ORANGE:illumination>27?RUST:WINE;
                    if(core && illumination>=54) col=ORANGE;
                    if(bulb && illumination>53) col=BRIGHT_YELLOW;
                    if(std::abs(distance)>11 && !bulb) col=illumination>60?RUST:WINE;
                } else if(c==RUST || c==BROWN || c==WINE) {
                    col=illumination>60?WINE:PLUM;
                } else if(c==RED || c==ROSE) {
                    col=illumination>58?ROSE:WINE;
                } else if(c==PLUM || c==INK || c==INDIGO || c==DARKER_BACKGROUND) {
                    col=illumination<55?BACKGROUND:LIGHTER_BACKGROUND;
                } else continue;
                dot(x,y,col);
            }
            a+=len;
        }
    }
    // Two headlamps stretch farther out on the water. The track interrupts
    // their shafts, and the leading edges of the nearest facets turn pink.
    for(int x:{463,487}) for(int h=-19;h<26;h+=rnd(2,4)) {
        int y=337+h;
        int w=rnd(2,10),a=x+rnd(-7,5);
        box(a-w/2,y,w+4,1,WINE);
        box(a-w/2,y,w,1,std::abs(h)<14?ORANGE:ROSE);
        if(std::abs(h)<12 && chance(55)) box(a-w/2+1,y,3,1,CREAM);
    }
    for(int i=0;i<28;i++) {
        int x=rnd(3,505), y=rnd(307,359);
        int w=rnd(7,24);
        box(x,y,w,1,pick({LIGHTER_BACKGROUND,INDIGO,SELECTION}));
        if(chance(35)) box(x+1,y+1,w/2,1,PLUM);
    }
    // Cold foreground streaks beyond the bridge's shadow, and a narrow
    // return from the glass garden to the left of the central pier.
    for(int x:{113,135,163,533,591,614}) {
        for(int y=rnd(272,290);y<360;y+=rnd(2,6)) {
            int w=rnd(3,6+(y-261)/9),j=x+rnd(-9,8);
            bool near=y>300 && y<325 && x<190;
            if(near) continue;
            box(j-w/2,y,w,1,chance(48)?COBALT:TEAL);
            if(chance(39)) box(j,y,3+w/4,1,y<319?CYAN:AZURE);
        }
    }
    for(int y:{310,324,345,350}) {
        int u=y==310?103:y==324?180:y==345?395:225;
        box(u,y,29,1,PLUM);
        box(u-8,y+1,20,1,ROSE);
        box(u+17,y-1,19,1,RUST);
    }
    for(int i=0;i<39;i++) {
        int x=rnd(124,637),y=rnd(328,359);
        if(x<490 && y<341) continue;
        int w=rnd(15,54);
        box(x,y,w,1,pick({SELECTION,INK,LIGHTER_BACKGROUND}));
        box(x+3,y+1,w/2,1,x<490?PLUM:DENIM);
    }
    state=old;
}

// Two fluted blocks either side of a narrow ravine of sky. A cantilevered
// winter garden cuts through both blocks and projects towards the river.
void winterGarden() {
    auto save=state;
    seed(4506);
    // The short west block steps down in three planted terraces.
    poly({{93,178},{93,103},{99,103},{99,88},{105,88},{105,73},{114,73},
          {114,67},{123,67},{123,179}},SELECTION);
    box(117,67,7,110,LIGHTER_BACKGROUND);
    for(int i=0;i<3;i++) {
        box(105-i*6,74+i*15,11+i*6,13,LIGHTER_BACKGROUND);
        box(105-i*6,75+i*15,3,13,INDIGO);
        box(106-i*6,75+i*15,1,11,TEAL);
    }
    for(int n=0;n<3;n++) {
        int x=105-n*6,y=73+n*15;
        box(x,y,12+n*6,1,AZURE);
        box(x,y+2,2,63,COBALT);
        for(int i=1;i<6;i++) {
            int h=rnd(1,4);
            box(x+i,y-h,1,h,DENIM);
        }
        box(x+1,y,4,1,ICE);
    }
    for(int y=77;y<170;y+=4) {
        int left=y<91?107:y<105?101:95;
        box(left,y,117-left,2,DENIM);
        for(int x=left;x<121;x+=3) {
            if(chance(62)) box(x,y,2,1,pick({AZURE,MUTED,SLATE,TEAL,IRIS,ORANGE}));
        }
    }
    box(115,69,1,85,TEAL);
    box(117,72,1,57,CYAN);
    box(120,68,1,26,INDIGO);
    // The east block has a glazed, swept roof, cut back to reveal the ribs.
    poly({{139,165},{139,39},{143,39},{151,53},{161,62},{170,66},
          {170,151},{163,168}},LIGHTER_BACKGROUND);
    poly({{141,41},{146,53},{158,67},{159,155},{140,157}},COBALT);
    poly({{142,56},{149,65},{158,72},{158,162},{142,162}},SELECTION);
    for(int y=67;y<158;y+=4) {
        for(int x=143;x<168;x+=4) {
            if(y<70 && x>154) continue;
            int c=x>157?DENIM:MUTED;
            if(chance(58)) c=pick({AZURE,TEAL,IRIS,SLATE,SLATE,CYAN});
            if(chance(6)) c=YELLOW;
            box(x,y,2,2,c);
        }
        if(y%24==3) box(141,y+2,27,1,DENIM);
    }
    path({{139,84},{139,39},{142,39},{147,49},{155,58},{162,63},{170,66}},AZURE);
    path({{140,84},{140,42},{145,54},{155,65},{168,71}},CYAN);
    path({{143,42},{149,53},{160,63},{170,67}},BLUE);
    line(140,39,142,42,ICE);
    line(141,45,146,54,AZURE);
    line(141,50,141,61,TEAL);
    line(143,56,151,65,AZURE);
    line(145,61,149,65,TEAL);
    box(139,40,1,8,BLUE);
    line(163,67,169,71,IRIS);
    box(139,82,1,39,BLUE);
    box(152,63,2,41,COBALT);
    box(158,67,2,89,COBALT);
    box(160,70,1,27,AZURE);
    box(165,71,2,51,INDIGO);
    // Staggered buttresses transfer the garden to the two buildings.
    poly({{118,108},{126,112},{126,119},{121,130},{118,130}},INDIGO);
    poly({{133,106},{140,106},{145,147},{138,147},{138,127}},DENIM);
    line(134,108,139,128,AZURE);
    for(int i=0;i<10;i++) {
        int lo=i<3?TEAL:COBALT;
        box(109,106+i,3,1,lo);
        box(145,109+i,5,1,lo);
        box(161,108+i,2,1,lo);
    }
    box(125,68,1,29,MUTED);
    box(137,57,1,34,MUTED);
    line(125,69,120,66,SLATE);
    line(137,57,139,56,SLATE);
    for(int x=102;x<174;x++) {
        int dy=(x-140)*(x-140)/311;
        int base=108-dy;
        box(x,base-13,1,16,SELECTION);
        box(x,base-12,1,9,x<116 || x>162?TEAL:AZURE);
        box(x,base-8,1,5,COBALT);
        if(x%5==0) box(x,base-12,1,9,DENIM);
        if(x%5<3) box(x,base-6,1,2,x<112 || x>159?CYAN:LILAC);
        if(chance(52)) box(x,base-rnd(6,9),1,3,PETROL);
        box(x,base-14,1,1,BLUE);
        box(x,base-2,1,1,BRIGHT_CYAN);
        box(x,base,1,1,TEAL);
        if(x>=118 && x<=144) box(x,base-2,1,1,ICE);
    }
    for(int x:{105,169}) {
        box(x,86,1,6,SLATE);
        box(x-1,85,3,2,ROSE);
        box(x,85,1,1,BRIGHT_RED);
    }
    box(111,73,1,13,CYAN);
    box(106,88,1,3,TEAL);
    for(int x:{102,173}) box(x,90,1,14,SLATE);
    for(int x:{103,158}){
        box(x,93,2,8,COBALT);
        line(x+2,95,x+11,96,TEAL);
        line(x+4,94,x+11,95,AZURE);
        box(x+8,96,1,5,DENIM);
        box(x+11,96,1,6,DENIM);
        box(x+5,97,1,4,BLUE);
        box(x+1,101,5,1,ICE);
    }
    box(119,94,4,1,ICE);
    box(145,95,8,1,LILAC);
    line(154,108,160,107,AZURE);
    box(170,101,3,1,CYAN);
    // A lower, enclosed walkway in deep shadow.
    box(122,138,19,6,INDIGO);
    box(124,139,14,1,SLATE);
    for(int x=124;x<138;x+=3) box(x,141,2,1,AZURE);
    state=save;
}

void reeds() {
    poly({{0,313},{34,322},{51,333},{87,333},{165,359},{0,359}},DARK_BACKGROUND);
    for(int i=0;i<85;++i) {
        int x=rnd(-20,175);
        int y=324+x/4+rnd(-4,4);
        int height=rnd(11,44)-x/13;
        int dx=rnd(-3,17), c=chance(66) ? DARKER_BACKGROUND : INK;
        int tip=x+dx;
        path({{x,y+6},{x+dx/5,y-height/2},{tip,y-height}},c);
        if(chance(39)) {
            line(tip,y-height,tip+4,y-height-6,c);
            line(tip+1,y-height,tip+5,y-height-6,c);
            line(tip+3,y-height-2,tip+5,y-height-6,DENIM);
        }
        int left=chance(50)?-1:1;
        for(int j=0;j<2;++j) {
            int a=x+dx/5,b=y-height/3;
            int len=rnd(8,19)*left;
            poly({{x,y+3},{a,b},{a+len/2,b-7},{a+len,b-9},
                  {a+len/2,b-5},{a+2*left,b+2}},c);
            left=-left;
        }
    }
}
}

namespace crossing {
void bank() {
    // Cattails, in small groups with different bends, half in silhouette.
    auto rush=[](int a,int b,int x,int y,int c) {
        int mid=(a+x)/2-3;
        path({{a,b},{mid,(b+y)/2},{x,y+2}},DARKER_BACKGROUND);
        path({{a-1,b},{mid-1,(b+y)/2},{x-1,y+3}},INK);
        line(x,y+4,x+4,y-7,DARKER_BACKGROUND);
        line(x+1,y+4,x+5,y-7,DARKER_BACKGROUND);
        line(x+2,y+3,x+5,y-5,c);
        line(x+4,y-8,x+6,y-11,BACKGROUND);
        line(x+4,y-7,x+5,y-8,c);
        poly({{a-2,b},{mid-2,b-13},{mid-10,b-22},{mid-15,b-24},
              {mid-9,b-18},{a-5,b-9}},DARKER_BACKGROUND);
        path({{mid-15,b-24},{mid-10,b-22},{mid-5,b-16}},SELECTION);
        poly({{a,b},{a+5,b-10},{a+15,b-17},{a+21,b-18},
              {a+13,b-13},{a+3,b}},INK);
        line(a+8,b-12,a+18,b-17,c);
    };
    rush(10,334,13,294,PLUM);
    rush(25,340,42,301,ROSE);
    rush(41,347,49,313,WINE);
    rush(67,347,84,304,BROWN);
    rush(71,347,79,318,PLUM);
    rush(103,359,118,326,PLUM);
    poly({{0,346},{12,337},{31,336},{38,343},{47,347},{65,346},
          {93,353},{113,359},{0,359}},DARKER_BACKGROUND);
    path({{0,345},{11,338},{25,337},{33,339}},SELECTION);
    path({{43,348},{55,346},{65,347},{78,352}},BACKGROUND);
    line(57,346,65,346,PLUM);
    line(11,337,19,337,MUTED);
    poly({{0,348},{16,340},{29,341},{16,345}},BACKGROUND);
    line(15,344,21,342,LIGHTER_BACKGROUND);
}
}

void rail() {
    using namespace crossing;
    seed(9923);
    sky(188,0,804);
    // Keep the original sky through the hollow of the crescent.
    for(int i=-26;i<=26;++i) for(int j=-26;j<=26;++j) {
        int d=i*i+j*j, d2=(i-8)*(i-8)+(j+7)*(j+7);
        if(d2<420 || d>650) continue;
        if(d<=420) dot(426+i,51+j,CREAM);
        else if(d2>560) dot(426+i,51+j,d<462 ? LILAC : d<543 ? AZURE : COBALT);
    }
    city::cloud(359,81,109,4,DENIM,COBALT,AZURE);
    skyline(258,145,0,602);
    winterGarden();
    // Lamps along the far embankment.
    rect(0,256,639,261,BACKGROUND);
    for(int x=6;x<640;x+=rnd(12,38)) {
        if((x>314 && x<399) || chance(12)) continue;
        box(x,250,1,8,INDIGO);
        box(x-1,249,4,2,ROSE);
        box(x,249,2,2,CREAM);
    }
    box(0,258,640,1,MUTED);
    catenary();
    car(-97,5,false);
    car(10,134,true);
    car(140,284,false);
    car(290,458,true);
    head();
    girders();
    beam();
    tide::reflect(261,true);
    expressReflection();
    for(int x=0;x<640;++x)
        if(get(x,249)==CREAM && get(x-1,249)!=CREAM)
            tide::shaft(x,261,rnd(24,75),rnd(5,9),ORANGE,RUST,PLUM);
    pier(69,13,278);
    pier(247,17,285);
    pier(481,20,297);
    tender();
    reeds();
    bank();
}
