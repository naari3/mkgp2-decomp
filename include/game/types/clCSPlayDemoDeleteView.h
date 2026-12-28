#ifndef GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H
#define GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H

#include "game/types/SceneRefObject.h"
#include "game/types/clLineManager.h"
#include "game/RaceContext.h"

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern struct ItemSelect *g_itemSelects[4];
#include "game/types/teSingleton.h"
class clLineManager;
void DebugPrintf(const char *, ...);
#include "game/types/operator_new.h"
void SceneFlow_SetPlayDemoActive(unsigned char flag);
#include "game/clGame.h"
void CoinSystem_Shutdown();
void AutoDrivePath_Free();
void HSD_FObjForceLinearInterp(int);
void SpriteHandle_ResetAll();
}


#endif
