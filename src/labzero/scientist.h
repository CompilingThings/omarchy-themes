// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Assembles the robot from a pose: bone directions for the spine, neck,
// arms and legs, the hand styles, ear angles, coat state and the camera.
namespace model {
struct Pose {
    V spine{0,1,0},chest{1,0,0};             // lean and facing of the torso
    V neck{.12,1,0},nose{1,0,0},crown{0,1,0};
    Limb arm[2],leg[2];                       // 0 = near side (+z), 1 = far side
    V palm[2];                                // palm normals
    int hand[2]={0,0};                        // grip style; -1 hides the hand (in a pocket)
    float toe[2]={0,0};
    EarPose ear[2];
    CoatPose coat;
    bool reach[2]={false,false};              // solve the arm to a wrist target instead
    V target[2],pole[2];                      // chest space: wrist position and elbow hint
    int prop=0;                               // 1 clipboard, 2 tablet
    V propAt,propFace{0,1,0},propUp{1,0,0};   // chest space
    bool grounded=true;
    float yaw=0,pitch=0,roll=0;               // camera orbit, radians
};
constexpr float tall=1000;                    // sole to ear tip of the standing robot, model units
inline F camera(const Pose& p){
    F c;
    c.a={cos(p.yaw),0,-sin(p.yaw)};
    c.c={sin(p.yaw)*cos(p.pitch),sin(p.pitch),cos(p.yaw)*cos(p.pitch)};
    c.b=cross(c.c,c.a);
    V a=axisTurn(c.a,c.c,p.roll),b=axisTurn(c.b,c.c,p.roll);c.a=a;c.b=b;
    return c;
}
struct Skeleton {
    F pelvis,chest,head,prop,upper[2],fore[2],palm[2],thigh[2],shin[2],foot[2];
    V neckBase,neckTop;
    float low;
};
inline Skeleton skeleton(const Pose& p,V root){
    Skeleton k;
    V side=unit(cross(p.chest,p.spine));
    k.pelvis=frame(root,p.spine,p.chest);
    k.chest=frame(root+unit(p.spine)*125,p.spine,p.chest);
    k.neckBase=k.chest.out({5,80,0});
    k.neckTop=k.neckBase+unit(p.neck)*30;
    k.head=frame(k.neckTop,p.crown,p.nose);
    k.head.o=k.head.out({16,42,0});
    k.prop=k.chest.sub(p.propAt,p.propUp,p.propFace);
    k.low=1e9f;
    for(int s=0;s<2;s++){
        float sg=s?-1:1;
        V sh=k.chest.out({4,50,93*sg});
        V ua=unit(p.arm[s].a),fa=unit(p.arm[s].b);
        if(p.reach[s]){
            V t=k.chest.out(p.target[s])-sh;
            float d=min(len(t),286.f),a=(150*150-137*137+d*d)/(2*d),h=sqrtf(max(0.f,150*150-a*a));
            V dir=unit(t),pole=k.chest.vec(p.pole[s]);
            pole=unit(pole-dir*dp(pole,dir));
            V elbow=dir*a+pole*h;
            ua=unit(elbow);fa=unit(dir*d-elbow);
        }
        V hinge=unit(cross(ua,fa)+side*.12f);
        k.upper[s]=bone(sh,ua,hinge);
        V elbow=sh+ua*150;
        k.fore[s]=bone(elbow,fa,hinge);
        V wrist=elbow+fa*137;
        k.palm[s]=frame(wrist,-unit(p.arm[s].c),-p.palm[s]);
        V hip=k.pelvis.out({0,-14,43*sg});
        V th=unit(p.leg[s].a),sn=unit(p.leg[s].b);
        V knee=unit(cross(sn,th)+side*.12f);
        k.thigh[s]=bone(hip,th,knee);
        k.shin[s]=bone(hip+th*200,sn,knee);
        V ankle=hip+th*200+sn*190;
        F f;f.o=ankle;f.a=unit(p.leg[s].c);f.c=unit(knee-f.a*dp(knee,f.a));f.b=cross(f.c,f.a);
        k.foot[s]=f;
        F tf=f.at({62,-42,0});
        V ta=axisTurn(tf.a,tf.c,p.toe[s]);
        for(V q:{f.out({-36,-42,0}),f.out({60,-42,0}),tf.o+ta*44})k.low=min(k.low,q.y);
    }
    return k;
}
void props(Rig& rig,const Skeleton& k,int prop);
inline void scientist(Rig& rig,const Pose& p){
    V root;
    if(p.grounded)root.y=-skeleton(p,{}).low;
    Skeleton k=skeleton(p,root);
    head(rig,k.head,p.ear);
    neck(rig,k.neckBase-k.chest.b*8,k.neckTop+k.head.b*6,k.chest.a);
    torso(rig,k.chest,k.pelvis);
    for(int s=0;s<2;s++){
        float sg=s?-1:1;
        leg(rig,k.thigh[s],k.shin[s],k.foot[s],p.toe[s],sg);
        forearm(rig,k.fore[s],sg);
        if(p.hand[s]>=0)hand(rig,k.palm[s],p.hand[s],-sg);
    }
    F upper[2]={k.upper[0],k.upper[1]},fore[2]={k.fore[0],k.fore[1]};
    coat(rig,k.chest,p.coat,upper,fore);
    props(rig,k,p.prop);
}
}
