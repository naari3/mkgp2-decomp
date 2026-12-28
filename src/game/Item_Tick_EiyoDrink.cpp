/* 0x801172D8..0x80117494: the energy drink (ITEM_EIYO_DRINK,
 * it_u_04_drink.dat) while held. */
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

#include "game/types/MtxTypes.h"

#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemTicks.h"
/* The unit's initialised small data (.sdata 0x806CF428..0x806CF440). */
int g_eiyoDrinkModelIndex = 0x83; /* it_u_04_drink.dat */
float g_eiyoDrinkHandHeight = 5.0f;
float g_eiyoDrinkHandYaw = 2.7925262f;
float g_eiyoDrinkHandScale = 1.0f;
float g_eiyoDrinkFxHeight = -2.0f;
float g_eiyoDrinkFxScale = 2.0f;

/* The drink in the hand with its refresh effect above it, until used. */
void Item_Tick_EiyoDrink(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    Mtx44 m;
    Vec pos;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init((unsigned char)g_eiyoDrinkModelIndex);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        w->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    Item_BuildLocalTransformFromHandJoint(g_eiyoDrinkHandHeight, g_eiyoDrinkHandYaw, g_eiyoDrinkHandScale,
                                          self, 1);
    Item_HideInFirstPerson(self, w->driver);
    if (w->fx) {
        Vec3_Set(&pos, 0.0f, g_eiyoDrinkFxHeight, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_RefreshStandby_FollowItem(w->fx, pos, self->scale * g_eiyoDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_RefreshStandby_FollowItem(w->fx, pos, self->scale * g_eiyoDrinkFxScale, 0.0f);
        }
    }
    if (w->launch) {
        if (w->fx) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        ItemObject_FreeToPool(self);
    }
}
