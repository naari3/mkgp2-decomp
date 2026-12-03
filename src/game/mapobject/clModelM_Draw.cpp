#include "game/mapobject/mapobject.h"

void clModelM::Draw() {
    Vec3f p;
    Vec3f view;
    if (jobj == 0) {
        return;
    }
    if (def->flags & 2) {
        if (def->flags & 1) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjSetTranslate(jobj, &pos);
        HSD_JObjSetRotationY(jobj, heading);
        HSD_JObjDispAll(jobj, 0, 7, 0);
        return;
    }
    p = pos;
    PSVECAdd(&p, &offset, &p);
    if (Cull_SphereVisibleEx(&p, &view, def->height)) {
        if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjSetTranslate(jobj, &pos);
        HSD_JObjSetRotationY(jobj, heading);
        HSD_JObjDispAll(jobj, 0, 7, 0);
    }
}
