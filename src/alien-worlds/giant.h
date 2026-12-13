// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "profile.h"

static const float skyline = -.092f, lens = 1.09f;

// The crest runs along a warped contour. Wind stretches its western face
// and leaves a much steeper slip face. Older, smaller ridges cross beneath it.
static float dunes(float x, float z) {
    float basin = n2(x*.059f+31.25f,z*.072f+1.2f);
    float fold = n2(x*.157f-3.3f,z*.121f+6.f);
    float w = x*.30f + z*.88f + 6.9f*basin + 2.5f*fold;
    float phase = w*.657f + .92f*sinf(.49f*x-.23f*z+.39f) + 1.48f;
    float wind = phase-.68f*sinf(phase+.56f);
    float crest = 1.f-sqrtf(.0048f+.5f+.5f*cosf(wind));
    float drift = sinf(.59f*z-.46f*x+4.f*basin+1.1f*fold);
    return -3.45f + 1.45f*basin + (.84f+1.44f*fold)*crest
        + .44f*drift + .13f*n2(.54f*x+1.f,.49f*z)
        + .043f*(fbm(1.28f*x+11.f,1.01f*z,3)-.5f);
}

// Interference between two close wave trains makes the ripples grow, fork
// and taper on the windward faces. Displace the sand itself at this scale.
static float windmarks(float x, float z) {
    float h = dunes(x,z);
    if (z>42.f) return h;
    float stride = fbm(x*1.18f+54.f,z*1.62f,4);
    float sweep = 14.f*h+16.f*stride+6.f*sinf(.86f*z+.21f*x);
    sweep += 4.2f*fbm(2.38f*x-4.7f,2.51f*z,3);
    float grain = fbm(x*6.9f,z*7.7f,4);
    float k = 84.f*x-27.f*z+sweep+2.7f*grain;
    float m = 64.f*x-34.f*z+.77f*sweep+1.8f*grain;
    float mixwind = sm(.26f,.75f,fbm(1.42f*x+1.18f,z*1.74f,3));
    float v = mix(sinf(k),sinf(m),.16f+.68f*mixwind);
    float t = mix(cosf(k),cosf(m),.16f+.68f*mixwind);
    float ripple = v + .36f*v*t + .21f*(v*v-.5f);
    return h+.00167f*ripple*(.57f+.83f*stride)*sm(3.1f,.64f,z*pixel*117.f);
}

// For each strip parallel to the sunlight, maintain the upper convex hull of
// the sand towards the sun. Its tangent gives the local horizon angle.
// The grid expands away from the camera to cover the distant dunes too.
#define SHADE_N 4096
static float horizon_grid[SHADE_N][SHADE_N];
static float span(float k) {
    float t = k*(2.f/(SHADE_N-1))-1.f;
    return 20.f*t+153.f*t*t*t*t*t;
}

static void shadows(void) {
    #pragma omp parallel for schedule(dynamic,16)
    for (int j=0; j<SHADE_N; j++) {
        float x[SHADE_N],y[SHADE_N];
        int last=-1;
        for (int i=0; i<SHADE_N; i++) {
            float a = span(i), b = span(j)-.438f*a;
            float h = dunes(a,b);
            while (last>=1 && (y[last]-h)*(a-x[last-1])<=(y[last-1]-h)*(a-x[last]))
                last--;
            horizon_grid[j][i] = last<0 ? 0 : (y[last]-h)/(a-x[last]);
            x[++last] = a;
            y[last] = h;
        }
    }
}

static float address(float x) {
    float t = fminf(.98f, .16f+.14f*sqrtf(fabsf(x)));
    for (int i=0; i<6; i++) {
        float fourth = sq(sq(t));
        t -= (t*(20.f+153.f*fourth)-fabsf(x))/(20.f+765.f*fourth);
    }
    return fminf(SHADE_N-1.001f, fmaxf(0,(1.f+copysignf(t,x))*(.5f*(SHADE_N-1))));
}

static float horizon_at(float x, float z) {
    float a=address(x), b=address(z+.438f*x);
    int i=(int)a, j=(int)b;
    return mix(mix(horizon_grid[j][i],horizon_grid[j][i+1],a-i),
               mix(horizon_grid[j+1][i],horizon_grid[j+1][i+1],a-i), b-j);
}

// Sample the terrain that bounds the visible hemisphere of each point.
// Keep both the blocked sky and the irradiance of the sunlit faces across
// the hollow. These change slowly enough to interpolate over the sand.
#define DOME 512
static V bounce_grid[DOME][DOME];

static void skylight(void) {
    #pragma omp parallel for schedule(dynamic,4)
    for (int j=0; j<DOME; j++) for (int i=0; i<DOME; i++) {
        float x=span(i*((SHADE_N-1.f)/(DOME-1.f)));
        float z=span(j*((SHADE_N-1.f)/(DOME-1.f)));
        float h=dunes(x,z);
        float cover=0, indirect=0, west=0;
        for (int k=0; k<12; k++) {
            float dx=cosf(k*TAU/12.f), dz=sinf(k*TAU/12.f);
            float slope=0, reach=0;
            for (float r=.18f; r<14.f; r*=1.69f) {
                float s=(dunes(x+r*dx,z+r*dz)-h)/r;
                if (s>slope) slope=s, reach=r;
            }
            float block=slope*slope/(1.f+slope*slope);
            cover+=block;
            west+=block*sat(.4f-.55f*dx+.24f*dz);
            if (reach>0) {
                float a=x+dx*reach*.78f, b=z+dz*reach*.78f;
                float light=sm(.36f,.25f,horizon_at(a,b));
                indirect+=block*sat(.29f+slope*(dx-.44f*dz))*light;
            }
        }
        bounce_grid[j][i]=v(cover,indirect,west)/12.f;
    }
}

static V terrain_light(float x, float z) {
    float u=address(x)*((DOME-1.f)/(SHADE_N-1.f));
    float w=address(z)*((DOME-1.f)/(SHADE_N-1.f));
    int i=(int)u, j=(int)w;
    return mix(mix(bounce_grid[j][i],bounce_grid[j][i+1],u-i),
               mix(bounce_grid[j+1][i],bounce_grid[j+1][i+1],u-i),w-j);
}

// Three tilted ranges beyond the last sand ridge. Each has a broken spine,
// radiating buttresses and steep drainages on its flanks.
static float peaks(float x, float z) {
    int i=z<222.f ? 2 : z<326.f ? 1 : 0;
    float range=i==0 ? 398.f : i==1 ? 269.f : 182.f;
    float a=x*lens/range, b=z/range-1.f;
    float k=a*7.2f+19.f*i+16.21f;
    float bend=fbm(k*3.8f+2.5f,21.f*b,5);
    float f=fbm(k+.056f*(bend-.5f),.45f+1.23f*b,8);
    float spine=b+.057f*(fbm(k*.64f,22.18f,5)-.5f);
    float scale=(.88f-.18f*i)*(.42f+1.33f*sm(.18f,.93f,fabsf(a+.25f)));
    float envelope=(.017f+.097f*f*f)*scale;
    float foothill=sm(.16f,.016f,fabsf(spine));
    float fold=fbm(k*4.8f+8.f*b+bend,b*21.f,6);
    float ledges=fabsf(2.f*fold-1.f);
    float crag=fbm(k*9.f+2.17f*fold,102.f*b+1.3f,4);
    float terrain=envelope*(.93f-.22f*ledges+.18f*fold+.23f*(crag-.5f));
    terrain-=fabsf(spine)*.33f;
    return range/lens*mix(-.034f,terrain,foothill);
}

static V mountains(float x,float y,Hit hit) {
    float z=hit.z;
    V n=norm(v(-hit.du,1.f,-hit.dz));
    float sun=sat(dot(n,norm(v(-1.f,.28f,.438f))));
    float west=expf(-2.1f*sq(x+.58f));
    float air=expf(-60.f*fabsf(y-skyline));
    float depth=sm(146.f,416.f,z);
    V stone=mix(MUTED,MAGENTA,.74f*west)*(.43f+.29f*depth+.14f*sun);
    stone+=ORANGE*(.24f*west+.044f*sun);
    V scattered=mix(BLUE,BRIGHT_RED,west);
    return display(linear(stone)+linear(scattered)*(.29f*air+.033f*depth));
}

static void setup(void) {
    shadows();
    skylight();
    project(windmarks, .65f, 145.f, fminf(2880.f,1.66f/pixel), 0, skyline, lens);
    project(peaks, 147.f, 481.f, fminf(2480.f,1.36f/pixel), 0, skyline, lens);
}

// The second belt is a tilted stream of ice outside a warmer, broader
// debris disc. Radii, moon positions and shadows share the same coordinates.
static const V axes[2]={{0,1,.315f,0},{-.235f,1,.225f,0}};
static const V satellites[2]={{-1.962f,.107f,.225f,0},{-2.39f,-.36f,.18f,0}};
static const float radius[2]={.071f,.035f};

static float ribbon(float r, float a, float b, float softness) {
    return sm(a-softness,a+softness,r)*sm(b+softness,b-softness,r);
}

static float opacity(float r, int orbit, float blur) {
    if (r<1.02f || r>2.99f) return 0;
    float t;
    if (orbit==0) {
        t=.067f*ribbon(r,1.16f,1.69f,blur+.081f)
         +.46f*ribbon(r,1.261f,1.29f,blur)
         +.46f*ribbon(r,1.355f,1.497f,blur)
         +.36f*ribbon(r,1.57f,1.587f,blur)
         +.48f*ribbon(r,1.807f,1.846f,blur)
         +.49f*ribbon(r,1.87f,1.874f,blur);
        t*=1.f-.86f*ribbon(r,1.418f,1.435f,blur);
    } else {
        t=.071f*ribbon(r,2.23f,2.78f,blur+.14f)
         +.76f*ribbon(r,2.28f,2.301f,blur)
         +.53f*ribbon(r,2.32f,2.328f,blur)
         +.36f*ribbon(r,2.539f,2.623f,blur+.014f)
         +.71f*ribbon(r,2.63f,2.638f,blur)
         +.21f*ribbon(r,2.665f,2.68f,blur);
    }
    if (t<.001f || blur>.01f) return t;
    float grooves=.62f*(n2(48.f*r,8.1f)-.5f)+.41f*(n2(198.f*r,3.2f)-.5f)
                 +.36f*(n2(493.f*r,2.3f)-.5f)+.18f*(n2(382.f*r,2.f)-.5f);
    return sat(t*(1.f+grooves*sm(.01f,.0006f,blur)));
}

static float eclipse(V p, V sun) {
    float transmit=1;
    for (int i=0; i<2; i++) {
        float dist=-dot(p,axes[i])/dot(sun,axes[i]);
        if (dist>0) {
            float blocked=opacity(len(p+dist*sun),i,.016f*dist);
            transmit*=sq(1.f-.94f*blocked);
        }
        V moon=satellites[i]-p;
        float travel=dot(moon,sun);
        if (travel>0) {
            float d=len(moon-sun*travel);
            transmit*=sm(radius[i]-.014f*travel,radius[i]+.014f*travel,d);
        }
    }
    return transmit;
}

// Advect the cloud deck round each storm's own pole. Deflection is strongest
// near the eye and falls continuously to zero beyond the spiral arms.
static V cyclone(V p, V pole, float width, float angle) {
    float z=dot(p,pole);
    float d=(2.f-2.f*z)/sq(width);
    if (d>1.f) return p;
    float spin=angle*sq(1.f-d)/(1.f+3.f*d);
    V a=pole*z;
    return a+cosf(spin)*(p-a)+sinf(spin)*cross(pole,p);
}

static V atmosphere(V p, V sun) {
    float mu=dot(p,sun);
    float light=sm(-.078f,.064f,mu)*(.055f+1.1f*sqrtf(sat(mu)));
    float direct=eclipse(p,sun)*light;
    float edge=expf(-5.4f*p[2]);
    V shade=linear(mix(BACKGROUND,BLUE,.077f+.072f*(p[1]+.4f)-.043f*p[0]));
    V result=shade;
    if (light>.0f) {
        V eye=norm(v(-.577f,.545f,.619f));
        V q=p*28.f;
        V drift=v(fbm3(q-7.8f,4),fbm3(q+3.11f,4),fbm3(q,4))-.5f;
        V flow=norm(p+.043f*drift);
        flow=cyclone(flow,norm(v(-.31f,.53f,.807f)),.186f,-2.4f);
        flow=cyclone(flow,eye,.451f,7.2f);
        flow=cyclone(flow,norm(v(-.874f,.014f,.484f)),.217f,-7.3f);
        flow=cyclone(flow,norm(v(-.172f,.906f,.43f)),.282f,-8.1f);
        flow=cyclone(flow,norm(v(-.94f,-.302f,.13f)),.174f,7.1f);
        flow=cyclone(flow,norm(v(-.786f,-.212f,.575f)),.144f,3.82f);
        flow=cyclone(flow,norm(v(-.492f,-.146f,.858f)),.191f,-4.67f);
        flow=cyclone(flow,norm(v(-.643f,.41f,.646f)),.122f,-5.f);
        flow=cyclone(flow,norm(v(-.647f,.613f,.44f)),.134f,4.f);
        float radius=len(eye-p);
        float bank=dot(flow,norm(axes[0]));
        float shear=bank+.118f*(fbm3(flow*7.f,5)-.5f)+.026f*(fbm3(p*26.f,4)-.5f);
        float stream=fbm(shear*34.f,flow[0]*6.7f+1.4f,5);
        float ribbon=fbm(shear*114.f,flow[2]*23.f+4.2f,4);
        // High clouds float above the sheared layers. A short light-space
        // offset picks out their sunward edges without winding the small
        // features many times around a cyclone.
        V high=p*43.f+drift*1.7f;
        float froth=fbm3(high,5);
        float billow=fbm3(high+sun*.29f,4);
        float ramp=sm(.36f,.65f,froth);
        float relief=1.f+.64f*(froth-billow);
        float front=sm(.28f,.73f,fbm3(p*19.f+drift,4));
        float belt=.69f*n2(8.7f*shear,3.51f)+.31f*stream;
        float deck=sm(.21f,.79f,belt+.35f*(stream-.5f)+.23f*(ribbon-.5f));
        deck=mix(deck,ramp,.065f+.115f*front);
        float spiral=sm(.18f,.065f,radius);
        deck=mix(deck,.9f+.16f*(froth-.5f),.72f*spiral);
        deck*=sm(.014f,.052f,radius);
        V cloud=mix(mix(SELECTION,BLUE,.45f),CYAN,deck);
        cloud=mix(cloud,mix(BRIGHT_CYAN,FOREGROUND,.42f),sm(.52f,.8f,stream+.54f*(belt-.5f)+.165f*(ramp-.5f))*(.97f-.46f*front));
        cloud=mix(cloud,BRIGHT_CYAN,.53f*spiral*sm(.028f,.051f,radius));
        float albedo=relief*(.95f+.59f*(froth-.5f)+.34f*(stream-.5f)+.29f*(ribbon-.5f));
        result+=linear(cloud)*(albedo*(direct+.038f*light));
    }
    result+=linear(BLUE)*.042f*expf(-2.91f*p[2]);
    result+=linear(MAGENTA)*(.057f*edge+.095f*light*edge);
    result+=linear(FOREGROUND)*(.81f*light*edge);
    result+=linear(BRIGHT_CYAN)*(.095f+1.2f*light)*expf(-29.f*p[2]);
    return result;
}

static V moonlight(V p, V sun, int moon) {
    float size=1.f-.4f*moon;
    float basins=fbm3(p*2.3f+1.5f+17.f*moon,4);
    float ore=.4f*basins+.6f*fbm3(p*8.2f,5);
    float crag=fbm3(p*21.f+7.61f,4);
    float mu=dot(p,sun)+.33f*(crag-.5f)+.17f*(ore-.5f);
    // Curved crater walls brighten on the far side and occlude the sun
    // on the near side. Project in the local tangent plane of each basin.
    for (int k=0; k<36; k++) {
        float x=hash(k,715+moon)*1.4f-1.f, y=hash(k,338-moon)*2.f-1.f;
        if (x*x+y*y>.99f) continue;
        V centre=v(x,y,sqrtf(1.f-x*x-y*y));
        float radius=.04f+.17f*sq(hash(k,9+moon));
        float d=len(centre-p)/radius;
        if (d>1.36f) continue;
        float slope=dot(sun,centre-p)/radius;
        float rim=sm(1.35f,1.f,d)*sm(.76f,1.f,d);
        mu+=slope*(.45f*sm(1.1f,.86f,d)-.38f*rim);
        ore+=.14f*rim-.088f*sm(.98f,.78f,d);
    }
    V rock=mix(MUTED,FOREGROUND,sm(.21f,.79f,ore));
    float lit=sat(mu)*(.2f+1.03f*ore+.51f*(crag-.5f));
    return linear(BACKGROUND)+linear(rock)*(lit+.006f)
        +linear(BRIGHT_YELLOW)*expf(-12.f*p[2])*(.25f+1.23f*sat(mu))*size;
}

static V system_light(float x, float y, V sky) {
    float a=(x-.343f)/.307f, b=(y-.072f)/.307f;
    float u=.921061f*a-.389418f*b, w=.389418f*a+.921061f*b;
    float d=u*u+w*w;
    V sun=norm(v(-.94f,-.114f,-.275f));
    float glow=sat(.17f+sun[0]*u+sun[1]*w);
    sky+=linear(FOREGROUND)*(.13f*glow)*expf(-17.f*fabsf(d-1.f));
    sky+=linear(BLUE)*(.011f+.039f*glow)*expf(-2.3f*fabsf(d-1.f));
    float front=d<1.f ? sqrtf(1.f-d) : -4.f;
    if (d<1.f) sky=atmosphere(v(u,w,front),sun);
    for (int i=0; i<2; i++) {
        V m=satellites[i];
        float s=(u-m[0])/radius[i], t=(w-m[1])/radius[i];
        float q=1.f-s*s-t*t;
        if (q>0 && m[2]+radius[i]*sqrtf(q)>front) {
            front=m[2]+radius[i]*sqrtf(q);
            sky=moonlight(v(s,t,sqrtf(q)),sun,i);
        }
    }
    float z[2]={-w/axes[0][2],-(axes[1][0]*u+w)/axes[1][2]};
    for (int k=0; k<2; k++) {
        int i=z[0]<z[1] ? k : 1-k;
        if (z[i]<=front) continue;
        V p=v(u,w,z[i]);
        float r=len(p);
        float alpha=opacity(r,i,.00029f);
        if (r>2.99f || r<1.02f) continue;
        float scatter=opacity(r,i,.056f);
        if (alpha<.001f && scatter<.001f) continue;
        float depth=fmaxf(0,-dot(p,sun));
        float light=sm(.95f,1.05f,len(p+sun*depth));
        V m=satellites[0]-p;
        light*=sm(.071f,.101f,len(m-sun*fmaxf(0,dot(m,sun))));
        float spectrum=n2(r*24.f,21.6f);
        V dust=mix(MAGENTA,FOREGROUND,.26f+.61f*spectrum);
        V ice=mix(BLUE,BRIGHT_CYAN,.28f+.72f*spectrum);
        V face=mix(.072f*linear(BLUE),linear(i ? ice : dust)*(.56f+.25f*glow),light);
        sky=mix(sky,face,alpha)+face*(.095f*scatter);
    }
    return sky;
}

static V night(float x, float y) {
    float h=y-skyline;
    float fade=expf(-4.2f*fmaxf(h,0));
    float west=expf(-2.1f*sq(x+.58f));
    V twilight=mix(BLUE*.73f,MAGENTA*.74f,.62f*west);
    V air=mix(twilight,mix(ORANGE,BRIGHT_RED,.35f),.92f*west*expf(-6.4f*h));
    float cloud=fbm(2.7f*x+14.f,6.f*y+1.f,7);
    float nebula=fbm(8.f*x-3.f*y,13.f*y+5.f*x+3.f*cloud,8);
    V c=BACKGROUND+BLUE*(.16f*fade+.14f*sq(cloud));
    c+=mix(MAGENTA,BLUE,cloud)*sq(sm(.34f,.86f,nebula))*(.09f+.15f*cloud);
    c+=stars(x,y)*(.78f+1.6f*sq(nebula));
    c=system_light(x,y,linear(c));
    // Forward-scattered sunset picks out low, ragged veils of airborne dust.
    float veil=0;
    if (h<.31f) {
        float w=23.f*h+2.f*cloud;
        float streak=fbm(8.2f*x+18.f,w,7)+.19f*(fbm(42.f*x,w*7.f,5)-.5f);
        veil=sm(.45f,.77f,streak)*sm(.31f,.04f,h)*sm(.01f,.085f,h);
    }
    float transmittance=expf(-.037f*fmaxf(0,1.f/(h+.052f)-1.55f));
    c=c*transmittance+linear(air)*sq(fade)*(.84f+.13f*veil);
    c+=linear(FOREGROUND)*(.92f*expf(-23.f*h-5.f*sq(x+.63f)));
    c+=veil*(.066f*linear(MAGENTA)+.095f*linear(FOREGROUND)*west);
    return display(c);
}

static V scene(float x,float y) {
    Hit hit=*lookup(x,y);
    if (!hit.z) return night(x,y);
    if (hit.z>146.f) return mountains(x,y,hit);
    float z=hit.z, u=x*z/lens;
    V n=norm(v(-hit.du,1.f,-hit.dz));
    V light=norm(v(-1.f,.303f,.438f));
    V sky=terrain_light(u,z);
    float nl=dot(n,light), slope=horizon_at(u,z);
    float shade=sm(.355f,.251f,slope);
    float ao=sat(1.f-1.83f*sky[0]);
    // Cool fill from the giant and the sky, copper light reflected from the
    // lee of the next dune. Airborne dust warms the low-angle sunlight.
    float facing=sat(dot(n,norm(v(.59f,.37f,1.f))));
    V fill=linear(BLUE)*(.028f+.122f*facing)*ao;
    fill+=linear(MAGENTA)*.044f*sat(.75f-.48f*n[0]-4.2f*sky[2]);
    fill+=linear(ORANGE)*(.68f*sky[1]+.006f)*(1.f-.48f*shade);
    V sand=mix(RED,ORANGE,.54f+.46f*sm(.03f,.62f,nl));
    sand=mix(sand,FOREGROUND,.65f*sm(.22f,.95f,nl));
    V sun=linear(sand)*(sat(nl)*1.08f*shade);
    float grazing=1.f-sat(dot(n,norm(v(-x,skyline-y,-lens))));
    fill+=linear(BRIGHT_BLUE)*(.009f+.041f*sq(grazing))*ao*sat(.57f+1.48f*n[0]);
    sun+=linear(FOREGROUND)*(.038f+.21f*sq(grazing))*shade*sat(nl);
    float height=(y-skyline)*z/lens;
    V point=v(u,height,z);
    float relief=sm(21.f,9.f,z)*(height-dunes(u,z))/.00167f;
    float powder=sat(.46f+.58f*relief);
    float ambient=sat(.5f+.91f*n[0]-.38f*n[2]);
    fill+=linear(BRIGHT_BLUE)*(.006f+.026f*ambient)*powder*ao;
    float fine=fbm(u*5.67f+54.2f,z*6.93f,4);
    float mineral=fbm3(point*76.4f,4);
    float exposure=.85f+.16f*fine+.26f*(mineral-.5f)+.11f*powder;
    float glint=sm(.64f,.84f,fbm3(point*38.4f+16.f,4));
    exposure+=glint*(.16f+.29f*mineral)*sm(11.f,3.4f,z);
    V c=(fill+sun)*exposure;
    float west=expf(-2.f*sq(x+.65f));
    V dust=mix(MUTED*.86f,MAGENTA*.81f,.53f+.4f*sinf(-2.f*x));
    dust+=ORANGE*(.36f*west);
    float fog=sat(1.f-expf(-.018f*fmaxf(0,z-2.7f)));
    // Integrate the warm, sunlit layer of drifting sand. Each segment of
    // the sight line sees a different amount of the setting sun.
    float volume=0;
    for (int i=0; i<9; i++) {
        float t=1.f-sq((i+.5f)/9.f);
        float height=(y-skyline)*z*t/lens-dunes(u*t,z*t);
        float lit=sm(.39f,.22f,horizon_at(t*u,t*z)-.24f*height);
        volume+=lit*expf(-3.9f*fabsf(height))*((2.f*i+1.f)/81.f);
    }
    c+=linear(FOREGROUND)*(.62f+.31f*west)*volume*sm(1.f,36.f,z)*.067f;
    return display(mix(c,linear(dust),fog*(.27f+.73f*fog)));
}
