#ifndef GAME_RACEFRAME_H
#define GAME_RACEFRAME_H

/* Steps that the race scenes (clGameSingle, clGameBattle, clGameTimeAttack
 * and the attract scene's demo race) share in their frame. In their own
 * header so that only their users carry the inlines. */

#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/LakituStart.h"
#include "game/car.h"
#include "game/clDrawManager.h"
#include "game/clItemBoxManager.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/CoinSystem.h"
#include "game/CourseEnvironment.h"
#include "game/DrawManagerFrame.h"
#include "game/DrawEffectPoolFns.h"
#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/Scene3D.h"
#include "game/types/clCamera.h"
#include "game/types/clItemBoxManager.h"
#include "game/types/clScreenEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/teSingleton.h"

/* The marker over the kart that each kart's homing item aims at. The versus
 * race and the demo race have this loop written out. */
static inline void Race_DrawHomingMarkers()
{
    KartDriver *kart;
    for (int i = 0; i < 8; i++) {
        kart = RaceSlot_GetDriverPtr(i);
        if (kart != 0) {
            kart->UpdateHomingMarker();
            kart->DrawHomingMarker();
        }
    }
}

/* The coins, the item boxes and everything collected for the transparent
 * passes, then the screen effects' quads over it. */
static inline void Race_DrawCoinsAndTransparent(CourseEnvironment *&environment)
{
    CoinRows_DrawTimed();
    teSingleton<clItemBoxManager>::GetInstance()->Draw();
    DrawManager_FlushFrame();
    environment->RenderSubsystemPass4_Timed();
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
}

/* The effects over the drawn scene, and the end of its drawing. */
static inline void Race_FinishScene(clCamera *&scene)
{
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
    scene->Render();
}

/* The end of a race: drops the item objects, the effects, the kart slots and
 * the loaded files. */
static inline void Race_FreeObjects()
{
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    GetRaceContextPtr()->ClearSlots();
    ClRomTable_PurgeAll();
}

/* Then the player's car, the item boxes, the coins and the camera. */
static inline void Race_FreePlayerAndCoins()
{
    SetPlayerCarObject(0);
    teSingleton<clItemBoxManager>::DeleteInstance();
    CoinSystem_Shutdown();
    g_raceCamera = 0;
}

/* Lakitu's flag and wrong-way sign, the lap banner and the course's objects. */
static inline void Race_DrawCourse(JyugemuFlag *&flag, JyugemuReverseFlag *&reverseFlag, FinalLapBanner *&banner,
                                   CourseEnvironment *&environment)
{
    flag->Render();
    reverseFlag->Render();
    banner->RenderIfActive();
    environment->RenderObjects_Timed();
    environment->RenderSubsystemPass2_Timed();
}

/* The same, moved on by a frame. */
static inline void Race_UpdateCourse(JyugemuFlag *&flag, JyugemuReverseFlag *&reverseFlag, FinalLapBanner *&banner,
                                     CourseEnvironment *&environment)
{
    flag->Tick();
    reverseFlag->Tick();
    banner->UpdateAndDriveAnim();
    environment->UpdateAndCullZones_Timed();
}

/* Lakitu counts down, and is gone when done. */
static inline void Race_UpdateLakitu(LakituStart *&lakitu)
{
    if (lakitu != 0 && !lakitu->UpdateCountdown()) {
        delete lakitu;
        lakitu = 0;
    }
}

/* The start of a race: no times yet, lap 1. */
static inline void Race_ResetProgress() {
    g_bestLapTime = 0.0f;
    g_currentLapTime = 0.0f;
    g_totalRaceTime = 0.0f;
    g_currentLap = 1;
    g_raceResultCode = -2;
    g_finalLapBannerShown = 0;
    g_lapChangePending = 0;
}

#endif /* GAME_RACEFRAME_H */
