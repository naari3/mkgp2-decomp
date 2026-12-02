#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec *a, Vec *b, int c, float f);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void fn_80107040(void);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern float Mtx44_GetYawOfPosZ_Padded(void *m);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern Vec lbl_80331610;
extern Vec lbl_8033161C;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void RenderHeld(ItemObject *self)
{
    Vec a;
    Vec b;
    b = lbl_8033161C;
    a = lbl_80331610;
    Item_RenderHandheldByCharacter(self, &a, &b, 2, 0.8f);
}

void fn_801077C8(ItemObject *self)
{
    Vec j10;
    Vec j11;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x60);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            {
                Vec a;
                Vec b;
                b = lbl_8033161C;
                a = lbl_80331610;
                Item_RenderHandheldByCharacter(self, &a, &b, 2, 0.8f);
            }
            if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (*(signed char *)(self->work + 0xA0)) {
            case 1:
                self->sprite.animated = 1;
                self->work[0xA0] = 0;
                self->sprite.animated = 0;
                self->step = 1;
                self->subStep = 0;
                break;
            case 2:
                self->work[0xA0] = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        case 1:
            switch (self->subStep) {
            case 0:
                *(unsigned int *)(self->work + 0x4) = 30;
                self->work[0x0] = 0;
                self->subStep++;
            case 1:
                if (*(unsigned int *)(self->work + 0x4) == 0) {
                    o = ItemObject_AllocFromPool(fn_80107040);
                    if (o) {
                        o[0x1DC] = self->work[0xF0];
                        *(int *)(o + 0x1E0) = *(int *)(self->work + 0xF4);
                        Mtx44_GetTranslation_RowMajor(&j10, KartDriver_GetJointByIdx(*(void **)(self->work + 0x98), 10));
                        Mtx44_GetTranslation_RowMajor(&j11, KartDriver_GetJointByIdx(*(void **)(self->work + 0x98), 11));
                        Vec3_Lerp(o + 0xA0, j10, j11, 0.5f);
                        *(float *)(o + 0xA4) += 4.0f;
                        *(float *)(o + 0xB0) = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(*(void **)(self->work + 0x98)));
                        *(int *)(o + 0x180) = *(int *)(self->work + 0x94);
                        *(int *)(o + 0x184) = *(int *)(self->work + 0x98);
                    }
                    self->work[0x0]++;
                    if (self->work[0x0] >= 3) {
                        self->state = 3;
                        self->step = 0;
                    } else {
                        *(unsigned int *)(self->work + 0x4) = 30;
                    }
                }
                break;
            }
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
    ItemObject_TickTimer((unsigned int *)(self->work + 0x4));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x8));
    ItemObject_TickTimer((unsigned int *)(self->work + 0xC));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x10));
}
