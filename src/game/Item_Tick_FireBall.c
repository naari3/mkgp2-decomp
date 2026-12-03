#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *w);
extern void Item_FireBall_SpawnHitFlash(ItemObject *self, ThrownItemWork *w, signed char type, float yaw);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, void *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern int Item_AdvanceFallingDrop(ItemObject *self, float k, int *landed, float *gy);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
#ifdef __MWERKS__
extern void SpriteSlot_SetPositionFromVec(void *slot, Vec pos);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetPositionFromVec(void *, Vec *);
static inline void SpriteSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { SpriteSlot_SetPositionFromVec(slot, &pos); }
#define SpriteSlot_SetPositionFromVec SpriteSlot_SetPositionFromVec_ByValue
#endif
extern void SpriteSlot_SetRotationQuat(void *slot, float x, float y, float z);
extern void SpriteSlot_SetScaleUniform(void *slot, float s);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Vec3_Copy(void *dst, void *src);


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item8010670C_Finish(ItemObject *self, ThrownItemWork *w)
{
    switch (self->mode) {
    case 1:
        Item_FireBall_SpawnHitFlash(self, w, 3, 0.0f);
        break;
    case 4:
        Item_FireBall_SpawnHitFlash(self, w, 4, 0.0f);
        break;
    case 7:
        Item_FireBall_SpawnHitFlash(self, w, 5, self->rotation.y);
        break;
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Item8010670C_GroundFade(ItemObject *self, ThrownItemWork *w)
{
    int landed;
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    self->position.y -= self->velocity.y;
    if (Item_AdvanceFallingDrop(self, 0.6f, &landed, &gy)) {
        self->position.y += self->velocity.y;
        self->position.y += gy - w->u18.groundY;
        w->u18.groundY = gy;
        if (self->position.y < 0.6f * self->scale + gy) {
            self->position.y = 0.6f * self->scale + gy;
            self->velocity.y = 4.0f;
        }
    } else {
        self->position.y += self->velocity.y;
    }
    self->velocity.y += -0.5f;
    Item_DecayVelocityScalar(self, 1.2f);
}

static inline void Item8010670C_Rebound(ItemObject *self, ThrownItemWork *w)
{
    Vec tp;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        if (w->bounces) {
            ItemHit_Dispatch(self, 0, 0, w->target);
        }
        Item_FireBall_SpawnHitFlash(self, w, 3, 0.0f);
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
    Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
    Mtx44_GetTranslation_RowMajor(&tp, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &tp, &w->offset);
    Item_DecayVelocityScalar(self, 1.2f);
}

void Item_Tick_FireBall(ItemObject *self)
{
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float mA[4][4];
    float mB[4][4];
    float s;

    switch (self->state) {
    case 0:
        if (self->kind == 0x5F) {
            SpriteSlot_InitLoop(&self->sprite, 0x5E);
        } else {
            SpriteSlot_InitLoop(&self->sprite, 0x5F);
        }
        w->applyTransform = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 6, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 0.5f);
        self->hitPriority = 2;
        self->hitState = 0;
        w->frame = 0.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_FireBall_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item8010670C_Rebound(self, w);
            break;
        case 1:
            Item8010670C_Finish(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u18.groundY = 0.0f;
                w->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->u18.groundY)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item8010670C_Finish(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                Item_FireBall_SpawnHitFlash(self, w, 6, 0.0f);
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.2f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item8010670C_Finish(self, w);
            break;
        case 9:
            Item8010670C_GroundFade(self, w);
            break;
        case 5:
            Item8010670C_GroundFade(self, w);
            break;
        }
        break;
    case 3:
        if (w->fx != 0) {
            w->fx[0xC9] = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    w->frame = BuildOrientationFromYaw(0.10471973f + w->frame);
    s = 0.15f * (float)sin(w->frame) + 1.0f;
    if (w->applyTransform == 0) {
        SpriteSlot_SetPositionFromVec(&self->sprite, self->position);
        SpriteSlot_SetRotationQuat(&self->sprite, 0.0f, 0.0f, 0.0f);
        SpriteSlot_SetScaleUniform(&self->sprite, self->scale * s);
    } else {
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_Uniform(s, mB, mB);
        Matrix4_Multiply(mA, mB, mA);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mA);
    }
    if (w->fx != 0) {
        Vec3_Copy(w->fx + 0x8C, &self->position);
        *(float *)(w->fx + 0xB0) = self->scale;
        *(float *)(w->fx + 0x2C) = self->sprite.alpha;
        w->fx[0x28] = self->sprite.animated;
        *(float *)(w->fx + 0x154) = self->sprite.frame / 15.0f;
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
