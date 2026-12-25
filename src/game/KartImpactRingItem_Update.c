/* KartImpactRingItem_Update (0x800F38F8): impact-ring item that rides on
 * the kart's joint 16. It grows over 20 frames, drives a bound ring effect
 * and pushes hits to drivers within its radius until its timer expires. */
#include "game/types/ItemObject.h"
#include "game/DrawEffectFreeInline.h"
#include "game/types/DrawEffect.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"

extern void DrawEffect_Cb_KartVfx4B_StubInit(struct DrawEffect *);
#include "game/byvalue/Mtx44_TransformVec3.h"
#include "game/ItemStateInline.h"
extern void DrawEffect_KartImpactRing_SpawnFromVfx(DrawEffect *self, float m[3][4]);

void KartImpactRingItem_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.cls = 0x9B;
        w->u14.t = 0.0f;
        w->timers[0] = 1800;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx4B_StubInit);
        if (w->fx != 0) {
            w->fx->driver = w->driver;
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE: {
        float m[4][4];
        float m34[3][4];

        Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(w->driver, 0x10));
        Matrix4_Copy(w->mtx, m);
        w->u14.t += 0.05f;
        if (1.0f < w->u14.t) {
            w->u14.t = 1.0f;
        }
        self->scale = 5.0f * (4.0f * (9.0f * w->u14.t));
        GetSpawnPosition(&self->position, 0.0f, 0.0f, 75.0f);
        Vec3_Scale(w->u14.t, &self->position, &self->position);
        Mtx44_TransformVec3(&self->position, w->mtx, self->position);
        Mtx44_GetTranslation_ColMajor(&w->anchor, w->mtx);
        DbgScene_CopyMatrix3x4Transpose(m34, w->mtx);
        DrawEffect_KartImpactRing_SpawnFromVfx(w->fx, m34);
        Item_PropagateHitToDriversInRadius(self, w->driver);
        if (w->launch) {
            w->timers[0] = 0;
        }
        if (w->timers[0] == 0) {
            Item_SetState(self, ITEM_STATE_DONE);
        }
        break;
    }
    case ITEM_STATE_DONE:
        DrawEffect_FreeAndClear(&w->fx);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (w->timers[0] != 0) w->timers[0]--;
    if (w->timers[1] != 0) w->timers[1]--;
    if (w->timers[2] != 0) w->timers[2]--;
    if (w->timers[3] != 0) w->timers[3]--;
}
