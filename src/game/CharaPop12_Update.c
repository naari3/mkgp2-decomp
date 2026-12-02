/* CharaPop12_Update (0x800B1014): one part (joint +0x10 of 14) of the
 * character "pop" model (sprite 0x9A) flying off: the other joints are
 * hidden, the part keeps its offset from the model origin and is flung
 * outward with a spin for 55 frames. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D5028; /* 1.0 */
extern const float lbl_806D5034; /* 0.0 */
extern const float lbl_806D5038; /* 0.05 */
extern const float lbl_806D5044; /* 0.1 */
extern const float lbl_806D5068; /* -0.01 */
extern const float lbl_806D506C; /* 0.02 */
extern const float lbl_806D5070; /* -1.0 */
extern const float lbl_806D5074; /* -0.1 */
extern const char *CharaPop12_Update_data_8041A17C[14];
extern void SpriteSlot_InitNonLoop(void *slot, int id);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int on);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int flag, int hide);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void SpriteSlot_Container_Free(ItemObject *self);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float a);

void CharaPop12_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0: {
        int i;

        SpriteSlot_InitNonLoop(&self->sprite, 0x9A);
        self->scale = lbl_806D5028;
        SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
        SpriteSlot_TickAnim(&self->sprite);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        for (i = 0; i < 14; i++) {
            if (self->variant != i) {
                SpriteSlot_SetJointVisibilityByName(&self->sprite, CharaPop12_Update_data_8041A17C[i], 0x10, 1);
            }
        }
        JointByName_GetWorldPosition(&self->position, &self->sprite, CharaPop12_Update_data_8041A17C[self->variant]);
        self->velocity.x = lbl_806D5044 * self->position.x;
        self->velocity.y = lbl_806D5038 * self->position.y;
        self->velocity.z = lbl_806D5044;
        if (self->velocity.y < 0.0f) {
            self->velocity.y = 0.0f;
        }
        (w->vel.x) = lbl_806D5068 * self->position.y;
        (w->vel.y) = lbl_806D506C * self->position.x;
        (w->vel.z) = 0.0f;
        Vec3_Scale((&w->anchor), &self->position, lbl_806D5070);
        (w->timers[0]) = 55;
        self->state++;
    }
    case 1:
        break;
    }

    if ((w->timers[0]) == 0) {
        SpriteSlot_Container_Free(self);
        return;
    }
    self->velocity.y += lbl_806D5074;
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    self->rotation.x = BuildOrientationFromYaw(self->rotation.x + (w->vel.x));
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + (w->vel.y));
    self->rotation.z = BuildOrientationFromYaw(self->rotation.z + (w->vel.z));
    {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Translate(m, m, *(&w->anchor));
        Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
        Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
        Mtx44_Translate(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}
