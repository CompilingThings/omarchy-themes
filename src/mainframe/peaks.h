// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Project three separate relief meshes in elevation space. Work front to
// back along each sightline. Hidden slopes then cost only a horizon test.
// The camera is fixed. A fine angular cache resolves rock edges before
// the camera samples them through the atmosphere.
#define MW 8192
#define MH 1300
#define MS 976
static float peaks[MS][MW];
static V alps[MW][MH];
static inline float facet(float x,float y) {
    int i=floorf(x),j=floorf(y);
    float a=x-i,b=y-j;
    if(a+b<1) return (1-a-b)*hash(i,j)+a*hash(i+1,j)+b*hash(i,j+1);
    return (a+b-1)*hash(i+1,j+1)+(1-a)*hash(i,j+1)+(1-b)*hash(i+1,j);
}
static inline float tooth(float q) { return fabsf(2.f*q-1.f); }
static void range_map(void) {
    // Summit direction, apparent elevation, rake of the face.
    const float line[][3]={
        {-.94f,.125f,1.f},{-.758f,.090f,.75f},{-.592f,.151f,1.34f},
        {-.484f,.192f,1.07f},{-.391f,.134f,.93f},{-.27f,.079f,1.f},
        {-.16f,.093f,1.22f},{-.05f,.056f,.79f},{.145f,.04f,.91f},
        {.414f,.071f,.74f},{.55f,.124f,1.04f},{.668f,.149f,1.1f},
        {.838f,.085f,.69f},{.949f,.108f,1.24f}
    };
    for(int pass=0;pass<3;pass++) {
        #pragma omp parallel for schedule(static)
        for(int j=0;j<MS;j++) for(int i=0;i<MW;i++) {
            float x=(i-MW*.5f)/4000.f,z=j*.00038f-.245f;
            float u=x+pass*4.33f;
            float warp=n2(u*18.f,z*12.f)-.5f;
            float q=x+warp*.031f+z*(.31f+pass*.22f)+.17f*pass;
            float ridge=-1.f;
            for(size_t k=0;k<sizeof(line)/sizeof(*line);k++) {
                float dx=q-line[k][0];
                float dz=z+.008f*cosf(17.f*q)+.029f*(hash(k,pass)-.5f);
                float face=sqrtf(sq(dx)+sq(1.38f*dz))*.69f+fabsf(dx+.62f*dz)*.31f;
                ridge=fmaxf(ridge,line[k][1]-line[k][2]*face);
            }
            // Displace individual rock planes, retaining the sharp divides
            // between drainage channels. Smaller fractures catch the snow.
            float g=u*1.31f+z*.57f+warp*.018f;
            float h=.036f*(.52f-tooth(facet(17*g,17*z)));
            h+=.013f*(.5f-tooth(facet(43*g-16*z,51*z+29*g)));
            h+=.006f*(.5f-tooth(facet(103*g+54*z,91*z-87*g)));
            h+=.0027f*(facet(232*g,295*z)-.5f);
            float scale=pass==0?1.f:pass==1?.64f:.39f;
            float toe=sm(-.246f,-.14f,z);
            float slope=sm(-.027f,-.173f,z);
            h+=slope*(.018f*facet(37*u+17*z,82*z-21*u)-.009f);
            h+=slope*.007f*(.42f-tooth(facet(144*u-79*z,103*z+12*u)));
            peaks[j][i]=mix(-.123f,(ridge+h)*scale-.020f*pass-.011f,toe);
        }
        #pragma omp parallel for schedule(static)
        for(int i=1;i<MW-1;i++) {
            float x=(i-MW*.5f)/4000.f;
            int base=0;
            for(int j=1;j<MS-1;j++) {
                float y=peaks[j][i];
                int end=(int)fminf(MH,4000.f*(y+.102f));
                if(end<=base) continue;
                float slope=(peaks[j][i+1]-peaks[j][i-1])*2000.f;
                float gradient=(peaks[j+1][i]-peaks[j-1][i])/.00076f;
                V n=norm(v(-slope,1,-gradient));
                float light=sat(dot(n,v(-.779f,.586f,.22f)));
                float sun=1;
                // Horizon in the direction of the crescent, including
                // both the local edge and shadows of more remote crests.
                for(int k=2;k<425 && i>k;k+=2+k/4) {
                    float occ=(peaks[j][i-k]-y)*4000.f/k;
                    sun=fminf(sun,sm(.93f,.46f,occ));
                }
                float ice=sm(.031f,.16f,y)*sm(.31f,.84f,n[1]+.2f*hash(i,j));
                float back=.62f+.36f*sm(.15f,-.72f,x);
                float haze=(.015f+.041f*sq(1-pass*.44f)+.034f*gauss((y+.009f)*21.f))*back;
                V c=BACKGROUND*.92f+BLUE*(haze+.032f*sat(.59f*n[1]+.37f*n[0]+.13f));
                c+=mix(BLUE,BRIGHT_BLUE,ice)*(light*sun*(.066f+.23f*ice)*back);
                c+=CYAN*(.012f*light*sun);
                c[3]=1.f;
                while(base<end) alps[i][base++]=c;
            }
        }
    }
}
static V ridge(float x,float y,V sky) {
    float u=x*4000.f+MW*.5f,w=(y+.102f)*4000.f;
    if(w<0 || w>=MH-1 || u<0 || u>=MW-1) return sky;
    int i=(int)u,j=(int)w;
    V c=mix(mix(alps[i][j],alps[i+1][j],u-i),mix(alps[i][j+1],alps[i+1][j+1],u-i),w-j);
    return c+sky*(1.f-c[3]);
}
