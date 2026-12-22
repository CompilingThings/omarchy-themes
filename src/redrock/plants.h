// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Desert-oasis plants and small life: fronds for palms and ferns, reeds
// and loose flights of birds.
namespace flora {

// A compound leaf. Leaflets leave the midrib in pairs, lean towards the tip
// and hang by their own weight. The outline is set by `shape`: 0 gives the
// long even comb of a palm, 1 the tapering triangle of a fern.
static void frond(V base,V dir,float length,float lift,float droop,float width,
                  int pairs,V col,float shape,int q){
    V flat=norm(V{dir.x,0,dir.z}+V{.0001f,0,0});
    V side=cross(flat,Y);
    float twist=rnd(-.35f,.35f),phase=rnd(0,TAU);
    auto spine=[&](float t){
        return base+(flat*t+Y*(lift*t-droop*t*t))*length+side*(.03f*length*sinf(phase+3*t)*t);
    };
    V prev=spine(0);
    int n=q>=2?pairs:q==1?std::max(7,pairs*2/3):std::max(4,pairs/3);
    float rib=length*.008f;
    for(int i=1;i<=n;i++){
        float t=float(i)/n;
        V p=spine(t);
        V tangent=norm(p-prev);
        V up=norm(cross(side,tangent));
        if(up.y<0)up=-up;
        if(q>=1)tube(prev,p,rib*(1.3f-t),rib*(1.3f-t-1.f/n),3,col*.55f,WOOD);
        float profile=shape>.5f?powf(1-t,.75f)*(.25f+.75f*sm(0,.12f,t)):sinf(PI*powf(t,.62f))*.85f+.15f;
        float w=width*length*profile*rnd(.82f,1.14f);
        for(int s=-1;s<=1;s+=2){
            V out=side*(s*cosf(twist*s))+up*(.32f+sinf(twist));
            V tip=p+(out+tangent*.55f)*w-Y*(w*(shape>.5f?.18f:.42f)*rnd(.6f,1.3f));
            V mid=mix(p,tip,.45f)+up*(w*.06f);
            V e=tangent*(w*(shape>.5f?.2f:.075f)*(q>=2?1:1.9f));
            V c=col*rnd(.74f,1.22f)*(.72f+.4f*t);
            tri(p,mid+e,tip,c,LEAF);
            tri(p,mid-e,tip,c*.8f,LEAF);
        }
        prev=p;
    }
}

static void fern(V p,float size,V col,int q){
    int n=q>=2?ri(4)+8:q==1?6:4;
    float a=rnd(0,TAU);
    for(int i=0;i<n;i++){
        float angle=a+TAU*(i+rnd(-.3f,.3f))/n;
        float l=size*rnd(.7f,1.2f);
        frond(p,axis(angle),l,rnd(.5f,1.1f),rnd(.55f,1.0f),rnd(.2f,.28f),q>=2?15:9,
              col*rnd(.8f,1.2f),1,q);
    }
}

// Date palm: a ringed, leaning trunk and a crown of long arching fronds
// with a skirt of dry ones underneath.
static void palm(V base,float h,float lean,int q){
    V bark=mix(BROWN,MUTED,rnd(.2f,.55f))*rnd(.55f,.8f);
    V green=mix(GREEN,CYAN,rnd(.1f,.5f))*rnd(.34f,.5f);
    float bend=rnd(.04f,.13f)*lean,yaw=rnd(-.5f,.5f);
    V dir=axis(yaw+(lean<0?PI:0));
    auto trunk=[&](float t){return base+Y*(h*t)+dir*(h*fabsf(bend)*(t*t+.4f*t));};
    int n=q>=2?64:q==1?24:7;
    V prev=trunk(-.03f);
    float r0=h*.027f;
    for(int i=1;i<=n;i++){
        float t=float(i)/n;
        V p=trunk(t);
        float r=r0*(1.1f-.3f*t)*(1+.3f*sq(1-t)*sq(1-t));
        // Old leaf bases leave a band of short scales round the trunk.
        if(q>=1)tube(prev,p,r*1.07f,r*.95f,q>=2?10:6,bark*rnd(.78f,1.22f),WOOD);
        else tube(prev,p,r,r,5,bark,WOOD);
        prev=p;
    }
    V top=trunk(1);
    int fronds=q>=2?26:q==1?16:9;
    for(int i=0;i<fronds;i++){
        float a=i*2.399963f+rnd(-.2f,.2f);
        float tier=float(i)/fronds;
        float lift=mix(1.25f,-.05f,tier)+rnd(-.12f,.12f);
        bool dry=tier>.86f;
        V c=dry?mix(BROWN,YELLOW,.45f)*.42f:green*rnd(.8f,1.25f)*(1.2f-.4f*tier);
        frond(top+Y*h*.01f,axis(a),h*rnd(.36f,.5f),lift,dry?1.3f:rnd(.75f,1.05f),
              rnd(.14f,.19f)*(q>=2?1:1.7f),q>=2?30:22,c,0,q);
    }
    if(q>=1)for(int i=0;i<3;i++){
        V c=top+axis(rnd(0,TAU))*r0*1.5f-Y*h*rnd(.02f,.05f);
        for(int j=0;j<(q>=2?9:4);j++)
            ball(c+V{rnd(-1,1),rnd(-1.6f,.2f),rnd(-1,1)}*r0*.8f,one*r0*.36f,6,mix(ORANGE,BROWN,rnd(.2f,.7f))*.8f,STONE);
    }
}

// Tall reeds with a few seed heads.
static void reeds(V p,float h,int n,V col){
    for(int i=0;i<n;i++){
        V v=axis(rnd(0,TAU));
        V b=p+v*(rnd()*h*.3f);
        V top=b+(Y+v*rnd(.05f,.3f))*h*rnd(.6f,1.2f);
        V w=cross(v,Y)*(h*.014f);
        V mid=mix(b,top,.5f)+v*h*.03f;
        V c=col*rnd(.7f,1.25f);
        tri(b-w,b+w,mid+w*.8f,c*.7f,GRASS);
        tri(mid+w*.8f,mid-w*.8f,b-w,c*.85f,GRASS);
        tri(mid-w*.8f,mid+w*.8f,top,c,GRASS);
        if(i%5==0)tube(top,top+Y*h*.09f,h*.012f,h*.009f,5,mix(BROWN,ORANGE,.2f)*.6f,WOOD);
    }
}

static std::vector<Light> glows;

} // namespace flora

// Each bird has a banking angle, a forked tail and articulated wings.
static void flight(float x,float y,float span,int n,float near,float far,float size,V c){
    for(int j=0;j<n;j++){
        float u=j/float(n)-.5f;
        float depth=rnd(near,far);
        V p=cam.at(x+u*span+rnd(-.021f,.021f),y+u*.094f+rnd(-.047f,.047f),depth);
        p+=cam.up*(j%2?.93f:-.41f)*size*2.6f;
        float scale=rnd(.19f,.56f)*size*2.6f,bank=rnd(-.71f,.72f),beat=rnd(-.33f,.79f);
        V across=(X*cosf(bank)+Y*sinf(bank))*scale;
        V up=(Y*cosf(bank)-X*sinf(bank))*scale;
        V line=norm(Z+X*rnd(-.8f,.9f))*scale;
        ball(p,V{.10f,.091f,.25f}*scale,6,c);
        for(int dir:{-1,1}){
            // Arm lifted to the wrist, hand drooping: the shallow M of a
            // gliding bird rather than a plain V.
            float lift=.1f+.22f*fabsf(beat);
            V elbow=p+across*(dir*.42f)+up*lift;
            V wrist=p+across*(dir*.74f)+up*(lift*.8f)-line*.08f;
            V tip=p+across*(dir*1.08f)+up*(lift*.25f-.06f)-line*.3f;
            V edge=elbow-line*.24f-up*.03f;
            V back=wrist-line*.2f-up*.02f;
            quad(p+line*.16f,elbow,edge,p-line*.2f,c);
            quad(elbow,wrist,back,edge,c);
            tri(wrist,tip,back,c);
            tri(p,p-line*.18f,p-line*.56f+across*dir*.18f,c);
        }
    }
}
