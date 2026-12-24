/* RaceScene_RenderFrame (0x8009DD64): VS-mode counterpart of
 * RaceScene_RenderPass. Only draws once the scene is running, and draws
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
extern int g_vsSeedDelay;
extern unsigned char g_vsFirstFrameDone;
extern int g_vsMyPcb;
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
void Jyugemu_ReverseFlag_Render(void *p);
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
void HSD_StateInvalidate(int mask);
}

static inline struct clDrawManager *DrawMan(void)
{
    if (g_drawManager == 0) {
        return 0;
    }
    return g_drawManager;
}

static inline clItemBoxManager *ItemBoxMgr(void)
{
    if (g_itemBoxManager == 0) {
        return 0;
    }
    return g_itemBoxManager;
}

static inline struct clScreenEffect *Transition(void)
{
    if (g_screenEffect == 0) {
        return 0;
    }
    return g_screenEffect;
}

extern "C" void RaceScene_RenderFrame(clGameBattle *self)
{
    int i;
    int j;

    if (g_currentSceneState >= 0x2C && g_vsSeedDelay == 0 && g_vsFirstFrameDone == 1) {
        if (self->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(DrawMan());
            TransparentDraw_SortAndDispatch();
            self->scene->DebugFlush();
            SceneFog_Apply();
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            clCamera_DebugDraw(self->scene);
            if (self->lakitu != 0) {
                Object_RenderJObjIfWithinRange(self->lakitu);
            }
            Jyugemu_Flag_Render(self->flag);
            Jyugemu_ReverseFlag_Render(self->reverseFlag);
            LapBannerScene_RenderIfActive(self->lapBanner);
            self->environment->RenderObjects_Timed();
            self->environment->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            AISystem_RenderAll(self->ai, 1);
            CollisionMgr_Render(self->collision);
            SoundDirection_DebugDraw();
            DrawEffect_TickAndCull();
            for (i = 0; i < 4; i++) {
                if (i != g_vsMyPcb && g_carObjects[i] != 0) {
                    g_carObjects[i]->Render(0);
                }
            }
            for (j = 0; j < 8; j++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(j);
                if (kart != 0) {
                    KartItem_TriggerStateAction(kart);
                    KartItem_IsAtStartSlot(kart);
                }
            }
            g_carObjects[g_vsMyPcb]->Render(0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(ItemBoxMgr());
            clDrawMan_EndFrame_NoOp(DrawMan());
            clDrawMan_Buckets_Dispatch(DrawMan());
            self->environment->RenderSubsystemPass4_Timed();
            TransitionEffect_RenderPass(Transition(), 5);
            TransitionEffect_RenderPass(Transition(), 3);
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
            TransitionEffect_RenderPass(Transition(), 2);
            TransitionEffect_RenderPass(Transition(), 4);
            TransitionEffect_RenderPass(Transition(), 6);
            self->scene->Render();
        }
        self->hud->DrawMasked(g_hudPartMask16);
        TransitionEffect_RenderPass(Transition(), 1);
        if (self->finalObject != 0) {
            ItemShowcase_Draw(self->finalObject);
        }
        HSD_StateInvalidate(0x7F);
    }
}
