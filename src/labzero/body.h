// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The robot's frame: chamfered chest and pelvis blocks, a segmented waist,
// eight-sided limb cores under separate ceramic plates, hinge barrels with
// steel caps, pistons, long two-part feet and four-finger hands.
namespace model {
struct Limb {V a,b,c;};
// Bone frame: origin at the joint, the bone runs down local -y, x faces away from the fold.
inline F bone(V o,V dir,V hinge){
    F f;f.o=o;f.b=-unit(dir);f.c=unit(hinge-f.b*dp(hinge,f.b));f.a=cross(f.b,f.c);return f;
}
inline Hit hingeZ(V p,float r,float h){ // barrel with steel caps and a lit ring
    Hit k=H(chamCylZ(p,r,h,2.5f),GRAPH);
    float az=fabsf(p.z);
    k=U(k,H(chamCylZ({p.x,p.y,az-h},r*.62f,2.2f,1.2f),STEEL));
    k=U(k,H(max(fabsf(l2(p.x,p.y)-r*.8f)-1.3f,fabsf(az-h)-.9f),ICEDIM));
    return k;
}
inline void torso(Rig& rig,F ch,F pv){
    rig.add(ch,{0,15,0},{70,80,100},[](V p){
        V q=p-V{0,15,0};
        Hit h=H(tcbox(q,34,48,44,84,60,9),GRAPH);
        // two ceramic breast plates with a centre seam, cut back toward the arms
        float plate=tcbox(q-V{9,6,0},33,43,42,72,46,7);
        plate=max(plate,-q.x+16);
        plate=groove(plate,p.z,1.6f);
        plate=groove(plate,q.y+18+.22f*fabsf(p.z),1.2f);
        h=U(h,H(plate,CREAM));
        // core light on the sternum
        V c=p-V{51,30,0};
        h=U(h,H(chamCylX(c,11,2.6f,1.2f),STEEL));
        h=U(h,H(cylX(c-V{1.2,0,0},7.5f,2.4f),ICE));
        // back plate and shoulder barrels
        float back=max(tcbox(q-V{-8,8,0},32,40,40,68,44,7),q.x+18);
        back=groove(back,p.z,1.4f);
        h=U(h,H(back,CREAM));
        h=U(h,H(chamCylZ({p.x-4,p.y-50,fabsf(p.z)-88},21,9,3),GRAPH));
        return h;
    });
    // waist: three graphite vertebrae between chest and pelvis
    for(int i=0;i<3;i++){
        float t=(i+.5f)/3;
        V a=ch.out({0,-45,0}),b=pv.out({0,24,0});
        F f=frame(blend(a,b,t),blend(ch.b,pv.b,t),blend(ch.a,pv.a,t));
        float w=1-.07f*i;
        rig.add(f,{},{46,16,56},[w](V p){
            Hit h=H(cbox(p,{27*w,8.2f,40*w},4),GRAPH);
            h=U(h,H(cbox(p-V{4,0,0},{27*w,3,34*w},1.5f),RUBBER));
            for(float z:{-22.f,22.f})h=U(h,H(cylY(p-V{-24,0,z},3.2f,13),STEEL));
            return h;
        });
    }
    rig.add(pv,{0,-4,0},{50,44,80},[](V p){
        Hit h=H(tcbox(p,24,36,32,50,22,7),CREAM);
        h.d=groove(h.d,p.y-8,1.2f);
        h.d=max(h.d,-cbox(p-V{34,-6,0},{10,10,12},2));
        h=U(h,H(tcbox(p-V{0,-4,0},21,30,28,44,24,6),GRAPH));
        h=U(h,H(cbox(p-V{27,-6,0},{4,8,10},1.5f),ICEDIM));
        h=U(h,hingeZ({p.x,p.y+14,fabsf(p.z)-47},19,10));
        return h;
    });
}
// thigh and shin frames from bone(); sg = +1 near side, -1 far side.
inline void leg(Rig& rig,F th,F sh,F ft,float toe,float sg){
    rig.add(th,{0,-100,0},{44,125,44},[sg](V p){
        Hit h=H(octbar(p,200,24,19),GRAPH);
        V q=p-V{5,-96,0};
        float plate=tcbox(q,22,21,29,27,62,6);
        plate=max(plate,-(q.x+13));                 // open at the back
        plate=groove(plate,q.y-22-.3f*q.x,1.2f);
        h=U(h,H(plate,CREAM));
        h=U(h,H(cbox(p-V{4,-100,sg*27.5f},{3.2f,34,1.6f},1),ICEDIM));
        h=U(h,H(capsule(p,{-22,-30,0},{-20,-172,0},3.4f),STEEL));
        return h;
    });
    rig.add(sh,{0,-95,0},{48,125,44},[](V p){
        Hit h=hingeZ(p,19,24);
        h=U(h,H(octbar(p-V{-4,-14,0},176,17,12),GRAPH));
        V q=p-V{8,-98,0};
        float greave=tcbox(q,14,15,22,22,72,6);
        greave=max(greave,-(q.x+12));
        greave=max(greave,(q.x-14)*.92f+(fabsf(q.z))*.39f-9);   // keel down the front
        greave=groove(greave,q.y+38,1.2f);
        h=U(h,H(greave,CREAM));
        h=U(h,H(max(chamCylZ(p-V{4,2,0},25,20,3),max(-(p.x-9),p.y-19)),CREAM));   // knee guard
        h=U(h,H(capsule(p,{-17,-22,0},{-15,-168,0},3.f),STEEL));
        h=U(h,H(cylY(p-V{-17,-62,0},5,34,1),GRAPH));
        return h;
    });
    static const Outline heel={{-36,-42},{-40,-24},{-24,-7},{14,-3},{40,-12},{60,-20},{60,-42}};
    static const Outline toes={{0,-22},{22,-27},{40,-34},{44,-42},{0,-42}};
    rig.add(ft,{10,-22,0},{62,34,36},[](V p){
        Hit h=hingeZ(p,12.5f,20);
        float w=19+4*sat((p.x+36)/96);
        float d=slab(poly(heel,p.x,p.y),p.z,w,6);
        d=groove(d,p.y+35.5f,1.1f);
        d=groove(d,p.x-26-.5f*(p.y+20),1.f);
        h=U(h,H(d,p.y<-35.5f?RUBBER:CREAM));
        h=U(h,H(slab(poly(heel,p.x,p.y)+3,p.z,w-3,3),GRAPH));
        h=U(h,H(capsule(p,{-26,-12,0},{-22,22,0},2.6f),STEEL));   // heel tendon
        return h;
    });
    F tf=ft.at({62,-42,0});
    V a=axisTurn(tf.a,tf.c,toe),b=axisTurn(tf.b,tf.c,toe);tf.a=a;tf.b=b;
    rig.add(tf,{22,10,0},{34,22,34},[](V p){
        V q{p.x,p.y-42,p.z};
        float w=23-6*sat(p.x/44);
        float d=slab(poly(toes,q.x,q.y),q.z,w,5);
        d=max(d,1.6f-p.x);
        d=groove(d,q.z,1.f);
        Hit h=H(d,q.y<-35.5f?RUBBER:CREAM);
        d=groove(h.d,q.y+35.5f,1.1f);h.d=d;
        h=U(h,H(cylZ(p-V{0,8,0},5,20,1),GRAPH));
        return h;
    });
}
// Finger curls for each hand style: {knuckle, middle, tip} in radians, plus spread and thumb.
struct Grip {float curl[4][3];float spread,thumbOut,thumbCurl;};
inline Grip grip(int style){
    switch(style){
        case 1:return {{{1.45,1.6,1.1},{1.5,1.65,1.1},{1.5,1.65,1.1},{1.45,1.6,1.1}},0,.5,1.2};            // fist
        case 2:return {{{.06,.08,.06},{.02,.06,.05},{.05,.08,.06},{.12,.12,.08}},.05,.35,.15};          // blade
        case 3:return {{{.5,.75,.45},{.38,.7,.5},{.55,.8,.45},{.45,.6,.4}},.1,.8,.35};                  // typing
        case 4:return {{{.9,1.2,.7},{.95,1.2,.7},{.95,1.2,.7},{.9,1.15,.7}},.03,.9,.5};                 // holding an edge
        case 5:return {{{.1,.12,.08},{1.25,1.5,1.},{1.3,1.5,1.},{1.3,1.5,1.}},.02,.6,.9};               // pointing
        default:return {{{.28,.42,.3},{.34,.5,.34},{.4,.55,.36},{.48,.6,.4}},.07,.55,.3};               // relaxed
    }
}
// Hand frame: fingers run down local -y, +x is the back of the hand, thumb on side*z.
inline void hand(Rig& rig,F hf,int style,float side){
    Grip g=grip(style);
    rig.add(hf,{0,-18,0},{20,30,26},[side](V p){
        Hit h=H(chamCylZ(p,8.5f,11,2),GRAPH);
        V q=p-V{0,-24,0};
        h=U(h,H(cbox(q,{5.6f,15,16.5f},3),GRAPH));
        float plate=cbox(q-V{3.6f,-1,0},{3.4f,13,15},2.4f);
        plate=groove(plate,q.y-2+.5f*side*q.z,1);
        h=U(h,H(plate,CREAM));
        h=U(h,H(cylZ(p-V{0,-39,0},4.2f,16.5f,1),STEEL));
        return h;
    });
    static const float length[4]={.95f,1,.93f,.78f},seg[3]={17,13,10.5f};
    for(int i=0;i<4;i++){
        float z=(-12.2f+8.13f*i)*side;
        F f=hf.at({0,-39,z});
        float yaw=g.spread*(i-1.5f)*side;
        V a=axisTurn(f.a,f.a,0),b=axisTurn(f.b,f.a,-yaw),c=axisTurn(f.c,f.a,-yaw);f.a=a;f.b=b;f.c=c;
        for(int j=0;j<3;j++){
            float bend=g.curl[i][j];
            V na=axisTurn(f.a,f.c,-bend),nb=axisTurn(f.b,f.c,-bend);f.a=na;f.b=nb;
            float l=seg[j]*length[i],w=3.7f-.35f*j;
            rig.add(f,{0,-l/2,0},{7,l/2+5,7},[l,w,j](V p){
                Hit h=H(cbox(p-V{0,-l/2-.6f,0},{w,l/2-1.5f,w},1.5f),j==2?GRAPH:CREAM);
                if(j==2)h=U(h,H(cbox(p-V{1.2f,-l/2-.6f,0},{w-.6f,l/2-2.6f,w-.8f},1.2f),CREAM));
                h=U(h,H(cylZ(p,w-.5f,w+.3f,.6f),GRAPH));
                return h;
            });
            f.o=f.out({0,-l,0});
        }
    }
    // thumb: two segments from the side of the palm
    F f=hf.at({-3,-12,15.5f*side});
    V b=axisTurn(f.b,f.a,side*g.thumbOut);
    b=axisTurn(b,f.c,-.5f);
    f=frame(f.o,b,f.a);
    for(int j=0;j<2;j++){
        float bend=j?g.thumbCurl:g.thumbCurl*.4f;
        V na=axisTurn(f.a,f.c,-bend),nb=axisTurn(f.b,f.c,-bend);f.a=na;f.b=nb;
        float l=j?13:16,w=4.3f-.4f*j;
        rig.add(f,{0,-l/2,0},{8,l/2+6,8},[l,w](V p){
            Hit h=H(cbox(p-V{0,-l/2-.6f,0},{w,l/2-1.5f,w},1.6f),CREAM);
            h=U(h,H(cylZ(p,w-.4f,w+.3f,.6f),GRAPH));
            return h;
        });
        f.o=f.out({0,-l,0});
    }
}
// Bare forearm below the rolled sleeve.
inline void forearm(Rig& rig,F fa,float side){
    rig.add(fa,{0,-70,0},{30,90,30},[side](V p){
        Hit h=hingeZ(p,15,17);
        h=U(h,H(octbar(p-V{0,-10,0},122,12.5f,9),GRAPH));
        V q=p-V{2.5f,-84,0};
        float plate=tcbox(q,10.5f,11.5f,15,16.5f,38,4.5f);
        plate=max(plate,-(q.x+7));
        plate=groove(plate,q.y+6,1.1f);
        h=U(h,H(plate,CREAM));
        h=U(h,H(cbox(p-V{5,-82,side*16.6f},{2.2f,20,1.2f},.8f),ICEDIM));
        h=U(h,H(capsule(p,{-12,-40,5},{-10,-128,4},2.1f),STEEL));
        h=U(h,H(capsule(p,{-12,-40,-5},{-10,-128,-4},2.1f),STEEL));
        h=U(h,H(chamCylY(p-V{0,-129,0},10.5f,3.5f,1.5f),STEEL));
        return h;
    });
}
}
