#include "game/types/clYTaskManager.h"
#include "game/types/clItemBoxManager.h"
extern "C" {
#include "game/HudPartMask.h"
#include "game/types/clCarObject.h"
#include "game/HudManager.h"
/* BtMode_RenderFrame (0x800A28D4): battle-mode counterpart of
 * RaceScene_RenderFrame. Draws the scene while battle mode is active: the
 * player kart (and the rival kart once the race starts), course objects,
 * effects and the HUD layers, then flushes the HUD and GX state. */
} /* extern "C" */
#include "game/SceneFog.h"

#include "game/types/clCamera.h"
#include "game/types/clGameTimeAttack.h"
#include "game/ItemSelectChildSprite.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/clGameMain.h"

#include "game/types/ISESlot.h"
#include "game/types/ItemObject.h"

extern "C" {
#include "game/TaMode_FrameUpdate.h"
#include "game/singleton/DrawManager.h"
#include "game/singleton/ScreenEffect.h"

#include "game/clDrawManager.h"
#include "game/TransparentDraw.h"
#include "game/clGame.h"
#include "game/car.h"
#include "game/Scene3D.h"
#include "game/LakituStart.h"
#include "game/JyugemuFlag.h"
#include "game/JyugemuReverseFlag.h"
#include "game/LapBanner.h"
#include "game/CourseEnvironment.h"
#include "game/CalcSoundDirection.h"
#include "game/DrawEffectPoolFns.h"
#include "game/CoinSystem.h"
#include "game/clItemBoxManager.h"
#include "game/TransitionEffect.h"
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

extern "C" void BtMode_RenderFrame(clGameTimeAttack *self)
{
    int i;

    if (g_taFirstFrameDone == 1) {
        if (self->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(DrawMan());
            Scene_DrawTransparentAndFog(&self->scene);
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            g_carObjects[0]->Render(0);
            if (g_taGhostCar != 0) {
                if (!IsRaceStarted()) {
                    /* the ghost's held item stays hidden until the start */
                    ItemObject *item = KartItem_GetCurrentISESlot(g_taGhostCar->GetDriver())->item;
                    if (item != 0) {
                        item->sprite.animated = 0;
                    }
                }
                g_taGhostCar->Render(0);
            }
            clCamera_DebugDraw(self->scene);
            Object_RenderJObjIfWithinRange(self->lakitu);
            self->jyugemuFlag->Render();
            self->jyugemuReverse->Render();
            LapBannerScene_RenderIfActive(self->lapBanner);
            self->environment->RenderObjects_Timed();
            self->environment->RenderSubsystemPass2_Timed();
            AutoDrive_DebugDraw();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(ItemBoxManager_Get());
            clDrawMan_EndFrame_NoOp(DrawMan());
            clDrawMan_Buckets_Dispatch(DrawMan());
            self->environment->RenderSubsystemPass4_Timed();
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_QUAD);
            self->hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_taSound != 0) {
                g_taSound->Draw();
            }
            self->hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15 | g_hudPartMask16);
            for (i = 0; i < 8; i++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(i);
                if (kart != 0) {
                    KartItem_UpdateHomingMarker(kart);
                    KartItem_DrawHomingMarker(kart);
                }
            }
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_IRIS);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_SHAKE);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_ROULETTE);
            self->scene->Render();
        }
        ((HudManager *)self->hud)->DrawAll();
        HSD_StateInvalidate(0x7F);
    }
}
