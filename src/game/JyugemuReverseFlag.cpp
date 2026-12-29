/* Lakitu's "reverse" warning flag. Built with -inline deferred, which emits
 * the functions in reverse source order (target: SetState, Render, Tick,
 * destructor, constructor, SetEnable). */
#include "game/DegToRad.h"
#include "game/RaceSound.h"
#include "game/Scene3D.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/MathInline.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"

#include "sysdolphin/baselib/debug.h"
#include "game/KartItem.h"
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
#include "game/types/math_fns.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/JointTransform.h"
#include "game/JObjInline.h"
#include "game/types/clCamera.h"
#include "game/JyugemuReverseFlag.h"
extern "C" {
unsigned char g_jyugemuReverseFlagEnabled = 1;
}

void JyugemuReverseFlag::SetEnable(unsigned char enable) {
    g_jyugemuReverseFlagEnabled = enable;
}

/* Lakitu's reverse sign (jyugemu_reverse.dat, at 0.75) over driver,
 * hidden, with the warning sound off. */
JyugemuReverseFlag::JyugemuReverseFlag(KartDriver *driver) {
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
    this->driver = driver;
}

JyugemuReverseFlag::~JyugemuReverseFlag() {
    delete this->model;
    this->model = 0;
}

/* Lowers the sign over the kart while it drives the wrong way (state 1)
 * and raises it out of view otherwise, facing the camera. */
int JyugemuReverseFlag::Tick() {
    float(*matrix)[4];
    Vec target, eye, direction;
    if (!model) {
        return 0;
    }
    if (!driver) {
        return 0;
    }
    if (!g_jyugemuReverseFlagEnabled) {
        return 0;
    }
    if (state == 1) {
        if (phase > 0.0f) {
            if ((phase -= 0.018f) < 0.0f) {
                phase = 0.0f;
            }
        }
    } else {
        if (phase < 1.0f) {
            if ((phase += 0.012f) > 1.0f) {
                phase = 1.0f;
            }
        }
    }
    float bob = 40.0f * sinf(phase);
    matrix = driver->GetKartRootMtx();
    HSD_JObjSetTranslateX(model->GetRootJObj(), matrix[0][3]);
    HSD_JObjSetTranslateY(model->GetRootJObj(), 28.0f + matrix[1][3] + bob);
    HSD_JObjSetTranslateZ(model->GetRootJObj(), matrix[2][3]);
    clCamera *camera = GetCourseScene3D();
    if (camera) {
        camera->GetEyePosition(&eye);
        camera->GetInterest(&target);
        PSVECSubtract(&target, &eye, &direction);
        direction.y = 0.0f;
        PSVECNormalize(&direction, &direction);
        HSD_JObjSetRotationY(model->GetRootJObj(), MTXDegToRad(180.0f) + atan2f(direction.x, direction.z));
    }
    model->Exec();
    model->DriveAnimMatrix();
    return 1;
}

/* Draws the sign unless it is fully raised or switched off. */
int JyugemuReverseFlag::Render() {
    clNormal3D *model = this->model;
    if (model == 0) {
        return 0;
    }
    if (phase >= 1.0f) {
        return 0;
    }
    if (g_jyugemuReverseFlagEnabled == 0) {
        return 0;
    }
    model->RenderJObjTree(7);
    return 1;
}

/* Called each frame: after 180 frames of driving the wrong way the sign
 * comes down with the warning sound; driving the right way resets it at
 * once. */
void JyugemuReverseFlag::SetReversing(unsigned char reversing) {
    if (reversing == 1) {
        if (--timer <= 0) {
            /* transition now */
        } else {
            return;
        }
    } else {
        timer = 180;
    }

    if (reversing == 1) {
        RaceSound_SetReverseWarning(1);
    } else {
        RaceSound_SetReverseWarning(0);
    }
    state = reversing;
}
