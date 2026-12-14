// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "art.h"
#include <cassert>

cairo_t *cr;
static double decode(double x) {
    x=clamp(x,0.,1.);
    return x<=.04045 ? x/12.92 : pow((x+.055)/1.055,2.4);
}
C mix(C a,C b,double t) {
    return {lerp(a.r,b.r,t),lerp(a.g,b.g,t),lerp(a.b,b.b,t),lerp(a.a,b.a,t)};
}
C alpha(C c,double a) { return {c.r,c.g,c.b,a}; }
C shade(C c,double t) { return {c.r*t,c.g*t,c.b*t,c.a}; }
void save(){cairo_save(cr);}
void restore(){cairo_restore(cr);}
void translate(double x,double y){cairo_translate(cr,x,y);}
void scale(double x,double y){cairo_scale(cr,x,y);}
void rotate(double a){cairo_rotate(cr,a);}
void source(C c){cairo_set_source_rgba(cr,decode(c.r),decode(c.g),decode(c.b),c.a);}
void fill(C c){source(c);cairo_fill(cr);}
void stroke(C c,double w){source(c);cairo_set_line_width(cr,w);cairo_stroke(cr);}
void path(const vector<P>& pts,bool close){
    if(pts.empty())return;
    cairo_move_to(cr,pts.front().x,pts.front().y);
    for(size_t i=1;i<pts.size();++i)cairo_line_to(cr,pts[i].x,pts[i].y);
    if(close)cairo_close_path(cr);
}
void line(const vector<P>& pts,C c,double w){path(pts);stroke(c,w);}
void line(double x,double y,double u,double v,C c,double w){cairo_move_to(cr,x,y);cairo_line_to(cr,u,v);stroke(c,w);}
void poly(const vector<P>& pts,C c){path(pts,true);fill(c);}
void box(double x,double y,double w,double h,double r){
    r=min({r,w*.5,h*.5});
    if(r<=0){cairo_rectangle(cr,x,y,w,h);return;}
    cairo_new_sub_path(cr);
    cairo_arc(cr,x+w-r,y+r,r,-PI/2,0);
    cairo_arc(cr,x+w-r,y+h-r,r,0,PI/2);
    cairo_arc(cr,x+r,y+h-r,r,PI/2,PI);
    cairo_arc(cr,x+r,y+r,r,PI,PI*1.5);
    cairo_close_path(cr);
}
void rect(double x,double y,double w,double h,C c,double r){box(x,y,w,h,r);fill(c);}
void frame(double x,double y,double w,double h,C c,double b,double r){box(x,y,w,h,r);stroke(c,b);}
static void disc(double x,double y,double rx,double ry) {
    if(rx<=0 || ry<=0)return;
    save();translate(x,y);scale(rx,ry);cairo_new_sub_path(cr);
    cairo_arc(cr,0,0,1,0,TAU);cairo_close_path(cr);restore();
}
void ellipse(double x,double y,double rx,double ry,C c){disc(x,y,rx,ry);fill(c);}
void oval(double x,double y,double rx,double ry,C c,double w){disc(x,y,rx,ry);stroke(c,w);}
void dot(double x,double y,double r,C c){ellipse(x,y,r,r,c);}
void ring(double x,double y,double r,C c,double w){oval(x,y,r,r,c,w);}
void arc(double x,double y,double r,double a,double b,C c,double w){
    cairo_new_sub_path(cr);cairo_arc(cr,x,y,r,a,b);stroke(c,w);
}
static void pattern(cairo_pattern_t *pat,const Stops& stops) {
    for(auto [t,c]:stops)cairo_pattern_add_color_stop_rgba(pat,t,decode(c.r),decode(c.g),decode(c.b),c.a);
    cairo_set_source(cr,pat);cairo_pattern_destroy(pat);
}
void linear(double x,double y,double u,double v,const Stops& stops){
    pattern(cairo_pattern_create_linear(x,y,u,v),stops);
}
void radial(double x,double y,double r,const Stops& stops){
    pattern(cairo_pattern_create_radial(x,y,0,x,y,r),stops);
}
void glow(double x,double y,double rx,double ry,C c){
    if(rx<=0||ry<=0||c.a<=0)return;
    save();translate(x,y);scale(rx,ry);
    cairo_set_operator(cr,CAIRO_OPERATOR_ADD);
    static const auto stops=[] {
        vector<double> v;
        for(int i=0;i<=32;i++)v.push_back((exp(-6.*i*i/1024)-exp(-6))/(1-exp(-6)));
        return v;
    }();
    Stops s;
    for(int i=0;i<=32;i++)s.emplace_back(i/32.,alpha(c,c.a*stops[i]));
    radial(0,0,1,s);box(-1,-1,2,2);cairo_fill(cr);restore();
}
void label(double x,double y,string s,double size,C c,double align){
    cairo_set_font_size(cr,size);
    if(align){
        cairo_text_extents_t e;
        cairo_text_extents(cr,s.c_str(),&e);x-=align*e.x_advance;
    }
    cairo_move_to(cr,x,y);cairo_text_path(cr,s.c_str());fill(c);
}

#include "rabbit.h"
#include SOURCE

namespace film {
struct RGB {
    float r=0,g=0,b=0;
    RGB operator+(RGB t)const{return {r+t.r,g+t.g,b+t.b};}
    RGB operator*(float s)const{return {r*s,g*s,b*s};}
};
struct Image {
    int w,h;
    vector<RGB> data;
    Image(int w,int h):w(w),h(h),data(w*h){}
    RGB& at(int x,int y){return data[clamp(y,0,h-1)*w+clamp(x,0,w-1)];}
    RGB sample(float x,float y){
        int u=floor(x),v=floor(y);
        float a=x-u,b=y-v;
        return (at(u,v)*(1-a)+at(u+1,v)*a)*(1-b)+(at(u,v+1)*(1-a)+at(u+1,v+1)*a)*b;
    }
};

// Draw contiguous strips at high density. Replaying the vector scene keeps
// peak memory bounded even at 64 area samples per pixel.
void draw(Image& dst, double zoom, int ss, int left, int top){
    int step=min(dst.h, int((SCENE_ID==5?29000000:45000000)/(dst.w*ss*ss)));
    for(int y=0;y<dst.h;y+=step) {
        int h=min(step,dst.h-y);
        if(!model::proof)fprintf(stderr,"Integrating rows %d–%d\n",y,y+h-1);
        auto s=cairo_image_surface_create(CAIRO_FORMAT_RGBA128F,dst.w*ss,h*ss);
        cr=cairo_create(s);
        cairo_set_line_cap(cr,CAIRO_LINE_CAP_ROUND);
        cairo_set_line_join(cr,CAIRO_LINE_JOIN_ROUND);
        cairo_set_tolerance(cr,.075);
        cairo_select_font_face(cr,"JetBrainsMono Nerd Font",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);
        auto opt=cairo_font_options_create();
        cairo_font_options_set_hint_metrics(opt,CAIRO_HINT_METRICS_OFF);
        cairo_font_options_set_hint_style(opt,CAIRO_HINT_STYLE_NONE);
        cairo_set_font_options(cr,opt);
        cairo_font_options_destroy(opt);
        scale(zoom*ss,zoom*ss);translate(-left,-top-y/zoom);
        source(bg);cairo_paint(cr);
        scene();
        cairo_surface_flush(s);
        if(auto status=cairo_status(cr);status!=CAIRO_STATUS_SUCCESS)
            throw runtime_error(cairo_status_to_string(status));
        auto pixels=(float*)cairo_image_surface_get_data(s);
        int stride=cairo_image_surface_get_stride(s)/sizeof(float);
        #pragma omp parallel for
        for(int j=0;j<h;j++)for(int i=0;i<dst.w;i++){
            RGB p;
            for(int v=0;v<ss;v++){
                auto f=pixels+(ss*j+v)*stride+ss*i*4;
                for(int u=0;u<ss;u++,f+=4)p=p+RGB{f[0],f[1],f[2]};
            }
            dst.at(i,y+j)=p*(1.f/(ss*ss));
        }
        cairo_destroy(cr);cairo_surface_destroy(s);
    }
}

// A compact scattering pyramid. Use a smooth threshold so fine low-contrast
// traces stay sharp and the luminous ink blooms into the surrounding dark.
void diffuse(Image& img,double zoom){
    Image emit(img.w,img.h);
    #pragma omp parallel for
    for(int i=0;i<int(img.data.size());i++){
        RGB p=img.data[i];
        float l=p.r*.21+p.g*.72+p.b*.07;
        // The cream fabric is lit by its surroundings. Only the
        // blue sources have enough luminance for a strong halo.
        float energy=.071f+.929f*clamp((p.b-p.r)*2.28f/max(.13f,p.b),0.f,1.f);
        emit.data[i]=p*(energy*l*l/(.011f+l*l));
    }
    for(int pass=1;pass<=8 && emit.w>2;pass++) {
        Image small((emit.w+1)/2,(emit.h+1)/2);
        #pragma omp parallel for
        for(int y=0;y<small.h;y++)for(int x=0;x<small.w;x++){
            RGB p;
            for(int j=-1;j<=2;j++) for(int i=-1;i<=2;i++)
                p=p+emit.at(x*2+i,y*2+j)*((i==0||i==1?3:1)*(j==0||j==1?3:1)/64.f);
            small.at(x,y)=p;
        }
        float d=1<<pass, radius=d/zoom;
        float f=.069*exp(-radius/125.)+.02*exp(-radius/360.);
        if(radius>320)break;
        #pragma omp parallel for
        for(int y=0;y<img.h;y++)for(int x=0;x<img.w;x++){
            RGB p=small.sample((x+.5f)/d-.5f,(y+.5f)/d-.5f);
            img.at(x,y)=img.at(x,y)+p*f;
        }
        emit=move(small);
    }
}

void write(Image& img,const char* filename,double zoom,int left,int top) {
    vector<uint16_t> pixels(img.w*img.h*3);
    #pragma omp parallel for
    for(int y=0;y<img.h;y++)for(int x=0;x<img.w;x++){
        double u=((x+.5)/zoom+left)/1920.-1,v=((y+.5)/zoom+top)/1080.-1;
        double vignette=1.-.185*min(1.7,u*u*.88+v*v*.8);
        RGB p=img.at(x,y)*vignette;
        int i=(x+img.w*y)*3;
        for(double l:{p.r,p.g,p.b}){
            if(l>.72)l=1.-.28*exp(-((l-.72)/.28));
            double s=l<=.0031308?l*12.92:1.055*pow(l,1/2.4)-.055;
            pixels[i++]=round(clamp(s,0.,1.)*65535);
        }
    }
    auto fp=fopen(filename,"wb");
    if(!fp)throw runtime_error(filename);
    auto png=png_create_write_struct(PNG_LIBPNG_VER_STRING,nullptr,nullptr,nullptr);
    auto info=png_create_info_struct(png);
    png_init_io(png,fp);
    png_set_IHDR(png,info,img.w,img.h,16,PNG_COLOR_TYPE_RGB,0,0,0);
    png_set_sRGB(png,info,PNG_sRGB_INTENT_PERCEPTUAL);
    png_set_compression_level(png,4);
    png_write_info(png,info);
    if constexpr (endian::native==endian::little)png_set_swap(png);
    for(int y=0;y<img.h;y++)png_write_row(png,(png_bytep)&pixels[3*img.w*y]);
    png_write_end(png,info);png_destroy_write_struct(&png,&info);fclose(fp);
}
}
int main(int argc,char**argv) {
    model::proof=argc==5&&(atoi(argv[2])!=3840||*argv[4]);
    if(argc!=5)return 2;
    auto start=chrono::steady_clock::now();
    int w=atoi(argv[2]),h=w*9/16,ss=atoi(argv[3]),x=0,y=0;
    double zoom=w/3840.;
    if(*argv[4]){
        if(sscanf(argv[4],"%d,%d,%d,%d",&x,&y,&w,&h)!=4)return 2;
        zoom=1;
    }
    if(w<1||w>3840||h<1||h>2160||ss<1||ss>8)return 2;
    model::zoom=zoom;
    film::Image img(w,h);
    film::draw(img,zoom,ss,x,y);
    film::diffuse(img,zoom);
    film::write(img,argv[1],zoom,x,y);
    fprintf(stderr,"%s  %dx%d  %d spp  %.2f s elapsed, %.2f s CPU\n",argv[1],w,h,ss*ss,
            chrono::duration<double>(chrono::steady_clock::now()-start).count(),clock()/double(CLOCKS_PER_SEC));
}
