/* rain_l.dat's overlay (0x8018D64C..0x8018D968): draw, update, destructor
 * and the constructor. */
struct HSD_JObj;
struct HSD_MObj;
#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/RainLayer.h"
#include "game/types/RainScreen.h"

extern "C" {
/* baselib/dobj.h would redefine types/HSD_DObj.h */
extern void HSD_DObjClearFlags(void *, unsigned int);
extern void HSD_DObjSetFlags(void *, unsigned int);
#include "game/clNormal3D.h"

/* Draw: draws the rain overlay at its place and size, one pass per drop
 * layer with only that layer shown. There is one layer (dobjs[1]), so both
 * loops run once; the target still compares the two loop counters
 * (`li r4,0; cmpw r4,r0`) and skips the pass when the layer is missing. */
void RainScreen::Draw() {
    if (this->model != 0 && this->visible != 0) {
        for (int i = 0; i < 1; i++) {
            if (this->dobjs[i] != 0) {
                for (int j = 0; j < 1; j++) {
                    if (j == i) HSD_DObjClearFlags(this->dobjs[j], 1);
                    else HSD_DObjSetFlags(this->dobjs[j], 1);
                }
                Object_SetJObjPositionXYZ(this->model, this->pos.x, this->pos.y, this->pos.z);
                Object_SetJObjScaleXYZ(this->model, this->scale, this->scale, this->scale);
                Object_RenderJObjTree(this->model, 7);
            }
        }
    }
}


#include "game/types/CameraFrustum.h"

/* The two rain layers: distance, texture repeat and scroll. */
RainLayer g_rainScreenParams[2] = {
    {-1.0f, 2, 1, {0, 0}, 0.0f, -0.1f},
    {-150.0f, 3, 3, {0, 0}, 0.0f, -0.1f},
};
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern void PSMTXInverse(float (*src)[4], float (*dst)[4]);
extern void PSMTXMultVec(float (*m)[4], Vec *src, Vec *dst);
#include "sysdolphin/baselib/mobj.h"

static inline void *GetMObj(HSD_DObj *h) {
    if (h != 0) {
        return h->mobj;
    }
    return 0;
}

/* Update: puts the overlay on the camera's view axis at the
 * distance of the first rain layer, sizes it to the view and scrolls the drops. */
void RainScreen::Update(CameraFrustum *frustum, float (*m)[4]) {
    float inv[3][4];
    RainLayer *layer;
    if (frustum == 0 || m == 0) {
        return;
    }
    PSMTXInverse(m, inv);
    layer = g_rainScreenParams;
    if (this->dobjs[0] == 0) {
        return;
    }
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = layer->depth;
    PSMTXMultVec(inv, &this->pos, &this->pos);
    this->scale = frustum->left.z * -layer->depth / frustum->left.x / 5.0f;
    TObjTranslate(HSD_MObjGetTObj((HSD_MObj *)GetMObj(this->dobjs[0])), layer->u, layer->v);
}



/* Frees the model. */
extern "C++" RainScreen::~RainScreen() {
    if (model != 0) {
        Object_DtorWithGXSync(model, 1);
    }
}
}

extern "C" {
#include "sysdolphin/baselib/jobj.h"
/* miyazakishare.cpp's; it takes its own FlagObj view of the material object */
void MObj_SetRenderModeFlags(HSD_MObj *mobj, unsigned int flags);
}

static inline HSD_MObj *HSD_DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}

RainScreen::RainScreen() {
    HSD_JObj *jobj;
    HSD_DObj *dobj;
    int i;
    model = 0;
    dobjs[0] = 0;
    visible = 0;
    clNormal3D *m = new clNormal3D("rain_l.dat", 0);
    model = m;
    if (m != 0) {
        jobj = Object_GetRootJObj(model);
        i = 0;
        HSD_JObjSetFlags(jobj, JOBJ_BILLBOARD);
        for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
            if (i < 1) {
                HSD_TObj *tobj;
                MObj_SetRenderModeFlags(HSD_DObjGetMObj(dobj), 0x20000000);
                tobj = HSD_MObjGetTObj(HSD_DObjGetMObj(dobj));
                if (tobj != 0) {
                    tobj->wrap_s = 1;
                    tobj->wrap_t = 1;
                    tobj->repeat_s = g_rainScreenParams[i].s;
                    tobj->repeat_t = g_rainScreenParams[i].t;
                }
                dobjs[i] = dobj;
                i++;
            } else {
                HSD_DObjSetFlags(dobj, 1);
            }
        }
    }
}
