/* ShellPile_Spawn (0x800DF974): breaks a shell-type item (by its kind)
 * into its configured pieces (ShellPilePiece_Tick). Each piece starts at
 * its rest pose in the item's (or a named joint's) matrix and is flung away
 * from the item's center. Not used in game mode 2. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/ShellPileConfig.h"
#include "game/types/Vec.h"

extern unsigned char ShellPile_data_8041EEC0[];
extern int g_gameMode;
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void ShellPilePiece_Tick(ItemObject *self);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float angle);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *v);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_ExplosionPiece_Update(unsigned char *self);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);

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
            Matrix4_PreMultiplyRotX(m, m, 0.017453289f * cfg->pieces[i].rotX);
            local = cfg->pieces[i].offset;
            Mtx44_Translate(m, m, &local);
            Matrix4_Multiply(m, m, root);
            Mtx44_GetTranslation_ColMajor(&e->position, m);
            Matrix4_Identity(scale);
            Mtx44_Scale_Uniform(scale, scale, cfg->scale);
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
