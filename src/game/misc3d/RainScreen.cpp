#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"
#include "game/clNormal3D.h"
#include "game/types/RainLayer.h"
#include "game/types/RainScreen.h"
#include "game/types/CameraFrustum.h"
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/DObjNav.h"
#include "sysdolphin/baselib/dobj.h"
/* RainScreen (0x8018D64C..0x8018D968): the rain streaks drawn in front of
 * the camera (rain_l.dat, a billboard), used by clDKRain while the camera
 * is outside its jungle zones. */
struct HSD_JObj;

/* Two rain layers: distance, texture repeat and scroll. Only the first is
 * used: the constructor keeps the model's first display object and hides
 * the rest. */
RainLayer g_rainScreenParams[2] = {
    {-1.0f, 2, 1, 0.0f, -0.1f},
    {-150.0f, 3, 3, 0.0f, -0.1f},
};

RainScreen::RainScreen() {
    HSD_JObj *jobj;
    model = 0;
    dobjs[0] = 0;
    visible = 0;
    clNormal3D *m = new clNormal3D("rain_l.dat", 0);
    model = m;
    if (m != 0) {
        HSD_DObj *dobj;
        jobj = model->GetRootJObj();
        int i = 0;
        HSD_JObjSetFlags(jobj, JOBJ_BILLBOARD);
        for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
            if (i < 1) {
                MObj_SetRenderModeFlags(HSD_DObjGetMObj(dobj), RENDER_NO_ZUPDATE);
                HSD_TObj *tobj = HSD_MObjGetTObj(HSD_DObjGetMObj(dobj));
                if (tobj != 0) {
                    tobj->wrap_s = 1;
                    tobj->wrap_t = 1;
                    tobj->repeat_s = g_rainScreenParams[i].s;
                    tobj->repeat_t = g_rainScreenParams[i].t;
                }
                dobjs[i] = dobj;
                i++;
            } else {
                HSD_DObjSetFlags(dobj, DOBJ_HIDDEN);
            }
        }
    }
}

/* Frees the model. */
RainScreen::~RainScreen() {
    if (model != 0) {
        delete model;
    }
}

/* Puts the overlay on the camera's view axis at the distance of the first
 * rain layer, sizes it to the view and scrolls the drops. */
void RainScreen::Update(CameraFrustum *frustum, float (*view)[4]) {
    float inv[3][4];
    if (frustum == 0 || view == 0) {
        return;
    }
    PSMTXInverse(view, inv);
    RainLayer *layer = g_rainScreenParams;
    if (dobjs[0] == 0) {
        return;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = layer->depth;
    PSMTXMultVec(inv, &pos, &pos);
    scale = frustum->left.z * -layer->depth / frustum->left.x / 5.0f;
    TObjTranslate(HSD_MObjGetTObj(HSD_DObjGetMObj(dobjs[0])), layer->u, layer->v);
}

/* Draws the rain overlay at its place and size, one pass per drop layer with
 * only that layer shown. There is one layer (dobjs[0]), so both loops run
 * once; the target still compares the two loop counters (`li r4,0; cmpw
 * r4,r0`) and skips the pass when the layer is missing. */
void RainScreen::Draw() {
    if (model != 0 && visible != 0) {
        for (int i = 0; i < 1; i++) {
            if (dobjs[i] != 0) {
                for (int j = 0; j < 1; j++) {
                    if (j == i) {
                        HSD_DObjClearFlags(dobjs[j], DOBJ_HIDDEN);
                    } else {
                        HSD_DObjSetFlags(dobjs[j], DOBJ_HIDDEN);
                    }
                }
                model->SetJObjPositionXYZ(pos.x, pos.y, pos.z);
                model->SetJObjScaleXYZ(scale, scale, scale);
                model->RenderJObjTree(7);
            }
        }
    }
}
