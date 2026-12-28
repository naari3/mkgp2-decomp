#ifndef GAME_TYPES_CLKPTRAP_H
#define GAME_TYPES_CLKPTRAP_H
#include "game/types/size_t.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/GrowEntry.h"
#include "game/types/KartDriver.h"
#include "game/types/DListQuadInfo.h"
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
#include "game/types/clNormal3D.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_PObj.h"
#include "game/types/SpecialFaceSource.h"
#include "game/types/ZoneVolume.h"
#include "game/types/MapEffectFA.h"
/* The walls that spring up on the Bowser cup's course (clKPTrap.cpp). */
struct clKPTrap : clMapEffectParts {
    virtual ~clKPTrap();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    GrowEntry *entries;
    int count;
    clKPTrap();
};
#endif
