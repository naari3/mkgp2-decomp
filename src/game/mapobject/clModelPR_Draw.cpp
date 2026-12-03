#include "game/mapobject/mapobject.h"

void clModelPR::Draw() {
    Vec3f pos;
    Vec3f view;
    if (jobj == 0) {
        return;
    }
    if (def->flags & 2) {
        if (def->flags & 1) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjSetTranslate(jobj, &param->pos);
        HSD_JObjSetRotationX(jobj, param->rotX);
        HSD_JObjSetRotationY(jobj, param->rotY);
        HSD_JObjSetRotationZ(jobj, param->rotZ);
        HSD_JObjDispAll(jobj, 0, 7, 0);
        return;
    }
    pos = param->pos;
    PSVECAdd(&pos, &offset, &pos);
    if (Cull_SphereVisibleEx(&pos, &view, def->height)) {
        if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjSetTranslate(jobj, &param->pos);
        HSD_JObjSetRotationX(jobj, param->rotX);
        HSD_JObjSetRotationY(jobj, param->rotY);
        HSD_JObjSetRotationZ(jobj, param->rotZ);
        HSD_JObjDispAll(jobj, 0, 7, 0);
    }
}
