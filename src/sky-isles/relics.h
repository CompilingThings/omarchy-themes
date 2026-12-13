// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace antiquities {

// Sections of a continuous cord. Choose a guide almost normal to the path to
// keep the braid from turning as it goes over a bend.
template<class Curve>
void cord(Curve p, int n, V guide, float r0, float r1, int sides,
          V col, int mat=WOOD) {
    V edge[12]{};
    for (int i=0; i<=n; ++i) {
        float t=float(i)/n;
        V o=p(t), d=p(float(i<n?i+1:n)/n)-p(float(i>0?i-1:0)/n);
        V v=norm(cross(d,guide)), u=norm(cross(v,d));
        V first{},prev{},last{};
        for (int k=0; k<=sides; ++k) {
            int j=k%sides;
            float a=j*TAU/sides;
            V q=o+(u*cosf(a)+v*sinf(a))*mix(r0,r1,t);
            V old=k==sides?first:edge[j];
            if (!k) first=old;
            if (k && i) quad(last,old,q,prev,col,mat);
            edge[j]=q;
            last=old;
            prev=q;
        }
    }
}

// Wrapped standing line. The helix actually climbs the post and crosses the
// diagonal line so the projected knots read from either side of the bridge.
void lashing(V o, V u, V v, float w, int turns, V col) {
    V d=norm(cross(u,v));
    cord([&](float t) {
        float a=t*turns*TAU;
        return o+(u*cosf(a)+v*sinf(a)+d*((t-.5f)*turns*.41f))*w;
    },turns*8,d,.23f*w,.23f*w,4,col,CLOTH);
}

// A three-strand hawser in section. Rotate the shallow valleys with distance
// so the lay remains legible on the closest part of the span.
template<class Path>
void hawser(Path path,V side,float radius,int count,int quality,V color) {
    if(quality<2) {
        cord(path,count,side,radius,radius,quality?7:4,color,CLOTH);
        return;
    }
    int steps=std::min(590,5*count);
    V rim[2][9];
    float phase=0;
    for(int k=0;k<=steps;++k) {
        float t=float(k)/steps;
        V p=path(t),v=norm(cross(path(t+.001f)-path(t-.001f),side));
        if(k) phase+=std::min(.49f,len(p-path(float(k-1)/steps))*.389f/radius);
        V *a=rim[k%2],*b=rim[1-k%2];
        for(int i=0;i<9;++i) {
            float angle=phase+i*TAU/9;
            a[i]=p+(side*cosf(angle)+v*sinf(angle))*(radius*(i%3?1.04f:.78f));
        }
        if(k) for(int i=0;i<9;++i) {
            int j=(i+1)%9;
            quad(a[i],a[j],b[j],b[i],color*(.9f+.09f*(i/3)),CLOTH);
        }
    }
}

void span(V a, V b, float w, float sag, int q) {
    V forward=norm(V{b.x-a.x,0,b.z-a.z}), side=cross(Y,forward);
    int limit=q==2?145:q==1?90:50;
    int n=std::min(limit,std::max(4,int((len(b-a)+sag*.46f)/(w*.137f))));
    // Equal horizontal intervals under a distributed deck load.
    auto deck=[&](float t) {
        return mix(a,b,t)-Y*(4*t*(1-t)*sag);
    };
    auto rail=[&](float t,float hand) {
        float sway=.012f*sinf(19*t+hand)*sinf(t*PI);
        return deck(t)+(Y*(.585f-.027f*sinf(t*PI)+sway)+side*(.555f*hand+sway))*w;
    };
    V wood=mix(BROWN,FOREGROUND,.17f), cut=wood*.54f;
    V line=mix(FOREGROUND,BROWN,.32f), bind=mix(line,YELLOW,.35f);
    V iron=mix(DARK_BACKGROUND,BROWN,.14f);
    for (int i=0; i<n; ++i) {
        float t=(i+.5f)/n;
        V step=deck(float(i+1)/n)-deck(float(i)/n);
        V up=norm(cross(step,side)), along=norm(step);
        V o=deck(t)+side*(w*rnd(-.019f,.019f));
        V x=side*(w*rnd(.48f,.54f))+up*(w*rnd(-.009f,.009f))
            +along*(rnd(-.085f,.085f)*len(step));
        V y=up*(w*rnd(.015f,.021f)), z=step*rnd(.392f,.477f);
        V c=mix(wood,LIGHT_FOREGROUND,rnd(0,.19f))*rnd(.58f,1.12f);
        if (!q) box(o-y,x,y,z,c,WOOD);
        if (q) {
            // End grain, worn chamfers, pegs and splits running from the cut.
            V shortX=x*.977f;
            quad(o-shortX-z,o-shortX+z,o+shortX+z,o+shortX-z,c,WOOD);
            V bottom=o-2*y;
            quad(bottom-x-z,bottom-x+z,bottom+x+z,bottom+x-z,c*.83f,WOOD);
            for (float sign : {-1.f,1.f}) {
                V e=o+shortX*sign, bevel=o+x*sign-y*.48f;
                quad(bevel-z,bevel+z,e+z,e-z,c*1.22f,WOOD);
                V cap=bottom+x*sign;
                quad(cap-z,cap+z,bevel+z,bevel-z,c*.67f,WOOD);
                V face=o+z*sign;
                quad(face-shortX,face+shortX,face+x-2*y,face-x-2*y,c,WOOD);
                for (float s : {-1.f,1.f})
                    tri(face+shortX*s,face+x*s-y*.48f,face+x*s-2*y,c,WOOD);
                if (q==2) {
                    V nail=o+x*(sign*.788f);
                    tube(nail-up*(w*.003f),nail+up*(w*.004f),w*.012f,w*.009f,6,iron,METAL);
                    if (i%3==1) {
                        V join=deck(t)+side*(sign*w*.435f);
                        cord([&](float f) {
                            return join+up*((.044f*cosf(TAU*f)-.037f)*w)
                                +z*(1.24f*sinf(TAU*f))+side*(.042f*(f-.5f)*w);
                        },12,side,w*.008f,w*.008f,5,line,CLOTH);
                    }
                    int checks=ri(4);
                    for (int k=0; k<checks; ++k) {
                        V tip=e+z*rnd(-.8f,.8f)+up*(w*.0008f);
                        tri(tip-z*.045f,tip+z*.045f,
                            tip-x*(sign*rnd(.08f,.56f))+z*rnd(-.04f,.04f),cut,WOOD);
                    }
                }
            }
        }
    }
    int bays=std::max(2,n/(q?5:6));
    for (float hand : {-1.f,1.f}) {
        auto foot=[&](float t) {
            return deck(t)+(side*(hand*.435f)-Y*.05f)*w;
        };
        auto palm=[&](float t) { return rail(t,hand); };
        hawser(foot,side,w*.026f,n,q,line*.76f);
        hawser(palm,side,w*.019f,n,q,line);
        for (int k=0; k<=bays; ++k) {
            float t=float(k)/bays;
            V low=foot(t), high=palm(t), axis=norm(high-low);
            V radial=cross(axis,forward);
            bool end=k==0 || k==bays;
            if (end) {
                V head=high+axis*w*.281f;
                tube(low-axis*w*.26f,head,w*.071f,w*.058f,q?9:5,wood*.7f);
                tube(head-axis*w*.09f,head-axis*w*.054f,w*.063f,w*.062f,
                     q?9:5,iron,METAL);
                if (q) {
                    lashing(high,radial,forward,w*.071f,4,bind);
                    lashing(low+axis*w*.066f,radial,forward,w*.083f,3,bind*.7f);
                    V tie=head-axis*w*.137f;
                    lashing(tie,radial,forward,w*.064f,3,RED*.82f);
                    // Loose ribbon ends blown out over the drop.
                    for (int j=0; j<2; ++j) {
                        V last=tie, edge=forward*w*.023f;
                        for (int h=1; h<=9; ++h) {
                            float f=h/9.f;
                            V p=tie+(X*((.19f+j*.08f)*f)-Y*(.26f*f*f)
                                +side*(hand*.081f*f)+Z*(.032f*sinf(6*f)))*w;
                            V e=(forward*cosf(f*3+j)+Y*sinf(f*3+j))*w*.025f;
                            quad(last-edge,last+edge,p+e,p-e,j?ORANGE:RED,CLOTH);
                            last=p; edge=e;
                        }
                    }
                }
            } else {
                tube(low,high,w*.012f,w*.011f,q?5:3,line*.92f,CLOTH);
                if (q==2) {
                    lashing(high,side,Y,w*.022f,3,bind);
                    lashing(low,side,Y,w*.029f,3,bind*.86f);
                } else if (q) {
                    tube(high-forward*(w*.022f),high+forward*(w*.022f),
                         w*.027f,w*.027f,5,bind,CLOTH);
                }
            }
            if (k<bays && q) {
                // Smaller stays between the verticals, twined around the
                // underside of a plank and pulled up to the next hand knot.
                float mid=(k+.5f)/bays;
                V join=foot(mid);
                for (V p : {high,palm(float(k+1)/bays)}) {
                    cord([&](float f) {
                        return mix(join,p,f)-Y*(.054f*w*f*(1-f));
                    },q==2?4:2,side,w*.006f,w*.006f,4,line*.94f,CLOTH);
                }
                if (q==2) {
                    lashing(join,side,Y,w*.029f,2,bind*.73f);
                    if (!ri(4)) {
                        cord([&](float f) {
                            return join+(side*(hand*.07f*sinf(f*3))-
                                   Y*(f*.265f)+X*(.134f*f*f))*w;
                        },7,forward,w*.009f,w*.004f,4,bind*.72f,CLOTH);
                    }
                }
            }
        }
    }
}

// Hammered copper crown, bamboo ribs and a hanging silk shade. Each profile
// is turned about the plumb line. The lower skirt follows the taller ribs.
void pendant(V top, float h, int q) {
    int ribs=q==2?8:6, slices=q==2?32:q?12:8;
    float spin=rnd(0,TAU);
    V frame=mix(BROWN,BACKGROUND,.54f), brass=mix(BROWN,YELLOW,.48f);
    V roof=mix(BACKGROUND,BLUE,.19f);
    V paper=mix(ORANGE,YELLOW,rnd(.05f,.63f));
    auto radial=[&](float t) {
        float a=TAU*t+spin;
        return X*cosf(a)+Z*sinf(a);
    };
    auto at=[&](float y,float r,float t=0.f) {
        return top+(radial(t)*r-Y*y)*h;
    };
    auto turn=[&](float y0,float r0,float y1,float r1,V c,int mat=METAL,
                  float wave0=0.f,float wave1=0.f) {
        for (int k=0; k<slices; ++k) {
            float t=float(k)/slices, u=float(k+1)/slices;
            float a=cosf(t*TAU*ribs), b=cosf(u*TAU*ribs);
            quad(at(y0+wave0*a,r0,t),at(y0+wave0*b,r0,u),
                 at(y1+wave1*b,r1,u),at(y1+wave1*a,r1,t),c,mat);
        }
    };
    if (q) {
        cord([&](float t) {
            return top+(X*(sinf(t*TAU)*.052f)+Y*(cosf(t*TAU)-1)*.056f)*h;
        },q==2?16:9,Z,h*.007f,h*.007f,q==2?6:4,frame,METAL);
        turn(.095f,.009f,.13f,.061f,brass);
        turn(.13f,.061f,.143f,.052f,frame);
        turn(.143f,.052f,.19f,.18f,roof,METAL,0,-.011f);
        turn(.19f,.18f,.203f,.18f,brass,METAL,-.011f,-.011f);
        turn(.203f,.18f,.23f,.115f,frame,METAL,-.011f,0);
        if (q==2) {
            for (int k=0;k<ribs;++k) {
                float t=float(k)/ribs;
                tube(at(.128f,.025f,t),at(.179f,.19f,t),h*.008f,h*.005f,6,brass,METAL);
                ball(at(.179f,.19f,t),V{.012f,.012f,.012f}*h,6,brass,METAL);
            }
        }
    } else {
        tube(top,at(.147f,0),h*.009f,h*.02f,4,frame,METAL);
        turn(.118f,.022f,.199f,.184f,roof);
        turn(.199f,.184f,.232f,.115f,brass);
    }
    int levels=q==2?32:q?12:4;
    auto bulb=[](float t) {
        return .226f*sqrtf(1-.74f*sq(2*t-1));
    };
    for (int k=0;k<levels;++k) {
        float t=float(k)/levels, u=float(k+1)/levels;
        float f=sinf(PI*(t+u)*.5f);
        V emission=mix(ORANGE,paper,f)*ORANGE*(.84f+3.64f*f*f);
        turn(.23f+t*.46f,bulb(t),.23f+u*.46f,bulb(u),emission,GLOW);
        if (q==2 && k%4==3 && k<levels-1)
            turn(.228f+u*.46f,bulb(u)+.002f,.232f+u*.46f,bulb(u)+.002f,emission*.43f,GLOW);
    }
    if (q) {
        for (int k=0; k<ribs; ++k) {
            cord([&](float t) {
                return at(.23f+t*.46f,bulb(t)+.001f,float(k)/ribs);
            },q==2?16:8,radial(float(k)/ribs),h*.005f,h*.005f,q==2?5:3,frame,WOOD);
        }
    }
    turn(.69f,bulb(1),.686f,.137f,brass);
    turn(.686f,.137f,.715f,.13f,brass);
    turn(.715f,.13f,.766f,.024f,frame);
    if (q) turn(.748f,.071f,.772f,.037f,brass);
    V strand=mix(RED,ORANGE,.38f);
    tube(at(.759f,0),at(.819f,0),h*.017f,h*.014f,5,brass,METAL);
    int fringe=q==2?16:q?4:1;
    for (int k=0;k<fringe;++k) {
        float t=float(k)/fringe, l=rnd(.15f,.193f);
        cord([&](float f) {
            return at(.808f+l*f,.012f+.02f*f*f,t)+X*h*(.041f*f*f);
        },q==2?5:2,X,h*(q?.007f:.017f),h*(q?.005f:.024f),q==2?4:3,
        strand*rnd(.51f,1.27f),CLOTH);
    }
    point(at(.46f,0),ORANGE*ORANGE*5.9f,3.32f*h);
}

// The arcade is built on a 120-unit local elevation. Work in the plane of
// the facade until the very end, including the climbers and fallen masonry.
namespace garden {

V limestone() {
    V stone=mix(LIGHT_FOREGROUND,FOREGROUND,rnd(.31f,.96f))*rnd(.68f,1.07f);
    return mix(stone,BROWN,rnd(0,.17f));
}

// Cut each corner back by a different amount, then chisel the two rims.
// A block might be a voussoir, a tapered piece of spandrel, or a plain slab.
void cut(V a,V b,V c,V d,float back,float front,float bevel,V col) {
    V p[]={a,b,c,d}, center=(a+b+c+d)*.25f;
    V loop[4][8];
    for (int i=0;i<4;++i) {
        V u=p[(i+1)%4]-p[i],v=p[(i+3)%4]-p[i];
        float size=std::min({len(u),len(v),front-back});
        float r=std::min(bevel,size*.19f);
        float split=!ri(9)?2.7f:1.f;
        for (int k=0;k<2;k++) {
            V dir=k?u:v;
            V x=p[i]+norm(dir)*std::min(len(dir)*.37f,r*split*rnd(.55f,1.76f));
            V in=norm(center-x);
            int j=2*i+k;
            loop[0][j]=x+Z*back+in*(r*rnd(.78f,1.28f));
            loop[1][j]=x+Z*(back+r*rnd(.66f,1.25f));
            loop[2][j]=x+Z*(front-r*rnd(.53f,1.35f)*split);
            loop[3][j]=x+Z*front+in*(r*rnd(.61f,1.45f)*split);
        }
    }
    for (int i=0;i<8;++i) {
        int j=(i+1)%8;
        tri(center+Z*back,loop[0][i],loop[0][j],col);
        tri(center+Z*front,loop[3][i],loop[3][j],col);
        for (int k=0;k<3;++k)
            quad(loop[k][i],loop[k][j],loop[k+1][j],loop[k+1][i],
                 col*(k==1?.94f:rnd(.84f,1.06f)));
    }
}

void block(float x0,float x1,float y0,float y1,float z0,float z1,
           float bevel=.22f,float tint=1.f) {
    cut({x0,y0,0},{x1,y0,0},{x1,y1,0},{x0,y1,0},z0,z1,bevel,limestone()*tint);
}

void course(float x0,float x1,float y0,float y1,float z0,float z1,
            float length,float bevel=.24f,float tint=1.f) {
    while (x1-x0>.35f) {
        float end=x0+rnd(.64f,1.3f)*length;
        if (x1-end<length*.48f) end=x1;
        block(x0+.026f,end-.026f,y0+.017f,y1-.015f,z0+rnd(-.16f,.14f),
              z1+rnd(-.16f,.14f),bevel,tint);
        x0=end;
    }
}

void foundation() {
    for (int i=0;i<3;++i)
        course(-55-i*.3f,55.f+2*i,-6.f+3*i,-3.f+3*i,-12,11,10,.37f,.67f);
    for (int i=0;i<5;++i)
        course(-55-rnd(0,2),56+rnd(0,2),3,4.45f,-12+4.6f*i,-7.4f+4.6f*i,6,.19f,.84f);
    // Partly buried stair. A footpath has kept the middle clear.
    for (int i=0;i<5;++i) {
        float width=18.f+1.23f*i;
        float z=10.f+i*1.94f;
        course(-width+rnd(-2,2),width+rnd(-1,2),-4,3.64f-i*.79f,
               z,z+2.36f,6,.19f,.94f);
    }
}

// Edge of each drum alternates between the flute and its arris. Keeping
// the flute phase through the stack produces narrow vertical highlights.
void drum(V p,V dir,float height,float radius,int n,float flute) {
    V u=norm(cross(Z,dir)),v=cross(u,dir);
    V color=limestone()*1.06f;
    auto rim=[&](int k) {
        float a=(k%n)*TAU/n;
        return (u*cosf(a)+v*sinf(a))*(radius*((k%2)?1-flute:1));
    };
    V end=p+dir*height;
    for(int k=0;k<n;++k) {
        V a=rim(k), b=rim(k+1);
        V e=p+dir*.09f, f=end-dir*.09f;
        V A=a*.938f,B=b*.938f;
        tri(p,p+A,p+B,color);
        quad(p+A,p+B,e+b,e+a,color);
        quad(e+a,e+b,f+b,f+a,color*rnd(.93f,1.f));
        quad(f+a,f+b,end+B,end+A,color);
        tri(end,end+A,end+B,color);
    }
}

void column(float x,float z,float spring,float s,bool broken=false) {
    auto center=[&](float y){return V{x,y,z};};
    auto ring=[&](float y,float dy,float r0,float r1,float shade=1.f) {
        tube(center(y),center(y+s*dy),s*r0,s*r1,32,limestone()*shade,STONE);
    };
    float foot=6.26f;
    ring(foot,1.63f,2.93f,2.91f);
    ring(foot+1.6f*s,.34f,3.08f,3.08f,.81f);
    ring(foot+1.93f*s,.62f,2.91f,2.36f);
    ring(foot+2.53f*s,.34f,2.48f,2.42f);
    float start=foot+2.87f*s, stop=spring-9.21f*s;
    int pieces=broken?2:s>.9f?7:5;
    for(int i=0;i<pieces;++i) {
        float y=mix(start,stop,float(i)/pieces);
        float radius=s*(2.2f-.23f*i/pieces)*rnd(.986f,1.014f);
        drum(center(y)+X*rnd(-.047f,.047f),Y,(stop-start)/pieces-.023f,
             radius,32,.082f);
    }
    if (broken) return;
    ring(stop,.39f,2.16f,2.21f,.71f);
    ring(stop+.38f*s,.43f,2.24f,2.24f);
    ring(stop+.78f*s,2.61f,1.99f,3.03f);
    // Two interlocking tiers of projecting, leaf-shaped capital carvings.
    for(int k=0;k<24;++k) {
        float a=k*TAU/24.f;
        V d=axis(a), across=axis(a+.5f*PI);
        float h=(k%2)?2.75f:1.86f;
        V base=center(stop+.59f*s)+d*(1.93f*s);
        V mid=base+(d*.54f+Y*(.51f*h))*s;
        V edge=across*(.47f*s),rib=mid+d*(.32f*s);
        V tip=base+(Y*h+d*(.72f+.28f*h))*s;
        V color=limestone()*1.12f;
        tri(base,mid-edge,rib,color);
        tri(base,mid+edge,rib,color);
        tri(rib,mid-edge,tip,color);
        tri(rib,mid+edge,tip,color);
        tri(mid-edge,mid+edge,tip,color);
    }
    ring(stop+3.34f*s,.42f,3.24f,3.28f);
    ring(stop+3.74f*s,.34f,3.17f,3.65f,.8f);
    float r=3.62f*s;
    block(x-r,x+r,stop+4*s,stop+5.18f*s,z-r,z+r,.15f);
}

void pier(float x,float spring,float halfWidth,float depth,float s,bool broken) {
    float a=x-halfWidth,b=x+halfWidth;
    block(a-1.31f,b+1.31f,4.28f,5.47f,-depth-1,depth+2.75f,.27f,.85f);
    block(a-.92f,b+.92f,5.44f,6.38f,-depth-.74f,depth+2.58f,.14f);
    float stop=spring-4.15f*s;
    int rows=std::max(2,int((stop-6.31f)/(3.41f*s)));
    for(int k=0;k<rows;++k) {
        float y0=mix(6.3f,stop,float(k)/rows),y1=mix(6.3f,stop,float(k+1)/rows);
        course(a+rnd(-.13f,.09f),b+rnd(-.08f,.16f),y0,y1,-depth,depth,
               (k%3)?5.38f:9.f,.27f);
    }
    if (!broken) {
        block(a-.39f,b+.38f,stop,stop+.56f*s,-depth-.66f,depth+1,.15f,.76f);
        block(a-.19f,b+.19f,stop+.56f*s,stop+2.4f*s,-depth-.38f,depth+.95f);
        block(a-.42f,b+.42f,stop+2.39f*s,stop+2.92f*s,-depth-.63f,depth+1.2f,.13f);
        block(a-1.2f,b+1.2f,stop+2.9f*s,spring,-depth-1.24f,depth+2.32f,.16f);
    } else {
        block(a,b-2.36f,stop-.08f,stop+2.74f,-depth,depth-.12f,.61f);
        block(a,b-4,stop+2.62f,stop+4.55f,-depth,depth-2.8f,.59f);
    }
    column(x,depth+.2f,spring,s,broken);
}

void arch(float x,float y,float s,int count,int first) {
    auto at=[&](float r,float a) {
        return V{x+s*r*cosf(a),y+s*r*sinf(a),0};
    };
    float da=PI/count, half=s>.9f?5.21f:4.87f;
    for(int j=first;j<count;++j) {
        float a=da*j+.0014f,b=da*(j+1)-.0014f;
        bool keyStone=j==count/2;
        auto wedge=[&](float r0,float r1,float lip,float bevel,float tint) {
            cut(at(r0,a),at(r1,a),at(r1,b),at(r0,b),-half-s*lip,
                half+s*lip+rnd(-.068f,.064f),bevel*s,limestone()*tint);
        };
        wedge(16,17.17f,1.15f,.14f,1.09f);
        wedge(17.14f,22.3f,keyStone?1.04f:.48f,.26f,1.f);
        wedge(22.28f,22.77f,.83f,.085f,.79f);
        wedge(22.77f,23.94f,1.35f,.13f,1.05f);
        if (keyStone) {
            wedge(15.63f,24.69f,1.64f,.16f,1.14f);
            V o=at(20.28f,.5f*PI)+Z*(half+1.62f*s);
            tube(o,o+Z*(s*.32f),1.34f*s,1.2f*s,16,limestone()*.78f,STONE);
            tube(o+Z*(s*.31f),o+Z*(s*.88f),.91f*s,.51f*s,16,limestone(),STONE);
        }
        // Raised rebate and a scalloped border where the hood mould survives.
        if(j>first && ri(7)) {
            float start=a,end=b;
            a+=da*.125f; b-=da*.125f;
            if (!keyStone) wedge(17.84f,21.67f,.74f,.12f,1.03f);
            for(int k=0;k<2;++k) {
                a=start+da*(.06f+.5f*k); b=a+da*.33f;
                wedge(23.96f,24.65f,1.22f,.09f,1.f);
            }
            a=start;b=end;
        }
    }
}

void spandrel(float x,float spring,float s,float sign,int count,
              const float *profile) {
    float d=s>.9f?4.83f:4.59f;
    for (int i=0;i<count;++i) {
        float y=i*3.f;
        float left=sqrtf(std::max(0.f,sq(23.75f)-y*y));
        float upper=sqrtf(std::max(0.f,sq(23.75f)-sq(y+3)));
        float right=profile[i];
        if (right<=left+.25f) continue;
        float split=left+rnd(5.2f,7.63f);
        if (right<split+2.6f) split=right;
        auto vertex=[&](float r,float h) {return V{x+sign*s*r,spring+s*h,0};};
        cut(vertex(left,y),vertex(split-.035f,y),vertex(split-.035f,y+2.94f),
            vertex(upper,y+2.94f),-d,d+rnd(-.21f,.16f),s*.23f,limestone());
        if (split<right) {
            float a=x+sign*s*split,b=x+sign*s*right;
            course(std::min(a,b),std::max(a,b),spring+s*y,spring+s*(y+3),
                   -d,d,6.85f*s,.21f*s);
        }
    }
}

void arcade() {
    pier(-21,43.5f,5,4.92f,1,false);
    pier(21,43.5f,5,4.92f,1,false);
    pier(-51.93f,28,3.98f,4.59f,.73f,false);
    pier(51.93f,20,3.98f,4.59f,.73f,true);
    arch(0,43.5f,1,25,0);
    arch(-37,28,.685f,19,0);
    arch(37,28,.685f,19,13);
    const float west[]={27.4f,27.4f,29,28.5f,28.6f,27,27,27};
    const float east[]={26,26.25f,25,24,21.1f,18.2f};
    const float farEnd[]={27,27,26,26,24,22,18,11};
    const float nearEnd[]={21,21,20,21,20,19,18,17};
    spandrel(0,43.5f,1,-1,8,west);
    spandrel(0,43.5f,1,1,6,east);
    spandrel(-37,28,.685f,-1,8,farEnd);
    spandrel(-37,28,.685f,1,8,nearEnd);
    // Only the left-hand return and a few feet of cornice remain.
    course(-41,-27,44.4f,47.2f,-4.51f,4.41f,6);
    course(-37.7f,-27,47.2f,50.1f,-4.49f,4.44f,5.24f);
    block(-31.75f,-28.8f,50.1f,52.8f,-4.53f,4.46f);
    course(-27.15f,4.72f,67.5f,68.4f,-5.2f,5.21f,8,.12f);
    course(-28.07f,4.43f,68.4f,70.3f,-5.38f,5.46f,6.37f);
    for (int k=0;k<18;++k) {
        float x=k*1.78f-27.79f;
        if (ri(6)) block(x,x+1.14f,68.5f,70.26f,5.17f,6.41f,.145f);
    }
    course(-28.7f,5.12f,70.3f,71.14f,-6.71f,6.92f,7,.13f);
    course(-27.36f,-3.13f,71.14f,73.84f,-5.27f,5.18f,6.7f);
    course(-24.2f,-10.91f,73.84f,76.32f,-5.28f,5.17f,5.54f,.39f);
    block(-23.85f,-18.28f,76.29f,77.81f,-5.13f,3.21f,.47f);
    // Collapsed drums from the east bay and a few displaced voussoirs.
    drum({28,6.45f,8.35f},norm(V{.96f,.014f,.22f}),7.6f,2.04f,32,.108f);
    drum({35.8f,6.89f,10.33f},norm(V{.76f,-.16f,-.35f}),4.8f,1.91f,32,.09f);
    drum({39,6.1f,1.3f},norm(V{.92f,.21f,-.33f}),5.9f,1.87f,32,.092f);
    block(43,49,4.29f,6.42f,-6,4,.54f);
    block(34,40,4.42f,7.45f,-7,-3.65f,.63f);
    block(-48,-42,4.4f,6.83f,3,8,.44f);
}

V greens() {
    return mix(GREEN,CYAN,rnd(.01f,.79f))*rnd(.24f,.68f);
}

// A leaf starts at the petiole and folds along its midrib. Two lobes at
// the stem give the ivy a heart-shaped outline even in silhouette.
void ivyLeaf(V p,float side,float s,V color) {
    V d=norm(V{side*rnd(.1f,.94f),-rnd(.25f,1.2f),rnd(-.12f,.54f)});
    V n=norm(V{rnd(-.74f,.74f),rnd(.26f,.94f),1});
    V u=norm(cross(n,d));
    n=cross(d,u);
    V end=p+(d-.12f*Y)*s;
    V spine=p+(d*.42f+n*.117f)*s;
    for(float k:{-1.f,1.f}) {
        V lobe=p+(u*(k*.235f)-d*.052f)*s;
        V edge=p+(u*(k*.39f)+d*.31f)*s;
        V c=color*rnd(.86f,1.15f);
        tri(p,lobe,spine,c,LEAF);
        tri(lobe,edge,spine,c,LEAF);
        tri(spine,edge,end,c,LEAF);
    }
}

void tuft(V p,float s) {
    V moss=greens()*.8f;
    for(int i=0;i<3;++i) {
        V d=axis(rnd(0,TAU));
        ball(p+d*(s*.36f),V{.61f,rnd(.28f,.63f),.62f}*s,5,moss*rnd(.86f,1.26f),LEAF);
    }
    for(int i=0; i<21; ++i) {
        V d=axis(rnd(0,TAU)),v=cross(d,Y)*s*rnd(.041f,.115f);
        V a=p+d*(s*rnd(.11f,.76f));
        float rise=s*rnd(.47f,1.62f);
        V b=a+(d*.18f+Y*.65f)*rise;
        V c=a+(d*rnd(.54f,1.13f)+Y*rnd(.63f,1.37f))*rise;
        V color=mix(moss,GREEN,rnd(.09f,.48f));
        quad(a-v,a+v,b+v,b-v,color*.74f,GRASS);
        tri(b-v,b+v,c,color,GRASS);
    }
}

void fern(V p,float r) {
    for(int j=0;j<8;++j) {
        V d=axis(TAU*(j+rnd(.11f,.83f))/8),u=cross(d,Y);
        V color=mix(greens(),GREEN,rnd(.12f,.51f));
        float h=r*rnd(.76f,1.18f),s=r*rnd(.47f,1.02f);
        auto stem=[&](float t) {
            return p+Y*(h*t*(1.89f-1.29f*t))+d*(s*t*t);
        };
        cord(stem,8,u,r*.013f,r*.004f,3,color*.73f,LEAF);
        for(int i=2;i<=9;++i) {
            float t=.095f*i;
            V o=stem(t);
            V tip=stem(t+.094f);
            float spread=r*.156f*sinf(PI*t);
            for(float hand:{1.f,-1.f}) {
                V rib=tip+u*(hand*spread*.63f),e=tip+u*(hand*spread)+d*(spread*.34f);
                tri(o,tip,rib,color*.84f,LEAF);
                tri(o,rib,e,color,LEAF);
            }
        }
    }
}

// Drapery clings to the parapet for the first few inches, then falls free.
// Clusters have an uneven, tapered end with one longer, almost bare runner.
void drape(V ledge,float width,float length,float forward) {
    int count=int(3.f*width);
    float longest=rnd(-.26f,.26f);
    for(int i=0;i<count;++i) {
        float offset=rnd(-.5f,.5f);
        V origin=ledge+X*(offset*width)-Z*rnd(.72f,2);
        V c=greens();
        if (!(i%3)) tuft(origin,rnd(.63f,1.6f));
        float fall=length*rnd(.24f,1.03f)*(1.f-.84f*fabsf(offset-longest));
        if (i==0) fall=length*1.26f;
        float phase=rnd(0,TAU),xWind=rnd(-1.51f,1.7f);
        float z=forward+rnd(.1f,1.18f);
        auto path=[&](float t) {
            float a=sm(0,.18f,t),b=std::max(0.f,(t-.12f)/.88f);
            float turn=t*8+phase;
            return V{origin.x+xWind*t+.49f*sinf(turn)+.23f*sinf(2.7f*turn),
                     origin.y+1.14f*sinf(PI*sat(5*t))-.15f-fall*b,
                     mix(origin.z,z,a)+.4f*sinf(1.42f*turn)};
        };
        int n=std::max(6,int(.89f*fall));
        cord(path,n,X,rnd(.045f,.132f),.02f,3,mix(BROWN,c,.52f),WOOD);
        int leaves=4+int(fall*(i?1.54f:.84f));
        for(int k=0;k<leaves;++k) {
            float f=(k+rnd(.08f,.85f))/leaves;
            float size=rnd(.68f,1.81f)*(1-.63f*f);
            V color=mix(c, GREEN, rnd(.0f,.22f)) *rnd(.53f,1.25f);
            ivyLeaf(path(f),k%2?1.f:-1.f,size,color);
            if (!ri(5)) ivyLeaf(path(f),k%2?-1.f:1.f,size*.72f,color);
        }
    }
}

void climber(float x,float height,float sign,float size) {
    float y=4.31f;
    V bark=mix(BROWN,BACKGROUND,.34f);
    for (int k=0;k<9;++k) {
        float fall=(height-y)*rnd(.62f,1.09f);
        float width=k==0?.62f:k<3?.33f:rnd(.08f,.23f);
        float phase=rnd(-.98f,1.12f);
        auto path=[&](float t) {
            float a=phase+2.1f*sinf(t*5.47f+.37f)+.266f*sinf(16*t+phase);
            float r=size*(2.48f+.84f*sm(.13f,0,t)+sm(.74f,1,t));
            return V{x+sign*r*sinf(a)+.163f*sinf(21*t),y+t*fall,
                     5.41f+r*(.08f+.92f*std::max(.15f,cosf(a)))+.23f*sinf(28*t)};
        };
        cord(path,39,X,width,width*.32f,6,bark*rnd(.68f,1.29f));
        for(int j=0;j<41;++j) {
            float f=rnd(0,1);
            if (sinf(f*16+phase)>.42f) continue;
            V p=path(f);
            ivyLeaf(p,j%2?1.f:-1.f,rnd(.46f,1.41f),greens());
            if (!ri(8)) ivyLeaf(p,j%2?-1.f:1.f,rnd(.76f,1.31f),greens());
        }
    }
}

void overgrowth() {
    climber(-21,39,-1,1);
    climber(21,39,1,1);
    climber(-51.9f,26,-1,.8f);
    drape({-21,77.74f,3.21f},5.1f,14,6.98f);
    drape({-10.75f,73.79f,5.07f},4.5f,10,7.13f);
    drape({3.3f,71.12f,6.77f},3.7f,14,6.84f);
    drape({-28.5f,49.98f,4.33f},4.24f,17,5.99f);
    drape({-37.5f,47.14f,4.32f},5.8f,13,6.14f);
    drape({-51.7f,28,6.71f},5.17f,13,7.1f);
    drape({21.9f,55.44f,4.82f},3.78f,12,6.94f);
    drape({26.5f,41.15f,5.22f},4.02f,17,6.58f);
    drape({50.48f,19.63f,4.15f},4.51f,9,4.78f);
    drape({12.84f,62.24f,5.74f},3.36f,8,6.91f);
    // Dwarf ferns find the pockets of water left in the mortar beds.
    for(V p: {V{-20.1f,77.66f,2.3f},V{-11.61f,76.13f,3.51f},V{-2.25f,71,5.78f},
              V{-28.21f,50.01f,3.81f},V{-40.1f,47,3.8f},V{-49.45f,27.8f,6.13f},
              V{23,55.18f,3.9f},V{28.14f,40.1f,4.55f},V{49.81f,19.23f,3.6f},
              V{19.3f,43.41f,6.88f},V{-18,43.32f,6.68f},V{-26,71.03f,6.2f}})
        fern(p,rnd(2.09f,4.74f));
    for(int i=0;i<30;++i) {
        float x=rnd(-23.44f,-3.8f), z=rnd(-4,2.6f);
        float y=x<-18.28f?77.67f:x<-10.91f?76.21f:73.72f;
        tuft({x,y,z},rnd(.74f,2.33f));
    }
    // Rubble and new growth on the paving, sparser towards the threshold.
    for(int i=0;i<260;++i) {
        float x=rnd(-54.1f,54.1f),z=rnd(-9.92f,10.3f);
        if (fabsf(x)<13.f && ri(6)) continue;
        float r=rnd(.18f,1.71f)*(.52f+.51f*sm(5,25,fabsf(x)));
        V p{x,4.37f,z};
        if (ri(3)) {
            V u=axis(rnd(0,TAU)),v=cross(u,Y);
            V d=norm(Y+u*rnd(-.67f,.67f));
            box(p,u*(r*rnd(.62f,1.19f)),d*(r*rnd(.31f,.73f)),v*(r*.56f),
                limestone()*.74f);
        } else {
            tuft(p,r*1.3f);
            if (r>1.2f && !ri(3)) fern(p,r*2.52f);
        }
    }
    for(float hand:{1.f,-1.f}) {
        for(int i=0;i<29;++i) {
            int k=ri(5);
            float x=hand*rnd(13,16+k), z=rnd(11.32f,11.87f)+1.94f*k;
            tuft({x,3.53f-k*.79f,z},rnd(.51f,1.29f));
        }
    }
}

} // namespace garden
} // namespace antiquities

void ruins(V base,float width,bool returnBay=false) {
    using namespace antiquities::garden;
    size_t start=faces.size();
    foundation();
    arcade();
    overgrowth();
    V u=axis(.366f),v=cross(u,Y);
    auto world=[&](V p) {return base+(u*p.x+Y*p.y+v*p.z)*(width/120.f);};
    size_t kept=start;
    for(size_t i=start;i<faces.size();++i) {
        auto f=faces[i];
        // The return has lost its outer pier and the outer steps. Keep
        // the projecting voussoirs of the broken arch above the opening.
        if(returnBay&&std::min({f.a.x,f.b.x,f.c.x})>41.f)continue;
        f.a=world(f.a); f.b=world(f.b); f.c=world(f.c);
        faces[kept++]=f;
    }
    faces.resize(kept);
}

void bridge(V a, V b, float width, float sag, int quality) {
    antiquities::span(a,b,width,sag,quality);
}

void lantern(V top, float height, int quality) {
    antiquities::pendant(top,height,quality);
}
