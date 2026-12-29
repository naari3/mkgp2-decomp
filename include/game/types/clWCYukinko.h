#ifndef GAME_TYPES_CLWCYUKINKO_H
#define GAME_TYPES_CLWCYUKINKO_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct YukinkoEntry;
struct YukinkoParticle;

/* The WC course's yukinko effect (objview/clWCYukinko.cpp). */
struct clWCYukinko : clMapEffectParts {
    YukinkoEntry *items;
    int count;
    clNormal3D *model;
    YukinkoParticle *particles;
    int delayIndex, scaleIndex, velocityIndex;
    clWCYukinko();
    virtual ~clWCYukinko();
    virtual void Update();
    virtual void Draw();
    YukinkoParticle *FindFree();
    void Spawn(YukinkoParticle *p, struct HSD_JObj *j);
    void DrawParticles(float (*view)[4], int &i);
};

#endif /* GAME_TYPES_CLWCYUKINKO_H */
