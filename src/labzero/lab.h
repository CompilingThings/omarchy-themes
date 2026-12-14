// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Night shift. The bench is projected onto the plane of the illustration. The
// front panels have independent shears and the mat converges on the window.
namespace workbench {
C b(double t) { return mix(bg,ice,t); }
C w(double t) { return mix(bg,fg,t); }
C graphite(double t) { return mix(b(t),w(t),.49); }
const C shade0 = shade(bg,.38), shadow = shade(bg,.62);

void shear(double x,double y) {
    cairo_matrix_t m;
    cairo_matrix_init(&m,1,y,x,1,0,0);
    cairo_transform(cr,&m);
}
void start(double x,double y) { cairo_move_to(cr,x,y); }
void to(double x,double y) { cairo_line_to(cr,x,y); }
void bez(double x1,double y1,double x2,double y2,double x3,double y3) {
    cairo_curve_to(cr,x1,y1,x2,y2,x3,y3);
}
void wash(double x,double y,double u,double v,const Stops& s) {
    linear(x,y,u,v,s);
    cairo_fill(cr);
}
void vertical(double x,double y,double width,double h,const Stops& s,double radius=0) {
    box(x,y,width,h,radius); wash(x,y,x,y+h,s);
}
void horizontal(double x,double y,double width,double h,const Stops& s,double radius=0) {
    box(x,y,width,h,radius); wash(x,y,x+width,y,s);
}
void veil(double x,double y,double rx,double ry,C c) {
    save(); translate(x,y); scale(rx,ry);
    box(-1,-1,2,2);
    radial(0,0,1,{{0,c},{.35,alpha(c,c.a*.72)},{.73,alpha(c,c.a*.22)},{1,alpha(c,0)}});
    cairo_fill(cr); restore();
}
void ball(double x,double y,double r,C c) {
    dot(x,y,r,c);
    glow(x,y,9*r,9*r,alpha(c,.19));
    glow(x,y,31*r,31*r,alpha(c,.03));
}
// Angular fall-off for spun metal. A broad window reflection travels
// across the curved edge with two narrower bands from the bright trace.
void turned(double x,double y,double radius,double width,double light,double phase=0) {
    const int count=96;
    ring(x,y,radius,graphite(.26*light),width);
    for(int i=0;i<count;i++) {
        const double a=TAU*i/count, q=a+phase;
        double glint=.17+.33*pow(cos(q-.27),6)+.32*pow(cos(q-1.82),22)
                        +.17*pow(cos(q-.42),52);
        arc(x,y,radius,a,a+TAU*1.43/count,mix(b(glint*light),w(glint*light),.33),width*.82);
    }
    arc(x,y,radius+.42*width,3.27,5.85,b(.69*light),width*.15);
    arc(x,y,radius-.42*width,.12,1.83,b(.47*light),width*.14);
}
void slopedBevel(double x,double y,double dx,double dy,double length,double falloff) {
    for(int i=1;i<=7;i++) {
        double a=i/7.;
        line(x,y,x+dx,y+dy,alpha(shadow,falloff*(1-a)),length*a);
    }
}
void screw(double x,double y,double r,double angle,C c) {
    dot(x,y+r*.19,r*1.22,shade(c,.6)); dot(x,y,r*1.2,shade0);
    dot(x,y,r*.88,c); arc(x,y,r*.88,3.3,5.9,mix(c,ice,.12),r*.16);
    if(r>9) turned(x,y,r*.91,.18*r,.62,angle);
    arc(x,y,r*.7,.29,2.96,shade(c,.71),.12*r);
    save(); translate(x,y); rotate(angle);
    line(-.62*r,0,.62*r,0,shadow,r*.31); line(0,-.62*r,0,.62*r,shadow,r*.31); restore();
}
void cable(const vector<P>& p,double d,C base,C light) {
    auto draw=[&](double dx,double dy,C color,double width) {
        start(p[0].x+dx,p[0].y+dy);
        for(size_t i=1;i+2<p.size();i+=3)
            bez(p[i].x+dx,p[i].y+dy,p[i+1].x+dx,p[i+1].y+dy,p[i+2].x+dx,p[i+2].y+dy);
        stroke(color,d*width);
    };
    draw(0,0,shade0,1.25); draw(0,0,base,1);
    draw(-.05*d,-.20*d,mix(base,light,.48),.48);
    draw(-.08*d,-.28*d,light,.12);
}

// Sky reflected in the lake beyond the test bench.
void night() {
    mt19937 rng(7208);
    auto rnd=[&](double a=1.) {return a*(rng()/4294967296.);};
    vertical(0,0,3840,1245,{{0,shadow},{.25,b(.044)},{.55,b(.14)},{.73,b(.31)},{.92,b(.18)},{1,b(.04)}});
    glow(2680,752,1050,522,alpha(ice,.045));
    for(int i=0;i<155;i++) {
        double x=590+rnd(2560), y=170+rnd(521), s=rnd();
        dot(x,y,.65+1.42*s,b(.21+pow(s,4)*.36));
    }
    for(P p : vector<P>{{1921,598},{2015,536},{2066,515},{2125,466},{2214,450},{2273,394},{2352,317}}) {
        double r=(640.-p.y)/100.+.9;
        ball(p.x,p.y,r,b(.72));
        if(r>4) {
            line(p.x-13,p.y,p.x+13,p.y,b(.62),1.3);
            line(p.x,p.y-16,p.x,p.y+16,b(.64),1.3);
        }
    }
    // Thin high-altitude layers fade at both ends.
    for(int i=0;i<29;i++) {
        double x=1930+rnd(1180), y=495+rnd(283), length=70+rnd(618), h=1+rnd(9);
        start(x,y);
        bez(x+length*.21,y-h,x+length*.57,y-h*1.2,x+length,y-h);
        bez(x+length*.47,y-2,x+length*.29,y+2,x,y);
        wash(x,y,x+length,y,{{0,alpha(b(.51),0)},{.37,alpha(b(.42),rnd(.13))},{1,alpha(b(.52),0)}});
    }
    // Hand placed summits with progressively sharper subsidiary ridges.
    auto ridge=[&](const vector<P>& points,double h,C hi,C low) {
        function<void(P,P,double)> segment=[&](P p,P q,double height) {
            if(q.x-p.x<5) {to(q.x,q.y);return;}
            P m=(p+q)*.5; m.y+=height*(rnd(2)-1);
            segment(p,m,height*.57); segment(m,q,height*.57);
        };
        start(points[0].x,points[0].y);
        for(size_t j=1;j<points.size();j++) segment(points[j-1],points[j],h);
        to(points.back().x,993); to(points[0].x,993);
        save(); cairo_clip(cr);
        vertical(0,571,3840,425,{{0,hi},{.44,mix(hi,low,.38)},{1,low}});
        // Wash out the foothills in the valley fog. Only the upper edges
        // of the scree slopes catch light from the sky.
        for(size_t k=1;k<points.size();++k) {
            P p=points[k-1],delta=points[k]-p;
            if(p.x>3140||p.x+delta.x<1760)continue;
            int n=int(delta.x/19);
            for(int i=0;i<n;i++){
                P a=p+delta*((i+rnd(.62))/n);
                double run=(18+rnd(108))*((delta.y<0)?-1:1),drop=55+rnd(130);
                C c=rnd()<.61?bg:b(.34);
                double e=7+rnd(34);
                path({{a.x-11,a.y-h},{a.x+e,a.y-h},
                      {a.x+e+8,a.y+16},{a.x+e+run*.36,a.y+.4*drop},
                      {a.x+run,a.y+drop},{a.x+run*.28,a.y+.42*drop},{a.x-5,a.y+6}},true);
                wash(a.x,a.y,a.x+run,a.y+drop,{{0,alpha(c,.012+rnd(.046))},{1,alpha(c,0)}});
            }
        }
        restore();
    };
    ridge({{0,686},{993,753},{1640,640},{1966,648},{2186,758},{2364,700},{2541,821},
           {2660,769},{2897,675},{2997,717},{3126,598},{3840,628}},16,b(.15),b(.24));
    ridge({{0,820},{1590,673},{1894,809},{2003,750},{2273,845},{2500,787},
           {2670,858},{3024,738},{3180,771},{3840,740}},13,b(.094),b(.17));
    ridge({{0,963},{1750,766},{2169,872},{2354,923},{2688,894},{2922,847},
           {3051,826},{3330,719},{3840,857}},9,b(.025),b(.094));
    // Low buildings, antennae and scattered pin-lights along the shoreline.
    for(int i=0;i<120;i++) {
        double x=1970+rnd(1215), width=14+rnd(66), h=34+rnd(112)*pow(abs(x-2520)/595,.6);
        C c=b(.028+rnd(.043));
        rect(x,994-h,width,h,c);
        rect(x+5,991-h,4+rnd(width*.4),8,c);
        if(i%9==0) {
            line(x+13,994-h,x+13,954-h,c,2);
            dot(x+13,954-h,1.8,w(.53));
        }
        for(int j=0;j<int(h/10)-2;j++) for(int k=0;k<int(width/9)-1;k++)
            if(rnd()<.106) rect(x+4+9*k,1001-h+j*10,5,3,rnd()<.8?b(.28):w(.44));
    }
    vertical(0,991,3840,185,{{0,b(.1)},{.6,b(.063)},{1,bg}});
    for(int i=0;i<97;i++) {
        double x=1830+rnd(1340), value=rnd(.41)+.13;
        C color=rnd()<.36?w(value):b(value);
        double y=988-rnd(8),r=.82+rnd(1.63);
        dot(x,y,r,color);
        glow(x,y,8*r,6*r,alpha(color,.17));
        int n=4+int(r*r)*2;
        for(int j=0;j<n;j++) {
            double d=2+j*3.7+rnd(3.3),len=2.5+rnd(4.+d*.24);
            double cx=x+(rnd(1)-.5)*d*.60;
            rect(cx-len*.5,991+d,len,.63+rnd(.92),alpha(color,rnd(.22)*exp(-d/27.)),.73);
        }
    }
    for(int i=0;i<136;i++) rect(1790+rnd(1270),992+rnd(67),4+rnd(99),.9,alpha(b(.18),rnd(.39)));
    // A little reflected light from the room on the inside pane.
    glow(1520,713,1100,880,alpha(ice,.024));
    for(int x : {545,1740,3090}) {
        horizontal(x,0,85,1160,{{0,b(.105)},{.045,shadow},{.25,bg},{.27,b(.066)},{.32,bg},
                   {.79,shadow},{.9,b(.055)},{.92,bg},{1,shadow}});
        line(x+7,0,x+7,1150,b(.14),2);
    }
    vertical(0,1050,3840,179,{{0,b(.091)},{.03,bg},{.19,shadow},{.21,b(.085)},{.24,bg},{1,shadow}});
    vertical(0,1077,3840,41,{{0,bg},{.76,b(.11)},{.79,b(.23)},{.85,b(.065)},{1,bg}});
    // Venetian blind and its pull.
    for(int i=0;i<4;i++) {
        double y=-91+69*i;
        vertical(0,y,3840,70,{{0,bg},{.49,b(.04)},{.53,b(.073)},{.56,bg},{.78,shadow},{.82,b(.052)},{1,bg}});
        for(int x : {666,1541,2332,2955}) rect(x,y,18,71,bg);
    }
    vertical(0,166,3840,193,{{0,alpha(bg,.78)},{1,alpha(bg,0)}});
    line(2954,135,2954,524,shadow,3);
    line(2970,135,2970,542,shadow,3);
    for(int j=0;j<2;j++) {
        double x=2954+16*j,y=499+18*j;
        vertical(x-5,y,10,29,{{0,bg},{.78,b(.05)},{1,shadow}},4);
        for(int k=0;k<4;k++) rect(x-5,y+4+k*6,10,2,b(.16));
        dot(x,y+30,6,shadow);
    }
}

void table() {
    vertical(0,1118,3840,1070,{{0,shadow},{.15,b(.075)},{.5,b(.112)},{.8,b(.026)},{1,shadow}});
    glow(1730,1465,2010,499,alpha(ice,.085));
    glow(555,1511,790,458,alpha(fg,.024));
    // Cutting mat, horizontal calibration at the front edge.
    auto at=[](double x,double y) {return 1900+(x-1900)*(1+(y-1410)*.00085);};
    auto border=[&](double l,double r,double y,double z,C c,double strokeWidth=0.) {
        vector<P> points{{at(l,y),y},{at(r,y),y},{at(r,z),z},{at(l,z),z},{at(l,y),y}};
        if(strokeWidth>0)line(points,c,strokeWidth);
        else poly(points,c);
    };
    // Behind the working surface the scientist stands in a recess. Its
    // steel lip catches both the window and the soft white of the coat.
    vertical(2224,1387,916,22,{{0,b(.18)},{.069,graphite(.47)},{.26,graphite(.26)},
                              {.38,b(.13)},{.79,bg},{1,shadow}},6);
    border(551,3375,1402,2099,shadow);
    border(551,3375,1402,2091,alpha(bg,.53));
    border(556,3370,1404,2087,alpha(b(.23),.64),2);
    // Pale underside of the instrument reflected in the ruled mat.
    glow(1348,1649,1192,654,alpha(ice,.041));
    glow(3137,1598,858,427,alpha(ice,.024));
    for(int i=0;i<=43;i++) {
        double x=603+63*i;
        line(at(x,1402),1402,at(x,2059),2059,alpha(b(.24),i%5==0?.34:.127),1.55);
        if(i%2==0 && i>5 && i<38) {
            save();translate(at(x,2051),2051);shear((x-1900)*.00085,0);
            label(0,0,to_string(5*i),19,b(.27),.5);
            restore();
        }
        for(int k=0;k<10;k++) {
            double u=at(x+6.3*k,2076);
            line(u,2079,u,2079-(k==0?15:k==5?10:5),b(.19),1.7);
        }
    }
    for(int i=0;i<21;i++) {
        double y=1403+19*i+.68*i*i;
        line(at(595,y),y,at(3322,y),y,alpha(b(.24),i%5==0?.35:.127),1.55);
    }
    for(int j=1;j<8;j++) for(int k=0;k<4;k++) {
        double y=1403+95*k+17*k*k, x=at(603+315*j,y);
        line(x-12,y,x+12,y,b(.24),1.3);
        line(at(603+315*j,y-6),y-6,at(603+315*j,y+6),y+6,b(.24),1.3);
        oval(x,y,8,4,b(.16),1.55);
    }
    // Bevels on the front edge of the rubber mat.
    line(358,2084,3690,2084,b(.09),1.6);
    line(358,2094,3690,2094,b(.05),1.6);
    // The low, wide pool from the CRT, interrupted by contact shadows later.
    glow(1486,1524,1831,342,alpha(ice,.055));
    // The interrupt in the screen at the idle prompt falls towards the
    // notebook. Restrict this reflection to the ruled work surface.
    for(int i=0;i<7;i++) {
        double y=1450+23*i;
        for(P p : {P{830,84},P{1017,128},P{1355,41},P{1543,22}}) {
            glow(p.x+(p.x-1280)*i*.021,y,p.y*2.6,32+4*i,alpha(ice,.0054-.00048*i));
        }
    }
    glow(1417,1801,1120,370,alpha(ice,.026));
    glow(2685,1524,626,164,alpha(fg,.023));
    glow(2366,1487,447,128,alpha(fg,.011));
    // Cool projected spill directly in front of the glass.
    for(int i=0;i<35;i++) {
        double x=862+i*29,y=1852+28*cos(i*.21);
        glow(x,y,86+23*cos(i*.94),279,alpha(ice,.0032+.0029*sin(i*1.29)));
    }
    glow(2156,1594,673,309,alpha(ice,.044));
}

// Cast enclosure with an inset face, phosphor screen and slotted base.
void terminal() {
    veil(1129,1193,1032,196,alpha(shade0,.92));
    veil(1180,1234,764,114,alpha(shade0,.96));
    glow(1470,868,1570,1229,alpha(ice,.056));
    save(); translate(632,346); shear(0,-.038); scale(.87,.87);
    // Stand.
    slopedBevel(154,1062,955,0,116,.45);
    slopedBevel(139,1063,985,0,38,.59);
    vertical(160,901,906,132,{{0,bg},{.78,b(.04)},{.79,b(.14)},{.83,bg},{1,shade0}},22);
    horizontal(109,995,1038,63,{{0,shadow},{.03,b(.076)},{.88,b(.13)},{.99,b(.16)},{1,shadow}},23);
    rect(139,1042,985,21,shadow,11);
    horizontal(154,1034,944,7,{{0,b(.06)},{.44,b(.22)},{1,b(.11)}},3);
    line(149,1001,1094,1001,b(.23),3);
    horizontal(165,1007,917,21,{{0,b(.091)},{.12,b(.155)},{.76,b(.112)},{1,b(.057)}},3);
    for(int i=0;i<2;i++) {
        int x=180+797*i;
        for(int j=0;j<8;j++)line(x+j*11,1011,x+j*11,1024,b(.066),4.5);
        vertical(x-12,1054,105,11,{{0,b(.092)},{.15,b(.046)},{1,shade0}},4);
    }
    // Receding side. Individual ventilation slots follow the same rake.
    path({{-156,-67},{63,-26},{63,956},{-156,842}},true);
    wash(-156,380,48,380,{{0,shadow},{.08,graphite(.11)},{.56,graphite(.045)},{.81,shadow},{1,b(.08)}});
    path({{-156,-67},{944,-67},{1230,6},{13,18}},true);
    wash(830,-67,830,13,{{0,b(.135)},{.11,b(.085)},{.82,b(.065)},{1,b(.15)}});
    for(int i=0;i<32;i++) {
        double x=-85+i*31;
        line(x,-53,x+90+i*2,-22,shadow,8);
        line(x,-49,x+90+i*2,-18,b(.14),2);
    }
    save(); translate(-141,28); shear(0,.38);
    for(int j=0;j<2;j++) for(int k=0;k<19;k++) {
        vertical(0,22*k+412*j,103,13,{{0,shade0},{.84,shadow},{1,b(.18)}},5);
    }
    restore();
    // Eased exterior lip with a hairline seam.
    box(-16,-18,1281,986,75);
    wash(110,-24,315,985,{{0,b(.21)},{.042,graphite(.11)},{.61,b(.061)},{.965,b(.11)},{1,shadow}});
    box(0,0,1260,951,58);
    wash(0,0,949,1165,{{0,graphite(.168)},{.18,b(.087)},{.43,b(.061)},{.76,b(.134)},{1,b(.21)}});
    frame(0,0,1260,951,b(.204),2.6,58);
    frame(11,11,1238,928,shadow,4,49);
    frame(13,14,1235,924,b(.17),1.5,48);
    // Grazing light on a folded edge, reflected solder mask and blued steel.
    horizontal(58,3,1143,5,{{0,alpha(w(.36),0)},{.16,w(.35)},{.71,b(.254)},{1,alpha(ice,0)}},2.5);
    vertical(1253,41,4,827,{{0,b(.16)},{.61,b(.38)},{.82,b(.47)},{1,b(.24)}},2);
    vertical(-5,73,4,762,{{0,graphite(.13)},{.16,w(.20)},{.44,w(.12)},{1,b(.052)}},2);
    glow(1232,801,233,401,alpha(ice,.022));
    for(int x : {41,1217}) for(int y : {44,909}) screw(x,y,10,.439*x+.16*y,b(.178));
    // Dark rolled edge cuts into the enclosure, catching blue on its lower bevel.
    box(53,55,1154,750,90);
    wash(512,54,512,805,{{0,bg},{.064,shadow},{.52,b(.08)},{.875,b(.156)},{.97,b(.35)},{1,b(.23)}});
    frame(53,55,1154,750,shadow,6,90);
    frame(50,52,1160,756,b(.207),2,93);
    rect(79,79,1102,693,shade0,74);
    frame(86,86,1088,680,b(.27),3,68);
    save();
    box(94,94,1072,664,65); cairo_clip(cr);
    vertical(94,94,1072,664,{{0,b(.076)},{.11,b(.177)},{.61,b(.142)},{.93,b(.126)},{1,b(.056)}});
    glow(522,441,678,496,alpha(ice,.047));
    glow(915,629,453,312,alpha(ice,.033));
    // Window glints on the curved cover glass, kept out of the type area.
    start(95,304); bez(95,124,96,94,284,94); to(652,94);
    bez(289,123,150,54,95,304); fill(alpha(ice,.055));
    start(1018,757); bez(1145,733,1154,648,1165,520);
    bez(1167,708,1165,757,1018,757); fill(alpha(ice,.047));
    // The outside metre of sky and the slatted blind reflect faintly
    // across the curved edge. The centre is left clear for the terminal.
    for(int j=0;j<5;j++) {
        start(99,106+j*17); bez(337,37+j*18,864,41+j*15,1170,94+j*19);
        to(1170,103+j*19); bez(863,52+j*15,401,46+j*18,99,117+j*17);
        wash(100,90,1150,90,{{0,alpha(ice,.029)},{.23,alpha(ice,.004)},{.63,alpha(ice,0)},{1,alpha(ice,.035)}});
    }
    start(956,46);bez(1067,118,1092,423,1046,792);to(1086,793);
    bez(1138,440,1100,165,1055,56);
    wash(1056,93,1083,723,{{0,alpha(ice,.029)},{.44,alpha(ice,.002)},{1,alpha(ice,.018)}});
    for(int j=0;j<164;j++) rect(95,96+4*j,1072,1.1,alpha(b(.018),.155));
    label(170,194,"labzero@si:~$",47,ice);
    label(592,194,"verify",47,fg);
    line(169,227,1086,227,b(.49),1.7);
    const string keys[]{"id","hash","src","ok"};
    const int xpos[]{171,364,732,1026};
    for(int i=0;i<4;i++) label(xpos[i],279,keys[i],38,b(.77));
    const string rows[][3]{
        {"C-18","3ac7810e","s3"},{"C-19","a964e4cf","s3"},
        {"C-20","a97e20b4","s6"},{"C-21","7fc8401d","s2"},
        {"C-22","ba391e75","s4"},{"C-23","b3f299a0","s7"}};
    for(int i=0;i<6;i++) {
        double y=336+i*53;
        for(int k=0;k<3;k++) label(xpos[k],y,rows[i][k],40,k==1?mix(fg,ice,.21):b(.89));
        line({{1030,y-14},{1042,y-2},{1065,y-27}},ice,6);
    }
    line(169,638,1086,638,b(.49),1.7);
    label(170,703,"labzero@si:~$",43,ice);
    rect(537,669,24,39,mix(ice,fg,.28),2);
    restore();
    // Function bank and recessed power switch.
    for(int j=0;j<28;j++) {
        double x=90+17*j;
        rect(x,845,9,56,b(.23),4);
        rect(x-.8,841,9,57,shadow,4);
    }
    // A little stamped calibration chart and a die-cut model plate.
    vertical(593,846,129,54,{{0,graphite(.26)},{.05,graphite(.16)},{.44,graphite(.24)},
                                         {.96,graphite(.15)},{1,bg}},5);
    frame(593,846,129,54,b(.092),1.9,5);
    label(657,881,"T-06",24,bg,.5);
    screw(607,873,5,.6,b(.332)); screw(708,873,5,-.51,b(.25));
    line(783,854,783,846,b(.41),1.4);
    line(796,854,796,846,b(.41),1.4);
    rect(854,836,260,68,shadow,14);
    frame(854,837,260,68,b(.257),2,14);
    for(int j=0;j<4;j++) {
        double x=866+60*j;
        vertical(x,847,54,47,{{0,b(.29)},{.12,b(.168)},{.8,b(.087)},{.91,b(.167)},{1,b(.057)}},6);
        line(x+20,870,x+34,870,b(.46),2.5);
        if(j==1||j==3)line(x+27,863,x+27,877,b(.46),2.5);
    }
    ring(1160,870,24,shadow,6); dot(1160,870,23,b(.22));
    turned(1160,870,22,4,.66);
    arc(1160,870,11,-.99,4.14,b(.71),2.5);
    line(1160,855,1160,869,b(.71),2.5);
    rect(757,858,61,24,bg,9);
    rect(766,864,43,11,ice,4); glow(790,869,138,73,alpha(ice,.133));
    restore();
}

void drawers() {
    save(); translate(3190,172); shear(0,.053);
    path({{-93,50},{8,4},{6,1094},{-93,1008}},true);
    wash(-93,40,12,40,{{0,graphite(.126)},{.06,b(.065)},{.93,b(.12)},{1,b(.19)}});
    for(int i=0;i<31;i++) line(-84,114+i*16,-8,89+i*16,b(.035),5);
    vertical(0,0,881,1091,{{0,graphite(.13)},{.023,graphite(.07)},{.5,b(.04)},{1,b(.018)}},15);
    frame(0,0,881,1091,b(.18),2,15);
    rect(21,22,842,1044,shade0,5);
    for(int k=0;k<16;k++) {
        int i=k==15?5:(k<5?k:k+1),row=i/4,col=i%4;
        save(); translate(27+208*col,28+148*row);
        if(i==5) {
            save();translate(-44,23);
            veil(46,95,203,138,alpha(shade0,.9));
            for(int n=0;n<24;n++)
                rect(36-n,40-n,209+2*n,128+2*n,alpha(shade0,.056-.002*n),22+n);
            restore();
            poly({{0,0},{202,0},{148,32},{-54,32}},shadow);
            path({{148,32},{202,0},{202,141},{148,173}},true);
            wash(146,84,202,84,{{0,b(.084)},{.75,b(.046)},{1,bg}});
            // Half-open drawer with connector strips and a bag of spare pins.
            for(int j=0;j<3;j++) {
                double x=-16+j*47;
                rect(x,14-j*3,46,28,b(.11),3);
                for(int k=0;k<5;k++) {
                    double u=x+6+8*k;
                    line(u,28,u+4,7+5*sin(k*j+2),b(.35),2.7);
                    dot(u+4,7+5*sin(k*j+2),1.8,w(.39));
                }
                line(x,21,x+44,21,b(.26),3.5);
            }
            for(int j=0;j<3;j++) line(150,41+j*5,202,11+j*5,b(.127),1.4);
            line(148,32,202,0,b(.23),2);
            line(148,32,148,171,b(.13),3);
            translate(-54,32);
        }
        box(0,0,202,141,7);
        wash(30,0,71,150,{{0,graphite(.146)},{.11,graphite(.097)},{.74,graphite(.049)},{1,b(.103)}});
        frame(1,1,200,139,b(.134),2,7);
        if(i==5)horizontal(9,136,181,3,{{0,b(.19)},{.32,b(.09)},{.77,b(.257)},{1,b(.13)}},1);
        line(7,3,185,3,b(.21),1.4);
        line(5,7,5,125,b(.175),1.9);
        rect(31,19,140,55,bg,4);
        double value=.37+.05*cos(i*1.59);
        save(); translate(101,45); rotate(.024*sin(i*3.61));
        horizontal(-64,-22,128,44,{{0,graphite(value*.73)},{.14,graphite(value*.89)},
                                  {.55,graphite(value)},{.91,graphite(value*.92)},{1,graphite(value*.84)}},3);
        restore();
        if(i%7) {
            string name(1,'A'+row);
            label(101,55,name+"-"+to_string(10+col),26,shade0,.5);
        }
        line(36,67,165,67,b(.246),2);
        for(int x:{14,185}) line(x,17,x,45,b(.07),2);
        veil(94,115,99,22,alpha(shade0,.82));
        rect(38,94,130,31,shadow,8);
        vertical(36,86,134,23,{{0,b(.228)},{.12,b(.14)},{.62,b(.082)},{1,bg}},5);
        line(44,89,131,89,b(.31),1.6);
        for(int n=0;n<8;n++) line(74+7*n,93,74+7*n,102,b(.072),2.5);
        restore();
    }
    for(int i=0;i<4;i++) {
        vertical(25+i*210,618,203,169,{{0,b(.151)},{.4,b(.056)},{1,bg}},7);
        rect(91+i*210,646,86,63,shadow,9);
        frame(91+i*210,646,86,63,b(.15),2,9);
    }
    restore();
}

void knob(double x,double y,double r,double angle) {
    save(); translate(x,y); scale(r,r);
    for(int i=-11;i<12;i++) {
        save(); rotate(i*PI/13);
        line(0,-1.19,0,-(i%3==0?1.46:1.32),b(.46),.038); restore();
    }
    dot(0,.09,1.04,shadow);
    dot(.03,.04,.97,b(.15));
    dot(-.1,.04,.91,bg);
    for(int i=0;i<60;i++) {
        double a=i*TAU/60, x1=cos(a)*.94,y1=sin(a)*.94;
        line(x1,y1,x1-.17,y1,b(.157-.08*sin(a)),.062);
    }
    dot(-.18,0,.93,b(.085)); turned(-.18,0,.9,.079,.67,angle);
    dot(-.18,0,.76,b(.13)); ring(-.18,0,.72,b(.214),.026);
    turned(-.18,0,.66,.089,.39);
    arc(-.18,0,.841,2.83,3.53,b(.39),.027);
    arc(-.18,0,.88,2.62,3.73,b(.311),.016);
    glow(-.39,-.32,.82,.51,alpha(ice,.025));
    translate(-.18,0);rotate(angle);
    line(0,-.46,0,-.89,w(.58),.117); restore();
}

void scope() {
    veil(3396,1431,706,130,alpha(shade0,.97));
    glow(3280,1430,733,212,alpha(ice,.052));
    save(); translate(2992,867); shear(0,.055);
    poly({{11,0},{133,-82},{970,-82},{970,11}},b(.106));
    for(int i=0;i<28;i++) line(164+i*25,-62,123+i*25,-34,bg,9);
    line(72,-17,934,-17,b(.172),2);
    rect(77,520,96,42,shadow,13);
    rect(746,520,96,42,shadow,13);
    vertical(0,0,947,539,{{0,b(.24)},{.037,b(.12)},{.54,b(.08)},{.94,b(.145)},{1,shadow}},34);
    frame(4,3,939,529,b(.24),2,29);
    box(21,23,907,487,12);
    wash(50,500,717,5,{{0,b(.218)},{.46,graphite(.174)},{1,graphite(.115)}});
    frame(21,23,907,487,bg,3,12);
    for(int x : {47,522}) for(int y : {52,485}) screw(x,y,8,.07*y,b(.26));
    vertical(61,59,449,374,{{0,bg},{.7,b(.07)},{1,b(.37)}},33);
    frame(61,59,449,374,shadow,3,33);
    rect(73,70,425,341,shade0,24);
    save(); box(82,78,407,325,20); cairo_clip(cr);
    rect(82,78,407,325,b(.145));
    for(int j=0;j<63;j++) rect(82,81+5*j,407,1.3,alpha(shadow,.19));
    start(76,265); bez(93,98,106,98,315,68);to(80,67);
    wash(82,79,121,248,{{0,alpha(ice,.061)},{1,alpha(ice,0)}});
    start(98,231);bez(109,122,134,116,246,98);
    bez(129,124,125,130,98,231);fill(alpha(ice,.033));
    glow(292,217,459,265,alpha(ice,.037));
    for(int i=0;i<11;i++) line(95+38*i,86,95+38*i,393,b(.315),1.32);
    for(int i=0;i<9;i++) line(93,88+38*i,478,88+38*i,b(.315),1.32);
    for(int i=0;i<50;i++) {
        double t=i*7.6;
        line(95+t,237,95+t,243,b(.57),1.3);
        if(i<40) line(283,88+t,288,88+t,b(.57),1.3);
    }
    vector<P> wave;
    for(int i=0;i<=416;i++) {
        double t=i*TAU/201-.2;
        double s=sin(t);
        double a=89*atan(3.4*s)-12*sin(t*5)-5*cos(t*7);
        wave.push_back({79.+i,239-a});
    }
    for(int i=0;i<11;i++) line(wave,alpha(ice,.002+.003*i),35.-2.91*i);
    line(wave,ice,3.8);
    for(int i=12;i<416;i+=7) {
        auto [x,y]=wave[i];
        glow(x,y,42,53,alpha(ice,.014));
    }
    restore();
    for(int i=0;i<5;i++) {
        vertical(93+i*70,453,58,32,{{0,b(.41)},{.19,b(.31)},{.8,b(.21)},{1,bg}},6);
        line(117+i*70,467,128+i*70,467,b(.51),2);
    }
    ball(467,468,7,b(.82));
    line(81,46,487,46,b(.34),1.8);
    glow(268,336,418,262,alpha(ice,.018));
    // Scope dividers and the three test jack engravings.
    for(int j=0;j<2;j++) {
        double x=631+j*150;
        for(int k=-3;k<=3;k++)
            line(x+k*12,219-(k==0?4:0),x+k*12,225,b(.41),1.7);
        line(x-37,226,x+37,226,b(.37),1.45);
        label(x,246,j?"ms":"mV",19,b(.5),.5);
    }
    line(574,371,848,371,b(.42),1.6);
    label(616,402,"A",21,b(.62),.5);
    label(723,402,"B",21,b(.62),.5);
    label(827,402,"X",21,b(.62),.5);
    line(546,47,546,483,b(.28),2);
    knob(631,136,50,-.85); knob(781,136,50,.77);
    knob(620,309,36,-1.15); knob(725,309,36,.35); knob(828,309,36,-.8);
    for(int x : {616,723,827}) {
        dot(x,446,36,bg); turned(x,446,27,9,.78);
        dot(x,446,20,shadow); ring(x,446,14,b(.25),3);
        dot(x,446,5,b(.42));
    }
    restore();
    glow(3024,1124,611,706,alpha(ice,.018));
    glow(3403,1399,360,154,alpha(ice,.025));
    // Cable threaded over the desk to the oscilloscope input.
    for(int j=1;j<=8;j++) {
        start(3627,1470);bez(3677,1643,3021,1477,3088,1753);
        bez(3152,2026,3909,1423,3954,1831);
        stroke(alpha(shade0,.104),19+j*5);
    }
    cable({{3627,1432},{3677,1616},{3021,1450},{3088,1735},
           {3152,2008},{3909,1405},{3954,1813}},21,b(.051),b(.26));
    save();translate(3608,1346); rotate(-.23);
    horizontal(-27,-13,54,74,{{0,b(.42)},{.27,b(.24)},{.71,bg},{1,b(.26)}},5);
    for(int j=0;j<11;j++) line(-22+j*4,-6,-22+j*4,24,alpha(shadow,.77),1.7);
    rect(-26,34,52,3,b(.28));
    for(int i=0;i<5;i++) rect(-21+i,61+i*8,42-2*i,7,b(.127),3);
    restore();
}

// Projection shared by the keycaps, switch travel and case.
constexpr double hx=.668,hy=.203,vx=-.68,vy=.607;
constexpr double det=hx*vy-vx*hy, zx=-vx/det, zy=hx/det;
void keyPlane() {
    translate(1808,1076);
    cairo_matrix_t m;
    cairo_matrix_init(&m,hx,hy,vx,vy,0,0);
    cairo_transform(cr,&m);
}
// Individual sculpted keycaps on a raked keyboard.
void keyboard() {
    // The rear edge recedes towards the CRT, the space bar faces the typist.
    // Project X and Y from key pitches of (73,40) onto the work surface,
    // then project the upright depth of the case and switches separately.
    save(); keyPlane();
    save(); path({{-84,75},{420,-79},{1900,-360},{1900,650},{-620,650}},true);
    cairo_clip(cr);
    veil(650,217,1030,338,alpha(shade0,.63));
    for(int i=23;i>=1;i--) {
        double r=i*2.36;
        rect(28-r,15-r,1161+2*r,265+2*r,alpha(shade0,.19-i*.0068),23+r);
    }
    restore();
    // Sidewalls are the visible sections of a stack of parallel slices.
    for(int j=27;j>0;j--) {
        save(); translate(j*zx,j*zy);
        double value=.06+.09*pow(sin(j*.12),4);
        if(j==7||j>=23)value=.023;
        horizontal(-8,-19,1161,265,{{0,graphite(value*1.52)},{.12,b(value)},{.82,b(value*.52)},
                  {.975,b(value*.69)},{.99,b(value*1.35)},{1,b(value*.6)}},22);
        restore();
    }
    horizontal(194,249,189,3,{{0,b(.087)},{.58,b(.224)},{1,b(.081)}},1.5);
    vertical(-8,-19,1161,265,{{0,b(.32)},{.052,b(.2)},{.31,b(.15)},{.94,b(.143)},{1,b(.22)}},22);
    frame(-8,-19,1161,265,b(.34),1.7,22);
    horizontal(25,-14,1094,4,{{0,b(.3)},{.21,b(.49)},{.87,b(.29)},{1,b(.17)}},2);
    rect(14,2,1115,214,shadow,10);
    frame(14,2,1115,214,b(.095),2,10);
    frame(14,4,1115,214,b(.24),1.4,10);
    rect(18,7,1106,205,shade0,7);
    const vector<vector<double>> rows{
        {1,1,1,1,1,1,1,1,1,1,1,1,1,2},
        {1.5,1,1,1,1,1,1,1,1,1,1,1,1,1.5},
        {1.8,1,1,1,1,1,1,1,1,1,1,1,2.2},
        {2.3,1,1,1,1,1,1,1,1,1,1,2.7},
        {1.25,1.25,1.25,6,1.25,1,1,1,1}};
    // Plain caps, with a raised homing bar on the two index keys.
    for(int j=4;j>=0;j--) {
        save(); translate(1144,0); scale(-1,1);
        double x=23,y=-11+40*(4-j);
        int cap=0;
        for(double units : rows[j]) {
            double width=73*units-4, light=.278+.089*cos(x/573-1)-j*.017;
            C top=(units>1.9&&j==2)?b(.63):b(light);
            if(units!=1) top=mix(top,graphite(.212),.39);
            // A sunken switch plate and a sculpted rim. The pressed key
            // loses travel under each of the two typing digits.
            double travel=(j==1&&cap==2)||(j==2&&cap==6)?6:0;
            rect(x+1,y+16,width,36,shade0,5);
            save(); translate((16-travel)*zx,-(16-travel)*zy+18);
            for(int k=16-int(travel);k>0;k-=2) {
                save(); translate(-zx*k,zy*k);
                double m=.065+.063*(1.-k/16.);
                horizontal(x+1,y,width-2,35,{{0,b(.084)},{.08,b(m)},{.16,b(m*.74)},
                          {.86,b(m*.83)},{.94,b(m*1.63)},{1,b(.081)}},6);
                restore();
            }
            vertical(x+3,y,width-7,34,{{0,top},{.15,shade(top,.83)},{.84,shade(top,.69)},{1,top}},7);
            line(x+11,y+1,x+width-12,y+1,mix(top,ice,.18),1.7);
            // Dish across each cap, light catching the front and side lips.
            start(x+7,y+9);bez(x+16,y+25,x+width-17,y+27,x+width-7,y+7);
            to(x+width-6,y+26);bez(x+width-13,y+33,x+13,y+33,x+7,y+27);
            wash(x,y+7,x,y+30,{{0,alpha(shadow,.22)},{1,alpha(shadow,0)}});
            line(x+width-5,y+8,x+width-5,y+24,shade(top,1.08),1.5);
            if(j==2&&(cap==4||cap==7)) line(x+27,y+30,x+39,y+30,b(.55),2.1);
            restore(); cap++;
            x+=units*73;
        }
        restore();
    }
    for(int i=0;i<3;i++) rect(966+39*i,224,24,6,i==0?ice:b(.068),3);
    for(int x : {10,1131}) screw(x,227,6,.51,b(.32));
    // Small grille on the cable side and the reflected charge indicator.
    for(int k=0;k<17;k++)rect(74+9*k,222,4,14,b(.059),2);
    glow(980,229,97,42,alpha(ice,.073));
    line(75,243,1078,243,b(.31),1.7);
    glow(494,-6,1063,274,alpha(ice,.044));
    restore();
}

// Etched test coupon. Transform the board, sockets and contacts together
// while retaining the vertical relief of the chip.
void coupon() {
    veil(2358,1742,730,278,alpha(shade0,.94));
    save(); translate(2196,1618); shear(.28,.066); scale(1,.481);
    const vector<P> edge{{-238,-113},{427,-113},{498,-42},{498,367},{444,421},{-210,421},{-250,381},{-250,-101}};
    // Laminated edge and a thin exposed layer of pale copper.
    for(int y=28;y>0;y--) {
        save(); translate(0,y); poly(edge,y==13?b(.28):y>21?b(.022):b(.09-.003*y)); restore();
    }
    path(edge,true);
    wash(-183,-66,431,416,{{0,b(.14)},{.2,b(.175)},{.61,b(.1)},{1,b(.05)}});
    path(edge,true); stroke(b(.36),4.7);
    save(); path(edge,true); cairo_clip(cr);
    glow(0,0,441,490,alpha(ice,.126));
    for(int j=0;j<265;j++) {
        double y=-111+2*j;
        line(-251,y,498,y,alpha(b(.35),.023),.62);
    }
    for(int j=0;j<176;j++) {
        double x=-250+4.6*j;
        line(x,-113,x-53,421,alpha(b(.28),.039),.96);
    }
    // Real silk alignment marks in the open sections of the solder mask.
    for(auto [x,y]:vector<P>{{-175,-61},{-155,331},{159,341},{416,20}}) {
        line(x-14,y,x+14,y,b(.58),2);
        line(x,y-14,x,y+14,b(.58),2);
        ring(x,y,9,b(.48),1.5);
    }
    label(-146,397,"P1",29,graphite(.56),.5);
    label(158,-27,"U1",27,graphite(.72),.5);
    for(int i=0;i<27;i++) for(int j=0;j<19;j++)
        dot(-238+i*28,-100+j*28,1.8,b(.31));
    // Fan-out to the gold fingers and staggered via rows.
    for(int i=0;i<9;i++) {
        double x=-107+i*24,y=109+i*16;
        vector<P> net{{224,y},{x+62,y},{x,y+62},{x,399}};
        line(net,b(.039),9); line(net,b(.35),4.3);
        line(net,b(.44),1.6);
        horizontal(x-8,351,16,64,{{0,b(.36)},{.21,w(.58)},{.7,graphite(.45)},{.94,b(.67)},{1,b(.27)}},3);
        line(x-7,356,x+7,356,b(.56),2);
    }
    for(int i=0;i<10;i++) {
        double x=231+i*16, u=x+40, v=-67.-i%2*18, z=369.+i%2*20;
        line({{x,94},{x,29.-i*6},{x-30,-1.-i*6},{x-30,v}},b(.38),3.9);
        line({{x,197},{x,306.-i*6},{u,346.-i*6},{u,z}},b(.32),3.9);
        for(P p:vector<P>{{x-30,v},{u,z}}) {
            dot(p.x,p.y,9,shadow); turned(p.x,p.y,7.5,4.2,.87,p.x*.01);
        }
        double y=93+i*16;
        line(365,y,474,y,b(.41),4);
        rect(458,y-4,16,8,b(.59));
    }
    line({{-93,0},{-189,0},{-189,53}},b(.36),4);
    for(int j=0;j<4;j++) {
        double y=53+j*58;
        line(-189,y,-142,y,b(.36),4);
        dot(-142,y,6,bg); ring(-142,y,7,b(.48),3);
        if(j<3) line(-189,y,-189,y+58,b(.36),4);
    }
    for(int x : {-212,450}) for(int y : {-55,364}) {
        dot(x,y,21,shadow);
        turned(x,y,19,7,1,.25);
        ring(x,y,13,b(.26),3);
        arc(x,y+3,9,3.58,5.98,b(.45),2.2);
    }
    // A small meniscus wraps around the toe of each lead. The two knees
    // pick up the softbox above and the blue via on their left.
    veil(312,181,224,169,alpha(shade0,.67));
    for(int i=0;i<4;i++) {
        save();translate(303,165);rotate(i*PI/2);
        for(int j=0;j<10;j++) {
            double x=-72+j*16;
            double k=.64+.25*cos(.087*x+i*1.78);
            rect(x-7,-121,14,43,b(.058),4);
            vertical(x-6,-121,12,22,{{0,b(.26)},{.12,graphite(.75*k)},{.39,b(.37)},
                                     {.79,b(.46*k)},{1,bg}},4);
            vertical(x-4,-115,8,50,{{0,b(.31)},{.06,b(.79*k)},{.21,b(.46*k)},{.34,b(.21)},
                     {.48,b(.073)},{.58,graphite(.73*k)},{.7,b(.41)},{1,bg}},2);
            line(x-3,-113,x-3,-87,b(.55*k),1.6);
        }
        restore();
    }
    rect(218,79,172,172,shadow,8);
    box(213,64,172,172,8);
    wash(222,81,390,252,{{0,b(.123)},{.39,b(.039)},{1,b(.01)}});
    frame(213,64,172,172,b(.276),3,8);
    frame(219,70,160,160,b(.035),2,6);
    dot(232,84,7,b(.087)); arc(232,84,6,.22,2.54,b(.63),3.1);
    label(297,151,"C-20",34,graphite(.455),.5);
    label(297,183,"a97e",24,b(.29),.5);
    for(int i=0;i<26;i++) {
        double x=249+i*4;
        rect(x,199,1+(i*13%3),13,b(.197+.071*sin(i*11)),.5);
    }
    for(int j=0;j<4;j++) {
        double y=37+j*58;
        rect(-222,y,65,33,bg,2); frame(-222,y,65,33,b(.58),2);
        vertical(-218,y+5,57,23,{{0,b(.32)},{.42,w(.59)},{.78,b(.29)},{1,b(.19)}},3);
        rect(-204,y+5,29,23,b(.05));
        line(-202,y+9,-177,y+9,b(.37),2);
    }
    line({{47,0},{100,0},{193,93},{213,93}},ice,6);
    glow(32,3,265,281,alpha(ice,.22));
    for(auto [r,t] : vector<pair<int,double>>{{94,.33},{79,.44},{68,1},{53,.76},{41,.55}}) {
        dot(0,0,r,bg); ring(0,0,r,b(t),r==68?7:3.5);
    }
    turned(0,0,87,11,1.21,.38);
    turned(0,0,57,7,.91,.54);
    dot(0,6,31,shadow); arc(0,6,34,PI+.3,TAU-.3,b(.53),4);
    for(int i=0;i<27;i++) {
        double a=PI+.22+i*.103;
        line(35*cos(a),35*sin(a),35*cos(a),35*sin(a)+7,b(.22+.12*cos(a*4)),2);
    }
    glow(0,0,151,138,alpha(ice,.079));
    restore();restore();
    glow(2196,1618,328,88,alpha(ice,.069));
    glow(2196,1551,266,247,alpha(ice,.037));
    for(int j=0;j<16;j++) {
        double x=2133+j*8, h=83+126*pow(sin(j*.84),4);
        glow(x,1618-h*.27,22,h,alpha(ice,.006+.014*pow(cos(j*.51),4)));
    }
    save(); translate(2196,1618); shear(.28,.066); scale(1,.481);
    dot(0,0,40,shade0); ring(0,0,41,b(.5),2.4);
    for(int i=0;i<36;i++){
        double a=PI+i*(PI/35),x=38*cos(a),y=38*sin(a);
        line(x,y,x,y+15*sin(-a),b(.16+.14*cos(6*a)),3.1);
    }
    arc(0,14,37,3.7,5.74,b(.51),2.3);
    arc(0,0,38,.22,2.78,ice,4);
    restore();
}

void technician() {
    glow(2396,918,889,710,alpha(ice,.039));
    glow(2540,1367,539,157,alpha(fg,.016));
    veil(2695,1419,469,107,alpha(shade0,.83));
    horizontal(2521,1387,457,3,{{0,b(.21)},{.33,graphite(.53)},{1,b(.21)}},1.4);
    for(auto p : {P{2131.5,1248.9},P{2314,1336.9}}) {
        veil(p.x+107,p.y+5,217,82,alpha(shade0,.84));
        veil(p.x+48,p.y+7,92,34,alpha(shade0,.86));
        veil(p.x+162,p.y-21,119,44,alpha(shade0,.59));
    }
    for(auto p : {P{2082.7,1228},P{2131.5,1249},P{2180,1258},P{2265,1316},P{2314,1337},P{2363,1346}})
    {
        bool down=abs(p.x-2131.5)<2||abs(p.x-2314)<2;
        glow(p.x-6,p.y-2,36,15,alpha(ice,down?.024:.015));
        veil(p.x+3,p.y+1,down?23:30,down?8:11,alpha(shade0,down?.981:.59));
    }
    // Preserve only the portion of the bench in front of the waist.
    // The scientist writes directly into the floating-point strip.
    auto target=cairo_get_target(cr);
    int w=cairo_image_surface_get_width(target),h=cairo_image_surface_get_height(target);
    double l=1950,t=1306,r=3250,bottom=2070;
    cairo_user_to_device(cr,&l,&t); cairo_user_to_device(cr,&r,&bottom);
    int x0=max(int(floor(l)),0), y0=max(int(floor(t)),0);
    int x1=min(int(ceil(r)),w), y1=min(int(ceil(bottom)),h);
    if(x0>=x1||y0>=y1) {
        rabbit(2660,1985,1800,0,true); return;
    }
    auto front=cairo_image_surface_create(cairo_image_surface_get_format(target),x1-x0,y1-y0);
    auto copy=cairo_create(front);
    cairo_set_source_surface(copy,target,-x0,-y0); cairo_paint(copy); cairo_destroy(copy);
    rabbit(2660,1985,1800,0,true);
    save();
    veil(2497,1351,89,52,alpha(shade0,.47));
    veil(2704,1408,412,101,alpha(shade0,.59));
    veil(2705,1394,387,28,alpha(shade0,.51));
    box(1950,1387,1300,683);
    cairo_clip(cr); cairo_identity_matrix(cr);
    cairo_set_source_surface(cr,front,x0,y0); cairo_paint(cr);
    restore(); cairo_surface_destroy(front);
}
void lamp() {
    horizontal(0,0,514,1266,{{0,shadow},{.86,b(.08)},{1,bg}});
    for(int i=0;i<9;i++) for(int j=0;j<21;j++) {
        dot(24+57*i,110+55*j,6,b(.103));
        dot(24+57*i,109+55*j,6,shadow);
    }
    // Light cone from an enamel shade.
    for(int j=-10;j<=10;j++) {
        path({{306,541},{664,403},{1019,1543},{-44.+j*10,1543}},true);
        wash(446,403,781,1543,{{0,alpha(w(.74),.007)},{.27,alpha(w(.55),.0035)},{1,alpha(w(.35),0)}});
    }
    auto arm=[](P p,P q) {
        double a=atan2(q.x-p.x,p.y-q.y), d=hypot(q.x-p.x,q.y-p.y);
        save();translate(p.x,p.y);rotate(a);
        for(int x : {-25,25}) {
            horizontal(x-13,-d,26,d,{{0,bg},{.35,b(.042)},{.8,b(.107)},{1,b(.26)}});
        }
        for(P v:{P{-25,-24},P{25,-d*.59}}) {
            dot(v.x,v.y,11,bg);
            ring(v.x,v.y,8,graphite(.216),3);
            screw(v.x,v.y,5,.43,b(.21));
        }
        save(); translate(-25,-24); rotate(atan2(50.,d*.59-24));
        double length=hypot(50.,d*.59-24);
        line(0,-8,0,-length+8,shadow,12);
        for(int k=0;k<29;k++) {
            double pitch=(length-20)/29.,y=-10-k*pitch;
            start(-9,y);bez(-6,y+3,8,y+2-pitch,9,y-pitch);
            stroke(graphite(.178),4.4);
            line(-7,y,-3,y-1.4,graphite(.31),1.6);
        }
        restore(); restore();
    };
    cable({{271,1278},{365,717},{-164,788},{79,411},{246,152},{354,448},{423,277}},15,shadow,b(.114));
    arm({154,1300},{-35,578}); arm({-35,578},{389,219});
    for(P p : vector<P>{{154,1300},{-35,578},{389,219}}) {
        dot(p.x,p.y,57,shadow); ring(p.x,p.y,54,b(.136),4);
        dot(p.x,p.y,35,b(.09)); screw(p.x,p.y,18,.76,b(.21));
    }
    ellipse(159,1324,252,64,shadow); ellipse(159,1307,243,59,graphite(.082));
    oval(159,1307,243,59,graphite(.18),3);
    save(); translate(426,274); rotate(-.41);
    horizontal(-74,-50,148,122,{{0,bg},{.5,b(.041)},{.88,b(.151)},{1,b(.04)}},20);
    for(int i=0;i<4;i++)rect(-52,-24+i*14,104,6,shadow,2);
    start(-231,210); bez(-218,116,-171,50,-80,37);
    to(78,37); bez(161,48,215,120,228,210); to(-231,210);
    wash(-230,150,230,150,{{0,b(.056)},{.11,b(.026)},{.6,b(.07)},{.84,graphite(.21)},{1,b(.105)}});
    start(-214,193); bez(-198,127,-150,61,-109,56);
    bez(-147,66,-190,123,-214,193);fill(graphite(.229));
    for(int j=0;j<2;j++){
        arc(0,297,206-j*9,4.31,5.12,b(.128-j*.022),1.74);
    }
    ellipse(-1,211,234,49,shadow); oval(-1,211,234,49,graphite(.36),6);
    save(); translate(-1,211);scale(1,.19);
    box(-225,-224,450,450,225);
    radial(0,0,225,{{0,w(.73)},{.44,w(.548)},{.65,w(.356)},{.92,w(.175)},{1,w(.297)}});
    cairo_fill(cr);
    for(int i=0;i<3;i++)ring(0,0,173+19*i,w(.31-i*.027),2.8);
    arc(0,0,208,3.06,4.23,w(.48),7); restore();
    glow(-63,231,435,274,alpha(fg,.123));
    glow(-83,201,197,61,alpha(fg,.11));
    restore();
}

void tea() {
    veil(344,1564,447,134,alpha(shade0,.94));
    save();translate(369,1173);
    auto handle=[](double dx,double dy,C c,double width) {
        start(-143+dx,92+dy);bez(-370+dx,25+dy,-309+dx,267+dy,-144+dx,275+dy);stroke(c,width);
    };
    handle(0,0,shadow,57);handle(0,-3,graphite(.12),47); handle(0,3,b(.05),41);
    start(-177,0); to(-159,318); bez(-158,414,158,414,159,318); to(177,0);
    wash(-174,0,177,0,{{0,graphite(.143)},{.16,b(.046)},{.47,b(.045)},{.76,b(.168)},{.93,b(.267)},{1,b(.386)}});
    start(-152,334);bez(-135,393,127,397,152,334);stroke(b(.198),3);
    start(111,61);bez(124,59,152,49,163,33);
    to(149,289);bez(139,310,111,318,102,321);
    wash(129,36,156,316,{{0,alpha(ice,.067)},{.6,alpha(ice,.023)},{1,alpha(ice,0)}});
    start(-171,27);bez(-166,78,-153,218,-152,289);
    bez(-150,242,-150,122,-155,36);
    wash(-167,48,-148,282,{{0,alpha(fg,.015)},{1,alpha(fg,0)}});
    ellipse(0,0,178,54,b(.21)); oval(0,0,178,54,graphite(.405),6);
    ellipse(0,0,163,44,shadow); ellipse(0,12,153,31,bg);
    oval(0,14,144,25,b(.175),1.8);
    save(); scale(1,.17);
    arc(-11,75,131,3.44,4.45,w(.27),5);
    arc(-11,75,129,3.75,4.03,w(.43),6.5); restore();
    glow(-108,-2,94,19,alpha(fg,.015));
    save();scale(1,.30);arc(0,0,178,3.19,4.43,w(.49),5);restore();
    save(); scale(1,.19); arc(13,67,144,5.03,6.63,b(.47),7); restore();
    // Bent wisps over the cup.
    for(int j=0;j<3;j++) for(int k=0;k<7;k++) {
        double t=(k-3)/3.5,x=-38+41*j,h=255+65*j+21*t;
        start(x,7);
        bez(x+61+33*j+t*23,-119,x-129+24*j+18*t,-.47*h,x+89-38*j+t*56,-h);
        bez(x-85+9*j+22*t,-.41*h,x+81+41*j+8*t,-134,x,7);
        double a=(1-t*t)*.0093;
        wash(0,0,0,-h,{{0,alpha(fg,0)},{.35,alpha(fg,a)},{.66,alpha(fg,a*.43)},{1,alpha(fg,0)}});
    }
    restore();
}

// The strips on the mat came out of drawer B-11. The heads of the pins
// remain upright in screen space even when the carrier is turned.
void headers() {
    auto strip=[](double x,double y,int n,double slope) {
        save(); translate(x,y); shear(-.45,slope);
        veil(16*n,14,27*n,54,alpha(shade0,.88));
        slopedBevel(5,14,n*31-10,0,28,.36);
        for(int j=0;j<n;j++){
            double u=j*31;
            vertical(u,-19,30,38,{{0,b(.14)},{.68,bg},{.98,b(.059)},{1,b(.12)}},4);
            line(u+2,3,u+2,13,b(.23),1.8);
            vertical(u,-21,30,23,{{0,b(.29)},{.15,b(.105)},{.72,b(.077)},{1,b(.181)}},4);
            ellipse(u+15,-9,8,5,bg);
            oval(u+15,-9,7,4,graphite(.28),1.6);
            save();translate(u+15,-10); shear(.45,-slope);
            double h=53+1.6*sin(j*71.31+n);
            horizontal(-3,-h,6,h+1,{{0,b(.28)},{.32,w(.64)},{.49,b(.4)},{1,b(.09)}},1);
            rect(-2,-h,4,2.7,graphite(.81),1.2);restore();
        }
        restore();
    };
    save();translate(861,1595);shear(-.46,.128);
    veil(14,36,357,169,alpha(shade0,.88));
    // Black anti-static carrier with a bevel round the two recesses.
    vertical(-233,-78,482,186,{{0,b(.18)},{.88,bg},{.9,b(.14)},{1,shade0}},15);
    box(-237,-92,482,186,14);
    wash(-138,-135,231,96,{{0,graphite(.168)},{.6,b(.082)},{1,b(.062)}});
    frame(-237,-92,482,186,b(.241),2.1,14);
    frame(-231,-86,470,174,b(.095),1.6,9);
    for(int k=0;k<2;k++) {
        int y=-46+79*k;
        vertical(-212,y-28,312,64,{{0,shade0},{.4,bg},{1,b(.071)}},5);
        frame(-212,y-28,312,64,b(.157),1.6,5);
        for(int i=0;i<21;i++){
            double u=-206+i*15;
            line(u,y-24,u,y+24,b(.037),1.8);
        }
    }
    rect(116,-67,104,57,bg,2);
    rect(115,-70,104,56,graphite(.32),3);
    label(166,-34,"B-11",27,bg,.5);
    for(int j=0;j<8;j++)line(123,6+j*8,210,6+j*8,b(.041),4);
    restore();
    strip(692,1526,9,.128);
    strip(664,1607,6,.128);
    strip(1103,1768,5,-.24);
}

// A page of layout studies, a technical pencil and slotted tweezers at the
// near edge. Keep the markings well below the brightness of the scope.
void tools() {
    veil(439,2070,901,268,alpha(shade0,.81));
    save();translate(400,1839);shear(-.75,.172);
    rect(-681,-15,1272,641,shadow,22);
    frame(-681,-15,1272,641,b(.164),3,22);
    for(int i=5;i>=0;i--) {
        save();translate(-i*3.7,-i*3);
        horizontal(-638,-5,1198,482,{{0,graphite(.16)},{.48,graphite(.25)},{.55,graphite(.18)},
                   {.58,graphite(.247)},{1,graphite(.16)}},14);
        frame(-638,-5,1198,482,graphite(.084),2.4,14);
        restore();
    }
    for(int k=0;k<12;k++) {
        double y=28+38*k;
        line(-50,y,43,y,bg,12);
        line(-48,y-2,41,y-2,graphite(.367),4);
    }
    for(int i=0;i<9;i++) line(-553,22+i*38,-96,22+i*38,graphite(.148),2);
    for(int j=0;j<7;j++) {
        double x=95+j*34;
        line({{x,291},{x,110.+13*j},{x+78,32.+13*j},{419.+(j%2)*22,32.+13*j}},b(.079),3.1);
        dot(419+(j%2)*22,32+13*j,7,b(.085));
    }
    frame(76,12,399,294,b(.137),2,9);
    restore();
    // Pencil, balanced on the right corner of the book.
    save();translate(1157,1854);rotate(-.28);
    veil(-405,29,565,79,alpha(shade0,.93));
    for(int j=0;j<10;j++) {
        save();translate(-3,11+j*1.4);
        line(-739,0,-112,0,alpha(shadow,.18),44+j*2);
        poly({{-113,-23},{-10,-4},{-10,4},{-113,23}},alpha(shadow,.18));
        restore();
    }
    line(-89,0,-4,0,b(.24),8);
    path({{-167,-19},{-103,-19},{-31,-5},{-31,5},{-103,19},{-167,19}},true);
    wash(0,-19,0,19,{{0,b(.39)},{.28,b(.251)},{.9,b(.067)},{1,b(.21)}});
    vertical(-745,-23,597,46,{{0,b(.22)},{.21,b(.127)},{.62,b(.051)},{1,b(.172)}},7);
    vertical(-279,-23,129,46,{{0,b(.4)},{.29,b(.286)},{.61,b(.106)},{1,b(.212)}},4);
    for(int j=0;j<12;j++) line(-273+10*j,-20,-273+10*j,19,b(.056),3);
    rect(-693,-22,19,44,graphite(.23),3);
    line(-681,-19,-507,-21,graphite(.41),8); dot(-504,-20,7,graphite(.24));
    restore();

    save();translate(2790,1882);rotate(.214);
    veil(436,57,731,133,alpha(shade0,.93));
    for(int j : {-1,1}) {
        save(); scale(1,j);
        start(0,53);to(141,32); to(664,-5); bez(715,-6,718,17,666,20);
        to(177,59);to(142,53);to(3,58);
        wash(0,55,621,0,{{0,b(.31)},{.36,b(.16)},{.67,b(.26)},{1,b(.084)}});
        line(1,54,140,33,b(.345),1.5);
        line(155,31,203,28,b(.34),1.8);
        line(461,10,531,5,b(.28),1.7);
        for(int k=0;k<20;k++) {
            double x=223+k*11,y=43-.071*(x-223);
            line(x,y-11,x,y+6,b(.067),3.5);
        }
        restore();
    }
    restore();
    for(auto [x,y] : vector<P>{{1708,1913},{1787,1883},{1831,1932}}) {
        veil(x-6,y+22,92,33,alpha(shade0,.93));
        ellipse(x,y+14,31,18,b(.071));
        save(); translate(x,y);scale(1,.58);
        screw(0,0,26,x*.184,b(.237));restore();
    }
}

} // namespace workbench

void scene() {
    using namespace workbench;
    night();
    table();
    lamp();
    drawers();
    // A cable loop emerges from under the left side of the CRT.
    for(int i=1;i<=12;i++) {
        start(739,1178); bez(608,1301,899,1449,1333,1338);
        bez(1552,1282,1644,1412,1872,1325);
        stroke(alpha(shadow,.101),17+3*i);
    }
    cable({{739,1166},{608,1289},{899,1437},{1333,1326},
           {1552,1270},{1644,1400},{1872,1313}},18,bg,b(.177));
    save();translate(1868,1314);rotate(-.324);
    vertical(-73,-16,92,32,{{0,b(.29)},{.35,b(.12)},{.81,bg},{1,b(.11)}},6);
    for(int i=0;i<5;i++)line(-82+i*7,-9,-82+i*7,8,b(.09),4.1);
    restore();
    terminal();
    glow(502,480,283,435,alpha(fg,.026));
    keyboard();
    scope();
    // Scatter the blue in front of the screen and catch a cool rim on the cup.
    glow(1336,801,1500,1238,alpha(ice,.016));
    tea();
    glow(674,1300,410,490,alpha(ice,.013));
    technician();
    headers();
    save(); translate(-586,-9);
    coupon(); restore();
    workbench::tools();
}
