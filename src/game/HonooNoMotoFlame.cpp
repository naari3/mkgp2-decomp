/* HonooNoMotoFlame_Update (0x800F38F8): the flame of the fire breath
 * (ITEM_HONOO_NO_MOTO_HIT, spawned by ISESlot::FrameUpdate) riding on the
 * kart's joint 16. It grows over 20 frames, drives a bound ring effect
 * and pushes hits to drivers within its radius until its timer expires. */
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/DrawEffectFreeInline.h"
#include "game/types/DrawEffect.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectItemFx.h"
#include "game/ItemStateInline.h"
#include "game/ItemTicks.h"

/* The flame of the fire source: grows out from the kart's joint 16 to 75
 * ahead over 20 frames, burns every kart it reaches, and keeps its flame
 * effect on it, for up to 1800 frames or until let go. */
void HonooNoMotoFlame_Update(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.modelIndex = 0x9B; /* no_model */
        w->u14.t = 0.0f;
        w->timers[0] = 1800;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_Cb_FlameTip_Init);
        if (w->fx != 0) {
            w->fx->work.driver = w->driver;
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE: {
        float m[4][4];
        float m34[3][4];

        Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(w->driver, KARTJOINT_FIRE));
        Matrix4_Copy(w->mtx, m);
        w->u14.t += 0.05f;
        if (1.0f < w->u14.t) {
            w->u14.t = 1.0f;
        }
        self->scale = 5.0f * (4.0f * (9.0f * w->u14.t));
        Vec3_Set(&self->position, 0.0f, 0.0f, 75.0f);
        Vec3_Scale(w->u14.t, &self->position, &self->position);
        Mtx44_TransformVec3(&self->position, w->mtx, self->position);
        Mtx44_GetTranslation_ColMajor(&w->anchor, w->mtx);
        Mtx_TransposeFromMtx44(m34, w->mtx);
        DrawEffect_FlameTip_FollowItem(w->fx, m34);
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
        ItemObject_FreeToPool(self);
        return;
    }
    DrawEffect_TickTimers(w->timers);
}
