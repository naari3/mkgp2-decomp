#include "game/types/clYTaskManager.h"
#include "game/types/clItemBoxManager.h"
extern "C" {
#include "game/HudPartMask.h"
#include "game/types/clCarObject.h"
#include "game/HudManager.h"
/* clGameTimeAttack::Draw (0x800A28D4): the time attack's counterpart of
 * clGameBattle::Draw (RaceScene_RenderFrame.cpp). Draws the player's kart,
 * the ghost (without its held item until the start), course objects,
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
#include "game/types/teSingleton.h"
class clDrawManager;
class clScreenEffect;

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
    if (teSingleton<clDrawManager>::ms_instance == 0) {
        return 0;
    }
    return teSingleton<clDrawManager>::ms_instance;
}

class clItemBoxManager;


#include "game/SceneDrawInline.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"

void clGameTimeAttack::Draw()
{
    int i;

    if (g_taFirstFrameDone == 1) {
        if (scene->Ready() == 1) {
            DrawMan()->ResetBuckets();
            Scene_DrawTransparentAndFog(&scene);
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            g_carObjects[0]->Render(0);
            if (g_taGhostCar != 0) {
                if (!IsRaceStarted()) {
                    /* the ghost's held item stays hidden until the start */
                    ItemObject *item = g_taGhostCar->GetDriver()->GetCurrentISESlot()->item;
                    if (item != 0) {
                        item->sprite.animated = 0;
                    }
                }
                g_taGhostCar->Render(0);
            }
            clCamera_DebugDraw(scene);
            Object_RenderJObjIfWithinRange(lakitu);
            jyugemuFlag->Render();
            jyugemuReverse->Render();
            lapBanner->RenderIfActive();
            environment->RenderObjects_Timed();
            environment->RenderSubsystemPass2_Timed();
            AutoDrive_DebugDraw();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(teSingleton<clItemBoxManager>::GetInstance());
            clDrawMan_EndFrame_NoOp(DrawMan());
            DrawMan()->Dispatch();
            environment->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
            hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_taSound != 0) {
                g_taSound->Draw();
            }
            hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15 | g_hudPartMask16);
            for (i = 0; i < 8; i++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(i);
                if (kart != 0) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
            scene->Render();
        }
        ((HudManager *)hud)->DrawAll();
        HSD_StateInvalidate(0x7F);
    }
}
