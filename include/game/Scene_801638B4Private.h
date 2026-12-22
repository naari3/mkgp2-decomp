#ifndef GAME_SCENE_801638B4_PRIVATE_H
#define GAME_SCENE_801638B4_PRIVATE_H

#include "game/types/SceneRefObject.h"
struct Trace162 { float x, y, z; int n; };
struct LoaderDelete162 {
    int pad0;
    unsigned int seed;
    unsigned char randDebug;
    unsigned char trace;
    char padA[2];
    Trace162 *positions;
    int pad10;
    void *environment;
    RefObject162 *resource;
    DeleteObject162 *child;
    int pad20;
    void *paths;
    void *object;
    void *flag;
    void *reverseFlag;
    void *banner;
    void *system;
    void *ai;
    int pad40;
    float traceTime;
    float fade;
    clCamera *scene;
};

extern "C" {
extern const char lbl_80369C94[], lbl_80369CCC[];
extern DeleteObject162 *g_itemBoxManager;
extern DeleteObject162 *g_screenEffect;
extern DeleteObject162 *g_courseData[2];
void DebugPrintf(const char *, ...);
void MemoryManager_Free(void *);
void MemoryManager_TimedFree(void *);
void AI_SystemDtor(void *, int);
void CollisionMgr_dtor(void *, int);
void ItemSelect_Dtor(void *, int);
void Jyugemu_Flag_Dtor(void *, int);
void Jyugemu_ReverseFlag_Dtor(void *, int);
void LapBannerScene_Dtor(void *, int);
void PathParticipantArray_Dtor(void *, int);
void SceneFlow_SetPlayDemoActive(unsigned char);
void CourseEnvironment_Dtor(void *, int);
void *GetRaceContextPtr();
void RankingTable_Init(void *);
void CoinSystem_Shutdown();
void CourseBgm_Free();
void HSD_FObjForceLinearInterp(int);
void RandSeedDebug_SetEnable(unsigned char);
void SpriteHandle_ResetAll();
}


#endif
