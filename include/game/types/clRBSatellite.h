#ifndef GAME_TYPES_CLRBSATELLITE_H
#define GAME_TYPES_CLRBSATELLITE_H

#include "game/types/clMapEffectParts.h"

struct HSD_JObj;

/* The RB course's orbiting satellite (objview/clRBSatellite.cpp). */
class clRBSatellite : public clMapEffectParts {
public:
    HSD_JObj *root;
    float angle;

    clRBSatellite(HSD_JObj *root);
    virtual ~clRBSatellite();
    virtual void Update();
};

#endif /* GAME_TYPES_CLRBSATELLITE_H */
