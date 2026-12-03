#ifndef EFFECT_FA_PRIVATE_H
#define EFFECT_FA_PRIVATE_H
#include "game/mapobject/mapobject.h"

#include "game/types/MapEffectFA.h"
struct MapEffectDef {
    int model;
    const char *joint;
    void *animation;
};
extern "C" {
extern int g_mapEffectFARefCount;
extern clNormal3D *lbl_806D15D0;
extern HSD_JObj *lbl_806D15D4;
extern clNormal3D *g_mapEffectFAModels[3];
extern const char *EffectFA_Ctor_data_80491218[3];
extern const char EffectFA_Ctor_rodata_8036D960[];
extern char lbl_80495988[];
extern const float lbl_806D8C28, lbl_806D8C30, lbl_806D8C74;
void HSD_JObjSetFlagsAll(HSD_JObj *, unsigned int);
void MObjDefaultClass_Override();
void MObjDefaultClass_Restore();
void JObjTree_SetMObjBuffers(HSD_JObj *, void *);
}


#endif
