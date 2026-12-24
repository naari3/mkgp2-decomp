#ifndef GAME_SCENE_801638B4_PRIVATE_H
#define GAME_SCENE_801638B4_PRIVATE_H

#include "game/types/SceneRefObject.h"
#include "game/types/clItemBoxManager.h"
#include "game/LapBanner.h"
#include "game/RaceContext.h"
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
extern struct clScreenEffect *g_screenEffect;
extern DeleteObject162 *g_courseData[2];
void DebugPrintf(const char *, ...);
void MemoryManager_Free(void *);
void MemoryManager_TimedFree(void *);
void SceneFlow_SetPlayDemoActive(unsigned char);
struct RaceContextSlot *GetRaceContextPtr(void);
void CoinSystem_Shutdown();
void CourseBgm_Free();
void HSD_FObjForceLinearInterp(int);
void RandSeedDebug_SetEnable(unsigned char);
void SpriteHandle_ResetAll();
}


#endif
