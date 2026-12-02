#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"

typedef struct BurstIdx {
    unsigned char v[3][6];
} BurstIdx;

typedef struct BurstPos {
    Vec v[6];
} BurstPos;

typedef struct ScaleKey {
    float t[12];
    float v[12];
} ScaleKey;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void DrawEffect_KartWheel_TripleChildSpawn(unsigned char *self);
extern void Effect_ExplosionPiece_Update(unsigned char *e);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void fn_80103144(ItemObject *self, ThrownItemWork *w);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, void *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void Vec3_Scale(void *dst, void *src, float s);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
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
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float a);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void DrawEffect_KartWheel_TripleChildUpdate(void *child, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_KartWheel_TripleChildUpdate(void *, Vec *, float, float);
static inline void DrawEffect_KartWheel_TripleChildUpdate_ByValue(void *child, Vec pos, float scale, float alpha) { DrawEffect_KartWheel_TripleChildUpdate(child, &pos, scale, alpha); }
#define DrawEffect_KartWheel_TripleChildUpdate DrawEffect_KartWheel_TripleChildUpdate_ByValue
#endif
#ifdef __MWERKS__
extern void DrawEffect_ApplyScaleAndIntensity(void *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ApplyScaleAndIntensity(void *, float, float, Vec *); /* also the definition's order */
static inline void DrawEffect_ApplyScaleAndIntensity_ByValue(void *e, Vec pos, float scale, float alpha) { DrawEffect_ApplyScaleAndIntensity(e, scale, alpha, &pos); }
#define DrawEffect_ApplyScaleAndIntensity DrawEffect_ApplyScaleAndIntensity_ByValue
#endif

extern unsigned char lbl_80330D10[];
extern ScaleKey lbl_804218E0[3];

#define WB(o) (*(unsigned char **)(w + (o)))

static inline void Item8010376C_Burst(ItemObject *self, ThrownItemWork *w, unsigned char *base)
{
    BurstIdx idx;
    BurstPos pos;
    unsigned char *e;
    int i;
    unsigned char k;

    self->sprite.animated = 0;
    idx = *(BurstIdx *)(base + 0x408);
    pos = *(BurstPos *)(base + 0x41C);
    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(e + 0x8C, &self->position);
            GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 2;
            *(void **)(e + 0x11C) = w->target;
            switch (self->kind) {
            case 0x5B:
                k = idx.v[0][i];
                break;
            case 0x5C:
                k = idx.v[1][i];
                break;
            case 0x5D:
                k = idx.v[2][i];
                break;
            }
            if (k == 0) {
                e[0x192] = 2;
            } else {
                e[0x192] = 0;
            }
            Vec3_Copy(e + 0x120, &pos.v[k]);
            e[0x193] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    self->state = 3;
    self->step = 0;
}

static inline void Item8010376C_Rebound(ItemObject *self, ThrownItemWork *w, unsigned char *base)
{
    Vec p;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case 1:
        Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
        if (w->timers[0] == 0) {
            if (w->bounces) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            if (w->bounces) {
                self->step++;
            } else {
                Item8010376C_Burst(self, w, base);
                return;
            }
        }
        break;
    case 2:
        Vec3_Scale(&w->offset, &w->offset, 0.9f);
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&p, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &p, &w->offset);
    Item_DecayVelocityScalar(self, 2.0f);
}

static inline void Item8010376C_Explode(ItemObject *self, ThrownItemWork *w, unsigned char *base)
{
    Item8010376C_Burst(self, w, base);
}

static inline void Item8010376C_GroundFade(ItemObject *self, ThrownItemWork *w)
{
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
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
            self->sprite.alpha = 0.0f;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y = self->position.y + (gy - w->u18.groundY);
        w->u18.groundY = gy;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void fn_8010376C(ItemObject *self)
{
    unsigned char *base = lbl_80330D10;
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float m[4][4];
    float mA[4][4];
    float mB[4][4];
    Vec scale;
    Vec jp;
    ScaleKey *key;
    float *out;
    int j;
    int k;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x5B:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5A);
            break;
        case 0x5C:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5B);
            break;
        case 0x5D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5C);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->applyTransform = 1;
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        w->frame = 0.0f;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        if (w->fx != 0) {
            *(int *)(w->fx + 0x10) = self->kind;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        fn_80103144(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item8010376C_Rebound(self, w, base);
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
            if (Item_AdvanceTetherToJoint13(self, &w->u18.groundY, w->tetherScale, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item8010376C_Explode(self, w, base);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item8010376C_Explode(self, w, base);
            break;
        case 9:
            Item8010376C_GroundFade(self, w);
            break;
        case 5:
            Item8010376C_GroundFade(self, w);
            break;
        }
        break;
    case 3:
        if (w->fx != 0) {
            w->fx[0xC9] = 1;
        }
        w->fx = 0;
        if (w->fx2 != 0) {
            w->fx2[0xC9] = 1;
        }
        w->fx2 = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->applyTransform) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyRotZ(m, m, self->rotation.z);
        Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
        Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
        Mtx44_Translate(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if (self->kind == 0x5C) {
        if (self->sprite.anim != 1) {
            w->frame += 2.0f;
            if (140.0f <= w->frame) {
                w->frame -= 140.0f;
            }
        } else {
            w->frame = 0.0f;
        }
        scale = *(Vec *)(base + 0x3FC);
        for (j = 0; j < 3; j++) {
            key = &lbl_804218E0[j];
            out = &(&scale.x)[j];
            for (k = 0; k < 11; k++) {
                if (key->t[k] <= w->frame && w->frame <= key->t[k + 1]) {
                    *out = (w->frame - key->t[k]) * ((key->v[k + 1] - key->v[k]) / (key->t[k + 1] - key->t[k])) + key->v[k];
                    *out *= 0.7f;
                }
            }
        }
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_PerAxis(mB, mB, scale.x, scale.y, scale.z);
        Matrix4_Multiply(mA, mB, mA);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mA);
    }
    SpriteSlot_TickAnim(&self->sprite);
    switch (self->kind) {
    case 0x5B:
        JointByName_GetWorldPosition(&jp, &self->sprite, (char *)(base + 0x464));
        break;
    case 0x5C:
        JointByName_GetWorldPosition(&jp, &self->sprite, (char *)(base + 0x484));
        break;
    case 0x5D:
        JointByName_GetWorldPosition(&jp, &self->sprite, (char *)(base + 0x49C));
        break;
    }
    if (w->fx != 0) {
        if (self->kind == 0x5C) {
            *(float *)(w->fx + 0x150) = w->frame / 140.0f;
        } else {
            *(float *)(w->fx + 0x150) += 0.007142857f;
            if (1.0f < *(float *)(w->fx + 0x150)) {
                *(float *)(w->fx + 0x150) -= 1.0f;
            }
        }
        if (self->sprite.animated) {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, self->sprite.alpha);
        } else {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, 0.0f);
        }
    }
    DrawEffect_ApplyScaleAndIntensity(w->fx2, jp, self->scale, self->sprite.alpha);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
