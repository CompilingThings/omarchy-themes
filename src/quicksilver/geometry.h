// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "common.h"

inline V rx(V v,float a){float c=cosf(a),s=sinf(a);return {v.x,c*v.y-s*v.z,s*v.y+c*v.z};}
inline V ry(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x+s*v.z,v.y,-s*v.x+c*v.z};}
inline V rz(V v,float a){float c=cosf(a),s=sinf(a);return {c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
inline V low(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V high(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline float max3(V a){return max(a.x,max(a.y,a.z));}
inline float min3(V a){return min(a.x,min(a.y,a.z));}
inline float fifth(float x){return sq(sq(x))*x;}

struct Ray {
    V o,d,inv;
    Ray(V a,V b):o(a),d(b),inv(1.f/(b+1.e-25f)){}
};
struct Box {
    V lo=1.e20f,hi=-1.e20f;
    void add(V p){lo=low(lo,p);hi=high(hi,p);}
    float cost(){V v=hi-lo;return v.x*v.y+v.y*v.z+v.z*v.x;}
    bool meets(const Ray&r,float t) const {
        V a=(lo-r.o)*r.inv,b=(hi-r.o)*r.inv;
        return max(0.f,max3(low(a,b)))<=min(t,min3(high(a,b)));
    }
};

struct Vertex {V p,n,uv;};
struct Hit {
    float t=1.e7f,u=0,v=0;
    int id=-1;
};
struct Mesh {
    struct Face {int a,b,c;};
    struct Node {Box box; int first,n,axis;};
    std::vector<Vertex> verts;
    std::vector<Face> faces;
    std::vector<Node> nodes;

    // Rows along the path. Columns across a ribbon or around a tube.
    template<class F> void grid(int rows,int cols,F surface){
        int base=verts.size();
        for(int i=0;i<=rows;i++)for(int j=0;j<=cols;j++){
            verts.push_back(surface(i,j));
            if(i && j){
                int c=base+i*(cols+1)+j,b=c-cols-1;
                faces.push_back({b-1,b,c});
                faces.push_back({b-1,c,c-1});
            }
        }
    }
    V center(Face f) const {return (verts[f.a].p+verts[f.b].p+verts[f.c].p)*.33333333f;}

    void split(int id,int first,int count){
        Box b,mid;
        for(int k=first;k<first+count;k++){
            Face f=faces[k];
            b.add(verts[f.a].p);b.add(verts[f.b].p);b.add(verts[f.c].p);
            mid.add(center(f));
        }
        b.lo-=2.e-6f;b.hi+=2.e-6f;
        if(count<=6){nodes[id]={b,first,count,0};return;}
        V extent=mid.hi-mid.lo;
        int axis=extent.x>=max(extent.y,extent.z)?0:extent.y>extent.z?1:2;
        float m=.5f*(mid.lo[axis]+mid.hi[axis]);
        auto start=faces.begin()+first;
        int n=std::partition(start,start+count,[&](Face f){return center(f)[axis]<m;})-start;
        if(n==0||n==count)n=count/2;
        int l=nodes.size();
        nodes[id]={b,l,0,axis};
        nodes.resize(l+2);
        split(l,first,n);split(l+1,first+n,count-n);
    }
    void build(){
        nodes.reserve(faces.size());nodes.resize(1);
        split(0,0,faces.size());
    }
    template<bool shadow=false> Hit intersect(const Ray&r) const {
        Hit h;
        int stack[64],sp=0;
        stack[sp++]=0;
        while(sp){
            const Node&node=nodes[stack[--sp]];
            if(!node.box.meets(r,h.t))continue;
            if(node.n==0){
                int near=r.d[node.axis]<0;
                stack[sp++]=node.first+1-near;
                stack[sp++]=node.first+near;
                continue;
            }
            for(int k=node.first;k<node.first+node.n;k++){
                Face f=faces[k];
                V a=verts[f.a].p,e=verts[f.b].p-a,g=verts[f.c].p-a;
                V p=cross(r.d,g),s=r.o-a;
                float det=dot(e,p);
                if(fabsf(det)<1.e-13f)continue;
                float inv=1.f/det,u=dot(s,p)*inv;
                if(u<-.00001f || u>1.00001f)continue;
                V q=cross(s,e);
                float v=dot(r.d,q)*inv;
                if(v<-.00001f || v+u>1.00001f)continue;
                float t=dot(g,q)*inv;
                if(t<.00004f || t>=h.t)continue;
                h={t,u,v,k};
                if(shadow)return h;
            }
        }
        return h;
    }
    V interp(Hit h,V Vertex::*field) const {
        Face f=faces[h.id];
        return (1-h.u-h.v)*(verts[f.a].*field)+h.u*(verts[f.b].*field)+h.v*(verts[f.c].*field);
    }
};
