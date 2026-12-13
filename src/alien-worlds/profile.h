// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Each camera column cuts the surface along a curve. Follow that curve
// outwards, filling in only newly visible elevations. A cliff uses the same
// construction turned sideways. The sampling gets finer towards the viewer.
typedef struct { float z, du, dz; } Hit;
static Hit *surface;
static int columns, rows;

static inline Hit *lookup(float x, float y) {
    int u = (int)((x/pixel+columns/2)*samples);
    int j = (int)(rows/2-y/pixel);
    return surface + j*columns*samples+u;
}

static float knot(float a,float b,float c,float d,float t) {
    return b + .5f*t*(c-a + t*(2*a-5*b+4*c-d + t*(3*(b-c)+d-a)));
}

static void project(float (*height)(float,float), float near, float far, float detail,
                    int side, float horizon, float focal) {
    rows = (int)roundf(1/pixel);
    columns = rows*16/9;
    if (!surface) surface = calloc((size_t)columns*rows*samples, sizeof(Hit));

    // side is zero for the floor, +1 or -1 for the right or left bank.
    int w = side ? rows : columns, h = side ? columns : rows;
    int n = (int)(detail*logf(far/near));
    float *z = malloc((n+4)*sizeof(float));
    for (int k=0; k<n+4; k++) z[k] = near*expf((k-1)/detail);
    float (*curve)[n+4] = malloc((size_t)(w+5)*sizeof(*curve));
    float unit = pixel/focal;
    #pragma omp parallel for schedule(dynamic,8)
    for (int i=0; i<w+5; i++) {
        float u = (i-2-w/2)*unit + (side ? -horizon/focal : 0);
        for (int k=0; k<n+4; k++)
            curve[i][k] = height(u*z[k],z[k])/z[k];
    }
    #pragma omp parallel
    {
        float a[n+4], b[n+4];
        #pragma omp for schedule(dynamic,8)
        for (int i=0; i<w; i++) for (int s=0; s<samples; s++) {
            float fx = (s+.5f)/samples, fy = 1.f-sample_y(s);
            float t = side ? fy : fx;
            float u = (i+t-w/2)*unit - (side ? horizon/focal : 0);
            float offset = side ? (side>0 ? 1.f-fx : fx) : fy-horizon/pixel;
            for (int k=0; k<n+4; k++) {
                float p = curve[i+1][k], q = curve[i+2][k], r = curve[i+3][k], l = curve[i+4][k];
                a[k] = knot(p,q,r,l,t);
                b[k] = (.5f*(r-p)+t*((2*p-5*q+4*r-l)+1.5f*t*(3*(q-r)+l-p)))/unit;
            }
            int j=0;
            float target = (j-h/2+offset)*unit;
            for (int k=1; k<=n && j<h; k++) {
                if (a[k+1]<target) continue;
                do {
                    // Invert a short segment, then interpolate its two slopes.
                    float f = sat((target-a[k])/fmaxf(1.e-10f,a[k+1]-a[k]));
                    float depth = mix(z[k],z[k+1],f);
                    float du = knot(b[k-1],b[k],b[k+1],b[k+2],f);
                    float dz = target-u*du + .5f*detail*mix(a[k+1]-a[k-1],a[k+2]-a[k],f);
                    int x = side ? (side>0 ? h-1-j : j) : i;
                    int y = rows-1-(side ? i : j);
                    Hit *at = surface + ((size_t)y*columns+x)*samples+s;
                    if (!at->z || fabsf(at->z)>depth) *at = (Hit){side<0 ? -depth : depth,du,dz};
                    j++;
                    target = (j-h/2+offset)*unit;
                } while (target<=a[k+1] && j<h);
            }
        }
    }
    free(curve);
    free(z);
}
