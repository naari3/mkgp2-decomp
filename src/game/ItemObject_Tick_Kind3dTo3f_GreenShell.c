/* ItemObject_Tick_Kind3dTo3f_GreenShell (0x800EFC84): per-frame tick of
 * the green shell items (kinds 0x3D..0x3F). State 1 is held/flying, state 2
 * dispatches on how the shell left the flying state: hit rebound, tether
 * back to the kart, shatter, orbit, or a fade on the ground. Kind 0x3F
 * also drives a spark spray, and the shell's trail effect follows it. */
#include "game/types/ItemObject.h"
#include "game/types/GreenShellWork.h"
#include "game/types/Vec.h"

#include "game/types/GreenShellWork.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Effect_SparkSprayCompound_Update(unsigned char *self);
extern void Effect_SpinBurst_Update(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void GreenShell_State1_Held(ItemObject *self, GreenShellWork *w);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloatMax(float max);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec3_Scale(void *out, void *in, float s);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, void *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double x);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
#ifdef __MWERKS__
extern void Effect_SparkSpray_PlaceChildren(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_SparkSpray_PlaceChildren(unsigned char *, Vec *, float, float);
static inline void Effect_SparkSpray_PlaceChildren_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_SparkSpray_PlaceChildren(e, &pos, scale, alpha); }
#define Effect_SparkSpray_PlaceChildren Effect_SparkSpray_PlaceChildren_ByValue
#endif
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif


static inline float sinf(float x)
{
    return sin(x);
}

static inline void GreenShell_Spin(ItemObject *self, GreenShellWork *w)
{
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + w->spin);
    w->phase = BuildOrientationFromYaw(0.5235987f + w->phase);
    self->rotation.x = 0.785398f * sinf(w->phase);
    Item_DecayVelocityScalar(self, 1.75f);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void GreenShell_Shatter(ItemObject *self, GreenShellWork *w, int copyTimer)
{
    unsigned char *e;
    int i;
    Vec v;
    Vec s;

    switch (self->kind) {
    case 0x3D:
    case 0x3F:
        for (i = 0; i < 15; i++) {
            e = DrawEffect_SpawnDirect(Effect_SpinBurst_Update);
            if (e != 0) {
                *(int *)(e + 0x10) = self->kind;
                Vec3_Copy(e + 0x8C, &self->position);
                GetSpawnPosition(&v, 0.0f, 0.0f, Rand_RangeFloatMax(7.0f));
                Vec2_RotateX(&v, &v, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                Vec2_RotateY(&v, &v, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                Vec3_Scale(&s, &self->velocity, 0.2f);
                Vec3_Lerp(e + 0xA4, v, s, 0.5f);
                *(float *)(e + 0xB0) = 0.4f * self->scale;
                *(void **)(e + 0x11C) = w->target;
            }
        }
        break;
    case 0x3E:
        e = ItemObject_SpawnWithAlias(0x63, 0xFF);
        if (e != 0) {
            e[0x1DC] = w->shellColor;
            if (copyTimer) {
                *(int *)(e + 0x1E0) = w->shellTimer;
            }
            Vec3_Copy(e + 0xA0, &self->position);
            *(void **)(e + 0x180) = w->owner;
            *(void **)(e + 0x184) = w->driver;
        }
        break;
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void GreenShell_Break(ItemObject *self, GreenShellWork *w)
{
    GreenShell_Shatter(self, w, 0);
}

static inline void GreenShell_Rebound(ItemObject *self, GreenShellWork *w)
{
    Vec root;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->rebound, &w->launchPos, &w->timers[0]);
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        if (w->bounces != 0) {
            ItemHit_Dispatch(self, 0, &self->position, w->target);
        }
        GreenShell_Shatter(self, w, 1);
        return;
    }
    Vec3_AddNormalizedXZ(self, &w->rebound, w->launchPos);
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &root, &w->rebound);
    GreenShell_Spin(self, w);
}

static inline void GreenShell_FadeOnGround(ItemObject *self, GreenShellWork *w)
{
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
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
    if (self->mode != 5) {
        self->velocity.y += -0.2f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y += gy - w->groundY;
        w->groundY = gy;
    }
    GreenShell_Spin(self, w);
}

void ItemObject_Tick_Kind3dTo3f_GreenShell(ItemObject *self)
{
    GreenShellWork *w = (GreenShellWork *)(self->work);

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x3D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x41);
            break;
        case 0x3E:
            SpriteSlot_InitNonLoop(&self->sprite, 0x42);
            break;
        case 0x3F:
            SpriteSlot_InitNonLoop(&self->sprite, 0x43);
            break;
        }
        self->hitPriority = 3;
        self->hitState = 0;
        if (self->kind == 0x3F) {
            w->spark = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        }
        self->state = 1;
        self->step = 0;
    case 1:
        GreenShell_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            GreenShell_Rebound(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->groundY = 0.0f;
                w->spin = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &w->groundY, w->spin, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            GreenShell_Break(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->launchPos, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.75f);
            if (Item_OrbitAnchorKart(self, &w->launchPos, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            GreenShell_Break(self, w);
            break;
        case 9:
            GreenShell_FadeOnGround(self, w);
            break;
        case 5:
            GreenShell_FadeOnGround(self, w);
            break;
        }
        break;
    case 3:
        if (w->eff != 0) {
            w->eff[0xC9] = 1;
        }
        if (w->spark != 0) {
            w->spark[0xC9] = 1;
        }
        w->eff = 0;
        w->spark = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->eff != 0) {
        Vec3_Copy(w->eff + 0x8C, &self->position);
        *(float *)(w->eff + 0xB0) = 0.7f * self->scale;
        *(float *)(w->eff + 0x2C) = self->sprite.alpha;
        w->eff[0x28] = self->sprite.animated;
    }
    if (w->spark != 0) {
        if (self->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(w->spark, self->position, 3.0f * self->scale, self->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(w->spark, self->position, 3.0f * self->scale, 0.0f);
        }
    }
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
