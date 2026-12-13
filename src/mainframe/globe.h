// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_GAIN .79f
#define SCATTER_LAST_WEIGHT .44f
// The luminous volume is additive. Integrate its projected filaments into a
// high-resolution radiance map, also seen in the polished projection table.
#define ATLAS 4160
#define RADIUS 0.284f
static V *map;
static const float gx=.242f, gy=.105f, deck=-.289f, slope=.18f;

static inline float fract(float a) { return a-floorf(a); }
static inline float center(float a) { return fabsf(fract(a+.5f)-.5f); }
static inline float lens(float a) { return 1.f/(1.f+a*a); }
static inline float bell(float a) { return expf(-a*a); }
static inline float projection(float a) { return (a*.29f+.5f)*ATLAS; }

static void trail(V a,V b,float radius,V c) {
    float r=radius*(.29f*ATLAS);
    float x0=projection(a[0]),y0=projection(a[1]),x1=projection(b[0]),y1=projection(b[1]);
    int xmin=fmaxf(fminf(x0,x1)-r-1,0), xmax=fminf(fmaxf(x0,x1)+r+1,ATLAS-1);
    int ymin=fmaxf(fminf(y0,y1)-r-1,0), ymax=fminf(fmaxf(y0,y1)+r+1,ATLAS-1);
    float dx=x1-x0,dy=y1-y0,inv=1.f/(dx*dx+dy*dy+.00001f);
    float width=fminf(.68f,r*.98f);
    for(int j=ymin;j<=ymax;j++) for(int i=xmin;i<=xmax;i++) {
        float u=i+.5f-x0,w=j+.5f-y0,t=sat((u*dx+w*dy)*inv);
        float d=sqrtf(sq(u-dx*t)+sq(w-dy*t));
        map[j*ATLAS+i]+=c*sm(r+width,r-width,d);
    }
}
static void bead(V a,float r,V c) { trail(a,a,r,c); }
static void loop(V p,float r,float thick,V c) {
    V a=p+v(r,0,0);
    for(int i=1;i<=48;i++) {
        float t=TAU*i/48.f;
        V b=p+v(r*cosf(t),r*sinf(t),0);
        trail(a,b,thick,c);
        a=b;
    }
}
static inline V lookup(float x,float y) {
    float i=projection(x)-.5f,j=projection(y)-.5f;
    if(i<0 || i>=ATLAS-1 || j<0 || j>=ATLAS-1) return v(0,0,0);
    int ix=i,iy=j;
    V *p=map+iy*ATLAS+ix;
    return mix(mix(p[0],p[1],i-ix),mix(p[ATLAS],p[ATLAS+1],i-ix),j-iy);
}

// Hand-plotted continental masks, then finer irregular coast in angular space.
static const short coast[][2]={
    {-18,15},{-12,29},{-6,36},{12,37},{18,32},{21,33},{32,31},{34,23},{43,12},{51,12},
    {48,6},{42,-2},{40,-13},{34,-20},{33,-28},{26,-34},{18,-35},{12,-18},{13,-9},
    {9,4},{1,5},{-9,4},{-16,11},{999,0},
    {35,31},{27,35},{23,40},{24,35},{18,41},{14,45},{16,40},{12,42},{7,44},{3,42},
    {0,38},{-6,36},{-10,37},{-9,44},{-1,44},{-5,49},{2,49},{8,54},{10,57},{12,55},
    {19,54},{26,60},{21,60},{18,56},{12,57},{11,61},{5,58},{6,63},{17,69},{28,71},
    {41,67},{37,65},{47,68},{63,69},{74,73},{72,66},{81,73},{101,78},{112,74},
    {114,71},{126,73},{144,72},{152,70},{160,68},{176,69},{179,64},{163,62},{158,52},
    {154,60},{141,59},{137,53},{140,48},{129,41},{128,34},{126,34},{123,40},{118,39},
    {122,36},{119,34},{122,30},{117,24},{108,21},{108,17},{110,13},{106,9},{101,13},
    {104,2},{100,5},{98,14},{92,22},{87,21},{80,14},{78,8},{74,11},{72,19},{66,24},
    {57,26},{49,30},{52,25},{56,26},{59,22},{54,17},{44,13},{41,17},{35,28},{999,0},
    {-5,50},{2,52},{-2,56},{-3,59},{-7,57},{-4,54},{-6,52},{999,0},
    {-11,51},{-7,51},{-6,55},{-10,54},{999,0},
    {44,-25},{44,-18},{50,-12},{49,-21},{46,-26},{999,0},
    {94,6},{101,2},{114,-6},{120,-9},{107,-8},{101,-4},{999,0},
    {108,2},{118,7},{119,0},{116,-4},{109,-3},{999,0},
    {119,18},{123,18},{126,7},{122,9},{999,0},
    {130,32},{139,37},{143,45},{145,43},{141,36},{135,34},{999,0},
    {113,-22},{125,-14},{132,-12},{137,-18},{142,-11},{153,-26},{151,-34},
    {146,-39},{131,-32},{115,-35},{999,0},
    {-62,61},{-50,59},{-28,71},{-18,81},{-44,84},{-65,80},{-70,72},{999,0},
    {-81,9},{-63,11},{-48,0},{-35,-6},{-42,-23},{-58,-38},{-66,-55},{-73,-48},{-79,-8},
    {999,0},{-81,9},{-89,19},{-97,22},{-102,28},{-109,26},{-122,40},{-132,54},{-153,56},
    {-166,65},{-140,70},{-110,72},{-72,70},{-52,53},{-67,43},{-78,32},{-80,25},{-85,30},
    {-94,27},{-91,18},{-84,16},{999,0}
};
static int land(float x,float y) {
    float u=x+3.8f*(n2(x*.37f,y*.37f)-.5f)+1.2f*(n2(y*1.3f,x*1.3f)-.5f);
    float w=y+2.9f*(n2(-x*.31f,y*.29f)-.5f)+1.2f*(n2(-x,y)-.5f);
    int inside=0,first=0;
    for(int i=0;i<(int)(sizeof(coast)/sizeof(*coast));i++) {
        if(coast[i][0]==999) { first=i+1; continue; }
        int j=coast[i+1][0]==999 ? first : i+1;
        float a=coast[i][1],b=coast[j][1];
        if((w<a)!=(w<b) && u<coast[i][0]+(w-a)/(b-a)*(coast[j][0]-coast[i][0])) inside^=1;
    }
    return inside;
}
static V point(float lng,float lat) {
    float a=(lng-39.f)*PI/180.f,b=lat*PI/180.f;
    float x=sinf(a)*cosf(b),y=sinf(b),z=cosf(a)*cosf(b);
    float h=.934f*y-.357f*z;
    return v(.980f*x-.199f*h,.199f*x+.980f*h,.934f*z+.357f*y);
}
static float visible(V p) {
    return p[2]>0 ? .63f+.37f*sat(2.f*p[2]) : mix(.085f,.55f,sm(.974f,1.006f,sq(p[0])+sq(p[1])));
}
static void routes(void) {
    static const short sites[][2]={
        {2,48},{-7,33},{0,6},{29,41},{31,30},{39,9},{18,-34},{55,25},{73,19},{78,28},
        {104,1},{116,40},{140,36},{100,14},{92,55},{37,56},{12,60},{-74,40},{-43,-22},
        {-19,65},{47,-20},{65,40},{20,-5},{10,44},{44,35},{125,-26},{90,23},{6,53},
        {-1,52},{30,-26},{-16,15},{49,59},{121,31},{84,10},{132,45},{-77,-12}
    };
    static const int edges[][2]={
        {17,0},{0,11},{1,7},{8,16},{4,14},{17,4},{18,1},{6,10},{30,15},{12,24},{2,9},
        {7,25},{19,14},{28,12},{13,15},{5,18},{8,22},{9,10},{14,32},{27,19},{11,12},
        {20,8},{15,27},{3,7},{8,3},{0,2},{6,22},{2,6},{4,16},{5,20},{5,4},{2,5},{2,30},
        {33,7},{11,26},{26,8},{30,1},{32,10},{7,11},{16,23},{21,15},{29,20},{10,25},
        {26,13},{32,34},{31,14},{0,24},{9,21},{16,17},{23,1},{28,21},{35,30}
    };
    V hubs[sizeof(sites)/sizeof(*sites)];
    for(unsigned i=0;i<sizeof(sites)/sizeof(*sites);i++) hubs[i]=point(sites[i][0],sites[i][1]);
    for(unsigned i=0;i<sizeof(edges)/sizeof(*edges);i++) {
        V a=hubs[edges[i][0]],b=hubs[edges[i][1]],last=a;
        float h=len(a-b)*(.085f+.27f*hash(i,3));
        V tint=i<17?(i%3==0?RED:i%3==1?BRIGHT_CYAN:BRIGHT_BLUE):(i%3==0?BLUE:i%3==1?CYAN:GREEN);
        for(int j=1;j<=160;j++) {
            float t=j/160.f;
            V p=norm(mix(a,b,t))*(1.f+4.f*t*(1.f-t)*h);
            float u=fabsf(t-hash(i,14));
            float energy=visible(p)*(.43f+.8f*hash(i,8)+2.1f*bell(u*17.f));
            if(i%7 || j%5!=1) trail(last,p,i<17?.00158f:.00102f,tint*((i<17?1.24f:.82f)*energy));
            if(u<.0032f && i%3) {
                bead(p,.0045f,BRIGHT_CYAN*(2.7f*visible(p)));
                bead(p,.014f,CYAN*(.22f*visible(p)));
            }
            last=p;
        }
    }
    for(unsigned i=0;i<sizeof(sites)/sizeof(*sites);i++) {
        V p=hubs[i];
        float size=(i%4==0?1.4f:.77f),gain=visible(p);
        bead(p,.009f*size,FOREGROUND*(4.f*gain));
        bead(p,.018f*size,ORANGE*(.38f*gain));
        if(i%3!=2) loop(p,.021f*size,.0017f,RED*(2.15f*gain));
        if(i%4==0) loop(p,.032f,.0008f,ORANGE*(.77f*gain));
        if(i%4==0) for(int j=0;j<4;j++) {
            V n=v(cosf(j*PI*.5f+.24f),sinf(j*PI*.5f+.24f),0);
            trail(p+.026f*n,p+.04f*n,.0014f,CYAN*gain);
        }
        // Surface relay mesh from the main terminals to nearby transmitters.
        for(int j=0;j<17;j++) {
            V q=norm(p+.39f*v(hash(i,j+55)-.5f,hash(i,j+76)-.5f,hash(i,j+35)-.5f));
            trail(p,q,.00062f,CYAN*(.22f*gain));
            bead(q,.0024f,CYAN*(1.35f*gain));
        }
    }
}
static void setup(void) {
    map=calloc((size_t)ATLAS*ATLAS,sizeof(V));
    if(!map) exit(1);
    for(int i=-48;i<=48;i++) {
        V last={0};
        for(int j=0;j<=600;j++) {
            V p=i<0 ? point(-180.f+.6f*j,i*3.75f+90.f) : point(i*7.5f,j*.3f-90.f);
            if(j && (i%4==0 || j%4==0))
                trail(last,p,.00062f,BLUE*(visible(p)*(i%4==0?.38f:.25f)));
            last=p;
        }
    }
    for(int i=-132;i<=132;i++) {
        float lat=i*.67f;
        int m=540*cosf(lat*PI/180.f);
        for(int j=0;j<m;j++) {
            float lng=360*(j+.5f*(i&1))/m-180.f;
            V p=point(lng,lat);
            float e=visible(p)*(.24f+.76f*hash(i,j));
            if(land(lng,lat)) {
                float a=n2(lng*.07f,lat*.07f);
                float day=sm(-.33f,.68f,-p[0]*.71f+p[1]*.61f+p[2]*.18f);
                V tint=mix(BLUE,CYAN,day*sm(.31f,.78f,a)*.84f)*(.61f+.63f*day);
                bead(p,.00284f*(.64f+.36f*sat(p[2]*2)),tint*(e*(.79f+.96f*a)));
                if(hash(i+100,j)>.91f) bead(p,.0019f,FOREGROUND*(e*1.02f));
            } else if(j%2==0 && i%2==0) bead(p,.0013f,CYAN*(.4f*e));
        }
    }
    routes();
    for(int k=0;k<5;k++) {
        V last={0};
        float a=-.32f+.18f*k, r=1.18f+.085f*k;
        for(int j=0;j<=1280;j++) {
            float t=TAU*j/1280.f;
            float x=cosf(t)*r,y=sinf(t)*r*(.28f+.045f*k);
            V p=v(x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),-sinf(t)*r);
            float f=visible(p)*(.14f+.45f*sq(sinf(t*3.f+k)));
            if(j && (k%2==0 || j%4==0)) trail(last,p,.00069f,BLUE*f);
            if((j+39*k)%181==0) {
                bead(p,.0045f,BRIGHT_CYAN*(5.f*f));
                loop(p,.011f,.001f,CYAN*f);
            }
            last=p;
        }
    }
}

static V hologram(float x,float y,V back) {
    x/=RADIUS; y/=RADIUS;
    float r=sqrtf(x*x+y*y);
    float rim=lens((r-1)*86);
    V tint=mix(BLUE,CYAN,sm(.11f,1.12f,.82f*y-.74f*x));
    V c=back*(1.f-.79f*sm(1.001f,.969f,r));
    c+=tint*(.028f*lens((r-.91f)*4)+.21f*rim+.92f*bell((r-1.f)*490));
    if(r<1) c+=tint*(.078f*sq(sat(r*1.65f-.65f))+.012f*sat(1.f-y));
    return c+lookup(x,y);
}
static V gallery(float x,float y) {
    // Defocused tiers of equipment behind the pool of light.
    V c=DARK_BACKGROUND*.9f+BLUE*(.016f*bell((y+.11f)*4.9f));
    for(int k=0;k<3;k++) {
        float u=(x+k)*(.8f+.76f*k)+.4f;
        float h=y+.064f+.037f*k-.032f*x*x;
        float width=.005f+k*.001f;
        float d=center(u);
        float bay=sm(.46f,.38f,d);
        c+=BLUE*(.011f*bell((d-.48f)*12)*bell(2.f*y));
        c+=BLUE*(.027f*bay*lens(h/width));
        if(h>-.035f) {
            float xx=(10.f+k*3.2f)*u,yy=h*(49.f-6.f*k);
            xx+=k*.073f;
            float lamp=hash(floorf(xx),floorf(yy)+k*79);
            float du=(fract(xx)-.5f)/((10.f+k*3.2f)*(.8f+.76f*k));
            float dv=(fract(yy)-.5f)/(49.f-6.f*k);
            float r=sqrtf(du*du+dv*dv);
            float b=.84f*bell(r*222.f)+.16f*bell(r*143.f);
            c+=mix(BLUE,CYAN,sq(hash(floorf(xx),48)))*(bay*sm(.19f,.018f,h)*b*sm(.68f,.96f,lamp)*.116f*sm(.23f,.72f,n2(6.f*x,16.f*y)));
        }
    }
    float a=x+.036f*y;
    c*=.45f+.55f*sm(.011f,.032f,center(a*2.72f));
    for(int k=-3;k<=3;k++) {
        float d=a-k*.347f-.08f+.116f*(hash(k,773)-.5f);
        float z=sm(-.17f,-.11f,y)*sm(.51f,.29f,y);
        c+=BLUE*(z*(.012f*bell(d*13)+(.02f+.058f*hash(k,681))*bell(d*(70+152*hash(k,263)))*sm(-.08f,.22f,y)));
    }
    return c;
}
static V dais(float x,float y);
static V surface(float x,float y) {
    float z=(y-deck)/slope;
    float r=sqrtf(x*x+z*z),a=atan2f(z,x)/TAU+.5f;
    float b=n2(x*17,z*14), u=center(24*a), g=center(12*a);
    float polished=.82f;
    V color=BACKGROUND*.98f+BLUE*(.038f*sq(1.f-sat(r))+.008f*b);
    color+=CYAN*(.026f*bell(x*6.f)*bell(z*1.5f));
    float seam=fminf(center(r*4.f)*.25f,u*.262f*r);
    if(r>.56f) {
        color+=BLUE*(.012f*hash(floorf(4*r+.5f),floorf(24*a+.5f)));
        color*=mix(.24f,1.f,sm(.0009f,.0024f,seam));
        color+=BLUE*(.042f*bell((seam-.0024f)*1200));
        float d=fabsf(r-.864f);
        color+=BLUE*(sm(.06f,.012f,g)*(.31f*bell(d*320)+.025f*bell(d*37)));
        polished*=sm(.0006f,.002f,seam);
    } else {
        float band=sm(.275f,.285f,r)*sm(.55f,.526f,r);
        float slot=center(96*a);
        float mask=sm(.04f,.09f,u)*band;
        color+=BLUE*(mask*hash(floorf(a*24+.5f),1)*.026f);
        color+=BLUE*(.033f*mask*sm(.265f,.25f,slot));
        if(r>.385f && r<.44f) {
            float v1=hash(floorf(192*a),18);
            color+=mix(BLUE,ORANGE,v1)*(sm(.38f,.34f,center(192*a))*
                sm(.008f,.007f,fabsf(r-.403f))*(.015f+.36f*sm(.55f,.94f,v1)));
        }
        float t=sm(.14f,.11f,center(240*a));
        color+=CYAN*(t*sm(.012f+.006f*(u<.05f),.002f,fabsf(r-.246f))*.79f);
        polished*=1.f-.82f*band;
        float track=fabsf(r-.338f);
        float socket=sqrtf(sq(track)+sq(.08849f*u));
        color*=1.f-.86f*sm(.022f,.018f,socket);
        color+=BRIGHT_BLUE*((.08f+.29f*sq(hash(442,floorf(24.f*a+.5f))))*bell((socket-.019f)*940.f));
        color+=BLUE*(.12f*bell((socket-.012f)*650.f));
        float fire=hash(floorf(a*24.f+.5f),554);
        color+=mix(CYAN,ORANGE,sm(.68f,.79f,fire))*((.019f+1.36f*sq(fire)*fire)*bell(socket*179.f));
        float radial=sm(.004f,.009f,track)*mask;
        color*=1.f-.62f*radial*sm(.115f,.03f,slot);
        color+=BLUE*(.076f*radial*bell((slot-.116f)*29.f));
    }
    float rings[]={.112f,.176f,.217f,.283f,.302f,.366f,.452f,.506f,.536f,.583f,1.075f};
    for(int i=0;i<11;i++) {
        float d=r-rings[i];
        if(fabsf(d)>.048f) continue;
        float width=(i==1 || i==7)?.005f:.0015f;
        float emission=i==1?2.23f:i==2?.71f:i==7?.78f:i==9?.62f:.12f;
        V tint=i==1?CYAN:i==7?BRIGHT_BLUE:i==2?GREEN:BLUE;
        float cuts=(i==1 || i==7)?sm(.036f,.052f,g):1.f;
        color*=1.f-.68f*bell(d/(width*2.4f));
        color+=tint*(emission*cuts*(sm(width,width*.68f,fabsf(d))+.072f*lens(d*85)));
        color+=BRIGHT_BLUE*(.23f*bell((d+width*1.8f)*1630.f));
    }
    float rip=n2(x*94.f,z*62.f)-.5f;
    V mirror=hologram(x+.00065f*rip,2*deck-y-gy+.0017f*rip,v(0,0,0));
    float F=.065f+.935f*powf(1.f-slope,5.f);
    color+=mirror*(F*polished);
    color+=BLUE*(.068f*bell(x*9)*bell(z*3)+.06f*lens((fabsf(x)-.18f)*53)*bell(z*1.7f));
    return color;
}
static V scene(float x,float y) {
    float u=x-gx,w=y-gy;
    V c=gallery(x,y);
    if(y<-.119f) c=mix(c,dais(u,y),sm(-.119f,-.216f,y));
    float h=y-deck;
    float cone=.177f+.33f*h;
    if(h>-.035f) {
        float d=fabsf(u)/cone;
        float light=sm(1.02f,.8f,d)*(.038f+.065f*sq(n2(d*69,16)))+.175f*lens((d-1)*69);
        c+=CYAN*(light*expf(-8*h)*sm(-.033f,-.024f,h)*sm(.184f,.16f,sqrtf(sq(u)+sq(fminf(0,h)/slope))));
        c+=CYAN*(.013f*bell(u*2.6f)*bell(w*3.1f)*sm(-.035f,.01f,h));
    }
    return hologram(u,w,c);
}

// Ray intersections with the raised projector and the recessed strip light
// between its two anodised shells. The lower floor has its own reflection.
static V dais(float x,float y) {
    float z=(y-deck)/slope, r=sqrtf(x*x+z*z);
    float radius=.546f;
    if(r<radius) return surface(x,y);
    float edge=sqrtf(fmaxf(0,sq(radius)-x*x));
    float h=y-deck+slope*edge;
    if(fabsf(x)<radius && h<0 && h>-.037f) {
        float angle=atan2f(x,edge);
        float a=angle/TAU+.517f;
        float slat=sm(.06f,.09f,center(64*a));
        float trim=sm(.0056f,.005f,fabsf(h+.019f))*sm(.02f,.065f,center(12*a));
        float fres=1.f-.74f*edge/radius;
        V metal=BACKGROUND*.93f+BLUE*(.021f*slat+.05f*fres)+CYAN*((.063f+.34f*lens((angle+.34f)*5))*bell((h+.003f)*1450));
        metal+=BLUE*(.037f*lens((h+.031f)*920)+.33f*sq(lens((angle+.74f)*13)));
        metal+=mix(BLUE,CYAN,sq(sinf(6.f*angle)))*(trim*(.21f+.36f*slat)*sm(.008f,.017f,center(192*a))+.078f*lens((h+.018f)*128));
        float join=center(24.f*a+.067f);
        metal*=.08f+.92f*sm(.018f,.044f,join);
        metal+=BRIGHT_BLUE*(.155f*bell((join-.047f)*137.f)*slat);
        metal+=CYAN*(.29f*bell((h+.032f)*1034.f)*sm(.26f,.43f,join));
        return metal;
    }
    z+=.037f/slope;
    float outer=sqrtf(x*x+z*z);
    V c=surface(x,y+.037f);
    c*=.28f+.72f*sm(.53f,.64f,outer);
    if(z<0) {
        float d=fabsf(x)-radius;
        float reflected=sm(.02f,-.03f,d)*expf(-fabsf(h+.055f)*26);
        c+=BLUE*(.064f*reflected*(.55f+.45f*n2(87*x,1))*(.35f+.65f*sm(.01f,.13f,center(24*(atan2f(x,edge)/TAU+.517f)+.067f))));
        c+=CYAN*(.13f*bell(x*11.f)*sm(.57f,1.f,outer));
    }
    return c;
}
