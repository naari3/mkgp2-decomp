/* FinalLapCoinJump_Tick (0x800B5694): drives the coin-jump particle grid
 * on the kart's joint 13 while the kart's 0x400000000000 state bit is set,
 * fading it in/out with a looping SE 0x9F. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51D8; /* 0.05 */
extern const float lbl_806D51EC; /* 0.6 */
extern void CoinJumpFx_SpawnSlots(unsigned char *e);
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
extern void KartDriver_GetJoint13_WorldPos(Vec *out, void *kart);
extern float KartFxParam_GetConst1p5(void *kart);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void CoinJumpFx_UpdateParticleGrid(void *fx, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void CoinJumpFx_UpdateParticleGrid(void *, Vec *, float, float);
static inline void CoinJumpFx_UpdateParticleGrid_ByValue(void *fx, Vec pos, float scale, float alpha) { CoinJumpFx_UpdateParticleGrid(fx, &pos, scale, alpha); }
#define CoinJumpFx_UpdateParticleGrid CoinJumpFx_UpdateParticleGrid_ByValue
#endif

void FinalLapCoinJump_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        self->child = DrawEffect_SpawnDirect(CoinJumpFx_SpawnSlots);
        if (self->child != 0) {
            *(unsigned int *)(self->child + 0x10) = 1;
        }
        self->slot.alpha = 0.0f;
        self->flags[0] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (self->child != 0) {
            *(signed char *)(self->child + 0xC9) = 1;
        }
        self->child = 0;
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->flags[0]);
            self->flags[0] = -1;
        }
        DrawEffect_Free(self);
        return;
    }

    if (self->driver->itemBus->mask & 0x400000000000ULL) {
        self->slot.alpha += lbl_806D51D8;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        if (self->flags[0] < 0) {
            self->flags[0] = SoundMgr_CountActiveSEInstances(0x9F);
            if (self->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x9F, self->pos, self->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9F, self->pos, self->flags[0]);
        }
    } else {
        self->slot.alpha -= lbl_806D51D8;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->flags[0]);
            self->flags[0] = -1;
        }
    }

    KartDriver_GetJoint13_WorldPos(&self->pos, self->driver);
    self->scale = lbl_806D51EC * KartFxParam_GetConst1p5(self->driver);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->slot.visible) {
        CoinJumpFx_UpdateParticleGrid(self->child, self->pos, self->scale, self->slot.alpha);
    } else {
        CoinJumpFx_UpdateParticleGrid(self->child, self->pos, self->scale, 0.0f);
    }
}
