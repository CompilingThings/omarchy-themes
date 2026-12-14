// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The clipboard with its ruled record sheet and the tablet with a lit table.
// Prop frame: y is the face normal, x runs up the page, z across it.
namespace model {
inline float hash1(int i){unsigned h=i*2654435761u;h^=h>>15;h*=2246822519u;h^=h>>13;return (h&0xffff)/65535.f;}
inline void props(Rig& rig,const Skeleton& k,int prop){
    if(prop==1)rig.add(k.prop,{},{64,10,48},[](V p){
        Hit h=H(cbox(p,{56,1.6f,41},1.2f),GRAPH);
        // sheet with rows of records and a tick column
        float sheet=cbox(p-V{-3,2,0},{49,.6f,36},.3f);
        int row=int(floorf((p.x+50)/6.4f));
        float in=fabsf(p.x+50-(row+.5f)*6.4f);
        bool ink=row>=1&&row<14&&in<1.25f&&p.z>-31&&(p.z<-22||(p.z>-18&&p.z<-18+18+22*hash1(row))||(p.z>27&&p.z<31&&row%4!=2));
        if(row==14)ink=in<1.6f&&p.z>-31&&p.z<5;
        h=U(h,H(sheet,ink?INKED:PAPER));
        h=U(h,H(cbox(p-V{50,3.4f,0},{6,2.4f,16},1.4f),STEEL));
        h=U(h,H(cylZ(p-V{47,5.4f,0},2.4f,19,.8f),STEEL));
        return h;
    });
    if(prop==2)rig.add(k.prop,{},{58,10,44},[](V p){
        Hit h=H(cbox(p,{50,2.6f,37},1.6f),GRAPH);
        float face=cbox(p-V{0,2.4f,0},{46,.6f,33},.3f);
        int row=int(floorf((p.x+46)/7.2f));
        float in=fabsf(p.x+46-(row+.5f)*7.2f);
        bool lit=row>=1&&row<12&&in<1.5f&&p.z>-29&&(p.z<-20||(p.z>-16&&p.z<-16+14+20*hash1(row+7))||(p.z>22&&p.z<28));
        if(row==9)lit=in<2.9f&&fabsf(p.z)<30;                 // selected record
        if(row==12)lit=in<1.1f&&fabsf(p.z)<30;
        h=U(h,H(face,lit?SCREEN:GLASS));
        return h;
    });
}
}
