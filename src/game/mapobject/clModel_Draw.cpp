/* clModel::Draw (0x8017AB28): draws a course model joint when its bounding
 * sphere (radius def->height) is in view; animated models only advance
 * their animation while they are near enough (view.z within the radius
 * times g_modelCullScale). Always-drawn models (flag 2) skip the cull. */
#include "game/mapobject/mapobject.h"

void clModel::Draw() {
    HSD_JObj *j = jobj;
    Vec3f pos;
    Vec3f view;
    if (j == 0) {
        return;
    }
    if (def->flags & 2) {
        if (def->flags & 1) {
            HSD_JObjReqAnimAll(j, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjDispAll(jobj, 0, 7, 0);
        return;
    }
    HSD_JObjGetTranslation(j, &pos);
    PSVECAdd(&pos, &offset, &pos);
    if (Cull_SphereVisibleEx(&pos, &view, def->height)) {
        if ((def->flags & 1) && view.z > def->height * g_modelCullScale) {
            HSD_JObjReqAnimAll(jobj, frame);
            HSD_JObjAnimAll(jobj);
        }
        HSD_JObjDispAll(jobj, 0, 7, 0);
    }
}
