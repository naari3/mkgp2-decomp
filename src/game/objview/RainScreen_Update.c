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
