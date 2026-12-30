/* 0x801172D8..0x80117494: the energy drink (ITEM_EIYO_DRINK,
 * it_u_04_drink.dat) while held. */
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

#include <dolphin/mtx.h>

#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemTicks.h"
#include "game/GameIds.h"
#include "game/DrawEffectFreeInline.h"
/* The unit's initialised small data (.sdata 0x806CF428..0x806CF440). */
int g_eiyoDrinkModelIndex = ITEMMODEL_IT_U_04_DRINK;
float g_eiyoDrinkHandHeight = 5.0f;
float g_eiyoDrinkHandYaw = DEG_TO_RAD(160.0f);
float g_eiyoDrinkHandScale = 1.0f;
float g_eiyoDrinkFxHeight = -2.0f;
float g_eiyoDrinkFxScale = 2.0f;

/* The drink in the hand with its refresh effect above it, until used. */
void Item_Tick_EiyoDrink(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_eiyoDrinkModelIndex);
        self->ShowTransparent();
        work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    self->HoldOnHandJoint(work->driver, g_eiyoDrinkHandHeight, g_eiyoDrinkHandYaw, g_eiyoDrinkHandScale);
    if (work->fx) {
        Mtx44 m;
        Vec pos;
        Vec3_Set(&pos, 0.0f, g_eiyoDrinkFxHeight, 0.0f);
        self->GetMatrix44(m);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            work->fx->RefreshStandby_FollowItem(pos, self->scale * g_eiyoDrinkFxScale, self->sprite.alpha);
        } else {
            work->fx->RefreshStandby_FollowItem(pos, self->scale * g_eiyoDrinkFxScale, 0.0f);
        }
    }
    if (work->launch) {
        DrawEffect_FinishAndClear(&work->fx);
        self->FreeToPool();
    }
}
