#ifndef GAME_TYPES_CLMAPEFFECTKP_H
#define GAME_TYPES_CLMAPEFFECTKP_H

#include "game/types/HSD_JObj.h"
#include "game/types/PartsList.h"
#include "game/types/ZoneVolume.h"
#include "game/types/clMapEffect.h"
struct clNormal3D;

/* The Bowser cup courses' map effects: CreateMapEffect makes one for CUP_KP.
 * */
struct clMapEffectKP : clMapEffect {
    PartsList *parts;
    ZoneVolume *zone;
    float zoneFog;
    HSD_JObj *fragJoint;
    float fragPhase;
    unsigned char zoneSe;
    HSD_JObj *skydome;
    HSD_JObj *skycloud;
    float skydomeYaw;
    float skycloudYaw;
    unsigned char introSe;

    virtual ~clMapEffectKP();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectKP(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTKP_H */
