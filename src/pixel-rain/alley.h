// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// At the back of the fish market, where the air conditioners sing.
namespace alleyway {
constexpr int black = DARKER_BACKGROUND, charcoal = DARK_BACKGROUND;
constexpr int wall = LIGHTER_BACKGROUND;

// Silhouette first, then colour only the planes that catch either light.
void watcher() {
    poly({{166,219},{165,209},{168,199},{176,191},{190,181},{197,173},
          {199,167},{197,156},{198,149},{201,143},{214,151},{218,150},
          {225,141},{227,154},{231,160},{232,163},{238,166},{237,170},
          {233,175},{228,177},{226,181},{227,187},{226,189},{227,195},
          {225,202},{221,211},{221,223},{228,225},{229,228},{172,228}},black);
    // Far front leg and the curl under the chest.
    poly({{219,197},{225,200},{226,220},{231,222},{232,225},{217,225}},INK);
    path({{227,221},{230,221},{232,223},{232,225}},IRIS);
    poly({{226,181},{225,176},{220,182},{222,181},{218,188},{220,187},
          {217,199},{219,201},{218,216},{220,223},{226,225},{223,222},
          {221,221},{221,211},{226,201},{226,192},{228,195},{226,187}},PETROL);
    poly({{226,179},{223,183},{224,182},{222,193},{224,190},{222,201},
          {225,196},{225,203},{227,197},{226,188},{228,191}},TEAL);
    path({{226,180},{226,186},{228,191}},ICE);
    path({{226,202},{222,211},{222,220}},CYAN);
    path({{220,222},{221,224},{226,224},{229,226},{229,228}},BLUE);
    path({{224,226},{225,228}},PETROL);
    // Raised haunch, heel and toes.
    poly({{167,201},{179,190},{195,186},{202,178},{200,194},{189,199},
          {177,207},{173,219},{180,226},{172,225},{166,219}},INK);
    poly({{170,218},{174,200},{190,196},{200,203},{196,213},{191,220},
          {203,221},{207,224},{209,228},{183,228}},BACKGROUND);
    poly({{174,221},{176,211},{181,205},{190,202},{199,205},{199,212},
          {195,220},{202,222},{193,224},{185,223}},charcoal);
    path({{194,219},{203,220},{207,223},{209,227}},PLUM);
    line(204,226,205,228,PLUM);
    poly({{170,205},{173,198},{178,194},{188,193},{183,195},
          {190,195},{182,198},{175,204},{177,201}},PLUM);
    poly({{166,218},{165,208},{168,199},{176,191},{190,181},{186,182},
          {197,172},{200,168},{197,181},{200,178},{196,186},{197,182},
          {183,191},{187,190},{177,194},{171,200},{168,209}},ROSE);
    path({{165,214},{165,209},{167,201},{171,195},{180,188},{190,181}},BRIGHT_RED);
    path({{166,207},{171,198},{178,193}},RED);
    line(180,191,185,188,RED);
    line(184,183,192,178,BRIGHT_RED);
    line(172,197,176,193,CREAM);
    // Shoulder and collar with a bell.
    poly({{197,174},{203,179},{208,181},{225,182},{224,185},
          {210,185},{202,181},{196,177}},WINE);
    path({{197,175},{205,181},{212,183},{225,183}},RED);
    rect(217,182,220,184,BROWN);
    rect(218,182,220,183,YELLOW);
    line(219,185,219,188,BRIGHT_YELLOW);
    oval(219,190,3,3,BROWN);
    oval(220,189,2,2,ORANGE);
    box(220,187,2,2,CREAM);
    line(219,190,221,190,BROWN);
    // Ears. The head tilts up slightly.
    poly({{217,151},{225,141},{227,154},{224,159},{223,152}},PETROL);
    poly({{220,151},{224,145},{225,153}},PLUM);
    path({{217,150},{225,141},{227,154},{231,160}},ICE);
    poly({{200,168},{196,160},{197,150},{201,143},{214,151},{217,157},
          {209,162},{204,161},{208,164},{203,164},{205,168},{199,164}},BACKGROUND);
    poly({{198,158},{198,149},{201,144},{213,153},{209,152},
          {211,155},{203,153},{201,158}},ROSE);
    poly({{201,156},{201,148},{205,152},{203,152},{206,157}},WINE);
    path({{198,166},{196,159},{198,149},{201,143},{210,148}},RED);
    line(198,151,201,144,CREAM);
    line(197,155,197,160,BRIGHT_RED);
    poly({{198,159},{199,165},{197,163},{200,171},{195,169},{200,174},
          {207,178},{204,173},{208,175},{201,166}},PLUM);
    path({{197,163},{199,170},{194,168},{201,176}},ROSE);
    // Brow, reflected light on muzzle and a single bright iris.
    poly({{216,151},{223,151},{229,158},{232,163},{229,163},
          {225,157},{218,159},{222,156}},PETROL);
    line(209,149,216,150,BLUE);
    line(216,150,220,150,ICE);
    poly({{221,166},{224,162},{231,163},{237,167},{237,170},
          {234,174},{227,177},{223,176},{225,174},{221,173},{226,169}},TEAL);
    poly({{231,163},{238,166},{235,169},{230,168},{227,166}},ICE);
    poly({{231,172},{237,169},{233,175},{225,177}},CYAN);
    path({{226,154},{231,160},{232,163},{237,165},{238,166},{236,171},
          {233,175},{228,177},{226,181}},PETROL);
    line(232,164,236,166,CYAN);
    line(235,166,238,166,INK);
    line(235,167,236,168,INK);
    path({{229,170},{233,171},{236,169}},PETROL);
    path({{225,177},{232,175},{234,174}},ICE);
    path({{216,161},{222,159},{226,159}},DENIM);
    poly({{217,163},{226,160},{225,165},{221,166}},YELLOW);
    line(220,163,225,161,BRIGHT_GREEN);
    line(224,161,224,164,black);
    line(222,161,223,161,CREAM);
    line(224,162,225,162,BRIGHT_FOREGROUND);
    line(209,168,215,166,wall);
    line(211,171,215,169,wall);
    line(240,166,250,164,AZURE);
    line(242,165,246,165,ICE);
    line(232,169,246,171,CYAN);
    line(237,170,241,170,ICE);
    line(230,171,241,177,AZURE);
    line(231,172,235,174,ICE);
    line(207,222,211,227,PETROL);
    path({{190,197},{196,201},{199,207}},SELECTION);
    path({{196,218},{202,220},{205,221}},MUTED);
    line(217,211,218,219,SELECTION);
    rect(161,224,179,228,black);
    // Neon outlining gathers on short guard hairs above the shoulder
    // and on the separate arm lying across the dark mass of the chest.
    poly({{197,181},{204,184},{210,185},{205,189},{208,189},
          {198,198},{198,193},{194,195}},INK);
    poly({{199,182},{204,184},{198,190},{195,190}},wall);
    line(199,183,196,186,PLUM);
    path({{194,179},{190,184},{192,183}},RED);
    line(173,201,178,197,WINE);
    line(179,195,182,193,ROSE);
    path({{187,187},{192,184},{194,184}},WINE);
    poly({{212,190},{216,195},{217,205},{214,215},{215,223},
          {219,225},{220,228},{211,228},{209,221},{209,212},
          {206,202},{207,194}},INK);
    poly({{215,194},{219,197},{217,208},{216,217},{219,222},
          {215,220},{214,213},{216,206},{214,207},{216,202}},wall);
    path({{217,201},{216,204},{217,203}},PETROL);
    line(210,219,211,224,BACKGROUND);
    line(212,225,216,225,wall);
    line(215,220,217,223,PETROL);
    line(225,203,224,206,AZURE);
    line(216,226,217,228,SELECTION);
    line(221,226,222,228,TEAL);
    line(222,224,227,224,ICE);
    path({{212,187},{216,191},{216,194}},PLUM);
    line(216,189,219,193,RUST);
    box(218,191,3,1,BROWN);
    line(220,188,221,188,CREAM);
    line(224,184,227,179,CYAN);
    // Tail hangs over the handrail.
    poly({{179,215},{183,222},{175,226},{158,228},{152,233},{149,240},
          {149,253},{154,262},{165,270},{166,275},{162,277},{157,276},
          {145,268},{140,261},{137,252},{138,239},{142,230},{151,222},
          {161,220},{169,220}},black);
    poly({{139,248},{141,235},{145,229},{154,222},{168,220},{177,218},
          {164,224},{151,228},{144,235}},PLUM);
    path({{137,251},{138,239},{142,230},{151,222},{161,220},{169,220}},ROSE);
    path({{139,237},{142,230},{150,223}},BRIGHT_RED);
    path({{142,242},{147,232},{155,228}},WINE);
    path({{151,235},{149,241},{149,253},{154,262},{165,270}},CYAN);
    poly({{152,272},{159,270},{159,268},{166,272},{165,276},{160,277}},MUTED);
    path({{159,269},{165,271},{166,275},{164,276}},AZURE);
    path({{138,242},{137,249},{139,256},{141,258},{139,248}},PLUM);
    path({{139,259},{141,257},{145,257},{148,255}},BACKGROUND);
    path({{146,267},{148,265},{152,264}},BACKGROUND);
    line(149,249,151,255,TEAL);
    line(157,222,162,222,WINE);
}

// Small moth ascending towards the warm neon.
void moth(int x,int y) {
    poly({{x,y},{x-10,y-7},{x-9,y},{x-5,y+3},{x,y+1}},RUST);
    poly({{x-1,y},{x-9,y-6},{x-7,y},{x-3,y+2}},BRIGHT_YELLOW);
    poly({{x,y},{x+1,y-7},{x+5,y-11},{x+7,y-7},{x+5,y-3}},ORANGE);
    poly({{x,y},{x+2,y-7},{x+5,y-10},{x+4,y-4}},CREAM);
    line(x-9,y-6,x-3,y-2,CREAM);
    box(x-7,y-3,2,2,WINE);
    box(x+4,y-7,2,2,ROSE);
    line(x+1,y,x+5,y-4,BRIGHT_YELLOW);
    line(x-1,y-1,x+3,y+4,BROWN);
    line(x,y,x+2,y+2,CREAM);
    line(x-1,y-1,x-1,y-4,RUST);
    line(x-1,y-2,x-4,y-5,ORANGE);
    path({{x,y+1},{x-2,y+3},{x+1,y+4}},YELLOW);
    path({{x+2,y},{x+4,y+1},{x+3,y+3}},ORANGE);
}

void ladder() {
    // Stairs from the lower landing and their diagonal supports.
    for(int k:{0,6,31,37}) {
        int c=k==0 || k==31?MUTED:black;
        for(int x=0;x<4;x++) line(136+k+x,360,201+k+x,309,c);
    }
    for(int i=0;i<6;i++){
        int x=145+12*i,y=359-9*i;
        box(x,y-1,32,1,TEAL); box(x,y,32,5,charcoal); box(x,y,26,2,wall);
    }
    for(int i=0;i<6;i++){
        int x=169+13*i,y=350-10*i;
        box(x,y,3,10,wall);
        box(x+1,y,1,6,TEAL);
    }
    for(int k=0;k<5;k++)line(164,359-k,237,303-k,k==4?MUTED:black);
    // Landing.
    rect(-1,295,241,306,black);
    rect(-1,296,239,303,SELECTION);
    rect(-1,296,239,297,PLUM);
    rect(60,295,241,295,CYAN);
    rect(171,296,238,297,TEAL);
    for(int x=2;x<238;x+=18) {
        rect(x,300,x+10,301,charcoal);
        line(x+1,302,x+8,302,MUTED);
    }
    rect(-1,304,241,304,INK);
    // Galvanised steel catches long, broken ribbons from both signs.
    line(63,295,151,295,ROSE);
    line(78,295,104,295,RED);
    line(113,296,130,296,WINE);
    line(94,297,122,297,PLUM);
    line(38,295,61,295,PLUM);
    line(188,296,213,296,CYAN);
    line(229,295,235,295,ICE);
    line(117,303,144,303,WINE);
    line(165,303,176,303,PLUM);
    line(225,303,236,303,TEAL);
    line(2,305,117,305,BACKGROUND);
    for(int x:{7,74,174,222}){
        box(x,299,3,4,INK);
        box(x,299,2,1,x<174?WINE:SLATE);
    }
    for(int i=0;i<6;i++) {
        int x=59+i*34;
        box(x-1,230,5,65,black);
        box(x,233,2,58,i>=3?wall:PLUM);
        line(x+3,236,x+3,293,i>=3?TEAL:ROSE);
        box(x-3,288,9,7,INK);
        box(x-3,288,8,1,i>=3?TEAL:ROSE);
        box(x+3,289,2,5,wall);
        box(x-2,237,8,3,BACKGROUND);
        box(x,239,2,1,i<3?WINE:TEAL);
        box(x,243,1,13,i<3?WINE:SELECTION);
        box(x+2,265,1,6,i<3?WINE:PETROL);
        line(x+3,249,x+3,258,i>=3?CYAN:RED);
        box(x+1,291,2,1,i<3?ROSE:TEAL);
    }
    rect(49,229,242,235,black);
    rect(52,229,242,229,RED);
    rect(165,229,242,229,ICE);
    rect(169,229,229,229,PETROL);
    rect(51,230,178,231,PLUM);
    rect(178,230,242,231,TEAL);
    rect(174,230,225,231,SELECTION);
    line(93,230,133,230,ROSE);
    line(231,230,241,230,CYAN);
    box(223,228,13,8,INK);
    box(223,228,13,2,TEAL);
    box(229,228,7,1,ICE);
    box(225,230,3,6,wall);
    box(75,233,46,1,PLUM);
    box(117,229,12,1,CREAM);
    box(114,231,5,1,RED);
    box(177,233,21,1,wall);
    box(202,231,6,1,INDIGO);
    box(238,230,3,1,ICE);
    // A brace picks up cold reflections between the lower courses.
    poly({{34,306},{112,306},{100,312},{47,340},{40,340}},black);
    poly({{41,311},{94,311},{54,330}},BACKGROUND);
    path({{41,338},{106,307},{117,307}},wall);
    line(50,338,105,312,PETROL);
    line(39,311,98,311,PLUM);
    line(58,310,73,310,WINE);
    box(41,314,5,25,charcoal);
    box(41,314,1,24,DENIM);
    box(77,317,3,2,SELECTION);
    for(int i=0;i<5;i++){
        int x=59+i*34;
        rect(x+13,260,x+15,294,charcoal);
        line(x+16,261,x+16,291,wall);
        line(x+3,246,x+14,261,black);
        line(x+14,261,x+32,239,black);
    }
}

void drain(int x,int y,int h,int rim,int side,int core) {
    box(x-1,y,14,h,black);
    box(x,y,11,h,core);
    box(x+8,y,3,h,INK);
    box(x+1,y,2,h,side);
    box(x+5,y,1,h,side);
    for(int v=y+26;v<y+h-8;v+=71){
        box(x-3,v-2,18,10,black);
        box(x-2,v-2,16,6,core);
        box(x-2,v-2,16,1,side);
        box(x,v-2,4,6,side);
        box(x+5,v-2,2,6,side);
        box(x,v-2,3,3,rim);
        box(x+1,v+8,1,17,rim);
    }
}

void masonry(int x0,int y0,int x1,int y1,int w,int h,int a,int b,int c,int d){
    rect(x0,y0,x1,y1,a);
    int f=0;
    for(int y=y0;y<=y1;y+=h,f++) {
        for(int x=x0-(f%2)*w/2;x<=x1;x+=w) {
            int l=std::max(x0,x),r=std::min(x1,x+w-2);
            if(r-l<2)continue;
            int coat=pick({b,b,b,b,b,c,c,d});
            rect(l,y,r,std::min(y+h-2,y1),coat);
            if(chance(40))line(l,y,l+rnd(1,r-l),y,d);
        }
    }
}

void market() {
    // End wall, recessed sash windows and pipes.
    masonry(-13,0,99,200,21,9,INDIGO,PLUM,INDIGO,WINE);
    masonry(-13,201,99,359,21,9,INK,BACKGROUND,charcoal,wall);
    rect(0,0,13,359,INK);
    for(int y:{-16,139}){
        box(0,y,60,122,black);
        box(0,y+5,55,109,wall);
        for(int i=0;i<2;i++){
            for(int j=0;j<3;j++){
                int x=27*i,v=y+8+j*35;
                box(x,v,23,30,y>0?INDIGO:DENIM);
                box(x+1,v,21,26,y>0?PLUM:INDIGO);
                line(x+1,v+29,x+21,v+29,ROSE);
                box(x+18,v,4,22,y>0?WINE:PLUM);
                line(x+21,v+4,x+21,v+25,y>0?ROSE:WINE);
                if(v<171)box(x+21,v+11,1,11,v>42?RED:ROSE);
                if(v>42 && v<171)box(x+20,v+13,1,4,ROSE);
                for(int p=0;p<5;p++)
                    box(x,v+5*p,17,2,y>0?wall:SELECTION);
                box(x,v,1,29,INK);
            }
        }
        box(52,y+5,3,111,WINE);
        line(57,y+4,57,y+116,ROSE);
        box(0,y+112,65,11,black);
        box(0,y+112,65,3,WINE);
        box(0,y+112,64,1,RED);
        box(0,y+115,61,4,wall);
    }
    rect(92,0,103,359,charcoal);
    rect(98,35,103,181,ROSE);
    rect(99,47,103,163,RED);
    rect(104,152,104,356,TEAL);
    drain(68,-33,400,RED,PLUM,wall);
    box(86,0,4,355,black);
    line(86,42,86,247,ROSE);
    line(87,72,87,157,RED);
    box(52,186,49,7,black);
    box(54,186,47,3,WINE);
    line(57,186,96,186,ROSE);
    // Faint pools of rose light on mortar, iron and the opened blind.
    for(int y:{64,73,110,128,161}){
        int a=68+(y%4)*4;
        line(a,y,84,y,WINE);
        line(a,y+1,a+3,y+1,ROSE);
    }
    line(82,67,82,103,WINE);
    line(72,66,72,90,ROSE);
    line(70,100,70,112,RED);
    line(88,74,88,93,RED);
    line(77,132,77,141,WINE);
    line(83,151,83,160,WINE);
    line(88,174,88,181,WINE);
    line(75,85,75,94,ROSE);
    for(int y:{28,63,148}){
        box(31,y+9,12,1,PLUM);
        box(34,y+14,10,1,WINE);
        box(39,y+19,6,1,ROSE);
    }
    wire(10,108,67,140,13,black);
    wire(7,108,66,143,13,black);
    // Double-sided enamel sign on projecting stays.
    for(int y:{49,133}) {
        rect(65,y,144,y+6,black);
        box(68,y+1,71,2,WINE);
        box(72,y+1,24,1,RED);
        line(94,y-13,111,y,PLUM);
        line(94,y-12,111,y+1,black);
    }
    rect(100,35,154,154,charcoal);
    rect(103,33,150,157,charcoal);
    rect(102,37,152,152,PLUM);
    rect(106,35,149,154,PLUM);
    rect(146,37,152,152,wall);
    rect(148,37,150,152,black);
    rect(151,39,152,149,TEAL);
    for(int y:{48,87,122,145})box(148,y,6,3,SELECTION);
    rect(106,39,143,150,WINE);
    rect(104,42,145,147,WINE);
    rect(108,42,141,147,PLUM);
    rect(107,44,142,145,PLUM);
    rect(111,45,138,145,INDIGO);
    auto loop=[](int offset,int c) {
        rect(109,40+offset,140,40+offset,c);
        rect(109,149-offset,140,149-offset,c);
        rect(105+offset,44,105+offset,145,c);
        rect(144-offset,44,144-offset,145,c);
        line(105+offset,44,109,40+offset,c);
        line(105+offset,145,109,149-offset,c);
        line(144-offset,44,140,40+offset,c);
        line(144-offset,145,140,149-offset,c);
    };
    loop(0,RED);loop(1,ROSE);
    line(105,61,105,96,CREAM);
    line(110,40,130,40,CREAM);
    line(144,119,144,144,CREAM);
    for(int y:{51,87,121,144}) {
        box(147,y,4,2,SELECTION);
        box(149,y,2,1,MUTED);
    }
    line(102,53,102,82,ROSE);
    line(102,89,102,114,ROSE);
    line(103,78,103,102,RED);
    line(143,50,143,61,RED);
    line(143,75,143,88,RED);
    for(int y=56;y<145;y+=8){
        for(int i=0;i<3;i++){
            line(109+i,y+3*i,110+i,y+3*i,WINE);
            line(140-i,y+3*i,141-i,y+3*i,WINE);
        }
    }
    // A fish of bent glass, swimming up a current of bubbles.
    for(Pt b:{Pt{117,56},Pt{130,65},Pt{119,72}}) {
        int r=b.x==117?5:3;
        oval(b.x,b.y,r+2,r+2,WINE);
        oval(b.x,b.y,r,r,BRIGHT_RED);
        oval(b.x,b.y,r-1,r-1,INDIGO);
        line(b.x-1,b.y-r,b.x+1,b.y-r,CREAM);
    }
    poly({{125,78},{135,89},{136,101},{128,117},{135,128},{124,125},{115,133},
          {116,121},{122,115},{113,101},{113,91}},WINE);
    for(int i:{-1,1,0}) {
        int c=i?RED:CREAM;
        path({{125+i,80},{116+i,89},{114+i,95},{116+i,103},{124+i,115},
              {133+i,102},{134+i,96},{133+i,89},{125+i,80}},c);
        path({{124+i,115},{116+i,121},{115+i,131},{124+i,124},
              {134+i,128},{130+i,119},{124+i,115}},c);
        path({{115,95+i},{126,98+i},{134,95+i}},c);
        line(121,104+i,131,97+i,c);
    }
    oval(122,89,3,3,RED);
    box(121,88,3,3,CREAM);
    box(115,140,20,1,RED);
    box(121,139,9,1,CREAM);
}

// A waxy leaf hangs on a bowed stem. The top facing the fish sign gets
// an interrupted glossy reflection. Veins stop just short of that rim.
void leaf(int x,int y,int dx,int rise,int sag,int width,int glow) {
    auto p=[&](int j,int offset) {
        double t=.05*j;
        return Pt{x+int(std::lround(t*dx)),y+int(std::lround(
            -4*t*(1-t)*rise+t*sag+std::sin(3.14159265*t)*offset*width/10))};
    };
    auto band=[&](Pt a,Pt b,int c){line(a.x,a.y,b.x,b.y,c);};
    int edge[]={SELECTION,WINE,ROSE,RED};
    int up[]={BACKGROUND,SELECTION,PLUM,WINE};
    int down[]={black,INK,BACKGROUND,PLUM};
    for(int j=0;j<20;j++){
        poly({p(j,-10),p(j+1,-10),p(j+1,10),p(j,10)},down[glow]);
        poly({p(j,-10),p(j+1,-10),p(j+1,-1),p(j,-1)},up[glow]);
    }
    for(int j=0;j<20;j++){
        band(p(j,10),p(j+1,10),black);
        if(j>=5 && j<=14)band(p(j,-10),p(j+1,-10),edge[glow]);
        if(j<=13)band(p(j,0),p(j+1,0),j<5?down[glow]:edge[std::max(0,glow-1)]);
    }
    if(width>=6)for(int j:{3,7,11}) {
        band(p(j,0),p(j+4,-8),down[glow]);
        band(p(j,0),p(j+3,8),up[glow]);
    }
    if(glow>=2)band(p(8,-7),p(11,-7),edge[glow-1]);
}

void vine(){
    // The sill holds a glazed, slightly tapered pot and a shallow saucer.
    poly({{9,258},{62,258},{57,291},{15,291}},black);
    poly({{11,264},{59,264},{55,290},{17,290}},INK);
    poly({{24,261},{58,261},{54,289},{33,289}},BACKGROUND);
    poly({{40,266},{58,266},{54,288},{46,288}},PLUM);
    poly({{42,266},{52,266},{48,286},{44,277}},wall);
    path({{57,270},{55,280},{53,287}},ROSE);
    path({{53,269},{51,280},{51,286}},WINE);
    box(6,257,58,9,black);box(8,258,54,5,wall);
    box(25,258,37,2,PLUM);
    box(36,258,25,1,ROSE);
    box(49,259,11,3,WINE);
    line(51,259,56,259,RED);
    rect(7,290,61,294,black);
    rect(29,290,59,292,wall);
    rect(41,290,58,290,ROSE);
    rect(47,291,54,292,PLUM);
    line(19,288,28,288,SELECTION);
    // Stem silhouettes support the left, upright and trailing shoots.
    path({{34,259},{29,228},{15,211},{-4,201}},black);
    path({{40,259},{45,229},{61,204},{62,189}},black);
    path({{41,254},{46,229},{62,204},{63,190}},WINE);
    path({{27,258},{23,220},{30,190}},black);
    path({{28,247},{24,220},{31,190}},PLUM);
    leaf(17,214,-34,9,-14,5,0);
    leaf(30,191,16,8,-16,4,2);
    leaf(29,199,-24,8,-15,5,0);
    leaf(28,205,26,6,-3,6,1);
    leaf(62,191,19,7,-19,4,3);
    leaf(62,197,-19,4,-19,5,1);
    leaf(57,211,31,8,-10,6,3);
    leaf(51,220,31,9,-2,6,2);
    leaf(26,221,-38,11,-7,7,1);
    leaf(26,229,27,7,-11,6,2);
    leaf(29,236,-32,8,-3,7,0);
    leaf(37,245,35,9,-9,7,1);
    leaf(26,247,-35,9,1,6,1);
    leaf(53,238,40,8,13,7,2);
    leaf(34,250,32,7,7,7,2);
    leaf(32,252,-23,7,17,6,0);
    leaf(33,250,11,4,22,5,1);
    leaf(27,252,-35,6,7,5,0);
}

void canopy() {
    // Upper landing crops the pipework and casts the upper left into shadow.
    rect(0,0,204,18,black);
    rect(0,16,204,17,SELECTION);
    for(int x=9;x<204;x+=13)box(x,8,7,5,INK);
    poly({{199,18},{190,18},{95,63},{95,70}},black);
    poly({{199,18},{183,18},{95,60},{95,63}},wall);
    line(149,41,196,20,PLUM);
    rect(0,18,159,24,charcoal);
    line(43,24,152,24,PLUM);
    for(int x:{128,178}){
        box(x,13,4,8,wall);
        box(x,13,2,2,MUTED);
    }
    line(151,36,185,20,MUTED);
}

// Hand-shaped rolls of vapour. q is optical depth along a strand and r is
// its apparent radius. Use the largest contribution within one strand,
// but let separate strands build opacity where they overlap.
struct Drift {
    struct Knot { int x,y,r,q; };
    static constexpr int ox=112,oy=54,w=292,h=243;
    int amount[h][w]={};
    void roll(std::initializer_list<Knot> points) {
        int lo=w,hi=0,top=h,foot=0;
        int a[h][w]={};
        int n=int(points.size());
        auto p=[&](int i){return points.begin()[std::clamp(i,0,n-1)];};
        for(int i=0;i<n-1;i++){
            Knot u=p(i-1),v=p(i),s=p(i+1),t=p(i+2);
            int count=2*(std::abs(s.x-v.x)+std::abs(s.y-v.y)+1);
            for(int j=0;j<=count;j++){
                double m=double(j)/count;
                auto cubic=[m](int a,int b,int c,int d){
                    return b+.5*m*(c-a+m*(2*a-5*b+4*c-d+m*(3*(b-c)+d-a)));
                };
                double x=cubic(u.x,v.x,s.x,t.x)-ox;
                double y=cubic(u.y,v.y,s.y,t.y)-oy;
                double r=std::max(1.,cubic(u.r,v.r,s.r,t.r));
                double q=cubic(u.q,v.q,s.q,t.q);
                int l=std::max(0,int(x-r)),rgt=std::min(w-1,int(x+r));
                int b=std::max(0,int(y-r)),e=std::min(h-1,int(y+r));
                lo=std::min(lo,l);hi=std::max(hi,rgt);
                top=std::min(top,b);foot=std::max(foot,e);
                for(int k=b;k<=e;k++) for(int z=l;z<=rgt;z++){
                    double f=1-((x-z)*(x-z)+(y-k)*(y-k))/(r*r);
                    if(f<=0)continue;
                    int val=std::lround(q*f);
                    if(std::abs(val)>std::abs(a[k][z]))a[k][z]=val;
                }
            }
        }
        for(int j=top;j<=foot;j++)for(int i=lo;i<=hi;i++)
            amount[j][i]=std::max(0,amount[j][i]+a[j][i]);
    }

    // Horizon, cool neon, and the pink tube above the cat each contribute
    // a separate light. Keep the apartment lights visible through all
    // but the brightest part of each roll. Stipple only the margins.
    void illuminate() const {
        constexpr int cool[]={0,COBALT,TEAL,DARK_FOREGROUND,CYAN,ICE,BRIGHT_FOREGROUND};
        constexpr int silk[]={0,COBALT,SLATE,DARK_FOREGROUND,AZURE,BLUE,ICE};
        constexpr int pink[]={0,INDIGO,SLATE,IRIS,LILAC,MAGENTA,LIGHT_FOREGROUND};
        constexpr int weave[4][4]={{0,8,2,10},{12,4,14,6},{3,11,1,9},{15,7,13,5}};
        for(int j=0;j<h;j++)for(int i=0;i<w;i++) {
            int x=i+ox,y=j+oy,b=get(x,y);
            int f=amount[j][i];
            if(!f)continue;
            int s=weave[y&3][x&3]-8;
            int d=f<52?s*3/5:s/3;
            int depth=std::min(6,(f+10+d)/19);
            if(depth<1)continue;
            bool hot=b==ICE||b==ORANGE||b==YELLOW||b==BRIGHT_CYAN||b==BLUE||b==CREAM;
            bool pale=b==TEAL||b==SLATE||b==DARK_FOREGROUND||b==CYAN||b==MUTED;
            // A diagonal division ties the light to the two opposing signs.
            int spill=x+y/2+s/2+int(8*std::sin(y*.11)+6*std::sin(x*.13));
            const int *light=spill<309?pink:spill<386?silk:cool;
            bool warm=b==YELLOW||b==ORANGE;
            if(hot && depth<=1) continue;
            if(hot) {
                if(depth<4 || warm)dot(x,y,warm?CREAM:ICE);
                else dot(x,y,light[std::min(depth+1,6)]);
                continue;
            }
            int lift=depth<3 && pale;
            if(b==CYAN && depth<3)lift++;
            if(b==TEAL && depth==3 && (x+y)%2==0 && y>211)lift++;
            if(b==CYAN && depth>=3) lift=1;
            int out=light[std::min(6,depth+lift)];
            // Near the enamel sign, rose light strikes the outer side of
            // the folds before changing into blue over the cool city.
            if(x<201+s/2 && y<183+s/2) {
                int shine=f+(194-x)/2+d;
                out=shine>=68?LILAC:shine>=52?ROSE:shine>=42?IRIS:
                    shine>=32?WINE:shine>=21?PLUM:INDIGO;
            }
            if(light==cool && depth==3 && spill>420)
                out=lift?CYAN:AZURE;
            if(light==cool && depth==4 && spill<398)
                out=AZURE;
            dot(x,y,out);
        }
    }
};

void steam() {
    Drift v;
    // Broad, dim, wind-sheared layer at the rear.
    v.roll({{343,297,18,18},{320,266,33,15},{285,240,45,12},{299,209,40,13},
            {276,164,48,11},{255,120,34,6},{219,92,22,0}});
    v.roll({{254,197,31,13},{234,164,42,19},{195,147,31,18},{161,125,16,0}});
    v.roll({{291,224,3,0},{310,225,14,14},{313,208,12,17},{337,201,10,12},
            {348,178,6,10},{343,166,2,0}});
    v.roll({{318,269,9,20},{340,248,21,21},{337,226,11,16},{318,224,4,0}});
    // The jet rises vertically out of the louvres, folds back on itself
    // and breaks into several separate sheaves above the roofs.
    v.roll({{336,297,12,63},{338,281,13,48},{330,267,17,42},{305,258,12,31},
            {296,247,9,39},{299,233,6,29},{292,223,2,0}});
    v.roll({{351,295,6,45},{354,281,10,39},{347,267,14,23},{344,247,5,5},
            {352,237,1,0}});
    v.roll({{325,295,6,48},{323,284,9,25},{314,274,10,32},{293,270,13,14},
            {282,254,5,24},{287,244,4,0}});
    v.roll({{334,286,7,-27},{331,271,4,-25},{314,265,3,-6}});
    v.roll({{346,291,3,0},{346,276,5,-29},{339,263,3,-20},{328,259,1,0}});
    v.roll({{316,291,3,0},{313,281,3,38},{298,277,2,30},{288,269,1,0}});
    v.roll({{363,295,3,28},{368,281,5,26},{361,270,7,16},{362,254,2,0}});
    v.roll({{323,266,2,11},{311,256,6,33},{310,243,7,20},{297,239,7,16},
            {281,227,10,12},{293,210,5,13},{285,196,1,0}});
    // Backflow in the lee of the building. Hollow, lit curls alternate
    // with thin glimpses of the city through their centres.
    v.roll({{294,263,8,0},{269,252,14,26},{258,232,12,26},{261,224,8,26},
            {255,211,9,29},{240,207,4,22},{229,209,2,0}});
    v.roll({{284,240,6,0},{271,229,7,17},{276,208,12,25},{266,192,15,28},
            {247,185,10,23},{239,194,3,16},{242,201,1,0}});
    v.roll({{266,248,3,0},{258,243,3,17},{249,220,3,24},{236,218,1,0}});
    v.roll({{273,213,5,0},{266,209,5,-21},{260,199,8,-31},{241,199,3,-13}});
    v.roll({{295,212,2,0},{306,195,9,21},{294,180,13,29},{275,183,10,15},
            {266,173,6,12},{267,161,4,0}});
    v.roll({{313,178,1,0},{321,160,5,14},{309,149,7,20},{299,148,3,0}});
    // Dissipation. Fine drifting shapes take up the rose light of the sign.
    v.roll({{298,172,3,0},{283,157,17,16},{253,163,20,20},{229,149,21,18},
            {227,132,12,17},{210,123,6,8},{196,124,1,0}});
    v.roll({{274,138,6,0},{285,130,9,15},{267,114,16,18},{242,120,8,12},
            {231,112,3,6},{221,91,1,0}});
    v.roll({{246,148,4,0},{255,136,4,14},{252,118,6,10},{238,110,2,0}});
    v.roll({{214,146,2,0},{189,134,9,18},{169,139,10,12},{156,131,2,0}});
    v.roll({{194,177,4,0},{181,171,10,14},{177,155,7,19},{162,155,3,7},
            {142,162,1,0}});
    v.roll({{200,123,2,0},{206,108,9,13},{226,104,8,10},{237,92,4,7},
            {222,84,3,0}});
    v.roll({{287,117,2,0},{287,100,6,8},{262,91,8,10},{248,73,4,0}});
    // Narrow, separate filaments light up where the vapour folds back.
    v.roll({{321,296,2,25},{321,286,3,52},{315,281,2,34},{302,274,1,0}});
    v.roll({{347,295,2,24},{347,279,3,29},{340,268,4,28},{324,262,2,0}});
    v.roll({{361,291,2,0},{358,282,2,39},{354,270,4,27},{355,263,1,0}});
    v.roll({{294,263,1,0},{275,259,4,27},{266,246,3,32},{267,238,2,17},
            {262,232,1,0}});
    v.roll({{275,227,2,0},{276,212,3,27},{271,203,4,26},{257,190,2,11},
            {251,191,1,0}});
    v.roll({{316,226,1,0},{322,211,3,16},{337,199,3,12},{336,191,1,0}});
    v.roll({{288,230,1,0},{298,218,4,16},{295,205,2,17},{281,202,1,0}});
    v.roll({{279,189,1,0},{294,182,5,26},{291,172,3,19},{283,170,2,0}});
    v.roll({{277,169,1,0},{258,161,4,16},{240,153,6,20},{237,141,3,14},
            {244,134,2,0}});
    v.roll({{225,146,3,0},{219,132,4,15},{203,127,4,19},{184,131,2,0}});
    v.roll({{197,165,2,0},{176,164,6,15},{173,150,3,17},{160,150,1,0}});
    v.roll({{337,294,6,13},{335,272,3,32},{321,266,3,22},{314,256,2,0}});
    v.roll({{303,252,3,0},{297,244,5,27},{302,238,2,13},{301,229,1,0}});
    v.roll({{285,156,1,0},{295,163,4,18},{305,166,4,22},{317,162,2,11},
            {318,155,1,0}});
    v.roll({{260,194,2,0},{272,186,4,24},{278,175,3,13},{269,166,1,0}});
    v.roll({{315,242,3,0},{286,227,8,18},{293,207,5,9},{288,194,4,7},
            {277,191,2,0}});
    // Cooler air breaks up the base and creates windows through the jets.
    v.roll({{298,245,3,0},{299,253,4,-20},{313,260,5,-17},{331,260,3,-10},
            {336,265,1,0}});
    v.roll({{287,255,1,0},{275,251,7,-17},{269,241,6,-11},{273,230,2,0}});
    v.roll({{290,228,1,0},{290,237,5,-22},{287,251,5,-13},{283,259,1,0}});
    v.roll({{320,278,2,0},{315,274,6,-18},{300,270,4,-11},{296,267,2,0}});
    v.roll({{351,274,2,0},{354,264,7,-17},{342,257,5,-9},{332,257,1,0}});
    v.roll({{341,261,2,1},{329,259,4,34},{319,254,6,32},{308,243,2,0}});
    v.roll({{279,264,2,0},{265,259,3,22},{258,251,6,18},{244,243,2,0}});
    v.roll({{205,173,1,0},{194,170,10,18},{188,159,6,12},
            {180,142,5,11},{156,147,2,0}});
    v.roll({{204,129,2,0},{190,128,5,18},{181,119,6,12},{172,114,2,0}});
    v.roll({{194,179,2,0},{176,166,3,13},{165,163,4,11},{145,153,2,0}});
    v.roll({{197,170,2,0},{179,173,7,15},{165,166,6,9},{153,164,2,0}});
    v.roll({{156,145,1,0},{176,149,4,15},{192,154,4,18},{215,149,7,23},
            {234,144,4,12},{254,151,2,0}});
    v.roll({{220,124,3,0},{238,131,9,17},{259,125,5,11},{281,132,5,10},
            {298,130,3,0}});
    v.roll({{288,159,3,0},{306,152,6,17},{307,139,5,11},{291,134,2,0}});
    v.roll({{207,165,2,0},{216,139,8,16},{218,124,5,22},{208,116,1,0}});
    v.illuminate();
    // Sheared edges of backlit rolls, broken where the wind cuts through.
    path({{324,296},{323,291},{321,287},{318,285},{314,284}},ICE);
    path({{335,295},{334,283},{332,278},{324,272}},ICE);
    path({{341,295},{342,286},{346,280},{345,272},{340,269}},ICE);
    path({{352,295},{350,288},{352,280},{359,273},{360,269}},CYAN);
    path({{330,281},{327,277},{322,275},{312,273}},TEAL);
    path({{338,279},{333,273},{324,268},{315,267}},CYAN);
    path({{335,271},{324,265},{310,262},{302,259},{297,254}},ICE);
    path({{306,263},{292,261},{284,257},{280,251}},TEAL);
    path({{295,256},{292,251},{291,240}},CYAN);
    path({{318,256},{311,253},{308,247},{309,239}},TEAL);
    path({{291,265},{283,266},{274,262},{270,258}},AZURE);
    path({{288,261},{276,257},{269,251},{267,246}},CYAN);
    path({{265,237},{262,227},{255,221},{244,219}},AZURE);
    path({{278,219},{280,211},{277,204},{267,198}},AZURE);
    path({{282,220},{294,216},{299,210},{297,205}},DARK_FOREGROUND);
    path({{302,212},{307,207},{315,203},{320,203}},AZURE);
    path({{327,203},{330,201},{332,196}},TEAL);
    path({{277,186},{291,181},{299,182},{305,186}},DARK_FOREGROUND);
    path({{246,158},{237,155},{230,147}},IRIS);
    path({{219,137},{212,131},{203,130}},IRIS);
    path({{191,152},{184,152},{175,148},{171,143}},PLUM);
    path({{186,146},{181,143},{173,143},{167,146}},ROSE);
    path({{192,172},{183,171},{177,168},{169,164}},IRIS);
    path({{202,150},{193,151},{185,148}},LILAC);
    path({{197,140},{203,141},{212,139}},IRIS);
    path({{163,158},{168,158},{172,160}},ROSE);
}

void fan(int x,int y) {
    // Air handling unit with a five-blade rotor behind the mesh.
    box(x-3,y-2,105,78,black);
    box(x-1,y,100,68,wall);
    box(x+1,y+1,96,65,DENIM);
    box(x+89,y+1,9,65,SELECTION);
    box(x+96,y+1,2,64,wall);
    box(x+7,y+4,59,59,MUTED);
    box(x+7,y+6,59,57,SELECTION);
    box(x+8,y+62,58,1,SLATE);
    box(x+69,y+6,16,56,wall);
    box(x+71,y+7,12,5,MUTED);
    line(x+72,y+8,x+77,y+8,CYAN);
    box(x+71,y+16,12,6,DENIM);
    box(x+78,y+17,3,3,ROSE);
    box(x+72,y+30,11,26,INK);
    for(int j=0;j<6;j++)box(x+72,y+31+4*j,11,2,DENIM);
    int cx=x+36,cy=y+33;
    // Enamel near the cold-store tubes and light gathered by the rim.
    path({{x+6,y+53},{x+6,y+13},{x+22,y+13}},TEAL);
    box(x+2,y+11,3,24,PETROL);
    box(x+2,y+20,2,13,TEAL);
    line(x+1,y+18,x+1,y+27,CYAN);
    line(x+10,y+62,x+24,y+62,ROSE);
    for(int tx:{9,61})for(int ty:{8,57}){
        box(x+tx,y+ty,3,3,charcoal);
        box(x+tx,y+ty,2,1,SLATE);
    }
    oval(cx,cy,27,27,MUTED);
    path({{cx-26,cy-2},{cx-24,cy-9},{cx-20,cy-16},{cx-15,cy-21}},TEAL);
    path({{cx-27,cy-1},{cx-27,cy+4},{cx-25,cy+10}},CYAN);
    path({{cx-12,cy+24},{cx-5,cy+26},{cx+6,cy+26}},PLUM);
    oval(cx,cy,25,25,INK);
    oval(cx,cy,22,22,black);
    for(int i=0;i<5;i++) {
        double a=i*1.2566370614;
        auto turn=[=](int dx,int dy) {
            return Pt{int(std::lround(cx+dx*std::cos(a)-dy*std::sin(a))),
                      int(std::lround(cy+dx*std::sin(a)+dy*std::cos(a)))};
        };
        poly({turn(0,4),turn(-8,10),turn(-11,16),turn(-4,21),turn(5,20),
              turn(6,14),turn(4,7)},wall);
        poly({turn(-8,11),turn(-4,20),turn(5,19),turn(4,16),turn(-2,16)},SELECTION);
        path({turn(-11,16),turn(-4,21),turn(5,20),turn(6,14)},i==1?TEAL:MUTED);
        path({turn(5,14),turn(3,8),turn(1,6)},DENIM);
    }
    for(int u:{0,1}) {
        line(cx-17+u,cy-17,cx+17+u,cy+17,DENIM);
        line(cx+17+u,cy-17,cx-17+u,cy+17,DENIM);
    }
    oval(cx,cy,6,6,SELECTION);
    oval(cx,cy,4,4,MUTED);
    for(int dy=-20;dy<=20;dy+=4){
        int l=std::lround(std::sqrt(25*25-dy*dy));
        line(cx-l,cy+dy,cx+l,cy+dy,DENIM);
        line(cx-l,cy+dy,cx-l+6,cy+dy,dy>8?TEAL:MUTED);
    }
    box(cx-1,cy-1,3,3,SELECTION);
    box(cx-2,cy-3,3,1,SLATE);
    box(x,y,93,1,TEAL);box(x,y,2,66,TEAL);
    box(x+69,y+63,19,1,MUTED);
    box(x+69,y+63,7,1,PLUM);
    box(x+60,y+64,20,1,PLUM);
    line(x,y+7,x,y+42,CYAN);
    for(int i:{5,74}) {
        box(x+i,y+67,8,4,SELECTION);
        line(x+i,y+67,x+i,y+70,TEAL);
    }
    box(x-4,y+71,109,6,charcoal);
    box(x-4,y+71,104,2,DENIM);
    box(x-4,y+71,43,1,CYAN);
}

void kitchen() {
    // A warm, low rectangle. Objects on a shelf partly occlude the light.
    rect(496,176,624,313,black);
    rect(501,181,619,309,PLUM);
    rect(506,186,615,301,WINE);
    rect(507,187,615,276,BROWN);
    rect(507,194,614,261,RUST);
    rect(510,200,609,247,ORANGE);
    // Warm plaster over old square tiles and a veil of ribbed glass.
    for(int p:{510,522,534,546,558,570,582,594}){
        line(p,227,p,242,BRIGHT_YELLOW);
        line(p,232,p+11,232,BRIGHT_YELLOW);
    }
    for(int p:{571,577,589,604}){
        box(p,199,1,23,BRIGHT_YELLOW);
        box(p+1,200,1,14,RUST);
    }
    rect(509,204,542,239,BRIGHT_YELLOW);
    rect(510,205,542,208,YELLOW);
    for(int x=505;x<609;x+=14) {
        box(x,187,14,6,WINE);
        oval(x+7,193,7,5,BROWN);
        oval(x+7,193,5,4,RUST);
        line(x+3,191,x+11,191,RUST);
        line(x+2,195,x+4,195,ORANGE);
    }
    // A tea canister, narrow bottles, stacked bowls and a leafy sprig.
    box(512,233,13,10,WINE);
    box(513,234,3,8,BROWN);
    box(511,231,15,2,PLUM);
    box(514,231,5,1,RUST);
    box(530,235,6,8,PLUM);
    box(531,229,3,6,WINE);
    box(532,237,2,3,RUST);
    box(538,236,9,7,BROWN);
    box(540,232,5,5,BROWN);
    line(541,233,543,233,RUST);
    for(int y:{238,234,230}){
        poly({{558,y},{580,y},{576,y+5},{563,y+5}},WINE);
        line(558,y,580,y,BROWN);
        line(559,y,564,y,RUST);
    }
    poly({{583,232},{595,232},{593,242},{585,242}},PLUM);
    box(582,231,14,3,WINE);
    path({{590,232},{589,223},{583,212},{585,207}},WINE);
    path({{589,221},{593,214},{601,210}},WINE);
    poly({{585,215},{578,215},{574,210},{581,210}},BROWN);
    poly({{584,209},{583,204},{589,200},{587,208}},WINE);
    poly({{588,219},{587,211},{590,208},{592,214}},BROWN);
    poly({{592,215},{596,215},{601,221},{595,219}},WINE);
    poly({{596,212},{601,206},{607,206},{603,211}},BROWN);
    rect(506,243,613,246,PLUM);
    rect(505,250,613,302,PLUM);
    for(int x=510;x<610;x+=21) {
        box(x,249,15,16,WINE);
        box(x+2,249,11,12,BROWN);
        box(x+2,249,3,9,RUST);
    }
    box(506,270,103,20,BACKGROUND);
    box(507,267,102,3,WINE);
    box(516,271,26,3,PLUM);
    box(558,271,21,3,PLUM);
    for(int y:{278,284,290})box(513,y,95,2,wall);
    // Pull cord and a small enamel shade.
    line(534,186,534,210,wall);
    rect(531,207,537,211,PLUM);
    poly({{530,210},{523,216},{546,216},{539,210}},PLUM);
    path({{526,215},{531,211},{537,211},{539,213}},WINE);
    line(528,214,531,212,RUST);
    line(532,208,533,208,ORANGE);
    line(526,215,544,215,RUST);
    oval(534,216,3,3,CREAM);
    rect(523,216,546,216,CREAM);
    for(int x:{549,553,596}) {
        box(x,185,3,115,INK);
        line(x+3,186,x+3,242,RUST);
    }
    rect(504,222,615,227,BACKGROUND);
    rect(505,222,615,222,BROWN);
    rect(505,227,613,227,RUST);
    line(501,186,501,299,ROSE);
    line(505,190,505,255,BRIGHT_YELLOW);
    rect(490,296,625,313,charcoal);
    rect(490,296,621,298,WINE);
    rect(496,296,586,296,ORANGE);
    rect(493,299,610,305,wall);
    box(519,299,41,3,PLUM);
    line(496,297,545,297,RUST);
    line(499,298,518,298,BROWN);
    line(526,298,550,298,BROWN);
    box(527,300,10,2,WINE);
    box(512,299,3,4,PLUM);
    line(505,300,509,300,PLUM);
    line(502,306,509,306,INDIGO);
}

void service() {
    // Farther side of the yard. The neighbours' split balconies and lower
    // floors project in progressively darker, larger steps.
    masonry(416,36,491,359,18,8,wall,SELECTION,SELECTION,DENIM);
    rect(412,36,420,359,PETROL);
    rect(411,36,412,359,TEAL);
    rect(406,31,497,37,INK);
    rect(406,30,497,32,MUTED);
    for(int y:{53,144,235}) {
        rect(427,y,484,y+72,charcoal);
        rect(432,y+4,483,y+64,DENIM);
        rect(436,y+5,481,y+63,INDIGO);
        for(int j=0;j<5;j++){
            int x=433+10*j;
            box(x,y+6,8,43,j>1?MUTED:TEAL);
            box(x,y+34,8,9,DENIM);
            box(x,y+8,5,18,j>1?SLATE:CYAN);
            box(x,y+44,8,14,SELECTION);
        }
        if(y==144){
            for(int k=0;k<4;k++){
                box(433,y+8+5*k,17,2,PETROL);
                box(433,y+8+5*k,7,1,MUTED);
            }
        }else if(y==235){
            poly({{432,y+6},{448,y+6},{438,y+19},{437,y+28},{432,y+28}},DENIM);
            path({{440,y+8},{438,y+16},{435,y+20}},TEAL);
        }
        box(431,y+29,54,3,wall);
        rect(399,y+57,492,y+71,black);
        rect(397,y+56,492,y+58,TEAL);
        rect(399,y+59,492,y+63,SELECTION);
        for(int x=403;x<488;x+=9) {
            box(x,y+30,3,26,INK);
            box(x,y+30,1,23,x<413?CYAN:PETROL);
        }
        rect(400,y+28,486,y+31,charcoal);
        rect(400,y+27,487,y+27,CYAN);
        poly({{401,y+72},{406,y+72},{422,y+87},{422,y+94}},INK);
    }
    // Broken shafts of blue cast through the rungs.
    for(int y:{155,185,219,248}){
        box(413,y,6,6,TEAL);
        box(413,y,2,2,CYAN);
        line(419,y+5,427,y+2,PETROL);
    }
    box(401,200,16,1,CYAN);
    box(400,173,19,1,BRIGHT_CYAN);
    box(419,173,6,1,TEAL);
    // Neon tubes on the side of a cold store project into the yard.
    for(int y:{135,228}) {
        box(369,y,45,4,charcoal);
        box(370,y,43,1,TEAL);
        line(395,y+13,406,y+1,black);
    }
    box(364,121,32,126,INK);
    box(365,122,30,122,PETROL);
    box(367,124,24,117,TEAL);
    box(369,126,21,114,PETROL);
    box(370,127,16,112,TEAL);
    box(372,128,12,109,PETROL);
    for(int y:{127,167,207}) {
        for(int p=0;p<3;p++){
            int ay=y+5*p;
            box(369,ay,1,17,CYAN);
            for(int k=0;k<3;k++)line(371+k,ay+10,382+k,ay+1,k==1?BRIGHT_CYAN:CYAN);
        }
        box(367,y,1,22,BRIGHT_CYAN);
        box(387,y,1,20,CYAN);
    }
    line(367,149,367,154,CYAN);
    for(int y:{155,195}){
        box(366,y,28,6,PETROL);
        line(368,y+1,389,y+1,TEAL);
        line(376,y+2,381,y+2,CYAN);
    }
    wire(375,244,425,219,24,INK);
    wire(379,244,426,217,28,INK);
    rect(461,-1,639,359,black);
    masonry(465,0,639,359,26,11,INK,BACKGROUND,BACKGROUND,wall);
    drain(463,-7,372,CYAN,TEAL,PETROL);
    drain(487,-20,265,SLATE,MUTED,SELECTION);
    rect(479,0,484,264,black);
    line(479,7,479,263,MUTED);
    rect(502,14,587,38,charcoal);
    rect(507,17,581,34,INK);
    for(int y=18;y<36;y+=4) box(508,y,72,1,DENIM);
    for(int x=520;x<565;x+=9)box(x,17,2,19,wall);
    for(int y:{38,151}){
        box(458,y+4,169,11,black);
        box(455,y+3,169,8,SELECTION);
        box(455,y+2,163,2,MUTED);
        box(455,y+2,48,1,TEAL);
        box(469,y+3,21,8,DENIM);
    }
    wire(489,48,612,77,78,black);
    wire(493,48,612,77,105,black);
    fan(502,61);
    kitchen();
    // Exterior conduit bundle and junction box.
    for(int i=0;i<3;i++){
        int x=598-5*i;
        rect(x,20-5*i,x+5,250,black);
        line(x,21-5*i,x,237,DENIM);
        line(x,186,x,227,WINE);
        box(x-10,58-i*4,12,5,charcoal);
        box(x-11,58-i*4,11,1,MUTED);
        wire(x,204,556+i*5,278,48,charcoal);
    }
    for(int y:{22,73,106,167,218}) {
        box(585,y,21,7,black);
        box(586,y,21,3,wall);
        box(588,y,3,3,DENIM);
    }
    drain(612,-14,377,MUTED,wall,INK);
    box(628,0,13,360,black);
    // The warm pane colours the inside edge of the pipe joints.
    box(609,178,3,110,WINE);
    line(609,194,609,245,ROSE);
    line(606,225,622,225,BROWN);
    line(606,227,618,227,PLUM);
    box(472,183,3,61,PLUM);
    box(479,194,2,32,WINE);
    box(482,196,1,15,ROSE);
    box(549,255,68,88,black);
    box(552,257,60,81,wall);
    box(552,257,4,81,PLUM);
    box(554,258,2,69,WINE);
    box(552,257,54,1,ROSE);
    box(566,262,42,72,charcoal);
    box(567,263,40,69,BACKGROUND);
    box(571,267,32,18,SELECTION);
    box(573,270,27,8,black);
    box(575,273,6,2,TEAL);
    box(583,273,3,2,BRIGHT_CYAN);
    for(int y=301;y<326;y+=5){
        box(575,y,24,3,charcoal);
        box(576,y,21,1,DENIM);
    }
    for(int x=556;x<607;x+=8){
        box(x,341,5,19,charcoal);
        box(x,344,1,16,SELECTION);
        box(x-1,345,6,2,wall);
    }
    box(552,257,15,2,RUST);
    box(563,258,27,1,PLUM);
    line(558,261,560,281,PLUM);
    line(562,262,562,294,PLUM);
    box(558,313,5,15,SELECTION);
    box(559,315,2,7,INK);
    box(568,287,35,10,INK);
    box(570,287,11,2,PLUM);
    box(572,289,5,1,WINE);
    box(572,321,4,2,PLUM);
    for(int x:{569,601})for(int y:{266,326}){
        box(x,y,3,2,charcoal);
        box(x,y,2,1,y<310?PLUM:SELECTION);
    }
    // Reflections down the riser, gradually fading below the windows.
    line(470,188,470,245,WINE);
    line(471,191,471,224,ROSE);
    line(472,204,472,211,RUST);
    line(471,230,471,238,ROSE);
    line(473,247,473,274,PLUM);
    line(464,155,464,173,BRIGHT_CYAN);
    line(464,188,464,215,BRIGHT_CYAN);
    line(465,192,465,197,ICE);
    line(462,238,462,254,TEAL);
    line(615,252,615,283,PLUM);
    line(618,180,618,221,PLUM);
    line(617,186,617,211,WINE);
    line(619,230,619,247,WINE);
}

void vents() {
    rect(276,324,596,359,black);
    rect(277,324,509,328,SELECTION);
    rect(278,324,463,325,TEAL);
    rect(287,330,501,359,BACKGROUND);
    rect(292,334,498,359,INK);
    for(int x=298;x<492;x+=9)box(x,338,4,22,SELECTION);
    box(301,306,84,18,charcoal);
    box(309,300,65,24,DENIM);
    for(int x=310;x<374;x+=6)box(x,300,4,24,wall);
    rect(304,298,378,302,INK);
    rect(303,297,377,298,CYAN);
    rect(310,296,349,297,ICE);
    rect(312,300,352,300,TEAL);
    box(301,319,78,5,charcoal);
    box(301,319,72,1,MUTED);
    // Condensation caught along the lip of the exhaust collar.
    box(314,296,46,1,CYAN);
    box(318,296,6,1,ICE);box(330,296,13,1,ICE);box(350,296,3,1,ICE);
    // Peeling paint, labels and a narrow rim of reflected light.
    box(281,329,4,31,TEAL);
    box(285,337,3,12,MUTED);
    box(294,329,36,2,PETROL);
    box(359,309,12,6,SELECTION);
    box(361,310,6,1,SLATE);
    box(361,312,3,1,SLATE);
    box(399,315,108,45,black);
    box(401,317,104,43,wall);
    box(402,317,2,43,PETROL);
    rect(400,315,506,317,DENIM);
    rect(417,332,498,359,INK);
    for(int y=333;y<359;y+=6)box(419,y,79,2,DENIM);
    // Smaller cowl.
    box(414,290,42,25,charcoal);
    box(415,290,35,25,wall);
    box(416,290,6,25,MUTED);
    for(int y=290;y<307;y+=5)box(409,y,51,3,black);
    poly({{405,289},{416,281},{453,281},{464,289}},SELECTION);
    line(405,289,464,289,charcoal);
    line(405,288,416,281,TEAL);
    line(416,281,454,281,MUTED);
    box(411,289,5,17,PETROL);
    box(412,289,2,10,TEAL);
    box(417,309,5,6,TEAL);
    box(422,308,11,2,DENIM);
    for(int j=0;j<4;j++){
        int y=331+j*6;
        wire(451,y-38,575,y-78,30+j*5,black);
        wire(451,y-39,575,y-79,30+j*5,j==0?PLUM:wall);
    }
}

void power() {
    // Insulators and irregular groups of sagging power and telephone lines.
    wire(103,37,473,14,47,INK);
    wire(103,39,473,11,48,black);
    wire(103,45,473,21,61,wall);
    wire(169,-3,459,42,56,black);
    wire(169,-2,459,44,56,black);
    wire(170,4,459,52,55,charcoal);
    wire(150,71,464,9,60,wall);
    wire(147,136,411,49,22,INK);
    wire(147,137,411,50,25,charcoal);
    wire(151,75,462,12,60,INK);
    wire(181,4,460,94,42,INK);
    wire(183,9,466,86,57,charcoal);
    for(int x:{221,244,290,347,367,386}) {
        double t=(x-169)/290.;
        int y=std::lround(-3+45*t+224*t*(1-t));
        box(x-1,y-2,4,12,black);
        box(x,y,1,4,MUTED);
    }
    rect(443,8,475,103,black);
    rect(446,14,472,100,wall);
    for(int y:{17,34,51,68,85}){
        box(437,y,37,9,charcoal);
        box(435,y+1,32,5,DENIM);
        for(int x=436;x<459;x+=6)box(x,y-1,3,9,INK);
        box(436,y,2,5,TEAL);
    }
    wire(440,86,561,-2,52,black);
    wire(440,87,562,-2,58,black);
    wire(441,85,565,-2,55,INK);
    wire(459,101,548,3,29,charcoal);
    wire(442,69,563,0,18,INK);
    // Small crossbar at the service drop.
    box(454,165,28,10,INK);
    box(455,166,25,2,MUTED);
    for(int i:{456,463,470}){
        box(i,167,5,9,wall);
        box(i+1,165,2,5,SLATE);
    }
    // A low arc occupied by a junction on the opposite side.
    wire(308,339,476,167,34,charcoal);
    wire(307,339,477,167,37,black);
    wire(268,360,476,170,42,INK);
}

} // namespace alleyway

void alley(){
    using namespace alleyway;
    seed(8907);
    sky(275,2,67);
    // The lower clouds behind the roofline catch mixed light. Break
    // the turquoise horizon into short drifts below the cat's shoulders.
    for(int x=104;x<463;x++) {
        double p=x-169.;
        int floor=201+int(11*std::sin(p*.05)-10*std::cos(p*.027));
        for(int y=109;y<=238;y++){
            int b=get(x,y);
            if(b==TEAL || b==CYAN || b==ICE)dot(x,y,COBALT);
            int edge=floor-y+(x+y)%2*5;
            if(edge<12)dot(x,y,SLATE);
            if(edge<0)dot(x,y,TEAL);
        }
    }
    skyline(359,298,2,243);
    steam();
    service();
    power();
    vents();
    canopy();
    market();
    rect(0,0,103,22,black);
    rect(0,18,103,19,SELECTION);
    for(int x=9;x<104;x+=13) box(x,8,7,5,INK);
    wire(-1,18,67,37,45,black);
    wire(-1,19,67,37,47,black);
    ladder();
    vine();
    watcher();
    moth(263,137);
}
