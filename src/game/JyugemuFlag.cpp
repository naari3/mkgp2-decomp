/* Lakitu's start flag. Built with -inline deferred, which emits the
 * functions in reverse source order (target: SetKartDriver, Render, Tick,
 * destructor, constructor). */
#include "game/DegToRad.h"
#include "game/JyugemuFlag.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/clNormal3D.h"

#include "sysdolphin/baselib/debug.h"
#include "game/KartItem.h"
#include "game/types/clCamera.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JointTransform.h"
#include "game/clNormal3D.h"
#include "game/JObjInline.h"
extern "C" {
float g_jyugemuFlagAnimSpeed = 1.0f;
float g_jyugemuFlagAnimEndFrame = 120.0f;
}

/* Loads the flag model (looping its animation) when there is a scene. */
JyugemuFlag::JyugemuFlag(clCamera *scene_) {
    this->model = 0;
    if (scene_ == 0) {
        return;
    }
    this->model = new clNormal3D("jyugemu_flag.dat", 0);
    clNormal3D *n = this->model;
    if (n == 0) {
        return;
    }
    n->SetAnimLoop(0.0f, 0, g_jyugemuFlagAnimSpeed, 0.0f, g_jyugemuFlagAnimEndFrame);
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
    float(*matrix)[4];
    if (!model) {
        return 0;
    }
    if (!driver) {
        return 0;
    }
    scene = this->scene;
    matrix = driver->GetKartRootMtx();
    HSD_JObjSetTranslateX(model->GetRootJObj(), scene->offsetX + matrix[0][3]);
    HSD_JObjSetTranslateY(model->GetRootJObj(), scene->offsetY + matrix[1][3]);
    HSD_JObjSetTranslateZ(model->GetRootJObj(), scene->offsetZ + matrix[2][3]);
    HSD_JObjSetRotationY(model->GetRootJObj(), MTXDegToRad(this->scene->yaw));
    model->Exec();
    model->DriveAnimMatrix();
    return 1;
}

int JyugemuFlag::Tick() {
    return Update();
}

int JyugemuFlag::Render() {
    if (model == 0) {
        return 0;
    }
    if (driver == 0) {
        return 0;
    }
    model->RenderJObjTree(7);
    return 1;
}

int JyugemuFlag::SetKartDriver(KartDriver *driver_) {
    if (driver != 0) {
        return 0;
    }
    driver = driver_;
    return 1;
}
