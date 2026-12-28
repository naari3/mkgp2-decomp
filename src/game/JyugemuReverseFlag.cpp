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
    if (this->model == 0) {
        return;
    }
    this->model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 100.0f);
    Vec scale = { 0.75f, 0.75f, 0.75f };
    HSD_JObjSetScale(this->model->GetRootJObj(), &scale);
    this->driver = (KartDriver *)driver_; /* the constructor takes a void * (FPv) */
}

JyugemuReverseFlag::~JyugemuReverseFlag() {
    delete this->model;
    this->model = 0;
}

int JyugemuReverseFlag::Tick() {
    float bob;
    float(*matrix)[4];
    clCamera *camera;
    Vec target, eye, direction;
    if (!this->model) {
        return 0;
    }
    if (!this->driver) {
        return 0;
    }
    if (!g_jyugemuReverseFlagEnabled) {
        return 0;
    }
    if (this->state == 1) {
        if (this->phase > 0.0f) {
            float phase = this->phase - 0.018f;
            this->phase = phase;
            if (phase < 0.0f) {
                this->phase = 0.0f;
            }
        }
    } else {
        if (this->phase < 1.0f) {
            float step = 0.012f;
            float phase = this->phase + step;
            this->phase = phase;
            if (phase > 1.0f) {
                this->phase = 1.0f;
            }
        }
    }
    bob = 40.0f * (float)sin(this->phase);
    matrix = this->driver->GetKartRootMtx();
    HSD_JObjSetTranslateX(this->model->GetRootJObj(), matrix[0][3]);
    HSD_JObjSetTranslateY(this->model->GetRootJObj(), 28.0f + matrix[1][3] + bob);
    HSD_JObjSetTranslateZ(this->model->GetRootJObj(), matrix[2][3]);
    camera = GetCourseScene3D();
    if (camera) {
        camera->GetEyePosition(&eye);
        camera->GetInterest(&target);
        PSVECSubtract(&target, &eye, &direction);
        direction.y = 0.0f;
        PSVECNormalize(&direction, &direction);
        HSD_JObjSetRotationY(this->model->GetRootJObj(), 3.1415927f + (float)atan2(direction.x, direction.z));
    }
    this->model->Exec();
    this->model->DriveAnimMatrix();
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
    model->RenderJObjTree(7);
    return 1;
}

void JyugemuReverseFlag::SetReversing(unsigned char reversing) {
    if (reversing == 1) {
        if (--this->timer <= 0) {
            /* transition now */
        } else {
            return;
        }
    } else {
        this->timer = 180;
    }

    if (reversing == 1) {
        RaceSound_SetReverseWarning(1);
    } else {
        RaceSound_SetReverseWarning(0);
    }
    this->state = reversing;
}
