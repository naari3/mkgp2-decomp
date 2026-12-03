/* ItemObject_Tick_Kind2426_FastDrop (0x800E10E8): DrawEffect tick for the
 * fast-dropping item kinds 0x24/0x26. Falls with decaying speed, follows the
 * owner kart's root matrix, and drops an orbit spark every 5 frames. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D5BB4; /* 0.1 */
extern const float lbl_806D5BD4; /* 2.0 */
extern const float lbl_806D5C10; /* 20 deg */
extern const float lbl_806D5C14; /* 0.5 */
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Effect_KartOrbitSpark_Update(unsigned char *self);

void ItemObject_Tick_Kind2426_FastDrop(ItemObject *self, HandheldItemWork *work)
{
    float m[4][4];
    unsigned char *spark;

    switch (self->step) {
    case 0:
        work->u14.speed = lbl_806D5BD4;
        work->timers[0] = 0x14;
        work->timers[1] = 0;
        self->step++;
    case 1:
        break;
    }

    if (work->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D5BB4;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }

    work->u14.speed -= lbl_806D5C14;
    if (work->u14.speed < 0.0f) {
        work->u14.speed = 0.0f;
    }
    work->offset.y += work->u14.speed;
    self->rotation.y = BuildOrientationFromYaw(lbl_806D5C10 + self->rotation.y);

    if (work->driver != 0) {
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(work->driver));
        Mtx44_TransformVec3(&self->position, m, work->offset);
    }

    if (FinalLapCoinJump_CheckActiveForObject(work->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (work->timers[1] == 0) {
        spark = (unsigned char *)DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (spark != 0) {
            Vec3_Copy(V_(spark, 0x8C), &self->position);
            *(void **)(spark + 0x11C) = work->driver;
        }
        work->timers[1] = 5;
    }
}
