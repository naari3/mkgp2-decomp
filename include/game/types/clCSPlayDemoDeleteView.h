#ifndef GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H
#define GAME_TYPES_CLCSPLAYDEMODELETEVIEW_H

#include "game/types/SceneRefObject.h"

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern void *g_itemSelects[4];
extern DeleteObject162 *g_courseData[2];
void DebugPrintf(const char *, ...);
void MemoryManager_Free(void *);
void MemoryManager_TimedFree(void *);
void AI_SystemDtor(void *, int);
void CollisionMgr_dtor(void *, int);
void ItemSelect_Dtor(void *, int);
void SceneFlow_SetPlayDemoActive(unsigned char);
void *GetRaceContextPtr();
void RankingTable_Init(void *);
void CoinSystem_Shutdown();
void CourseBgm_Free();
void HSD_FObjForceLinearInterp(int);
void SpriteHandle_ResetAll();
}


#endif
