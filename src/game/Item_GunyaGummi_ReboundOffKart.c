#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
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
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);

void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *sub)
{
    Vec root;
    Vec kpos;
    Vec pos;
    Vec dir;
    int i;
    unsigned char *e;

    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->offset, &sub->anchor, &sub->timers[0]);
        self->step++;
    case 1:
        if (sub->timers[0] == 0) {
            if (sub->directHit) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
            }
            Mtx44_GetTranslation_RowMajor(&kpos, KartDriver_GetKartRootMtx(sub->target));
            for (i = 0; i < 3; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e) {
                    Vec3_Copy(e + 0x8C, &kpos);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 0.6000000238418579f * Rand_RangeFloat(0.699999988079071f, 1.2999999523162842f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453288659453392f * Rand_RangeFloat(-60.0f, 0.0f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453288659453392f * Rand_RangeFloat(-180.0f, 180.0f));
                    e[0x190] = 1;
                    e[0x191] = 3;
                    *(void **)(e + 0x11C) = sub->target;
                    e[0x192] = 0;
                    GetSpawnPosition(e + 0x120, 1.0f, 0.0f, 0.5f);
                    e[0x193] = 1;
                }
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0x87, &pos, 0);
            self->step++;
        }
        break;
    case 2:
        self->sprite.alpha = self->sprite.alpha - 0.10000000149011612f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    dir = sub->anchor;
    Vec3_AddNormalizedXZ(self, &sub->offset, &dir);
    Vec3_Add_DestFirst(&self->position, &root, &sub->offset);
    Item_DecayVelocityScalar(self, 2.0f);
    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
