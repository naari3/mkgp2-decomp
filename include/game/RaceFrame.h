#ifndef GAME_RACEFRAME_H
#define GAME_RACEFRAME_H

/* Steps that the race scenes (clGameSingle, clGameBattle, clGameTimeAttack
 * and the attract scene's demo race) share in their frame. In their own
 * header so that only their users carry the inlines. */

#include "game/RaceSound.h"
#include "game/clGameMain.h"
#include "game/RaceClock.h"
#include "game/JyugemuFlag.h"
#include "game/JyugemuReverseFlag.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/LakituStart.h"
#include "game/CalcSoundDirection.h"
#include "game/car.h"
#include "game/clDrawManager.h"
#include "game/clItemBoxManager.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/CoinSystem.h"
#include "game/CourseEnvironment.h"
#include "game/DrawManagerFrame.h"
#include "game/DrawEffectPoolFns.h"
#include "game/HsdRefInline.h"
#include "game/HudManager.h"
#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/PreloadEffectResources.h"
#include "game/SceneDrawList.h"
#include "game/types/clCamera.h"
#include "game/clLineManager.h"
#include "game/types/clRankLog.h"
#include "game/types/clScreenEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/teSingleton.h"
#include "game/clGame.h"
#include "game/TransitionEffect.h"
#include "game/types/RaceContextArray.h"
#include "game/HudPartMask.h"
#include "game/types/ItemSelect.h"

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
static inline void Race_DrawCoinsAndTransparent(clMap *&environment)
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
                                   clMap *&environment)
{
    flag->Render();
    reverseFlag->Render();
    banner->RenderIfActive();
    environment->RenderObjects_Timed();
    environment->RenderSubsystemPass2_Timed();
}

/* The same, moved on by a frame. */
static inline void Race_UpdateCourse(JyugemuFlag *&flag, JyugemuReverseFlag *&reverseFlag, FinalLapBanner *&banner,
                                     clMap *&environment)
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

/* Loads the effects of the current cup's course. */
static inline void Race_LoadCourseEffects() {
    switch (g_cupId) {
    case CUP_MR:
        PreloadEffectResources(FXSET_CUP_MR);
        break;
    case CUP_DK:
        PreloadEffectResources(FXSET_CUP_DK);
        break;
    case CUP_WC:
        PreloadEffectResources(FXSET_CUP_WC);
        break;
    case CUP_PC:
        PreloadEffectResources(FXSET_CUP_PC);
        break;
    case CUP_KP:
        PreloadEffectResources(FXSET_CUP_KP);
        break;
    case CUP_RB:
        PreloadEffectResources(FXSET_CUP_RB);
        break;
    case CUP_YI:
        PreloadEffectResources(FXSET_CUP_YI);
        break;
    case CUP_DN:
        PreloadEffectResources(FXSET_CUP_DN);
        break;
    }
}

/* Sounds a new lap, with the banner for the last one. */
static inline void Race_AnnounceLap(FinalLapBanner *&banner) {
    if (g_finalLapBannerShown) {
        RaceSound_OnFinalLap();
        banner->TriggerBannerAnim();
    } else {
        RaceSound_OnLap();
    }
}

/* Shows the last lap's sign once. */
static inline void Race_CheckFinalLap(HudManager *&hud) {
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) {
        g_finalLapBannerShown = 1;
        hud->ShowFinalLap();
    }
}

/* The lap, the time left, the kart's speed, the lap times and the place on
 * the HUD. */
static inline void Race_ShowStatus(HudManager *&hud, clCarObject *&car) {
    hud->SetCurrentLap(g_currentLap);
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * car->GetSpeedRatio());
    hud->SetKartSpeed(car->GetCurrentSpeed());
    hud->SetLapTime(g_currentLapTime);
    hud->SetBestLapTime(g_bestLapTime);
    hud->SetRacePosition(g_finalRacePosition);
}

/* The race HUD over the scene: the start parts once the race runs, the
 * timer and lap parts, player's item frame until the goal, the rest. The
 * single race has it written out with player 0: through this inline its
 * object differs. */
static inline void Race_DrawHud(HudManager *&hud, const int &player) {
    if (IsRaceStarted() == 1) {
        hud->DrawMasked(g_hudPartMask0);
    }
    hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 |
                    g_hudPartMask9);
    if (g_currentLap < g_totalLaps + 1) {
        g_itemSelects[player]->DrawHud();
    }
    hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                    g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15);
    hud->DrawMasked(g_hudPartMask12);
}

/* The HUD parts that every race shows. */
static inline void Race_RegisterHud(HudManager *&hud) {
    hud->RegisterOverlay(HUD_TIMER);
    hud->RegisterOverlay(HUD_LAP);
    hud->RegisterOverlay(HUD_RECORD);
    hud->RegisterOverlay(HUD_UNUSED_1);
    hud->RegisterOverlay(HUD_UNUSED_2);
    hud->RegisterOverlay(HUD_COURSE);
}

/* Frees the path, the lights, the screen effects and the line drawer. */
static inline void Race_FreeEffects() {
    AutoDrivePath_Free();
    SceneLights_Reset();
    teSingleton<clScreenEffect>::DeleteInstance();
    teSingleton<clLineManager>::DeleteInstance();
}

/* Starts the title counters of a new lap. */
static inline void Race_StartLapCounters() {
    clRankLog *stats = teSingleton<clRankLog>::GetInstance();
    if (stats != 0) {
        stats->ResetPerRound(GetDisplayBufferIndex(), g_currentLap - 1);
    }
}

/* Notes the result of this cabinet's player for the titles. */
static inline void Race_NoteResult() {
    clRankLog *stats = teSingleton<clRankLog>::GetInstance();
    if (stats != 0) {
        stats->SetRaceResult(GetDisplayBufferIndex(), g_finalRacePosition, (int)g_raceTimeRemaining);
    }
}

/* Lets go of the race's shadow light. */
static inline void Race_FreeShadowLight(HSD_LObj *&light) {
    if (light != 0) {
        HsdRef_Unref(light);
        light = 0;
    }
}

/* The player's kart is over the line: nothing hits it any more
 * (clCarObject::OnGoal) and it drives on by itself, its item roulette
 * stops, and the place and times go into the ranking table. */
static inline void Race_FinishKart(int player, const int &slot) {
    g_carObjects[player]->OnGoal();
    g_carObjects[player]->SetIsPlayer(0);
    g_itemSelects[player]->Reset(0);
    g_finalRacePosition = g_playerRenderObj->rank;
    RaceResult_StoreLatest(GetKartSlotCharId(slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
    g_raceResultCode =
        RaceResult_InsertSortedRank(GetKartSlotCharId(slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
    SetRaceResultLatestPtr(g_raceResultCode);
}

#endif /* GAME_RACEFRAME_H */
