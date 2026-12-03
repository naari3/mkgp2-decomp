/* Lakitu's start flag. Built with -inline deferred, which emits the
 * functions in reverse source order (target: SetKartDriver, Render, Tick,
 * destructor, constructor). */
#include "sysdolphin/baselib/jobj.h"
#include "game/types/clNormal3D.h"

extern "C" {
extern const char lbl_806D3060[7], lbl_806D3068[5], lbl_80311DB0[];
extern const char lbl_80311DD8[];
extern const float lbl_806D3070;
extern const float lbl_806D3074;
extern float Jyugemu_Flag_Ctor_data_806CEFB8;
extern float Jyugemu_Flag_Ctor_data_806CEFBC;
void __assert(const char *, int, const char *);
HSD_JObj *Archive_GetRootJObj(void *);
float (*KartDriver_GetKartRootMtx(void *))[4];
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void clNormal3D_Exec(void *);
void Object_DriveAnimMatrix(void *);
void Object_RenderJObjTree(void *model, int mask);
void Object_DtorWithGXSync(void *model, int del);
void clNormal3D_SetScale(clNormal3D *n, float a, int mode, float b, float c, float d);
}

/* Resource offsets are added to the kart root translation each frame. */
struct FlagDesc { char pad[0x14]; float x, y, z, angle; };

struct JyugemuFlag {
    clNormal3D *model;
    FlagDesc *desc;
    void *driver;

    JyugemuFlag(FlagDesc *desc);
    ~JyugemuFlag();
    int Update();
    int Tick();
    int Render();
    int SetKartDriver(void *driver);
};

#include "game/types/JointTransform.h"
static inline JointTransform *Transform(HSD_JObj *j) { return (JointTransform *)&j->rotate; }
static inline unsigned char MatrixDirty(HSD_JObj *j) {
    unsigned int flags;
    unsigned char clean;
    if (!j) __assert(lbl_806D3060, 0x25d, lbl_806D3068);
    flags = j->flags;
    clean = 0;
    if (!(flags & 0x800000) && (flags & 0x40)) clean = 1;
    return clean;
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !MatrixDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetX(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D3060, 0x3b8, lbl_806D3068);
    Transform(j)->translation[0] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetY(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D3060, 0x3c6, lbl_806D3068);
    Transform(j)->translation[1] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetZ(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D3060, 0x3d4, lbl_806D3068);
    Transform(j)->translation[2] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void RotateY(HSD_JObj *j, float v) {
    if (!j) __assert(lbl_806D3060, 0x2b8, lbl_806D3068);
    if (j->flags & 0x20000) __assert(lbl_806D3060, 0x2b9, lbl_80311DB0);
    Transform(j)->rotation[1] = v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}


JyugemuFlag::JyugemuFlag(FlagDesc *desc_) {
    clNormal3D *n;

    this->model = 0;
    if (desc_ == 0) {
        return;
    }
    this->model = new clNormal3D(lbl_80311DD8, 0);
    n = this->model;
    if (n == 0) {
        return;
    }
    clNormal3D_SetScale(n, lbl_806D3074, 0, Jyugemu_Flag_Ctor_data_806CEFB8,
                        lbl_806D3074, Jyugemu_Flag_Ctor_data_806CEFBC);
    this->desc = desc_;
    this->driver = 0;
}

JyugemuFlag::~JyugemuFlag() {
    Object_DtorWithGXSync(this->model, 1);
    this->model = 0;
}

/* The target keeps `this` live across the setters the way an inlined
 * member does, so the work sits in an inline member. */
inline int JyugemuFlag::Update() {
    FlagDesc *desc;
    float (*matrix)[4];
    if (!this->model) return 0;
    if (!this->driver) return 0;
    desc = this->desc;
    matrix = KartDriver_GetKartRootMtx(this->driver);
    SetX(Archive_GetRootJObj(this->model), desc->x + matrix[0][3]);
    SetY(Archive_GetRootJObj(this->model), desc->y + matrix[1][3]);
    SetZ(Archive_GetRootJObj(this->model), desc->z + matrix[2][3]);
    RotateY(Archive_GetRootJObj(this->model), lbl_806D3070 * this->desc->angle);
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
