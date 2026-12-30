/* 0x8011BE4C..0x8011C008: the mame drink (ITEM_MAME_DRINK,
 * it_v_04_mamedrink.dat) while held. */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/types/DrawEffect.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectFollowFx.h"
#include "game/ItemTicks.h"
#include "game/GameIds.h"
#include "game/DrawEffectFreeInline.h"
/* The unit's initialised small data (.sdata 0x806CF440..0x806CF458). */
int g_mameDrinkModelIndex = ITEMMODEL_IT_V_04_MAMEDRINK;
float g_mameDrinkHandYaw = DEG_TO_RAD(160.0f);
float g_mameDrinkHandScale = 0.8f;
float g_mameDrinkFxHeight = 2.0f;
float g_mameDrinkFxScale = 2.0f;
float g_mameDrinkHandHeight; /* .sbss: never set, so 0 */

/* The drink in the hand with its refresh effect above it, until used. */
void Item_Tick_MameDrink(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_mameDrinkModelIndex);
        self->ShowTransparent();
        work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    self->HoldOnHandJoint(work->driver, g_mameDrinkHandHeight, g_mameDrinkHandYaw, g_mameDrinkHandScale);
    if (work->fx) {
        float m[4][4];
        Vec pos;
        Vec3_Set(&pos, 0.0f, g_mameDrinkFxHeight, 0.0f);
        self->GetMatrix44(m);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            work->fx->RefreshStandby_FollowItem(pos, self->scale * g_mameDrinkFxScale, self->sprite.alpha);
        } else {
            work->fx->RefreshStandby_FollowItem(pos, self->scale * g_mameDrinkFxScale, 0.0f);
        }
    }
    if (work->launch) {
        DrawEffect_FinishAndClear(&work->fx);
        self->FreeToPool();
    }
}
