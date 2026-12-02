/* ItemObject_Tick_Kind28_BananaTrioSpawner (0x800E0B10): the triple-banana
 * spawner swings its offset around the kart; after half a turn it spawns
 * the three child bananas, and it retires itself after a full turn. The
 * offset radius and height blend toward kart-scaled targets as it turns. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D5BB0; /* 0.0 */
extern const float lbl_806D5BB8; /* 1.0 */
extern const float lbl_806D5BC8; /* pi */
extern const float lbl_806D5BE0; /* 3.0 */
extern const float lbl_806D5BE4; /* 5.0 */
extern const float lbl_806D5BF4; /* 2pi */
extern const float lbl_806D5BF8; /* 2pi/30 */
extern float Vec3_ToYaw(const Vec *v);
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int flags);
extern unsigned char *ItemObject_AllocFromPool(void (*tick)(void));
extern void ItemObject_Tick_Kind28_BananaTrioChild(void);
extern float KartFxParam_GetConst1p5(void *kart);
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void ItemObject_Tick_Kind28_BananaTrioSpawner(ItemObject *self, HandheldItemWork *w)
{
    float len;
    float u;
    float t;
    float radius;

    switch (self->step) {
    default:
        break;
    case 2: /* Children have been spawned; continue the orbit below. */
        break;
    case 0:
        w->u14.angle = lbl_806D5BF4 - Vec3_ToYaw(&w->offset);
        w->angleStart = w->u14.angle;
        SoundMgr_PlaySE_Positional(0xC3, *&self->position, 0);
        self->step++;
    case 1:
        if (w->u14.angle < lbl_806D5BC8) {
            int i;
            for (i = 0; i < 3; i++) {
                unsigned char *child = ItemObject_AllocFromPool(ItemObject_Tick_Kind28_BananaTrioChild);
                if (child != 0) {
                    *(unsigned int *)(child + 0x10) = (unsigned char)i;
                    *(void **)(child + 0x184) = w->driver;
                }
            }
            self->step++;
        }
        break;
    }

    Vec2_RotateY(&w->offset, &w->offset, lbl_806D5BF8);
    w->u14.angle -= lbl_806D5BF8;
    if (w->u14.angle < lbl_806D5BB0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    self->sprite.alpha = w->u14.angle / lbl_806D5BC8;
    if (self->sprite.alpha < lbl_806D5BB0) {
        self->sprite.alpha = lbl_806D5BB0;
    }
    {
        float span = w->angleStart - lbl_806D5BC8;
        t = (span - (w->u14.angle - lbl_806D5BC8)) / span;
    }
    if (1.0f < t) {
        t = 1.0f;
    }
    {
        radius = lbl_806D5BE4 * KartFxParam_GetConst1p5(w->driver);
        len = Vec3_HorizontalMagnitude(&w->offset);
        Vec3_ScaleXZ(&w->offset, &w->offset, lbl_806D5BB8 / len);
        u = lbl_806D5BB8 - t;
        Vec3_ScaleXZ(&w->offset, &w->offset, radius * t + len * u);
        radius = lbl_806D5BE0 * KartFxParam_GetConst1p5(w->driver);
        w->offset.y = radius * t + w->offset.y * u;
    }
    if (w->driver != 0) {
        float m[4][4];
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->driver));
        Mtx44_TransformVec3(&self->position, m, w->offset);
    }
    if (w->driver != 0) {
        self->rotation.y = BuildOrientationFromYaw(lbl_806D5BC8 + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(w->driver)));
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
