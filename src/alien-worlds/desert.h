// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Two setting suns. The same sandstone meshes are drawn three times, as seen
// from the camera and from each sun. Depth in a sun's image gives the length
// of the shadow ray, so a shadow can soften with distance from its caster.

static const float horizon = -.044f;
static const V suns[] = {{.328f,.192f,1,0},{-.488f,.145f,1,0}};
static int dw, dh, sw, sh;
static float *depth, *sunDepth[2], sunScale;
static uint32_t *surface;

static void *buffer(size_t n, size_t size) {
    void *p = calloc(n,size);
    if (!p) { perror("desert buffer"); exit(1); }
    return p;
}

static inline V sun_view(V p, int light) {
    V q = p - suns[light]*p[2];
    return v((q[0]+(light ? -5.f : 5.f))*sunScale+sw*.5f,
             (q[1]+1.f)*sunScale+sh*.5f, p[2]);
}

// Rasterize triangles from a strip. The camera stores inverse depth and
// perspective-correct normals. Sunlight has an orthographic projection.
static inline void draw_face(V a, V b, V c, V na, V nb, V nc, unsigned sand, int light) {
    int camera = light<0, w = camera ? dw : sw, h = camera ? dh : sh;
    int count = camera ? samples : 1;
    float *z = camera ? depth : sunDepth[light];
    int x0 = fmaxf(0,floorf(fminf(a[0],fminf(b[0],c[0]))));
    int x1 = fminf(w-1,floorf(fmaxf(a[0],fmaxf(b[0],c[0]))));
    int y0 = fmaxf(0,floorf(fminf(a[1],fminf(b[1],c[1]))));
    int y1 = fminf(h-1,floorf(fmaxf(a[1],fmaxf(b[1],c[1]))));
    if (x1<x0 || y1<y0) return;
    V u = b-a, t = c-a;
    float area = u[0]*t[1]-u[1]*t[0];
    if (fabsf(area)<1.e-9f) return;
    float r = 1.f/area;
    for (int j=y0; j<=y1; j++) for (int i=x0; i<=x1; i++) {
        int base = (j*w+i)*count;
        for (int k=0; k<count; k++) {
            float x = (i-a[0])+(k+.5f)/count;
            float y = (j-a[1])+(camera ? sample_y(k) : .5f);
            float f = (x*t[1]-y*t[0])*r;
            float g = (y*u[0]-x*u[1])*r;
            float e = 1.f-f-g;
            if (f<-.00001f || g<-.00001f || e<-.00001f) continue;
            float d = e*a[2]+f*b[2]+g*c[2];
            if (d<=z[base+k]) continue;
            z[base+k] = d;
            if (camera) {
                V n = na*(e*a[2])+nb*(f*b[2])+nc*(g*c[2]);
                n = n*(510.f/sqrtf(dot(n,n)+1.e-18f))+511.f;
                surface[base+k] = (unsigned)n[0] | ((unsigned)n[1]<<10)
                                | ((unsigned)n[2]<<20) | (sand<<30);
            }
        }
    }
}

// Each patch is a regular net with either open or joined sides. Compute
// vertex normals on the undeformed grid topology, before projecting it.
static void patch(V *p, int cols, int rows, int kind) {
    int stride = cols+1, size = stride*(rows+1), sand = kind==1;
    V *n = buffer(size,sizeof(V)), *q = buffer(size,sizeof(V));
    for (int j=0; j<=rows; j++) for (int i=0; i<=cols; i++) {
        int a = j*stride+i;
        V u = p[a+(i<cols ? 1 : sand ? 0 : 1-cols)]-p[a-(i>0 ? 1 : sand ? 0 : 1-cols)];
        V t = p[a+(j<rows)*stride]-p[a-(j>0)*stride];
        V d = cross(t,u);
        n[a] = d*((kind==2 ? -1.f : 1.f)/sqrtf(dot(d,d)+1.e-24f));
    }
    for (int light=-1; light<2; light++) {
        for (int a=0; a<size; a++) {
            if (light<0) {
                float d = 1.f/p[a][2];
                q[a] = v(dw*.5f+dh*d*p[a][0],dh*(.5f-horizon-d*p[a][1]),d);
            } else q[a] = sun_view(p[a],light);
        }
        for (int j=0; j<rows; j++) for (int i=0; i<cols; i++) {
            int a = j*stride+i, b = a+1, c = a+stride, d = c+1;
            draw_face(q[a],q[b],q[c],n[a],n[b],n[c],sand,light);
            draw_face(q[d],q[c],q[b],n[d],n[c],n[b],sand,light);
        }
    }
    free(n);
    free(q);
    free(p);
}

static float valley(float x, float z) {
    float h = fbm(x*.29f,z*.33f,5)-.5f;
    float hummock = fbm(x*.93f+13.f,z*.9f,4)-.5f;
    return -2.f+(.32f+1.35f*sm(9,25,z))*h+.058f*hummock
        + (.09f+.8f*sm(8,23,z)+4.f*sm(25,90,z))*(fbm(x*.11f,z*.14f,4)-.5f);
}

static void basin(void) {
    int nx = dw>=1600 ? 1650 : 560, ny = nx;
    V *p = buffer((nx+1)*(ny+1),sizeof(V));
    for (int j=0; j<=ny; j++) {
        float z = 3.5f*expf(4.36f*j/ny);
        for (int i=0; i<=nx; i++) {
            float x = (i*1.86f/nx-.93f)*z;
            p[j*(nx+1)+i] = v(x,valley(x,z),z);
        }
    }
    patch(p,nx,ny,1);
}

// The sandstone has irregular bedding planes that continue across
// neighboring outcrops. Harder seams stand proud as the softer ones erode.
static float bed(V p) {
    return p[1]+.083f*n2(p[0]*.54f,p[2]*.46f)+.028f*p[0]-.041f*p[2];
}

// Alternating layers of hard capstone and soft sediment. Fractures
// continue only through adjacent beds, then shift at the next fault.
static float scour(V p) {
    float y = bed(p);
    float shelves = n2(y*3.1f,3.5f)+.31f*n2(y*15.4f,0);
    float grooves = fbm3(p*v(4.3f,1.3f,4.3f),3);
    float seam = sm(.22f,.025f,fabsf(sinf(8.3f*y+.68f*shelves+.14f*grooves)));
    float block = n3(p*v(.97f,.38f,1.15f));
    return .22f*(shelves-.65f)+.29f*(grooves-.5f)+.24f*(n3(p*1.3f)-.5f)
        +.17f*(sm(.42f,.56f,block)-.5f)-.062f*seam+.052f*(n3(p*15.7f)-.5f);
}

// Integrate the loss of skylight around small stones in the sand plane.
// A world-space map keeps the contact even when the stone hides the sand.
enum { GROUND = 3584 };
static float contacts[GROUND][GROUND];
static void contact(float x,float z,float width,float height,float aspect,float c,float s) {
    float a = (x+11)*160, b = (z-3)*160;
    float r = width*160, extent=2.6f*r;
    float density = .58f+.32f*sat(height/width);
    for(int j=fmaxf(0,b-extent);j<GROUND&&j<=b+extent;j++)
        for(int i=fmaxf(0,a-extent);i<GROUND&&i<=a+extent;i++) {
            float dx = (i-a)/r, dz = (j-b)/r;
            float d = sq(dx*c+dz*s)+sq((dz*c-dx*s)/aspect);
            contacts[j][i]=fmaxf(contacts[j][i],density*expf(-1.84f*fmaxf(0,sqrtf(d)-.74f)));
        }
}
static float shelter(float x,float z) {
    x=(x+11)*160;
    z=(z-3)*160;
    int i=(int)x, j=(int)z;
    if(i<0 || j<0 || i>=GROUND-1 || j>=GROUND-1) return 0;
    return mix(mix(contacts[j][i],contacts[j][i+1],x-i),
               mix(contacts[j+1][i],contacts[j+1][i+1],x-i),z-j);
}

// Buttresses and fluted pinnacles. Small fragments of the same stone
// collect near the foot of the bluff and weather into angular boulders.
static void butte(float x,float z,float width,float height,float aspect,float seed) {
    int pebble = height<.41f;
    float detail = (dw>=1600 ? 1480.f : 510.f)/z;
    int nx = fminf(465,10+width*detail*1.9f);
    int ny = fminf(410,5+height*detail*.8f);
    V *p = buffer((nx+1)*(ny+1),sizeof(V));
    float floor = valley(x,z), turn = TAU*hash(32,seed), ct = cosf(turn), st = sinf(turn);
    if (width<1.5f && z<25) contact(x,z,width,height,aspect,ct,st);
    float lean = hash(33,seed)-.5f, tilt = hash(34,seed)-.5f;
    if(pebble) {
        // Intersect a fan of rays with a dozen chipped planes, including
        // one tilted slab cap. Both sides of each flake go under the sand.
        V planes[13];
        for(int k=0;k<12;k++) {
            float theta=TAU*(k+.47f*hash(k+813,seed))/6;
            float slope=(k<6 ? -.2f : .75f)+.48f*(hash(k,seed)-.5f);
            planes[k]=norm(v(cosf(theta),slope,sinf(theta)))*(.97f+.58f*hash(seed,k+67));
        }
        planes[12]=v(lean*.91f,1.f,tilt*.87f);
        for(int j=0;j<=ny;j++) for(int i=0;i<=nx;i++) {
            float a=TAU*(i%nx)/nx, elevation=mix(-.53f,PI*.5f,(float)j/ny);
            float ca=cosf(a),sa=sinf(a),ce=cosf(elevation);
            V ray=v(ca*ce,sinf(elevation),sa*ce);
            float scale=.32f;
            for(int k=0;k<13;k++) scale=fmaxf(scale,dot(ray,planes[k]));
            V d=ray*((.97f+.075f*n3(ray*5.f+seed))/scale);
            float sx=d[0]*width, sz=d[2]*width*aspect;
            p[j*(nx+1)+i]=v(x+ct*sx-st*sz,floor+height*(d[1]-.081f),z+ct*sz+st*sx);
        }
        patch(p,nx,ny,0);
        return;
    }
    for (int j=0; j<=ny; j++) {
        float t = (float)j/ny;
        float u = fminf(t*1.13f,1.f);
        float y = floor+height*(u*1.35f-.35f);
        float crown = 1.f-sm(.793f+.085f*hash(seed,91),1,t);
        float taper = .62f+.28f*(1.f-u)+.52f*sm(.67f,.21f,u)+.19f*sm(.68f,.65f,u+.34f*lean)
              +.11f*sm(.88f,.87f,u+.23f*tilt)+.09f*n2(u*5.8f,seed);
        for (int i=0; i<=nx; i++) {
            float a = TAU*(i%nx)/nx;
            float s = sinf(a), c = cosf(a);
            float edge = 1.f/sqrtf(sqrtf(sq(sq(c))+sq(sq(s))));
            float r = (.98f+.33f*(n2(c*3.f+seed,s*3.f)-.5f)
                         +.21f*(n2(c*8.f+seed,s*8.f)-.5f))*edge*taper;
            float sx = c*r*width, sz = s*r*width*aspect;
            V d = v(ct*sx-st*sz,0,ct*sz+st*sx);
            V base = v(x+width*lean*u*.55f,y,z+width*tilt*u*.45f);
            V q = base+d;
            float amp = fminf(1.f,width*.83f);
            d *= 1.f+scour(q)*(amp/width);
            q = base+d*crown;
            q[1] += height*fminf(.42f,.045f/width+.022f+.075f*hash(seed,914))*
                (n2(c*2.4f,s*2.4f+seed)-.5f+tilt*c+lean*s)*crown;
            p[j*(nx+1)+i] = q;
        }
    }
    patch(p,nx,ny,0);
}

// Sweep an eroded cross section over a skewed arch. The legs spread out
// into talus and the underside narrows along a tilted fracture.
static void arch(V left,V right,float height,float width,float seed) {
    int nx = dw>=1600 ? 760 : 220, ny = nx*2;
    V *p = buffer((nx+1)*(ny+1),sizeof(V));
    V axis = norm(right-left), side = v(-axis[2],0,axis[0]), up = v(0,1,0);
    for (int j=0; j<=ny; j++) {
        float a = PI*(j/(float)ny-.5f);
        float s = sinf(a), c = cosf(a);
        V center = mix(left,right,s*.5f+.5f)+up*(height*c+.89f*s*c+.16f*sinf(8.f*a))
                 + side*(.69f*c*s+.47f*c);
        V radius = c*up+s*axis;
        float size = width*(.58f+.73f*sq(s)+.44f*n2(a*3.1f,seed)+.17f*s);
        for (int i=0; i<=nx; i++) {
            float t = TAU*(i%nx)/nx, cs = cosf(t), sn = sinf(t);
            V d = radius*(cs*size)+side*(sn*size*1.15f);
            V q = center+d;
            float r = .51f*(n3(q*.83f)-.5f)+scour(q)+.09f*sq(sn);
            p[j*(nx+1)+i] = center+d*(1.f+r/size);
        }
    }
    patch(p,nx,ny,2);
}

static void setup(void) {
    dh = lroundf(1.f/pixel);
    dw = dh*16/9;
    sw = dw>=1600 ? 7168 : 3328;
    sh = sw/2;
    sunScale = sw/37.f;
    depth = buffer(dw*dh*samples,sizeof(float));
    surface = buffer(dw*dh*samples,sizeof(uint32_t));
    for (int i=0; i<2; i++) sunDepth[i] = buffer(sw*sh,sizeof(float));

    basin();
    for (int i=0; i<61; i++) {
        float z = 38.f+145.f*hash(i,53);
        float x = (hash(i,58)-.5f)*2.f;
        float h = (.016f+.073f*hash(i,67))*(1.f-.46f*sm(.26f,0,fabsf(x)));
        butte(x*z,z,(.009f+.099f*sq(hash(i,61)))*z,h*z,.9f,130+i);
    }
    arch(v(-10,-2.9f,12.3f),v(-4.33f,-2.9f,22.1f),8.63f,1.02f,7);
    arch(v(13.1f,-3,34),v(21,-3,32),6.42f,.75f,8);
    static const float bluffs[][4] = {
        {-10,12.5f,2.0f,4.82f},{-8,11.9f,1.2f,3.2f},{-8,10.2f,.55f,2.37f},
        {-4.3f,22,1.54f,4.32f},{-3.1f,21.8f,.66f,3.93f},{-3.15f,20.9f,.48f,2.13f},
        {-2.15f,20.1f,.41f,1.58f},{-6.6f,8.7f,1.15f,1.83f},
        {18,22.6f,4.24f,8.53f},{14.2f,21.8f,.89f,5.67f},{15.9f,20.8f,1.2f,6.45f},
        {18,18.9f,2.9f,4.83f},{13.9f,18.9f,.87f,3.51f},
        {24,34,2.84f,6.68f},{13.2f,34,1.33f,3.1f},{11.3f,34,.61f,2.34f},
        {3.8f,36,2.f,3.62f},{2.2f,36,1.63f,3.42f},{.2f,39,.36f,2.8f},
        {-2.01f,8.02f,.25f,.67f},{-2.37f,8.23f,.155f,.385f},
        {4.92f,10.63f,.41f,.77f},{4.47f,10.24f,.27f,.41f},{5.41f,10.34f,.29f,.43f},
        {.48f,7.63f,.19f,.34f}
    };
    for (unsigned i=0; i<sizeof(bluffs)/sizeof(bluffs[0]); i++)
        butte(bluffs[i][0],bluffs[i][1],bluffs[i][2],bluffs[i][3],.76f,41+i);

    for (int i=0; i<7450; i++) {
        float z = 4.13f+17.f*sq(hash(i,391));
        float x = (hash(i,507)-.5f)*1.86f*z;
        float cluster = n2(x*1.58f,z*1.46f);
        float r = (.011f+.111f*sq(hash(i,803)))*(.17f+sq(cluster));
        r *= (i<3650 ? 1.f : .34f)*(1.f+2.9f*sm(.52f,.84f,fabsf(x/z)));
        butte(x,z,r,r*(.23f+.75f*sq(hash(i,811))),.44f+.58f*hash(71,i),i+256);
    }
}

static const float spiral[][2] = {
    {0,0},{-.18f,.17f},{.031f,-.35f},{.26f,.34f},{-.49f,-.09f},
    {.47f,-.30f},{-.16f,.59f},{-.31f,-.59f},{.67f,.25f},{-.70f,.29f},
    {.33f,-.72f},{.25f,.79f},{-.75f,-.43f},{.88f,-.19f},
    {-.53f,.79f},{-.13f,-.98f}
};

// Filter the shadow on the receiver's tangent plane to avoid self-shadowing.
static float visible(V p, V n, int light) {
    V c = sun_view(p,light);
    float border = fminf(fminf(c[0],sw-c[0]),fminf(c[1],sh-c[1]));
    if (border<36) return 1.f;
    float inv = 1.f/(sunScale*fmaxf(.077f,dot(n,suns[light])));
    float sx = n[0]*inv, sy = n[1]*inv;
    float *map = sunDepth[light];
    float distance=0, blockers=0;
    // Find blockers on both sides of an edge so the penumbra extends
    // continuously into the lit region. Each sun subtends a different arc.
    for (int k=0; k<13; k++) {
        int i=c[0]+spiral[k][0]*9, j=c[1]+spiral[k][1]*9;
        float d=map[j*sw+i]-p[2]+sx*(i+.5f-c[0])+sy*(j+.5f-c[1]);
        float weight=sm(.45f*inv,1.6f*inv,d);
        distance+=weight*d;
        blockers+=weight;
    }
    float penumbra=fminf(34.f,.74f+(light?.014f:.023f)*sunScale*distance/(.5f+blockers));
    float lit=0;
    // Rotate the disc between subpixel samples to integrate the two areas.
    float angle = TAU*(dh*p[0]/p[2]+.43f);
    float cs=penumbra*cosf(angle), sn=penumbra*sinf(angle);
    for (int k=0; k<16; k++) {
        float x = c[0]-.5f+spiral[k][0]*cs-spiral[k][1]*sn;
        float y = c[1]-.5f+spiral[k][1]*cs+spiral[k][0]*sn;
        int a = x, b = y;
        float h = p[2]+.32f*inv-(a+.5f-c[0])*sx-(b+.5f-c[1])*sy;
        float *m = map+b*sw+a;
        float upper = mix((float)(m[0]<h),(float)(m[1]<h-sx),x-a);
        float lower = mix((float)(m[sw]<h-sy),(float)(m[sw+1]<h-sx-sy),x-a);
        lit += mix(upper,lower,y-b);
    }
    return mix(1.f,lit/16.f,sm(36,100,border));
}

// Estimate the obstructed fraction of the sky from nearby depth samples.
static float ambient(V p, V n, int i, int j) {
    float ao = 0, radius = fminf(.47f/p[2],.048f)*dh;
    for (int k=1; k<16; k++) {
        float r = radius*(k/16.f);
        int x = i+lroundf(spiral[k][0]*r), y = j+lroundf(spiral[k][1]*r);
        if (x<0 || y<0 || x>=dw || y>=dh) continue;
        float iz = depth[(y*dw+x)*samples+samples/2];
        if (iz==0) continue;
        V d = v((x+.5f-.5f*dw)*pixel,.5f-horizon-(y+.5f)*pixel,1)/iz-p;
        float l2 = dot(d,d);
        ao += sat(dot(d,n)/sqrtf(.000001f+l2)-.09f)/(1.f+11.f*l2);
    }
    return .96f-.72f*sat(ao*.214f);
}

static float dust(float x,float y) {
    return fbm(x*3.f+2.5f*fbm(x*2.f,y*4.f,4),y*19.f,6);
}

static V dusk(float x,float y,float warm,float cool) {
    float alt = y-horizon;
    float air = expf(-4.f*alt);
    V sky = mix(BACKGROUND,BLUE*.57f,sm(.55f,.11f,alt));
    sky = mix(sky,mix(RED,ORANGE,.39f)*.72f,sm(.39f,.01f,alt));
    sky += (MAGENTA*.19f+ORANGE*.16f)*air;
    sky += stars(x,y)*sm(.14f,.48f,alt);
    sky = mix(sky,ORANGE*1.08f, .75f*expf(-warm*4.9f));
    sky = mix(sky,BLUE*1.18f,.75f*expf(-cool*5.3f));
    sky += ORANGE*(.44f*expf(-warm*6.f))+BLUE*(.53f*expf(-cool*4.7f));
    float a = warm/.058f, b = cool/.031f;
    sky += BRIGHT_YELLOW*(.28f*expf(-2.8f*fabsf(a-1.f)))+
           BRIGHT_BLUE*(.29f*expf(-2.8f*fabsf(b-1.f)));
    sky = mix(sky,mix(BRIGHT_YELLOW,ORANGE,.57f*sm(.18f,.074f,alt))*(1.5f-.18f*sq(a)),sm(1.009f,.987f,a));
    sky = mix(sky,BRIGHT_CYAN*1.41f,sm(1.012f,.986f,b));

    float vapor = fbm(x*24.7f,alt*89.f,5);
    float v1 = alt+.015f*sinf(x*7.f+alt*6.f)+.007f*(vapor-.5f);
    float f = dust(x,v1*1.23f);
    float fine = fbm(x*14.f,v1*135.f+f*2.f,5);
    float veil = fbm(x*56.f+vapor*2.f,v1*216.f+f*2.6f,4);
    float c = f+.41f*(fine-.5f)+.11f*(veil-.5f)+.1f*(fbm(x*4.f,alt*4.f,4)-.5f);
    float cloud = sm(.52f,.73f,c)*sm(.53f,.32f,alt)*sm(.01f,.096f,alt);
    V edge = mix(BRIGHT_RED,FOREGROUND,sm(.33f,.1f,alt));
    V shade = mix(MAGENTA*.49f,LIGHTER_BACKGROUND,.58f);
    V plume = mix(edge,shade,sm(.54f,.68f,c))*(.2f+air+.42f*expf(-warm*4.f));
    sky = mix(sky,plume,.69f*cloud*(.27f+.73f*sm(.01f,.11f,fminf(warm-.055f,cool-.031f))));
    float streak = fbm(x*6.3f+fine,alt*72.f+f*5.f,5);
    float cirrus = sm(.47f,.68f,streak)*sm(.56f,.27f,alt)*sm(.12f,.32f,alt);
    sky = mix(sky,mix(BRIGHT_RED,MAGENTA,sm(.2f,.5f,alt)),cirrus*.19f);
    sky += ORANGE*(.31f*expf(-15.f*warm))+BRIGHT_BLUE*(.17f*expf(-17.f*cool));
    return sky;
}

static V scene(float x,float y) {
    int ix = (int)((x*dh+dw*.5f)*samples);
    int j = (int)((.5f-y)*dh);
    int k = j*dw*samples+ix;
    float warm = sqrtf(sq(x-suns[0][0])+sq(y-horizon-suns[0][1]));
    float cool = sqrtf(sq(x-suns[1][0])+sq(y-horizon-suns[1][1]));
    float iz = depth[k];
    if (iz==0) return dusk(x,y,warm,cool);

    uint32_t mat = surface[k];
    int sand = mat>>30;
    V p = v(x,y-horizon,1)/iz;
    V n = norm(v(mat&1023,(mat>>10)&1023,(mat>>20)&1023)-510.5f);
    float occlusion = ambient(p,n,ix/samples,j);
    float albedo, texture, rim;
    V bump;
    float contactShade = 1.f;
    if (sand) {
        float u = p[0], t = p[2];
        contactShade=1.f-shelter(u,t);
        float flow = fbm(u*.97f,t*.73f,5);
        float ripples = t*22.f+u*7.f+flow*11.f+fbm(u*3.f,t*4.f,3)*2.f;
        float grit = fbm(u*42.f,t*42.f,4);
        // Wind sorts fine sand into lighter stripes around darker gravel.
        float fine = sm(.007f,.0015f,pixel*t);
        float chips = n2(u*159.f+flow*5,t*117.f+grit)*fine;
        float flecks = sm(.71f,.87f,chips)*sm(.47f,.68f,grit+.1f*flow);
        float grain = n2(193.f*u+2.4f*grit,t*161.f+4.2f*grit);
        float relief = sm(.35f,.64f,flow)*sm(.023f,.004f,p[2]*pixel);
        float slope = relief*(sinf(ripples)+.39f*sinf(2.f*ripples));
        slope += fine*(.6f*(grain-.5f)+.3f*(grit-.5f));
        float hardpan = fbm(u*6.1f,t*7.f,4);
        float crust = sm(.27f,.41f,flow)*sm(.57f,.32f,flow);
        float fissure = sm(.041f,.007f,fabsf(hardpan+grit*.07f-.49f))*crust;
        float ridge = fbm(u*14.f+flow*3.7f,t*24.f+flow*5.2f,3);
        albedo = .61f+.41f*(flow-.5f)+.091f*(grit-.5f);
        texture = .9f+.21f*(grit-.5f)+.2f*(hardpan-.5f)+.17f*(ridge-.5f)-.23f*fissure+.25f*(grain-.5f)*fine-.37f*flecks;
        bump = v(.032f*slope+.07f*(ridge-.5f),0,.079f*slope+.092f*(grit-.5f)+.063f*(grain-.5f)*fine);
        rim = .16f;
    } else {
        float f = fbm3(p*7.4f,5), yb = bed(p)+.031f*f;
        float seams = n2(yb*18.f+f*.7f,16.f);
        float ribs = n2(3.5f*yb,3.2f);
        float grunge = fbm3(p*v(27,11,27),4);
        float fractures = fbm3(p*v(5.5f,1.3f,5.5f),4);
        float crevice = sm(.041f,.012f,fabsf(fractures+.049f*f-.509f));
        float lines = n2(yb*92.f+grunge*1.61f,f*1.5f);
        float chips = fbm3(p*112.f,3);
        albedo = .43f+.18f*seams+.18f*ribs+.36f*(f-.5f);
        texture = .82f+.38f*(grunge-.5f)+.48f*(f-.5f)+.19f*(seams-.5f)+.18f*(ribs-.5f)
                  +.16f*(lines-.5f)-.31f*crevice*sm(.56f,.31f,f)+.47f*(chips-.5f);
        bump = v(.31f*(grunge-.5f),.26f*(seams-.5f)+.15f*(lines-.5f),.29f*(f-.5f));
        float layer=yb*8.3f+.63f*ribs+.19f*grunge;
        float lip=sinf(layer);
        float ledge=sm(.26f,.025f,fabsf(lip))*(.24f+seams);
        float joint=p[0]*1.72f+p[2]*2.76f+p[1]*.46f+1.42f*f+.3f*grunge;
        float split=sm(.14f,.025f,fabsf(sinf(joint)))*sm(.38f,.6f,fractures);
        texture*=1.f-.35f*ledge-.49f*split+.14f*sm(.67f,.82f,chips);
        bump[1]+=.4f*lip*cosf(layer)*sm(.53f,.16f,fabsf(lip))+.41f*(lines-.5f);
        bump[0]+=.52f*(chips-.5f)+split*cosf(joint)*.45f;
        rim = .27f;
    }
    V normal = norm(n+bump);
    float lambert[2];
    for (int s=0; s<2; s++) {
        float nl = dot(normal,suns[s]);
        float angle = dot(n,suns[s]);
        float l = fmaxf(0,.025f+mix(nl,angle,.4f*sm(18,45,p[2])))*sm(-.048f,.16f,angle);
        lambert[s] = l>0 ? sqrtf(l)*visible(p,n,s) : 0;
    }
    float facing = normal[1];
    float edge = sq(sat(1.f+dot(norm(p),normal)))*mix(1.f,.49f,sm(19,36,p[2]));
    float skyView=sat(.46f+.54f*facing);
    // Sky dome and light returned by the warm floor reach the shadow side
    // of each outcrop. Darken narrow joints and cavities in both terms.
    V skylight=linear(mix(SELECTION,MUTED,.47f))*(.045f+.22f*skyView);
    V bounce=linear(mix(BROWN,BRIGHT_RED,.46f))*(.024f+.055f*(1.f-skyView));
    V shade=(skylight+bounce)*sq(occlusion);
    V direct=linear(ORANGE)*sq(lambert[0]*1.91f)
             +linear(BLUE)*sq(lambert[1]*1.77f);
    V light=shade+direct*sq(albedo+edge*rim);
    V rock=display(light*(sq(texture)*contactShade));
    // Integrate the shaft through sunlit dust in front of this surface.
    // Sample another depth interval on each subpixel ray.
    float jx=x*dh-floorf(x*dh);
    float limit=fminf(p[2],39.f);
    V shaft=v(0,0,0);
    for(int s=0;s<2;s++) {
        V a=sun_view(v(0,0,0),s);
        V b=sun_view(v(x,y-horizon,1)*limit,s);
        V step=(b-a)/10.f;
        V q=a+step*jx;
        float sum=0;
        for(int r=0;r<10;r++,q+=step) {
            int i=q[0],j=q[1];
            if(i<0 || i>=sw || j<0 || j>=sh || sunDepth[s][j*sw+i]<q[2])
                sum+=1.f-.05f*r;
        }
        float phase=1.f/(1.f+sq((s?cool:warm)*3.7f));
        shaft+=(s?BRIGHT_BLUE:FOREGROUND)*(phase*(sum*.1f-.14f));
    }
    rock+=shaft*(.18f*limit/39.f);
    float fog = 1.f-expf(-.013f*fmaxf(0,p[2]-5.2f));
    float h = sm(.21f,-.047f,y);
    V haze = mix(BLUE*.47f,mix(RED,ORANGE,.17f)*.84f,h);
    haze += (MAGENTA*.22f+ORANGE*.31f*expf(-warm*4.f)+BLUE*.43f*expf(-cool*4.f))*h;
    float veil = dust(x*1.56f,y*2.12f);
    float low = sm(.03f,-.11f,y)*sm(-.29f,-.13f,y)*sm(9.f,28.f,p[2]);
    float gust = fbm(x*5.f,y*112.f+veil*4.1f,5);
    float mist = sm(.41f,.82f,gust*.59f+veil*.41f);
    rock = mix(rock,mix(MAGENTA,ORANGE,sm(-.29f,.29f,x)),low*mist*.34f);
    fog *= .62f+.36f*h+.41f*(veil-.5f);
    rock = mix(rock,haze,sat(fog));
    return rock+ORANGE*(.29f*expf(-12.f*warm))+BRIGHT_BLUE*(.13f*expf(-13.f*cool));
}
