// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "sdf.h"
#include "head.h"
#include "body.h"
#include "coat.h"
#include "scientist.h"
#include "notebook.h"
#include "trace.h"
#include "poses.h"
namespace model {double zoom=1;}
// Place the scene's robot: (x, y) is the sole anchor, h spans sole to ear tip
// of the standing robot. The traced sprite is made once and reused for the
// scene's reflections.
void rabbit(double x,double y,double h,double angle,bool flip){
    static const model::Sprite art=[]{
        using namespace model;
        Pose p=pose(SCENE_ID);
        if(auto e=getenv("ROBOT_YAW"))p.yaw=atof(e);
        if(auto e=getenv("ROBOT_PITCH"))p.pitch=atof(e);
        Look l=look(SCENE_ID);
        Rig rig;scientist(rig,p);
        double q=proof?1:2;int grid=2;
        if(auto e=getenv("ROBOT_Q"))q=atof(e);
        if(auto e=getenv("ROBOT_AA"))grid=atoi(e);
        Sprite s;s.trace(rig,l,camera(p),l.height/tall*zoom*q,grid);
        s.res/=zoom;
        return s;
    }();
    save();translate(x,y);rotate(angle);scale((flip?-h:h)/model::tall,h/model::tall);
    art.paint();restore();
}
