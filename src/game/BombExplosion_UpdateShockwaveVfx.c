/* BombExplosion_UpdateShockwaveVfx (0x800FBD88): places the bomb blast.
 * The blast hits drivers in two growing radii around the explosion matrix,
 * then four effects are laid out along the blast's reach: the flash at the
 * centre, a wall splash where a wall cuts the reach short, and two ground
 * shockwave rings, each tilted to the ground and faded with the distance. */
#include "game/types/BombWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float Mtx44_GetPitchOfPosZ(float m[4][4]);
extern void GetSpawnPosition(void *out, float x, float y, float z);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float KartFxParam_GetConst1p5(void *driver);
extern void Item_PropagateHitToDriversInRadius(ItemObject *self, void *kart);
extern void Mtx_Copy(void *dst, const void *src);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void VfxSlot_TickAnim(void *slot, int step);
extern float Vec3_HorizontalDistance(const Vec *a, const void *b);
extern void Vec3_Copy(void *dst, const void *src);
#ifdef __MWERKS__
extern unsigned char ItemObject_RaycastWallStub(Vec from, Vec to, Vec *hit, Vec *normal);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern unsigned char ItemObject_RaycastWallStub(Vec *, Vec *, Vec *, Vec *);
static inline unsigned char ItemObject_RaycastWallStub_ByValue(Vec from, Vec to, Vec *hit, Vec *normal) { return ItemObject_RaycastWallStub(&from, &to, hit, normal); }
#define ItemObject_RaycastWallStub ItemObject_RaycastWallStub_ByValue
#endif
extern void Vec3_Subtract_DestFirst(void *dst, const void *a, const void *b);
extern void Vec3_Scale(Vec *out, const Vec *in, float s);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern void Vec3_Add_DestFirst(void *dst, const void *a, const void *b);
extern float Vec3_ToYaw(const Vec *v);
extern void Vec2_RotateY(Vec *out, const Vec *in, float a);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern double atan2(double y, double x);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float a);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeForwardGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

static inline float Bomb_Scale(ItemObject *self)
{
    return 1.5f * KartFxParam_GetConst1p5(((BombWork *)self->work)->driver);
}

void BombExplosion_UpdateShockwaveVfx(ItemObject *self, void *mtx)
{
    BombWork *w = (BombWork *)self->work;
    float m[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    Vec ctr;
    Vec hit;
    Vec nrm;
    Vec d;
    Vec rel;
    Vec p;
    Vec dd;
    DrawEffect *e;
    int blocked;
    float dist;
    float reach;
    float sx;
    float t;
    float lim;
    float h;
    float r;
    float sy;
    float gy;
    float gy2;

    if (self == 0) {
        return;
    }
    Mtx_TransposeToMtx44(m, mtx);
    Mtx44_GetTranslation_ColMajor(&ctr, m);
    self->rotation.y = Mtx44_GetYawOfPosZ(m);
    self->rotation.x = Mtx44_GetPitchOfPosZ(m);
    GetSpawnPosition(&self->position, 0.0f, 0.0f, 25.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->scale = 10.0f * Bomb_Scale(self);
    Item_PropagateHitToDriversInRadius(self, w->driver);
    GetSpawnPosition(&self->position, 0.0f, 0.0f, 50.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->scale = 15.0f * Bomb_Scale(self);
    Item_PropagateHitToDriversInRadius(self, w->driver);

    e = (DrawEffect *)w->fx[0];
    if (e != 0) {
        Mtx_Copy(e->slot.mtx, mtx);
        Mtx44_GetTranslation_RowMajor(&e->pos, e->slot.mtx);
        e->scale = Bomb_Scale(self);
        e->slot.visible = 1;
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            e->slot.visible = 0;
        } else {
            e->slot.visible = 1;
        }
        VfxSlot_TickAnim(&e->slot, 1);
    }

    dist = Vec3_HorizontalDistance(&ctr, &self->position);
    reach = dist;
    Vec3_Copy(&hit, &self->position);
    blocked = ItemObject_RaycastWallStub(ctr, self->position, &hit, &nrm);
    if (blocked) {
        Vec3_Subtract_DestFirst(&d, &self->position, &ctr);
        Vec3_Scale(&d, &d, (1.0f / dist) * Vec3_HorizontalDistance(&ctr, &hit));
        Vec3_Add_DestFirst(&hit, &ctr, &d);
        GetSpawnPosition(&d, 0.0f, 0.0f, -1.0f);
        Vec2_RotateY(&d, &d, Vec3_ToYaw(&nrm));
        Vec3_Add_DestFirst(&hit, &hit, &d);
        reach = Vec3_HorizontalDistance(&ctr, &hit);
    }

    e = (DrawEffect *)w->fx[1];
    if (e != 0) {
        if (blocked) {
            Vec3_Copy(&e->pos, &hit);
            e->rot.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(&nrm));
            e->scale = reach / dist;
            if (e->scale < 0.2f) {
                e->scale = 0.2f;
            }
            if (1.0f < e->scale) {
                e->scale = 1.0f;
            }
            e->scale *= 0.2f * self->scale;
            e->slot.alpha = (dist - reach) / dist;
            if (1.0f < e->slot.alpha) {
                e->slot.alpha = 1.0f;
            }
            sx = 3.0f * (FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.y - Vec3_ToYaw(&nrm))) / 1.570796f) + 1.0f;
            Vec3_Subtract_DestFirst(&rel, &ctr, &e->pos);
            Vec2_RotateY(&rel, &rel, -e->rot.y);
            e->rot.z = atan2(rel.y, rel.x);
            Matrix4_Identity(m2);
            Mtx44_Scale_PerAxis(m2, m2, e->scale * sx, e->scale, e->scale);
            Matrix4_PreMultiplyRotZ(m2, m2, e->rot.z);
            Matrix4_PreMultiplyRotY(m2, m2, e->rot.y);
            Mtx44_Translate(m2, m2, e->pos);
            DbgScene_CopyMatrix3x4Transpose(e->slot.mtx, m2);
            VfxSlot_TickAnim(&e->slot, 1);
            e->slot.visible = 1;
        } else {
            e->slot.visible = 0;
        }
    }

    e = (DrawEffect *)w->fx[2];
    if (e != 0) {
        if (ItemObject_GetGroundTypeAt(hit, &gy, 0)) {
            t = reach / dist;
            lim = 5.0f * t;
            h = hit.y - gy;
            if (h < lim) {
                Vec3_Copy(&e->pos, &hit);
                e->pos.y = gy;
                e->rot.y = self->rotation.y;
                e->rot.x = Item_ProbeForwardGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                e->rot.z = Item_ProbeLateralGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                e->pos.y += 2.0f;
                e->scale = t * (lim - h) / lim;
                if (e->scale < 0.2f) {
                    e->scale = 0.2f;
                }
                if (1.0f < e->scale) {
                    e->scale = 1.0f;
                }
                e->scale *= 0.2f * self->scale;
                e->slot.alpha = (dist - reach) / dist;
                if (1.0f < e->slot.alpha) {
                    e->slot.alpha = 1.0f;
                }
                sy = 3.0 * ((0.2617993298918009 - FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - e->rot.x))) / 0.26179933547973633) + 1.0;
                if (4.0f < sy) {
                    sy = 4.0f;
                }
                Matrix4_Identity(m3);
                Matrix4_PreMultiplyRotX(m3, m3, -1.570796f);
                Mtx44_Scale_PerAxis(m3, m3, e->scale, e->scale, e->scale * sy);
                Matrix4_PreMultiplyRotZ(m3, m3, e->rot.z);
                Matrix4_PreMultiplyRotX(m3, m3, e->rot.x);
                Matrix4_PreMultiplyRotY(m3, m3, e->rot.y);
                Mtx44_Translate(m3, m3, e->pos);
                DbgScene_CopyMatrix3x4Transpose(e->slot.mtx, m3);
                e->slot.visible = 1;
            } else {
                e->slot.visible = 0;
            }
        } else {
            e->slot.visible = 0;
        }
    }

    e = (DrawEffect *)w->fx[3];
    if (e != 0) {
        r = reach - 5.0f;
        if (0.0f < r) {
            Vec3_Subtract_DestFirst(&dd, &hit, &ctr);
            Vec3_ScaleXZ(&dd, &dd, (1.0f / reach) * r);
            Vec3_Add_DestFirst(&p, &ctr, &dd);
            if (ItemObject_GetGroundTypeAt(p, &gy2, 0)) {
                float lim;
                float h;
                float t;
                float sy;
                t = r / dist;
                lim = 5.0f * t;
                h = p.y - gy2;
                if (h < lim) {
                    Vec3_Copy(&e->pos, &p);
                    e->pos.y = gy2;
                    e->rot.y = self->rotation.y;
                    e->rot.x = Item_ProbeForwardGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                    e->rot.z = Item_ProbeLateralGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                    e->pos.y += 2.0f;
                    e->scale = t;
                    if (e->scale < 0.2f) {
                        e->scale = 0.2f;
                    }
                    e->scale *= 0.1f * self->scale;
                    e->slot.alpha = (lim - h) / lim;
                    if (1.0f < e->slot.alpha) {
                        e->slot.alpha = 1.0f;
                    }
                    sy = 3.0 * ((0.2617993298918009 - FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - e->rot.x))) / 0.26179933547973633) + 1.0;
                    if (4.0f < sy) {
                        sy = 4.0f;
                    }
                    Matrix4_Identity(m4);
                    Matrix4_PreMultiplyRotX(m4, m4, -1.570796f);
                    Mtx44_Scale_PerAxis(m4, m4, e->scale, e->scale, e->scale * sy);
                    Matrix4_PreMultiplyRotZ(m4, m4, e->rot.z);
                    Matrix4_PreMultiplyRotX(m4, m4, e->rot.x);
                    Matrix4_PreMultiplyRotY(m4, m4, e->rot.y);
                    Mtx44_Translate(m4, m4, e->pos);
                    DbgScene_CopyMatrix3x4Transpose(e->slot.mtx, m4);
                    e->slot.visible = 1;
                } else {
                    e->slot.visible = 0;
                }
            } else {
                e->slot.visible = 0;
            }
        }
    }
}
