// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A walk home through the market, after the last orders.
namespace market {
constexpr int K=DARKER_BACKGROUND, D=DARK_BACKGROUND, A=BACKGROUND, B=LIGHTER_BACKGROUND,
              S=SELECTION, V=MUTED, E=BRIGHT_FOREGROUND;
constexpr int vp=372, eye=204;

// Perspective strips used for windows, shop fronts, kerbs and roof flashing.
// Heights are measured from the eye at the near end of each wall.
int Y(int x,int t) {return eye+int(std::lround(t*std::abs(double(x-vp))/(x<vp?372:268)));}
void wall(int a,int b,int hi,int lo,int c) {
    for(int i=a;i<=b;i++) rect(i,Y(i,hi),i,Y(i,lo),c);
}
void trim(int a,int b,int t,int c) {line(a,Y(a,t),b,Y(b,t),c);}

// A tower above the gap between buildings, with a fluted crown and a pair
// of maintenance lights on top. The far side is nearly lost in the rain.
void avenue() {
    sky(181,3,310);
    skyline(215,148,3,223);
    box(323,52,28,129,DENIM);
    box(329,39,18,16,DENIM);
    box(332,35,12,7,INDIGO);
    box(336,22,2,14,V);
    box(336,21,2,2,RED);
    box(346,42,1,22,SLATE);
    for(int x=331;x<346;x+=4) box(x,40,1,12,IRIS);
    box(341,52,10,109,S);
    for(int y=56;y<157;y+=4) {
        box(325,y,14,2,y%12==0?V:INDIGO);
        for(int x=326;x<=346;x+=4)
            if(chance(74)) box(x,y,2,1,pick({V,SLATE,DARK_FOREGROUND,AZURE,IRIS,BLUE}));
    }
    box(322,52,19,1,MAGENTA);
    box(329,65,2,75,SLATE);
    box(329,65,1,45,LILAC);
    box(347,80,1,64,V);
    // The return walls occlude each other across the receding blocks.
    for(int side:{-1,1}) {
        int t=0;
        for(int extent:{21,31,45,64,98,145,212,298,379}) {
            int u=vp+side*extent,v=vp+side*(extent*68/100);
            int start=std::min(u,v),end=std::max(u,v);
            int mass=t<2?V:t<4?DENIM:t<6?S:A;
            int shadow=t<2?DENIM:t<4?S:t<6?B:D;
            int roof=std::max(-12,204-rnd(15,27)*extent/8);
            int front=std::max(-12,roof-rnd(3,31));
            rect(start,roof,end,Y(u,93),shadow);
            int f=v+side*3;
            int l=std::min(u,f),r=std::max(u,f);
            rect(l,front,r,Y(v,92),mass);
            box(rnd(l,r-2),front-5,3,5,shadow);
            if(t>=2) {
                trim(l,r,-400,shadow);
                int floor=rnd(112,148);
                int unit=std::max(3,(r-l)/5);
                for(int z=-240;Y(u,z)>front-80;z-=floor) {
                    wall(l,r,z-12,z,shadow);
                    trim(l,r,z-12,t<4?V:DENIM);
                    for(int j=l+2;j<r-unit;j+=unit) {
                        if (Y(j,z-72)<front) continue;
                        int light=chance(35)?pick({SLATE,TEAL,IRIS,AZURE,RUST}):shadow;
                        wall(j,j+unit-2,z-72,z-20,shadow);
                        wall(j,j+unit-3,z-71,z-24,light);
                        trim(j,j+unit-2,z-53,mass);
                        if(unit>5) wall(j+unit/2,j+unit/2,z-71,z-20,mass);
                    }
                }
                if (r-l>20) {
                    wall(l,r,-198,-165,shadow);
                    trim(l,r,-198,V);
                    trim(l,r,-190,A);
                    for(int i=l;i<r;i+=4) wall(i,i,-190,-165,mass);
                }
            }
            // Street level shops
            if(t<7) {
                int shade=pick({PLUM,PETROL,INDIGO,COBALT});
                int rim=side==1?pick({BRIGHT_CYAN,BLUE,ICE,BRIGHT_MAGENTA}):
                               pick({ORANGE,RED,MAGENTA,BRIGHT_YELLOW});
                wall(start,end,-112,93,shadow);
                wall(start+1,end-1,-100,59,shade);
                for(int j=start+1;j<end-1;j+=std::max(2,t+2)) {
                    int j2=std::min(end-1,j+t);
                    wall(j,j2,-68,42,chance(40)?mass:shade);
                    if(chance(68)) wall(j,j2,-60,18,chance(48)?rim:pick({TEAL,ROSE,IRIS}));
                    trim(j,j2,-40,shade);
                    trim(j,j2,3,shadow);
                    wall(j,j,16,60,mass);
                }
                wall(start,end,-147,-112,shade);
                wall(start,end,-135,-118,rim);
                trim(start,end,-124,E);
                trim(start,end,68,shade);
                // Blades mounted across the face of each shop.
                if (t<6 && !(side>0 && t==5)) {
                    int w=std::max(3,t*3),x=side==-1?v-w:v;
                    int y=std::max(20,Y(v,rnd(-590,-355)));
                    int h=std::max(w*2,rnd(2,4)*w);
                    box(x,y,w,h,shadow);
                    box(x+1,y+1,w-2,h-2,shade);
                    box(x+1,y+1,1,h-3,rim);
                    for(int j=y+3;j<=y+h-4;j+=std::max(3,t*2)) {
                        box(x+w/3,j,w/2,1,rim);
                        if(w>8) {
                            box(x+w/2,j+1,1,t,rim);
                            box(x+w/3,j+t,w/2-1,1,rim);
                            line(x+w-3,j+2,x+w-4,j+4,rim);
                        }
                    }
                }
            }
            ++t;
        }
    }
    // The lights of the covered arcade at the end of the road
    box(345,185,54,29,DENIM);
    box(348,191,48,20,SLATE);
    box(349,196,43,14,IRIS);
    box(352,200,37,11,AZURE);
    box(355,202,30,8,BLUE);
    for(int x=347;x<397;x+=8) {
        box(x,190,2,18,V);
        box(x,193,6,1,x%3?BLUE:ORANGE);
        box(x,202,1,5,FOREGROUND);
    }
    box(345,186,53,1,SLATE);
    box(348,189,48,1,AZURE);
    for (int x:{361,366,379,390,344,402}) {
        int y=rnd(200,204);
        int c=x%3?S:DENIM;
        oval(x,y-2,1,1,c);
        box(x-1,y,3,7,c);
        line(x-1,y+2,x-2,y+5,c);
        line(x-1,y+6,x-2,y+11,c);
        box(x+1,y+6,1,6,c);
        if(x%2) box(x+1,y+1,1,3,SLATE);
    }
    poly({{354,199},{358,196},{362,195},{367,196},{371,199}},COBALT);
    line(355,198,361,195,BLUE);
    box(363,199,1,6,COBALT);
}

void power() {
    // A fan of drooping overhead service cables.
    for(int i:{0,3}) {
        wire(12,58+i,496,20+i*2,74+2*i,D);
        wire(295,75+i,472,125+i,31+2*i,A);
        wire(303,146+i,421,114+i,24+i,B);
    }
    wire(278,126,479,23,36,D);
    wire(344,168,427,151,15,S);
    wire(229,4,500,27,50,B);
    wire(146,-1,516,19,65,D);
    for(int x:{324,402}) {
        double t=(x-12)/484.;
        int y=58-38*t+296*t*(1-t);
        box(x,y-2,2,11,D);
        box(x-1,y+6,4,2,K);
        box(x,y+7,2,1,SLATE);
    }
    for (int x:{294,459}) {
        int h=x>400?85:64,top=eye-h*2;
        int s=x>400?1:-1;
        box(x-3,top,6,h*2+30,D);
        box(x-s*3,top,1,h*2+30,V);
        for(int y:{top+9,top+30,top+38,top+62}) {
            box(x-12,y,25,3,D);
            box(x-12,y,25,1,S);
            for(int i:{-10,-6,5,9}) {
                box(x+i,y-4,2,4,D);
                box(x+i-1,y-4,4,1,A);
                box(x+i,y-5,2,1,V);
            }
            box(x-4,y+4,8,1,B);
        }
        box(x+4,top+45,7,13,A);
        box(x+5,top+46,2,11,S);
        wire(x+7,top+47,x+1,top+36,8,K);
        wire(x+8,top+56,x-1,top+60,7,D);
        for(int i:{0,3}) wire(x,top+13+i,x-58*s,171+i,16,A);
    }
}

void noodleBar() {
    // Closed upper floor, deep overhang
    wall(0,226,-700,96,D);
    int wallc=B;
    for(int x=0;x<223;) {
        int w=std::max(4,(vp-x)/28);
        wall(x,x+w-1,-520,-143,wallc);
        wall(x,x,-513,-155,A);
        x+=w;
    }
    for(int x:{14,104,170,215}) {
        int a=std::max(0,x-(vp-x)/5);
        wall(a,x,-312,-187,K);
        wall(a+2,x-2,-310,-192,PETROL);
        trim(a,x,-187,DENIM);
        for(int i=a+4;i<x-1;i+=4) wall(i,i,-310,-195,D);
        wall(a,x,-218,-214,INK);
    }
    wall(0,220,-178,-167,D);
    trim(0,220,-170,DENIM);
    wall(0,217,-167,-151,A);
    trim(0,217,-161,V);
    for(int x:{77,84,179}) {
        box(x,-1,5,Y(x,-150),K);
        box(x,-1,2,Y(x,-150),S);
    }

    // Honey-coloured interior. All hands and tools behind a waist-high counter.
    wall(0,221,-95,95,K);
    wall(11,206,-92,37,WINE);
    wall(15,204,-92,24,RUST);
    wall(20,162,-73,24,BRIGHT_YELLOW);
    wall(25,158,-58,-5,YELLOW);
    for(int x:{35,87,121,156}) {
        int y=Y(x,-36);
        int w=(vp-x)/12;
        oval(x,y,w,w+6,ORANGE);
        box(x-w/2,y-9,w,22,BRIGHT_YELLOW);
        box(x-1,y-21,2,22,CREAM);
    }
    // Grouted tile and the warm strip of light below the top shelf.
    for(int t:{-17,-7,3}) {
        trim(20,157,t,BRIGHT_YELLOW);
        for(int u=26+(t+17)%9;u<158;u+=17) wall(u,u,t,t+9,BRIGHT_YELLOW);
    }
    trim(24,153,-18,CREAM);
    // Rows of bowls, jars and bottles.
    for(int z:{-52,-22,6}) {
        wall(24,162,z,z+3,BROWN);
        trim(24,162,z-1,WINE);
        for(int x=27;x<153;) {
            int y=Y(x,z)-1,h=rnd(5,13);
            int w=rnd(3,7);
            int c=pick({WINE,BROWN,RUST,PLUM,CREAM});
            if(chance(29)) {
                for(int i=0;i<3;i++) {
                    box(x,y-3*i-2,9,2,i==1?BROWN:CREAM);
                    box(x+1,y-3*i,7,1,RUST);
                }
                w=10;
            } else {
                box(x,y-h+3,w,h-3,c);
                box(x+1,y-h,w-2,4,c);
                box(x+1,y-h,w-2,1,WINE);
                if(h>=8) box(x+1,y-4,w-2,2,ORANGE);
            }
            x+=w+rnd(1,7);
        }
    }
    // A cook in profile, tying back the light against a dark apron.
    poly({{72,212},{72,205},{76,198},{81,196},{82,192},{92,193},
          {91,198},{97,203},{99,214}},BROWN);
    poly({{75,210},{76,203},{83,198},{93,200},{96,208},{89,213}},WINE);
    poly({{80,192},{79,187},{82,183},{89,182},{93,185},{93,189},{95,191},
          {93,192},{92,195},{87,196},{88,200},{81,197}},RUST);
    path({{92,186},{93,189},{95,191},{93,192},{92,195},{89,196}},BRIGHT_YELLOW);
    poly({{80,195},{77,186},{80,182},{87,181},{92,184},{90,187},{87,188},
          {87,192},{85,190},{84,194}},PLUM);
    path({{82,195},{85,195},{89,198}},RUST);
    box(90,189,2,1,WINE);
    path({{78,185},{85,184},{92,185},{93,186}},CREAM);
    path({{78,186},{87,185},{92,186}},ORANGE);
    poly({{79,186},{74,184},{77,187},{73,192},{79,189}},BROWN);
    path({{81,196},{90,201},{94,200}},RUST);
    line(85,201,87,212,PLUM);
    poly({{78,201},{83,201},{87,207},{92,209},{98,207},{98,211},
          {90,214},{78,211},{76,205}},PLUM);
    path({{80,201},{84,202},{87,206},{91,208},{98,207}},RUST);
    box(96,205,5,4,RUST);
    line(101,199,98,212,WINE);
    box(100,198,3,2,BROWN);
    // Lidded stockpot on the far burner.
    box(36,201,21,10,BROWN);
    box(37,202,15,8,WINE);
    box(40,203,4,6,RUST);
    box(45,204,1,5,BRIGHT_YELLOW);
    box(53,202,2,7,ORANGE);
    box(34,200,25,2,RUST);
    box(38,199,16,1,BROWN);
    box(43,197,5,2,PLUM);
    box(35,200,20,1,CREAM);
    box(32,203,5,2,PLUM);
    box(55,203,6,2,BROWN);
    path({{38,198},{36,196},{36,194},{40,191},{40,189},{38,187}},CREAM);
    path({{53,198},{52,196},{56,193},{56,190}},BRIGHT_YELLOW);
    box(54,194,2,2,CREAM);
    // Pots, plates, pass
    wall(13,199,19,52,BROWN);
    wall(13,199,14,19,WINE);
    wall(13,199,11,14,BRIGHT_YELLOW);
    trim(13,199,11,CREAM);
    for(int x:{36,53,90,101,111,145}) {
        int y=Y(x,11);
        box(x,y-3,9,3,CREAM);
        box(x+1,y,7,1,WINE);
        box(x+1,y-4,6,1,BRIGHT_YELLOW);
    }
    for(int x:{77,135}) {
        int y=Y(x,12);
        box(x,y-8,6,7,BROWN);
        for(int i=0;i<3;i++) line(x+1+i,y-5,x-2+i*4,y-16+rnd(0,4),WINE);
    }
    for(int x=21;x<207;) {
        int w=(vp-x)/8;
        wall(x,x+2,-91,87,BROWN);
        wall(x,x,-91,86,K);
        trim(x,x+w,-40,RUST);
        wall(x,x+w-1,34,84,WINE);
        wall(x,x+w-1,36,79,BROWN);
        wall(x+1,x+w-2,39,79,D);
        for(int j=x+3;j<x+w-2;j+=4) {
            wall(j,j,39,78,PLUM);
            wall(j+1,j+1,40,50+j%12,WINE);
            if(j%3) wall(j,j,41,44+j%4,RUST);
        }
        trim(x+3,x+w-3,22,RUST);
        trim(x+5,x+w/2,23,ORANGE);
        trim(x+w/2,x+w-3,28,WINE);
        trim(x+3,x+w/3,32,WINE);
        trim(x,x+w,87,PLUM);
        x+=w;
    }
    // Recessed sliding door
    wall(154,206,-93,88,D);
    wall(159,199,-88,48,RUST);
    wall(159,198,-88,-17,BRIGHT_YELLOW);
    for(int i=158;i<200;i+=6) {
        wall(i,i+1,-94,84,WINE);
        wall(i+2,i+2,-90,44,BROWN);
    }
    for(int j=0;j<5;j++) wall(155,201,-84+34*j,-81+34*j,WINE);
    box(164,202,2,12,CREAM);
    wall(151,203,85,91,V);
    trim(151,203,85,ROSE);

    // Indigo split curtains with a hand-stitched two-wave motif.
    for(int x=11;x<178;) {
        int w=(vp-x)/9, t=rnd(-38,-27);
        wall(x,x+w-2,-105,t,B);
        wall(x+2,x+w/3,-100,t,INDIGO);
        wall(x+w-6,x+w-4,-104,t,S);
        trim(x,x+w-2,t,ROSE);
        trim(x,x+w-2,t-4,PLUM);
        int m=x+w/2,y=Y(m,t-20);
        if(x>53 && x<160) {
            for(int j:{0,3}) path({{m-7,y+j},{m-4,y-2+j},{m+2,y+1+j},{m+5,y-1+j}},j?RUST:ORANGE);
        }
        x+=w;
    }
    wall(0,221,-143,-99,K);
    wall(0,220,-134,-104,WINE);
    trim(0,220,-102,ROSE);
    for(int i=0;i<218;i+=7) wall(i,i+2,-133,-109,BROWN);
    wall(0,221,-151,-130,INDIGO);
    for(int i=0;i<219;i+=8) {
        int y=Y(i,-151);
        line(i,y,i+7,Y(i+7,-130),B);
        box(i+6,Y(i+7,-130),3,2,PLUM);
    }
    trim(0,221,-151,SLATE);
    trim(0,221,-129,D);
    trim(0,221,-125,PLUM);
    for(int i:{10,111,195}) {
        int y=Y(i,-98);
        box(i,y-2,(vp-i)/8,3,RED);
        box(i+1,y-1,(vp-i)/8-2,2,CREAM);
    }

    // High, narrow plant room with a louvred air intake behind the grille.
    poly({{95,16},{156,49},{155,92},{95,65}},D);
    poly({{97,18},{148,46},{148,87},{97,64}},S);
    poly({{99,22},{146,48},{146,83},{99,63}},INK);
    for (int i=0;i<9;i++) {
        line(101,25+i*4,144,49+i*4,B);
        line(101,26+i*4,144,50+i*4,i>5?PLUM:S);
    }
    line(112,28,112,70,A);
    line(132,39,132,79,A);
    line(95,66,156,92,BROWN);
    line(148,45,148,86,PLUM);
    box(153,51,2,8,DENIM);
    box(153,65,2,6,ROSE);
    wire(155,63,180,42,18,K);
    wire(155,65,180,57,17,INK);
    wire(80,33,97,50,12,K);
    box(181,36,2,62,PLUM);
    box(190,28,1,73,WINE);
    box(191,35,1,58,PLUM);
    for(int i:{0,2,4}) box(206+i,29+i*2,1,69,WINE);
    for(int i:{0,2}) {
        line(205,102+i,214,107+i,ROSE);
        line(94,107+i,123,117+i,WINE);
    }
}

void lantern(int x,int y,int r) {
    // Lacquered hoops, a paper body with ribs, and a braided tassel.
    int h=r+r/3;
    box(x-1,y-2*h,2,h,K);
    box(x-r/2,y-h-2,r,2*h+5,K);
    oval(x,y,r+1,h,WINE);
    oval(x,y,r,h-1,RED);
    oval(x+1,y,r-2,h-2,BRIGHT_YELLOW);
    oval(x+2,y,r/2,h-3,CREAM);
    for(int j=-h+3;j<h-1;j+=3) {
        int w=int(std::sqrt(1.-j*j/double(h*h))*r);
        int drop=std::max(1,r/7);
        int mid=y+j;
        int a=x-w,b=x+w;
        path({{a,mid-drop},{x-w*2/3,mid-1},{x-w/2,mid}},ROSE);
        path({{x-w/2,mid},{x-w/3,mid+1},{x+w/3,mid+1},{x+w/2,mid}},ORANGE);
        path({{x+w/2,mid},{x+w*2/3,mid-1},{b,mid-drop}},RUST);
        if(j<1 && w>=8) box(x-w/3,mid,3,1,CREAM);
    }
    box(x-r/2,y-h-1,r,1,RUST);
    box(x-r/2,y+h+1,r,1,BROWN);
    box(x,y+h+3,1,r/2,RED);
    box(x-1,y+h+3+r/2,3,r/3,WINE);
    box(x-1,y+h+3+r/2,1,r/3,RED);
}

void bowl() {
    // Thick, hand-shaped lengths of neon against a glazed enamel back plate.
    for(int y:{45,98}) {
        box(197,y,58,6,K);
        box(206,y,46,1,PLUM);
        line(210,y,222,y-9,INK);
        box(211,y-3,4,12,A);
        box(214,y-3,1,9,ROSE);
        box(217,y,4,1,RED);
        box(207,y+1,5,1,BROWN);
    }
    wire(210,54,249,42,30,K);
    box(220,29,59,89,K);
    box(222,31,55,84,PLUM);
    box(225,32,50,82,INDIGO);
    box(227,34,46,78,PLUM);
    box(229,36,42,74,WINE);
    box(231,38,38,70,ROSE);
    box(232,39,36,68,WINE);
    for(int d=0;d<3;d++) {
        int c=d==0?ROSE:d==1?RED:CREAM;
        box(226+d,33+d,2,80-2*d,c);
        box(272-d,33+d,2,80-2*d,c);
        box(226+d,33+d,48-2*d,1,c);
        box(226+d,112-d,48-2*d,1,c);
    }
    for(int x:{226,270}) for(int y:{33,109}) box(x,y,4,4,PLUM);
    // Three steam curls
    for(int x:{240,249,258}) {
        int y=x==249?44:49;
        for(int i=-1;i<=2;i++) {
            int c=i<0||i>1?ROSE:i?CREAM:BRIGHT_YELLOW;
            path({{x+i+2,y},{x+i+2,y+3},{x+i-1,y+6},{x+i-1,y+9},
                  {x+i+2,y+12},{x+i+2,y+15},{x+i,66}},c);
        }
    }
    box(232,70,36,5,ROSE);
    box(232,71,36,3,BRIGHT_YELLOW);
    box(232,71,36,1,CREAM);
    for(int i=0;i<4;i++) {
        int c=i==0?RED:i==1?BRIGHT_YELLOW:CREAM;
        path({{233+i,76},{234+i,80},{237+i,85},{243+i/2,89},
              {256-i/2,89},{262-i,85},{265-i,80},{266-i,76}},c);
    }
    box(242,91,16,3,BRIGHT_YELLOW);
    box(242,93,16,1,CREAM);
    box(245,99,10,1,ROSE);
    box(232,114,37,1,RED);
    box(220,118,60,2,K);
    box(224,119,52,1,PLUM);
}

void kiosk() {
    // Shuttered shop next door and a sheltered pair of cold drink machines.
    wall(488,639,-440,104,K);
    wall(494,639,-412,-131,B);
    wall(498,639,-359,-206,K);
    for(int i=509;i<640;i+=30) {
        wall(i,i+23,-338,-216,PETROL);
        wall(i,i+12,-312,-224,TEAL);
        trim(i,i+23,-284,S);
        trim(i,i+23,-256,S);
        wall(i+13,i+15,-338,-218,D);
    }
    wall(492,639,-211,-188,D);
    trim(492,639,-211,V);
    for(int x:{574,581,587}) {
        box(x,0,4,Y(x,-142),D);
        box(x,0,1,Y(x,-141),DENIM);
    }
    // Canvas awning
    wall(478,639,-125,-109,S);
    wall(478,639,-152,-122,PETROL);
    for(int x=486;x<654;x+=12) {
        line(x,Y(x,-152),x-9,Y(x-9,-122),S);
        line(x,Y(x,-152),x-7,Y(x-7,-122),B);
    }
    trim(478,639,-151,CYAN);
    trim(478,639,-124,TEAL);
    trim(478,639,-110,BRIGHT_CYAN);
    wall(483,639,-105,-101,COBALT);
    wall(488,639,-90,65,PETROL);
    for(int t=-84;t<66;t+=7) trim(488,639,t,S);
    wall(485,503,-97,69,TEAL);
    wall(485,488,-97,72,BRIGHT_CYAN);
    wall(493,495,-97,66,PETROL);
    // Cold drink machine, front turned to the street.
    for(int x:{509,567}) {
        int r=x+54;
        wall(x,r,-82,94,B);
        wall(x,x+6,-82,91,D);
        wall(x+6,r-2,-82,91,COBALT);
        trim(x+6,r,-82,CYAN);
        wall(x+8,r-3,-76,-6,TEAL);
        int lamp=x==509?ICE:BLUE;
        for(int t:{-74,-51,-28}) {
            wall(x+10,r-5,t,t+18,lamp);
            wall(x+10,r-5,t+14,t+18,BRIGHT_CYAN);
            for(int i=x+11;i<=r-9;i+=6) {
                int c=pick({TEAL,COBALT,SLATE,MAGENTA,RED});
                wall(i,i+3,t+5,t+14,c);
                wall(i+1,i+2,t+2,t+5,c);
                trim(i,i+2,t+9,E);
                trim(i,i+2,t+19,BLUE);
            }
        }
        wall(x+29,r-4,1,28,B);
        wall(x+31,r-6,4,10,A);
        trim(x+32,r-10,6,CYAN);
        box(r-13,Y(r-13,16),6,2,BRIGHT_RED);
        wall(x+13,r-7,51,74,PETROL);
        trim(x+13,r-7,51,TEAL);
        wall(x+14,r-8,55,69,K);
        trim(x+15,r-8,65,B);
        for(int t=79;t<88;t+=3) trim(x+13,x+26,t,A);
        wall(x+6,r-1,91,94,K);
    }
    // Floating vertical sign. Each cell carries a different phase of a wave.
    for(int y:{71,132}) {
        box(477,y,43,4,D);
        box(479,y,32,1,V);
    }
    box(462,46,38,111,K);
    box(463,48,33,106,TEAL);
    box(465,50,29,102,BRIGHT_CYAN);
    box(467,52,25,98,COBALT);
    box(468,53,23,96,PETROL);
    box(464,60,1,74,ICE);
    for(int y:{69,101,133}) {
        int a=y==101?-1:1;
        for(int i:{-1,0,1}) {
            int c=i==0?ICE:BRIGHT_CYAN;
            path({{471,y+i+2*a},{476,y+i-3*a},{483,y+i+3*a},{488,y+i-2*a}},c);
        }
        if (y!=101) {
            box(472,y+7,15,1,BRIGHT_CYAN);
            box(478,y-9,3,3,ICE);
        } else {
            box(471,y-8,7,2,BLUE);
            box(480,y+6,7,2,BLUE);
        }
    }
    box(498,47,1,104,S);
    for(int x:{503,508,521,557}) {
        box(x,66,1,37,TEAL);
        box(x,73,1,16,CYAN);
    }
    for(int t:{-145,-136}) trim(498,559,t,TEAL);
    for(int t:{-78,-75,-7,0,28,46}) trim(510,525,t,TEAL);
    trim(511,589,98,TEAL);
    wire(501,134,529,113,20,D);

    // Near corner, exterior downpipe and meter cabinet
    wall(608,639,-450,102,D);
    box(614,0,9,298,K);
    box(615,0,4,298,S);
    box(615,0,1,297,TEAL);
    for(int y:{46,51,115,209,283}) {
        box(612,y,12,4,K);box(613,y,3,2,TEAL);
    }
    box(622,132,19,64,B);
    box(623,135,19,60,INK);
    for(int j=141;j<158;j+=4) box(628,j,12,2,DENIM);
    wire(630,196,641,199,8,K);
    wire(622,58,579,-8,11,K);
    wire(622,57,567,-8,14,D);
}

int wet(int c, bool shiny) {
    switch(c) {
        case BRIGHT_FOREGROUND:case CREAM:case YELLOW:return shiny?ORANGE:RUST;
        case BRIGHT_YELLOW:case ORANGE:return shiny?RED:WINE;
        case BRIGHT_RED:case RED:case ROSE:return shiny?ROSE:PLUM;
        case RUST:case BROWN:case WINE:return shiny?WINE:INDIGO;
        case ICE:case BRIGHT_CYAN:case CYAN:return shiny?BRIGHT_CYAN:TEAL;
        case TEAL:case PETROL:return shiny?TEAL:PETROL;
        case BLUE:case BRIGHT_BLUE:case AZURE:return shiny?AZURE:COBALT;
        case BRIGHT_MAGENTA:case LILAC:case MAGENTA:return shiny?MAGENTA:IRIS;
        case IRIS:case SLATE:case DARK_FOREGROUND:return shiny?IRIS:MUTED;
        default:return shiny?B:A;
    }
}
void rainpool(int x,int y,int w,int c,int tip) {
    box(x-w,y,3,1,c); box(x+w-2,y,3,1,c);
    box(x-w/2,y-1,w,1,c);
    box(x-w+3,y+1,w-2,1,c);
    box(x+w/3,y+1,w/2,1,c);
    if(w>9) {
        box(x-w/2,y+2,w-1,1,tip);
        box(x-2,y,4,1,tip);
        line(x-1,y-1,x-2,y-3,c);
        box(x+1,y-2,1,2,tip);
    }
}
void paving() {
    // Wet paving samples the finished fronts. Long reflected light is interrupted
    // by dry slabs, runoff in the gutter and little overlapping rain rings.
    static uint8_t front[H][W];
    for(int i=0;i<H;i++) std::copy_n(pixels[i],W,front[i]);
    for(int y=210;y<H;y++) {
        for(int i=0;i<W;) {
            int h=y-eye;
            int len=rnd(10,18+h/6), dx=rnd(-2,2), dy=rnd(-2,2);
            bool shiny=chance(36);
            int solid=chance(13)?1:0;
            for(int x=i;x<i+len && x<W;x++) {
                int t=x<vp?96:104;
                int start=std::max(210,Y(x,t));
                if(y<start) continue;
                int curb=Y(x,170);
                int sx=std::clamp(x+dx-x%3,0,W-1);
                int sy=std::clamp(2*start-y+dy,0,H-1);
                int c=wet(front[sy][sx],shiny);
                if(solid) c=shiny?S:D;
                if(y<curb) {
                    if((y/6+x/7)%3==0 && solid) c=K;
                    if(!shiny && c==A) c=D;
                }
                dot(x,y,c);
            }
            i+=len;
        }
    }
    for(int x:{0,426}) {
        int b=x==0?316:639;
        for(int j:{104,126,149}) trim(x,b,j,D);
        wall(x,b,164,174,D);
        trim(x,b,164,x==0?PLUM:TEAL);
        trim(x,b,166,S);
        trim(x,b,175,K);
        trim(x,b,182,x==0?WINE:PETROL);
        for(int i=x;i<=b;i+=rnd(11,41)) {
            trim(i,i+5,164,x==0?ROSE:CYAN);
            box(i,Y(i,164),1,7,D);
        }
    }
    for(int h=19;h<159;h+=h/4) {
        for(int x=0;x<vp-(h*372/163);x++) if(Y(x,96)<eye+h) dot(x,eye+h,K);
        for(int x=vp+h*268/163;x<640;x++) if(Y(x,104)<eye+h) dot(x,eye+h,K);
    }
    // Sky ribbon in the lane
    for(int h=7;h<156;h+=2) {
        int left=vp-19-h/3+rnd(-9,10);
        int right=vp+16+h/2+rnd(-5,11);
        if(h>48 && chance(h/3)) continue;
        box(left,eye+h,right-left,rnd(2,4),h<27?AZURE:h<42?SLATE:h<70?DENIM:S);
        box(left-3,eye+h,rnd(3,18),1,h<61?V:INDIGO);
        box(right-14,eye+h+1,26,1,h<40?COBALT:B);
        if(h<79) box(vp-rnd(0,23),eye+h,rnd(5,32),1,h<31?BLUE:IRIS);
    }
    for(auto p:{Pt{66,BRIGHT_YELLOW},Pt{180,ORANGE},Pt{247,BRIGHT_RED},Pt{284,RED},
                Pt{314,MAGENTA},Pt{343,BLUE},Pt{382,AZURE},Pt{441,MAGENTA},Pt{479,BRIGHT_CYAN},
                Pt{535,ICE},Pt{581,BLUE}}) {
        int x=p.x;
        int thick=std::abs(x-vp)/20+4;
        int first=Y(x,x<vp?107:115);
        for(int j=0;j<48;j++) {
            int y=rnd(first,364), u=x+rnd(-thick,thick);
            int c=chance(20)?p.y:wet(p.y,chance(52));
            int w=rnd(4,thick+5);
            if(y>Y(x,155) && y<Y(x,175)) continue;
            box(u-w/2,y,w,j%4==0?2:1,c);
        }
    }
    for(int i=0;i<220;i++) {
        int x=rnd(0,639), y=rnd(std::max(216,Y(x,122)),360);
        box(x,y,rnd(6,13+(y-204)/8),1,pick({A,B,S,D,INK}));
    }
    // Large, flat pools around the drain. One broken red strip per lantern.
    for(int x:{58,121,179,471,544}) {
        int y=Y(x,146);
        int c=x<vp?WINE:TEAL;
        box(x-16,y,37,2,c);
        box(x-21,y+2,24,1,c);
        box(x-5,y,11,1,x<vp?RED:BRIGHT_CYAN);
        box(x+9,y-2,19,1,x<vp?ROSE:CYAN);
    }
    for(int i=0;i<43;i++) {
        int x=rnd(0,639),y=rnd(std::max(225,Y(x,116)),360);
        int w=rnd(3,4+(y-210)/11);
        if(y<Y(x,161)) w/=2;
        if(w<4) continue;
        rainpool(x,y,w,pick({S,DENIM,V}),x<307?ROSE:x>443?CYAN:SLATE);
    }
}

void couple() {
    // Two late shoppers sharing a canopy in the half-distance.
    for(int i=0;i<24;i++) box(rnd(303,321),rnd(234,269),rnd(3,12),2,pick({B,A,D}));
    oval(316,233,18,2,D);
    oval(309,199,4,5,A);
    box(306,202,8,18,A);
    poly({{305,205},{302,217},{303,220},{305,216},{304,224},{315,224},
          {315,211},{318,209},{314,204}},A);
    line(305,205,302,217,ROSE);
    box(306,223,2,10,D);
    box(311,222,3,10,D);
    oval(322,196,4,6,D);
    poly({{318,201},{324,200},{329,203},{331,215},{329,217},{326,211},
          {327,222},{317,222},{314,213},{314,205}},D);
    box(317,221,3,13,K);
    box(324,221,3,12,K);
    box(326,217,7,9,BROWN);
    box(331,217,2,9,ROSE);
    line(329,217,329,215,ORANGE);
    line(327,202,331,215,LILAC);
    line(316,185,316,212,A);
    box(314,183,2,4,S);
    poly({{295,196},{299,191},{308,186},{317,185},{328,188},{335,196},
          {325,195},{318,197},{308,195}},S);
    poly({{295,195},{300,190},{311,185},{319,185},{327,188},{334,195},
          {326,193},{318,195},{305,193}},IRIS);
    path({{295,195},{300,190},{310,185},{319,185},{326,188}},BRIGHT_MAGENTA);
    path({{306,193},{308,189},{314,185}},SLATE);
    path({{318,186},{321,190},{322,194}},SLATE);
    path({{305,199},{307,195},{310,195}},LILAC);
    path({{305,206},{309,204},{312,204}},RUST);
    poly({{306,209},{310,207},{308,218},{304,223}},INDIGO);
    line(306,210,304,220,PLUM);
    line(305,223,311,223,ROSE);
    box(304,232,4,1,RUST);
    path({{325,196},{326,200},{323,202}},AZURE);
    line(318,202,326,207,V);
    line(318,203,326,208,INDIGO);
    poly({{318,207},{321,209},{320,216},{324,220},{317,220}},S);
    line(324,211,325,217,COBALT);
    box(320,224,1,5,SLATE);
    box(322,232,6,1,TEAL);
    box(326,220,6,1,ORANGE);
    box(308,235,6,1,ROSE);
    box(318,236,13,1,IRIS);
    box(306,240,6,1,PLUM);
    box(316,242,5,1,COBALT);
}

void board() {
    // Chalkboard stands just beyond the folding doors.
    oval(205,273,32,3,D);
    poly({{202,220},{218,224},{238,263},{234,264},{221,244},{204,236}},K);
    line(217,224,237,263,PLUM);
    poly({{185,222},{218,218},{210,268},{175,274}},K);
    poly({{186,222},{217,218},{210,265},{178,271}},BROWN);
    poly({{188,225},{214,222},{208,261},{181,266}},B);
    path({{178,271},{186,222},{217,218}},ORANGE);
    path({{195,237},{197,233},{206,232},{208,235},{203,240},{198,239},{195,237}},ROSE);
    box(201,233,2,4,ORANGE);
    for(int y:{245,249,255,258}) {
        int x=190-(y-240)/5;
        line(x,y,x+rnd(5,10),y-1,SLATE);
        box(205-(y-240)/5,y-2,4,1,y>250?RED:CREAM);
    }
    for(int x:{179,207}) box(x,266+(207-x)/5,4,5,K);
}

void shrub(int x,int y,int r) {
    // Glazed planters. The highlights break over each lip and continue
    // on the two shaded faces of the clay.
    bool warm=x<350;
    int lit=warm?RUST:TEAL, rim=warm?ORANGE:CYAN;
    int mid=warm?PLUM:COBALT;
    oval(x,y,r+r/2,3,D);
    poly({{x-r,y-r},{x+r,y-r},{x+r-3,y},{x+r-8,y+1},
          {x-r+7,y+1},{x-r+3,y-1}},K);
    for(int j=0;j<r-3;j++) {
        int a=x-r+1+2*j/r,b=x+r-1-2*j/r;
        box(a,y-r+j,b-a+1,1,j<5?INK:A);
        box(warm?b-r/3:a,y-r+j,r/3,1,j<6?B:mid);
        box(warm?b:a,y-r+j,1,1,j<4?B:lit);
        if (j>5) box(warm?a:b-3,y-r+j,3,1,D);
    }
    box(x-r+5,y-2,r*2-11,1,S);
    box(x-r-2,y-r,2*r+4,4,D);
    box(x-r-1,y-r,2*r+2,1,mid);
    box(x-r,y-r+3,2*r,1,mid);
    box(warm?x+r-10:x-r,y-r+1,10,1,rim);
    box(warm?x+r-4:x-r+1,y-r+6,2,5,lit);
    box(x-r/2,y-1,6,1,PLUM);
    box(x-r+3,y+3,9,1,mid);
    box(x+r-10,y+2,6,1,lit);
    // Swept leaves, viewed edge-on at the tips. Each control point is
    // relative to the centre of the planter. Colour follows the midrib.
    auto leaf=[&](int a,int b,int u,int v,int w,bool sheen) {
        int flip=warm?1:-1;
        if(x==113) {a=-a;u=-u;}
        int k=x+a*r*flip/22, j=y-r-b*r/22;
        int end=x+u*r*flip/22, tip=y-r-v*r/22;
        int root=x+(a/4)*flip, floor=y-r+1;
        int sign=end<root?-1:1;
        int s=w*r/22;
        int front=sign==flip?PETROL:B;
        int h=s/2;
        poly({{root,floor},{k-sign*h,j-s},{end,tip},
              {k+sign*s,j+h},{root+2*sign,floor}},D);
        poly({{root,floor},{k-sign*h,j-s},{end,tip},
              {k,j},{root+sign,floor}},front);
        path({{root,floor},{k,j},{end,tip}},sheen?mid:S);
        if(sheen || sign==flip) {
            line(k-sign*h,j-s,(k+end)/2,(j-s+tip)/2,sheen?rim:lit);
            line(k-sign*h,j-s,k-sign*h*2,j-s+3,lit);
            if(sheen) line((k+end)/2,(j-s+tip)/2,end,tip,lit);
        }
    };
    if(x==113) {
        leaf(-4,23,-12,42,5,true);
        leaf(9,27,18,35,6,false);
        leaf(-19,22,-30,19,5,true);
    } else {
        leaf(-8,31,-24,48,6,false);
        leaf(6,32,8,56,7,true);
        leaf(-15,22,-35,32,7,true);
        leaf(12,27,28,43,7,false);
        leaf(-3,29,-2,41,5,true);
    }
    leaf(20,18,36,21,6,true);
    leaf(-19,15,-36,11,8,false);
    leaf(9,15,31,33,5,true);
    leaf(-10,19,-25,28,6,true);
    leaf(-2,14,-7,29,5,false);
    leaf(13,10,32,7,6,true);
    leaf(-12,8,-28,4,6,true);
    leaf(4,9,19,18,5,false);
    if(x!=113) {
        leaf(-4,5,-13,-8,6,true);
        leaf(9,3,19,-4,4,false);
    }
}

// Light across the wet wall falls off in steps. Start with the surface
// ink so the courses of brick, metalwork and canvas folds remain visible.
void spill(int x,int y,int rx,int ry,bool warm) {
    for (int j=y-ry;j<=y+ry;j++) for (int i=x-rx;i<=x+rx;i++) {
        double u=(i-x)/double(rx),v=(j-y)/double(ry);
        int radius=int(100*(u*u+v*v));
        if(radius>=100) continue;
        // The porcelain backing is darker than the tubes and does not
        // take another pass of its own light.
        if(x==248 && i>=222 && i<=277 && j>=32 && j<=115) continue;
        if(x==479 && i>=465 && i<=495 && j>=49 && j<=153) continue;
        if(radius>82 && (i+j)%2) continue;
        bool bright=radius<((i+j) & 1 ? 42:52);
        int c=get(i,j), out=c;
        if(warm) {
            switch(c) {
                case K:case D:out=bright?A:INK;break;
                case INK:case A:out=bright?INDIGO:B;break;
                case B:case S:out=bright?PLUM:INDIGO;break;
                case DENIM:case INDIGO:case V:out=bright?WINE:PLUM;break;
                case PLUM:case BROWN:out=bright?RUST:WINE;break;
                case WINE:out=bright?ROSE:WINE;break;
                case PETROL:out=bright?PLUM:INDIGO;break;
            }
        } else {
            switch(c) {
                case K:case INK:case D:out=bright?B:A;break;
                case A:case B:out=bright?COBALT:PETROL;break;
                case V:case DENIM:case S:case INDIGO:out=bright?TEAL:COBALT;break;
                case PETROL:case COBALT:out=bright?TEAL:COBALT;break;
                case TEAL:out=bright?CYAN:TEAL;break;
            }
        }
        dot(i,j,out);
    }
}

void wetWindows() {
    // The sign washes the upper mullions. The paper lamps have a narrow
    // reflection in each lower pane with a break at the timber crossbar.
    spill(248,74,59,66,true);
    spill(479,111,53,83,false);
    for(Pt p:{Pt{54,139},Pt{126,155},Pt{189,164}}) {
        int x=p.x, y=p.y;
        spill(x,y,(vp-x)/8,(vp-x)/7,true);
        line(x+7,y+17,x+10,y+21,ROSE);
        line(x+8,y+18,x+12,y+21,RUST);
        for(int a:{x-19,x+12}) {
            int top=Y(a,-26);
            for(int j=top;j<top+17;j++) {
                int c=get(a,j);
                if(c!=RUST && c!=BRIGHT_YELLOW && c!=YELLOW) continue;
                box(a,j,2,1,ORANGE);
                if(j<top+10) dot(a,j,CREAM);
            }
        }
    }
    for(int i:{156,171,182,194}) {
        trim(i,i+3,50,ROSE);
        trim(i,i+2,53,RUST);
    }
    for(int x:{509,567}) {
        int r=x+54;
        // Cut detail and light the glass lip of the cold drinks cabinet.
        trim(x+8,r-4,-75,ICE);
        trim(x+9,r-5,-5,CYAN);
        for(int i=1;i<=3;i++) {
            int u=x+11+5*i;
            line(u,Y(u,1),u-3,Y(u-3,17),i==2?TEAL:PETROL);
        }
        wall(x+8,x+10,6,83,TEAL);
        wall(x+9,x+9,7,26,CYAN);
        trim(x+15,x+29,15,TEAL);
        trim(x+16,x+24,20,TEAL);
        wall(x+15,x+25,25,41,PETROL);
        trim(x+16,x+22,27,CYAN);
        trim(x+17,x+23,31,TEAL);
        trim(x+13,r-7,73,TEAL);
        trim(x+14,x+20,72,CYAN);
        box(r-14,Y(r-14,18),4,1,ROSE);
    }
}

void nearWall() {
    // Overlapping eaves, timber post, draped electrical cord
    wall(0,26,-260,102,K);
    wall(8,18,-191,89,D);
    wall(23,24,-156,81,BROWN);
    for (int y:{69,84,194,198,265}) {
        box(0,y,27,4,D);
        box(22,y,4,1,ROSE);
    }
    box(15,140,17,45,D);
    box(16,141,14,41,PLUM);
    box(18,145,10,33,A);
    for(int y=147;y<171;y+=4) box(19,y,8,2,K);
    wire(24,178,10,174,23,K);
    wire(25,86,44,98,9,K);
    box(22,125,2,66,BROWN);
    box(23,133,1,24,ROSE);
    box(24,141,6,1,ORANGE);
    box(31,147,1,14,RED);
    for(int i:{74,89,98,148}) {
        int y=Y(i,-78);
        box(i,y,1,9,PLUM);
        box(i+1,y+2,1,4,WINE);
    }
    lantern(54,139,17);
    lantern(126,155,12);
    lantern(189,164,9);
    box(215,135,7,109,K);
    box(218,143,1,86,PLUM);
    box(216,151,1,34,ROSE);
    box(216,212,2,22,RUST);
    box(223,138,2,104,B);
    box(224,141,1,58,PLUM);
    box(227,135,2,20,WINE);
    box(225,179,1,34,RUST);
    // Meter on the return wall, fed by a loop of cable below the sign.
    box(235,125,14,16,D);
    box(236,126,12,14,PLUM);
    box(237,127,9,11,INDIGO);
    box(236,125,11,1,ROSE);
    box(238,128,7,4,D);
    box(239,129,4,1,WINE);
    wire(242,141,224,140,7,D);
    wire(244,141,224,142,8,D);
    box(239,120,1,5,WINE);
    box(264,121,1,29,PLUM);
    box(267,121,2,29,B);
    box(266,125,1,6,ROSE);
    board();
    shrub(24,315,22);
    shrub(113,282,14);
    shrub(607,317,23);
}

// Rain picks up colour from the two storefronts. The canopy is lifted clear
// of the hood and the outside foot is still in the air on the next step.
void canopy() {
    box(411,138,3,8,K);
    box(411,139,1,6,ORANGE);
    // The overlap of the near and far scallops shows its underside.
    poly({{358,184},{364,171},{372,162},{386,152},{406,146},{428,145},
          {449,151},{464,161},{475,175},{466,174},{453,177},{441,175},
          {423,181},{411,178},{391,183},{377,181},{364,184}},D);
    poly({{360,182},{366,170},{373,162},{389,152},{407,146},{428,146},
          {449,152},{463,161},{473,173},{464,172},{454,175},{441,173},
          {422,178},{413,176},{393,181},{376,179}},WINE);
    path({{378,179},{413,162},{450,174}},BROWN);
    path({{389,181},{413,162},{423,179}},PLUM);
    // Warm panels turning into a cooler edge at the right.
    poly({{360,181},{366,169},{374,161},{387,153},{402,148},{411,147},
          {399,152},{389,161},{382,174},{381,178},{371,177}},RED);
    poly({{363,177},{370,165},{379,158},{398,150},{385,159},{375,172}},ORANGE);
    poly({{382,178},{390,162},{401,152},{413,146},{409,155},{407,166},
          {407,177},{396,175},{388,176}},ROSE);
    poly({{386,174},{392,162},{399,155},{405,152},{401,158},{396,161},
          {392,171}},RED);
    poly({{409,177},{409,162},{412,151},{415,146},{422,149},{434,159},
          {443,174},{431,172},{418,174}},RED);
    poly({{410,172},{411,158},{414,149},{417,148},{420,160},
          {417,157},{416,166}},BRIGHT_RED);
    poly({{420,146},{433,147},{447,151},{454,156},{459,165},{460,172},
          {454,172},{445,174},{438,161},{429,152}},ROSE);
    poly({{442,150},{454,154},{464,161},{474,173},{465,171},{461,172},
          {456,161}},PLUM);
    path({{360,180},{366,168},{374,160},{386,152},{406,145},{416,144},
          {428,145},{449,151}},ORANGE);
    path({{447,151},{456,155},{464,161},{474,173}},ICE);
    path({{461,163},{467,169},{470,170}},AZURE);
    path({{360,182},{371,177},{382,179},{393,176},{407,178},{418,175},
          {431,173},{444,175},{455,172},{464,173},{473,173}},BRIGHT_RED);
    path({{384,172},{391,160},{402,151}},ORANGE);
    path({{413,145},{421,146},{429,151}},CREAM);
    path({{370,165},{375,160},{383,155}},CREAM);
    line(396,150,402,148,CREAM);
    line(391,155,395,153,BRIGHT_FOREGROUND);
    line(411,156,412,151,ORANGE);
    line(452,156,454,158,LILAC);
    for(Pt p:{Pt{360,182},Pt{382,179},Pt{407,178},Pt{445,175},Pt{474,173}}) {
        int c=p.x<419?ORANGE:ICE;
        box(p.x,p.y,1,3,c);
        box(p.x-1,p.y+5+p.x%5,1,2,c);
    }
}

void raincoat() {
    // Trouser pleats under the hem. Rear leg flexed at the knee.
    poly({{409,248},{426,249},{425,268},{416,281},{413,290},{402,285},
          {409,268},{407,258}},K);
    poly({{411,256},{422,258},{420,267},{410,280},{406,278},{411,268}},DENIM);
    poly({{412,267},{420,265},{410,273},{408,277},{405,277}},SLATE);
    path({{411,260},{410,269},{404,281}},ROSE);
    line(416,276,421,269,COBALT);
    // Foreshortened sole on the lifted boot
    poly({{404,273},{417,278},{414,283},{414,290},{410,295},{399,291},
          {399,286},{402,280}},K);
    poly({{404,276},{412,279},{411,284},{406,288},{401,285}},INDIGO);
    path({{403,275},{412,279},{415,279}},SLATE);
    path({{400,288},{401,282},{405,274}},ORANGE);
    poly({{399,287},{403,283},{411,285},{412,290},{409,294},{400,291}},B);
    line(400,288,409,291,PLUM);
    line(405,285,411,287,V);
    line(400,291,406,293,RED);
    line(412,290,410,293,BLUE);
    // Grounded leg, cuff, boot heel and toe pointing along the lane.
    poly({{425,250},{439,251},{441,268},{438,277},{439,286},{425,287},
          {427,274},{424,266}},K);
    poly({{427,254},{437,260},{438,269},{434,276},{437,280},
          {428,281},{430,275},{427,271}},S);
    poly({{436,261},{440,265},{438,274},{435,278},{431,279},
          {436,271},{432,271},{435,268}},COBALT);
    path({{440,265},{439,275},{438,280}},BRIGHT_CYAN);
    path({{427,270},{431,273},{435,272}},V);
    line(426,267,428,271,ROSE);
    poly({{425,279},{440,280},{439,292},{444,297},{444,302},{423,302},
          {422,298},{425,291}},K);
    poly({{427,283},{437,283},{435,290},{438,295},{429,295},
          {426,293}},INDIGO);
    box(425,281,13,2,V);
    box(434,282,5,2,TEAL);
    box(437,280,3,2,ICE);
    path({{426,286},{428,289},{435,289},{431,290}},SLATE);
    path({{424,295},{428,292},{434,293}},PLUM);
    path({{439,286},{438,291},{443,297},{443,299}},CYAN);
    path({{425,284},{425,291},{422,297}},RED);
    box(423,300,17,1,S);
    box(438,298,5,2,TEAL);
    box(425,296,3,1,ROSE);
    poly({{424,298},{429,295},{437,296},{441,298},{438,299},{425,299}},B);
    line(426,297,431,296,PLUM);
    line(435,296,440,297,TEAL);
    line(438,295,441,297,AZURE);
    line(423,299,427,299,RUST);
    line(439,299,442,299,CYAN);
    box(403,286,6,1,D);
    box(402,289,4,1,D);
    box(405,292,4,1,INDIGO);

    // Gored storm coat in violet oilcloth. Blue on the right, coral on the left.
    poly({{416,202},{433,200},{444,206},{449,219},{451,233},{448,241},
          {443,240},{442,247},{450,259},{439,262},{426,259},{420,262},
          {415,258},{398,259},{403,248},{406,232},{404,212}},K);
    poly({{414,205},{432,202},{442,207},{438,226},{439,240},{447,258},
          {436,260},{425,257},{418,260},{408,255},{400,258},{406,243},
          {410,221}},COBALT);
    poly({{413,209},{428,208},{423,231},{417,239},{416,247},{411,254},
          {401,258},{405,249},{407,236}},SLATE);
    poly({{409,228},{413,224},{411,237},{420,235},{413,240},{404,253},
          {406,245}},IRIS);
    poly({{428,210},{438,213},{434,224},{434,244},{439,256},{434,253},
          {431,244},{425,238},{429,251},{426,256},{421,239},{419,250},
          {414,258},{418,237},{424,229}},S);
    poly({{420,227},{432,221},{427,226},{429,228},{417,234},
          {424,233},{414,237}},INDIGO);
    path({{423,232},{432,226},{428,231}},V);
    path({{423,240},{427,249},{428,256}},SLATE);
    path({{412,239},{408,250},{404,254}},LILAC);
    path({{399,258},{407,255},{416,258},{420,260}},ROSE);
    path({{401,254},{405,244},{407,230}},RED);
    path({{435,249},{442,257},{447,258}},AZURE);
    path({{443,251},{448,258},{439,261}},BRIGHT_CYAN);
    // Loose right sleeve and cuff
    poly({{436,208},{443,206},{447,214},{449,224},{449,235},{444,238},
          {440,231},{438,220}},PETROL);
    poly({{443,208},{446,216},{445,219},{448,225},{447,231},{442,222},
          {443,216},{440,216}},TEAL);
    path({{437,204},{443,207},{447,214},{447,220},{450,228},{449,235}},BRIGHT_CYAN);
    line(443,208,445,212,ICE);
    line(443,221,447,224,CYAN);
    // Shoulder yoke
    poly({{413,205},{432,203},{440,208},{439,217},{430,221},
          {412,217},{408,211}},B);
    poly({{414,204},{432,204},{440,208},{437,215},{430,218},{413,215}},IRIS);
    poly({{416,208},{435,206},{439,210},{432,213},{424,215}},SLATE);
    path({{426,218},{432,218},{436,216}},LILAC);
    line(437,206,442,209,ICE);
    // Satchel and anchored strap with a brass clasp
    for(int d=0;d<5;d++) line(410+d,207,436+d,234,d==1?RUST:d==2?BROWN:K);
    poly({{431,232},{447,229},{452,233},{453,246},{450,249},
          {431,251},{429,249},{428,236}},K);
    poly({{432,233},{448,231},{450,235},{450,247},{432,249}},WINE);
    poly({{430,234},{447,231},{449,239},{443,242},{431,243}},BROWN);
    path({{429,234},{446,230},{449,231}},ORANGE);
    path({{432,242},{444,241},{448,239}},RUST);
    path({{448,231},{451,233},{452,245},{450,248}},TEAL);
    box(450,233,2,4,CYAN);
    box(438,239,4,6,D);
    box(438,240,4,2,YELLOW);
    box(439,240,2,1,CREAM);
    box(417,212,3,3,RUST);
    box(417,213,3,1,ORANGE);

    // Bent arm and the raised glove, lit by the noodle shop
    poly({{414,204},{405,209},{403,220},{399,217},{396,210},{390,214},
          {393,223},{401,234},{410,231},{415,217}},D);
    poly({{412,206},{406,209},{405,219},{401,228},{398,225},
          {401,232},{410,229},{414,219}},SLATE);
    poly({{412,208},{413,218},{408,222},{411,222},{407,229},
          {403,230},{407,222}},INDIGO);
    poly({{407,210},{412,206},{409,217},{404,223}},IRIS);
    path({{412,205},{406,208},{403,215},{403,219}},RED);
    path({{404,221},{400,216},{396,210},{391,215},{395,224},{401,231}},ROSE);
    poly({{392,215},{397,213},{405,224},{401,229},{396,223}},INDIGO);
    line(393,216,398,224,LILAC);
    line(394,220,399,227,ORANGE);
    line(395,216,399,214,SLATE);
    line(409,205,412,205,ORANGE);
    // The ribs meet the shaft behind the near edge of the canopy.
    line(408,165,391,218,K);
    line(408,162,392,214,BROWN);
    line(403,176,395,201,ORANGE);
    path({{391,216},{390,219},{387,220},{385,218},{385,216}},K);
    path({{391,217},{390,220},{387,221}},RUST);
    poly({{390,210},{391,204},{394,202},{398,205},{398,211},
          {400,213},{394,216}},D);
    path({{391,210},{391,205},{394,203},{397,204}},BRIGHT_YELLOW);
    box(392,206,3,1,ROSE);
    box(393,209,3,1,BROWN);
    line(395,215,400,212,ORANGE);
}

void hood() {
    // Turned just far enough to show the cheek and the fringe inside the hood.
    poly({{406,185},{416,180},{427,178},{437,178},{440,185},{437,195},
          {406,193}},B);
    box(405,187,2,6,DENIM);
    poly({{409,200},{408,191},{412,183},{421,179},{430,180},{437,185},
          {439,196},{436,204},{416,206}},K);
    poly({{413,188},{424,188},{422,201},{416,203},{412,200},{412,197},
          {409,196},{412,193}},RUST);
    path({{411,191},{411,193},{409,196},{412,197},{412,200},{415,201}},ORANGE);
    line(412,193,414,193,D);
    poly({{411,191},{413,185},{423,183},{429,196},{421,202},
          {417,198},{417,190},{415,193},{415,190}},D);
    path({{417,187},{422,191},{421,196}},WINE);
    // Rear hood seam runs towards the nape
    poly({{409,191},{412,184},{421,179},{429,181},{436,185},{438,196},
          {433,203},{424,203},{420,199},{421,191},{418,186},{414,187}},COBALT);
    poly({{409,191},{413,184},{422,180},{429,182},{433,186},{424,184},
          {430,189},{427,197},{423,200},{422,189},{418,185},{414,187}},IRIS);
    poly({{425,202},{431,198},{435,190},{436,198},{433,202}},B);
    path({{423,181},{433,186},{434,192}},AZURE);
    path({{409,191},{412,184},{420,180},{426,180}},RED);
    path({{412,185},{417,182},{420,182}},CREAM);
    path({{430,181},{437,186},{439,196},{437,200}},BRIGHT_CYAN);
    line(437,187,438,192,ICE);
    line(420,187,421,191,ROSE);
    // A small pocket of sky separates the glove and scarf.
    poly({{416,204},{409,201},{396,192},{386,195},{375,193},{381,199},
          {395,197},{407,205},{417,208}},WINE);
    path({{376,194},{387,195},{396,192},{406,199},{413,202}},RED);
    path({{382,198},{394,196},{405,203}},RUST);
    line(400,195,404,198,BRIGHT_YELLOW);
    line(410,192,413,189,ORANGE);
    box(411,195,2,1,CREAM);
    box(414,196,2,2,ORANGE);
    line(419,198,422,200,ROSE);
    poly({{412,200},{420,202},{432,200},{438,197},{441,203},
          {438,209},{429,211},{424,214},{413,209},{410,204}},WINE);
    poly({{413,202},{420,204},{431,202},{438,199},{439,202},{427,206},
          {417,207}},RED);
    path({{411,204},{422,210},{433,207}},RUST);
    line(412,201,419,203,ORANGE);
    line(437,205,440,203,LILAC);
}

void footfall() {
    // Reflect the actual moving hem, trousers and boots into the trailing pool.
    // A short horizontal drift changes the shape of each successive ripple.
    for(int y=304;y<360;y++) {
        constexpr int crests[]={
            0,0,1,1,2,-1,-1,0,1,-2,1,3,2,1,
            4,1,1,-1,-2,-3,-3,2,3,4,2,1,1,0,
            -3,-4,-1,-1,3,3,1,2,-1,0,3,5,5,4,
            -2,0,1,2,5,-1,-1,-2,-5,-3,2,1,-2,0};
        int drift=crests[y-304];
        if(y==309 || y==315 || y==318 || y==321 || y==328 ||
           y==332 || y==333 || y==337 || y==346 || y==355) continue;
        for(int x=395;x<=454;x++) {
            int d=x<419?591:605;
            int c=get(x,d-y+(y%6)/2);
            int col=0;
            switch(c) {
                case K:case D:case A:case B:col=D;break;
                case PLUM:case WINE:case ROSE:case RED:case ORANGE:col=ROSE;break;
                case TEAL:case BRIGHT_CYAN:case CYAN:case ICE:col=TEAL;break;
                case COBALT:case IRIS:case SLATE:case V:col=INDIGO;break;
                default:continue;
            }
            if((x>401 && x<445) || (c!=A && c!=B)) dot(x+drift,y,col);
        }
    }
    // Oval rings, a high splash off the outer toe and a trail of smaller beads.
    box(399,298,15,1,V);
    box(404,299,13,1,LILAC);
    box(426,303,20,1,INK);
    box(415,304,21,1,V);
    box(438,305,19,1,TEAL);
    box(445,303,11,1,CYAN);
    box(422,306,16,1,SLATE);
    box(427,307,14,1,AZURE);
    box(416,309,18,1,COBALT);
    box(401,302,11,1,IRIS);
    box(395,304,8,1,SLATE);
    box(453,308,9,1,CYAN);
    path({{440,302},{447,300},{450,294},{450,298},{455,296},{451,301},{445,302}},CYAN);
    path({{439,302},{446,301},{450,296}},ICE);
    line(453,299,456,296,ICE);
    line(452,292,454,290,BRIGHT_CYAN);
    box(447,294,1,2,ICE);
    line(456,294,458,293,CYAN);
    path({{406,297},{401,296},{398,292},{399,296},{393,295},{399,298}},AZURE);
    line(399,295,404,297,CREAM);
    line(393,290,395,292,LILAC);
    box(407,296,5,1,IRIS);
    line(416,299,422,302,RED);
    box(412,297,2,1,ORANGE);
    box(420,303,7,1,LILAC);
    box(438,304,7,1,ICE);
    path({{443,301},{452,299},{461,294},{459,297},{453,301},{449,301}},BRIGHT_CYAN);
    path({{444,301},{451,300},{455,298},{459,297}},ICE);
    line(458,292,461,290,ICE);
    line(460,301,467,300,BLUE);
    line(398,297,390,293,BLUE);
    box(399,298,6,1,ICE);
    box(414,291,2,2,AZURE);
    box(411,294,2,2,ICE);
    box(390,295,4,1,BRIGHT_MAGENTA);
    line(415,296,420,301,ICE);
    box(415,302,8,1,ORANGE);
    box(402,309,8,1,IRIS);
    box(407,311,22,1,SLATE);
    box(454,310,12,1,TEAL);
    box(448,312,11,1,CYAN);
    path({{392,307},{397,310},{405,312},{415,313}},IRIS);
    box(416,314,12,1,V);
    box(436,314,15,1,AZURE);
    line(459,312,469,309,CYAN);
    box(399,316,17,1,S);
    box(404,319,8,1,SLATE);
    box(406,324,15,1,INDIGO);
    box(433,332,14,1,COBALT);
    box(413,337,7,1,ROSE);
    box(382,343,29,1,S);
    box(411,351,21,1,DENIM);
    box(430,348,15,1,INDIGO);
}

void pedestrian() {
    oval(429,301,27,3,A);
    oval(431,301,13,2,K);
    raincoat();
    hood();
    canopy();
    footfall();
}
void shower() {
    for (int k=0;k<400;k++) {
        int x=rnd(0,643),y=rnd(6,359);
        int l=rnd(4,13);
        bool exposed=x>226 && x<491;
        if(!exposed && chance(25)) continue;
        int c=exposed?pick({V,SLATE,DARK_FOREGROUND,DENIM}):pick({S,SLATE,V,DENIM});
        if(chance(12)) {c=exposed?IRIS:DARK_FOREGROUND;l+=7;}
        for(int j=0;j<=l;j++) {
            int u=x-(j+2)/5,v=y+j;
            int tone=c;
            switch (get(u,v)) {
                case RED:case BRIGHT_RED:case BRIGHT_YELLOW:case YELLOW:
                case ORANGE:case ROSE:tone=CREAM; break;
                case WINE:case BROWN:tone=ROSE; break;
                case CYAN:case TEAL:case AZURE:case BLUE:tone=ICE; break;
                case BRIGHT_CYAN:case ICE:tone=E; break;
                case CREAM:case BRIGHT_FOREGROUND:continue;
            }
            dot(u,v,tone);
        }
    }
    for(int x:{39,68,80,83,148,198,208,489,593}) {
        int y=Y(x,x<vp?-100:-107);
        box(x,y,1,rnd(3,10),x<vp?ORANGE:CYAN);
        box(x,y+rnd(12,20),1,3,x<vp?RED:TEAL);
    }
}
}

void street() {
    using namespace market;
    seed(128);
    avenue();
    power();
    noodleBar();
    bowl();
    kiosk();
    wetWindows();
    paving();
    couple();
    nearWall();
    pedestrian();
    seed(8167);
    shower();
}
