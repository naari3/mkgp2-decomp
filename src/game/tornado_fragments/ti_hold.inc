#include "game/MathLib.h"
#include "game/Item.h"
/* The three funnel sprites orbit the hand joint until the item is launched. */
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);


extern void Mtx_TransposeToMtx44();
extern void SpriteSlot_InitNonLoop(struct SpriteSlot *self, unsigned char modelIndex);
extern void SpriteSlot_SetJointVisibilityByName(struct SpriteSlot *self, const char *name, int flag, signed char hide);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, signed char enabled);
extern void SpriteSlot_TickAnim(struct SpriteSlot *slot);

#pragma exceptions on
void TornadoItem_HoldTick(ItemObject *self)
{
    float handMtx[4][4];
    float m[4][4];
    TornadoFlightWork *sub = TORNADO_WORK(self);
    int i;
    ItemObject *shot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        for (i = 0; i < 3; i++) {
            sub->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->children[i] != 0) {
                SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x4f);
                sub->children[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->children[i]->sprite, 1);
                switch (i) {
                case 0:
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint1, JOBJ_HIDDEN, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint2, JOBJ_HIDDEN, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint3, JOBJ_HIDDEN, 1);
                    break;
                case 1:
                    /* the target really addresses slot 0 here and slot 1 in case 2 */
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint1, JOBJ_HIDDEN, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint2, JOBJ_HIDDEN, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint3, JOBJ_HIDDEN, 1);
                    break;
                case 2:
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint1, JOBJ_HIDDEN, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint2, JOBJ_HIDDEN, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint3, JOBJ_HIDDEN, 0);
                    break;
                }
                TORNADO_WORK(sub->children[i])->common.u14.angle = 0.0f;
            }
        }
        self->sprite.alpha = 0.0f;
        self->state = ITEM_STATE_ACTIVE;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->common.driver) != 0) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (sub->common.launch != 0) {
        if (sub->common.launch == 1) {
            shot = ItemObject_AllocFromPool(Tornado_FlightTick);
            if (shot != 0) {
                shot->common.aliased = sub->common.aliased;
                shot->common.aliasKind = sub->common.aliasKind;
                Mtx44_GetTranslation_RowMajor(&shot->position, KartDriver_GetJointByIdx(sub->common.driver, 12));
                Vec3_Copy(&shot->common.dir, &sub->common.dir);
                shot->common.owner = sub->common.owner;
                shot->common.driver = sub->common.driver;
                Item_InitLaunchFromKart(1.0f, 0.0f, shot, &sub->common.anchor);
            }
        }
        for (i = 0; i < 3; i++) {
            SpriteSlot_Container_Free(sub->children[i]);
            sub->children[i] = 0;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Mtx44_GetTranslation_RowMajor(&sub->common.anchor, KartDriver_GetJointByIdx(sub->common.driver, 12));
    GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 0.0f, 1.2f, self, 1);
    Mtx_TransposeToMtx44(handMtx, self->sprite.matrix);
    i = 0;
    for (; i < 3; i++) {
        if (sub->children[i] == 0) {
            continue;
        }
        switch (i) {
        case 0:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw((-0.069813155f) + TORNADO_WORK(sub->children[i])->common.u14.angle);
            break;
        case 1:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw(0.13962631f + TORNADO_WORK(sub->children[i])->common.u14.angle);
            break;
        case 2:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw(0.20943946f + TORNADO_WORK(sub->children[i])->common.u14.angle);
            break;
        }
        Matrix4_Identity(m);
        Matrix4_PreMultiplyRotY(TORNADO_WORK(sub->children[i])->common.u14.angle, m, m);
        Matrix4_Multiply(m, m, handMtx);
        DbgScene_CopyMatrix3x4Transpose(sub->children[i]->sprite.matrix, m);
        Mtx44_GetTranslation_ColMajor(&sub->children[i]->position, m);
        sub->children[i]->scale = self->scale;
        sub->children[i]->sprite.alpha = self->sprite.alpha;
        sub->children[i]->sprite.animated = self->sprite.animated;
        SpriteSlot_TickAnim(&sub->children[i]->sprite);
    }
}
#pragma exceptions reset
