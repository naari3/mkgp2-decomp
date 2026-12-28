/* 0x8011BE4C..0x8011C008: the mame drink (ITEM_MAME_DRINK,
 * it_v_04_mamedrink.dat) while held. */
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
/* The unit's initialised small data (.sdata 0x806CF440..0x806CF458). */
int g_mameDrinkModelIndex = 0x88; /* it_v_04_mamedrink.dat */
float g_mameDrinkHandYaw = 2.7925262f;
float g_mameDrinkHandScale = 0.8f;
float g_mameDrinkFxHeight = 2.0f;
float g_mameDrinkFxScale = 2.0f;
float g_mameDrinkHandHeight;

/* The drink in the hand with its refresh effect above it, until used. */
void Item_Tick_MameDrink(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    float m[4][4];
    Vec pos;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init((unsigned char)g_mameDrinkModelIndex);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        w->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    Item_BuildLocalTransformFromHandJoint(g_mameDrinkHandHeight, g_mameDrinkHandYaw, g_mameDrinkHandScale,
                                          self, 1);
    Item_HideInFirstPerson(self, w->driver);
    if (w->fx) {
        Vec3_Set(&pos, 0.0f, g_mameDrinkFxHeight, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_RefreshStandby_FollowItem(w->fx, pos, self->scale * g_mameDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_RefreshStandby_FollowItem(w->fx, pos, self->scale * g_mameDrinkFxScale, 0.0f);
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
