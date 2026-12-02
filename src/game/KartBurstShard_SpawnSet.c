/* KartBurstShard_SpawnSet (0x800B1FBC): one-shot DrawEffect callback that
 * spawns a KartFadeInEffect at the parent's translation plus 6 burst shards
 * fanned around Z by the angle table, then frees itself. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

typedef struct ShardAngles { float a[6]; } ShardAngles;

extern const ShardAngles KartBurstShard_SpawnSet_rodata_80329474;
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void KartFadeInEffect_Update(unsigned char *self);
extern void KartBurstShard_Update(unsigned char *self);

void KartBurstShard_SpawnSet(DrawEffect *self)
{
    float m[4][4];
    ShardAngles angles;
    Vec pos;
    Vec dir;
    DrawEffect *child;
    float *angle;
    int i;

    angles = KartBurstShard_SpawnSet_rodata_80329474;
    Mtx_TransposeToMtx44(m, self->slot.mtx);
    Mtx44_GetTranslation_ColMajor(&pos, m);
    Matrix4_PreMultiplyTranslation(-pos.x, -pos.y, -pos.z, m, m);

    child = (DrawEffect *)DrawEffect_SpawnDirect(KartFadeInEffect_Update);
    Vec3_Copy(&child->pos, &pos);
    child->driver = self->driver;

    angle = angles.a;
    for (i = 0; i < 6; i++) {
        child = (DrawEffect *)DrawEffect_SpawnDirect(KartBurstShard_Update);
        Vec3_Copy(&child->pos, &pos);
        GetSpawnPosition(&child->vel, 0.0f, Rand_RangeFloat(0.4f, 0.6f), 0.0f);
        Vec2_RotateX(&child->vel, &child->vel, 0.785398f);
        Vec2_RotateZ(&child->vel, &child->vel,
                     0.017453289f * (*angle + Rand_RangeFloat(-18.0f, 18.0f)));
        Vec2_RotateY(&child->vel, &child->vel, -1.570796f);
        dir = child->vel;
        Mtx44_TransformVec3(&child->vel, m, dir);
        child->driver = self->driver;
        angle++;
    }
    DrawEffect_Free(self);
}
