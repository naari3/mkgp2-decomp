/* nsCarBodyDamage: the car body's five damage actions (impact, tornado lift,
 * explosion tumble, slip, tractor-beam spin) under their abstract base
 * clDamageAction, and C7ItemOwners, the per-car owner that creates them.
 * One original TU, 0x80052FB0..0x80056150, merged from 20 units
 * (docs/notes/rtti_classes.md, "nsCarBodyDamage").
 *
 * GC/2.0, code generated as it is read: the definitions are in address
 * order. The compiler emits the base lists, the six vtables, the RTTI
 * records and names in the target's order: each derived class is queued
 * at its destructor (the key function), the base, whose destructor is
 * inline, when ~clDamage first names its table, and the queue is emitted
 * last in, first out. The out-of-line ~clDamageAction follows the
 * C7ItemOwners constructor, whose exception table is its first user.
 * clTornadoDamage::Work, clFlyDamage::Snap and clTractorBeamDamage::Work are
 * inline and read in that order (the order of their initialiser images at
 * .rodata 0x802EDB20); the two Work copies come out behind their Tick.
 * The arming helpers that set
 * a damage action up from outside (BossGrab, the TryArm functions,
 * ExplosionTumble_Init, TornadoLift, TryArmInit) keep the views of their old
 * units, each old unit in its own namespace; the Init bodies still read the
 * object through their old C views (cast of `this`).
 *
 * -sym on: the four weak C7Owner destructors are the .text of
 * game/C7ItemOwnersPrivate.h, so they land behind the Tick functions. */
#include "game/types/KartDriver.h"
#include "game/C7ItemOwnersPrivate.h"
#include "game/MathInline.h"
#include "game/C7ItemCtorPrivate.h"

extern "C" {
float Saturate_Double(float v, float lo, float hi);
unsigned char CarObject_IsAirborne(void *kart);
unsigned char KartItem_GetCarObjectState_2bc(void *kart);
void KartItem_SetCarObjectField2d4Float(void *kart, float v);
void KartItem_SetCarObjectField1c8Float(void *kart, float v);
void KartItem_SetCarVelocityVec3(void *kart, void *v);
void KartItem_StopCarObjectSE(void *kart, float v);
void CarObject_SetMatrix(void *kart, void *mtx);
void CarObject_SetRotation(void *kart, void *mtx);
void KartItem_TryArmBoostOnLanding(void *kart, int arg);
unsigned char SpecialFaceMesh_RaycastThunk(void *mesh, Vec3f *from, Vec3f *to, Vec3f *hit, Vec3f *normal);
extern void *g_specialFaceMesh;
void CarObject_SetPosition(void *kart, void *pos);
double cos(double);
double sin(double);
}

/* A 4x4 matrix, read as rows (m) or as one array (v). */
struct FxMatrix {
    union {
        float v[16];
        float m[4][4];
    };
};

/* Same row-major concat as clItemBoxResponder_DrawDebrisParticle.c. */
static inline void FxConcat(FxMatrix *out, const FxMatrix *a, const FxMatrix *b) {
    float tmp[16];
    float *m;
    int k, i, j;
    if (out == a || out == b) m = tmp;
    else m = out->v;
    k = 0;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            float sum = a->v[k] * b->v[j];
            sum += a->v[k + 1] * b->v[4 + j];
            sum += a->v[k + 2] * b->v[8 + j];
            sum += a->v[k + 3] * b->v[12 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; ++i) out->v[i] = tmp[i];
    }
}

static inline void FxIdentity(FxMatrix *m) {
    int i;
    for (i = 0; i < 16; ++i) m->v[i] = 0.0f;
    m->v[0] = m->v[5] = m->v[10] = m->v[15] = 1.0f;
}

static inline float FxCos(float angle) { return (float)cos(angle); }
static inline float FxSin(float angle) { return (float)sin(angle); }

static inline void FxRotateY(FxMatrix *out, const FxMatrix *in, float angle) {
    FxMatrix rot;
    float c, s;
    FxIdentity(&rot);
    c = FxCos(angle);
    s = FxSin(angle);
    rot.v[0] = c; rot.v[8] = s; rot.v[10] = c; rot.v[2] = -s;
    FxConcat(&rot, &rot, in);
    *out = rot;
}

/* C7Vec (C7ItemCtorPrivate.h): its empty out-of-line dtor is Vec3c_Dtor. */
struct FxVec {
    float x, y, z;
    FxVec() {}
    ~FxVec() {}
    void Set(float vx, float vy, float vz) {
        x = vx;
        y = vy;
        z = vz;
    }
};

static inline void FxSetTrans(FxMatrix *m, float x, float y, float z) {
    m->v[12] = x;
    m->v[13] = y;
    m->v[14] = z;
}

extern "C" {
unsigned char CarObject_IsAirborne(void *kart);
unsigned char KartItem_GetCarObjectState_2bc(void *kart);
}

namespace nsCarBodyDamage {
class clDamageAction;
class clDamage;
class clTornadoDamage;
class clFlyDamage;
class clSlipDamage;
class clTractorBeamDamage;
}

/* The car body's damage actions: one of each, owned through C7Owner. */
struct C7ItemOwners {
    void *kart;
    C7Owner<nsCarBodyDamage::clDamage> impact;
    C7Owner<nsCarBodyDamage::clTornadoDamage> quake;
    C7Owner<nsCarBodyDamage::clFlyDamage> jump;
    C7Owner<nsCarBodyDamage::clSlipDamage> damp;
    C7Owner<nsCarBodyDamage::clTractorBeamDamage> spin;
    nsCarBodyDamage::clDamageAction *active; /* the running action, 0 when none */
    C7ItemOwners(void *);
    ~C7ItemOwners();

    bool IsLanded() {
        if (CarObject_IsAirborne(kart) == 1 || KartItem_GetCarObjectState_2bc(kart) == 1) {
            return true;
        }
        return false;
    }
};

namespace nsCarBodyDamage {

/* Init and Tick are pure, so the base table (0x803F7738) has zero slots. */
class clDamageAction {
public:
    virtual void Init() = 0;
    virtual bool Tick() = 0;
    virtual ~clDamageAction() {}
    void SetKartPos(float x, float y, float z);
    C7ItemOwners *owner;
};

/* Spin (tractor beam). */
class clTractorBeamDamage : public clDamageAction {
public:
    clTractorBeamDamage(C7ItemOwners *o) { owner = o; armed = 0; Init(); }
    virtual ~clTractorBeamDamage();
    virtual void Init();
    virtual bool Tick();
    void Work();
    C7Vec pos;
    int count;
    float t;
    FxMatrix start; /* the grab pose; Work lifts its translation */
    FxMatrix mtx;
    int timer;
    int armed;
};

/* Damp (slip). */
class clSlipDamage : public clDamageAction {
public:
    clSlipDamage(C7ItemOwners *o) { owner = o; Init(); }
    virtual ~clSlipDamage();
    virtual void Init();
    virtual bool Tick();
    C7Vec vel;
    float value;
    float step;
    int timer;
};

/* Jump (explosion tumble). */
class clFlyDamage : public clDamageAction {
public:
    clFlyDamage(C7ItemOwners *o) { owner = o; Init(); }
    virtual ~clFlyDamage();
    virtual void Init();
    virtual bool Tick();
    void Snap();
    C7Vec vel;
    FxMatrix start; /* the launch pose; its translation is the position */
    FxMatrix mtx;
    FxMatrix rot;
    C7Vec spin;
    int timer;
};

/* Quake (tornado lift). */
class clTornadoDamage : public clDamageAction {
public:
    clTornadoDamage(C7ItemOwners *o) { owner = o; Init(); }
    virtual ~clTornadoDamage();
    virtual void Init();
    virtual bool Tick();
    void Work();
    C7Vec base;
    int count;
    C7Vec axis;
    FxMatrix start; /* the lift pose; Work moves its translation */
    FxMatrix mtx;
    int timer;
};

/* Impact. */
class clDamage : public clDamageAction {
public:
    clDamage(C7ItemOwners *o) { owner = o; Init(); }
    virtual ~clDamage();
    virtual void Init();
    virtual bool Tick();
    C7Vec vel;
    FxMatrix start; /* the hit pose; its translation is the position */
    FxMatrix mtx;
    FxMatrix rot;
    int timer;
    C7Vec axis; /* the tumble axis */
    float angle;
    int count;
};

}

inline void nsCarBodyDamage::clDamageAction::SetKartPos(float x, float y, float z) {
    FxVec p;
    p.Set(x, y, z);
    CarObject_SetPosition(owner->kart, &p);
}

/* 0x80055640 */
inline void nsCarBodyDamage::clTornadoDamage::Work() {
    if (timer <= 0) {
        start.v[13] -= 0.85f;
        SetKartPos(start.v[12], start.v[13], start.v[14]);
        return;
    }
    float angle = 0.0f;
    int r = timer % 60;
    if (r > 0) {
        angle = (float)(3.14159265358979323846 / 180.0 * (360.0f * ((float)r / 60.0f)));
    }
    float amp = 45.0f * FxSin(3.1415927f * Saturate_Double((float)timer / 60.0f, 0.0f, 1.0f));
    angle = 2.0f * angle;
    start.v[12] = amp * FxCos(angle) + base.x;
    start.v[13] += axis.y;
    start.v[14] = amp * FxSin(angle) + base.z;
    void *mesh;
    if ((mesh = g_specialFaceMesh) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { base.x, start.v[13] + 25.0f, base.z };
        Vec3f to = { base.x, start.v[13] - axis.y, base.z };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            start.v[13] = hit.y - 25.0f;
        }
    }
    FxRotateY(&mtx, &mtx, 0.10471976f);
    FxSetTrans(&mtx, start.v[12], start.v[13], start.v[14]);
    axis.y += -0.85f;
    timer--;
    if (axis.y < 0.0f) {
        axis.y = 0.0f;
    }
    CarObject_SetMatrix(owner->kart, &mtx);
}

inline void nsCarBodyDamage::clFlyDamage::Snap() {
    void *mesh;
    if ((mesh = g_specialFaceMesh) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { start.v[12], start.v[13] + 25.0f, start.v[14] };
        Vec3f to = { start.v[12], start.v[13] - vel.y, start.v[14] };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            start.v[13] = hit.y - 25.0f;
        }
    }
}

/* 0x80054C00 */
inline void nsCarBodyDamage::clTractorBeamDamage::Work() {
    t = Saturate_Double(0.05f + t, 0.0f, 1.0f);
    if (timer <= 0) {
        KartItem_SetCarObjectField2d4Float(owner->kart, 14.0f);
        *((unsigned char *)owner->kart + 0xD4) = 1;
        return;
    }
    start.v[12] = pos.x;
    start.v[13] = pos.y * (1.0f - t) + (17.0f + pos.y) * t;
    start.v[14] = pos.z;
    void *mesh;
    if ((mesh = g_specialFaceMesh) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { pos.x, start.v[13], pos.z };
        Vec3f to = { pos.x, start.v[13] - 5.0f, pos.z };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            start.v[13] = hit.y - 25.0f;
        }
    }
    FxRotateY(&mtx, &mtx, 0.20943952f);
    FxSetTrans(&mtx, start.v[12], start.v[13], start.v[14]);
    timer--;
    CarObject_SetMatrix(owner->kart, &mtx);
}

/* Declarations for the functions below (some are called before their
 * definitions). */
extern "C" {
extern void KartItem_SetCarObjectField2d4Float(void *car, float value);
extern double sin(double);
extern double cos(double);
extern struct KartDriver *CarObject_GetRenderObj(void *car);
extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);
void ItemEffectBus_OrMask(void *, unsigned long long);
}

namespace unit_ExplosionTumble_Init {
extern "C" void ExplosionTumble_Init(nsCarBodyDamage::clFlyDamage* __restrict self, C7Vec* __restrict position, C7Vec* __restrict velocity, FxMatrix* __restrict pose);
}
namespace unit_ItemEffectImpact_TryArmInit {
extern "C" void ItemEffectImpact_TryArmInit(nsCarBodyDamage::clDamage* __restrict self, C7Vec* __restrict velocity, FxMatrix* __restrict pose, int timer);
}

/* 0x80052FB0..0x80053168 (was ItemEffect_BossGrab.cpp) */
namespace unit_ItemEffect_BossGrab {
/* Boss grab item effect: copies the pose into the grab state. */

extern "C" int ItemEffect_BossGrab(C7ItemOwners *__restrict owners, const FxMatrix *__restrict pose,
                                   int flags, int duration)
{
    if (owners->active != 0) return 0;
    owners->active = owners->spin.p;
    nsCarBodyDamage::clTractorBeamDamage *spin = owners->spin.p;
    spin->Init();
    spin->count = 0;
    spin->t = 0.0f;
    for (int i=0;i<16;i++) spin->start.v[i]=pose->v[i];
    for (int i=0;i<16;i++) spin->mtx.v[i]=pose->v[i];
    spin->timer = duration;
    float x, y, z;
    z=spin->start.v[14];
    y=spin->start.v[13];
    x=spin->start.v[12];
    spin->pos.x=x; spin->pos.y=y; spin->pos.z=z;
    ((unsigned char *)spin->owner->kart)[0xD4] = 0;
    spin->armed = flags;
    ItemEffectBus_OrMask(CarObject_GetRenderObj(spin->owner->kart)->itemBus, 0x20000000000ULL);
    return 1;
}

}

/* 0x80053168..0x80053290 (was ItemState_InitKeyframeBufferAndArm.c) */
extern "C" {
extern struct KartDriver *CarObject_GetRenderObj(void *car);
extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);
}
namespace unit_ItemState_InitKeyframeBufferAndArm {
extern "C" {

static inline void KeyframeMtx_Identity(FxMatrix *m, float zero, float one)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m->m[i][j] = zero;
        }
    }
    m->m[3][3] = one;
    m->m[2][2] = one;
    m->m[1][1] = one;
    m->m[0][0] = one;
}

/* 0x80053168: reset the keyframe buffers and arm the owner's car. */

}
}
void nsCarBodyDamage::clTractorBeamDamage::Init()
{
    using namespace unit_ItemState_InitKeyframeBufferAndArm;
    float one = 1.0f;
    float zero = 0.0f;

    pos.x = zero;
    pos.y = zero;
    pos.z = zero;
    KeyframeMtx_Identity(&start, zero, one);
    KeyframeMtx_Identity(&mtx, zero, one);
    timer = 0;
    KartItem_SetCarObjectField2d4Float(owner->kart, 35.0f);
    ((unsigned char *)owner->kart)[0xD4] = 1;
    ItemEffectBus_ClearMask(CarObject_GetRenderObj(owner->kart)->itemBus, 0x20000000000ULL);
    armed = 0;
}

/* 0x80053290..0x800532D4 (was ItemStateSlotC_TryArm.c) */
namespace unit_ItemStateSlotC_TryArm {
extern "C" {

/* 0x80053290: arm the fly action with the explosion tumble if none is running. */
int ItemStateSlotC_TryArm(C7ItemOwners *owners, C7Vec *position, C7Vec *velocity, FxMatrix *pose)
{
    if (owners->active != 0) {
        return 0;
    }
    owners->active = owners->jump.p;
    unit_ExplosionTumble_Init::ExplosionTumble_Init(owners->jump.p, position, velocity, pose);
    return 1;
}

}
}

/* 0x800532D4..0x8005399C (was ExplosionTumble_Init.cpp) */
namespace unit_ExplosionTumble_Init {

extern "C" {
extern double sin(double);
extern double cos(double);
}
struct C7Quat { float x,y,z,w; ~C7Quat() {} };
static inline float PositiveRoot(float squared) {
    double guess = __frsqrte(squared);
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    volatile float result = (float)(squared * guess);
    return result;
}
static inline void Root(float &squared) {
    if (squared > 0.0f) squared = PositiveRoot(squared);
}
static inline void Normalize(C7Vec* v) {
    float length=v->z*v->z+(v->x*v->x+v->y*v->y);
    Root(length);
    if(length<=0.0f) { v->z=0.0f; v->y=0.0f; v->x=0.0f; }
    else { float inv=1.0f/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}
static inline float LengthSquared(float x, float y, float z) {
    // Preserve the rounded component products before summing X + Y, then Z.
    float yy=y*y;
    float xx=x*x;
    float zz=z*z;
    return zz+(xx+yy);
}
static inline void NormalizeCopy(C7Vec* v, const C7Vec* src) {
    float z=src->z;
    float y=src->y;
    *v=*src;
    float length=LengthSquared(src->x,y,z);
    Root(length);
    if(length<=0.0f) {v->z=0.0f;v->y=0.0f;v->x=0.0f;}
    else {float inv=1.0f/length;v->x*=inv;v->y*=inv;v->z*=inv;}
}
static inline float RowRoot(float squared) {
    if (squared > 0.0f) return PositiveRoot(squared);
    return squared;
}
static inline void NormalizeRow(C7Vec *v, const float (&row)[4]) {
    float z = row[2];
    float y = row[1];
    v->x = row[0];
    v->y = y;
    v->z = z;
    float length = RowRoot(LengthSquared(row[0], y, z));
    if (length <= 0.0f) {
        v->z = 0.0f;
        v->y = 0.0f;
        v->x = 0.0f;
    } else {
        float inverse = 1.0f / length;
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}
static inline float Dot(const C7Vec* a, const C7Vec* b) {
    float x=a->x*b->x, y=a->y*b->y, z=a->z*b->z;
    return z+(x+y);
}
static inline void Scale(C7Vec* a, float scale) {
    a->x*=scale; a->y*=scale; a->z*=scale;
}
static inline void Subtract(C7Vec* a, const C7Vec* b) {
    a->x-=b->x; a->y-=b->y; a->z-=b->z;
}
static inline float HalfCos() { float half=0.08975979f; return (float)cos(half); }
static inline void AxisAngle(C7Quat* q, float x, float y, float z) {
    float half=0.08975979f;
    float sine=(float)sin(half);
    q->x=x*sine; q->y=y*sine; q->z=z*sine;
}
static inline void QuaternionMatrix(FxMatrix* m, const C7Quat* q) {
    // Round the component products before combining matrix entries.
    float xx=q->x*q->x;
    float yy=q->y*q->y;
    float zz=q->z*q->z;
    float xy=q->x*q->y;
    float xz=q->x*q->z;
    float yz=q->y*q->z;
    float wx=q->w*q->x;
    float wy=q->w*q->y;
    float wz=q->w*q->z;
    float two=2.0f, one=1.0f;
    m->m[0][0]=one-two*(yy+zz);
    m->m[1][0]=two*(xy-wz);
    m->m[2][0]=two*(xz+wy);
    m->m[0][1]=two*(xy+wz);
    m->m[1][1]=one-two*(xx+zz);
    m->m[2][1]=two*(yz-wx);
    m->m[0][2]=two*(xz-wy);
    m->m[1][2]=two*(yz+wx);
    m->m[2][2]=one-two*(xx+yy);
}
static inline void SetVector(C7Vec *out, float x, float y, float z) {
    out->x = x;
    out->y = y;
    out->z = z;
}
/* out = a x b, with out first set to b. The copies of b are locals declared
 * after the results, so they are coloured first (x, y, z = f5, f6, f7) and
 * the results after them (docs/regalloc_patterns.md, "Cross product through
 * a base pointer"). */
static inline void CrossCopy(const C7VecData *a, const C7VecData *b, C7VecData *out) {
    float tx, ty, tz;
    float z = b->z;
    float y = b->y;
    float x = b->x;
    out->x = x;
    out->y = y;
    out->z = z;
    tx = a->y * z - a->z * y;
    ty = a->z * x - a->x * z;
    tz = a->x * y - a->y * x;
    out->x = tx;
    out->y = ty;
    out->z = tz;
}
extern "C" void ExplosionTumble_Init(nsCarBodyDamage::clFlyDamage* __restrict self, C7Vec* __restrict position, C7Vec* __restrict velocity, FxMatrix* __restrict pose) {
    self->Init();
    self->vel=*position;
    for(int i=0;i<16;i++) self->start.v[i]=pose->v[i];
    for(int i=0;i<16;i++) self->mtx.v[i]=pose->v[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rot.m[i][j]=0.0f;
    self->rot.m[3][3]=1.0f; self->rot.m[2][2]=1.0f; self->rot.m[1][1]=1.0f; self->rot.m[0][0]=1.0f;
    C7Vec v;
    NormalizeCopy(&v,velocity);
    C7Vec up;
    NormalizeRow(&up, self->start.m[1]);
    {const C7Vec* p=&v; float x=up.x*p->x, y=up.y*p->y, z=up.z*p->z; float dot=z+(x+y); Scale(&up,dot);}
    Subtract(&v,&up);
    Normalize(&v);
    C7Vec axis;
    /* The helper takes C7Vec's base C7VecData: through C7Vec itself its
     * results are forwarded into the stores and the block is scheduled and
     * coloured differently. */
    CrossCopy(&up, &v, &axis);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { Normalize(&axis); self->spin=axis; }
    else SetVector(&self->spin, self->start.m[0][0], self->start.m[0][1], self->start.m[0][2]);
    C7Quat q;
    q.w=0.0f; q.z=0.0f; q.y=0.0f; q.x=0.0f;
    AxisAngle(&q,self->spin.x,self->spin.y,self->spin.z);
    q.w=HalfCos();
    QuaternionMatrix(&self->rot,&q);
}

}

/* 0x8005399C..0x80053AE0 (was ItemEffectJump_Init.c) */
extern "C" {
}
namespace unit_ItemEffectJump_Init {
extern "C" {

static inline void JumpMtx_Identity(FxMatrix *m, float zero, float one)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m->m[i][j] = zero;
        }
    }
    m->m[3][3] = one;
    m->m[2][2] = one;
    m->m[1][1] = one;
    m->m[0][0] = one;
}

/* 0x8005399C: reset the jump effect state. */

}
}
void nsCarBodyDamage::clFlyDamage::Init()
{
    using namespace unit_ItemEffectJump_Init;
    float one = 1.0f;
    float zero = 0.0f;

    vel.x = zero;
    vel.y = zero;
    vel.z = zero;
    JumpMtx_Identity(&start, zero, one);
    JumpMtx_Identity(&mtx, zero, one);
    JumpMtx_Identity(&rot, zero, one);
    spin.x = zero;
    spin.y = zero;
    spin.z = zero;
    timer = 0x22;
    KartItem_SetCarObjectField2d4Float(owner->kart, 35.0f);
}

/* 0x80053AE0..0x80053C70 (was ItemEffect_TornadoLift.cpp) */
namespace unit_ItemEffect_TornadoLift {
/* ItemEffect_TornadoLift @ 0x80053AE0: arm the tornado lift effect from a
 * pose matrix, seeding both the start and current matrices.
 *
 * Built with GC/2.6: with a const pose, the compiler keeps pose[8..15]
 * in registers across both matrix copies as in the target. */

extern "C" {
}

extern "C" int ItemEffect_TornadoLift(C7ItemOwners *owners, const FxMatrix *pose)
{
    nsCarBodyDamage::clTornadoDamage *st;
    int i;

    if (owners->active != 0) {
        return 0;
    }
    owners->active = owners->quake.p;
    st = owners->quake.p;
    st->Init();
    st->count = 0;
    st->axis.x = 0.0f;
    st->axis.y = 10.0f;
    st->axis.z = 0.0f;
    for (i = 0; i < 16; i++) {
        st->start.v[i] = pose->v[i];
    }
    for (i = 0; i < 16; i++) {
        st->mtx.v[i] = pose->v[i];
    }
    st->timer = 0x3C;
    float x, y, z;
    z = st->start.v[14];
    y = st->start.v[13];
    x = st->start.v[12];
    st->base.x = x;
    st->base.y = y;
    st->base.z = z;
    ((unsigned char *)st->owner->kart)[0xD4] = 0;
    return 1;
}

}

/* 0x80053C70..0x80053D80 (was ItemEffectQuake_Init.c) */
extern "C" {
extern void KartItem_SetCarObjectField2d4Float(void *car, float value);
}
namespace unit_ItemEffectQuake_Init {
extern "C" {

static inline void QuakeMtx_Identity(FxMatrix *m, float zero, float one)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m->m[i][j] = zero;
        }
    }
    m->m[3][3] = one;
    m->m[2][2] = one;
    m->m[1][1] = one;
    m->m[0][0] = one;
}

/* 0x80053C70: reset the quake effect and flag the owner's car. */

}
}
void nsCarBodyDamage::clTornadoDamage::Init()
{
    using namespace unit_ItemEffectQuake_Init;
    float one = 1.0f;
    float zero = 0.0f;

    base.x = zero;
    base.y = zero;
    base.z = zero;
    axis.x = zero;
    axis.y = zero;
    axis.z = zero;
    QuakeMtx_Identity(&start, zero, one);
    QuakeMtx_Identity(&mtx, zero, one);
    timer = 0;
    KartItem_SetCarObjectField2d4Float(owner->kart, 35.0f);
    ((unsigned char *)owner->kart)[0xD4] = 1;
}

/* 0x80053D80..0x80053E68 (was ItemEffectDamp_TryArm.cpp) */
namespace unit_ItemEffectDamp_TryArm {
/* Built with GC/2.6 (constant load scheduling). */

extern "C" int ItemEffectDamp_TryArm(C7ItemOwners *owners, const C7Vec *__restrict velocity,
                                    int timer, float value, float step)
{
    if (owners->active != 0) return 0;
    owners->active = owners->damp.p;
    nsCarBodyDamage::clSlipDamage *slip = owners->damp.p;
    slip->Init();
    slip->vel = *velocity;
    slip->vel.x *= 60.0f;
    slip->vel.y *= 60.0f;
    slip->vel.z *= 60.0f;
    slip->value = value;
    slip->step = step;
    slip->timer = timer;
    return 1;
}

}

/* 0x80053E68..0x80053E8C (was ItemEffectDamp_Init.c) */
extern "C" {
}
namespace unit_ItemEffectDamp_Init {
extern "C" {

}
}
void nsCarBodyDamage::clSlipDamage::Init()
{
    using namespace unit_ItemEffectDamp_Init;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    value = 0.0f;
    step = 0.0f;
    timer = 0;
}

/* 0x80053E8C..0x80053ED0 (was ItemEffectImpact_TryArm.c) */
namespace unit_ItemEffectImpact_TryArm {
extern "C" {

/* 0x80053E8C: arm the impact action if none is running. */
int ItemEffectImpact_TryArm(C7ItemOwners *owners, C7Vec *velocity, FxMatrix *pose, int timer)
{
    if (owners->active != 0) {
        return 0;
    }
    owners->active = owners->impact.p;
    unit_ItemEffectImpact_TryArmInit::ItemEffectImpact_TryArmInit(owners->impact.p, velocity, pose, timer);
    return 1;
}

}
}

/* 0x80053ED0..0x8005453C (was ItemEffectImpact_TryArmInit.cpp) */
namespace unit_ItemEffectImpact_TryArmInit {
#include "game/ItemEffectImpactArmPrivate.h"

// Scalar length arguments preserve the matrix-row evaluation boundary.
static inline float ArmLengthSquared(float x, float y, float z) {
    float yy=y*y;
    float xx=x*x;
    float zz=z*z;
    return zz+(xx+yy);
}
static inline void ArmNormalizeCopy(C7Vec* v, const C7Vec* src) {
    float squared=ArmLengthSquared(src->x,src->y,src->z);
    *v=*src;
    float length=Root(squared);
    if(length<=0.0f) {v->z=0.0f;v->y=0.0f;v->x=0.0f;}
    else {float inv=1.0f/length;v->x*=inv;v->y*=inv;v->z*=inv;}
}

// Axis normalization uses zero consistently for the degenerate-vector checks.
static inline float ArmAxisRoot(float x) {
    volatile float y;
    if(x>0.0f) {
        double guess=__frsqrte(x);
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        y=(float)(x*guess); return y;
    }
    return x;
}
static inline void ArmAxisNormalize(C7Vec* v) {
    float length=ArmAxisRoot(v->z*v->z+(v->x*v->x+v->y*v->y));
    if(length<=0.0f) { v->z=0.0f; v->y=0.0f; v->x=0.0f; }
    else { float inv=1.0f/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}

/* fakematch (register allocation): the copy of `src` and the cross product share one inline and
 * the copied components are locals declared z,y,x after the results. The vectors are seen through
 * C7Vec's base C7VecData (through C7Vec itself the results are forwarded into the stores).
 * natural: C7Vec axis = up; Cross(&axis, &v);  (a = b x a, as Car_Vec3CrossInPlace in carobject.cpp;
 * 99.72% also with the base-class C7Vec, x and z of the copy swap f5/f7).
 * See docs/regalloc_patterns.md section 105. */
static inline void ArmCrossCopy(C7VecData* out, const C7VecData* o, const C7VecData* src) {
    float tx, ty, tz;
    float z=src->z; float y=src->y; float x=src->x;
    out->x=x; out->y=y; out->z=z;
    tx=o->y*z-o->z*y; ty=o->z*x-o->x*z; tz=o->x*y-o->y*x;
    out->x=tx; out->y=ty; out->z=tz;
}
static inline void ArmSet(C7Vec* v,float x,float y,float z){v->x=x;v->y=y;v->z=z;}
// The axis components are locals of this inline (declared z,x,y): they are coloured before the
// matrix products and take f31/f30/f29 first.
static inline void ArmAxisAngle(ImpactArmQuat* q, const C7Vec* axis) {
    float az,ax,ay;
    az=axis->z; ay=axis->y; ax=axis->x;
    float half=0.1256637f;
    float sine=(float)sin(half);
    q->x=ax*sine; q->y=ay*sine; q->z=az*sine;
}
// The cosine is a local of the same inline as the products, declared after yy and xx, so that it
// is coloured before them (w f29, xx f30, yy f31).
static inline void ArmHalfAngleMatrix(FxMatrix* m, ImpactArmQuat* q) {
    float yy,xx,w,zz,xy,xz,yz,wx,wy,wz;
    float half=0.1256637f;
    w=(float)cos(half); q->w=w;
    xx=q->x*q->x;
    yy=q->y*q->y;
    zz=q->z*q->z;
    xy=q->x*q->y;
    xz=q->x*q->z;
    yz=q->y*q->z;
    wx=w*q->x;
    wy=w*q->y;
    wz=w*q->z;
    m->m[0][0]=1.0f-2.0f*(yy+zz);
    m->m[1][0]=2.0f*(xy-wz);
    m->m[2][0]=2.0f*(xz+wy);
    m->m[0][1]=2.0f*(xy+wz);
    m->m[1][1]=1.0f-2.0f*(xx+zz);
    m->m[2][1]=2.0f*(yz-wx);
    m->m[0][2]=2.0f*(xz-wy);
    m->m[1][2]=2.0f*(yz+wx);
    m->m[2][2]=1.0f-2.0f*(xx+yy);
}
extern "C" void ItemEffectImpact_TryArmInit(nsCarBodyDamage::clDamage* __restrict self, C7Vec* __restrict velocity, FxMatrix* __restrict pose, int timer) {
    self->Init();
    self->vel=*velocity;
    for(int i=0;i<16;i++) self->start.v[i]=pose->v[i];
    for(int i=0;i<16;i++) self->mtx.v[i]=pose->v[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rot.m[i][j]=0.0f;
    self->rot.m[3][3]=1.0f; self->rot.m[2][2]=1.0f; self->rot.m[1][1]=1.0f; self->rot.m[0][0]=1.0f;
    self->timer=timer;
    C7Vec up;
    ArmNormalizeCopy(&up,(C7Vec*)&self->start.m[1][0]);
    const C7Vec* p=&self->vel;
    float dx=up.x*p->x, dy=up.y*p->y, dz=up.z*p->z;
    float dot=dz+(dx+dy);
    up.x*=dot; up.y*=dot; up.z*=dot;
    self->vel.x-=up.x; self->vel.y-=up.y; self->vel.z-=up.z;
    C7Vec v=self->vel;
    Normalize(&v);
    C7Vec axis;
    ArmCrossCopy(&axis,&v,&up);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { ArmAxisNormalize(&axis); self->axis=axis; }
    else ArmSet(&self->axis,self->start.m[0][0],self->start.m[0][1],self->start.m[0][2]);
    ImpactArmQuat q;
    q.w=0.0f; q.z=0.0f; q.y=0.0f; q.x=0.0f;
    ArmAxisAngle(&q,&self->axis);
    ArmHalfAngleMatrix(&self->rot,&q);
    self->angle=0.0f;
    self->count=0;
    self->vel.x*=60.0f;
    self->vel.y*=60.0f;
    self->vel.z*=60.0f;
}

}

/* 0x8005453C..0x80054660 (was ItemEffectImpact_Init.c) */
extern "C" {
}
namespace unit_ItemEffectImpact_Init {
extern "C" {

static inline void ImpactMtx_Identity(FxMatrix *m, float zero, float one)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m->m[i][j] = zero;
        }
    }
    m->m[3][3] = one;
    m->m[2][2] = one;
    m->m[1][1] = one;
    m->m[0][0] = one;
}

/* 0x8005453C: reset the impact effect state. */

}
}
void nsCarBodyDamage::clDamage::Init()
{
    using namespace unit_ItemEffectImpact_Init;
    float one = 1.0f;
    float zero = 0.0f;

    vel.x = zero;
    vel.y = zero;
    vel.z = zero;
    ImpactMtx_Identity(&start, zero, one);
    ImpactMtx_Identity(&mtx, zero, one);
    ImpactMtx_Identity(&rot, zero, one);
    axis.x = zero;
    axis.y = zero;
    axis.z = zero;
    timer = 0;
    angle = zero;
    count = 0;
}

/* 0x80054660 */
C7ItemOwners::~C7ItemOwners() {}

/* 0x800547D8 */
nsCarBodyDamage::clDamage::~clDamage() {}

/* 0x80054834 */
nsCarBodyDamage::clTornadoDamage::~clTornadoDamage() {}

/* 0x80054890 */
nsCarBodyDamage::clFlyDamage::~clFlyDamage() {}

/* 0x800548EC */
nsCarBodyDamage::clSlipDamage::~clSlipDamage() {}

/* 0x80054948 */
nsCarBodyDamage::clTractorBeamDamage::~clTractorBeamDamage() {}

/* 0x800549A4 */
C7ItemOwners::C7ItemOwners(void *car)
    : kart(car),
      impact(new nsCarBodyDamage::clDamage(this)),
      quake(new nsCarBodyDamage::clTornadoDamage(this)),
      jump(new nsCarBodyDamage::clFlyDamage(this)),
      damp(new nsCarBodyDamage::clSlipDamage(this)),
      spin(new nsCarBodyDamage::clTractorBeamDamage(this)) {
    active = 0;
}

/* 0x80054B74 */
bool nsCarBodyDamage::clTractorBeamDamage::Tick() {
    Work();
    if (timer <= 0 && count++ > 3) {
        return owner->IsLanded();
    }
    return true;
}

/* 0x800550D0 */
bool nsCarBodyDamage::clSlipDamage::Tick() {
    if (timer <= 0) {
        return false;
    }
    timer--;
    value += step;
    KartItem_SetCarObjectField1c8Float(owner->kart, value);
    KartItem_SetCarVelocityVec3(owner->kart, &vel);
    return true;
}

/* 0x80055148 */
bool nsCarBodyDamage::clFlyDamage::Tick() {
    if (timer <= 0) {
        KartItem_SetCarObjectField2d4Float(owner->kart, 25.0f);
    } else {
        start.v[12] += vel.x;
        start.v[13] += vel.y;
        start.v[14] += vel.z;
        Snap();
        FxConcat(&mtx, &mtx, &rot);
        FxSetTrans(&mtx, start.v[12], start.v[13], start.v[14]);
        vel.y += -1.0f;
        timer--;
        CarObject_SetMatrix(owner->kart, &mtx);
    }
    if (vel.y < 0.0f) {
        bool landed = owner->IsLanded();
        if (!landed) {
            KartItem_TryArmBoostOnLanding(owner->kart, 0);
        }
        return landed;
    }
    return true;
}

/* 0x80055558 */
bool nsCarBodyDamage::clTornadoDamage::Tick() {
    if (count < 3) {
        Work();
    }
    if (timer <= 0 && count++ > 3) {
        KartItem_SetCarObjectField2d4Float(owner->kart, 14.0f);
        *((unsigned char *)owner->kart + 0xD4) = 1;
        if (count > 6) {
            bool landed = owner->IsLanded();
            if (!landed) {
                KartItem_StopCarObjectSE(owner->kart, 0.1f);
            }
            return landed;
        }
    }
    return true;
}

/* Defined here, after the tornado functions: the initializer templates of
 * its two Vec3f locals come after theirs in .rodata. */

/* 0x80055C08 */
bool nsCarBodyDamage::clDamage::Tick() {
    if (timer <= 0) {
        return false;
    }
    angle += 0.2513274f;
    count++;
    if (count > 25) {
        count = 0;
        timer--;
    }
    start.v[12] += vel.x;
    start.v[13] += vel.y;
    start.v[14] += vel.z;
    FxConcat(&mtx, &mtx, &rot);
    FxSetTrans(&mtx, start.v[12], start.v[13], start.v[14]);
    CarObject_SetRotation(owner->kart, &mtx);
    KartItem_SetCarVelocityVec3(owner->kart, &vel);
    return true;
}

/* 0x80055F10..0x80056150: the weak C7Owner<T> destructors of the damage,
 * slip, fly and tornado owners come here, behind the Tick functions: the
 * compiler generates them after the C7ItemOwners constructor (where their
 * extab entries are), and -sym on puts their text in the header's .text
 * section, after this file's. */
