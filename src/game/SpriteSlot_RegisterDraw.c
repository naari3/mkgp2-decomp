/* Apply a visible sprite slot's colour and UV offset, then queue its
 * object for sorted drawing. Flag bits: 1 = no depth bias, 2 = hidden. */
#include "game/types/Vec.h"

#include "game/types/SpriteSlot.h"

extern void *g_drawManager;
extern const float lbl_806D5960;
extern void SpriteSlot_Render(void *object);
extern void Object_SetColorRGBA(void *object, int joint, float r, float g, float b, float a);
extern void JObjTree_TranslateAndMul(void *object, float u, float v, int joint);
extern void Object_GetJObjPositionVec(void *object, Vec *out);
extern void clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj,
                                           float x, float y, float z, float depth);
extern void clDrawMan_AddSorted_NoDepthBias(void *man, void (*draw)(void *), void *obj,
                                            float x, float y, float z, float depth);

static inline void *DrawMan_Get(void)
{
    void *man = g_drawManager;
    if (man == 0) {
        man = 0;
    }
    return man;
}

void SpriteSlot_RegisterDraw(SpriteSlot *self)
{
    Vec pos;
    void *object;

    if (self->object == 0 || !self->animated || (self->flags & 2)) {
        return;
    }
    if (self->alpha <= lbl_806D5960) {
        return;
    }
    Object_SetColorRGBA(self->object, 0, self->r, self->g, self->b, self->alpha);
    JObjTree_TranslateAndMul(self->object, self->translate_dx, self->translate_dy, 0);
    object = self->object;
    Object_GetJObjPositionVec(object, &pos);
    if (!(self->flags & 1)) {
        clDrawMan_AddSorted_DepthRange(DrawMan_Get(), SpriteSlot_Render, object, pos.x, pos.y, pos.z, lbl_806D5960);
    } else {
        clDrawMan_AddSorted_NoDepthBias(DrawMan_Get(), SpriteSlot_Render, object, pos.x, pos.y, pos.z, lbl_806D5960);
    }
}
