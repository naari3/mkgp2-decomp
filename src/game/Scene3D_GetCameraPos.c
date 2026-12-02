#include "game/types/Scene3DView.h"

extern void HSD_CObjGetPerspective(void *cobj, float *fov, float *aspect);

/* 0x800302EC, size 0x30. Conditional tail-call wrapper.
 * If scene3d->_28 != 0, call HSD_CObjGetPerspective(scene3d->_04).
 * Has extab/extabindex entry (large-frame flag): emit via #pragma exceptions on/reset. */
#pragma exceptions on
void Scene3D_GetCameraPos(Scene3DView *scene3d, float *fov, float *aspect) {
    if (scene3d->active != 0) {
        HSD_CObjGetPerspective(scene3d->camera, fov, aspect);
    }
}
#pragma exceptions reset
