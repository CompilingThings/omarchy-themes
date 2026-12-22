// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Work in tree heights. Giving each plant its own random stream keeps a
// change to the branching pattern from moving the rest of the woodland.
namespace grove {
// Optional crown colours for flowering or autumn trees, and a needle tint.
static V crownLo,crownHi,needleLo,needleHi;
static bool crownSet=false,needleSet=false;
// Small five-petalled flowers scattered through each leaf cluster of a
// flowering tree: how many per cluster, their size and their two tones.
static int florets=0;
static bool bareTwigs=true;
// Finer foliage for a tree seen close: more, smaller leaf clusters.
static int budCount=5;
static float budScale=1;
static float floretSize=.035f;
static V floretA,floretB;

static V radial(float angle) { return X*cosf(angle)+Z*sinf(angle); }

struct Tree {
    V origin;
    float h;
    int q;
    unsigned seed;
    V bark, green;
    bool hardwood=false;

    Tree(V p, float height, int quality)
        : origin(p), h(height), q(quality), seed(1u+unsigned(rnd()*16777216.f)) {
        bark = mix(BROWN,BACKGROUND,r(.16f,.5f));
        bark *= r(.8f,1.26f);
    }

    float r(float a=0,float b=1) {
        seed ^= seed<<13;
        seed ^= seed>>17;
        seed ^= seed<<5;
        return mix(a,b,(seed>>8)*0x1p-24f);
    }
    V world(V p) const { return origin+p*h; }
    void twig(V a,V b,float ra,float rb,V col) {
        tube(world(a),world(b),ra*h,rb*h,3,col,WOOD);
    }
    void blade(V a,V b,V c,V col) {
        tri(world(a),world(b),world(c),col,LEAF);
    }

    // Catmull–Rom keeps every fork anchored at its original knot.
    template<class T> static T smooth(T a,T b,T c,T d,float t) {
        T m=(c-a)*.5f,n=(d-b)*.5f;
        return mix(b,c,cubic(t))+(m*(1-t)-n*t)*(t*(1-t));
    }
    void roundLimb(const V *p,const float *radius,int n,int sides,
                   const float *flute,const V *col) {
        // Interpolate the old growth rings both along and around the wood.
        float rings[9][20];
        for (int i=0;i<=n;i++) for (int j=0;j<sides;j++)
            rings[i][j]=flute[j]*r(.92f,1.08f);
        int rows=q==1 ? 3 : sides>10 ? 13 : sides>7 ? 7 : sides>4 ? 4 : 2;
        int m=sides*(q==1 ? 2 : sides>10 ? 7 : sides>7 ? 4 : sides>4 ? 3 : 2);
        V prev[140],ring[140],shade[140];
        auto center=[&](float u) {
            u=std::clamp(u,0.f,float(n));
            int i=std::min(int(u),n-1);
            return smooth(p[std::max(0,i-1)],p[i],p[i+1],p[std::min(n,i+2)],u-i);
        };
        V tangent=norm(p[1]-p[0]);
        V x=norm(cross(tangent,fabsf(tangent.y)>.8f ? X : Y));
        V offset=p[0]*97.f+p[n]*51.f;
        for (int k=0;k<=rows*n;k++) {
            float u=float(k)/rows;
            int i=std::min(int(u),n-1),a=std::max(0,i-1),d=std::min(n,i+2);
            float t=u-i;
            V c=center(u);
            tangent=norm(center(u+.035f)-center(u-.035f));
            x=norm(x-tangent*dot(x,tangent));
            V y=cross(tangent,x);
            float base=smooth(radius[a],radius[i],radius[i+1],radius[d],t);
            // A thick collar grows out of the branch union.
            if (sides<=10) base*=1+.19f*expf(-sq((u-.54f)*1.72f));
            for (int j=0;j<m;j++) {
                float v=float(j)*sides/m;
                int l=int(v),b=(l+1)%sides;
                auto profile=[&](int row) {
                    auto s=rings[row];
                    return smooth(s[(l+sides-1)%sides],s[l],s[b],s[(b+1)%sides],v-l);
                };
                float relief=smooth(profile(a),profile(i),profile(i+1),profile(d),t);
                float phi=TAU*j/m;
                float ca=cosf(phi),sa=sinf(phi);
                // Cylindrical bark coordinates follow each bend. The deep
                // fissures narrow and fork through shallow bands of sapwood.
                V uv=offset+V{ca,sa,0}*(m*.062f)+Z*(u*rows*.21f);
                float groove=signedN(uv)+.45f*signedN(uv*1.93f);
                float split=sm(-.21f,-.82f,groove);
                float rr=base*(.48f+.52f*relief+.026f*groove-.031f*split);
                ring[j]=world(c+(x*ca+y*sa)*rr);
                shade[j]=mix(col[l],col[b],v-l)*(1.06f+.17f*groove-.48f*split);
            }
            if (k) for (int j=0;j<m;j++) {
                int b=(j+1)%m;
                quad(prev[j],prev[b],ring[b],ring[j],shade[j],WOOD);
            }
            std::copy_n(ring,m,prev);
        }
        for (int j=0;j<m;j++) tri(world(p[n]),prev[j],prev[(j+1)%m],col[0],WOOD);
    }

    // Sweep fluted rings along a bent branch. Parallel transport the seam
    // so bark ridges climb the branch without twisting at the joints.
    void limb(const V *p,const float *radius,int n,int sides,V color) {
        if (sides<3) {
            for (int i=0;i<n;i++) {
                V w=norm(cross(p[i+1]-p[i],Z));
                quad(world(p[i]-w*radius[i]),world(p[i]+w*radius[i]),
                     world(p[i+1]+w*radius[i+1]),world(p[i+1]-w*radius[i+1]),color,WOOD);
            }
            return;
        }
        V a[20],b[20],col[20];
        float flute[20];
        for (int j=0;j<sides;j++) {
            flute[j]=r(.90f,1.12f);
            col[j]=color*r(.78f,1.19f);
        }
        if (hardwood && (q==2 || (q==1 && sides>=6))) {
            roundLimb(p,radius,n,sides,flute,col);
            return;
        }
        V d=norm(p[1]-p[0]),u=norm(cross(d,fabsf(d.y)>.8f ? X : Y));
        for (int i=0;i<=n;i++) {
            d=norm(p[i+(i<n)]-p[i-(i>0)]);
            u=norm(u-d*dot(d,u));
            V v=cross(d,u);
            for (int j=0;j<sides;j++) {
                float t=j*TAU/sides;
                float rr=radius[i]*flute[j]*r(.92f,1.08f);
                b[j]=world(p[i]+(u*cosf(t)+v*sinf(t))*rr);
            }
            if (i) for (int j=0;j<sides;j++) {
                int k=(j+1)%sides;
                quad(a[j],a[k],b[k],b[j],col[j],WOOD);
            }
            for (int j=0;j<sides;j++) a[j]=b[j];
        }
        for (int j=2;j<sides;j++) tri(a[0],a[j-1],a[j],color,WOOD);
    }

    void roots(float s) {
        if (q<1) return;
        for (int i=0;i<8;i++) {
            V out=radial((i+r(-.26f,.26f))*TAU/8);
            V side=cross(Y,out);
            V knee=out*r(1.5f,2.4f);
            V p[5]={Y*1.65f, out*.74f+Y*.71f, knee+Y*.25f,
                    knee*1.48f+side*r(-.6f,.6f), knee*1.8f-Y*.72f};
            for (V &x:p) x*=s;
            float rr[]={s*.42f,s*.43f,s*.31f,s*.18f,s*.05f};
            limb(p,rr,4,q==2 ? 7 : 4,bark);
        }
    }

    // Fir tips are sets of long, keeled sprays with ragged outer needles.
    // Each emerges from its parent's axis, curling up at the bright end.
    void spray(V start,V tip,V across,V color) {
        V d=tip-start;
        float l=len(d),w=l*r(.20f,.32f);
        V ridge=norm(cross(d,across));
        if (ridge.y<0) ridge=-ridge;
        V mid=start+d*r(.35f,.57f)-Y*(.08f*l);
        V crest=mid+ridge*(w*.67f);
        V left=mid-across*w,right=mid+across*w;
        blade(start,left,crest,color*.86f);
        blade(start,crest,right,color*.81f);
        blade(crest,left,tip,color);
        blade(crest,tip,right,color*1.09f);
        if(q>=1&&look.fineNeedles){
            // Fine outward needles catch the low dawn light along each fan.
            int n=q==2?9:4;
            for(int j=0;j<n;j++){
                float f=(.41f+j)/n;
                V core=mix(crest,tip,f);
                V edge=mix(j%2?left:right,tip,f);
                V normal=norm(edge-core);
                V outer=edge+normal*(w*(.31f+.19f*cosf(28*f)))+d*(.23f-.09f*f);
                V bend=mix(core,outer,.56f)+Y*(.18f*w);
                V half=across*(.052f*w)+ridge*(.071f*w);
                blade(core-half,core+half,bend+half,color*.79f);
                blade(core-half,bend+half,bend-half,color*.86f);
                blade(bend-half,bend+half,outer,color*1.1f);
            }
        }
        if (q==2) for (int k=0;k<6;k++) {
            float t=k/9.f;
            float side=(k&1)?1:-1;
            V axis=mix(start,crest,t);
            V needle=across*(side*w*r(1.05f,1.58f));
            needle+=ridge*(w*r(-.58f,1.08f));
            blade(axis,axis+needle*.46f+d*.02f,axis+needle+d*r(.36f,.53f),color);
        }
    }

    void bough(V foot,V out,float span,float t,V color) {
        V side=cross(Y,out);
        float rise=t*t*.65f+r(-.44f,.09f);
        float sag=r(.28f,.87f),veer=r(-.22f,.22f);
        auto branch=[&](float f) {
            return foot+(out+Y*(rise-sag*(1-f))+side*(veer*f))*(span*f);
        };
        if (q<0) {
            V p=branch(.56f), tip=branch(1);
            V l=p-side*(span*.37f),m=p+Y*(span*.34f),a=p+side*(span*.37f);
            blade(foot,tip,l,color*.78f);
            blade(foot,tip,a,color*.79f);
            blade(foot,l,m,color);
            blade(foot,m,a,color);
            blade(l,m,tip,color*1.09f);
            blade(m,a,tip,color*1.08f);
            return;
        }
        // Deep, overlapping fans of older needles shade the branch. These
        // hug its axis, while the new shoots break up the silhouette.
        // Seen from right below, many small fans take the place of the few large.
        int fans=q>=2&&look.fineNeedles?16:q==0 ? 2 : 4;
        const float broad=fans>4?.27f:1;
        for (int i=0;i<fans;i++) {
            float f=.69f*i/fans;
            float spanHere=span*(1-.73f*f)*broad;
            V a=branch(f),core=branch(f+.19f*broad),end=branch(f+.49f*broad);
            if(broad<1){V stray=side*(span*(1-f)*r(-.3f,.3f))+Y*(span*r(-.1f,.08f));a+=stray;core+=stray;end+=stray;}
            V top=core+Y*(r(.07f,.19f)*spanHere);
            V low=core-Y*(r(.14f,.31f)*spanHere);
            for (float sign:{-1.f,1.f}) {
                V edge=core+side*(sign*spanHere*r(.21f,.37f));
                edge+=Y*(spanHere*r(-.10f,.07f));
                blade(a,top,edge,color*.66f);
                blade(top,end,edge,color*.79f);
                blade(a,low,edge,color*.45f);
                blade(low,end,edge,color*.53f);
            }
        }
        if (q>=1) {
            int n=q==2 ? 6 : 3;
            V path[7];
            float rad[7];
            for (int i=0;i<=n;i++) {
                float f=float(i)/n;
                path[i]=branch(.95f*f);
                rad[i]=(.001f+span*.011f)*(1-.91f*f);
            }
            limb(path,rad,n,q==2 ? 4 : 3,bark);
        }
        int sprays=q==2 ? 16 : q==1 ? 11 : 9;
        float twist=r(-.38f,.38f);
        for (int j=0;j<sprays;j++) {
            float f=(j+r(.25f,.75f))/sprays;
            float hand=(j&1)?1:-1;
            float reach=span*(1.13f-.55f*f);
            V a=branch(f);
            V d=out*r(.23f,.38f);
            d+=side*(hand*(1-f*f)*r(.22f,.39f));
            d+=Y*(hand*twist*.25f+r(-.28f,.17f)+.18f*t);
            V c=color*r(.82f,1.23f);
            c*=.69f+.46f*f;
            if (!q) {
                spray(a,a+d*(reach*1.48f),norm(cross(Y,d)),c);
                continue;
            }
            int shoots=q==2 ? 6 : 4;
            V terminal=a+d*reach;
            V across=norm(cross(Y,d));
            spray(a,terminal,across,c);
            for (int k=1;k<shoots;k++) {
                float p=(k+r(-.48f,.2f))/(shoots+.2f);
                V base=mix(a,terminal,p);
                V newD=d*r(.48f,.67f);
                newD+=across*((k&1?1:-1)*r(.10f,.19f));
                newD+=Y*(r(-.24f,.18f)+.10f*t);
                spray(base,base+newD*reach,norm(cross(Y,newD)),c*r(.89f,1.25f));
            }
        }
    }

    void fir() {
        green=needleSet?mix(needleLo,needleHi,r(.03f,.40f)):mix(CYAN,BLUE,r(.03f,.40f));
        float warmth=r(.16f,.45f),diameter=r(.149f,.212f);
        float skirt=r(.075f,.246f);
        float lean=r(-.026f,.087f),curve=r(-.03f,.03f);
        auto axis=[&](float t) {
            return Y*t+X*(lean*t*t+curve*sinf(t*PI))+Z*(.011f*sinf(t*7.f));
        };
        int n=q==2 ? 22 : q==1 ? 14 : q==0 ? 7 : 4;
        float rad[23];
        V trunk[23];
        for (int i=0;i<=n;i++) {
            float t=i ? float(i)/n : -.045f;
            trunk[i]=axis(t);
            rad[i]=.001f+.011f*(1-t)*(1-t*.35f);
            if (i==0) rad[i]*=1.55f;
        }
        limb(trunk,rad,n,q==2 ? 10 : q==1 ? 6 : q==0 ? 4 : 2,bark);
        roots(.014f);
        if (q>=1 && bareTwigs) for (int i=0;i<12;i++) {
            float t=r(.04f,skirt+.19f);
            V p=axis(t),d=radial(r(0,TAU));
            V a=p+(d-Y*.38f)*r(.022f,.061f);
            twig(p,a,.0024f,.00085f,bark);
            twig(a,a+d*.018f,.00085f,.0003f,bark);
        }
        int layers=q==2 ? 26 : q==1 ? 22 : q==0 ? 16 : 13;
        float a=r(0,TAU);
        for (int i=0;i<layers;i++) {
            // A growing tip carries short, tightly clustered whorls.
            float f=1-powf(1-(i+r(.02f,.51f))/layers,1.23f);
            float t=mix(skirt,.98f,f);
            float spread=.014f+diameter*powf(1-f,.66f)*r(.81f,1.15f);
            V c=mix(green,needleSet?needleHi:GREEN,warmth+t*.16f);
            c*=(.34f+.44f*t)*r(.85f,1.08f);
            int limbs=q<0 ? 4 : q==0 ? 5 : int(r(5,7));
            for (int j=0;j<limbs;j++) {
                float u=t+r(-.37f,.37f)/layers;
                V out=radial(a+TAU*(j+r(-.25f,.25f))/limbs);
                float size=spread*r(.68f,1.12f);
                if (q>0 && r()<.09f) continue;
                bough(axis(u),out,size,t,c);
            }
            a+=r(.41f,1.89f);
        }
        for (int i=0;i<6;i++) {
            V d=radial(2.4f*i);
            spray(axis(.951f+.006f*i),axis(.981f+.005f*i)+d*(.014f-.002f*i),
                  cross(Y,d),mix(green,needleSet?needleHi:GREEN,.52f));
        }
    }

    // The lamina broadens at the shoulder, cups across the vein, then
    // bends down at its tip. The asymmetric edges catch a thin rim light.
    void leaflet(V root,V dir,V side,float l,V c) {
        V a=root+dir*(.27f*l)+Y*(.065f*l);
        V b=root+dir*(.72f*l)+Y*(.032f*l);
        V left=a-side*(.26f*l),right=a+side*(.22f*l);
        V outer=b-side*(.165f*l)+Y*(l*.035f);
        V inner=b+side*(.218f*l);
        V tip=root+dir*l-Y*(.16f*l);
        blade(root,left,right,c*.85f);
        blade(left,right,outer,c);
        blade(right,outer,inner,c*1.03f);
        blade(outer,inner,tip,c*.92f);
    }

    // Broadleaf rosettes. The solid heart represents the older growth.
    // Young leaves catch light individually along each broken outer edge.
    void floret(V c,V n,float s,V col) {
        V u=norm(cross(n,fabsf(n.y)<.9f ? Y : X)),v=cross(n,u);
        float a0=r(0,TAU);
        for (int k=0;k<5;k++) {
            float a=a0+TAU*k/5;
            V d=u*cosf(a)+v*sinf(a),e=v*cosf(a)-u*sinf(a);
            V tip=c+d*s+n*(s*.28f);
            V l=c+d*(s*.55f)+e*(s*.36f)+n*(s*.2f),rr=c+d*(s*.55f)-e*(s*.36f)+n*(s*.2f);
            V shade=col*r(.88f,1.12f);
            tri(c,l,rr,mix(shade,floretA,.45f),LEAF);
            tri(l,tip,rr,shade,LEAF);
        }
    }
    void bud(V p,float size,V color) {
        if (florets>0 && q==2) {
            for (int i=0;i<florets;i++) {
                V d=norm(V{r(-1,1),r(-.7f,1),r(-1,1)});
                V c=p+d*(size*r(.5f,1.7f));
                floret(origin+c*h,norm(d+V{r(-.5f,.5f),r(0,.8f),r(-.5f,.5f)}),floretSize*r(.7f,1.2f),mix(floretA,floretB,r(.35f,1)));
            }
        }
        V up=p+Y*(size*.57f);
        V down=p-Y*(size*.58f);
        float core=q==2 ? .54f : 1.f;
        float a=r(0,TAU);
        V prev=p+radial(a)*size;
        V first=prev;
        for (int i=1;i<=5;i++) {
            V next=p+radial(a+TAU*i/5)*r(.72f,1.31f)*size;
            next+=Y*(size*r(-.26f,.29f));
            if (i==5) next=first;
            V left=mix(p,prev,core),right=mix(p,next,core);
            blade(mix(p,up,core),left,right,color*.77f);
            blade(mix(p,down,core),left,right,color*.44f);
            if (q==2) {
                V side=norm(cross(Y,prev-p));
                V d=norm(prev-p)-Y*.47f;
                leaflet(p,d,side,size*.82f,color*.63f);
                leaflet(p,d+side*.62f+Y*.95f,side,size*.67f,color*.88f);
            }
            prev=next;
        }
        if (q<0) return;
        int shoots=q==2 ? 5 : 3;
        int leaves=q==0 ? 2 : 6;
        for (int i=0;i<shoots;i++) {
            float angle=a+TAU*i/shoots+r(-.3f,.3f);
            V d=radial(angle);
            float pitch=r(-.22f,.65f);
            V stem=(d+Y*pitch)*size;
            if (q>=1) {
                V width=norm(cross(stem,Z))*(.047f*size);
                blade(p-width,p+width,p+stem*1.09f,color*.51f);
            }
            V local=color*r(.84f,1.13f);
            local*=.99f+pitch*.27f;
            for (int j=0;j<leaves;j++) {
                V root=p+stem*(.52f+.63f*j/leaves);
                V dir=radial(angle+(j&1?1:-1)*r(.34f,1.28f));
                dir+=Y*(pitch+r(-.51f,.23f));
                float l=size*r(.52f,.93f);
                V side=norm(cross(dir,Y));
                side+=Y*r(-.6f,.6f);
                V tip=root+dir*l-Y*(.18f*l),mid=root+dir*(l*.45f);
                V left=mid-side*(l*.29f),right=mid+side*(l*.29f);
                V c=local*r(.9f,1.11f);
                if (q==2) {
                    float s=float(j)/leaves;
                    root=p+stem*(.37f+.94f*s);
                    leaflet(root,dir,side,l*.73f,c);
                    float offset=(j&1 ? -1.f : 1.f)*(.55f+value(seed)*.7f);
                    V other=radial(angle+offset);
                    V edge=cross(other,Y)-Y*(.68f*side.y);
                    other+=Y*(pitch-.67f+.8f*value(seed+1));
                    leaflet(root-stem*.12f,other,edge,l*.66f,c*.91f);
                } else {
                    blade(root,left,right,c*.88f);
                    blade(tip,left,right,c);
                }
            }
        }
    }

    void crown(V start,V end,V color) {
        V p[4]={start,mix(start,end,.32f)-Y*.013f,mix(start,end,.69f),end};
        float rr[]={.006f,.0045f,.0028f,.0015f};
        if (q>=0) limb(p,rr,3,q==2 ? 4 : 2,bark);
        int count=q==2 ? budCount : q==1 ? 3 : 1;
        float a=r(0,TAU);
        float s=q==2 ? .033f*budScale : q==1 ? .044f : q==0 ? .075f : .135f;
        for (int i=0;i<count;i++) {
            V pos=end;
            if (i) {
                pos+=radial(a+i*TAU*(i>4 ? 1.37f : 1)/(std::min(count,5)-1))*r(.037f,.061f)*(i>4 ? .55f : 1.f);
                pos+=Y*r(-.03f,.019f);
                twig(p[2],pos,.0026f,.0011f,bark);
            }
            V col=color*r(.79f,1.13f);
            col*=1+(pos.y-end.y)*7;
            bud(pos,s*r(.77f,1.27f),col);
        }
    }

    // Lift the end of each secondary branch, then fan short shoots out
    // across the top. The fan is deliberately wider than it is tall.
    void branch(V root,V aim,V side,float u) {
        V d=aim*r(.065f,.145f)+side*u*.115f;
        d+=Y*r(.039f,.11f);
        V dest=root+d;
        if (q>=0) {
            V p[]={root,root+d*.29f-Y*.018f,root+d*.6f+side*.013f,
                   root+d*.81f-Y*.007f,dest};
            float rr[]={.011f,.009f,.008f,.006f,.0035f};
            limb(p,rr,4,q==2 ? 6 : q==1 ? 4 : 2,bark);
            if (q==2 && bareTwigs) {
                V bare=p[2]-Y*.061f+side*u*.04f;
                twig(p[1],bare,.0023f,.0013f,bark);
                twig(bare,bare+side*u*.036f,.0014f,.0004f,bark);
            }
        }
        float a=r(0,TAU);
        int count=q==2 ? 5 : q==1 ? 4 : q==0 ? 3 : 1;
        for (int i=0;i<count;i++) {
            V end=dest+radial(a+i*TAU/count)*r(.052f,.096f);
            end+=Y*r(.027f,.079f);
            if (q<0) {
                V w=norm(cross(end-root,Z))*.014f;
                tri(world(root-w),world(root+w),world(end),bark,WOOD);
            }
            float light=sm(.42f,.99f,end.y);
            V col=mix(green,crownSet?crownHi:GREEN,.17f+.63f*light);
            col*=r(.81f,1.06f)*(.64f+.52f*light);
            crown(dest,end,col);
        }
    }

    void oak(float wind) {
        hardwood=true;
        float yaw=r(-.2f,.2f);
        V right=radial(yaw)*wind,front=cross(radial(yaw),Y);
        bark*=.76f;
        green=crownSet?mix(crownLo,crownHi,r(.06f,.46f)):mix(CYAN,GREEN,r(.06f,.46f));
        roots(.048f);
        // Elbows low on the trunk echo the sweep of the oldest branches.
        V stem[9]={-Y*.069f,Y*.018f,Y*.112f+right*.005f+front*.011f,
                   Y*.18f+right*.045f,Y*.24f+right*.064f-front*.026f,
                   Y*.30f+right*.109f-front*.034f,Y*.37f+right*.118f,
                   Y*.405f+right*.139f+front*.008f,Y*.45f+right*.126f};
        float rr[]={.088f,.065f,.047f,.048f,.041f,.038f,.035f,.028f,.022f};
        limb(stem,rr,8,q==2 ? 19 : q==1 ? 10 : q==0 ? 5 : 2,bark);
        struct Arm { int fork; float x,y,z,sag; };
        const Arm arms[]={
            {4,.486f,.358f,-.20f,.077f},{5,-.324f,.488f,.144f,.107f},
            {6,.628f,.521f,.05f,.084f},{6,-.026f,.529f,-.35f,.023f},
            {7,.216f,.50f,.32f,.048f},{8,-.149f,.644f,-.132f,.046f},
            {8,.416f,.677f,.117f,.032f},{8,.122f,.751f,-.066f,.025f}
        };
        for (Arm arm:arms) {
            V base=stem[arm.fork];
            V tip=right*(arm.x+r(-.052f,.052f));
            tip+=front*(arm.z+r(-.046f,.046f));
            tip+=Y*(arm.y+r(-.036f,.036f));
            V d=tip-base;
            V out=norm(d-Y*d.y),side=cross(out,Y);
            V axis[9];
            float radius[9];
            int n=q==2 ? 8 : q==1 ? 6 : q==0 ? 4 : 2;
            float thick=r(.016f,.025f);
            for (int i=0;i<=n;i++) {
                float t=float(i)/n;
                axis[i]=mix(base,tip,t)-Y*(arm.sag*sinf(PI*t));
                if (i>0 && i<n) {
                    axis[i]+=side*r(-.026f,.026f);
                    axis[i]+=Y*r(-.013f,.013f);
                }
                radius[i]=mix(thick,.0068f,t)*r(.88f,1.19f);
            }
            limb(axis,radius,n,q==2 ? 10 : q==1 ? 6 : 2,bark);
            int forks=q==2 ? 4 : 3;
            for (int i=0;i<forks;i++) {
                int k=n-int(.54f*n*i/(forks-1)+.5f);
                float v=(i&1 ? 1 : -1)*r(.43f,1.37f);
                branch(axis[k],out,side,v);
            }
        }
    }
};
} // namespace grove

static void pine(V base,float height,int quality) {
    grove::Tree(base,height,quality).fir();
}

static void oak(V base,float height,int quality,float wind=1) {
    grove::Tree(base,height,quality).oak(wind);
}
