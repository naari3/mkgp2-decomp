/* DrawEffect_Cb_KartTwoPlaneRing_Tick (0x800CA5EC): owns two child planes
 * (spawned on the first tick) and keeps each one pushed a fixed distance
 * from the parent along the camera->parent direction. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern unsigned char lbl_805DF3D0[];
extern void DrawEffect_NoopUpdate(unsigned char *self);

typedef struct RingWork {
    unsigned char pad[0x10];
    DrawEffect *kids[2];
} RingWork;

void DrawEffect_Cb_KartTwoPlaneRing_Tick(DrawEffect *self)
{
    RingWork *work = (RingWork *)(&self->target);
    float dist[2] = { 6.0f, -6.0f };
    float alpha[2] = { 0.5f, 0.1f };
    float scale[2] = { 6.0f, 5.0f };
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->kids[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->kids[i] != 0) {
                VfxSlot_BindResourceEx(&work->kids[i]->slot, 0x8B, 0);
                work->kids[i]->slot.alpha = alpha[i];
                work->kids[i]->scale = scale[i];
                VfxSlot_SetScaleUniform(&work->kids[i]->slot,
                                        work->kids[i]->scale);
            }
        }
        self->state++;
    case 1:
        break;
    }

    for (i = 0; i < 2; i++) {
        if (work->kids[i] != 0) {
            Vec d;
            Vec p;
            Vec3_Subtract_DestFirst(&d, &self->pos, (Vec *)(lbl_805DF3D0 + 0x80));
            Vec3_Scale(&d, &d, dist[i] * (1.0f / Vec3_Magnitude_Wrapper(&d)));
            Vec3_Add_DestFirst(&work->kids[i]->pos, &self->pos, &d);
            p = work->kids[i]->pos;
            VfxSlot_SetPositionFromVec(&work->kids[i]->slot, &p);
        }
    }
}
