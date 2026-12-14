// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// A section through the buried signal planes. The archive cells are seen
// head on, with the upper surface of each glass leaf tipped towards us.
namespace warren {
using Points = vector<P>;

C blue(double f) { return mix(bg,ice,f); }
C silk(double f) { return mix(bg,fg,f); }
C abyss=shade(bg,.45);
C night=shade(bg,.78);
C edge=blue(.21);
constexpr double X=2660, Y=1040;

void gradient(double x,double y,double w,double h,Stops stops,bool vertical=true) {
    box(x,y,w,h);
    linear(x,y,x+(vertical?0:w),y+(vertical?h:0),stops);
    cairo_fill(cr);
}
Points cell(double x,double y,double w,double h,double r) {
    return {{x-w+r,y-h},{x+w-r,y-h},{x+w,y-h+r},{x+w,y+h-r},
            {x+w-r,y+h},{x-w+r,y+h},{x-w,y+h-r},{x-w,y-h+r}};
}
void outline(Points p,C color,double width=2) {
    path(p,true);
    stroke(color,width);
}
void pin(double x,double y,double r,C color) {
    dot(x,y,r+2,abyss);
    ring(x,y,r,color,max(1.5,r*.19));
    dot(x,y,r*.27,color);
}
// Split countersink, machined head and the hexagonal socket within it.
void bolt(double x,double y,double r,double brightness) {
    save();
    translate(x,y);scale(r,r);
    auto metal=[&](double v){return mix(blue(v*brightness),silk(v*brightness),.19);};
    auto face=[](double r,const Stops &stops){
        cairo_arc(cr,0,0,r,0,TAU);
        linear(-.61*r,-.8*r,.61*r,.8*r,stops);cairo_fill(cr);
    };
    face(1.25,{{0,night},{.4,metal(.06)},{.91,metal(.33)},{1,metal(.59)}});
    face(1.03,{{0,metal(.76)},{.2,metal(.23)},{.67,metal(.18)},{.9,bg},{1,night}});
    face(.85,{{0,metal(.34)},{.5,metal(.17)},{1,metal(.09)}});
    Points socket;
    for(int i=0;i<6;i++)socket.push_back({.48*cos(i*PI/3),.48*sin(i*PI/3)});
    poly(socket,abyss);
    line({socket[0],socket[1],socket[2],socket[3]},metal(.49),.1);
    arc(0,0,.725,3.47,5.5,metal(.4),.053);
    restore();
}
void route(Points p,int count,double pitch,double level) {
    // Parallel conductors at constant separation through mitred corners.
    for (int i=0; i<count; ++i) {
        Points pts;
        double d=pitch*i;
        for (int j=0; j<int(p.size()); ++j) {
            auto slope = [&](int k) {
                P v=p[k+1]-p[k];
                return v.y/v.x;
            };
            double a=j==0?0:slope(j-1);
            double b=j+1==int(p.size())?0:slope(j);
            pts.push_back(p[j]+P{-.4142*d*(a+b),d});
        }
        line(pts,abyss,6);
        line(pts,blue(level*(i%3==1?.82:1)),2.5);
        for (P q:{pts.front(),pts.back()})
            pin(q.x,q.y,7,blue(level*1.4));
    }
}

void surface() {
    gradient(0,0,3840,320,{{0,night},{.48,blue(.035)},{1,blue(.16)}});
    glow(X,220,930,230,alpha(ice,.024));
    // Components in silhouette, each with a row of gull-wing leads.
    auto chip=[](double x,double w,double h,int n) {
        double y=186-h;
        poly({{x,175},{x,y+9},{x+9,y},{x+w-9,y},{x+w,y+9},{x+w,175}},night);
        line({{x,y+9},{x+9,y},{x+w-9,y},{x+w,y+9}},blue(.11),2);
        rect(x,147,w,4,blue(.05));
        for (int i=0; i<n; ++i) {
            double a=x+18+(w-36)*i/(n-1);
            gradient(a-6,150,12,36,{{0,blue(.03)},{.19,blue(.16)},{.26,blue(.065)},
                                   {.76,blue(.012)},{.86,blue(.18)},{1,blue(.04)}});
            rect(a-8,184,16,4,blue(.08));
        }
    };
    chip(-136,480,93,18);
    chip(1060,579,119,24);
    chip(3140,335,76,12);
    for (int x:{512,652,1845,1916,2014,3530,3675,3820}) {
        rect(x,148,53,38,bg,3);
        for(int j:{0,40})
            gradient(x+j,147,14,39,{{0,edge},{.18,blue(.06)},{1,bg}});
    }
    gradient(0,185,3840,42,{{0,blue(.2)},{.08,blue(.06)},{.13,night},{1,panel}});
    line(0,227,3840,227,blue(.24),3);
}

void seam(double x,double y,double w,int n) {
    save(); translate(x,y);
    gradient(0,0,w,69,{{0,blue(.185)},{.06,blue(.12)},{.11,blue(.078)},{.26,bg},
                        {.63,abyss},{.73,blue(.11)},{.76,bg},{1,alpha(bg,0)}});
    for(int i=0;i<n;i++) {
        double p=(i+.5)*w/n;
        double width=w/n*.26;
        poly({{p-width-8,10},{p+width,10},{p+width+8,18},
              {p+width+8,39},{p-width,39},{p-width-8,31}},abyss);
        for(double a=-width+5;a<width-4;a+=12)
            gradient(p+a,12,7,24,{{0,blue(.22)},{.17,blue(.09)},{.71,bg},{1,blue(.14)}});
        for(int k:{-1,1}) pin(p+k*(width+21),24,7,blue(.16));
    }
    restore();
}
void bed() {
    // A milled track with two insulating lips and a broad metal web.
    gradient(0,1710,3840,163,{{0,alpha(bg,0)},{.27,bg},{.3,blue(.14)},
             {.37,blue(.05)},{.4,night},{.48,abyss},{.87,bg},{1,alpha(bg,0)}});
    seam(-116,1791,4032,12);
    gradient(0,2003,3840,127,{{0,alpha(bg,0)},{.35,blue(.059)},{.41,night},
                                {.65,abyss},{.72,blue(.077)},{1,alpha(bg,0)}});
    for (int i=0;i<12;i++) {
        double x=874+i*79;
        rect(x,2059,38,11,blue(.071),2);
        rect(x,2059,38,2,blue(.153));
    }
    glow(X,1763,972,173,alpha(ice,.021));
    glow(X,1793,577,20,alpha(ice,.044));
    line(2220,1792,3062,1792,blue(.32),1.5);
    // Three short legs on the underside of the annular flange.
    for(int i:{-1,0,1}) {
        double a=X+i*198;
        gradient(a-48,1598,96,152,{{0,bg},{.13,blue(.22)},{.21,blue(.091)},
                               {.35,panel},{.71,night},{.9,blue(.15)},{1,bg}},false);
        rect(a-57,1733,114,16,blue(.11),2);
        line(a-56,1733,a+56,1733,blue(.26),2);
        rect(a-69,1747,138,6,night,2);
    }
}
void laminate() {
    gradient(0,205,3840,1990,{{0,blue(.065)},{.23,bg},{.52,blue(.035)},{.78,bg},{1,night}});
    for(int x=12;x<3840;x+=63)
        line(x,224,x,2160,alpha(ice,.0032),1);
    for(int y=255;y<2160;y+=63)
        line(0,y,3840,y,alpha(ice,.0032),1);
    for(int x=12;x<3840;x+=126)
        for(int y=255;y<2160;y+=126)
            dot(x,y,2,blue(.12));
    for(int y:{251,462,804,1196,1438,1795,2026}) {
        gradient(0,y,3840,26,{{0,night},{.08,blue(.12)},{.14,blue(.03)},{.58,bg},
                             {.74,abyss},{.89,blue(.072)},{1,bg}});
        for(int x:{-81,536,1668,2120,3231,3703}) {
            int w=(x%7+10)*15;
            rect(x,y+6,w,8,blue(.11));
            rect(x,y+6,w,1.4,blue(.17));
            for(int i=0;i<3;i++)
                rect(x+w+12+i*12,y+6,6,8,blue(.16));
        }
    }
    route({{-30,381},{288,381},{350,319},{1390,319},{1552,481},{1996,481}},4,18,.16);
    route({{1120,565},{1415,565},{1725,875},{1965,875}},5,16,.22);
    route({{-25,1000},{320,1000},{513,1193},{1190,1193}},3,17,.2);
    route({{382,1820},{842,1820},{993,1971},{1764,1971}},3,17,.16);
    route({{1764,1886},{1942,1886},{2180,1648},{2335,1648}},3,16,.18);
    route({{2870,361},{3190,361},{3375,546},{3635,546},{3745,436},{3900,436}},4,18,.16);
    route({{2960,1402},{3165,1402},{3379,1188},{3970,1188}},3,17,.18);
    route({{2140,1880},{2795,1880},{2985,1690},{3200,1690}},4,18,.16);
    route({{2890,2012},{3300,2012},{3370,1942},{3920,1942}},2,18,.13);
    // Blind via arrays in the face of the cut.
    for(P p:Points{{86,321},{1785,612},{554,1590},{2030,1972},{3290,325},{3700,1390}}) {
        for(int i=0;i<7;i++) for(int j=0;j<2;j++)
            pin(p.x+i*27,p.y+j*27,6,blue(.155));
    }
    seam(0,227,373,1);
    seam(1012,227,710,3);
    seam(2150,227,925,3);
    seam(3100,227,411,2);
    glow(X,244,649,91,alpha(ice,.025));
    bed();
}

struct Passage { Points axis; double half; };
const vector<Passage> passages={
    {{{-80,564},{234,564},{415,745},{1404,745},{1719,1060},{2310,1060}},86},
    {{{-30,1570},{428,1570},{663,1335},{790,1335},{1090,1635},{1980,1635},
      {2160,1455},{2540,1455}},73},
    {{{3030,1000},{3350,1000},{3630,720},{3910,720}},83},
    {{{3730,720},{3730,1043},{3470,1303},{3470,1682},{3190,1682},{3050,1542},{2880,1542}},66},
    {{{3470,1682},{3960,1682}},66},
    {{{214,564},{214,1570}},60},
    {{{1924,1060},{1924,1635}},54},
    {{{X,180},{X,675}},119},
    {{{1465,1635},{1465,2260}},61},
};
// Take a section normal to the nearest gallery wall. For a mitred bend,
// the bisector tells which of the two sections owns each pixel. Joining
// all the cuts before shading keeps the rims continuous across branches.
void milledWalls() {
    struct Run {
        float x,y,u,v,tx,ty,at,bt,ct,dt,r,light;
    };
    vector<Run> runs;
    for(auto& road:passages){
        auto& path=road.axis;
        int last=path.size()-1;
        auto axis=[&](int i) {
            P t=path[i+1]-path[i];return t*(1/hypot(t.x,t.y));
        };
        for(int i=0;i<last;i++){
            P a=path[i],b=path[i+1],t=axis(i);
            P lo=i?axis(i-1)+t:t,hi=i+1<last?axis(i+1)+t:t;
            runs.push_back({float(a.x),float(a.y),float(b.x),float(b.y),
                 float(t.x),float(t.y),float(lo.x),float(lo.y),float(hi.x),float(hi.y),
                 float(road.half),float(.39*t.y-.84*t.x)});
        }
    }
    static const auto section=[](){
        struct Cut {float d,shade,polish;};
        const Cut profile[]={
            {-125,.014,0},{-54,.031,0},{-42,.024,0},{-37,.051,.02},{-33,.13,.049},
            {-32,.091,.021},{-29,.044,.014},{-27,.031,.023},{-24,.088,.032},
            {-21,.143,.036},{-18,.06,.019},{-16,.005,0},{-13,.008,0},
            {-11,.14,.063},{-9,.063,.014},{-6,.079,.016},{-4,.12,.053},
            {-2,.19,.092},{-1.55,.187,.119},{-1.25,.355,.11},{-.5,.356,.11},
            {-.19,.27,.06},{0,.18,.063},{.5,.049,.027},{1,.093,.027},
            {3,.073,.022},{6,.133,.059},{9,.066,.023},{11,.015,.008},
            {13,.049,.007},{15,.197,.066},{16,.091,.022},{17,.018,.003},
            {18,0,0},{21,-.022,0},{25,.021,.009},{28,.035,.008},{36,.007,.004},
            {39,0,0},{41,.084,.027},{42,.092,.037},{43,-.017,0}};
        array<array<float,2>,2690> lut;
        int j=0;
        for(int i=0;i<int(lut.size());i++){
            float d=i/16.f-125;
            while(j+2<int(size(profile)) && d>profile[j+1].d)j++;
            auto a=profile[j],b=profile[j+1];
            float t=clamp((d-a.d)/(b.d-a.d),0.f,1.f);
            lut[i]={lerp(a.shade,b.shade,t),lerp(a.polish,b.polish,t)};
        }
        return lut;
    }();
    static const auto metal=[](){
        array<array<float,3>,2048> lut;
        for(int i=0;i<2048;i++){
            C c=mix(bg,mix(ice,fg,.084),i/3072.-.03125);
            lut[i]={float(decode(c.r)),float(decode(c.g)),float(decode(c.b))};
        }
        return lut;
    }();
    auto surface=cairo_get_target(cr);
    int w=cairo_image_surface_get_width(surface),h=cairo_image_surface_get_height(surface);
    cairo_matrix_t inv;cairo_get_matrix(cr,&inv);cairo_matrix_invert(&inv);
    cairo_surface_flush(surface);
    auto bytes=cairo_image_surface_get_data(surface);
    int stride=cairo_image_surface_get_stride(surface);
    #pragma omp parallel
    {
        vector<float> depth(w),light(w);
        #pragma omp for
        for(int row=0;row<h;row++){
            float y=inv.y0+inv.yy*(row+.5);
            if(y<188)continue;
            fill(depth.begin(),depth.end(),44.f);
            auto scan=[&](float left,float right,auto evaluate){
                int start=max(0,int((left-inv.x0)/inv.xx)-1);
                int end=min(w,int((right-inv.x0)/inv.xx)+2);
                for(int i=start;i<end;i++)
                    evaluate(i,float(inv.x0+inv.xx*(i+.5)));
            };
            for(auto& a:runs){
                float margin=(a.r+44)*1.42f;
                if(y<min(a.y,a.v)-margin||y>max(a.y,a.v)+margin)continue;
                scan(min(a.x,a.u)-margin,max(a.x,a.u)+margin,[&](int i,float x){
                    if((x-a.x)*a.at+(y-a.y)*a.bt<0||(x-a.u)*a.ct+(y-a.v)*a.dt>0)return;
                    float side=(y-a.y)*a.tx-(x-a.x)*a.ty;
                    float d=abs(side)-a.r;
                    if(d<depth[i]){
                        depth[i]=d;
                        light[i]=side>0?a.light:-a.light;
                    }
                });
            }
            auto octagon=[&](float a,float b,float w,float h,float r){
                if(abs(y-b)>h+44)return;
                scan(a-w-44,a+w+44,[&](int i,float x){
                    float dx=abs(x-a)-w,dy=abs(y-b)-h;
                    float d=max({dx,dy,(dx+dy+r)*.70710678f});
                    if(d<depth[i]){depth[i]=d;light[i]=(b-y)/h*.8f;}
                });
            };
            octagon(825,745,370,300,142);
            octagon(1465,1635,311,235,112);
            if(abs(y-Y)<626)
                scan(X-626,X+626,[&](int i,float x){
                    float d=sqrtf((x-X)*(x-X)+(y-Y)*(y-Y))-582;
                    if(d<depth[i]){depth[i]=d;light[i]=(Y-y)/582;}
                });
            auto rgb=(float*)(bytes+row*stride);
            for(int i=0;i<w;++i){
                float d=depth[i];
                if(d>43)continue;
                auto [base,shine]=section[max(0,int((d+125)*16))];
                float value=base+shine*light[i];
                float x=inv.x0+inv.xx*(i+.5);
                value*=.925f+.069f*sinf(x*.017f+y*.002f)+.059f*cosf(x*.008f-y*.027f);
                auto metalColor=metal[clamp(int(96+value*3072),0,2047)];
                for(int k=0;k<3;k++)rgb[4*i+k]=metalColor[k];
            }
        }
    }
    cairo_surface_mark_dirty(surface);
}

// Copper edges on the shoulders, signal lines in the hollow of a tunnel.
void galleries() {
    milledWalls();
    save();
    box(0,188,3840,2000); cairo_clip(cr);
    cairo_set_line_join(cr,CAIRO_LINE_JOIN_MITER);
    for (int i=0;i<5;i++) {
        auto& road=passages[i];
        double width=road.half;
        line(road.axis,blue(.11),width*.59);
        line(road.axis,blue(.035),width*.59-4);
        line(road.axis,abyss,width*.34);
        line(road.axis,blue(.29),4);
        line(road.axis,blue(.51),1.5);
        for (int j=0; j+1<int(road.axis.size()); ++j) {
            P a=road.axis[j],v=road.axis[j+1]-a;
            double len=hypot(v.x,v.y);
            save();
            translate(a.x,a.y);
            rotate(atan2(v.y,v.x));
            for(int k=76;k<len-55;k+=119) {
                for(int side:{-1,1}) {
                    double y=(width-33)*side;
                    gradient(k-6,y-8,12,16,{{0,blue(.06)},{.17,blue(.19)},{.33,blue(.11)},
                        {.57,blue(.21)},{.92,blue(.054)},{1,blue(.32)}},false);
                    line(k-4,y,k+4,y,blue(.28),1.39);
                    line(k-3,y+2,k+3,y+2,bg,1.36);
                }
            }
            if(len>220) {
                double q=(i==0 && j==2)?len*.934:(i==2 && j==2)?.864*len:len*.58;
                glow(q,0,150,69,alpha(ice,.042));
                for(int side:{-1,1})glow(q-16,side*(width-24),205,26,alpha(ice,.016));
                line(q-83,0,q,0,ice,4.5);
                dot(q,0,4,fg);
                for (int k=1;k<4;k++)
                    rect(q-81-k*14,-2,7,4,blue(.68-.14*k));
            }
            restore();
        }
    }
    restore();
}

// Gold-plated ferrules terminate the two signal rails at each bulkhead.
void ferrule(double x,double y,int side) {
    save(); translate(x,y); scale(side,1);
    gradient(-28,-23,70,49,{{0,bg},{.41,abyss},{1,night}});
    Stops steel={{0,night},{.08,silk(.39)},{.14,blue(.16)},{.21,blue(.21)},
            {.29,blue(.33)},{.42,blue(.19)},{.54,blue(.11)},
            {.68,blue(.041)},{.87,blue(.13)},{1,night}};
    gradient(-25,-20,64,40,steel);
    for(int i=0;i<5;i++) {
        double u=-23+15*i;
        line(u,-19,u,19,abyss,5);
        gradient(u-2,-23,4,46,steel);
        line(u-1,-20,u-1,20,alpha(ice,.061),1.27);
        line(u-2,-17,u+1,-17,blue(.43),1.16);
    }
    dot(0,1,17,abyss);
    cairo_arc(cr,0,0,15,0,TAU);linear(-9,-11,9,11,{{0,silk(.62)},{.32,blue(.25)},
            {.56,blue(.19)},{.83,blue(.44)},{1,blue(.15)}});cairo_fill(cr);
    dot(0,0,12,night);
    arc(0,0,10,.1,2.7,blue(.44),1.19);
    dot(0,0,7,blue(.31));
    dot(0,0,5,ice);
    dot(-1,-1,2,silk(.91));
    glow(-6,0,129,81,alpha(ice,.042));
    restore();
}

void collar(double x,double y,double r,double sy,double lum) {
    save();
    translate(x,y);
    scale(r/100,sy*r/100);
    ellipse(0,16,101,22,abyss);
    ellipse(0,13,98,22,blue(.1));
    gradient(-98,0,196,18,{{0,bg},{.07,blue(.16)},{.3,blue(.22)},{.52,panel},{.84,bg},{1,edge}},false);
    auto band=[](double y,double w,double h,const Stops& metal) {
        save();translate(0,y);scale(w,h);cairo_arc(cr,0,0,1,0,TAU);restore();
        linear(-w,0,w,0,metal);cairo_fill(cr);
    };
    Stops brushed={{0,blue(.16)},{.033,blue(.42)},{.11,blue(.14)},{.26,edge},
        {.32,blue(.46)},{.39,blue(.17)},{.47,blue(.08)},{.52,blue(.18)},{.66,bg},
        {.84,blue(.22)},{.88,silk(.41)},{.928,blue(.14)},{1,bg}};
    band(10,99,23,brushed);
    oval(0,8,100,23,night,2.1);
    band(3,100,23,brushed);
    oval(0,4,100,23,blue(.33),2);
    band(0,99,22,brushed);
    oval(0,0,98,22,blue(.58*lum),1);
    oval(0,0,95,21,blue(.14),.74);
    oval(0,0,87,18.8,blue(.49),.84);
    ellipse(0,0,84,17,abyss);
    oval(0,0,84,17,blue(lum),2.8);
    band(2,76,13,brushed);
    oval(0,3,71,13,blue(lum*.5),1.45);
    ellipse(0,5,68,11,bg);
    glow(0,3,68,24,alpha(ice,lum*.054));
    for (int i=0;i<8;i++){
        double a=i*PI/4;
        ellipse(92*cos(a),19*sin(a),3.32,1.6,night);
        ellipse(92*cos(a),19*sin(a)-.45,2.1,1,silk(lum*.67));
    }
    glow(0,0,125,42,alpha(ice,.044*lum));
    restore();
}
void lift(double x,double y,double b,double r) {
    gradient(x-r,y,r*2,b-y,{{0,edge},{.035,blue(.4)},{.08,panel},{.23,blue(.22)},{.32,blue(.1)},
                              {.65,bg},{.87,blue(.15)},{.92,blue(.29)},{1,bg}},false);
    gradient(x-r*.73,y,1.46*r,b-y,{{0,night},{.1,blue(.12)},{.25,blue(.035)},
                                     {.8,bg},{.91,blue(.065)},{1,night}},false);
    line(x,y,x,b,blue(.55),3);
    for(int i:{-1,1}) {
        line(x+i*.62*r,y,x+i*.62*r,b,blue(.24),1.5);
        line(x+i*.35*r,y,x+i*.35*r,b,blue(.31),1.5);
        double side=x+i*.86*r;
        line(side,y,side,b,alpha(blue(.49),.57),1.5);
        line(side+i*2,y,side+i*2,b,alpha(abyss,.69),2);
        for(double a=y+62;a<b-41;a+=108) {
            gradient(side-3,a,6,38,{{0,blue(.36)},{.09,bg},{.87,blue(.09)},{1,blue(.19)}});
            line(side-2,a+7,side+2,a+7,blue(.37),1.32);
            line(side-2,a+11,side+2,a+11,blue(.23),1.32);
        }
    }
    for (int i:{0,1,2}) {
        double q=y+(b-y)*(.26+i*.24);
        double pulse=.76+.19*cos(x*.105+i*1.95);
        glow(x,q,r*1.5,106,alpha(ice,.042*pulse));
        rect(x-4,q-14,8,28,blue(pulse),2);
        rect(x-3,q+20,6,6,blue(.51*pulse));
    }
    gradient(x-r,y,r*2,b-y,{{0,abyss},{.026,alpha(abyss,.66)},{.11,alpha(abyss,0)},
                                 {.87,alpha(bg,0)},{1,alpha(ice,.056)}});
    collar(x,y,r*1.5,1,.78);
    collar(x,b,r*1.5,1,.89);
    glow(x,b-9,r*2.36,131,alpha(ice,.03));
}

// Through a milled hole the viewer can see the reverse of another board,
// interrupted by packages, hanging pins and a few far-off signal lights.
void farWall(double w,double h,int key) {
    gradient(-w,-h,2*w,2*h,{{0,abyss},{.27,panel},{.69,blue(.15)},{1,night}});
    glow(-w*.25,-h*.2,w*1.3,h*1.52,alpha(ice,key==8?.043:.018));
    // A second, unlit line of ribs in the gap between the packages.
    for(int i=-4;i<=4;i++) {
        double a=w*i*.205;
        rect(a,-h,21,2*h,alpha(bg,.36));
        rect(a,-h,2,2*h,alpha(ice,.011));
        for(int j=0;j<4;j++) {
            int row=(i*57+j*129+key*171)%447-227;
            rect(a+6,row,9,19,alpha(ice,.012));
            rect(a+6,row,9,2,alpha(ice,.041));
        }
    }
    for(int face:{-1,1}) {
        save(); scale(1,face);
        double x=-w;
        int i=key;
        while(x<w) {
            int a=(i*173+face*157+579)%229;
            double dx=26+a*.33;
            double y=h*(.38+a%37*.012);
            if(key==8 && x>-228 && x<73 && face==-1) y+=139;
            gradient(x,y,dx,h,{{0,blue(.071)},{.05,blue(.018+a%8*.004)},
                               {.9,blue(.011+a%5*.007)},{1,abyss}},false);
            rect(x+3,y,dx-6,2,blue(.12));
            if(i%2) {
                for (double py=y-20;py<y;py+=8)
                    rect(x+6,py,dx-12,7,panel);
                for (double px=x+8;px<x+dx-6;px+=9)
                    rect(px,y-20-a%31,2,20+a%31,panel);
            }
            for (int j=0;j<a%7;j++)
                rect(x+7+j*6,y+8,3,6,blue(.095+.06*(j%2)));
            if(a%3==1) {
                line(x+8,y,x+8,y-27,blue(.08),2);
                dot(x+8,y-27,2.7,blue(.48));
            }
            x+=dx+3+a%8;
            i++;
        }
        gradient(-w,h*.18,w*2,h*.82,{{0,alpha(abyss,0)},{.4,alpha(abyss,.46)},{1,alpha(bg,.89)}});
        restore();
    }
    glow(0,0,w*1.7,.42*h,alpha(ice,.016));
}

// In-scattering in a tapered shaft. A smoothly sampled field keeps even
// the faint edges of the penumbra continuous on 16-bit displays.
void shaft(double x,double y,double a,double b,double length,double dx,double light) {
    save();
    translate(x,y);
    if(length<0) { scale(1,-1); length=-length; }
    double left,top,right,bottom;
    cairo_clip_extents(cr,&left,&top,&right,&bottom);
    int r=ceil(1.55*max(a,b)+abs(dx));
    if(bottom>0 && top<length && right>-r && left<r) {
        int y0=max(0,int(floor(top))-2);
        int y1=min(int(ceil(length)),int(ceil(bottom))+2);
        auto field=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,2*r,y1-y0);
        auto data=cairo_image_surface_get_data(field);
        auto stride=cairo_image_surface_get_stride(field);
        float red=decode(ice.r),green=decode(ice.g),blue=decode(ice.b);
        for(int j=y0;j<y1;j++) {
            double t=(j+.5)/length;
            double radius=lerp(a,b,t);
            double strength=light*pow(max(0.,1.-t),1.3)*min(1.,(j+.5)/7.);
            auto row=reinterpret_cast<float*>(data+(j-y0)*stride);
            for(int i=-r;i<r;i++) {
                double u=(i+.5-dx*t)/radius;
                float energy=strength*exp(-4*u*u);
                *row++=energy*red;
                *row++=energy*green;
                *row++=energy*blue;
                *row++=energy;
            }
        }
        cairo_surface_mark_dirty(field);
        cairo_set_operator(cr,CAIRO_OPERATOR_ADD);
        cairo_set_source_surface(cr,field,-r,y0);
        cairo_pattern_set_filter(cairo_get_source(cr),CAIRO_FILTER_BILINEAR);
        box(-r,y0,r*2,y1-y0);
        cairo_fill(cr);
        cairo_surface_destroy(field);
    }
    restore();
}

void mote(double x,double y,double size,double light) {
    glow(x,y,size*9,size*9,alpha(ice,light*.22));
    dot(x,y,size,mix(blue(.3),fg,light));
}

void shadow(double x,double y,double w,double h,double a) {
    save();
    translate(x,y); scale(w,h);
    radial(0,0,1,{{0,alpha(abyss,a)},{.55,alpha(abyss,.83*a)},{1,alpha(abyss,0)}});
    box(-1,-1,2,2); cairo_fill(cr);
    restore();
}

// The last leaf floats a short distance over a dark connector bed.
void cradle(double b,bool main) {
    save();
    translate(0,b);
    for(int side:{-1,1}) {
        save(); scale(side,1);
        gradient(164,0,114,280,{{0,blue(.13)},{.15,blue(.24)},{.4,blue(.051)},
                              {.71,night},{1,blue(.19)}},false);
        for(int i=0;i<6;i++) rect(231+i*5,91,3,196,bg);
        restore();
    }
    gradient(-364,34,728,65,{{0,panel},{.17,blue(.12)},{.32,bg},{1,abyss}});
    for(int i=-17;i<=17;i++)
        gradient(i*20-6,64,12,24,{{0,edge},{.2,silk(.32)},{.37,blue(.09)},{1,night}});
    Points top={{-433,-23},{433,-23},{358,55},{-358,55}};
    path(top,true);
    linear(0,-23,0,55,{{0,bg},{.56,blue(.19)},{.93,blue(.13)},{1,blue(.24)}});
    cairo_fill(cr);
    outline(top,blue(.29),2.5);
    for(int i=-11;i<=11;i++)
        line(i*28,-18,i*30,53,blue(.31),1.7);
    shadow(0,13,475,49,.96);
    glow(0,37,589,33,alpha(ice,.088));
    line(-115,56,115,56,blue(.69),4);
    if(!main) {
        line(-53,56,53,56,ice,5);
        glow(0,60,183,75,alpha(ice,.13));
    }
    restore();
}

// A stack of individually bevelled glass table leaves. The rows continue
// from the shallow upper face onto the cut edges as laser-etched records.
void stack(double x,double y,double k,int n,int seed,bool main) {
    save();
    translate(x,y);
    scale(k,k);
    double gap=main?59:seed==0?101:86;
    double base=gap*(n-1)+112;
    cradle(base,main);
    for (int j=n-1;j>=0;j--) {
        save();
        translate(0,gap*j-(seed==5 && j==0?31:0));
        double l=(main?1.:.84)*(1-.144*j);
        // Glass thickness and the two chamfers projecting towards us.
        Points edgePts={{-375,24},{-375,74},{-322,112},{322,112},{375,74},{375,24}};
        path(edgePts,true);
        linear(-375,0,375,0,{{0,blue(.65*l)},{.012,blue(.2*l)},{.043,blue(.29*l)},
                {.055,blue(.19*l)},{.062,blue(.26*l)},{.069,blue(.73*l)},{.072,blue(.19*l)},
                {.09,blue(.11*l)},{.16,blue(.18*l)},{.19,blue(.095*l)},{.22,blue(.11*l)},
                {.3,blue(.07*l)},{.44,blue(.17*l)},{.46,blue(.1*l)},{.66,blue(.03*l)},
                {.73,blue(.087*l)},{.86,blue(.061*l)},{.92,blue(.16*l)},{.928,blue(.21*l)},
                {.93,blue(.58*l)},{.941,blue(.24*l)},{.96,blue(.13*l)},{.99,blue(.38*l)},{1,blue(.81*l)}});
        cairo_fill(cr);
        outline(edgePts,blue(.55*l),2.5);
        save();path(edgePts,true);cairo_clip(cr);
        gradient(-375,61,750,51,{{0,alpha(ice,.15*l)},{.09,alpha(ice,.038*l)},
            {.25,alpha(bg,0)},{.71,alpha(bg,.36)},{.87,alpha(bg,.79)},{.96,alpha(ice,.053*l)},
            {1,alpha(bg,.84)}});
        for(int side:{-1,1}){
            save();scale(side,1);
            auto edgeLine=[&](double y,C c,double weight) {
                line({{321,y},{375,y-40}},c,weight);
            };
            edgeLine(70,blue(.39*l),1.6);
            edgeLine(73,blue(.16*l),2.1);
            edgeLine(101,blue(.12*l),2.1);
            edgeLine(105,blue(.28*l),1.3);
            edgeLine(109,blue(.54*l),1.5);
            for(int i=0;i<7;i++){
                double x=333+5*i, y=80-(x-333)*.736;
                line(x,y,x,y+10,blue(.12*l),2.);
                line(x+.92,y,x+.92,y+8,blue(.36*l),.71);
            }
            glow(322,68,74,78,alpha(ice,.088*l));
            restore();
        }
        for(double x:{-313.,-308.,307.,312.}) line(x,80,x,96,blue(.38*l),1.25);
        restore();
        // Crisp labelling on the near edge, aligned across layers.
        string id=string(1,char('A'+seed))+"-"+to_string(10+seed*5+j);
        label(-292,96,id,main?28:33,silk(l));
        line(-187,76,-187,100,blue(.55*l),2);
        if (main) {
            const string data[]={" a97e20b4   s6"," 7fc8401d   s2"," ba391e75   s4"," b3f299a0   s7"};
            label(-162,95,data[j],24,blue(.84*l));
        } else {
            for(int i=0;i<4;i++) {
                double ix=-162+i*77;
                rect(ix,85,63,6,blue(.24*l));
                rect(ix,85,12+((seed+i*7+j*5)*35)%52,6,blue(.8*l));
            }
        }
        for(int i=0;i<9;i++) {
            double v=((i+2+j+seed)%4<2)?.73:.28;
            rect(170+i*10,78,4,18,blue(v*l));
        }
        dot(290,87,8,bg);
        ring(290,87,6.6,blue(.37*l),1.46);
        dot(290,87,4.35,blue(l));
        glow(290,87,22,17,alpha(ice,.083*l));
        double rear=(main && j==0)?-89:-53;
        Points top={{-375,24},{-336,rear+20},{-285,rear},{285,rear},
                    {336,rear+20},{375,24},{322,64},{-322,64}};
        path(top,true);
        linear(0,rear,0,64,{{0,blue(.24*l)},{.39,blue(.095*l)},{.82,blue(.145*l)},
            {.931,blue(.23*l)},{.953,blue(.15*l)},{1,blue(.39*l)}});
        cairo_fill(cr);
        outline(top,blue(.74*l),2.5);
        line({{-375,24},{-322,64},{322,64},{375,24}},mix(blue(l),silk(l),seed==0?.61:.16),3);
        line(-299,109,299,109,blue(.52*l),1.3);
        save();
        path(top,true); cairo_clip(cr);
        glow(-127,32,339,70,alpha(ice,.12*l));
        // Diffuse sky and the long reflection of the vertical lights.
        linear(-375,9,375,-47,{{0,alpha(ice,.03*l)},{.07,alpha(ice,.006*l)},
            {.13,alpha(ice,.054*l)},{.155,alpha(ice,.006*l)},{.31,alpha(bg,.29)},
            {.61,alpha(bg,.12)},{.8,alpha(ice,.006*l)},{.851,alpha(ice,.05*l)},
            {.867,alpha(ice,.014*l)},{1,alpha(ice,.038*l)}});
        box(-376,-92,752,158);cairo_fill(cr);
        for(int i=-4;i<=4;i++) line(i*(70+.128*(rear+53)),rear,i*85,64,blue(.38*l),1.6);
        for(int i=rear < -53 ? -2:0;i<6;i++) {
            double v=-42+18*i;
            line(-300-i*9,v,300+i*9,v,blue(.33*l),1.4);
            for(int col=-4;col<4;col++) {
                double ix=col*(72+i*2.3)+7;
                double len=12+((i*91+col*16+seed*89+103+540)*23)%54;
                rect(ix+1,v+10,len,2.6,alpha(bg,.49));
                rect(ix,v+7,len,3,blue((.39+(i*13+col*19+seed*5+90)%9*.036)*l));
            }
        }
        if(j>0){
            double front=112-gap+(j==1&&seed==5?-31:0);
            gradient(-375,rear,750,front-rear+14,{{0,alpha(abyss,.79)},{.74,alpha(abyss,.94)},
                    {.884,alpha(abyss,.89)},{.95,alpha(abyss,.31)},{1,alpha(abyss,0)}});
        }
        restore();
        glow(0,63,587,21,alpha(ice,.099*l));
        glow(-321,64,86,15,alpha(ice,.18*l));
        glow(321,64,79,14,alpha(ice,.13*l));
        line(-308,68,308,68,alpha(blue(.48*l),.61),1.19);
        line(-314,113,314,113,alpha(abyss,.82),2.84);
        restore();
    }
    restore();
}

void satellite(double x,double y,double w,double h,double r,int seed) {
    save();
    translate(x,y);
    auto bevel=[&](double d) {return cell(0,0,w-d,h-d,r-.586*d);};
    poly(bevel(2),bg);
    auto shell=[&](double d,double weight,const Stops& sections) {
        path(bevel(d),true);
        linear(-w,-.59*h,w,h*.74,sections);cairo_set_line_width(cr,weight);cairo_stroke(cr);
    };
    Stops brushed={{0,blue(.11)},{.14,blue(.24)},{.26,blue(.08)},{.31,blue(.19)},
        {.42,blue(.089)},{.53,blue(.16)},{.72,blue(.07)},{.79,blue(.15)},
        {.84,blue(.28)},{.93,blue(.11)},{1,blue(.07)}};
    shell(16,24,brushed);
    outline(bevel(6),blue(.094),3);
    outline(bevel(8),blue(.23),1);
    outline(bevel(11),alpha(bg,.45),2.3);
    outline(bevel(23),blue(.043),10);
    outline(bevel(26),blue(.107),1.4);
    outline(bevel(32),blue(.31),2);
    for(int i:{-1,1}) {
        save();scale(i,1);
        for(int j:{-1,1}) {
            save();scale(1,j);
            P a{w-r,h-16},b{w-16,h-r};
            for(double t:{.19,.77}) {
                P p=a+(b-a)*t;
                bolt(p.x,p.y,7,.74);
            }
            line({a+(b-a)*.29,a+(b-a)*.66},blue(.24),1.3);
            line(w-r-36,h-14,w-r-6,h-14,blue(.21),1.6);
            restore();
        }
        restore();
    }
    save();
    path(bevel(35),true); cairo_clip(cr);
    farWall(w,h,seed);
    shell(46,14,brushed);
    outline(bevel(50),blue(.24),2);
    outline(bevel(53),bg,2);
    outline(bevel(66),blue(.185),2);
    for(int i:{-1,1}) {
        save(); scale(i,1);
        gradient(w-82,-h,56,h*2,{{0,night},{.27,blue(.12)},{.48,blue(.045)},
                                     {.65,panel},{.96,blue(.28)},{1,bg}},false);
        for(int j=0;j<6;j++){
            gradient(w-82,j*38-100,12,16,{{0,blue(.5)},{.21,blue(.21)},
                                             {.71,blue(.32)},{1,blue(.12)}});
            line(w-78,j*38-96,w-74,j*38-96,panel,1.52);
        }
        restore();
    }
    shaft(0,52-h,seed==0?94:41,286,2*h,seed==0?-67:48,seed==0?.092:.065);
    if (seed==0) glow(-29,71-h,.95*w,h,alpha(fg,.053));
    else glow(15,48-h,.76*w,h*.73,alpha(ice,.092));
    for(int i=0;i<11;i++)
        mote((i*97+seed*53)%365-182,64-h+(i*53)%104,1.8+i%2,.16+.1*(i%5));
    double size=w/584;
    stack(0,-.21*h,size,3,seed,false);
    restore();
    line(-w+r,40-h,w-r,40-h,blue(.69),3);
    line(-90,41-h,90,41-h,seed?ice:fg,5);
    glow(0,44-h,w*.84,87,alpha(seed?ice:fg,.13));
    for(int i:{-1,1}) {
        save();scale(i,1);
        for(int j=0;j<5;j++) {
            rect(27*j+70,h-20,16,9,blue(.15+j*.032));
            if(j==0 || j==3) bolt(w-17,29*j-42,6,.83);
        }
        restore();
    }
    restore();
    ferrule(x-w,y,1);
    ferrule(x+w,y,-1);
}

void trail() {
    // A few records lift off the spindle and arc up towards the tablet.
    // Increase their spacing as they accelerate away from the stack.
    Points trail;
    for(int i=0;i<=70;i++) {
        double t=i/70.;
        double x=-211+148*t*t-29*sin(PI*t);
        double y=111-196*t-57*sin(.93*PI*t);
        trail.push_back({x,y});
    }
    path(trail); linear(-210,104,-63,-97,{{0,alpha(ice,.31)},
                    {.55,alpha(ice,.071)},{.77,alpha(fg,.17)},{1,alpha(ice,.066)}});
    cairo_set_line_width(cr,1.46); cairo_stroke(cr);
    for (int i:{3,5,9,13,19,28,36,46,54,60,65}) {
        P p=trail[i];
        double r=i==54?11:i==28?8:2.+i*.017;
        glow(p.x,p.y,r*10,r*10,alpha(ice,.24));
        if(i==28 || i==54) {
            save(); translate(p.x,p.y); rotate(i==28?.76:.57);
            C c=i==28?ice:fg;
            poly({{-r,-r},{r,-r},{r+3,-r-4},{-r+3,-r-4}},blue(.55));
            poly({{r,r},{r+3,r-4},{r+3,-r-4},{r,-r}},blue(.91));
            rect(-r,-r,2*r,2*r,blue(.51),1.45);
            frame(-r,-r,2*r,2*r,c,2.25,1);
            line(-r+4,0,r-5,0,ice,1.3);
            line(-r+4,4,0,4,ice,1.3);
            line(-r+4,-4,r-5,-4,ice,1.3);
            restore();
        } else dot(p.x,p.y,r,ice);
    }
    glow(-211,116,199,49,alpha(ice,.21));
    glow(-68,-84,169,162,alpha(ice,.095));
}

// The first centimetres of the archive reflect the feet. Match the
// plane to both points of contact, then spread the reflection slightly
// along the rows cut through the glass.
struct Reflection {
    static constexpr int w=264,h=104;
    cairo_surface_t* film;
    Reflection(){
        film=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,w,h);
        auto previous=cr;
        cr=cairo_create(film);
        cairo_matrix_t mirror;
        cairo_matrix_init(&mirror,1,.210526,0,-1,63,254.42-101);
        cairo_transform(cr,&mirror);
        rabbit(83,137,600,0,true);
        cairo_destroy(cr);
        cr=previous;
        cairo_surface_flush(film);
        float* pixels=(float*)cairo_image_surface_get_data(film);
        vector<float> temp(w*h*4);
        for(int pass=0;pass<2;pass++) {
            float* from=pass?temp.data():pixels;
            float* to=pass?pixels:temp.data();
            int r=pass?14:8;
            vector<float> kernel(r*2+1);
            float sum=0;
            for(int k=-r;k<=r;k++)sum+=(kernel[k+r]=expf(-4.5f*k*k/(r*r)));
            for(float& k:kernel)k/=sum;
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                int i=4*(y*w+x);
                for(int j=0;j<4;j++)to[i+j]=0;
                for(int k=-r;k<=r;k++){
                    int u=x+(pass?0:k),v=y+(pass?k:0);
                    if(u<0||v<0||u>=w||v>=h)continue;
                    for(int j=0;j<4;j++)to[i+j]+=kernel[k+r]*from[4*(v*w+u)+j];
                }
            }
        }
        cairo_surface_mark_dirty(film);
    }
    ~Reflection(){cairo_surface_destroy(film);}
};

// Diamond-turned steel around the cutaway. Sample in polar coordinates
// at the actual render resolution to preserve the narrow grooves. A
// grazing light picks up the turned faces at different azimuths.
void flange() {
    auto canvas=cairo_get_target(cr);
    int w=cairo_image_surface_get_width(canvas),h=cairo_image_surface_get_height(canvas);
    cairo_matrix_t inverse;cairo_get_matrix(cr,&inverse);cairo_matrix_invert(&inverse);
    cairo_surface_flush(canvas);
    auto dst=cairo_image_surface_get_data(canvas);
    int stride=cairo_image_surface_get_stride(canvas);
    static const auto alloy=[](){
        array<array<float,3>,512> samples;
        for(int i=0;i<512;i++){
            C c=mix(bg,mix(ice,fg,.21),i/512.);
            samples[i]={float(decode(c.r)),float(decode(c.g)),float(decode(c.b))};
        }
        return samples;
    }();
    static const auto profile=[](){
        // Radius, diffuse and reflected sky as seen in a radial section.
        struct Stop {float r,base,sky;};
        const Stop stops[]={{521,.22,.17},{524,.42,.35},{526,.53,.36},{528,.19,.21},
            {530,.095,.31},{531,.05,.22},{533,.039,.03},{536,.051,.03},{537,.055,.19},
            {539,.28,.32},{540,.177,.33},{542,.058,.23},{544,.031,.012},
            {547,.057,.052},{548,.132,.12},{549,.09,.14},{564,.065,.12},
            {566,.09,.26},{567,.18,.29},{568,.073,.04},{570,.035,.01},
            {571,.035,.09},{572,.083,.28},{573,.16,.22},{575,.069,.17},
            {577,.035,.08},{578,.016,.04},{580,.015,.01}};
        array<array<float,2>,961> table;
        int j=0;
        for(int i=0;i<=960;i++) {
            float r=521+i/16.f;
            while(j+2<int(size(stops))&&stops[j+1].r<r)j++;
            auto a=stops[j],b=stops[j+1];
            float t=clamp((r-a.r)/(b.r-a.r),0.f,1.f);
            table[i]={lerp(a.base,b.base,t),lerp(a.sky,b.sky,t)};
        }
        return table;
    }();
    #pragma omp parallel for
    for(int j=0;j<h;j++){
        float y=inverse.y0+inverse.yy*(j+.5);
        if(abs(y)>=580)continue;
        int l=max(0,int((-580-inverse.x0)/inverse.xx)-1);
        int u=min(w,int((580-inverse.x0)/inverse.xx)+1);
        float* row=(float*)(dst+j*stride);
        for(int i=l;i<u;i++){
            float x=inverse.x0+inverse.xx*(i+.5);
            float d=x*x+y*y;
            if(d<521*521||d>580*580)continue;
            float r=sqrtf(d);
            auto [base,polish]=profile[int(16*(r-521))];
            float roll=.27f+.18f*sinf(.37f*r);
            float a=(x-1.48f*y)/r,b=(x*roll+y)/r,c=(x+.66f*y)/r;
            float reflection=.23f*expf(-2*a*a)+.72f*expf(-38*a*a)+
                .7f*expf(-48*b*b)+.37f*expf(-4*c*c)+.27f*expf(-177*c*c);
            float grooves=1+.071f*sinf(5.8f*r)+.052f*sinf(3.61f*r);
            float value=(base+polish*reflection)*grooves*(.86f-.16f*y/r);
            auto m=alloy[clamp(int(value*512),0,511)];
            for(int k=0;k<3;k++)row[4*i+k]=m[k];
        }
    }
    cairo_surface_mark_dirty(canvas);
}

void vault() {
    save();
    translate(X,Y);
    // Further swages recede upwards into the darkness of the barrel.
    dot(0,0,579,night);
    flange();
    save();
    cairo_arc(cr,0,0,522,0,TAU); cairo_clip(cr);
    farWall(530,530,8);
    ring(0,-13,492,blue(.08),26);
    ring(0,-13,497,blue(.15),2);
    ring(0,-13,496,night,1.3);
    ring(0,-13,489,blue(.26),2);
    ring(0,-13,477,blue(.16),3);
    ring(0,-31,442,blue(.16),3);
    for(int k=0;k<120;k++){
        double a=PI*k/60;
        P v={cos(a),sin(a)};
        line({v*486+P{0,-13},v*521},blue(.074+(k%3)*.024),2.2);
    }
    for (int side:{-1,1}) {
        save();
        scale(side,1);
        gradient(412,-234,25,492,{{0,bg},{.4,blue(.23)},{.47,blue(.07)},{1,bg}},false);
        line(389,-276,389,283,blue(.21),1.5);
        for(int i=0;i<10;i++)
            rect(412,i*33-150,6,12,blue(i%4?.25:.47));
        glow(462,14,88,359,alpha(ice,.061));
        restore();
    }
    shaft(0,-519,211,486,986,-93,.214);
    shaft(-91,-511,19,72,746,-97,.088);
    shaft(98,-511,25,65,955,29,.058);
    int i=0;
    for(P p:Points{{-247,-115},{-131,-241},{-342,66},{-80,-189},{58,-315},{94,-226},
                   {166,-201},{244,-125},{287,-103},{232,15},{326,-196},{309,-9},
                   {-247,-196},{-345,-53},{-105,-98},{-283,-99},{-320,-181},
                   {-49,-256},{172,-319},{-73,-316},{159,-301},{-139,-289},{38,-217}}) {
        mote(p.x,p.y,1.6+(i*51)%13*.152,.14+(i%7)*.064);
        ++i;
    }
    // Glass below the little archivist.
    stack(0,116,1,4,2,true);
    static Reflection reflected;
    save();
    box(-63,101,Reflection::w,78);cairo_clip(cr);
    cairo_set_source_surface(cr,reflected.film,-63,101);
    cairo_paint_with_alpha(cr,.27);
    restore();
    glow(48,121,290,77,alpha(fg,.047));
    glow(76,156,133,59,alpha(fg,.056));
    glow(-101,92,128,44,alpha(ice,.03));
    shadow(87,139,182,43,.76);
    shadow(109,143,96,23,.79);
    shadow(17,129,51,11,.97);
    shadow(93,137,54,12,.97);
    shadow(17,129,39,4.7,.96);
    shadow(93,137,42,5.3,.97);
    glow(101,155,65,38,alpha(fg,.024));
    glow(24,148,61,33,alpha(ice,.019));
    shadow(-204,131,125,32,.58);
    collar(-210,115,84,.76,.96);
    shaft(-210,115,43,73,-229,34,.12);
    trail();
    rabbit(83,137,600,0,true);
    restore();
    // Recessed witness marks on the face of the ring.
    for(int i=0;i<96;i++) {
        if(i==0 || i==47 || i==48 || i==35 || i==36 || i==15 || i==16) continue;
        save();rotate(i*TAU/96);
        if(i%12==0) {
            bolt(557,0,10,1);
        } else if(i%12==1 || i%12==11) {
            line(546,0,566,0,blue(.32),1.8);
        } else {
            gradient(550,-6,12,12,{{0,bg},{.12,blue(.09)},{.21,blue(.17+.054*(i%2))},
                {.59,blue(.12)},{.76,bg},{.89,blue(.2)},{1,blue(.28)}},false);
            line(552,-5,552,5,blue(.29),1.27);
        }
        restore();
    }
    for (int side:{-1,1}) {
        save(); scale(side,1);
        arc(0,0,525,-.33,.47,blue(.72),4);
        arc(0,0,525,-.12,.21,ice,5);
        glow(525,0,104,304,alpha(ice,.051));
        restore();
    }
    restore();
    // The open via and its flanged rings at both ends.
    lift(X,187,518,111);
    collar(X,523,185,.88,.9);
    ellipse(X,533,127,23,blue(.47));
    oval(X,533,127,23,ice,4);
    glow(X,537,336,134,alpha(ice,.4));
    glow(X,540,740,411,alpha(ice,.047));
    ferrule(2078,1060,1);
    ferrule(3240,1000,-1);
    ferrule(2252,1455,1);
    ferrule(2955,1542,-1);
}

} // namespace warren

void scene() {
    using namespace warren;
    surface();
    laminate();
    galleries();
    lift(214,564,1570,49);
    lift(1924,1060,1635,44);
    lift(3470,1303,1682,53);
    shadow(1465,1920,103,46,.69);
    lift(1465,1900,2200,50);
    collar(3730,720,55,1,.76);
    satellite(825,745,370,300,142,0);
    satellite(1465,1635,311,235,112,5);
    vault();
}
