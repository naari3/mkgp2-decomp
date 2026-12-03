/* The DrawEffect pool: spawning, freeing and the per-frame tick. */
#include "game/types/ScopedTimer.h"

extern "C" {
#include "game/DrawEffectPool.h"

extern void *g_drawEffectTypeCallbacks[];  /* DrawEffect callback table by type */
extern const float lbl_806D4FD8; /* -1000.0 */
void VfxSlot_Release(VfxSlot *slot);
void VfxSlot_TickAnim(VfxSlot *slot, int visible);
void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw);
void Vec3_Copy(Vec *dst, const Vec *src);
signed char Cull_SphereVisibleEx(Vec *sphere, float *viewPos, float radius);

/* Callback of an effect that only holds a model for its owner. */
void DrawEffect_NoopUpdate(void)
{
}

void DrawEffect_SetFlagsByte(DrawEffect *self, unsigned char variant)
{
    if (self != 0) {
        self->variant = variant;
    }
}

void DrawEffect_Free(DrawEffect *self)
{
    if (self != 0) {
        VfxSlot_Release(&self->slot);
        self->active = 0;
    }
}

DrawEffect *DrawEffect_SpawnWithMatrix(unsigned char type, const void *mtx)
{
    float m[4][4];
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    if (e != 0) {
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_GetTranslation_ColMajor(&e->pos, m);
        Mtx44_GetYawPitchOfPosZ(m, &e->rot.x, &e->rot.y);
    }
    return e;
}

DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos)
{
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    if (e != 0) {
        Vec3_Copy(&e->pos, pos);
    }
    return e;
}

DrawEffect *DrawEffect_SpawnByType(unsigned char type)
{
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    return e;
}

DrawEffect *DrawEffect_SpawnDirect(void *callback)
{
    return DrawEffect_SpawnInline(callback);
}

/* Frustum-cull each live entry, advance its VfxSlot animation and run its
 * draw hook. */
static inline void TickDrawEffectPool(void)
{
    float view[3];
    int i;

    for (i = 0; i < 0x200; i++) {
        if (g_drawEffectSlots[i].active) {
            if (g_drawEffectSlots[i].slot.active & 1) {
                g_drawEffectSlots[i].inView = 1;
            } else {
                g_drawEffectSlots[i].inView = Cull_SphereVisibleEx(&g_drawEffectSlots[i].cullCenter, view, g_drawEffectSlots[i].cullRadius);
                if (g_drawEffectSlots[i].inView && view[2] < lbl_806D4FD8) {
                    g_drawEffectSlots[i].inView = 0;
                }
            }
            VfxSlot_TickAnim(&g_drawEffectSlots[i].slot, g_drawEffectSlots[i].inView);
            if (g_drawEffectSlots[i].inView && g_drawEffectSlots[i].slot.draw != 0) {
                if (g_drawEffectSlots[i].slot.drawArg != 0) {
                    g_drawEffectSlots[i].slot.draw((VfxSlot *)g_drawEffectSlots[i].slot.drawArg);
                } else {
                    g_drawEffectSlots[i].slot.draw(&g_drawEffectSlots[i].slot);
                }
            }
        }
    }
}

/* Timed into profiler slot 26. */
void DrawEffect_TickAndCull(void)
{
    ScopedTimer timer(26);
    TickDrawEffectPool();
}
}
