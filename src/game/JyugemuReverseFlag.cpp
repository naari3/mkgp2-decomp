/* Lakitu's "reverse" warning flag. Built with -inline deferred, which emits
 * the functions in reverse source order (target: SetState, Render, Tick,
 * destructor, constructor, SetEnable). */
#include "sysdolphin/baselib/jobj.h"
#include "game/MathInline.h"
#include "game/types/Vec3.h"
#include "game/types/clNormal3D.h"

extern "C" {
extern const char lbl_806D308C[7], lbl_806D3094[5], lbl_80311DFC[];
extern const char lbl_80311E24[];
extern const float lbl_806D3078, lbl_806D307C, lbl_806D3080, lbl_806D3084, lbl_806D3088, lbl_806D309C, lbl_806D30A0, lbl_806D30A4;
extern unsigned char Jyugemu_ReverseFlag_data_806CEFC0[8];
void __assert(const char *, int, const char *);
HSD_JObj *Archive_GetRootJObj(void *);
float (*KartDriver_GetKartRootMtx(void *))[4];
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void clNormal3D_Exec(void *);
void Object_DriveAnimMatrix(void *);
void *GetCourseScene3D(void);
void CObj_LoadProjMatrix(void *, Vec3 *);
void CObj_ApplyScissor(void *, Vec3 *);
void Vec3_Subtract(Vec3 *, Vec3 *, Vec3 *);
void Vec3_Normalize(Vec3 *, Vec3 *);
double sin(double);
double atan2(double, double);
void WeatherSystem_SetReverseWarning(unsigned char);
void Object_RenderJObjTree(void *model, int mask);
void Object_DtorWithGXSync(void *model, int del);
void clNormal3D_SetScale(clNormal3D *n, float a, int mode, float b, float c, float d);
}

/* The aggregate's word overlay preserves its copy across the root lookup. */
union ReverseVec3 {
    struct { float x, y, z; } f;
    unsigned int words[3];
};
extern "C" const ReverseVec3 Jyugemu_ReverseFlag_Ctor_rodata_80311DF0;

struct JyugemuReverseFlag {
    clNormal3D *model;
    void *driver;
    unsigned char state;
    int timer;
    float phase;

    static void SetEnable(unsigned char enable);
    JyugemuReverseFlag(void *driver);
    ~JyugemuReverseFlag();
    int Tick();
    int Render();
    void SetState(unsigned char state);
};

#include "game/types/JointTransform.h"
static inline JointTransform *Transform(HSD_JObj *j) { return (JointTransform *)&j->rotate; }
static inline unsigned char MatrixDirty(HSD_JObj *j) {
    unsigned int flags;
    unsigned char clean;
    if (!j) __assert(lbl_806D308C, 0x25d, lbl_806D3094);
    flags = j->flags;
    clean = 0;
    if (!(flags & 0x800000) && (flags & 0x40)) clean = 1;
    return clean;
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !MatrixDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetX(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D308C, 0x3b8, lbl_806D3094);
    Transform(j)->translation[0] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetY(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D308C, 0x3c6, lbl_806D3094);
    Transform(j)->translation[1] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetZ(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D308C, 0x3d4, lbl_806D3094);
    Transform(j)->translation[2] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void RotateY(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D308C, 0x2b8, lbl_806D3094);
    if (j->flags & 0x20000) __assert(lbl_806D308C, 0x2b9, lbl_80311DFC);
    Transform(j)->rotation[1] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}


static inline void SetScale(HSD_JObj *j, ReverseVec3 *scale) {
    if (!j) __assert(lbl_806D308C, 0x316, lbl_806D3094);
    Transform(j)->scale[0] = scale->f.x;
    Transform(j)->scale[1] = scale->f.y;
    Transform(j)->scale[2] = scale->f.z;
    if (!(j->flags & 0x2000000)) Dirty(j);
}

/* Add the animated vertical displacement to the kart-relative height. */
static inline float FlagHeight(float y, float bob) { return y + bob; }

void JyugemuReverseFlag::SetEnable(unsigned char enable) {
    Jyugemu_ReverseFlag_data_806CEFC0[0] = enable;
}

JyugemuReverseFlag::JyugemuReverseFlag(void *driver_) {
    ReverseVec3 scale;
    Jyugemu_ReverseFlag_data_806CEFC0[0] = 1;
    this->model = 0;
    this->phase = lbl_806D3078;
    this->timer = 180;
    WeatherSystem_SetReverseWarning(0);
    this->state = 0;
    this->model = new clNormal3D(lbl_80311E24, 0);
    if (this->model == 0) return;
    clNormal3D_SetScale(this->model, lbl_806D307C, 0, lbl_806D3078, lbl_806D307C, lbl_806D30A4);
    scale = Jyugemu_ReverseFlag_Ctor_rodata_80311DF0;
    SetScale(Archive_GetRootJObj(this->model), &scale);
    this->driver = driver_;
}

JyugemuReverseFlag::~JyugemuReverseFlag() {
    Object_DtorWithGXSync(this->model, 1);
    this->model = 0;
}

int JyugemuReverseFlag::Tick() {
    float bob;
    float (*matrix)[4];
    void *camera;
    Vec3 target, eye, direction;
    if (!this->model) return 0;
    if (!this->driver) return 0;
    if (!Jyugemu_ReverseFlag_data_806CEFC0[0]) return 0;
    if (this->state == 1) {
        if (this->phase > lbl_806D307C) {
            float phase = this->phase - lbl_806D3080;
            this->phase = phase;
            if (phase < lbl_806D307C) this->phase = lbl_806D307C;
        }
    } else {
        if (this->phase < lbl_806D3078) {
            float phase = this->phase + lbl_806D3084;
            this->phase = phase;
            if (phase > lbl_806D3078) this->phase = lbl_806D3078;
        }
    }
    bob = lbl_806D3088 * (float)sin(this->phase);
    matrix = KartDriver_GetKartRootMtx(this->driver);
    SetX(Archive_GetRootJObj(this->model), matrix[0][3]);
    SetY(Archive_GetRootJObj(this->model), FlagHeight(lbl_806D309C + matrix[1][3], bob));
    SetZ(Archive_GetRootJObj(this->model), matrix[2][3]);
    camera = GetCourseScene3D();
    if (camera) {
        CObj_LoadProjMatrix(camera, &eye);
        CObj_ApplyScissor(camera, &target);
        Vec3_Subtract(&target, &eye, &direction);
        direction.y = lbl_806D307C;
        Vec3_Normalize(&direction, &direction);
        RotateY(Archive_GetRootJObj(this->model), lbl_806D30A0 + (float)atan2(direction.x, direction.z));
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
    if (this->phase >= lbl_806D3078) {
        return 0;
    }
    if (Jyugemu_ReverseFlag_data_806CEFC0[0] == 0) {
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
