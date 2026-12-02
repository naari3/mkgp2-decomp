/* RisingTextSprite_Update (0x800B4804): screen-space text sprite (id 0x91)
 * that rises from the screen centre while growing, then is freed once it
 * leaves the top of the 640x480 view. Speed and growth come from the
 * tunable globals in .sdata. Screen coords are unprojected through the
 * course scene's cached projection matrix. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"

extern unsigned int RisingTextSprite_Update_data_806CF2F8; /* boost frames */
extern float RisingTextSprite_Update_data_806CF2FC;        /* -25.0 start velocity */
extern float RisingTextSprite_Update_data_806CF300;        /* 2.0 boost accel */
extern float RisingTextSprite_Update_data_806CF304;        /* 0.4 accel */
extern float RisingTextSprite_Update_data_806CF308;        /* 1.5 boost growth */
extern float RisingTextSprite_Update_data_806CF30C;        /* 15.0 max scale */
extern float RisingTextSprite_Update_bss_806D14B0;        /* growth */
extern const float lbl_806D5020; /* 320.0 */
extern const float lbl_806D5024; /* 240.0 */
extern const float lbl_806D5028; /* 1.0 */
extern const float lbl_806D5034; /* 0.0 */
extern const float lbl_806D506C; /* 0.02 */
extern const float lbl_806D509C; /* 0.0021 */
extern const float lbl_806D50A0; /* -0.0021 */
extern const float lbl_806D5160; /* 720.0 */
extern void *g_courseScene3D;
extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void *CObj_GetProjMatrix_Cached(void *scene);
extern void PSMTXMultVec(void *m, Vec *src, Vec *dst);

static inline void ScreenToWorld(Vec *out, Vec screen)
{
    Vec v;
    v.x = lbl_806D509C * (screen.x - lbl_806D5020);
    v.y = lbl_806D50A0 * (screen.y - lbl_806D5024);
    v.z = screen.z - lbl_806D5028;
    PSMTXMultVec(CObj_GetProjMatrix_Cached(g_courseScene3D), &v, &v);
    Vec3_Copy(out, &v);
}

void RisingTextSprite_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        SpriteSlot_InitLoop(&self->sprite, 0x91);
        self->sprite.flags = 1;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, lbl_806D5034);
        GetSpawnPosition(&self->position, lbl_806D5020, lbl_806D5024, lbl_806D5034);
        self->velocity.y = RisingTextSprite_Update_data_806CF2FC;
        self->scale = lbl_806D5034;
        (w->timers[0]) = RisingTextSprite_Update_data_806CF2F8;
        self->state = 1;
    case 1:
        if ((w->timers[0]) != 0) {
            self->velocity.y += RisingTextSprite_Update_data_806CF300;
        } else {
            self->velocity.y += RisingTextSprite_Update_data_806CF304;
        }
        self->position.y += self->velocity.y;
        if ((w->timers[0]) != 0) {
            self->scale += RisingTextSprite_Update_data_806CF308;
        } else {
            self->scale += RisingTextSprite_Update_bss_806D14B0;
        }
        if (RisingTextSprite_Update_data_806CF30C < self->scale) {
            self->scale = RisingTextSprite_Update_data_806CF30C;
        }
        if (lbl_806D5160 < self->position.y) {
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }

    {
        Vec pos;
        float sc;
        ScreenToWorld(&pos, self->position);
        sc = lbl_806D506C * self->scale;
        SpriteSlot_SetTransform(&self->sprite, pos, self->rotation, sc);
    }
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}
