#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern void EffectVfx88_DustHelix_Tick(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D6948;
extern const float lbl_806D694C;
extern const float lbl_806D6958;
extern const float lbl_806D695C;
extern const float lbl_806D6950;

void fn_80111124(ItemObject *self, unsigned char *ctx)
{
    Vec t;
    Vec dir;
    Vec pos;
    int i;
    unsigned char *e;

    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D6948);
        SpriteSlot_SetScale(&self->sprite, lbl_806D694C);
        if (*(void **)(ctx + 0x9C)) {
            Item_PrepareHitRebound(self, ctx + 0x40, ctx + 0x34, ctx + 0x4);
            self->step = 1;
            self->subStep = 0;
        } else {
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 1:
        dir = *(Vec *)(ctx + 0x34);
        Vec3_AddNormalizedXZ(self, ctx + 0x40, &dir);
        Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(*(void **)(ctx + 0x9C)));
        Vec3_Add_DestFirst(&self->position, &t, ctx + 0x40);
        if (*(unsigned int *)(ctx + 0x4) == 0) {
            if (ctx[0]) {
                ItemHit_Dispatch(self, 0, 0, *(void **)(ctx + 0x9C));
            }
            Vec3_Copy(&self->velocity, ctx + 0x34);
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(EffectVfx88_DustHelix_Tick);
                if (e) {
                    Vec3_Copy(e + 0x8C, &self->position);
                    *(void **)(e + 0x11C) = *(void **)(ctx + 0x9C);
                }
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0xAE, &pos, 0);
            *(unsigned int *)(ctx + 0x4) = 60;
            self->subStep++;
        case 1:
            break;
        }
        if (*(unsigned int *)(ctx + 0x4) == 0) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D6958;
            if (self->sprite.alpha < lbl_806D6948) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        self->velocity.y += lbl_806D695C;
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D6950);
}
