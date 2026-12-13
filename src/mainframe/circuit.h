// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_GAIN .72f
#define SCATTER_LAST_WEIGHT .047f

// A valley cut through a ceramic backplane. Dimensions below are in board
// coordinates. The die, its socket, and the combs of leads are separate
// solids, including the little solder fillets at the foot of each lead.
enum Finish {
    SILICON, SUBSTRATE, STEEL, TIN, PORCELAIN, SINK, CAPSULE, CAN,
    LIGHT, SIGNAL, WAFER, INSULATOR, STRIP
};
typedef struct {
    V lo,hi;
    enum Finish mat;
    float radius, power, grain;
} Part;
static Part parts[125000];
static int count;
static inline float random01(void) {
    static int n;
    return hash(2940,++n);
}
static void part(float x,float z,float y,float w,float d,float h,
                 enum Finish m,float r,float power) {
    if(count >= (int)(sizeof(parts)/sizeof(*parts))) abort();
    V b=v(w*.5f,h*.5f,d*.5f),p=v(x,y+b[1],z);
    parts[count++]=(Part){p-b,p+b,m,r,power,random01()};
}
static void component(float x,float z,float y,float r,int flip,int led) {
    float w=r*(flip ? .52f:1.f),d=r*(flip ? 1.f:.52f);
    part(x,z,y,w,d,.41f*r,led?SIGNAL:random01()>.37f?PORCELAIN:SILICON,.034f*r,1.5f);
    for(int s=-1;s<=1;s+=2)
        part(x+(flip?0:s*r*.404f),z+(flip?s*r*.404f:0),y,
             w*(flip?1.05f:.21f),d*(flip?.21f:1.05f),.425f*r,TIN,.035f*r,0);
}
// Detail in groups, with a few unpopulated pads where a filter was omitted.
static void bank(float x,float z,float y,float r,int n,int flip) {
    for(int i=0;i<n;i++){
        float t=(i-.5f*(n-1))*r*.79f;
        float a=x+(flip?t:0), b=z+(flip?0:t);
        part(a,b,y,r*(flip?.62f:1.27f),r*(flip?1.27f:.62f),r*.033f,STEEL,.004f,0);
        if(random01()>.15f) component(a,b,y+.029f*r,r,flip,random01()>.953f);
    }
}
static void capacitor(float x,float z,float d,float h) {
    part(x,z,0,d*1.07f,d*1.07f,h*.055f,SUBSTRATE,d*.036f,0);
    part(x,z,h*.055f,d,d,h*.91f,CAPSULE,.01f,random01());
    part(x,z,h*.965f,d*.924f,d*.924f,h*.035f,CAN,.01f,0);
    if(random01()>.44f) part(x,z,h*.10f,d*1.002f,d*1.002f,h*.015f,CAPSULE,.01f,1.8f);
}
static void lead(float x,float z,float w,float d,float y,float pitch,int n,
                 float h,int flip,float power) {
    for(int i=0;i<n;i++) {
        float l=pitch*(i-.5f*(n-1)), t=pitch*(.48f+.05f*random01());
        for(int s=-1;s<=1;s+=2) {
            float a=x+(flip?s*w*.5f:l),b=z+(flip?l:s*d*.5f);
            // Form each gull-wing terminal in a local frame.
            #define BEND(off,base,depth,height,m,r) \
                part(a+(flip?s*(off)*pitch:0),b+(flip?0:s*(off)*pitch), \
                  y+(base),flip?(depth)*pitch:t,flip?t:(depth)*pitch,height,m,pitch*(r),0)
            BEND(1.79f,0,1.9f,.123f*pitch,TIN,.045f);
            BEND(1.67f,.087f*pitch,1.47f,.18f*pitch,STEEL,.07f);
            BEND(1.15f,.10f*pitch,.30f,h,STEEL,.10f);
            BEND(.51f,h-.043f*pitch,1.50f,.19f*pitch,STEEL,.08f);
            #undef BEND
            if(power>0 && (i%8==3||i%8==4||random01()>.76f))
                part(a+(flip?s*pitch*1.17f:0),b+(flip?0:s*pitch*1.17f),
                     y+h*.2f,flip?.36f*pitch:t*.8f,flip?t*.8f:.36f*pitch,h*.46f,SIGNAL,.012f*pitch,power);
        }
    }
}
static void mesa(float x,float z,float w,float d,float h,float power) {
    int n=fmaxf(4,floorf(d/.16f));
    float pitch=d/(n+1);
    part(x,z,0,w*.9f,d*.94f,h*.31f,INSULATOR,.022f,0);
    part(x,z,h*.28f,w*.95f,d*.95f,h*.11f,LIGHT,.012f,power);
    part(x,z,h*.38f,w,d,h*.48f,SILICON,.055f*h,0);
    part(x,z,h*.85f,w*.95f,d*.94f,h*.15f,SINK,.026f*h,0);
    lead(x,z,w,d,0,pitch,n,h*.55f,1,power);
}
static void radiator(float x,float z,float y,float w,float d,float h,int n,int flip,float power) {
    part(x,z,y,w,d,h*.12f,SUBSTRATE,.01f,0);
    part(x,z,y+.11f*h,w*.95f,d*.95f,h*.095f,LIGHT,.01f,power);
    part(x,z,y+.2f*h,w,d,h*.13f,SINK,.01f,0);
    for(int i=0;i<n;i++) {
        float a=(i+.5f)/n-.5f;
        part(x+(flip?0:w*a),z+(flip?d*a:0),y+.32f*h,
            flip?w:w*.46f/n,flip?d*.46f/n:d,h*.68f,SINK,.012f,0);
    }
}
// Irregular fields of processor cores under the cover glass.
static void core(float x,float z,float y,float w,float d,int depth) {
    float r=random01();
    if(depth<5 && fmaxf(w,d)>.65f && (depth<3||r>.14f)) {
        float f=(random01()*.38f+.31f);
        if(w>d) {
            core(x-w*(1-f)*.5f,z,y,w*f,d,depth+1);
            core(x+w*f*.5f,z,y,w*(1-f),d,depth+1);
        } else {
            core(x,z-d*(1-f)*.5f,y,w,d*f,depth+1);
            core(x,z+d*f*.5f,y,w,d*(1-f),depth+1);
        }
    } else {
        part(x,z,y,w-.024f,d-.024f,.028f,WAFER,.005f,.07f+.71f*r);
    }
}
static void processor(void) {
    const float x=5.f,z=-1.f;
    part(x,z,0,6.17f,6.17f,.105f,SUBSTRATE,.037f,0);
    part(x,z,.103f,5.98f,5.98f,.08f,STEEL,.014f,0);
    part(x,z,.181f,5.68f,5.68f,.365f,INSULATOR,.022f,0);
    part(x,z,.238f,5.7f,5.7f,.119f,LIGHT,.01f,4.f);
    part(x,z,.535f,5.95f,5.95f,.22f,STRIP,.032f,.7f);
    part(x,z,.753f,5.85f,5.85f,.64f,SILICON,.056f,0);
    lead(x,z,5.85f,5.85f,0,.17f,32,.9f,0,1.2f);
    lead(x,z,5.85f,5.85f,0,.17f,32,.9f,1,1.2f);
    part(x,z,1.19f,5.88f,5.88f,.017f,TIN,.007f,0);
    part(x,z,1.341f,5.68f,5.68f,.11f,SUBSTRATE,.024f,0);
    part(x,z,1.45f,4.89f,4.89f,.092f,STEEL,.025f,0);
    part(x,z,1.54f,4.74f,4.74f,.29f,LIGHT,.02f,3.f);
    part(x,z,1.83f,4.96f,4.96f,.245f,SINK,.027f,0);
    part(x,z,2.072f,4.74f,4.74f,.131f,STRIP,.042f,1.3f);
    part(x,z,2.19f,4.51f,4.51f,.14f,SILICON,.024f,0);
    part(x,z,2.325f,3.89f,3.89f,.04f,LIGHT,.01f,3.f);
    core(x,z,2.36f,3.85f,3.85f,0);
    for(int s=-1;s<=1;s+=2) {
        for(int f=0;f<2;f++) {
            for(int i=-2;i<=2;i++) bank(x+(f?i:.5f*5.29f*s),z+(f?.5f*5.29f*s:i),1.444f,.177f,6,f);
            for(int i=0;i<12;i++) {
                float u=(i-5.5f)*.38f;
                for(int n=0;n<3;n++) {
                    float pos=u+.08f*(n-1);
                    part(x+(f?pos:2.392f*s),z+(f?2.392f*s:pos),1.532f,
                         f?.057f:.132f,f?.132f:.057f,.32f,STEEL,.012f,0);
                }
            }
            for(int i=0;i<4;i++) {
                float u=(i-1.5f)*1.19f;
                part(x+(f?u:2.453f*s),z+(f?2.453f*s:u),1.873f,
                    f?1.078f:.082f,f?.082f:1.078f,.15f,SILICON,.013f,0);
                part(x+(f?u:2.49f*s),z+(f?2.49f*s:u),1.931f,
                    f?.82f:.023f,f?.023f:.82f,.027f,SIGNAL,.003f,i%3?1.f:4.f);
            }
        }
    }
}
static void populate(void) {
    processor();
    mesa(-4.8f,2.15f,2.85f,3.95f,1.57f,1.22f);
    radiator(-4.8f,2.15f,1.56f,2.43f,3.46f,.86f,14,1,.75f);
    mesa(-1.88f,3.21f,1.11f,2.84f,.65f,.57f);
    mesa(-.04f,3.21f,1.11f,2.84f,.65f,.32f);
    capacitor(-3.63f,-.88f,.74f,1.38f);
    capacitor(-4.56f,-.88f,.74f,1.71f);
    capacitor(-4.56f,-1.84f,.74f,1.52f);
    capacitor(-5.6f,-1.55f,.92f,2.12f);
    capacitor(-.77f,1.33f,.59f,.92f);
    capacitor(-1.49f,1.33f,.59f,1.15f);
    radiator(10,-4.6f,0,2.7f,3.33f,2.4f,14,1,.4f);
    mesa(-4.2f,-6.69f,1.85f,1.6f,.68f,.67f);
    mesa(-2.1f,-6.47f,1.2f,1.75f,.55f,.25f);
    mesa(-.16f,-6.97f,1.28f,1.95f,.71f,.55f);
    radiator(.97f,-7.69f,0,.74f,2.03f,1.04f,9,1,.21f);
    for(int i=0;i<3;i++) {
        capacitor(1.89f,-7.88f+i*.74f,.57f,1.25f);
        bank(.33f+i*.28f,-5.45f,0,.19f,5,0);
        bank(-2.83f,-.46f+i*.37f,0,.237f,4,1);
    }
    bank(1.73f,-4.19f,0,.275f,6,0);
    bank(1.36f,-4.19f,0,.221f,7,0);
    bank(1.23f,2.31f,0,.275f,7,0);
    bank(-2.09f,-5.16f,0,.225f,13,1);
    for(int i=0;i<4;i++) bank(3.07f,2.66f+.43f*i,0,.29f,9,1);
    for(int i=0;i<4;i++) capacitor(5.f+i*.95f,3.53f,.78f,1.11f+.53f*random01());
    radiator(-.23f,6.84f,0,2.7f,3.3f,1.5f,10,0,.75f);
    mesa(3.64f,7.01f,2.66f,3.11f,1.26f,1.8f);
    for(int i=0;i<4;i++) capacitor(-4.38f+i*.95f,5.5f,.78f,1.91f+.5f*random01());
    for(int j=-2;j<18;j++) for(int i=-9;i<23;i++) {
        if(i<2 && j<2) continue;
        float w=2.27f+1.8f*random01(),d=1.61f+2.71f*random01();
        float x=2.9f+i*5.2f,z=1.43f+j*5.2f;
        if(x<-9.f-.48f*z || x>1.83f*(z+12.f)) continue;
        float k=.53f+1.18f*sm(5,41,z),h=k*(1.f+3.3f*random01());
        float ridge=.76f+1.46f*sq(n2(x*.09f+8.f,z*.05f));
        h*=mix(1.f,ridge,sm(14.f,33.f,z))*(1.f-.54f*sm(12,28,z)*sm(15.f,0.f,fabsf(x+4.f)));
        float energy=.05f+.74f*sq(random01());
        float r=random01();
        if(r<.31f) {
            for(int u=-1;u<=1;u++) for(int l=-1;l<=1;l++) {
                if(random01()>.61f) continue;
                capacitor(x+1.41f*u,z+1.42f*l,1.18f,h*(.66f+.54f*random01()));
            }
        } else if(r<.6f) radiator(x,z,0,w,d,h,8+random01()*11,random01()>.5f,energy);
        else {
            int levels=1+floorf(random01()*3);
            for(int n=0;n<levels;n++) {
                float H=h/levels,y=H*n;
                part(x,z,y,w*.95f,d*.95f,H*.15f,LIGHT,.02f,energy);
                part(x,z,y+.15f*H,w,d,H*.58f,STRIP,.033f,energy);
                part(x,z,y+.72f*H,w*.95f,d*.95f,H*.28f,SINK,.03f,0);
            }
        }
        if(j<5) bank(x,z-2.3f,0,.23f,12,1);
    }
    // Return the under-cap grille around the four rounded corners.
    for(int i=-1;i<=1;i+=2) for(int j=-1;j<=1;j+=2) {
        float u=5.f+i*2.36f,w=-1.f+j*2.36f;
        part(u,w,1.522f,.152f,.152f,.326f,STEEL,.031f,0);
        part(u,w,1.585f,.155f,.155f,.035f,SILICON,.014f,0);
        part(u,w,1.757f,.155f,.155f,.035f,SILICON,.014f,0);
    }
    // The last three pieces of a stacked mesa are its light well, strip
    // and cap. Fit its crown after all the stacks have been positioned.
    int limit=count;
    for(int j=1;j<limit;j++) {
        Part cap=parts[j];
        if(cap.mat!=SINK || parts[j-1].mat!=STRIP) continue;
        V centre=(cap.hi+cap.lo)*.5f,span=cap.hi-cap.lo;
        float x=centre[0],z=centre[2],top=cap.hi[1];
        if(z<3.f || z>55.f) continue;
        if(j+1<limit && parts[j+1].mat==LIGHT && fabsf(parts[j+1].lo[1]-top)<.01f) continue;
        float k=cap.grain,w=span[0],d=span[2];
        if(k<.39f) {
            radiator(x-.12f*w,z,top,w*.61f,d*.78f,.41f+2.1f*k,9,k<.17f,.25f);
            bank(x+.332f*w,z,top,.247f,6,0);
        } else if(k<.84f) {
            float m=.27f+.81f*k;
            for(int i=0;i<5;i++){
                float a=x+(i-2)*.16f*w, b=z+.14f*d;
                float h=m*(.62f+.27f*hash(j,i));
                part(a,b,top,.116f*w,.51f*d,h,SILICON,.018f,0);
                part(a,b,top+h,.096f*w,.47f*d,.062f,STEEL,.01f,0);
            }
            bank(x,z-.285f*d,top,.21f,9,1);
        }
    }
}

// Median-split BVH for visibility, shadows and the reflection in the mask.
typedef struct {
    V lo,hi;
    int start,end,left,right;
} Node;
static Node nodes[92000];
static int nn,axis;
static inline V vmin(V a,V b) { return v(fminf(a[0],b[0]),fminf(a[1],b[1]),fminf(a[2],b[2])); }
static inline V vmax(V a,V b) { return v(fmaxf(a[0],b[0]),fmaxf(a[1],b[1]),fmaxf(a[2],b[2])); }
static int order(const void *a,const void *b) {
    const Part *x=a,*y=b;
    float d=(x->lo[axis]+x->hi[axis])-(y->lo[axis]+y->hi[axis]);
    return (d>0)-(d<0);
}
static int tree(int a,int b) {
    int j=nn++;
    if(j>=(int)(sizeof(nodes)/sizeof(*nodes))) abort();
    V lo=parts[a].lo,hi=parts[a].hi,l=lo+hi,h=l;
    for(int i=a+1;i<b;i++) {
        Part p=parts[i];
        lo=vmin(lo,p.lo); hi=vmax(hi,p.hi);
        l=vmin(l,p.lo+p.hi); h=vmax(h,p.lo+p.hi);
    }
    nodes[j]=(Node){lo,hi,a,b,0,0};
    if(b-a>4) {
        V d=h-l;
        axis=d[0]>d[2]?0:2;
        if(d[1]>d[axis]) axis=1;
        qsort(parts+a,b-a,sizeof(*parts),order);
        nodes[j].left=tree(a,(a+b)/2);
        nodes[j].right=tree((a+b)/2,b);
    }
    return j;
}
static inline float farthest(V a) { return fmaxf(a[0],fmaxf(a[1],a[2])); }
static inline float nearest(V a) { return fminf(a[0],fminf(a[1],a[2])); }
static inline float slab(V ro,V inv,V lo,V hi) {
    V a=(lo-ro)*inv,b=(hi-ro)*inv;
    float start=farthest(vmin(a,b)),end=nearest(vmax(a,b));
    return end>=fmaxf(.0002f,start)?start:1.e6f;
}
static inline int round_part(Part b) { return b.mat==CAN || b.mat==CAPSULE; }
static inline V rounded(V pos,Part b) {
    if(round_part(b)) {
        V u=pos-(b.hi+b.lo)*.5f;
        u[1]=0;
        return u;
    }
    return pos-vmin(vmax(pos,b.lo+b.radius),b.hi-b.radius);
}
static int trace(V ro,V ray,float *depth,int shadow) {
    V inv=1.f/(ray+1.e-14f);
    float t=*depth;
    int id=-1,stack[40],top=0;
    stack[top++]=0;
    while(top) {
        Node b=nodes[stack[--top]];
        if(slab(ro,inv,b.lo,b.hi)>t) continue;
        if(b.left) {
            stack[top++]=b.right;
            stack[top++]=b.left;
            continue;
        }
        for(int j=b.start;j<b.end;j++) {
            Part p=parts[j];
            float a=slab(ro,inv,p.lo,p.hi);
            if(a<.0002f || a>=t) continue;
            if(round_part(p)) {
                V m=ro-(p.lo+p.hi)*.5f;
                m[1]=0;
                float r=.5f*(p.hi[0]-p.lo[0]),u=dot(m,ray),f=1.f-sq(ray[1]);
                float disc=u*u-(dot(m,m)-r*r)*f;
                if(disc<=0) continue;
                float q=sqrtf(disc);
                a=fmaxf(a,(-u-q)/f);
                float y=ro[1]+a*ray[1];
                if(a>=t||a>(q-u)/f||y<p.lo[1]-.0001f||y>p.hi[1]+.0001f) continue;
            } else if(!shadow) {
                float r=p.radius;
                V e=rounded(ro+a*ray,p);
                // Newton iteration, tangent planes of the fillet. A box
                // plane is already exact for the vast majority of hits.
                for(int k=0;k<5;k++) {
                    float rr=dot(e,e);
                    if(rr<=sq(r+.00004f)) break;
                    float dr=dot(e,ray);
                    if(dr>=0) { a=t;break; }
                    a+=(r*sqrtf(rr)-rr)/dr;
                    e=rounded(ro+a*ray,p);
                }
                if(a>=t||dot(e,e)>sq(r+.00018f)) continue;
            }
            if(shadow) return j;
            t=a;
            id=j;
        }
    }
    *depth=t;
    return id;
}

// Four footprints of the top envelope of the board. Subtract the height
// at the shading point to estimate obscurance at each scale.
enum { MAP=2048 };
static float heights[MAP*MAP];
static void occlusion_map(void) {
    for(int n=0;n<count;n++) {
        Part p=parts[n];
        float r=.5f*(p.hi[0]-p.lo[0]);
        int l=fmaxf(1,(p.lo[0]+12.f)*80+.5f),k=fminf(MAP,(p.hi[0]+12.f)*80+.5f);
        int t=fmaxf(1,(p.lo[2]+10.f)*80+.5f),b=fminf(MAP,(p.hi[2]+10.f)*80+.5f);
        for(int j=t;j<b;j++) for(int i=l;i<k;i++) {
            if(round_part(p) && sq(i/80.f-12-p.lo[0]-r)+sq(j/80.f-10-p.lo[2]-r)>r*r) continue;
            heights[j*MAP+i]=fmaxf(heights[j*MAP+i],p.hi[1]);
        }
    }
}
static inline float occluded(int index,float dx,float dz,float y,float scale) {
    float a=sat((heights[index]-y)*scale);
    float b=sat((heights[index+1]-y)*scale);
    float c=sat((heights[index+MAP]-y)*scale);
    float d=sat((heights[index+MAP+1]-y)*scale);
    return mix(mix(a,b,dx),mix(c,d,dx),dz);
}
static float ambient(V p,V n) {
    float x=(p[0]+12.f)*80,z=(p[2]+10.f)*80;
    if(x<134||x+134>=MAP||z<134||z+134>=MAP) return .73f;
    float sum=0;
    for(int step=3;step<84;step*=3) {
        float ypos=p[1]+n[1]*(step*.0025f);
        float u=x+.6f*step*n[0],v=z+.6f*step*n[2];
        int k=(int)u+MAP*(int)v;
        u-=(int)u;
        v-=(int)v;
        float h=80.f/step;
        sum+=occluded(k+step,u,v,ypos,h)*sat(1+n[0])
            +occluded(k-step,u,v,ypos,h)*sat(1-n[0])
            +occluded(k+MAP*step,u,v,ypos,h)*sat(1+n[2])
            +occluded(k-MAP*step,u,v,ypos,h)*sat(1-n[2]);
    }
    float weight=sm(134.f,196.f,fminf(fminf(x,z),MAP-fmaxf(x,z)));
    return mix(.73f,expf(-sum*.226f),weight);
}
static const V eye={-3.f,5.f,-12.f,0};
static V sun;
static void setup(void) {
    sun=norm(v(-.255f,.29f,.92f));
    populate();
    tree(0,count);
    occlusion_map();
}

static inline float frac(float x) { return x-floorf(x); }
static inline float repeat(float x) { return fabsf(frac(x)-.5f); }
static inline float flare(float a,float w) { return 1.f/(1.f+sq(a/w)); }
static inline float rect(float x,float z,float w,float d) { return fmaxf(fabsf(x)-w,fabsf(z)-d); }
typedef struct {
    V diffuse,emit;
    float metal,rough;
} Surface;
static Surface laminate(V p) {
    float x=p[0],z=p[2];
    // Copper pours and etched jogs occupy the gaps between signal banks.
    float U=x*.99f+.74f,W=z*.99f-.35f;
    int i=floorf(U),j=floorf(W);
    float seed=hash(i,j);
    float a=frac(U)-.5f,b=frac(W)-.5f;
    if(seed<.5f) { float k=a;a=b;b=k; }
    float side=a+fminf(.36f,fmaxf(0.f,b+.03f))*(seed>.73f?-1:1);
    float lane=frac(side*14.4f);
    float edge=repeat(side*14.4f);
    float d2=sq((lane-.5f)/14.4f)+sq(b+.39f);
    float track=sm(.36f,.25f,edge)*sm(.49f,.47f,fmaxf(fabsf(a),fabsf(b)));
    float pad=sm(.001f,.00075f,d2);
    float via=sm(.00035f,.00017f,d2);
    Surface m={mix(MUTED,BLUE,.16f)*(1.f-via)*(.055f+.076f*track+.057f*seed+.26f*pad),
        {0},.29f+.28f*pad+.14f*track,.37f-.23f*track};
    if(via>.12f) m.metal*=1.f-via;
    return m;
}
static Surface board(V p,V *normal) {
    Surface m=laminate(p);
    float x=p[0],z=p[2];
    // The miter is the intersection of two equal-distance contours.
    // Each lane therefore keeps its true width through both 45 degree turns.
    for(int k=0;k<3;k++) {
        float u=k==0?2.21f-x:k==1?-3.86f-z:z-2.f;
        float w=k==0?z+1.f:k==1?x-5.f:x-5.f;
        if(u<0 || (k==0 && w>2.85f)) continue;
        float turn=k==0?1.42f:k==1?1.7f:2.f;
        float run=k==0?2.17f:k==1?1.66f:3.4f;
        if(k==1) w=-w;
        float diagonal=(u+w-turn)*.70710678f;
        float s=fminf(fmaxf(w,diagonal),w+run);
        if(fabsf(s)>2.74f) continue;
        float L=s/.17f;
        int n=(int)floorf(L)+16;
        float f=frac(L)-.5f,l=fabsf(f),h=hash(n,13+k),r=hash(n,71+k);
        float end=(h>.79f)?1.38f+3.26f*r:15.f;
        float tail=end-u;
        if(tail<-.12f) continue;
        float radius=sqrtf(f*f+sq(tail/.17f));
        float rail=(h>.38f?.208f:.298f);
        float trace=sm(rail+.024f,rail-.017f,l);
        if(tail<.09f) trace=sm(.45f,.409f,radius)*(.3f+.7f*sm(.16f,.24f,radius));
        float slope=(sm(rail-.11f,rail,l)-sm(rail,rail+.084f,l))*(f>0?1:-1);
        V lateral=k==0?v(0,0,1):v(k==1?-1:1,0,0);
        if(s==diagonal) lateral=(lateral+(k==0?v(-1,0,0):v(0,0,k==1?-1:1)))*.7071f;
        *normal=norm(*normal+.82f*slope*lateral);
        float lamp=(r>.64f?5.2f:r>.31f?.13f:.006f)*(.3f+.88f*h);
        float wave=flare(u-1.7f-3.78f*r,.53f);
        // Each bus has a separate signal colour. Keep the longer runs
        // readable underneath the green core light at the socket.
        V hue=k==0 ? (n%5<2?BLUE:n%5<4?CYAN:ORANGE) :
                       (n%6<4?BLUE:n%6<5?FOREGROUND:CYAN);
        if(n%7==2) hue=BRIGHT_BLUE;
        if(k==0 && n>20) hue=mix(RED,YELLOW,sq(h));
        V emission=hue*lamp*(.22f+1.37f*wave+.97f*flare(u-1.f,.65f));
        m.diffuse=mix(m.diffuse,BLUE*(.34f+.53f*r),trace);
        m.metal=mix(m.metal,.91f,trace);
        m.rough=mix(m.rough,.12f,trace);
        float trench=sm(.152f,.03f,l/rail);
        float edge=flare(l-rail,.021f);
        m.emit=emission*(trace*(.036f+.73f*sm(rail*.67f,rail*.3f,l)+.51f*trench)+flare(l,.32f)*.013f);
        m.emit+=BLUE*(edge*(.026f+.084f*h));
        if(radius<.49f)
            m.emit=(emission+FOREGROUND*(.082f+.146f*r))*
                (sm(.47f,.37f,radius)*sm(.16f,.27f,radius));
        break;
    }
    return m;
}
static Surface finish(Part part,V p,V *N) {
    V u=p-.5f*(part.hi+part.lo),s=.5f*(part.hi-part.lo);
    float x=u[0],z=u[2],y=u[1],t=part.grain;
    float a=fabsf((*N)[0])>.6f?z:x;
    float b=(*N)[1]>.6f?z:y;
    float k=part.power;
    float rim=fminf(s[0]-fabsf(x),s[2]-fabsf(z));
    Surface m={MUTED*(.15f+.13f*t),{0},.27f,.37f};
    switch(part.mat) {
    case INSULATOR:
        m.diffuse=DARK_BACKGROUND;
        m.metal=.2f;
        break;
    case SILICON: {
        float marks=sm(.0001f,0.f,sq(x+s[0]-.12f)+sq(z+s[2]-.12f)-.002f);
        m.diffuse=mix(LIGHTER_BACKGROUND*(.94f+.64f*t),SELECTION,marks);
        m.metal=.28f;
        m.rough=.32f;
        if((*N)[1]>.9f && s[0]>2.f) {
            float border=fabsf(rim-.17f);
            float ticks=repeat((fabsf(x)>fabsf(z)?z:x)*31);
            float badge=rect(x+s[0]-.203f,z+s[2]-.149f,.126f,.051f);
            m.diffuse*=1.3f;
            if(border<.056f && ticks<.21f) m.diffuse+=MAGENTA*.22f;
            if(border<.006f || badge<0) m.emit=FOREGROUND*.47f;
        }
        if((*N)[1]<.1f && s[0]>2.f && s[1]>.1f) {
            float g=repeat(a*2.95f);
            if(fabsf(y)<.128f && g<.388f) {
                m.diffuse*=.28f;
                m.metal=.85f;
            }
            float slot=fabsf(y+.025f);
            float cut=fmaxf(slot-.051f,(g-.276f)*.339f);
            float live=hash(floorf(a*2.95f),8);
            if(cut<.009f) {
                m.diffuse=BLUE*(.16f*sm(-.006f,.003f,cut));
                if(y<0.f) m.diffuse+=CYAN*(.59f*sm(-.006f,.003f,cut));
                m.metal=.71f;
                float pulse=live>.57f?1.6f:.049f;
                m.emit=mix(BLUE,BRIGHT_CYAN,g)*pulse*flare(slot,.017f)*sm(.24f,.2f,g);
            }
            if(fabsf(y+.172f)<.014f) m.diffuse+=BLUE*.069f;
            if(fabsf(y-.246f)<.021f && repeat(a*16.7f)<.16f) m.diffuse+=BLUE*.19f;
            if(g<.285f && fabsf(y-.079f)<.014f) m.diffuse+=MAGENTA*.089f;
        }
        break;
    }
    case SUBSTRATE:
        if(fabsf((*N)[1])>.67f) m=laminate(p);
        else {
            // Exposed layers along the milled sides of a board.
            float h=repeat(y*43);
            m.diffuse=SELECTION*(.55f+.71f*h);
            m.metal=.47f;
            if(h<.09f) m.diffuse+=BLUE*.061f;
        }
        break;
    case STEEL:
    case TIN: {
        m.diffuse=LIGHT_FOREGROUND*(part.mat==TIN?.23f:.49f)*(.88f+.17f*t);
        // Fine striations follow the bends of each plated contact.
        float grain=n2((p[0]+p[2])*176.f,p[1]*12);
        m.diffuse*=.76f+.48f*grain;
        m.metal=.96f;
        m.rough=(part.mat==TIN?.24f:.14f)*(.71f+.54f*grain);
        break;
    }
    case PORCELAIN:
        m.diffuse=mix(BLUE,LIGHT_FOREGROUND,t)*(.12f+.39f*t);
        m.metal=.15f;
        m.rough=.21f;
        break;
    case SINK: {
        m.diffuse=mix(MUTED,BLUE,.2f)*(.31f+.32f*t);
        if(s[1]>.18f && (*N)[1]<.92f) {
            float h=(y+s[1])/(2*s[1]);
            float e=fabsf((*N)[0])>.6f?s[2]-fabsf(z):s[0]-fabsf(x);
            float groove=sm(.033f,.025f,repeat(h*4+.19f));
            float heat=flare(p[0]-8.18f,1.17f)*flare(p[1]-1.59f,.37f)*flare(p[2]+3.7f,2.43f);
            m.diffuse*=.57f+.46f*h+.17f*n2(a*74.f,p[1]*14.f);
            m.diffuse+=MAGENTA*(.34f*flare(e-.018f,.006f));
            m.emit=CYAN*(.066f*heat*(1.2f-.67f*h));
            m.emit+=BLUE*(.071f*flare(h-.83f,.081f)*flare(e,.054f)*(.4f+.6f*t));
            m.emit+=CYAN*(.031f*sm(.74f,.98f,t)*sm(.65f,.94f,h)*flare(e,.028f));
            m.metal=.89f;
            if(h<.24f || h>.77f) {
                m.diffuse*=1.f-.67f*groove;
                m.emit+=BLUE*(.013f*groove);
            }
            (*N)[1]+=.063f*sinf(a*126.f)+.063f*sinf(p[1]*4.1f);
            *N=norm(*N);
        } else if(s[0]>1.f && s[2]>1.f && s[1]>.14f && fabsf((*N)[1])<.4f) {
            float cut=rect(repeat(a*2),y,.422f,.076f);
            m.diffuse*=.27f+.17f*n2(a*18,b*84)+.34f*sm(-.009f,.003f,cut);
            m.diffuse+=MAGENTA*(.16f*flare(cut,.007f));
            if(cut<-.018f && fabsf(y)<.012f) m.emit=CYAN*.031f;
        }
        if((*N)[1]>.93f && s[0]>.37f && s[2]>.39f) {
            float r=sqrtf(sq(x+s[0]-.15f)+sq(z+s[2]-.15f));
            float a=fabsf(r-.057f);
            if(a<.009f || fabsf(rim-.037f)<.007f) m.diffuse+=MAGENTA*.34f;
            if(r<.046f || rim<.024f) m.diffuse*=.23f;
            if(a<.009f) m.emit=CYAN*.18f;
            m.diffuse*=.8f+.16f*n2(p[0]*10,p[2]*60);
            float rail=fabsf(rim-.078f);
            m.diffuse+=BRIGHT_BLUE*(.31f*sm(.006f,.003f,rail));
            float groove=rect(x,z,.78f*s[0],.67f*s[2]);
            if(groove<0.f) {
                float cells=repeat(x*17+t);
                m.diffuse*=.62f+.28f*sm(.23f,.29f,cells);
                float notch=fabsf(z-s[2]*.53f);
                if(notch<.043f && x<t*.42f-.21f && repeat(x*(8+6*t))<.18f)
                    m.diffuse+=BLUE*(.22f+t*.52f);
            }
            if(fabsf(groove)<.006f) m.diffuse+=BLUE*.26f;
        }
        m.metal=.84f;
        m.rough=.29f;
        break;
    }
    case CAN:
        m.diffuse=LIGHT_FOREGROUND*.34f;
        m.metal=.87f;
        m.rough=.28f;
        if((*N)[1]>.7f) {
            float r=sqrtf(x*x+z*z)/s[0];
            float inc=fminf(fabsf(x),fabsf(.866f*z+fabsf(x)*.5f));
            float score=fminf(fabsf(inc-.014f),fabsf(r-.935f)*s[0]);
            m.diffuse*=.81f+.19f*cosf(r*183.f);
            m.diffuse+=BRIGHT_BLUE*sm(.006f,.003f,score);
            if(r<.79f && inc<.013f) m.diffuse*=.29f;
            if(r>.845f && r<.91f) m.diffuse*=.21f;
        }
        break;
    case CAPSULE: {
        float band=repeat(y*5.f/s[1]);
        float theta=atan2f(x,z);
        float marking=sm(.53f,.52f,fabsf(theta-6*k+3.f));
        m.diffuse=mix(MUTED*(.55f+.33f*t),LIGHT_FOREGROUND*.21f,marking);
        m.rough=.21f;
        m.metal=.53f;
        float height=y/s[1];
        float softbox=flare(sinf(theta-.96f),.143f)*sm(-.9f,.77f,height);
        m.emit+=BLUE*(.116f*softbox);
        m.emit+=LIGHT_FOREGROUND*(.097f*flare(sinf(theta-.83f),.021f)*sq(softbox));
        m.emit+=CYAN*(.038f*flare(sinf(theta+.44f),.24f)*flare(height+.42f,.46f));
        if(fabsf(y/s[1]-.76f)<.064f || fabsf(y/s[1]+.81f)<.082f) {
            float slope=sin(PI*(y/s[1]>.45f?(y/s[1]-.76f)/.064f:(y/s[1]+.81f)/.082f));
            (*N)[1]=-slope;
            *N=norm(*N);
            m.diffuse*=.54f;
        }
        if(marking>.3f && band<.052f && fabsf(theta-6*k+3.f)<.28f) m.diffuse*=.17f;
        if(k>1) m.emit=mix(BLUE,CYAN,t)*k*.29f;
        break;
    }
    case LIGHT: {
        float h=fabsf(y/s[1]);
        float l=repeat(a*1.76f);
        V tint;
        if(k>2.f) tint=p[1]>2.f?mix(FOREGROUND,GREEN,.42f*flare(a+.47f,.67f)):
                          p[1]>1.f?ORANGE:CYAN;
        else tint=mix(BLUE,t>.83f?CYAN:BRIGHT_BLUE,sq(l*2));
        m.emit=tint*(k*(.23f+.97f*sm(.94f,.08f,h))*(.83f+.22f*sm(.31f,.44f,l)));
        if(k<.8f) m.emit*=.41f+.39f*sm(.49f,.43f,l);
        if(k>2.f && p[1]>2.f) m.emit*=.29f+.53f*sm(.495f,.454f,repeat(a*3.1f));
        if(k>2.f && p[1]<1.f) m.emit*=.31f+.51f*sm(.46f,.31f,repeat(a/.17f));
        break;
    }
    case SIGNAL: {
        float h=fabsf(y/s[1]);
        float w=fabsf(a)/(fabsf((*N)[0])>.6f?s[2]:s[0]);
        float lens=sm(.98f,.54f,h)*sm(1.f,.64f,w);
        if(s[1]>.15f) lens*=sm(.3f,.11f,w)*sm(.96f,.15f,h);
        m.diffuse=BLUE*(.2f+.31f*h);
        m.metal=.76f;
        V light=p[1]>1.9f ? (k>3.f?BRIGHT_CYAN:k<1.f?CYAN:RED) :
            t>.87f?FOREGROUND:t>.39f?CYAN:BLUE;
        m.emit=light*k*(.038f+2.4f*lens);
        if(p[1]>2.5f) m.emit*=.022f;
        break;
    }
    case STRIP: {
        float edge=fabsf(y)/s[1];
        float notch=repeat(a*4);
        m.diffuse=SELECTION*(.35f+.4f*notch);
        m.metal=.5f;
        if(edge<.71f && notch<.423f) {
            V light=k>1.f?CYAN:t>.76f?BLUE:t>.46f?CYAN:MAGENTA;
            float on=hash(floorf(a*4.f),floorf(127*t));
            float variation=k>1.f?.79f+.28f*on:.16f+.98f*on;
            m.emit=light*(k*variation*(.43f+2.14f*flare(edge,.146f))*
                          sm(.71f,.59f,edge)*sm(.423f,.351f,notch));
        }
        break;
    }
    case WAFER: {
        float w=repeat(a*42),d=repeat(b*29);
        float gate=repeat(a*5.f+t);
        float g=hash(floorf(a*5),floorf(b*8));
        float cell=sm(.018f,.009f,rim)+(.24f+.94f*g)*(w<.17f?.7f:.23f)*(gate<.36f?1:.1f)*(d<.44f?1:.22f);
        if(g>.69f) cell*=.24f;
        if(g>.91f && gate<.29f) cell*=7.f;
        m.diffuse=BLUE*.045f;
        V tint=t>.83f?BRIGHT_CYAN:t>.67f?BLUE:mix(ORANGE,RED,t);
        m.emit=tint*(k*(.018f+2.12f*cell));
        m.metal=.51f;
        m.rough=.13f;
        break;
    }
    default:break;
    }
    return m;
}
static V normal(V hit, Part p) {
    V m=rounded(hit,p);
    if(round_part(p)) {
        float cap=fminf(hit[1]-p.lo[1],p.hi[1]-hit[1]);
        float gap=fmaxf(0,.5f*(p.hi[0]-p.lo[0])-len(m));
        float sign=hit[1]-.5f*(p.hi[1]+p.lo[1])>0?1:-1;
        if(gap>.012f && cap<.0004f) return v(0,sign,0);
        m=m*sat(1-gap/.012f);
        m[1]=sign*sat(1-cap/.012f)*.5f*(p.hi[0]-p.lo[0]);
    }
    return norm(m);
}

// The notch to camera left opens to a broad skylight. Most of the
// valley lies in blue shadow below the top of the heat sinks.
static V sky(V d) {
    float glint=sq(sat(dot(sun,d)));
    float elevation=sat(d[1]);
    return DARK_BACKGROUND*.71f+BLUE*(.036f*expf(-elevation*6.f))
        +LIGHT_FOREGROUND*(.126f*sq(sq(glint))*expf(-elevation*9.f));
}
static V atmosphere(V d,float t,V c) {
    float air=expf(-.013f*fmaxf(t-12,0.f)-.00065f*sq(fmaxf(0,t-11)));
    float ridge=flare(d[0]+.11f,.31f);
    float roll=expf(-3.65f*fmaxf(.02f,d[1]));
    V fog=sky(d)*.31f+BLUE*(.033f*roll+.156f*ridge*roll);
    fog+=CYAN*(.013f*flare(t-19.f,7.f)*sm(.04f,-.27f,d[1]));
    float p=(d[0]+.286f)/(.39f-d[1]);
    float shafts=.79f*flare(p-.44f,.142f)+.37f*flare(p-.823f,.045f)
        +.19f*flare(p-1.057f,.037f)+.41f*flare(p-.21f,.023f)
        +.31f*flare(p-.677f,.021f);
    float glow=flare(d[0]+.145f,.192f)*flare(d[1]-.046f,.123f);
    fog*=.59f+.68f*shafts*ridge;
    fog+=mix(BLUE,FOREGROUND,.27f)*(.38f*glow*(.15f+shafts));
    fog+=MAGENTA*(.057f*flare(d[0]-.48f,.24f)*flare(d[1],.069f));
    // The coldest bank of mist is behind the right ridge. Keep the
    // sky brighter than the shaded faces even where their tops recede.
    float bank=sm(.12f,.61f,d[0])*flare(d[1]-.043f,.145f);
    fog*=1.f-.26f*bank*sm(23.f,41.f,t)*sm(68.f,51.f,t);
    fog+=BLUE*(.048f*bank*sm(43.f,83.f,t));
    float mist=sm(5.f,20.f,t)*sm(37.f,19.f,t)*flare(d[1]+.169f,.131f);
    return mix(fog,c,air)+BLUE*(.063f*shafts*mist);
}
static V indirect(V p,V r) {
    float t=19.f;
    if(r[1]<-.001f) t=fminf(t,-p[1]/r[1]);
    int i=trace(p,r,&t,0);
    if(i<0 && t>=18.99f) return sky(r);
    V pos=p+t*r;
    V n=i<0?v(0,1,0):normal(pos,parts[i]);
    Surface a=i<0?board(pos,&n):finish(parts[i],pos,&n);
    return (a.emit*.53f+a.diffuse*(BLUE*.12f+CYAN*(.15f*sat(dot(n,sun)))))*expf(-t*.37f);
}
static V illuminate(V p,V n,V d,Surface m,float t) {
    float noV=sat(-dot(n,d)), noL=sat(dot(n,sun));
    float ao=ambient(p,n);
    V r=refl(d,n);
    float shadow=1.f;
    if(noL>0) {
        // Stratify the solar disc across the pixel samples.
        int taps=(dot(r,sun)>.51f && n[1]>.84f && t<23.f)?4:1;
        shadow=0;
        for(int k=0;k<taps;k++) {
            int j=k*samples+sample_id;
            float a=(j+.5f)/(samples*taps);
            float phi=j*2.399963f;
            V l=sun+v(cosf(phi),sinf(phi),0)*(.115f*sqrtf(a));
            float far=31.f;
            shadow+=trace(p+.0012f*n,l,&far,1)<0;
        }
        shadow/=taps;
    }
    float socket=rect(p[0]-5,p[2]+1,2.87f,2.87f);
    float bleed=flare(socket,.27f)*flare(p[1]-.34f,.22f);
    float heart=flare(socket+.49f,.33f)*flare(p[1]-1.68f,.23f);
    float strip_light=flare(p[2]+3.45f,1.6f)*flare(p[1],1.1f);
    V wrap=ORANGE*(heart*1.52f)+mix(CYAN,ORANGE,.31f)*(bleed*1.1f)+BLUE*(strip_light*.21f);
    V skylight=BLUE*(.21f+.18f*n[1]);
    V sunlamp=mix(BLUE,FOREGROUND,.64f)*(.97f*shadow);
    float spec=sat(dot(r,sun));
    V f0=mix(FOREGROUND*.04f,m.diffuse,m.metal);
    V fresnel=f0+(FOREGROUND-f0)*(sq(sq(1-noV))*(1-noV));
    float rough=m.rough;
    V sky_spec=sky(r)+BLUE*(.021f+.026f*sat(r[1]));
    // The thin strips of sky between components are specular sources,
    // broadening across the anisotropic grooves in the stamped metal.
    float band=flare(r[0]+.83f,.04f+.16f*rough)*sm(-.57f,-.21f,r[1]);
    float box=sm(.41f,.86f,r[0])*flare(r[2]+.35f,.11f+rough);
    float rim=flare(r[0]-.333f,.024f+.17f*rough)*sm(-.85f,-.19f,r[1]);
    sky_spec+=BLUE*(band*1.65f+box*.64f+rim*.51f);
    sky_spec+=BRIGHT_BLUE*(flare(r[0]-.57f,.023f)*flare(r[1]+.12f,.23f)*1.14f);
    sky_spec+=BRIGHT_CYAN*(flare(r[1]-.68f,.05f+.06f*rough)*.84f);
    V specular=(sky_spec+.49f*wrap)*ao+sunlamp*(sq(rough)*.145f/sq(1-spec+sq(rough)));
    specular+=CYAN*(.27f*flare(r[1]-.08f,.055f)*ao);
    V diffuse=m.diffuse*(wrap+(skylight*ao+sunlamp*noL)*.48f)*(1.f-m.metal*.8f);
    float right=sm(-.24f,.69f,n[0]-n[2]);
    V color=m.emit+(diffuse+specular*fresnel)*(.38f+.62f*ao)*(.98f-.59f*right);
    // Two continuous rows of apertures below the cap and behind the
    // bent contacts, seen as narrow highlights in the metal.
    if(t<21.f && p[1]>.025f && fabsf(socket)<1.42f) {
        float offset=fabsf(p[0]-5)>fabsf(p[2]+1)?p[2]+1:p[0]-5;
        float pin=repeat(offset/.17f);
        float line=flare(p[1]-.315f,.064f)*flare(socket-.24f,.067f);
        float block=flare(p[1]-1.606f,.166f)*flare(socket+.35f,.317f);
        float sheen=.36f+.64f*hash(floorf(offset/.17f),636);
        color+=CYAN*(sheen*line*sq(m.metal)*(.031f+.212f*flare(pin-.21f,.045f)));
        color+=ORANGE*(block*(.044f+.118f*flare(n[1]-.24f,.066f))*ao);
    }
    if(t<23.f && (rough<.29f||p[1]<.001f)) {
        V reflected=indirect(p+.002f*n,r);
        color+=reflected*fresnel*((.93f-.39f*m.metal)*sm(23.f,15.f,t));
    }
    return color;
}
static V scene(float x,float y) {
    V forward=v(.42f,0,.90752f),right=v(.90752f,0,-.42f);
    // Thin lens with its focus on the near edge of the processor.
    float angle=sample_id*2.399963f,r=.020f*sqrtf((sample_id+.5f)/samples);
    V shift=(right*cosf(angle)+v(0,1,0)*sinf(angle))*r;
    V ro=eye+shift;
    V d=norm(forward*(1.1f*.968246f+y*.25f)+right*x+v(0,y*.968246f-.275f,0)-shift*(1.1f/12.3f));
    float t=d[1]<-.0001f?-ro[1]/d[1]:9999.f;
    int i=trace(ro,d,&t,0);
    V c={0};
    if(t<74.f) {
        V p=ro+d*t;
        V n=i>=0?normal(p,parts[i]):v(0,1,0);
        Surface m=i>=0?finish(parts[i],p,&n):board(p,&n);
        c=illuminate(p,n,d,m,t);
    }
    return atmosphere(d,t,c);
}
