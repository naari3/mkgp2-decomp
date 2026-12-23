/* rain_l.dat's overlay (0x8018D64C..0x8018D968): draw, update, destructor
 * and the constructor. */
struct HSD_JObj;
struct HSD_MObj;
#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec3.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/TexWrap.h"
#include "game/types/RainScreen.h"

extern "C" {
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

/* fakematch (pragma): opt_propagation off only around this function; the target
 * does not come out without it. natural: the same code without the pragma.
 * The target really compares two zeros it has loaded into registers
 * (`li r0,0 ... li r4,0; cmpw r4,r0; bne`) and leaves Draw altogether when
 * the display object is null. Tried 12-23: the unit's SetHidden inline with
 * a literal 0 folds the test away (136 bytes for 164). */
#pragma opt_propagation off
/* Draw: draws the visible rain overlay at its place and size. */
void RainScreen::Draw() {
    if (this->model != 0 && this->visible != 0) {
        struct HSD_DObj *dobj = this->dobjs[0];
        int hidden = 0;
        if (dobj == 0) return;
        {
            int z = 0;
            if (z == hidden) HSD_DObjClearFlags(dobj, 1);
            else HSD_DObjSetFlags(dobj, 1);
        }
        Object_SetJObjPositionXYZ(this->model, this->pos.x, this->pos.y, this->pos.z);
        Object_SetJObjScaleXYZ(this->model, this->scale, this->scale, this->scale);
        Object_RenderJObjTree(this->model, 7);
    }
}
#pragma opt_propagation reset


#include "game/types/CameraFrustum.h"

/* The two rain layers: distance, texture repeat and scroll. */
TexWrap g_rainScreenParams[2] = {
    {-1.0f, 2, 1, {0, 0}, 0.0f, -0.1f},
    {-150.0f, 3, 3, {0, 0}, 0.0f, -0.1f},
};
extern void PSMTXInverse(float (*src)[4], float (*dst)[4]);
extern void PSMTXMultVec(float (*m)[4], Vec3 *src, Vec3 *dst);
HSD_TObj *HSD_MObjGetTObj(HSD_MObj *mobj);

static inline void *GetMObj(HSD_DObj *h) {
    if (h != 0) {
        return h->mobj;
    }
    return 0;
}

/* Update: puts the overlay on the camera's view axis at the
 * distance g_rainScreenParams[0], sizes it to the view and scrolls the drops. */
void RainScreen::Update(CameraFrustum *frustum, float (*m)[4]) {
    float inv[3][4];
    float *R;
    if (frustum == 0 || m == 0) {
        return;
    }
    PSMTXInverse(m, inv);
    R = (float *)g_rainScreenParams;
    if (this->dobjs[0] == 0) {
        return;
    }
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = R[0];
    PSMTXMultVec(inv, &this->pos, &this->pos);
    this->scale = frustum->left.z * -R[0] / frustum->left.x / 5.0f;
    TObjTranslate(HSD_MObjGetTObj((HSD_MObj *)GetMObj(this->dobjs[0])), R[2], R[3]);
}


extern void Object_DtorWithGXSync(void *obj, int flag);

/* Frees the model. */
extern "C++" RainScreen::~RainScreen() {
    if (model != 0) {
        Object_DtorWithGXSync(model, 1);
    }
}
}

extern "C" {
HSD_JObj *Archive_GetRootJObj(clNormal3D *model);
void HSD_JObjSetFlags(HSD_JObj *jobj, unsigned int flags);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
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
        jobj = Archive_GetRootJObj(model);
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
