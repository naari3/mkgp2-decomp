#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void SpriteSlot_Container_Free(void *self);
extern void Effect_ExplosionPiece_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern const float lbl_806D69C0;
extern const float lbl_806D69EC;
extern const float lbl_806D69FC;
extern const float lbl_806D6A00;
extern const float lbl_806D69D8;
extern const float lbl_806D69DC;
extern const float lbl_806D69D0;
extern const float lbl_806D6A04;

void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub)
{
    int i;
    unsigned char *e;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->child = ItemObject_AllocGabyou();
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D69C0;
        self->subStep++;
    case 1:
        break;
    }
    Item_RenderFlyingFromKart(self, sub->child, 1, lbl_806D69EC, lbl_806D69FC, lbl_806D6A00);
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    switch (sub->launch) {
    case 1:
        self->sprite.animated = 1;
        sub->launch = 0;
        SpriteSlot_Container_Free(sub->child);
        sub->child = 0;
        for (i = 0; i < 6; i++) {
            e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                GetSpawnPosition(e + 0xA4, lbl_806D69C0, lbl_806D69C0, lbl_806D69EC);
                Vec2_RotateX(e + 0xA4, e + 0xA4, lbl_806D69D0 * Rand_RangeFloat(lbl_806D69D8, lbl_806D69DC));
                Vec2_RotateY(e + 0xA4, e + 0xA4, lbl_806D69D0 * Rand_RangeFloat(lbl_806D69D8, lbl_806D69DC));
                e[0x191] = 1;
                *(void **)(e + 0x11C) = sub->driver;
                GetSpawnPosition(e + 0x120, lbl_806D69EC, lbl_806D69EC, lbl_806D69EC);
            }
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
        Item_InitLaunchFromKart(lbl_806D6A04, lbl_806D69C0, self, &sub->anchor);
        self->step++;
        self->subStep = 0;
        break;
    case 2:
        sub->launch = 0;
        SpriteSlot_Container_Free(sub->child);
        sub->child = 0;
        self->sprite.alpha = lbl_806D69C0;
        self->state = 3;
        self->step = 0;
        break;
    default:
        Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
        break;
    }
}
