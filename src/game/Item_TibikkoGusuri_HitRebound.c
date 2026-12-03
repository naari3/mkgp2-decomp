#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Effect_ExplosionPiece_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern const float lbl_806D6CF4;
extern const float lbl_806D6CF8;
extern const float lbl_806D6CF0;
extern const float lbl_806D6D00;
extern const float lbl_806D6CFC;
extern const float lbl_806D6D04;
extern const float lbl_806D6D08;

void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec dir;
    Vec pos;
    int i;
    float r;
    unsigned char *e;

    switch (self->step) {
    case 0:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case 1:
        break;
    }
    dir = sub->anchor;
    Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
    Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        for (i = 0; i < 3; i++) {
            e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                r = lbl_806D6CF0 * Rand_RangeFloat(lbl_806D6CF4, lbl_806D6CF8);
                GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, r);
                Vec2_RotateX(e + 0xA4, e + 0xA4, lbl_806D6CFC * Rand_RangeFloat(lbl_806D6D00, 0.0f));
                Vec2_RotateY(e + 0xA4, e + 0xA4, lbl_806D6CFC * Rand_RangeFloat(lbl_806D6D04, lbl_806D6D08));
                e[0x190] = 1;
                e[0x191] = 3;
                *(void **)(e + 0x11C) = sub->target;
                e[0x192] = 0;
                GetSpawnPosition(e + 0x120, 0.5f, 1.0f, 1.0f);
                e[0x193] = 1;
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0x87, &pos, 0);
        }
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}
