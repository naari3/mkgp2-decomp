#ifndef GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H
#define GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H

#include "game/types/SceneRefObject.h"
#include "game/RaceContext.h"

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern struct ItemSelect *g_itemSelects[4];
extern DeleteObject162 *g_courseData[2];
void DebugPrintf(const char *, ...);
void MemoryManager_Free(void *);
void SceneFlow_SetPlayDemoActive(unsigned char);
struct RaceContextSlot *GetRaceContextPtr(void);
void CoinSystem_Shutdown();
void CourseBgm_Free();
void HSD_FObjForceLinearInterp(int);
void SpriteHandle_ResetAll();
}


#endif
