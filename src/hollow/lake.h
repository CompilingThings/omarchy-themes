// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// The surface of still water. The renderer first gathers, for every pixel
// of the lake, the upside-down world seen in it. This pass then bends that
// picture through the slope of the surface, lets the bottom show where the
// view is steep, and lays foam, shore lines and glints on top.
namespace lake {
static std::vector<V> mirrored;       // reflected radiance
static std::vector<float> cover,gap;  // share of the pixel that is water; distance beyond the surface

// Height of the surface: a faint wind ripple, rings spreading from whatever
// falls in, and small rings hugging every shore, stone and stem.
static float height(V p){
    float r=look.ripple;
    float h=r*(.006f*signedN(V{p.x*.9f,3,p.z*1.7f})+.003f*signedN(V{p.x*2.6f,5,p.z*4.3f})
              +.0011f*signedN(V{p.x*7.1f,7,p.z*11.3f}));
    for(auto &s:swells){
        float d=hypotf(p.x-s.pos.x,p.z-s.pos.z);
        float wob=1+.25f*signedN(V{p.x*.5f,9,p.z*.5f});
        h+=s.amp*sinf(d*s.wave*wob)*expf(-d/s.reach)/(1+.25f*d);
    }
    float d=shore.at(p.x,p.z);
    if(d<shore.far)h+=.0035f*sinf(d*13+2*signedN(V{p.x*.7f,1,p.z*.7f}))*expf(-d*1.5f);
    return h;
}
static V slope(V p){
    const float e=.03f;
    return V{(height(p+X*e)-height(p-X*e))/(2*e),0,(height(p+Z*e)-height(p-Z*e))/(2*e)};
}
// Foam: solid white where the water is beaten, breaking up into a lace
// of bubbles further out.
static float foam(V p){
    float f=0;
    for(auto &s:froths){
        float d=hypotf(p.x-s.pos.x,p.z-s.pos.z)/s.radius;
        f+=s.gain*expf(-d*d);
    }
    if(f<.02f)return 0;
    V q=p+V{signedN(p*.6f),0,signedN(p*.6f+one*7)}*.6f;
    float cells=1-fabsf(signedN(V{q.x*1.9f,2,q.z*1.9f}))*1.5f+.35f*signedN(V{q.x*6.3f,4,q.z*6.3f})+.2f*signedN(V{q.x*17,6,q.z*17});
    float th=1.15f-1.3f*sat(f);
    return sm(th,th+.22f,cells)*sat(f*4);
}

static void shade(){
    if(look.waterLevel<-1.e8f)return;
    const float level=look.waterLevel;
    V shallow=dot(look.waterShallow,one)>0?look.waterShallow:look.waterBody*2.4f;
    #pragma omp parallel for schedule(dynamic,64)
    for(int i=0;i<W*H;i++){
        if(cover[i]<=0)continue;
        int x=i%W,y=i/W;
        V ray=cam.ray(x+.5f,y+.5f);
        if(ray.y>-1.e-5f)continue;
        float tw=(level-cam.eye.y)/ray.y;
        V ps=cam.eye+ray*tw,E=-norm(ray);
        V fwd=norm(V{ray.x,0,ray.z});
        float foot=std::min(3.f,tw*tw*len(ray)/(cam.focal*(cam.eye.y-level)));
        float D=std::max(.2f,gap[i]),S=2*D*cam.focal/(tw+D),limit=W*.03f;
        V c{},n{};float got=0;
        for(int k=0;k<4;k++){
            V s=slope(ps+fwd*((k-1.5f)*.25f*foot));
            n+=V{-s.x,1,-s.z};
            float dx=std::clamp(-dot(s,cam.right)*S,-limit,limit),dy=std::clamp(dot(s,fwd)*S,-limit,limit);
            float fx=std::clamp(x+dx,0.f,W-1.001f),fy=std::clamp(y+dy,0.f,H-1.001f);
            int ix=int(fx),iy=int(fy);float a=fx-ix,b=fy-iy;
            int j=iy*W+ix;
            float w0=(1-a)*(1-b)*cover[j],w1=a*(1-b)*cover[j+1],w2=(1-a)*b*cover[j+W],w3=a*b*cover[j+W+1];
            float w=w0+w1+w2+w3;
            if(w<.05f){c+=mirrored[i];got+=1;continue;}
            c+=(mirrored[j]*w0+mirrored[j+1]*w1+mirrored[j+W]*w2+mirrored[j+W+1]*w3)*(1/w);got+=1;
        }
        c=c/got;n=norm(n);
        float cosT=sat(dot(E,n));
        float fres=look.fresnel+(1-look.fresnel)*powf(1-cosT,5);
        float d=shore.at(ps.x,ps.z);
        float depth=d*look.shoreSlope;
        float lit=visibleSun(ps,Y,sun.y);
        V day=skyFill(ps);
        // Through the surface: pebbles in the shallows, then darkness.
        V under=ps-V{E.x,0,E.z}*(std::min(depth,1.5f)*.7f);
        float pebbles=.6f+.55f*noise(under*V{2.6f,1,2.6f})+.25f*signedN(under*V{7,1,7});
        float caustic=sm(.35f,.9f,1-fabsf(signedN(under*V{1.7f,1,1.7f}+n*6))*1.7f);
        V body=mix(shallow*pebbles,look.waterBody,1-expf(-depth*1.5f));
        body=body*(day*.8f+one*.2f)+key*(mix(shallow,look.waterBody,.5f)*(lit*(.35f+.9f*caustic*expf(-depth*.6f))));
        c=mix(body,c,sat(fres));
        // Points of light draw a path of glints toward the eye.
        for(auto &l:lights){
            V dl=l.pos-ps;float d2=dot(dl,dl),u=d2/sq(l.range);
            if(u<1)c+=l.col*look.waterBody*(.14f*sq(1-u)/(u+.055f));
            float u2=d2/sq(l.range*3);
            if(l.sparkle&&u2<1){
                V Hh=norm(dl/sqrtf(d2+1.e-6f)+E);
                c+=l.col*(look.lakeGlint*.4f*powf(sat(dot(n,Hh)),200)*sq(1-u2));
            }
        }
        if(lit>0){
            V Hh=norm(sun+E);
            float sparkle=sm(.55f,.95f,noise(ps*V{9,1,23})+.5f*noise(ps*V{31,1,57}));
            c+=key*(look.lakeGlint*lit*(.5f*powf(sat(dot(n,Hh)),260)+.02f*sparkle*powf(sat(dot(n,Hh)),12)));
        }
        // A bright line where the water climbs each stone, and foam.
        V white=mix(BLUE,FOREGROUND,.8f);
        V foamLight=dome*day*.75f+key*(.2f*lit);
        float edge=sm(.07f,.015f,d)*(.45f+.4f*noise(ps*V{5,1,5}));
        c=mix(c,white*(foamLight*.55f),edge*.6f);
        float f=foam(ps)*look.lakeFoam;
        if(f>0)c=mix(c,white*foamLight*(.8f+.3f*noise(ps*V{11,1,11})),sat(f));
        exposed_add(i,atmosphere(ray,x,y,tw,c,true)*cover[i]);
    }
}
} // namespace lake
