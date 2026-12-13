// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace crosswind {
constexpr int K=DARKER_BACKGROUND, D=DARK_BACKGROUND, S=BACKGROUND,
              G=SELECTION, V=MUTED, M=DARK_FOREGROUND;

// Long cloud filaments shredded by the wind. Cut a few gaps in the moon's rim.
void moon() {
    constexpr int x=216, y=77;
    for(int i=-63;i<=63;++i) for(int j=-63;j<=63;++j) {
        int d=i*i+j*j;
        bool alt=((i+j)&1)==0;
        if(d<61*61 && j<23 && (alt||d<57*57))
            dot(x+i,y+j,V);
        if(d<53*53 && (alt||d<50*50)) dot(x+i,y+j,SLATE);
        if(d<46*46 && (alt||d<44*44)) dot(x+i,y+j,IRIS);
        if(d<39*39 && (alt||d<37*37)) dot(x+i,y+j,LILAC);
    }
    oval(x,y,35,35,LILAC);
    oval(x,y,32,32,FOREGROUND);
    oval(x,y,31,31,BRIGHT_FOREGROUND);
    oval(219,76,28,28,BRIGHT_FOREGROUND);
    // Lunar seas
    oval(200,65,7,9,LIGHT_FOREGROUND);
    oval(206,63,6,5,LIGHT_FOREGROUND);
    oval(213,60,3,3,LIGHT_FOREGROUND);
    oval(194,74,4,4,LIGHT_FOREGROUND);
    oval(214,87,6,5,LIGHT_FOREGROUND);
    oval(220,84,4,3,LIGHT_FOREGROUND);
    oval(227,86,2,3,LIGHT_FOREGROUND);
    oval(233,73,4,3,LIGHT_FOREGROUND);
    oval(236,69,2,2,LIGHT_FOREGROUND);
    // Shallow bowls in the highlands cast short, broken shadows.
    poly({{190,70},{193,64},{201,60},{207,63},{201,66},{199,72},{195,73}},LIGHT_FOREGROUND);
    path({{188,68},{191,64},{195,62},{197,63}},FOREGROUND);
    path({{212,91},{215,88},{220,86},{222,89}},FOREGROUND);
    path({{234,76},{236,75},{237,72}},FOREGROUND);
    path({{211,53},{214,56},{220,55},{228,59},{232,59}},LIGHT_FOREGROUND);
    path({{212,49},{218,49},{222,51}},LIGHT_FOREGROUND);
    path({{230,82},{233,88},{235,88}},LIGHT_FOREGROUND);
    rect(202,71,205,72,BRIGHT_FOREGROUND);
    rect(203,71,204,71,FOREGROUND);
    oval(230,66,3,2,LIGHT_FOREGROUND);
    oval(231,66,2,1,BRIGHT_FOREGROUND);
    oval(208,87,2,2,LIGHT_FOREGROUND);
    rect(224,95,228,95,LIGHT_FOREGROUND);
    // Compressed bands of haze
    poly({{112,80},{153,79},{167,77},{192,77},{179,79},{201,79},{185,81},
          {173,81},{166,83},{83,84}},IRIS);
    rect(175,78,190,78,LILAC);
    rect(188,79,210,79,LILAC);
    rect(189,82,196,82,LILAC);
    poly({{207,99},{230,98},{244,94},{264,94},{272,96},{302,97},{291,100},
          {257,101},{248,104},{213,104},{229,102},{229,100}},LILAC);
    poly({{230,100},{253,97},{274,97},{295,92},{311,91},
          {358,95},{334,100},{283,104},{250,104},{270,101}},IRIS);
    rect(205,104,233,104,LILAC);
    rect(178,109,257,109,LILAC);
    // Silver on the windward, and a thin crescent of moonlight on the cloud base
    poly({{274,99},{291,97},{306,93},{318,93},{309,95},{297,96},{294,98}},SLATE);
    rect(273,100,299,100,SLATE);
    rect(252,102,274,102,LILAC);
    rect(277,105,289,105,IRIS);
    rect(173,80,188,80,MAGENTA);
    rect(165,82,176,82,LILAC);
    rect(140,85,164,85,IRIS);
    rect(169,86,187,86,LILAC);
    rect(198,87,203,87,LILAC);
    rect(212,97,224,97,FOREGROUND);
    rect(230,96,240,96,FOREGROUND);
    rect(234,95,247,95,FOREGROUND);
    rect(191,105,204,105,IRIS);
    rect(195,106,216,106,LILAC);
    poly({{152,127},{178,125},{186,124},{201,123},{191,122},{215,122},
          {234,120},{267,120},{276,123},{260,123},{248,125},{189,125}},M);
    rect(189,126,207,126,IRIS);
    rect(227,122,266,122,IRIS);
    rect(225,126,248,126,SLATE);
    rect(250,124,265,124,SLATE);
    rect(252,127,275,127,SLATE);
    rect(220,116,252,116,SLATE);
    rect(247,115,278,115,SLATE);
    // High ribbons break up the long bands above the skyline
    poly({{289,59},{331,56},{357,52},{373,51},{368,53},{352,54},{341,57}},SLATE);
    poly({{333,60},{365,58},{374,56},{415,55},{395,56},{383,59}},SLATE);
    rect(339,60,358,60,M);
    rect(324,61,346,61,M);
    rect(310,58,329,58,M);
    rect(136,53,158,53,SLATE);
    rect(123,54,146,54,SLATE);
    rect(102,55,125,55,SLATE);
    rect(147,52,176,52,SLATE);
    rect(138,57,155,57,SLATE);
    rect(144,56,163,56,M);
    for(int i:{118,305,372,599}) {
        int j=i==305?35:i==372?79:24;
        line(i,j-1,i,j+1,IRIS); line(i-1,j,i+1,j,IRIS);
        dot(i,j,LIGHT_FOREGROUND);
    }
}

void yagi(int x,int y,int h,int c,int rods) {
    line(x,y-h,x,y,c);
    int t=y-h+3;
    line(x-rods*3-4,t+4,x+rods*3+4,t-3,c);
    for(int i=-rods;i<=rods;i+=2) {
        int u=x+i*3,v=t-int(std::round(i*3.4/rods));
        line(u-2,v-3,u+2,v+3,c);
    }
    wire(x-5,t+2,x,t+18,4,c);
    box(x-3,y-4,7,5,c);
}

// Coopers' staves. The same ellipse is translated up the cylinder for each hoop.
void tower(int x,int y,int r,int h,int bottom,bool near) {
    const int ink=near?K:S, dark=near?D:G, mid=near?S:DENIM;
    const int side=near?G:V, face=near?V:M, edge=near?IRIS:LILAC;
    const int left=x-r, right=x+r, p=y+h+r/7+5, pier=3+r/12;
    // Braced legs and footings
    for(int u:{x-r*3/4,x+r*3/4,x-r/2,x+r/2}) {
        box(u-pier/2,p,pier,bottom-p+2,ink);
        line(u-pier/2,p,u-pier/2,bottom,side);
        box(u-pier/2-2,bottom-5,pier+4,6,ink);
        box(u-pier/2-2,bottom-6,pier+4,1,side);
        if(near) box(u-pier/2,bottom-4,2,2,side);
    }
    for (int d:{-1,1}) {
        int a=x-r*3/4*d, b=x+r*3/4*d;
        line(a,p+3,b,bottom-4,ink); line(a,p+4,b,bottom-3,ink);
        line(a,p+3,x,p+1,ink); line(a,p+4,x,p+1,ink);
        line(a,p+2,b,bottom-5,side);
    }
    box(x-2,p,5,bottom-p+1,ink); line(x-2,p,x-2,bottom-1,side);
    box(x-4,bottom-13,8,3,ink);
    if(near) {
        int j=(p+bottom)/2;
        box(x-4,j-4,9,9,ink);
        box(x-3,j-3,2,2,side); box(x+2,j-3,1,2,side);
        box(x-3,j+2,2,2,side); box(x+2,j+2,1,2,side);
        box(x-2,bottom-12,2,12,mid);
    }
    box(left-5,p-1,r*2+11,4,ink);
    box(left-5,p-2,r*2+11,1,face);
    // Barrel
    const auto belly=[=](int i){return int(r/7.*std::sqrt(1.0-i*i/double(r*r))+.5);};
    for (int i=-r;i<=r;++i) {
        const int u=x+i, h0=y+belly(i);
        int c=i<-r*9/10?edge:i<-r*2/3?face:i<-r/2?side:i<-r/3?mid:i<r*2/3?dark:i<r*6/7?mid:side;
        line(u,y-2,u,h0+h,c);
        line(u,h0+h-1,u,p-3,ink);
        line(u,h0-2,u,h0+3,dark);
        if (i%std::max(3,r/8)==0) {
            line(u,h0,u,h0+h-2,i<-r/2?mid:ink);
            if(near) line(u+1,h0+7,u+1,h0+rnd(10,h-5),i<-r/2?face:mid);
        } else if (i<0&&chance(18)) {
            int a=h0+rnd(5,h/2);
            line(u,a,u,a+rnd(4,h/3),i<-r/2?side:dark);
        }
        if (near&&i%5) {
            // The grain darkens at each iron band. Rain stains run down the
            // stave faces and break up the reflected bands of sky.
            int grain=(i+r)*31%29;
            int hi=i<-r*4/5?LILAC:i<-r*2/3?IRIS:i<-r/2?SLATE:i<-r/5?DENIM:
                   i<r/2?mid:i<r*6/7?side:face;
            int lo=i<-r*3/4?SLATE:i<-r/2?DENIM:i<-r/4?mid:i<r/2?ink:dark;
            for(int t=0;t<3;t++) {
                int j=h0+t*h/3;
                int k=(grain*(17+3*t)+t*19+i+r)%15;
                line(u,j+3,u,j+4+k/4,lo);
                if(k<9) line(u,j+7+k,u,j+9+k+(grain+3*t)%6,hi);
                if(k>9&&t!=2) line(u,j+19-k/4,u,j+21,lo);
            }
            if (i<0&&i>-r+1) {
                int d=std::abs(i+r-10);
                if (d<23) {
                    int c=d<7?BROWN:d<16?PLUM:side;
                    line(u,p-26+d/2-(i%4),u,p-6,c);
                    if((i+r)%5==1) line(u,p-32+d,u,p-22+d/4,PLUM);
                }
            }
        }
        for(int j:{3,h/3,2*h/3,h-5}) {
            int k=h0+j;
            line(u,k,u,k+1,ink);
            if(near) {
                dot(u,k-1,i<-r*3/4?LILAC:i<-r/2?edge:i<0?side:mid);
                if(i==-r+13 || i==3 || i==r-21) {
                    box(u-2,k-1,3,2,i<0?IRIS:side);
                    box(u-1,k-2,1,2,i<0?FOREGROUND:face);
                }
                if(i>-r+1&&i<-r+6) dot(u,k,face);
            }
        }
    }
    // Sheet-metal lid and finial
    const int apex=y-r/2-4;
    oval(x,y,r+3,r/7+1,ink);
    poly({{left-3,y},{x,apex},{right+3,y},{x,y+r/8}},dark);
    poly({{left-3,y},{x,apex},{x-r/2,y+r/12}},face);
    poly({{x-r/2,y+r/12},{x,apex},{x-2,y+r/8}},side);
    line(x,apex,left-3,y-1,edge);
    if(near) {
        poly({{x-1,apex+3},{x+21,y+2},{x+29,y+2}},mid);
        poly({{x-2,apex+5},{x-11,y+3},{x-16,y+2}},DENIM);
        poly({{x-5,apex+4},{x-23,y+3},{x-30,y+2}},M);
        line(x,apex+3,x-12,y+3,face);
        line(x,apex+5,x,y+4,DENIM);
        line(x+2,apex+3,x+9,y+4,mid);
        path({{x-35,y-1},{x-27,y+1},{x-15,y+2},{x-3,y+2}},side);
        path({{x-45,y},{x-31,y+3},{x-19,y+4}},edge);
        path({{x+4,y+4},{x+18,y+3},{x+32,y+1}},mid);
        line(x,apex+4,left+13,y+1,edge);
        line(x,apex-1,left-3,y-2,LILAC);
        line(x,apex+2,right,y,side);
    }
    line(x,apex,x+r*2/3,y+2,mid);
    line(x,apex,x-r*3/4,y+2,side);
    box(x-3,apex-2,6,4,ink); rect(x-4,apex-3,x+3,apex-3,face);
    box(x-2,apex-6,4,3,dark);
    // Maintenance ladder
    int a=right-r/4+1;
    for (int i:{a,a+std::max(4,r/5)}) {
        line(i,y-6,i,p+2,ink);
        if(near) line(i+1,y-5,i+1,p-3,side);
    }
    for(int j=y-4;j<p;j+=near?6:4) line(a,j,a+std::max(4,r/5),j,ink);
    if (near) {
        line(a,y-6,a+8,y-6,face);
        line(a-1,y-5,a-1,p-11,face);
        line(a+9,y-5,a+9,p-11,face);
        for(int k=y-5;k<p-12;k+=6) line(a+1,k,a+5,k,side);
        for (int u=left-4;u<=right+4;u+=12) line(u,p-12,u,p-2,ink);
        for (int t:{p-12,p-7}) line(left-4,t,right+4,t,ink);
        rect(left-4,p-13,left+21,p-13,face);
        box(a+1,p,10,2,dark);
        line(left+7,y+13,left+7,p-4,side);
        box(right+2,y+21,3,p-y-24,ink);
        path({{right+2,y+21},{right+2,y+4},{right+5,y+1},{right+5,y-2},
              {right+2,y-3},{right-3,y-3}},ink);
        line(right+3,y+3,right+3,y+25,ink);
        line(right+3,y+3,right+3,y+11,side);
        box(right+2,y+22,1,p-y-31,side);
        for(int j:{y+24,y+46,y+76}) {
            box(right+1,j,5,2,ink); box(right+1,j,3,1,face);
        }
        line(x-17,p-13,x+8,p-13,side);
        line(x+30,p-13,x+42,p-13,face);
        line(x+30,p-3,x+47,p-3,side);
        for(int u=x-12;u<=right;u+=12) {
            line(u,p-11,u,p-9,mid);
            box(u-1,p-4,3,2,ink);
        }
        // Service bulb on a curved bracket. Pick out the metal hoops and
        // the two uprights facing it with small warm reflections.
        int b=left+10;
        for(int i=4;i<19;i++) {
            int k=y+belly(-r+i)+2*h/3;
            dot(left+i,k-1,i<13?BROWN:PLUM);
        }
        for (int j:{p-21,p-18}) {
            line(b-6,j,b+6,j,RUST);
            line(b+4,j+1,b+11,j+2,PLUM);
        }
        box(b-3,p-30,1,12,BROWN); box(b+4,p-28,1,10,BROWN);
        oval(b,p-11,7,8,PLUM);
        oval(b,p-11,5,6,BROWN);
        box(b-3,p-15,7,8,RUST);
        path({{b+7,p-12},{b+7,p-19},{b+5,p-21},{b+1,p-21},{b,p-20},{b,p-17}},K);
        box(b-3,p-17,7,2,D); box(b-4,p-15,9,1,K);
        box(b-2,p-14,5,4,BRIGHT_YELLOW);
        box(b-1,p-14,3,3,CREAM);
        line(b-9,p-7,b+11,p-7,RUST);
        line(b-6,p-7,b+3,p-7,YELLOW);
        line(b-6,p-2,b+9,p-2,BROWN);
        box(b+2,p+3,2,13,BROWN);
        line(b-2,p+3,b-2,p+17,WINE);
        line(b,p+3,b,p+10,RUST);
        line(b+2,p+16,b+2,p+23,PLUM);
        line(b+10,p+4,b+10,p+15,WINE);
        line(b+12,p+4,b+12,p+9,BROWN);
        box(b+7,p+9,2,2,RUST);
        box(b+1,p+21,2,2,PLUM);
        line(b+5,p+5,b+23,p+20,PLUM);
        line(b+5,p+5,b+14,p+12,BROWN);
    } else if(r>20) {
        line(left+4,p-2,left+14,p-2,RUST);
        box(left+6,p-9,4,5,BROWN);
        box(left+7,p-8,2,3,BRIGHT_YELLOW);
    }
}

// Masonry and windows on the closest row, below the sweep of the skyline.
void block(int x,int y,int w,int side,int color,int edge) {
    box(x,y,w,H-y,color);
    box(x+w-side,y,side,H-y,edge);
    box(x-2,y,w+4,3,color);
    box(x-2,y-1,w+4,1,M);
    box(x+3,y-4,12,4,color);
    box(x+w-13,y-9,6,9,color);
    for(int v=y+8;v<H;v+=12) {
        for(int u=x+4;u<x+w-side-5;u+=8) {
            int c=chance(38)?pick({RUST,ORANGE,ROSE,IRIS,BLUE,M}):S;
            box(u,v,5,6,S); box(u,v,4,rnd(3,5),c);
            line(u+2,v,u+2,v+5,color);
        }
        for(int u=x+w-side+2;u<x+w-4;u+=5)
            box(u,v,3,5,chance(25)?pick({RUST,ROSE,M}):G);
        box(x,v+8,w-side,1,S);
    }
}

void distance() {
    block(181,282,29,8,G,S);
    block(269,267,75,27,DENIM,G);
    block(90,211,90,31,V,G);
    yagi(150,211,21,G,2);
    block(211,265,76,26,V,G);
    box(259,257,22,8,G); box(259,257,14,8,DENIM);
    box(257,256,26,2,S); box(260,255,12,1,M);
    box(262,260,6,4,RUST); box(264,260,1,4,G);
    box(278,265,2,34,S); line(278,266,278,290,DENIM);
    box(281,265,2,23,S);
    yagi(233,265,26,G,2);
    block(332,213,75,26,DENIM,G);
    yagi(388,213,38,S,3);
    block(261,299,85,24,G,S);
    block(140,300,82,19,G,S);
    block(526,188,100,26,G,S);
    yagi(593,188,57,DENIM,4);
    block(-20,198,144,39,G,S);
    tower(68,118,26,45,198,false);
    yagi(114,198,64,S,3);
    wire(-5,125,114,149,23,S);
}

void railing(int a,int b,int y,int h,int gap) {
    for(int x=a;x<=b;x+=gap) {
        box(x,y-h,2,h,K);
        box(x-1,y-3,4,4,K);
        line(x,y-h,x,y-5,G);
    }
    rect(a,y-h,b,y-h+1,K); rect(a,y-h-1,b,y-h-1,V);
    rect(a,y-h/2,b,y-h/2,D);
}

void grille(int x,int y,int w,int h) {
    box(x,y,w,h,D);
    for (int i=1;i<h;i+=3) box(x+1,y+i,w-2,1,G);
    box(x,y+h,w,1,V);
}

// Half courses, clipped highlights on the ridges, moss-dark joints. On the
// little front wall the exterior lamp makes a warm island in the brick.
void steps() {
    for(int y=221,row=0;y<291;y+=5,row++) {
        for(int u=452-(row%2)*6;u<565;u+=13) {
            int x=std::max(453,u),b=std::min(564,u+11);
            if(x>b) continue;
            double d=std::hypot((u+5)-479,(y-234)*1.12);
            int shade=d<15?WINE:d<26?PLUM:d<30?G:d<41?S:INK;
            if(y<226) shade=d<20?G:INK;
            if(y>276) shade=INK;
            int light=d<15?BROWN:d<23?WINE:d<28?PLUM:d<40?G:S;
            int t=(row*5+u)%6;
            if(t==4&&d>40) shade=S;
            rect(x,y,b,y+3,shade);
            if(t<4) line(x,y,std::min(x+3+t,b),y,light);
        }
    }
    rect(454,216,563,220,INK);
    for(int x:{460,488,532,559}) box(x,216,4,5,K);
    line(460,220,499,220,PLUM);
    line(472,220,487,220,WINE);
    box(528,222,3,10,D);
    box(538,223,2,4,D);
}

void slabs() {
    // Edge chips and worn patches follow the rake of the slab courses.
    for(int i=0;i<122;i++) {
        int y=rnd(292,350),x=rnd(241,637);
        if(x<385-(y-277)*7/4 || y>359-(x-252)*35/306) continue;
        int c=get(x,y),tone=c;
        if(c==G) tone=i%3==2?S:DENIM;
        if(c==S) tone=i%3?INK:G;
        if(c==WINE||c==BROWN) tone=i%3?RUST:PLUM;
        if(c==PLUM) tone=i%2?WINE:BROWN;
        if(c==RUST) tone=i%2?ORANGE:BROWN;
        if(c==tone) continue;
        int w=rnd(3,9);
        line(x,y,x+w,y,tone);
        if(i%5==0) line(x+3,y-1,x+w+4,y-1,tone);
    }
    poly({{311,338},{335,335},{340,333},{377,331},{395,334},{355,338},{333,336}},S);
    line(309,338,326,338,V); line(335,335,355,335,DENIM);
    line(357,333,376,333,V); line(371,334,385,334,M);
    line(367,335,387,335,DENIM); line(378,335,391,335,PLUM);
    path({{391,322},{396,321},{405,320},{441,321},{454,320},{476,320}},WINE);
    rect(407,321,424,321,BROWN);
    rect(424,321,438,321,ORANGE); rect(439,322,451,322,RUST);
    rect(431,324,444,324,RUST); rect(424,326,435,326,BROWN);
    rect(409,328,425,328,WINE); rect(405,329,415,329,BROWN);
    line(389,329,410,329,PLUM); line(399,330,414,330,WINE);
    rect(369,333,397,333,PLUM); rect(388,335,409,335,WINE);
    rect(404,333,418,333,BROWN); rect(413,334,433,334,WINE);
    rect(437,333,447,333,WINE); rect(452,334,462,334,PLUM);
    rect(390,337,425,337,PLUM); rect(387,337,400,337,WINE);
    rect(380,338,394,338,WINE); rect(409,339,423,339,PLUM);
    rect(388,340,406,340,PLUM); rect(385,340,392,340,BROWN);
    rect(380,341,397,341,PLUM); rect(363,339,377,339,PLUM);
    rect(360,341,374,341,PLUM); rect(381,342,389,342,PLUM);
    rect(402,336,417,336,PLUM);
    path({{559,300},{594,303},{600,306},{622,306},{632,309}},INK);
    line(519,317,538,317,V); line(508,317,518,317,DENIM);
    line(533,318,541,318,S); line(531,315,558,315,DENIM);
    line(479,302,497,302,INK);
    path({{480,302},{488,301},{515,303},{524,305},{529,305}},D);
}

// A door left ajar in the rooftop service shed
void landing() {
    uint32_t seq=state;
    rect(353,285,639,359,D);
    poly({{362,284},{639,284},{639,359},{216,359}},G);
    for(int u=359;u<725;u+=52) line(u,286,u+(u-209)*3/4,359,S);
    for(int v:{289,300,316,341}) line(362-(v-277)*7/4,v,639,v,S);
    railing(354,637,281,27,18);
    rect(353,278,639,290,D);
    rect(353,277,639,279,V);
    rect(353,280,639,280,S);
    // Low skyline side wall
    poly({{397,227},{452,213},{452,297},{397,285}},G);
    line(397,228,397,285,V);
    rect(452,213,566,297,D);
    rect(452,220,566,227,K);
    for(int i=226;i<297;i+=6) {
        if(i%12==10) box(452,i,111,1,INK);
        line(399,i+10-(i-226)/4,450,i,DENIM);
    }
    for(int i=0;i<9;i++) {
        int y=234+i*6;
        for(int x=413+(i%2)*7;x<450;x+=14) {
            int v=y+(430-x)*(4-i)/36;
            line(x,v,x,v+4,DENIM);
            if(x<436) line(x,v,x+6,v,G);
        }
    }
    steps();
    for (int i:{404,408,439}) {
        box(i,229,2,52,S);
        box(i+1,229,1,52,V);
    }
    grille(417,242,15,21);
    rect(449,225,452,297,K); line(450,225,450,296,V);
    rect(454,290,565,298,K);
    // Roof lip
    poly({{393,225},{450,210},{570,210},{566,215},{449,216},{393,231}},D);
    line(393,225,450,210,IRIS); rect(450,210,570,210,V);
    line(393,226,450,211,V); rect(450,211,570,211,G);
    line(394,229,450,214,K);
    tower(496,64,44,78,210,true);
    yagi(413,220,93,K,5);
    yagi(431,217,42,K,3);
    wire(413,158,451,171,17,K);
    // Recessed frame, spill and cast shadows
    rect(457,235,503,296,S);
    rect(460,237,500,296,WINE);
    rect(464,242,495,296,RUST);
    rect(467,245,493,296,ORANGE);
    rect(467,247,493,251,YELLOW);
    rect(467,249,493,249,CREAM);
    rect(467,253,493,256,RUST);
    rect(471,259,484,262,RUST);
    rect(469,269,491,270,YELLOW);
    rect(466,283,491,295,RUST);
    rect(466,284,491,286,BROWN);
    for (int i=0;i<3;++i) box(467,289+i*3,25,1,ORANGE);
    rect(466,245,468,295,BROWN);
    // Light on the ground
    poly({{464,297},{479,297},{458,338},{364,338}},PLUM);
    poly({{466,297},{479,297},{450,330},{392,330}},WINE);
    poly({{467,297},{479,297},{446,322},{416,322}},BROWN);
    poly({{468,296},{479,296},{459,309},{443,309}},RUST);
    for(int y:{300,316}) line(369,y,520,y,DENIM);
    line(426,317,448,317,RUST); line(448,317,459,317,BROWN);
    line(450,304,458,304,ORANGE);
    line(466,301,475,301,ORANGE);
    rect(408,326,420,326,BROWN); rect(421,327,434,327,BROWN);
    line(395,319,404,319,V); line(419,302,429,302,DENIM);
    line(494,319,531,319,DENIM); line(482,323,489,323,DENIM);
    line(468,327,491,327,DENIM); line(321,345,370,345,DENIM);
    // Dried marks on the slabs, with a coil of cable in the shade
    poly({{285,349},{305,347},{334,348},{360,345},{392,346},{331,351},{306,351}},S);
    line(305,346,316,346,DENIM);
    line(362,345,373,345,DENIM);
    path({{340,321},{362,321},{366,320},{388,320},{373,322},{358,322}},DENIM);
    line(376,309,393,309,DENIM); line(387,311,408,311,DENIM);
    line(478,324,493,324,S); line(483,325,491,325,S);
    line(492,326,532,326,DENIM);
    oval(541,310,18,5,S); oval(541,310,12,3,G);
    wire(532,305,546,314,7,D);
    wire(538,305,546,314,5,S);
    path({{519,313},{525,309},{535,308},{546,310},{558,308},{566,302},{565,295}},D);
    seed(839);
    slabs();
    state=seq;
    // Parapet, looking down its length
    poly({{353,277},{353,293},{209,359},{193,359}},K);
    poly({{353,277},{363,277},{221,359},{193,359}},V);
    poly({{363,278},{363,292},{239,359},{219,359}},D);
    line(194,358,352,277,IRIS);
    line(221,358,363,278,DENIM);
    for(int i:{1,2,3}) {
        int y=273+i*i*8;
        line(353-(y-277)*160/82,y,363-(y-277)*142/82,y,S);
    }
    for(int k:{10,20,49,54,68,79}) {
        int y=k+277,a=353-k*160/82;
        line(a+4,y,a+9,y,k%2?M:SLATE);
        line(a+3,y+1,a+6,y+1,k%2?SLATE:DENIM);
    }
    line(348,288,319,305,G);
    line(305,313,247,346,S);
    line(318,301,279,323,SLATE);
    // Door
    poly({{480,249},{494,245},{494,296},{480,302}},K);
    poly({{482,250},{492,247},{492,295},{482,299}},S);
    line(480,249,480,302,YELLOW);
    rect(480,273,484,274,ORANGE);
    for(int v=258;v<269;v+=2) rect(484,v,490,v,K);
    box(458,294,21,2,BROWN);
    box(494,294,7,2,BROWN);
    rect(462,297,479,298,RUST);
    // Fused exterior light
    rect(472,231,487,239,PLUM);
    box(474,232,11,5,BROWN); box(476,233,7,3,BRIGHT_YELLOW);
    box(477,233,5,2,CREAM);
    box(465,240,15,1,RUST); box(471,241,14,1,BROWN);
    line(459,263,459,286,PLUM);
    line(479,253,479,263,BRIGHT_YELLOW);
    rect(481,274,484,274,YELLOW);
    box(481,288,1,10,RUST);
    rect(467,243,490,243,BRIGHT_YELLOW);
    box(465,245,2,18,BROWN); box(464,274,2,17,BROWN);
    path({{479,264},{476,265},{474,268},{474,283},{471,286}},BROWN);
    path({{479,265},{477,266},{475,269},{475,283},{472,286}},BRIGHT_YELLOW);
    line(469,274,478,274,RUST);
    rect(471,253,479,253,ORANGE);
    line(482,250,492,247,BROWN);
    line(482,251,491,248,WINE);
    rect(482,252,483,277,PLUM); rect(483,268,488,269,PLUM);
    box(483,272,3,6,G); box(483,275,7,1,D);
    box(483,272,2,3,RUST); box(483,273,6,1,YELLOW);
    box(486,274,3,1,BROWN); box(483,273,2,1,CREAM);
    rect(472,273,479,273,ORANGE);
    path({{484,281},{484,293},{490,291}},G);
    line(487,280,491,279,G);
    line(482,300,492,296,PLUM);
    box(494,252,2,6,PLUM); box(494,286,2,6,PLUM);
    rect(460,240,460,271,BROWN);
    line(468,239,489,239,BROWN);
    line(477,238,484,238,RUST);
    // Breaker panels, ducts and ladder
    grille(533,235,21,11);
    for(int x:{512,517,526,558}) {
        box(x,221,2,72,K); line(x,222,x,290,G);
    }
    rect(506,251,534,273,D); rect(508,252,531,270,G);
    rect(508,251,531,251,V); rect(509,255,521,262,S);
    for (int u:{511,514,517}) box(u,257,2,2,u==511?RED:V);
    rect(525,255,528,268,S);
    box(510,255,4,6,PLUM); box(510,256,3,4,WINE);
    box(511,257,2,2,BRIGHT_RED); box(511,260,3,1,ROSE);
    box(509,264,12,1,S);
    box(510,265,9,1,DENIM);
    box(510,267,7,1,DENIM);
    box(525,260,4,2,V);
    box(525,262,4,1,K);
    box(524,256,1,11,DENIM);
    for(int y:{231,245,280}) {
        box(510,y,18,2,D);
        box(510,y,9,1,PLUM);
        box(510,y,3,1,WINE);
        box(525,y,3,1,G);
    }
    box(506,253,1,15,PLUM); box(508,251,8,1,WINE);
    wire(515,270,565,255,11,K);
    for(int x:{540,554}) {
        box(x,202,3,102,K);
        box(x,201,2,2,G);
        line(x,204,x,297,G);
    }
    for(int y=205;y<300;y+=8) {
        line(541,y,555,y,S);
        line(541,y+1,555,y+1,K);
    }
    wire(564,241,650,186,13,K);
    wire(564,244,650,187,16,K);
}

// A second terrace cut by the bottom of the frame. A service ladder gives scale.
void terrace() {
    rect(0,265,131,359,K);
    poly({{0,249},{128,249},{203,295},{0,307}},G);
    railing(0,126,249,26,14);
    for (int i=0;i<6;++i) box(126+15*i,222+9*i,2,31,K);
    line(126,222,202,267,K); line(126,223,202,268,K);
    line(126,236,202,281,K);
    rect(0,249,128,255,D);
    poly({{126,248},{202,293},{202,300},{126,255}},S);
    line(126,248,202,293,V);
    for (int y:{262,274,290}) line(0,y,128+(y-255)*5/3,y,S);
    for (int x:{-90,-33,24,81}) line(x,257,x+(x-191)/2,301,S);
    // Shadows cast by the fence and compressor, with small glints of
    // clear sky between the broken roof tiles
    for (int i=0;i<5;i++) {
        int x=122+i*15,y=255+i*9;
        line(x,y,x-6,y+12,S);
        line(x+1,y,x-5,y+12,DENIM);
    }
    line(118,266,160,291,DENIM);
    poly({{8,280},{96,280},{91,290},{19,289}},D);
    line(93,268,117,268,DENIM);
    rect(101,270,113,270,V); rect(127,275,139,275,V);
    rect(120,277,136,277,DENIM); rect(125,276,133,276,V);
    rect(42,289,79,289,S); rect(52,290,83,290,DENIM);
    rect(153,291,171,291,V);
    // Compressor with grille and side louvers
    poly({{16,244},{42,234},{83,234},{96,245}},V);
    poly({{16,244},{42,234},{42,267},{16,280}},G);
    for (int i=0;i<7;i++) line(20,249+4*i,39,241+4*i,S);
    rect(42,235,83,263,D);
    poly({{18,243},{42,235},{81,235},{92,243}},DENIM);
    line(33,242,50,236,V); line(42,243,58,236,V);
    line(45,241,74,241,V); line(72,241,65,236,SLATE);
    line(21,243,93,243,G);
    rect(16,244,96,280,S);
    rect(17,244,96,244,M);
    rect(16,245,96,246,G);
    for (int i:{37,74}) {
        box(i-12,278,24,5,K);
        oval(i,262,14,14,V);
        oval(i,263,14,14,D);
        oval(i,263,10,10,S);
        poly({{i,263},{i-4,255},{i+1,252},{i+3,254}},G);
        poly({{i,263},{i+6,257},{i+10,261},{i+10,264}},G);
        poly({{i,263},{i+5,272},{i+1,274},{i-2,272}},G);
        poly({{i,263},{i-11,267},{i-10,261},{i-8,259}},G);
        for(int k=-10;k<=10;k+=4) {
            int l=int(std::sqrt(144.-k*k));
            line(i-l,263+k,i+l,263+k,DENIM);
            line(i+k,263-l,i+k,263+l,K);
        }
        oval(i,263,4,4,K);
        oval(i,263,2,2,G);
        box(i,261,2,2,V);
        path({{i-14,258},{i-10,252},{i-5,249}},M);
        path({{i+8,275},{i+12,272},{i+14,267}},G);
        box(i-9,279,18,2,D);
        box(i-7,280,4,2,G);
    }
    path({{96,255},{102,255},{105,258},{105,279},{109,283},{137,283}},K);
    path({{96,259},{99,259},{101,261},{101,282},{105,286},{137,286}},K);
    path({{96,254},{102,254},{106,258},{106,268}},V);
    box(96,251,3,11,D); box(96,250,3,1,V);
    box(99,272,9,4,D); box(100,272,7,1,V);
    path({{135,283},{142,283},{142,294}},D);
    path({{136,286},{139,286},{139,294}},K);
    box(90,248,5,2,WINE); box(92,248,2,1,ROSE);
    box(17,249,4,10,K); box(18,250,2,5,G); box(18,257,2,1,V);
    // Dark apartments below
    rect(0,295,200,359,D);
    rect(0,296,199,298,G);
    rect(0,294,202,295,V);
    rect(0,300,202,304,K);
    for(int y=306;y<360;y+=5)
        for(int x=-(y%2)*8;x<200;x+=17) {
            int c=(x+5*y)%7<2?S:INK;
            box(x+1,y,15,4,c);
            if(x>78&&x<118&&y>310) box(x+1,y,15,3,G);
        }
    line(16,298,57,298,DENIM); line(89,296,124,296,M);
    line(137,297,149,297,DENIM); line(171,294,186,294,SLATE);
    for (int x:{-17,36,89,142}) {
        int c=x==89?RUST:G;
        box(x,316,39,37,K);
        box(x+3,319,33,29,c);
        if (x==89) {
            box(x+3,320,33,5,ORANGE);
            box(x+3,322,33,1,CREAM);
            box(x+3,342,33,6,BROWN);
            box(x+27,321,7,21,BROWN);
            box(x+4,325,4,18,WINE); box(x+4,334,8,11,BROWN);
            box(x+10,335,5,2,WINE); box(x+9,338,6,5,WINE);
            box(x+8,318,21,1,BRIGHT_YELLOW);
            box(x+8,321,15,1,YELLOW);
        } else {
            box(x+3,319,33,4,DENIM);
            for(int i=2;i<26;i+=4) box(x+3,319+i,33,1,S);
        }
        box(x+18,317,3,31,K);
        box(x+2,329,34,2,K);
        box(x-1,351,41,4,K);
        box(x-1,351,41,1,G);
        if(x==89) {
            box(x+1,351,34,1,PLUM); box(x+8,351,16,1,BROWN);
            line(x+18,331,x+18,342,WINE);
            box(x+1,316,34,1,WINE);
            box(x+1,319,1,26,PLUM);
            box(x+6,351,18,1,RUST);
            box(x+10,353,8,1,BROWN);
            box(x+18,320,1,9,BROWN);
            box(x+21,346,15,1,ORANGE);
            box(x+24,341,6,5,WINE);
            box(x+23,339,8,2,WINE);
            path({{x+26,339},{x+24,336},{x+22,335}},BROWN);
            path({{x+27,339},{x+29,334},{x+32,334}},WINE);
            box(x+32,333,1,3,WINE);
        } else {
            line(x+5,320,x+15,320,V); line(x+5,321,x+10,321,DENIM);
            box(x+23,322,6,1,DENIM);
            box(x+30,324,1,16,S);
            box(x+4,348,10,1,DENIM);
        }
    }
    for(int u:{24,28,133,185}) {
        box(u,293,3,67,K); line(u,309,u,359,G);
        box(u-1,315,5,3,K); box(u-1,345,5,3,K);
    }
    for(int u:{151,171}) {box(u,282,3,78,K); line(u,282,u,359,G);}
    for(int y=282;y<360;y+=10) box(152,y,21,2,K);
    wire(-1,306,135,313,10,K);
    wire(135,312,352,344,22,K);
}

int seam(int x) {
    double t=(x-36)/377.;
    return int(std::round(105+51*t+4*42*t*(1-t)));
}

// The two tucked corners and the long loose hem move at different rates.
// Paint in textile coordinates. Follow the troughs of the folds when laying
// out the narrow seam and the double piping along the bottom edge.
void linen() {
    constexpr int x=164,y=158;
    const int colors[]={INDIGO,SLATE,IRIS,LILAC,FOREGROUND,LIGHT_FOREGROUND,BRIGHT_FOREGROUND};
    const int tape[]={DENIM,V,IRIS,SLATE,IRIS,LILAC,LILAC};
    const int hem[]={SLATE,IRIS,LILAC,MAGENTA,LILAC,MAGENTA,BRIGHT_MAGENTA};
    for(int j=0;j<68;j++) for(int i=0;i<58;++i) {
        const int k=j+y-seam(x+i);
        if(k<0) continue;
        int u=x+i-int(j*(.05+.000064*j*j));
        double t=i+.051*k*std::sin(i*.27-.05*k);
        double f=std::sin(t*.326+.43)+.41*std::sin(t*.174-.1)-.29*std::sin(t*.72+.09*k);
        int h=218-int(std::lround(2.1*std::sin(i*.25+.3)))-seam(x+i);
        double pleat=f*1.8-.32*std::sin(.15*k)-.39*k/h+.17*std::sin(.021*k*i);
        if(k<5) pleat+=k<3?.6:-.65;
        if(i<4||i>=56) pleat-=.85;
        int shade=std::clamp(int(3.4+pleat),0,6);
        int v=h-k;
        if(v<0) continue;
        int c=colors[shade];
        if(v==0) c=tape[shade];
        if(v==1||v==4||v==8) c=tape[shade];
        if(v==5||v==6) c=hem[shade];
        if(v==2) c=colors[std::min(6,shade+1)];
        if(k==0) c=INDIGO;
        if(k==1) c=FOREGROUND;
        if(k==2) c=LILAC;
        if (i==0||i==56) c=tape[shade];
        if (i==1) c=hem[shade];
        dot(u,j+y,c);
    }
    path({{167,seam(167)+1},{169,171},{169,176}},LILAC);
    path({{216,seam(216)+1},{211,179},{210,186}},IRIS);
}

// Pin each garment by the shoulders, letting the hems billow out to the left.
// Each cut has a different silhouette instead of tinting the same sprite.
void laundry() {
    wire(36,105,413,156,42,K);
    wire(-1,96,36,105,1,K);
    for(int u:{37,45,64,85,150,223,255,315,358,376,391,400}) {
        for(int i=u;i<u+8;++i) dot(i,seam(i)-1,u<150?INDIGO:V);
    }
    auto pin=[](int x) {
        int y=seam(x);
        box(x-1,y-3,3,6,S); box(x-1,y-3,2,5,BROWN);
        box(x-1,y-3,1,5,RUST); box(x-1,y-3,2,1,YELLOW);
        box(x-1,y-1,2,1,WINE);
    };
    // Jacket
    int x=113,y=seam(x);
    poly({{x,y},{x+11,y+5},{x+19,y+7},{x+28,y+10},{x+31,y+35},{x+24,y+36},
          {x+21,y+24},{x+16,y+48},{x+9,y+47},{x+4,y+44},{x-3,y+43},
          {x-12,y+38},{x-8,y+28},{x-2,y+14},{x-17,y+24},{x-21,y+17}},S);
    poly({{x,y},{x+10,y+6},{x+2,y+19},{x-9,y+36},{x-3,y+16},{x-16,y+24},
          {x-20,y+18}},V);
    poly({{x+9,y+17},{x+18,y+9},{x+15,y+24},{x+5,y+42},{x-1,y+42}},G);
    poly({{x+20,y+9},{x+27,y+10},{x+30,y+33},{x+26,y+34}},G);
    line(x-21,y+17,x,y,M); line(x,y,x+10,y+5,M);
    // Turned collar, piping, sleeve tabs, patch pockets and zipper
    auto p=[&](int i,int j){return Pt{x+i,y+j};};
    auto fold=[&](int a,int b,int c,int d,int col){line(x+a,y+b,x+c,y+d,col);};
    poly({p(0,3),p(6,3),p(11,7),p(9,16),p(2,10)},DENIM);
    poly({p(11,7),p(17,8),p(23,9),p(19,15),p(10,19)},V);
    path({p(5,3),p(11,6),p(18,6),p(16,10),p(11,12),p(5,7)},M);
    path({p(4,4),p(4,10),p(8,15)},IRIS);
    path({p(19,10),p(12,15),p(8,24),p(4,33),p(0,43)},V);
    fold(0,5,-4,14,M); fold(-4,14,-12,19,SLATE);
    poly({p(-15,14),p(-9,9),p(-4,9),p(-8,11)},M);
    fold(-19,16,-16,22,G); fold(-15,16,-14,20,M);
    fold(-11,36,-4,19,SLATE);
    fold(19,13,22,24,DENIM); fold(24,10,28,22,V);
    path({p(23,19),p(25,28),p(29,25)},DENIM);
    fold(27,32,30,31,M);
    poly({p(-3,25),p(5,28),p(1,35),p(-7,32)},DENIM);
    fold(-3,25,4,27,M); fold(-4,26,4,28,G);
    poly({p(10,29),p(17,31),p(15,37),p(8,36)},G);
    fold(10,29,17,31,V); fold(7,34,5,40,DENIM);
    fold(9,18,7,23,RUST); fold(6,27,5,30,SLATE);
    fold(9,19,8,21,YELLOW);
    path({p(7,23),p(4,32),p(1,39)},SLATE);
    fold(6,28,5,31,IRIS);
    fold(10,19,15,20,V);
    path({p(-10,36),p(-5,39),p(6,42),p(13,46),p(16,46)},V);
    path({p(-7,35),p(-1,37),p(1,37)},SLATE);
    fold(15,45,18,36,G);
    pin(x+1); pin(x+26);
    linen();
    pin(166); pin(219);
    // Two socks
    for (int i:{236,247}) {
        y=seam(i);
        poly({{i,y},{i+5,y},{i+1,y+16},{i-8,y+21},{i-10,y+16},{i-4,y+13}},ROSE);
        line(i-3,y+13,i,y,RED);
        path({{i-9,y+16},{i-3,y+13},{i,y}},RED);
        path({{i+5,y+2},{i+2,y+14},{i+1,y+17},{i-6,y+20}},WINE);
        line(i+1,y+14,i-2,y+12,BROWN); line(i-1,y+10,i+1,y+10,RED);
        line(i-9,y+16,i-6,y+18,ORANGE);
        rect(i,y+3,i+4,y+3,CREAM);
        rect(i-1,y+5,i+3,y+5,ORANGE);
        pin(i+2);
    }
    // Short-sleeve shirt
    x=274; y=seam(x);
    poly({{x,y},{x+7,y+1},{x+10,y+4},{x+14,y+4},{x+19,y},{x+24,y},
          {x+35,y+10},{x+30,y+18},{x+23,y+15},{x+16,y+41},{x+9,y+39},
          {x+2,y+40},{x-11,y+36},{x-3,y+13},{x-11,y+17},{x-16,y+9}},IRIS);
    poly({{x,y+1},{x+6,y+1},{x-1,y+12},{x-10,y+16},{x-15,y+9}},FOREGROUND);
    poly({{x+9,y+8},{x+12,y+4},{x+5,y+26},{x-8,y+36},{x-1,y+19}},LILAC);
    poly({{x+20,y+1},{x+23,y+1},{x+33,y+10},{x+30,y+15},{x+23,y+10},
          {x+17,y+21},{x+11,y+22}},LILAC);
    path({{x+6,y+1},{x+9,y+5},{x+15,y+6},{x+19,y+2}},FOREGROUND);
    line(x-8,y+34,x+5,y+37,IRIS);
    // Soft rugby stripes, clipped to a tapered fold
    path({p(-15,9),p(-9,7),p(1,1),p(6,3)},LIGHT_FOREGROUND);
    path({p(-14,11),p(-10,15),p(-8,14)},LILAC);
    path({p(24,2),p(33,10),p(29,16)},M);
    path({p(21,6),p(24,11),p(27,11)},IRIS);
    path({p(9,6),p(12,8),p(17,6),p(20,2)},M);
    poly({p(19,9),p(15,20),p(12,22),p(9,29),p(10,13)},FOREGROUND);
    for(int j:{20,26,32}) {
        int z=3-(j-20)/3;
        fold(z-8,j-1,z-4,j,M);
        fold(z-3,j,z+5,j+1,M);
        fold(z+6,j+1,z+9,j+1,IRIS);
        fold(z+10,j+1,z+17,j+2,SLATE);
    }
    poly({p(10,11),p(17,12),p(15,17),p(12,18),p(9,16)},IRIS);
    fold(11,12,16,13,MAGENTA);
    path({p(-9,35),p(-4,36),p(2,38),p(9,37),p(15,39)},LILAC);
    path({p(-4,17),p(-1,13),p(2,11)},FOREGROUND);
    path({p(5,9),p(5,15),p(1,22)},FOREGROUND);
    path({p(22,14),p(21,22),p(17,31)},M);
    pin(x+1); pin(x+23);
    // Tapered jeans
    x=329; y=seam(x);
    poly({{x,y},{x+22,y-2},{x+21,y+15},{x+14,y+49},{x+7,y+49},
          {x+9,y+23},{x-5,y+47},{x-13,y+44},{x-3,y+16}},S);
    poly({{x+1,y},{x+15,y-1},{x+5,y+19},{x-10,y+44},{x-2,y+19}},G);
    line(x+1,y,x-11,y+42,V);
    line(x,y+4,x+21,y+2,V);
    line(x+14,y+21,x+10,y+46,G);
    fold(3,1,15,0,M);
    fold(3,3,18,1,V);
    poly({p(2,5),p(8,5),p(8,10),p(4,13),p(1,10)},DENIM);
    poly({p(14,4),p(21,3),p(20,8),p(16,10),p(13,8)},G);
    fold(3,6,8,6,SLATE); fold(14,5,20,4,V);
    fold(10,4,9,19,V); fold(11,4,12,13,DENIM);
    fold(2,0,1,5,G); fold(17,-1,17,4,DENIM);
    path({p(-1,12),p(-3,21),p(-9,34),p(-11,41)},M);
    poly({p(3,15),p(6,16),p(-3,29),p(-6,29)},DENIM);
    path({p(18,13),p(16,25),p(14,31),p(14,34)},DENIM);
    fold(9,30,15,28,V); fold(-6,31,0,31,V);
    fold(-4,33,-1,33,DENIM);
    fold(12,34,10,45,V);
    fold(13,32,16,31,G);
    fold(-11,41,-4,44,V); fold(-12,43,-5,46,SLATE);
    fold(8,46,14,46,V); fold(8,48,14,48,SLATE);
    pin(x+1); pin(x+20);
}

void utility() {
    // Mast, insulators and a tilted aerial
    rect(32,61,39,296,K);
    rect(37,61,38,234,G);
    rect(31,63,40,66,D);
    rect(10,76,64,80,K); line(11,76,63,76,G);
    for (int x:{17,25,48,57}) {
        box(x-1,68,3,8,D); box(x-2,70,5,2,K); box(x-2,73,5,1,K);
    }
    path({{11,78},{34,99},{57,78}},K);
    wire(-4,36,17,71,5,K); wire(-4,59,25,71,2,K);
    wire(48,71,114,137,9,K); wire(57,71,114,139,6,K);
    for(int y:{113,143,191,231}) box(31,y,11,4,D);
    box(26,117,12,24,D); box(27,118,8,21,S);
    box(24,115,14,3,K); box(25,115,13,1,V);
    path({{19,81},{19,108},{29,119}},K);
    wire(37,150,38,211,8,K);
    wire(31,99,23,178,26,K);
    line(23,178,33,221,K);
    // Foreground parapet and heavy cables
    poly({{384,344},{557,324},{640,324},{640,359},{252,359}},K);
    line(252,359,558,324,V); line(252,360,558,325,G);
    rect(558,324,639,324,V); rect(558,325,639,325,G);
    line(267,360,572,330,S); line(572,330,639,330,S);
    // Courses in the almost black foreground wall, flashing and anchors.
    for(int x=294;x<640;++x) {
        int y=std::max(325,360-(x-252)*35/306);
        if(x%63>2) line(x,y+1,x,y+3,x%63<17?INK:D);
        for(int j=8;j<35;j+=7) {
            int t=(x+3*j)%43;
            if(t>2) line(x,y+j,x,y+j+4,t<8||((x+3*j)/43)%4==1?INK:D);
        }
    }
    for(int i:{339,455,570,612}) {
        int y=std::max(324,359-(i-252)*35/306);
        box(i,y-1,6,4,S); box(i,y-2,6,1,DENIM);
        box(i+1,y-2,3,1,V); box(i+1,y+3,4,9,K);
        box(i+1,y+4,2,2,G); box(i+1,y+10,2,2,S);
    }
    line(397,343,413,341,PLUM);
    line(413,341,434,339,WINE);
    line(416,340,428,338,BROWN);
    line(442,338,451,337,PLUM);
    line(491,333,534,328,SLATE);
    rect(578,324,598,324,SLATE);
    path({{500,359},{500,351},{504,347},{553,341},{629,341},{639,348}},K);
    path({{503,359},{503,353},{506,349},{553,343},{628,343},{638,349}},G);
    path({{504,359},{504,354},{508,350},{554,344},{628,344},{638,350}},K);
    box(551,341,6,6,K); box(552,342,4,1,DENIM);
    box(602,341,6,6,K); box(603,342,4,1,DENIM);
    rect(608,105,614,332,K);
    rect(608,112,609,323,G);
    rect(604,106,618,110,K);
    wire(541,157,610,147,13,D);
    wire(545,158,609,148,17,D);
    wire(613,148,647,116,1,K);
    wire(613,151,647,120,1,K);
    for(int y:{135,169,238,267,284,319}) box(606,y,11,4,K);
    rect(591,268,619,315,D);
    rect(591,268,591,315,G);
    rect(588,267,622,270,K); rect(589,267,622,267,V);
    grille(594,288,19,13);
    wire(592,275,533,308,13,K);
    path({{534,307},{511,308},{461,338}},K);
    wire(617,280,646,259,10,K);
    // Two pigeons on the highest crossarm
    poly({{11,67},{15,64},{20,62},{21,57},{25,56},{27,58},{27,63},
          {24,66},{16,66}},D);
    rect(26,59,29,59,K); rect(22,67,22,70,K);
    rect(19,67,19,70,K); rect(17,69,23,69,K);
    path({{11,67},{17,62},{21,62},{22,60}},G);
    poly({{31,65},{35,61},{40,61},{42,56},{44,54},{47,56},{46,59},
          {49,63},{46,67},{39,66},{36,67}},K);
    path({{31,65},{40,61},{44,62}},G);
    path({{13,66},{18,63},{23,63}},V);
    path({{18,66},{22,65},{24,62},{24,61}},G);
    path({{24,56},{26,57},{27,58}},M);
    path({{33,65},{38,62},{42,62},{45,61}},V);
    line(42,58,44,56,G);
    path({{42,64},{45,63},{46,61}},S);
    line(37,65,42,64,G);
    line(27,60,29,60,BROWN);
    dot(25,59,FOREGROUND); dot(46,57,IRIS);
    line(46,55,48,56,V); rect(47,57,49,57,K);
    rect(43,67,43,70,K); rect(46,67,46,70,K);
    box(41,71,7,5,D); box(40,70,7,2,K);
}
} // namespace crosswind

void roofs() {
    using namespace crosswind;
    sky(218,1,117);
    moon();
    seed(7105);
    auto air=city::weather[1];
    air.far=IRIS;
    air.farSide=M;
    air.bands[6]=LILAC;
    for(int u=0;u<W;) {
        int w=rnd(9,22);
        int y=154+rnd(-24,29)+int(9*std::sin(0.033*u));
        city::block(u,y,w,255,0,air);
        u+=w-1;
    }
    skyline(291,191,1,35);
    seed(501);
    distance();
    landing();
    terrace();
    laundry();
    utility();
}
