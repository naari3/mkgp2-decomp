/* ---- RainScreen_Draw.c ---- */
#include "game/types/RainScreen.h"

extern void HSD_DObjClearFlags(void *, unsigned int);
extern void HSD_DObjSetFlags(void *, unsigned int);
extern void Object_SetJObjPositionXYZ(void *, float, float, float);
extern void Object_SetJObjScaleXYZ(void *, float, float, float);
extern void Object_RenderJObjTree(void *, int);

static inline void SetHidden(void *dobj, int hidden) {
    if (dobj != 0) {
        if (hidden == 0) HSD_DObjClearFlags(dobj, 1);
        else HSD_DObjSetFlags(dobj, 1);
    }
}

#pragma opt_propagation off
/* RainScreen_Draw: draws the visible rain overlay at its place and size. */
void RainScreen_Draw(RainScreen *self) {
    if (self->model != 0 && self->visible != 0) {
        struct HSD_DObj *dobj = self->dobjs[0];
        int hidden = 0;
        if (dobj == 0) return;
        {
            int z = 0;
            if (z == hidden) HSD_DObjClearFlags(dobj, 1);
            else HSD_DObjSetFlags(dobj, 1);
        }
        Object_SetJObjPositionXYZ(self->model, self->pos.x, self->pos.y, self->pos.z);
        Object_SetJObjScaleXYZ(self->model, self->scale, self->scale, self->scale);
        Object_RenderJObjTree(self->model, 7);
    }
}

/* ---- RainScreen_Update.c ---- */
#include "game/types/Vec3.h"

#include "game/types/RainScreen.h"
#include "game/types/HSD_DObj.h"

typedef struct Cam {
    unsigned char pad[0x10];
    float a;
    unsigned char pad14[4];
    float b;
} Cam;

extern float g_rainScreenParams[4];
extern void PSMTXInverse(float (*src)[4], float (*dst)[4]);
extern void PSMTXMultVec(float (*m)[4], Vec3 *src, Vec3 *dst);
extern void *HSD_MObjGetTObj(void *mobj);
extern void TObjTranslate(void *tobj, float u, float v);

static inline void *GetMObj(HSD_DObj *h) {
    if (h != 0) {
        return h->mobj;
    }
    return 0;
}

/* RainScreen_Update: puts the overlay on the camera's view axis at the
 * distance g_rainScreenParams[0], sizes it to the view and scrolls the drops. */
void RainScreen_Update(RainScreen *o, Cam *cam, float (*m)[4]) {
    float inv[3][4];
    float *R;
    if (cam == 0 || m == 0) {
        return;
    }
    PSMTXInverse(m, inv);
    R = g_rainScreenParams;
    if (o->dobjs[0] == 0) {
        return;
    }
    o->pos.x = 0.0f;
    o->pos.y = 0.0f;
    o->pos.z = R[0];
    PSMTXMultVec(inv, &o->pos, &o->pos);
    o->scale = cam->b * -R[0] / cam->a / 5.0f;
    TObjTranslate(HSD_MObjGetTObj(GetMObj(o->dobjs[0])), R[2], R[3]);
}

/* ---- RainScreen_Dtor.c ---- */
#include "game/types/RainScreen.h"

extern void Object_DtorWithGXSync(void *obj, int flag);
extern void MemoryManager_TimedFree(void *p);

/* RainScreen_Dtor: RainScreen's destructor (frees the model). */
RainScreen *RainScreen_Dtor(RainScreen *self, short flag) {
    if (self != 0) {
        if (self->model != 0) {
            Object_DtorWithGXSync(self->model, 1);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
