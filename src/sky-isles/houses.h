// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Model both buildings in metres. Subassemblies have their own origin
// and horizontal bearing so even small fittings follow the parent yaw.
namespace dwell {
struct Frame {
    V origin, right, up, front;
    float scale;
    Frame(V p, float s): origin(p), right(X*s), up(Y*s), front(Z*s), scale(s) {}
    V dir(V p) const { return right*p.x + up*p.y + front*p.z; }
    V pos(V p) const { return origin + dir(p); }
    Frame local(V p, float yaw=0) const {
        Frame f = *this;
        float c = cosf(yaw), s = sinf(yaw);
        f.origin = pos(p);
        f.right = right*c - front*s;
        f.front = right*s + front*c;
        return f;
    }
    void slab(V c, V size, V col, int mat=WOOD) const {
        box(pos(c), right*(size.x*.5f), up*(size.y*.5f), front*(size.z*.5f), col, mat);
    }
    void post(V a, V b, float w, float d, V col, int mat=WOOD) const {
        V axis = norm(b-a);
        V side = norm(cross(axis, fabsf(axis.z)>.99f ? X : Z));
        box(pos((a+b)*.5f), dir((b-a)*.5f), dir(side*(w*.5f)),
            dir(cross(side,axis)*(d*.5f)), col, mat);
    }
    void pipe(V a, V b, float r, V col, int mat=METAL, int sides=8) const {
        tube(pos(a),pos(b),r*scale,r*scale,sides,col,mat);
    }
    void dome(V c, V rad, V col, int mat=METAL, int sides=10) const {
        ball(pos(c),rad*scale,sides,col,mat);
    }
    void panel(V a,V b,V c,V d,V col,int mat=WOOD) const {
        quad(pos(a),pos(b),pos(c),pos(d),col,mat);
    }
    // A few tapered splits along the exposed face of each board.
    void splits(V start, V end, float span, V stain) const {
        V n = norm(cross(end-start,Z));
        for (int j=0;j<3;j++) {
            float t = rnd(0,.82f), r = rnd(.06f,.17f);
            V p = mix(start,end,t)+n*(rnd(-.35f,.35f)*span);
            V q = p+(end-start)*r;
            tri(pos(p),pos(q+n*(span*.055f)),pos(q-n*(span*.032f)),stain*rnd(.6f,1.2f),WOOD);
        }
    }
};

static const V iron = DARKER_BACKGROUND*.65f;
static const V brass = mix(YELLOW,BROWN,.57f);
static const V cedar = mix(BROWN,ORANGE,.11f);
static const V oak = BROWN*.53f;
static const V pine = mix(BROWN,YELLOW,.28f);
static const V slate = mix(BACKGROUND,BLUE,.072f);
static const V lime = mix(FOREGROUND,LIGHT_FOREGROUND,.3f);
static const V flame = mix(ORANGE,YELLOW,.30f);
static const V oxide = mix(RED,BROWN,.6f)*.71f;

// Glass in thin-walled wooden sashes. Each pane is individually lit.
static void sash(Frame f,float w,float h,int nx,int ny,float intensity) {
    f.slab({0,h*.5f,-.028f},{w+.16f,h+.14f,.13f},oak*.35f);
    for (int i=0;i<nx;i++) for (int j=0;j<ny;j++) {
        float y = h*(j+.5f)/ny;
        V c = mix(ORANGE,YELLOW,rnd(.02f,.47f))*ORANGE * (rnd(1.22f,1.53f)*intensity*(1.26f-.52f*y/h));
        f.slab({w*((i+.5f)/nx-.5f),y,.042f},{w/nx,h/ny,.02f},c,GLOW);
    }
    for (int i=0;i<=nx;i++) {
        bool edge = i==0 || i==nx;
        f.slab({w*(float(i)/nx-.5f),h*.5f,.077f},
               {edge?.09f:(i*2==nx?.067f:.033f),h+.12f,edge?.13f:.066f},edge?cedar:oak);
    }
    for (int i=0;i<=ny;i++) {
        bool edge = i==0 || i==ny;
        f.slab({0,h*i/ny,.068f},{w,edge?.10f:.031f,.079f},edge?cedar:oak);
    }
    f.slab({0,-.082f,.10f},{w+.32f,.10f,.30f},pine);
    f.slab({0,h+.089f,.08f},{w+.27f,.073f,.19f},pine);
}

static void door(Frame f, float h, float w, V wood) {
    f.slab({0,h*.5f,.024f},{w,h,.156f},oak*.45f);
    for (int i=0;i<7;i++) {
        float x = w*((i+.5f)/7-.5f);
        f.slab({x,h*.5f,.11f},{w*.138f,h,.065f},wood*rnd(.76f,1.10f));
        f.splits({x,.03f,.144f},{x,h-.026f,.144f},w*.142f,wood*.60f);
    }
    for (float s : {-1.f,1.f})
        f.slab({s*(w*.5f+.074f),h*.5f,.117f},{.142f,h+.075f,.21f},cedar);
    f.slab({0,h+.09f,.13f},{w+.43f,.18f,.232f},oak);
    for (float y : {h*.14f,h*.52f,h*.93f}) {
        f.slab({0,y,.165f},{w-.051f,.084f,.06f},oak);
        f.slab({-w*.341f,y,.20f},{w*.36f,.047f,.021f},iron,METAL);
        for (float x : {-.45f,-.22f,.43f})
            f.dome({x*w,y,.22f},{.016f,.016f,.012f},brass,METAL,6);
    }
    sash(f.local({0,h*.595f,.165f}),w*.56f,h*.248f,3,2,1.20f);
    f.slab({w*.37f,h*.442f,.16f},{.071f,.19f,.047f},iron,METAL);
    f.dome({w*.37f,h*.453f,.203f},{.045f,.045f,.065f},brass);
}

// An individual pitch, from the ridge toward the eaves. The backing
// boards show through at the gaps and at broken shingle corners.
static void roofFace(Frame f, float run, float half, float pitch, bool copper) {
    float length = run*sqrtf(1+pitch*pitch);
    V slope = norm(X-pitch*Y), n = norm(Y+pitch*X);
    auto sheet = [&](V c,float w,float h,float d,V col,int m) {
        box(f.pos(c),f.dir(slope*(w*.5f)),f.dir(n*(h*.5f)),f.front*(d*.5f),col,m);
    };
    sheet(slope*(length*.5f)-n*.105f,length,.18f,half*2,oak*.63f,WOOD);
    int nz = int(2*half/(copper?.54f:.285f)+.5f);
    float dz=2*half/nz;
    if (copper) {
        for (int i=0;i<nz;i++) {
            V c = slope*(length*.5f)+Z*((i+.5f)*dz-half);
            sheet(c,length,.075f,dz,slate*rnd(.72f,1.18f),METAL);
            sheet(c-Z*(dz*.5f),length,.15f,.044f,slate*1.22f,METAL);
        }
    } else {
        int rows = int(length/.26f+.7f);
        float dx = length/rows;
        for (int j=0;j<rows;j++) {
            float z=-half;
            for (int i=0;i<nz+(j&1);i++) {
                float next = (i==nz-1+(j&1))?half:((i+1-.5f*(j&1))*dz-half+rnd(-.018f,.018f));
                float x=(j+1)*dx+rnd(-.021f,.021f);
                V a = slope*(j*dx-.039f)+Z*(z+.002f);
                V b = slope*x+n*rnd(.052f,.077f)+Z*(z+.002f);
                V c = b+Z*(next-z-.004f)+slope*rnd(-.021f,.021f);
                V d = a+Z*(next-z-.004f);
                float moss = sm(.51f,.80f,noise(V{x*.81f,z*.81f,15}));
                V tile = mix(mix(slate,cedar,.134f),GREEN*.28f,moss*.47f)*rnd(.69f,1.24f);
                f.panel(a,b,c,d,tile);
                f.panel(b,c,c-n*.047f,b-n*.047f,tile*.57f);
                tri(f.pos(b),f.pos(b-n*.047f),f.pos(a),tile*.50f,WOOD);
                tri(f.pos(c),f.pos(c-n*.047f),f.pos(d),tile*.50f,WOOD);
                z=next;
            }
        }
    }
    f.slab(X*run-Y*(run*pitch+.068f),{.13f,.25f,half*2+.14f},oak);
    for (float s : {-1.f,1.f}) {
        V p = Z*(s*half);
        sheet(slope*(length*.5f)+p,length+.17f,.26f,.142f,cedar,WOOD);
        sheet(slope*(length*.5f)+p+n*.103f,length+.23f,.061f,.177f,pine,WOOD);
        sheet(slope*(length*.5f)+p-n*.077f+Z*(s*.072f),length+.11f,.031f,.019f,oak,WOOD);
    }
    for (int i=0;i<=nz/2;i++) {
        float z = (float(i)/(nz/2)-.5f)*(2*half-.42f);
        sheet(slope*(length*.80f)-n*.24f+Z*z,length*.439f,.14f,.13f,cedar,WOOD);
    }
}

static void gable(Frame f, float ridge, float pitch, float half, float depth, bool copper) {
    for (float a : {0.f,PI})
        roofFace(f.local(Y*ridge,a),half,depth,pitch,copper);
    f.slab(Y*(ridge+.076f),{.241f,.176f,depth*2+.34f},copper?slate:oak,copper?METAL:WOOD);
    f.slab(Y*(ridge+.168f),{.28f,.044f,depth*2+.42f},copper?slate*1.43f:pine,copper?METAL:WOOD);
}

// Offset flue blocks and projecting rain cap with an open chimney pot.
static void chimney(Frame f, float h) {
    int n = int(h/.18f);
    float dy=h/n;
    f.slab({0,h*.5f,0},{.66f,h,.68f},DARK_FOREGROUND,STONE);
    for (int i=0;i<n;i++) for (int j=0;j<4;j++) {
        Frame face = f.local({0,(i+.5f)*dy,0},j*PI*.5f);
        int count = 2 + ((i+j)&1);
        float w = .736f/count;
        for (int k=0;k<count;k++)
            face.slab({w*(k+.5f-count*.5f),0,rnd(.34f,.36f)},
                      {w-.009f,dy-.011f,.074f},mix(BROWN,LIGHT_FOREGROUND,rnd(.12f,.62f))*
                      (1-.47f*sm(n*.64f,n,float(i))),STONE);
    }
    f.slab(Y*h,{.91f,.127f,.938f},DARK_FOREGROUND,STONE);
    f.slab(Y*(h+.10f),{.843f,.113f,.878f},MUTED,STONE);
    f.pipe(Y*(h+.127f),Y*(h+.35f),.211f,oxide,STONE,14);
    f.pipe(Y*(h+.32f),Y*(h+.405f),.237f,oak,STONE,14);
    f.pipe(Y*(h+.404f),Y*(h+.415f),.187f,iron*.3f,STONE,14);
}

// Courses of individually dressed blocks on a curved and battered wall.
static float radius(float y) { return 3.89f-.098f*y+.00116f*y*y; }
static V radial(float a) { return X*sinf(a)+Z*cosf(a); }
static void collar(Frame f,float y,float h,float r,float top,V col,int mat=STONE) {
    tube(f.pos(Y*y),f.pos(Y*(y+h)),r*f.scale,top*f.scale,72,col,mat);
}
static void shaft(Frame f) {
    constexpr int rows=72;
    const float step=21.6f/rows;
    for (int j=0;j<rows;j++) {
        float y=j*step, h=step-.0095f;
        bool foot = j<6;
        bool band = j>=35 && j<51;
        V wash = band?oxide:(foot?DARK_FOREGROUND:lime);
        float r=radius(y)+(foot?.171f:0), t=radius(y+h)+(foot?.171f:0);
        collar(f,y-.001f,step+.002f,r-.046f,t-.046f,wash*(foot?.51f:.8f));
        int n=int(TAU*r/(foot?.83f:.66f)), offset=ri(n);
        float delta=TAU/n, a=delta*(offset+.56f*(j&1));
        for (int i=0;i<n;i++) {
            float b=delta*(offset+.56f*(j&1)+i+1+(i==n-1?0:rnd(-.145f,.145f)));
            float dr=rnd(-.012f,.012f);
            V u=radial(a+.005f/r),v=radial(b-.005f/r);
            V p=Y*y+u*(r+dr), q=Y*y+v*(r+dr);
            V s=Y*(y+h)+u*(t+dr), m=Y*(y+h)+v*(t+dr);
            float damp=noise(u*6.1f+Y*(y*.47f));
            V col=mix(wash,foot?BROWN:BACKGROUND,damp*(foot?.42f:.25f))*
                  (foot?rnd(.68f,1.23f):rnd(.93f,1.04f));
            f.panel(p,q,m,s,col,MASONRY);
            f.panel(p,s,s-u*.078f,p-u*.078f,col*.83f,STONE);
            f.panel(q,m,m-v*.078f,q-v*.078f,col*.83f,STONE);
            f.panel(s,m,m-v*.078f,s-u*.078f,col*.98f,STONE);
            if (!foot && rnd()<.20f) {
                // Ragged lower edge of a patch of water damage.
                float b0=rnd(.03f,.62f), b1=b0+rnd(.04f,.28f);
                V a0=mix(s,m,b0)+u*.002f,a1=mix(s,m,b1)+v*.002f;
                f.panel(a0,a1,a1+(q-m)*rnd(.18f,.67f),a0+(p-s)*rnd(.12f,.92f),
                        col*rnd(.78f,.93f),MASONRY);
            }
            a=b;
        }
    }
    collar(f,-.8f,1.02f,4.38f,4.28f,MUTED);
    collar(f,.22f,.23f,4.28f,4.04f,DARK_FOREGROUND);
    collar(f,1.79f,.205f,3.98f,3.73f,LIGHT_FOREGROUND);
    collar(f,1.995f,.08f,3.79f,3.76f,DARK_FOREGROUND);
    for (float y : {10.50f,15.30f})
        collar(f,y-.045f,.09f,radius(y)+.034f,radius(y)+.034f,oxide*.66f);
}

// Round-headed lights, with wedge-shaped stones forming each arch.
static void arched(Frame f, float w,float h,V stone,float intensity) {
    float r=w*.5f;
    f.slab({0,h*.5f,.055f},{w+.12f,h,.175f},iron,STONE);
    f.slab({0,h*.5f,.142f},{w,h,.026f},flame*intensity,GLOW);
    f.slab({0,h*.5f,.18f},{.046f,h,.073f},iron,METAL);
    for (float y : {h*.33f,h*.66f,h})
        f.slab({0,y,.172f},{w,.048f,.082f},iron,METAL);
    for (float s : {-1.f,1.f}) {
        f.slab({s*r,h*.5f,.16f},{.075f,h,.14f},oak);
        for (int i=0;i<5;i++) {
            f.slab({s*(r+.124f),(i+.5f)*h/5,.103f},{.195f,h*.2f-.016f,.294f},
                   stone*rnd(.75f,1.06f),STONE);
        }
    }
    f.slab({0,-.111f,.15f},{w+.625f,.182f,.47f},stone,STONE);
    f.slab({0,-.035f,.21f},{w+.694f,.072f,.459f},MUTED,STONE);
    V head={0,h,.158f};
    for (int i=0;i<11;i++) {
        auto arc = [](float a){return X*cosf(a)+Y*sinf(a);};
        V u=arc(i*PI/11), v=arc((i+1)*PI/11);
        tri(f.pos(head),f.pos(head+u*r),f.pos(head+v*r),flame*intensity*.82f,GLOW);
        if (i%3==1) f.pipe(head+Z*.017f,head+u*r+Z*.017f,.018f,iron,METAL,5);
        float R=r+(i==5?.34f:.22f);
        V c=i==5?lime:stone*rnd(.74f,1.03f);
        V a=head+u*r, b=head+v*r, m=head+v*R, n=head+u*R;
        V dz=Z*(i==5?.176f:.11f);
        f.panel(a+dz,b+dz,m+dz,n+dz,c,STONE);
        f.panel(a+dz,b+dz,b,a,iron,STONE);
        f.panel(m+dz,n+dz,n-Z*.32f,m-Z*.32f,c,STONE);
    }
}

static void rail(Frame f, float h, float r, int divisions) {
    for (int i=0;i<divisions;i++) {
        V a=radial(TAU*i/divisions)*r;
        V b=radial(TAU*(i+1)/divisions)*r;
        f.pipe(a,a+Y*h,.049f,iron);
        if (i%3==0)
            f.pipe(a,a+Y*.135f,.091f,iron);
        for (float k : {.49f,1.f}) {
            float y=h*k;
            f.pipe(a+Y*y,b+Y*y,k==1?.056f:.028f,k==1?brass:iron);
        }
    }
}

static V lanternRoom(Frame f) {
    collar(f,21.57f,.246f,2.37f,2.51f,DARK_FOREGROUND);
    collar(f,21.816f,.162f,2.56f,2.65f,iron,METAL);
    collar(f,21.978f,.52f,2.51f,3.03f,slate,METAL);
    for (int i=0;i<18;i++) {
        Frame bracket=f.local(Y*21.27f,TAU*i/18);
        bracket.post({0,0,2.28f},{0,1.29f,3.22f},.131f,.17f,iron,METAL);
        bracket.post({0,.7f,2.44f},{0,1.29f,2.87f},.082f,.112f,slate,METAL);
        bracket.slab({0,.097f,2.372f},{.211f,.29f,.182f},iron,METAL);
    }
    collar(f,22.47f,.219f,3.34f,3.39f,iron,METAL);
    collar(f,22.685f,.056f,3.42f,3.42f,brass,METAL);
    collar(f,22.74f,.093f,3.33f,3.33f,slate,METAL);
    rail(f.local(Y*22.82f),1.09f,3.21f,36);
    collar(f,22.8f,.98f,2.145f,2.145f,oxide,METAL);
    collar(f,23.78f,.122f,2.23f,2.23f,iron,METAL);
    collar(f,23.89f,.125f,2.23f,2.13f,brass,METAL);
    for (int i=0;i<16;i++) {
        V a=radial(TAU*(i+.5f)/16)*2.06f;
        V b=radial(TAU*(i+1.5f)/16)*2.06f;
        f.pipe(a+Y*22.84f,a+Y*26.60f,.055f,iron);
        f.pipe(a+Y*23.93f,a+Y*24.16f,.093f,brass);
        f.pipe(a+Y*26.28f,a+Y*26.60f,.093f,brass);
        f.pipe(a+Y*24.45f,b+Y*24.45f,.029f,iron);
        f.pipe(a+Y*26.14f,b+Y*26.14f,.029f,iron);
        if (a.z<=.1f) f.pipe(a+Y*24.45f,b+Y*26.14f,.024f,brass);
    }
    // Stacked prismatic rings around the arc lamp.
    collar(f,24.0f,.32f,.93f,.61f,iron,METAL);
    for (int i=0;i<19;i++) {
        float d=fabsf((i-9)/9.f), r=1.02f-.285f*d*d;
        collar(f,24.3f+i*.097f,.097f,r,r-.064f,flame*(4.f+17*sq(1.f-d)),GLOW);
    }
    collar(f,26.14f,.46f,.73f,.56f,brass,METAL);
    collar(f,26.57f,.154f,2.21f,2.21f,iron,METAL);
    collar(f,26.72f,.146f,2.21f,2.54f,slate,METAL);
    collar(f,26.86f,.084f,2.56f,2.56f,brass,METAL);
    constexpr float roof[][2]={{26.94f,2.59f},{27.08f,2.23f},{27.36f,2.06f},
        {27.83f,1.72f},{28.19f,1.21f},{28.42f,.58f},{28.56f,.31f}};
    for (int i=0;i<6;i++) {
        float y=roof[i][0], t=roof[i+1][0], r=roof[i][1], s=roof[i+1][1];
        collar(f,y,t-y,r,s,oxide,METAL);
        for (int j=0;j<16;j++) {
            V ax=radial(TAU*j/16);
            f.pipe(ax*r+Y*y,ax*s+Y*t,.033f,oxide*.59f,METAL,6);
        }
    }
    collar(f,28.53f,.26f,.45f,.31f,iron,METAL);
    collar(f,28.79f,.14f,.51f,.25f,brass,METAL);
    f.pipe(Y*28.91f,Y*30,.041f,iron);
    f.dome(Y*29.04f,{.165f,.165f,.165f},brass);
    f.dome(Y*29.91f,{.071f,.071f,.071f},brass);
    V lamp=f.pos(Y*25.22f);
    point(lamp,9.f*flame,6.f*f.scale);
    return lamp;
}

static void keeper(Frame f) {
    f.slab(Y*.12f,{5.72f,1.32f,7.34f},MUTED,STONE);
    f.slab(Y*2.09f,{5.41f,2.66f,7.07f},lime*.78f,STONE);
    for (float s : {-1.f,1.f}) {
        V e=Z*(s*3.535f);
        tri(f.pos(e+V{-2.71f,3.4f,0}),f.pos(e+V{2.71f,3.4f,0}),
            f.pos(e+V{0,5.58f,0}),lime*.71f,STONE);
    }
    f.slab(Y*.78f,{5.56f,.17f,7.21f},LIGHT_FOREGROUND,STONE);
    gable(f,5.61f,.805f,3.11f,3.89f,true);
    chimney(f.local({1.4f,3.81f,1.79f}),2.08f);
    for (float z : {-2.06f,.12f,2.31f})
        sash(f.local({2.714f,1.32f,z},PI*.5f),.86f,1.31f,2,3,1.44f);
    door(f.local({0,.28f,3.535f}),2.49f,1.32f,oxide);
    sash(f.local({0,3.79f,3.54f}),.61f,.64f,2,2,.68f);
    for (float s : {-1.f,1.f}) {
        f.slab({s*2.67f,2.09f,3.53f},{.17f,2.73f,.17f},LIGHT_FOREGROUND,STONE);
        f.pipe({s*2.83f,.21f,3.09f},{s*2.83f,3.27f,3.09f},.076f,slate);
        sash(f.local({s*1.74f,1.16f,3.537f}),.76f,1.37f,2,3,1.2f);
    }
    f.slab({0,.03f,3.91f},{1.92f,.42f,.78f},DARK_FOREGROUND,STONE);
}

static V tower(Frame root) {
    Frame f=root.local({},.24f);
    shaft(f);
    for (int j=0;j<4;j++) for (int k=0;k<4;k++) {
        float y=4.46f+j*4.47f;
        float a=k*(PI*.5f)+(j%2?-.62f:.024f);
        Frame w=f.local(radial(a)*radius(y)+Y*y,a);
        w.up-=w.front*(.098f-.00232f*y);
        arched(w,.834f,1.49f,j==2?lime:LIGHT_FOREGROUND,rnd(.58f,1.72f));
    }
    Frame entry=f.local({0,1.061f,3.95f});
    door(entry,2.49f,1.29f,oxide);
    entry.slab({0,2.83f,.14f},{2.13f,.254f,.81f},LIGHT_FOREGROUND,STONE);
    for (float s : {-1.f,1.f})
        entry.slab({s*.902f,1.38f,-.055f},{.265f,2.76f,.544f},LIGHT_FOREGROUND,STONE);
    for (int i=0;i<7;i++) {
        float dh=1.66f-i*.169f;
        entry.slab({0,-1.66f+dh*.5f,.294f+i*.36f},{2.26f,dh,.392f},MUTED*rnd(.68f,1.29f),STONE);
    }
    for (float s : {-1.f,1.f}) {
        V a={s*1.06f,0,.27f}, b=a+V{0,-1.014f,2.16f};
        entry.pipe(a,a+Y,.055f,iron);
        entry.pipe(b,b+Y,.055f,iron);
        entry.pipe(a+Y,b+Y,.055f,iron);
        entry.pipe(a+Y*.5f,b+Y*.5f,.028f,iron);
    }
    // Lightning conductor clamped along the unbroken section of wall.
    for (int j=0;j<12;j++) {
        float y=.44f+1.80f*j, h=y+1.80f;
        V n=radial(-1.017f);
        V p=n*(radius(y)+.21f)+Y*y;
        f.pipe(p,n*(radius(h)+.21f)+Y*h,.042f,slate);
        f.pipe(p,p-n*.271f,.068f,iron);
    }
    keeper(root.local({-5.89f,0,-1.07f},-1.18f));
    return lanternRoom(f);
}

// Timber shell around a stone foundation, with lapped clapboards.
static void wall(Frame f,float half,bool gableEnd) {
    for (int j=0;j<5;j++) {
        float x=-half;
        while (x < half-.02f) {
            float b=x+rnd(.36f,.79f);
            if (b>half-.24f) b=half;
            f.slab({.5f*(x+b),-.43f+.222f*j,rnd(-.08f,-.03f)},
                   {b-x-.014f,.211f,.41f},mix(DARK_FOREGROUND,LIGHT_FOREGROUND,rnd(.08f,.64f)),STONE);
            x=b;
        }
    }
    f.slab({0,.648f,.023f},{half*2+.19f,.242f,.267f},oak);
    if (gableEnd)
        tri(f.pos({-half,3.58f,0}),f.pos({half,3.58f,0}),f.pos({0,6.919f,0}),oak*.38f,WOOD);
    for (int j=0;j<(gableEnd?33:16);j++) {
        float y=.837f+j*.185f;
        float x=gableEnd?std::min(half,(6.973f-y)/.91f):half;
        V col=cedar*rnd(.73f,1.15f);
        float z=rnd(.026f,.048f);
        f.slab({0,y,z},{x*2,.175f,.087f},col);
        f.splits({-x,y,z+.045f},{x,y,z+.045f},.171f,col*.54f);
        f.post({-x,y+.077f,z+.042f},{x,y+.077f,z+.042f},.017f,.018f,col*1.22f);
    }
    for (float x : {-half,0.f,half}) {
        f.slab({x,2.13f,.079f},{.194f,3.105f,.182f},oak);
        f.slab({x,.751f,.079f},{.231f,.135f,.241f},iron,METAL);
        f.slab({x,3.39f,.079f},{.237f,.135f,.241f},iron,METAL);
    }
    f.slab({0,3.514f,.113f},{half*2+.26f,.26f,.233f},oak);
}

static void shutter(Frame f, float h, float w, V hue) {
    for (int j=0;j<4;j++) {
        float x=w*((j+.5f)*.25f-.5f);
        f.slab({x,h*.5f,0},{w*.243f,h,.070f},hue*rnd(.75f,1.23f));
        f.splits({x,0,.036f},{x,h,.036f},w*.24f,hue*.76f);
    }
    f.post({-.40f*w,h*.195f,.058f},{w*.4f,h*.794f,.058f},.076f,.052f,hue*.75f);
    for (float y : {.158f,.842f}) {
        f.slab({0,h*y,.059f},{w,.092f,.046f},hue*1.35f);
        f.slab({0,h*y,.091f},{w*.86f,.031f,.024f},iron,METAL);
        for (float x : {-.35f,.35f})
            f.dome({w*x,h*y,.11f},{.017f,.017f,.012f},brass,METAL,6);
    }
}

static void loft(Frame f) {
    sash(f.local({0,4.081f,.164f}),1.52f,1.092f,4,3,2.68f);
    V p={0,5.22f,.22f};
    for (int i=0;i<24;i++) {
        auto arc = [](float a){return X*cosf(a)+Y*sinf(a);};
        V u=arc(PI*i/24),v=arc(PI*(i+1)/24);
        tri(f.pos(p),f.pos(p+u*.76f),f.pos(p+v*.76f),flame*2.12f,GLOW);
        f.post(p+u*.789f,p+v*.789f,.119f,.184f,pine);
        if (i%4==0 && i>0)
            f.post(p+Z*.048f,p+Z*.048f+u*.75f,.043f,.056f,oak);
    }
    f.pipe(p,p+Z*.125f,.101f,oak,WOOD,10);
    for (float s : {-1.f,1.f}) {
        f.post({s*.959f,3.74f,.126f},{s*.959f,5.86f,.126f},.136f,.122f,oak);
        f.post({s*1.12f,3.71f,.111f},{s*2.072f,4.861f,.111f},.133f,.14f,oak);
        f.post({s*3.26f,3.68f,.103f},{0,6.661f,.103f},.137f,.13f,oak);
        // Purlins and projecting pegs supporting the porch hood.
        for (int k=0;k<4;k++) {
            float x=.537f+k*.914f;
            V c={s*x,6.576f-.908f*x,.385f};
            f.slab(c,{.179f,.215f,.841f},oak);
            f.slab(c+Z*.42f,{.153f,.19f,.019f},cedar);
            f.pipe(c+Z*.418f,c+Z*.469f,.038f,pine,WOOD);
        }
    }
    f.slab({0,6.30f,.113f},{.166f,.583f,.164f},oak);
    f.slab({0,6.578f,.40f},{.24f,.262f,1.032f},oak);
    f.post({0,6.044f,.145f},{0,6.567f,.78f},.102f,.094f,pine);
}

static void dormer(Frame f) {
    f.slab({0,4.565f,-.927f},{1.658f,1.08f,1.89f},oak);
    for (int j=0;j<12;j++) {
        float y=4.079f+.14f*j;
        float half=std::min(.866f,(5.72f-y)/.776f);
        f.slab({0,y,.051f},{2*half,.133f,.066f},cedar*rnd(.75f,1.11f));
    }
    for (float s : {-1.f,1.f}) {
        f.slab({s*.769f,4.532f,.091f},{.139f,1.197f,.162f},oak);
        for (int i=0;i<7;i++)
            f.slab({s*.821f,4.079f+.14f*i,-.862f},{.112f,.134f,1.707f},cedar*rnd(.79f,1.09f));
    }
    gable(f.local(-Z*.893f),5.723f,.776f,1.051f,1.265f,false);
    sash(f.local({0,4.284f,.147f}),.93f,.787f,2,2,1.12f);
}

// Stacked cords of split logs with bark, pale sapwood and end checks.
static void firewood(Frame f) {
    for (int j=0;j<7;j++) {
        float x=-1.08f+j*rnd(.028f,.094f);
        while (x<1.07f-j*.091f) {
            float r=rnd(.061f,.104f);
            V c={x+r,.248f+j*.155f,rnd(-.04f,.028f)};
            f.pipe(c-Z*.55f,c,r,oak*rnd(.5f,1.15f),WOOD,8);
            f.pipe(c,c+Z*.014f,r*.822f,pine*rnd(.73f,1.29f),WOOD,8);
            V v=X*rnd(-.8f,.8f)+Y*rnd(-.5f,.5f);
            V t=c+Z*.015f;
            tri(f.pos(t),f.pos(t+v*r),f.pos(t+v*r+Y*.014f),oak,WOOD);
            x+=2*r;
        }
    }
    for (float s : {-1.f,1.f})
        f.post({s*1.103f,-.061f,-.113f},{s*1.056f,1.01f,-.113f},.119f,.138f,oak);
    f.slab({0,.117f,-.264f},{2.489f,.131f,.647f},oak);
}

static void windowBox(Frame f, float width) {
    f.slab({0,0,0},{width,.189f,.25f},oak);
    for (int j=0;j<2;j++)
        f.slab({0,-.05f+.101f*j,.119f},{width,.093f,.047f},cedar);
    for (float s : {-1.f,1.f})
        f.slab({s*.38f*width,0,.13f},{.048f,.26f,.052f},iron,METAL);
    for (int i=0;i<int(width*34);i++) {
        V c={rnd(-.47f,.47f)*width,.08f,rnd(-.095f,.112f)};
        V p=c+V{rnd(-.068f,.068f),rnd(.08f,.308f),rnd(-.069f,.136f)};
        for (int j=0;j<6;j++) {
            V a=radial(rnd(0,TAU)), w=cross(Y,a)*rnd(.013f,.037f);
            V v=mix(c,p,rnd(.12f,.8f)), m=v+a*rnd(.058f,.14f)+Y*rnd(-.045f,.085f);
            V leaf=mix(GREEN,CYAN,rnd())*rnd(.23f,.58f);
            f.panel(v,(v+m)*.5f+w,m,(v+m)*.5f-w,leaf,LEAF);
        }
        if (rnd()<.38f) {
            f.pipe(c,p,.005f,GREEN*.45f,LEAF,4);
            f.dome(p,{.033f,.034f,.033f},rnd()<.41f?YELLOW:RED,LEAF,5);
        }
    }
}

static void pendant(Frame f) {
    f.pipe(Y*.175f,Y*.672f,.013f,iron);
    f.slab({0,0,0},{.168f,.25f,.168f},flame*4.f,GLOW);
    for (float x : {-.081f,.081f}) for (float z : {-.081f,.081f})
        f.slab({x,0,z},{.017f,.262f,.017f},brass,METAL);
    f.slab(Y*.126f,{.24f,.036f,.239f},iron,METAL);
    f.slab(-Y*.133f,{.197f,.043f,.21f},iron,METAL);
    tube(f.pos(Y*.145f),f.pos(Y*.221f),.144f*f.scale,.033f*f.scale,6,brass,METAL);
    point(f.origin,flame*1.94f,2.24f*f.scale);
}

static void porch(Frame f) {
    roofFace(f.local({0,3.754f,-.105f},-PI*.5f),2.13f,3.37f,.322f,false);
    for (int i=0;i<27;i++) {
        float x=(i-13)*.251f;
        f.slab({x,.60f,1.016f},{.242f,.123f,2.067f},cedar*rnd(.76f,1.11f));
    }
    f.slab({0,.454f,1.919f},{6.824f,.203f,.16f},oak);
    f.slab({0,2.812f,1.761f},{6.54f,.207f,.184f},oak);
    for (float x : {-3.13f,.188f,3.13f}) {
        f.slab({x,1.541f,1.764f},{.171f,2.608f,.171f},cedar);
        f.slab({x,.053f,1.764f},{.346f,.654f,.346f},MUTED,STONE);
        for (float y : {.69f,2.638f})
            f.slab({x,y,1.764f},{.199f,.143f,.199f},oak);
        for (float s : {-1.f,1.f}) {
            if (x*s>1) continue;
            f.post({x,2.181f,1.764f},{x+s*.634f,2.807f,1.764f},.119f,.106f,cedar);
            f.pipe({x+s*.559f,2.759f,1.848f},{x+s*.559f,2.759f,1.88f},.021f,brass);
        }
    }
    for (float x : {-1.449f,2.132f}) {
        f.slab({x,.863f,1.769f},{.14f,1.494f,.14f},cedar);
        f.slab({x,1.558f,1.769f},{.19f,.078f,.19f},pine);
        f.slab({x,.053f,1.764f},{.312f,.654f,.312f},MUTED,STONE);
    }
    auto balustrade = [&](V a,V b) {
        V y=Y*.723f, n=norm(cross(b-a,Y))*.033f;
        f.post(a,b,.07f,.085f,oak);
        f.post(a+y,b+y,.089f,.124f,cedar);
        f.post(a+n,b+y+n,.096f,.055f,cedar);
        f.post(b-n,a+y-n,.096f,.055f,cedar);
    };
    V start={-3.13f,.782f,1.767f}, left={-1.449f,.782f,1.767f};
    V end={3.13f,.782f,1.767f};
    balustrade(start,left);
    balustrade(left,{.188f,.782f,1.767f});
    balustrade({2.132f,.782f,1.767f},end);
    for (V p : {start,end}) balustrade(p,p-Z*1.62f);
    for (int i=0;i<4;i++) {
        float y=.461f-.163f*i,z=2.211f+.341f*i;
        f.slab({1.147f,y,z},{1.844f,.087f,.37f},cedar*rnd(.78f,1.08f));
    }
    for (float x : {.43f,1.86f}) {
        f.post({x,.506f,1.938f},{x,-.243f,3.398f},.174f,.181f,oak);
        f.slab({x,-.224f,3.124f},{.309f,.377f,.398f},MUTED,STONE);
    }
    pendant(f.local({2.365f,2.173f,1.76f}));
    windowBox(f.local({-2.276f,1.478f,1.948f}),1.446f);
}

static V lodge(Frame root) {
    Frame f=root.local({0,0,-.507f},.495f);
    f.slab(Y*1.985f,{7.276f,3.31f,6.706f},oak*.5f);
    for (float s : {-1.f,1.f}) {
        Frame side=f.local({3.649f*s,0,0},s*PI*.5f);
        wall(side,3.365f,false);
        wall(f.local({0,0,s*3.354f},s>0?0.f:PI),3.653f,true);
        for (float x : {-1.649f,1.60f}) {
            sash(side.local({x,1.429f,.145f}),1.25f,1.244f,3,3,rnd(1.19f,2.08f));
            for (float sign : {-1.f,1.f})
                shutter(side.local({x+sign*.978f,1.429f,.178f},-sign*.154f),1.24f,.52f,oxide);
        }
        side.pipe({-3.04f,.164f,.249f},{-3.04f,3.154f,.249f},.048f,slate);
        side.pipe({-3.04f,3.154f,.249f},{-3.04f,3.154f,.589f},.048f,slate);
        side.pipe({-3.82f,3.116f,.671f},{3.82f,3.116f,.671f},.069f,slate);
    }
    gable(f,6.988f,.91f,4.29f,3.922f,false);
    Frame front=f.local({0,0,3.354f});
    loft(front);
    door(front.local({1.149f,.67f,.11f}),2.068f,1.098f,mix(BROWN,BLUE,.19f));
    sash(front.local({-1.499f,1.356f,.141f}),1.629f,1.197f,4,3,2.32f);
    for (float s : {-1.f,1.f})
        shutter(front.local({-1.499f+s*1.193f,1.356f,.167f},s*.105f),1.194f,.544f,oxide);
    porch(front);
    Frame side=f.local({-3.649f,0,0},-PI*.5f);
    firewood(side.local({-1.449f,0,.69f}));
    windowBox(side.local({1.585f,1.166f,.321f}),1.516f);
    dormer(f.local({-3.252f,0,1.205f},-PI*.5f));
    Frame stack=f.local({-1.791f,4.424f,-1.149f});
    chimney(stack,2.82f);
    point(front.pos({-1.494f,1.837f,.683f}),flame*1.87f,3.14f*f.scale);
    point(front.pos({0,4.738f,.581f}),flame*1.17f,2.43f*f.scale);
    point(side.pos({1.536f,1.819f,.654f}),flame*1.41f,2.43f*f.scale);
    return stack.pos(Y*3.235f);
}
} // namespace dwell

static V lighthouse(V base,float height) {
    return dwell::tower(dwell::Frame(base,height/30.f));
}

static V cabin(V base,float width) {
    return dwell::lodge(dwell::Frame(base,width/8.f));
}
