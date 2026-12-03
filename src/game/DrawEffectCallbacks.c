#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/PeriodTable.h"
#include "game/types/CameraView.h"

extern CameraView lbl_805DF3D0;
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

/* DrawEffect_Cb_RalySmokeVariant_Tick (0x800C80C0): smoke puff (resource
 * 0x70) on one of four joints (self->variant). It drifts along that joint's
 * direction in camera space, rides along with the kart's motion, and
 * shrinks away once its 10-frame hold runs out. */

typedef struct { Vec v[4]; } DirTable;
typedef struct { const char *name[4]; } JointTable;

extern void VfxSlot_ResolveJoint(void *slot, const char *name);

void DrawEffect_Cb_RalySmokeVariant_Tick(DrawEffect *self)
{
    float inv[4][4];
    /* Local aggregate initializers supply the copied direction and joint tables. */
    DirTable dirs = {{
        {0.126f, 0.20099998f, 0.0f},
        {-0.182f, 0.20099998f, 0.0f},
        {-0.168f, -0.20100003f, 0.0f},
        {0.196f, -0.20100003f, 0.0f},
    }};
    Vec v;
    static const char lbl_8032A810[0x1C] = "raly_x_smoke__T_T_2_1_joint";
    static const char lbl_8032A82C[0x1C] = "raly_x_smoke__T_T_1_1_joint";
    static const char lbl_8032A848[0x1A] = "raly_x_smoke__T_T_4_joint";
    static const char lbl_8032A864[0x1A] = "raly_x_smoke__T_T_3_joint";

    JointTable joints = {{lbl_8032A810, lbl_8032A82C, lbl_8032A848, lbl_8032A864}};
    Vec cur;
    Vec delta;
    Vec local;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x70, 0);
        VfxSlot_ResolveJoint(&self->slot, joints.name[self->variant]);
        Vec3_Scale(self->scale, &self->offset, &dirs.v[self->variant]);
        Vec3_Copy(&self->origin, &self->pos);
        Vec3_Scale(10.0f, &self->vel, &dirs.v[self->variant]);
        self->slot.alpha = 1.0f;
        self->timers[0] = 10;
        self->param[0] = self->scale / 20.0f;
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->kartPos, KartDriver_GetKartRootMtx(self->driver));
        }
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->scale = self->scale - self->param[0];
        if (self->scale < 0.0f) {
            self->slot.visible = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Vec3_Scale(0.8f, &self->vel, &self->vel);
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    if (self->driver != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &cur, &self->kartPos);
        Vec3_Add_DestFirst(&self->origin, &self->origin, &delta);
        Vec3_Copy(&self->kartPos, &cur);
    }
    Mtx44_Inverse_GaussJordan(inv, lbl_805DF3D0.world);
    local = self->offset;
    Mtx44_TransformVec3(&v, lbl_805DF3D0.world, &local);
    Vec3_Subtract_DestFirst(&v, &v, &lbl_805DF3D0.eye);
    Vec3_Add_DestFirst(&self->pos, &self->origin, &v);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_RalySmokeSpawner_4Wheel(DrawEffect *self)
{
    int i;

    for (i = 0; i < 4; i++) {
        DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_RalySmokeVariant_Tick);
        if (e != 0) {
            e->variant = (signed char)i;
            Vec3_Copy(&e->pos, &self->pos);
            e->scale = self->scale;
            e->driver = self->driver;
        }
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_KartItemTrail_4Phase (0x800C8490): item trail sparkle
 * (resource 0x6D) with a colour per item type (self->variant = 0x65..0x67).
 * Phase 1 pulses outward, 2 scatters and fades, 3 is pulled into the
 * kart's joint 13 and 4 homes onto the tracked item at self->target. self->finished
 * picks the next phase. With self->flags[1] set, it also fades by distance from
 * the camera. */

extern PeriodTable DrawEffect_Cb_KartItemTrail_4Phase_rodata_8032A7D0;
extern void KartDriver_GetJoint13_WorldPos(Vec *out, void *driver);
extern int Item_AdvanceTrackedHomingState(void *item, Vec *offset, float k);
extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);

void DrawEffect_Cb_KartItemTrail_4Phase(DrawEffect *self)
{
    PeriodTable periods;
    Vec joint;
    Vec pos;
    float d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->slot.active = 1;
        switch (self->variant) {
        case 0x66:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.3f, 1.0f);
            break;
        case 0x65:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.3f, 0.5f);
            break;
        case 0x67:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.8f, 0.0f);
            break;
        }
        self->param[0] = 0.0f;
        self->flags[1] = 1;
        self->flags[2] = 0;
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->origin, Rand_RangeFloat(-1.0f, 1.0f), Rand_RangeFloat(-1.0f, 1.0f),
                             Rand_RangeFloat(-1.0f, 1.0f));
            Vec3_Scale(16.0f, &self->origin, &self->origin);
            self->param[0] = 0.0f;
            self->param[1] = 8.0f * Rand_RangeFloat(0.7f, 1.3f);
            self->param[2] = 0.3f;
            periods = DrawEffect_Cb_KartItemTrail_4Phase_rodata_8032A7D0;
            if (self->flags[2] == 0) {
                self->param[3] = 1.0f / (periods.v[self->flags[0]] + Rand_RangeFloat(-10.0f, 10.0f));
            } else {
                self->param[3] = 1.0f / Rand_RangeFloat(70.0f, 80.0f);
            }
            self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
            self->timers[0] = 90;
            self->flags[2] = 1;
            self->step++;
        case 1:
            break;
        }
        switch (self->finished) {
        case 1:
            DrawEffect_Free(self);
            return;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            self->state = 4;
            self->step = 0;
            break;
        }
        Vec3_Add_DestFirst(&self->pos, &self->offset, &self->origin);
        self->param[2] = self->param[2] + self->param[3];
        self->scale = self->param[1] * self->param[2];
        if (self->param[2] < 1.0f) {
            self->param[0] += 0.05f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
        } else {
            self->param[0] = self->param[0] - 2.0f * self->param[3];
            if (self->param[0] < 0.0f) {
                self->param[0] = 0.0f;
                self->step = 0;
            }
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->step++;
        case 1:
            break;
        }
        self->param[0] -= 0.05f;
        if (self->param[0] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        Vec3_Scale(0.9f, &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->param[2] = 3.0f * self->param[3] + self->param[2];
        self->scale = self->param[1] * self->param[2];
        break;
    case 3:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.0f);
            self->param[1] = 0.0f;
            self->param[2] = self->scale;
            self->param[3] = 0.017453289f * Rand_RangeFloat(-5.0f, 5.0f);
            if (self->flags[0] == 0) {
                self->flags[1] = 0;
            }
            self->step++;
        case 1:
            break;
        }
        self->param[1] += 0.04f;
        if (1.0f < self->param[1]) {
            DrawEffect_Free(self);
            return;
        }
        KartDriver_GetJoint13_WorldPos(&joint, self->driver);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->pos);
        Vec3_Scale(self->param[1], &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
        self->scale = self->param[2] * (1.0f - self->param[1]);
        self->param[0] += 0.03f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        break;
    case 4:
        switch (self->step) {
        case 0:
            Vec3_Subtract_DestFirst(&self->offset, &self->pos, V_(self->target, 0xA0));
            self->timers[0] = 30;
            self->step++;
        case 1:
            break;
        }
        if (Item_AdvanceTrackedHomingState(self->target, &self->offset, 1.0f) == 1 || self->timers[0] == 0) {
            self->param[0] -= 0.05f;
            if (self->param[0] < 0.0f) {
                self->slot.visible = 0;
                DrawEffect_Free(self);
                return;
            }
        }
        Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
        break;
    }

    if (self->flags[1]) {
        d = (Vec3_DistanceSqrt(&self->pos, &lbl_805DF3D0.eye) - 40.0f) / 20.0f;
        if (1.0f < d) {
            d = 1.0f;
        }
        if (d < 0.0f) {
            d = 0.0f;
        }
        self->slot.alpha = self->param[0] * d;
    } else {
        self->slot.alpha = self->param[0];
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 12; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartItemTrail_4Phase);
            if (work->children[i] != 0) {
                work->children[i]->variant = self->variant;
                Vec3_Copy(&work->children[i]->offset, &self->pos);
                work->children[i]->flags[0] = i % 4;
            }
        }
        self->state++;
        break;
    case 1:
        break;
    }
    for (i = 0; i < 16; i++) {
        if (work->children[i] != 0) {
            Vec3_Copy(&work->children[i]->offset, &self->pos);
        }
    }
    if (self->finished) {
        for (i = 0; i < 16; i++) {
            if (work->children[i] != 0) {
                work->children[i]->driver = work->driver;
                work->children[i]->target = work->target;
                Vec3_Copy(&work->children[i]->vel, &self->vel);
                work->children[i]->finished = (unsigned char)self->finished;
                work->children[i] = 0;
            }
        }
        DrawEffect_Free(self);
    }
}

extern const float lbl_806D555C; /* 0.0 */
extern const float lbl_806D5624; /* 0.0001 */

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern double atan2(double, double);
extern float BuildOrientationFromYaw(float yaw);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx_Copy(void *dst, const void *src);

void DrawEffect_KartItemTrail_ExplodeAndPropagate(DrawEffect *self, const void *mtx, float alpha)
{
    float m[4][4];
    float inv[4][4];
    Vec local;
    Vec eye;
    DrawEffectLinks *work;
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_Inverse_GaussJordan(inv, m);
        eye = lbl_805DF3D0.eye;
        Mtx44_TransformVec3(&local, inv, &eye);
        Matrix4_Identity(inv);
        Matrix4_PreMultiplyTranslation(lbl_806D555C, lbl_806D555C, lbl_806D5624, inv, inv);
        Matrix4_PreMultiplyRotY(BuildOrientationFromYaw(atan2(local.x, local.z)), inv, inv);
        Matrix4_Multiply(m, inv, m);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        self->slot.alpha = alpha;
        work = (DrawEffectLinks *)(&self->target);
        for (i = 0; i < 2; i++) {
            if (work->children[i] != 0) {
                Mtx_Copy(work->children[i]->slot.mtx, self->slot.mtx);
                Vec3_Copy(&work->children[i]->pos, &self->pos);
                work->children[i]->slot.alpha = self->slot.alpha;
                work->children[i]->slot.visible = 1;
            }
        }
    }
}

extern void DrawEffect_NoopUpdate(DrawEffect *self);

void DrawEffect_Cb_KartShadow_TwoSlot(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                if (i == 0) {
                    VfxSlot_BindResource(&work->children[i]->slot, 0x29);
                } else {
                    VfxSlot_BindResource(&work->children[i]->slot, 0x28);
                }
                VfxSlot_SetMatrixSourceEnabled(&work->children[i]->slot, 1);
                work->children[i]->scale = 1.0f;
                work->children[i]->slot.visible = 0;
            }
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(work->children[0]);
        DrawEffect_Free(work->children[1]);
        work->children[0] = 0;
        work->children[1] = 0;
        DrawEffect_Free(self);
    }
}

/* DrawEffect_Cb_KartImpactRing_Tick (0x800C8F3C): impact ring (resource
 * 0x4A) that follows the kart at a fixed offset, spins, grows and fades out
 * once its 20-frame timer runs down. */

extern const float lbl_806D5560; /* 0.2 */
extern const float lbl_806D5574; /* deg->rad */
extern const float lbl_806D5584; /* 1.0 */
extern const float lbl_806D5594; /* -180.0 */
extern const float lbl_806D5598; /* 180.0 */
extern const float lbl_806D55A0; /* 0.05 */
extern const float lbl_806D55A8; /* 10.0 */
extern const float lbl_806D55B4; /* 0.1 */
extern const float lbl_806D55DC; /* 0.7 */
extern const float lbl_806D55F8; /* 0.8 */
extern const float lbl_806D5608; /* 1.3 */
extern const float lbl_806D560C; /* -10.0 */
extern const float lbl_806D5628; /* 0.6 */

void DrawEffect_Cb_KartImpactRing_Tick(DrawEffect *self)
{
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->driver));
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x4A, 0);
        Vec3_Subtract_DestFirst(&self->offset, &self->pos, &kartPos);
        self->param[0] = lbl_806D5560;
        self->param[1] = lbl_806D55F8 * Rand_RangeFloat(lbl_806D55DC, lbl_806D5608);
        self->param[2] = lbl_806D5584;
        self->param[3] = lbl_806D5628 * Rand_RangeFloat(lbl_806D5628, lbl_806D5584);
        self->rot.z = lbl_806D5574 * Rand_RangeFloat(lbl_806D5594, lbl_806D5598);
        self->param[4] = lbl_806D5574 * Rand_RangeFloat(lbl_806D560C, lbl_806D55A8);
        self->timers[0] = 20;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[2] -= lbl_806D55B4;
        if (self->param[2] < lbl_806D555C) {
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &kartPos, &self->offset);
    self->param[0] += lbl_806D55A0;
    self->scale = self->param[0] * self->param[1];
    self->slot.alpha = self->param[2] * self->param[3];
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[4]);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern float Mtx44_GetPitchOfPosZ_Padded(void *mtx);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);

void DrawEffect_KartImpactRing_SpawnFromVfx(DrawEffect *self, void *mtx)
{
    Vec pos;
    DrawEffect *e;

    if (self != 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, mtx);
        self->rot.x = Mtx44_GetPitchOfPosZ_Padded(mtx);
        self->rot.y = Mtx44_GetYawOfPosZ_Padded(mtx);
        self->param[0] += 0.05f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->scale = self->param[0];
        self->slot.alpha = 0.2f * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationXYZ(&self->slot, BuildOrientationFromYaw(3.141592f + self->rot.x), self->rot.y, 0.0f);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->slot.visible = 1;
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartImpactRing_Tick);
        if (e != 0) {
            e->driver = self->driver;
            Vec3_Copy(&e->pos, &self->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f,
                             0.8f * Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(&e->vel, &e->vel,
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.x));
            Vec2_RotateY(&e->vel, &e->vel,
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.y));
        }
    }
}

typedef struct KartVfx4BEffect {
    unsigned char pad000[0x14];
    unsigned char slot[0x14];
    unsigned char visible;       /* 0x028 */
    unsigned char pad029[0xB4 - 0x29];
    signed char state;           /* 0x0B4 */
    unsigned char pad0b5[0x150 - 0xB5];
    float param[1];             /* 0x150 */
} KartVfx4BEffect;

void DrawEffect_Cb_KartVfx4B_StubInit(KartVfx4BEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(self->slot, 0x4B);
        self->visible = 0;
        self->param[0] = 0.0f;
        self->state = 1;
        break;
    case 1:
        break;
    }
}

extern const float lbl_806D5588; /* pi/2 */
extern const float lbl_806D55AC; /* 2.0 */
extern const float lbl_806D5630; /* 1.5 */

void DrawEffect_Cb_CircleFlare_Tick(DrawEffect *self)
{
    Vec rot;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x8E);
        GetSpawnPosition(&self->vel, lbl_806D555C, lbl_806D555C, lbl_806D5630);
        Vec2_RotateY(&self->vel, &self->vel, self->rot.y);
        self->rot.y = BuildOrientationFromYaw(self->rot.y - lbl_806D5588);
        rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
        self->scale = lbl_806D55AC;
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->timers[0] = 5;
        self->state++;
        break;
    case 1:
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D55A0;
        if (self->slot.alpha < lbl_806D555C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
extern void VfxSlot_SetScaleUniform(float scale, void *slot);

static inline int Flash_AnimDone(DrawEffect *self)
{
    return self->slot.animDone;
}

void DrawEffect_Cb_ItemBoxBurstFlash_Tick(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x8D);
        VfxSlot_SetAnimSpeed(&self->slot, 1.0f);
        self->scale = 2.0f;
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->state++;
        break;
    case 1:
        break;
    }
    if (Flash_AnimDone(self) == 1) {
        DrawEffect_Free(self);
    }
}

extern float BuildOrientationFromYaw(float angle);

void DrawEffect_Cb_ItemBoxBurstSpawner(DrawEffect *self)
{
    DrawEffect *e;
    float yaw;
    float step;
    int i;

    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_ItemBoxBurstFlash_Tick);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    yaw = 0.0f;
    step = 0.785398f;
    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_CircleFlare_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->rot.y = yaw;
        }
        yaw = BuildOrientationFromYaw(step + yaw);
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_KartWheelSmokeOrbital_Tick (0x800C968C): smoke puff (one
 * of resources 0x37..0x39) thrown in the kart's local frame toward joint
 * 0xF, with +-15 degree jitter. It grows and fades over 20 frames. */

extern int Rand_RangeIntMax(int max);
extern float Vec3_ToPitch(const Vec *v);
extern float Vec3_ToYaw(const Vec *v);

void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self)
{
    float inv[4][4];
    float inv2[4][4];
    float root[4][4];
    Vec joint;
    Vec local;
    Vec local2;
    Vec local3;
    Vec pos;
    float pitch;
    float yaw;

    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        switch (Rand_RangeIntMax(0xF) % 3) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 0x37, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 0x38, 0);
            break;
        case 2:
            VfxSlot_BindResourceEx(&self->slot, 0x39, 0);
            break;
        }
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 0xF));
        Mtx_TransposeToMtx44(inv2, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv2, inv2);
        local2 = joint;
        Mtx44_TransformVec3(&joint, inv2, &local2);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->offset);
        pitch = BuildOrientationFromYaw(Vec3_ToPitch(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        yaw = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.7f, 1.3f));
        Vec2_RotateX(&self->vel, &self->vel, pitch);
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        self->param[0] = 0.0f;
        self->param[1] = Rand_RangeFloat(0.8f, 1.2f);
        self->state++;
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    local3 = self->offset;
    Mtx44_TransformVec3(&self->pos, root, &local3);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    self->slot.alpha = 2.0f * (1.0f - self->param[0]);
    if (1.0f < self->slot.alpha) {
        self->slot.alpha = 1.0f;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_KartImpactRing_AdvanceByVfxDelta(DrawEffect *self, const Vec *origin, float speed, float alpha)
{
    Vec delta;
    Vec pos;

    if (self != 0) {
        Vec3_Subtract_DestFirst(&delta, origin, &lbl_805DF3D0.eye);
        Vec3_Scale(speed * (2.0f * (1.0f / Vec3_Magnitude_Wrapper(&delta))), &delta, &delta);
        Vec3_Add_DestFirst(&self->pos, origin, &delta);
        self->scale = 1.5f * speed;
        self->param[0] += 0.02f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->slot.alpha = alpha * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->slot.visible = 1;
    }
}

typedef struct UVScrollEffect {
    unsigned char pad000[0x14];
    unsigned char slot[0x14];
    unsigned char visible;       /* 0x028 */
    unsigned char pad029[0xB4 - 0x29];
    signed char state;           /* 0x0B4 */
    unsigned char pad0b5[0x150 - 0xB5];
    float param[1];             /* 0x150 */
    unsigned char pad154[0x180 - 0x154];
    unsigned int timers[4];      /* 0x180 */
} UVScrollEffect;

extern void VfxSlot_SetUVScroll(void *slot, float u, float v);

void DrawEffect_Cb_UVScroll_Tick(UVScrollEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(self->slot, 0.0f, 0.033333335f);
        self->visible = 0;
        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->timers[0] != 0) {
        self->timers[0]--;
    }
    if (self->timers[1] != 0) {
        self->timers[1]--;
    }
    if (self->timers[2] != 0) {
        self->timers[2]--;
    }
    if (self->timers[3] != 0) {
        self->timers[3]--;
    }
}

/* DrawEffect_Cb_KartSparkleSpray_Tick (0x800C9BE8): sparkle spray puff
 * (resource 0x6D) with a random roll that drifts backward. Variant 0 is a
 * small long-lived puff; other variants are large, grow slowly and fade
 * in to half opacity. */

extern const float lbl_806D5658; /* 1.0 */
extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5660; /* deg->rad */
extern const float lbl_806D5664; /* -180.0 */
extern const float lbl_806D5668; /* 180.0 */
extern const float lbl_806D566C; /* 0.6 */
extern const float lbl_806D5670; /* 0.7 */
extern const float lbl_806D5674; /* 1.5 */
extern const float lbl_806D5678; /* 2.5 */
extern const float lbl_806D567C; /* 0.15 */
extern const float lbl_806D5680; /* 0.25 */
extern const float lbl_806D5684; /* 0.05 */
extern const float lbl_806D5688; /* pi */
extern const float lbl_806D568C; /* 0.02 */
extern const float lbl_806D5690; /* 0.3 */
extern const float lbl_806D5694; /* 0.9 */
extern const float lbl_806D5698; /* 30.0 */
extern const float lbl_806D569C; /* 45.0 */
extern const float lbl_806D56A0; /* 0.01 */
extern const float lbl_806D56A4; /* 0.5 */
extern const float lbl_806D56A8; /* 0.002 */
extern const float lbl_806D56AC; /* 20.0 */

void DrawEffect_Cb_KartSparkleSpray_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->param[3] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        if (self->variant == 0) {
            GetSpawnPosition(&self->slot.color, lbl_806D566C, lbl_806D566C, lbl_806D5670);
            self->param[0] = Rand_RangeFloat(lbl_806D5674, lbl_806D5678);
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(lbl_806D567C, lbl_806D5680), Rand_RangeFloat(lbl_806D5684, lbl_806D567C));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 600;
            self->param[1] = lbl_806D568C;
            self->param[2] = lbl_806D5690;
        } else {
            GetSpawnPosition(&self->slot.color, lbl_806D5694, lbl_806D5694, lbl_806D5658);
            self->param[0] = Rand_RangeFloat(lbl_806D5698, lbl_806D569C);
            GetSpawnPosition(&self->vel, lbl_806D565C, lbl_806D5658, Rand_RangeFloat(lbl_806D5694, lbl_806D5658));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 500;
            self->param[1] = lbl_806D56A0;
            self->param[2] = lbl_806D56A4;
            self->slot.active = 1;
        }
        self->state++;
    case 1:
        if (self->variant != 0) {
            self->param[3] += lbl_806D56A8;
        }
        if (self->timers[0] != 0) {
            self->slot.alpha += self->param[2] / lbl_806D56AC;
            if (self->param[2] < self->slot.alpha) {
                self->slot.alpha = self->param[2];
            }
        } else {
            self->slot.alpha -= self->param[1];
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[3];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern int Rand_RangeInt(int lo, int hi);

void DrawEffect_Cb_KartSparkleSpray_Spawner(DrawEffect *self)
{
    DrawEffect *e;

    switch (self->state) {
    case 0:
        switch (self->type) {
        case 0xA:
            self->variant = 0;
            break;
        case 0xB:
            self->variant = 1;
            break;
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->timers[0] == 0) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartSparkleSpray_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->variant = self->variant;
        }
        if (self->variant == 0) {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x1E, 0x32);
        } else {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x5A, 0x96);
        }
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartRotatingSparkle_Tick (0x800CA000): tumbling sparkle
 * (resource 0x87 or 0x88) with random spin rates. It bobs by |f(yaw)|,
 * lives 120 frames and then fades out. */

extern const float lbl_806D56B0; /* 0.2 */
extern const float lbl_806D56B4; /* -10.0 */
extern const float lbl_806D56B8; /* 10.0 */
extern const float lbl_806D56BC; /* -0.05 */
extern const float lbl_806D56C0; /* -0.2 */
extern double cos(double x);
extern float FAbs_FloatAsDouble(float x);

void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x87);
        } else {
            VfxSlot_BindResource(&self->slot, 0x88);
        }
        self->scale = lbl_806D56B0;
        self->timers[0] = 0x78;
        self->rot.x = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->rot.y = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->param[0] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->param[1] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D5684;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = lbl_806D56C0 * FAbs_FloatAsDouble((float)cos(self->rot.x)) + lbl_806D56BC;
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer((unsigned int *)(&self->timers[0]));
}

void DrawEffect_Cb_KartHaloPlate_Init(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x75, 0);
        switch (self->variant) {
        case 0:
            self->scale = 0.6f;
            break;
        case 1:
            self->scale = 0.3f;
            break;
        case 2:
            self->scale = 0.3f;
            break;
        }
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->state++;
        break;
    case 1:
        break;
    }
}

/* DrawEffect_Cb_KartFlatBurst_Tick (0x800CA2C4): flat burst plane
 * (resource 0x12) with a random roll. It fades in over 15 frames, then
 * keeps growing and fades out once its timer runs down. */

extern const float lbl_806D56C4; /* 1/15 */
extern const float lbl_806D56C8; /* 8.0 */
extern const float lbl_806D56CC; /* 2.0 */
extern const float lbl_806D56D0; /* 3.0 */
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

void DrawEffect_Cb_KartFlatBurst_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x12, 0);
        GetSpawnPosition(&self->slot.color, lbl_806D5658, lbl_806D5658, lbl_806D5658);
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->state++;
    case 1:
        self->slot.alpha += lbl_806D56C4;
        if (lbl_806D5658 <= self->slot.alpha) {
            self->timers[0] = 0;
            self->state++;
        }
        break;
    case 2:
        self->param[1] += lbl_806D56A0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56C4;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->scale = lbl_806D56C8 * (lbl_806D56CC * (self->param[0] * self->param[1]));
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        float w = lbl_806D56D0 * self->scale;
        VfxSlot_SetScaleVec3(&self->slot, w, self->scale, w);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56D4; /* -20.0 */
extern const float lbl_806D56D8; /* 5.0 */
extern const float lbl_806D56DC; /* -2.0 */

void DrawEffect_Cb_KartFlatBurst_Spawner(DrawEffect *self)
{
    DrawEffect *e;

    switch (self->state) {
    case 0:
        self->timers[0] = 0;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartFlatBurst_Tick);
            if (e != 0) {
                e->pos.x = Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC);
                e->pos.y = Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8);
                e->pos.z = Rand_RangeFloat(lbl_806D56DC, lbl_806D56CC);
                Vec3_Scale(lbl_806D56C8, &e->pos, &e->pos);
                Vec2_RotateY(&e->pos, &e->pos, self->rot.y);
                Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            }
            self->timers[0] = 5;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartTwoPlaneRing_Tick (0x800CA5EC): owns two child planes
 * (spawned on the first tick) and keeps each one pushed a fixed distance
 * from the parent along the camera->parent direction. */

void DrawEffect_Cb_KartTwoPlaneRing_Tick(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    float dist[2] = { 6.0f, -6.0f };
    float alpha[2] = { 0.5f, 0.1f };
    float scale[2] = { 6.0f, 5.0f };
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                VfxSlot_BindResourceEx(&work->children[i]->slot, 0x8B, 0);
                work->children[i]->slot.alpha = alpha[i];
                work->children[i]->scale = scale[i];
                VfxSlot_SetScaleUniform(work->children[i]->scale, &work->children[i]->slot);
            }
        }
        self->state++;
    case 1:
        break;
    }

    for (i = 0; i < 2; i++) {
        if (work->children[i] != 0) {
            Vec d;
            Vec p;
            Vec3_Subtract_DestFirst(&d, &self->pos, &lbl_805DF3D0.eye);
            Vec3_Scale(dist[i] * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
            Vec3_Add_DestFirst(&work->children[i]->pos, &self->pos, &d);
            p = work->children[i]->pos;
            VfxSlot_SetPositionFromVec(&work->children[i]->slot, &p);
        }
    }
}

extern const float lbl_806D56E0; /* 0.1 */

void DrawEffect_SmokePuff_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = lbl_806D5658;
        self->scale = lbl_806D56B0;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->scale += lbl_806D56E0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56E0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56E4; /* 0.09 */

void DrawEffect_SparkDescend_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(0x10) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        self->slot.alpha = lbl_806D5658;
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->vel.y -= lbl_806D56E4;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56B0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D56E8; /* -60.0 */
extern const float lbl_806D56EC; /* -30.0 */
extern const float lbl_806D56F0; /* pi/4 */

void DrawEffect_Splatter_Update(DrawEffect *self)
{
    DrawEffect *e;
    float base = lbl_806D565C;
    float yaw;
    int i;

    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SparkDescend_Update);
        if (e != 0) {
            yaw = lbl_806D5660 * Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC) + base;
            GetSpawnPosition(&e->pos, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8));
            Vec2_RotateY(&e->pos, &e->pos, yaw);
            Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D56A4, lbl_806D5674));
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D5660 * Rand_RangeFloat(lbl_806D56E8, lbl_806D56EC));
            Vec2_RotateY(&e->vel, &e->vel, yaw);
        }
        base += lbl_806D56F0;
    }
    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokePuff_Update);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    DrawEffect_Free(self);
}

/* DrawEffect_KartSpark_Update (0x800CABEC): spark (resource 0x13/0x14, or
 * 0x84/0x85 for tier 4) trailing a tracked item at a random offset; it
 * fades once the item stops homing or its 10..40-frame timer runs out. */

extern const float lbl_806D56F8; /* 1.0 */
extern const float lbl_806D56FC; /* 0.4 */
extern const float lbl_806D5700; /* 2.0 */
extern const float lbl_806D5704; /* 0.5 */
extern const float lbl_806D5708; /* 1.5 */
extern const float lbl_806D570C; /* -10.0 */
extern const float lbl_806D5710; /* 10.0 */
extern const float lbl_806D5714; /* -5.0 */
extern const float lbl_806D5718; /* 0.2 */
extern const float lbl_806D571C; /* 0.0 */

void DrawEffect_KartSpark_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->target == 0) {
            DrawEffect_Free(self);
            return;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            if (Rand_RangeIntMax(15) < 10) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.visible = 1;
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->slot.alpha = lbl_806D56F8;
        } else {
            self->slot.alpha = lbl_806D56FC;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->param[0] = lbl_806D5700 * Rand_RangeFloat(lbl_806D5704, lbl_806D5708);
        } else {
            self->param[0] = Rand_RangeFloat(lbl_806D5704, lbl_806D5708);
        }
        self->param[1] = lbl_806D56F8;
        self->offset.x = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->offset.y = lbl_806D5714;
        self->offset.z = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->timers[0] = Rand_RangeInt(10, 40);
        self->state++;
    case 1:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->target, &self->offset, lbl_806D56F8) == 1 || self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D5718;
        if (self->slot.alpha < lbl_806D571C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
    self->scale = self->param[0] * self->param[1];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect impact/ring effects TU (0x800CAE78..0x800CC130): dust ring,
 * timed smoke ring, spark tiers, hit flash and the item-hit spawners. One TU:
 * DrawEffect_ItemHitBurst_Spawn reaches the tint table .data 0x8041A4D0
 * through one pooled base, which CW only does for objects its own TU defines. */

/* The ring/flash updaters save registers one by one; the item-hit spawners
 * below use stmw (TU built with -use_lmw_stmw on). */

/* DrawEffect_KartDustRing_Update (0x800CAE78): coloured dust puff
 * (resource 0x6D) trailing a tracked item at a random offset. The colour
 * comes from the tier in +0x190; it grows and fades once the item stops
 * homing or its 5..10-frame timer runs out. */

extern const float lbl_806D5720; /* 0.8 */
extern const float lbl_806D5724; /* 1.2 */
extern const float lbl_806D5728; /* 0.1 */
/* The three tiers share the TU's data-section base register. */
Vec DrawEffect_KartDustRing_Update_data_8041A4D0 = { 1.0f, 1.0f, 1.0f };
Vec DrawEffect_ItemHitOriented_Spawn_data_8041A4DC = { 1.0f, 1.0f, 0.9f };
Vec DrawEffect_ItemHitOriented_Spawn_data_8041A4E8 = { 0.65f, 0.55f, 0.25f };

void DrawEffect_KartDustRing_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->target == 0) {
            DrawEffect_Free(self);
            return;
        }
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        switch (self->flags[0]) {
        case 1:
            Vec3_Copy(&self->slot.color, &DrawEffect_KartDustRing_Update_data_8041A4D0);
            break;
        case 2:
            Vec3_Copy(&self->slot.color, &DrawEffect_ItemHitOriented_Spawn_data_8041A4DC);
            break;
        case 3:
            Vec3_Copy(&self->slot.color, &DrawEffect_ItemHitOriented_Spawn_data_8041A4E8);
            break;
        }
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D56F8;
        self->param[0] = lbl_806D5700 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
        self->param[1] = lbl_806D56F8;
        self->offset.x = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->offset.y = lbl_806D5714;
        self->offset.z = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->timers[0] = Rand_RangeInt(5, 10);
        self->state++;
    case 1:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->target, &self->offset, lbl_806D56F8) == 1 || self->timers[0] == 0) {
        self->param[1] += lbl_806D5728;
        self->slot.alpha -= lbl_806D5728;
        if (self->slot.alpha < lbl_806D571C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
    self->scale = self->param[0] * self->param[1];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_SmokeRingTimed_Update (0x800CB0C8): smoke ring (resource
 * 0x86) that waits 3 frames, then drifts with its velocity while growing;
 * the fade length (10/20/40 frames) and size depend on the tier in +0x190. */

extern const float lbl_806D572C; /* 20.0 */
extern const float lbl_806D5730; /* 40.0 */

void DrawEffect_SmokeRingTimed_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        switch (self->step) {
        case 0:
            self->timers[0] = 3;
            self->step++;
        case 1:
            if (self->timers[0] == 0) {
                self->state++;
            }
            break;
        }
        break;
    case 1:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = lbl_806D56F8;
        switch (self->flags[0]) {
        case 1:
            self->param[0] = Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        case 2:
            self->param[0] = Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        case 3:
            self->param[0] = lbl_806D5700 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        }
        self->param[1] = lbl_806D56F8;
        switch (self->flags[0]) {
        case 1:
            self->param[2] = lbl_806D5710;
            break;
        case 2:
            self->param[2] = lbl_806D572C;
            break;
        case 3:
            self->param[2] = lbl_806D5730;
            break;
        }
        self->state++;
    case 2:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56F8 / self->param[2];
            if (self->slot.alpha < lbl_806D571C) {
                self->slot.visible = 0;
                DrawEffect_Free(self);
                return;
            }
        }
        self->param[1] += lbl_806D5728;
        self->scale = self->param[0] * self->param[1];
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        {
            Vec pos = self->pos;
            VfxSlot_SetPositionFromVec(&self->slot, &pos);
        }
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_KartSparkTier_Update (0x800CB344): free-flying spark
 * (resource 0x13/0x14, or 0x84/0x85 for kind 4) that sinks and drifts with
 * its velocity; size and lifetime (5/15/35 frames) follow the tier in
 * +0x190, kind 5 is half size. */

extern const float lbl_806D5734; /* 3.0 */
extern const float lbl_806D5738; /* 0.09 */

void DrawEffect_KartSparkTier_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if ((int)(unsigned char)self->flags[1] == 4) {
            if (Rand_RangeIntMax(16) % 2) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        if ((int)(unsigned char)self->flags[1] == 4) {
            self->slot.alpha = lbl_806D56F8;
        } else {
            self->slot.alpha = lbl_806D56FC;
        }
        switch (self->flags[0]) {
        case 1:
            self->param[0] = lbl_806D5708 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        case 2:
            self->param[0] = lbl_806D5708 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        case 3:
            self->param[0] = lbl_806D5734 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724);
            break;
        }
        if ((int)(unsigned char)self->flags[1] == 5) {
            self->param[0] *= lbl_806D5704;
        }
        self->param[1] = lbl_806D56F8;
        switch (self->flags[0]) {
        case 1:
            self->timers[0] = 5;
            break;
        case 2:
            self->timers[0] = 15;
            break;
        case 3:
            self->timers[0] = 35;
            break;
        }
        self->state++;
    case 1:
        break;
    }

    self->vel.y -= lbl_806D5738;
    if (self->timers[0] == 0) {
        self->param[1] -= lbl_806D5718;
        if (self->param[1] < lbl_806D571C) {
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[1];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D573C; /* 4.5 */

void DrawEffect_HitFlash_Update(DrawEffect *self)
{
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x1B, 0);
        switch (self->flags[0]) {
        case 1:
            self->param[1] = lbl_806D5708;
            break;
        case 2:
            self->param[1] = lbl_806D5734;
            break;
        case 3:
            self->param[1] = lbl_806D573C;
            break;
        }
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
        self->param[0] = lbl_806D571C;
        self->state++;
        break;
    case 1:
        break;
    }
    self->param[0] += 0.1f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    self->slot.alpha = 1.0f - self->param[0];
    self->scale = lbl_806D5700 * (self->param[0] * self->param[1]);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

extern const float lbl_806D5740; /* 500.0 */

#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeForwardGroundPitch(&pos, a, b, c); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeLateralGroundPitch(&pos, a, b, c); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void DrawEffect_KartSpark_Update(DrawEffect *self);

void DrawEffect_ItemHitFx_Spawn(const Vec *at, int owner)
{
    Vec pos;
    DrawEffect *e;
    signed char ground;
    int i;

    if (lbl_806D5740 < Vec3_DistanceSqrt(&lbl_805DF3D0.eye, at)) {
        return;
    }
    Vec3_Copy(&pos, at);
    ground = ItemObject_GetGroundTypeAt(pos, &pos.y, 0);
    if (ground == 0) {
        return;
    }
    switch (ground) {
    case 1:
    case 2:
    case 3:
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_KartDustRing_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &pos);
            e->pos.y += lbl_806D5708;
            e->flags[0] = ground;
            e->target = (unsigned char *)owner;
        }
        break;
    case 4:
    case 5:
        for (i = 0; i < 4; i++) {
            DrawEffect *s = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_KartSpark_Update);
            if (s != 0) {
                Vec3_Copy(&s->pos, &pos);
                s->pos.y += lbl_806D56F8;
                s->target = (unsigned char *)owner;
                s->flags[0] = ground;
            }
        }
        break;
    }
}

/* DrawEffect_ItemHitOriented_Spawn (0x800CB8C0): spawn the ground-type
 * specific impact effect (debris, smoke ring or sparks) at a hit position
 * near the camera. */

extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Effect_ExplosionPiece_Update(unsigned char *e);
extern float Rand_RangeFloat(float lo, float hi);

void DrawEffect_ItemHitOriented_Spawn(Vec *pos, Vec *vel, signed char kind)
{
    float m[4][4];
    Vec p;
    signed char ground;
    float pitch;
    float roll;
    DrawEffect *e;
    int type;

    if (500.0f < Vec3_DistanceSqrt(&lbl_805DF3D0.eye, pos)) {
        return;
    }
    Vec3_Copy(&p, pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == 0) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, 10.0f, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, 10.0f, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    Vec3_Magnitude_Wrapper(vel);
    type = ground;
    switch (type) {
    case 1:
        break;
    case 2:
    case 3:
        e = (DrawEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.5f;
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, 0.0f);
            switch (kind) {
            case 1:
                e->flags[1] = 1;
                break;
            case 2:
                e->flags[1] = 1;
                break;
            case 3:
                e->flags[1] = 2;
                break;
            }
            switch (type) {
            case 2:
                e->flags[3] = 2;
                break;
            case 3:
                e->flags[3] = 0;
                break;
            }
            switch (type) {
            case 2:
                Vec3_Copy(&e->offset, &DrawEffect_ItemHitOriented_Spawn_data_8041A4DC);
                break;
            case 3:
                Vec3_Copy(&e->offset, &DrawEffect_ItemHitOriented_Spawn_data_8041A4E8);
                break;
            }
        }
        break;
    case 4:
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokeRingTimed_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            e->pos.y += 1.0f;
            e->flags[0] = kind;
        }
        break;
    case 5:
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_KartSparkTier_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &p);
            Vec3_Copy(&e->vel, vel);
            Vec3_Scale(0.9f, &e->vel, &e->vel);
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f));
            e->vel.y += 1.5f;
            e->flags[0] = kind;
            e->flags[1] = ground;
        }
        break;
    }
}

/* DrawEffect_ItemHitBurst_Spawn (0x800CBBD4): debris burst when an item
 * hits the ground near the camera. Ground types 1..3 throw explosion
 * pieces tinted per ground type; types 4..5 throw spark tiers, and type 4
 * also leaves a timed smoke ring. `strength` (1..3) sets the piece count
 * and the angular spread. Pieces fan out on the local ground slope. */

extern const float lbl_806D5750; /* -180.0 */
extern const float lbl_806D5754; /* 180.0 */
extern const float lbl_806D5758; /* -15.0 */
extern const float lbl_806D575C; /* 15.0 */

extern const float lbl_806D5748; /* degrees to radians */

extern const float lbl_806D5760; /* pi */
extern const float lbl_806D5764; /* pi / 2 */
extern const float lbl_806D5768; /* pi / 4 */
extern const float lbl_806D576C; /* -pi / 4 */

extern const float lbl_806D574C; /* 5.0 */

static inline void TransformVelocity(Vec *v, float m[4][4])
{
    Vec local = *v;
    Mtx44_TransformVec3(v, m, &local);
}

void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength)
{
    float m[4][4];
    Vec p;
    DrawEffect *self;
    int count;
    int i;
    signed char ground;
    float spread2;
    float spread;
    float pitch;
    float roll;
    float speed;
    float yaw2;
    float yaw;

    if (lbl_806D5740 < Vec3_DistanceSqrt(&lbl_805DF3D0.eye, pos)) {
        return;
    }
    Vec3_Copy(&p, pos);
    ground = ItemObject_GetGroundTypeAt(p, &p.y, 0);
    if (ground == 0) {
        return;
    }
    pitch = Item_ProbeForwardGroundPitch(p, 0.0f, lbl_806D5710, 0.0f);
    roll = Item_ProbeLateralGroundPitch(p, 0.0f, lbl_806D5710, 0.0f);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotZ(roll, m, m);
    speed = FAbs_FloatAsDouble(vel->y);
    if (speed < lbl_806D5734) {
        speed = lbl_806D5734;
    }
    if (lbl_806D574C < speed) {
        speed = lbl_806D574C;
    }
    switch (ground) {
    case 1:
    case 2:
    case 3: {
        switch (strength) {
        case 1:
            count = 2;
            break;
        case 2:
            count = 4;
            break;
        case 3:
            count = 8;
            break;
        }
        yaw = lbl_806D5748 * Rand_RangeFloat(lbl_806D5750, lbl_806D5754);
        spread = lbl_806D5704 * speed;
        for (i = 0; i < count; i++) {
            self = (DrawEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += lbl_806D5708;
                GetSpawnPosition(&self->vel, 0.0f, 0.0f,
                                 spread * Rand_RangeFloat(lbl_806D5720, lbl_806D5724));
                Vec2_RotateY(&self->vel, &self->vel,
                             BuildOrientationFromYaw(lbl_806D5748 * Rand_RangeFloat(lbl_806D5758, lbl_806D575C) + yaw));
                TransformVelocity(&self->vel, m);
                switch (strength) {
                case 1:
                    self->flags[1] = 1;
                    break;
                case 2:
                    self->flags[1] = 1;
                    break;
                case 3:
                    self->flags[1] = 2;
                    break;
                }
                self->flags[3] = 2;
                switch (ground) {
                case 1:
                    Vec3_Copy(&self->offset, &DrawEffect_KartDustRing_Update_data_8041A4D0);
                    break;
                case 2:
                    Vec3_Copy(&self->offset, &DrawEffect_ItemHitOriented_Spawn_data_8041A4DC);
                    break;
                case 3:
                    Vec3_Copy(&self->offset, &DrawEffect_ItemHitOriented_Spawn_data_8041A4E8);
                    break;
                }
            }
            switch (strength) {
            case 1:
                yaw = BuildOrientationFromYaw(lbl_806D5760 + yaw);
                break;
            case 2:
                yaw = BuildOrientationFromYaw(lbl_806D5764 + yaw);
                break;
            case 3:
                yaw = BuildOrientationFromYaw(lbl_806D5768 + yaw);
                break;
            }
        }
        break;
    }
    case 4:
    case 5: {
        switch (strength) {
        case 1:
            count = 4;
            break;
        case 2:
            count = 8;
            break;
        case 3:
            count = 8;
            break;
        }
        yaw2 = lbl_806D5748 * Rand_RangeFloat(lbl_806D5750, lbl_806D5754);
        spread2 = lbl_806D5704 * speed;
        for (i = 0; i < count; i++) {
            self = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_KartSparkTier_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                GetSpawnPosition(&self->vel, 0.0f, 0.0f,
                                 spread2 * Rand_RangeFloat(lbl_806D5720, lbl_806D5724));
                Vec2_RotateX(&self->vel, &self->vel, lbl_806D576C);
                Vec2_RotateY(&self->vel, &self->vel,
                             BuildOrientationFromYaw(lbl_806D5748 * Rand_RangeFloat(lbl_806D5758, lbl_806D575C) + yaw2));
                TransformVelocity(&self->vel, m);
                self->flags[0] = strength;
                self->flags[1] = ground;
            }
            switch (strength) {
            case 1:
                yaw2 = BuildOrientationFromYaw(lbl_806D5764 + yaw2);
                break;
            case 2:
                yaw2 = BuildOrientationFromYaw(lbl_806D5768 + yaw2);
                break;
            case 3:
                yaw2 = BuildOrientationFromYaw(lbl_806D5768 + yaw2);
                break;
            }
        }
        if (ground == 4) {
            self = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_SmokeRingTimed_Update);
            if (self != 0) {
                Vec3_Copy(&self->pos, &p);
                self->pos.y += lbl_806D56F8;
                self->flags[0] = strength;
            }
        }
        break;
    }
    }
}

/* Spawns the flash where something was hit, facing along dir. */

extern void DrawEffect_HitFlash_Update(DrawEffect *effect);

void DrawEffect_TrailDot_Spawn(const Vec *pos, void *unused, signed char kind, const Vec *dir)
{
    DrawEffect *e;

    if (kind != 0) {
        if (!(500.0f < Vec3_DistanceSqrt(&lbl_805DF3D0.eye, pos))) {
            e = DrawEffect_SpawnDirect(DrawEffect_HitFlash_Update);
            if (e != 0) {
                Vec3_Copy(&e->pos, pos);
                e->rot.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(dir));
                e->flags[0] = kind;
            }
        }
    }
}

/* A scrap of dust (resources 0x50..0x53) thrown sideways across the screen:
 * its path is kept in camera space and follows the kart. */

extern const float lbl_806D5770,lbl_806D5774,lbl_806D5778,lbl_806D577C,lbl_806D5780,lbl_806D5784,lbl_806D5788,lbl_806D578C,lbl_806D5790,lbl_806D5794,lbl_806D5798,lbl_806D579C,lbl_806D57A0;
int Rand_RangeIntMax(int max);
double atan2(double, double);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_DustScatter_Update(DrawEffect *effect) {
    switch(effect->state) {
    case 0: {
        Vec cameraPoint;
        float speed;
        int even;
        Vec3_Add_DestFirst(&cameraPoint,&lbl_805DF3D0.eye,&effect->vel);
        Mtx44_TransformVec3_ByValue(&cameraPoint,lbl_805DF3D0.view,cameraPoint);
        if(lbl_806D5770 < cameraPoint.x) effect->flags[0]=0; else effect->flags[0]=1;
        speed=Rand_RangeFloat(lbl_806D5774,lbl_806D5778);
        GetSpawnPosition(&effect->vel,speed,lbl_806D5770,lbl_806D5770);
        Vec2_RotateZ(&effect->vel,&effect->vel,lbl_806D577C*Rand_RangeFloat(lbl_806D5780,lbl_806D5784));
        if(effect->flags[0]) effect->vel.x *= lbl_806D5788;
        Vec3_Copy(&effect->offset,&effect->pos);
        GetSpawnPosition(&effect->origin,lbl_806D5770,lbl_806D5770,lbl_806D5770);
        even = ((Rand_RangeIntMax(15)%2) == 0) ? 1 : 0;
        if(even) {
            if(!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot,0x50,0);
            else VfxSlot_BindResourceEx(&effect->slot,0x51,0);
        } else {
            if(!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot,0x52,0);
            else VfxSlot_BindResourceEx(&effect->slot,0x53,0);
        }
        effect->param[0]=lbl_806D578C*Rand_RangeFloat(lbl_806D5774,lbl_806D5778);
        effect->param[1]=lbl_806D5790;
        effect->timers[0]=30;
        if(effect->driver) Mtx44_GetTranslation_RowMajor(&effect->kartPos,KartDriver_GetKartRootMtx(effect->driver));
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if(!effect->timers[0]) {
        effect->param[1] -= lbl_806D5794;
        if(effect->param[1] < lbl_806D5770) { DrawEffect_Free(effect); return; }
    }
    effect->vel.y += lbl_806D5798;
    effect->vel.x *= lbl_806D579C;
    effect->rot.z=atan2(effect->vel.x,effect->vel.y);
    if(effect->flags[0]) effect->rot.z=BuildOrientationFromYaw(lbl_806D57A0+effect->rot.z);
    else effect->rot.z=BuildOrientationFromYaw(effect->rot.z-lbl_806D57A0);
    Vec3_Add_DestFirst(&effect->origin,&effect->origin,&effect->vel);
    if(effect->driver) {
        Vec kartPosition, delta;
        Mtx44_GetTranslation_RowMajor(&kartPosition,KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta,&kartPosition,&effect->kartPos);
        Vec3_Add_DestFirst(&effect->offset,&effect->offset,&delta);
        Vec3_Copy(&effect->kartPos,&kartPosition);
    }
    {
        Vec worldDelta;
        Mtx44_TransformVec3_ByValue(&worldDelta,lbl_805DF3D0.world,effect->origin);
        Vec3_Subtract_DestFirst(&worldDelta,&worldDelta,&lbl_805DF3D0.eye);
        Vec3_Add_DestFirst(&effect->pos,&effect->offset,&worldDelta);
    }
    effect->scale=effect->param[0]*effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot,effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if(effect->timers[0]) --effect->timers[0];
    if(effect->timers[1]) --effect->timers[1];
    if(effect->timers[2]) --effect->timers[2];
    if(effect->timers[3]) --effect->timers[3];
    if(FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible=0;
    else effect->slot.visible=1;
}

/* A spinning scrap (one of four sprites by kind 0x3D / 0x3F) that falls,
 * riding along with the kart when it has one. */

extern const float lbl_806D57A4, lbl_806D57A8, lbl_806D577C, lbl_806D57AC, lbl_806D57B0;
extern const float lbl_806D57B4, lbl_806D5770, lbl_806D57B8;
extern unsigned char lbl_806CF310[6], lbl_806CF318[6];
int Rand_RangeIntMax(int max);
int Rand_RangeInt(int lo, int hi);

void Effect_SpinBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (effect->variant) {
        case 0x3D: VfxSlot_BindResourceEx(&effect->slot, lbl_806CF310[Rand_RangeIntMax(4)], 0); break;
        case 0x3F: VfxSlot_BindResourceEx(&effect->slot, lbl_806CF318[Rand_RangeIntMax(4)], 0); break;
        }
        effect->rot.z = lbl_806D577C * Rand_RangeFloat(lbl_806D57A4, lbl_806D57A8);
        effect->param[0] = lbl_806D577C * Rand_RangeFloat(lbl_806D57AC, lbl_806D57B0);
        effect->timers[0] = Rand_RangeInt(0, 15);
        if (effect->driver) {
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &root);
        }
        effect->state = 1;
        effect->step = 0;
        break;
    case 1: break;
    }
    if (!effect->timers[0]) {
        effect->slot.alpha -= lbl_806D57B4;
        if (effect->slot.alpha < lbl_806D5770) { DrawEffect_Free(effect); return; }
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[0]);
    effect->vel.y -= lbl_806D57B8;
    if (!effect->driver) {
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    } else {
        Vec root;
        Vec3_Add_DestFirst(&effect->offset, &effect->offset, &effect->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Add_DestFirst(&effect->pos, &root, &effect->offset);
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* Places an effect and its two children from a matrix: the first child
 * takes the matrix, the second its position and Z scale. */

extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern float Mtx44_GetZAxisScale(float m[4][4]);

void Effect_ApplyParentToChildPair_DcDe(DrawEffect *effect, float matrix[4][4], float alpha) {
    if (effect) {
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        if (effect->children[0]) {
            DbgScene_CopyMatrix3x4Transpose(effect->children[0]->slot.mtx, matrix);
            Vec3_Copy(&effect->children[0]->pos, &effect->pos);
            effect->children[0]->slot.alpha = alpha;
            effect->children[0]->slot.visible = 1;
        }
        if (effect->children[1]) {
            Vec3_Copy(&effect->children[1]->pos, &effect->pos);
            effect->children[1]->scale = Mtx44_GetZAxisScale(matrix);
            effect->children[1]->slot.alpha = alpha;
            effect->children[1]->slot.visible = 1;
            VfxSlot_SetPositionFromVec_ByValue(&effect->children[1]->slot, effect->children[1]->pos);
            VfxSlot_SetScaleUniform(effect->children[1]->scale, &effect->children[1]->slot);
        }
    }
}

/* Parent of two sprites (resource 0x35 with its own matrix, and 0x36). */

void Effect_TwoChild_Res35_36_Init(DrawEffect *effect) {
    int i;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResource(&group->children[i]->slot, 0x35);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x36, 0);
                if (i == 0)
                    VfxSlot_SetMatrixSourceEnabled(&group->children[i]->slot, 1);
                group->children[i]->slot.visible = 0;
            }
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        for (i = 0; i < 2; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
        DrawEffect_Free(effect);
    }
}

/* Places a sprite a little towards the camera; variant 1 also scrolls its
 * texture by the distance it moved. */

extern const float lbl_806D57BC, lbl_806D57C0, lbl_806D57C4;
extern const float lbl_806D5770, lbl_806D5790, lbl_806D57C8;

void Effect_ApplyUvScrollAlong_E4(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    Vec offset;
    float reciprocal;
    if (!effect) return;
    if (effect->variant) {
        float uv = Vec3_DistanceSqrt(&effect->offset, position) / lbl_806D57BC;
        if (0.033333335f < uv) uv = 0.033333335f;
        if (uv < lbl_806D57C4) uv = lbl_806D57C4;
        VfxSlot_SetUVScroll(&effect->slot, uv, lbl_806D5770);
        Vec3_Copy(&effect->offset, position);
    }
    effect->scale = scale;
    Vec3_Copy(&effect->pos, position);
    Vec3_Subtract_DestFirst(&offset, &lbl_805DF3D0.eye, &effect->pos);
    reciprocal = lbl_806D5790 / Vec3_Magnitude_Wrapper(&offset);
    Vec3_Scale((2.0f * scale) * reciprocal, &offset, &offset);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &offset);
    effect->slot.alpha = alpha;
    effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

/* Binds resource 0x31 or 0x34 by variant and hides it; the owner drives it. */

void Effect_BindRes31or34_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) {
            VfxSlot_BindResourceEx(&effect->slot, 0x31, 0);
        } else {
            VfxSlot_BindResourceEx(&effect->slot, 0x34, 0);
        }
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

/* Two sprites turning at different rates around one point; they fade in
 * while the owner keeps the effect on. */

void Effect_TwoChildRotate_FromPhase150(DrawEffect *effect, Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
        if (group->flags[0]) {
            group->param[0] += 0.05f;
            if (1.0f < group->param[0]) group->param[0] = 1.0f;
        } else {
            group->param[0] -= 0.05f;
            if (group->param[0] < 0.0f) group->param[0] = 0.0f;
        }
        group->param[1] += 0.0033333334f;
        if (1.0f < group->param[1]) group->param[1] -= 1.0f;
        { int i; for (i = 0; i < 2; ++i) {
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, position);
                if (i == 0) group->children[i]->rot.z = -18.849552f * group->param[1];
                else group->children[i]->rot.z = -31.41592f * group->param[1];
                group->children[i]->scale = scale;
                group->children[i]->slot.alpha = group->param[0] * alpha;
                group->children[i]->slot.visible = 1;
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
                VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
            }
        } }
    }
}

/* Parent of the two turning sprites (resources 0x3C and 0x3D). */

extern const float lbl_806D5770;

void Effect_TwoChild_Res3C_3D_Init(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3C, 0);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x3D, 0);
                group->children[i]->slot.visible = 0;
            }
        }
        group->param[0] = lbl_806D5770;
        group->param[1] = lbl_806D5770;
        group->flags[0] = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        group->children[0] = 0;
        group->children[1] = 0;
        DrawEffect_Free(effect);
    }
}

/* Shows the opening animation (resource 0x5A, frame from the phase) or,
 * once the phase is full, the looping one (0x5B) at a matrix. */

extern const float lbl_806D5790, lbl_806D5784, lbl_806D5770;
extern void VfxSlot_Release(void *slot);
extern void VfxSlot_SetAnimFrame(void *slot, float frame);

void Effect_BindRes5Aor5B_AnimSpeed(DrawEffect *effect, float matrix[4][4], float phase) {
    if (effect) {
        if (phase < lbl_806D5790) {
            if ((unsigned char)effect->slot.resource != 0x5A) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5A);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
            }
            VfxSlot_SetAnimFrame(&effect->slot, lbl_806D5784 * phase);
            VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5770);
        } else {
            if ((unsigned char)effect->slot.resource != 0x5B) {
                VfxSlot_Release(&effect->slot);
                VfxSlot_BindResource(&effect->slot, 0x5B);
                VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
                VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5790);
            }
        }
        if (phase != lbl_806D5770) effect->slot.visible = 1;
        else effect->slot.visible = 0;
        DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
        Mtx44_GetTranslation_ColMajor(&effect->pos, matrix);
        effect->scale = lbl_806D5790;
    }
}

/* An invisible effect that keeps the looping sound 0xC2 at its position. */

extern int SoundMgr_CountActiveSEInstances(int sound);
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);
extern void SoundMgr_PlaySE_WithChannel(int sound, Vec position, int channel);
void SoundMgr_StopSE_OrSpecial(int id, int handle);

void Effect_SeC2_PositionalUpdate(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        effect->slot.visible = 0;
        effect->timers[0] = 0;
        effect->flags[0] = -1;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        if (effect->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xC2, effect->flags[0]);
            effect->flags[0] = -1;
        }
        DrawEffect_Free(effect);
        return;
    }
    if (effect->flags[0] < 0) {
        effect->flags[0] = SoundMgr_CountActiveSEInstances(0xC2);
        if (effect->flags[0] >= 0)
            SoundMgr_PlaySE_Positional(0xC2, effect->pos, effect->flags[0]);
    } else {
        SoundMgr_PlaySE_WithChannel(0xC2, effect->pos, effect->flags[0]);
    }
}

/* A disc turning about its axis, tilted and turned towards the camera. */

extern const float lbl_806D5790, lbl_806D57D8, lbl_806D57DC, lbl_806D57E0, lbl_806D57E4;

extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);

void Effect_BuildYawPitchScaleMtx_48(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        float matrix[4][4];
        Vec delta;
        Vec *camera;
        float yaw;
        Vec3_Copy(&effect->pos, position);
        camera = &lbl_805DF3D0.eye;
        Vec3_Subtract_DestFirst(&delta, camera, &effect->pos);
        Vec3_Scale(lbl_806D57D8 * (lbl_806D5790 / Vec3_Magnitude_Wrapper(&delta)), &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        effect->scale = lbl_806D57D8 * scale;
        effect->slot.alpha = alpha;
        effect->slot.visible = 1;
        effect->param[0] = BuildOrientationFromYaw(lbl_806D57DC + effect->param[0]);
        yaw = BuildOrientationFromYaw(lbl_806D57E0 + Vec3_HorizontalYawTo(&effect->pos, camera));
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
        Matrix4_PreMultiplyRotY(effect->param[0], matrix, matrix);
        Matrix4_PreMultiplyRotX(lbl_806D57E4, matrix, matrix);
        Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
        Mtx44_Translate(matrix, matrix, effect->pos);
        DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
    }
}

/* Binds resource 0x25 with its own matrix and hides it; the owner drives it. */

void Effect_BindRes25_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x25);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->param[0] = lbl_806D5770;
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (effect->finished) {
        DrawEffect_Free(effect);
    }
}

/* Places an effect, its two sprites and the spark spray it owns. */

extern const float lbl_806D57E8;
extern void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, Vec position, float scale, float alpha);

void Effect_TwoChildPlace_AndForward_E4(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
        Vec3_Copy(&effect->pos, position);
        effect->scale = lbl_806D57E8 * scale;
        effect->slot.alpha = alpha;
        { int i; for (i = 0; i < 2; ++i) {
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, &effect->pos);
                group->children[i]->scale = effect->scale;
                group->children[i]->slot.alpha = effect->slot.alpha;
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                group->children[i]->slot.visible = 1;
            }
        } }
        Effect_SparkSpray_PlaceChildren(group->children[2], *position, scale, alpha);
    }
}

/* Parent of two sprites (resources 0x26 and 0x27) and a spark spray. */

extern void Effect_SparkSprayCompound_Update(DrawEffect *effect);

void Effect_SparkSprayCompound_Init(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                if (i == 0)
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x26, 0);
                else
                    VfxSlot_BindResourceEx(&group->children[i]->slot, 0x27, 0);
                group->children[i]->slot.visible = 0;
            }
        }
        group->children[2] = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        if (group->children[2]) {
            Vec3_Copy(&group->children[2]->pos, &effect->pos);
            group->children[2]->variant = 1;
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        DrawEffect_Free(group->children[2]);
        group->children[0] = 0;
        group->children[1] = 0;
        group->children[2] = 0;
        DrawEffect_Free(effect);
    }
}

/* Four sprites (resources 0x65..0x68) that flash one after another on a kart. */

void Effect_FourSpark_Res65_68_Update(DrawEffect *effect) {
    int i;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    Vec root;
    if(group->driver) Mtx44_GetTranslation_RowMajor(&root,KartDriver_GetKartRootMtx(group->driver));
    switch(effect->state) {
    case 0:
        for(i=0;i<4;++i) {
            group->children[i]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[i]) {
                switch(i) {
                case 0: VfxSlot_BindResourceEx(&group->children[i]->slot,0x68,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[i]->slot,0x65,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[i]->slot,0x66,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[i]->slot,0x67,0); break;
                }
            }
        }
        effect->scale *= 0.8f;
        if(group->driver) Vec3_Subtract_DestFirst(&group->offset,&effect->pos,&root);
        group->param[0]=0.0f;
        ++effect->state;
        break;
    case 1: break;
    }
    group->param[0] += 1.0f;
    if(24.0f < group->param[0]) {
        for(i=0;i<4;++i) { DrawEffect_Free(group->children[i]); group->children[i]=0; }
        DrawEffect_Free(effect);
        return;
    }
    if(group->driver) Vec3_Add_DestFirst(&effect->pos,&root,&group->offset);
    if(FinalLapCoinJump_CheckActiveForObject(group->driver)) effect->slot.visible=0;
    else effect->slot.visible=1;
    for(i=0;i<4;++i) {
        if(group->children[i]) {
            switch((unsigned char)group->children[i]->slot.resource) {
            case 0x68: {
                float t=group->param[0] / 6.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=3.141592f*t;
                    group->children[i]->scale=t*effect->scale;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x65: {
                float t=(group->param[0]-6.0f)/6.0f;
                if(0.0f<=t && t<=1.0f) {
                    float threshold;
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    threshold=0.3f;
                    group->children[i]->rot.z=3.141592f*t;
                    group->children[i]->scale=effect->scale;
                    if(t<threshold) group->children[i]->scale *= t/threshold;
                    else group->children[i]->scale *= 1.0f-(t-threshold)/0.7f;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x66: {
                float t=(group->param[0]-12.0f)/6.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=1.570796f*t;
                    group->children[i]->scale=1.5f*effect->scale;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            case 0x67: {
                float t=(group->param[0]-12.0f)/12.0f;
                if(0.0f<=t && t<=1.0f) {
                    Vec3_Copy(&group->children[i]->pos,&effect->pos);
                    group->children[i]->rot.z=6.283184f*t;
                    group->children[i]->scale=(0.6f*(1.0f+2.0f*t))*effect->scale;
                    group->children[i]->slot.alpha=1.0f-0.5f*t;
                    VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                    VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                    VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                    group->children[i]->slot.visible=effect->slot.visible;
                } else group->children[i]->slot.visible=0;
                break;
            }
            }
        }
    }
}

/* A ground mark (resource 0x3A) that follows a kart and lies on the road. */

extern const float lbl_806D5790,lbl_806D5770,lbl_806D578C,lbl_806D580C,lbl_806D5810,lbl_806D57B8,lbl_806D5814,lbl_806D5818;
extern void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *y, int flag);

void Effect_KartTrailRes3A_Update(DrawEffect *effect) {
 float root[4][4];
 float inverse[4][4];
 float matrix[4][4];
 Mtx_TransposeToMtx44(root,KartDriver_GetKartRootMtx(effect->driver));
 switch(effect->state) {
 case 0: {
  VfxSlot_BindResource(&effect->slot,0x3A);
  VfxSlot_SetMatrixSourceEnabled(&effect->slot,1);
  Mtx44_Inverse_GaussJordan(inverse,root);
  Mtx44_TransformVec3_ByValue(&effect->offset,inverse,effect->pos);
  effect->slot.alpha=lbl_806D5790;
  effect->param[0]=lbl_806D5770;
  effect->timers[0]=10;
  ++effect->state;
  break;
 }
 case 1: break;
 }
 if(effect->timers[0]==0) {
  effect->slot.alpha-=lbl_806D578C;
  if(effect->slot.alpha<lbl_806D5770) {DrawEffect_Free(effect);return;}
 }
 Mtx44_TransformVec3_ByValue(&effect->pos,root,effect->offset);
 if(ItemObject_GetGroundTypeAt(effect->pos,&effect->pos.y,0)) {
  effect->rot.x=Item_ProbeForwardGroundPitch(effect->pos,lbl_806D5770,lbl_806D580C,lbl_806D5770);
  effect->rot.z=Item_ProbeLateralGroundPitch(effect->pos,lbl_806D5770,lbl_806D580C,lbl_806D5770);
  effect->pos.y+=lbl_806D5810;
 }
 effect->param[0]+=lbl_806D57B8;
 effect->scale=lbl_806D5814*effect->param[0];
 Matrix4_Identity(matrix);
 Matrix4_PreMultiplyRotX(lbl_806D5818, matrix, matrix);
 Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
 Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
 Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
 Mtx44_Translate(matrix,matrix,effect->pos);
 DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx,matrix);
 if(FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible=0;
 else effect->slot.visible=1;
 if(effect->timers[0]) --effect->timers[0];
 if(effect->timers[1]) --effect->timers[1];
 if(effect->timers[2]) --effect->timers[2];
 if(effect->timers[3]) --effect->timers[3];
}

/* The glitter around a coin: two rings, two sparkles and, on the big one,
 * a turning halo. */

void CoinJumpFx_UpdateParticleGrid(DrawEffect *effect,const Vec *position,float scale,float alpha) {
    if(effect) {
        float particleScale=1.8f*scale;
        DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
        DrawEffect *child;
        int i;
        int j;
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                if (group->children[index]) {
                    child = group->children[index];
                    Vec3_Copy(&child->pos,position);
                    child->scale=particleScale;
                    child->slot.alpha=alpha;
                    if(i==0) {
                        group->param[index]+=0.5f;
                        if(90.0f<group->param[index]) group->param[index]-=90.0f;
                        child->rot.z=BuildOrientationFromYaw(0.017453288659453392f*((-6.0f)*group->param[index]));
                        child->scale*=(-0.006666666828095913f)*group->param[index]+1.0f;
                        if(0.0f<=group->param[index] && group->param[index]<=15.0f)
                            child->slot.alpha*=0.06666667014360428f*group->param[index];
                        else if(15.0f<=group->param[index] && group->param[index]<=70.0f) { }
                        else if(70.0f<=group->param[index] && group->param[index]<=90.0f)
                            child->slot.alpha*=(-0.05f)*(group->param[index]-70.0f)+1.0f;
                    } else {
                        Vec delta;
                        float inv;
                        group->param[index]+=0.5f;
                        if(60.0f<group->param[index]) group->param[index]-=60.0f;
                        Vec3_Subtract_DestFirst(&delta,&lbl_805DF3D0.eye,&child->pos);
                        inv=1.0f/Vec3_Magnitude_Wrapper(&delta);
                        Vec3_Scale(scale*(5.0f*inv), &delta, &delta);
                        Vec3_Add_DestFirst(&child->pos,&child->pos,&delta);
                        if(0.0f<=group->param[index] && group->param[index]<=30.0f)
                            child->scale*=(-0.0033333341125398874f)*group->param[index]+1.0f;
                        else child->scale*=(-0.026666665449738503f)*(group->param[index]-30.0f)+0.9f;
                        if(0.0f<=group->param[index] && group->param[index]<=15.0f)
                            child->slot.alpha*=0.06666667014360428f*group->param[index];
                    }
                    VfxSlot_SetPositionFromVec_ByValue(&child->slot,child->pos);
                    VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                    VfxSlot_SetScaleUniform(child->scale, &child->slot);
                    child->slot.visible=1;
                }
            }
        }
        if(effect->variant) {
            child=group->children[4];
            if(child) {
                Vec delta;
                float inv;
                Vec3_Copy(&child->pos,position);
                child->scale=1.2f*scale;
                child->slot.alpha=alpha;
                group->param[4]+=1.0f;
                if(360.0f<group->param[4]) group->param[4]-=360.0f;
                Vec3_Subtract_DestFirst(&delta,&lbl_805DF3D0.eye,&child->pos);
                inv=1.0f/Vec3_Magnitude_Wrapper(&delta);
                Vec3_Scale(scale*(6.0f*inv), &delta, &delta);
                Vec3_Add_DestFirst(&child->pos,&child->pos,&delta);
                child->rot.z=BuildOrientationFromYaw(0.017453288659453392f*(-group->param[4]));
                VfxSlot_SetPositionFromVec_ByValue(&child->slot,child->pos);
                VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                VfxSlot_SetScaleUniform(child->scale, &child->slot);
                child->slot.visible=1;
            }
        }
    }
}

/* Spawns the sprites CoinJumpFx_UpdateParticleGrid places. */

extern const float lbl_806D5770, lbl_806D577C, lbl_806D5780, lbl_806D5784, lbl_806D5790, lbl_806D5798, lbl_806D57D8, lbl_806D57F4;
extern const float lbl_806D5810, lbl_806D5814, lbl_806D581C, lbl_806D5820, lbl_806D5824, lbl_806D5828, lbl_806D582C, lbl_806D5830, lbl_806D5834, lbl_806D5838, lbl_806D583C, lbl_806D5840, lbl_806D5844, lbl_806D5848, lbl_806D584C;

void CoinJumpFx_SpawnSlots(DrawEffect *effect) {
    int i,j;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    switch(effect->state) {
    case 0:
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                group->children[index]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
                if(group->children[index]) {
                    if(i==0) VfxSlot_BindResourceEx(&group->children[index]->slot,0x2B,0);
                    else VfxSlot_BindResourceEx(&group->children[index]->slot,0x2A,0);
                    group->children[index]->slot.visible=0;
                    switch(index) {
                    case 0: group->param[index]=lbl_806D5770; break;
                    case 1: group->param[index]=lbl_806D5814; break;
                    case 2: group->param[index]=lbl_806D5770; break;
                    case 3: group->param[index]=lbl_806D5780; break;
                    }
                }
            }
        }
        if(effect->variant) {
            group->children[4]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[4]) {
                VfxSlot_BindResourceEx(&group->children[4]->slot,0x2C,0);
                VfxSlot_SetUVScroll(&group->children[4]->slot,lbl_806D5770,lbl_806D584C);
                group->children[4]->slot.visible=0;
                group->param[4]=lbl_806D5770;
            }
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if(effect->finished) {
        for(i=0;i<2;++i) {
            for(j=0;j<2;++j) {
                int index=i*2+j;
                DrawEffect_Free(group->children[index]);
                group->children[index]=0;
            }
        }
        if(effect->variant) {
            DrawEffect_Free(group->children[4]);
            group->children[4]=0;
        }
        DrawEffect_Free(effect);
    }
}

