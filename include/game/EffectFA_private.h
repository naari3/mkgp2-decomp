#ifndef EFFECT_FA_PRIVATE_H
#define EFFECT_FA_PRIVATE_H
#include "game/mapobject/mapobject.h"

#include "game/types/MapEffectFA.h"
#include "game/types/MapEffectDef.h"
extern "C" {
extern int g_mapEffectFARefCount;
extern clNormal3D *g_mapEffectFASharedModel;
extern HSD_JObj *g_mapEffectFASharedJoint;
extern clNormal3D *g_mapEffectFAModels[3];
extern const char *g_magicEffectFiles[3];
extern const char EffectFA_Ctor_rodata_8036D960[];
extern char g_mobjBufferMode1[];
void HSD_JObjSetFlagsAll(HSD_JObj *, unsigned int);
void MObjDefaultClass_Override();
void MObjDefaultClass_Restore();
void JObjTree_SetMObjBuffers(HSD_JObj *, void *);
}

#endif
