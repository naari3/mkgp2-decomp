/* RaceScene_RenderFrame (0x8009DD64): VS-mode counterpart of
 * RaceScene_RenderPass. Only draws once the scene is running, and draws
 * the other karts before the local one. */

#include "game/types/SceneCamera.h"

struct VsScene {
    void *vtable;
    void *object;          /* 0x04 */
    void *jyugemuFlag;     /* 0x08 */
    void *jyugemuReverse;  /* 0x0C */
    void *lapBanner;       /* 0x10 */
    void *environment;     /* 0x14 */
    SceneCamera *camera;   /* 0x18 */
    void *pad1C[2];
    void *hud;             /* 0x24 */
    void *pad28;
    void *hud2C;           /* 0x2C */
    void *hud30;           /* 0x30 */
    void *overlay;         /* 0x34 */
};

extern "C" {
extern int g_currentSceneState;
extern int g_vsSeedDelay;
extern unsigned char g_vsFirstFrameDone;
extern int g_vsMyPcb;
extern int g_cupId;
extern int g_totalLaps;
extern int g_currentLap;
extern void *g_carObjects[];
extern void *g_itemSelects[];
extern void *g_drawManager;
extern void *g_itemBoxManager;
extern void *g_screenEffect;
extern unsigned int lbl_806DC178;
extern unsigned int lbl_806DC17C;
extern unsigned int lbl_806DC180;
extern unsigned int lbl_806DC184;
extern unsigned int lbl_806DC188;
extern unsigned int lbl_806DC18C;
extern unsigned int lbl_806DC190;
extern unsigned int lbl_806DC194;
extern unsigned int lbl_806DC198;
extern unsigned int lbl_806DC19C;
extern unsigned int lbl_806DC1A0;
extern unsigned int lbl_806DC1A4;
extern unsigned int lbl_806DC1A8;
extern unsigned int lbl_806DC1AC;
extern unsigned int lbl_806DC1B0;
extern unsigned int lbl_806DC1B4;
extern unsigned int lbl_806DC1B8;

void clDrawMan_Buckets_Reset(void *mgr);
void TransparentDraw_SortAndDispatch(void);
void CObj_DebugVizPathFlush(SceneCamera *cam);
void SceneFog_Apply(void);
void IsTimerModeEnabled(void);
void Stub_NoOp_80030aec(SceneCamera *cam);
void Object_RenderJObjIfWithinRange(void *obj);
void Jyugemu_Flag_Render(void *p);
void Jyugemu_ReverseFlag_Render(void *p);
void LapBannerScene_RenderIfActive(void *p);
void CourseEnvironment_RenderObjects_Timed(void *p);
void Subsystem36c_DispatchPass2_Timed(void *p);
void Subsystem36c_DispatchPass4_Timed(void *p);
void AISystem_RenderAll(void *p, int flag);
void CollisionMgr_Render(void *p);
void NoopRenderHook_Pending_80064d28(void);
void ItemObjectManager_Render(void);
void DrawEffect_TickAndCull(void);
void *GetKartSlotKartVariant(int slot);
void KartItem_TriggerStateAction(void *kart);
void KartItem_IsAtStartSlot(void *kart);
void KartItem_RenderPipelinedWithEffects(void *car, int flag);
void CoinRows_DrawTimed(void);
void clItemBoxManager_Draw(void *mgr);
void clDrawMan_EndFrame_NoOp(void *mgr);
void clDrawMan_Buckets_Dispatch(void *mgr);
void TransitionEffect_RenderPass(void *fx, int pass);
unsigned char IsRaceStarted(void);
void HudManager_DrawMasked(void *hud, unsigned int layers);
void ItemSelect_DrawUIHelperIfActive(void *sel);
void ItemShowcase_Draw(void *p);
void HSD_StateInvalidate(int mask);
}

static inline void *DrawMan(void)
{
    if (g_drawManager == 0) {
        return 0;
    }
    return g_drawManager;
}

static inline void *ItemBoxMgr(void)
{
    if (g_itemBoxManager == 0) {
        return 0;
    }
    return g_itemBoxManager;
}

static inline void *Transition(void)
{
    if (g_screenEffect == 0) {
        return 0;
    }
    return g_screenEffect;
}

extern "C" void RaceScene_RenderFrame(VsScene *self)
{
    int i;
    int j;

    if (g_currentSceneState >= 0x2C && g_vsSeedDelay == 0 && g_vsFirstFrameDone == 1) {
        if (self->camera->Begin() == 1) {
            clDrawMan_Buckets_Reset(DrawMan());
            TransparentDraw_SortAndDispatch();
            CObj_DebugVizPathFlush(self->camera);
            SceneFog_Apply();
            if (g_cupId == 0) {
                IsTimerModeEnabled();
            }
            Stub_NoOp_80030aec(self->camera);
            if (self->object != 0) {
                Object_RenderJObjIfWithinRange(self->object);
            }
            Jyugemu_Flag_Render(self->jyugemuFlag);
            Jyugemu_ReverseFlag_Render(self->jyugemuReverse);
            LapBannerScene_RenderIfActive(self->lapBanner);
            CourseEnvironment_RenderObjects_Timed(self->environment);
            Subsystem36c_DispatchPass2_Timed(self->environment);
            ItemObjectManager_Render();
            AISystem_RenderAll(self->hud2C, 1);
            CollisionMgr_Render(self->hud30);
            NoopRenderHook_Pending_80064d28();
            DrawEffect_TickAndCull();
            for (i = 0; i < 4; i++) {
                if (i != g_vsMyPcb && g_carObjects[i] != 0) {
                    KartItem_RenderPipelinedWithEffects(g_carObjects[i], 0);
                }
            }
            for (j = 0; j < 8; j++) {
                void *kart = GetKartSlotKartVariant(j);
                if (kart != 0) {
                    KartItem_TriggerStateAction(kart);
                    KartItem_IsAtStartSlot(kart);
                }
            }
            KartItem_RenderPipelinedWithEffects(g_carObjects[g_vsMyPcb], 0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(ItemBoxMgr());
            clDrawMan_EndFrame_NoOp(DrawMan());
            clDrawMan_Buckets_Dispatch(DrawMan());
            Subsystem36c_DispatchPass4_Timed(self->environment);
            TransitionEffect_RenderPass(Transition(), 5);
            TransitionEffect_RenderPass(Transition(), 3);
            if (IsRaceStarted() == 1) {
                HudManager_DrawMasked(self->hud, lbl_806DC178);
            }
            HudManager_DrawMasked(self->hud, lbl_806DC190 | lbl_806DC188 | lbl_806DC18C | lbl_806DC184 | lbl_806DC198 | lbl_806DC19C);
            if (g_currentLap < g_totalLaps + 1) {
                ItemSelect_DrawUIHelperIfActive(g_itemSelects[g_vsMyPcb]);
            }
            HudManager_DrawMasked(self->hud, lbl_806DC180 | lbl_806DC17C | lbl_806DC1A0 | lbl_806DC1A4 | lbl_806DC1AC |
                                       lbl_806DC194 | lbl_806DC1B0 | lbl_806DC1B4);
            HudManager_DrawMasked(self->hud, lbl_806DC1A8);
            TransitionEffect_RenderPass(Transition(), 2);
            TransitionEffect_RenderPass(Transition(), 4);
            TransitionEffect_RenderPass(Transition(), 6);
            self->camera->End();
        }
        HudManager_DrawMasked(self->hud, lbl_806DC1B8);
        TransitionEffect_RenderPass(Transition(), 1);
        if (self->overlay != 0) {
            ItemShowcase_Draw(self->overlay);
        }
        HSD_StateInvalidate(0x7F);
    }
}
