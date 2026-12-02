#include "game/objview/emitter_private.h"
extern "C" void Draw__16clRBShootingStarFv(ViewEmitter *o) {
    ViewMatrixParticle *p;
    ViewBillboardParticle *q;
    int i;
    Mtx *view;
    Vec3f pos;
    if (o->count == 0) return;
    view = CObj_GetProjMatrix_Cached(GetCourseScene3D());
    for (i = 0; i < o->count; i++) {
        p = &o->matrices[i];
        if (!(p->age < lbl_806D9440)) {
            pos.x = p->matrix[0][3];
            pos.y = p->matrix[1][3];
            pos.z = p->matrix[2][3];
            if (Cull_SphereVisible(&pos, lbl_806D9444)) {
                Object_SetField8_AndDirty(o->model, p->age);
                Object_SetAnimBinding(o->model, p->matrix, 0);
                clNormal3D_Exec(o->model);
                Object_DriveAnimMatrix(o->model);
                Object_RenderJObjTree(o->model, 7);
            }
        }
    }
    GXChannel ch(Archive_GetRootJObj(o->billboard), HSD_JObjGetDObj(Archive_GetRootJObj(o->billboard)), 0x40000000, 1);
    Mtx m;
    { int i; for (i = 0; i < 60; i++) {
        q = &o->particles[i];
        if (!(q->age < lbl_806D9440) && Cull_SphereVisible(&q->pos, lbl_806D9448)) {
            PSMTXScale(m, q->scale, q->scale, q->scale);
            PSMTXConcat(m, *view, m);
            m[0][3] = q->pos.x;
            m[1][3] = q->pos.y;
            m[2][3] = q->pos.z;
            Object_SetColorAlphaOnly(o->billboard, 0, q->alpha);
            GXChannel_PushTransform(&ch, m);
        }
    } }
}


