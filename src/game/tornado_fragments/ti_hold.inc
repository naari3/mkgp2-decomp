/* The three funnel sprites orbit the hand joint until the item is launched. */
extern void DbgScene_CopyMatrix3x4Transpose();

extern void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, void *, int);
extern void ItemObject_DecrementCategoryBudget();
extern void Item_InitLaunchFromKart(float, float, void *, void *);

extern void Matrix4_Identity();
extern void Matrix4_Multiply();
extern void Matrix4_PreMultiplyRotY(float, void *, void *);
extern void Mtx44_GetTranslation_ColMajor();
extern void Mtx_TransposeToMtx44();
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetJointVisibilityByName();
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed();
extern void SpriteSlot_TickAnim();

extern const float lbl_806D6260;
extern const float lbl_806D6264;
extern const float lbl_806D62AC;
extern const float lbl_806D62B0;
extern const float lbl_806D62B4;
extern const float lbl_806D62B8;


#pragma exceptions on
#pragma use_lmw_stmw on
void TornadoItem_HoldTick(ItemObject *self)
{
    float handMtx[16];
    float m[16];
    TornadoFlightWork *sub = TORNADO_WORK(self);
    int i;
    ItemObject *shot;

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            sub->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->children[i] != 0) {
                SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x4f);
                sub->children[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->children[i]->sprite, 1);
                switch (i) {
                case 0:
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint1, 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint2, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[i]->sprite, tornadoHeldJoint3, 0x10, 1);
                    break;
                case 1:
                    /* the target really addresses slot 0 here and slot 1 in case 2 */
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint1, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint2, 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[0]->sprite, tornadoHeldJoint3, 0x10, 1);
                    break;
                case 2:
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint1, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint2, 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(&sub->children[1]->sprite, tornadoHeldJoint3, 0x10, 0);
                    break;
                }
                TORNADO_WORK(sub->children[i])->common.u14.angle = lbl_806D6264;
            }
        }
        self->sprite.alpha = lbl_806D6264;
        self->state = 1;
        break;
    case 1:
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
                Mtx44_GetTranslation_RowMajor(&shot->position.x, KartDriver_GetJointByIdx(sub->common.driver, 12));
                Vec3_Copy(&shot->common.dir.x, &sub->common.dir.x);
                shot->common.owner = sub->common.owner;
                shot->common.driver = sub->common.driver;
                Item_InitLaunchFromKart(lbl_806D6260, lbl_806D6264, shot, &sub->common.anchor);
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

    Mtx44_GetTranslation_RowMajor(&sub->common.anchor.x, KartDriver_GetJointByIdx(sub->common.driver, 12));
    GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6264, lbl_806D6264, lbl_806D62AC, self, 1);
    Mtx_TransposeToMtx44(handMtx, self->sprite.matrix);
    i = 0;
    for (; i < 3; i++) {
        if (sub->children[i] == 0) {
            continue;
        }
        switch (i) {
        case 0:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw(lbl_806D62B0 + TORNADO_WORK(sub->children[i])->common.u14.angle);
            break;
        case 1:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw(lbl_806D62B4 + TORNADO_WORK(sub->children[i])->common.u14.angle);
            break;
        case 2:
            TORNADO_WORK(sub->children[i])->common.u14.angle = BuildOrientationFromYaw(lbl_806D62B8 + TORNADO_WORK(sub->children[i])->common.u14.angle);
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
#pragma use_lmw_stmw reset
#pragma exceptions reset
