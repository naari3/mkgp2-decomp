/* clGameBattle::Draw (0x8009DD64): the versus race's counterpart of
 * clGameSingle::Draw. Only draws once the scene is running, and draws
 * the other karts before the local one. */

#include "game/SceneFog.h"
#include "game/types/clItemBoxManager.h"
#include "game/types/clCarObject.h"
#include "game/types/clCamera.h"
#include "game/types/clGameBattle.h"
#include "game/HudPartMask.h"
#include "game/HudManager.h"
#include "game/car.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/clGameMain.h"

extern "C" {
#include "game/clGameBattle.h"
#include "game/GameIds.h"
#include "game/RaceClock.h"
#include "game/types/clDrawManager.h"
#include "game/types/clScreenEffect.h"

#include "game/clDrawManager.h"
#include "game/TransparentDraw.h"
#include "game/clGame.h"
#include "game/Scene3D.h"
#include "game/LakituStart.h"
#include "game/JyugemuFlag.h"
#include "game/JyugemuReverseFlag.h"
#include "game/LapBanner.h"
#include "game/CourseEnvironment.h"
#include "game/ThinkBoxCreate.h"
#include "game/types/AISystem.h"
#include "game/clObjCollChecker.h"
#include "game/CalcSoundDirection.h"
#include "game/DrawEffectPoolFns.h"
#include "game/CoinSystem.h"
#include "game/clItemBoxManager.h"
#include "game/TransitionEffect.h"
#include "game/ItemSelect.h"
#include "game/types/ItemSelect.h"
#include "game/ItemShowcase.h"
#include "sysdolphin/baselib/state.h"
}

static inline struct clDrawManager *DrawMan(void)
{
    if (teSingleton<clDrawManager>::ms_instance == 0) {
        return 0;
    }
    return teSingleton<clDrawManager>::ms_instance;
}

class clItemBoxManager;

#include "game/types/teSingleton.h"
class clScreenEffect;

#include "game/SceneDrawInline.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/ItemShowcase.h"

void clGameBattle::Draw()
{
    int i;
    int j;

    if (g_currentSceneState >= SYNC_RACE_RUN && g_vsSeedDelay == 0 && g_vsFirstFrameDone == 1) {
        if (scene->Ready() == 1) {
            DrawMan()->ResetBuckets();
            Scene_DrawTransparentAndFog(&scene);
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            clCamera_DebugDraw(scene);
            if (lakitu != 0) {
                Object_RenderJObjIfWithinRange(lakitu);
            }
            flag->Render();
            reverseFlag->Render();
            lapBanner->RenderIfActive();
            environment->RenderObjects_Timed();
            environment->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            ai->RenderAll(1);
            CollisionMgr_Render(collision);
            AutoDrive_DebugDraw();
            DrawEffect_TickAndCull();
            for (i = 0; i < 4; i++) {
                if (i != g_vsMyPcb && g_carObjects[i] != 0) {
                    g_carObjects[i]->Render(0);
                }
            }
            for (j = 0; j < 8; j++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(j);
                if (kart != 0) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            g_carObjects[g_vsMyPcb]->Render(0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(teSingleton<clItemBoxManager>::GetInstance());
            clDrawMan_EndFrame_NoOp(DrawMan());
            DrawMan()->Dispatch();
            environment->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FLASH);
            if (IsRaceStarted() == 1) {
                hud->DrawMasked(g_hudPartMask0);
            }
            hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_currentLap < g_totalLaps + 1) {
                g_itemSelects[g_vsMyPcb]->DrawUIHelperIfActive();
            }
            hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15);
            hud->DrawMasked(g_hudPartMask12);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
            scene->Render();
        }
        hud->DrawMasked(g_hudPartMask16);
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
        if (finalObject != 0) {
            finalObject->Draw();
        }
        HSD_StateInvalidate(0x7F);
    }
}
