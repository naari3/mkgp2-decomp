/* BombItem_Tick (0x800FC854): the bomb held in the kart's hand.
 * State 1 keeps it on the hand joint until it is thrown (arm flag 1) or
 * discarded (arm flag 2). Once thrown, phase 0 starts the fuse (900 or 600
 * frames by team) and phase 1 grows it in and spawns the explosion item,
 * phase 2 detonates it when the fuse runs out or the kart loses the bomb
 * flag, and phase 3 fades it out. While thrown it rides in front of the
 * kart, lerped from the hand matrix. State 3 frees the item. */
#include "game/types/Vec.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/ItemObject.h"

typedef float Mtx44[4][4];
typedef float Mtx34[3][4];


extern void BombExplosion_InitOrDestroy(ItemObject *self);
extern void BombExplosion_UpdateShockwaveVfx(ItemObject *blast, Mtx34 *mtx);
extern void DbgScene_CopyMatrix3x4Transpose(Mtx34 *dst, Mtx44 *src);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern float KartFxParam_GetConst1p5(void *driver);
extern void Matrix4_Identity(Mtx44 *m);
extern void Matrix4_Multiply(Mtx44 *dst, Mtx44 *a, Mtx44 *b);
extern void Matrix4_PreMultiplyRotX(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, Mtx34 *mtx);
extern void Mtx44_Scale_Uniform(float s, Mtx44 *dst, Mtx44 *src);
extern void Mtx_Lerp(Mtx34 *dst, Mtx34 *a, Mtx34 *b, float t);
extern void Mtx_TransposeToMtx44(Mtx44 *dst, void *src);
extern void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);

void BombItem_Tick(ItemObject *self)
{
    Mtx44 m;
    Mtx44 root;
    Mtx44 local;
    Mtx34 m34;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x52);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = 1;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            self->sprite.alpha = 0.0f;
            self->step++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(2.0f, 2.356194f, 1.2f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(self->common.driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (self->common.launch) {
            case 1:
                self->sprite.animated = 1;
                self->common.launch = 0;
                self->sprite.alpha = 1.0f;
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                self->common.launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        case 2:
            switch (self->subStep) {
            case 0:
                self->common.u14.tether = 0.0f;
                if (self->common.aliased) {
                    self->common.timers[0] = 900;
                } else {
                    self->common.timers[0] = 600;
                }
                SoundMgr_PlaySE_Positional(0x83, self->position, 0);
                self->subStep++;
            case 1:
                self->common.u14.tether += 0.1f;
                if (1.0f < self->common.u14.tether) {
                    self->common.u14.tether = 1.0f;
                    self->common.child = ItemObject_AllocFromPool(BombExplosion_InitOrDestroy);
                    if (self->common.child != 0) {
                        self->common.child->common.aliased = self->common.aliased;
                        self->common.child->common.driver = self->common.driver;
                        self->common.child->common.owner = self->common.owner;
                    }
                    self->subStep++;
                }
                break;
            case 2:
                if ((self->common.driver->itemBus->mask & 0x4000000) == 0) {
                    self->common.timers[0] = 0;
                }
                if (self->common.timers[0] == 0) {
                    if (self->common.child != 0) {
                        self->common.child->common.launch = 1;
                        BombExplosion_InitOrDestroy(self->common.child);
                        self->common.child = 0;
                    }
                    self->subStep++;
                }
                break;
            case 3:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            if (FinalLapCoinJump_CheckActiveForObject(self->common.driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            Mtx_TransposeToMtx44(&root, KartDriver_GetKartRootMtx(self->common.driver));
            Matrix4_Identity(&local);
            Matrix4_PreMultiplyRotX(0.087266445f, &local, &local);
            Matrix4_PreMultiplyTranslation(0.0f, 3.0f, 10.0f, &local, &local);
            Matrix4_Multiply(&m, &local, &root);
            Matrix4_Identity(&local);
            Mtx44_Scale_Uniform(1.5f, &local, &local);
            Matrix4_Multiply(&m, &local, &m);
            DbgScene_CopyMatrix3x4Transpose(&m34, &m);
            Mtx_Lerp((Mtx34 *)self->sprite.matrix, &m34, (Mtx34 *)self->sprite.matrix, self->common.u14.tether);
            Mtx44_GetTranslation_RowMajor(&self->position, (Mtx34 *)self->sprite.matrix);
            self->scale = 1.5f * KartFxParam_GetConst1p5(self->common.driver);
            BombExplosion_UpdateShockwaveVfx(self->common.child, (Mtx34 *)self->sprite.matrix);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (self->common.timers[0] != 0) {
        self->common.timers[0]--;
    }
    if (self->common.timers[1] != 0) {
        self->common.timers[1]--;
    }
    if (self->common.timers[2] != 0) {
        self->common.timers[2]--;
    }
    if (self->common.timers[3] != 0) {
        self->common.timers[3]--;
    }
}
