// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A helical index. The distance between leaves decreases geometrically
// towards the light. Each letter has its own tangent, in reading order on
// both the lower and upper walls.
namespace descent {
constexpr double ox=1330,oy=1220;
P polar(double r,double a){return {cos(a)*r,sin(a)*r};}
double twist(double r){return .44*log(r/1100.);}
P tube(double r,double a){return polar(r,a+twist(r));}
vector<P> track(double a,double r1,double r2){
    vector<P> pts;
    int n=2+int(25*abs(log(r1/r2)));
    for(int i=0;i<=n;i++)pts.push_back(tube(exp(lerp(log(r1),log(r2),double(i)/n)),a));
    return pts;
}
void stream(double a,double r1,double r2,C c,double w){
    line(track(a,r1,r2),c,w);
}
void light(double a,double r1,double r2,double w,double intensity){
    auto p=tube(r1,a),q=tube(r2,a);
    linear(p.x,p.y,q.x,q.y,{{0,alpha(ice,0)},{.9,alpha(ice,intensity*.74)},{1,alpha(fg,intensity)}});
    path(track(a,r1,r2));
    cairo_set_line_width(cr,w);cairo_stroke(cr);
    glow(q.x,q.y,w*23,w*23,alpha(ice,intensity*.186));
    dot(q.x,q.y,w*1.22,alpha(ice,intensity));
}
string number(unsigned j,int width,bool hex=false){
    char digits[20];snprintf(digits,sizeof digits,hex?"%0*x":"%0*u",width,j);return digits;
}
void letters(string s,double a,double radius,int dir,C colour,double em){
    double tangent=a;
    for(char ch:s){
        auto p=polar(radius,tangent);
        if(ch!=' ' && p.x+ox>-95 && p.x+ox<3935 && p.y+oy>-95 && p.y+oy<2255){
            save();
            translate(p.x,p.y);rotate(tangent+dir*PI/2);
            label(0,em*radius*.36,string(1,ch),em*radius,colour,.5);
            restore();
        }
        tangent+=dir*em*.624;
    }
}
void arrow(double a,double r,double dir,C c){
    save();rotate(a);translate(r,0);rotate(dir*PI/2);
    double d=r*.016;
    line(-d,0,d,0,c,.095*d);
    line({{d*.42,-d*.44},{d,0},{d*.42,d*.44}},c,.095*d);
    restore();
}
// The wall is a logarithmic helix. Parameterise by the camera ray
// around the bore and its axial depth, then shade a bank of recessed
// glass panels. Reflections and the bands of fog use the same depth.
void facets(){
    auto s=cairo_get_target(cr);
    cairo_surface_flush(s);
    int w=cairo_image_surface_get_width(s),h=cairo_image_surface_get_height(s);
    auto dst=(float*)cairo_image_surface_get_data(s);
    int stride=cairo_image_surface_get_stride(s)/sizeof(float);
    cairo_matrix_t m;cairo_get_matrix(cr,&m);
    using model::gauss;
    const auto blue=model::cold;
    #pragma omp parallel for
    for(int y=0;y<h;y++){
        double v=(y+.5-m.y0)/m.yy;
        for(int x=0;x<w;x++){
            double u=(x+.5-m.x0)/m.xx,r=hypot(u,v);
            if(r<105)continue;
            double z=log(r/1100.),az=atan2(v,u);
            double a=remainder(az+.21-.44*z,PI/4);
            double d=PI/8-abs(a),side=a>0?1:-1;
            double vis=model::smooth(105,632,r)*model::smooth(3280,1280,r);
            double luminous=.42+.27*sin(3*az+z)+.27*cos(az*2-.73);
            double foot=gauss((d-.047)*221);
            double lip=gauss((d-.0505)*1140);
            double core=gauss((d-.033)*556);
            double reflected=gauss((d-.088)*16)*.0095
                            +gauss((d-.069+.018*sin(2*az+.7*z))*115)*.006;
            double plate=gauss((a+.175*sin(az+z)+.02*z)*12);
            double glint=gauss((a-.31+.021*sin(2*az))*120);
            double grazing=.5+.5*sin(5*az-3*z);
            double fog=pow(1100/(r+670),3.2)*(.007*plate+.011*grazing*gauss(5*a));
            double ray=(.002+.012*pow(grazing,3))*gauss((az+.8*side-.18*z)*19);
            double strength=vis*(luminous*(reflected+glint*.007+.18*lip+.064*core+.004*plate)+ray+fog);
            auto p=dst+y*stride+4*x;
            double ambient=1-.56*foot-.28*gauss(d*18);
            p[0]=p[0]*ambient+strength*blue.x;
            p[1]=p[1]*ambient+strength*blue.y;
            p[2]=p[2]*ambient+strength*blue.z;
        }
    }
    cairo_surface_mark_dirty(s);
}
void ledger(int column,double centre,double width,double phase,double ev){
    mt19937 gen(2853+column);
    auto random=[&](){return gen()/4294967296.;};
    C stone=mix(bg,ice,.21);
    double delta=width*.5;
    // The darkest spans are empty chapters, with just the index running on.
    for(int i=-25;i<19;i++){
        double R=1140*exp((i+phase)*.086);
        double a=centre+twist(R);
        double lit=ev*(.53+random()*.47)*clamp((R-220)/473.,.1,1.);
        bool header=(i+28)%7==0;
        if((i+28)%7==6 || (column==0 && R>745&&R<1740))continue;
        bool focus=header||(i+column*3)%11==0;
        if(focus){
            save();cairo_set_line_cap(cr,CAIRO_LINE_CAP_BUTT);
            arc(0,0,R,a-delta,a+delta,alpha(ice,lit*.027),.072*R);
            arc(0,0,R*1.036,a-delta+.016,a+delta+.016,alpha(ice,lit*.19),1.25);restore();
        }
        arc(0,0,R*.965,a-delta-.015,a+delta-.015,alpha(ice,.039*lit),1.35);
        double em=width/23.6;
        int dir=sin(a)<0?1:-1;
        double start=a-dir*delta*.925;
        C pale=mix(bg,ice,.30+lit*(focus?.65:.48));
        C warm=mix(bg,fg,.23+.54*lit);
        C quiet=mix(bg,ice,.22+.39*lit);
        if(R*em>20 && R>410){
            double advance=dir*em*.624;
            letters(header?"id":number(161+column*56-i,3),start,R,dir,pale,em);
            letters(header?"sha256":number(gen(),8,true),start+advance*5,R,dir,focus?pale:quiet,em);
            letters(header?"value":number(1+gen()%7,1)+"."+number(gen()%1000,3),start+advance*15,R,dir,header?pale:warm,em);
            arrow(start+advance*22,R,dir,pale);
            letters(header?"src":"s"+number(1+gen()%23,2),start+advance*25,R,dir,pale,em);
            if(i%4!=1){
                for(int k=0;k<6;k++){
                    double b=start+advance*(29+k*.8);
                    double height=.003+.009*random();
                    line({polar(R*(1-height),b),polar(R*(1+height),b)},random()<.2?pale:stone,em*R*.162);
                }
            }
        }else{
            // At the far end letters resolve into groups of record marks.
            double u=0;
            for(double p:{.12,.32,.19,.12,.09}){
                arc(0,0,R,a-delta+u*width,a-delta+(u+p*.82)*width,
                    alpha(ice,lit*(.05+.26*random())),max(1.,R*.009));
                u+=p+.036;
            }
        }
    }
    for(double side:{-1.,1.}){
        stream(centre+side*delta,122,3290,alpha(ice,.09*ev),2.2);
        stream(centre+side*(delta+.009),122,3290,alpha(ice,.018*ev),4);
    }
}
}
void scene(){
    using namespace descent;
    save();translate(ox,oy);
    radial(0,0,2430,{{0,mix(bg,ice,.39)},{.19,mix(bg,ice,.15)},{.42,bg},{1,DARKER_BACKGROUND}});
    cairo_paint(cr);
    facets();
    mt19937 gen(251);
    auto rng=[&](){return gen()/4294967296.;};
    for(int i=0;i<137;i++){
        double a=rng()*TAU;
        stream(a,112,3300,alpha(ice,.003+rng()*.015),1.2+rng()*2.3);
    }
    for(int i=0;i<22;i++) {
        double a=TAU*rng();
        vector<P> shape=track(a,69,3100);
        auto edge=track(a+.035+.152*rng(),3100,69);
        shape.insert(shape.end(),edge.begin(),edge.end());poly(shape,alpha(ice,.0025*rng()));
    }
    for(int i=0;i<8;i++){
        double a=i*PI/4-.21;
        ledger(i,a,.68,rng(),array<double,8>{.60,.85,.47,.63,.66,.44,.54,.90}[i]);
        double edge=a+.392;
        for(auto sign:{-1.,1.}){
            auto sector=[&](double b,double lift){
                auto pts=track(edge+sign*.042,105,2940);
                auto back=track(edge+sign*b,2940,105);
                pts.insert(pts.end(),back.begin(),back.end());
                radial(0,0,2100,{{0,alpha(ice,.01)},{.32,alpha(ice,lift)},{1,alpha(ice,0)}});
                path(pts,true);cairo_fill(cr);
            };
            sector(.274,.0026);
            sector(.158,.0023);
        }
        stream(edge,116,3300,alpha(ice,.038),6);
        for(int j=-22;j<=13;j++){
            double r=1140*exp((j+.17*i)*.086);
            if(r<280)continue;
            double near=model::smooth(280,840,r),width=near*(.05+.087*pow(sin(j+1.7*i),2));
            // A recessed rail carries a copper return and paired pins
            // on each face. Occlusion behind the metal gives it relief.
            for(int sign:{-1,1}){
                double a=edge+sign*.04325;
                stream(a,r,r*1.067,alpha(bg,.64),r*.009);
                stream(a,r,r*1.064,alpha(ice,width),r*.004);
                if((j+2*i)%3==0){
                    P p=tube(r*1.017,a);
                    if(p.x+ox>2330&&p.x+ox<2670&&p.y+oy>440&&p.y+oy<732)continue;
                    dot(p.x,p.y,.0059*r,alpha(ice,width+.09*near));
                    dot(p.x,p.y,.0045*r,bg);
                    arc(p.x,p.y,.0035*r,.67,2.68,alpha(ice,.39*near),r*.0015);
                }
            }
        }
        auto beam=track(edge-.034,128,2330);
        auto right=track(edge+.034,2330,128);
        beam.insert(beam.end(),right.begin(),right.end());poly(beam,alpha(bg,.52));
        for(int j=0;j<20;j++){
            double b=edge+(rng()-.5)*.055;
            double q=150+2560*pow(rng(),2);
            light(b,q*1.29,q,1+rng()*2,.13+rng()*.63);
        }
    }
    for(int i=0;i<57;i++){
        double a=TAU*rng(),R=161+rng()*413;
        light(a,R*1.12,R,1.4+2*rng(),.38);
    }
    // Tilted annulus just before the distant whiteout.
    for(double r:{112.,147.,198.,206.,241.,294.}){
        ring(0,0,r,alpha(ice,.18),2.5);
    }
    glow(0,0,1180,1190,alpha(ice,.086));
    glow(0,0,683,624,alpha(ice,.63));
    glow(0,0,320,280,alpha(ice,.94));
    glow(0,0,197,207,alpha(fg,.95));
    restore();
    radial(2430,974,787,{{0,alpha(bg,.98)},{.41,alpha(bg,.94)},{.79,alpha(bg,.3)},{1,alpha(bg,0)}});
    cairo_paint(cr);
    glow(2343,1190,790,810,alpha(ice,.058));
    for(int i=0;i<99;i++){
        double t=.039+.961*rng(),x=2086+t*944,y=936-256*sin(5*t)-520*t;
        double k=sin(t*1.57);
        x+=k*(rng()-.5)*360;y+=k*(rng()-.5)*320;
        if(x>2320 && x<2680)continue;
        double s=1+rng()*2.8;
        glow(x,y,11*s,11*s,alpha(ice,.035+.118*rng()));
        dot(x,y,s,alpha(ice,.75));
    }
    // Shade the receding rail locally to separate it from the falling feet.
    for(P p:vector<P>{{2211,1306},{2484,1453}}){
        radial(p.x,p.y,176,{{0,alpha(bg,.89)},{.33,alpha(bg,.69)},{1,alpha(bg,0)}});
        cairo_paint(cr);
    }
    rabbit(2420,1030,934,.13,true);
    glow(2086,936,205,205,alpha(ice,.22));
    glow(2086,936,42,42,ice);
    for(int i=0;i<19;i++){
        double t=(i+1)/20.;
        double x=2086-442*t,y=936+357*t+116*sin(t*PI);
        x+=36*(rng()-.5);y+=36*(rng()-.5);
        if(i%6==1){
            save();translate(x,y);rotate(.76);frame(-5,-5,10,10,ice,2);restore();
            glow(x,y,45,45,alpha(ice,.32));
        }else dot(x,y,2+rng(),alpha(ice,.85));
    }
    save();translate(2086,936);rotate(.78);frame(-10,-10,20,20,fg,3.7,1.4);restore();
    linear(0,0,0,347,{{0,alpha(bg,.99)},{.28,alpha(bg,.79)},{1,alpha(bg,0)}});
    box(0,0,3840,347);cairo_fill(cr);
}
