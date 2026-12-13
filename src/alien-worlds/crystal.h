// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Crystals grow in fans around a shallow lake of brine. All distances
// use the lake level as zero. The camera looks along the positive z axis.
#define EYE 2.25f
#define LEVEL (-.061f)
#define GW 8192
#define GD 2848
#define GY 384
static float ground[GW+1][GD];
static unsigned short first[GW][GY];

static inline float channel(float x, float z) {
    float bend = .78f*sinf(.61f*z)+1.25f*sinf(.105f*z);
    return fabsf(x+.100f*z+.41f+bend)+1.35f*(n2(.46f*z,1.3f)-.5f);
}

static inline float relief(float x, float z) {
    float basin = channel(x,z);
    float bank = sm(.85f,4.5f,basin);
    float crags = fbm(.41f*x+2.f,.34f*z,7);
    float rocks = .5f-fabsf(fbm(2.91f*x,.86f*z,5)-.47f);
    return .46f*bank + .91f*(crags-.58f)+.38f*(rocks-.42f)-.20f*sm(2.4f,.52f,basin)
           + .24f*sm(6.2f,4.5f,z) + .51f*(n2(.102f*x,.19f*z)-.6f);
}

static inline float invz(int j) { return .459f-.453f*j/(GD-1); }

// Store vertical profiles at more than one column per pixel. The small
// index skips only ground that both adjacent columns prove is below a ray.
static void ground_setup(void) {
    #pragma omp parallel for
    for (int i=0; i<=GW; ++i) {
        float u = 2.f*i/GW-1.f;
        for (int j=0; j<GD; j++) {
            float z = 1.f/invz(j);
            ground[i][j] = (relief(u*z,z)-EYE)/z;
        }
    }
    #pragma omp parallel for
    for (int i=0; i<GW; i++) {
        int j = 1;
        for (int k=0; k<GY; k++) {
            float y = (float)k/(GY*2)-.5f;
            while (j<GD && fmaxf(ground[i][j],ground[i+1][j])<y) ++j;
            first[i][k]=j;
        }
    }
}

static float ground_depth(float x,float y) {
    if (y>=0) return 300.f;
    float lake = -EYE/y;
    float u = (x+1.f)*(GW/2);
    int i = (int)u;
    float dx = u-i;
    int k = (int)((y+.5f)*(GY*2));
    int j = first[i][k<GY?k:GY-1];
    for (; j<GD; j++) {
        float a = mix(ground[i][j],ground[i+1][j],dx);
        if (a<y) continue;
        float b = mix(ground[i][j-1],ground[i+1][j-1],dx);
        return fminf(lake,1.f/mix(invz(j-1),invz(j),sat((y-b)/(a-b))));
    }
    return fminf(300.f,lake);
}

// A convex body is the intersection of its half spaces. Planes on
// the crown are cut independently to give each tip its own silhouette.
typedef struct {
    V face[20], buried[16], foot, axis, shadow, tint, base;
    V irradiance[33];
    float d[20], distance[16], radius, height, tag, near, milk;
    int sides, last, levels;
} Prism;
#define MAX_CRYSTALS 16000
static Prism field[MAX_CRYSTALS];
static int count_prisms;

typedef struct { int n; unsigned short id[256]; } Bucket;
static Bucket rays[2][144][256], footprints[110][192];
static V light, sun, moonlight, skylight, mineral, night;
static const V eye = {0,EYE,0,0};

static void register_prism(Bucket *b, int id) {
    if (b->n >= 256) { fprintf(stderr,"Too many crystals in one tile.\n"); exit(1); }
    b->id[b->n++] = id;
}

static inline int col(float x) { return (int)(128.f*(x+1.f)); }
static inline int row(float y) { return (int)(128.f*(y+.55f)); }

static void crystal(float x,float z,float h,float r,float tilt,float lean,int seed) {
    if (count_prisms>=MAX_CRYSTALS) { fprintf(stderr,"Too many crystals.\n"); exit(1); }
    int id = count_prisms++;
    Prism *g = field+id;
    g->axis = norm(v(tilt,1.f,lean));
    g->foot = v(x,fmaxf(-.04f,relief(x,z))-.64f*r,z);
    g->height = h/g->axis[1] + .64f*r;
    g->radius = r;
    g->tag = hash(seed,8);
    g->tint = linear(mix(BLUE,mix(CYAN,MAGENTA,sm(.22f,.73f,g->tag)),.74f*hash(seed,17)));
    g->milk = .08f+.79f*sq(hash(seed,32));
    V end = g->foot+g->height*g->axis;
    V u = norm(cross(g->axis,v(0,0,1))), w = cross(u,g->axis);
    g->base = u;
    int n = 5+(int)(2.9f*hash(seed,11));
    g->sides = n;
    float angle = TAU*hash(seed,9);
    // Turn one edge of the central spire towards the low light.
    if (seed==51) angle-=.325f;
    float taper = (.05f+.19f*hash(seed,10))*r/g->height;
    for (int i=0; i<n; ++i) {
        float a = angle+TAU*(i+.12f*hash(seed,i+90))/n;
        V radial = cosf(a)*u+sinf(a)*w;
        g->face[i] = norm(radial+g->axis*taper);
        g->d[i] = dot(g->face[i],g->foot-eye)+r*(.91f+.14f*hash(seed,i+80));
        a += .41f/n;
        g->face[i+n] = norm(cosf(a)*u+sinf(a)*w+g->axis*(.41f+.57f*hash(seed,i+40)));
        g->d[i+n] = dot(g->face[i+n],end-eye)+r*.17f*(hash(seed,i+70)-.5f);
    }
    g->face[2*n]=-g->axis;
    g->d[2*n]=dot(g->face[2*n],g->foot-eye);
    g->last=2*n;
    // Smaller specimens are more likely to have snapped. A change
    // in the direction of a break leaves two or three cleavage faces.
    float wear=sm(1.75f,.13f,h);
    float broken=1.f;
    if (hash(seed,332)<.54f*wear) {
        broken=.55f+.37f*hash(seed,333);
        int cuts=1+(int)(2.99f*hash(seed,334));
        for (int i=0;i<cuts;i++) {
            float a=angle+i*2.4f;
            V radial=cosf(a)*u+sinf(a)*w;
            V f=norm(g->axis+radial*(.15f+.64f*hash(seed,i+335)));
            g->face[++g->last]=f;
            g->d[g->last]=dot(f,g->foot-eye+g->axis*(g->height*broken))+.19f*r*i;
        }
    }
    // Clip an edge with an oblique splinter plane. It must intersect
    // both neighbouring faces, so use their weighted bisector.
    if (hash(seed,339)<.74f*wear) {
        int j=(int)(n*hash(seed,340)), k=(j+1)%n;
        float angle=.28f+.41f*hash(seed,341);
        V normal=mix(g->face[j],g->face[k],angle);
        float distance=mix(g->d[j],g->d[k],angle);
        float slope=.27f*hash(seed,342);
        normal+=slope*g->axis;
        distance+=slope*dot(g->axis,g->foot-eye+g->axis*(.67f*broken*g->height));
        g->face[++g->last]=norm(normal);
        g->d[g->last]=(distance-r*(.045f+.16f*hash(seed,343)))/len(normal);
    }

    // An earlier stage grew along a slightly different axis. Transform
    // its planes by the inverse transpose of the growth deformation.
    float width=.44f+.32f*hash(seed,245), length=.61f+.29f*hash(seed,331);
    V shift=.49f*r*((hash(seed,71)-.5f)*u+(hash(seed,73)-.5f)*w);
    V drift=.52f*r*((hash(seed,82)-.5f)*u+(hash(seed,84)-.5f)*w);
    for (int i=0;i<=2*n;++i) {
        V f=g->face[i];
        float axial=dot(f,g->axis);
        V side=(f-g->axis*axial)/width;
        V m=side+g->axis*((axial-dot(side,drift)/g->height)/length);
        g->buried[i]=norm(m);
        float d=g->d[i]-dot(f,g->foot-eye);
        g->distance[i]=dot(g->buried[i],g->foot-eye+shift)+d/len(m);
    }

    V a = g->foot-eye, b = end-eye;
    g->near = fminf(a[2],b[2])-1.72f*r;
    float pad = 2.13f*r/g->near;
    int xl = col(fminf(a[0]/a[2],b[0]/b[2])-pad), xr = col(fmaxf(a[0]/a[2],b[0]/b[2])+pad);
    int yl,yr;
    for (int mirror=0; mirror<2; ++mirror) {
        float y0=(a[1]+2.f*EYE*mirror)/a[2], y1=(b[1]+2.f*EYE*mirror)/b[2];
        yl = row(fminf(y0,y1)-pad); yr = row(fmaxf(y0,y1)+pad);
        for (int j=yl; j<=yr; ++j) if (j>=0 && j<144)
            for (int i=xl; i<=xr; ++i) if (i>=0 && i<256)
                register_prism(&rays[mirror][j][i],id);
    }

    g->shadow = broken*(end-g->foot-(h/light[1])*light);
    g->shadow[1]=0;
    pad = r*3.f;
    xl = (int)(2*(x+fminf(0,g->shadow[0])-pad)+96);
    xr = (int)(2*(x+fmaxf(0,g->shadow[0])+pad)+96);
    yl = (int)(2*(z+fminf(0,g->shadow[2])-pad));
    yr = (int)(2*(z+fmaxf(0,g->shadow[2])+pad));
    for (int j=yl; j<=yr; ++j) if (j>=0 && j<110)
        for (int i=xl; i<=xr; ++i) if (i>=0 && i<192)
            register_prism(&footprints[j][i],id);
}

static void cluster(float x,float z,float h,float radius,float tilt,int count,int seed) {
    crystal(x,z,h,radius,tilt,.20f*(hash(seed,1)-.5f),seed);
    for (int i=0; i<count; ++i) {
        int k = seed*191+i;
        float a = TAU*(i+hash(k,10))/count;
        float size = (.1f+.61f*sq(hash(k,16)));
        float offset = radius*(.77f+1.52f*hash(k,12));
        float slope = (.19f+.67f*hash(k,13));
        crystal(x+cosf(a)*offset,z+sinf(a)*offset,h*size,
                radius*size*(.57f+.60f*hash(k,18)),tilt+slope*cosf(a),slope*sinf(a),k);
    }
}

static void light_field(void);

static void setup(void) {
    light = norm(v(-.88f,.34f,.60f));
    sun = linear(FOREGROUND);
    moonlight = linear(BRIGHT_CYAN);
    skylight = linear(BRIGHT_BLUE);
    mineral = linear(BLUE);
    night = linear(SELECTION);
    ground_setup();
    cluster(4.19f,10.2f,6.19f,.81f,.071f,15,51);
    cluster(3.2f,9.74f,3.71f,.51f,-.19f,8,29);
    cluster(5.34f,9.8f,4.45f,.48f,.29f,8,27);
    cluster(-6.4f,9.08f,3.58f,.54f,-.14f,14,56);
    cluster(-5.4f,8.89f,2.53f,.34f,.30f,7,49);
    cluster(-3.8f,6.24f,1.32f,.23f,.28f,9,61);
    cluster(3.1f,5.38f,.92f,.126f,-.18f,8,88);
    cluster(5.19f,6.42f,2.14f,.28f,.37f,9,44);
    cluster(-2.85f,4.87f,.78f,.104f,-.21f,8,73);

    // The distant ridge is studded with taller and taller outcrops.
    for (int i=0; i<245; i++) {
        float u=1.85f*(hash(i,28)-.5f), z=14.f+82.f*sq(hash(i,42));
        if (channel(u*z,z)<3.2f || fabsf(u+.10f)<.078f) continue;
        float h = (1.37f+sq(hash(i,3))*5.3f)*(.22f+.78f*sm(.05f,.6f,fabsf(u+.102f)));
        cluster(u*z,z,h,h*(.06f+.095f*hash(i,17)),.54f*(hash(i,1)-.5f),4,700+i);
    }

    // Splinters and gravel on the banks.
    for (int i=0; i<3050; i++) {
        float z=3.9f+12.2f*sq(hash(i,60)), x=(hash(i,61)-.5f)*1.84f*z;
        if (relief(x,z)<0) continue;
        float size = .02f+.26f*sq(sq(hash(i,62)))+.55f*sm(7.f,13.f,z)*sq(hash(i,57));
        float r = size*(.13f+.53f*sq(hash(i,58)));
        crystal(x,z,size,r,1.81f*(hash(i,63)-.5f),1.6f*(hash(i,64)-.5f),i+8904);
    }
    // Small washed fragments settle at the waterline and in hollows.
    for (int i=0; i<10400; i++) {
        float z=3.69f+6.4f*hash(i,70), x=(hash(i,71)-.5f)*1.84f*z;
        float h=relief(x,z);
        if (h<0 || h>.16f+.64f*sq(hash(i,72))) continue;
        float r=.004f+.036f*sq(hash(i,73));
        crystal(x,z,r*(.64f+1.38f*hash(i,76)),r,2.f*(hash(i,74)-.5f),
                2.f*(hash(i,75)-.5f),i+17350);
    }
    for (int i=0; i<420; i++) {
        float z=14.f+28.f*hash(i,145), x=(hash(i,341)-.56f)*.62f*z;
        if (relief(x,z)<0 || channel(x,z)>6.f) continue;
        float h=.046f+.74f*sq(hash(i,183));
        crystal(x,z,h,h*(.19f+.28f*hash(i,632)),hash(i,194)-.5f,
                hash(i,501)-.5f,34031+i);
    }
    light_field();
}

// Clip a camera ray against the facets, keeping the closest entrance.
static const Prism *trace(V ray,float *z,int *entry,int mirror) {
    const Bucket *bin = &rays[mirror][row(ray[1])][col(ray[0])];
    const Prism *body = NULL;
    for (int j=0; j<bin->n; ++j) {
        const Prism *g = &field[bin->id[j]];
        if (g->near>*z) continue;
        float in=0, out=*z;
        int face=0;
        for (int i=0; i<=g->last; ++i) {
            float b=dot(g->face[i],ray);
            float t=(g->d[i]+(2.f*EYE*mirror)*g->face[i][1])/b;
            if (b<0) {
                if (t>in) { in=t; face=i; }
            } else out=fminf(out,t);
            if (in>=out) break;
        }
        if (in<out) { body=g; *z=in; *entry=face; }
    }
    return body;
}

// Each impact makes a bowl, a steep raised lip and an apron of ejecta.
// Sample cells in 3D so that the scars foreshorten near the limb.
static float scars(V p, V key, float scale) {
    V q=scale*p;
    int i=floorf(q[0]), j=floorf(q[1]), k=floorf(q[2]);
    int cell=631*i+137*j+k;
    float r=.10f+.22f*hash(cell,62);
    V d=(q-v(i,j,k)-.33f-.34f*v(hash(cell,33),hash(cell,34),hash(cell,35)))/r;
    float t=dot(d,d);
    if (t>1.f) return 0;
    float slope=dot(key,d)-dot(p,key)*dot(p,d);
    return slope*(1.83f*expf(-19.f*sq(t-.44f))-.87f*expf(-71.f*sq(t-.72f)))
           -.19f*sm(.52f,.31f,t);
}

static V moon(V sky, float x, float y, float radius, float phase, V light_color) {
    x/=radius; y/=radius;
    float d=sqrtf(x*x+y*y);
    if (d>3.5f) return sky;
    float rim=expf(-9.f*fabsf(d-1.f));
    sky+=light_color*(.042f*rim+.040f*sm(3.5f,1.f,d));
    if (d>1.f) return sky;
    V p=v(x,y,sqrtf(1.f-d*d));
    V key=norm(v(-1.f,-.41f,phase));
    float marble=fbm3(5.f*p+v(16.f,1.f,7.f),7);
    float rock=fbm3(48.f*p,4)-.5f;
    float albedo=.72f+.33f*sm(.35f,.61f,marble)+.19f*rock;
    float terrain=.14f*(marble-.5f)+.23f*rock;
    terrain+=.29f*scars(p,key,5.f)+.25f*scars(p,key,11.f)
           +.22f*scars(p,key,27.f)+.17f*scars(p,key,54.f);
    float shade=dot(p,key)+terrain*(.38f+.61f*sm(-.03f,.15f,dot(p,key)));
    float diffuse=sqrtf(sat(shade*1.31f))*sm(-.058f,.064f,shade);
    V dark=BACKGROUND*.86f+BLUE*(.042f+.078f*marble+.025f*rim);
    return dark*(1.f-.38f*diffuse)+light_color*(1.04f*diffuse*albedo+.21f*rim*rim*sm(-.44f,.8f,shade));
}

static V air(float x, float y) {
    float glow=expf(-sq((x+.385f)/.39f)-sq(y/.212f));
    return mix(.52f*BLUE,.40f*MAGENTA+.55f*FOREGROUND,glow);
}

// Project the far relief once for the camera, the lake and the light
// probe. At these distances the view of each range is orthographic.
#define RIDGE 8192
#define HEIGHT 768
#define SLOPE 512
static V mountains[RIDGE+1][HEIGHT];

static void ranges(void) {
    float (*terrain)[RIDGE+1]=malloc((SLOPE+1)*sizeof(*terrain));
    float (*visibility)[RIDGE+1]=malloc((SLOPE+1)*sizeof(*visibility));
    if (!terrain || !visibility) { fprintf(stderr,"No memory for mountain relief.\n"); exit(1); }
    float step=2.f/RIDGE;
    V key=norm(v(-.87f,.35f,.18f));
    for (int layer=0;layer<3;layer++) {
        #pragma omp parallel for
        for (int k=0;k<=SLOPE;k++) {
            float d=(SLOPE-k)*.00049f;
            float shadow=-1;
            for (int i=0;i<=RIDGE;i++) {
                float x=i*step-1.f;
                float r=fbm(x*8.f+d*3.3f,23.44f+layer*3.72f+d*7.2f,8);
                float h=(.23f-.05f*layer)*(.75f-fabsf(.8f-r))-.04f;
                float outcrop=fabsf(fbm(53.f*x,93.f*d+layer,5)-.5f);
                h-=.81f*d+.021f*outcrop;
                terrain[k][i]=h;
                shadow=fmaxf(h,shadow-.395f*step);
                visibility[k][i]=sm(.0051f,0,shadow-h);
            }
        }
        #pragma omp parallel for
        for (int i=0;i<=RIDGE;i++) {
            float x=i*step-1.f;
            int j=0;
            V prev=v(0,0,0);
            for (int k=1;k<=SLOPE;k++) {
                float a=terrain[k-1][i], b=terrain[k][i];
                float dx=(terrain[k][i<RIDGE?i+1:i]-terrain[k][i>0?i-1:i])/(2.f*step);
                float dz=(b-a)/.00049f;
                V n=norm(v(-dx,1,dz));
                float direct=sat(dot(n,key))*(.11f+.89f*visibility[k][i]);
                float side=.49f*n[1]+.15f*n[2];
                V rock=SELECTION*.56f+BLUE*(.37f*side)+BRIGHT_RED*(.51f*direct);
                while (j<HEIGHT && j*step-.022f<=b) {
                    float y=j*step-.022f;
                    float f=sat((y-a)/fmaxf(.0000001f,b-a));
                    float mist=sm(-.014f,.073f,y)*(.22f+.145f*layer);
                    V c=mix(air(x,y),mix(prev,rock,f),mist);
                    c[3]=1;
                    mountains[i][j++]=c;
                }
                prev=rock;
            }
        }
    }
    free(visibility);
    free(terrain);
}

static V firmament(float x,float y) {
    V horizon=air(x,y);
    float plume=expf(-sq((y-.295f+.32f*x)/.11f));
    V sky=mix(BACKGROUND,.61f*SELECTION,sm(.51f,.04f,y));
    float dust=fbm(6.f*x,10.f*y,7);
    float clouds=fbm(7.f*x+1.65f*dust,47.f*y+1.9f*dust,7);
    float dustlane=fbm(27.f*x+3.5f*dust,39.f*y+2.7f*dust,6);
    sky+=mix(BLUE,MAGENTA,clouds)*(.51f*plume*sm(.26f,.71f,dust)*dustlane*dustlane);
    sky=moon(sky,x+.367f,y-.292f,.103f,-.57f,FOREGROUND);
    sky=moon(sky,x+.168f,y-.358f,.034f,-.18f,BRIGHT_BLUE);
    if (sq(x+.367f)+sq(y-.292f)>sq(.103f) && sq(x+.168f)+sq(y-.358f)>sq(.034f))
        sky+=stars(x,y)*(1.f+plume*.63f);
    float haze=expf(-fmaxf(y,0.f)*(7.9f+1.6f*(dust-.5f)));
    sky=mix(sky,horizon,haze);
    sky+=MAGENTA*(.075f*sm(.50f,.77f,clouds)*sm(.36f,.06f,y));
    sky+=ORANGE*(.42f*expf(-sq((x+.41f)/.18f)-sq((y-.045f)/.074f)));
    if (y<.16f && fabsf(x)<1.f) {
        float u=fminf(RIDGE-.001f,(x+1.f)*(.5f*RIDGE));
        float w=fmaxf(0,(y+.022f)*(.5f*RIDGE));
        int i=u, j=w;
        V a=mix(mountains[i][j],mountains[i+1][j],u-i);
        V b=mix(mountains[i][j+1],mountains[i+1][j+1],u-i);
        V c=mix(a,b,w-j);
        sky+=sm(1.f,.96f,fabsf(x))*(c-sky*c[3]);
        sky[3]=0;
    }
    return sky;
}

// Camera bins are unsuitable for secondary rays. A second index, in world
// space, encloses whole fans, then individual crystals. Missed branches
// can be skipped in one step, even after several internal reflections.
typedef struct { V lo, hi; int after; const Prism *solid; } Box;
static Box tree[2*MAX_CRYSTALS];
static V centres[MAX_CRYSTALS];
static int nodes, order[MAX_CRYSTALS], axis;

static int compare_centres(const void *a,const void *b) {
    float d=centres[*(const int *)a][axis]-centres[*(const int *)b][axis];
    return (d>0)-(d<0);
}

static void index_prisms(int from,int to) {
    Box *b=tree+nodes++;
    b->lo=v(500,500,500);
    b->hi=-b->lo;
    for (int k=from;k<to;k++) {
        Prism *g=field+order[k];
        V a=g->foot-eye, end=a+g->axis*g->height;
        for (int j=0;j<3;j++) {
            b->lo[j]=fminf(b->lo[j],fminf(a[j],end[j])-1.59f*g->radius);
            b->hi[j]=fmaxf(b->hi[j],fmaxf(a[j],end[j])+1.59f*g->radius);
        }
    }
    if (to-from==1) b->solid=field+order[from];
    else {
        V extent=b->hi-b->lo;
        axis=extent[0]<extent[2]?2:0;
        if (extent[1]>extent[axis]) axis=1;
        qsort(order+from,to-from,sizeof(*order),compare_centres);
        int mid=(to+from)/2;
        index_prisms(from,mid);
        index_prisms(mid,to);
    }
    b->after=nodes;
}

static const Prism *secondary(V p,V ray,const Prism *self,float *depth,int *face) {
    V inv=1.f/(ray+1.e-20f);
    const Prism *hit=NULL;
    for (int i=0;i<nodes;) {
        const Box *b=&tree[i];
        V a=(b->lo-p)*inv, z=(b->hi-p)*inv;
        float t0=0, t1=*depth;
        for (int k=0;k<3;k++) {
            t0=fmaxf(t0,fminf(a[k],z[k]));
            t1=fminf(t1,fmaxf(a[k],z[k]));
        }
        if (t0>t1) { i=b->after; continue; }
        ++i;
        const Prism *g=b->solid;
        if (!g || g==self) continue;
        float front=0,back=*depth;
        int first_face=-1,last_face=-1;
        for (int k=0;k<=g->last;k++) {
            float d=dot(g->face[k],ray);
            float t=(g->d[k]-dot(g->face[k],p))/d;
            if (d<0) {
                if (t>front) { front=t; first_face=k; }
            } else if (t<back) { back=t; last_face=k; }
            if (front>=back) break;
        }
        if (front<back && back>.0001f && (first_face>=0 || last_face>=0)) {
            *face=first_face>=0?first_face:last_face;
            *depth=first_face>=0?front:back;
            hit=g;
        }
    }
    return hit;
}

// Use the same crescents, mountains, stars and sunrise for transmitted
// rays as for the background. Extend the landscape around the camera.
#define FACE_SIZE 672
static V environment[6][FACE_SIZE+1][FACE_SIZE+1];

static V beyond(V d) {
    float x=atan2f(d[0],d[2]);
    float y=d[1]/fmaxf(.54f,sqrtf(1.f-d[1]*d[1]));
    float front=sm(.24f,.64f,d[2]);
    x=mix(x,d[0]/fmaxf(.24f,d[2]),front);
    y=mix(y,d[1]/fmaxf(.24f,d[2]),front);
    V c=night*(.61f+.83f*n2(4.f*x,15.f*y));
    if (y>-.05f) {
        V sky=linear(firmament(x,y));
        c=mix(c,sky,sm(-.05f,.045f,y));
    }
    float key=dot(d,light);
    float h=expf(-sq((d[1]-.15f)/.16f));
    V bounce=mineral*(.021f+.56f*expf(-sq((d[1]-.25f)/.116f))
                      +.61f*expf(-sq((d[1]-.50f+.19f*d[0])/.14f)));
    bounce+=sun*(.32f*h+.086f)*expf(-3.2f*(1.f-key));
    V cold=norm(v(.8f,.30f,-.54f));
    c+=bounce;
    c+=sun*(.89f*expf(-24.f*(1.f-key))+2.3f*expf(-145.f*(1.f-key))
             +11.8f*sm(.9968f,.9998f,key));
    c+=skylight*(1.32f*expf(-32.f*(1.f-dot(d,cold)))+2.14f*expf(-350.f*(1.f-dot(d,cold))));
    return c;
}

static V probe(V d) {
    int a=fabsf(d[0])>fabsf(d[1])?0:1;
    if (fabsf(d[2])>fabsf(d[a])) a=2;
    int side=2*a+(d[a]<0);
    float inv=.5f*FACE_SIZE/fabsf(d[a]);
    float x=fminf(FACE_SIZE-.001f,fmaxf(0.f,FACE_SIZE*.5f+inv*d[(a+1)%3]));
    float y=fminf(FACE_SIZE-.001f,fmaxf(0.f,FACE_SIZE*.5f+inv*d[(a+2)%3]));
    int i=x,j=y;
    V (*map)[FACE_SIZE+1]=environment[side];
    return mix(mix(map[j][i],map[j][i+1],x-i),mix(map[j+1][i],map[j+1][i+1],x-i),y-j);
}

// Soft shadows and ambient occlusion at successive heights. Integrate
// over the sky and a warm disc on the left using equal-area spirals.
static void light_field(void) {
    ranges();
    int n=0;
    for (int i=0;i<count_prisms;i++) {
        Prism *g=field+i;
        if (g->height<.11f) continue;
        centres[i]=g->foot+.5f*g->axis*g->height;
        order[n++]=i;
    }
    index_prisms(0,n);
    #pragma omp parallel for schedule(dynamic,8)
    for (int i=0;i<count_prisms;i++) {
        Prism *g=field+i;
        V u=norm(cross(light,v(0,1,0))), w=cross(light,u);
        g->levels=2+(int)(30.f*sm(.13f,3.7f,g->height));
        for (int j=0;j<=g->levels;j++) {
            V p=g->foot-eye+g->height*((float)j/g->levels)*g->axis;
            V sample=v(0,0,0);
            int rays=g->height<.15f ? 16:88;
            for (int k=0;k<rays;k++) {
                float t=(k+.5f)/rays, a=2.399963f*k;
                float x=cosf(a), y=sinf(a);
                V d=v(x*sqrtf(1.f-t*t),t,y*sqrtf(1.f-t*t));
                V s=light+.092f*sqrtf(t)*(u*x+w*y);
                int face;
                float dist=12;
                const Prism *obstacle=secondary(p,d,g,&dist,&face);
                sample[0]+=obstacle?.16f+.84f*sm(.07f,6.f,dist):1.f;
                dist=25;
                obstacle=secondary(p,s,g,&dist,&face);
                sample[1]+=obstacle?.08f+.15f*obstacle->milk:1.f;
            }
            g->irradiance[j]=sample/(float)rays;
        }
    }
    #pragma omp parallel for collapse(2) schedule(dynamic,8)
    for (int side=0;side<6;side++) for (int j=0;j<=FACE_SIZE;j++)
        for (int i=0;i<=FACE_SIZE;i++) {
            int a=side/2;
            V ray=v(0,0,0);
            ray[a]=side%2?-1:1;
            ray[(a+1)%3]=2.f*i/FACE_SIZE-1.f;
            ray[(a+2)%3]=2.f*j/FACE_SIZE-1.f;
            environment[side][j][i]=beyond(norm(ray));
        }
}

static inline V illumination(const Prism *g,float h) {
    float u=sat(h)*g->levels;
    int i=fminf(g->levels-1,(int)u);
    return mix(g->irradiance[i],g->irradiance[i+1],u-i);
}

static inline float fresnel(float cos_i) {
    float u=1.f-sat(cos_i);
    return .045f+.955f*sq(sq(u))*u;
}

// The secondary ray sees other spires as polished mineral. Stop tracing
// at this encounter and estimate diffuse transport with the sky integral.
static V surroundings(const Prism *self,V p,V d) {
    float depth=d[1]<0?fminf(60.f,(p[1]+EYE-.17f)/-d[1]):60.f;
    int f;
    const Prism *g=secondary(p,d,self,&depth,&f);
    if (!g) return probe(d);
    V z=p+d*depth;
    V n=g->face[f];
    float h=dot(z+eye-g->foot,g->axis)/g->height;
    V ir=illumination(g,h);
    V bounced=probe(refl(d,n))*fminf(.71f,.12f+.75f*fresnel(fabsf(dot(d,n))));
    V transmitted=probe(d)*.21f+g->tint*.115f;
    float s=.093f*ir[1]*sat(dot(n,light));
    V c=(bounced+transmitted)*ir[0]*(.17f+.72f*sm(-.1f,.7f,h))+sun*s;
    return mix(c,probe(d),.53f*sm(7.f,44.f,depth));
}

// An inclusion lies on an oblique cleavage plane inside the body. Follow
// the bent ray to the plane so that adjacent faces see displaced fragments.
static float inclusions(const Prism *g,V at,V d,float length) {
    V axis=g->axis, u=g->base, w=cross(u,axis);
    V origin=at+eye-g->foot;
    float sum=0;
    for (int i=0;i<6;i++) {
        int seed=(int)(g->tag*8000)+i;
        float slope=1.8f*(hash(seed,12)-.5f);
        V n=axis+u*slope+w*(hash(seed,14)-.5f);
        float y=.25f+.69f*hash(seed,31);
        float t=(g->height*y-dot(n,origin))/dot(n,d);
        if (t<0 || t>length) continue;
        V p=(origin+t*d)/g->radius;
        float a=dot(p,u)+1.4f*(hash(seed,18)-.5f), b=dot(p,w)+1.4f*(hash(seed,19)-.5f);
        float q=fmaxf(fabsf(a+.32f*b),fmaxf(fabsf(.42f*a-1.96f*b),fabsf(-.68f*a-1.2f*b)));
        float size=.24f+.58f*hash(seed,27);
        if (q>size+.05f) continue;
        float border=q-size+.08f*(n2(a*11.f,b*9.f)-.5f);
        float flake=sm(.63f,.85f,n2(a*80.f,b*64.f));
        float line=expf(-sq(117.f*border));
        float fill=sm(0.f,-.06f,border);
        float fracture=sm(.46f,.69f,n2(7.f*a,15.f*b));
        sum+=.039f*line+.18f*flake*fracture*fill+.028f*fill*(.42f+fracture);
    }
    return sum;
}

// Minerals precipitate on a pause in growth. Reflections from this
// buried crown reveal the old termination through the outer quartz.
static V phantom(const Prism *g,V origin,V ray,float length,float *inside) {
    float start=0,end=length;
    int enter=-1,leave=-1;
    for (int i=0;i<=2*g->sides;i++) {
        V n=g->buried[i];
        float cosine=dot(ray,n);
        float t=(g->distance[i]-dot(n,origin))/cosine;
        if (cosine<0) {
            if (t>start) { start=t; enter=i; }
        } else if (t<end) { end=t; leave=i; }
        if (start>=end) return v(0,0,0);
    }
    *inside=(end-start)/g->radius;
    V c=v(0,0,0);
    for (int side=0;side<2;side++) {
        int i=side?leave:enter;
        if (i<0) continue;
        V n=g->buried[i];
        V p=origin+(side?end:start)*ray+eye-g->foot;
        float x=dot(p,cross(g->axis,n))/g->radius;
        float h=dot(p,g->axis)/g->radius;
        float flecks=sm(.61f,.83f,n2(46.f*x,89.f*h));
        float streak=sm(.4f,.69f,n2(4.f*x,17.f*h+3.1f*x));
        float a=fabsf(dot(n,ray));
        float hot=.085f*sat(dot(n,light));
        float soft=.037f+.09f*sq(1.f-a)+.064f*flecks*streak;
        V reflection=probe(refl(ray,n));
        float weight=i>=g->sides?1.f:.31f+.35f*sq(1.f-a);
        c+=weight*(skylight*soft+sun*hot+.091f*reflection);
    }
    return c;
}

static V gem(const Prism *g,V p,V ray,int face) {
    V normal=g->face[face], rel=p+eye-g->foot;
    float incidence=-dot(normal,ray);
    float altitude=sat(dot(rel,g->axis)/g->height);
    V ir=illumination(g,altitude);
    float free_sky=ir[0], key=ir[1];
    float root=.34f+.66f*sm(.02f,.55f,altitude);
    float scale=g->radius/p[2];
    float detailed=sm(.008f,.033f,scale);
    float coating=fresnel(incidence);
    V mirror=refl(ray,normal);
    V exterior=surroundings(g,p,mirror);
    V color=coating*exterior;
    color+=sun*(key*.135f*expf(-47.f*(1.f-dot(mirror,light))));
    V glow=mix(g->tint,skylight,.18f);
    float dist=3.f*g->radius;
    int adjacent=face;
    for (int i=0;i<=g->last;i++) if (i!=face) {
        float t=g->d[i]-dot(g->face[i],p);
        if (t<dist) { dist=t; adjacent=i; }
    }
    float edge=fmaxf(0,dist/g->radius);
    float width=.0043f+fminf(.025f,.00013f/scale);
    float rim=expf(-edge/width);
    float wash=expf(-edge*26.f);
    V bevel=norm(normal+g->face[adjacent]);
    float sheen=sat(dot(bevel,light));
    V glint=probe(refl(ray,bevel));
    V warm=mix(moonlight,sun,sheen*key);
    float polish=(.26f+.74f*free_sky)*(.51f+.49f*root);
    color+=polish*rim*(glint*1.32f+warm*(.089f+.86f*key*sheen));
    color+=polish*wash*(glint*.124f+warm*.033f);
    color+=sun*(.028f*sat(dot(normal,light))*key);

    // Snell's law, total internal reflection, and extinction in the bulk.
    // Keep separate colour throughput for the violet tint of deep paths.
    const float eta=1.54f;
    V d=ray/eta+normal*(incidence/eta-sqrtf(1.f-(1.f-sq(incidence))/sq(eta)));
    V at=p;
    V power=v(1,1,1)*(1.f-coating);
    float milk=g->milk;
    int crown=face>=g->sides;
    int fracture=face>2*g->sides;
    for (int bounce=0;bounce<8;bounce++) {
        int exit_face=-1;
        float t=1.e6f;
        for (int i=0;i<=g->last;i++) if (i!=face) {
            float c=dot(g->face[i],d);
            if (c<=0) continue;
            float far=(g->d[i]-dot(g->face[i],at))/c;
            if (far<t) { exit_face=i; t=far; }
        }
        if (exit_face<0) break;
        t=fmaxf(0,t);
        float buried=0;
        if (detailed>0 && bounce<3) {
            V inner=phantom(g,at,d,t,&buried);
            float density=sm(.018f,.048f,scale)+.66f*sm(.38f,.91f,g->tag);
            color+=power*inner*(detailed*free_sky*(.48f+.56f*milk)*fminf(1.f,density));
            color+=power*moonlight*(inclusions(g,at,d,t)*detailed*free_sky);
        }
        at+=d*t;
        face=exit_face;
        V n=g->face[face];
        if (detailed>0 && bounce<4) {
            float gap=2*g->radius;
            for (int i=0;i<=g->last;i++) if (i!=face)
                gap=fminf(gap,g->d[i]-dot(g->face[i],at));
            float line=expf(-fmaxf(0,gap)/(width*g->radius*1.53f));
            color+=power*(skylight+glint)*(.18f*line*detailed*free_sky);
        }
        float k=dot(n,d);
        float thickness=t/g->radius;
        float extinction=.103f+.19f*milk;
        float attenuation=expf(-thickness*extinction-.126f*detailed*buried);
        float h=sat(dot(at+eye-g->foot,g->axis)/g->height);
        V end=illumination(g,h);
        float along=sat(dot(n,light));
        color+=power*(1.f-attenuation)*(glow*(.14f+.34f*milk)*end[0]+sun*(.23f*along*end[1]));
        power*=attenuation*(1.f-(1.f-g->tint)*fminf(.41f,.076f*thickness));
        float radical=1.f-sq(eta)*(1.f-k*k);
        if (radical>0) {
            float exit_cos=sqrtf(radical);
            V out=d*eta+n*(exit_cos-eta*k);
            float f=fresnel(exit_cos);
            V background=bounce<4?surroundings(g,at,out):probe(out);
            color+=power*background*((1.f-f)*(.23f+.77f*end[0])*(.38f+.62f*h));
            power*=f;
        }
        if (dot(power,power)<.003f) break;
        d=refl(d,n);
    }
    color+=power*glow*(.28f*free_sky);

    // Interrupted striations are parallel to beds of quartz growth.
    if (scale>.002f) {
        float u=dot(cross(g->axis,normal),rel)/g->radius+14.f*g->tag;
        float w=dot(g->axis,rel)/g->radius;
        float h=w+.067f*u;
        float patch=sm(.42f,.71f,n2(u*8.f,h*11.f));
        float frequency=fminf(131.f,1940.f*scale);
        float grooves=sm(.61f,.87f,n2(6.f*u,frequency*h));
        float chisel=sm(.61f,.83f,n2(u*103.f,w*12.f));
        float texture=patch*grooves+.13f*chisel*sm(.48f,.69f,n2(u*8.f,w*5.f));
        color+=sm(.002f,.009f,scale)*texture*(moonlight*.027f+.026f*exterior);
        if (fracture) {
            float flakes=sm(.37f,.71f,n2(13.f*u,23.f*w));
            color=mix(color,glow*.24f,.23f);
            color+=flakes*(.066f*warm+.12f*exterior)*free_sky;
        }
    }
    color+=mineral*(.024f+.071f*crown)*free_sky;
    return color*root*(.41f+.59f*free_sky);
}

// Faceted grains of salt have chipped edges and distinct slopes. The
// nearest two nuclei determine the crack between adjacent grains.
static V granules(float x,float y) {
    int u=floorf(x), v0=floorf(y);
    float r=9, next=9;
    V grain=v(0,0,0);
    for (int i=u-1;i<=u+1;i++) for (int j=v0-1;j<=v0+1;j++) {
        float a=x-i-.12f-.76f*hash(i,j), b=y-j-.12f-.76f*hash(i,j+82);
        float t=a*a+b*b;
        if (t<r) {
            next=r;
            r=t;
            grain=v(hash(i-311,j)-.5f+.5f*a,hash(i,j-219)-.5f+.5f*b,hash(i,j+12));
        } else next=fminf(t,next);
    }
    grain[2]=(.5f+.94f*grain[2])*(.44f+.56f*sm(0.f,.074f,next-r));
    return grain;
}

static V beach(V p,V ray) {
    float x=p[0], z=p[2];
    float h=relief(x,z), rough=sm(-.012f,.018f,h);
    float shade=1.f, ao=1.f, shine=0.f;
    int tile=(int)(2*x+96);
    if (z<55.f && tile>=0 && tile<192) {
        Bucket *bin=&footprints[(int)(2*z)][tile];
        for (int i=0;i<bin->n;i++) {
            const Prism *g=&field[bin->id[i]];
            V q=p-g->foot; q[1]=0;
            float dist=len(q)/g->radius;
            float contact=sm(2.9f,.75f,dist);
            ao=fminf(ao,1.f-.74f*contact);
            shine=fmaxf(shine,contact*sm(.14f,.46f,g->height));
            float t=sat(dot(q,g->shadow)/dot(g->shadow,g->shadow));
            float dx=len(q-t*g->shadow)/g->radius;
            shade=fminf(shade,sm(.87f-.59f*t,1.2f+.52f*t,dx));
        }
    }
    float step=.004f+.00032f*z;
    float a=(relief(x+step,z)-h)/step, b=(relief(x,z+step)-h)/step;
    float stone=n2(x*6.f,z*6.f);
    V plate=granules(24.f*x+13.f*z,24.f*z-13.f*x);
    float wet=sm(.16f,.01f,h);
    V n=norm(v(-a+.72f*plate[0],1,-b+.72f*plate[1]));
    V reflection=refl(ray,n);
    float diffuse=sat(dot(n,light))*shade;
    float gloss=expf(-(53.f+125.f*wet)*(1.f-dot(reflection,light)));
    V rock=night*(.38f+.91f*n[1]*ao)+mineral*(.046f*shine)+sun*(.21f*diffuse);
    rock*=plate[2]*(.42f+stone*.77f)*(.98f-.48f*wet);
    float nearby=sm(21.f,9.f,z);
    rock=mix(night*1.39f,rock,.45f+.55f*nearby);
    rock+=nearby*(sun*(.77f*gloss*shade)+probe(reflection)*(.045f*wet*fresnel(-dot(ray,n))));
    if (rough>.999f) return rock*ao;
    // Trace the reflected landscape from a virtual camera below the
    // water. Low, crosscutting waves break the reflected tips into arcs.
    float f=fminf(1.f,9.f/z);
    float along=z<9.f ? z : 18.f-81.f/z;
    float A=8.f*along+3.f*x*f;
    float B=19.f*along-8.f*x*f;
    float C=44.f*along+5.f*x*f;
    float D=84.f*along+23.f*x*f;
    float bow=sin(A+1.2f*cosf(.39f*B));
    float wave=bow*.016f+.019f*sinf(B+1.8f*bow)+.014f*sinf(C+2.7f*sinf(.89f*B))
                +.008f*sinf(D+3.7f*n2(.094f*D,.31f*C))+.043f*(n2(14.f*x*f,46.f*along)-.5f);
    float u=x/z+f*(.021f*bow-.022f*sinf(B)+.009f*sinf(.63f*D));
    float w=fminf(.56f,EYE/z+1.31f*wave*f);
    V water=night*(.49f+.24f*shade+.093f*bow);
    water+=sun*(.044f*expf(-sq((u+.32f)/.23f)-sq((w-.22f)/.235f)));
    float depth=200.f;
    int face;
    V reflected=v(u,w,1);
    const Prism *g=trace(reflected,&depth,&face,1);
    float grazing=sat(.5f*(EYE/z+w));
    float mirror=.27f+.56f*fresnel(grazing);
    if (g) {
        V image=gem(g,reflected*depth-2.f*eye,norm(reflected),face);
        water+=mirror*mix(image,linear(air(u,w)),1.f-expf(-.012f*depth));
    } else water+=mirror*linear(firmament(u,w));
    return mix(water,rock,rough)*ao;
}

static V scene(float x,float y) {
    y-=LEVEL;
    V ray=v(x,y,1.f);
    float z=ground_depth(x,y);
    int hit;
    const Prism *g=trace(ray,&z,&hit,0);
    V color;
    if (z>170.f)
        color=linear(firmament(x,y));
    else {
        V p=ray*z;
        float dist=len(p);
        color=g?gem(g,p,ray*z/dist,hit):beach(p+eye,ray*z/dist);
        float dust=fbm(x*6.f,y*18.f+z*.12f,4);
        float haze=1.f-expf(-.018f*fmaxf(0,dist-5.f)*(.77f+.58f*dust));
        color=mix(color,linear(air(x,y)),haze*(.32f+.68f*haze));
    }
    // Glare from the warm reflection on the broad west-facing facet.
    float angle=sq((x-.389f)/.075f)+sq((y-.237f)/.104f);
    color+=sun*(.024f*expf(-angle)+.052f*expf(-4.f*angle));
    return display(color*(1.f-.64f*(x*x*.61f+sq(y-.094f))));
}
