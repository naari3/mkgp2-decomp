/* KartAttachedSpin_Update (0x800B1444): spinning sprite (id 0x96) launched
 * in a random direction from the kart. It follows the kart's movement,
 * spins, sinks slowly and fades out after 10 frames. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D5034; /* 0.0 */
extern const float lbl_806D5040; /* 2.0 */
extern const float lbl_806D5044; /* 0.1 */
extern const float lbl_806D5074; /* -0.1 */
extern const float lbl_806D507C; /* 1.5 */
extern const float lbl_806D5080; /* deg->rad */
extern const float lbl_806D5084; /* -90.0 */
extern const float lbl_806D5088; /* -45.0 */
extern const float lbl_806D508C; /* -180.0 */
extern const float lbl_806D5090; /* 180.0 */
extern const float lbl_806D5094; /* -10 deg */
extern void SpriteSlot_InitNonLoop(void *slot, int id);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);

void KartAttachedSpin_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x96);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D507C, lbl_806D5040));
        Vec2_RotateX(&self->velocity, &self->velocity, lbl_806D5080 * Rand_RangeFloat(lbl_806D5084, lbl_806D5088));
        Vec2_RotateY(&self->velocity, &self->velocity, lbl_806D5080 * Rand_RangeFloat(lbl_806D508C, lbl_806D5090));
        if ((*(unsigned char * *)(&w->target)) != 0) {
            Mtx44_GetTranslation_RowMajor((&w->anchor), KartDriver_GetKartRootMtx((*(unsigned char * *)(&w->target))));
        }
        (w->timers[0]) = 10;
        self->state++;
    case 1:
        break;
    }

    if ((w->timers[0]) == 0) {
        self->sprite.alpha -= lbl_806D5044;
        if (self->sprite.alpha < lbl_806D5034) {
            SpriteSlot_Container_Free(self);
            return;
        }
    }
    self->rotation.x = BuildOrientationFromYaw(lbl_806D5094 + self->rotation.x);
    self->velocity.y += lbl_806D5074;
    if ((*(unsigned char * *)(&w->target)) != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx((*(unsigned char * *)(&w->target))));
        Vec3_Subtract_DestFirst(&delta, &kartPos, (&w->anchor));
        Vec3_Add_DestFirst(&self->position, &self->position, &delta);
        Vec3_Copy((&w->anchor), &kartPos);
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}
