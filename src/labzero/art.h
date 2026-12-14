// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include <bits/stdc++.h>
#include <cairo.h>
#include <png.h>

using namespace std;
constexpr double PI = M_PI, TAU = 2*PI;
struct P { double x,y;
    P operator+(P b) const {return {x+b.x,y+b.y};}
    P operator-(P b) const {return {x-b.x,y-b.y};}
    P operator*(double k) const {return {x*k,y*k};}
};
// sRGB 0..1, converted to linear for all drawing. Alpha also blends in linear space.
struct C { double r,g,b,a=1; };
C mix(C a,C b,double t);
C alpha(C c,double opacity);  // replaces alpha
C shade(C c,double t);        // scales sRGB by t
#include "palette.h"          // all json keys in UPPERCASE
constexpr C bg=BACKGROUND, fg=FOREGROUND, ice=ACCENT, ear=BRIGHT_RED, panel=LIGHTER_BACKGROUND;
extern cairo_t *cr;
void save();
void restore();
void translate(double x,double y);
void scale(double x,double y);
void rotate(double radians);
void source(C col);
void fill(C col);             // consume current cairo path
void stroke(C col,double width);
void path(const vector<P>& pts,bool close=false);
void line(const vector<P>& pts,C col,double width=2);
void line(double x,double y,double u,double v,C col,double width=2);
void poly(const vector<P>& pts,C col);
void box(double x,double y,double w,double h,double radius=0); // append to path
void rect(double x,double y,double w,double h,C col,double radius=0);
void frame(double x,double y,double w,double h,C col,double width=2,double radius=0);
void ellipse(double x,double y,double rx,double ry,C col);
void oval(double x,double y,double rx,double ry,C col,double width=2);
void dot(double x,double y,double r,C col);
void ring(double x,double y,double r,C col,double width=2);
void arc(double x,double y,double r,double a,double b,C col,double width=2); // radians
using Stops=vector<pair<double,C>>; // 0..1
void linear(double x,double y,double u,double v,const Stops& stops); // set cairo source, use cairo_fill(cr) etc
void radial(double x,double y,double r,const Stops& stops);
void glow(double x,double y,double rx,double ry,C col); // soft elliptical light in ADD mode, alpha is LINEAR intensity
void label(double x,double y,string text,double size,C col,double align=0); // baseline, monospace, 0 left, .5 middle, 1 right
// Project the scene’s pose from its sole anchor (x, y). Rotate in radians.
void rabbit(double x,double y,double height,double angle=0,bool flip=false);
