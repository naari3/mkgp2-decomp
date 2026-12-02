/* ItemObject_TickHornBlastShockwave (0x800DFF34): horn shockwave item.
 * Phase 0 shows the horn in the character's hand and fades it in, starting
 * the horn SE once it is triggered. Phase 1 grows the ring over the kart
 * (scaled by the Kinopio boost bonus) and hits drivers in range every 30
 * frames, then fades out. */
#include "game/types/ItemObject.h"
#include "game/types/HornWork.h"
#include "game/types/Vec.h"
#include "game/types/FloatTriple.h"

extern const FloatTriple ItemObject_TickHornBlastShockwave_rodata_8032E540;
extern const FloatTriple ItemObject_TickHornBlastShockwave_rodata_8032E54C;
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_Container_Free(void *self);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void Item_RenderHandheldByCharacter(ItemObject *self, FloatTriple *a, FloatTriple *b, int c, float d);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Item_PropagateHitToDriversInRadius(void *item, void *driver);
extern float KartCharacterParam_GetKinopioBoostBonus(void *driver);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float angle);
extern void Matrix4_PreMultiplyTranslation(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_TickHornBlastShockwave(ItemObject *self)
{
    HornWork *w = (HornWork *)self->work;
    ItemObject hit;
    float root[4][4];
    float m[4][4];
    Vec pos;
    FloatTriple ofs;
    FloatTriple rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2A);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->timers[0] = 0;
        w->sePlaying = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->blast | (unsigned char)(w->launch == 1)) {
                    if (w->sePlaying == 0) {
                        pos = self->position;
                        SoundMgr_PlaySE_Positional(0xBF, &pos, 0);
                        w->sePlaying = 1;
                    }
                    self->subStep = 1;
                }
                break;
            case 1:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.alpha = 0.0f;
                    if (w->blast != 0) {
                        self->step = 1;
                        self->subStep = 0;
                    } else {
                        if (w->sePlaying != 0) {
                            SoundMgr_StopSE_OrSpecial(0xBF, 0);
                            w->sePlaying = 0;
                        }
                        self->sprite.animated = 0;
                        ItemObject_DecrementCategoryBudget(self);
                        SpriteSlot_Container_Free(self);
                        return;
                    }
                }
                break;
            }
            rot = ItemObject_TickHornBlastShockwave_rodata_8032E54C;
            ofs = ItemObject_TickHornBlastShockwave_rodata_8032E540;
            Item_RenderHandheldByCharacter(self, &ofs, &rot, 0, 1.4f);
            break;
        case 1:
            switch (self->subStep) {
            case 0:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->timers[0] == 0) {
                    memcpy(&hit, self, sizeof(ItemObject));
                    hit.kind = 0x2A;
                    hit.sprite.cls = 0x9B;
                    ((HornWork *)hit.work)->aliased = w->aliased;
                    Vec3_Copy(&hit.position, &self->position);
                    hit.scale = 200.0f;
                    Item_PropagateHitToDriversInRadius(&hit, w->driver);
                    w->timers[0] = 30;
                }
                if (w->launch) {
                    self->subStep = 1;
                }
                break;
            case 1:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    if (w->sePlaying != 0) {
                        SoundMgr_StopSE_OrSpecial(0xBF, 0);
                        w->sePlaying = 0;
                    }
                    self->sprite.alpha = 0.0f;
                    self->sprite.animated = 0;
                    ItemObject_DecrementCategoryBudget(self);
                    SpriteSlot_Container_Free(self);
                    return;
                }
                break;
            }
            self->scale = 1.5f * KartCharacterParam_GetKinopioBoostBonus(w->driver);
            Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(w->driver));
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(m, m, 3.141592f);
            Matrix4_PreMultiplyTranslation(m, m, 0.0f, 8.0f, -8.0f);
            Matrix4_Multiply(root, m, root);
            Matrix4_Identity(m);
            Mtx44_Scale_Uniform(m, m, self->scale);
            Matrix4_Multiply(root, m, root);
            DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, root);
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            break;
        }
        if (w->launch == 2) {
            w->launch = 0;
            if (w->sePlaying != 0) {
                SoundMgr_StopSE_OrSpecial(0xBF, 0);
                w->sePlaying = 0;
            }
            self->sprite.animated = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
