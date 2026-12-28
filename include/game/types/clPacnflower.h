#ifndef GAME_TYPES_CLPACNFLOWER_H
#define GAME_TYPES_CLPACNFLOWER_H

#include "game/types/size_t.h"
#include "game/types/Vec.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/operator_new.h"
#include "game/types/clNormal3D.h"

extern "C++" {
}
struct ObjViewFrame {
    int active;
    float time;
    float Advance(float step) { return time += step; }
};
/* The Piranha Plants by the road that snap at passing karts
 * (bbox/clPacnflower.cpp). */
struct clPacnflower : clMapEffectParts {
    virtual ~clPacnflower();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    float radius, yoff;
    const Vec *pos;
    const float *rot;
    ObjViewFrame *frames;
    int count;
    clPacnflower();
};
#endif
