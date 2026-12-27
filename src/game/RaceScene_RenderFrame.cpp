/* RaceScene_RenderFrame (0x8009DD64): VS-mode counterpart of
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
/* .sbss 0x806D1348 and 0x806D1344, which no unit defines yet (docs/open_work.md) */
extern int g_totalLaps;
extern int g_currentLap;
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
    if (g_drawManager == 0) {
        return 0;
    }
    return g_drawManager;
}

#include "game/singleton/ItemBoxManager.h"

#include "game/singleton/ScreenEffect.h"

#include "game/SceneDrawInline.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/ItemShowcase.h"

extern "C" void RaceScene_RenderFrame(clGameBattle *self)
{
    int i;
    int j;

    if (g_currentSceneState >= SYNC_RACE_RUN && g_vsSeedDelay == 0 && g_vsFirstFrameDone == 1) {
        if (self->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(DrawMan());
            Scene_DrawTransparentAndFog(&self->scene);
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            clCamera_DebugDraw(self->scene);
            if (self->lakitu != 0) {
                Object_RenderJObjIfWithinRange(self->lakitu);
            }
            self->flag->Render();
            self->reverseFlag->Render();
            LapBannerScene_RenderIfActive(self->lapBanner);
            self->environment->RenderObjects_Timed();
            self->environment->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            AISystem_RenderAll(self->ai, 1);
            CollisionMgr_Render(self->collision);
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
                    KartItem_UpdateHomingMarker(kart);
                    KartItem_DrawHomingMarker(kart);
                }
            }
            g_carObjects[g_vsMyPcb]->Render(0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(ItemBoxManager_Get());
            clDrawMan_EndFrame_NoOp(DrawMan());
            clDrawMan_Buckets_Dispatch(DrawMan());
            self->environment->RenderSubsystemPass4_Timed();
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_QUAD);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_FLASH);
            if (IsRaceStarted() == 1) {
                self->hud->DrawMasked(g_hudPartMask0);
            }
            self->hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_currentLap < g_totalLaps + 1) {
                g_itemSelects[g_vsMyPcb]->DrawUIHelperIfActive();
            }
            self->hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15);
            self->hud->DrawMasked(g_hudPartMask12);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_IRIS);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_SHAKE);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_ROULETTE);
            self->scene->Render();
        }
        self->hud->DrawMasked(g_hudPartMask16);
        TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_FADE);
        if (self->finalObject != 0) {
            self->finalObject->Draw();
        }
        HSD_StateInvalidate(0x7F);
    }
}
