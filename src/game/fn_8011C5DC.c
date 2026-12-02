#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void fn_8011C20C(ItemObject *self, unsigned char *sub);
extern void fn_8011C008(ItemObject *self, unsigned char *sub);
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
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern int Item_AdvanceProjectileSimple(ItemObject *self, void *y, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);


static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_Explode(ItemObject *self)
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
            GetSpawnPosition(e + 0x120, 0.5f, 1.0f, 1.0f);
            e[0x193] = 1;
        }
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0x87, &snd, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Item_TickGroundFade(ItemObject *self, unsigned char *sub)
{
    Vec g;

    switch (self->step) {
    case 0:
        g = self->position;
        ItemObject_GetGroundTypeAt(&g, (float *)(sub + 0x14), 0);
        *(float *)(sub + 0x14) = self->position.y - *(float *)(sub + 0x14);
        self->step++;
    case 1:
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(self, sub + 0x14, 7.0f, 1.0f);
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
        break;
    }
}

void fn_8011C5DC(ItemObject *self)
{
    unsigned char *sub = self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x89);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 2.0f, 2.9670591f, 1.2f);
                if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x98))) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (*(signed char *)(sub + 0xA0)) {
                case 1:
                    self->sprite.animated = 1;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    self->sprite.alpha = 0.0f;
                    sub[0xA0] = 0;
                    Item_InitLaunchFromKart(self, sub + 0x34, 5.0f, 0.0f);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub[0xA0] = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(sub + 0x34, KartDriver_GetJointByIdx(*(void **)(sub + 0x98), 0xC));
                    break;
                }
                break;
            }
            break;
        case 1:
            fn_8011C20C(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            fn_8011C008(self, sub);
            break;
        case 4:
            Item_Explode(self);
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
            Item_Explode(self);
            break;
        case 5:
            Item_TickGroundFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(sub + 0x4));
    ItemObject_TickTimer((unsigned int *)(sub + 0x8));
    ItemObject_TickTimer((unsigned int *)(sub + 0xC));
    ItemObject_TickTimer((unsigned int *)(sub + 0x10));
}
