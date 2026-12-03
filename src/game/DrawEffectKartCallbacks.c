#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/CameraView.h"
#include "game/DrawEffectWheelPairState.h"
#include "game/types/PhaseTable.h"

/* DrawEffect_Cb_BurstSpawner_30Frame (0x800B69C4): over 30 frames, spawns
 * a burst of explosion pieces at the kart's joint 15 every 5 frames (four
 * on the first wave, one afterwards), coloured by variant. */

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5220; /* -180.0 */
extern const float lbl_806D5224; /* 180.0 */
extern const float lbl_806D5230; /* -1.0 */
extern unsigned char KartFxExhaustRay_rodata_80329E20[];
extern void Effect_ExplosionPiece_Update(unsigned char *e);

void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *self)
{
    unsigned char *tbl = KartFxExhaustRay_rodata_80329E20;

    switch (self->state) {
    case 0:
        self->timers[0] = 30;
        self->timers[1] = 0;
        self->flags[0] = 0;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[1] == 0) {
        int n = 4;
        int i;

        if (self->flags[0]) {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e == 0) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&e->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
            e->pos.x += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.y += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.z += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, lbl_806D51E8);
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            Vec2_RotateY(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            e->flags[0] = 0;
            e->flags[1] = 2;
            e->flags[2] = 0;
            e->flags[3] = 1;
            e->driver = self->driver;
            switch (self->variant) {
            case 0:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x664));
                break;
            case 1:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x670));
                break;
            case 2:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x67C));
                break;
            }
        }
        self->flags[0] = 1;
        self->timers[1] = 5;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartTrail_Bind3E (0x800B6C24): scrolling trail (resource
 * 0x3E) on kart joint 15. It fades in while the driver's item-effect flag
 * 0x02000000 is set and fades out otherwise. It is pulled 10 units towards
 * the camera. */

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51D8; /* 0.05 */
extern const float lbl_806D5200; /* 10.0 */
extern const float lbl_806D5238; /* -1/30 */
extern CameraView lbl_805DF3D0;
extern void VfxSlot_SetUVScroll(void *slot, float u, float v);
extern float KartCharacterParam_GetFxSizeFactor(void *driver);

void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *self)
{
    Vec d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(&self->slot, lbl_806D51C0, lbl_806D5238);
        self->scale = lbl_806D51C4;
        self->slot.alpha = lbl_806D51C0;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->driver->itemBus->mask & 0x02000000ULL) {
        self->slot.alpha += lbl_806D51D8;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= lbl_806D51D8;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }

    self->scale = lbl_806D51BC * KartCharacterParam_GetFxSizeFactor(self->driver);
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
    Vec3_Subtract_DestFirst(&d, &lbl_805DF3D0.eye, &self->pos);
    Vec3_Scale(lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)), &d, &d);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &d);

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *self)
{
    float root[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x63);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->driver->itemBus->mask & 0x40000000ULL) {
        self->slot.alpha += 0.1f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    if (self->slot.alpha != lbl_806D51C0) {
        self->slot.visible = 1;
    } else {
        self->slot.visible = 0;
    }
    if (self->slot.visible) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KartItemStatus_Bind0C (0x800B6FA0): per-character item
 * status overlay (resource 0xC) on the kart's root matrix. It scrolls its
 * UVs in bursts with random pauses and fades in while the driver's 0x400000
 * status flag is set. */

extern Vec DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[11];
extern int Rand_RangeInt(int lo, int hi);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern double sin(double x);

void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0xC);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 0.0f;
        switch ((unsigned int)self->driver->chara) {
        case 0: self->variant = 0; break;
        case 1: self->variant = 1; break;
        case 5: self->variant = 2; break;
        case 4: self->variant = 3; break;
        case 2: self->variant = 4; break;
        case 3: self->variant = 5; break;
        case 7: self->variant = 6; break;
        case 6: self->variant = 7; break;
        case 8: self->variant = 8; break;
        case 9: self->variant = 9; break;
        case 10: self->variant = 10; break;
        }
        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->flags[0] = -1;
        self->flags[1] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[0] == 0) {
        if (1.0f <= self->param[0]) {
            VfxSlot_SetUVScroll(&self->slot, 0.0f, 0.0f);
            self->param[0] = 0.0f;
            self->timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->param[0] += 0.06666667f;
            VfxSlot_SetUVScroll(&self->slot, -0.06666667f, -0.06666667f);
        }
        {
            float s = sin(0.017453289f * (180.0f * self->param[0]));
            float k = 0.6f * s + 1.0f;
            GetSpawnPosition(&self->slot.color, k, k, k);
        }
    }
    if (self->driver->itemBus->mask & 0x400000ULL) {
        self->slot.alpha += 0.05f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].x, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].y,
                        DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    self->scale = 1.0f;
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

/* DrawEffect_Cb_KartFire_WithSE99 (0x800B72FC): kart fire effect. It keeps
 * a two-child flame on the kart's joint 15, pulled toward the camera, and
 * loops SE 0x99 while the kart's 0x1000000000000000 state bit is set. */

extern void Effect_TwoChild_Res3C_3D_Init(unsigned char *e);
#ifdef __MWERKS__
extern void Effect_TwoChildRotate_FromPhase150(void *fx, Vec pos, float size, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildRotate_FromPhase150(void *, Vec *, float, float);
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(void *fx, Vec pos, float size, float alpha) { Effect_TwoChildRotate_FromPhase150(fx, &pos, size, alpha); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern signed char SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif

void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *self)
{
    int on;

    switch (self->state) {
    case 0:
        self->child = DrawEffect_SpawnDirect(Effect_TwoChild_Res3C_3D_Init);
        if (self->child != 0) {
            Effect_TwoChild_Res3C_3D_Init(self->child);
        }
        self->flags[0] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x99, self->flags[0]);
            self->flags[0] = -1;
        }
        if (self->child != 0) {
            self->children[0]->finished = 1;
        }
        self->child = 0;
        DrawEffect_Free(self);
        return;
    }

    on = 0;
    if (self->driver->itemBus->mask & 0x1000000000000000ULL) {
        on = 1;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->child != 0) {
        Vec pos;
        Vec d;
        float size;

        self->children[0]->flags[0] = on;
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(self->driver, 0xF));
        Vec3_Subtract_DestFirst(&d, &lbl_805DF3D0.eye, &pos);
        Vec3_Scale(lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)), &d, &d);
        Vec3_Add_DestFirst(&pos, &pos, &d);
        size = KartCharacterParam_GetFxSizeFactor(self->driver);
        if (self->slot.visible) {
            Effect_TwoChildRotate_FromPhase150(self->child, pos, size, lbl_806D51C4);
        } else {
            Effect_TwoChildRotate_FromPhase150(self->child, pos, size, lbl_806D51C0);
        }
        Vec3_Copy(&self->pos, &pos);
    }
    if (on) {
        if (self->flags[0] < 0) {
            self->flags[0] = SoundMgr_CountActiveSEInstances(0x99);
            if (self->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x99, self->pos, self->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x99, self->pos, self->flags[0]);
        }
    } else if (self->flags[0] >= 0) {
        SoundMgr_StopSE_OrSpecial(0x99, self->flags[0]);
        self->flags[0] = -1;
    }
}

/* DrawEffect_Cb_WheelSpark_Bind4D (0x800B75B8): wheel spark (resource 0x4D)
 * shot out behind a rear wheel joint (2 or 3 by variant) in kart space,
 * with a little random drift; it sinks and fades out after 10 frames.
 *
 * The local `joints` initializer is the TU's own .sdata2 at 0x806D51B4
 * (4 mod 8: SDATA2_ALIGN4_TUS), and the 0.0f literal is redirected to the
 * shared pool's lbl_806D51C0 by postprocess_sdata2.py, with its stray 4 bytes
 * trimmed by postprocess_sdata2_trim.py. */

extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D51EC; /* 0.6 */
extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D5210; /* -10.0 */
extern const float lbl_806D5228; /* 1.2 */
extern const float lbl_806D5244; /* 0.25 */
extern const float lbl_806D5248; /* 1.5 */
extern const float lbl_806D524C; /* -50.0 */
extern const float lbl_806D5250; /* -45.0 */
extern const float lbl_806D5254; /* -2.0 */
extern const float lbl_806D5258; /* 0.07 */
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

static inline void SetPosV(void *slot, Vec v) { VfxSlot_SetPositionFromVec(slot, &v); }

void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;
    Vec dir;

    switch (self->state) {
    case 0: {

        VfxSlot_BindResourceEx(&self->slot, 0x4D, 0);
        self->param[0] = lbl_806D51C4;
        self->param[1] = lbl_806D5244 * Rand_RangeFloat(lbl_806D51E8, lbl_806D5248);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, lbl_806D51EC * Rand_RangeFloat(lbl_806D5208, lbl_806D5228));
        Vec2_RotateX(&self->vel, &self->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D524C, lbl_806D5250));
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D521C * (lbl_806D5224 + Rand_RangeFloat(lbl_806D5210, lbl_806D5200)));
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
        dir = self->vel;
        Mtx44_TransformVec3(&self->vel, m, &dir);
        Mtx44_GetTranslation_ColMajor(&origin, m);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->offset.x = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.y = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.z = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->timers[0] = 10;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[0] -= lbl_806D51D4;
        if (self->param[0] < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= lbl_806D5258;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    {
        int joints[2] = {2, 3};
        Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(self->driver, joints[self->variant]));
        Vec3_Add_DestFirst(&self->pos, &wheel, &self->offset);
    }
    self->scale = self->param[0] * self->param[1];
    SetPosV(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartItem_Bind6E_3Phase (0x800B7864): puff (resource 0x6E)
 * thrown off one rear wheel (self->variant picks the side), drifting in the
 * kart's local frame. Phase 1 fades it in, phase 2 fades it out. */

extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);

void DrawEffect_Cb_KartItem_Bind6E_3Phase(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    float m[4][4];
    Vec trans;
    Vec local;
    Vec cur;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6E, 0);
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 3));
        }
        self->param[0] = 1.0f;
        self->param[1] = 0.2f * Rand_RangeFloat(0.5f, 1.5f);
        self->param[2] = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[3] = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.2f * Rand_RangeFloat(0.5f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-90.0f, 0.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(90.0f, 180.0f));
        if (self->variant != 0) {
            self->vel.x *= -1.0f;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        self->offset.z = self->offset.z - 3.0f;
        self->state++;
        break;
    case 1:
        self->param[0] += 0.3f;
        if (1.0f <= self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->param[2] += 0.3f;
        if (1.0f <= self->param[2]) {
            self->param[2] = 1.0f;
        }
        if (1.0f <= self->param[0] && 1.0f <= self->param[2]) {
            self->state++;
        }
        break;
    case 2:
        self->param[0] += 0.005f;
        self->param[2] -= 0.05f;
        if (self->param[2] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.003f;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
    cur = self->offset;
    Mtx44_TransformVec3(&self->pos, m, &cur);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
    self->scale = 3.0f * (self->param[0] * self->param[1]);
    self->slot.alpha = self->param[2];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *self)
{
    int side;
    int i;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 4; i++) {
            DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartItem_Bind6E_3Phase);
            if (e != 0) {
                e->variant = (unsigned char)side;
                e->driver = self->driver;
            }
        }
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_KartWheel_DualSpawn (0x800B7C9C): parent of two wheel
 * children (DrawEffect_KartWheel_TripleChildSpawn), one per rear wheel.
 * It fades in while the driver has status flag 8 or 0x10 set, spins at a
 * random rate and drives both children each frame. */

extern const PhaseTable DrawEffect_Cb_KartWheel_DualSpawn_rodata_8032A6D4;
extern void DrawEffect_KartWheel_TripleChildSpawn(unsigned char *self);
extern void DrawEffect_KartWheel_TripleChildUpdate(unsigned char *child, Vec *pos, float scale, float alpha);

static inline float sinf(float x)
{
    return sin(x);
}

static inline unsigned char has_flag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char result;

    if ((st->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *self)
{
    WheelPairState *d = (WheelPairState *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        d->children[0] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        d->children[1] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        self->slot.alpha = 0.0f;
        d->angle = 0.0f;
        d->speed = 0.0f;
        d->timers[0] = 0;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (d->children[0] != 0) {
            *(signed char *)(d->children[0] + 0xC9) = 1;
        }
        if (d->children[1] != 0) {
            *(signed char *)(d->children[1] + 0xC9) = 1;
        }
        d->children[0] = 0;
        d->children[1] = 0;
        DrawEffect_Free(self);
        return;
    }
    {
        ItemEffectBus *st = *(ItemEffectBus **)(d->driver + 0x304);
        int active = 0;
        if (has_flag(st, 8ULL)) {
            active = 1;
        }
        if (st->mask & 0x10ULL) {
            active = 1;
        }
        if (active != 0) {
            self->slot.alpha += 0.1f;
            if (1.0f < self->slot.alpha) {
                self->slot.alpha = 1.0f;
            }
        } else {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                self->slot.alpha = 0.0f;
            }
        }
    }
    if (d->timers[0] == 0) {
        d->speed = 0.017453289f * Rand_RangeFloat(1.0f, 6.0f);
        d->timers[0] = Rand_RangeInt(30, 60);
    }
    d->angle = BuildOrientationFromYaw(d->angle + d->speed);
    if (FinalLapCoinJump_CheckActiveForObject(d->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    for (i = 0; i < 2; i++) {
        if (d->children[i] != 0) {
            Vec wheel;
            PhaseTable offs;
            Vec local;
            Vec local2;
            float k;
            if (i == 0) {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 2));
            } else {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 3));
            }
            offs = DrawEffect_Cb_KartWheel_DualSpawn_rodata_8032A6D4;
            k = 0.8f * ((1.0f + sinf(BuildOrientationFromYaw(d->angle + offs.v[i]))) / 2.0f) + 0.2f;
            if (self->slot.visible) {
                local = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &local, 0.9f, self->slot.alpha * k);
            } else {
                local2 = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &local2, 0.9f, 0.0f);
            }
            *(float *)(d->children[i] + 0x150) += 0.007142857f;
            if (1.0f < *(float *)(d->children[i] + 0x150)) {
                *(float *)(d->children[i] + 0x150) -= 1.0f;
            }
        }
    }
    DrawEffect_TickTimer(&d->timers[0]);
    DrawEffect_TickTimer(&d->timers[1]);
    DrawEffect_TickTimer(&d->timers[2]);
    DrawEffect_TickTimer(&d->timers[3]);
}

