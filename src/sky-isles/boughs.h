// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Close conifers seen from beneath. The main thrust of the branch is set
// by two camera-space landmarks. Secondary branches roll away from the
// picture plane and bend under their own weight before lifting at the tip.
namespace treeline {

struct Curve {
    V a,b,c,d;
    V pos(float t) const {
        float u=1-t;
        return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);
    }
    V along(float t) const {
        return norm((b-a)*sq(1-t)+(c-b)*(2*t*(1-t))+(d-c)*sq(t));
    }
};

struct Bough {
    uint32_t state;
    float length,spread;
    V front,across,bark,old,newGrowth;

    float random(float a=0,float b=1) {
        state+=0x9e3779b9u;
        return mix(a,b,value(state));
    }
    Bough(V base,V tip,float width) {
        auto location=[](V v) {
            return grid(int(v.x*181),int(v.y*181),int(v.z*181));
        };
        state=smear(location(base))^location(tip);
        length=len(tip-base);
        spread=width;
        V tangent=norm(tip-base);
        across=norm(cross(tangent,cam.forward));
        if (len(across)<.1f) across=norm(cross(tangent,Y));
        front=norm(cross(across,tangent));
        bark=mix(BROWN,DARKER_BACKGROUND,.45f)*.39f;
        old=mix(BLUE,CYAN,random(.35f,.86f))*.101f;
        newGrowth=mix(CYAN,GREEN,random(.27f,.81f))*.226f;
    }

    // Transport each growth ring around the curve, keeping longitudinal
    // ridges continuous through changes of pitch and the swell at a fork.
    void stem(const Curve &path,float ra,float rb,int rings,int sides) {
        V last[16],next[16],col[16];
        V tangent=path.along(0);
        V u=norm(cross(tangent,fabsf(dot(tangent,front))<.88f?front:across));
        for(int i=0;i<sides;i++)col[i]=bark*random(.71f,1.25f);
        for(int j=0;j<=rings;j++) {
            float t=float(j)/rings;
            V p=path.pos(t);
            tangent=path.along(t);
            u=norm(u-tangent*dot(tangent,u));
            V v=cross(u,tangent);
            float radius=mix(ra,rb,t)*(1+.21f*expf(-sq(t*9)));
            for(int i=0;i<sides;i++) {
                float a=TAU*i/sides;
                float m=1+.054f*sinf(4*a+2*t)+.03f*cosf(5*a+11*t);
                next[i]=p+(u*cosf(a)+v*sinf(a))*(m*radius);
            }
            if(j)for(int i=0;i<sides;i++) {
                int k=(i+1)%sides;
                quad(last[i],last[k],next[k],next[i],col[i],WOOD);
            }
            std::copy_n(next,sides,last);
        }
    }

    // Flattened, two-ranked sprays with a few shorter needles on top.
    // Each individual blade cups upwards and tapers over its last third.
    void needles(const Curve &twig,float start,float size,float light) {
        float span=len(twig.d-twig.pos(start));
        int n=std::clamp(int(span*1070/length),19,112);
        float roll=random(-.88f,.88f),sweep=random(.22f,.59f);
        float phase=random(0,TAU);
        for(int i=0;i<n;i++) {
            float t=(i+random(.05f,.95f))/n;
            float s=mix(start,1.f,t);
            V p=twig.pos(s),tangent=twig.along(s);
            V side=norm(cross(tangent,front)),ridge=cross(side,tangent);
            float a=roll+.36f*sinf(phase+t*3.35f)+random(-.3f,.3f);
            if(i&1)a+=PI;
            if(i%7==0)a+=random(.94f,1.72f);
            V out=side*cosf(a)+ridge*sinf(a);
            float reach=size*random(.72f,1.21f)*(1-.35f*sm(.69f,1,t));
            float pitch=sweep+random(-.17f,.21f)+.59f*sm(.57f,1,t);
            V d=norm(out+tangent*pitch);
            V back=norm(cross(d,front));
            V bent=p+(out*.37f+d*.06f)*reach;
            V end=p+(d+Y*random(.015f,.2f))*reach;
            V mid=mix(bent,end,.57f)-tangent*(reach*.044f);
            float w=reach*random(.029f,.053f);
            V half=norm(back+front*random(-.54f,.54f))*w;
            V col=mix(old,newGrowth,sat(.69f*t+light-.36f))*random(.73f,1.22f);
            quad(p-half*.37f,bent-half,bent+half,p+half*.37f,col*.74f,LEAF);
            quad(bent-half,mid-half*.84f,mid+half*.84f,bent+half,col,LEAF);
            tri(mid-half*.84f,end,mid+half*.84f,col*1.08f,LEAF);
        }
    }

    // Whorls of unequal new shoots around an older twig. Shorten the
    // offshoot facing inward so a few gaps stay open between sprays.
    void fan(V p,V direction,float span,float light) {
        V t=norm(direction),u=norm(cross(t,front)),v=cross(u,t);
        float twist=random(-.98f,.98f);
        V out=u*cosf(twist)+v*sinf(twist);
        V end=p+(t+Y*random(-.12f,.16f))*span;
        Curve lead{p,p+t*(span*.31f),mix(p,end,.72f)-Y*(span*.14f),end};
        stem(lead,length*.0018f,length*.00057f,7,6);
        float size=length*random(.013f,.021f);
        needles(lead,random(.04f,.29f),size,light);
        for(int i=0;i<2;i++) {
            if(i&&random()<.28f)continue;
            float s=random(.17f,.59f);
            V q=lead.pos(s);
            V spreadDir=out*((i?1:-1)*random(.65f,1.03f));
            V d=norm(lead.along(s)+spreadDir+front*random(-.41f,.34f));
            V delta=d*(span*(1-s)*random(.64f,1.15f));
            Curve shoot{q,q+delta*.31f,mix(q,q+delta,.72f)-Y*(span*.085f),q+delta};
            stem(shoot,length*.00108f,length*.00042f,5,4);
            needles(shoot,0,size*random(.66f,.92f),light+.06f);
        }
    }

    // Spiral seed scales over an ovoid core. The exposed outer lips curl
    // down, so even a backlit cone has a scalloped edge and a narrow tip.
    void cone(V root,float size) {
        V dir=norm(-Y+X*random(-.29f,.29f)+Z*random(.13f,.42f));
        V u=norm(cross(dir,Z)),v=cross(dir,u);
        V p=root+dir*(size*.23f);
        tube(root,p,size*.043f,size*.028f,6,bark);
        auto radius=[](float t) {
            return (.21f-.063f*t)*sqrtf(sat(1-sq(2*t-1)));
        };
        V wood=mix(bark,BROWN,.34f);
        for(int k=0;k<12;k++) {
            float s=k/12.f,t=(k+1)/12.f;
            tube(p+dir*(size*s),p+dir*(size*t),size*radius(s),size*radius(t),9,bark);
        }
        for(int i=0;i<109;i++) {
            float t=.02f+.88f*i/109;
            float angle=i*2.399963f;
            V z=u*cosf(angle)+v*sinf(angle),x=cross(dir,z);
            V o=p+(dir*t+z*(radius(t)*.81f))*size;
            V a=o+(dir*.071f+z*.082f)*size;
            V b=o+(dir*.129f+z*random(.083f,.109f))*size;
            V w=x*(size*radius(t)*.51f);
            V c=wood*random(.65f,1.31f);
            tri(o,a-w,a+w,c*.68f,WOOD);
            quad(a-w,b-w*.67f,b+w*.67f,a+w,c,WOOD);
            tri(b-w*.67f,b+dir*(.018f*size),b+w*.67f,c*1.18f,WOOD);
        }
    }

    void grow(V base,V tip) {
        V d=tip-base;
        float bow=random(-.23f,.23f);
        Curve leader{base,base+d*.27f+(front*bow-Y*.18f)*spread,
                     base+d*.78f-(front*bow+Y*.21f)*spread,tip};
        stem(leader,.013f*length,.0013f*length,47,16);
        float phase=random(0,TAU);
        int coneLimb=5+int(7*random());
        for(int i=0;i<17;i++) {
            float s=.019f+.833f*(i+random(.04f,.94f))/17;
            float side=(i&1)?-1:1;
            V t=leader.along(s),p=leader.pos(s);
            float yaw=phase+2.7f*s+random(-.27f,.27f);
            float size=spread*(.92f-.73f*powf(s,1.43f))*random(.73f,1.12f);
            V sweep=across*(side*.71f)+front*(.37f*sinf(yaw)*side+random(-.33f,.33f));
            V delta=(sweep+t*random(.42f,.98f))*size;
            V q=p+delta;
            float sag=random(.13f,.4f);
            Curve limb{p,p+(sweep*.42f+t*.09f)*size,
                       p+delta*.71f-Y*(sag*size),q};
            stem(limb,length*(.006f-.003f*s),length*.0011f,14,8);
            int shoots=6+int(6*random());
            for(int j=0;j<shoots;j++) {
                float f=(j+random(.04f,.94f))/shoots;
                f=.12f+f*.82f;
                V tangent=limb.along(f);
                V u=norm(cross(tangent,front));
                float a=cosf(yaw)*.78f+random(-.53f,.53f)+(j&1?PI:0);
                V off=u*cosf(a)+cross(u,tangent)*sinf(a);
                float reach=size*(.53f-.32f*f)*random(.75f,1.13f);
                V aim=tangent*random(.59f,1.17f)+off+Y*random(-.52f,.28f);
                fan(limb.pos(f),aim,reach,.27f+.37f*f);
            }
            if(i==coneLimb) {
                cone(limb.pos(.57f),length*.059f);
                cone(limb.pos(.74f),length*.044f);
            }
            needles(limb,.69f,length*.019f,.57f);
        }
        needles(leader,.84f,length*.017f,.52f);
        for(int k=0;k<8;k++){
            float t=.79f+.024f*k;
            V out=across*((k&1)?1.f:-1.f)+front*random(-.48f,.48f);
            fan(leader.pos(t),leader.along(t)+out,length*(1-t)*.63f,.67f);
        }
    }
};
}

static void bough(V base,V tip,float width) {
    if(len(tip-base)>.001f&&width>.001f)treeline::Bough(base,tip,width).grow(base,tip);
}
