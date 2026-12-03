#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/ShellPileConfig.h"
#include "game/types/Vec.h"

/* ShellPilePiece_Tick (0x800DF56C): one shell fragment from a shell pile.
 * The model (per item kind in the work area) shows only this piece's joint. The
 * piece is flung outward and tumbles while dropping, rides along with the
 * owning kart's motion, and fades out after 30 frames. */

extern unsigned char ShellPile_data_8041EEC0[];
extern const float lbl_806D5B60;
extern const float lbl_806D5B64;
extern const float lbl_806D5B68;
extern const float lbl_806D5B6C;
extern const float lbl_806D5B70;
extern const float lbl_806D5B74;
extern const float lbl_806D5B78;
extern const float lbl_806D5B7C;
extern const float lbl_806D5B80;
extern const float lbl_806D5B84;
extern const float lbl_806D5B88;
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern float Vec3_ToYaw(const Vec *v);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
extern float FAbs_FloatAsDouble(float x);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *v);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ShellPilePiece_Tick(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    float m[4][4];
    Vec cur;
    Vec delta;
    Vec half;
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    unsigned char *base = ShellPile_data_8041EEC0;
    ShellPileConfig *cfg;
    int i;

    switch (self->state) {
    case 0:
        switch (w->u00.kind) {
        case 0x37:
            cfg = (ShellPileConfig *)(base + 0x630);
            break;
        case 0x38:
            cfg = (ShellPileConfig *)(base + 0x97C);
            break;
        case 0x77:
            cfg = (ShellPileConfig *)(base + 0xCC8);
            break;
        case 0x41:
            cfg = (ShellPileConfig *)(base + 0x1014);
            break;
        case 0x43:
            cfg = (ShellPileConfig *)(base + 0x1468);
            break;
        case 0x44:
            cfg = (ShellPileConfig *)(base + 0x18BC);
            break;
        case 0x42:
            break;
        }
        SpriteSlot_InitNonLoop(&self->sprite, cfg->anim);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, cfg->mainJoint, 0x10, 1);
        for (i = 0; i < cfg->count; i++) {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, cfg->pieces[i].joint, 0x10, 1);
        }
        SpriteSlot_SetJointVisibilityByName(&self->sprite, cfg->pieces[self->variant].joint, 0x10, 0);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        Vec2_RotateY(&self->velocity, &self->velocity, lbl_806D5B60 * Rand_RangeFloat(lbl_806D5B64, lbl_806D5B68));
        w->u14.spin = Vec3_Magnitude_Wrapper(&self->velocity);
        w->u18.angle = Vec3_ToYaw(&self->velocity);
        Vec3_Scale(lbl_806D5B6C * Rand_RangeFloat(lbl_806D5B70, lbl_806D5B74), &self->velocity, &self->velocity);
        self->velocity.y = FAbs_FloatAsDouble(self->velocity.y);
        w->timers[0] = 30;
        if (w->target != 0) {
            Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetKartRootMtx(w->target));
        }
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(w->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    self->velocity.y = self->velocity.y - lbl_806D5B78 * w->u14.spin;
    if (w->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D5B7C;
        if (self->sprite.alpha < lbl_806D5B80) {
            SpriteSlot_Container_Free(self);
            return;
        }
    }
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    t0 = self->velocity;
    Mtx44_Translate(m, m, &t0);
    if (w->target != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, KartDriver_GetKartRootMtx(w->target));
        Vec3_Subtract_DestFirst(&delta, &cur, &w->anchor);
        t1 = delta;
        Mtx44_Translate(m, m, &t1);
        Vec3_Copy(&w->anchor, &cur);
    }
    Mtx44_GetTranslation_ColMajor(&self->position, m);
    Vec3_Scale(lbl_806D5B84, &half, &self->position);
    t2 = half;
    Mtx44_Translate(m, m, &t2);
    Matrix4_PreMultiplyRotY(-w->u18.angle, m, m);
    Matrix4_PreMultiplyRotX(lbl_806D5B88 * w->u14.spin, m, m);
    Matrix4_PreMultiplyRotY(w->u18.angle, m, m);
    t3 = self->position;
    Mtx44_Translate(m, m, &t3);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

/* ShellPile_Spawn (0x800DF974): breaks a shell-type item (by its kind)
 * into its configured pieces (ShellPilePiece_Tick). Each piece starts at
 * its rest pose in the item's (or a named joint's) matrix and is flung away
 * from the item's center. Not used in game mode 2. */

extern int g_gameMode;
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void ShellPilePiece_Tick(ItemObject *self);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_ExplosionPiece_Update(unsigned char *self);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);

void ShellPile_Spawn(ItemObject *item, ItemWorkCommon *owner)
{
    float root[4][4];
    float m[4][4];
    float scale[4][4];
    Vec center;
    Vec local;
    unsigned char *base = ShellPile_data_8041EEC0;
    ShellPileConfig *cfg;
    ItemObject *e;
    unsigned char *fx;
    int i;

    if (item == 0) {
        return;
    }
    if (g_gameMode == 2) {
        return;
    }
    switch (item->kind) {
    case 0x37:
    case 0x38:
    case 0x41:
    case 0x43:
    case 0x44:
    case 0x77:
        break;
    default:
        return;
    }
    switch (item->kind) {
    case 0x37:
        cfg = (ShellPileConfig *)(base + 0x630);
        break;
    case 0x38:
        cfg = (ShellPileConfig *)(base + 0x97C);
        break;
    case 0x77:
        cfg = (ShellPileConfig *)(base + 0xCC8);
        break;
    case 0x41:
        cfg = (ShellPileConfig *)(base + 0x1014);
        break;
    case 0x43:
        cfg = (ShellPileConfig *)(base + 0x1468);
        break;
    case 0x44:
        cfg = (ShellPileConfig *)(base + 0x18BC);
        break;
    case 0x42:
        break;
    }
    if (cfg->fromJoint) {
        JointByName_GetMatrix4x4Transposed(root, &item->sprite, cfg->rootJoint);
    } else {
        Mtx_TransposeToMtx44(root, item->sprite.matrix);
    }
    Mtx44_GetTranslation_ColMajor(&center, root);
    for (i = 0; i < cfg->count; i++) {
        e = ItemObject_AllocFromPool(ShellPilePiece_Tick);
        if (e != 0) {
            ((ItemWorkCommon *)e->work)->u00.kind = item->kind;
            e->variant = (unsigned char)i;
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotX(0.017453289f * cfg->pieces[i].rotX, m, m);
            local = cfg->pieces[i].offset;
            Mtx44_Translate(m, m, &local);
            Matrix4_Multiply(m, m, root);
            Mtx44_GetTranslation_ColMajor(&e->position, m);
            Matrix4_Identity(scale);
            Mtx44_Scale_Uniform(cfg->scale, scale, scale);
            Matrix4_Multiply(m, scale, m);
            DbgScene_CopyMatrix3x4Transpose(e->sprite.matrix, m);
            Vec3_Subtract_DestFirst(&e->velocity, &e->position, &center);
            e->scale = item->scale;
            ((ItemWorkCommon *)e->work)->target = owner->target;
        }
    }
    for (i = 0; i < 0; i++) {
        fx = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (fx != 0) {
            Vec3_Copy((Vec *)(fx + 0x8C), &item->position);
            GetSpawnPosition((Vec *)(fx + 0xA4), 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX((Vec *)(fx + 0xA4), (Vec *)(fx + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY((Vec *)(fx + 0xA4), (Vec *)(fx + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            fx[0x190] = 0;
            fx[0x191] = 3;
            fx[0x192] = 0;
            *(void **)(fx + 0x11C) = owner->target;
            GetSpawnPosition((Vec *)(fx + 0x120), 1.0f, 1.0f, 1.0f);
            fx[0x193] = 0;
        }
    }
}

