/* ---- Scene3D_GetCameraPos.c ---- */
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

/* ---- Scene3D_SetupProjection.c ---- */
#pragma push
#pragma exceptions on
#include "game/types/Scene3DView.h"

typedef Scene3DView Scene3D;

extern char lbl_802E96D0[];
extern char lbl_802E96FC[];
extern void HSD_CObjSetPerspective(void *cobj, float fov, float aspect);
extern int HSD_CObjGetProjectionType(void *);
extern float HSD_CObjGetAspect(void *);
extern float HSD_CObjGetFov(void *);
extern void Frustum_Build(void *, float, float, float, float);
extern void DebugPrintf(const char *, ...);

int Scene3D_SetupProjection(Scene3D *scene, float fov, float aspectIn) {
    float aspect;

    if (scene->active == 0) {
        return 0;
    }
    HSD_CObjSetPerspective(scene->camera, fov, aspectIn);
    if (HSD_CObjGetProjectionType(scene->camera) == 1) {
        aspect = HSD_CObjGetAspect(scene->camera);
        Frustum_Build(scene->projection, 0.017453292f * HSD_CObjGetFov(scene->camera), aspect,
                    scene->nearZ, scene->farZ);
    } else {
        DebugPrintf(lbl_802E96D0);
        DebugPrintf(lbl_802E96FC);
        DebugPrintf(lbl_802E96D0);
    }
    return 1;
}
#pragma pop
