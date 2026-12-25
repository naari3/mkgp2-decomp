#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/types/DrawEffect.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/SpriteSlot.h"
#include "game/ItemObjectManager.h"

typedef float Mtx44[4][4];

#include "game/Mtx_TransposeToMtx44.h"
extern void Effect_BindRes25_Init(struct DrawEffect *); /* with DrawEffectCoinFx.h in place of this copy the unit does not build the same */
#include "game/DrawEffectSpawn.h"
#include "game/byvalue/Mtx44_TransformVec3.h"
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(DrawEffect *effect, Vec pos, float scale, float yaw); /* the MWCC callers' by-value view; the definition takes the address (docs/notes/port_abi.md) */
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(DrawEffect *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *effect, Vec pos, float scale, float yaw) { Effect_BuildYawPitchScaleMtx_48(effect, &pos, scale, yaw); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
/* The unit's initialised small data (.sdata 0x806CF428..0x806CF440). */
int g_eiyoDrinkSpriteClass = 131;
float g_eiyoDrinkHandHeight = 5.0f;
float g_eiyoDrinkHandYaw = 2.7925262f;
float g_eiyoDrinkHandScale = 1.0f;
float g_eiyoDrinkFxHeight = -2.0f;
float g_eiyoDrinkFxScale = 2.0f;

void Item_Tick_EiyoDrink(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec pos;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_eiyoDrinkSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(g_eiyoDrinkHandHeight, g_eiyoDrinkHandYaw, g_eiyoDrinkHandScale, self, 1);
    Item_HideDuringCoinJump(self, w->driver);
    if (w->fx) {
        GetSpawnPosition(&pos, 0.0f, g_eiyoDrinkFxHeight, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, 0.0f);
        }
    }
    if (w->launch) {
        if (w->fx) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        SpriteSlot_Container_Free(self);
    }
}
