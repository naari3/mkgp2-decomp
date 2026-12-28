#ifndef GAME_CLGAMEBATTLE_PRIVATE_H
#define GAME_CLGAMEBATTLE_PRIVATE_H

#include "game/Debug.h"
#include "game/CalcSoundDirection.h"
#include "game/CoinSystem.h"
#include "game/SpriteHandle.h"

#include "game/types/SceneRefObject.h"
#include "game/types/clLineManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/LapBanner.h"
#include "game/RaceContext.h"

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern struct clScreenEffect *g_screenEffect;
#include "game/PathCursor.h"
#include "game/MemoryManager_Alloc.h"
void SceneFlow_SetPlayDemoActive(unsigned char flag);
#include "game/clGame.h"
void HSD_FObjForceLinearInterp(int);
unsigned char RandSeedDebug_SetEnable(unsigned char enable);
}


#endif
