/* EffectVfx4E_TextSplash_Tick (0x800C3124): ground-aligned text splash
 * (resource 0x4E). It pops in with a sine overshoot, re-aligns to the
 * ground slope whenever it moves, and shrinks or fades on finish. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5400; /* 0.0 */
extern const float lbl_806D5424; /* 1.0 */
extern const float lbl_806D5464; /* pi / 2 */
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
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
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float angle);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float angle);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern double sin(double x);

void EffectVfx4E_TextSplash_Tick(DrawEffect *self)
{
    float m[4][4];
    int dirty = 0;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x4E);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->param[0] = 0.0f;
        SoundMgr_PlaySE_Positional(0x8F, self->pos, 0);
        self->state++;
        dirty = 1;
    case 1:
        if (self->pos.x != self->offset.x || self->pos.y != self->offset.y || self->pos.z != self->offset.z) {
            ItemObject_GetGroundTypeAt(self->pos, &self->pos.y, 0);
            self->rot.x = Item_ProbeForwardGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->pos.y += 1.0f;
            Vec3_Copy(&self->offset, &self->pos);
            dirty = 1;
        }
        if (lbl_806D5424 != self->param[0]) {
            self->param[0] += 0.01f;
            if (lbl_806D5424 < self->param[0]) {
                self->param[0] = lbl_806D5424;
            }
            self->scale = 4.5f * (float)sin(0.017453289f * (90.0f * self->param[0]));
            dirty = 1;
        }
        switch (self->finished) {
        case 1:
            self->state = 2;
            self->step = 0;
            break;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->param[0] = 0.0f;
            self->param[1] = self->scale;
            self->step++;
        case 1:
            break;
        }
        self->param[0] += 0.06f;
        if (1.0f < self->param[0]) {
            DrawEffect_Free(self);
            return;
        }
        {
            float s = sin(lbl_806D5464 * self->param[0]);
            self->scale = self->param[1] * (1.0f - s);
        }
        dirty = 1;
        break;
    case 3:
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (dirty) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyRotZ(m, m, self->rot.z);
        Matrix4_PreMultiplyRotX(m, m, self->rot.x);
        Mtx44_Translate(m, m, self->pos);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
