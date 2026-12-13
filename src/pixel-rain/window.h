// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace lamplight {
constexpr int K=DARKER_BACKGROUND, D=DARK_BACKGROUND, S=BACKGROUND,
              G=SELECTION, V=MUTED, M=DARK_FOREGROUND;

// A crown of light, reflecting from the edges of the main window.
void hotel() {
    rect(375,99,425,238,PETROL);
    rect(375,99,392,238,COBALT);
    rect(377,101,390,230,G);
    rect(394,100,422,227,S);
    rect(381,86,418,99,G);
    rect(381,87,389,98,COBALT);
    rect(391,87,418,97,S);
    rect(383,88,415,88,CYAN);
    for(int x:{385,389,393,397,401,405,409,413})
        rect(x,92,x+1,96,x<392?TEAL:PETROL);
    rect(387,81,412,85,G);
    rect(387,81,412,81,TEAL);
    rect(393,79,405,81,PETROL);
    rect(395,72,401,78,PETROL);
    rect(396,61,399,72,COBALT);
    rect(397,50,398,65,G);
    box(397,49,2,2,RED);
    box(397,60,2,3,RED);
    box(396,71,4,2,ROSE);
    box(376,100,48,2,BRIGHT_CYAN);
    box(376,104,48,1,CYAN);
    box(376,107,48,1,TEAL);
    for (int x=378;x<=420;x+=5) {
        for(int y=111;y<232;y+=5) {
            int c=x<390?TEAL:G;
            if (chance(41)) c=pick({TEAL,CYAN,M,AZURE,SLATE});
            if (chance(9)) c=pick({ICE,ORANGE,BLUE,YELLOW});
            if (y%35<5) c=PETROL;
            box(x,y,3,2,c);
        }
    }
    box(391,99,1,132,TEAL); box(424,103,1,117,TEAL);
    box(378,111,1,8,BRIGHT_CYAN);
    box(383,111,1,18,BRIGHT_CYAN);
    box(388,111,1,11,BRIGHT_CYAN);
    box(417,110,2,60,PETROL);
}

// Glass returns a weaker, smaller image of the lamp, a little farther in
// towards the centre of the pane. The city is still visible through it.
void reflection() {
    for(int y=84;y<231;y++) for(int x=187;x<=349;x++) {
        int c=get(x,y);
        double u=(x-267)*.77-(y-151)*.64;
        double v=(x-267)*.64+(y-151)*.77;
        double ellipse=std::hypot(u/32,v/8.4);
        int intensity=0;
        bool check=((x+y)&1)==0;
        bool shell=v<0&&v>-32&&std::abs(u)<32+v*.5;
        if(shell) intensity=1;
        if(shell&&u>21&&v<-5) intensity=2;
        if(v>=0&&std::abs(u)<32+v*.12&&v<20&&check) intensity=1;
        if(ellipse<1.2&&check) intensity=2;
        if(ellipse<1.03) intensity=ellipse<.87?3:4;
        if(u*u+v*v<8*8) intensity=4;
        if (intensity==0) continue;
        bool light=c==ICE||c==BRIGHT_CYAN||c==CYAN||c==BLUE||c==YELLOW||c==ORANGE;
        bool medium=c==TEAL||c==AZURE||c==SLATE||c==M||c==V;
        if(intensity==1) {
            if(c==G||c==PETROL||c==S||c==LIGHTER_BACKGROUND||c==DENIM) dot(x,y,INDIGO);
            if(c==COBALT) dot(x,y,V);
            if(c==TEAL&&check&&shell) dot(x,y,SLATE);
        } else if(intensity==2) {
            if(!light&&!medium) dot(x,y,c==S||c==K||c==D?INDIGO:PLUM);
            if(c==TEAL&&check) dot(x,y,M);
        } else if(intensity==3) {
            if(!light) dot(x,y,medium?IRIS:PLUM);
            if(c==CYAN) dot(x,y,AZURE);
        } else {
            if(!light) dot(x,y,medium?ROSE:WINE);
            if(light&&check) dot(x,y,c==ORANGE?CREAM:IRIS);
        }
    }
    path({{260,166},{267,163},{276,156},{287,145},{292,137}},WINE);
    path({{278,154},{284,149},{288,143}},BROWN);
    path({{292,134},{292,130},{289,129},{284,129}},IRIS);
    line(272,155,274,152,ROSE);
    line(275,153,278,149,BROWN);
    path({{260,155},{259,150},{260,147},{266,144}},BROWN);
    line(264,145,267,144,RUST);
}

// Water beads on the glass have a dim inverted skyline, a dark lip and one
// highlight at the base. Only the larger beads have a track.
void rain() {
    seed(81593);
    for (int n=0;n<501;++n) {
        int x=rnd(49,597),y=rnd(30,233);
        if(x>374&&x<427&&chance(68)) continue;
        int c=get(x,y);
        bool glowing=c==CYAN||c==ICE||c==AZURE||c==BLUE||c==BRIGHT_CYAN;
        int rim=glowing?ICE:chance(12)?AZURE:chance(50)?TEAL:M;
        int edge=glowing?TEAL:PETROL;
        int dx=x-252,dy=y-158;
        if(dx*dx+dy*dy<86*86&&y>108&&n%3) {
            bool close=dx*dx+dy*dy<61*61;
            rim=close?(n%4?RUST:ORANGE):(n%9?IRIS:ROSE);
            edge=close?WINE:PLUM;
        }
        if (n<291) {
            box(x,y,1,rnd(2,4),edge); box(x,y+1,1,2,rim);
        } else if(n<436) {
            int l=rnd(3,7);
            line(x+1,y-l,x,y,edge);
            box(x-1,y-2,2,3,edge); box(x,y-1,1,2,rim);
        } else {
            int length=rnd(7,50),dx=0;
            for(int t=1;t<length;t++) {
                if (chance(10)) dx+=pick({-1,1});
                dx=std::clamp(dx,-2,3);
                if (t<length-5||chance(45))
                    dot(x+dx,y-t,edge);
                if (t<length/2 || (t>2*length/3&&t<3*length/4))
                    dot(x+dx+1,y-t,rim);
            }
            oval(x,y,1,2,edge);
            rect(x,y+1,x+1,y+2,rim);
            box(x-1,y-2,1,2,V);
        }
    }
    // Individual beads nearest the shade cast tiny upside-down glints.
    auto glint=[](int x,int y,int h,int a,int b,int c) {
        path({{x+1,y-h},{x+1,y-9},{x-1,y-4},{x-1,y}},a);
        line(x+2,y-h+2,x+2,y-10,b);
        box(x-2,y-2,4,4,a); box(x-1,y+1,2,2,b);
        box(x,y+1,2,1,c); box(x-1,y-3,1,2,b);
        line(x+1,y-6,x,y-5,b);
    };
    glint(286,150,22,PLUM,ORANGE,CREAM);
    glint(269,178,16,BROWN,ROSE,CREAM);
    glint(307,163,35,PLUM,RUST,ORANGE);
    glint(219,210,18,INDIGO,WINE,ORANGE);
    glint(344,129,32,PETROL,TEAL,ICE);
    glint(288,81,29,PETROL,M,AZURE);
    glint(438,112,27,PETROL,TEAL,ICE);
    glint(157,95,18,PETROL,M,AZURE);
    glint(452,180,24,PETROL,TEAL,ICE);
}

// Joinery, blind, cord and curtain
void frame() {
    rect(0,0,639,20,K);
    rect(0,0,47,271,K); rect(590,0,639,271,K);
    rect(0,237,639,280,K);
    rect(44,21,54,246,S); rect(585,21,594,247,S);
    for (int x:{54,185,457,583}) {
        rect(x,22,x+11,248,K);
        rect(x+1,22,x+3,242,D);
        line(x,22,x,243,PETROL);
        line(x+11,22,x+11,241,S);
        box(x+10,207,1,29,G);
        box(x+12,23,2,215,PETROL);
    }
    rect(49,238,590,239,COBALT);
    rect(49,240,590,244,D);
    rect(49,245,590,246,PETROL);
    rect(49,248,590,250,S);
    rect(43,255,596,256,S);
    rect(35,258,604,261,D);
    rect(42,263,598,265,S);
    rect(42,266,598,274,D);
    // Warm reflection on the inside lip
    rect(156,244,311,245,PLUM);
    rect(191,245,281,245,WINE);
    rect(219,244,256,244,BROWN);
    rect(118,258,302,260,PLUM);
    rect(151,258,264,258,BROWN);
    rect(223,263,293,264,WINE);
    rect(167,268,314,273,INK);
    line(184,176,184,236,PLUM); line(185,178,185,204,BROWN);
    line(196,171,196,227,WINE); line(196,177,196,203,RUST);
    rect(224,255,309,255,PLUM);
    rect(263,259,285,259,WINE);
    rect(155,275,290,275,PLUM);
    for(int x:{91,324,447}) {
        box(x,240,16,6,K); box(x+2,240,12,2,G);
        box(x+5,238,6,4,D); box(x+5,238,5,1,V);
        box(x+4,244,8,1,PETROL); box(x+1,246,15,1,S);
    }
    poly({{198,240},{290,240},{324,244},{222,244}},S);
    line(203,240,285,240,PLUM); line(217,241,264,241,BROWN);
    rect(216,246,267,246,WINE);
    rect(226,247,246,247,RUST);
    poly({{136,248},{276,248},{318,251},{296,252},{139,252}},INDIGO);
    rect(171,250,225,250,PLUM); rect(213,251,266,251,WINE);
    line(249,250,287,250,PLUM);
    rect(188,252,224,252,WINE); rect(201,252,217,252,BROWN);
    rect(276,255,309,255,WINE);
    rect(174,260,231,260,WINE);
    rect(182,260,208,260,BROWN);
    rect(137,267,257,267,S);
    rect(153,268,199,268,PLUM);
    rect(395,244,425,244,PETROL);
    rect(380,251,430,251,PETROL); rect(393,252,415,252,G);
    rect(401,255,411,255,COBALT);
    rect(431,255,443,255,PETROL);
    path({{189,197},{189,220},{191,223},{191,235}},S);
    box(184,205,4,15,D); box(184,205,1,13,WINE);
    box(184,207,3,1,BROWN);
    line(193,184,193,213,PLUM);
    line(192,212,192,232,G);
    for(int i=0;i<4;i++) {
        int y=7+i*7;
        rect(48,y,590,y+4,K);
        rect(48,y+5,590,y+5,D);
        if (i>0) {
            int l=158-i*17;
            line(l,y+5,l+101,y+5,INK);
            line(206,y+4,280,y+4,INK);
            line(320-i*15,y+5,425,y+5,S);
            line(382,y+5,420,y+5,PETROL);
            line(498,y+4,570,y+4,INK);
        }
        if(i==3) rect(48,y+6,590,y+6,G);
    }
    for (int x:{86,216,412,550}) box(x,7,2,28,D);
    // Pull chain
    line(548,18,548,117,D); line(553,24,553,130,D);
    for(int i=0;i<22;i++) {
        box(547,32+4*i,2,2,K);
        box(552,34+4*i,2,2,K);
    }
    oval(548,118,2,4,K); oval(553,131,2,3,K);
    line(547,117,547,119,G);
    // The dark side drape is drawn back
    poly({{0,2},{77,3},{74,81},{60,135},{48,166},{54,211},{67,295},{0,300}},D);
    poly({{14,5},{26,5},{32,134},{38,170},{28,281},{0,285},{20,176}},K);
    poly({{60,3},{69,2},{63,82},{46,163},{54,238},{61,286},{38,283},{44,188},{44,147}},S);
    path({{75,14},{72,69},{65,109},{55,147},{48,166},{55,214},{64,275}},G);
    poly({{0,163},{50,157},{51,172},{0,179}},K);
    line(0,166,50,160,G); line(0,175,48,169,S);
    poly({{589,13},{639,9},{639,278},{567,278},{579,132}},K);
    poly({{596,13},{616,9},{595,278},{573,278}},D);
    line(589,31,579,151,G);
    // Punched folds and seamed edges in heavy velvet
    poly({{8,6},{12,25},{13,93},{18,132},{16,151},{10,111}},INK);
    poly({{35,9},{39,17},{46,58},{44,106},{37,142},{40,99}},INK);
    poly({{56,9},{59,62},{56,103},{43,151},{49,107}},S);
    line(63,18,64,57,INK); line(57,92,47,132,G);
    path({{71,45},{66,82},{62,97},{61,112},{56,131}},G);
    path({{69,61},{65,86},{61,102}},PETROL);
    line(53,147,50,158,PLUM);
    line(0,164,49,158,INK);
    path({{11,163},{15,167},{19,162},{24,166},{28,161},{32,165},{37,160},{41,164}},S);
    path({{42,160},{47,162},{50,161},{50,167},{45,169},{43,166}},PLUM);
    box(46,161,4,2,BROWN);
    line(40,165,41,169,WINE);
    path({{44,172},{46,196},{51,219},{51,236},{55,259}},PLUM);
    poly({{40,185},{38,201},{39,236},{35,265},{31,274},{33,225}},INK);
    line(48,173,51,197,WINE);
    line(52,200,55,215,BROWN);
    poly({{44,217},{50,243},{56,273},{48,274},{46,245}},G);
    line(52,245,57,271,PLUM);
    poly({{15,176},{17,206},{11,232},{0,247},{6,224}},INK);
    poly({{611,12},{622,18},{617,73},{610,96},{608,126},{604,116}},D);
    poly({{594,36},{600,27},{591,112},{587,109}},S);
    path({{598,45},{594,83},{588,126}},G);
    line(609,84,599,185,INK);
    line(621,73,618,139,D);
    poly({{629,99},{637,131},{633,197},{628,243},{626,232}},D);
    poly({{612,146},{616,205},{610,254},{604,277},{604,189}},INK);
    line(592,216,584,272,S);
}

// The tabletop is burnished across the grain directly below the shade.
void table() {
    rect(0,275,639,359,K);
    rect(22,276,608,276,G);
    rect(62,277,589,347,D);
    poly({{139,276},{364,276},{534,349},{50,349}},S);
    poly({{163,276},{341,276},{455,328},{440,345},{395,348},{118,348},{90,338}},PLUM);
    poly({{183,276},{317,276},{400,313},{407,337},{342,348},{149,348},{130,335}},WINE);
    poly({{196,277},{300,277},{385,325},{347,347},{165,347},{161,310}},BROWN);
    poly({{218,280},{271,280},{301,313},{206,313}},RUST);
    rect(0,349,639,349,S);
    rect(71,350,448,350,PLUM); rect(159,350,366,350,WINE);
    rect(171,350,297,350,RUST);
    rect(0,352,639,354,INK);
    rect(0,357,639,359,D);
    line(85,302,441,302,PLUM); line(190,302,320,302,BROWN);
    line(85,332,441,332,PLUM); line(176,332,386,332,BROWN);
    for(int j=0;j<104;j++) {
        int x=rnd(82,486),y=rnd(279,348),w=rnd(4,44);
        int c=get(x,y);
        c=c==D?S:c==S?D:c==PLUM?WINE:c==WINE?BROWN:c==BROWN?RUST:ORANGE;
        box(x,y,w,1,c);
    }
    // Let the lit wood grain fade into the polished ends instead of cutting
    // straight to flat black on either side of the desk.
    for(int y=277;y<349;y++) {
        int a=157-(y-277)*2/3,b=328+(y-277)*5/3;
        int wobble=int(7*std::sin(y*.27)+3*std::sin(y*.51));
        for(int x=0;x<640;x++) {
            bool alt=(x+y)%2==0;
            if(x<a&&x>65&&get(x,y)==D&&alt&&x>a-21+wobble) dot(x,y,S);
            if(x<a&&x>63&&get(x,y)==S&&alt&&x>a-7+wobble) dot(x,y,PLUM);
            if(x<61&&x>19+wobble) dot(x,y,D);
            if(x<90&&x>51+wobble&&get(x,y)==D) dot(x,y,INK);
            if(x>b&&x<b+28+wobble&&alt&&get(x,y)==S) dot(x,y,PLUM);
            if(x>586&&x<616+wobble) dot(x,y,INK);
        }
    }
    for(int i=0;i<120;i++) {
        int x=i%2?rnd(8,148):rnd(404,613), y=rnd(279,347);
        int c=get(x,y),w=rnd(6,33);
        line(x,y,x+w,y,c==K?D:c==D?INK:c==INK?S:c==S?G:c==PLUM?WINE:S);
    }
    path({{12,327},{53,327},{61,325},{81,325},{90,328},{102,328}},S);
    path({{49,330},{56,329},{78,329},{109,332},{146,332}},G);
    line(95,328,119,328,PLUM);
    line(112,334,142,334,WINE);
    line(475,294,498,294,PLUM);
    line(213,279,268,279,ORANGE);
    line(149,341,174,341,RUST);
    line(158,337,162,337,YELLOW);
    line(161,321,175,321,RUST);
    line(265,345,309,345,WINE);
    line(558,308,612,308,INK);
    line(560,310,595,310,S);
    line(581,337,613,337,S);
    line(438,349,480,349,G);
    line(108,353,413,353,D);
    line(145,353,331,353,S);
    line(194,354,294,354,PLUM);
    line(113,357,268,357,INK); line(240,357,313,357,S);
    line(364,355,489,355,INK);
    line(424,357,575,357,S);
    line(35,351,119,351,S);
    line(168,349,199,349,ORANGE);
    line(290,350,326,350,BROWN);
    line(316,348,344,348,WINE);
}

void lamp() {
    // Coiled cord and weighted base
    wire(42,305,113,300,9,K);
    wire(-10,300,42,305,-7,K);
    oval(113,301,46,11,K);
    rect(70,296,156,301,D); oval(113,296,43,11,S);
    oval(116,294,36,9,PLUM);
    oval(111,294,32,9,S);
    oval(133,294,15,5,WINE);
    oval(141,294,8,3,BROWN);
    line(123,305,143,302,BROWN);
    line(143,302,152,299,RUST);
    rect(132,291,141,295,D);
    rect(133,290,141,291,ORANGE); rect(139,292,141,294,BROWN);
    path({{72,295},{77,291},{90,288},{106,287}},V);
    path({{75,295},{82,292},{87,292}},DENIM);
    path({{78,298},{95,302},{120,303},{131,302}},G);
    path({{128,300},{140,299},{149,296}},RUST);
    line(144,295,148,294,ORANGE);
    rect(116,297,126,297,PLUM); rect(121,298,133,298,WINE);
    box(133,292,5,2,PLUM); box(134,290,3,2,CREAM);
    box(88,295,4,1,V); box(89,296,3,1,K);
    line(90,307,108,308,G);
    line(112,306,132,304,PLUM);
    box(101,270,17,25,K); box(103,271,13,22,S); box(116,273,2,20,BROWN);
    box(99,285,21,4,K); box(100,285,19,1,PLUM);
    // Twin arms, pivots and tension spring
    auto strut=[](int x,int y,int a,int b,int c) {
        for(int i=-3;i<=3;i++) line(x+i,y,a+i,b,i<-1?K:i<2?S:c);
        line(x+3,y,a+3,b,PLUM);
    };
    strut(103,274,76,182,V);
    strut(118,272,90,180,RUST);
    for(int i=0;i<15;i++) {
        int y=226+i*3,x=99+i/2;
        line(x-5,y,x+5,y-1,K);
        line(x+1,y,x+5,y-1,PLUM);
    }
    poly({{71,181},{166,99},{173,105},{78,187}},K);
    poly({{83,188},{177,106},{183,112},{90,194}},K);
    line(73,181,169,99,S); line(74,181,169,100,G);
    line(77,184,172,102,V);
    line(88,189,180,108,PLUM); line(89,190,181,109,WINE);
    line(90,193,183,111,RUST);
    wire(79,182,168,101,13,D);
    wire(76,182,103,271,6,K);
    auto pin=[](int x,int y) {
        oval(x,y,10,10,K);
        oval(x+1,y-1,8,8,PLUM);
        oval(x,y,7,7,S);
        oval(x,y,4,4,K);
        box(x-1,y-2,4,4,V);
        line(x-1,y+1,x+2,y-2,S);
        box(x+7,y+1,2,3,RUST);
    };
    pin(110,273); pin(82,184); pin(174,106);
    path({{83,176},{87,178},{90,182}},BROWN);
    path({{111,265},{116,267},{118,271}},RUST);
    line(116,275,117,273,ORANGE);
    line(108,273,109,272,M);
    line(94,196,111,249,BROWN);
    line(98,208,102,219,ORANGE);
    line(110,174,141,146,ORANGE);
    line(138,130,155,115,SLATE);
    line(94,166,108,154,M);
    // Lacquered shade, tilted towards the book
    poly({{160,99},{172,87},{183,87},{201,106},{174,130},{157,111}},K);
    poly({{162,99},{175,89},{182,90},{198,107},{176,125},{160,108}},WINE);
    poly({{161,102},{170,100},{186,116},{174,125},{160,108}},PLUM);
    line(169,94,180,90,RUST);
    for(int k=0;k<3;k++) line(164+3*k,108+3*k,173+3*k,99+3*k,S);
    poly({{173,120},{190,104},{207,99},{221,99},{259,114},{190,176},{171,140}},K);
    poly({{175,121},{190,106},{207,101},{220,101},{257,115},{190,172},{173,140}},WINE);
    poly({{174,126},{190,108},{210,104},{186,125},{180,138},{189,169},{174,140}},PLUM);
    poly({{199,106},{210,101},{219,102},{246,112},{235,117},{223,111}},BROWN);
    path({{219,103},{240,109},{251,114}},RUST);
    path({{185,155},{201,129},{213,118}},ROSE);
    // Glints on the curved lacquer. Narrow strips echo the window's beams
    // and only the rolled lip has an uninterrupted highlight.
    poly({{176,124},{189,109},{203,104},{192,114},{184,118}},INDIGO);
    path({{178,121},{189,109},{194,107}},M);
    path({{183,116},{188,111},{190,111}},IRIS);
    line(172,103,183,94,BROWN);
    line(177,104,184,97,RUST);
    line(167,113,171,117,INDIGO);
    line(182,93,189,99,BROWN);
    poly({{185,136},{196,119},{205,113},{211,112},{201,119},{192,129}},BROWN);
    path({{197,119},{201,115},{212,109},{217,109}},RUST);
    line(216,104,225,106,RUST); line(225,106,231,109,ORANGE);
    line(207,113,213,111,ROSE);
    line(181,143,183,151,BROWN);
    path({{178,133},{178,138},{182,145}},INDIGO);
    path({{185,152},{189,142},{199,129}},RUST);
    path({{184,158},{187,148},{192,139}},BROWN);
    path({{173,126},{172,136},{176,146}},G);
    // Elliptical mouth in local coordinates, light reflected along the rim
    for (int y=112;y<=185;y++) for(int x=179;x<=270;x++) {
        double u=((x-224)*.76-(y-146)*.65)/47.;
        double v=((x-224)*.65+(y-146)*.76)/14.;
        double f=u*u+v*v;
        if(f<=1.1) {
            int c=f>1?K:f>.87?RUST:f>.67?BRIGHT_YELLOW:f>.42?ORANGE:YELLOW;
            if(f>.91&&f<1.07&&v<0) c=u<0?RED:ROSE;
            if(f>.94&&f<1.04&&v>0&&std::abs(u)<.86) c=ORANGE;
            if(f>.58&&f<.67&&u<.82&&v<0) c=RUST;
            if(f>.58&&f<.82&&u<0&&u>-.86&&v>0) c=CREAM;
            if(f<.44&&v<-.24) c=BRIGHT_YELLOW;
            if(f<.41&&v>.10) c=CREAM;
            dot(x,y,c);
        }
    }
    oval(226,148,12,12,ORANGE);
    oval(227,149,11,11,CREAM);
    oval(231,152,6,6,BRIGHT_FOREGROUND);
    oval(232,150,5,5,BRIGHT_FOREGROUND);
    line(193,175,205,171,ORANGE);
    line(251,133,259,123,CREAM);
    line(192,174,199,172,CREAM);
    line(201,174,208,170,BRIGHT_YELLOW);
    path({{227,160},{232,160},{237,157},{239,154}},YELLOW);
    line(222,155,224,157,BRIGHT_FOREGROUND);
}

// A ceramic pot of rubber plant. Sketch each blade in its own local axis,
// choosing the curl of the tip separately from the width of the leaf.
void leaf(int x,int y,int X,int Y,int width,int bend,int back,int face,int edge) {
    double len=std::hypot(X-x,Y-y),u=(x-X)/len,v=(Y-y)/len;
    auto point=[=](double t,double a) {
        double h=std::sin(t*3.14159265)*bend+a;
        return Pt{int(std::round(x+(X-x)*t+v*h)),int(std::round(y+(Y-y)*t+u*h))};
    };
    auto blade=[&](double t,double fraction) {
        return point(t,fraction*width*std::sin(3.14159265*std::pow(t,.83)));
    };
    bool amber=(X<150&&Y>71)||(X<495&&X>390&&Y>111);
    bool cool=(Y<135||X>550)&&width>7;
    int tint=cool?PETROL:amber?PLUM:G;
    Pt last={x,y},a=last,b=last;
    for(int i=1;i<=16;i++) {
        const double t=i/16.;
        double w=std::sin(3.14159265*std::pow(t,.83))*width;
        Pt p=point(t,-w),q=point(t,w*.8);
        Pt m=point(t,0);
        poly({last,a,p,m},back); poly({last,b,q,m},face);
        if (i>3&&i<15&&amber) {
            Pt h=p.x<q.x?p:q,prev=p.x<q.x?a:b;
            line(prev.x,prev.y,h.x,h.y,i>9&&i<13?RUST:i>6?BROWN:WINE);
        }
        a=p; b=q;
        last=m;
    }
    // A bent plane either faces the cold window or catches amber on its edge.
    if(width>7) {
        double side=Y<y?1:-1;
        if(X>560) side=-side;
        auto facet=[&](double start,double end,double fraction,int c) {
            Pt a=blade(start,.11*side),b=a;
            for(int i=1;i<=8;i++) {
                double z=i/8.,t=start+z*(end-start);
                Pt p=blade(t,(.11+std::sin(z*3.14159265)*fraction)*side),q=blade(t,.11*side);
                poly({a,b,p,q},c);
                b=p; a=q;
            }
        };
        double shine=.49+std::clamp(.009*bend,-.14,.14);
        double end=std::min(.95,shine+.33);
        double strength=std::abs(bend)<11?.91:.72;
        facet(std::max(.08,shine-.30),end,.62*strength,tint);
        facet(shine-.19,shine+.17,.44*strength,amber?WINE:cool?TEAL:DENIM);
        if (cool&&X<560) facet(shine-.09,shine+.07,.22,CYAN);
        if (amber&&X<465) facet(shine-.10,shine+.07,.20,BROWN);
        int vein=back==K?S:INK;
        for(int i:{3,6,9}) {
            double t=i/16.;
            Pt a=blade(t,0),b=blade(t+.10,.25*side),c=blade(t+.15,.69*side);
            path({a,b,c},cool?PETROL:amber?PLUM:G);
            Pt d=blade(t+.04,-.28*side),e=blade(t+.13,-.66*side);
            path({a,d,e},vein);
        }
        // Moonlit rim along only the upward curling edge
        double lip=Y<y?.79:-1;
        if(X>559) lip=Y<y?-1:.79;
        if(cool) {
            for(int i=8;i<15;i++) {
                Pt f=blade(i/16.,lip),g=blade((i+1)/16.,lip);
                line(f.x,f.y,g.x,g.y,i<11?TEAL:i<13&&X<560?CYAN:PETROL);
            }
        }
    } else {
        // Short central ridge in the trailing vine
        path({blade(.31,.35),blade(.44,.60),blade(.71,.40)},amber?PLUM:PETROL);
        if(Y<76) line(X,Y,X+1,Y-2,TEAL);
    }
    last=point(0,0);
    for(int i=1;i<=16;i++) {
        Pt m=point(i/16.,0);
        int c=i<7?edge:i<12?tint:i<15?face:back;
        if(amber&&i>=7&&i<11) c=width>9?BROWN:WINE;
        if(amber&&width>12&&i>=5&&i<9) c=RUST;
        if(cool&&i>5&&i<11) c=TEAL;
        if(cool&&i>=7&&i<=8&&width>11) c=CYAN;
        line(last.x,last.y,m.x,m.y,c);
        last=m;
    }
}

void ficus() {
    // Stems branch out behind the silhouette
    path({{520,240},{517,216},{520,181},{510,160},{512,132},{506,110},{509,84}},K);
    path({{523,240},{520,216},{522,181},{512,160},{514,132},{508,110},{510,95}},D);
    path({{520,194},{544,173},{557,143},{562,113}},K);
    path({{521,196},{546,174},{558,143},{563,113}},D);
    path({{518,216},{484,197},{473,171},{452,150}},K);
    path({{519,219},{483,199},{472,172},{451,150}},K);
    leaf(509,98,484,49,8,6,K,S,G);
    leaf(508,91,536,46,11,-11,S,PETROL,TEAL);
    leaf(506,111,462,88,11,-13,PETROL,S,TEAL);
    leaf(506,114,550,84,11,6,D,S,V);
    leaf(513,131,482,102,7,9,D,S,G);
    leaf(512,140,458,141,14,-12,S,K,TEAL);
    leaf(510,159,552,106,14,7,K,G,M);
    leaf(516,173,472,138,12,-1,D,PETROL,TEAL);
    leaf(563,120,572,76,9,8,PETROL,S,TEAL);
    leaf(557,142,589,110,9,10,S,PETROL,V);
    leaf(553,151,527,118,9,-6,S,INK,G);
    leaf(548,167,614,151,13,13,D,S,G);
    leaf(452,150,421,130,9,-7,PETROL,S,TEAL);
    leaf(473,173,435,145,9,-4,D,S,V);
    leaf(480,186,419,191,14,-18,S,K,G);
    leaf(479,181,499,139,11,1,S,PETROL,V);
    leaf(485,195,442,222,14,-17,K,S,WINE);
    leaf(511,214,472,165,15,-7,D,G,TEAL);
    leaf(520,189,563,143,17,4,D,S,G);
    leaf(520,205,576,220,16,23,K,D,S);
    leaf(520,208,492,149,11,6,D,S,V);
    leaf(519,224,567,171,12,6,S,K,G);
    leaf(519,225,459,229,17,-12,S,K,PLUM);
    leaf(534,211,602,209,14,16,K,S,V);
    leaf(521,239,564,227,12,19,D,K,G);
    // Glaze and ridged rim
    oval(542,287,68,10,K);
    oval(524,287,56,11,INK); oval(524,284,55,10,S);
    oval(524,284,53,8,K);
    poly({{480,232},{568,232},{558,285},{491,285}},K);
    oval(524,284,33,6,K);
    poly({{484,235},{557,235},{550,285},{523,288},{494,285}},S);
    poly({{484,235},{531,235},{527,287},{494,285}},PLUM);
    poly({{485,236},{500,236},{508,286},{494,284}},WINE);
    line(485,244,492,280,BROWN);
    line(491,252,495,271,RUST);
    line(489,252,492,271,BROWN);
    line(498,248,503,282,BROWN);
    // Slip-trailed rings, grooves in the foot and the window reflected in the glaze
    for(int x=487;x<=560;x++) {
        double k=(x-524)/38.;
        int y=248+int(std::round(5*std::sqrt(1.-k*k)));
        int a=x<497?RUST:x<508?BROWN:x<529?WINE:x<549?G:INK;
        int b=x<497?BROWN:x<509?WINE:x<530?PLUM:x<547?D:S;
        line(x,y-2,x,y-1,a);
        dot(x,y+2,b);
        if (x>490&&x<557) {
            dot(x,y+10,a);
            int z=std::abs((x-490)%12-6);
            dot(x,y+3+z,a);
            if(z<3) dot(x,y+5+z,b);
        }
        if(x>493&&x<555) {
            dot(x,y+24,b);
            dot(x,y+27,a);
            dot(x,y+28,b);
        }
    }
    poly({{490,244},{495,245},{502,282},{498,282}},BROWN);
    line(491,246,495,270,ORANGE); line(493,245,495,254,RUST);
    line(496,275,497,281,RUST);
    line(503,248,506,270,WINE);
    line(505,266,506,276,BROWN);
    rect(536,266,538,273,G);
    line(541,271,540,276,G);
    path({{557,255},{553,278},{549,284}},G);
    path({{552,267},{551,273},{549,277}},V);
    path({{494,285},{506,288},{527,289}},G);
    path({{496,286},{503,287},{518,288}},WINE);
    path({{473,286},{484,290},{504,292}},WINE);
    path({{479,289},{486,291},{497,292}},BROWN);
    path({{553,291},{565,289},{573,287}},PETROL);
    oval(524,237,44,7,D);
    rect(479,230,568,238,D);
    oval(524,230,45,7,G);
    oval(524,229,43,6,K);
    poly({{496,232},{501,229},{515,227},{534,225},{551,228},{554,230},{535,233},{512,234}},D);
    rect(510,230,515,231,S); rect(543,228,550,229,S);
    rect(501,231,504,231,PLUM); rect(520,233,524,233,G);
    line(480,231,488,234,WINE);
    line(487,234,508,236,BROWN);
    line(489,235,498,236,RUST);
    rect(481,234,484,239,BROWN); rect(485,236,492,240,WINE);
    line(490,240,520,244,PLUM);
    line(493,237,506,239,WINE); line(493,238,500,239,BROWN);
    path({{488,236},{497,238},{505,239},{510,239}},RUST);
    rect(489,236,494,236,ORANGE);
    rect(514,238,518,238,BROWN);
    rect(497,242,504,242,BROWN);
    rect(505,243,510,243,WINE);
    rect(519,240,524,240,PLUM);
    line(514,237,523,237,G);
    line(554,234,565,232,PETROL);
    rect(561,235,563,237,G);
    poly({{513,234},{516,225},{522,216},{524,218},{520,228},{520,234}},S);
    line(514,232,516,225,PLUM);
    // One fresh leaf in front
    leaf(521,210,544,260,14,11,K,S,G);
    path({{496,224},{498,225},{507,225},{513,223}},WINE);
    line(497,225,502,225,BROWN);
}

void ivy() {
    // A clay bowl in a knotted hanger
    for (int u:{90,108,128}) line(108,3,u,75,K);
    oval(108,77,21,15,K);
    oval(107,76,17,15,S);
    oval(111,77,13,13,PLUM);
    rect(87,65,129,76,S);
    rect(87,66,93,80,D); rect(106,70,120,83,PLUM);
    oval(108,67,22,5,D);
    rect(87,71,129,73,K);
    path({{90,68},{95,84},{108,94},{122,85},{127,68}},K);
    line(108,65,108,102,K);
    for(int i=0;i<6;++i) {
        int x=92+i*7,y=rnd(51,61),dir=i<3?-1:1;
        int dy=i==0?11:i==5?8:4;
        int m=i==0?8:i==5?7:4;
        for(int j=0;j<m;j++) {
            int a=x+dir*(j==0?7:rnd(-3,4));
            line(x,y,a,y+dy,D);
            int u=j%2?1:-1;
            leaf(x,y,x+u*(9+i%4),y+9,rnd(4,6),u*3,K,i%2?S:PETROL,G);
            x=a;y+=dy;
        }
    }
    // The basket's cords, knots and lozenge weave cross in front of the bowl
    path({{94,72},{98,83},{108,93},{118,84},{121,73}},D);
    path({{103,76},{98,83},{103,88},{108,83},{103,76}},G);
    path({{108,83},{114,76},{118,84},{113,88},{108,83}},WINE);
    path({{105,91},{109,94},{116,89}},BROWN);
    line(120,79,117,87,RUST); line(118,87,115,89,BROWN);
    box(106,92,5,3,D); box(107,93,3,1,WINE);
    path({{108,95},{110,101},{109,108}},PLUM);
    line(108,96,107,104,G);
    line(110,103,110,107,BROWN);
    line(100,35,98,45,G); line(117,37,120,47,G);
    line(107,42,107,49,V); box(106,43,4,2,PETROL);
}

void tea() {
    // Shadow, foot and handle before the body
    oval(392,302,66,9,D);
    oval(390,300,55,8,K);
    line(408,304,450,304,INK);
    line(418,305,432,305,D);
    // Cork coaster. A sliver at the front catches a second reflection
    oval(351,302,31,9,K);
    oval(350,301,31,8,WINE);
    oval(351,300,30,8,BROWN);
    oval(352,300,28,7,PLUM);
    line(320,299,328,296,RUST);
    line(320,301,324,304,YELLOW);
    line(323,305,330,306,RUST);
    line(330,307,342,308,BROWN);
    oval(350,300,25,7,D);
    oval(373,280,13,15,WINE); oval(373,280,9,10,K);
    line(382,271,385,277,RUST);
    line(377,292,382,288,BROWN);
    path({{369,267},{374,266},{379,268},{381,270}},ORANGE);
    path({{377,271},{380,273},{381,277}},BROWN);
    line(379,288,381,285,RUST);
    line(383,282,381,288,PLUM);
    line(374,293,378,292,WINE);
    box(327,261,44,36,WINE);
    oval(349,295,21,7,WINE);
    rect(327,267,340,295,RUST);
    rect(327,268,335,293,ORANGE);
    rect(328,269,331,290,CREAM);
    rect(340,268,345,298,BROWN);
    rect(363,266,370,294,PLUM);
    line(329,293,336,298,RUST); rect(327,292,330,293,ORANGE);
    rect(330,294,333,295,ORANGE); rect(333,296,336,296,RUST);
    // Reeded sides, glaze rings and a soft reflected edge on the foot
    for(int i=0;i<5;i++) {
        int x=336+i*7;
        int hi=i==0?YELLOW:i==1?RUST:i==2?BROWN:i==3?PLUM:G;
        int lo=i==0?RUST:i==1?BROWN:i==2?WINE:i==3?PLUM:S;
        line(x,270,x,293,hi); line(x+2,269,x+2,293,lo);
    }
    path({{328,271},{334,273},{344,274},{356,274},{365,273}},BROWN);
    line(328,272,338,274,ORANGE);
    path({{328,290},{333,293},{341,294},{357,294},{368,292}},BROWN);
    path({{329,292},{335,294},{348,296},{359,296}},RUST);
    rect(330,294,334,294,ORANGE);
    line(341,299,358,299,PLUM);
    line(357,299,368,296,PLUM);
    line(328,274,328,287,ORANGE);
    line(330,276,330,285,BRIGHT_FOREGROUND);
    line(366,280,366,290,V);
    line(367,286,367,289,M);
    oval(349,261,22,6,RUST); oval(349,261,20,4,BROWN);
    oval(349,262,19,3,K);
    rect(334,261,342,262,BROWN);
    line(338,263,345,263,RUST);
    line(345,263,351,263,WINE);
    rect(355,260,363,260,PLUM);
    rect(356,261,359,261,BROWN);
    rect(333,257,339,257,ORANGE);
    rect(337,255,351,255,CREAM); rect(331,258,334,258,CREAM);
    rect(331,264,335,264,CREAM); rect(334,265,343,265,ORANGE);
    line(341,266,351,266,ORANGE);
    // A thin curl of steam against the night
    path({{348,259},{345,255},{343,251},{344,246},{352,238},{352,233},{345,225},
          {345,220},{351,214}},M);
    path({{346,255},{345,251},{345,248},{351,241}},IRIS);
    path({{352,253},{351,250},{357,244},{358,239},{356,236}},SLATE);
    path({{347,259},{344,255},{342,251},{343,246},{348,242}},LILAC);
    path({{345,253},{345,250},{347,246},{352,242},{354,237}},SLATE);
    path({{353,238},{353,234},{348,228}},V);
    line(349,257,347,253,IRIS);
    line(349,256,349,258,FOREGROUND);
    line(347,255,347,257,CREAM);
}

void journal() {
    // Cover and spine
    poly({{152,336},{320,311},{383,336},{363,348},{175,348}},PLUM);
    poly({{157,342},{170,313},{316,310},{367,342},{345,348},{173,348}},D);
    poly({{160,329},{174,291},{246,284},{317,297},{345,347},{246,338}},K);
    poly({{161,322},{176,292},{246,286},{315,295},{344,342},{247,334},{159,343}},WINE);
    poly({{165,324},{175,297},{251,288},{311,299},{338,340},{248,332},{164,339}},RUST);
    line(166,337,243,329,BROWN);
    line(171,334,241,327,ORANGE);
    line(249,329,334,337,BROWN);
    line(256,328,335,335,ORANGE);
    // Paper raised towards the binding
    poly({{167,333},{180,289},{221,282},{231,282},{246,287},{246,329},
          {232,325},{222,325}},YELLOW);
    poly({{168,332},{179,289},{223,283},{235,285},{231,323}},CREAM);
    poly({{246,288},{260,284},{279,284},{313,290},{336,334},{281,326},
          {263,325},{247,329}},ORANGE);
    poly({{252,287},{264,284},{282,285},{312,290},{335,332},{281,325},{260,324}},YELLOW);
    line(245,287,246,327,RUST);
    line(247,287,248,323,BRIGHT_YELLOW);
    poly({{241,285},{247,285},{250,286},{246,288}},ROSE);
    // A dog-ear and a few uncut leaves in the right-hand signature
    poly({{301,289},{312,291},{317,301},{304,300}},RUST);
    poly({{302,289},{314,299},{304,298}},CREAM);
    line(302,289,312,290,ORANGE);
    line(307,298,314,299,ORANGE);
    line(303,291,304,297,BRIGHT_YELLOW);
    path({{313,295},{322,309},{328,325}},BRIGHT_YELLOW);
    path({{315,292},{323,307},{333,329}},RUST);
    path({{173,319},{168,332},{190,329}},LIGHT_FOREGROUND);
    line(193,329,222,325,BRIGHT_YELLOW);
    line(201,330,220,327,CREAM);
    line(178,291,173,308,YELLOW);
    line(177,289,200,285,ORANGE);
    line(238,289,236,313,BRIGHT_YELLOW);
    path({{253,293},{256,310},{257,321}},BRIGHT_YELLOW);
    // Ink fragments, no words
    seed(907);
    for(int row=0;row<8;row++) {
        int start=186-row, end=row==7?215:228;
        for (int i=start;i<end;) {
            int w=std::min(rnd(3,12),end-i),y=294+row*4-(i-start)/8;
            line(i,y,i+w,y-w/8,row?RUST:BROWN);
            i+=w+rnd(2,4);
        }
    }
    for(int j=0;j<3;j++)
        line(262+j,289+j*4,300+j,293+j*4,RUST);
    // Ribbon
    poly({{235,326},{241,327},{240,349},{236,346},{232,349}},RED);
    line(234,339,234,345,ROSE);
    line(234,331,239,331,ROSE); line(236,326,238,326,ORANGE);
    line(239,334,239,344,ROSE);
    line(236,339,235,346,ORANGE);
    // Fountain pen
    poly({{274,329},{302,305},{308,307},{280,330}},RUST);
    line(268,326,304,300,BROWN);
    for(int i=0;i<4;i++) line(271+i,324,305+i,300,i==0?S:K);
    line(274,324,307,301,PLUM);
    line(294,307,297,310,RUST); line(296,306,298,308,ORANGE);
    line(299,304,305,300,RUST);
    line(268,327,273,325,BROWN);
    line(271,325,274,323,RUST);
    line(276,321,281,318,V);
    line(287,316,290,314,BROWN);
    line(298,305,306,300,ORANGE);
    line(304,301,307,300,CREAM);
}

void spectacles() {
    // Folded temples, wire frames and reflections of the window
    oval(413,335,43,7,S);
    line(359,328,385,312,D); line(385,312,423,318,G);
    path({{427,327},{396,310},{373,310},{368,312}},K);
    line(422,323,400,312,PLUM);
    for(int x:{375,411}) {
        int y=x==375?330:327;
        oval(x,y,16,10,K);
        oval(x,y-1,14,8,G);
        oval(x+1,y-2,13,7,x==375?PLUM:DENIM);
        line(x-9,y-5,x-14,y-2,BROWN);
        path({{x-11,y-6},{x-5,y-9},{x+7,y-9}},RUST);
        path({{x-14,y-3},{x-11,y-6},{x-8,y-7}},x==375?ORANGE:BROWN);
        line(x-15,y-2,x-15,y+2,BROWN);
        line(x-6,y-4,x-10,y,V); line(x-2,y-5,x-8,y+1,SLATE);
        line(x+7,y+3,x+10,y,V);
        line(x+5,y+3,x+9,y-1,G);
        line(x-6,y-4,x-8,y-3,x==375?ROSE:TEAL);
        line(x-2,y-6,x-6,y-3,x==375?RUST:V);
        line(x-4,y+4,x+4,y+3,x==375?WINE:G);
        line(x-5,y+9,x+3,y+9,PLUM);
    }
    path({{388,326},{390,324},{394,323},{397,324}},K);
    path({{388,325},{390,323},{394,322},{397,323}},RUST);
    box(356,327,5,4,D); box(356,327,4,1,ORANGE);
    box(425,323,5,4,K); box(424,323,4,1,WINE);
}

void books() {
    int y=343;
    int starts[]={448,454,462,455};
    int widths[]={123,132,112,114};
    for (int i=0;i<4;i++) {
        int x=starts[i],h=i==2?8:i==1?14:13,w=widths[i];
        int c=i==1?PETROL:i==2?S:PLUM;
        int edge=i==1?TEAL:i==2?V:WINE;
        int deep=i==1?G:i==2?INK:G;
        int warm=i==3?RUST:i==1?V:BROWN;
        box(x,y-h,w,h,K);
        box(x+1,y-h+1,w-14,h-3,deep);
        box(x+2,y-h+1,w-35,h-5,c);
        box(x+w-13,y-h+1,11,h-2,D);
        box(x+3,y-h+1,7,h-4,i==1?TEAL:WINE);
        box(x+4,y-h+2,4,h-6,c);
        box(x,y-h,w-4,1,deep);
        box(x+2,y-h,57-i*5,1,warm);
        box(x+3,y-h,6,1,RUST);
        box(x+1,y-h+2,1,h-3,i==1?V:RUST);
        box(x+75,y-h+1,w-90,2,deep);
        box(x+1,y-3,37,1,c);
        if(i!=2) {
            for(int u:{x+14,x+18,x+w-29,x+w-25}) {
                box(u,y-h+1,1,h-3,u<x+23?warm:edge);
                box(u+1,y-h+1,1,h-3,deep);
            }
            box(x+21,y-h+2,24,1,edge);
            box(x+22,y-4,38,1,deep);
            box(x+25,y-h+4,6,2,edge);
            box(x+27,y-h+5,3,2,warm);
            box(x+w-12,y-h+2,7,1,S);
            box(x+w-6,y-h+2,1,h-5,S);
        } else {
            box(x+2,y-h+1,65,3,WINE);
            box(x+3,y-h+2,51,1,BROWN);
            box(x+8,y-h+4,31,1,PLUM);
            box(x+17,y-h+1,1,4,PLUM);
        }
        if(i==0) {
            box(x+36,y-h+4,26,2,SLATE);
            box(x+36,y-h+5,14,1,M);
            box(x+38,y-h+7,32,1,WINE);
            box(x+80,y-h+4,5,5,S);
            box(x+81,y-h+4,3,2,PLUM);
        }
        if(i==1||i==3) {
            int m=x+w/2;
            int t=y-h+6;
            poly({{m-4,t},{m,t-4},{m+4,t},{m,t+4}},warm);
            poly({{m-3,t},{m,t-2},{m+3,t},{m,t+2}},c);
            line(m-14,t,m-7,t,edge); line(m+7,t,m+14,t,edge);
            box(x+w-42,t-1,4,2,edge);
        }
        y-=h;
    }
    poly({{455,y},{476,y-7},{580,y-7},{569,y}},S);
    line(456,y-1,474,y-7,WINE);
    line(461,y-1,478,y-6,BROWN);
    line(463,y-2,520,y-2,PLUM);
    line(467,y-3,483,y-3,WINE);
    rect(455,y,511,y,RUST); rect(455,y,470,y,ORANGE);
    line(571,316,585,311,S);
    line(572,317,585,313,G);
    poly({{476,329},{480,329},{478,343},{476,341},{473,343}},WINE);
    line(475,329,473,340,RUST);
    line(478,330,477,335,BROWN);
    // Headphone lead
    wire(578,335,644,304,17,K);
    wire(571,335,586,333,3,K);
}
} // namespace lamplight

void window() {
    using namespace lamplight;
    sky(183,2,493);
    skyline(248,157,2,904);
    seed(77);
    hotel();
    reflection();
    rain();
    frame();
    table();
    ficus();
    ivy();
    lamp();
    tea();
    journal();
    spectacles();
    books();
}
