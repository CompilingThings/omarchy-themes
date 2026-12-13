// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

static void lighting(){
    cam.set(-6,45,50);
    sun=norm(V{-.84f,.28f,.33f});
    sunX=.094f;sunY=.431f;
    key=mix(ORANGE,YELLOW,.56f)*1.72f;
    dome=mix(BLUE,LIGHT_FOREGROUND,.48f)*.91f;
    bounce=BLUE*.44f;
    zenith=BACKGROUND*.57f;
    horizon=mix(MUTED,BLUE,.34f)*.54f;
    haze=mix(BLUE,MUTED,.5f)*.44f;
    cloudShade=mix(BLUE,MUTED,.73f)*.51f;
    cloudTop=mix(YELLOW,FOREGROUND,.51f)*.57f;
    fogRate=.014f;
    if(scene==2){
        cam.set(1.8f,53,108);
        sun=norm(V{.89f,.243f,-.32f});
        sunX=.88f;sunY=.39f;
        key=mix(ORANGE,YELLOW,.29f)*2.51f;
        dome=mix(BLUE,MAGENTA,.18f)*.86f;
        bounce=BLUE*.34f;
        zenith=BACKGROUND*.52f;horizon=mix(MAGENTA,ORANGE,.58f)*.39f;
        haze=mix(MUTED,MAGENTA,.26f)*.63f;
        cloudShade=mix(MUTED,BLUE,.19f)*.32f;
        cloudTop=mix(ORANGE,MAGENTA,.31f)*.65f;
        fogRate=.013f;
    }
}
static void smallIsle(float u,float v,float z,float r,float h,int trees=0,int q=0){
    Isle a(cam.at(u,v,z),r,h,rnd(.55f,.98f),q);
    a.make();
    for(int j=0;j<trees;j++){
        float x=rnd(-.74f,.74f);
        int lod=scene==1?q:scene==2?std::max(0,q-1):q-1;
        pine(a.place(x,rnd(-.39f,.39f))-Y*r*.032f,r*rnd(.27f,.81f),lod);
    }
}
static void watch(){
    Isle a(cam.at(.256f,.603f,101),7.35f,7.32f,.75f,2);
    a.rocky=true;
    a.make();
    auto clear=[&](V &p){
        V d=p-a.center;
        float distance=fabsf(d.x-.61f-d.z*.24f);
        float k=sm(1.32f,.59f,distance)*sm(.86f,1.42f,d.z);
        p.y-=k*std::max(0.f,d.y+.08f);
    };
    for(auto &f:faces){clear(f.a);clear(f.b);clear(f.c);}
    uint32_t before=seed;
    for(int j=0;j<10;j++){
        float z=2.58f+.288f*j;
        V p=a.center+V{.61f+z*.24f,-.101f,z};
        for(int k=-1;k<=1;k++){
            V s=p+V{.322f*k,.024f,-.08f*k};
            boulder(s,{rnd(.159f,.195f),.081f,.161f},mix(BROWN,LIGHT_FOREGROUND,rnd(.18f,.72f)),rnd(-.41f,.21f),7);
        }
        for(int sign:{-1,1}){
            V s=p+X*sign*rnd(.72f,.88f);
            float r=rnd(.19f,.36f);
            boulder(s,{r,.91f*r,r*1.11f},mix(BROWN,MUTED,rnd()),rnd(-.66f,.5f),8);
            for(int k=0;k<13;k++)a.tuft(s+V{rnd(-.17f,.17f),r*.69f,rnd(-.12f,.12f)},rnd(.09f,.23f),7);
        }
    }
    seed=before;
    for(int i=0;i<1500;i++){
        float z=rnd(1.14f,4.1f);
        float x=.61f+.24f*z+rnd(.48f,2.88f)*(i%2?1:-1);
        V p=a.surface(x,z);
        if(i%4==0)a.tuft(p,rnd(.106f,.31f),7);
        else {
            float r=rnd(.025f,.138f);
            boulder(p+Y*r*.16f,{r,r*.68f,r},mix(BROWN,MUTED,rnd()),rnd(0,PI),5);
        }
    }
    seed=before;
    beacon=lighthouse(a.center+X*.61f,11.74f);
    for(int k=0;k<11;k++){
        V p=a.place(rnd(-.81f,-.57f),rnd(-.39f,.38f));
        pine(p-Y*.12f,rnd(1.17f,3.26f),k%3?0:1);
    }
    smallIsle(.753f,.488f,165,8.1f,10.4f,23,1);
    smallIsle(.898f,.425f,196,5.03f,6.1f,10,0);
    smallIsle(.526f,.491f,216,4.8f,3.9f,5,0);
    smallIsle(.612f,.641f,137,5.2f,7.55f,16,1);
    smallIsle(.994f,.824f,78,8.3f,8.1f,24,2);
}

static void falls(){
    Isle a(cam.at(.692f,.345f,50),13,12,.81f,2);
    a.stream=true;
    a.make();
    cascade(a);
    uint32_t save=seed;
    for(int j=0;j<30;j++){
        float phi=rnd(1.86f,2.9f);
        V p=a.cliff(phi,rnd(.18f,.53f));
        tendril(p,axis(phi)*.48f-Y*.24f,rnd(2.74f,5.37f),rnd(.046f,.138f),2,j%4==0);
    }
    seed=save;
    for(int k=0;k<18;k++){
        V p=a.polar(rnd(-.23f,.19f),rnd(.926f,1.02f));
        float s=rnd(.38f,.91f);
        boulder(p-Y*.38f,{s,s*1.31f,s*.78f},a.rock*rnd(.61f,1.19f),rnd(0,TAU));
    }
    seed=save;
    oak(a.place(.48f,.17f)-Y*.15f,5.38f,2,1);
    for(int k=0;k<14;k++){
        V p=a.place(rnd(-.74f,-.31f),rnd(-.33f,.48f));
        if(!a.riverBed(p,.063f))pine(p-Y*.18f,rnd(2.4f,5.2f),k%2?2:1);
    }
    smallIsle(.26f,.572f,87,4.2f,6.3f,9);
    smallIsle(.148f,.51f,129,3.61f,4.2f,5,0);
    smallIsle(.016f,.692f,67,5.7f,8.28f,13,1);
}
static void dawn(){
    cam.set(9,31,42);
    sun=norm(V{-.53f,.182f,-.82f});sunX=.225f;sunY=.319f;
    key=mix(ORANGE,YELLOW,.35f)*2.49f;
    dome=mix(BLUE,MAGENTA,.22f)*.51f;
    bounce=BLUE*.31f;
    zenith=BACKGROUND*.48f;
    horizon=mix(ORANGE,MAGENTA,.44f)*.314f;
    haze=mix(MAGENTA,MUTED,.38f)*.29f;
    cloudShade=mix(BLUE,MAGENTA,.4f)*.177f;
    cloudTop=mix(ORANGE,YELLOW,.28f)*.51f;
    Isle a(cam.at(.689f,.667f,42),10.5f,7.65f,.79f,2);
    a.make();
    chimney=cabin(a.place(-.07f,-.02f),7.74f);
    for(int k=0;k<17;k++){
        float x=rnd(.49f,.87f),z=rnd(-.44f,.39f);
        V p=a.place(x,z);
        pine(p-Y*.17f,rnd(2.7f,9.85f),k<4?2:1);
    }
    for(int k=0;k<16;k++){
        float x=rnd(-.84f,-.52f);
        pine(a.place(x,rnd(-.48f,.23f))-Y*.18f,rnd(1.6f,6.4f),k<2?2:1);
    }
    for(int k=0;k<11;k++)
        pine(a.place(rnd(-.42f,.47f),rnd(-.87f,-.61f))-Y*.16f,rnd(3.2f,8.4f),1);
    smallIsle(.172f,.633f,67,4.27f,6.59f,21,1);
    smallIsle(.318f,.427f,84,2.84f,3.8f,10,0);
    bough(cam.at(-.084f,.154f,16),cam.at(.325f,.052f,18),1.26f);
    bough(cam.at(-.056f,.106f,15),cam.at(.108f,.38f,15),.81f);
    bough(cam.at(-.101f,.968f,17),cam.at(.275f,.898f,18),1.13f);
    bough(cam.at(1.12f,.92f,16),cam.at(.788f,.872f,15),.93f);
    bough(cam.at(1.1f,-.013f,18),cam.at(.763f,.121f,17),.81f);
}
// Measure the useful bank at both sides of the trail. A low stone
// abutment carries the boards out to the drop without stretching the turf.
static void crossingDeck(const Isle &from,V a,const Isle &to,V b,float width,float sag,int quality){
    auto landing=[&](const Isle &isle,V start,V end){
        V delta=end-start;
        V dir=norm(delta-Y*delta.y),side=cross(dir,Y);
        float reach=0;
        for(float w:{-.77f,-.39f,0.f,.39f,.77f}){
            float t=0;
            for(;t<5.f;t+=.025f){
                V v=start+dir*t+side*w-isle.center;
                v.z/=isle.aspect;v.y=0;
                if(len(v)>=isle.radius*isle.rim(atan2f(v.z,v.x)))break;
            }
            reach+=t*.2f;
        }
        int count=std::max(4,int(ceilf(reach/.418f)));
        float length=reach/count;
        uint32_t save=seed;
        float yaw=atan2f(dir.z,dir.x);
        for(int i=0;i<count;i++){
            float s=(i+.5f)/count;
            V p=start+dir*(reach*s)+Y*(.096f+.65f*(i+1)/count);
            boulder(p-Y*.674f,{length*.93f,.51f,1.014f},BROWN*.7f,yaw,8);
            for(int j=0;j<3;j++){
                V block=p+side*((j-1)*.596f);
                V c=mix(MUTED,BROWN,rnd(.05f,.81f))*rnd(1.01f,1.7f);
                boulder(block-Y*.187f,{length*.73f,.177f,.404f},c,yaw+rnd(-.07f,.07f),7);
                if(j!=1&&i+1<count){
                    V edge=block+side*((j-1)*.419f)-Y*.148f;
                    boulder(edge-Y*.18f,{.31f,.269f,.28f},c*.73f,yaw,7);
                    for(int k=0;k<27;k++)
                        isle.tuft(edge+side*rnd(-.11f,.11f)+dir*rnd(-.24f,.24f),rnd(.055f,.21f),6,k%11==0);
                }
            }
        }
        seed=save;
        V tip=start+dir*reach+Y*.746f;
        for(int sign:{-1,1}){
            V p=tip+side*(.71f*sign);
            tube(p-Y*1.436f,p-Y*.01f,.256f,.219f,8,MUTED,STONE);
        }
        return tip;
    };
    V near=landing(from,a,b),far=landing(to,b,a);
    bridge(near,far,width,sag,quality);
}
// Foot traffic compacts the meadow between landings. Each cobble is
// placed on the actual island surface, including the slope at the rim.
static void footpath(const Isle &isle,V a,V b,float bend){
    V dir=norm(b-a-Y*(b.y-a.y)),side=cross(Y,dir);
    float bearing=atan2f(dir.z,dir.x);
    auto center=[&](float t,float w){
        V p=mix(a,b,t)-isle.center+side*(w+bend*sinf(PI*t));
        return isle.surface(p.x,p.z);
    };
    int pieces=std::max(4,int(len(a-b)/.48f));
    for(int j=0;j<pieces;j++){
        float t=(j+.5f)/pieces;
        V p=center(t,rnd(-.13f,.13f));
        boulder(p+Y*.033f,{.31f,.082f,rnd(.45f,.71f)},mix(MUTED,BROWN,rnd())*1.49f,
                bearing+rnd(-.3f,.3f),7);
        for(int i=0;i<18;i++){
            float w=rnd(.41f,.89f)*(i%2?1:-1);
            float r=rnd(.043f,.141f);
            V q=center((j+rnd())/pieces,w);
            boulder(q,{r,r*.45f,r*.87f},mix(MUTED,BROWN,rnd()),rnd(0,TAU),5);
        }
    }
}
static void crossing(){
    cam.set(49,55,52);
    sun=norm(V{.73f,.53f,-.45f});sunX=.79f;sunY=.22f;
    key=mix(FOREGROUND,YELLOW,.68f)*3.81f;
    dome=BLUE*.86f;
    zenith=BACKGROUND*.51f;horizon=MUTED;
    haze=mix(MUTED,BLUE,.27f)*.49f;
    fogRate=.017f;
    cloudShade=BLUE*.112f;
    cloudTop=mix(BLUE,FOREGROUND,.34f)*.55f;
    Isle a(cam.at(.044f,.938f,38.6f),7.2f,8.1f,.96f,2);
    Isle b(cam.at(.38f,.561f,48),6.51f,8.42f,.81f,2);
    Isle c(cam.at(.809f,.693f,51),5.36f,7.21f,.91f,1);
    Isle d(cam.at(.704f,.225f,64),6.41f,7.14f,.85f,1);
    Isle e(cam.at(.343f,.162f,73),6.32f,6.12f,.82f,1);
    a.make();b.make();c.make();d.make();e.make();
    crossingDeck(a,a.place(.62f,-.31f),b,b.place(-.42f,.59f),1.64f,.77f,2);
    crossingDeck(b,b.place(.64f,.21f),c,c.place(-.65f,-.14f),1.64f,1.71f,2);
    crossingDeck(c,c.place(-.24f,-.61f),d,d.place(.11f,.66f),1.64f,2.16f,2);
    crossingDeck(d,d.place(-.55f,-.23f),e,e.place(.57f,.27f),1.64f,2.75f,1);
    pine(a.place(-.27f,-.38f),8.8f,2);
    pine(a.place(.023f,-.53f),5.6f,2);
    pine(a.place(-.07f,-.64f),6.8f,1);
    for(int j=0;j<17;j++){
        float t=j/16.f;
        V p=a.place(.62f-t*.62f,-.31f+.84f*t);
        boulder(p+Y*.085f,{rnd(.41f,.79f),.106f,rnd(.25f,.5f)},mix(MUTED,BROWN,rnd())*1.72f,rnd(.35f,.7f));
    }
    oak(b.place(.04f,-.36f),5.74f,2,-1);
    for(auto p:{&c,&d,&e}){
        for(int j=0;j<14;j++)
            pine(p->place(rnd(-.39f,.57f),rnd(-.53f,.2f))-Y*.17f,rnd(1.38f,4.39f),j<3?1:0);
    }
    smallIsle(.105f,.25f,69,3.4f,5.3f,6);
    smallIsle(.988f,.39f,63,3.8f,6.5f,9,1);
    footpath(b,b.place(-.42f,.59f),b.place(.64f,.21f),-.82f);
    footpath(c,c.place(-.65f,-.14f),c.place(-.24f,-.61f),.96f);
    footpath(d,d.place(.11f,.66f),d.place(-.55f,-.23f),.83f);
    for(int i=0;i<2250;i++){
        V p=c.place(rnd(-.61f,.58f),rnd(.13f,.66f));
        float patch=sm(.24f,.82f,noise(p*1.19f));
        if(i%17)c.tuft(p,rnd(.047f,.254f)*(.31f+patch),6,patch>.68f);
        else boulder(p,{.22f,.115f,.19f},mix(MUTED,BROWN,rnd()),rnd(0,PI),6);
    }
}
static void shrine(){
    cam.set(3,39,61);
    sun=norm(V{-.91f,.51f,-.082f});
    sunX=.657f;sunY=.353f;
    zenith=BACKGROUND*.46f;
    horizon=mix(BLUE,MUTED,.23f)*.38f;
    haze=mix(BLUE,MUTED,.43f)*.46f;
    key=mix(YELLOW,FOREGROUND,.31f)*2.4f;
    cloudTop=mix(BLUE,FOREGROUND,.58f)*.45f;
    Isle a(cam.at(.658f,.519f,70.3f),10.16f,6.65f,.66f,2);
    a.make();
    ruins(a.center+Y*.18f,15.6f);
    oak(a.place(.72f,-.22f),5.03f,2,1);
    for(int i=0;i<13;i++)pine(a.place(rnd(-.87f,-.64f),rnd(-.38f,.1f))-Y*.12f,rnd(1.27f,3.64f),i<3?1:0);
    for(int j=0;j<28;j++){
        float theta=rnd(.25f,2.85f);
        tendril(a.cliff(theta,rnd(.4f,.81f)),axis(theta)*.29f-Y*.36f,rnd(2.39f,5.1f),rnd(.05f,.16f),2,j%3==0);
    }
    Isle b(cam.at(.287f,.526f,92),5.78f,4.9f,.53f,1);
    b.make();
    for(int i=0;i<6;i++){
        V p=b.place((i-2.5f)*.258f,.05f);
        int count=i==0?3:i==1?5:i==2?5:ri(3)+1;
        for(int j=0;j<count;j++){
            tube(p+Y*(j*.96f),p+Y*(j*.96f+.94f),.54f-.031f*j,.51f-.031f*j,12,FOREGROUND,STONE);
        }
        if(count==5)box(p+Y*4.94f,X*.75f,Y*.22f,Z*.73f,FOREGROUND);
    }
    for(int i=0;i<12;i++)pine(b.place(rnd(-.52f,.79f),rnd(-.73f,-.26f)),rnd(1.62f,3.3f),0);
    smallIsle(.398f,.329f,122,2.61f,4.51f,5,0);
    // The camera is beneath the broken return of a second arcade.
    ruins(cam.at(-.214f,1.224f,17),18.32f,true);
}
static std::vector<Light> fireflies;
static void night(){
    cam.set(15.5f,55,55);
    sunX=.738f;sunY=.171f;
    sun=norm(V{.39f,.45f,-.83f});
    key=mix(BLUE,FOREGROUND,.19f)*1.58f;
    dome=BLUE*.35f;bounce=BLUE*.22f;
    zenith=BACKGROUND*.14f;horizon=BLUE*.24f;
    haze=mix(BACKGROUND,BLUE,.39f)*.39f;
    cloudShade=BACKGROUND*.48f;cloudTop=BLUE*.32f;
    fogRate=.0092f;
    auto isle=[](float u,float v,float z,float r,int q,int n,int dir){
        Isle a(cam.at(u,v,z),r,r*rnd(.75f,1.28f),.72f,q);
        a.make();
        if(z>=80||dir<0) {
            for(int j=0;j<9;j++){
                float x=rnd(-.66f,.64f);
                pine(a.place(x,rnd(-.5f,.06f))-Y*r*.021f,r*rnd(.42f,.99f)*(1-.54f*fabsf(x)),j<2?q:0);
            }
        } else {
            oak(a.place(-dir*.23f,-.14f),r*1.26f,q,dir);
            // A slack garland tied across the tree and a forked post.
            V start=a.place(-.23f,-.14f)+(X*.139f+Y*.405f)*r*1.26f,end=a.place(.78f,.27f);
            tube(end-Y*.21f,end+Y*5.11f,.077f,.044f,7,BROWN);
            end+=Y*4.92f;
            antiquities::lashing(end,X,Z,.059f,5,YELLOW*.38f);
            antiquities::lashing(start,X,Z,.326f,3,BROWN*.77f);
            auto arc=[&](float t){return mix(start,end,t)-Y*(t*(1-t)*3.89f);};
            antiquities::cord(arc,58,Z,.018f,.018f,5,BROWN);
            for(int j=0;j<5;j++){
                V p=arc(.123f+j*.198f);
                float d=rnd(.14f,.54f)+(j==1?.41f:j==3?.23f:0);
                tube(p,p-Y*d,.011f,.011f,4,BROWN);
                lantern(p-Y*d,rnd(.83f,1.46f)*(j==3?.83f:1),2);
            }
        }
        for(int j=0;j<n;j++){
            float size=q==2?rnd(.82f,1.43f):rnd(.54f,.99f);
            V p=a.polar((j+rnd(.05f,.92f))*PI/n,rnd(.49f,.94f));
            float pole=rnd(1.24f,.33f*r);
            if(z==53)pole=std::min(pole,1.63f);
            if(z==66){
                float x=.81f-.324f*j;
                p=a.place(x,.63f*sqrtf(1-x*x));
                pole=1.78f+.34f*cosf(j*2.7f)+.21f*(j%2);
            }
            if(z==39){
                float x=.85f-.285f*j;
                p=a.place(x,(.58f+.12f*cosf(j*2.6f))*sqrtf(1-x*x));
                pole=1.57f+.27f*cosf(j*2.4f)+(j==5?.69f:0);
            }
            if(z==35){
                p=a.place(-.827f+.301f*j,.21f+.338f*sinf(j*1.4f));
                pole=j==1?1.36f:j==0?1.81f:2.07f;
            }
            V high=p+Y*pole;
            tube(p-Y*.14f,high+Y*.19f,size*.044f,size*.029f,6,BROWN);
            float yaw=rnd(.33f,2.84f);
            if(z==35||z==66)yaw=.57f+.246f*sinf(j*1.9f);
            V end=high+axis(yaw)*size*.59f;
            tube(high-(end-high)*.27f,end,size*.038f,size*.038f,5,BROWN);
            tube(end-Y*.15f,end,.009f,.009f,4,BROWN);
            lantern(end-Y*.13f,size,q);
        }
        for(int i=0;i<q*63;i++){
            V p=a.polar(rnd(0,PI),rnd(.58f,1.41f))+Y*rnd(-1.15f,r*.57f);
            float s=rnd(.009f,.029f);
            V light=mix(GREEN,YELLOW,rnd())*rnd(2.8f,7.1f);
            if(value(grid(i,int(z),scene))<(q==1?.37f:.23f))continue;
            ball(p,one*s*.72f,12,light,GLOW);
            fireflies.push_back({p,light,s});
        }
    };
    isle(.178f,.636f,39,10.13f,2,6,1);
    isle(.772f,.602f,66,6.64f,2,6,-1);
    isle(.518f,.454f,80,5.14f,1,6,1);
    isle(.902f,.404f,99,5.78f,1,7,-1);
    isle(.624f,.383f,121,4.33f,1,5,1);
    isle(.972f,.872f,35,4.56f,1,3,-1);
}
// Each swallow has a banking angle, a forked tail and articulated wings.
static void flight(float x,float y,float span,int n){
    for(int j=0;j<n;j++){
        float u=j/float(n)-.5f;
        float depth=rnd(46,68);
        V p=cam.at(x+u*span+rnd(-.021f,.021f),y+u*.094f+rnd(-.047f,.047f),depth);
        if(scene==2){
            depth+=34;
            p=cam.at(x+u*span+.007f*sinf(j*2.4f),y+u*.108f+.033f*cosf(j*2.53f),depth);
        }
        if(scene==5)p=cam.at(x+u*.246f+.007f*sinf(j*3.51f),.21f+u*.103f+.047f*cosf(j*2.35f),depth+9);
        if(scene==1)p+=cam.up*(j%2?.93f:-.41f)+X*j*.56f;
        float scale=rnd(.19f,.56f),bank=rnd(-.71f,.72f),beat=rnd(-.33f,.79f);
        V across=(X*cosf(bank)+Y*sinf(bank))*scale;
        V up=(Y*cosf(bank)-X*sinf(bank))*scale;
        V line=norm(Z+X*rnd(-.8f,.9f))*scale;
        V c=DARKER_BACKGROUND*.45f;
        if(scene==2)line=norm(line+up*(.431f+.216f*cosf(3.1f*j)))*scale;
        ball(p,V{.10f,.091f,.25f}*scale,scene==2?14:6,c);
        for(int dir:{-1,1}){
            if(scene==2){
                V lastFront=p+line*.117f,lastBack=p-line*.184f;
                for(int k=1;k<=19;k++){
                    float t=k/19.f;
                    V center=p+across*(dir*t)+up*(beat*(1.61f*t-.51f*t*t)+.067f*sinf(PI*t)-.168f*t*t);
                    V front=center+line*(.117f+.136f*sinf(t*PI)-.39f*t*t);
                    V back=front-(line+up*.207f)*((.301f+.188f*sinf(t*PI))*(1-t));
                    quad(lastFront,lastBack,back,front,c);
                    lastFront=front;lastBack=back;
                }
                tri(p+across*dir*.085f,p-line*.313f,p-line*.693f+across*dir*.16f,c);
                continue;
            }
            V elbow=p+across*(dir*.47f)+up*beat;
            V tip=p+across*dir+up*(beat*1.28f-.26f)-line*.31f;
            V edge=elbow-line*.26f-up*.177f;
            quad(p+line*.16f,elbow,edge,p-line*.24f,c);
            tri(elbow,tip,edge,c);
            tri(p,p-line*.18f,p-line*.56f+across*dir*.18f,c);
        }
    }
}
static void compose(){
    lighting();
    switch(scene){
    case 1: falls();break;
    case 2: watch();break;
    case 3: dawn();break;
    case 4: crossing();break;
    case 5: shrine();break;
    case 6: night();break;
    }
    if(scene==1)flight(.218f,.324f,.188f,7);
    if(scene==2)flight(.557f,.391f,.172f,8);
    if(scene==5)flight(.364f,.286f,.132f,7);
}
