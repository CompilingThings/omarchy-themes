// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A board at whisker height. Points on the board are (along a bus, across
// the bus), with elevation measured in multiples of the camera's height.
namespace chase {
using Path = vector<P>;
constexpr double horizon=700;
C steel(double v) {return shade(mix(ice,fg,.32),v/248);}
C blue(double v) {return shade(ice,v/255);}
C warm(double v) {return shade(fg,v/242);}
P screen(double u,double v,double z=0) {
    double s=2650./(.7735*u-.6336*v);
    return {1920+s*(.6336*u+.7735*v),horizon+s*(1-z)};
}
P map(P p,double z=0) {return screen(p.x,p.y,z);}
void grad(const Path &q,P a,P b,const Stops& s) {
    path(q,true); linear(a.x,a.y,b.x,b.y,s); cairo_fill(cr);
}
void brushed(const Path &q,P a,P b,C col,C end) {grad(q,a,b,{{0,col},{1,end}});}
void plane(Path q,C c,double z=0) {
    for(P& p:q) p=map(p,z);
    poly(q,c);
}
void hair(Path q,C c,double w=1.2,double z=0) {
    for(P& p:q) p=map(p,z);
    line(q,c,w);
}
Path floorBox(double u,double v,double w,double h,double z=0) {
    return {screen(u,v,z),screen(u+w,v,z),screen(u+w,v+h,z),screen(u,v+h,z)};
}
void dotlight(double x,double y,double r,double intensity=1) {
    glow(x,y,r*10,r*7,alpha(ice,intensity*.2));
    dot(x,y,r*1.33,alpha(ice,intensity*.33));
    dot(x,y,r,alpha(mix(ice,fg,.42),intensity));
}
// Matched offsets, with a miter at each chamfer.
Path shift(const Path &q,double d) {
    Path out;
    auto norm=[](P delta) {return P{-delta.y,delta.x}*(1/hypot(delta.x,delta.y));};
    for(size_t i=0;i<q.size();i++){
        P n=norm(q[max(i,1ul)]-q[max(i,1ul)-1]);
        P m=norm(q[min(i+1,q.size()-1)]-q[min(i,q.size()-2)]);
        out.push_back(q[i]+(m+n)*(d/(1+n.x*m.x+n.y*m.y)));
    }
    return out;
}
void planeStrip(const Path &q,double half,C col,double z=0) {
    auto a=shift(q,-half), b=shift(q,half);
    a.insert(a.end(),b.rbegin(),b.rend()); plane(a,col,z);
}
void trace(const Path& q,double width,double value) {
    planeStrip(q,width*.86,shade(bg,.62));
    planeStrip(q,width*.6,steel(value*.41));
    planeStrip(q,width*.537,steel(value*.58));
    planeStrip(q,width*.489,blue(value*.78));
    planeStrip(q,width*.432,blue(value*.94));
    planeStrip(q,width*.358,blue(value));
    hair(shift(q,width*-.387),steel(value*1.31),1.28);
    hair(shift(q,width*.416),steel(value*.68),1.02);
    hair(shift(q,width*.586),steel(value*.95),.75);
}
// The small plated vias are recessed through three layers of copper.
// At the edge of the frame both the barrel and its reflection shear
// with the projection of the floor.
void plating(P uv,double r,double k=1) {
    P c=map(uv);
    double size=(c.y-horizon)*r;
    save(); translate(c.x,c.y);
    cairo_matrix_t m;
    cairo_matrix_init(&m,1,0,(c.x-1920)/2650,(c.y-horizon)/2650,0,0);
    cairo_transform(cr,&m);
    scale(size,size);
    auto t=[&](double v){return steel(k*v);};
    auto cut=[&](double r,const Stops& stops,double a){
        cairo_new_sub_path(cr);cairo_arc(cr,0,0,r,0,TAU);
        linear(-r*cos(a),-r*sin(a),r*cos(a),r*sin(a),stops);cairo_fill(cr);
    };
    dot(0,0,1.25,bg);
    ring(0,0,1.28,t(54),.026);
    arc(0,0,1.247,.7,2.47,t(89),.017);
    ring(0,0,1.08,t(25),.12);
    arc(0,0,1.11,3.56,6.02,t(75),.012);
    cut(1.02,{{0,t(36)},{.35,t(75)},{.53,t(32)},{.84,t(110)},{1,t(45)}},.51);
    cut(.965,{{0,t(33)},{.12,t(104)},{.24,t(38)},{.42,t(52)},{.52,t(32)},
        {.66,t(67)},{.783,t(119)},{.806,t(71)},{.889,t(39)},{1,t(83)}},.5+uv.x*.4);
    // Hairline turning marks pick up the sky in the same sectors as the
    // broad specular highlight. Thin grooves fall away with distance.
    if(size>37) for(int i=0;i<size*.14;i++){
        double radius=.672+.282*i/(size*.14), start=.28+.47*sin(i*.22);
        for(double a:{start,3.14+start+.23*cos(i*2.73)}){
            save();cairo_new_sub_path(cr);cairo_arc(cr,0,0,radius,a,a+1.92);
            C c=a>2?t(16):t(118);
            linear(radius*cos(a),radius*sin(a),radius*cos(a+1.92),radius*sin(a+1.92),
                   {{0,alpha(c,0)},{.34,alpha(c,a>2?.4:.24)},{.66,alpha(c,.1)},{1,alpha(c,0)}});
            cairo_set_line_width(cr,.92/size);cairo_stroke(cr);restore();
        }
    }
    ring(0,0,.93,t(34),.012);
    ring(0,0,.65,t(43),.044);
    arc(0,0,.672,.28,1.91,t(140),.018);
    arc(0,0,.675,3.83,5.99,t(84),.021);
    save();
    cairo_arc(cr,0,0,.63,0,TAU);cairo_clip(cr);
    cut(.7,{{0,t(64)},{.11,t(17)},{.207,t(46)},{.29,t(28)},{.71,t(15)},
            {.76,t(63)},{.82,t(36)},{1,t(20)}},0.);
    for(int j=0;j<3;j++){
        double y=.065+.142*j;
        oval(0,y,.63,.63,t(57-j*9),.019);
        oval(0,y+.047,.63,.63,t(14),.024);
    }
    dot(0,.406,.632,shade(bg,.53));
    restore();
    arc(0,0,.627,.31,PI-.19,t(166),.031);
    arc(0,0,.634,.93,1.75,t(191),.043);
    restore();
}

// Reflected light from the hare, including the transparent gaps between
// feet. Convolve in the plane of the board. Its roughness spreads the
// reflection much more strongly in the direction of view.
struct Footprint {
    static constexpr int W=680,H=548;
    vector<array<float,4>> footprint;
    Footprint():footprint(W*H) {
        auto canvas=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,W,H);
        auto context=cr;
        cr=cairo_create(canvas);
        cairo_set_line_cap(cr,CAIRO_LINE_CAP_ROUND);
        cairo_set_line_join(cr,CAIRO_LINE_JOIN_ROUND);
        scale(.5,.5);
        translate(-480,-1184);
        cairo_matrix_t reflect;
        // The track makes a slope of -.24555 on the image plane. Its
        // near rail meets the planted foot at (1210,1450).
        cairo_matrix_init(&reflect,1,-.4911,0,-1,0,2900+.4911*1210);
        cairo_transform(cr,&reflect);
        rabbit(1170,1450,880,0,false);
        cairo_destroy(cr); cr=context;
        cairo_surface_flush(canvas);
        auto pixels=(float*)cairo_image_surface_get_data(canvas);
        vector<array<float,4>> temp(W*H);
        for(int pass=0;pass<2;++pass) {
            int rad=pass?33:13;
            vector<float> kernel(2*rad+1);
            double sum=0;
            for (int j=-rad;j<=rad;++j)
                sum+=(kernel[rad+j]=exp(-5.4*j*j/(rad*rad)));
            for(float& k:kernel)k/=sum;
            #pragma omp parallel for
            for(int y=0;y<H;y++) for(int x=0;x<W;x++){
                array<float,4> e{};
                for(int j=-rad;j<=rad;j++){
                    int sx=pass?x:x+j,sy=pass?y+j:y;
                    if(sx<0||sx>=W||sy<0||sy>=H)continue;
                    int index=sy*W+sx;
                    auto q=pass?temp[index].data():pixels+index*4;
                    for(int i=0;i<4;i++)e[i]+=kernel[rad+j]*q[i];
                }
                (pass?footprint:temp)[y*W+x]=e;
            }
        }
        cairo_surface_destroy(canvas);
    }
    array<float,4> sample(float x,float y) const {
        int u=floorf(x),v=floorf(y);
        if(u<0 || v<0 || u+1>=W || v+1>=H)return {};
        auto a=&footprint[v*W+u];
        float i=x-u,j=y-v;
        array<float,4> result;
        for(int k=0;k<4;k++)result[k]=(1-j)*((1-i)*a[0][k]+i*a[1][k])
                                          +j*((1-i)*a[W][k]+i*a[W+1][k]);
        return result;
    }
};

// Two bundles of glass cloth underneath the translucent solder mask.
// Use the projected diameter of a fibre bundle to suppress the weave
// before it falls below the resolution of the eye. The changing surface
// slopes perturb the reflected rays as well as the local specular lobe.
void enamel() {
    static Footprint reflection;
    cairo_matrix_t matrix;
    cairo_get_matrix(cr,&matrix);
    cairo_matrix_invert(&matrix);
    auto board=cairo_get_target(cr);
    cairo_surface_flush(board);
    int width=cairo_image_surface_get_width(board),height=cairo_image_surface_get_height(board);
    int pitch=cairo_image_surface_get_stride(board);
    auto bytes=cairo_image_surface_get_data(board);
    float spectral[3]={float(decode(ice.r)),float(decode(ice.g)),float(decode(ice.b))};
    #pragma omp parallel for
    for(int iy=0;iy<height;iy++){
        float y=matrix.y0+matrix.yy*(iy+.5);
        if(y<924)continue;
        float d=y-horizon, z=2650/d;
        float cloth=clamp((d-396)/540,0.f,1.f);
        float foot=clamp((d-502)/374,0.f,1.f);
        float halo=expf(-.000012f*(y-1153)*(y-1153));
        float* c=(float*)(bytes+pitch*iy);
        for(int ix=0;ix<width;ix++,c+=4){
            float x=matrix.x0+matrix.xx*(ix+.5);
            float h=(x-1920)/d,u=.7735f*z+.6336f*h,v=.7735f*h-.6336f*z;
            float nx=0,ny=0;
            if(cloth>0){
                float i=416.3f*u+.38f*sinf(16.2f*v+4*u)+.2f*sinf(39*u+6*v);
                float j=428.7f*v+.41f*sinf(8.1f*u-18*v)+.19f*sinf(43*v);
                float a=sinf(i),b=sinf(j),f=cosf(i+j);
                float roll=.64f+.18f*sinf(23*u+17*v)+.14f*cosf(33*v-7*u);
                nx=cloth*roll*(a*b+.45f*foot*sinf(4*i+j));
                ny=cloth*roll*(f+.46f*foot*cosf(4*j-i));
            }
            // Glints cast by the portal and the luminous strip. The
            // patch beyond the right-angle bend is in grazing light.
            float g=(x-2840)/530, lane=(v+3.15f)*4.1f;
            float source=halo*expf(-g*g)*.015f+.0067f*expf(-fabsf(lane)*1.22f);
            float front=expf(-.41f*(v+1.62f)*(v+1.62f)-1.22f*(u-1.63f)*(u-1.63f));
            float rough=1+(.104f*nx+.101f*ny)/(1+23*c[2]);
            float diffuse=source+.0045f*front;
            auto bounce=reflection.sample((x-480)*.5f+1.8f*nx,(y-1184)*.5f+5*ny);
            float spec=.101f*clamp(2.22f-(y-1055)/584,0.f,1.f);
            float mask=clamp((c[2]-.0012f)*180,0.f,1.f);
            for(int i=0;i<3;i++){
                float lit=c[i]*(1-.24f*bounce[3])+
                        spectral[i]*diffuse*mask+spec*bounce[i]*(.4f+.6f*mask)*(.6f+.4f*spectral[i]);
                c[i]=lit*rough;
            }
        }
    }
    cairo_surface_mark_dirty(board);
}

void distant() {
    grad({{0,0},{3840,0},{3840,1000},{0,1000}},{0,0},{0,900},
         {{0,shade(bg,.7)},{.36,bg},{.72,steel(37)},{1,blue(95)}});
    glow(2750,800,1920,790,blue(82));
    // Fine wire arches between the backmost contacts and a comb of
    // square header pins. The bright edge on a wire dies away with height.
    for(int i=0;i<9;i++) {
        double y=751, x=1790+i*72, w=900;
        auto arch=[&]{
            cairo_move_to(cr,x,y);
            cairo_curve_to(cr,x+180,y-470,x+w-195,y-770+i*17,x+w,y);
        };
        arch(); stroke(steel(14),8);
        arch(); stroke(steel(35+i*3),1.65);
    }
    for(int j=0;j<2;j++){
        double x=j?2300:1210,y=j?502:403,dx=j?1.7:4.;
        rect(x-21,742,(j?14:10)*62+12,51,steel(25));
        line(x-20,767,x+(j?14:10)*62-12,767,steel(52),1.88);
        for(int i=0;i<(j?14:10);i++){
            double l=x+i*62,t=y+i*dx;
            brushed({{l,t+22},{l+3,t},{l+18,t},{l+21,t+22},{l+21,740},{l,740}},
                    {l,t},{l+20,t},steel(42),steel(18));
            line(l+2,t+24,l+18,t+24,steel(53),1);
            line(l+2,t+26,l+2,746,steel(65),1.4);
            poly({{l-11,640},{l,620},{l+29,620},{l+50,640},{l+50,762},{l-11,762}},steel(32));
            line({{l-11,640},{l,620},{l+29,620}},steel(56),1.3);
        }
    }
    glow(2630,748,1870,590,blue(72));
    // The leading edge of another QFP. Keep the top and bottom edges
    // converging in the same direction as the much closer left-hand die.
    auto block=[](double x,double y,double w,double h,double v,int leads){
        double a=x+w;
        auto t=[&](double c){return steel(c*v);};
        auto p=[&](double u,double z){
            double f=(4091-u)/(4091-x);
            return P{u,horizon+(y-horizon-z*h)*f};
        };
        brushed({p(x,1),p(a,1),p(a,.04),p(x,.04)},p(x,1),p(x,.02),t(15),t(42));
        for(double z:{.965,.41,.385,.103})line({p(x,z),p(a,z)},t(54),1.5);
        line({p(x,.97),p(x+13,1),p(a,1)},t(85),2);
        for(int j=0;j<leads;j++){
            double u=x+w*(.5+j)/leads;
            P b=p(u,.401);double hh=(p(u,0).y-b.y);
            line({b,b+P{15,1},b+P{25,8},b+P{37,hh-12},b+P{52,hh-4}},t(12),17);
            line({b,b+P{15,1},b+P{25,8},b+P{37,hh-12},b+P{52,hh-4}},t(61),5);
            line({b+P{15,0},b+P{24,6}},t(119),4);
        }
        P a0=p(a-w*.127,.79);
        ring(a0.x,a0.y,h*.054,t(71),2);dot(a0.x,a0.y,h*.041,t(22));
        for(int j=0;j<5;j++){
            double u=x+24+j*14;
            line({p(u,.78),p(u,.69)},t(j%2?67:47),4);
        }
    };
    block(1380,822,798,385,.8,13);
    block(2370,813,890,142,.85,15);
    block(2880,794,540,373,.74,14);
    glow(2550,800,1550,420,blue(76));
}

void capacitors() {
    // The sleeves pick up a strip of reflected sky, a bright edge
    // from the bore, and an interrupted dark polarity band.
    auto can=[](double x,double y,double r,double h,double b) {
        auto t=[&](double v){return steel(v*b);};
        double squash=(y-horizon)/2650;
        save();
        translate(x,y+10);
        scale(r*1.5,r*squash*2.9);
        radial(0,0,1,{{0,blue(8)},{.47,alpha(blue(8),.85)},{1,alpha(blue(8),0)}});
        box(-1,-1,2,2);cairo_fill(cr);
        restore();
        ellipse(x,y+13,r*1.03,r*squash*1.2,t(11));
        oval(x,y+10,r*1.15,r*squash*1.37,t(72),1.54);
        // A broken reflection at the rolled lip.
        double side=x>2600?-1:1;
        for(int i=0;i<3;i++){
            double dx=x+side*r*(.79-i*.19);
            glow(dx,y+2.3*r*squash,r*.18,.23*r,t(51-i*7));
        }
        double l=x-r;
        auto contour=[&](double dy,double rad) {
            Path edge;
            for(int i=0;i<=120;i++){
                double a=PI*(1-i/120.);
                edge.push_back({x+rad*cos(a),y-dy+sin(a)*rad*(y-dy-horizon)/2650});
            }
            return edge;
        };
        auto jacket=[&](double low,double high,double r0,double r1,const Stops& stops){
            Path edge=contour(low,r0),end=contour(high,r1);
            edge.insert(edge.end(),end.rbegin(),end.rend());
            grad(edge,{x-r,y},{x+r,y},stops);
        };
        Stops metal={{0,t(84)},{.024,t(133)},{.055,t(52)},{.33,t(72)},
            {.475,t(38)},{.5,t(76)},{.53,t(38)},{.68,t(23)},{.81,t(57)},
            {1,t(14)}};
        Stops sleeve={{0,t(44)},{.02,t(65)},{.042,t(34)},{.16,t(47)},{.28,t(33)},
              {.51,t(22)},{.64,t(29)},{.67,t(42)},{.78,t(33)},{.79,t(17)},{1,t(11)}};
        jacket(-10,0,r*.98,r*.92,{{0,t(38)},{.5,t(11)},{1,t(21)}});
        jacket(0,31,r*1.01,r*1.01,metal);
        jacket(31,53,r*1.01,r*.96,sleeve);
        jacket(53,67,r*.96,r,metal);
        jacket(67,h-22,r,r,sleeve);
        jacket(h-22,h-9,r,r-.04*r,metal);
        jacket(h-9,h,r-.04*r,r-.06*r,sleeve);
        for(double z:{h-16,h-21,73.,67.,28.,12.}) line(contour(z,r),t(16),2);
        line(contour(h,.94*r),t(102),1.8);
        line(contour(h-23,r),t(69),1.3);
        line(contour(10,r),t(92),1.8);
        line(contour(-8,r*.979),t(48),1.34);
        double x0=x+side*.91*r;
        glow(x0,y-110,r*.58,h*.57,blue(39));
        Path reflection={{x0-r*.023,y-67},{x0-r*.005,y-h+55},{x0+r*.018,y-67}};
        brushed(reflection,{x0,y-65},{x0,y-h+73},blue(95*b),t(31));
        line(l,y-67,l,y-h+22,t(120),2.5);
        line(l+r*.1,y-67,l+r*.1,y-h+24,t(54),1.5);
        line(l+r*1.34,y-67,l+r*1.34,y-h+34,t(15),4);
        line(l+r*1.59,y-67,l+r*1.59,y-h+34,t(47),3);
        for(int i=0;i<7;i++){
            double p=l+r*1.45, m=y-110-i*82;
            if(m<y-h+61) break;
            line({{p-r*.047,m},{p+r*.047,m}},t(14),5);
        }
    };
    can(1710,859,109,450,.79); can(1960,889,128,532,.94);
    can(2186,882,88,352,.83);
    can(3262,874,121,417,.78); can(3615,927,227,697,1.0);
    can(3913,928,95,472,.79);
    glow(2580,826,1600,448,blue(74));
    glow(2940,838,980,157,blue(78));
}

// The two visible faces of a gull-wing lead. The two rolled elbows have
// different radii. Each catches its own strip of the luminous track.
void lead(double u,double v,double p,double reach,double h,bool near,double value) {
    const double dir=near?-1:1;
    auto loc=[&](double i,double t,double z){
        return screen(u+i*p,v+dir*t*reach,h*z);
    };
    auto m=[&](double v){return steel(v*value);};
    auto base=floorBox(u-p*.82,min(v+dir*reach*.46,v+dir*reach*1.12),p*1.64,reach*.66);
    grad(base,base[0],base[2],{{0,m(23)},{.134,m(58)},{.25,m(34)},{.6,m(33)},{.83,m(71)},{1,m(43)}});
    line({base[0],base[1],base[2],base[3],base[0]},m(75),1.35);
    line({base[0],base[1]},m(110),1.6);
    // Shallow step around the pad. Fine rolling marks stop at the step.
    for(double i:{-1.,1.}){
        line({loc(i*.777,.508,0),loc(i*.777,1.085,0)},m(39),1.85);
        line({loc(i*.726,.533,0),loc(i*.726,1.069,0)},m(82),1.12);
    }
    for(int k=0;k<33;k++) {
        double t=.51+k*.0172;
        C c=k%3==0?m(79):m(17);
        line({loc(-.69,t,0),loc(.694,t,0)},alpha(c,.13+.081*sin(k*1.26)),1.24);
    }
    // The solder climbs the toe as a meniscus. Its turning normal reflects
    // the long strip of light into two bright, tapering ribbons.
    for(double i:{-1.,1.}) {
        auto edge=[&](double f,double x){
            double w=f*(.932+.068*sin(PI*x));
            double t=lerp(.59+.093*w,.985+.068*w,x);
            return loc(i*(.50+.192*w),t,.007+.088*pow(1.-f,2.56)*(.5+.5*sin(2.77*x)));
        };
        for(int j=0;j<13;j++) {
            double f=j/13.;
            double g=(j+1)/13.;
            auto a=edge(f,0.),b=edge(f,1.),p=edge(g,0.),q=edge(g,1.);
            double spec=exp(-57*pow(f-.32,2));
            double n=31+spec*125+11*cos(7*f);
            auto mid=edge(f,.5);
            grad({a,mid,b,q,edge(g,.5),p},a,b,{{0,m(n*.25)},{.17,m(n*.5)},
                    {.74,m(n*.75)},{.94,m(n*.93)},{1,m(n*.59)}});
            line({a,mid,b},m(.55*n),.76);
        }
        line({loc(i*.527,.83,.049),loc(i*.527,1.004,.044),loc(i*.456,1.046,.019)},m(54),1.6);
    }
    auto toe=[&](double t,double z){
        Path p;
        for(int j=0;j<=12;j++){
            double i=(j-6.)/12.;
            p.push_back(loc(i,t+.019*cos(i*PI),z));
        }
        return p;
    };
    for(int j=0;j<11;j++) {
        double q=j/11.;
        double z=.005+.052*(1-q)*(1-q);
        Path a=toe(.988+q*.091,z), b=toe(.998+q*.091,z-.008*(1-q));
        a.insert(a.end(),b.rbegin(),b.rend());
        double n=23+112*exp(-68*(q-.354)*(q-.354));
        brushed(a,a[0],a[12],m(n),m(n*.5));
    }
    struct Edge {double t,z,l;};
    const Edge profile[]={{0,1,18},{.15,1,29},{.29,1,47},{.335,.993,51},
        {.367,.98,78},{.394,.956,98},{.413,.928,93},{.433,.885,72},
        {.447,.84,62},{.471,.71,44},{.514,.44,37},{.544,.276,49},
        {.553,.239,59},{.569,.201,69},{.592,.163,105},{.62,.132,122},
        {.644,.116,76},{.684,.1,68},{.724,.095,57},{.89,.095,49},{.95,.095,64},
        {.974,.090,80},{.991,.08,114},{.999,.063,75},{1,.052,41},{1,.009,18}};
    double side=-.5;
    Path sidewall;
    for(auto e:profile) sidewall.push_back(loc(side,e.t,e.z));
    for(int i=size(profile)-1;i>=0;i--){
        auto e=profile[i];
        sidewall.push_back(loc(side,max(0.,e.t-.045),max(.0,e.z-.111)));
    }
    grad(sidewall,loc(-.5,0,1),loc(-.5,.81,.22),
        {{0,m(11)},{.21,m(17)},{.294,m(36)},{.42,m(21)},{.67,m(44)},{1,m(28)}});
    line(sidewall,m(22),1.67);
    if(near){
        for(int i=1;i<=3;i++) {
            Path scratch;
            for(auto e:profile) if(e.z>.086)
                scratch.push_back(loc(side,max(0.,e.t-.004*i),e.z-.017*i));
            line(scratch,alpha(m(i==2?18:68),.21),.94);
        }
    }
    // Use the reflected strip as one continuous UV field over the
    // elbow. Coons patches share corner radiances across every join.
    auto sheet=cairo_pattern_create_mesh();
    double skew=.19*sin(2.2*u)+.055*cos(3.2*u);
    struct Grain {double pos,light;};
    Grain glints[]={{0,1.31},{.032,.87},{.072,1.09},{.21+skew*.47,.8},
        {.37+skew,1.06},{.48+skew,1.32},{.58+skew,1.08},{.896,.84},
        {.947,1.08},{.978,.87},{1,1.27}};
    for(size_t j=1;j<size(profile);j++){
        auto a=profile[j-1],b=profile[j];
        auto corner=[&](int i,Grain g,Edge e){
            P x=loc(g.pos-.5,e.t,e.z);
            if(i==0)cairo_mesh_pattern_move_to(sheet,x.x,x.y);
            else cairo_mesh_pattern_line_to(sheet,x.x,x.y);
            C c=m(g.light*e.l);
            cairo_mesh_pattern_set_corner_color_rgb(sheet,i,decode(c.r),decode(c.g),decode(c.b));
        };
        for(int k=1;k<int(size(glints));k++){
            auto first=glints[k-1],last=glints[k];
            cairo_mesh_pattern_begin_patch(sheet);
            corner(0,first,a);corner(1,last,a);corner(2,last,b);corner(3,first,b);
            cairo_mesh_pattern_end_patch(sheet);
        }
    }
    Path mask;
    for(auto e:profile)mask.push_back(loc(-.5,e.t,e.z));
    for(int i=size(profile)-1;i>=0;i--)mask.push_back(loc(.5,profile[i].t,profile[i].z));
    path(mask,true);cairo_set_source(cr,sheet);cairo_fill(cr);
    cairo_pattern_destroy(sheet);
    for(int j:{6,15}){
        auto a=profile[j];
        line({loc(-.498,a.t,a.z),loc(.498,a.t,a.z)},m(a.l*1.41),1.38);
    }
    for(int i:{-1,1}){
        Path edge,roll;
        for(auto e:profile) {
            edge.push_back(loc(i*.5,e.t,e.z));
            roll.push_back(loc(i*.458,e.t,e.z));
        }
        line(edge,alpha(m(83),.43),1.16);
        if(near)line(roll,alpha(m(96),.18),.98);
    }
}

void die() {
    double v=-8.1,f=7.0;
    auto face=[&](double u,double h){return screen(u,v,h);};
    auto faceLine=[&](double u,double u2,double h,C c,double w){
        line({face(u,h),face(u2,h)},c,w);
    };
    // Contact shadow and stand-off below the ceramic.
    glow(1074,1050,1330,266,blue(28));
    for(int n=0;n<16;n++){
        double reach=6.98+n*.024, toe=-7.65+n*.046;
        plane({{1,-9.5},{reach,-9.5},{reach,toe-.37},{reach-.37,toe},{1,toe}},alpha(bg,.14));
    }

    auto bevel=[&](double z,double y,double offset,double off2,C a,C b){
        auto p=[&](double u,double zz,double d){return screen(u,v-d,zz);};
        P a1=p(1,z,offset),a2=p(f,z,offset),b1=p(1,y,off2),b2=p(f,y,off2);
        brushed({a1,a2,b2,b1},a1,b1,a,b); line({b1,b2},b,1.4);
    };
    bevel(.18,.29,.23,.08,steel(18),steel(10));
    bevel(.29,.56,.08,0,steel(26),blue(14));
    bevel(.56,.59,0,0,blue(11),steel(16));
    grad({face(1,.59),face(f,.59),face(f,2.25),face(1,2.25)},
         {450,815},{387,92},{{0,steel(20)},{.44,steel(29)},{1,steel(12)}});
    bevel(2.25,2.37,0,.09,steel(14),steel(35));
    bevel(2.37,2.4,.09,.16,steel(24),steel(57));
    faceLine(1,f,.59,steel(43),1.4);
    faceLine(1,f,.62,steel(12),2);
    faceLine(1,f,2.244,steel(50),2);
    faceLine(1,f,2.218,steel(10),2);
    line({face(f,.59),face(f,2.25)},steel(77),2.4);
    line({face(f-.07,.59),face(f-.07,2.25)},steel(40),1.25);
    glow(1410,662,215,862,blue(20));
    glow(880,924,1380,463,blue(18));
    // Silkscreen data etched directly onto the package, one glyph at a
    // time so even the baselines recede to the bus vanishing point.
    auto ink=[&](double u,double z,const string& s,C c){
        for(char ch:s){
            P p=face(u,z), r=face(u+.142,z), a=face(u,z+.133);
            cairo_matrix_t m;
            cairo_matrix_init(&m,(r.x-p.x)/64,(r.y-p.y)/64,0,(p.y-a.y)/64,p.x,p.y);
            save();cairo_transform(cr,&m); label(0,0,string(1,ch),64,c); restore();
            u+=.087;
        }
    };
    double left=2.54, right=4.96;
    faceLine(left-.018,right,1.834,steel(66),1.3);
    faceLine(left-.018,right,1.018,steel(46),1.45);
    ink(left,1.671,"id     sha256       src",blue(119));
    faceLine(left-.018,right,1.607,steel(47),1.1);
    ink(left,1.463,"17     351a0892     A06",steel(95));
    ink(left,1.297,"18     94d7e680     A06",steel(92));
    ink(left,1.131,"19     a5440b35     A07",steel(89));
    for(int i=0;i<3;i++){
        double z=1.503-.166*i;
        line({face(3.915,z),face(4.109,z)},blue(94),2);
        line({face(4.06,z+.038),face(4.109,z),face(4.06,z-.038)},blue(122),2.3);
    }
    // Exposed datum at the top edge and the three unpopulated links.
    for(int i=0;i<3;i++){
        double z=1.498-.166*i;
        auto p=face(4.828,z);
        ring(p.x,p.y,8.3,steel(54),1.4);
        dot(p.x,p.y,3.8,i==2?blue(152):blue(61));
    }
    for(int i=0;i<7;i++){
        double u=5.98+i*.091;
        line({face(u,1.867),face(u,2.054)},steel(31+(i%3)*5),i%2?4:7);
    }
    P a=face(2.329,1.776);
    dot(a.x,a.y,39,blue(12)); ring(a.x,a.y,39,steel(41),2.4);
    dot(a.x,a.y,27,blue(19)); ring(a.x,a.y,31,steel(30),1.3);
    dotlight(a.x,a.y,7,.42);
    // Lead roots emerge from the seam in the case.
    for(int i=14;i>=0;i--){
        double u=1.845+.348*i;
        line({face(u-.088,.572),face(u+.088,.572)},blue(5),28-i*.37);
        lead(u,v,.158,1.45,.598,false,.89-.24*i/14);
    }
    glow(820,981,1230,237,blue(27));
    // Tight reflected lines run across the exposed plating.
    glow(223,1068,744,85,blue(32));
    glow(89,1106,442,17,blue(35));
}

void substrate() {
    grad({{0,805},{3840,805},{3840,2160},{0,2160}},{0,805},{0,2150},
         {{0,steel(53)},{.12,steel(36)},{.36,steel(26)},{.83,steel(21)},{1,bg}});
    // Mask near the horizon so the vanishing grid never aliases.
    save();
    box(0,810,3840,1400); cairo_clip(cr);
    for(int j=1;j<=60;j++){
        double u=.6*j;
        hair({{u,-18},{u,-.13}},alpha(steel(49),.29),1.3);
    }
    for(int j=1;j<=26;j++){
        double v=-.6*j;
        hair({{.4,v},{28.,v}},alpha(steel(49),.26),1.3);
    }
    for(int k=0;k<5;k++){
        Path route={{3.,-8.64},{6.2,-8.64},{9.3,-11.74},{29.,-11.74}};
        trace(shift(route,.244*k),.063,53+k*6);
    }
    for(int k=0;k<10;k++) {
        double v=-12.0+k*.38;
        auto a=screen(13.7,v), b=screen(13.7,v,.17);
        double w=32;
        rect(a.x-w,a.y-6,w*2,11,steel(24),3);
        rect(b.x-w*.67,b.y,w*1.34,a.y-b.y,steel(29),4);
        line(b.x-w*.67,b.y,b.x+w*.67,b.y,steel(91),1.8);
    }
    for(int k=0;k<15;k++){
        double u=1.845+.348*k,v=-5.32-k*.165;
        Path route={{u,-6.81},{u,v-.3},{u+.45,v+.15},{u+.68,v+.15}};
        if(k>4) route={{u,-6.81},{u,-6.41},{u+.28,-6.13},{u+.28,-5.69-.17*(k%2)}};
        if(k>=11) route.back().y-=.21;
        trace(route,.044,59-k*1.8);
        plating(route.back(),.083,.65);
    }
    for(int k=0;k<4;k++){
        Path route=shift({{.5,-3.57},{4.89,-3.57},{6.53,-5.21},{10.4,-5.21}},-.134*k);
        trace(route,.042,51+7*k);
        plating(route.back(),.043);
    }
    for(int k=0;k<7;k++) {
        double u=.79+.193*k;
        P pt={u,-4.73-.185*(k%2)};
        plating(pt,.075,.72);
    }
    // The leading diagonal. Edge-clearance, matte solder mask and
    // alternating wide and narrow differential pairs.
    for(double d:{-.265,-.19,.16,.255})
        trace({{.1,-3.15+d},{8.7,-3.15+d}},.036,68);
    for(int k=0;k<4;k++){
        auto route=shift({{.42,-2.7},{2.79,-2.7},{3.59,-1.9},{5.95,-1.9}},.124*k);
        trace(route,.041,75+12*(k==1));
        plating(route.back(),.043);
    }
    for(int j=0;j<4;j++){
        auto route=shift({{.3,-2.126},{1.34,-2.126},{1.96,-1.506}},j*.19);
        route.back()=route.back()+P{1,1}*(j%2?.1:0.);
        trace(route,.052,57+j*4);
        plating(route.back(),.076,1.02);
    }
    // Stitching through a pair of inset copper pours.
    Path edge={{.4,-1.39},{.73,-1.39},{1.39,-.73},{1.39,-.14},{2.65,-.14}};
    auto q=shift(edge,.027);
    q.push_back({.45,-.14}); plane(q,steel(28));
    hair(edge,steel(74),2.2);
    for(int j=0;j<10;j++){
        double u=2.56+j*.293;
        trace({{u,-.79},{u,-1.11},{u+.13,-1.24}},.035,84);
        plating({u+.13,-1.24},.063,1.02);
    }
    // Plotted witness strokes for the probe station. Their height follows
    // the local Jacobian, like the lettering on the die.
    auto datum=[&](double u,double v,double size,string s){
        P o=screen(u,v),a=screen(u+size,v),b=screen(u,v+size);
        cairo_matrix_t m;
        cairo_matrix_init(&m,(a.x-o.x)/80,(a.y-o.y)/80,(b.x-o.x)/80,(b.y-o.y)/80,o.x,o.y);
        save();cairo_transform(cr,&m);
        label(0,0,s,80,mix(steel(87),fg,.067));
        restore();
    };
    datum(1.823,-1.829,.061,"TP4");
    hair({{1.94,-1.836},{1.961,-1.836},{1.961,-1.637}},steel(87),1.62);
    // Isolation line with a rounded registration notch.
    hair({{1.92,-.916},{2.06,-1.056},{2.179,-1.056}},warm(76),2.4);
    for(int i=0;i<8;i++){
        double u=2.13+i*.079;
        hair({{u,-2.668},{u,-2.668+.018*(i%3?1.:2.)}},steel(98),1.8);
    }
    restore();
    grad({{0,738},{3840,738},{3840,1028},{0,1028}},{0,738},{0,1028},
         {{0,alpha(blue(58),0)},{.22,blue(69)},{.28,blue(69)},{1,alpha(blue(47),0)}});
}

void package() {
    // A slim surface-mount package fills the near right corner.
    double u=2.22,v=-.492;
    auto corner=[&](double a,double b,double z){return screen(u+a,v+b,z);};
    for(int j=0;j<52;j++){
        double d=(j+.5)/52;
        double toe=-.829+.192*d, side=1.98+.182*d;
        plane({{side,toe+.22},{side+.22,toe},{5.93,toe},{5.93,.2},{side,.2}},alpha(blue(6),.028));
    }
    for(int j=10;j>=0;j--){
        double g=2.56+j*.293;
        lead(g,v,.142,.483,.211,true,1.11+.37*sin(2.1+j*.34));
    }
    auto section=[&](double a,double b,double inset0,double inset1,C ca,C cb) {
        P al=corner(inset0,inset0,a),bl=corner(inset1,inset1,b);
        P ar=corner(3.75,inset0,a),br=corner(3.75,inset1,b);
        P an=corner(inset0,.8,a),bn=corner(inset1,.8,b);
        brushed({al,bl,br,ar},bl,al,ca,cb);
        brushed({al,bl,bn,an},bl,al,shade(ca,.53),shade(cb,.56));
        line({bl,br},ca,1.5);
        line({bl,bn},shade(ca,.7),1.5);
        line({bl,al},steel(61),1.4);
    };
    section(.035,.197,.037,0,steel(22),steel(10));
    section(.197,.215,0,0,blue(61),bg);
    section(.215,.35,0,.015,steel(20),steel(13));
    section(.35,.38,.015,.045,steel(54),steel(23));
    P p=corner(.045,.045,.38);
    auto top=floorBox(u+.045,v+.045,3.7,.8,.38);
    grad(top,p,top[2],{{0,steel(32)},{.36,steel(16)},{1,bg}});
    line({top[1],top[0],top[3]},steel(76),2.6);
    P d=corner(.19,.158,.38);
    ellipse(d.x,d.y,44,15,blue(7));
    oval(d.x,d.y,45,16,steel(47),2.2);
    ellipse(d.x,d.y+2,35,12,steel(26));
    // Exposed test island and orientation mark on the silkscreen.
    P test{2.03,-.588};
    plating(test,.174,.82);
    hair({{2.09,-.84},{2.39,-1.14},{2.486,-1.14}},warm(84),4.6);
    hair({{2.055,-.33},{2.055,-.186},{2.34,.1}},warm(57),4.4);
    glow(3111,1472,451,232,blue(27));
}

// A small chip resistor. Ceramic core, printed top, and wraparound
// terminations are separate planes, including their solder footprints.
void passive(double u,double v,double k,double lit,bool active=false) {
    auto d=[&](double x,double y,double z=0.){return screen(u+k*x,v+k*y,k*z);};
    auto m=[&](double x){return steel(x*lit);};
    P lower=d(-.054,.115),upper=d(.43,-.112);
    grad({d(-.054,-.112),upper,d(.43,.115),lower},lower,upper,
         {{0,alpha(bg,.15)},{.24,blue(8)},{.8,blue(9)},{1,alpha(bg,.15)}});
    for(double x:{-.033,.275}){
        auto q=floorBox(u+x*k,v-.089*k,.116*k,.178*k);
        brushed(q,q[0],q[3],m(97),m(24));
        line({q[0],q[1],q[2],q[3],q[0]},m(58),1.7);
    }
    Path silk={d(-.053,-.112),d(.419,-.112),d(.419,.112),d(-.053,.112),d(-.053,-.112)};
    line(silk,m(81),2.2);
    auto wrap=[&](double x,double x1,double y,double h,bool metallized){
        auto l=d(x,-y,h),t=d(x1,-y,h),r=d(x1,y,h),b=d(x,y,h);
        auto l0=d(x,-y,.004),r0=d(x1,y,.004),b0=d(x,y,.004);
        grad({l,b,b0,l0},l,b0,{{0,m(metallized?79:33)},
             {.23,m(metallized?59:29)},{.42,m(metallized?73:37)},
             {.51,m(metallized?54:33)},{1,m(19)}});
        grad({b,r,r0,b0},b,b0,{{0,m(metallized?101:42)},
               {.22,m(metallized?41:23)},{.79,m(metallized?51:19)},{1,m(17)}});
        C edge=m(metallized?157:83);
        brushed({l,t,r,b},l,r,m(metallized?104:48),m(metallized?46:22));
        line({l,b,r},edge,1.8);
        line({l,t},m(metallized?119:66),1.5);
        line({l0,b0,r0},m(22),1.8);
        line({b,b0},m(metallized?112:49),1.3);
    };
    wrap(.295,.36,.068,.078,true);
    wrap(.059,.295,.063,.071,false);
    wrap(0,.065,.068,.078,true);
    // Solder wets the ceramic's silver caps. Roll the bright line across
    // the meniscus only at the two terminals.
    auto fillet=cairo_pattern_create_mesh();
    double x0=1e5,y0=1e5,x1=-1e5,y1=-1e5;
    auto point=[&](int i,double t,double s){
        double y=.067*s;
        P p=d(-.023*t*(1-.82*s*s),y,.004+.025*(1-t)*(1-t)*(.94-.64*s*s));
        x0=min(x0,p.x);y0=min(y0,p.y);
        x1=max(x1,p.x);y1=max(y1,p.y);
        if(i==0)cairo_mesh_pattern_move_to(fillet,p.x,p.y);
        else cairo_mesh_pattern_line_to(fillet,p.x,p.y);
        double light=41+93*exp(-42*(t-.441)*(t-.441));
        C color=m(light*(.89-.45*s*s-.14*s));
        cairo_mesh_pattern_set_corner_color_rgb(fillet,i,decode(color.r),decode(color.g),decode(color.b));
    };
    for(int j=0;j<12;j++)for(int i=-6;i<6;i++){
        double a=j/12.,b=(j+1)/12.,l=i/6.,r=(i+1)/6.;
        cairo_mesh_pattern_begin_patch(fillet);
        point(0,a,l);point(1,b,l);point(2,b,r);point(3,a,r);
        cairo_mesh_pattern_end_patch(fillet);
    }
    save();
    cairo_set_source(cr,fillet);
    box(x0,y0,x1-x0,y1-y0);cairo_fill(cr);
    restore();cairo_pattern_destroy(fillet);
    for(double x:{0.,.295}) {
        Path foot={d(x,.068,.024),d(x+.065,.068,.021),
                d(x+.068,.082,0),d(x-.008,.082,0)};
        grad(foot,d(x,.068,.024),d(x,.082,0),{{0,m(36)},
            {.38,m(83)},{.46,m(99)},{.55,m(33)},{1,m(22)}});
    }
    for(double t:{0.,.295}) {
        for(int j=0;t==0&&j<8;j++){
            double h=.073-.008*j;
            line({d(t,-.06,h),d(t,.055,h)},alpha(m(j%2?57:18),.25),.84);
        }
        line({d(t+.011,-.068,.078),d(t+.011,.068,.078)},m(151),1.25);
        line({d(t+.054,-.059,.078),d(t+.054,.056,.078)},m(58),1.54);
    }
    for(int i=0;i<3;i++){
        double x=.145+i*.036;
        line({d(x,-.034,.071),d(x,.034,.071)},m(66),3.85);
    }
    if(active){
        P a=d(.16,0,.086), b=d(.20,0,.086);
        poly({d(.119,-.049,.084),d(.24,-.049,.084),d(.24,.049,.084),d(.119,.049,.084)},ice);
        line({a,b},fg,5.5);
        glow(a.x,a.y,116,66,alpha(ice,.27));
        glow(a.x,a.y,222,19,alpha(ice,.07));
    }
    if(u>6&&v>-2){
        P a=d(.025,-.043,.079), b=d(.02,.063,.078);
        line({a,b},alpha(ice,.15),1.43);
        glow(a.x,a.y,129,64,alpha(ice,.026));
    }
}

void fixtures(){
    // Shallow pairs of parts lead from the nearest plane into the haze.
    passive(9.36,-6.61,2.1,.77,true);
    passive(8.12,-6.61,2.1,.8);
    passive(7.13,-1.22,1.66,.88);
    passive(7.13,-.729,1.66,.73,true);
    passive(6.28,-.68,1.66,.79);
    // Fiducial line and the two registration ticks alongside the track.
    hair({{2.149,-1.859},{2.149,-1.944},{2.285,-1.944}},warm(73),2.9);
    hair({{2.682,-1.754},{2.682,-1.687}},warm(93),2.1);
    hair({{2.682,-1.479},{2.682,-1.412}},warm(93),2.1);
    passive(2.223,-1.736,1.,1.);
    passive(2.223,-1.438,1.,.9);
    for(int i=0;i<4;i++){
        double x=2.225-.041*i;
        hair({{x,-1.201},{x,-1.159}},steel(66),2.75);
    }
}

void run() {
    Path lane={{.2,-3.15},{8.99,-3.15}};
    P a=map(lane.front()),b=map(lane.back());
    double angle=atan2(b.y-a.y,b.x-a.x);
    save(); translate(1260,1394);rotate(angle);
    glow(0,0,3410,463,blue(56));
    glow(-61,103,766,146,warm(30));
    glow(0,0,3630,161,blue(85));
    glow(0,0,2800,55,blue(140));
    restore();
    planeStrip(lane,.085,alpha(blue(95),.75));
    planeStrip(lane,.068,blue(61));
    planeStrip(lane,.055,blue(194));
    planeStrip(lane,.044,ice);
    planeStrip(lane,.019,mix(ice,fg,.64));
    hair(lane,fg,1.7);
    for(int j=0;j<11;j++){
        double u=.41+j*.483;
        double y=-2.99+j%2*.095;
        if(j==2||j==3||j==6||j==9) {
            planeStrip({{u,y},{u+.232,y}},.009,blue(197));
            planeStrip({{u+.261,y},{u+.325,y}},.009,ice);
        }
    }
}

void via() {
    // A long line of sight through a cut, stepped barrel. Fresnel glints
    // at each end of the ellipse separate the lip from the empty bore.
    P p=screen(8.85,-3.15);
    save();translate(p.x,p.y);
    glow(0,-108,1460,640,blue(94));
    glow(0,-100,650,665,blue(84));
    glow(25,158,566,176,blue(41));
    ellipse(0,6,433,82,bg);
    oval(0,0,463,88,steel(121),1.8);
    oval(0,0,444,85,steel(71),2.5);
    for(int k=0;k<90;k++){
        double a=k*TAU/90;
        if((k+3)%15<5) continue;
        double c=cos(a),s=sin(a), f=k%3?469:484;
        line(448*c,85*s,f*c,f*.19*s,steel(120),2.7);
    }
    ellipse(0,8,421,81,steel(24));
    oval(0,8,421,81,steel(69),2.7);
    oval(0,4,419,80,steel(103),2.1);
    auto band=[](double w,double h,const Stops& s){
        save(); scale(w,h); cairo_new_sub_path(cr);cairo_arc(cr,0,0,1,0,TAU);restore();
        linear(-w,0,w,0,s);cairo_fill(cr);
    };
    band(419,80,{{0,steel(61)},{.023,steel(179)},{.06,steel(84)},{.18,blue(46)},
        {.31,steel(96)},{.32,steel(178)},{.4,steel(221)},{.47,steel(69)},
        {.55,steel(38)},{.65,blue(62)},{.86,steel(156)},{.891,steel(66)},
        {.919,steel(129)},{.925,steel(208)},{.973,steel(58)},{1,blue(126)}});
    oval(0,0,419,80,ice,3.3);
    oval(0,0,409,78,steel(58),1.64);
    oval(0,0,406,77.5,steel(194),1.05);
    oval(0,0,399,76,blue(56),1.5);
    for(int i=0;i<30;i++)oval(0,0,368+i*1.52,70+i*.292,
               alpha(i%3?blue(36):fg,.039+.023*cos(35.5*i)),.79);
    for(int i=0;i<20;i++) {
        double v=TAU*(i+.5)/20;
        double c=cos(v),s=sin(v);
        ellipse(389*c,74*s,8.5,2.36,blue(31));
        oval(389*c,74*s,8.5,2.36,steel(188),1.2);
        ellipse(389*c,74*s+.58,5.4,1.17,steel(93));
        for(int j=-1;j<=1;j++){
            double a=v+.032+j*.012;
            line(397*cos(a),75.4*sin(a),405*cos(a),77*sin(a),alpha(ice,.22),1.2);
        }
    }
    oval(0,0,362,70,fg,3);
    oval(0,0,358,68,ice,6);
    band(351,66,{{0,blue(128)},{.17,blue(32)},{.45,blue(20)},{.66,blue(32)},{1,blue(146)}});
    save();scale(351,66); cairo_arc(cr,0,0,1,0,TAU);cairo_clip(cr);scale(1./351,1./66);
    for(int j=1;j<84;j++){
        double a=PI+j*PI/84;
        double x=351*cos(a), y=66*sin(a);
        line(x,y,x,y+53,alpha(ice,.075),1.37);
        if(j%4==0) {
            line(x-3,y+4,x-3,y+14,alpha(ice,.18),2.38);
            line(x-4,y+21,x-4,y+25,alpha(ice,.22),5.3);
            line(x-4,y+39,x-4,y+46,alpha(ice,.08),3.08);
        }
    }
    oval(0,17,350,66,blue(104),2.5);
    oval(0,29,350,66,blue(68),2.5);
    oval(0,34,350,66,ice,2.3);
    oval(0,48,350,66,blue(89),1.6);
    oval(0,54,350,66,blue(49),3.5);
    ellipse(0,55,350,67,blue(11));
    glow(32,65,472,154,blue(87));
    restore();
    glow(0,-72,620,96,alpha(ice,.26));
    glow(0,72,526,59,alpha(ice,.17));
    glow(3,114,633,74,alpha(ice,.063));
    glow(-123,131,198,153,alpha(ice,.025));
    glow(0,-96,1046,200,alpha(ice,.145));
    // Upward scatter in the shallow atmosphere.
    save();cairo_set_operator(cr,CAIRO_OPERATOR_ADD);
    for(int j=0;j<16;j++) {
        double x=174*sin(j*1.075),h=200+244*(1+cos(j*.62));
        double d=13+40*(1+sin(3.34*j));
        grad({{x-d*.45,-68},{x+d*.45,-68},{x+d*.87,-h},{x-d*.87,-h}},
             {0,-68},{0,-h},{{0,alpha(ice,.055)},{1,alpha(ice,0)}});
    }
    restore();
    mt19937 specks(883);
    for(int j=0;j<32;j++) {
        double x=int(specks()%617)-308,y=-108-int(specks()%299);
        x*=.65+(-y)/1200.;
        if(j%3) line(x,y,x,y-j*1.02,alpha(ice,.23),1.8);
        dotlight(x,y,1.7+j%4*.95,.28+.48*(j%3==0));
    }
    dotlight(341,-20,5);
    dotlight(-299,36,5);
    glow(344,-21,192,42,alpha(ice,.32));
    glow(-299,36,254,53,alpha(ice,.38));
    glow(-322,58,159,38,alpha(ice,.39));
    restore();
}

void sprint(){
    // Blue reflected sky softens the package behind the near cheek and
    // brings out the silhouette of the airborne foot.
    glow(1327,953,636,426,blue(36));
    glow(952,1344,426,189,blue(38));
    save();
    translate(1210,1450);rotate(-.241);
    auto occlude=[](double x,double y,double w,double h,double darkness) {
        save();translate(x,y);scale(w,h);
        radial(0,0,1,{{0,alpha(bg,darkness)},{.36,alpha(bg,darkness*.77)},
            {.67,alpha(bg,darkness*.21)},{1,alpha(bg,0)}});
        box(-1,-1,2,2);cairo_fill(cr);restore();
    };
    occlude(-121,18,408,73,.41);
    occlude(-42,7,181,35,.75);
    save();rotate(.228);
    occlude(-3,2,78,12,.91);
    occlude(2,1,55,5.5,.95);
    restore();
    glow(33,-33,146,48,alpha(ice,.31));
    glow(-108,-42,344,7,alpha(ice,.15));
    glow(51,-15,59,9,alpha(ice,.23));
    glow(-46,28,49,82,alpha(fg,.028));
    restore();
    save();translate(1165,1304);rotate(-.105);
    glow(5,-142,1260,502,blue(30));
    glow(332,-188,491,324,blue(35));
    // Tapered packets race along the wake, preserving a sharp leading edge.
    auto wake=[](double x,double y,double len,double slope,double w,C col){
        P tail={x-len,y+len*slope};
        brushed({tail,{x,y-w*.5},{x,y+w*.5}},tail,{x,y},alpha(col,0),col);
    };
    wake(-560,-39,800,.069,4,blue(148));
    wake(-470,-18,404,.049,5,blue(209));
    wake(-326,-170,702,.115,3,blue(122));
    wake(-341,-146,476,.106,4.7,blue(133));
    wake(-278,-283,499,.107,4,steel(85));
    wake(-600,14,980,.122,8,blue(152));
    struct Packet { double x,y,r,tail; };
    Packet drift[]={{-544,-81,4.45,102},{-784,-91,3.1,37},{-991,-169,3.75,71},
        {-906,-155,3.4,0},{-854,-30,5.22,134},{-749,-27,2,0},{-1034,-65,5.18,105},
        {-1036,39,4.66,121},{-614,-212,3.32,74},{-571,-196,2.5,0},
        {-487,-139,2.5,0},{-413,-103,4.45,133},{-684,-106,1.98,0},
        {-773,28,3.25,0},{-835,78,2.51,53},{-399,31,4.3,121},
        {-526,41,2.52,0},{-921,-56,2.5,0},{-280,-201,4.11,78}};
    for(auto [x,y,r,len]:drift){
        if(len>0) wake(x,y,len,.117,r*.68,blue(196));
        dotlight(x,y,r,r*.131);
    }
    restore();
    rabbit(1170,1450,880,0,false);
}
}
void scene(){
    using namespace chase;
    distant();
    substrate();
    enamel();
    capacitors();
    die();
    fixtures();
    package();
    run();
    via();
    sprint();
}
