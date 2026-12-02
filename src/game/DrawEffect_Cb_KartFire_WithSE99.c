/* DrawEffect_Cb_KartFire_WithSE99 (0x800B72FC): kart fire effect. It keeps
 * a two-child flame on the kart's joint 15, pulled toward the camera, and
 * loops SE 0x99 while the kart's 0x1000000000000000 state bit is set. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

#include "game/types/CameraView.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D5200; /* 10.0 */
extern CameraView lbl_805DF3D0;
extern void Effect_TwoChild_Res3C_3D_Init(unsigned char *e);
#ifdef __MWERKS__
extern void Effect_TwoChildRotate_FromPhase150(void *fx, Vec pos, float size, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildRotate_FromPhase150(void *, Vec *, float, float);
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(void *fx, Vec pos, float size, float alpha) { Effect_TwoChildRotate_FromPhase150(fx, &pos, size, alpha); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif
extern float KartCharacterParam_GetFxSizeFactor(void *driver);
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
            *(signed char *)(self->child + 0xC9) = 1;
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

        *(signed char *)(self->child + 0x190) = on;
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(self->driver, 0xF));
        Vec3_Subtract_DestFirst(&d, &lbl_805DF3D0.eye, &pos);
        Vec3_Scale(&d, &d, lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)));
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
