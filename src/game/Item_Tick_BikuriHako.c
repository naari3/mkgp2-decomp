#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"
typedef float Mtx44[4][4];

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, int flag);
extern void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(Mtx44 dst, void *src);
extern void Mtx44_Inverse_GaussJordan(Mtx44 dst, Mtx44 src);
extern void Mtx44_TransformVec3(void *dst, Mtx44 m, Vec *v);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void SpawnRisingTextAndBurst(void);
extern void DebrisArray_Update(void);
extern void Vec3_Copy(void *dst, void *src);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

extern const char lbl_803324D8[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BikuriHako(ItemObject *self)
{
    BobItemWork *sub = (BobItemWork *)self->work;
    Mtx44 inv;
    Mtx44 m;
    Vec pos;
    Vec rot;
    Vec se0;
    Vec p;
    Vec se1;
    Vec se4;
    unsigned char *e;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x90);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, -1.0f);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_803324D8, 0x10, 1);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(8.0f, 0.0f, 0.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    sub->launch = 0;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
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
            break;
        case 1:
            Item_BikuriHako_Fly(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
            switch (self->step) {
            case 0:
                Mtx44_Inverse_GaussJordan(inv, m);
                p = self->position;
                Mtx44_TransformVec3(&sub->anchor, inv, &p);
                sub->phase = 0.0f;
                self->step++;
            case 1:
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
                if (sub->target->visible_238 != 0) {
                    e = DrawEffect_SpawnDirect(SpawnRisingTextAndBurst);
                    Vec3_Copy(e + 0x8C, &self->position);
                } else {
                    e = DrawEffect_SpawnDirect(DebrisArray_Update);
                    Vec3_Copy(e + 0x8C, &self->position);
                    Vec3_Copy(e + 0xA4, &self->velocity);
                }
                se0 = self->position;
                SoundMgr_PlaySE_Positional(0xCE, &se0, 0);
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        case 1:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(e + 0x8C, &self->position);
            Vec3_Copy(e + 0xA4, &self->velocity);
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se1, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 4:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(e + 0x8C, &self->position);
            Vec3_Copy(e + 0xA4, &self->velocity);
            se4 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se4, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            Item_DecayVelocityScalar(self, 1.0f);
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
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
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
