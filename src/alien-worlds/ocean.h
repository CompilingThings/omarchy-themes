// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "profile.h"

static const float tide=-.027f, focal=1.06f, cam=3.28f;
static const float mx=-.384f, my=.205f, radius=.081f;


// Model the squall in angular coordinates. The bases are nearly level, but
// rising columns tower through the smooth lid above the shelf cloud.
static float squall(V p) {
    float x=p[0], y=p[1], z=p[2], k=x-.17f*y;
    float high=.19f+.13f*sm(-.15f,.64f,k)+.085f*sinf(x*5.7f-1.f);
    float bottom=.103f+.029f*sinf(8.f*x-.85f);
    float a = high-y-4.f*sq(z);
    float b = y-bottom-1.8f*sq(z-.014f);
    float d=fminf(fminf(a,b),k+.115f-2.f*sq(z));
    float lip=.058f-fabsf(y-.137f-.051f*sinf(5.f*x-.83f))-1.6f*sq(z+.053f);
    d=fmaxf(d,fminf(lip,k+.21f-2.f*sq(z)));
    if(d<-.164f) return d;
    V q=p*v(8.7f,10.6f,8.8f);
    float boil=fbm3(q+7.62f,3);
    q+=v(boil,boil*.7f,-boil);
    return d+.129f*(boil-.46f)+.098f*(fbm3(q*2.34f,5)-.49f)
           +.023f*(fbm3(q*9.7f,4)-.49f);
}

static V *storm;
static int nx, ny;
static void build_clouds(void) {
    nx=columns+2;
    ny=rows/2+2;
    storm=calloc((size_t)nx*ny,sizeof(V));
    #pragma omp parallel for schedule(dynamic,4)
    for (int j=0;j<ny;j++) for (int i=0;i<nx;i++) {
        float x=(i-columns/2)*pixel,y=j*pixel;
        if (x<-.35f || y<.0f) continue;
        V cloud=v(0,0,0);
        float air=1.f;
        for (int r=0;r<65;r++) {
            V p=v(x,y,(r-32)*.0085f);
            float d=squall(p);
            if(d<=0) continue;
            float a=.44f*sm(0,.015f,d);
            float ds=squall(p+v(-.012f,.0045f,.005f));
            float dt=squall(p+v(-.064f,.021f,.023f));
            float sun=sat(.23f+36.f*(d-ds));
            float shadow=sm(.088f,-.042f,dt);
            float light=shadow*(.14f+.86f*sun);
            float fill=sat((y-.04f)*2.f);
            V c=BACKGROUND*.73f+BLUE*(.062f+.2f*fill+.052f*sun)
               +(BRIGHT_BLUE*.38f+FOREGROUND*.23f)*light;
            cloud+=c*(a*air);
            air*=1.f-a;
            if (air<.002f) break;
        }
        cloud[3]=1.f-air;
        storm[j*nx+i]=cloud;
    }
}

static V overcast(float x,float y) {
    if (y<0) return v(0,0,0);
    float u=x/pixel+columns/2, w=y/pixel;
    int i=u, j=w;
    V *p=&storm[j*nx+i];
    return mix(mix(p[0],p[1],u-i),mix(p[nx],p[nx+1],u-i),w-j);
}

static V sky(float x,float y) {
    float dx=x-mx, dy=y-my, d=hypotf(dx,dy);
    float h=y-tide;
    float glare=expf(-8.f*fabsf(d-radius));
    float haze=expf(-5.6f*h);
    float west=expf(-4.5f*sq(x+.48f));
    V air=mix(MUTED*.72f,mix(MAGENTA,BRIGHT_CYAN,.43f),west*.78f);
    V c=mix(BACKGROUND,air,.96f*haze);
    float high=fbm(3.f*x+61.f,8.f*y-.4f*x,7);
    float low=fbm(x*5.9f+5.2f,42.f*y+3.f*high,7);
    c+=stars(x+.35f,y)*(.73f*sm(.04f,.26f,h));
    c+=BRIGHT_BLUE*(.39f*glare)+FOREGROUND*(.12f*glare+.14f*expf(-42.f*fabsf(d-radius)));
    if (d<radius) {
        V p=v(dx/radius,dy/radius,sqrtf(sat(1-sq(d/radius))));
        float rock=fbm3(p*4.7f+6.9f,7);
        float detail=fbm3(p*17.6f+12.f,6);
        float sun=dot(p,norm(v(-.56f,.28f,.81f)));
        // Clip spherical impact basins to the actual curved limb. All
        // footprints and the tangent used for rim lighting live in 3D.
        float relief=0;
        for(int k=0;k<5;k++) {
            V site=p*(2.8f*(1<<k))+v(4.9f,7.3f,6.8f);
            int ix=floorf(site[0]),iy=floorf(site[1]),iz=floorf(site[2]);
            for(int a=ix-1;a<=ix+1;a++) for(int b=iy-1;b<=iy+1;b++)
                for(int c=iz-1;c<=iz+1;c++) {
                    int id=b+c*1357;
                    if(hash(a,id+98)<.24f) continue;
                    V q=v(a+.12f+.76f*hash(a+11,id),b+.12f+.76f*hash(a-38,id),
                          c+.125f+.75f*hash(a,id+51))-site;
                    float r=.094f+.28f*sq(hash(a-7,id+68));
                    if(dot(q,q)>2.f*sq(r)) continue;
                    float d=len(q)/r+.18f*(detail-.5f);
                    float slope=dot((p*dot(p,q)-q)/r,norm(v(-.56f,.28f,.81f)));
                    float rim=expf(-49*sq(d-1.11f))-expf(-27*sq(d-.78f));
                    relief+=(.17f*slope*rim-.062f*sm(1,.58f,d)+.03f*expf(-100*sq(d-1)));
                }
        }
        float value=.46f+.57f*sqrtf(sat(sun))+.21f*sm(.39f,.68f,rock)+.21f*(detail-.5f)+relief;
        V moon=mix(BRIGHT_CYAN,FOREGROUND,.34f+.12f*detail)*value;
        c=mix(.42f*BRIGHT_BLUE,moon,sm(-.27f,.26f,sun));
    }
    V scud=mix(BLUE*.28f,MAGENTA*.86f,sm(.0f,.93f,west*glare+.4f*haze));
    c=mix(c,scud,sm(.39f,.82f,low)*(.19f+.72f*sm(.4f,.04f,h)));
    c+=BRIGHT_BLUE*((.07f+.18f*glare)*sm(.32f,.85f,high));
    float wind=x-.29f*y+.014f*high;
    wind+=.025f*(high-.5f)+.019f*sq(y*4)+.004f*(low-.5f);
    float rain=.51f*fbm(21.f*wind,11.f*y,6)+.28f*fbm(153*wind,7*y,5)
              +.21f*fbm(x*7,23*y+high,4);
    float shower=sm(-.155f,.22f,wind+.39f*(rain-.5f))*sm(.28f,.03f,y+.24f*(low-.5f));
    c=mix(c,mix(BACKGROUND,MUTED,.32f+.47f*rain),shower*.88f);
    V cloud=overcast(x,y);
    c=mix(c, c*(1.f-cloud[3])+cloud, sm(.001f,.053f,y+.014f*(low-.5f)));
    c+=MUTED*(.16f*rain*shower);
    float flash=expf(-51.f*sq(x-.398f)-136.f*sq(y-.245f));
    c+=(MAGENTA*.18f+BRIGHT_BLUE*.33f)*flash*(.32f+high+.48f*low);
    c=mix(c,air,.49f*expf(-26.f*h));
    c+=.095f*FOREGROUND*(west*expf(-6.f*h));
    return c+(.12f*FOREGROUND+.08f*MAGENTA)*(west*expf(-32.f*h));
}

// The pillars are eroded remnants of several submerged ridges. Sizes are
// specified as projected angles, then converted to metres before erosion.
typedef struct { float x,z,r,h; } Stack;
static const Stack rocks[]={
    {.406f,36,.106f,.376f},{.462f,35,.082f,.247f},{.296f,34,.047f,.216f},
    {.239f,37,.074f,.142f},{.513f,34,.056f,.119f},{.566f,34,.021f,.128f},
    {.83f,25,.148f,.22f},{.73f,27,.051f,.144f},{.64f,28,.031f,.12f},
    {-.782f,32,.124f,.166f},{-.658f,36,.027f,.119f},{-.61f,37,.055f,.074f},
    {-.247f,65,.025f,.118f},{-.205f,68,.023f,.087f},{-.162f,70,.038f,.065f},
    {-.014f,79,.066f,.124f},{.082f,83,.032f,.145f},{.122f,79,.025f,.082f},
    {.663f,79,.089f,.204f},{-.513f,87,.037f,.084f},{-.59f,92,.043f,.14f}
};

enum { rockCount=sizeof(rocks)/sizeof(*rocks), SUN_W=4096, SUN_H=1664 };
static float shadow[SUN_H][SUN_W];

// Work in an orthographic frame facing the moon. A depth comparison
// against the headlands gives a visibility fraction across the lunar disc.
static V light_frame(V p) {
    return v(1400+62*(p[0]-p[2]*mx/focal),
             870+62*(p[1]-p[2]*(my-tide)/focal),p[2]);
}
static float moonlight(V p) {
    V q=light_frame(p);
    if(q[0]<50 || q[0]>=SUN_W-50 || q[1]<50 || q[1]>=SUN_H-50) return 1.f;
    float total=0;
    float penumbra=0;
    for(int i=-1;i<=1;i++) for(int j=-1;j<=1;j++) {
        float d=shadow[(int)q[1]+i*5][(int)q[0]+j*5]-p[2];
        penumbra+=sat(.17f*d);
    }
    float r=1.1f+4*penumbra;
    for(int i=0;i<16;i++) {
        float a=i*2.39996f;
        float t=r*sqrtf((i+.25f)/16);
        float d=shadow[(int)(q[1]+t*sinf(a))][(int)(q[0]+t*cosf(a))]-p[2];
        total+=sm(.051f+.064f*t,.014f,d);
    }
    return total/16;
}

// Draw the same chipped rock mesh into the camera and the shadow atlas.
// Negative depths mark rock. The two gradient channels hold a folded
// octahedral normal so even an undercut face can use the same buffer.
static V camera_frame(V p) {
    return v(columns*.5f+rows*focal*p[0]/p[2],( .5f-tide-focal*(p[1]-cam)/p[2])*rows,1.f/p[2]);
}
static void basalt(V a,V b,V c,V na,V nb,V nc,int light) {
    int w=light?SUN_W:columns,h=light?SUN_H:rows;
    int left=fmaxf(0,floorf(fminf(a[0],fminf(b[0],c[0]))));
    int right=fminf(w-1,fmaxf(a[0],fmaxf(b[0],c[0])));
    int top=fmaxf(0,floorf(fminf(a[1],fminf(b[1],c[1]))));
    int bottom=fminf(h-1,fmaxf(a[1],fmaxf(b[1],c[1])));
    V u=b-a,vv=c-a;
    float det=u[0]*vv[1]-u[1]*vv[0];
    if(fabsf(det)<1.e-9f) return;
    float inv=1.f/det;
    int count=light?1:samples;
    for(int j=top;j<=bottom;j++) for(int i=left;i<=right;i++) {
        for(int k=0;k<count;k++) {
            float x=(i-a[0])+(k+.5f)/count;
            float y=(j-a[1])+(light?.5f:sample_y(k));
            float s=(x*vv[1]-y*vv[0])*inv;
            float t=(y*u[0]-x*u[1])*inv;
            if(s<-.00001f || t<-.00001f || s+t>1.00001f) continue;
            float d=a[2]+u[2]*s+vv[2]*t;
            if(light) {
                shadow[j][i]=fmaxf(shadow[j][i],d);
                continue;
            }
            Hit *hit=&surface[(j*columns+i)*samples+k];
            if(hit->z && d*fabsf(hit->z)<=1.f) continue;
            V n=na*(1-s-t)+nb*s+nc*t;
            n/=fabsf(n[0])+fabsf(n[1])+fabsf(n[2])+1.e-10f;
            float ex=n[0], ey=n[1];
            if(n[2]>0) {
                ex=copysignf(1-fabsf(n[1]),n[0]);
                ey=copysignf(1-fabsf(n[0]),n[1]);
            }
            *hit=(Hit){-1.f/d,ex,ey};
        }
    }
}
static V unpack(Hit h) {
    V n=v(h.du,h.dz,fabsf(h.du)+fabsf(h.dz)-1);
    float t=fmaxf(0,n[2]);
    n[0]-=copysignf(t,n[0]);
    n[1]-=copysignf(t,n[1]);
    return norm(n);
}

// Each basalt column consists of offset blocks exposed along bedding
// planes. The base flares out across a wave-cut platform below the notch.
static void headland(Stack p,int seed) {
    float x=p.x*p.z/focal,z=p.z;
    float r=p.r*p.z/focal,h=p.h*p.z/focal,scale=rows/p.z;
    int m=24+fminf(500,2.84f*r*scale), n=36+fminf(610,1.26f*h*scale);
    int size=m*(n+1);
    V *points=malloc(sizeof(V)*size),*normals=malloc(sizeof(V)*size);
    V *proj=malloc(sizeof(V)*size);
    if(!points || !normals || !proj) abort();
    float turn=TAU*hash(seed,75), lean=hash(seed,11)-.5f;
    float top=.86f+.124f*hash(78,seed);
    float taper=.47f+.35f*hash(seed,80);
    #pragma omp parallel for
    for(int j=0;j<=n;j++) {
        float t=(float)j/n;
        float y=-1.7f+(h+1.7f)*fminf(t/top,1.f);
        float f=sat(y/h),a=y+.24f*sinf(y*.73f)+seed*4;
        float width=1.f-taper*f+.22f*sm(.37f,0,f)-.083f*sm(.5f,.57f,f+.26f*lean)+.042f*sinf(6.3f*f+seed);
        float cap=1-sm(top-.03f-.065f*hash(45,seed),1,t);
        width+=.13f*sm(.86f,.27f,f)*sm(.6f,.12f,fabsf(f-.49f));
        float seam=n2(2.23f*a,seed);
        float bedding=.12f*(sm(.39f,.62f,seam)-.5f)+.055f*(n2(8.6f*a,0)-.5f);
        float shelf=.12f*sm(.9f,-.3f,y)-.098f*sm(.57f,.1f,fabsf(y-.71f));
        for(int i=0;i<m;i++) {
            float phi=TAU*i/m;
            float ca=cosf(phi),sa=sinf(phi);
            float edge=1.f/powf(powf(fabsf(ca),5)+powf(fabsf(sa),5),.2f);
            float u=ca*cosf(turn)-sa*sinf(turn),w=ca*sinf(turn)+sa*cosf(turn);
            V pt=v(x+u*r,y,z+w*r);
            float joint=n3(pt*v(1.47f,.34f,1.47f)+f*lean);
            float flake=fbm3(pt*1.34f,4);
            float fissure=sm(.075f,.0f,fabsf(joint+.112f*(flake-.5f)-.51f));
            float block=.23f*sm(.41f,.51f,joint)-.115f-.11f*fissure;
            float fault=sinf(u*r*2.69f+w*r*1.37f+.36f*y+1.42f*flake);
            block-=.12f*sm(.22f,.013f,fabsf(fault));
            float erode=.32f*(n3(pt*.7f)-.5f)+.16f*(flake-.5f)+.062f*(n3(pt*8)-.5f);
            float radius=r*cap*edge*fmaxf(.041f,width+shelf+.44f*bedding+block*.47f+erode*.61f);
            float dx=u*radius+.63f*r*lean*f+.14f*r*sm(.56f,.71f,f);
            dx-=.19f*r*sq(f)*(1+.38f*ca);
            float dz=w*radius+.16f*r*f;
            // Intersect the tower with a slanted fracture plane. Broken
            // shoulders below it survive as steps, offset by the faults.
            float slab=r*(.91f-.78f*f+.12f*sm(.62f,.58f,f+.13f*lean)+.073f*erode);
            float cut=fmaxf(0,.78f*dx-.63f*dz-slab);
            dx-=.76f*cut;
            dz+=.61f*cut;
            float elev=y+.092f*dx-.043f*dz+cap*(.082f*(flake-.5f)
                     +.021f*h*(joint-.5f)+.18f*h*sm(.63f,.98f,f)*(lean*u+.64f*erode+.18f*w));
            points[j*m+i]=v(x+dx,elev,z+dz);
        }
    }
    #pragma omp parallel for
    for(int j=0;j<=n;j++) for(int i=0;i<m;i++) {
        int at=j*m+i;
        V a=points[j*m+(i+1)%m]-points[j*m+(i+m-1)%m];
        V b=points[at+(j<n)*m]-points[at-(j>0)*m];
        V c=cross(b,a);
        normals[at]=dot(c,c)<1.e-17f?v(0,1,0):norm(c);
    }
    for(int pass=0;pass<2;pass++) {
        for(int i=0;i<size;i++) proj[i]=pass?light_frame(points[i]):camera_frame(points[i]);
        for(int j=0;j<n;j++) for(int i=0;i<m;i++) {
            int a=j*m+i,b=j*m+(i+1)%m,c=a+m,d=b+m;
            basalt(proj[a],proj[b],proj[c],normals[a],normals[b],normals[c],pass);
            basalt(proj[d],proj[c],proj[b],normals[d],normals[c],normals[b],pass);
        }
    }
    free(points);
    free(normals);
    free(proj);
}
#include "swell.h"

// Find the exposed lips of breakers. The offshore wind carries a fine sheet
// of spray up and to the right. Accumulate its optical depth in camera space.
static float *mist;
static void spindrift(void) {
    mist=calloc((size_t)columns*rows,sizeof(float));
    if(!mist) abort();
    // Follow the crest in world space, including the portion which
    // spills into the preceding swell without a visible depth break.
    float ds=.005f*2160/rows;
    for(float u=1.4f;u<11.6f;u+=ds) {
        float z=lip_z(u);
        float h=surf(u,z)+cam;
        float e=breaker(u)*sm(.93f,1.7f,h);
        if(e<.05f) continue;
        float roll=n2(1.67f*u,z);
        float loft=(.046f+.342f*roll)*e/(z*pixel);
        float i=columns*.5f+focal*u/(z*pixel);
        float j=rows*.5f-(tide+focal*(h-cam)/z)/pixel;
        int y0=fmaxf(0,j-2.6f*loft),y1=fminf(rows-1,j+.6f*loft);
        for(int y=y0;y<=y1;y++) {
            float r=(j-y)/loft;
            float drift=i+1.35f*loft*r*(1.f+.37f*r);
            float blur=loft*(.25f+.64f*fabsf(r))+.42f;
            float density=e*expf(-1.18f*sq(r-.33f))*ds/(z*pixel*blur);
            int x0=fmaxf(0,drift-2.6f*blur),x1=fminf(columns-1,drift+2.6f*blur);
            for(int x=x0;x<=x1;x++)
                mist[y*columns+x]+=density*expf(-sq((x-drift)/blur));
        }
    }
}

static float spray(float x,float y) {
    if (x<-.33f || y>.025f) return 0;
    float u=x/pixel+.5f*columns-.5f, w=.5f*rows-y/pixel-.5f;
    int i=(int)fminf(columns-2,u), j=(int)fminf(rows-2,w);
    float *p=mist+j*columns+i;
    float a=mix(mix(p[0],p[1],sat(u-i)),mix(p[columns],p[columns+1],sat(u-i)),sat(w-j));
    if (a<.0001f) return 0;
    float bend=fbm(24.f*x,31.f*y,4);
    float foam=fbm(71.f*x-31.f*y+1.45f*bend,45.f*y,5);
    float streak=fbm(137.f*x-59.f*y+5.f*bend,94.f*y+3.7f*foam,4);
    // A fine mist with occasional resolved, round droplets.
    float sparkle=0;
    for(int k=0;k<3;k++) {
        float grid=217.f+k*251.f;
        float u=grid*x+35.8f*k,w=grid*y;
        int m=floorf(u),n=floorf(w);
        float dx=u-m-.16f-.68f*hash(m,n-55);
        float dy=w-n-.16f-.68f*hash(m+7,n);
        float radius=.032f+.074f*hash(m,n+35);
        sparkle+=expf(-(dx*dx+dy*dy)/sq(radius));
    }
    return (1.f-expf(-.82f*a))*(.29f+.52f*sat(sparkle))*(.27f+.73f*sm(.17f,.81f,streak+.62f*(foam-.5f)));
}

// Rough reflection probes see the same squall, horizon glow and silhouettes
// as the viewer. Filter a cone of directions to prevent mirror-sharp clouds.
enum { EX=896, EY=260 };
static V probe[EY][EX];
static void build_sky(void) {
    #pragma omp parallel for schedule(dynamic)
    for(int j=0;j<EY;j++) for(int i=0;i<EX;i++) {
        float x=(i+.5f-EX*.5f)*16.f/(9.f*EX);
        float y=tide+(j+.5f)*.52f/EY;
        V c=sky(x,y);
        // The bright core of the moon is integrated separately. Keep
        // only its aureole and the field of scattered sky light here.
        float rho=sqrtf(sq(x-mx)+sq(y-my));
        c*=mix(.67f,1.f,sm(.035f,.126f,rho));
        probe[j][i]=linear(c);
    }
    V *tmp=malloc(sizeof probe);
    if(!tmp) abort();
    for(int d=0;d<2;d++) {
        #pragma omp parallel for
        for(int j=0;j<EY;j++) for(int i=0;i<EX;i++) {
            V sum=v(0,0,0);
            for(int k=-10;k<=10;k++) {
                int u=fminf(EX-1,fmaxf(0,i+(d?0:k)));
                int w=fminf(EY-1,fmaxf(0,j+(d?k:0)));
                sum+=probe[w][u]*(float)(11-abs(k));
            }
            tmp[j*EX+i]=sum/121.f;
        }
        for(int j=0;j<EY;j++) for(int i=0;i<EX;i++) probe[j][i]=tmp[j*EX+i];
    }
    free(tmp);
}
static V reflected_sky(V r) {
    V haze=linear(MUTED*.69f);
    if(r[1]>.018f) haze*=.26f+.74f*expf(-6*(r[1]-.018f));
    if(r[1]<0) return mix(haze,linear(SELECTION)*.42f,sm(0,-.15f,r[1]));
    if(r[2]<.43f) return haze;
    float x=r[0]*focal/r[2],y=r[1]*focal/r[2];
    float coverage=sm(.887f,.74f,fabsf(x))*sm(.51f,.36f,y);
    if(coverage<.0001f) return haze;
    float u=(x*(9.f/16)+.5f)*EX,w=y*EY/.52f;
    int i=fminf(EX-2,u), j=w;
    V c=mix(mix(probe[j][i],probe[j][i+1],u-i),mix(probe[j+1][i],probe[j+1][i+1],u-i),w-j);
    return mix(haze,c,coverage);
}
static void setup(void) {
    build_sea();
    project(surf,3.2f,824.f,fminf(3450.f,3.1f/pixel),0,tide,focal);
    spindrift();
    for(int i=0;i<rockCount;i++) headland(rocks[i],i);
    build_clouds();
    build_sky();
}

// Cavities receive less sky light. Recover the nearby horizon from actual
// surfaces at two scales, with no contribution across a large depth jump.
static float cavity(V p,V N,float x,float y) {
    float total=0;
    for(int i=0;i<13;i++) {
        float a=i*2.39996f,r=(.042f+.005f*i*i)*focal/p[2];
        float u=x+r*cosf(a),w=y+r*sinf(a);
        if(fabsf(u)>.888f || fabsf(w)>.499f) continue;
        float d=lookup(u,w)->z;
        if(d>=0) continue;
        V delta=v(u/focal,(w-tide)/focal,1)*(-d)+v(0,cam,0)-p;
        float l2=dot(delta,delta);
        total+=sat(dot(delta,N)/sqrtf(l2+1.e-6f)-.12f)/(1.f+.67f*l2);
    }
    return 1.f-.78f*sat(total*.24f);
}
static V stone(float x,float y,Hit h) {
    float z=-h.z;
    V I=norm(v(x,y-tide,focal)), p=v(x*z/focal,cam+(y-tide)*z/focal,z);
    V N=unpack(h),moon=norm(v(mx,my-tide,focal));
    float ao=cavity(p,N,x,y);
    float shale=fbm3(p*2.3f,4), chip=fbm3(p*21.6f,3);
    float height=p[1]-.092f*p[0]+.043f*z+.096f*shale+.038f*chip;
    float seam=n2(7.2f*height,4.f*shale);
    float bed=n2(1.47f*height,7.f);
    float layer=n2(21.f*height,11.f*shale);
    float rift=fbm3(p*v(1.4f,.36f,1.4f),4);
    float crack=sm(.034f,.004f,fabsf(rift+.04f*chip-.52f));
    float split=sm(.24f,.014f,fabsf(sinf(height*8.6f+bed*1.3f)));
    float grit=n3(p*44.f);
    float plate=sinf(p[0]*2.9f+1.83f*z+.32f*height+1.34f*shale+.24f*chip);
    crack=fmaxf(crack,sm(.115f,.012f,fabsf(plate)));
    V n=norm(N+v(chip-.5f,.56f*(layer-.5f)+.5f*(seam-.5f),shale-.5f)*.59f);
    float wet=sm(2.6f,-.14f,p[1]+.86f*(shale-.5f));
    float occlusion=ao*(1.f-.62f*crack)*(1.f-.41f*split);
    float lambert=sat(dot(n,moon)), light=moonlight(p);
    float rim=sq(1.f-sat(-dot(I,n)));
    float sky=sat(.31f+.51f*n[1]+.17f*rim-.38f*n[0]);
    V rock=mix(MUTED,LIGHT_FOREGROUND,.33f*bed);
    float albedo=(.38f+.67f*shale+.74f*(chip-.5f)+.44f*(seam-.5f)+.22f*(grit-.5f)+.27f*bed);
    float direct=lambert*light*(.61f+.79f*rim);
    V c=linear(rock)*(sq(albedo)*occlusion*(1-.81f*wet)*(.015f+.142f*sq(sky)+direct));
    c+=linear(BRIGHT_BLUE)*(.014f*rim*ao*sky);
    float shine=sat(dot(refl(I,n),moon));
    c+=linear(BRIGHT_CYAN)*(light*(.074f+.56f*wet)*powf(shine,35+73*wet));
    c+=reflected_sky(refl(I,n))*(sq(wet)*(.051f+.69f*rim)*ao);
    // A wave running into the wall leaves a thinning film of wash.
    if(p[1]<2.35f) {
        float water=surf(p[0],p[2])+cam;
        float impact=fbm3(p*v(2.6f,1.1f,2.6f)+11.2f,4);
        float climb=.09f+.58f*sm(.44f,.77f,impact+.26f*(shale-.5f));
        float splash=sm(climb+.07f,.01f,p[1]-water+.41f*(chip-.5f));
        splash*=sm(.21f,.65f,impact+.36f*(chip-.5f));
        c=mix(c,linear(CYAN)*(.24f+.4f*light),splash*sm(.13f,.76f,.51f*shale+.49f*chip));
    }
    float haze=1.f-expf(-.013f*fmaxf(0,z-24.f)-.13f*expf(-.65f*fmaxf(p[1],0)));
    V air=mix(MUTED,MAGENTA,.43f*sm(.39f,-.53f,x));
    return mix(display(c+linear(BACKGROUND)*.56f),air*.81f,haze);
}

// Distance between adjacent bubbles in stretched, advected foam.
static float lace(float x,float y) {
    int i=floorf(x),j=floorf(y);
    float a=8,b=8;
    for(int k=i-1;k<=i+1;k++) for(int l=j-1;l<=j+1;l++) {
        float d=sq(x-k-.12f-.76f*hash(k,l))+sq(y-l-.1f-.8f*hash(k,l-349));
        b=fminf(b,fmaxf(a,d));
        a=fminf(a,d);
    }
    return sqrtf(b)-sqrtf(a);
}
static float reef(float u,float z) {
    float near=20;
    if(z<18 || z>105) return near;
    for(int i=0;i<rockCount;i++) {
        Stack p=rocks[i];
        float r=p.r*p.z/focal;
        float dz=z-p.z;
        if(fabsf(dz)>r*1.5f+3) continue;
        float dx=u-p.x*p.z/focal;
        float dist=sqrtf(dx*dx+dz*dz)-1.23f*r;
        near=fminf(near,dist);
    }
    return near;
}
// The sea is viewed mostly at grazing angles. Use the two polarisations
// of the dielectric interface instead of fitting a power near the horizon.
static inline float fresnel(float mu) {
    float eta=1.335f;
    float cost=sqrtf(1.f-(1.f-mu*mu)/(eta*eta));
    return .5f*(sq((mu-eta*cost)/(mu+eta*cost))+sq((eta*mu-cost)/(eta*mu+cost)));
}

// Trace the reflected ray against the near headlands. A tapered
// cross-section per tower also works when a reflection is outside the
// frame. Use horizontal parallax at the water, not at the camera.
static float obscured(V at,V R) {
    if(R[2]<.08f || R[1]>.87f) return 0;
    float cover=0;
    float inv=1.f/fmaxf(.01f,1.f-sq(R[1]));
    for(int i=0;i<rockCount;i++) {
        Stack p=rocks[i];
        if(p.z<at[2]-4.f) continue;
        float dx=p.x*p.z/focal-at[0],dz=p.z-at[2];
        float t=inv*(dx*R[0]+dz*R[2]);
        if(t<0) continue;
        float h=fmaxf(0,at[1]+t*R[1])*focal/(p.h*p.z);
        if(h>1.2f) continue;
        float width=p.r*p.z/focal*(1.17f-.73f*h);
        float d=sqrtf(sq(dx-t*R[0])+sq(dz-t*R[2]));
        float penumbra=.16f*width+t*.011f;
        float weight=sm(width+penumbra,width-penumbra,d)*sm(1.12f,.82f,h);
        cover=fmaxf(cover,weight*expf(-.009f*t));
    }
    return cover;
}

// Ripples roughen the mirror locally. Integrate an unresolved glint over
// the footprint of the pixel instead of sampling it as a point source.
static float glitter(V r,float footprint) {
    V moon=norm(v(mx,my-tide,focal));
    V delta=r-moon;
    float d2=dot(delta,delta);
    float var=sq(.026f)+sq(.070f*footprint);
    float core=expf(-d2/var)*(.024f*.024f/var);
    return 24.f*core+1.49f*expf(-d2*173)+.25f*expf(-d2*35);
}

// A broken thread of foam hangs on the curling lip. A second, quieter
// band marks the backwash along the shore. Nothing is deposited on the
// intact swell, even where the face happens to be high.
static float whitewater(float u,float z,float h,float d,float shore) {
    float spill=breaker(u)*sm(.72f,1.30f,h)*sm(.79f,.22f,fabsf(d));
    if(spill<=0 && shore>=1.7f) return 0;
    float fold=fbm(2.8f*u,4.4f*z+2*h,4);
    float trail=fbm(u*9.5f+1.6f*fold,3.7f*z+1.8f*h,4);
    float eddy=fbm(u*28+3.2f*trail,23*z+8*h+3*fold,4);
    float lip=d+.29f*(fold-.5f)+.15f*(trail-.5f);
    float sector=sm(.26f,.69f,fold+.34f*(trail-.5f));
    // Fingers of faster runoff pull bubbles farther down the face.
    float run=sm(.24f,.74f,n2(6.42f*u+.65f*trail-1.81f*h,3.5f*h+fold));
    spill*=sm(.39f+.34f*run,.12f+.22f*run,fabsf(lip));
    float on=sm(.177f,.018f,fabsf(lip))*(.41f+.64f*sector)*spill;
    float streaks=sm(.46f,.69f,fbm(19*u-3.7f*h+2*trail,3*h+2*fold,4));
    float back=sm(1.61f,.09f,shore+.49f*(fold-.5f))*sm(.22f,.71f,trail+.64f*(fold-.5f));
    float bubbles=lace(43*u+1.32f*eddy+2.2f*trail,17*z+8*h+4*fold+1.2f*eddy);
    float tendril=sm(.42f,.62f,trail+.41f*(fold-.5f));
    float line=sm(.21f,.012f,bubbles)*sm(.21f,.63f,eddy+.3f*fold-.15f);
    line*=.33f+.67f*tendril;
    // Returning wash opens into small transparent windows as it stretches.
    if(back>0) {
        float thin=sm(.27f,.72f,eddy+.24f*(trail-.5f)+.36f*bubbles);
        back*=.21f+.53f*thin+.36f*line;
    }
    float foam=sm(.36f,.94f,on+back+.49f*(eddy-.5f)+.29f*(trail-.5f));
    float wakes=sm(.28f,.77f,tendril*eddy)*sm(.48f,.08f,fabsf(lip));
    return sat(foam*.89f+(.41f*line+.41f*wakes+.42f*streaks)*spill+.65f*line*back);
}

static V water(float x,float y,Hit sea) {
    float z=sea.z,u=x*z/focal,h=cam+(y-tide)*z/focal;
    V p=v(u,h,z),I=norm(v(x,y-tide,focal));
    float lip=z-lip_z(u);
    float close=sm(63.f,7.f,z);
    float shelter=sm(-.42f,.35f,h);
    V gravity=waves(1,u+.13f*h,z+.31f*h);
    V chop=waves(2,u+.31f*h+.38f*gravity[2],z+.12f*u+.52f*h+.4f*gravity[2]);
    // A reflected train runs back across the face of the breaker.
    float across=sm(.08f,.6f,sea.dz)*sm(21.f,11.f,z);
    if(across>0) {
        V back=waves(2,z-.27f*u+.35f*h,u+.23f*gravity[2]);
        chop=mix(chop,v(back[1],back[0],back[2]),.43f*across);
    }
    V rip=waves(3,u+.21f*h+.46f*chop[2],z+.29f*h-.19f*u+.54f*gravity[2]);
    float lee=sm(.18f,.85f,sea.dz)*sm(-4.f,-.64f,lip);
    float gust=(.88f+.16f*shelter+.23f*gravity[1])*(1.f-.37f*lee);
    float subpixel=sm(.002f,.027f,z*pixel/focal);
    V normal=v(-sea.du,1,-sea.dz);
    V gravityN=norm(normal-gust*v(chop[0],0,chop[1])*(.64f+.35f*close));
    V capillary=v(rip[0],0,rip[1])*((1.f-.65f*subpixel)*gust);
    V N=norm(gravityN-capillary);
    V skyN=norm(gravityN-capillary*(.30f*close*sm(-.08f,.27f,x)));
    V ref=refl(I,skyN);
    float mu=-dot(skyN,I),micro=-dot(N,I);
    float path=expf(-32.f*sq(x-mx));
    float clear=sm(-.005f,.109f,mu)*sm(-.024f,.073f,ref[1]);
    float shadow=moonlight(p);
    float mask=obscured(p,ref);
    float F=fresnel(sat(mu));
    V horizon=reflected_sky(ref);
    V clouds=linear(MUTED)*(.64f+.23f*ref[0]);
    // A darker vault between the two long strips of sky either side
    // of the storm. This moves through the waves as the normals turn.
    float vaulted=expf(-75.f*sq(ref[1]-.23f+.17f*ref[0]));
    V behind=linear(BACKGROUND)+clouds*(.19f+1.31f*vaulted);
    horizon=mix(horizon,behind,sm(.63f,.12f,ref[2]));
    float arc=ref[1]-.74f+.16f*ref[0]+.13f*sinf(4.13f*ref[2]+ref[0]);
    float gap=.49f*expf(-29*sq(arc))+.89f*expf(-178*sq(arc+.15f));
    float rim=ref[1]-.47f+.23f*sinf(ref[0]*7.1f-ref[2]);
    gap+=1.38f*expf(-299*sq(rim))*sm(-.54f,.32f,ref[0]);
    horizon+=linear(BRIGHT_BLUE)*(gap*sm(.96f,.21f,ref[2]));
    horizon+=linear(BRIGHT_BLUE)*(.34f*expf(-54*sq(ref[1]-.28f)));
    horizon*=mix(linear(BRIGHT_BLUE)*1.14f,linear(BRIGHT_MAGENTA)*1.22f,path*.76f);
    horizon=mix(horizon,linear(SELECTION)*.14f,.97f*mask);
    V ambient=linear(BACKGROUND)*.95f+linear(SELECTION)*(.027f+.105f*shelter);
    // Sunken faces see the neighbouring swell instead of the sky.
    V reflected=mix(linear(SELECTION)*.23f,horizon,clear);
    V ray=refl(I,N);
    float glint=glitter(ray,subpixel)*shadow*fresnel(sat(micro))
                 *sm(.016f,.11f,micro)*sm(.018f,.135f,ray[1])*(1-mask);
    float crest=sm(.12f,.92f,breaker(u))*sm(1.67f,.13f,fabsf(lip))*sm(.65f,1.44f,h);
    V through=linear(BLUE)*linear(CYAN)*linear(CYAN)*(.46f*crest*crest*(.72f+.28f*shadow));
    V c=mix(ambient+through,reflected*1.16f,F);
    c+=linear(mix(BRIGHT_CYAN,FOREGROUND,.64f))*glint*(.49f+.66f*sm(73.f,20.f,z));
    float shore=reef(u,z);
    float foam=whitewater(u,z,h,lip,shore);
    if(foam>0) {
        V light=linear(mix(CYAN,BRIGHT_BLUE,.38f));
        c=mix(c,light*((.41f+.38f*shadow)*(.49f+.51f*sat(skyN[1]))),foam);
    }
    float air=1.f-expf(-.0054f*fmaxf(0,z-8.f));
    V fog=mix(MUTED*.58f,BRIGHT_BLUE*.66f,path*.93f);
    if(z>180) fog=mix(fog,sky(x,tide),sm(180.f,850.f,z)*.82f);
    return mix(display(c),fog,air);
}
static V scene(float x,float y) {
    Hit hit=*lookup(x,y);
    V c;
    if(hit.z<0) c=stone(x,y,hit);
    else if(y<tide) {
        if(tide-y>.006f && hit.z) c=water(x,y,hit);
        else {
            V fog=sky(x,tide);
            c=hit.z?mix(fog,water(x,y,hit),sm(.003f,.006f,tide-y)):fog;
        }
    } else c=hit.z?water(x,y,hit):sky(x,y);
    return mix(c,BRIGHT_CYAN*.86f,spray(x,y));
}
