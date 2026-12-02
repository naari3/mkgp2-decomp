#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"
typedef struct Mtx34 { float m[3][4]; } Mtx34;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_80113500(ItemObject *self, unsigned char *sub);
extern void fn_80113114(ItemObject *self, unsigned char *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *kart);
extern void Effect_ExplosionPiece_Update(void *e);
extern unsigned char *DrawEffect_SpawnDirect(void (*cb)(void *));
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void DrawEffect_Free(void *e);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void Matrix4_Identity(Mtx44 *m);
extern void Matrix4_PreMultiplyTranslation(Mtx44 *dst, Mtx44 *src, float x, float y, float z);
extern void Mtx44_Scale_PerAxis(Mtx44 *dst, Mtx44 *src, float x, float y, float z);
extern void Matrix4_PreMultiplyRotY(Mtx44 *dst, Mtx44 *src, float a);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(Mtx34 *dst, Mtx44 *src);
extern void VfxEffect_UpdateChildSpinMatrix_Helper(void *e, Mtx34 *m);


static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_Explode(ItemObject *self, unsigned char *sub)
{
    int i;
    unsigned char *e;
    Vec snd;

    for (i = 0; i < 3; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(e + 0x8C, &self->position);
            GetSpawnPosition(e + 0xA4, 0.0f, 0.0f,
                             0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
            Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 3;
            e[0x192] = 0;
            *(void **)(e + 0x11C) = *(void **)(sub + 0x9C);
            GetSpawnPosition(e + 0x120, 0.7f, 0.7f, 0.7f);
            e[0x193] = 1;
        }
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0x87, &snd, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Item_TickFall(ItemObject *self, unsigned char *sub, Vec *g1, Vec *g2)
{
    float gy;

    switch (self->step) {
    case 0:
        *g1 = self->position;
        ItemObject_GetGroundTypeAt(g1, (float *)(sub + 0x14), 0);
        self->velocity.y = 0.0f;
        self->step++;
    case 1:
        break;
    }
    self->sprite.alpha = self->sprite.alpha - 0.1f;
    if (self->sprite.alpha < 0.0f) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    *g2 = self->position;
    if (ItemObject_GetGroundTypeAt(g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - *(float *)(sub + 0x14));
        *(float *)(sub + 0x14) = gy;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

void fn_80113728(ItemObject *self)
{
    unsigned char *sub = self->work;
    Mtx44 m;
    Mtx34 m34;
    Vec pos;
    Vec rot;
    Vec tp;
    Vec c;
    Vec t;
    Vec f5b;
    Vec f5a;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x80);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            fn_80113500(self, sub);
            break;
        case 1:
            fn_80113114(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
                Item_PrepareHitRebound(self, sub + 0x40, sub + 0x34, sub + 0x4);
                self->step++;
            case 1:
                break;
            }
            c = *(Vec *)(sub + 0x34);
            Vec3_AddNormalizedXZ(self, sub + 0x40, &c);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
            Vec3_Add_DestFirst(&self->position, &t, sub + 0x40);
            if (*(unsigned int *)(sub + 0x4) == 0) {
                if (sub[0] != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, *(void **)(sub + 0x9C));
                }
                Item_Explode(self, sub);
            }
            break;
        case 4:
            Item_Explode(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(sub + 0x34, &self->position, &self->hitBy->position);
                *(unsigned int *)(sub + 0x4) = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, sub + 0x34, *(unsigned int *)(sub + 0x4), 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_Explode(self, sub);
            break;
        case 5:
            Item_TickFall(self, sub, &f5a, &f5b);
            break;
        }
        break;
    case 3:
        if (*(void **)(sub + 0x4C) != 0) {
            DrawEffect_Free(*(void **)(sub + 0x4C));
        }
        *(void **)(sub + 0x4C) = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    if (*(void **)(sub + 0x4C) != 0) {
        Matrix4_Identity(&m);
        Matrix4_PreMultiplyTranslation(&m, &m, 0.0f, 0.0f, 0.5f);
        Mtx44_Scale_PerAxis(&m, &m, self->scale, self->scale, self->scale);
        Matrix4_PreMultiplyRotY(&m, &m, self->rotation.y);
        tp = self->position;
        Mtx44_Translate(&m, &m, &tp);
        DbgScene_CopyMatrix3x4Transpose(&m34, &m);
        VfxEffect_UpdateChildSpinMatrix_Helper(*(void **)(sub + 0x4C), &m34);
    }
    ItemObject_TickTimer((unsigned int *)(sub + 0x4));
    ItemObject_TickTimer((unsigned int *)(sub + 0x8));
    ItemObject_TickTimer((unsigned int *)(sub + 0xC));
    ItemObject_TickTimer((unsigned int *)(sub + 0x10));
}
