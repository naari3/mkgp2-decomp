/* Lakitu's start flag. Built with -inline deferred, which emits the
 * functions in reverse source order (target: SetKartDriver, Render, Tick,
 * destructor, constructor). */
#include "sysdolphin/baselib/jobj.h"
#include "game/types/clNormal3D.h"

extern "C" {
float Jyugemu_Flag_Ctor_data_806CEFB8 = 1.0f;
float Jyugemu_Flag_Ctor_data_806CEFBC = 120.0f;
void __assert(const char *, int, const char *);
float (*KartDriver_GetKartRootMtx(void *))[4];
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
}

#include "game/types/clCamera.h"
#include "game/types/JyugemuFlag.h"

#include "game/types/JointTransform.h"
#include "game/clNormal3D.h"
static inline JointTransform *Transform(HSD_JObj *j) { return (JointTransform *)&j->rotate; }
#include "game/JObjInline.h"
static inline void Dirty(HSD_JObj *j) {
    if (j && !HSD_JObjMtxIsDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
JyugemuFlag::JyugemuFlag(clCamera *scene_) {
    clNormal3D *n;

    this->model = 0;
    if (scene_ == 0) {
        return;
    }
    this->model = new clNormal3D("jyugemu_flag.dat", 0);
    n = this->model;
    if (n == 0) {
        return;
    }
    clNormal3D_SetAnimLoop(n, 0.0f, 0, Jyugemu_Flag_Ctor_data_806CEFB8,
                        0.0f, Jyugemu_Flag_Ctor_data_806CEFBC);
    this->scene = scene_;
    this->driver = 0;
}

JyugemuFlag::~JyugemuFlag() {
    delete this->model;
    this->model = 0;
}

/* The target keeps `this` live across the setters the way an inlined
 * member does, so the work sits in an inline member. */
inline int JyugemuFlag::Update() {
    clCamera *scene;
    float (*matrix)[4];
    if (!this->model) return 0;
    if (!this->driver) return 0;
    scene = this->scene;
    matrix = KartDriver_GetKartRootMtx(this->driver);
    HSD_JObjSetTranslateX(Archive_GetRootJObj(this->model), scene->offsetX + matrix[0][3]);
    HSD_JObjSetTranslateY(Archive_GetRootJObj(this->model), scene->offsetY + matrix[1][3]);
    HSD_JObjSetTranslateZ(Archive_GetRootJObj(this->model), scene->offsetZ + matrix[2][3]);
    HSD_JObjSetRotationY(Archive_GetRootJObj(this->model), 0.017453292f * this->scene->yaw);
    clNormal3D_Exec(this->model);
    Object_DriveAnimMatrix(this->model);
    return 1;
}

int JyugemuFlag::Tick() {
    return Update();
}

int JyugemuFlag::Render() {
    if (this->model == 0) {
        return 0;
    }
    if (this->driver == 0) {
        return 0;
    }
    Object_RenderJObjTree(this->model, 7);
    return 1;
}

int JyugemuFlag::SetKartDriver(void *driver_) {
    if (this->driver != 0) {
        return 0;
    }
    this->driver = driver_;
    return 1;
}
