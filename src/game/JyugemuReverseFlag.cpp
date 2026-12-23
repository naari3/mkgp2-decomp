/* Lakitu's "reverse" warning flag. Built with -inline deferred, which emits
 * the functions in reverse source order (target: SetState, Render, Tick,
 * destructor, constructor, SetEnable). */
#include "game/mapeffect/WeatherSystem.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/MathInline.h"
#include "game/types/Vec3.h"
#include "game/types/clNormal3D.h"

extern "C" {
unsigned char g_jyugemuReverseFlagEnabled = 1;
void __assert(const char *, int, const char *);
HSD_JObj *Archive_GetRootJObj(void *);
float (*KartDriver_GetKartRootMtx(void *))[4];
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void clNormal3D_Exec(void *);
void Object_DriveAnimMatrix(void *);
#include "game/clGame.h"
void CObj_GetEyePosition(void *, Vec3 *);
void CObj_GetInterest(void *, Vec3 *);
void Vec3_Subtract(Vec3 *, Vec3 *, Vec3 *);
void Vec3_Normalize(Vec3 *, Vec3 *);
double sin(double);
double atan2(double, double);
void Object_RenderJObjTree(void *model, int mask);
void Object_DtorWithGXSync(void *model, int del);
void clNormal3D_SetAnimLoop(clNormal3D *n, float a, int mode, float b, float c, float d);
}


#include "game/types/JyugemuReverseFlag.h"

#include "game/types/JointTransform.h"
static inline JointTransform *Transform(HSD_JObj *j) { return (JointTransform *)&j->rotate; }
static inline unsigned char MatrixDirty(HSD_JObj *j) {
    unsigned int flags;
    unsigned char clean;
    if (!j) __assert("jobj.h", 0x25d, "jobj");
    flags = j->flags;
    clean = 0;
    if (!(flags & 0x800000) && (flags & 0x40)) clean = 1;
    return clean;
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !MatrixDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetX(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3b8, "jobj");
    Transform(j)->translation[0] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) Dirty(j);
}
static inline void SetY(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3c6, "jobj");
    Transform(j)->translation[1] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) Dirty(j);
}
static inline void SetZ(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3d4, "jobj");
    Transform(j)->translation[2] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) Dirty(j);
}
static inline void RotateY(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x2b8, "jobj");
    if (j->flags & JOBJ_USE_QUATERNION) __assert("jobj.h", 0x2b9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    Transform(j)->rotation[1] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) Dirty(j);
}


static inline void SetScale(HSD_JObj *j, Vec3 *scale) {
    if (!j) __assert("jobj.h", 0x316, "jobj");
    Transform(j)->scale[0] = scale->x;
    Transform(j)->scale[1] = scale->y;
    Transform(j)->scale[2] = scale->z;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) Dirty(j);
}

/* Add the animated vertical displacement to the kart-relative height. */
static inline float FlagHeight(float y, float bob) { return y + bob; }

void JyugemuReverseFlag::SetEnable(unsigned char enable) {
    g_jyugemuReverseFlagEnabled = enable;
}

JyugemuReverseFlag::JyugemuReverseFlag(void *driver_) {
    g_jyugemuReverseFlagEnabled = 1;
    this->model = 0;
    this->phase = 1.0f;
    this->timer = 180;
    WeatherSystem_SetReverseWarning(0);
    this->state = 0;
    this->model = new clNormal3D("jyugemu_reverse.dat", 0);
    if (this->model == 0) return;
    clNormal3D_SetAnimLoop(this->model, 0.0f, 0, 1.0f, 0.0f, 100.0f);
    Vec3 scale = { 0.75f, 0.75f, 0.75f };
    SetScale(Archive_GetRootJObj(this->model), &scale);
    this->driver = driver_;
}

JyugemuReverseFlag::~JyugemuReverseFlag() {
    delete this->model;
    this->model = 0;
}

int JyugemuReverseFlag::Tick() {
    float bob;
    float (*matrix)[4];
    void *camera;
    Vec3 target, eye, direction;
    if (!this->model) return 0;
    if (!this->driver) return 0;
    if (!g_jyugemuReverseFlagEnabled) return 0;
    if (this->state == 1) {
        if (this->phase > 0.0f) {
            float step = 0.018f;
            float phase = this->phase - step;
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
    SetX(Archive_GetRootJObj(this->model), matrix[0][3]);
    SetY(Archive_GetRootJObj(this->model), FlagHeight(28.0f + matrix[1][3], bob));
    SetZ(Archive_GetRootJObj(this->model), matrix[2][3]);
    camera = GetCourseScene3D();
    if (camera) {
        CObj_GetEyePosition(camera, &eye);
        CObj_GetInterest(camera, &target);
        Vec3_Subtract(&target, &eye, &direction);
        direction.y = 0.0f;
        Vec3_Normalize(&direction, &direction);
        RotateY(Archive_GetRootJObj(this->model), 3.1415927f + (float)atan2(direction.x, direction.z));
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
        WeatherSystem_SetReverseWarning(1);
    } else {
        WeatherSystem_SetReverseWarning(0);
    }
    this->state = state_;
}
