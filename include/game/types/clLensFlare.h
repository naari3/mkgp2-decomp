#ifndef GAME_TYPES_CLLENSFLARE_H
#define GAME_TYPES_CLLENSFLARE_H

#include "game/types/Vec3f.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/ZProbe.h"

/* A screen-space flare that follows a world position (LensFlare.cpp). */

struct HSD_JObj;
struct HSD_DObj;
struct clNormal3D;

struct clLensFlare : clMapEffectParts {
    float screenW;
    float screenH;
    Vec3f pos;
    Vec3f edge;
    Vec3f edgeNeg;
    clNormal3D *model;
    HSD_DObj *dobjs[10];
    int dobjCount;
    int alpha;
    float scale;
    float spread;
    ZProbe probe; /* hides the flare when the depth at its screen point is nearer */

    clLensFlare(const char *res, HSD_JObj *at, float scale, float spread);
    clLensFlare(const char *res, float x, float y, float z, float scale, float spread);
    virtual ~clLensFlare();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLLENSFLARE_H */
