#include "game/types/AnimEntry.h"
/* --- owned .data 0x80421FE0..0x8042209C (tools/own_data.py) --- */
#pragma force_active on
unsigned int lbl_80421FE0[6] = { 0x00000000, 0x00000001, 0x0000000C, 0x0000002A, 0x0000003C, 0xFFFFFFFE };
unsigned int lbl_80421FF8[5] = { 0x3F19999A, 0x3F0CCCCD, 0x3EA8F5C3, 0x3F933333, 0x3F19999A };
unsigned int lbl_8042200C[6] = { 0x00000000, 0x00000001, 0x0000000F, 0x00000028, 0x0000003C, 0xFFFFFFFE };
unsigned int lbl_80422024[5] = { 0x3F4CCCCD, 0x3F5C28F6, 0x3F947AE1, 0x3ECCCCCD, 0x3F4CCCCD };
unsigned int lbl_80422038[6] = { 0x00000000, 0x00000001, 0x00000015, 0x0000002F, 0x0000003C, 0xFFFFFFFE };
unsigned int lbl_80422050[5] = { 0x3F0F5C29, 0x3F0F5C29, 0x3F6147AE, 0x3EB851EC, 0x3F0F5C29 };
AnimEntry lbl_80422064[7] = {
    { 0, { 0, 0, 0 }, &lbl_80421FE0 },
    { 8, { 0, 0, 0 }, &lbl_80421FF8 },
    { 0, { 0, 0, 0 }, &lbl_8042200C },
    { 9, { 0, 0, 0 }, &lbl_80422024 },
    { 0, { 0, 0, 0 }, &lbl_80422038 },
    { 10, { 0, 0, 0 }, &lbl_80422050 },
    { 13, { 0, 0, 0 }, 0 }
};
#pragma force_active reset
#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
/* fn_80116DD0 (0x80116DD0): item held in the driver's hand: spawn its
 * scaling anim state, follow the hand joint while held, and either launch
 * it (phase 1) or drop it (phase 2). */

typedef float Mtx44[4][4];


extern void *AnimStatePool_Alloc(void *pool);
extern void AnimStatePool_Free(void *anim);
extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalScaleZ(void *anim);
extern void AnimState_SetGlobalScale(void *anim, float scale);
extern void AnimState_Step(void *anim);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, Mtx44 src);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float speed, float b);
extern void *KartDriver_GetJointByIdx(void *driver, int idx);
extern void Matrix4_Identity(Mtx44 m);
extern void Matrix4_Multiply(Mtx44 a, Mtx44 b, Mtx44 out);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *joint);
extern void Mtx44_Scale_PerAxis(Mtx44 dst, Mtx44 src, float x, float y, float z);
extern void Mtx_TransposeToMtx44(Mtx44 dst, void *src);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *sprite, int anim, float frame);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *sprite, int enable);

void fn_80116DD0(ItemObject *self, BounceItemWork *w)
{
    Mtx44 scale;
    Mtx44 m;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->anim = AnimStatePool_Alloc(lbl_80422064);
        AnimState_SetGlobalScale(w->anim, 1.5f);
        self->sprite.animated = 1;
        self->sprite.alpha = 0.0f;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 0.0f, 2.7925262f, 1.5f);
        if (w->anim) {
            void *anim;
            float y;
            float z;
            AnimState_Step(anim = w->anim);
            Matrix4_Identity(scale);
            z = AnimState_GetTotalScaleZ(anim);
            y = AnimState_GetTotalScaleY(anim);
            Mtx44_Scale_PerAxis(scale, scale, AnimState_GetTotalScaleX(anim), y, z);
            Mtx_TransposeToMtx44(m, self->sprite.matrix);
            Matrix4_Multiply(m, scale, m);
            DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        }
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (w->launch) {
        case 1:
            self->sprite.animated = 1;
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            Item_InitLaunchFromKart(self, &w->anchor, 5.0f, 0.0f);
            self->step++;
            self->subStep = 0;
            return;
        case 2:
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 12));
}
