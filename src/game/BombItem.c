/* ---- BombItem_DropAndSpawnExplosionTick.c ---- */
/* BombItem_DropAndSpawnExplosionTick (0x800FBBD4): the dropped bomb's fuse.
 * State 0 waits for the arm flag, then lights the kart wave glow, plays the
 * fuse sound at the kart and starts a 10-frame countdown.  State 1 spawns the
 * explosion item (0x67) in front of the kart once the countdown runs out and
 * frees the bomb.  All four item timers tick down every frame. */
#include "game/types/Vec.h"

#include "game/types/DrawEffect.h"

#include "game/types/ItemObject.h"
#include "game/DrawEffectAccess.h"

extern unsigned int Effect_KartWaveGlow_Update[];
const Vec BombItem_DropAndSpawnExplosionTick_rodata_8032FF40 = { 0.0f, 10.0f, -10.0f };

extern DrawEffect *DrawEffect_SpawnDirect(void *update);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch);
extern ItemObject *ItemObject_SpawnWithAlias(int id, int alias);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

#pragma exceptions on
void BombItem_DropAndSpawnExplosionTick(ItemObject *self)
{
    DrawEffect *glow;
    ItemObject *blast;
    Vec pos;
    float m[4][4];

    switch (self->state) {
    case 0:
        if (self->common.launch) {
            glow = DrawEffect_SpawnDirect(Effect_KartWaveGlow_Update);
            if (glow != 0) {
                glow->driver = self->common.driver;
            }
            Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetKartRootMtx(self->common.driver));
            SoundMgr_PlaySE_Positional(0xB7, pos, 0);
            self->common.timers[0] = 10;
            self->state++;
        }
        break;
    case 1:
        if (self->common.timers[0] == 0) {
            blast = ItemObject_SpawnWithAlias(0x67, 0xFF);
            if (blast != 0) {
                blast->common.aliased = self->common.aliased;
                blast->common.aliasKind = self->common.aliasKind;
                Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->common.driver));
                Mtx44_TransformVec3(&blast->position, m, BombItem_DropAndSpawnExplosionTick_rodata_8032FF40);
                blast->common.owner = self->common.owner;
                blast->common.driver = self->common.driver;
            }
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    if (self->common.timers[0] != 0) {
        self->common.timers[0]--;
    }
    if (self->common.timers[1] != 0) {
        self->common.timers[1]--;
    }
    if (self->common.timers[2] != 0) {
        self->common.timers[2]--;
    }
    if (self->common.timers[3] != 0) {
        self->common.timers[3]--;
    }
}

/* ---- BombItem.c ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/types/BombWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/DrawEffectAccess.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"

/* BombExplosion_UpdateShockwaveVfx (0x800FBD88): places the bomb blast.
 * The blast hits drivers in two growing radii around the explosion matrix,
 * then four effects are laid out along the blast's reach: the flash at the
 * centre, a wall splash where a wall cuts the reach short, and two ground
 * shockwave rings, each tilted to the ground and faded with the distance. */

extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float Mtx44_GetPitchOfPosZ(float m[4][4]);
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float KartFxParam_GetConst1p5(void *driver);
extern void Item_PropagateHitToDriversInRadius(ItemObject *self, void *kart);
extern void Mtx_Copy(void *dst, const void *src);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void VfxSlot_TickAnim(void *slot, int step);
extern float Vec3_HorizontalDistance(const Vec *a, const void *b);
#ifdef __MWERKS__
extern unsigned char ItemObject_RaycastWallStub(Vec from, Vec to, Vec *hit, Vec *normal);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern unsigned char ItemObject_RaycastWallStub(Vec *, Vec *, Vec *, Vec *);
static inline unsigned char ItemObject_RaycastWallStub_ByValue(Vec from, Vec to, Vec *hit, Vec *normal) { return ItemObject_RaycastWallStub(&from, &to, hit, normal); }
#define ItemObject_RaycastWallStub ItemObject_RaycastWallStub_ByValue
#endif
extern void Vec3_Scale(float s, Vec *out, const Vec *in);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern float Vec3_ToYaw(const Vec *v);
extern void Vec2_RotateY(Vec *out, const Vec *in, float a);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern double atan2(double y, double x);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *, float src[4][4]);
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
        Vec3_Scale((1.0f / dist) * Vec3_HorizontalDistance(&ctr, &hit), &d, &d);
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
            Matrix4_PreMultiplyRotZ(e->rot.z, m2, m2);
            Matrix4_PreMultiplyRotY(e->rot.y, m2, m2);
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
                Matrix4_PreMultiplyRotX(-1.570796f, m3, m3);
                Mtx44_Scale_PerAxis(m3, m3, e->scale, e->scale, e->scale * sy);
                Matrix4_PreMultiplyRotZ(e->rot.z, m3, m3);
                Matrix4_PreMultiplyRotX(e->rot.x, m3, m3);
                Matrix4_PreMultiplyRotY(e->rot.y, m3, m3);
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
                    Matrix4_PreMultiplyRotX(-1.570796f, m4, m4);
                    Mtx44_Scale_PerAxis(m4, m4, e->scale, e->scale, e->scale * sy);
                    Matrix4_PreMultiplyRotZ(e->rot.z, m4, m4);
                    Matrix4_PreMultiplyRotX(e->rot.x, m4, m4);
                    Matrix4_PreMultiplyRotY(e->rot.y, m4, m4);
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

extern const float lbl_806D63AC; /* 0.3 */

extern void DrawEffect_NoopUpdate(unsigned char *self);
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
extern void SpriteSlot_Container_Free(ItemObject *self);

void BombExplosion_InitOrDestroy(ItemObject *self)
{
    BombWork *work = (BombWork *)self->work;
    int i;

    switch (self->state) {
    case 0:
        self->released = 0;
        self->kind = 0x53;
        self->sprite.cls = 0x9B;
        work->fx[0] = (unsigned char *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        if (work->fx[0] != 0) {
            VfxSlot_BindResource(SLOT(work->fx[0]), 0x4F);
            VfxSlot_SetMatrixSourceEnabled(SLOT(work->fx[0]), 1);
            work->fx[0][0x14] = 4;
            VfxSlot_SetAnimSpeed(SLOT(work->fx[0]), lbl_806D63AC);
            work->fx[0][0x28] = 0;
        }
        for (i = 1; i < 4; i++) {
            work->fx[i] = (unsigned char *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->fx[i] != 0) {
                VfxSlot_BindResource(SLOT(work->fx[i]), 0x8A);
                VfxSlot_SetMatrixSourceEnabled(SLOT(work->fx[i]), 1);
                work->fx[i][0x14] = 4;
                work->fx[i][0x28] = 0;
            }
        }
        self->state = 1;
    case 1:
        if (work->launch) {
            DrawEffect_Free(work->fx[0]);
            work->fx[0] = 0;
            for (i = 1; i < 4; i++) {
                DrawEffect_Free(work->fx[i]);
                work->fx[i] = 0;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

/* BombItem_Tick (0x800FC854): the bomb held in the kart's hand.
 * State 1 keeps it on the hand joint until it is thrown (arm flag 1) or
 * discarded (arm flag 2). Once thrown, phase 0 starts the fuse (900 or 600
 * frames by team) and phase 1 grows it in and spawns the explosion item,
 * phase 2 detonates it when the fuse runs out or the kart loses the bomb
 * flag, and phase 3 fades it out. While thrown it rides in front of the
 * kart, lerped from the hand matrix. State 3 frees the item. */

typedef float Mtx44[4][4];
typedef float Mtx34[3][4];

extern void BombExplosion_InitOrDestroy(ItemObject *self);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx44_Scale_Uniform(float s, Mtx44 *dst, Mtx44 *src);
extern void Mtx_Lerp(Mtx34 *dst, Mtx34 *a, Mtx34 *b, float t);
extern void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch);
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);

void BombItem_Tick(ItemObject *self)
{
    Mtx44 m;
    Mtx44 root;
    Mtx44 local;
    Mtx34 m34;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x52);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = 1;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            self->sprite.alpha = 0.0f;
            self->step++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(2.0f, 2.356194f, 1.2f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(self->common.driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (self->common.launch) {
            case 1:
                self->sprite.animated = 1;
                self->common.launch = 0;
                self->sprite.alpha = 1.0f;
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                self->common.launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        case 2:
            switch (self->subStep) {
            case 0:
                self->common.u14.tether = 0.0f;
                if (self->common.aliased) {
                    self->common.timers[0] = 900;
                } else {
                    self->common.timers[0] = 600;
                }
                SoundMgr_PlaySE_Positional(0x83, self->position, 0);
                self->subStep++;
            case 1:
                self->common.u14.tether += 0.1f;
                if (1.0f < self->common.u14.tether) {
                    self->common.u14.tether = 1.0f;
                    self->common.child = ItemObject_AllocFromPool(BombExplosion_InitOrDestroy);
                    if (self->common.child != 0) {
                        self->common.child->common.aliased = self->common.aliased;
                        self->common.child->common.driver = self->common.driver;
                        self->common.child->common.owner = self->common.owner;
                    }
                    self->subStep++;
                }
                break;
            case 2:
                if ((self->common.driver->itemBus->mask & 0x4000000) == 0) {
                    self->common.timers[0] = 0;
                }
                if (self->common.timers[0] == 0) {
                    if (self->common.child != 0) {
                        self->common.child->common.launch = 1;
                        BombExplosion_InitOrDestroy(self->common.child);
                        self->common.child = 0;
                    }
                    self->subStep++;
                }
                break;
            case 3:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            if (FinalLapCoinJump_CheckActiveForObject(self->common.driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->common.driver));
            Matrix4_Identity(local);
            Matrix4_PreMultiplyRotX(0.087266445f, local, local);
            Matrix4_PreMultiplyTranslation(0.0f, 3.0f, 10.0f, local, local);
            Matrix4_Multiply(m, local, root);
            Matrix4_Identity(local);
            Mtx44_Scale_Uniform(1.5f, &local, &local);
            Matrix4_Multiply(m, local, m);
            DbgScene_CopyMatrix3x4Transpose(&m34, m);
            Mtx_Lerp((Mtx34 *)self->sprite.matrix, &m34, (Mtx34 *)self->sprite.matrix, self->common.u14.tether);
            Mtx44_GetTranslation_RowMajor(&self->position, (Mtx34 *)self->sprite.matrix);
            self->scale = 1.5f * KartFxParam_GetConst1p5(self->common.driver);
            BombExplosion_UpdateShockwaveVfx(self->common.child, (Mtx34 *)self->sprite.matrix);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (self->common.timers[0] != 0) {
        self->common.timers[0]--;
    }
    if (self->common.timers[1] != 0) {
        self->common.timers[1]--;
    }
    if (self->common.timers[2] != 0) {
        self->common.timers[2]--;
    }
    if (self->common.timers[3] != 0) {
        self->common.timers[3]--;
    }
}
#pragma pop
