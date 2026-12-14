// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Top view. The last route on the board is the tangent of the leap.
namespace via {
constexpr double cx=2340,cy=1096;
const C black=shade(bg,.37), steel=mix(bg,ice,.32),silk=mix(bg,fg,.52);
P polar(double r,double a) {return {r*cos(a),r*sin(a)};}
void pad(double x,double y,double r,bool pin=false) {
    dot(x,y,r+11,bg);
    ring(x,y,r+10,shade(steel,.49),1.7);
    linear(x-r,y-r,x+r,y+r,{{0,steel},{.33,mix(ice,fg,.31)},{.38,steel},{.77,shade(steel,.51)},{1,ice}});
    disc(x,y,r,r);cairo_fill(cr);
    if(pin){dot(x,y,r*.6,steel);dot(x,y,r*.33,panel);return;}
    dot(x,y,r*.66,black);
    arc(x,y,r*.6,.34,PI-.52,steel,2.8);
}
void pcb(){
    radial(2260,1140,2700,{{0,mix(bg,ice,.22)},{.45,panel},{.77,bg},{1,DARKER_BACKGROUND}});
    cairo_paint(cr);
    for(int x=0;x<3880;x+=94)line(x,0,x,2160,alpha(steel,.10),1.3);
    for(int y=0;y<2200;y+=94)line(0,y,3840,y,alpha(steel,.10),1.3);
    for(int i=0;i<20;i++)for(int j=0;j<12;j++){
        double x=i*188+94,y=j*188+94;
        if(hypot(x-cx,y-cy)>1135)dot(x,y,3.5,shade(steel,.55));
    }
    // Mask clearances, copper and fine silk edges on each bundle.
    auto bus=[&](P a,double run,double dy,int count,double pitch,double end,int layer,bool through){
        for(int step:{0,1})for(int j=0;j<count;j++){
            double h=j*pitch,k=run-copysign(.4142,dy)*h;
            double u=a.x+k+abs(dy),v=a.y+dy+h;
            P p{end-(through?0:(j%2)*48),v};
            vector<P> route={{a.x,a.y+h},{a.x+k,a.y+h},{u,v},p};
            if(step==0)line(route,shade(bg,.84),pitch*.93);
            else{
                save();translate(0,3.2);line(route,shade(steel,.34),7.1);restore();
                line(route,layer==1?shade(steel,.87):shade(steel,.60),layer==1?6:4.5);
                save();translate(0,-1.8);line(route,alpha(ice,.059),1.26);restore();
                if(!through)pad(p.x,p.y,pitch*.47);
            }
        }
    };
    bus({-80,315},530,294,6,37,1098,1,false);
    bus({-80,203},1050,405,3,28,1700,0,true);
    bus({-100,1794},216,-203,4,36,1650,1,true);
    bus({-100,2041},1296,-245,4,31,1950,0,true);
    bus({-80,891},340,-78,3,31,546,0,false);
    bus({-80,1398},268,0,3,29,596,0,false);
    bus({-80,1034},580,-91,3,31,1480,1,true);
    bus({-80,1232},1025,-98,5,34,1590,0,true);
    save();translate(3840,0);scale(-1,1);
    bus({-80,417},358,221,5,40,968,1,true);
    bus({-80,720},241,138,3,35,450,0,false);
    bus({-80,1617},290,-222,6,42,977,1,true);
    bus({-100,1967},586,-390,3,35,1180,0,true);
    for(int i=0;i<5;i++){
        double y=1024+i*64;
        line(-40,y,530,y,steel,6);
        rect(176,y-20,154,40,bg,4);
        rect(184,y-14,37,28,steel,2);rect(285,y-14,37,28,steel,2);
        rect(201,y-16,100,32,DARKER_BACKGROUND,4);
        frame(178,y-20,150,40,shade(silk,.58),1.5,2);
        rect(201,y-16,19,32,shade(steel,.9));rect(282,y-16,19,32,shade(steel,.9));
    }
    restore();
    // A few plated resistor pads in the spaces between the fanouts.
    auto land=[](double x,double y,double w,double h){
        frame(x-10,y-10,w+20,h+20,shade(silk,.67),2.2,4);
        rect(x,y,w,h,shade(steel,.42),4);
        for(double side:{0.,w-28}){
            linear(x+side,y,x+side+23,y+h,{{0,steel},{.47,mix(steel,ice,.43)},{.91,steel},{1,panel}});
            box(x+side,y,28,h,3);cairo_fill(cr);
            line(x+side+3,y+h-2,x+side+25,y+h-2,alpha(ice,.14),1.6);
            line(x+side+4,y+5,x+side+24,y+5,alpha(ice,.27),1.5);
        }
    };
    for(int i=0;i<3;i++){
        land(122+i*158,102,92,48);
        land(66+i*132,599,92,48);
        line(80+i*132,647,80+i*132,711,steel,5);
        pad(80+i*132,711,16);
    }
    for(int i=0;i<4;i++)land(700+i*158,857,90,42);
    for(int i=0;i<3;i++)land(3157+i*128,167,70,42);
    line({{1166,1435},{1265,1435},{1354,1524},{1614,1524}},steel,6);
    line({{818,1454},{818,1509},{860,1551},{1700,1551}},steel,6);
    line({{0,1560},{574,1560},{668,1466},{668,1426}},steel,5);
    pad(668,1426,21);
    for(int k=0;k<3;k++) {
        double x=177+k*93,y=1953;
        pad(x,y,23);
    }
    // A short etched ledger lies in the quiet space between two buses.
    save();translate(523,1774);
    rect(-42,-10,592,252,bg,10);
    line({{-31,45},{-31,28},{-4,1},{522,1}},shade(steel,.72),2);
    line({{-30,225},{513,225},{540,198},{540,174}},shade(steel,.72),2);
    label(0,49,"id     sha256        src    ok",26,mix(steel,ice,.45));
    line(0,68,498,68,steel,1.5);
    for(int j=0;j<3;j++){
        double y=110+j*42;
        label(0,y,vector<string>{"017    351a0892      a6","018    94d7e680      a6","019    a5440b35      a7"}[j],27,silk);
        line(268,y-9,309,y-9,steel,2);
        line({{301,y-16},{310,y-9},{301,y-2}},steel,2);
        line({{454,y-10},{461,y-3},{475,y-19}},mix(ice,steel,.45),3.3);
    }
    restore();
    // Packet light running up to the diving board.
    vector<P> live={{-90,1164},{842,1164},{944,1062},{1450,1062}};
    line(live,black,49);line(live,shade(ice,.59),15);line(live,ice,5);
    glow(669,1164,912,95,alpha(ice,.042));
    glow(1173,1062,383,103,alpha(ice,.048));
    
    for(P p:vector<P>{{1137,1435},{820,398},{3702,325},{3750,2009},{818,1454}}){
        pad(p.x,p.y,36,true);ring(p.x,p.y,57,steel,2);
    }
}

void plate(){
    // A continuous turned-metal highlight. The two families of lights are
    // reflected along the cylindrical wall and across the rolling bevel.
    auto surface=cairo_get_target(cr);
    cairo_surface_flush(surface);
    int W=cairo_image_surface_get_width(surface),H=cairo_image_surface_get_height(surface);
    auto ptr=(float*)cairo_image_surface_get_data(surface);
    int pitch=cairo_image_surface_get_stride(surface)/sizeof(float);
    cairo_matrix_t m;cairo_get_matrix(cr,&m);
    auto lin=[](C c){return array<double,3>{decode(c.r),decode(c.g),decode(c.b)};};
    auto blue=lin(ice),warm=lin(mix(ORANGE,fg,.18)),metal=lin(mix(ice,fg,.44)),base=lin(bg);
    #pragma omp parallel for
    for(int y=0;y<H;y++){
        double v=(y+.5-m.y0)/m.yy;
        if(abs(v)>970)continue;
        for(int x=0;x<W;x++){
            double u=(x+.5-m.x0)/m.xx,r=hypot(u,v);
            if(r>970)continue;
            r=max(.001,r);
            auto p=ptr+y*pitch+4*x;
            double a=u/r,b=v/r;
            auto glint=[&](double dx,double dy,double size){
                double q=(a*dx+b*dy)*size;
                return 1./(1+q*q);
            };
            double sheen=.6*glint(.56,.83,2.1)+.3*glint(.56,.83,12)+.25*glint(-.91,.41,7);
            double edge=glint(-.46,.89,22)*.6+glint(.4,.92,15)*.34;
            double rim=0,amber=0,light=0;
            if(r>=824){
                double t=(r-824)/146;
                double curve=.1+.77*abs(2*t-1);
                double facing=1.0+.16*cos((t+.13)*TAU);
                double brushed=.99+.025*sin(r*2.3)+.018*sin(r*4.916);
                double reflect=(.039+1.12*sheen+edge)*brushed*facing;
                if(t<.132)reflect*=.34+.37*sin(t*TAU*6);
                else if(t>.937)reflect*=.65+.53*sin(t*TAU*8);
                else reflect*=.18+.43*curve;
                // Lathe cut. The narrow channels each have a polished
                // lip and dark recessed foot, with a wider chamfer at
                // the join between the plated bore and the contact.
                double chase=0;
                for(double radius:{861.,865.,878.,936.,953.}){
                    double d=(r-radius);
                    chase+=model::gauss((d+1.43)*1.21)-.85*model::gauss(d*.84);
                }
                double bounce=model::gauss((t-.154)*50)*(.045+.51*sheen)
                             +model::gauss((t-.91)*100)*.31*sheen;
                amber=reflect*(.83+.48*chase);
                rim=reflect*(.19+.16*chase)+bounce;
            }else{
                double z=log(824/r);
                double pitch=fmod(z,.335);
                double f=pitch/.335;
                double reflect=.035+.6*f*f*f;
                double fall=exp(-z*1.86);
                double glow=exp(-pitch*56)+.32*exp(-(0.335-pitch)*39);
                rim=(.012+sheen*.26+edge*.24)*fall*reflect;
                light=(.002+.095*glow)*fall+.001+.003*sheen;
                amber=fall*.017*sheen;
                // Diffuse bounce drops off between the rings. Reflect
                // the line lights on the narrow radial return faces.
                double lobe=.15+.6*sheen+.25*edge;
                double axis=atan2(b,a)*60;
                double trough=pow(abs(cos(axis-.3*PI)),12);
                double facet=.13*model::gauss((f-.17)/.053)+.75*model::gauss((f-.887)/.038);
                double pool=exp(-3*f)*(1-sin(f*PI));
                double focus=model::gauss(12*(b-a*.54-.46))+.34*model::gauss(19*(a+b*.35-.32));
                light+=fall*(lobe*.17*pool+(.092*focus+.033*trough)*(.18+.53*f));
                rim+=fall*lobe*(.097*facet+.028*trough+.14*model::gauss((f-.918)*193));
                // The figure interrupts the reflection on the upper-left wall.
                double eclipse=.84*model::gauss((u+416)/261)*model::gauss((v+374)/226);
                rim*=1-eclipse;light*=1-.83*eclipse;
            }
            for(int i=0;i<3;i++)p[i]=max(0.,base[i]+metal[i]*rim+warm[i]*amber+blue[i]*light);
        }
    }
    cairo_surface_mark_dirty(surface);
}
void assembly(){
    translate(cx,cy);
    dot(0,0,1010,black);
    ring(0,0,1008,steel,2.4);
    ring(0,0,987,panel,13);
    ring(0,0,975,shade(steel,.71),4);
    plate();
    glow(-847,-203,397,426,alpha(ice,.055));
    glow(799,240,322,387,alpha(ice,.052));
    ring(0,0,970,black,3.4);ring(0,0,964,alpha(fg,.31),1.5);
    ring(0,0,948,alpha(black,.75),3.2);
    ring(0,0,940,alpha(black,.57),1.5);
    ring(0,0,852,alpha(black,.72),5);ring(0,0,846,alpha(fg,.48),2);
    ring(0,0,832,black,10);
    for(int n=0;n<24;n++){
        double a=n*TAU/24;
        save();rotate(a);
        if(n%3==1){
            ring(894,0,24,alpha(black,.80),2.8);
            dot(894,0,17,bg);arc(894,0,16,.2,PI-.5,silk,2.5);
            dot(894,0,9,black);
            for(int k=0;k<6;++k){
                double u=TAU*k/6;
                line({polar(11,u)+P{894,0},polar(11,u+PI/3)+P{894,0}},alpha(k<3?ice:bg,.33),2.5);
            }
            arc(894,0,26,PI*1.07,PI*1.93,alpha(fg,.43),1.75);
        }else{
            arc(0,0,892,-.095,.095,alpha(black,.52),14);
            arc(0,0,892,-.095,.095,alpha(ice,.38),3);
            for(int i=-4;i<=4;i++){
                save();rotate(i*.021);
                line(911,0,919+(i%4==0?12:1),0,alpha(black,.83),2.7);
                restore();
            }
        }
        line(856,112.68,933,122.8,alpha(black,.68),2.3);restore();
    }
    for(int n=0;n<8;n++){
        double a=n*PI/4+PI/8;
        arc(0,0,1027,a-.255,a+.255,shade(silk,.66),2.2);
        save();rotate(a);
        if(n==0||n==3||n==4||n==7){restore();continue;}
        for(int i=-3;i<=3;i++) {
            save();rotate(i*.045);pad(1069,0,14,i==0);restore();
        }
        restore();
    }
    mt19937 rng(765);
    auto r=[&](){return rng()/4294967296.;};
    for(int n=0;n<9;n++){
        double z=exp(-n*.335),R=z*824,t=exp(-.335);
        int pitch=n<3?120:72;
        for(int i=0;i<pitch;i++){
            double a=(i+.3)*TAU/pitch;
            P p=polar(R*.986,a),q=polar(R*t*1.008,a);
            line({p,q},alpha(black,.55),3.4*z);
            line({polar(R*.977,a+.004),polar(R*t*1.01,a+.004)},alpha(ice,.068*z),1.25*z);
            if((i+n)%12==4){
                save();rotate(a+.021);
                dot(.897*R,0,8.5*z,alpha(ice,.18*z));
                dot(.897*R,0,7*z,alpha(bg,.9));
                dot(.897*R-2*z,-1.4*z,4*z,alpha(ice,.12*z));
                for(int j=0;j<3;j++)rect(R*.809+9*j*z,-3.5*z,4.25*z,7*z,alpha(ice,(.54-.12*j)*z));
                restore();
            }
            if(i%3==0){
                arc(0,0,R*.952,a+.005,a+TAU/pitch*.9,alpha(ice,.09*z),7*z);
                line({polar(R*.948,a+.008),polar(R*.77,a+.008)},alpha(ice,.14*z),1.5*z);
            }
            if(r()<.25)line({polar(R*.93,a),polar(R*.88,a)},alpha(ice,.4*z),2*z);
        }
        ring(0,0,R,alpha(black,.89),33*z);
        ring(0,0,R-15*z,alpha(ice,.54*z),1.9*z);
        ring(0,0,R,alpha(ice,.14*z),14*z);
        ring(0,0,R,alpha(ice,.65*z+.23),6*z);
        ring(0,0,R+9*z,alpha(ice,.26*z),1.2*z);
        ring(0,0,R*.973,alpha(ice,.23*z),1.15*z);
        ring(0,0,R*1.022,alpha(black,.68),7*z);
        for(int k=0;k<10;k++){
            double a=TAU*(k+.09)/10+.08*n;
            arc(0,0,R*1.012,a,a+.27,alpha(steel,.70),5*z);
            arc(0,0,R*1.012,a,a+.071,alpha(ice,.58*z),3*z);
            for(int m=0;m<5;m++){
                double b=a+.389+.022*m;
                line({polar(R*.957,b),polar(R*.87,b)},alpha(black,.73),10*z);
                line({polar(R*.945,b+.004),polar(R*.88,b+.004)},alpha(ice,.195*z),1.33*z);
                dot(R*.879*cos(b),R*.879*sin(b),3*z,alpha(ice,(.068+.047*(m%2))*z));
            }
        }
        for(int j=0;j<12;j++) {
            double a=(j+.12)*PI/6;
            arc(0,0,R,a,a+.12,alpha(fg,.71*z),3*z);
            for(int k=0;k<9;k++) {
                double b=a+.012*k;
                line({polar(R*.97,b),polar(R*.98,b)},alpha(ice,.49*z),2.9*z);
            }
        }
    }
    // Cold inner illumination rising through suspended flecks of data.
    for(int i=0;i<37;i++){
        save();
        rotate(r()*TAU);
        double w=7+60*r(),L=380+r()*417;
        linear(70,0,L,0,{{0,alpha(ice,.055)},{1,alpha(ice,0)}});
        path({{24,0},{L,-w},{L,w}},true);cairo_fill(cr);
        restore();
    }
    glow(0,0,980,980,alpha(ice,.078));
    glow(0,0,542,542,alpha(ice,.43));
    glow(0,0,245,245,alpha(mix(ice,fg,.55),.95));
    glow(0,0,117,117,alpha(fg,.65));
    for(int i=0;i<104;i++){
        double a=TAU*r(),R=145+646*r(),s=1+r()*3;
        P p=polar(R,a);
        if(i%3==1)line({p,polar(R+s*3,a)},alpha(ice,.57),1.6);
        else dot(p.x,p.y,s*.64,alpha(fg,.85));
        glow(p.x,p.y,s*9,s*9,alpha(ice,.132));
    }
    // One hopping arc that leaves the trace on the left. Dash spacing
    // increases as the figure gathers speed.
    for(int j=0;j<3;j++){
        for(int i=0;i<41;i++){
            double t=r(),x=-1009+t*452,y=-34-432*(1.-pow(1-t,2.45))+61*t*t*t*t;
            double spread=16+t*83;
            if(j==0)spread*=.09;
            x+=spread*(r()-.5);y+=spread*(r()-.5);
            double d=1+r()*2.6;
            if(j==0)glow(x,y,101,101,alpha(ice,.024));
            if(j>=2&&i%2)continue;
            dot(x,y,d,alpha(j==0?fg:ice,.67));glow(x,y,16,16,alpha(ice,.31));
        }
    }
    glow(-440,-350,445,461,alpha(ice,.051));
    rabbit(-440,-200,690,1.99);
}
}
void scene(){
    via::pcb();via::assembly();
}
