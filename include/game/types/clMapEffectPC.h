#ifndef GAME_TYPES_CLMAPEFFECTPC_H
#define GAME_TYPES_CLMAPEFFECTPC_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
struct ZoneVisibility;
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

/* The Pac-Man cup courses' map effects: CreateMapEffect makes one for CUP_PC.
 * */
struct clMapEffectPC : clMapEffect {
    PartsList *parts;
    ZoneVisibility *zoneVis; /* the course's; zoneVis->cur picks what is drawn */
    unsigned char done;

    virtual ~clMapEffectPC();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectPC(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTPC_H */
