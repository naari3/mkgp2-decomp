/* The three funnel sprites orbit the hand joint until the item is launched. */
extern void DbgScene_CopyMatrix3x4Transpose();

extern void GabyouItem_BuildLocalTransformFromHandJoint(void *, int, float, float, float);
extern char *ItemObject_AllocFromPool();
extern void ItemObject_DecrementCategoryBudget();
extern void Item_InitLaunchFromKart(void *, void *, float, float);

extern void Matrix4_Identity();
extern void Matrix4_Multiply();
extern void Matrix4_PreMultiplyRotY(void *, void *, float);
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

/* The original addresses these three joint names from the start of the
 * rodata pool. The host object contains the names in its own array. */
#ifdef __MWERKS__
extern const unsigned int TornadoItem_HoldTick_rodata_8032FA78[];
typedef unsigned long TornadoNamePool;
#define TORNADO_NAME_BASE ((unsigned long)TornadoItem_HoldTick_rodata_8032FA78)
#define TORNADO_JOINT_NAME(base, index) ((const char *)((base) + 0x42c + (index) * 0x24))
#else
typedef const char *TornadoNamePool;
#define TORNADO_NAME_BASE ((const char *)Tornado_FlightTick_rodata_8032FE8C)
#define TORNADO_JOINT_NAME(base, index) ((base) + 0x18 + (index) * 0x24)
#endif

#pragma exceptions on
#pragma use_lmw_stmw on
void TornadoItem_HoldTick(char *self)
{
    float handMtx[16];
    float m[16];
    TornadoNamePool names = TORNADO_NAME_BASE;
    char *slot;
    char *sub = self + 0xec;
    int i;
    char *shot;

    switch (TI_S8(self, 0xc8)) {
    case 0:
        slot = sub;
        for (i = 0; i < 3; i++, slot += sizeof(char *)) {
            TI_PTR(slot, 0x5c) = ItemObject_AllocFromPool(fn_800D748C);
            if (TI_PTR(slot, 0x5c) != 0) {
                SpriteSlot_InitNonLoop(TI_PTR(slot, 0x5c) + 0x14, 0x4f);
                TI_U8(TI_PTR(slot, 0x5c), 0x14) = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(TI_PTR(slot, 0x5c) + 0x14, 1);
                switch (i) {
                case 0:
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(slot, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 0), 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(slot, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 1), 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(slot, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 2), 0x10, 1);
                    break;
                case 1:
                    /* the target really addresses slot 0 here and slot 1 in case 2 */
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 0), 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 1), 0x10, 0);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c) + 0x14, TORNADO_JOINT_NAME(names, 2), 0x10, 1);
                    break;
                case 2:
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c + sizeof(char *)) + 0x14, TORNADO_JOINT_NAME(names, 0), 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c + sizeof(char *)) + 0x14, TORNADO_JOINT_NAME(names, 1), 0x10, 1);
                    SpriteSlot_SetJointVisibilityByName(TI_PTR(sub, 0x5c + sizeof(char *)) + 0x14, TORNADO_JOINT_NAME(names, 2), 0x10, 0);
                    break;
                }
                TI_F32(TI_PTR(slot, 0x5c), 0x100) = lbl_806D6264;
            }
        }
        TI_F32(self, 0x2c) = lbl_806D6264;
        TI_U8(self, 0xc8) = 1;
        break;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(TI_PTR(sub, 0x98)) != 0) {
        TI_U8(self, 0x28) = 0;
    } else {
        TI_U8(self, 0x28) = 1;
    }

    if (TI_S8(sub, 0xa0) != 0) {
        if (TI_S8(sub, 0xa0) == 1) {
            shot = ItemObject_AllocFromPool(Tornado_FlightTick);
            if (shot != 0) {
                TI_U8(shot, 0x1dc) = TI_U8(sub, 0xf0);
                TI_U32(shot, 0x1e0) = TI_U32(sub, 0xf4);
                Mtx44_GetTranslation_RowMajor((float *)(shot + 0xa0), KartDriver_GetJointByIdx(TI_PTR(sub, 0x98), 12));
                Vec3_Copy((float *)(shot + 0x190), (float *)(sub + 0xa4));
                TI_U32(shot, 0x180) = TI_U32(sub, 0x94);
                TI_PTR(shot, 0x184) = TI_PTR(sub, 0x98);
                Item_InitLaunchFromKart(shot, sub + 0x34, lbl_806D6260, lbl_806D6264);
            }
        }
        for (i = 0; i < 3; i++, sub += sizeof(char *)) {
            SpriteSlot_Container_Free(TI_PTR(sub, 0x5c));
            TI_PTR(sub, 0x5c) = 0;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Mtx44_GetTranslation_RowMajor((float *)(sub + 0x34), KartDriver_GetJointByIdx(TI_PTR(sub, 0x98), 12));
    GabyouItem_BuildLocalTransformFromHandJoint(self, 1, lbl_806D6264, lbl_806D6264, lbl_806D62AC);
    Mtx_TransposeToMtx44(handMtx, self + 0x48);
    i = 0;
    slot = sub;
    for (; i < 3; i++, slot += sizeof(char *)) {
        if (TI_PTR(slot, 0x5c) == 0) {
            continue;
        }
        switch (i) {
        case 0:
            TI_F32(TI_PTR(slot, 0x5c), 0x100) = BuildOrientationFromYaw(lbl_806D62B0 + TI_F32(TI_PTR(slot, 0x5c), 0x100));
            break;
        case 1:
            TI_F32(TI_PTR(slot, 0x5c), 0x100) = BuildOrientationFromYaw(lbl_806D62B4 + TI_F32(TI_PTR(slot, 0x5c), 0x100));
            break;
        case 2:
            TI_F32(TI_PTR(slot, 0x5c), 0x100) = BuildOrientationFromYaw(lbl_806D62B8 + TI_F32(TI_PTR(slot, 0x5c), 0x100));
            break;
        }
        Matrix4_Identity(m);
        Matrix4_PreMultiplyRotY(m, m, TI_F32(TI_PTR(slot, 0x5c), 0x100));
        Matrix4_Multiply(m, m, handMtx);
        DbgScene_CopyMatrix3x4Transpose(TI_PTR(slot, 0x5c) + 0x48, m);
        Mtx44_GetTranslation_ColMajor(TI_PTR(slot, 0x5c) + 0xa0, m);
        TI_F32(TI_PTR(slot, 0x5c), 0xc4) = TI_F32(self, 0xc4);
        TI_F32(TI_PTR(slot, 0x5c), 0x2c) = TI_F32(self, 0x2c);
        TI_U8(TI_PTR(slot, 0x5c), 0x28) = TI_U8(self, 0x28);
        SpriteSlot_TickAnim(TI_PTR(slot, 0x5c) + 0x14);
    }
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

#undef TORNADO_JOINT_NAME
#undef TORNADO_NAME_BASE
