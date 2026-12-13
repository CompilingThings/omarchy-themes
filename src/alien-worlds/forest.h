// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The lamps of the floodplain. A second perspective projection from below the
// water lets us see the same geometry reflected, including the smallest leaves.
enum { SOIL, TRUNK, PILEUS, GILLS, FIN, DEW, LEAF, FROND };
enum { NX = 900, NY = 680, SCALE = 500 };
static const float eye = 1.52f, horizon = -.155f;
typedef struct {
    V p, n;
    float x, y[2], iz, u, t;
} Vertex;
typedef struct {
    unsigned a, b, c;
    int mat, plant;
} Face;
typedef struct {
    V base, light;
    float r, h, seed, intensity;
} Plant;
static Plant clump[2000];
static int plants;
static Vertex *verts;
static Face *faces;
static int nv, nf, vcap, fcap;
static unsigned *bins[2], offsets[2][NX*NY+1];
static float rnd(void) {
    static int index;
    return hash(302,++index);
}
static int vert(V p, V normal, float u, float t) {
    if (nv >= vcap) {
        vcap = vcap ? 2*vcap : 1024;
        verts = realloc(verts, vcap*sizeof *verts);
        if (!verts) abort();
    }
    float iz = 1.f / fmaxf(.25f,p[2]);
    verts[nv]=(Vertex){p,normal,p[0]*iz,{horizon+(p[1]-eye)*iz,horizon-(p[1]+eye)*iz},iz,u,t};
    return nv++;
}
static void tri(int a, int b, int c, int mat, int plant) {
    if (nf >= fcap) {
        fcap = fcap ? 2*fcap : 1024;
        faces = realloc(faces,fcap*sizeof *faces);
        if (!faces) abort();
    }
    faces[nf++]=(Face){a,b,c,mat,plant};
}
static void strip(int offset, int steps, int rows, int mat, int plant) {
    for(int j=0;j<rows;j++) for(int i=0;i<steps;i++) {
        int a=offset+(steps+1)*j+i,b=a+steps+1;
        tri(a,b,a+1,mat,plant);
        tri(b,b+1,a+1,mat,plant);
    }
}
// Map each screen cell to a compact list of faces for exact subpixel tests.
static void index_faces(int side) {
    unsigned *o=offsets[side];
    for(int pass=0;pass<2;pass++) {
        for(int i=0;i<nf;i++) {
            Face f=faces[i];
            Vertex *a=verts+f.a,*b=verts+f.b,*c=verts+f.c;
            float x1=fminf(a->x,fminf(b->x,c->x)),x2=fmaxf(a->x,fmaxf(b->x,c->x));
            float y1=fminf(a->y[side],fminf(b->y[side],c->y[side]));
            float y2=fmaxf(a->y[side],fmaxf(b->y[side],c->y[side]));
            if(side && (y1>horizon || y2<-.68f)) continue;
            int left=fmaxf(0,(x1+.9f)*SCALE),right=fminf(NX-1,(x2+.9f)*SCALE);
            int lo=fmaxf(0,(y1+.68f)*SCALE),hi=fminf(NY-1,(y2+.68f)*SCALE);
            for(int y=lo;y<=hi;y++) for(int x=left;x<=right;x++) {
                int k=NX*y+x;
                if(!pass) o[k]++;
                else bins[side][--o[k]]=i;
            }
        }
        if(!pass) {
            for(int j=1;j<=NX*NY;j++) o[j]+=o[j-1];
            bins[side]=malloc(o[NX*NY]*sizeof(unsigned));
            if(!bins[side]) abort();
        }
    }
}
static int trace(float x,float y,int side,Vertex *out) {
    int tx=(x+.9f)*SCALE,ty=(y+.68f)*SCALE;
    if(tx<0 || tx>=NX || ty<0 || ty>=NY) return -1;
    int k=tx+ty*NX,hit=-1;
    float z=0, wb=0, wc=0;
    for(unsigned i=offsets[side][k];i<offsets[side][k+1];i++) {
        int j=bins[side][i];
        Face f=faces[j];
        Vertex *a=verts+f.a,*b=verts+f.b,*c=verts+f.c;
        float dx=x-a->x,dy=y-a->y[side];
        float bx=b->x-a->x,by=b->y[side]-a->y[side];
        float cx=c->x-a->x,cy=c->y[side]-a->y[side];
        float d=bx*cy-by*cx;
        if(fabsf(d)<1e-16f) continue;
        float s=(dx*cy-dy*cx)/d, t=(bx*dy-by*dx)/d;
        if(s<0 || t<0 || s+t>1) continue;
        float iz=a->iz*(1-s-t)+b->iz*s+c->iz*t;
        if(iz<=z || (side && y>horizon-eye*iz)) continue;
        z=iz; wb=s*b->iz/iz; wc=t*c->iz/iz; hit=j;
    }
    if(hit<0) return -1;
    Face f=faces[hit];
    Vertex *a=verts+f.a,*b=verts+f.b,*c=verts+f.c;
    float wa=1-wb-wc;
    out->p=a->p*wa+b->p*wb+c->p*wc;
    out->n=norm(a->n*wa+b->n*wb+c->n*wc);
    out->u=a->u*wa+b->u*wb+c->u*wc;
    out->t=a->t*wa+b->t*wb+c->t*wc;
    return hit;
}
static float bank(float x,float z) {
    float stream=1.25f*sinf(z*.36f-.4f)+.5f;
    float d=fabsf(x-stream);
    float rise=sm(.8f,7.f,d);
    return -.35f-.21f*sm(3.55f,2.2f,z)*sm(-1.2f,-2.4f,x)+sm(.2f,4.f,d)*.64f+rise*(.15f+1.65f*n2(x*.27f,z*.21f))
        +(.4f+.5f*rise)*(fbm(1.25f*x,1.25f*z,6)-.5f);
}
static void ground(void) {
    int n=638,m=683,start=nv;
    for(int j=0;j<=m;j++) for(int i=0;i<=n;i++) {
        float z=1.8f*expf(3.81f*j/m),x=(2.f*i/n-1.f)*z;
        float h=bank(x,z),e=z*.004f;
        V normal=norm(v(bank(x-e,z)-bank(x+e,z),2*e,bank(x,z-e)-bank(x,z+e)));
        vert(v(x,h,z),normal,0,0);
    }
    strip(start,n,m,SOIL,0);
}
// Each cap has its own tilt, dents, flutes and curled lip. Preserve their
// angular parameter down the underside for the smaller branching gills.
static V hat(Plant g,float a,float t,int side) {
    float s=g.seed,ca=cosf(a),sa=sinf(a);
    float r=t*(1+.042f*sinf(3*a+s)+.027f*cosf(5*a-3*s)
                +.018f*sinf(9*a+s)+.006f*sinf(16*a+2*s));
    float droop=.11f*ca*sinf(s)+(.112f+.11f*cosf(8*s))*sa+.04f*sinf(3*a+s)
                +.016f*sinf(7*a+2*s)+.014f*sinf(14*a+s)+.004f*cosf(35*a+7*s);
    float h=side ? .124f*(1-t*t)-.082f*sinf(PI*t) :
        (.398f+.125f*sinf(s*3.f))*(1-t*t)+.095f*sq(1-t)+.055f*sqrtf(fmaxf(0,1-t*t));
    float lip=.005f*sinf(29*a+s)+.0022f*sinf(53*a-6*s)+.0015f*cosf(83*a+s);
    r+=sm(.81f,1,t)*lip;
    h+=droop*r+lip*sm(.86f,1,t);
    h+=.0025f*sinf(119*a+7*t+2*s)*sm(.68f,.98f,t);
    // The gill tissue rises to meet the swollen head of the stalk.
    if(side) h+=.048f*sm(.46f,.15f,t)-.023f*sinf(PI*t);
    return g.base+v(0,g.h,0)+v(r*ca,h,r*sa)*g.r;
}
static V shaft(Plant g,float t,float a) {
    float s=g.seed;
    float sway=.38f*sinf(s)*sinf(PI*t)+.2f*cosf(4*s)*sq(1-t);
    float lean=.2f*cosf(3*s)*sinf(PI*t);
    float w=.105f+.024f*cosf(t*TAU)+.13f*expf(-8*t)+.129f*expf(27*(t-1));
    w*=1+.075f*sinf(4*a+5*t+s)+.04f*sinf(11*a-8*t+s)
        +.54f*expf(-9*t)*cosf(7*a+3*t+s);
    V p=g.base+v(sway+w*cosf(a),0,lean+w*sinf(a))*g.r+v(0,t*(g.h+.16f*g.r)-.04f*g.r,0);
    float blend=sm(.89f,1,t);
    if(blend>0) {
        float underside=hat(g,a,w,1)[1]-g.base[1]-g.h;
        p[1]+=blend*(underside-.074f*g.r);
    }
    return p;
}
static void mushroom(float x,float z,float h,float r,float s,float warm,float power) {
    V lamp=mix(BLUE*.85f+CYAN*.22f,RED*.46f+ORANGE*.63f,warm);
    int id=plants++;
    int q=(id<4||r/z>.16f)?8:r/z>.065f?4:r/z>.025f?2:1;
    // Give young caps enough lateral room to open.
    if(r<.5f) for(int j=0;j<id;j++) {
        Plant b=clump[j];
        if(b.r>.5f) continue;
        float dx=x-b.base[0],dz=z-b.base[2];
        float d=sqrtf(dx*dx+dz*dz);
        if(d<r+b.r) {
            float k=(r+b.r-d)/fmaxf(.001f,d);
            if(bank(x+k*dx,z+k*dz)>.01f) {
                x+=k*dx;
                z+=k*dz;
            }
        }
    }
    Plant g={v(x,bank(x,z)-.04f*r,z),lamp,r,h,s,power};
    clump[id]=g;
    int n=q*16,m=q*10,start=nv;
    for(int j=0;j<=m;j++) for(int i=0;i<=n;i++) {
        float a=TAU*i/n,t=(float)j/m;
        V p=shaft(g,t,a);
        if(j==0) p[1]=fminf(p[1],bank(p[0],p[2])-.08f);
        V du=shaft(g,t,a+.01f)-shaft(g,t,a-.01f);
        V dt=shaft(g,t+.001f,a)-shaft(g,t-.001f,a);
        vert(p,norm(cross(dt,du)),a,t);
    }
    strip(start,n,m,TRUNK,id);
    n=q*54; m=q*6+3;
    for(int side=0;side<2;side++) {
        start=nv;
        for(int j=0;j<=m;j++) for(int i=0;i<=n;i++) {
            float a=TAU*i/n,t=sinf((.5f*PI*j)/m);
            V p=hat(g,a,t,side);
            V du=hat(g,a+.001f,t,side)-hat(g,a-.001f,t,side);
            V dt=hat(g,a,fminf(1,t+.001f),side)-hat(g,a,t-.001f,side);
            V normal=(j==0?v(0,1,0):norm(cross(du,dt)))*(side?-1.f:1.f);
            vert(p,normal,a,t);
        }
        strip(start,n,m,side?GILLS:PILEUS,id);
    }
    if(q<2) return;
    // The largest lamellae protrude below the hymenium, tapering at both
    // ends. Use two faces and a narrow edge so they cast real silhouettes.
    if (q>=4) {
        int count=q==8?94:47;
        int steps=4*q;
        for(int k=0;k<count;k++) {
            start=nv;
            float a=TAU*k/count, b=hash(k,id);
            float begin=.156f+.13f*b+((k&1) ? .22f : 0);
            for(int j=0;j<=steps;j++) {
                float f=(float)j/steps;
                float t=mix(begin,.933f+.047f*b,f);
                float angle=a+.024f*sinf(9*a-4*t)+.014f*sinf(6*t+g.seed)+.008f*b*sinf(9*t+21*a);
                float length=(.013f+.026f*b)*sinf(PI*f)*(.87f+.13f*sinf(13*t+a));
                V p=hat(g,angle,t,1);
                V radial=v(-sinf(angle),0,cosf(angle));
                V d=radial*(g.r*(.003f+.002f*f));
                V tip=p-v(0,g.r*length,0)+d*sinf(17*a+3*t);
                vert(p-d+v(0,.004f*g.r,0),-radial,-1,f);
                vert(tip-d*.13f,v(0,-1,0),-.09f,f);
                vert(tip+d*.13f,v(0,-1,0),.09f,f);
                vert(p+d+v(0,.004f*g.r,0),radial,1,f);
            }
            strip(start,3,steps,FIN,id);
        }
    }
    // Beads held by surface tension along the scalloped overhang.
    // Vary the wetness by sector. Most of the rim stays completely bare.
    for(int j=0;j<q*5;j++) {
        float a=TAU*rnd(), wet=sq(rnd());
        int group=1+3*rnd();
        for(int k=0;k<group;k++) {
            float b=a+.021f*k, u=rnd(), size=rnd(), stretch=rnd();
            if(wet<.28f || q<4 || size<.31f) continue;
            V root=hat(g,b,.969f+.028f*u,1);
            float radius=g.r*(.0024f+.0065f*size*wet);
            start=nv;
            for(int j=0;j<=8;j++) {
                float t=PI*j/8;
                for(int i=0;i<=12;i++) {
                    float phi=TAU*i/12;
                    V n=v(sinf(t)*cosf(phi),cosf(t),sinf(t)*sinf(phi));
                    V p=root+(n-v(0,.47f,0))*v(1,1+.54f*stretch,1)*radius;
                    vert(p,n,phi,cosf(t));
                }
            }
            strip(start,12,8,DEW,id);
        }
    }
}
// Tapered blades and the occasional curled frond break up the riverbanks.
static void reeds(void) {
    for(int i=0;i<4400;i++) {
        float z=3.6f+14*sq(rnd()),x=(2*rnd()-1)*z,h=bank(x,z);
        if(h<0 || (h>.18f && n2(x*1.5f,z*1.5f)<.25f)) continue;
        float scale=(.12f+.42f*sq(rnd()))*(1+.6f*n2(x*3,z*3));
        V root=v(x,h-.052f,z);
        for(int j=0;j<plants;j++) {
            Plant g=clump[j];
            if(g.r<.5f && len(root-g.base)<1.54f*g.r)
                scale=fminf(scale,g.h*.61f);
        }
        for(int j=0;j<7;j++) {
            int start=nv;
            float b=rnd()*TAU;
            float size=scale*(.6f+.5f*rnd());
            V slope=v(cosf(b),0,sinf(b)), across=v(-sinf(b),0,cosf(b));
            float droop=rnd();
            V normal=norm(v(-cosf(b),.13f,-sinf(b)));
            for(int k=0;k<=6;k++) {
                float t=k/6.f;
                V p=root+(slope*(droop*(.1f+t*t))+v(0,t-droop*.65f*t*t,0))*size;
                V width=across*(.04f*size*(1-t*t));
                V n=norm(normal+v(0,2*droop*t,0));
                vert(p-width,n-across*.47f,0,t);
                vert(p+n*len(width)*.32f,n,.5f,t);
                vert(p+width,n+across*.47f,1,t);
            }
            strip(start,2,6,LEAF,0);
        }
    }
}
// A curving midrib and two staggered ranks of leaflets per frond.
static void ferns(void) {
    for(int i=0;i<243;i++) {
        float z=4.1f+10*sq(rnd()),x=(2*rnd()-1)*z;
        if(i>=230) {
            z=2.18f+.155f*(i-230);
            x=(-.89f+.27f*hash(3045,i))*z;
        }
        float h=bank(x,z);
        if(h<.06f) continue;
        float scale=i<230?.27f+.71f*rnd():.52f+.34f*rnd();
        for(int j=0;j<4;j++) {
            float a=rnd()*TAU,r=scale*(.59f+.63f*rnd());
            V dir=v(cosf(a),0,sinf(a)),across=v(-sinf(a),0,cosf(a));
            V up=v(0,1,0);
            V p=v(x,h-.07f,z);
            float angle=.6f+.94f*rnd();
            for(int k=0;k<25;k++) {
                float t=k/24.f;
                V tangent=up*cosf(angle)+dir*sinf(angle);
                V normal=up*sinf(angle)-dir*cosf(angle);
                V q=p+tangent*(r*.049f);
                float w=r*(.007f-.005f*t);
                int start=nv;
                vert(p-across*w,normal,0,t);
                vert(p+across*w,normal,1,t);
                vert(q-across*w,normal,0,t);
                vert(q+across*w,normal,1,t);
                strip(start,1,1,LEAF,0);
                if(k>3) for(int d=-1;d<=1;d+=2) {
                    float length=r*(.028f+.157f*sinf(PI*(t-.06f)));
                    V curl=across*((float)d)+tangent*(.42f+.42f*t);
                    V root=p+(q-p)*(.38f+d*.3f);
                    int first=nv;
                    for(int m=0;m<=6;m++) {
                        float u=m/6.f;
                        V center=root+(curl*u+normal*(.29f*u*u-.077f*u))*length;
                        float width=length*(.026f*(1-u)+.114f*sinf(PI*u));
                        V n=norm(normal-curl*(.41f*u)+tangent*(.24f*u));
                        vert(center-tangent*width,n-tangent*.52f,0,u);
                        vert(center+n*(.31f*width),n,.5f,u);
                        vert(center+tangent*width,n+tangent*.52f,1,u);
                    }
                    strip(first,2,6,FROND,0);
                }
                p=q; angle+=.029f+.02f*t;
            }
        }
    }
}
// Cache the small caps' contribution to the light at ground level.
static V pools[320][480];
static void glow_pool(Plant g) {
    float x=(g.base[0]+12)*20, z=(g.base[2]-3)*20,r=g.r*20;
    for(int j=fmaxf(0,z-6*r);j<320&&j<z+6*r;j++) {
        for(int i=fmaxf(0,x-6*r);i<480&&i<x+6*r;i++) {
            float d=(sq(x-i)+sq(z-j))/sq(r);
            pools[j][i]+=linear(g.light)*(.19f*sq(g.intensity)*expf(-.29f*d));
        }
    }
}
static V undergrowth(V p) {
    float x=(p[0]+12)*20,z=(p[2]-3)*20;
    if(x<0 || x>=479 || z<0 || z>=319) return v(0,0,0);
    int i=x,j=z;
    return mix(mix(pools[j][i],pools[j][i+1],x-i),
               mix(pools[j+1][i],pools[j+1][i+1],x-i),z-j);
}
static void setup(void) {
    ground();
    mushroom(-4.15f,10,4.56f,2.7f,3.3f,.97f,1);
    mushroom(6.5f,12.6f,4.75f,2.52f,2.55f,.04f,1);
    mushroom(-4.93f,6.1f,1.9f,.89f,1.32f,.23f,.82f);
    mushroom(5.12f,6.75f,1.94f,1.06f,5.04f,.89f,.91f);
    mushroom(-4.55f,14.6f,3.1f,1.53f,1.17f,.26f,.87f);
    mushroom(3.26f,11,1.86f,1.03f,6.3f,.69f,.84f);
    mushroom(13.19f,12.4f,5.65f,2.88f,4.f,.34f,.67f);
    mushroom(-16.82f,18.5f,6.f,3.8f,.38f,.58f,.73f);
    for(int i=0;i<100;i++) {
        float z=17+62*rnd(),x=(rnd()*2-1)*z;
        if(fabsf(x/z-.052f)<.10f && z<43) continue;
        float r=1.3f+3*rnd();
        float power=.52f+.3f*rnd(),warm=sq(rnd()),phase=TAU*rnd();
        float height=r*(1.7f+1.6f*rnd());
        float gap=sm(.44f,.12f,fabsf(x/z+.41f));
        mushroom(x,z,height*(1-.46f*gap),r,phase,warm,power);
    }
    for(int i=0;i<135;i++) {
        float z=4.2f+16*sq(rnd()),x=(rnd()*2-1)*z;
        if(bank(x,z)<.04f) continue;
        float r=.04f+.26f*sq(rnd()),heat=rnd();
        for(int k=0;k<3;k++) {
            float radius=r*(1-.27f*k);
            float power=.63f+.44f*rnd(),phase=TAU*rnd(),height=(1.77f+rnd())*radius;
            mushroom(x,z,height,radius,phase,heat,power);
            glow_pool(clump[plants-1]);
            x+=radius*(1.3f+rnd()*.9f);
            z+=radius*(rnd()-.5f);
            if(bank(x,z)<0) break;
        }
    }
    reeds();
    ferns();
    index_faces(0);
    index_faces(1);
}
static V material(Vertex s,Face f,V view) {
    V p=s.p,N=s.n;
    Plant g=clump[f.plant];
    V light=g.light*g.intensity;
    float u=s.u,t=s.t;
    float facing=sat(fabsf(dot(N,view)));
    float rim=sq(1-facing);
    float w=fbm3(p*(4/g.r),5);
    if(f.mat==FIN) {
        float fold=1.f-sat(fabsf(u));
        float glow=sm(0,.28f,t)*sm(1,.72f,t);
        float vein=.42f+.42f*w+.17f*n3(p*(142.f/g.r))+.052f*sinf(39*t+21*w);
        V c=light*vein*(.52f+.46f*glow+.26f*fold);
        return display(linear(c)+linear(BRIGHT_MAGENTA)*(.14f*sq(fold)*glow));
    }
    if(f.mat==GILLS) {
        // Long lamellae grow from the stem. Shorter ones interleave as the
        // caps open, splitting at different radii. The deep folds absorb light.
        V local=(p-g.base)/g.r;
        float fleck=fbm3(local*81.f,3)-.5f;
        float drift=3.2f*n3(local*3.f)+.55f*sinf(13*u+14*t)+3*t+.43f*fleck;
        float phase=47*u+drift+1.32f*sinf(8*u+4*t+g.seed);
        float fork=sm(.31f,.74f,t+.21f*sinf(27*u+7*t));
        float ribs=cosf(phase);
        float split=cosf(phase*2+.87f*sinf(17*u+15*t));
        float micro=cosf(phase*4+.87f*sinf(28*t+18*u));
        float rib=.48f+.27f*ribs+.18f*split+fork*(.07f*micro-.13f*ribs+.104f*split)+.14f*fleck;
        float thin=sm(.19f,.40f,t)*(.32f+.33f*w+.77f*sm(1,.43f,t));
        float edge=sm(.85f,1,t);
        float rimlight=sm(.947f,1,t)*(.73f+.19f*micro);
        float pores=sm(.69f,.89f,n3(local*142.f));
        float scatter=sm(.41f,.19f,t)*(.26f+.41f*rib);
        V phosphor=light*(.14f+thin*(.24f+.91f*rib)+.22f*edge+scatter);
        V hot=linear(BRIGHT_MAGENTA)*(.26f*sq(sq(rib))*thin+.16f*sq(rimlight)+.29f*pores*edge);
        return display(linear(phosphor)+hot+linear(SELECTION)*.067f);
    }
    if(f.mat==PILEUS) {
        V local=(p-g.base)/g.r;
        float skin=fbm3(local*117.f,3);
        float pores=.71f*fbm3(local*24.f,4)+.29f*skin;
        float texel=sm(.013f,.001f,pixel*s.p[2]/g.r);
        float specks=sm(.79f,.92f,n3(local*42.f))*texel;
        float spots=sm(.68f,.81f,n3(local*9.f)+.16f*(pores-.5f));
        float lines=sinf(136*u+.68f*sinf(18*u)+w*6);
        float edge=sm(.65f,1,t);
        V key=norm(v(.5f,1,-.25f));
        float sheen=powf(sat(dot(refl(view,N),key)),12);
        float veins=.102f*lines+.38f*pores+.071f*sinf(276*u+23*w+3*pores);
        veins+=.14f*(skin-.5f)+.045f*sinf(601*u+19*pores+4*skin);
        float beads=sm(.69f,.88f,skin)*sm(.39f,.74f,pores);
        V top=SELECTION*(.19f+.4f*w)+BLUE*(rim*.22f+sheen*.13f);
        top+=light*(.035f+edge*(.21f+veins)+.53f*spots+.8f*specks);
        top+=BRIGHT_CYAN*(.27f*specks+.14f*spots+.44f*beads);
        float gloss=powf(sat(dot(refl(view,N),norm(v(-.44f,.72f,.21f)))),33);
        V shine=mix(BRIGHT_BLUE,FOREGROUND,sm(0,.8f,-p[0]))*(.037f+.23f*gloss);
        top=display(linear(top)+linear(shine)*(.35f+.72f*pores));
        float small=sm(.75f,.11f,g.r);
        top+=light*small*(.28f+.3f*pores+.21f*rim);
        return top+light*(.39f*sm(.986f,1,t));
    }
    if(f.mat==TRUNK) {
        float twist=7*t+3*w+1.5f*(fbm3(p*(28/g.r),4)-.5f)+.56f*sinf(21*u+8*w);
        float veins=cosf(38*u+twist+1.2f*sinf(9*u+twist));
        float threads=sinf(114*u+twist*2+1.1f*sinf(67*u+twist));
        float strand=.48f+.13f*veins+.11f*threads+.41f*w+.051f*sinf(141*u+12*twist);
        float lit=.32f+.58f*sat(N[1]+.2f)+.46f*rim+.16f*sm(.91f,.97f,t);
        float collar=sm(.76f,.98f,t);
        float amp=sm(.03f,.24f,t)*(.32f+1.29f*t*t*t);
        amp*=1.f+.19f*collar+.33f*collar*(w-.5f)-.14f*sm(.95f,1,t);
        return BACKGROUND+light*(amp*strand*lit)+display(undergrowth(p))*(.16f*strand*sm(.81f,.33f,t))+BLUE*(.07f*w+.15f*rim)*sm(0,.33f,t)+FOREGROUND*(.08f*t*t+.043f*sat(-N[0])*sm(0,.24f,t));
    }
    if(f.mat==DEW) {
        V reflDir=refl(view,N);
        float gloss=powf(sat(dot(reflDir,norm(v(.25f,.6f,-1)))),27);
        return display(linear(light)*(.09f+rim*.91f+.54f*sq(sat(-t)))+linear(BRIGHT_CYAN)*(1.6f*gloss));
    }

    V flux=linear(SELECTION)*.13f+undergrowth(p);
    float ao=1;
    V wax=v(0,0,0);
    for(int j=0;j<8;j++) {
        Plant b=clump[j];
        V d=b.base-p;
        float radius=dot(d,d)/sq(b.r);
        ao*=.34f+.66f*sm(.02f,.59f,radius);
        d[1]+=b.h;
        float dist2=dot(d,d)/sq(b.r);
        float spread=1.f/(1.f+dist2);
        float facingLight=dot(norm(d),N);
        float front=sat(.23f+.77f*facingLight);
        float through=sat(.16f-.64f*facingLight);
        float sheen=sat(dot(norm(d),refl(view,N)));
        V irradiance=linear(b.light)*(spread*sq(b.intensity));
        flux+=irradiance*(.21f+front+.48f*through);
        wax+=irradiance*(powf(sheen,14)*.24f+.035f*rim);
    }
    if(f.mat==FROND || f.mat==LEAF) {
        float blade=2*u-1;
        float vein=sm(.17f,.021f,fabsf(blade));
        float spore=(f.mat==FROND)?sm(.21f,.045f,fabsf(fabsf(blade)-.42f))*
            sm(.49f,.92f,sinf(43*t+3*w))*sm(.22f,.54f,w):0;
        float edge=sm(.78f,1,fabsf(blade));
        float ribs=sinf(55*t-3.1f*fabsf(blade)+w*3);
        float green=(f.mat==FROND ? .37f+.28f*t+.065f*ribs : .073f+.57f*t*t);
        float pigment=green*(.5f+.69f*w)+.17f*vein+.17f*edge*t;
        V c=flux*sq(pigment)+wax*(green*.87f+.06f*vein);
        c+=linear(CYAN)*(.003f+.011f*vein+.016f*edge+.014f*sq(t));
        c+=linear(mix(BRIGHT_BLUE,FOREGROUND,w))*(.117f*spore*sm(.23f,.62f,w+.18f*t)+.0051f*rim+.002f*sm(.1f,.62f,t));
        return display(c*ao+linear(BACKGROUND)*.39f);
    }
    float ferns=fbm(p[0]*26,p[2]*26,5);
    float lichen=sm(.54f,.70f,w+.21f*(ferns-.5f));
    return display(linear(BACKGROUND)*.54f+flux*(ao*sq(.16f+.31f*ferns+.16f*lichen)));
}
static V atmosphere(float x,float y,float z,V c) {
    float f=fbm(x*5+z*.002f,y*13,6);
    float shafts=fbm(25*x-13*y,.9f*y,4);
    float near=sm(.17f,-.14f,y+.18f*(f-.5f));
    float opacity=1-expf(-fmaxf(0,z-5)*(.024f+near*.029f)*(.54f+1.04f*f));
    float center=expf(-sq((x-.055f-y*.35f)/.5f));
    V fog=SELECTION*.62f+BLUE*(.57f*f*near+.15f*center*shafts*near)
         +CYAN*((.1f+.27f*shafts)*center*near);
    return mix(c,fog,opacity);
}
static V lights(float x,float y,float z,int side) {
    V c=v(0,0,0);
    for(int i=0;i<8;i++) {
        Plant g=clump[i];
        float lz=g.base[2];
        if(z<lz-2*g.r) continue;
        float dx=(x*lz-g.base[0])/g.r;
        float dy=((y-horizon)*lz+eye-(side?-1:1)*(g.base[1]+g.h))/g.r;
        float d=sq(dx)+sq(dy*2);
        float occ=sm(lz-1.48f*g.r,lz,z);
        float bloom=(.105f*expf(-.36f*d)+.205f*expf(-1.35f*d))*occ;
        c+=g.light*(bloom*g.intensity);
    }
    return c;
}
// Suspended spores. Use separate depth slices so that trunks block those
// behind them and small motes drift in the space between eye and canopy.
static V spores(float x,float y,float depth) {
    V c=v(0,0,0);
    for(int i=0;i<4;i++) {
        float a=17.f+8*i;
        float u=x*a+43*i,w=y*a+27*i;
        // Include the neighbouring cells so a halo can cross a cell boundary.
        int ix=floorf(u), iy=floorf(w);
        for (int k=ix-1;k<=ix+1;k++) for (int l=iy-1;l<=iy+1;l++) {
            float h=hash(k+33,l);
            if(h<.69f) continue;
            float z=.9f+(i+hash(k,l+71))*4.f;
            if(z>depth) continue;
            float b=hash(k-23,l+1);
            float dx=u-k-.2f-.6f*hash(k,l);
            float dy=w-l-.2f-.6f*hash(k-9,l+8);
            float r=(.00085f+.00198f*sq(b))/(1.f+.67f*i);
            float area=sq(r)+.17f*sq(pixel);
            float d=(sq(dx)+sq(dy))/(sq(a)*area);
            float alpha=sm(.5f,.1f,y)*(.26f+.83f*sq(b))*sq(r)/area;
            if(d<240) c+=mix(BRIGHT_BLUE,FOREGROUND,hash(k-76,l))*
                (alpha*(expf(-d)+.17f*expf(-.07f*d)+.064f*expf(-.017f*d)));
        }
    }
    return c;
}
static V scene(float x,float y) {
    Vertex s;
    int hit=trace(x,y,0,&s);
    float depth=hit<0?120:s.p[2];
    V c;
    if(y<horizon && depth*(horizon-y)>eye) {
        depth=eye/(horizon-y);
        float px=x*depth,pz=depth;
        float wave=fbm(px*2.5f,pz*13.f,4)-.5f;
        float swell=fbm(px*.65f,pz*5,4)-.5f;
        float riffle=.013f*sinf(38*pz+17*px+5*swell)+.0038f*cosf(89*pz-28*px+6*wave);
        float rx=x+.026f*wave+riffle*.46f,ry=y+(.11f*wave+.18f*swell+riffle)*sm(35,8,depth);
        hit=trace(rx,ry,1,&s);
        float z=hit<0?120:s.p[2];
        c=hit<0?BACKGROUND:material(s,faces[hit],norm(v(rx,horizon-ry,1)));
        c=atmosphere(rx,2*horizon-ry-2*eye/z,z,c)+lights(rx,ry,z,1);
        float graze=sat(eye/sqrtf(sq(px)+sq(pz)+sq(eye))+.25f*wave);
        float fresnel=.025f+.975f*powf(1-graze,5);
        c=display(linear(BACKGROUND)*1.44f+linear(c)*(.33f+.77f*fresnel));
        float edge=sm(-.13f,.06f,bank(px,pz));
        c+=MUTED*(.19f*edge*(.63f+wave));
        c=atmosphere(x,y,depth,c);
    } else {
        if(hit<0) {
            float sky=fbm(x*4,y*6,7);
            float drift=fbm(13*x,11*y,7);
            float dust=sm(.21f,.69f,sky+.5f*(drift-.5f));
            float belt=expf(-sq((x-.45f*y-.032f+.185f*(sky-.5f))/.12f));
            c=BACKGROUND+BLUE*(.115f*sky)+stars(x,y)*(.54f+.7f*belt)
                +MAGENTA*(.16f*dust*belt)+MUTED*(.19f*sq(drift));
            depth=22+72*sm(.31f,.005f,y);
        } else c=material(s,faces[hit],norm(v(x,y-horizon,1)));
        c=atmosphere(x,y,depth,c);
    }
    c+=lights(x,y,depth,0)+spores(x,y,depth);
    return c*(1-.28f*sq(x)-.65f*sq(y));
}
