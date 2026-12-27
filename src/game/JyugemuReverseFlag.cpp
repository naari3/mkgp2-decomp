/* Lakitu's "reverse" warning flag. Built with -inline deferred, which emits
 * the functions in reverse source order (target: SetState, Render, Tick,
 * destructor, constructor, SetEnable). */
#include "game/mapeffect/WeatherSystem.h"
#include "game/Scene3D.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/MathInline.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"

extern "C" {
unsigned char g_jyugemuReverseFlagEnabled = 1;
#include "sysdolphin/baselib/debug.h"
#include "game/KartItem.h"
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
#include "game/types/math_fns.h"
}


#include "game/types/JyugemuReverseFlag.h"

#include "game/types/JointTransform.h"
static inline JointTransform *Transform(HSD_JObj *j) { return (JointTransform *)&j->rotate; }
#include "game/JObjInline.h"
#include "game/types/clCamera.h"

void JyugemuReverseFlag::SetEnable(unsigned char enable) {
    g_jyugemuReverseFlagEnabled = enable;
}

JyugemuReverseFlag::JyugemuReverseFlag(void *driver_) {
    g_jyugemuReverseFlagEnabled = 1;
    this->model = 0;
    this->phase = 1.0f;
    this->timer = 180;
    RaceSound_SetReverseWarning(0);
    this->state = 0;
    this->model = new clNormal3D("jyugemu_reverse.dat", 0);
    if (this->model == 0) return;
    clNormal3D_SetAnimLoop(this->model, 0.0f, 0, 1.0f, 0.0f, 100.0f);
    Vec scale = { 0.75f, 0.75f, 0.75f };
    HSD_JObjSetScale(Object_GetRootJObj(this->model), &scale);
    this->driver = (KartDriver *)driver_; /* the constructor takes a void * (FPv) */
}

JyugemuReverseFlag::~JyugemuReverseFlag() {
    delete this->model;
    this->model = 0;
}

int JyugemuReverseFlag::Tick() {
    float bob;
    float *matrix;
    clCamera *camera;
    Vec target, eye, direction;
    if (!this->model) return 0;
    if (!this->driver) return 0;
    if (!g_jyugemuReverseFlagEnabled) return 0;
    if (this->state == 1) {
        if (this->phase > 0.0f) {
            float phase = this->phase - 0.018f;
            this->phase = phase;
            if (phase < 0.0f) this->phase = 0.0f;
        }
    } else {
        if (this->phase < 1.0f) {
            float step = 0.012f;
            float phase = this->phase + step;
            this->phase = phase;
            if (phase > 1.0f) this->phase = 1.0f;
        }
    }
    bob = 40.0f * (float)sin(this->phase);
    matrix = KartDriver_GetKartRootMtx(this->driver);
    HSD_JObjSetTranslateX(Object_GetRootJObj(this->model), matrix[3]);
    HSD_JObjSetTranslateY(Object_GetRootJObj(this->model), 28.0f + matrix[7] + bob);
    HSD_JObjSetTranslateZ(Object_GetRootJObj(this->model), matrix[11]);
    camera = GetCourseScene3D();
    if (camera) {
        camera->GetEyePosition(&eye);
        camera->GetInterest(&target);
        PSVECSubtract(&target, &eye, &direction);
        direction.y = 0.0f;
        PSVECNormalize(&direction, &direction);
        HSD_JObjSetRotationY(Object_GetRootJObj(this->model), 3.1415927f + (float)atan2(direction.x, direction.z));
    }
    clNormal3D_Exec(this->model);
    Object_DriveAnimMatrix(this->model);
    return 1;
}

int JyugemuReverseFlag::Render() {
    clNormal3D *model = this->model;
    if (model == 0) {
        return 0;
    }
    if (this->phase >= 1.0f) {
        return 0;
    }
    if (g_jyugemuReverseFlagEnabled == 0) {
        return 0;
    }
    Object_RenderJObjTree(model, 7);
    return 1;
}

void JyugemuReverseFlag::SetState(unsigned char state_) {
    if (state_ == 1) {
        if (--this->timer <= 0) {
            /* transition now */
        } else {
            return;
        }
    } else {
        this->timer = 180;
    }

    if (state_ == 1) {
        RaceSound_SetReverseWarning(1);
    } else {
        RaceSound_SetReverseWarning(0);
    }
    this->state = state_;
}
