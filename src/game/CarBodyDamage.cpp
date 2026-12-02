/* nsCarBodyDamage: the car body's five damage actions (impact, tornado lift,
 * explosion tumble, slip, tractor-beam spin) under their abstract base
 * clDamageAction, and C7ItemOwners, the per-car owner that creates them.
 * One original TU, 0x80052FB0..0x80056150, merged from 20 units
 * (docs/notes/rtti_classes.md, "nsCarBodyDamage").
 *
 * GC/2.0 with -inline deferred: the definitions are written in reverse
 * address order (last function first). The compiler emits the base lists,
 * the six vtables, the RTTI records and names. The arming helpers that set
 * a damage action up from outside (BossGrab, the TryArm functions,
 * ExplosionTumble_Init, TornadoLift, TryArmInit) keep the views of their old
 * units, each old unit in its own namespace; the Init bodies still read the
 * object through their old C views (cast of `this`).
 *
 * -sym on: the four weak C7Owner destructors are the .text of
 * game/C7ItemOwnersPrivate.h, so they land behind the Tick functions.
 * FAKEMATCH: tools/data_order.json lays out the class data in the target
 * order (docs/matching_rules.md §0). */
#include "game/types/KartDriver.h"
#include "game/C7ItemOwnersPrivate.h"
#include "game/MathInline.h"
#include "game/ItemEffectArmPrivate.h"
#include "game/C7ItemCtorPrivate.h"

extern "C" {
float Saturate_Double(float v, float lo, float hi);
unsigned char CarObject_IsAirborne(void *kart);
unsigned char KartItem_GetCarObjectState_2bc(void *kart);
void KartItem_SetCarObjectField2d4Float(void *kart, float v);
void KartItem_SetCarObjectField1c8Float(void *kart, float v);
void KartItem_SetCarVelocityVec3(void *kart, void *v);
void KartItem_StopCarObjectSE(void *kart, float v);
void KartItem_ForwardToCarMovement_8019a4e0(void *kart, void *mtx);
void KartItem_ForwardToCarMovement_8019a6a4(void *kart, void *mtx);
void KartItem_TryArmBoostOnLanding(void *kart, int arg);
unsigned char SpecialFaceMesh_RaycastThunk(void *mesh, Vec3f *from, Vec3f *to, Vec3f *hit, Vec3f *normal);
extern void *lbl_806D1138;
extern const float lbl_806D2888; /* 0.2513274f (= 0.08 * pi) */
void CarObject_SetPosition(void *kart, void *pos);
double cos(double);
double sin(double);
}

struct FxMatrix {
    float v[16];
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

/* C7Vec (C7ItemCtorPrivate.h): its empty out-of-line dtor is dtor_80036E40. */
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
    int state;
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
    virtual ~clDamageAction();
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
    char pad1C[0x4C - 0x1C];
    Vec3f ctr;
    char pad58[0x5C - 0x58];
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
    char pad14[0x44 - 0x14];
    Vec3f pos;
    char pad50[0x54 - 0x50];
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
    char pad24[0x54 - 0x24];
    Vec3f cur;
    char pad60[0x64 - 0x60];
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
    char pad14[0x44 - 0x14];
    Vec3f pos;
    char pad50[0x54 - 0x50];
    FxMatrix mtx;
    FxMatrix rot;
    int timer;
    C7Vec push;
    float angle;
    int count;
};


}

inline void nsCarBodyDamage::clDamageAction::SetKartPos(float x, float y, float z) {
    FxVec p;
    p.Set(x, y, z);
    CarObject_SetPosition(owner->kart, &p);
}

/* 0x80055F10..0x80056150: the weak C7Owner<T> destructors of the damage,
 * slip, fly and tornado owners come here, behind the Tick functions: the
 * compiler generates them after the C7ItemOwners constructor (where their
 * extab entries are), and -sym on puts their text in the header's .text
 * section, after this file's. */

/* 0x80055C08 */
bool nsCarBodyDamage::clDamage::Tick() {
    if (timer <= 0) {
        return false;
    }
    angle += lbl_806D2888;
    count++;
    if (count > 25) {
        count = 0;
        timer--;
    }
    pos.x += vel.x;
    pos.y += vel.y;
    pos.z += vel.z;
    FxConcat(&mtx, &mtx, &rot);
    FxSetTrans(&mtx, pos.x, pos.y, pos.z);
    KartItem_ForwardToCarMovement_8019a6a4(owner->kart, &mtx);
    KartItem_SetCarVelocityVec3(owner->kart, &vel);
    return true;
}

/* 0x80055640 */
void nsCarBodyDamage::clTornadoDamage::Work() {
    if (timer <= 0) {
        cur.y -= 0.85f;
        SetKartPos(cur.x, cur.y, cur.z);
        return;
    }
    float angle = 0.0f;
    int r = timer % 60;
    if (r > 0) {
        angle = (float)(3.14159265358979323846 / 180.0 * (360.0f * ((float)r / 60.0f)));
    }
    float amp = 45.0f * FxSin(3.1415927f * Saturate_Double((float)timer / 60.0f, 0.0f, 1.0f));
    angle = 2.0f * angle;
    cur.x = amp * FxCos(angle) + base.x;
    cur.y += axis.y;
    cur.z = amp * FxSin(angle) + base.z;
    void *mesh;
    if ((mesh = lbl_806D1138) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { base.x, cur.y + 25.0f, base.z };
        Vec3f to = { base.x, cur.y - axis.y, base.z };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            cur.y = hit.y - 25.0f;
        }
    }
    FxRotateY(&mtx, &mtx, 0.10471976f);
    FxSetTrans(&mtx, cur.x, cur.y, cur.z);
    axis.y += -0.85f;
    timer--;
    if (axis.y < 0.0f) {
        axis.y = 0.0f;
    }
    KartItem_ForwardToCarMovement_8019a4e0(owner->kart, &mtx);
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
inline void nsCarBodyDamage::clFlyDamage::Snap() {
    void *mesh;
    if ((mesh = lbl_806D1138) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { pos.x, pos.y + 25.0f, pos.z };
        Vec3f to = { pos.x, pos.y - vel.y, pos.z };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            pos.y = hit.y - 25.0f;
        }
    }
}

/* 0x80055148 */
bool nsCarBodyDamage::clFlyDamage::Tick() {
    if (timer <= 0) {
        KartItem_SetCarObjectField2d4Float(owner->kart, 25.0f);
    } else {
        pos.x += vel.x;
        pos.y += vel.y;
        pos.z += vel.z;
        Snap();
        FxConcat(&mtx, &mtx, &rot);
        FxSetTrans(&mtx, pos.x, pos.y, pos.z);
        vel.y += -1.0f;
        timer--;
        KartItem_ForwardToCarMovement_8019a4e0(owner->kart, &mtx);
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

/* 0x80054C00 */
void nsCarBodyDamage::clTractorBeamDamage::Work() {
    t = Saturate_Double(0.05f + t, 0.0f, 1.0f);
    if (timer <= 0) {
        KartItem_SetCarObjectField2d4Float(owner->kart, 14.0f);
        *((unsigned char *)owner->kart + 0xD4) = 1;
        return;
    }
    ctr.x = pos.x;
    ctr.y = pos.y * (1.0f - t) + (17.0f + pos.y) * t;
    ctr.z = pos.z;
    void *mesh;
    if ((mesh = lbl_806D1138) == 0) {
        mesh = 0;
    }
    if (mesh != 0) {
        Vec3f from = { pos.x, ctr.y, pos.z };
        Vec3f to = { pos.x, ctr.y - 5.0f, pos.z };
        Vec3f hit;
        Vec3f normal;
        if (SpecialFaceMesh_RaycastThunk(mesh, &from, &to, &hit, &normal) == 1) {
            ctr.y = hit.y - 25.0f;
        }
    }
    FxRotateY(&mtx, &mtx, 0.20943952f);
    FxSetTrans(&mtx, ctr.x, ctr.y, ctr.z);
    timer--;
    KartItem_ForwardToCarMovement_8019a4e0(owner->kart, &mtx);
}

/* 0x80054B74 */
bool nsCarBodyDamage::clTractorBeamDamage::Tick() {
    Work();
    if (timer <= 0 && count++ > 3) {
        return owner->IsLanded();
    }
    return true;
}

/* 0x80054B2C */
nsCarBodyDamage::clDamageAction::~clDamageAction() {}

/* 0x800549A4 */
C7ItemOwners::C7ItemOwners(void *car)
    : kart(car),
      impact(new nsCarBodyDamage::clDamage(this)),
      quake(new nsCarBodyDamage::clTornadoDamage(this)),
      jump(new nsCarBodyDamage::clFlyDamage(this)),
      damp(new nsCarBodyDamage::clSlipDamage(this)),
      spin(new nsCarBodyDamage::clTractorBeamDamage(this)) {
    state = 0;
}

/* 0x80054948 */
nsCarBodyDamage::clTractorBeamDamage::~clTractorBeamDamage() {}
/* 0x800548EC */
nsCarBodyDamage::clSlipDamage::~clSlipDamage() {}
/* 0x80054890 */
nsCarBodyDamage::clFlyDamage::~clFlyDamage() {}
/* 0x80054834 */
nsCarBodyDamage::clTornadoDamage::~clTornadoDamage() {}
/* 0x800547D8 */
nsCarBodyDamage::clDamage::~clDamage() {}

/* 0x80054660 */
C7ItemOwners::~C7ItemOwners() {}

/* 0x8005453C..0x80054660 (was ItemEffectImpact_Init.c) */
extern "C" {
extern const float lbl_806D27F8;
extern const float lbl_806D27FC;
}
namespace unit_ItemEffectImpact_Init {
extern "C" {

typedef struct ImpactMtx {
    float m[4][4];
} ImpactMtx;

typedef struct ItemEffectImpact {
    void **vtbl;
    void *owner;
    float v8[3];
    ImpactMtx a;
    ImpactMtx b;
    ImpactMtx c;
    int timer;
    float vd8[3];
    float te4;
    int flags;
} ItemEffectImpact;

static inline void ImpactMtx_Identity(ImpactMtx *m, float zero, float one)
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
    ItemEffectImpact *self = (ItemEffectImpact *)this;
    float one = lbl_806D27FC;
    float zero = lbl_806D27F8;

    self->v8[0] = zero;
    self->v8[1] = zero;
    self->v8[2] = zero;
    ImpactMtx_Identity(&self->a, zero, one);
    ImpactMtx_Identity(&self->b, zero, one);
    ImpactMtx_Identity(&self->c, zero, one);
    self->vd8[0] = zero;
    self->vd8[1] = zero;
    self->vd8[2] = zero;
    self->timer = 0;
    self->te4 = zero;
    self->flags = 0;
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
    if(length<=lbl_806D27F8) {v->z=lbl_806D27F8;v->y=lbl_806D27F8;v->x=lbl_806D27F8;}
    else {float inv=lbl_806D27FC/length;v->x*=inv;v->y*=inv;v->z*=inv;}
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
    else { float inv=lbl_806D27FC/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}

/* fakematch (register allocation): the copy of `src` and the cross product share one inline, the
 * copied components are locals declared z,y,x after the results, and the vectors arrive as PlainVec
 * pointers (a pointer of another type keeps tx/ty/tz from being forwarded into the stores).
 * natural: C7Vec axis = up; Cross(&axis, &v);  (a = b x a, as fn_8019E9C0 in carobject.cpp)
 * See docs/regalloc_patterns.md section 105. */
struct PlainVec { float x,y,z; };
static inline void ArmCrossCopy(PlainVec* out, const PlainVec* o, const PlainVec* src) {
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
    float sine=(float)sin(lbl_806D2828);
    q->x=ax*sine; q->y=ay*sine; q->z=az*sine;
}
// The cosine is a local of the same inline as the products, declared after yy and xx, so that it
// is coloured before them (w f29, xx f30, yy f31).
static inline void ArmHalfAngleMatrix(ImpactArmMatrix* m, ImpactArmQuat* q) {
    float yy,xx,w,zz,xy,xz,yz,wx,wy,wz;
    w=(float)cos(lbl_806D2828); q->w=w;
    xx=q->x*q->x;
    yy=q->y*q->y;
    zz=q->z*q->z;
    xy=q->x*q->y;
    xz=q->x*q->z;
    yz=q->y*q->z;
    wx=w*q->x;
    wy=w*q->y;
    wz=w*q->z;
    m->m[0][0]=lbl_806D27FC-lbl_806D281C*(yy+zz);
    m->m[1][0]=lbl_806D281C*(xy-wz);
    m->m[2][0]=lbl_806D281C*(xz+wy);
    m->m[0][1]=lbl_806D281C*(xy+wz);
    m->m[1][1]=lbl_806D27FC-lbl_806D281C*(xx+zz);
    m->m[2][1]=lbl_806D281C*(yz-wx);
    m->m[0][2]=lbl_806D281C*(xz-wy);
    m->m[1][2]=lbl_806D281C*(yz+wx);
    m->m[2][2]=lbl_806D27FC-lbl_806D281C*(xx+yy);
}
extern "C" void ItemEffectImpact_TryArmInit(ImpactArmState* __restrict self, C7Vec* __restrict velocity, ImpactArmMatrix* __restrict pose, int timer) {
    self->Reset();
    self->pos=*velocity;
    for(int i=0;i<16;i++) ((float*)&self->start)[i]=((float*)pose)[i];
    for(int i=0;i<16;i++) ((float*)&self->current)[i]=((float*)pose)[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rotation.m[i][j]=lbl_806D27F8;
    self->rotation.m[3][3]=lbl_806D27FC; self->rotation.m[2][2]=lbl_806D27FC; self->rotation.m[1][1]=lbl_806D27FC; self->rotation.m[0][0]=lbl_806D27FC;
    self->timer=timer;
    C7Vec up;
    ArmNormalizeCopy(&up,(C7Vec*)&self->start.m[1][0]);
    #pragma fp_contract off
    const C7Vec* p=&self->pos;
    float dx=up.x*p->x, dy=up.y*p->y, dz=up.z*p->z;
    float dot=dz+(dx+dy);
    #pragma fp_contract reset
    up.x*=dot; up.y*=dot; up.z*=dot;
    self->pos.x-=up.x; self->pos.y-=up.y; self->pos.z-=up.z;
    C7Vec v=self->pos;
    Normalize(&v);
    C7Vec axis;
    ArmCrossCopy((PlainVec*)&axis,(PlainVec*)&v,(PlainVec*)&up);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { ArmAxisNormalize(&axis); self->axis=axis; }
    else ArmSet(&self->axis,self->start.m[0][0],self->start.m[0][1],self->start.m[0][2]);
    ImpactArmQuat q;
    q.w=lbl_806D27F8; q.z=lbl_806D27F8; q.y=lbl_806D27F8; q.x=lbl_806D27F8;
    ArmAxisAngle(&q,&self->axis);
    ArmHalfAngleMatrix(&self->rotation,&q);
    self->elapsed=lbl_806D27F8;
    self->flags=0;
    self->pos.x*=lbl_806D2824;
    self->pos.y*=lbl_806D2824;
    self->pos.z*=lbl_806D2824;
}

}

/* 0x80053E8C..0x80053ED0 (was ItemEffectImpact_TryArm.c) */
namespace unit_ItemEffectImpact_TryArm {
extern "C" {

typedef struct ItemEffectImpactSlot {
    unsigned char pad_0[4];
    void *state;
    unsigned char pad_8[0x10];
    void *armed;
} ItemEffectImpactSlot;

/* 0x80053E8C: arm the impact effect with its state if the slot is free. */
int ItemEffectImpact_TryArm(ItemEffectImpactSlot *slot, void *velocity, void *pose, int timer)
{
    if (slot->armed != 0) {
        return 0;
    }
    slot->armed = slot->state;
    unit_ItemEffectImpact_TryArmInit::ItemEffectImpact_TryArmInit(
        (unit_ItemEffectImpact_TryArmInit::ImpactArmState *)slot->state, (C7Vec *)velocity,
        (unit_ItemEffectImpact_TryArmInit::ImpactArmMatrix *)pose, timer);
    return 1;
}

}
}

/* 0x80053E68..0x80053E8C (was ItemEffectDamp_Init.c) */
extern "C" {
extern const float lbl_806D27F8;
}
namespace unit_ItemEffectDamp_Init {
extern "C" {


}
}
void nsCarBodyDamage::clSlipDamage::Init()
{
    using namespace unit_ItemEffectDamp_Init;
    void *self = (void *)this;
    float *fields = (float *)self;

    fields[2] = lbl_806D27F8;
    fields[3] = lbl_806D27F8;
    fields[4] = lbl_806D27F8;
    fields[5] = lbl_806D27F8;
    fields[6] = lbl_806D27F8;
    ((int *)self)[7] = 0;
}

/* 0x80053D80..0x80053E68 (was ItemEffectDamp_TryArm.cpp) */
namespace unit_ItemEffectDamp_TryArm {
/* Built with GC/2.6 (constant load scheduling). */

extern "C" const float lbl_806D2824;

extern "C" int ItemEffectDamp_TryArm(DampArmSlot *slot, const ArmVec *__restrict velocity,
                                    int flags, float strength, float duration)
{
    if (slot->armed != 0) return 0;
    slot->armed = slot->state;
    DampArmState *state = slot->state;
    state->Reset();
    state->velocity = *velocity;
    state->velocity.x *= lbl_806D2824;
    state->velocity.y *= lbl_806D2824;
    state->velocity.z *= lbl_806D2824;
    state->strength = strength;
    state->duration = duration;
    state->flags = flags;
    return 1;
}

}

/* 0x80053C70..0x80053D80 (was ItemEffectQuake_Init.c) */
extern "C" {
extern void KartItem_SetCarObjectField2d4Float(void *car, float value);
extern const float lbl_806D27F8;
extern const float lbl_806D27FC;
extern const float lbl_806D2800;
}
namespace unit_ItemEffectQuake_Init {
extern "C" {

typedef struct QuakeMtx {
    float m[4][4];
} QuakeMtx;

typedef struct QuakeOwner {
    unsigned char *car;
} QuakeOwner;

typedef struct ItemEffectQuake {
    void **vtbl;
    QuakeOwner *owner;
    float v8[3];
    unsigned char pad_14[4];
    float v18[3];
    QuakeMtx a;
    QuakeMtx b;
    int timer;
} ItemEffectQuake;

static inline void QuakeMtx_Identity(QuakeMtx *m, float zero, float one)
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
    ItemEffectQuake *self = (ItemEffectQuake *)this;
    float one = lbl_806D27FC;
    float zero = lbl_806D27F8;

    self->v8[0] = zero;
    self->v8[1] = zero;
    self->v8[2] = zero;
    self->v18[0] = zero;
    self->v18[1] = zero;
    self->v18[2] = zero;
    QuakeMtx_Identity(&self->a, zero, one);
    QuakeMtx_Identity(&self->b, zero, one);
    self->timer = 0;
    KartItem_SetCarObjectField2d4Float(self->owner->car, lbl_806D2800);
    self->owner->car[0xD4] = 1;
}

/* 0x80053AE0..0x80053C70 (was ItemEffect_TornadoLift.cpp) */
namespace unit_ItemEffect_TornadoLift {
/* ItemEffect_TornadoLift @ 0x80053AE0: arm the tornado lift effect from a
 * pose matrix, seeding both the start and current matrices.
 *
 * Built with GC/2.6: with a const pose, the compiler keeps pose[8..15]
 * in registers across both matrix copies as in the target. */

extern "C" {
extern const float lbl_806D27F8; /* 0.0f */
extern const float lbl_806D2820;
}

struct TLVec {
    float x, y, z;
};

struct TLMtx {
    float m[16];
};

struct TLCar {
    char pad0[0xD4];
    unsigned char fieldD4;
};

struct TLOwner {
    TLCar *car;
};

class TLState {
public:
    virtual void Reset();

    TLOwner *owner;
    TLVec pos;
    int timer;
    float f18;
    float f1C;
    float f20;
    TLMtx start;
    TLMtx cur;
    int duration;
};

struct TLEffect {
    char pad0[8];
    TLState *state;
    char padC[0x18 - 0xC];
    TLState *armed;
};

extern "C" int ItemEffect_TornadoLift(TLEffect *self, const TLMtx *pose)
{
    TLState *st;
    int i;

    if (self->armed != 0) {
        return 0;
    }
    self->armed = self->state;
    st = self->state;
    st->Reset();
    st->timer = 0;
    st->f18 = lbl_806D27F8;
    st->f1C = lbl_806D2820;
    st->f20 = lbl_806D27F8;
    for (i = 0; i < 16; i++) {
        st->start.m[i] = pose->m[i];
    }
    for (i = 0; i < 16; i++) {
        st->cur.m[i] = pose->m[i];
    }
    st->duration = 0x3C;
    float x, y, z;
    z = st->start.m[14];
    y = st->start.m[13];
    x = st->start.m[12];
    st->pos.x = x;
    st->pos.y = y;
    st->pos.z = z;
    st->owner->car->fieldD4 = 0;
    return 1;
}

}

/* 0x8005399C..0x80053AE0 (was ItemEffectJump_Init.c) */
extern "C" {
extern void KartItem_SetCarObjectField2d4Float(void *car, float value);
extern const float lbl_806D27F8;
extern const float lbl_806D27FC;
extern const float lbl_806D2800;
}
namespace unit_ItemEffectJump_Init {
extern "C" {

typedef struct JumpMtx {
    float m[4][4];
} JumpMtx;

typedef struct JumpOwner {
    unsigned char *car;
} JumpOwner;

typedef struct ItemEffectJump {
    void **vtbl;
    JumpOwner *owner;
    float v8[3];
    JumpMtx a;
    JumpMtx b;
    JumpMtx c;
    float vd4[3];
    int timer;
} ItemEffectJump;

static inline void JumpMtx_Identity(JumpMtx *m, float zero, float one)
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
    ItemEffectJump *self = (ItemEffectJump *)this;
    float one = lbl_806D27FC;
    float zero = lbl_806D27F8;

    self->v8[0] = zero;
    self->v8[1] = zero;
    self->v8[2] = zero;
    JumpMtx_Identity(&self->a, zero, one);
    JumpMtx_Identity(&self->b, zero, one);
    JumpMtx_Identity(&self->c, zero, one);
    self->vd4[0] = zero;
    self->vd4[1] = zero;
    self->vd4[2] = zero;
    self->timer = 0x22;
    KartItem_SetCarObjectField2d4Float(self->owner->car, lbl_806D2800);
}

/* 0x800532D4..0x8005399C (was ExplosionTumble_Init.cpp) */
namespace unit_ExplosionTumble_Init {

extern "C" {
extern const float lbl_806D27F8, lbl_806D27FC, lbl_806D2818, lbl_806D281C;
extern const double lbl_806D2808, lbl_806D2810;
extern double sin(double);
extern double cos(double);
}
struct C7Matrix { float m[4][4]; };
struct C7Tumble {
    virtual void Reset();
    void* owner;
    C7Vec pos;
    C7Matrix start, current, rotation;
    C7Vec axis;
};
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
static inline float HalfCos() { return (float)cos(lbl_806D2818); }
static inline void AxisAngle(C7Quat* q, float x, float y, float z) {
    float sine=(float)sin(lbl_806D2818);
    q->x=x*sine; q->y=y*sine; q->z=z*sine;
}
static inline void QuaternionMatrix(C7Matrix* m, const C7Quat* q) {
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
struct TumbleVecData { float x, y, z; };
/* out = a x b, with out first set to b. The copies of b are locals declared
 * after the results, so they are coloured first (x, y, z = f5, f6, f7) and
 * the results after them (docs/regalloc_patterns.md, "Cross product through
 * a base pointer"). */
static inline void CrossCopy(const TumbleVecData *a, const TumbleVecData *b, TumbleVecData *out) {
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
extern "C" void ExplosionTumble_Init(C7Tumble* __restrict self, C7Vec* __restrict position, C7Vec* __restrict velocity, C7Matrix* __restrict pose) {
    self->Reset();
    self->pos=*position;
    for(int i=0;i<16;i++) ((float*)&self->start)[i]=((float*)pose)[i];
    for(int i=0;i<16;i++) ((float*)&self->current)[i]=((float*)pose)[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rotation.m[i][j]=0.0f;
    self->rotation.m[3][3]=1.0f; self->rotation.m[2][2]=1.0f; self->rotation.m[1][1]=1.0f; self->rotation.m[0][0]=1.0f;
    C7Vec v;
    NormalizeCopy(&v,velocity);
    C7Vec up;
    NormalizeRow(&up, self->start.m[1]);
    {const C7Vec* p=&v; float x=up.x*p->x, y=up.y*p->y, z=up.z*p->z; float dot=z+(x+y); Scale(&up,dot);}
    Subtract(&v,&up);
    Normalize(&v);
    C7Vec axis;
    /* fakematch (pointer casts): the helper has to see the vectors through a
     * pointer of another type, or its results are forwarded into the stores
     * and the block is scheduled and coloured differently.
     * natural: C7Vec derives from a plain {x, y, z} struct and the helper takes
     * the base type, so `CrossCopy(&up, &v, &axis)` converts implicitly (checked:
     * same code). The shared header keeps the flat C7Vec while the sibling
     * ItemEffectImpact_TryArmInit draft depends on it. */
    CrossCopy((const TumbleVecData*)&up, (const TumbleVecData*)&v, (TumbleVecData*)&axis);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { Normalize(&axis); self->axis=axis; }
    else SetVector(&self->axis, self->start.m[0][0], self->start.m[0][1], self->start.m[0][2]);
    C7Quat q;
    q.w=0.0f; q.z=0.0f; q.y=0.0f; q.x=0.0f;
    AxisAngle(&q,self->axis.x,self->axis.y,self->axis.z);
    q.w=HalfCos();
    QuaternionMatrix(&self->rotation,&q);
}

}

/* 0x80053290..0x800532D4 (was ItemStateSlotC_TryArm.c) */
namespace unit_ItemStateSlotC_TryArm {
extern "C" {

typedef struct ItemStateSlotC {
    unsigned char pad_0[0xC];
    void *state;
    unsigned char pad_10[8];
    void *armed;
} ItemStateSlotC;

/* 0x80053290: arm slot C with its explosion tumble state if it is free. */
int ItemStateSlotC_TryArm(ItemStateSlotC *slot, void *position, void *velocity, void *pose)
{
    if (slot->armed != 0) {
        return 0;
    }
    slot->armed = slot->state;
    unit_ExplosionTumble_Init::ExplosionTumble_Init(
        (unit_ExplosionTumble_Init::C7Tumble *)slot->state, (C7Vec *)position, (C7Vec *)velocity,
        (unit_ExplosionTumble_Init::C7Matrix *)pose);
    return 1;
}

}
}

/* 0x80053168..0x80053290 (was ItemState_InitKeyframeBufferAndArm.c) */
extern "C" {
extern void KartItem_SetCarObjectField2d4Float(void *car, float value);
extern struct KartDriver *CarObject_GetRenderObj(void *car);
extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);
extern const float lbl_806D27F8;
extern const float lbl_806D27FC;
extern const float lbl_806D2800;
}
namespace unit_ItemState_InitKeyframeBufferAndArm {
extern "C" {

typedef struct KeyframeMtx {
    float m[4][4];
} KeyframeMtx;

typedef struct KeyframeOwner {
    unsigned char *car;
} KeyframeOwner;

typedef struct ItemStateKeyframe {
    void **vtbl;
    KeyframeOwner *owner;
    float v8[3];
    unsigned char pad_14[8];
    KeyframeMtx a;
    KeyframeMtx b;
    int timer;
    int armed;
} ItemStateKeyframe;

static inline void KeyframeMtx_Identity(KeyframeMtx *m, float zero, float one)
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
    ItemStateKeyframe *self = (ItemStateKeyframe *)this;
    float one = lbl_806D27FC;
    float zero = lbl_806D27F8;

    self->v8[0] = zero;
    self->v8[1] = zero;
    self->v8[2] = zero;
    KeyframeMtx_Identity(&self->a, zero, one);
    KeyframeMtx_Identity(&self->b, zero, one);
    self->timer = 0;
    KartItem_SetCarObjectField2d4Float(self->owner->car, lbl_806D2800);
    self->owner->car[0xD4] = 1;
    ItemEffectBus_ClearMask(CarObject_GetRenderObj(self->owner->car)->itemBus, 0x20000000000ULL);
    self->armed = 0;
}

/* 0x80052FB0..0x80053168 (was ItemEffect_BossGrab.cpp) */
namespace unit_ItemEffect_BossGrab {
/* Boss grab item effect: copies the pose into the grab state. */

extern "C" {
extern const float lbl_806D27F8;
void ItemEffectBus_OrMask(void *, unsigned long long);
}

extern "C" int ItemEffect_BossGrab(BossGrabSlot *__restrict slot, const ArmMtx *__restrict pose,
                                   int flags, int duration)
{
    if (slot->armed != 0) return 0;
    slot->armed = slot->state;
    BossGrabState *state = slot->state;
    state->Reset();
    state->timer = 0;
    state->elapsed = lbl_806D27F8;
    for (int i=0;i<16;i++) ((float *)&state->start)[i]=((float *)pose)[i];
    for (int i=0;i<16;i++) ((float *)&state->current)[i]=((float *)pose)[i];
    state->duration = duration;
    float x, y, z;
    z=state->start.m[14];
    y=state->start.m[13];
    x=state->start.m[12];
    state->position.x=x; state->position.y=y; state->position.z=z;
    state->owner->car->held = 0;
    state->flags = flags;
    ItemEffectBus_OrMask(CarObject_GetRenderObj(state->owner->car)->itemBus, 0x20000000000ULL);
    return 1;
}

}
