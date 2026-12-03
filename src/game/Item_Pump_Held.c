#include "game/types/ItemObject.h"
#include "game/types/LauncherItemWork.h"
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Matrix4_Identity(float *m);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void Matrix4_Multiply(float *a, float *b, float *dst);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
extern void SpriteSlot_TickAnim(void *slot);
extern void Mtx_Copy(void *dst, void *src);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern const float lbl_806D6A20;
extern const float lbl_806D6A18;
extern const float lbl_806D6A60;
extern const float g_pumpHandHeight;
extern const float g_pumpHandYaw;
extern const float g_pumpHandScale;

void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub)
{
    float m0[16];
    float m1[16];
    ItemObject *o;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, lbl_806D6A20);
        self->sprite.alpha = lbl_806D6A20;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(g_pumpHandHeight, g_pumpHandYaw, g_pumpHandScale, self, 1);
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            self->sprite.alpha = lbl_806D6A18;
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Matrix4_Identity(m0);
    Matrix4_PreMultiplyRotY(lbl_806D6A60, m0, m0);
    Mtx_TransposeToMtx44(m1, self->sprite.matrix);
    Matrix4_Multiply(m1, m0, m1);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m1);
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->child) {
        Mtx_Copy(sub->child->sprite.matrix, self->sprite.matrix);
        o = sub->child;
        Mtx44_GetTranslation_RowMajor(&o->position, o->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }
}
