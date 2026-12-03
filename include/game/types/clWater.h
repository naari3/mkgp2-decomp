#ifndef GAME_TYPES_CLWATER_H
#define GAME_TYPES_CLWATER_H

#include "game/types/clMapEffectParts.h"

struct WaterGroup;

/* The animated water models of the DK courses (objview/clWater.cpp). Each
 * model is a WaterGroup; each named joint of it a WaterItem. */
class clWater : public clMapEffectParts {
public:
    WaterGroup *groups;
    int type;              /* the cup */
    unsigned char inside;  /* the player is inside sBounds (cup 8) */

    clWater();
    virtual ~clWater();
    virtual void Update();
    virtual void Draw();
    void DrawAll();
};

#endif /* GAME_TYPES_CLWATER_H */
