/* EffectVfx84_85_BoostChargeRing_Tick (0x800C0C7C): boost-charge spark
 * (resource 0x84/0x85) placed behind the kart around yaw +0x150, thrown
 * upward/backward in kart space; it rides with the kart, sinks and fades
 * after 10 frames. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D51E4; /* -20.0 */
extern const float lbl_806D51EC; /* 0.6 */
extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5248; /* 1.5 */
extern const float lbl_806D5250; /* -45.0 */
extern const float lbl_806D5280; /* 0.4 */
extern const float lbl_806D5338; /* 7.0 */
extern const float lbl_806D5388; /* -5.0 */
extern const float lbl_806D538C; /* 9.0 */
extern const float lbl_806D5390; /* 0.09 */
extern int Rand_RangeIntMax(int max);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

static inline void SetPosition(void *slot, Vec pos)
{
    VfxSlot_SetPositionFromVec(slot, &pos);
}

void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *self)
{
    float kart[4][4];
    Vec origin;
    float yaw;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(16) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        yaw = BuildOrientationFromYaw(lbl_806D521C * Rand_RangeFloat(lbl_806D5388, lbl_806D51CC) + self->param[0]);
        GetSpawnPosition(&self->offset, lbl_806D51C0, lbl_806D51BC, Rand_RangeFloat(lbl_806D5338, lbl_806D538C));
        Vec2_RotateY(&self->offset, &self->offset, yaw);
        Mtx44_TransformVec3(&self->offset, kart, self->offset);
        Vec3_Subtract_DestFirst(&self->offset, &self->offset, &origin);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D51C4, lbl_806D5248));
        Vec2_RotateX(&self->vel, &self->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5250, lbl_806D51E4));
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        Mtx44_TransformVec3(&self->vel, kart, self->vel);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->scale = Rand_RangeFloat(lbl_806D5280, lbl_806D51EC);
        self->slot.alpha = lbl_806D51C4;
        self->timers[0] = 10;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D51D4;
        if (self->slot.alpha < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= lbl_806D5390;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &origin, &self->offset);
    SetPosition(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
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
