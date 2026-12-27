#ifndef GAME_MAPEFFECTFAPRIVATE_H
#define GAME_MAPEFFECTFAPRIVATE_H

#include "game/miyazakishare/DListUtil.h"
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
#include "sysdolphin/baselib/jobj.h"
}

#endif
