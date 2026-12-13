// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define SCATTER_LAST_WEIGHT .28f
#define SCATTER_GAIN .90f

// Meridian. Units are one city block. The offset lens keeps the verticals
// parallel, including on buildings close to the bottom of the frame.
static const V eye = {4.85f,3.80f,0,0};
static const float lens=1.07f, yaw_s=.365f, yaw_c=.9310075f, shift=.125f;

enum Surface { STRIP, STACK, MATRIX, SPINE, POD, MAST, LINK, MAIN, CROSS, RAIL, PIN };
typedef struct {
    V lo,hi;
    float bevel,power;
    int id;
    enum Surface kind;
    V light;
} Solid;
typedef struct { V lo,hi; int start,count,split,axis; } Node;
typedef struct { Solid *s; float d; V normal; } Hit;
#define CAPACITY 90000
static Solid solids[CAPACITY];
static Node nodes[CAPACITY];
static int total,nodes_used,sort_axis,hero_end,streets,skyline;
static const V hub={4,0,11,0};
static V swivel(V p,float sign) {
    const float co=.90630779f,si=.42261826f;
    return v(co*p[0]+sign*si*p[2],p[1],-sign*si*p[0]+co*p[2]);
}

// Distant beacons, with projected bounds for the air above each mast.
typedef struct { float x,y,d,width,watt; V tone; } Beacon;
static Beacon beacon[1500];
static int nlights,beams[1024][64];
static void column(float x,float z,float y,V tone,float width,float watt) {
    if(!hero_end) {
        V pos=hub+swivel(v(x,y,z)-hub,1);
        x=pos[0]; z=pos[2];
    }
    float dx=x-eye[0], depth=z*yaw_c-dx*yaw_s;
    if(depth<1.f) return;
    float px=(z*yaw_s+dx*yaw_c)*lens/depth;
    float py=(y-eye[1])*lens/depth+shift;
    if(fabsf(px)>.93f || nlights>=1500) return;
    int k=++nlights;
    beacon[k-1]=(Beacon){px,py,len(v(x,y,z)-eye),width,watt,tone};
    for(int i=0;i<1024;i++) {
        if(fabsf((i-512)/512.f-px)>width*4+.007f) continue;
        for(int j=0;j<63;j++) if(!beams[i][j]) { beams[i][j]=k; break; }
    }
}

static void part(float x,float z,float base,float top,float w,float l,float bevel,
                 int id,enum Surface kind,V light,float power) {
    if(total>=CAPACITY) abort();
    solids[total++]=(Solid){v(x-w*.5f,base,z-l*.5f),v(x+w*.5f,top,z+l*.5f),
                            bevel,power,id,kind,light};
}
static void tower(float x,float z,float top,float w,float l,int id,
                  enum Surface kind,V light,float power,float bevel) {
    part(x,z,-.1f,top,w,l,bevel,id,kind,light,power);
    if (top<.4f || z>25.f) return;
    // Projecting equipment pods on the roof and telescoping transmitters.
    float scale=fminf(w,l);
    int n=(z<16.f ? 1+(int)(4*hash(id,128)) : 1);
    for(int i=0;i<n;i++) {
        float px=x+((i+.5f)/n-.5f)*w*.73f,pz=z+(hash(id,31+i)-.5f)*.56f*l;
        float h=top+scale*(.027f+.104f*hash(id,35+i));
        float pw=(.25f+.5f*hash(id,68+i))*w/n,pl=(.09f+.27f*hash(id,72+i))*l;
        part(px,pz,top,h,pw,pl,.007f,id+i,POD,light,power*.58f);
        if(hash(id,92+i)>.51f) part(px,pz,h,h+.036f,pw*.76f,pl*.7f,.004f,id+i,POD,light,power*.51f);
        if(i==0 && hash(id,28)<.41f) {
            float length=.08f+.29f*hash(id,29);
            part(px,pz,h,h+.3f*length,.023f,.023f,0,id,MAST,light,power);
            part(px,pz,h,h+length,.0065f,.0065f,0,id,MAST,light,power);
            column(px,pz,h+length,light,.002f+.003f*hash(id,30),power*.28f);
        }
    }
}

// At long range the outline of each building carries the architecture.
// Vary the actual massing all the way back to the horizon.
static void rooftops(float x,float z,float h,float w,float l,int id,V light,float power) {
    float a=hash(id,310),b=hash(id,311),c=hash(id,312);
    float rise=.28f+.89f*b;
    V trim=mix(BLUE,light,.69f), cap=mix(FOREGROUND,BLUE,c);
    float e=.55f*power;
    float px=x,pz=z,peak=h;
    if(a<.24f) {
        // Two blades joined by an asymmetrical observation gallery.
        for(int i=-1;i<=1;i+=2) {
            float cx=x+i*w*.343f;
            part(cx,z,h-.1f,h+rise*(i<0?1.f:.72f),w*.26f,l*.79f,.017f,
                 id+i,STRIP,trim,e);
        }
        part(x,z,h+.55f*rise,h+.69f*rise,w*.56f,l*.49f,.012f,id,MATRIX,light,e);
        part(x,z,h+.55f*rise,h+.56f*rise,w*.56f,l*.52f,.01f,id,LINK,cap,e);
        px=x-.343f*w; peak=h+rise;
    } else if(a<.47f) {
        // Stepped summit and service lift on the high side.
        float direction=c>.5f?1.f:-1.f;
        for(int i=0;i<5;i++) {
            float s=1.f-.152f*i;
            px=x+direction*(1.f-s)*.46f*w;
            pz=z+(1.f-s)*.23f*l;
            part(px,pz,h+rise*.195f*i,h+rise*.195f*(i+1),s*w*.91f,s*l*.92f,
                 .024f,id+67*i,STACK,light,e);
        }
        peak=h+rise*1.03f;
        part(px,pz-.08f*l,h-.3f,peak,.123f*w,.157f*l,.012f,id,MATRIX,trim,power);
    } else if(a<.63f) {
        // Spindle with a pair of cantilevered transmission decks.
        peak=h+rise*(.92f+.61f*c);
        part(x,z,h-.07f,peak,w*.23f,l*.29f,.014f,id,STRIP,trim,e);
        part(x,z,h-.07f,h+rise*(.19f+.28f*c),w*.49f,l*.54f,.044f,id,MATRIX,light,e);
        int count=c<.59f?1:2;
        for(int j=0;j<count;j++) {
            float y=h+rise*(.24f+.23f*c+.49f*j);
            float breadth=.52f+.37f*hash(id,940+j);
            part(x,z,y,y+.057f+.113f*c,w*breadth,l*breadth,.032f,id+j,STACK,light,e);
            part(x,z,y-.032f,y,w*.83f*breadth,l*.79f*breadth,.029f,id,LINK,trim,e);
        }
        if(count==1)
            part(x,z,peak-.09f,peak+.147f*c,.022f,.025f,.005f,id,MAST,cap,.7f);
    } else {
        // Comb of rooftop ducts and a recessed illuminated crown.
        for(int j=0;j<4;j++) {
            float u=x+.22f*w*(j-1.5f);
            float y=h+(.072f+.41f*hash(id,325+j))*rise;
            part(u,z,h-.02f,y,.17f*w,l*(.31f+.46f*hash(id,334+j)),.014f,id+j,
                 MATRIX,trim,e);
            if(y>peak) { px=u;peak=y; }
        }
    }
    if(hash(id,318)<.57f) {
        float t=peak+.09f+.61f*c;
        part(px,pz,peak-.08f,t,.021f,.021f,0,id,MAST,cap,.48f);
        if(c>.68f) {
            part(px+.022f,pz,peak-.06f,t-.21f,.01f,.015f,0,id,MAST,light,e);
            column(px,pz,t,cap,.0028f,e*.51f);
        }
    }
}
static void meridian(void) {
    // The three lobes share a podium. Two transfer galleries span the
    // negative space on the way up to the beacon.
    V mint=mix(RED,ORANGE,.4f);
    part(4,11,-.1f,1.85f,2.68f,2.65f,.23f,47,STACK,CYAN,.9f);
    tower(4,11,5.49f,.96f,.87f,21,MATRIX,mint,.92f,.13f);
    for(int k=-1;k<=1;k+=2) {
        float cx=4+k*.258f;
        part(cx,10.59f,2.4f,5.58f,.093f,.177f,.018f,124+k,STACK,BLUE,1.2f);
        part(cx,10.59f,5.58f,5.76f,.018f,.032f,.003f,55+k,MAST,FOREGROUND,1.44f);
        part(4+.49f*k,11.f,2.f,5.23f,.175f,.42f,.04f,51+k,MATRIX,mint,.66f);
        part(4+.565f*k,11.f,2.2f,5.32f,.073f,.063f,.016f,121+k,SPINE,mint,.78f);
    }
    for(int i=0;i<3;i++) {
        float y=3.43f+.704f*i;
        part(4,11,y,y+.033f,1.05f,.93f,.18f,65+i,LINK,YELLOW,.93f);
        part(4,11,y+.055f,y+.079f,1.05f,.93f,.18f,65+i,LINK,mint,1.45f);
    }
    tower(4,11,5.75f,.67f,.63f,190,STRIP,YELLOW,2.4f,.12f);
    tower(4,11,5.95f,.31f,.35f,20,SPINE,mint,2.f,.05f);
    tower(3.10f,10.84f,4.14f,.51f,.77f,685,STACK,BLUE,1.2f,.063f);
    tower(3.07f,10.84f,4.48f,.36f,.46f,235,STRIP,CYAN,1.38f,.047f);
    part(3.07f,10.84f,4.48f,4.85f,.011f,.011f,0,27,PIN,FOREGROUND,1.2f);
    tower(4.88f,11.15f,4.09f,.56f,1.12f,492,STRIP,CYAN,1.25f,.065f);
    tower(4.58f,10.17f,2.41f,1.12f,.62f,12,STACK,CYAN,.6f,.084f);
    tower(4.73f,10.17f,2.64f,.74f,.38f,813,STRIP,BLUE,.92f,.038f);
    tower(3.32f,10.15f,3.56f,.5f,.56f,817,MATRIX,mint,.82f,.06f);
    for(int i=0;i<4;i++) {
        float x=(i&1)? 3.59f:4.41f,z=(i&2)?10.65f:11.35f;
        float h=5.31f-.27f*hash(i,11);
        part(x,z,1.85f,h,.162f,.15f,.016f,i,STRIP,mint,1.07f);
        part(x,z-.075f,3.17f,h+.09f,.024f,.029f,.002f,i,SPINE,mint,1.8f);
    }
    part(4,11,3.67f,3.79f,2.f,.31f,.01f,141,LINK,YELLOW,1.35f);
    part(4,11,2.36f,2.57f,1.93f,.56f,.01f,412,LINK,mint,.88f);
    for(int i=-2;i<=2;i++) {
        float z=10.49f+.013f*abs(i);
        V core=i==0?BRIGHT_CYAN:abs(i)==1?mint:CYAN;
        part(4+.058f*i,z,1.77f,5.64f-.18f*abs(i),.036f,.122f,.008f,144+i,SPINE,core,i?1.13f:2.54f);
    }
    part(4,11,5.95f,6.19f,.125f,.125f,.03f,101,SPINE,mint,2.55f);
    part(4,11,6.19f,6.60f,.017f,.017f,0,1,PIN,mint,2.f);
    column(4,11,6.60f,mint,.008f,3.5f);
    column(4,10.54f,5.41f,mint,.029f,1.34f);
}

static int compare_solid(const void *a,const void *b) {
    const Solid *p=a,*q=b;
    float x=p->lo[sort_axis]+p->hi[sort_axis], y=q->lo[sort_axis]+q->hi[sort_axis];
    return (x>y)-(x<y);
}
static int partition(int start,int count) {
    int index=nodes_used++;
    Node *n=nodes+index;
    n->start=start; n->count=count;
    n->lo=solids[start].lo; n->hi=solids[start].hi;
    for(int i=start+1;i<start+count;i++) for(int j=0;j<3;j++) {
        n->lo[j]=fminf(n->lo[j],solids[i].lo[j]);
        n->hi[j]=fmaxf(n->hi[j],solids[i].hi[j]);
    }
    if(count>4) {
        V range=n->hi-n->lo;
        sort_axis=range[0]>range[2]?0:2;
        if(range[1]>.0f && range[sort_axis]<range[1]*.2f) sort_axis=1;
        n->axis=sort_axis;
        qsort(solids+start,count,sizeof(Solid),compare_solid);
        n->count=0;
        partition(start,count/2);
        n->split=partition(start+count/2,count-count/2);
    }
    return index;
}

static void setup(void) {
    meridian();
    hero_end=total;
    partition(0,hero_end);
    // Layered expressways and railings. Gaps between neighbouring plots
    // remain open all the way down to the lowest street deck.
    part(0,22,1.00f,1.10f,1.13f,48,0,1,MAIN,BLUE,1.1f);
    for(int s=-1;s<=1;s++) {
        part(.559f*s,22,1.10f,1.137f,.016f,48,0,s,RAIL,s?BLUE:FOREGROUND,.92f);
    }
    for(int j=2;j<30;j++) {
        if(j%6!=1) {
            part(0,j,-.08f,.98f,.69f,.32f,.061f,85+j,STRIP,BLUE,.85f);
            part(0,j,.84f,1.01f,1.086f,.19f,0,1111+j,LINK,YELLOW,.47f);
        }
        part(.706f,j,.043f,.11f,.21f,.99f,0,8111,MAIN,CYAN,.37f);
    }
    for (int i=-15;i<19;i++) part(i+.5f,16,0,.08f,.18f,33,0,81+i,MAIN,CYAN,.41f);
    for(int j=1;j<40;j+=6) {
        float h=.42f+.29f*hash(171,j);
        part(-4,j,h-.13f,h,60,.52f,0,170+j,CROSS,CYAN,.82f);
        part(-4,j-.257f,h,h+.022f,60,.009f,0,111+j,RAIL,CYAN,.7f);
    }
    streets=partition(hero_end,total-hero_end);
    int first=total;
    V buildings[47][80]={0};
    for(int j=1;j<47;j++) for(int i=-51;i<28;i++) {
        if(i==0 || j%6==1 || (abs(i-4)<=1 && abs(j-11)<=1)) continue;
        if(i>7+j*.43f || i<4-j*2.f) continue;
        int id=(j+1)*109+i;
        float x=i+.185f*(hash(id,0)-.5f),z=j+.18f*(hash(id,1)-.5f);
        float w=.46f+.38f*hash(id,2),l=.46f+.38f*hash(id,3);
        float a=hash(id,4),b=hash(id,5),depth=len(v(x-eye[0],0,z));
        float h=.34f+a*1.21f+a*a*a*2.48f;
        float angle=(z*yaw_s+(x-eye[0])*yaw_c)/depth;
        float saddle=expf(-sq((angle-.022f)/.17f));
        if(depth>10) h*=1.f-.56f*saddle;
        if(depth>16) h*=1.08f+.53f*sq(sq(hash(id,15)));
        if(depth>24) h*=1.14f;
        if(depth>10 && angle>.13f && angle<.55f) h*=.77f;
        if (depth>11 && b>.945f) h+=2.f*hash(id,17);
        if (depth<5) h*=.72f;
        if(i>0 && j<10) h=fminf(h,.46f+i*(.29f+.20f*b));
        if(i<0 && depth<8.f) h=fminf(h,1.3f+b*1.15f);
        if (i==-1 && j==4) h=3.39f;
        if (i==-3 && j==9) { h=5.21f; w=.91f; }
        if (i==-4 && j==10) h=4.26f;
        if (i==6 && j==5) h=3.29f;
        if (i==7 && j==8) h=3.72f;
        if (i==4 && j==4) h=1.95f;
        if (i==2 && j==5) h=1.58f;
        float q=hash(id,6);
        V color=q<.29f?BLUE:q<.46f?MAGENTA:q<.55f?LIGHT_FOREGROUND:q<.75f?CYAN:q<.87f?YELLOW:GREEN;
        float power=.14f+.84f*sq(hash(id,7));
        if(depth>20) color=mix(color,BLUE,sm(20.f,40.f,depth)*.8f);
        if(i==6 && j==5) { color=MAGENTA; power=.66f; }
        if(i==-1 && j==4) { color=CYAN; power=.56f; }
        if(i==-3 && j==9) { color=BRIGHT_BLUE; power=1.3f; }
        int crown=depth>13.f && h>1.52f && hash(id,317)>.13f;
        if((i==-3 && j==9) || (!crown && depth>11 && hash(id,19)>.86f)) {
            float t=h+.18f+sq(hash(id,25))*1.35f;
            part(x,z,h-.91f,h+(t-h)*.35f,.18f,.18f,.032f,id,STRIP,color,power);
            part(x,z,h-.1f,h+(t-h)*.68f,.088f,.088f,.011f,id,MATRIX,color,power);
            part(x,z,h-.1f,t,.04f,.04f,.008f,id,MAST,color,power);
            column(x,z,t,color,.001f+.012f*hash(id,23),power);
        }
        enum Surface kind=(int)(hash(id,8)*3.f);
        float bevel=hash(id,9)>.45f?.003f:(.035f+.21f*b)*fminf(l,w);
        float cap=hash(id,10);
        if (cap>.48f) {
            tower(x,z,h*(.46f+.38f*b),w,l,id,kind,color,power,bevel);
            w*=.72f; l*=.79f; bevel*=.78f;
            x+=(hash(id,11)-.5f)*w*.35f;
            if(cap>.81f) {
                tower(x,z,h*.91f,w,l,id+191,STRIP,color,power,bevel);
                w*=.58f; l*=.7f; bevel*=.58f;
            }
        }
        if(i==6 && j==5) {
            kind=STACK; bevel=.073f;
            tower(x-.035f,z+.055f,h+.23f,w*.53f,l*.54f,id+263,MATRIX,YELLOW,.64f,.047f);
            part(x-.035f,z+.055f,h+.17f,h+.38f,.148f,.153f,.021f,id+292,STRIP,BLUE,.53f);
            for(int t=-1;t<=1;t+=2) {
                part(x+.33f*w*t,z-l*.481f,0,h-.1f,.048f,.085f,.006f,id+123+t,STRIP,CYAN,.69f);
                part(x-.489f*w,z+.24f*l*t,0,h-.23f,.083f,.058f,.009f,id+t,STRIP,BLUE,.69f);
                part(x-.06f+.104f*t,z+.096f,h+.12f,h+.36f-.076f*t,.012f,.012f,0,id+t,MAST,YELLOW,.58f);
            }
        }
        tower(x,z,h,w,l,id,kind,color,power,bevel);
        if(crown) rooftops(x,z,h,w,l,id,color,power);
        buildings[j][51+i]=v(x,h,z);
    }
    for(int j=1;j<18;j++) for(int i=-50;i<27;i++) {
        int id=(j+1)*109+i;
        if(hash(id,12)<.67f) continue;
        V a=buildings[j][51+i],b=buildings[j][52+i];
        float height=fminf(a[1],b[1]);
        if(height<.72f) continue;
        float y=height*(.5f+.31f*hash(id,98));
        float x=.5f*(a[0]+b[0]),z=.5f*(a[2]+b[2]);
        V light=mix(BLUE,YELLOW,hash(id,26));
        part(x,z,y-.079f,y,b[0]-a[0],.164f,.008f,id,LINK,light,.71f);
        part(x,z,y-.11f,y-.076f,b[0]-a[0],.105f,0,id,LINK,light,.38f);
    }
    skyline=partition(first,total-first);
}

// Positive entry and exit distances for an axis-aligned slab set.
static inline float slab(V lo,V hi,V org,V inv,V *tn,float *exit) {
    V a=(lo-org)*inv,b=(hi-org)*inv;
#if defined(__SSE__)
    V n=__builtin_ia32_minps(a,b),f=__builtin_ia32_maxps(a,b);
#else
    V n=v(fminf(a[0],b[0]),fminf(a[1],b[1]),fminf(a[2],b[2]));
    V f=v(fmaxf(a[0],b[0]),fmaxf(a[1],b[1]),fmaxf(a[2],b[2]));
#endif
    *tn=n;
    *exit=fminf(f[0],fminf(f[1],f[2]));
    return fmaxf(n[0],fmaxf(n[1],n[2]));
}
static Hit traverse(V org,V dir,float far,int root,int include_roads) {
    V inv=v(1,1,1)/dir;
    int stack[36],size=0;
    if(include_roads) stack[size++]=streets;
    stack[size++]=root;
    Hit hit={.d=far};
    while(size) {
        int idx=stack[--size];
        Node *n=nodes+idx;
        V tn;
        float ex,en=slab(n->lo,n->hi,org,inv,&tn,&ex);
        if (ex<fmaxf(.0001f,en) || en>=hit.d) continue;
        if(!n->count) {
            int forward=dir[n->axis]>0.f;
            stack[size++]=forward?n->split:idx+1;
            stack[size++]=forward?idx+1:n->split;
            continue;
        }
        for(int i=0;i<n->count;i++) {
            Solid *s=solids+n->start+i;
            en=slab(s->lo,s->hi,org,inv,&tn,&ex);
            if(ex<en || en<.0001f || en>=hit.d) continue;
            V normal={0};
            int axis=(tn[0]==en?0:tn[1]==en?1:2);
            normal[axis]=dir[axis]<0.f?1.f:-1.f;
            if(s->bevel>0) {
                V cen=(s->hi+s->lo)*.5f,rad=s->hi-cen;
                float lim=rad[0]+rad[2]-s->bevel;
                V p=(org-cen)+dir*en;
                if(fabsf(p[0])+fabsf(p[2])>lim) {
                    float sx=copysignf(1.f,p[0]),sz=copysignf(1.f,p[2]);
                    float d=sx*dir[0]+sz*dir[2];
                    if(d>=0) continue;
                    en=(lim-sx*(org[0]-cen[0])-sz*(org[2]-cen[2]))/d;
                    if(en>ex || en>=hit.d) continue;
                    normal=v(sx*.70710678f,0,sz*.70710678f);
                }
            }
            hit=(Hit){s,en,normal};
        }
    }
    return hit;
}

static Hit trace(V org,V dir,float far) {
    Hit h=traverse(org,dir,far,skyline,1);
    Hit b=traverse(hub+swivel(org-hub,-1),swivel(dir,-1),h.d,0,0);
    if(!b.s) return h;
    b.normal=swivel(b.normal,1);
    return b;
}

static float phase(float x) { return x-floorf(x); }
static float bar(float x,float period) { return fabsf(phase(x/period+.5f)-.5f)*period; }
// Approximate a strip light convolved with the subpixel footprint.
static float neon(float d,float w,float aa) {
    float r=fmaxf(aa,w);
    return sm(1.36f*r,.54f*r,d)*(w/r);
}
static float halo(float d,float r) { return 1.f/(1.f+sq(d/r)); }

static V lanes(Solid *s,V p,float aa) {
    int main=s->kind==MAIN;
    float x=main?p[0]:p[2]-s->hi[2]+.26f,z=main?p[2]:p[0];
    if (main && s->hi[1]<.12f) x=(p[0]-s->lo[0]-.5f*(s->hi[0]-s->lo[0]))*6.f;
    float side=x>0?1.f:-1.f,pitch=main?.051f:.041f;
    float u=(fabsf(x)-.018f)/pitch;
    int lane=(int)floorf(u);
    float d=fabsf(phase(u)-.5f)*pitch;
    V c=DARK_BACKGROUND;
    if(u<0 || lane>=(main?10:5)) return c;
    int id=(lane+27)*917*side+s->id;
    float span=.68f+1.4f*hash(id,2);
    float v=z*side/span+hash(id,3);
    float h=hash(id,(int)floorf(v));
    float t=phase(v),q=t/(.13f+.83f*hash(id+1,(int)floorf(v)));
    V tint=mix((side>0?BLUE:RED),s->light,.19f*hash(id,1));
    float w=(.0038f+.007f*hash(id,5))*(1.f-.46f*sm(.045f,1.f,q));
    float packet=halo(t-.012f,.014f)*neon(d,.0048f,aa)*h*sm(0.f,.008f,t);
    float l=sm(.04f,0.f,fabsf(q-.05f))*.8f+sm(1.f,.02f,q)*sm(0.f,.06f,q);
    float energy=8.6f*h*l+.095f*hash(id,7);
    c+=tint*((neon(d,w,aa)+.14f*halo(d,w*2.3f))*energy);
    c+=BRIGHT_CYAN*(neon(d,.004f,aa)*sq(l)*h*.67f+packet*5.8f);
    c+=s->light*(neon(.5f*pitch-d,.0012f,aa)*.2f);
    return c*s->power;
}

static V facade(Solid *s,V p,V n,float aa,float *mirror) {
    if(s<solids+hero_end) {
        p=hub+swivel(p-hub,-1);
        n=swivel(n,-1);
        if(fabsf(n[0])<.01f) n[0]=0;
        if(fabsf(n[2])<.01f) n[2]=0;
    }
    V size=s->hi-s->lo,loc=p-s->lo;
    float x=loc[0],z=loc[2],y=loc[1],fromtop=size[1]-y;
    int side=n[0]!=0.f,roof=n[1]!=0.f;
    float u=side?z:x,span=side?size[2]:size[0];
    float dx=fminf(x,size[0]-x),dz=fminf(z,size[2]-z);
    float edge=fminf(u,span-u)-s->bevel;
    if(n[0] && n[2]) {
        edge=fminf(dx,dz)*1.414f;
        span=s->bevel*1.414f;
        u=dx*1.414f;
    }
    if(roof) edge=fminf(fminf(dx,dz),(dx+dz-s->bevel)*.7071f);
    int id=s->id+(side?133:0);
    V beam=s->light;
    *mirror=.13f;
    if (s->kind==PIN) return beam*s->power*(1.5f+2.f*sm(.062f,0.f,fromtop));
    if (s->kind==MAST) return beam*(.146f+.52f*neon(edge,.0023f,aa)+sm(.022f,0.f,fromtop)*3.f);
    if (s->kind==MAIN || s->kind==CROSS) {
        *mirror=.28f;
        return roof && n[1]>0?lanes(s,p,aa):BACKGROUND+beam*(.08f*neon(fromtop,.014f,aa));
    }
    if (s->kind==RAIL) {
        float along=size[2]>size[0]?p[2]:p[0];
        float lip=roof?neon(edge,.0028f,aa):neon(fromtop,.0042f,aa);
        float beacon=sm(.066f,.046f,bar(along,.493f));
        return beam*(s->power*(.023f+lip*.72f+.27f*beacon+1.21f*lip*beacon));
    }
    if (s->kind==LINK) {
        if(roof) return beam*(.012f+.25f*neon(edge,.003f,aa)+.09f*neon(bar(u,.062f),.002f,aa));
        return beam*(.028f+.62f*neon(fromtop,.004f,aa)+.25f*neon(y,.004f,aa)
                     +.28f*neon(bar(u,.043f),.0025f,aa));
    }
    float power=s->power,width=.00103f+.00273f*hash(id,25);
    float beamline=1.47f*neon(edge,width,aa)+.118f*halo(edge,.009f)+.019f*halo(edge,.044f);
    if(roof) {
        *mirror=.19f;
        float panel=fminf(bar(x,.08f+.048f*hash(id,151)),bar(z,.14f));
        float well=neon(fabsf(edge-.052f),.0032f,aa)*(.21f+.7f*(bar(x,.16f)<.019f));
        float box=neon(fabsf(edge-.026f),.0017f,aa);
        return beam*((beamline*.62f+.12f*box+.57f*well+.029f*neon(panel,.001f,aa))*power);
    }
    float floorh=.022f+.022f*hash(id,51), pitch=.016f+.032f*hash(id,45);
    float yi=fromtop/floorh,jt=u/pitch;
    float t=phase(yi),r=phase(jt);
    int row=(int)yi,col=(int)jt;
    float group=hash(id,row/4),room=hash(id+col/3,row),pane=hash(id+col,row);
    float trim=1.82f*neon(fromtop,.0031f,aa)+.32f*neon(fabsf(fromtop-.025f),.0015f,aa);
    float aperture=sm(.18f,.26f,t)*sm(.84f,.77f,t)*sm(.10f,.26f,r)*sm(.98f,.86f,r);
    float sill=sm(.5f,.21f,t)*aperture;
    float louver=sm(.039f,.076f,fabsf(r-.56f));
    aperture*=louver*(.27f+.69f*sat(t*1.28f)+.84f*sill);
    float powerup=(.06f+.65f*room)*sm(.48f,.94f,.65f*room+.35f*group)*(.17f+1.53f*sq(pane));
    V c=mix(FOREGROUND,beam,pane)*(powerup*aperture);
    if(s->kind==STRIP) {
        float line=neon(bar(u,.071f),.002f,aa);
        c=c*.31f+beam*(line*(.2f+.52f*sq(hash(id,col)))+.093f*neon(bar(fromtop,.22f),.002f,aa));
        if (r>.34f && r<.62f && group>.58f && t<.84f) c+=beam*(.66f*sq(pane));
    } else if(s->kind==STACK || s->kind==POD) {
        float g=bar(fromtop,5.f*floorh);
        c+=beam*(.47f*neon(g,.003f,aa)+.085f*neon(bar(u,pitch*2.f),.001f,aa));
        if(s->kind==POD) c*=.42f;
    } else if(s->kind==SPINE) {
        *mirror=.04f;
        float streak=hash(id,(int)(u/.009f));
        float contact=bar(fromtop,.281f);
        float rail=halo(edge,.006f)+.82f*neon(fabsf(u-span*.5f),.002f,aa);
        c=beam*((.17f+streak*streak+.65f*halo(fromtop,.24f)+rail)*sm(.007f,.023f,contact)
                +.43f*neon(contact,.002f,aa));
    } else {
        c+=beam*(.13f*neon(bar(u,.14f),.0015f,aa)+.08f*neon(bar(fromtop,.19f),.001f,aa));
    }
    float inlay=phase(u/(pitch*7.f));
    int conduit=(int)(u/(pitch*7.f));
    float fed=hash(id,conduit+827);
    if(inlay<.13f && fed>.32f && span>.12f) {
        // Service channels with twin rails, individual pins and runs of data.
        float packet=hash(id+conduit,row*3+(int)(t*3.f));
        float lead=sm(.48f,.94f,hash(id+53*conduit,row/14));
        float wire=sm(.22f,.08f,fabsf(phase(inlay*18.f)-.5f));
        c=beam*(wire*(.12f+.86f*packet*lead)+.028f);
        *mirror*=.21f;
    } else {
        float mullion=neon(bar(u,pitch),.00076f,aa);
        float reveal=neon(bar(fromtop,floorh),.00068f,aa);
        c+=mix(beam,BLUE,.58f)*((.038f*mullion+.014f*reveal)*(.6f+room));
    }
    // Larger inset relay panels. Each bay has its own event density,
    // vertical routing and light level, above the finer floor structure.
    if(span>.14f && s->kind!=SPINE && s->kind!=POD) {
        int blocks=1+(int)(span/.176f);
        float vx=u*blocks/span,vy=yi/8.f;
        int bx=(int)vx, by=(int)vy;
        float ax=phase(vx),ay=phase(vy);
        float style=hash(id+bx*17,by*981);
        float margin=fminf(fminf(ax,1.f-ax)*span/blocks,fminf(ay,1.f-ay)*floorh*8.f);
        *mirror*=sm(.0015f,.006f,margin);
        c*=.34f+.8f*sm(.0021f,.009f,margin);
        c+=beam*(.041f*neon(fabsf(margin-.0047f),.0009f,aa));
        if(style>.68f && margin>.008f) {
            float seed=hash(id+bx,by*711);
            V ink=mix(beam,BRIGHT_CYAN,seed*.41f);
            float angle=hash(id+bx,by*713);
            float lead=sm(.016f,.005f,fabsf(margin-.010f));
            float value=hash(id+bx*331,(int)(vy*26));
            float pin=neon(bar(ay*floorh*8.f,floorh*.33f),.0013f,aa);
            float inner=neon(fabsf(margin-.011f),.0008f,aa);
            float signal=0;
            if(angle>.62f) {
                float stripe=sm(.014f,.001f,fabsf(ax-.16f))+.46f*sm(.027f,.008f,fabsf(ax-.21f));
                signal=stripe+pin*value*(ax>.31f && ax<.37f+.53f*value);
            } else if(angle>.28f) {
                int idx=(int)(ax*13.f);
                float m=hash(id+idx+by,bx);
                signal=neon(bar(u,span/(blocks*13)),.0012f,aa)*(ay>.075f && ay<.22f+.68f*m)*(.4f+.61f*value);
            } else {
                signal=sm(.064f,.028f,fabsf(ay-.164f))+.7f*pin*(ax<.29f && value>.15f)
                       +.3f*pin*sm(.95f,.65f,ax)*value;
            }
            c=c*(.13f+.39f*lead)+ink*((.031f+.86f*sq(seed))*(.22f*inner+signal));
            *mirror*=.37f;
        }
    }
    *mirror*=.56f+1.75f*hash(id+col/5,row/6);
    c+=beam*(trim*.72f+beamline*(.7f+.43f*group)+.37f*neon(fabsf(edge-.018f),.0015f,aa));
    return c*power;
}

// Accumulate in-scattering from the camera to the first surface. The
// boulevard lies on x=0 at y=1.1. Cross streets repeat every six blocks.
// Intersections brighten the wisps of mist pooled in the low spots.
static V air(V src,float distance,V d) {
    float y=d[1],u=d[0]*yaw_c+d[2]*yaw_s;
    float glow=halo(y-.007f,.055f);
    float plume=halo(u-.302f,.086f)*halo(y-.124f,.086f);
    float mist=halo(u-.027f,.186f)*halo(y-.016f,.061f);
    float west=halo(u+.098f,.061f)*halo(y-.029f,.084f);
    float east=halo(u-.502f,.127f)*halo(y-.057f,.061f);
    V sky=DARK_BACKGROUND+BLUE*(.093f*glow+.069f*mist+.014f*halo(y,.166f));
    sky+=CYAN*(.019f*mist+.033f*west)+GREEN*(.057f*plume)+BLUE*(.066f*east+.104f*west);
    sky*=mix(1.f,.36f,sm(.046f,.31f,y));
    if(!src[0] && !src[1] && !src[2]) src=sky;
    V fog={0};
    float tr=1.f;
    // Stratify the medium independently of the subpixel lattice.
    float f=phase((sample_id+.5f)*.61803399f);
    float dt=fminf(55.f,distance)/16.f;
    for(int k=0;k<16;k++) {
        float t=dt*(k+f);
        V p=eye+t*d;
        float upper=sm(8.4f,2.2f,p[1]),deep=sm(4.5f,.7f,p[1]);
        float drift=n2(.42f*p[0]+.17f*p[2],.31f*p[2]+p[1]*.72f);
        float bank=halo(t-17.f,3.2f)+.82f*halo(t-30.f,2.4f);
        float far=sm(21.f,50.f,t);
        float sigma=.005f+far*.062f+upper*(.002f+.034f*bank*drift)
                     +deep*(.014f+.077f*sq(drift));
        float tau=expf(-dt*sigma);
        V light=sky*(.17f+.78f*far)+BLUE*((.007f+.062f*bank)*upper);
        if(p[1]<6.1f) {
            float hall=halo(p[0],.97f)*halo(p[1]-1.06f,1.03f);
            float cross=halo(bar(p[2]-1.f,6.f),.65f)*halo(p[1]-.53f,1.16f);
            float station=halo(p[0]-4,.79f)*halo(p[2]-11.f,.92f);
            float pulse=.24f+1.01f*sq(n2(p[0]*.43f,p[2]*.83f));
            float interchange=hall*halo(bar(p[2]-1.f,6.f),1.09f);
            V street=BLUE*(.096f+.94f*cross)+CYAN*(hall*.98f)+GREEN*(.74f*station);
            street+=mix(BRIGHT_BLUE,CYAN,sm(-.52f,.52f,p[0]))*(2.48f*interchange);
            light+=street*(pulse*(.13f+deep)*sm(6.1f,4.4f,p[1]));
        }
        fog+=light*(tr*(1.f-tau));
        tr*=tau;
    }
    float beyond=expf(-.045f*fmaxf(distance-55.f,0.f));
    return fog+tr*mix(sky,src,beyond);
}

static V optics(V c,float x,float y,V d,float far) {
    float aa=pixel/sqrtf(samples)*.6f;
    for(int i=0;beams[(int)(x*512.f+512)][i];i++) {
        Beacon *l=&beacon[beams[(int)(x*512.f+512)][i]-1];
        if(l->d>far+.08f || y<l->y-.006f) continue;
        float u=x-l->x,w=y-l->y;
        float radial=halo(u,l->width*.36f)*sm(l->width*4.f,0.f,fabsf(u));
        float reach=l->watt>1.f?.35f:.053f+.187f*hash((int)(l-beacon),351);
        float pillar=(radial*.026f+neon(fabsf(u),.00022f,aa)*.17f)*sm(-.003f,.004f,w)*sm(reach,0.f,w);
        float point=halo(u,.0011f)*halo(w,.0011f)*sm(.006f,0.f,fabsf(w));
        float scatter=.081f*halo(u,.009f)*halo(w,.019f)*sm(-.006f,.0001f,w)*sm(.006f+4.f*l->width,0.f,fabsf(u));
        c+=l->tone*(l->watt*expf(-.031f*l->d)*(pillar*sm(.49f,.355f,y)+point*2.f+scatter));
    }
    // Segmented luminous annuli at two heights on the exchange.
    if(x>.11f && x<.59f && y>.23f && y<.44f) for(int i=0;i<2;i++) {
        float t=((i?6.11f:5.61f)-eye[1])/d[1];
        if(t>far) continue;
        V p=eye+d*t-v(4,0,11);
        float r=sqrtf(sq(p[0])+sq(p[2]));
        float base=i?.76f:1.41f,width=aa*t*(1.f+fabsf(p[2])/r*.75f/d[1]);
        float k=r-base;
        if(fabsf(k)>.32f) continue;
        float a=atan2f(p[2],p[0])/TAU+.5f;
        float module=phase(a*16.f);
        float ring=neon(fabsf(k),.012f,width)*(.35f+.92f*(module>.12f));
        ring+=neon(fabsf(k+.11f),.006f,width)*.7f+neon(fabsf(k-.07f),.003f,width);
        if(module>.27f && module<.91f)
            ring+=neon(fabsf(k+.049f),.032f,width)*(.4f+.43f*(phase(a*256.f)>.73f));
        float tick=neon(bar(a,1.f/96.f)*TAU*r,.0037f,width*.61f);
        ring+=tick*neon(fabsf(k-.034f),.021f,width);
        float phase_dist=phase(a*5.f+.39f*i);
        float pulse=neon(fabsf(k-.001f),.019f,width)*sm(.086f,0.f,phase_dist);
        c+=(i?BRIGHT_BLUE:CYAN)*(ring*(i?.9f:1.85f)+.087f*halo(k,.034f));
        c+=BRIGHT_CYAN*(pulse*3.25f);
    }
    return c;
}

// Cosine-weighted hemisphere for deterministic near-field sky coverage.
static V sky_ray(V n,float f,float g) {
    float angle=TAU*g;
    V tx=n[1]!=0.f?v(1,0,0):v(0,1,0),ty=cross(n,tx);
    return (tx*cosf(angle)+ty*sinf(angle))*sqrtf(f)+n*sqrtf(1.f-f);
}

static V scene(float x,float y) {
    V d=norm(v(x*yaw_c-lens*yaw_s,y-shift,x*yaw_s+lens*yaw_c));
    Hit h=trace(eye,d,d[1]<0?-eye[1]/d[1]:130.f);
    V c={0};
    if(h.s) {
        V p=eye+d*h.d,n=h.normal,offset=p+n*.0004f;
        float nd=-dot(n,d),mirror;
        float aa=(pixel*.52f/sqrtf(samples))*h.d/fmaxf(nd,.085f);
        c=facade(h.s,p,n,aa,&mirror);
        V source=norm(v(-.87f,.89f,-.14f));
        float f=(sample_id+.5f)/samples,g=phase((sample_id+.5f)*.61803399f);
        V light=norm(source+v(.58f*(f-.5f),0,.58f*(g-.5f)));
        float diff=sat(dot(light,n));
        float shade=diff && !trace(offset,light,7.f).s ? diff : 0;
        float occ=sm(.05f,4.6f,p[1]);
        float opening=1.f;
        if(h.d<16.f) {
            V toward=sky_ray(n,f,g);
            Hit bounce=trace(offset,toward,1.06f);
            opening=sm(.009f,1.06f,bounce.d)*sm(-.11f,.36f,toward[1]);
            if(bounce.s) {
                float unused;
                V glow=facade(bounce.s,offset+toward*bounce.d,bounce.normal,.021f,&unused);
                c+=glow*(.023f*halo(bounce.d,.33f));
            }
        }
        c+=BACKGROUND*(.22f+.72f*occ*opening)+BLUE*(.021f*shade+.0094f*occ*opening);
        c*=.78f+.22f*occ;
        if(h.d<24.f && mirror>0.f) {
            V rd=refl(d,n);
            Hit b=trace(offset,rd,12.f);
            V reflected=BLUE*(.035f*sm(-.4f,.87f,rd[1]));
            if(b.s) {
                float m;
                reflected=facade(b.s,offset+rd*b.d,b.normal,aa+.006f*b.d,&m);
                reflected*=expf(-.15f*b.d);
            }
            float fresnel=.045f+.955f*sq(sq(1.f-nd))*(1.f-nd);
            c+=reflected*((mirror+fresnel*.76f)*sm(24.f,10.f,h.d));
        }
    } else if(d[1]<0.f) c=BACKGROUND;
    V result=air(c,h.d,d);
    if(!h.s && d[1]>0) {
        for(int i=0;i<2;i++) {
            float grid=25+i*46;
            float u=x*grid+17*i,w=y*grid;
            int ix=floorf(u),iy=floorf(w);
            float energy=hash(ix,iy);
            if(energy<.70f) continue;
            float d2=sq(phase(u)-hash(ix,iy+37)*.88f-.06f)+sq(phase(w)-hash(ix,iy-302)*.88f-.06f);
            float size=sq((.00021f+.0003f*hash(ix+49,iy))/(i+1));
            float aa=size+.15f*sq(pixel);
            result+=mix(BLUE,CYAN,energy)*(.63f*energy*size/aa*expf(-d2/(aa*grid*grid)));
        }
    }
    return optics(result,x,y,d,h.d);
}
