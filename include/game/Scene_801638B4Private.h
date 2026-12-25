#ifndef GAME_SCENE_801638B4_PRIVATE_H
#define GAME_SCENE_801638B4_PRIVATE_H

#include "game/types/SceneRefObject.h"
#include "game/types/clLineManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/LapBanner.h"
#include "game/RaceContext.h"

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern struct clScreenEffect *g_screenEffect;
extern clLineManager *g_courseData[2];
void DebugPrintf(const char *, ...);
#include "game/MemoryManager_Alloc.h"
void SceneFlow_SetPlayDemoActive(unsigned char);
#include "game/clGame.h"
void CoinSystem_Shutdown();
void CourseBgm_Free();
void HSD_FObjForceLinearInterp(int);
void RandSeedDebug_SetEnable(unsigned char);
void SpriteHandle_ResetAll();
}


#endif
