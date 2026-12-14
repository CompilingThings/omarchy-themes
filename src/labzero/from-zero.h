// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The lake. Its two shores form the silhouettes that were visible through
// the lab window. Warm light enters very low behind the farthest ridge.
namespace dawn {
constexpr double horizon=1448, ox=1218, oy=1503;
constexpr double outer=702,bore=578,aspect=133/outer;
constexpr double filament=bore+(outer-bore)*9/108;
const C sunrise=mix(fg,ear,.44);
static mt19937 dice;
double random(){return dice()/4294967296.;}
double range(double l,double h){return lerp(l,h,random());}
double bell(double t){return exp(-t*t);}

void star(double x,double y,double s,C c,double power){
    save();translate(x,y);
    glow(0,0,s*13,s*13,alpha(c,power*.23));
    glow(0,0,s*4,s*4,alpha(c,power*.66));
    for(int i=0;i<4;i++){
        double l=(i%2?7:10)*s;
        linear(0,0,l,0,{{0,alpha(c,.73*power)},{.2,alpha(c,.21*power)},{1,alpha(c,0)}});
        path({{0,-s*.27},{l,0},{0,s*.27}},true);cairo_fill(cr);
        rotate(PI/2);
    }
    dot(0,0,s,alpha(c,power));
    restore();
}
void sky(){
    linear(0,0,0,horizon,{{0,DARKER_BACKGROUND},{.28,bg},{.56,panel},{.78,mix(panel,ice,.24)},
                            {.94,mix(ice,fg,.46)},{1,sunrise}});
    cairo_paint(cr);
    glow(1850,1394,1752,648,alpha(sunrise,.24));
    glow(2194,1030,2734,1124,alpha(ice,.049));
    // Wind pulls long plumes of ice crystals off short, rising tufts.
    // Integrate their opacity together before lighting the lower edge.
    constexpr int first=455,rows=700;
    vector<float> veil(3840*rows);
    auto cirrus=[&](double x,double y,double w,double h,double slope,int count,double v){
        for(int j=0;j<count;j++){
            double t=range(-1,1),a=x+w*range(-.64,.39),b=a+w*range(.11,.72);
            double breadth=range(.044,.23)*h,shear=range(-1.32,.73);
            double depth=range(.29,1.3)*v*bell(t*1.6);
            for(int i=max(0,int(ceil(a)));i<min(b,3840.);i++){
                double s=(i-a)/(b-a),hook=6*s*(1-s)*(1-s);
                double yy=y+(i-x)*slope+h*(.78*t+hook*shear-s*.32);
                double width=(1+breadth*(1.35-s));
                double mass=depth*hook;
                for(int k=max(first,int(yy-width));k<min(first+rows,int(yy+width+1));k++){
                    double u=abs(yy-k)/width;
                    if(u>=1)continue;
                    double q=(1-u*u);
                    veil[(k-first)*3840+i]+=mass*q*q;
                }
            }
        }
    };
    cirrus(442,696,1690,82,-.065,81,.009);
    cirrus(82,785,907,42,-.071,54,.011);
    cirrus(899,900,1570,34,-.023,44,.022);
    cirrus(3431,742,1260,67,.056,96,.012);
    cirrus(2911,927,2120,61,.021,65,.018);
    cirrus(1684,1023,1250,33,.006,75,.031);
    auto sheet=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,3840,rows);
    cairo_surface_flush(sheet);
    auto dest=cairo_image_surface_get_data(sheet);
    C pink=mix(ear,fg,.53);
    for(int j=0;j<rows;j++){
        float* dst=(float*)(dest+j*cairo_image_surface_get_stride(sheet));
        for(int i=0;i<3840;i++,dst+=4){
            double mass=veil[j*3840+i];
            if(!mass)continue;
            double exposed=exp(-36*veil[min(rows-1,j+5)*3840+i]);
            C tint=mix(ice,pink,.25+.74*exposed);
            dst[3]=(1-exp(-mass))*(.31+.56*exposed);
            dst[0]=decode(tint.r)*dst[3];dst[1]=decode(tint.g)*dst[3];dst[2]=decode(tint.b)*dst[3];
        }
    }
    cairo_surface_mark_dirty(sheet);
    save();cairo_set_source_surface(cr,sheet,0,first);cairo_paint(cr);restore();
    cairo_surface_destroy(sheet);
    // The dark top margin has no stars or continuation of the axes.
    for(int i=0;i<227;i++){
        double x=range(20,3820),y=range(95,990);
        double a=range(.07,.45)*clamp((y-82)/234.,0.,1.);
        double r=range(.84,2.33);
        if(i%13==0)star(x,y,r*1.62,ice,.55);
        else dot(x,y,r,alpha(i%3?ice:fg,a));
    }
}
// Fold a polyline into a rock ridge. The authored breakpoints remain
// fixed. Each split perturbs the vertical coordinate only.
void split(vector<P>& out,P a,P b,double rough){
    double w=b.x-a.x;
    if(w<1.51){out.push_back(b);return;}
    double t=range(.31,.69);
    P p{a.x+w*t,lerp(a.y,b.y,t)+range(-1.,1.)*rough*pow(w,.67)};
    split(out,a,p,rough);split(out,p,b,rough);
}
vector<P> ridge(const vector<P>& spine,double rough){
    vector<P> shape{spine[0]};
    for(size_t i=1;i<spine.size();i++)split(shape,spine[i-1],spine[i],rough);
    return shape;
}

struct Light {
    float r,g,b;
    Light operator+(Light c)const{return {r+c.r,g+c.g,b+c.b};}
    Light operator*(float s)const{return {r*s,g*s,b*s};}
};
Light energy(C c){return {float(decode(c.r)),float(decode(c.g)),float(decode(c.b))};}
Light blend(Light a,Light b,float t) {return a*(1-t)+b*t;}
double sat(double x){return clamp(x,0.,1.);}
double smooth(double x){x=sat(x);return x*x*(3-2*x);}

struct View {
    float* first;
    int w,h,stride;
    explicit View(cairo_surface_t* s) {
        cairo_surface_flush(s);
        first=(float*)cairo_image_surface_get_data(s);
        stride=cairo_image_surface_get_stride(s)/4;
        w=cairo_image_surface_get_width(s);
        h=cairo_image_surface_get_height(s);
    }
    float* pixel(int x,int y) const{return first+stride*y+x*4;}
    Light colour(int x,int y) const {
        auto p=pixel(x,y);
        return {p[0],p[1],p[2]};
    }
    Light sample(double x,double y)const{
        x=clamp(x,0.,w-1.01); y=clamp(y,0.,h-1.01);
        int i=x,j=y;
        float dx=x-i,dy=y-j;
        return blend(blend(colour(i,j),colour(i+1,j),dx),
                     blend(colour(i,j+1),colour(i+1,j+1),dx),dy);
    }
    Light over(Light background,double x,double y)const{
        if(y<0 || y>=h-1)return background;
        x=clamp(x,0.,w-1.01);
        int i=x,j=y;
        float dx=x-i,dy=y-j;
        float a=lerp(lerp(pixel(i,j)[3],pixel(i+1,j)[3],dx),
                     lerp(pixel(i,j+1)[3],pixel(i+1,j+1)[3],dx),dy);
        return a>0?sample(x,y)+background*(1-a):background;
    }
    void set(int x,int y,Light c){
        auto p=pixel(x,y);
        p[0]=c.r;p[1]=c.g;p[2]=c.b;p[3]=1;
    }
};

// The high country is a set of reliefs. Each one keeps its drawn skyline,
// but advances toward the camera along folded strata with incised runnels.
// Store the depth profile separately so the morning light can rake across
// it and so adjacent crags can cast shadows onto the faces below them.
struct Cliff {
    static constexpr int W=3840,top=590,H=865;
    vector<float> z;
    vector<float> ridgeLine,crest,foot,tilt;
    static double at(const vector<float>& line,double x){
        x=clamp(x,0.,W-1.01);
        int i=x;
        return lerp(line[i],line[i+1],float(x-i));
    }
    static vector<float> smoothed(const vector<float>& in,int radius){
        vector<double> sum{0};
        vector<float> result;
        for(float x:in)sum.push_back(sum.back()+x);
        for(int i=0;i<W;i++){
            int l=max(0,i-radius),r=min(W,i+radius+1);
            result.push_back((sum[r]-sum[l])/(r-l));
        }
        return result;
    }
    Cliff(const vector<P>& edge):z(W*H),ridgeLine(W,1700){
        for(int i=1;i<int(edge.size());i++){
            auto p=edge[i-1],q=edge[i];
            for(int x=max(0,int(ceil(p.x)));x<min(double(W),q.x);x++)
                ridgeLine[x]=lerp(p.y,q.y,(x-p.x)/(q.x-p.x));
        }
        crest=smoothed(ridgeLine,17);
        foot=smoothed(smoothed(crest,96),47);
        // Joint planes lean in different directions along the divide.
        for(int x=0;x<W;){
            double a=x?tilt.back():.14;
            double b=range(-.57,.57);
            int n=int(range(135,471));
            for(int j=1;j<=n;j++,x++)
                tilt.push_back(lerp(a,b,smooth(double(j)/n)));
        }
        #pragma omp parallel for
        for(int j=0;j<H;j++)for(int x=0;x<W;x++){
            double y=j+top,depth=y-foot[x],d=y-ridgeLine[x];
            double u=x+tilt[x]*depth;
            double shift=clamp(depth*.42,-21.,77.);
            double main=at(foot,u)-at(crest,u);
            double spur=at(foot,u-shift)-at(crest,u-shift);
            z[j*W+x]=depth*.82+main*.69+spur*.32+min(0.,d*.27);
        }
        // Buttresses split as they descend from the crest. Secondary spurs
        // break off at different heights and are buried again in the scree.
        for(int pass=0;pass<3;pass++){
            int count=pass==0?311:pass==1?1914:10144;
            for(int i=0;i<count;i++){
                double u=range(0,W);
                int row=max(0,int(at(ridgeLine,u)-top+range(-91,pass==0?70:238)));
                int n=int(pass==0?range(121,363):pass==1?range(49,188):range(12,62));
                double radius=range(.11,.39)*n,relief=range(-.35,.62)*radius;
                double skew=range(.26,1.64),run=range(-.94,.91),turn=range(-.65,.67);
                double spread=range(.39,1.22),end=range(.44,.75);
                for(int j=row;j<min(row+n,H);j++){
                    double t=double(j-row)/n;
                    double x=u+n*t*(run+turn*t);
                    double width=radius*(.14+spread*t+min(1.2*t,.39));
                    double a=1/(width*skew),b=1/(width*(2-skew));
                    double d=relief*min(t*4.,1.)*min(1.,(1-t)/(1-end));
                    for(int k=max(0,int(ceil(x-1/a)));k<=min(W-1,int(x+1/b));k++)
                        z[j*W+k]+=d*(1.-(k<x?(x-k)*a:(k-x)*b));
                }
            }
        }
        // Fractures crossing those ribs expose ledges. Each bed has its
        // own dip, wedge angle and a jagged lower edge.
        for(int i=0;i<4883;i++){
            int x=int(range(0,W));
            double y=at(ridgeLine,x)-top+range(-48,256);
            double length=range(12,109),thickness=range(1,9);
            double slope=range(-.51,.43),height=thickness*range(-.39,.23);
            for(int k=x;k<min(double(W),x+length);k++){
                double t=(k-x)/length;
                double dz=height*4*t*(1-t);
                y+=slope+range(-.64,.64);
                for(int j=max(0,int(y));j<min(double(H),y+thickness);j++)
                    z[j*W+k]+=dz*min(1.,(j+1-y)*1.42)*(1.-max(0.,j-y)/thickness);
            }
        }
        // Carve along the downhill projection. Incisions grow together
        // at concave folds. The larger beds leave shoulders on both banks.
        for(int pass=0;pass<2;pass++){
            for(int i=0;i<(pass?6300:830);i++){
                double x=range(2,W-2);
                int row=max(1,int(ridgeLine[int(x)]-top+range(-25,pass?285:65)));
                int span=int(pass?range(12,144):range(64,365));
                double width=pass?range(.7,3.1):range(4,17);
                double strength=width*range(.22,.94);
                double carry=range(-.2,.2);
                for(int j=row;j<min(H,row+span) && x>1 && x<W-2;j++){
                    int left=int(x)-int(width),right=int(x)+int(width)+1;
                    auto values=z.data()+W*j;
                    double t=(j-row)/double(span);
                    double slope=(values[min(W-1,right)]-values[max(0,left)])/(right-left);
                    double d=(1.-t*t)*min(1.,t*6+.13);
                    carry=carry*.82+.18*(-tilt[int(x)]-.62*clamp(slope,-1.,1.)+range(-1.,1.));
                    double r=width*(.64+t*.76);
                    for(int k=max(0,int(x-r));k<=min(W-1,int(x+r));k++){
                        double q=abs(k-x)/r;
                        values[k]-=max(0.,1.-q)*strength*d;
                    }
                    x+=carry;
                }
            }
        }
    }
    double depth(double x,double y)const{
        x=clamp(x,0.,W-1.001); y=clamp(y-top,0.,H-1.001);
        int i=x,j=y;
        auto a=z.data()+j*W+i;
        return lerp(lerp(a[0],a[1],x-i),lerp(a[W],a[W+1],x-i),y-j);
    }
    double visibility(double x,double y,double z0,double dir)const{
        // Sample increasingly broad patches of the sky at grazing incidence.
        double slope=-1.;
        for(double d=3; d<323;d=d*1.43+1){
            double u=x+d*dir,v=y-.23*d;
            if(u<0||u>W-1)break;
            if(v<at(ridgeLine,u))continue;
            slope=max(slope,(depth(u,v)-z0)/d);
        }
        return smooth((.22-slope)*1.51);
    }
};

void mountains(vector<P> spine,C stone,C foot,double rough,double snow,double h){
    auto edge=ridge(spine,rough);
    Cliff cliff(edge);
    auto s=cairo_get_target(cr);
    View pixels(s);
    double scale=pixels.w/3840.;
    Light rock=energy(stone),mist=energy(foot);
    Light rose=energy(mix(ear,fg,.35)),blue=energy(ice);
    // The snow and the dry rock reflect very different amounts of skylight.
    // At the silhouette the sun catches the crest even on the lee side.
    #pragma omp parallel for
    for(int j=int(Cliff::top*scale);j<int(h*scale);j++){
        for(int i=0;i<pixels.w;i++){
            double x=(i+.5)/scale,y=(j+.5)/scale;
            double a=y-Cliff::at(cliff.ridgeLine,x);
            if(a<-.5/scale)continue;
            double d=cliff.depth(x,y);
            double nx=(cliff.depth(x-.92,y)-cliff.depth(x+.92,y))*.54;
            double ny=(cliff.depth(x,y+.96)-cliff.depth(x,y-.96))*.52;
            double l=1./sqrt(1+nx*nx+ny*ny);
            double sx=(1900-x)/sqrt((1900-x)*(1900-x)+260*260);
            double cosine=max(0.,(nx*sx+.23*ny-.28-.41*(1-abs(sx)))*l);
            double sun=cosine>0?cliff.visibility(x,y,d,sx)*cosine:0;
            double concavity=.5*(cliff.depth(x-5,y)+cliff.depth(x+5,y))-d;
            double basin=.5*(cliff.depth(x-26,y)+cliff.depth(x+26,y))-d;
            double burial=smooth((a-21)/221);
            double up=sat(ny*l);
            double mantle=smooth((up-.48)*3.17+concavity*.14+clamp(basin*.034,-.24,.36));
            double snowline=smooth((1250-y)/355)*snow;
            double frost=snowline*(.05+1.22*mantle);
            double sky=.42+.51*up+.23*sat(.92-concavity*.36);
            double lambert=(sun*.85+smooth(1-a/4)*.11)*snow*(1.-burial*.78);
            double t=smooth((y-908.)/555);
            auto col=rock*(sky*.92)+blue*(frost*.24*sky)+rose*(lambert*(.48+1.31*frost));
            col=blend(col,mist,t*.75+.19*burial);
            // The western headland falls in the shadow of the ridge
            // behind the camera. It frames the scientist against the sky.
            double shade=bell((x-853+.15*(y-1000))/246)*bell((y-1080)/292);
            col=blend(col,rock*.29+blue*.019,shade*.94);
            double cov=sat(.5+a*scale);
            pixels.set(i,j,blend(pixels.colour(i,j),col,cov));
        }
    }
    cairo_surface_mark_dirty(s);
}

// Sparse top branches, skirted clumps farther down and a few broken spires.
void tree(double x,double y,double h,C col){
    double lean=range(-.063,.063)*h;
    double width=range(.077,.157);
    vector<P> bough;
    auto point=[&](double t,double side){
        return P{x+lean*(1-t)+side,y-h*(1-t)};
    };
    bough.push_back(point(-.05,0));
    for(int k:{-1,1}){
        vector<P> side;
        for(double t=.034;t<1;t+=range(.035,.125)){
            double l=min(t*1.26,.85)*h*width*range(.41,1.42);
            side.push_back(point(t,l*.13*k));
            if(l>2.8) {
                side.push_back(point(t+.064,l*.61*k));
                side.push_back(point(t+.048,l*.38*k));
            }
            side.push_back(point(t+range(.058,.169),l*k));
            side.push_back(point(t+range(.034,.093),l*.19*k));
        }
        if(k==1)reverse(side.begin(),side.end());
        bough.insert(bough.end(),side.begin(),side.end());
        if(k<0)bough.push_back(point(1.11,0));
    }
    poly(bough,col);
}
void pines(vector<P> line,double low,double height,C col){
    for(int row=0;row<3;row++) {
        auto ledge=ridge(line,.42);
        C c=mix(col,ice,(2-row)*.039);
        for(auto& p:ledge)p.y=lerp(p.y,low,.239*row);
        auto bank=ledge;
        bank.push_back({bank.back().x,low});bank.push_back({bank.front().x,low});
        linear(0,low-321,0,low,{{0,c},{.7,c},{1,mix(c,ice,.059)}});
        path(bank,true);cairo_fill(cr);
        double end=ledge.back().x;
        int i=1;
        for(double x=ledge[0].x;x<end;x+=range(1.7,4.8)+height*.018){
            while(i+1<int(ledge.size())&&x>ledge[i].x)i++;
            P a=ledge[i-1],b=ledge[i];
            double y=lerp(a.y,b.y,(x-a.x)/(b.x-a.x));
            if(y>=low-4)continue;
            double size=height*clamp((low-y)/128.,.12,1.)*range(.42,1.19);
            tree(x,y+size*.17,size,mix(c,ice,range(0,.042)));
        }
    }
}
void shore(){
    auto base=[](double t){return mix(bg,ice,t);};
    mountains({{-50,841},{552,998},{819,954},{983,1035},{1288,991},{1499,1113},{1715,1082},
               {1890,1175},{2014,1150},{2215,1087},{2270,1112},{2583,965},{2738,1080},{3192,887},{3890,851}},
               mix(bg,ice,.58),mix(ice,sunrise,.56),.81,.29,horizon);
    mountains({{-40,931},{287,843},{367,861},{518,791},{641,903},{770,918},{886,1025},{1090,1031},
               {1280,1136},{1375,1122},{1482,1184},{1728,1206},{1887,1241},{2011,1220},{2371,1124},
               {2404,1149},{2537,1125},{2834,939},{2910,978},{3155,789},{3260,895},{3483,922},{3874,809}},
               base(.285),base(.66),.97,.54,horizon);
    glow(1895,1315,781,286,alpha(ear,.24));
    glow(1895,1334,937,72,alpha(sunrise,.38));
    glow(1895,1334,295,154,alpha(sunrise,.38));
    mountains({{-40,834},{169,877},{409,1052},{544,1033},{744,924},{842,956},{930,996},
               {1140,1179},{1376,1258},{1526,1327},{1750,1320},{1900,1354},{2280,1276},{2688,1172},
               {2760,1181},{3049,1085},{3199,950},{3298,995},{3460,890},{3500,921},{3742,701},{3900,785}},
               base(.167),base(.39),.71,.29,horizon);
    glow(1807,1319,1509,332,alpha(sunrise,.118));
    glow(1696,1345,572,188,alpha(sunrise,.18));
    mountains({{-30,887},{126,975},{349,1126},{517,1116},{759,1199},{901,1278},{1179,1307},{1722,1448}},
              base(.096),base(.28),.68,0,horizon);
    mountains({{1501,1448},{2120,1368},{2341,1317},{2678,1297},{2796,1255},{3013,1223},{3198,1090},
               {3265,1102},{3566,927},{3899,888}},base(.094),base(.24),.85,.12,horizon);
    glow(2008,1391,2421,198,alpha(ice,.064));
    glow(1895,1377,952,136,alpha(ear,.132));
    glow(391,1267,952,179,alpha(ice,.025));
    glow(3426,1212,1087,262,alpha(ice,.022));
    pines({{-10,1109},{145,1161},{239,1224},{514,1280},{696,1280},{860,1341},{1301,1448}},1448,49,base(.154));
    pines({{2282,1448},{2639,1387},{2965,1358},{3161,1274},{3343,1261},{3501,1178},{3890,1066}},1448,56,base(.094));
    glow(1851,1436,1822,234,alpha(sunrise,.154));
    glow(291,1323,935,313,alpha(ice,.019));
    glow(3657,1358,1112,273,alpha(ice,.017));
}

// The landscape is a radiance map for the lake as well as the view above
// the horizon. Keep it between strips and leave the chart out of its sky.
struct Vista {
    cairo_surface_t* country;
    cairo_surface_t* shorelines;
    cairo_surface_t* bunny;
    static constexpr int bankTop=1040;
    int scale;
    explicit Vista(int density):scale(density){
        country=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,3840*scale,horizon*scale);
        auto master=cr;
        cr=cairo_create(country);
        cairo_scale(cr,scale,scale);
        dice.seed(9744);
        sky();shore();
        cairo_destroy(cr);
        shorelines=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,3840*scale,(1510-bankTop)*scale);
        cr=cairo_create(shorelines);
        cairo_scale(cr,scale,scale);
        translate(0,-bankTop);
        pines({{-20,1230},{130,1336},{332,1394},{403,1431},{562,1455},{791,1496}},1496,99,shade(panel,.58));
        pines({{3040,1489},{3154,1476},{3376,1412},{3563,1376},{3702,1325},{3874,1216}},1489,103,shade(panel,.54));
        cairo_destroy(cr);
        bunny=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,1200,1320);
        cr=cairo_create(bunny);
        cairo_set_line_cap(cr,CAIRO_LINE_CAP_ROUND);
        cairo_set_line_join(cr,CAIRO_LINE_JOIN_ROUND);
        cairo_scale(cr,2,2);
        rabbit(300,650,650);
        cairo_destroy(cr); cr=master;
    }
    ~Vista(){
        cairo_surface_destroy(country);
        cairo_surface_destroy(shorelines);
        cairo_surface_destroy(bunny);
    }
};

struct Wave {
    double dx,dz,phase,strength;
};
struct Ripples {
    vector<Wave> rolls;
    Ripples(){
        dice.seed(517);
        // Irregular swells crossing two wind systems. A shorter set of
        // capillary trains breaks up their crests in the near field.
        for(int i=0;i<43;i++){
            double l=i<11?range(15,49):i<27?range(4,15):range(1.05,4);
            double a=(i%4==0?.41:-.16)+range(-.224,.221);
            double strength=i<11?.0032:i<27?.00156:.00059;
            rolls.push_back({sin(a)*TAU/l,cos(a)*TAU/l,range(0,TAU),strength});
        }
    }
    P slopes(double px,double py) const {
        double h=py-1184;
        double z=465000./h, x=(px-1920.)*z/2360.;
        double a=0,b=0;
        for(auto& w:rolls){
            double slope=w.strength*sin(w.dx*x+w.dz*z+w.phase);
            b+=slope;
            a+=slope*w.dx/w.dz;
        }
        // Circular waves radiating from the rim in the same water.
        double u=(px-ox)/707.,v=(py-oy)/141.,r=hypot(u,v);
        if(r>1 && r<2.36){
            double power=.013*exp(-1.81*(r-1))*smooth((2.36-r)*4.);
            double wake=power*(sin(48*r)+.26*sin(106*r));
            a+=wake*u*.21/r;
            b+=wake*v/r;
        }
        return {a,b};
    }
};

void lake(){
    cairo_matrix_t matrix; cairo_get_matrix(cr,&matrix);
    auto surface=cairo_get_target(cr);
    static const Vista land(matrix.xx>1?2:1);
    static const Ripples water;
    auto& waves=water;
    View panorama(land.country),banks(land.shorelines),mirror(land.bunny),paper(surface);
    int res=land.scale;
    Light ink=energy(bg),blue=energy(ice),warm=energy(sunrise);
    // Each subsample has its own surface slope and sees a different piece
    // of the landscape. Water is dark in transmission. In reflection the
    // path to the low sun is much brighter than the reflected headlands.
    #pragma omp parallel for
    for(int j=0;j<paper.h;j++){
        double y=(j+.5-matrix.y0)/matrix.yy;
        for(int i=0;i<paper.w;i++){
            double x=(i+.5-matrix.x0)/matrix.xx;
            auto shore=[&](Light base,double u,double v){
                if(u>805 && u<3020)return base;
                return banks.over(base,u*res-.5,(v-Vista::bankTop)*res-.5);
            };
            if(y<horizon){
                Light skyline=panorama.sample(x*res-.5,y*res-.5);
                paper.set(i,j,shore(skyline,x,y));
                continue;
            }
            auto [a,b]=waves.slopes(x,y);
            double d=y-horizon;
            double strength=clamp(d/86.,0.,1.);
            double du=4660*a+(x-1920)*b*.74;
            double dv=4290*b;
            double u=x+du*strength;
            double v=horizon-abs(d-dv*strength);
            double f=sat((y-horizon)/712);
            // At the horizon the grazing Fresnel term approaches one.
            double weight=.58*exp(-2.5*f)+.12+.29*exp(-.14*d);
            Light environment=panorama.sample(u*res-.5,v*res-.5);
            double level=x<1920?1496:1489;
            if(y>=level){
                double q=sat((y-level)/74);
                environment=shore(environment,x+du*q,level-abs(y-level-dv*q));
            }
            Light c=environment*weight+ink*(1.-weight);
            double sun=bell((u-1880)/(69+69*f))*exp(-5.9*f)*smooth(d/39.);
            double spec=bell((v-1324)/(33+276*f))*sun*(.5+.5*tanh(92*b));
            c=c+warm*float(.29*sun+1.46*spec);
            double sparkle=bell((u-2775)/(19+116*f))*(.3+.7*f);
            c=c+blue*float(sparkle*(.012+.52*smooth((b-.009)*56.)));
            // The rule runs just above the lake at the height of the
            // scale on the rim. Short flashes of it lie on the wavelets.
            if(u>1850 && u<3650){
                double height=y-1544+3250*b+740*a;
                double opacity=smooth((u-1850)/111)*smooth((3650-u)/1260);
                c=c+blue*float((.14*bell(height/2.7)+.02*bell(height/12))*opacity);
            }
            // In a curved mirror the luminous lip appears on the fronts
            // of waves which are tilted toward it.
            double ex=(x-ox)/outer,row=oy+outer*aspect*sqrt(max(0.,1-ex*ex))+16.;
            if(abs(ex)<1.24 && y>row-4){
                double k=y-row;
                double missing=max(0.,abs(ex)-1.);
                double z=k-22+5920*b+415*a;
                double band=exp(-.005*k)*bell(missing*16);
                double flash=bell((k-15+2140*b+520*a)/6.)*exp(-k*.013);
                c=c+blue*float(band*(.019+bell(z/15)*.21+bell(z/97)*.048+.49*flash));
                c=c*float(1.-.49*bell(k/14.)*bell(missing*51));
                double bx=u-874+1250*a, by=1300-(y-1635)*2.41+2710*b;
                if(abs(bx)<290 && by>0 && by<mirror.h-2){
                    int tx=int(600+bx*2),ty=int(by);
                    double mask=mirror.pixel(tx,ty)[3];
                    Light rabbit=mirror.sample(600+bx*2,by);
                    double fade=exp(-.00508*max(0.,k));
                    c=c*float(1.-.62*mask*fade)+rabbit*float(.57*fade);
                }
            }
            paper.set(i,j,y<level?shore(c,x,y):c);
        }
    }
    cairo_surface_mark_dirty(surface);
    glow(2022,1447,1580,36,alpha(ice,.037));
    glow(1889,1443,710,49,alpha(sunrise,.05));
}
void chart(){
    // The origin is the aperture itself. Both axes have physical rulings.
    linear(ox,226,ox,oy,{{0,alpha(ice,0)},{.23,alpha(ice,.54)},{1,fg}});
    path({{ox,226},{ox,oy}});cairo_set_line_width(cr,3.6);cairo_stroke(cr);
    linear(ox,oy,3650,oy,{{0,fg},{.67,ice},{1,alpha(ice,0)}});
    path({{ox,oy},{3650,oy}});cairo_set_line_width(cr,3.6);cairo_stroke(cr);
    for(int j=1;j<29;j++){
        double u=ox+j*83,h=j%4==0?17:7;
        if(j<14)line(ox-h,oy-j*83,ox,oy-j*83,alpha(fg,.53),2);
        line(u,oy,u,oy+h,alpha(ice,.53*(29-j)/18),2);
    }
    // Rising measurements, with increasing intervals and a few faint
    // secondary observations, like a line of stars.
    vector<P> stars={{1318,1354},{1439,1293},{1542,1210},{1662,1172},{1779,1064},{1860,1007},
        {1966,990},{2055,894},{2165,829},{2256,789},{2377,664},{2505,617},{2611,528},{2775,356}};
    for(size_t i=0;i<stars.size();i++){
        auto [x,y]=stars[i];
        if(i%3==1 || i==stars.size()-1){
            linear(x,y,x,oy,{{0,alpha(ice,.12)},{.74,alpha(ice,.031)},{1,alpha(ice,.18)}});
            path({{x,y},{x,oy}});cairo_set_line_width(cr,1.4);cairo_stroke(cr);
            dot(x,oy,5,ice);
        }
        if(i+1<stars.size()){
            auto next=stars[i+1];
            for(int j=0;j<10;j++){
                double t=(j+1)/11.;
                double u=lerp(x,next.x,t),v=lerp(y,next.y,t);
                if(i<6)dot(u,v,2.5,alpha(panel,.39));
                dot(u,v,1.44,alpha(fg,i<6?.88:.47));
            }
        }
        for(int j=0;j<5;j++){
            double w=range(12,49),v=(random()<.5?1:-1)*range(13,108);
            dot(x+w,y+v,range(1.3,3.3),alpha(ice,range(.26,.58)));
        }
        double s=7.+.62*i;
        if(i+1==stars.size()){
            glow(x,y,624,646,alpha(ice,.18));
            glow(x,y,676,44,alpha(ice,.13));
            glow(x,y,68,480,alpha(ice,.085));
            star(x,y,29,ice,1);
            dot(x,y,17,fg);
        }else{
            if(i<6){
                glow(x,y,61,61,alpha(ice,.25));
                ring(x,y,s+4,mix(panel,ice,.2),5.5);
            }
            star(x,y,s,ice,.93);dot(x,y,s*.65,fg);
            if(i<6)ring(x,y,s+4.5,alpha(panel,.59),2.1);
        }
    }
}
// A turned collar around a deep well. For a telephoto view the footprint
// of the rim can be intersected in the plane of the water. Unroll the
// two vertical walls separately so that the grooves remain circular.
void aperture(){
    cairo_matrix_t m; cairo_get_matrix(cr,&m);
    auto surface=cairo_get_target(cr);
    View paper(surface);
    Light ink=energy(bg),sky=energy(ice),cloud=energy(sunrise),white=energy(fg);
    int left=clamp(int(m.x0-703*m.xx),0,paper.w);
    int right=clamp(int(m.x0+703*m.xx+1),0,paper.w);
    #pragma omp parallel for
    for(int j=0;j<paper.h;j++){
        double y=(j+.5-m.y0)/m.yy;
        if(y < -outer*aspect || y>outer*aspect+18)continue;
        for(int i=left;i<right;i++){
            double x=(i+.5-m.x0)/m.xx;
            if(abs(x)>=outer)continue;
            double front=sqrt(outer*outer-x*x)*aspect;
            if(y< -front || y>front+18)continue;
            double radius=sqrt(x*x+y*y/(aspect*aspect));
            Light c;
            if(y>front){
                // A polished chamfer above an oxidised skirt. The two
                // brightest lobes pick up the rising sun and blue data star.
                double u=x/outer,d=y-front;
                double a=2*u*sqrt(1-u*u);
                double reflection=.15*bell((a+.58)*6)+.31*bell((a-.91)*10)
                                 +.27*bell((u+.92)*41)+.14*bell((u-.51)*43);
                double gloss=.6+.4*cos(d*2.2+u*.41);
                double bevel=.29*bell((d-1.7)*.94)+.37*bell((d-16.6)*1.1);
                double rim=.023+.061*exp(-d*.36)+.033*bell(d/7);
                c=ink*.65+sky*float((rim+reflection*(.67+.2*gloss)+bevel)*
                    (1-.91*bell((d-13.8)*.74)));
                c=c+cloud*float((.49*bell((u-.81)*20)+.11*bell((u+.34)*7))*
                    (.66+bevel*2.)*exp(-d*.05));
            }else if(radius<bore){
                double u=x/bore,d=y+sqrt(bore*bore-x*x)*aspect;
                double a=asin(u);
                double reflected=.16*bell((a-1.17)*8)+.14*bell((a+.87)*11)
                                +.084*bell((a-1.06)*24)+.12*bell((a+.19)*5);
                double rib=0;
                for(double k : {16.,24.,51.,57.,94.,149.}){
                    rib+=bell((d-k)*.79)-.21*bell((d-k-3)*.31);
                }
                double joint=remainder(a*27/TAU+.5,1.);
                double seam=1.-.87*bell(92*joint)+.67*bell(102*(joint-.014));
                double upper=exp(-d*.024)*(.12+reflected+rib*.34+.11*abs(u))*seam;
                double lift=bell(y/49)*(.069+.16*bell(x/196));
                c=ink*.52+sky*float(upper+lift+.005+.83*exp(-d*.29));
                c=c+white*float(.37*exp(-d*.13)*bell((u-.81)*6));
                if(d>24 && d<51){
                    // Recessed retainers flank the edge of each liner.
                    double q=abs(joint)*138-11;
                    double r=sqrt(q*q+pow(max(0.,abs(d-37.)-3.),2));
                    c=c*float(1.-.67*smooth(4.5-r));
                    c=c+sky*float(.118*bell((r-3)*1.8)*smooth((q+3)*.23)
                                   +.28*bell(q/1.28)*bell((d-36)/3.1));
                }
            }else{
                double a=atan2(y/aspect,x);
                double u=x/radius,v=y/(aspect*radius);
                // Map the 108 divisions of the scribed face onto the land.
                double r=594+(radius-bore)*108/(outer-bore);
                double bronze=bell((u-.8)*7)+.28*bell((u+.42)*11);
                // Scribed turns, a sunlit bevel and graduations recessed
                // through a blued face. Rulings and specular highlights
                // share the same angular coordinate.
                double face=.047+.012*u+.011*abs(v)+.085*bell((u+.86)*7);
                double polish=.0052*sin(2.7*r)+.0068*sin(r*1.26+a*.77)+.004*sin(r*4.56+a);
                double step=abs(remainder(a*126/TAU,1.))*r*TAU/126;
                bool major=abs(remainder(a*18/TAU,1.))<.04;
                double end=major?637:655;
                double etch=smooth((r-end)*.62)*smooth((676-r)*.62);
                double inset=exp(-.12*abs(r-624.));
                double spec=.074*bell((r-630)*.44)+.18*bell((r-685)*.49)
                           +.57*bell((r-700)*.41);
                double glint=.38*bell((u-.91)*16)+.14*bell((u+.955)*16);
                double streak=.71*bell((r-601)*.13)+.81*bell((r-697)*.31);
                c=ink*.64+sky*float(face+polish+.14*inset+glint+spec);
                c=c+cloud*float(bronze*(.106+spec*.69)+.03*max(0.,v));
                c=c*float((1-.86*bell((r-634)*.34))*(1-.92*bell((r-688)*.52)));
                c=c*float(1.-.92*bell(step*.32)*etch);
                c=c+sky*float(etch*(major?.81:.44)*bell(step*.55)+streak+
                             .36*exp(-abs(r-605)*.089));
                c=c+white*float(1.15*bell((r-605)*.16)+.13*bell((r-697)*.5));
            }
            paper.set(i,j,c);
        }
    }
    cairo_surface_mark_dirty(surface);
}
void origin(){
    save();translate(ox,oy);
    glow(0,129,1332,222,alpha(ice,.027));
    glow(0,1,1182,416,alpha(ice,.063));
    aperture();
    oval(0,0,filament,filament*aspect,alpha(ice,.28),10);
    oval(0,0,filament,filament*aspect,alpha(fg,.64),2.7);
    glow(0,0,840,249,alpha(ice,.047));glow(0,0,93,299,alpha(ice,.21));
    // A string of samples lifted from zero just clears the far lip.
    star(0,0,5.2,ice,.89);
    dot(0,0,3.2,fg);
    for(int i=1;i<15;i++){
        double t=i/15.,x=100*t,y=-149*t;
        dot(x,y,2.65,alpha(panel,.47));
        dot(x,y,1.48,alpha(fg,.86));
    }
    for(int i=0;i<37;i++){
        double x=range(-482,480),y=range(-222,16),s=range(1.5,3.9);
        if(x < -174 || abs(x+100*y/149)<13)continue;
        glow(x,y,12*s,12*s,alpha(ice,.19));
        dot(x,y,s,alpha(ice,.97));
    }
    // On the near edge. Small broken reflections follow the water below.
    glow(-344,109,368,48,alpha(fg,.033));
    glow(-344,208,275,311,alpha(fg,.013));
    save();translate(-347,114);rotate(.085);scale(188,18);
    radial(0,0,1,{{0,alpha(bg,.49)},{.48,alpha(bg,.32)},{1,alpha(bg,0)}});
    box(-1,-1,2,2);cairo_fill(cr);restore();
    for(P foot : {P{-356,109}, P{-268,100}}){
        for(int layer=0;layer<2;layer++){
            save();translate(foot.x-(layer?0:12),foot.y+(layer?0:3));
            if(!layer)rotate(.08);
            scale(layer?(foot.x < -300?50:47):110,layer?6.3:16);
            double a=layer?.99:.72;
            radial(0,0,1,{{0,alpha(bg,a)},{.47,alpha(bg,a*.84)},{1,alpha(bg,0)}});
            box(-1,-1,2,2);cairo_fill(cr);restore();
        }
    }
    restore();
    rabbit(874,1612,650);
}
}
void scene(){
    dawn::dice.seed(9744);
    dawn::lake();
    dawn::dice.seed(3574);
    dawn::chart();dawn::origin();
}
