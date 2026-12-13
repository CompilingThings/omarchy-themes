// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_GAIN .95f
#define SCATTER_LAST_WEIGHT .29f

// A camera with a level film plane looks down the cold aisle. The polished
// deck has its own visibility grid, projected from the virtual camera below.
static const float eye=1.38f, offset=-.19f;
static const float roof=4.4f;
enum Finish {
    ANTHRACITE, ALLOY, GUNMETAL, DRAWER, HEADER, STRIP, SLOT, RIB,
    BRAID, FIBRE, INSULATOR, DUCT, CEILING, SKY, VENT
};
typedef struct {
    V lo,hi;                    // World bounds
    V a,d;                      // Origin & unit axis of cable segment
    V begin,end;                // Shading tangents along flexible runs
    float radius, length;
    enum Finish kind;
    int seed;
} Piece;
enum { MAX_PIECES=150000, BINS=256, ROWS=152 };
static Piece part[MAX_PIECES];
static int count;
typedef struct {int *ids,n,capacity;} Bucket;
static Bucket bins[2][ROWS][BINS];

static inline float lo(float x,float y){return fminf(x,y);}
static inline float hi(float x,float y){return fmaxf(x,y);}
static inline float fr(float x){return x-floorf(x);}
static inline float wrap(float x){return x-floorf(.5f+x);}
static inline float bell(float x){return 1.f/(1.f+x*x);}
static inline float edge(float x,float y){return lo(x,y-x);}
// Light that has passed a blue diffuser and bounced off blue anodised trim.
static inline V indirect(void){return BLUE*BLUE*1.52f;}
static inline V runner(void){return mix(indirect(),BLUE,.19f);}

static void box(V c,V h,enum Finish k,int seed){
    if(count>=MAX_PIECES) abort();
    part[count++]=(Piece){.lo=c-h,.hi=c+h,.kind=k,.seed=seed};
}
static void wire(V a,V b,float r,enum Finish k,int seed){
    if(count>=MAX_PIECES) abort();
    Piece p={.a=a,.d=norm(b-a),.radius=r,.length=len(b-a),.kind=k,.seed=seed};
    p.begin=p.end=p.d;
    if(k==BRAID || k==FIBRE || k==INSULATOR){
        for(int i=count-1;i>=0 && i>=count-4;i--){
            Piece *q=part+i;
            if(q->kind==k && q->seed==seed && len(q->a+q->length*q->d-a)<.00001f){
                p.begin=q->end=norm(q->d+p.d);
                break;
            }
        }
    }
    for(int i=0;i<3;i++){
        p.lo[i]=lo(a[i],b[i])-r;
        p.hi[i]=hi(a[i],b[i])+r;
    }
    part[count++]=p;
}
// Sleeved runs over two cable trays with staggered hang points.
static void overhead(int bay,float z){
    int wires=6+hash(bay,0)*9;
    float drop=bay==1?1.15f:.47f+.91f*hash(13,bay);
    float skew=.72f*hash(bay,256)-.26f;
    for(int j=0;j<wires;j++){
        float bend=drop*(.47f+.58f*hash(51*bay,j));
        float y=4.01f-.105f*hash(bay,j+30);
        float zz=z+.035f*j;
        float r=.009f+.028f*sq(hash(j,4*bay));
        float s=1.38f*(hash(j,bay)-.5f);
        V a;
        for(int i=0;i<=88;i++){
            float t=i/88.f, c=4*t*(1-t);
            V b=v(3.22f*(t-.5f),y-c*(bend+.86f*s*(t-.5f)),zz+skew*t+s*c);
            if(i>0){
                wire(a,b,r,(j==1 && bay%3!=1)? FIBRE : BRAID,bay*271+j);
                if((i==16 || i==68) && r>.014f){
                    wire(a,b,r+.007f,ALLOY,j);
                    wire(mix(a,b,.22f),mix(a,b,.81f),r+.009f,GUNMETAL,j);
                }
            }
            a=b;
        }
    }
}
// Penumbra of each cable on its rack. Integrate a Gaussian area source
// along the projected line. The footprint grows with the cable standoff.
enum { PW=216, PH=832 };
static float *occluder[256];
static void cast_lead(int id,float z,V a,V b){
    float **dst=&occluder[id+128];
    if(!*dst) *dst=calloc(PW*PH,sizeof(float));
    if(!*dst) abort();
    float length=len(b-a);
    int steps=1+length*280.f;
    for(int k=0;k<steps;k++){
        V p=mix(a,b,(k+.5f)/steps);
        float d=1.96f-fabsf(p[0]);
        float x=(p[2]-z+.425f+.25f*d)*PW/.85f,y=(p[1]-.68f*d)*250.f;
        float r=2.8f+40.f*d;
        float darkness=length*1090.f/(r*r*steps);
        int i0=hi(0,x-r*1.8f),i1=lo(PW-1,x+r*1.8f);
        int j0=hi(0,y-r*1.8f),j1=lo(PH-1,y+r*1.8f);
        for(int j=j0;j<=j1;j++) for(int i=i0;i<=i1;i++){
            (*dst)[j*PW+i]+=darkness*expf(-(sq(i-x)+sq(j-y))/(r*r));
        }
    }
}
static float cord_shadow(int seed,float u,float v){
    int id=roundf(seed/107.f);
    float *p=occluder[id+128];
    if(!p) return 1.f;
    float x=lo(PW-1.01f,hi(0.f,u*PW/.85f)),y=lo(PH-1.01f,hi(0.f,v*250.f));
    int i=x,j=y;
    p+=i+j*PW;
    return expf(-mix(mix(p[0],p[1],x-i),mix(p[PW],p[PW+1],x-i),y-j));
}
static void cabinet(int s,int id,float z){
    const float pitch=.112f;
    box(v(2.16f*s,1.81f,z),v(.12f,1.69f,.492f),ANTHRACITE,id);
    box(v(1.974f*s,3.31f,z),v(.10f,.12f,.489f),HEADER,id);
    box(v(1.948f*s,3.193f,z),v(.076f,.012f,.47f),GUNMETAL,id);
    box(v(1.928f*s,.207f,z),v(.10f,.065f,.493f),VENT,id);
    for(int e=-1;e<=1;e+=2){
        box(v(1.961f*s,1.742f,z+.464f*e),v(.07f,1.462f,.031f),GUNMETAL,id);
        box(v(1.89f*s,1.742f,z+.481f*e),v(.015f,1.46f,.008f),ALLOY,id);
        box(v(1.878f*s,1.74f,z+.449f*e),v(.015f,1.443f,.006f),SLOT,id*e);
    }
    // The number of slots occupied by each compute or storage sled varies.
    int rows=26, ports=0;
    float sockets[26],depth[26];
    while(rows>0){
        int seed=id*107+rows;
        int n=(int)lo(rows,hash(id,rows)<.68f?1.f:hash(id,rows+2)<.72f?2.f:3.f);
        float y=.277f+pitch*(rows-.5f*n);
        float h=pitch*n*.5f-.004f;
        float front=1.954f+hash(id,rows+9)*.019f;
        if(hash(seed,345)<.31f) for(int j=0;j<n;j++){
            sockets[ports]=y-h+.0537f+j*pitch;
            depth[ports++]=front;
        }
        box(v((front+.04f)*s,y,z),v(.04f,h,.425f),DRAWER,seed);
        for(int e=-1;e<=1;e+=2){
            box(v((front-.011f)*s,y,z+.401f*e),v(.011f,h,.023f),GUNMETAL,seed);
            box(v((front-.022f)*s,y+h*.7f,z+.401f*e),v(.007f,.004f,.015f),ALLOY,seed);
        }
        rows-=n;
    }
    float gy=1.44f+.28f*hash(12,id);
    box(v(1.881f*s,gy,z-.464f),v(.026f,.175f,.036f),ANTHRACITE,id);
    box(v(1.844f*s,gy,z-.464f),v(.015f,.134f,.019f),ALLOY,id);
    for(int k=0;k<2;k++)
        box(v(1.822f*s,gy+.114f-.014f*k,z-.464f),v(.01f,.004f,.017f),SLOT,id);
    // Patch leads between two ports.
    if(z>16.f || ports<2) return;
    int n=(int)(hash(id,431)*12);
    for(int j=0;j<n;j++){
        int i=(int)(hash(id,5+j)*ports),h=(int)(hash(id,60+j)*ports);
        float a=sockets[i], b=sockets[h], end[2];
        for(int k=0;k<=1;k++){
            int m=k?h:i;
            end[k]=z-.319f+(.5f+5*k+(j*3+4*k)%7)/18.81f;
            box(v(s*(depth[m]-.017f),sockets[m],end[k]),v(.022f,.019f,.019f),ANTHRACITE,id);
            box(v(s*(depth[m]-.042f),sockets[m],end[k]),v(.007f,.014f,.014f),GUNMETAL,id);
            box(v(s*(depth[m]-.027f),sockets[m]+.019f,end[k]),v(.018f,.002f,.008f),ALLOY,id);
            box(v(s*(depth[m]-.043f),sockets[m]+.016f,end[k]),v(.003f,.004f,.008f),GUNMETAL,id);
            for(int tooth=0;tooth<3;tooth++){
                float u=depth[m]-.011f-.008f*tooth;
                box(v(s*u,sockets[m],end[k]),v(.0019f,.0191f,.0204f),GUNMETAL,id);
            }
            wire(v(s*(depth[m]-.04f),sockets[m],end[k]),v(s*(depth[m]-.058f),sockets[m],end[k]),.009f,BRAID,id);
        }
        float deep=.071f+hash(j+6,id)*.14f;
        float sag=.022f+.34f*hash(id,45+j);
        V last;
        for(int k=0;k<=48;k++){
            float t=.5f-.5f*cosf(PI*k/48.f), c=4*t*(1-t);
            V p=v(s*(mix(depth[i],depth[h],t)-.058f-deep*sqrtf(c)),mix(a,b,t)-sag*c,mix(end[0],end[1],t));
            if(k){
                wire(last,p,.0052f,j==3?INSULATOR:BRAID,id*173+j);
                cast_lead(id,z,last,p);
            }
            last=p;
        }
    }
}
static void buttress(int s,int id,float z){
    box(v(2.11f*s,2.13f,z),v(.36f,2.08f,.126f),ANTHRACITE,id);
    box(v(1.74f*s,1.83f,z),v(.06f,1.64f,.101f),RIB,id);
    box(v(1.704f*s,.29f,z),v(.136f,.26f,.131f),GUNMETAL,id);
    box(v(1.64f*s,.337f,z),v(.087f,.12f,.09f),VENT,id);
    box(v(1.71f*s,3.39f,z),v(.15f,.34f,.13f),GUNMETAL,id);
    for(int k=0;k<4;k++)
        box(v(1.554f*s,3.12f+.062f*k,z),v(.021f,.014f,.127f),ALLOY,id);
    for(int e=-1;e<=1;e+=2){
        wire(v(1.765f*s,.42f,z+.148f*e),v(1.765f*s,3.55f,z+.148f*e),
             .031f,DUCT,e);
        box(v(1.655f*s,.052f,z+.15f*e),v(.16f,.039f,.027f),ALLOY,id);
        for(int j=0;j<3;j++){
            float y=.12f+j*.186f;
            wire(v(1.58f*s,y,z+.109f*e),v(1.559f*s,y,z+.109f*e),.014f,ALLOY,id);
            wire(v(1.56f*s,y,z+.109f*e),v(1.555f*s,y,z+.109f*e),.007f,ANTHRACITE,id);
        }
        for(int j=0;j<4;j++)
            box(v(1.766f*s,.5f+.94f*j,z+.152f*e),v(.044f,.021f,.04f),ALLOY,id);
    }
    box(v(1.667f*s,1.941f,z-.066f),v(.01f,1.055f,.01f),STRIP,id);
}
static void architecture(void){
    for(int i=0;i<14;i++){
        float z=.87f+i*3.35f;
        for(int s=-1;s<=1;s+=2){
            int id=13+s*(i+9)*4;
            buttress(s,id,z);
            for(int k=1;k<=3;k++) cabinet(s,id+k,z+.175f+k-.5f);
            box(v(1.94f*s,.064f,z+1.675f),v(.168f,.064f,1.674f),ANTHRACITE,id);
            box(v(1.753f*s,.073f,z+1.675f),v(.043f,.042f,1.37f),GUNMETAL,id);
            box(v(1.705f*s,.074f,z+1.675f),v(.012f,.016f,1.29f),STRIP,id+97);
            for(int k=0;k<=3;k++){
                box(v(1.729f*s,.071f,z+.385f+.86f*k),v(.049f,.049f,.033f),ALLOY,id);
                box(v(1.714f*s,.071f,z+.385f+.86f*k),v(.042f,.044f,.023f),ANTHRACITE,id);
            }
            box(v(1.9f*s,3.54f,z+1.675f),v(.14f,.08f,1.674f),GUNMETAL,id);
            box(v(1.56f*s,3.955f,z+1.675f),v(.18f,.052f,1.67f),GUNMETAL,id);
            for(int j=0;j<5;j++){
                float x=(1.19f+.123f*j)*s;
                wire(v(x,3.81f+.094f*(j&1),z),v(x,3.81f+.094f*(j&1),z+3.35f),
                     .05f+.012f*(j&1),j==3 ? ALLOY : DUCT,j);
                box(v(x,3.81f+.094f*(j&1),z),v(.074f,.083f,.072f),ANTHRACITE,id);
            }
            box(v(1.22f*s,3.58f,z+1.675f),v(.057f,.057f,1.67f),ALLOY,id);
            box(v(1.21f*s,3.518f,z+1.675f),v(.031f,.007f,1.45f),STRIP,id-36);
            for(int k=0;k<9;k++){
                box(v(1.483f*s,3.684f,z+.31f+.34f*k),v(.43f,.025f,.03f),GUNMETAL,id);
            }
        }
        box(v(0,4.138f,z),v(2.f,.23f,.134f),GUNMETAL,i);
        box(v(0,3.925f,z),v(2.f,.025f,.164f),ALLOY,i);
        box(v(0,roof+.04f,z+1.675f),v(2.2f,.04f,1.675f),CEILING,i);
        if(i%3!=0){
            box(v(-.66f,roof-.014f,z+1.53f),v(.86f,.018f,.90f),SKY,i);
            for(int j=0;j<5;j++)
                box(v(-.66f,roof-.139f,z+.696f+.405f*j),v(.91f,.061f,.053f),GUNMETAL,i);
            if(i==1){
                box(v(-.54f,roof-.17f,z+1.53f),v(.084f,.096f,.968f),ANTHRACITE,i);
                box(v(-1.06f,roof-.17f,z+1.53f),v(.062f,.096f,.968f),ANTHRACITE,i);
            }
        }
        if(i%4!=0) overhead(i,z+(i==1?.62f:.185f));
    }
}

static int by_depth(const void *aa,const void *bb){
    float a=((Piece*)aa)->lo[2],b=((Piece*)bb)->lo[2];
    return (a>b)-(a<b);
}
static inline int col(float x){return (int)floorf((x+1.91f)*BINS/3.34f);}
static inline int line(float y){return (int)floorf((y+.91f)*ROWS/1.82f);}
static void project(Piece *p,int mirror){
    float za=hi(.01f,p->lo[2]),zb=p->hi[2];
    float y=mirror?-eye:eye;
    float l=p->lo[0]-offset,r=p->hi[0]-offset,t=p->hi[1]-y,b=p->lo[1]-y;
    int x0=hi(0,col(lo(l/za,l/zb))),x1=lo(BINS-1,col(hi(r/za,r/zb)));
    int y0=hi(0,line(lo(b/za,b/zb))),y1=lo(ROWS-1,line(hi(t/za,t/zb)));
    for(int j=y0;j<=y1;j++) for(int i=x0;i<=x1;i++){
        Bucket *bk=&bins[mirror][j][i];
        if(bk->n>=bk->capacity){
            bk->capacity=16+bk->capacity*2;
            bk->ids=realloc(bk->ids,sizeof(int)*bk->capacity);
            if(!bk->ids) abort();
        }
        bk->ids[bk->n++]=p-part;
    }
}
static inline float slab(Piece *p,V o,V inv,float limit){
    V a=(p->lo-o)*inv,b=(p->hi-o)*inv;
    float first=hi(hi(lo(a[0],b[0]),lo(a[1],b[1])),lo(a[2],b[2]));
    float last=lo(lo(hi(a[0],b[0]),hi(a[1],b[1])),hi(a[2],b[2]));
    if(last<first) return limit;
    return first;
}
// Intersect a capsule in the ray's own plane to keep precision on thin leads.
static inline float capsule(Piece *p,V o,V d,float stop){
    V r=o-p->a, n=cross(d,p->d);
    float f=dot(n,n), k=dot(n,r), m=sq(p->radius)*f-k*k;
    if(m<=0.f) return stop;
    float t=(dot(cross(p->d,r),n)-sqrtf(m))/f;
    float along=dot(r,p->d)+t*dot(d,p->d);
    if(along>0 && along<p->length) return t;
    if(along>=p->length) r-=p->length*p->d;
    V u=cross(r,d);
    float e=dot(d,d),disc=sq(p->radius)*e-dot(u,u);
    if(disc<0.f) return stop;
    return (-dot(d,r)-sqrtf(disc))/e;
}

// Orthographic projection through the skylight. Blur visibility separately
// from radiance to integrate the finite width of the source in the mist.
enum { SHW=256, SHH=4608 };
static float mask[SHH][SHW], scratch[SHH][SHW];
static const float sx=-.54f,sz=-.20f;
static void shadows(void){
    const float unit=.008f;
    for(int k=0;k<count;k++){
        Piece *p=part+k;
        if(p->hi[1]<3.45f && p->kind!=BRAID && p->kind!=FIBRE) continue;
        V d=v(-sx,-1,-sz),inv=v(1.f/d[0],-1,1.f/d[2]);
        int x0=hi(0,(p->lo[0]+(roof-p->lo[1])*sx+1.68f)/unit);
        int x1=lo(SHW-1,(p->hi[0]+(roof-p->hi[1])*sx+1.68f)/unit);
        int z0=hi(0,(p->lo[2]+(roof-p->lo[1])*sz)/unit);
        int z1=lo(SHH-1,(p->hi[2]+(roof-p->hi[1])*sz)/unit);
        if(p->kind==CEILING) continue;
        for(int j=z0;j<=z1;j++) for(int i=x0;i<=x1;i++){
            V o=v(i*unit-1.68f,roof,j*unit);
            if(slab(p,o,inv,100.f)>2.5f) continue;
            if(p->radius && capsule(p,o,d,100.f)>2.5f) continue;
            if(p->kind==SKY){
                if(mask[j][i]>=0){
                    float dist=(j*unit-6.21f)/.364f;
                    float weight=p->seed==1?1.47f*sm(1.7f,0.f,fabsf(dist)):p->seed==2?.19f:.09f;
                    mask[j][i]=weight;
                }
            } else mask[j][i]=-1.f;
        }
    }
    for(int k=0;k<3;k++){
        for(int j=0;j<SHH;j++) for(int i=3;i<SHW-3;i++){
            float s=0;
            for(int u=-3;u<=3;u++) s+=hi(mask[j][i+u],0);
            scratch[j][i]=s/7.f;
        }
        for(int j=3;j<SHH-3;j++) for(int i=0;i<SHW;i++){
            float s=0;
            for(int u=-3;u<=3;u++) s+=scratch[j+u][i];
            mask[j][i]=s/7.f;
        }
    }
}
static inline float sun(float x,float z){
    if(x<0.f || x>=SHW-1.f || z<2.f || z>=SHH-1.f) return 0.f;
    int i=x,j=z;
    return mix(mix(mask[j][i],mask[j][i+1],x-i),
               mix(mask[j+1][i],mask[j+1][i+1],x-i),z-j);
}
static inline V shadow_uv(V p){
    float h=roof-p[1];
    return v((p[0]+sx*h+1.68f)*125.f,(p[2]+sz*h)*125.f,0);
}
static void polish_mirror(void);
static void setup(void){
    architecture();
    qsort(part,count,sizeof(Piece),by_depth);
    for(int k=0;k<count;k++) for(int mirror=0;mirror<2;mirror++) project(part+k,mirror);
    shadows();
    polish_mirror();
}

typedef struct { Piece *item; float t; V p,n; float bevel; } Hit;

static Hit trace(V o,V d,float near,float stop,int mirror){
    V inv=v(1.f/d[0],1.f/d[1],1.f);
    Bucket *bk=&bins[mirror][line(d[1])][col(d[0])];
    Piece *chosen=NULL;
    for(int k=0;k<bk->n;k++){
        Piece *p=part+bk->ids[k];
        if(p->lo[2]>stop) break;
        float t=slab(p,o,inv,stop);
        if(t>=stop) continue;
        if(p->radius) t=capsule(p,o,d,stop);
        if(t>near && t<stop){stop=t; chosen=p;}
    }
    V q=o+stop*d,n=v(0,1,0);
    float rim=0;
    if(chosen){
        Piece *p=chosen;
        if(p->radius){
            V u=q-p->a;
            float t=lo(p->length,hi(0.f,dot(u,p->d)));
            n=u-p->d*t;
            V tangent=mix(p->begin,p->end,t/p->length);
            if(dot(p->d,tangent)<.9999999f) n-=dot(n,tangent)*tangent;
            n=norm(n);
        }else{
            // Rounded highlight normals where two machined faces meet.
            V dim=p->hi-p->lo,l=q-p->lo;
            float a=lo(.006f,.23f*lo(dim[0],lo(dim[1],dim[2])));
            if(p->kind==DRAWER) a=.0018f;
            for(int j=0;j<3;j++) n[j]=sat((l[j]-dim[j]+a)/a)-sat((a-l[j])/a);
            rim=sat((dot(n,n)-1.f)*3.f);
            n=norm(n);
        }
    }
    return (Hit){chosen,stop,q,n,rim};
}

typedef struct { float albedo,shine,gloss; V e; } Finish;
static inline float led(float d){
    return 1.28f*sm(1.12f,.80f,d)+.023f*sm(2.29f,.28f,d);
}
static Finish drawer(int id,float u,float y,float h,float height){
    // Unit widths include end flanges. u runs across the usable face.
    float kind=hash(id,345), age=hash(id,123);
    float a=.18f+.45f*age, shine=.21f;
    float r=edge(y,h);
    V e=v(0,0,0);
    if(r<.008f){
        a*=r<.002f?2.1f:.31f;
        a+=bell((r-.0063f)*1320.f)*sm(.009f,-.001f,y)*.46f;
        shine*=r<.002f?.8f:.25f;
    }else if(u<.076f || u>.714f){
        // Reset socket, lamp stack and stainless screw head
        float w=u<.076f?u-.038f:u-.752f;
        float l=y-.5f*h, p=sqrtf(w*w+l*l);
        if(u>.714f && kind<.72f){
            if(p<.019f){ a*=p<.015f?.08f:1.75f+83.f*l; shine=.23f; }
            if(p<.011f) a+=.29f+1.46f*bell((w-l-.004f)*385.f);
            float theta=PI*age;
            if(p<.006f && fabsf(w*cosf(theta)+l*sinf(theta))<.0019f) a=0.f;
            e+=BLUE*(.083f*bell((p-.014f)*1100.f)*sat(.5f+36.f*l));
        }else{
            float d=hi(fabsf(w)*104.f,fabsf(wrap(l*52.f))*5.5f);
            float f=hash(id,10+(int)floorf(l*52.f+.5f));
            if(d<1.3f){ a*=.04f; shine=.01f; }
            if(f>.26f) e+=(age>.38f ? RED : CYAN)*led(d)*sq(f)*5.4f;
        }
    }else{
        float t=u-.076f;
        if(kind<.31f){
            // Twelve shielded data sockets with two contacts per jack
            float q=t*18.81f, v=y*8.93f;
            float A=fabsf(fr(q)-.5f),B=fabsf(fr(v)-.48f);
            if(B<.26f){
                a=A<.40f?.018f:.36f;
                shine=A<.40f?.008f:.32f;
                if(B>.236f) a=fr(v)>.48f?2.1f:.12f;
                if(A<.441f && A>.38f) a=fr(q)>.5f?1.2f:.18f;
                if(A<.356f && B<.202f) a=.13f;
                if((A<.31f && B<.148f) || (A<.147f && fr(v)<.48f && B<.193f)) a=.03f;
                float p=fr(q*14.f);
                if(A<.295f && fr(v)>.54f && B<.144f && p<.46f){
                    a=(.44f+2.73f*bell((B-.096f)*52.f))*sm(.46f,0.f,p); shine=.68f;
                }
                if(B>.158f && A<.07f && B<.204f) a+=.41f;
            }
            int k=floorf(q)+33*floorf(v);
            float f=hash(id*105,k);
            if(f>.45f){
                float d=hi(fabsf(A-.245f)*8.f,fabsf(fr(v)-.806f)*29.f);
                e+=(f>.86f ? FOREGROUND : RED)*led(d)*3.83f*f;
            }
        }else if(kind<.54f){
            // Vertical drive carriers and their recessed tabs
            float q=t*15.68f;
            int k=floorf(q);
            float w=fabsf(fr(q)-.5f), z=y/h;
            a*=.62f+hash(id,k);
            if(w>.44f || (w<.36f && z>.2f && z<.72f)){a*=.11f; shine=.032f;}
            if(z>.21f && z<.69f && w<.268f) a=.065f+sq(fr(y*114.f))*1.48f;
            if(z<.89f && z>.72f && w<.36f) {
                a=.043f+1.62f*bell((z-.88f)*132.f)+.64f*bell((w-.341f)*84.f);
                if(z<.848f && z>.77f && w<.29f) {
                    a=.24f+1.33f*sm(.78f,.849f,z);
                    shine=.58f;
                }
            }
            float f=hash(5*id,k);
            e+=mix(BLUE,CYAN,age)*led(hi(w*6.f,fabsf(y-.137f*h)*418.f))*sq(f)*4.f;
        }else{
            // Offset perforations in a steel grille. Suppress frequencies
            // projected below a pixel at the end of the aisle.
            float q=t*98.f+.5f*(int)floorf(y*113.f), w=fr(y*113.f)-.5f;
            float d=sq(fr(q)-.5f)+sq(w);
            a*=d<.132f?.056f:d<.194f?1.17f+.91f*w:1.f;
            if(d<.132f) shine=.021f;
            if(kind>.91f && h>.162f){
                float freq=height<1.28f ? 4.f/.638f : 3.f/.638f;
                float r=sqrtf(sq(fr(t*freq)-.5f)+sq((y-.5f*h)*freq));
                float phase=atan2f((y-.5f*h)*freq,fr(t*freq)-.5f);
                // Turbine blades, hub and light ring behind the grille.
                float rot=hash(id,(int)floorf(t*freq));
                float blades=.5f+.5f*sinf(phase*7.f+r*18.f+rot*TAU);
                float hub=bell((r-.097f)*94.f);
                float vanes=sm(.1f,.138f,r)*sm(.349f,.279f,r)*sq(blades);
                float ring=bell((r-.33f)*76.f);
                V color=height<1.28f ? runner()*1.6f : CYAN;
                if(d<.132f) {
                    e+=color*(ring*(1.27f+.42f*rot+.32f*sinf(phase))+.22f*vanes);
                    e+=BRIGHT_BLUE*(.052f*hub+.038f*sm(.08f,.015f,r));
                } else {
                    e+=color*(.045f*ring+.018f*vanes)*sm(.19f,.13f,d);
                }
            }
        }
    }
    float contact=sm(0.f,.048f,edge(u,.79f))*sm(.002f,.024f,r);
    float ao=.18f+.82f*contact;
    return (Finish){a*ao,shine*ao,.45f,e};
}
static Finish material(Hit h){
    Piece *p=h.item;
    int id=p->seed;
    float f=hash(id,0),g=hash(id,3);
    V w=h.p-p->lo,d=p->hi-p->lo;
    float y=w[1],z=w[2],x=w[0];
    float a=.51f,b=.22f,c=.63f;
    V e=v(0,0,0);
    switch(p->kind){
    case DRAWER:
        if(fabsf(h.n[0])>.57f) return drawer(id,z-.03f,y,d[1],p->lo[1]);
        a=.14f; break;
    case GUNMETAL:
        a=.43f; b=.20f; c=.46f;
        if(d[1]>1.f && fabsf(h.n[0])>.45f &&
           fabsf(wrap(y*1.81f))<.012f && fabsf(z-.5f*d[2])<.007f) a=.03f;
        break;
    case ALLOY: a=.94f; b=.78f; c=.81f; break;
    case ANTHRACITE: a=.20f; b=.08f; break;
    case HEADER:
        a=.73f;
        if(y>.053f && y<.169f && z>.05f && z<.92f){
            float r=y-.11f;
            a=.075f;
            if(z<.23f){
                float u=z-.113f,R=sqrtf(sq(u)+sq(r));
                e=CYAN*bell((R-.034f)*365.f)*f*2.f;
                if(R<.027f) a=.54f;
            }else if(z<.81f && fabsf(r)<.038f){
                float q=fr(z*52.f);
                a=q<.52f?.25f:.04f;
                if(hash(id,(int)(z*52.f))>g && fabsf(r)<.026f && q<.51f) e=CYAN*1.26f;
            }
        }
        break;
    case RIB:{
        float w=z-.10f;
        if(fabsf(w)<.043f) a=.18f;
        if(fr(y*1.125f)<.013f) a=.02f;
        if(fr(y*1.125f)<.07f && fr(y*1.125f)>.027f && fabsf(w)<.031f)
            a=fr((w+y)*60.f)>.43f?.93f:.18f;
        if(y>2.17f && y<2.56f && fabsf(w)<.04f){
            a=.057f;
            float q=fr(y*61.f);
            if(q<.49f && fabsf(w)<.027f) e=YELLOW*hash(id,(int)(61*y))*1.71f;
        }
        break;
    }
    case SKY: e=FOREGROUND*(id==1?8.02f:1.28f); break;
    case CEILING:
        a=.46f;
        if(fabsf(wrap(x*2.f))<.011f || z<.05f) a=.04f;
        break;
    case VENT:
        a=(fr(y*42.f)<.43f && fabsf(fr(z*4.f)-.5f)<.39f)?.03f:.67f;
        break;
    case SLOT: e=mix(CYAN,BLUE,g)*(.018f+sq(f)*.32f); break;
    case STRIP:{
        float q=hi(x,hi(y,z)),u=hi(d[0],hi(d[1],d[2]));
        float pulse=.79f+.21f*sm(.48f,.43f,fabsf(wrap(q*6.f)));
        if(u>2.8f) e=BRIGHT_BLUE*(.79f+g);
        else if(u>2.3f) {
            // A patterned diffuser sits between two milled lips.
            float w=edge(y,d[1]);
            float gap=sm(.026f,.12f,fabsf(wrap(z/.86f)));
            float profile=sm(.003f,.007f,w);
            float filament=bell((w-.016f)*361.f);
            a=.13f+1.13f*bell((w-.002f)*1420.f); b=.57f;
            e=(runner()*(.73f+f*1.08f)+BLUE*(.43f*filament))
                *(profile*(.61f+.39f*gap));
            e+=BLUE*(.16f*bell((w-.004f)*278.f));
        }
        else e=mix(CYAN,BRIGHT_CYAN,f)*(.12f+sq(g)*1.72f);
        e*=pulse;
        break;
    }
    case INSULATOR: a=1.4f; b=.25f; break;
    case FIBRE: e=CYAN*(.19f+.22f*g); break;
    case DUCT: a=.14f; b=.33f; c=.76f; break;
    case BRAID:{
        a=.082f+.22f*g; b=.28f; c=.74f;
        // Broad labels and two thin metal clips on the sheathed cable.
        // World-space spacing keeps the sleeve continuous at the joints.
        if(p->radius>.013f && h.p[1]>2.36f) {
            float r=fabsf(h.p[0]-(f-.5f)*1.93f);
            if(r<.039f) {
                a=.13f; b=.18f; c=.56f;
                if(fabsf(r-.029f)<.0048f){a=1.2f; b=.89f; c=.86f;}
                else if(r<.009f) e+=mix(BLUE,CYAN,g)*.16f;
            }
        }
        break;
    }
    default: break;
    }
    return (Finish){a,b,c,e};
}

// Closest point on an extended source as seen by the reflected ray.
// Increasing the apparent width of the tube with the microfacet lobe
// keeps the specular integral finite as the surface approaches a light.
static float tube(V u,V n,V vdir,V r,V axis,float length,float rough,float radius,float metal){
    float t=dot(r,axis),k=dot(u,axis);
    float s=(t*dot(r,u)-k)/hi(.001f,1.f-t*t);
    V L=u+axis*lo(length*.5f,hi(-length*.5f,s));
    float dist=len(L);
    L/=dist;
    float a=radius/(radius+dist*rough);
    float nv=sat(dot(n,vdir));
    float nl=sat(dot(n,L));
    float spec=sq(bell(len(r-L)/(radius/dist+rough)));
    float fresnel=metal+(1.f-metal)*sq(sq(1.f-nv))*(1.f-nv);
    float geom=nl/(.5f*rough+nl*(1.f-.5f*rough));
    return 3.4f*a*spec*fresnel*geom;
}
static V illuminate(Hit h,V d){
    if(!h.item) return BLUE*.11f;
    V p=h.p,n=h.n;
    Finish m=material(h);
    V q=shadow_uv(p);
    float vis=sun(q[0],q[1])*sm(3.77f,3.f,p[1]);
    V key=norm(v(sx,1,sz));
    float mu=sat(-dot(d,n));
    V r=refl(d,n);
    float frn=.096f+.904f*sq(sq(1.f-mu))*(1.f-mu);
    float bay=wrap((p[2]-2.4f)/3.35f)*3.35f;
    float x=fabsf(p[0]),y=p[1];
    float u=sm(2.01f,1.81f,x),z=p[2];
    float ambience=(.27f+.73f*u)*(.50f+.50f*sm(0.f,.43f,y));
    float soft=bell(bay*.96f)*bell((y-3.9f)*.52f);
    float kc=hi(dot(key,n),0);
    float occlusion=.37f+.53f*sm(2.23f,1.83f,x)+.10f*n[1];
    V fill=indirect()*(.018f+.011f*n[1])+BLUE*(.003f+.005f*soft);
    V lit=fill*occlusion+BLUE*(soft*(.032f+.046f*kc)*sm(.65f,3.7f,z));
    lit+=FOREGROUND*(vis*kc*1.41f);
    lit+=runner()*.325f*bell((y-.088f)*6.3f)*ambience;
    lit+=BRIGHT_BLUE*.12f*bell((y-3.54f)*5.9f)*occlusion;
    float field=.093f+.25f*(1.f-m.gloss);
    float bright=bell((r[1]-.69f)/field)*bell((r[2]-.61f)/(field+.06f));
    V spec=BLUE*.052f*ambience+BRIGHT_BLUE*(.72f*bright+soft*.074f);
    spec+=runner()*bell((r[1]+.38f)/field)*.15f;
    spec+=FOREGROUND*(vis*2.2f*sq(bell((1.f-dot(r,key))*64.f)));
    if(fabsf(r[0])>.18f){
        float depth=(x+1.73f)/fabsf(r[0]);
        float zlit=p[2]+depth*r[2],ylit=y+depth*r[1];
        float opposite=fabsf(wrap((zlit-.8f)/3.35f))*3.35f;
        spec+=runner()*(.18f*bell((ylit-.15f)*3.f));
        spec+=BLUE*(.16f*bell((ylit-3.34f)*2.f));
        spec+=CYAN*sm(.44f,1.41f,ylit)*sm(3.22f,2.3f,ylit)*.36f*bell(opposite*6.f);
    }
    float side=p[0]>0?1.f:-1.f;
    float dd=wrap((p[2]-.87f)/3.35f)*3.35f;
    float depth=.008f+hi(0.f,x-1.877f);
    float ao=mix(.43f,1.f,sm(.14f,.14f+depth*2.2f,fabsf(dd)));
    if(h.item->kind==DRAWER){
        ao*=.19f+.81f*sm(.028f,.15f,edge(h.p[2]-h.item->lo[2],.85f));
        ao*=.16f+.84f*cord_shadow(h.item->seed,h.p[2]-h.item->lo[2],y);
    }
    if(x>1.52f && y<.65f) ao*=.32f+.68f*sm(.0f,.63f,y);
    V l=v(-side*1.22f,3.51f,0);
    V l2=v(1.22f*side,3.51f,0);
    l[2]=l2[2]=z-bay;
    float rough=.045f+.25f*(1.f-m.gloss);
    float shine=.12f+.54f*m.shine;
    float irradiance=tube(l-p,n,-d,r,v(0,0,1),2.95f,rough,.07f,shine);
    irradiance+=tube(l2-p,n,-d,r,v(0,0,1),2.95f,rough,.07f,shine);
    V gleam=FOREGROUND*(1.56f*irradiance);
    if(y<3.54f){
        V lamp=v(-side*1.66f,1.92f,z-dd-.066f);
        gleam+=CYAN*tube(lamp-p,n,-d,r,v(0,1,0),2.11f,rough,.029f,shine);
        V foot=v(side*1.72f,.09f,z-bay);
        gleam+=runner()*tube(foot-p,n,-d,r,v(0,0,1),2.5f,rough,.041f,shine);
        // Service illumination under the flanges. The outer rail
        // casts a graded shadow into the recessed fronts of the drawers.
        float tail=sm(3.4f,2.73f,y)*sm(.11f,.71f,y);
        V lip=v(side*(1.42f-x),0,-dd);
        float lens=hi(.04f,dot(lip,lip));
        float side_light=sat(dot(n,lip)/sqrtf(lens));
        float pcf=sm(.08f,.41f,fabsf(dd)+.98f*(1.96f-x));
        lit+=BLUE*(tail*pcf*side_light*.125f/(lens+.03f));
    }else{
        float raking=sat(dot(n,norm(v(-.62f-p[0],.71f,5.82f-z))));
        lit+=BRIGHT_BLUE*(.85f*raking*bell((5.82f-z)*1.47f));
    }
    float brush=.91f+.17f*n2(p[2]*54.f+p[0]*58.f,p[1]*313.f);
    V c=lit*m.albedo+spec*m.shine*(frn+.67f*h.bevel)+gleam;
    return c*(ao*brush)+m.e;
}

// Integrate direct scattering only on the lit segment of each ray. The
// bounds of the projected aperture are the same for every height.
static V mist(V c,V a,V b){
    V uv=shadow_uv(a),du=shadow_uv(b)-uv;
    float t0=-uv[0]/du[0],t1=(SHW-1.f-uv[0])/du[0];
    float left=sat(lo(t0,t1)),right=sat(hi(t0,t1));
    float dist=len(b-a);
    float extinction=.062f*dist;
    float light=0;
    if(right>left){
        const int n=38;
        float dx=(right-left)/n;
        float t=left+dx*(sample_id+.5f)/samples;
        float tr=expf(-extinction*t),step=expf(-extinction*dx);
        V u=uv+du*t;
        du*=dx;
        for(int j=0;j<n;j++,u+=du,tr*=step) light+=sun(u[0],u[1])*tr;
        light*=dx*dist;
    }
    float far=sm(7.f,37.f,b[2]);
    float core=bell((b[1]-1.65f)*1.27f)*bell(b[0]*.78f);
    V haze=mix(indirect()*.012f,mix(indirect(),BLUE,.18f+.56f*core)*(.21f+.36f*core),far);
    return mix(haze,c,expf(-extinction))+mix(BLUE,CYAN,.32f)*(.386f*light);
}

static inline V camera(float x,float y){
    const float focal=.847f, yaw=-.236f;
    V d=v(x+yaw*focal,y+.015f,focal-yaw*x);
    return d/d[2];
}

// The floor is nearly planar. Resolve visibility at its virtual camera,
// convolve the narrow BRDF in screen space, then perturb the lookup with
// brushed surface normals. This avoids sparkles from tiny reflected LEDs.
static int mw,mh;
static V *mirror;
static void polish_mirror(void){
    mw=(int)roundf((16.f/9.f)/pixel);
    mh=(int)roundf(.5f/pixel);
    V o=v(offset,-eye,0);
    mirror=calloc(mw*mh,sizeof(V));
    V *tmp=calloc(mw*mh,sizeof(V));
    if(!mirror || !tmp) abort();
    #pragma omp parallel for schedule(dynamic,2)
    for(int j=0;j<mh;j++) for(int i=0;i<mw;i++){
        V sum={0};
        for(int s=0;s<samples;s++){
            sample_id=s;
            int step=samples==32 ? 13 : 3;
            float x=(i-.5f*mw+(s+.5f)/samples)*pixel;
            float y=-(j+(((s*step+samples/2)&(samples-1))+.5f)/samples)*pixel;
            V d=camera(x,y);
            d[1]*=-1.f;
            if(d[1]<eye/45.f) continue;
            V p=o+d*(eye/d[1]);
            if(fabsf(p[0])>2.12f) continue;
            Hit h=trace(o,d,p[2],45.f,1);
            sum+=mist(illuminate(h,norm(d)),p,h.p);
        }
        mirror[j*mw+i]=sum/(float)samples;
    }
    float radius=.32f+.00105f*mh;
    #pragma omp parallel for
    for(int j=0;j<mh;j++) for(int i=0;i<mw;i++){
        float weights=0;
        V sum={0};
        for(int k=-5;k<=5;k++){
            int ii=i+k;
            if(ii<0 || ii>=mw) continue;
            float w=expf(-sq(k/radius));
            sum+=w*mirror[j*mw+ii];
            weights+=w;
        }
        tmp[j*mw+i]=sum/weights;
    }
    #pragma omp parallel for
    for(int j=0;j<mh;j++) for(int i=0;i<mw;i++){
        float weights=0;
        V sum={0};
        for(int k=-9;k<=9;k++){
            int jj=j+k;
            if(jj<0 || jj>=mh) continue;
            float w=expf(-sq(k/(2.32f*radius)));
            sum+=w*tmp[jj*mw+i];
            weights+=w;
        }
        mirror[j*mw+i]=sum/weights;
    }
    free(tmp);
}
static V reflection(float x,float y){
    float u=lo(mw-1.01f,hi(0.f,x/pixel+.5f*mw-.5f));
    float w=lo(mh-1.01f,hi(0.f,-y/pixel-.5f));
    int i=u,j=w;
    V *a=mirror+j*mw+i;
    return mix(mix(a[0],a[1],u-i),mix(a[mw],a[mw+1],u-i),w-j);
}
static V deck(V o,V d,float t,float X,float Y){
    V p=o+t*d;
    float x=fabsf(p[0]),z=p[2];
    float wear=n2(p[0]*17,z*17.f),scratch=n2(p[0]*35.f,z*183.f);
    float parting=lo(fabsf(wrap((p[0]+.33f)/.66f))*.66f,fabsf(wrap(z/.84f))*.84f);
    float ao=1.f,polish=1.f;
    float leg=fabsf(wrap((z-.87f)/3.35f))*3.35f;
    float contact=sm(.02f,.41f,hi(1.54f-x,leg-.15f))*sm(1.89f,1.46f,x);
    if(x>1.14f){
        float edge=fabsf(x-1.354f);
        float phase=fr(z*13.5f);
        if(edge<.148f && phase<.45f){
            ao=.042f; polish=.012f;
            if(phase>.39f){ ao=.076f; polish=.14f; }
        }
        if(edge<.148f && phase>.45f && phase<.516f){ ao=1.8f; polish=.51f; }
        if(edge<.148f && phase>.89f){ ao=.27f; polish=.68f; }
        if(fabsf(edge-.179f)<.008f) ao=.02f;
        if(fabsf(edge-.191f)<.016f) ao=2.2f;
    }else if(parting<.009f){
        ao=parting<.003f?.085f:2.f;
        polish*=.46f;
    }
    float ripple=n2(p[0]*4.9f,z*5.1f)-.5f;
    V ref=reflection(X+.0014f*(wear-.5f),Y+.003f*ripple+.0022f*(scratch-.5f));
    V q=shadow_uv(p);
    V radiance=BRIGHT_BLUE*(sun(q[0],q[1])*.35f)+indirect()*.018f;
    radiance+=runner()*(.42f*bell((x-1.74f)*8.f)*sm(.16f,.57f,leg));
    float f=1.f+norm(d)[1];
    return radiance*(ao*(.14f+.86f*contact)*(.73f+.21f*wear+.15f*scratch))
        +ref*((.295f+.65f*sq(sq(f))*f)*polish*(.76f+.24f*scratch));
}

static V scene(float x,float y){
    V o=v(offset,eye,0);
    V d=camera(x,y);
    float end=d[1]<-eye/45.f?-eye/d[1]:45.f;
    Hit h=trace(o,d,0,end,0);
    V c=(h.item || end==45.f)?illuminate(h,norm(d)):deck(o,d,h.t,x,y);
    return mist(c,o,h.p);
}
