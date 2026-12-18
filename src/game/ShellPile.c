#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/ShellPileConfig.h"
#include "game/types/Vec.h"

/* How each shell-type item breaks into pieces (.data 0x8041EEC0..0x80420808). */
/* item kind 0x37 (ShellPile_data_8041EEC0) */
static ShellPilePieceDef sPieces37[18] = {
    { "item_hahen_taru_futa_joint", { -1.85f, 0.0f, 0.0f }, 0.0f },
    { "item_hahen_taru_futa_joint", { 1.85f, 0.0f, 0.0f }, 0.0f },
    { "item_hahen_taru1_joint", { 0.0722f, 1.412f, 0.3451f }, 0.0f },
    { "item_hahen_taru1_joint", { 0.0722f, -0.3451f, 1.412f }, 90.0f },
    { "item_hahen_taru1_joint", { 0.0722f, -1.412f, -0.3451f }, -180.0f },
    { "item_hahen_taru1_joint", { 0.0722f, 0.3451f, -1.412f }, -90.0f },
    { "item_hahen_taru2_joint", { 1.3688f, 0.8582f, 0.8582f }, 0.0f },
    { "item_hahen_taru2_joint", { 1.3688f, -0.8582f, 0.8582f }, 90.0f },
    { "item_hahen_taru2_joint", { 1.3688f, -0.8582f, -0.8582f }, -180.0f },
    { "item_hahen_taru2_joint", { 1.3688f, 0.8582f, -0.8582f }, -90.0f },
    { "item_hahen_taru3_joint", { -0.1078f, 0.3361f, 1.49f }, 0.0f },
    { "item_hahen_taru3_joint", { -0.1078f, -1.49f, 0.3361f }, 90.0f },
    { "item_hahen_taru3_joint", { -0.1078f, -0.3361f, -1.49f }, -180.0f },
    { "item_hahen_taru3_joint", { -0.1078f, 1.49f, -0.3361f }, -90.0f },
    { "item_hahen_taru4_joint", { -0.5562f, 1.0339f, 0.9682f }, 0.0f },
    { "item_hahen_taru4_joint", { -0.5562f, -0.9682f, 1.0339f }, 90.0f },
    { "item_hahen_taru4_joint", { -0.5562f, -1.0339f, -0.9682f }, -180.0f },
    { "item_hahen_taru4_joint", { -0.5562f, 0.9682f, -1.0339f }, -90.0f }
};
static ShellPileConfig sPile37 = { 59, "item_center_taru_joint", "item_taru_joint", 18, 1, { 0 }, sPieces37, 1.0f };
/* item kind 0x38 (lbl_8041F57C) */
static ShellPilePieceDef sPieces38[8] = {
    { "item_hahen_1_joint", { -0.8641f, 2.4943f, 0.349f }, 0.0f },
    { "item_hahen_2_joint", { -0.3348f, -2.3975f, -1.5395f }, 0.0f },
    { "item_hahen_3_joint", { 1.2224f, 1.9378f, 0.7083f }, 0.0f },
    { "item_hahen_4_joint", { 1.8905f, -1.0804f, 1.1595f }, 0.0f },
    { "item_hahen_5_joint", { -0.791f, 0.6837f, 1.8665f }, 0.0f },
    { "item_hahen_6_joint", { -1.6972f, -1.9877f, 0.9294f }, 0.0f },
    { "item_hahen_7_joint", { 1.1099f, 0.0561f, -1.8731f }, 0.0f },
    { "item_hahen_8_joint", { -1.5214f, 1.1684f, -0.9563f }, 0.0f }
};
static ShellPileConfig sPile38 = { 60, "item_center_joint", "item_goro_egg_joint", 8, 1, { 0 }, sPieces38, 1.0f };
/* item kind 0x77 (lbl_8041F8C8) */
static ShellPilePieceDef sPieces77[8] = {
    { "item_hahen_1_joint", { -0.8641f, 2.4943f, 0.349f }, 0.0f },
    { "item_hahen_2_joint", { -0.3348f, -2.3975f, -1.5395f }, 0.0f },
    { "item_hahen_3_joint", { 1.2224f, 1.9378f, 0.7083f }, 0.0f },
    { "item_hahen_4_joint", { 1.8905f, -1.0804f, 1.1595f }, 0.0f },
    { "item_hahen_5_joint", { -0.791f, 0.6837f, 1.8665f }, 0.0f },
    { "item_hahen_6_joint", { -1.6972f, -1.9877f, 0.9294f }, 0.0f },
    { "item_hahen_7_joint", { 1.1099f, 0.0561f, -1.8731f }, 0.0f },
    { "item_hahen_8_joint", { 1.5214f, 1.1684f, -0.9563f }, 0.0f }
};
static ShellPileConfig sPile77 = { 114, "item_center_joint", "item_mystery_egg_joint", 8, 1, { 0 }, sPieces77, 1.0f };
/* item kind 0x41 (lbl_8041FC14) */
static ShellPilePieceDef sPieces41[8] = {
    { "it_n_01_model1_joint", { 0.3961f, -0.0363f, 2.7422f }, 0.0f },
    { "it_n_01_model2_joint", { -0.6787f, -1.2048f, 0.1429f }, 0.0f },
    { "it_n_01_model3_joint", { 2.1774f, -0.2606f, 0.3582f }, 0.0f },
    { "it_n_01_model4_joint", { -1.3047f, 0.4231f, -1.9023f }, 0.0f },
    { "it_n_01_model5_joint", { 0.9834f, 0.8135f, -2.0628f }, 0.0f },
    { "it_n_01_model6_joint", { -2.1133f, 1.0669f, 1.1196f }, 0.0f },
    { "it_n_01_model7_joint", { 1.5395f, 1.5687f, 1.4008f }, 0.0f },
    { "it_n_01_model8_joint", { 0.0417f, 2.2928f, 0.9503f }, 0.0f }
};
static ShellPileConfig sPile41 = { 69, "it_n_01_center_joint", "it_n_01_model_joint", 8, 1, { 0 }, sPieces41, 1.0f };
/* item kind 0x43 (lbl_8041FF60) */
static ShellPilePieceDef sPieces43[11] = {
    { "item2_block_hahen1_joint", { 1.02f, 0.55f, -1.5637f }, 0.0f },
    { "item2_block_hahen2_joint", { -1.775f, 0.55f, -0.5313f }, 0.0f },
    { "item2_block_hahen3_joint", { 0.3f, 1.7f, 1.785f }, 0.0f },
    { "item2_block_hahen4_joint", { 0.12f, 1.7f, -1.805f }, 0.0f },
    { "item2_block_hahen5_joint", { -0.12f, 0.8937f, -0.085f }, 0.0f },
    { "item2_block_hahen6_joint", { -1.6925f, 2.905f, -0.375f }, 0.0f },
    { "item2_block_hahen7joint", { 1.775f, 0.55f, 1.4162f }, 0.0f },
    { "item2_block_hahen8_joint", { -1.785f, 1.7f, 0.3163f }, 0.0f },
    { "item2_block_hahen9_joint", { 1.18f, 2.85f, -1.5437f }, 0.0f },
    { "item2_block_hahen10_joint", { -1.53f, 4.0f, -0.0139f }, 0.0f },
    { "item2_block_hahen11_joint", { -1.2763f, 0.55f, 1.78f }, 0.0f }
};
static ShellPileConfig sPile43 = { 71, "item2_l_center_joint", "item2_l_block_joint", 11, 0, { 0 }, sPieces43, 1.0f };
/* item kind 0x44 (lbl_804203B4) */
static ShellPilePieceDef sPieces44[11] = {
    { "item_block_hahen1_joint", { 1.02f, 0.55f, -1.5637f }, 0.0f },
    { "item_block_hahen2_joint", { -1.775f, 0.55f, -0.5313f }, 0.0f },
    { "item_block_hahen3_joint", { 0.3f, 1.7f, 1.785f }, 0.0f },
    { "item_block_hahen4_joint", { 0.12f, 1.7f, -1.805f }, 0.0f },
    { "item_block_hahen5_joint", { -0.12f, 0.8937f, -0.085f }, 0.0f },
    { "item_block_hahen6_joint", { -1.6925f, 2.905f, -0.375f }, 0.0f },
    { "item_block_hahen7_joint", { 1.775f, 0.55f, 1.4162f }, 0.0f },
    { "item_block_hahen8_joint", { -1.785f, 1.7f, 0.3163f }, 0.0f },
    { "item_block_hahen9_joint", { 1.18f, 2.85f, -1.5437f }, 0.0f },
    { "item_block_hahen10_joint", { -1.53f, 4.0f, -0.0139f }, 0.0f },
    { "item_block_hahen11_joint", { -1.2763f, 0.55f, 1.78f }, 0.0f }
};
static ShellPileConfig sPile44 = { 72, "item_m_center_joint", "item_m_block_joint", 11, 0, { 0 }, sPieces44, 1.0f };


/* ShellPilePiece_Tick (0x800DF56C): one shell fragment from a shell pile.
 * The model (per item kind in the work area) shows only this piece's joint. The
 * piece is flung outward and tumbles while dropping, rides along with the
 * owning kart's motion, and fades out after 30 frames. */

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
    ShellPileConfig *cfg;
    int i;

    switch (self->state) {
    case 0:
        switch (w->u00.kind) {
        case 0x37:
            cfg = &sPile37;
            break;
        case 0x38:
            cfg = &sPile38;
            break;
        case 0x77:
            cfg = &sPile77;
            break;
        case 0x41:
            cfg = &sPile41;
            break;
        case 0x43:
            cfg = &sPile43;
            break;
        case 0x44:
            cfg = &sPile44;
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
        Vec2_RotateY(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat((-15.0f), 15.0f));
        w->u14.spin = Vec3_Magnitude_Wrapper(&self->velocity);
        w->u18.angle = Vec3_ToYaw(&self->velocity);
        Vec3_Scale(0.2f * Rand_RangeFloat(0.7f, 1.3f), &self->velocity, &self->velocity);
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
    self->velocity.y = self->velocity.y - 0.01f * w->u14.spin;
    if (w->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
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
    Vec3_Scale((-1.0f), &half, &self->position);
    t2 = half;
    Mtx44_Translate(m, m, &t2);
    Matrix4_PreMultiplyRotY(-w->u18.angle, m, m);
    Matrix4_PreMultiplyRotX(0.005235987f * w->u14.spin, m, m);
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
        cfg = &sPile37;
        break;
    case 0x38:
        cfg = &sPile38;
        break;
    case 0x77:
        cfg = &sPile77;
        break;
    case 0x41:
        cfg = &sPile41;
        break;
    case 0x43:
        cfg = &sPile43;
        break;
    case 0x44:
        cfg = &sPile44;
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

