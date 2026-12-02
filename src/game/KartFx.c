/*
 * KartFx_MasterTick, 0x800B510C..0x800B53BC: per-frame driver of the kart
 * effect block at kart+0xCC. State 0 seeds the previous root position; state 1
 * computes the local-space offset and per-frame travel, gates the effects on
 * distance/height, spawns the boost-charge icon and the drift sparks and runs
 * the five effect dispatch groups.
 */

#include "game/types/Vec.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"

extern DrawEffect *DrawEffect_SpawnDirect(void (*callback)(DrawEffect *));
extern void *KartDriver_GetKartRootMtx(KartDriver *driver);
extern void KartFx_DispatchByStateBits(DrawEffect *self, KartFxState *fx, ItemEffectBus *bus, int enabled);
extern void KartFx_DispatchGroupA(DrawEffect *self, KartFxState *fx, ItemEffectBus *bus, int enabled);
extern void KartFx_DispatchGroupB_AuxStarBurst(DrawEffect *self, KartFxState *fx, ItemEffectBus *bus, int enabled);
extern void KartFx_DispatchGroupD_RingBurst(DrawEffect *self, KartFxState *fx, ItemEffectBus *bus, int enabled);
extern void KartFx_DispatchGroupE_StateByte(DrawEffect *self, KartFxState *fx, ItemEffectBus *bus, int enabled);
extern void Mtx44_GetTranslation_RowMajor(Vec *dst, void *mtx);
extern void Mtx44_Inverse_GaussJordan(float (*dst)[4], void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *dst, float (*mtx)[4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float (*mtx)[4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *dst, float (*mtx)[4], Vec v) { Mtx44_TransformVec3(dst, mtx, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Vec3_Copy(Vec *dst, Vec *src);
extern float Vec3_Magnitude_Wrapper(Vec *v);
extern void Vec3_Subtract_DestFirst(Vec *dst, Vec *a, Vec *b);

extern void KartFx_BoostChargeIconTick(DrawEffect *e);
extern void KartFx_DriftSparkParticleTick(DrawEffect *e);
extern unsigned char lbl_805DF3D0[];

#pragma exceptions on
#pragma use_lmw_stmw on

void KartFx_MasterTick(DrawEffect *self)
{
    float mtx[4][4];
    KartFxState *fx;
    ItemEffectBus *bus;
    DrawEffect *eff;
    int enabled;

    fx = (KartFxState *)&self->target;
    switch (self->state) {
    case 0:
        Mtx44_GetTranslation_RowMajor(&fx->prevRoot, KartDriver_GetKartRootMtx(fx->kart));
        fx->state[0] = 0;
        fx->state[1] = 0;
        self->state++;
        break;
    case 1:
        bus = fx->kart->itemBus;
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(fx->kart));
        Mtx44_Inverse_GaussJordan(mtx, lbl_805DF3D0);
        Mtx44_TransformVec3(&fx->viewPos, mtx, self->pos);
        fx->viewDist = Vec3_Magnitude_Wrapper(&fx->viewPos);
        Vec3_Subtract_DestFirst(&fx->travel, &self->pos, &fx->prevRoot);
        fx->speed = Vec3_Magnitude_Wrapper(&fx->travel);
        if (15.0f < fx->speed) {
            fx->speed = 15.0f;
        }
        Vec3_Copy(&fx->prevRoot, &self->pos);
        if (fx->state[0] == 0 || fx->state[1] == 0) {
            fx->charge = 0.0f;
        }
        if (bus->timer28) {
            fx->charge = 0.0f;
        }
        enabled = 1;
        if (500.0f < fx->viewDist) {
            enabled = 0;
        }
        if (fx->viewPos.z < -20.0f) {
            enabled = 0;
        }
        if (enabled && fx->kart->chargeIconPending != 0) {
            fx->kart->chargeIconPending = 0;
            eff = DrawEffect_SpawnDirect(KartFx_BoostChargeIconTick);
            if (eff != 0) {
                eff->driver = fx->kart;
            }
        }
        if (5.0f < fx->speed && fx->active != 0) {
            if (fx->kart->visible_238 != 0) {
                fx->sparkAccum += 0.2f * fx->speed;
                while (1.0f <= fx->sparkAccum) {
                    fx->sparkAccum -= 1.0f;
                    eff = DrawEffect_SpawnDirect(KartFx_DriftSparkParticleTick);
                    if (eff != 0) {
                        eff->driver = fx->kart;
                    }
                }
            }
        } else {
            fx->sparkAccum = 0.0f;
        }
        KartFx_DispatchGroupA(self, fx, bus, enabled);
        KartFx_DispatchGroupB_AuxStarBurst(self, fx, bus, enabled);
        KartFx_DispatchByStateBits(self, fx, bus, enabled);
        KartFx_DispatchGroupD_RingBurst(self, fx, bus, enabled);
        KartFx_DispatchGroupE_StateByte(self, fx, bus, enabled);
        break;
    }
}

#pragma use_lmw_stmw reset
#pragma exceptions reset
