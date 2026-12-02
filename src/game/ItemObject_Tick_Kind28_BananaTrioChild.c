/* ItemObject_Tick_Kind28_BananaTrioChild (0x800E076C): one of the three
 * bananas orbiting a kart. The variant picks the slot: it hides that banana's
 * joint and offsets the orbit start by 120 degrees per slot. It circles
 * the kart, faces it, and fades out once the driver's trio flag drops or
 * its 600-frame life ends. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"

extern const char ItemObject_Tick_rodata_8032E060[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetTransform(void *slot, Vec *pos, Vec *rot, float scale);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern float KartFxParam_GetConst1p5(void *driver);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Vec3_Scale(Vec *dst, const Vec *src, float scale);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern float Vec3_HorizontalYawTo(Vec *a, Vec *b);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Kind28_BananaTrioChild(ItemObject *self)
{
    HandheldItemWork *w = (HandheldItemWork *)self->work;
    float root[4][4];
    Vec scaled;
    Vec kart;
    Vec local;
    Vec pos;
    Vec rot;
    const char *names = ItemObject_Tick_rodata_8032E060;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x28);
        switch (self->variant) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            break;
        case 1:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            break;
        case 2:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 0);
            break;
        }
        self->sprite.alpha = 0.0f;
        GetSpawnPosition(&w->offset, 0.0f, 3.0f, 5.0f);
        if (self->variant == 1) {
            Vec2_RotateY(&w->offset, &w->offset, 2.0943947f);
        }
        if (self->variant == 2) {
            Vec2_RotateY(&w->offset, &w->offset, 4.1887894f);
        }
        w->timers[0] = 600;
        self->state = 1;
    case 1:
        self->scale = 2.0f * KartFxParam_GetConst1p5(w->driver);
        Vec2_RotateY(&w->offset, &w->offset, 0.087266445f);
        if (w->driver != 0) {
            Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(w->driver));
            Vec3_Scale(&scaled, &w->offset, KartFxParam_GetConst1p5(w->driver));
            local = scaled;
            Mtx44_TransformVec3(&self->position, root, &local);
        }
        if (w->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&kart, KartDriver_GetKartRootMtx(w->driver));
            self->rotation.y = Vec3_HorizontalYawTo(&kart, &self->position);
        }
        if (!(w->driver->itemBus->mask & 0x20000000ULL)) {
            w->timers[0] = 0;
        }
        if (w->timers[0] != 0) {
            self->sprite.alpha += 0.1f;
            if (1.0f < self->sprite.alpha) {
                self->sprite.alpha = 1.0f;
            }
        } else {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                SpriteSlot_Container_Free(self);
                return;
            }
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
