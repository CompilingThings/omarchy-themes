// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The six poses and the light each scene throws on the robot.
// Directions: x forward, y up, z toward the robot's near (camera) side.
namespace model {
inline Pose pose(int id){
    Pose p;
    p.palm[0]={0,0,-1};p.palm[1]={0,0,1};
    // standing at ease
    p.arm[0]={{-.08,-1,.16},{.14,-1,.06},{.1,-1,0}};
    p.arm[1]={{.0,-1,-.16},{.2,-1,-.06},{.15,-1,0}};
    p.leg[0]={{.03,-1,.05},{-.03,-1,0},{1,0,.12}};
    p.leg[1]={{.0,-1,-.05},{-.02,-1,0},{1,0,-.16}};
    switch(id){
    case 1: // sprint: near arm and far knee forward, pushing off the near toes
        p.spine={.27,1,0};p.chest={1,0,-.22};
        p.neck={.34,1,0};p.nose={1,-.03,0};p.crown={.03,1,0};
        p.arm[0]={{.46,-.88,.1},{.7,.7,-.2},{.7,.7,-.2}};p.hand[0]=2;
        p.arm[1]={{-.74,-.66,-.18},{.42,-.9,-.02},{.42,-.9,-.02}};p.hand[1]=2;
        p.leg[0]={{-.44,-.9,.04},{-.66,-.75,0},{.42,-.9,0}};p.toe[0]=1.0;
        p.leg[1]={{.9,-.43,-.04},{-.12,-1,0},{.95,.3,0}};
        p.ear[0]={.95,.1,.5,.28,.32};p.ear[1]={1.05,.08,.5,.22,.36};
        p.coat.tail={-.6,-.8,0};p.coat.flare=1.5;p.coat.wave=1.6;p.coat.open=1.8;p.coat.curl=-1.2;
        p.yaw=-.22;p.pitch=.07;
        break;
    case 2: // dive, seen from above and behind: arms lead, legs trail, ears and coat stream back
        p.spine={.06,1,0};p.neck={.25,1,0};p.nose={.5,.87,0};p.crown={-.87,.5,0};
        p.arm[0]={{.2,.95,.34},{.12,.99,.1},{.1,1,0}};p.hand[0]=2;p.palm[0]={1,-.1,0};
        p.arm[1]={{.22,.93,-.42},{.2,.97,-.2},{.2,.98,-.1}};p.hand[1]=2;p.palm[1]={1,-.1,0};
        p.leg[0]={{-.1,-1,.16},{-.2,-.98,.02},{.1,-1,0}};
        p.leg[1]={{.16,-.98,-.2},{-.5,-.87,0},{-.05,-1,0}};
        p.ear[0]={1.45,.1,.8,.14,.18,.3};p.ear[1]={1.62,.1,.8,.18,.12,.25};
        p.coat.tail={-.26,-.96,0};p.coat.flare=2.2;p.coat.wave=1.4;p.coat.open=1.6;
        p.grounded=false;
        p.yaw=-PI/2+.9;p.pitch=-.3;
        break;
    case 3: // floating, reading the clipboard
        p.spine={-.1,1,0};p.neck={.2,1,0};p.nose={.86,-.5,.06};p.crown={.5,.86,0};
        p.prop=1;p.propAt={122,-40,-4};p.propFace={-.32,.6,.73};p.propUp={.83,.56,0};
        p.reach[1]=true;p.target[1]={92,-76,-36};p.pole[1]={-.3,-.8,-.5};p.arm[1].c={.83,.55,.1};p.palm[1]={-.5,.75,.3};p.hand[1]=4;
        p.reach[0]=true;p.target[0]={150,-34,52};p.pole[0]={-.3,-.7,.65};p.arm[0].c={.1,.1,-1};p.palm[0]={-.55,.75,.2};p.hand[0]=4;
        p.leg[0]={{.08,-1,.06},{-.12,-.99,0},{.55,-.83,.1}};
        p.leg[1]={{.5,-.86,-.06},{-.5,-.86,0},{.35,-.94,-.1}};
        p.ear[0]={.3,.16,.5,.1,.1};p.ear[1]={.42,.14,.5,.06,.12};
        p.coat.tail={-.4,-.92,0};p.coat.flare=1.7;p.coat.wave=.8;p.coat.open=1.3;p.coat.curl=-.8;
        p.grounded=false;
        p.yaw=.5;p.pitch=.1;
        break;
    case 4: // standing on the stack with the tablet
        p.spine={.03,1,0};p.neck={.22,1,0};p.nose={.74,-.67,.05};p.crown={.67,.74,0};
        p.prop=2;p.propAt={128,-52,-2};p.propFace={-.3,.62,.72};p.propUp={.86,.5,0};
        p.reach[1]=true;p.target[1]={98,-84,-34};p.pole[1]={-.3,-.8,-.5};p.arm[1].c={.86,.5,.1};p.palm[1]={-.45,.8,.3};p.hand[1]=4;
        p.reach[0]=true;p.target[0]={112,-16,58};p.pole[0]={-.3,-.6,.75};p.arm[0].c={.45,-.55,-.7};p.palm[0]={.5,.8,.3};p.hand[0]=5;
        p.leg[0]={{.02,-1,.07},{-.02,-1,0},{1,0,.18}};
        p.leg[1]={{.05,-1,-.07},{-.05,-1,0},{1,0,-.2}};
        p.yaw=.42;p.pitch=.05;
        break;
    case 5: // at the bench, typing
        p.spine={.09,1,0};p.neck={.3,1,0};p.nose={1,.02,0};p.crown={-.02,1,0};
        for(int s=0;s<2;s++){
            float g=s?-1:1;
            p.reach[s]=true;p.target[s]={s?186.f:168.f,-116,44*g};p.pole[s]={-.35,-1,.6f*g};
            p.arm[s].c={1,-.22,-.1f*g};p.palm[s]={.2,-1,0};p.hand[s]=3;
        }
        p.yaw=.5;p.pitch=.06;
        break;
    default: // on the ring, hands in the coat pockets, looking up
        p.spine={-.04,1,0};p.neck={.1,1,0};p.nose={.8,.6,0};p.crown={-.6,.8,0};
        for(int s=0;s<2;s++){
            float g=s?-1:1;
            p.reach[s]=true;p.target[s]={30,-112,72*g};p.pole[s]={-.7,-.5,.5f*g};p.hand[s]=-1;
            p.coat.pocketed[s]=true;
        }
        p.leg[0]={{.02,-1,.06},{-.02,-1,0},{1,0,.2}};
        p.leg[1]={{.1,-1,-.08},{-.1,-1,0},{1,0,-.22}};
        p.ear[0]={-.2,.14,.5,.05,.08};p.ear[1]={-.08,.12,.5,.08,.05};
        p.yaw=-.28;p.pitch=.05;
    }
    return p;
}
inline Look look(int id){
    Look l;
    static const double heights[]={0,880,690,934,600,1800,650};
    l.height=heights[id];
    const V white=blend(silk,cold,.35),dusk=blend(slate,cold,.3);
    // Lamp and lobe directions are in the sprite's camera space, before any flip.
    switch(id){
    case 1: // the lit trace below, the via ahead, cold room light from behind the viewer
        l.lamps={{{.15,-1,.5},cold*2.1,5},{{1,.15,-.2},blend(cold,silk,.2)*2.6,10},{{-.5,.7,.6},blend(cold,silk,.2)*.45,6}};
        l.sky=dusk*.5;l.floor=cold*.2;
        l.env={{{.2,-1,.3},cold*2.4,.05},{{1,.1,-.3},cold*3,.03},{{-.5,.6,.6},white*.9,.08}};
        break;
    case 2: // the barrel light behind and ahead of the diver
        l.lamps={{{.1,.75,-.6},cold*3.2,9},{{-.7,.1,-.55},cold*1.3,8},{{.3,.4,1},blend(cold,silk,.15)*.75,5}};
        l.sky=cold*.16;l.floor=dusk*.5;
        l.env={{{0,.8,-.6},cold*3.5,.05},{{.2,-.3,1},white*.7,.15}};
        break;
    case 3: // the light at the end of the tunnel, glowing walls all round
        l.lamps={{{1,.12,.12},blend(cold,silk,.3)*2.7,9},{{-.6,.5,.6},cold*.4,5},{{-.2,-1,.3},cold*.45,5},{{-.7,.2,-.7},cold*1.2,9}};
        l.sky=cold*.13;l.floor=cold*.12;
        l.env={{{1,.1,-.3},blend(cold,silk,.3)*4,.04},{{-.6,.4,.6},cold*.8,.12},{{0,-1,.2},cold*.6,.15}};
        break;
    case 4: // the inlet overhead, the lit stack underfoot
        l.lamps={{{.12,1,.3},blend(cold,silk,.25)*3.2,8},{{.2,-1,.5},cold*.9,5},{{-.8,.2,-.5},cold*1.,8},{{.6,.2,.8},cold*.35,5}};
        l.sky=cold*.12;l.floor=cold*.14;
        l.env={{{0,1,.2},blend(cold,silk,.2)*3.5,.05},{{.2,-1,.4},cold*1.2,.12},{{-.8,.2,-.4},cold*1.5,.05}};
        break;
    case 5: // the terminal ahead, the night window behind, the scope at the back
        l.lamps={{{.9,.1,.5},blend(cold,silk,.3)*1.75,6},{{-.5,.45,-.7},cold*1.5,9},{{-.9,-.1,.3},cold*.22,5}};
        l.sky=dusk*.36;l.floor=dusk*.26;l.cloth=.88;
        l.env={{{.9,.08,.5},blend(cold,silk,.3)*3,.05},{{-.4,.4,-.8},cold*1.6,.06},{{-.9,-.2,.3},cold*.9,.04}};
        break;
    default: // the ring underfoot, first light on the horizon, the high star
        l.lamps={{{.25,-1,.2},cold*1.25,5},{{.85,.12,-.5},blend(silk,rose,.25)*1.1,9},{{.55,.75,-.35},cold*.9,10},{{-.6,.4,.7},dusk*2.,5}};
        l.sky=dusk*.7;l.floor=cold*.2;
        l.env={{{0,-1,.2},cold*2.2,.08},{{.85,.1,-.5},blend(silk,rose,.25)*2,.05},{{.55,.75,-.35},cold*3,.01}};
    }
    l.haze=ink;l.veil=0;
    return l;
}
}
