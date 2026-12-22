/* Kart movement: speed tables, orientation, collision response, ground
 * contact and the physics step, then the car object and speed curve code.
 * One translation unit: the functions share one float literal pool
 * (tools/float_pool_bounds.py). The C++ headers come first, so the C parts
 * below find their types already defined. Built with -inline noauto: the
 * physics step calls the parts above instead of inlining them. */
#include "game/kartmove/carobject_init_private.h"
#include "game/kartmove/rotation_private.h"
#include "game/kartmove/collision_private.h"
#include "game/types/SuspParam.h"

/* Debug messages for a kart that falls out of the course, and the two
 * suspension parameter sets. */
extern "C" const char lbl_8037DDC8[] = "fall out 1\n";
extern "C" const char lbl_8037DDD4[] = "fall out 2\n";
SuspParam g_suspParams[2] = {
    { 2.0f, 1.0f, 0.4f, 0.3f, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2.0f, 1.0f, 0.4f, 0.3f, { 0, 0, 0, 0, 0, 0, 0, 0 } }
};
#include "game/kartmove/ground_private.h"

/* ---- KartMovement_CalcMaxSpeed ---- */
#pragma cplusplus off
typedef struct SpeedPt {
    float key;
    float speed;
} SpeedPt;

#include "game/types/SpeedTable.h"

#include "game/types/KartMove.h"

extern const float lbl_806D96D0;
extern const float lbl_806D96D4;
extern const float lbl_806D96D8;
extern const float lbl_806D96DC;
extern double __fabs(double);

static inline float LookupSpeed(KartMove *k) {
    int i;
    float s = lbl_806D96D0;
    for (i = 0; i < k->tables[k->table].count; i++) {
        SpeedTable *t = &k->tables[k->table];
        if ((float)__fabs(t->pts[i].key - t->maxProgress) < lbl_806D96D4) {
            s = k->tables[k->table].pts[i].speed;
            break;
        }
    }
    if (k->limited == 1 && s >= lbl_806D96D8) {
        s = lbl_806D96D8;
    }
    return s;
}

float KartMovement_CalcMaxSpeed(KartMove *k) {
    return lbl_806D96DC * LookupSpeed(k);
}
#pragma cplusplus reset

/* ---- KartMovement_CalcCurrentSpeed ---- */
#pragma cplusplus off
#include "game/kartmove/speed_private.h"
float KartMovement_CalcCurrentSpeed(const KartSpeedState *k) {
    float s;
    s = k->velocity.z*k->velocity.z + (k->velocity.x*k->velocity.x + k->velocity.y*k->velocity.y);
    KART_SPEED_ROOT(s);
    return s * lbl_806D96DC;
}

/* ---- KartMovement_CalcSpeedWithCoinBonus ---- */
#include "game/kartmove/speed_private.h"
float KartMovement_CalcSpeedWithCoinBonus(const KartSpeedState *k, unsigned char bonus) {
    float result;
    float s;
    s = k->velocity.z*k->velocity.z + (k->velocity.x*k->velocity.x + k->velocity.y*k->velocity.y);
    KART_SPEED_ROOT(s);
    result = s;
    if (bonus == 1) result = s * (lbl_806D96D4 + k->coinBonus);
    return result * lbl_806D96DC;
}
#pragma cplusplus reset

/* ---- KartMovement_RotateByYaw ---- */
#include "game/kartmove/carobject_private.h"
#include "game/kartmove/speed_private.h"

extern const float lbl_806D96D0, lbl_806D96D4;
extern const float lbl_806D9704, lbl_806D9708, lbl_806D970C;
extern "C" double sin(double);
extern "C" double cos(double);

static inline void Identity(Matrix44 *a) {
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) a->m[i][j] = 0.0f;
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}

static inline void AccumulateProduct(float &value, float right, float left) {
    value += left * right;
}

static inline void Multiply(Matrix44 *a, const Matrix44 *b) {
    Matrix44 product;
    float *out = (float *)product.m;
    int j;
    int index;
    int i;
    float value;
    index = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            value = a->m[i][0]*b->m[0][j];
            AccumulateProduct(value, b->m[1][j], a->m[i][1]);
            AccumulateProduct(value, b->m[2][j], a->m[i][2]);
            AccumulateProduct(value, b->m[3][j], a->m[i][3]);
            out[index+j] = value;
        }
        index += 4;
    }
    for (int i = 0; i < 16; i++) ((float *)a)[i] = out[i];
}

extern const double lbl_806D96F0;

static inline void TransformVector(InitVec *v, const Matrix44 *m) {
    float x = v->x, y = v->y, z = v->z;
    v->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));
    v->y = m->m[3][1] + (z*m->m[2][1] + (m->m[0][1]*x + y*m->m[1][1]));
    v->z = m->m[3][2] + (z*m->m[2][2] + (x*m->m[0][2] + y*m->m[1][2]));
}

static inline void RotateYaw(Matrix44 *transform, float angle) {
    Matrix44 rotation;
    Identity(&rotation);
    float c, s;
    double radians = lbl_806D96F0 * angle;
    c = (float)cos((float)radians);
    s = (float)sin((float)radians);
    rotation.m[0][0] = c; rotation.m[2][0] = s;
    rotation.m[2][2] = c; rotation.m[0][2] = -s;
    Multiply(&rotation, transform);
    *transform = rotation;
}

extern "C" void KartMovement_RotateByYaw(MovementInit *k, float angle) {
    Matrix44 transform;
    k->yaw += angle;
    Identity(&transform);
    RotateYaw(&transform, angle);
    TransformVector(&k->velocity, &transform);
    TransformVector(&k->impulse, &transform);
    Multiply(&k->orientation, &transform);
    Multiply(&k->matrixD8, &transform);
}

/* ---- KartMovement_SetPosition ---- */
#pragma cplusplus off
/*
 * KartMovement_SetPosition @ 0x8019A4A0 (size 0x40).
 *
 * Teleports a kart to (pos.x, pos.y, pos.z).
 *
 *   orientation[3] <- pos   (always)
 *   posXYZ         <- pos   (always)
 *   prevPos        <- pos   (only when flag == 1, to suppress
 *                            interpolation glitch on teleport)
 *
 * flag is the low byte of r5 (`clrlwi r0, r5, 24; cmplwi r0, 0x1`),
 * so the C parameter is u8.
 *
 * Field offsets are documented in include/game/KartMovement.h
 * (posXYZ at 0x40, prevPos at 0x4C, orientation row 3 at 0x88).
 *
 * No try/catch in the body and no auto extab entry in the dtk-generated
 * asm for this group; #pragma exceptions is not needed.
 *
 * Matching trick:
 *   - The temp variables are declared in REVERSE order
 *     (`float z, y, x;`) because CW's float register allocator
 *     assigns f0/f1/f2 to declarators in declaration order.
 *     The target uses f2 for x, f1 for y, f0 for z, so x must be
 *     the LAST declarator.
 *   - The first store (`self->orientation[3][0] = x;`) is interleaved
 *     between `y = pos->y;` and `z = pos->z;` so that CW emits
 *     `lfs x; clrlwi; lfs y; cmplwi; stfs x; lfs z; ...` which is the
 *     target schedule. Loading all three before any store produces
 *     a different (matching-failing) interleave.
 */

#include "game/KartMovement.h"

typedef unsigned char u8;

void KartMovement_SetPosition(KartMovement *self, Vec3 *pos, u8 flag) {
    float z, y, x;

    x = pos->x;
    y = pos->y;
    self->orientation[3][0] = x;
    z = pos->z;
    self->orientation[3][1] = y;
    self->orientation[3][2] = z;

    self->posXYZ.x = x;
    self->posXYZ.y = y;
    self->posXYZ.z = z;

    if (flag == 1) {
        self->prevPos.x = x;
        self->prevPos.y = y;
        self->prevPos.z = z;
    }
}
#pragma cplusplus reset

/* ---- KartMovement_SetMatrix ---- */
#include "game/MathInline.h"

struct Vec {
    float x, y, z;
    Vec() {}
    Vec(float px, float py, float pz) : x(px), y(py), z(pz) {}
    ~Vec() {}
};

#include "game/types/V3.h"

#include "game/types/KartMove.h"

extern "C" {
extern double atan2(double y, double x);
}

static inline void SetV3(V3 *d, float x, float y, float z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

extern "C" void KartMovement_SetMatrix(KartMove *k, float *m) {
    int i;
    k->prevPos.x = k->pos.x;
    k->prevPos.y = k->pos.y;
    k->prevPos.z = k->pos.z;
    for (i = 0; i < 16; i++) {
        k->mtx[i] = m[i];
    }
    SetV3(&k->pos, m[12], m[13], m[14]);
    Vec dir(k->mtx[8], 0.0f, k->mtx[10]);
    float len = MathInline_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (len <= 0.0f) {
        dir.z = 0.0f;
        dir.y = 0.0f;
        dir.x = 0.0f;
    } else {
        float inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    k->yaw = 57.29577951308232 * (float)atan2(dir.x, dir.z);
}

/* ---- KartMovement_SetRotation ---- */
#include "game/MathInline.h"


#include "game/types/V3.h"

#include "game/types/KartMove.h"

extern "C" {
extern double atan2(double y, double x);
}


extern "C" void KartMovement_SetRotation(KartMove *k, float *m) {
    int i;
    float tx = k->mtx[12];
    float ty = k->mtx[13];
    float tz = k->mtx[14];
    for (i = 0; i < 16; i++) {
        k->mtx[i] = m[i];
    }
    k->mtx[12] = tx;
    k->mtx[13] = ty;
    k->mtx[14] = tz;
    Vec dir(k->mtx[8], 0.0f, k->mtx[10]);
    float len = MathInline_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (len <= 0.0f) {
        dir.z = 0.0f;
        dir.y = 0.0f;
        dir.x = 0.0f;
    } else {
        float inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    k->yaw = 57.29577951308232 * (float)atan2(dir.x, dir.z);
}

/* ---- KartMovement_GetWheelDrop ---- */
#pragma cplusplus off
#include "game/KartMovement.h"

float KartMovement_GetWheelDrop(KartMovement *o, int i) {
    KartMoveParams *r = o->config;
    float v = o->wheelValues[i];
    float d = v - r->rearWheelRadius;
    if (i < 2) {
        d = v - r->frontWheelRadius;
    }
    return d;
}

/* ---- KartMovement_SetTravelProgress ---- */
#include "game/types/SpeedTable.h"

#include "game/types/KartMove.h"

void KartMovement_SetTravelProgress(KartMove *k, float p) {
    if (p > k->tables[k->table].maxProgress) {
        p = k->tables[k->table].maxProgress;
    }
    k->progress = p;
}
#pragma cplusplus reset

/* ---- KartMovement_TryJump ---- */
#pragma cplusplus off
#include "game/types/Vec3.h"

typedef struct KartJumpView {
    unsigned char pad0[0x40];
    Vec3 pos;
    unsigned char pad4c[0x68 - 0x4c];
    Vec3 up;
    unsigned char pad74[0x17c - 0x74];
    Vec3 vel;
    unsigned char pad188[0x194 - 0x188];
    Vec3 x194;
    unsigned char pad1a0[0x254 - 0x1a0];
    unsigned char ground[4];
    unsigned char pad258[0x298 - 0x258];
    Vec3 x298;
    unsigned char pad2a4[0x2a8 - 0x2a4];
    float x2a8;
    unsigned char pad2ac[4];
    Vec3 x2b0;
    unsigned char x2bc;
} KartJumpView;

extern const float lbl_806D96D0;
extern const float lbl_806D96D4;
extern const float lbl_806D9700;

static inline void VecSet(Vec3 *d, float x, float y, float z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void RemoveComponent(Vec3 *v, Vec3 *n) {
    float d = v->x * n->x + v->y * n->y + v->z * n->z;
    v->x -= n->x * d;
    v->y -= n->y * d;
    v->z -= n->z * d;
}

int KartMovement_TryJump(KartJumpView *k, float f) {
    int n;
    float zero;

    n = 0;
    if (k->ground[0] == 1) {
        n++;
    }
    if (k->ground[1] == 1) {
        n++;
    }
    if (k->ground[2] == 1) {
        n++;
    }
    if (k->ground[3] == 1) {
        n++;
    }
    if (n <= 1 || k->x2a8 > (zero = lbl_806D96D0)) {
        return 0;
    }
    k->x2a8 = lbl_806D9700 * (lbl_806D96D4 - k->up.y) + lbl_806D9700 * f;
    VecSet(&k->x2b0, k->up.x, k->up.y, k->up.z);
    RemoveComponent(&k->vel, &k->x2b0);
    k->x194.x = zero;
    k->x194.y = zero;
    k->x194.z = zero;
    k->x298.x = k->pos.x;
    k->x298.y = k->pos.y;
    k->x298.z = k->pos.z;
    k->x2bc = 1;
    return 1;
}
#pragma cplusplus reset

/* ---- KartMovement_PitchUpAndLift ---- */
#include "game/kartmove/carobject_private.h"
/* The pitch quaternion clears itself with literal zeros, the yaw one
 * (MovementQuat, rotation_private.h) with the pool's named zero. */
struct LiftQuat {
    float x, y, z, w;
    LiftQuat() { x = y = z = w = 0.0f; }
    ~LiftQuat() {}
};

extern const float lbl_806D9704;
extern "C" double sin(double);
extern "C" double cos(double);



static inline void IdentityUnrolled(Matrix44 *a) {
    a->m[3][3] = a->m[2][2] = a->m[1][1] = a->m[0][0] = 0.0f;
    a->m[1][0] = a->m[0][3] = a->m[0][2] = a->m[0][1] = 0.0f;
    a->m[2][1] = a->m[2][0] = a->m[1][3] = a->m[1][2] = 0.0f;
    a->m[3][2] = a->m[3][1] = a->m[3][0] = a->m[2][3] = 0.0f;
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}

static inline void SetRotation(Matrix44 *m, float m00, float m10, float m20,
                               float m01, float m11, float m21,
                               float m02, float m12, float m22) {
    m->m[0][0] = m00; m->m[1][0] = m10; m->m[2][0] = m20;
    m->m[0][1] = m01; m->m[1][1] = m11; m->m[2][1] = m21;
    m->m[0][2] = m02; m->m[1][2] = m12; m->m[2][2] = m22;
}

static inline void QuatMatrix(Matrix44 *m, LiftQuat *q) {
    float xx = q->x*q->x;
    float yy = q->y*q->y;
    float zz = q->z*q->z;
    float xy = q->x*q->y;
    float xz = q->x*q->z;
    float yz = q->y*q->z;
    float wx = q->w*q->x;
    float wy = q->w*q->y;
    float wz = q->w*q->z;
    SetRotation(m, 1.0f - 2.0f*(yy+zz),
                2.0f*(xy-wz), 2.0f*(xz+wy),
                2.0f*(xy+wz), 1.0f - 2.0f*(xx+zz),
                2.0f*(yz-wx), 2.0f*(xz-wy),
                2.0f*(yz+wx), 1.0f - 2.0f*(xx+yy));
}



static inline void SetAxisAngle(LiftQuat *q, const float *axis) {
    float z = axis[2];
    float y = axis[1];
    float x = axis[0];
    float s = (float)sin(lbl_806D9704);
    q->x = x*s; q->y = y*s; q->z = z*s;
}

extern "C" void KartMovement_PitchUpAndLift(MovementInit *k) {
    Matrix44 rotation;
    LiftQuat q;
    IdentityUnrolled(&rotation);
    SetAxisAngle(&q, k->orientation.m[0]);
    float c = (float)cos(lbl_806D9704);
    q.w = c;
    QuatMatrix(&rotation, &q);
    Vec3 position;
    position.x = k->orientation.m[3][0];
    position.y = 50.0f + k->orientation.m[3][1];
    position.z = k->orientation.m[3][2];
    k->orientation.m[3][0] = 0.0f;
    k->orientation.m[3][1] = 0.0f;
    k->orientation.m[3][2] = 0.0f;
    Multiply(&k->orientation, &rotation);
    k->orientation.m[3][0] = position.x;
    k->orientation.m[3][1] = position.y;
    k->orientation.m[3][2] = position.z;
}

/* ---- KartMovement_AddHorizontalImpulse ---- */
#pragma cplusplus off
#include "game/kartmove/speed_private.h"

extern const float lbl_806D9710, lbl_806D9714;

static inline void ForceScale(volatile Vec3 *v, float scale) {
    float x = v->x;
    float y = v->y;
    float z = v->z;
    x *= scale; y *= scale; z *= scale;
    v->x = x; v->y = y; v->z = z;
}

/* fakematch: retain the ordered component reads for the reflection step.
 * natural: compute the dot product, then add each scaled horizontal component. */
static inline void ApplyHorizontalForce(KartForceState *k, Vec3 *velocity, const volatile Vec3 *normal) {
    volatile Vec3 *v = velocity;
    float nx, nz, vx, vy, vz;
    float xx, yy, zz, dot, coefficient;

    xx = (nx = normal->x) * (vx = v->x);
    yy = normal->y * (vy = v->y);
    nz = normal->z;
    vz = velocity->z;
    zz = nz * vz;
    dot = zz + (xx + yy);
    coefficient = *(const volatile float *)&lbl_806D9710;

    vx = v->x + coefficient * (nx * dot);
    vz = v->z + coefficient * (nz * dot);
    v->x = vx;
    v->z = vz;
    k->impulse.x += vx;
    k->impulse.y += vy;
    k->impulse.z += vz;
}

/* Keep each Newton result rounded through its own single-precision slot. */
#define FORCE_ROOT(x, y) do { \
    if ((x) > lbl_806D96D0) { \
        double g = __frsqrte(x); \
        g = lbl_806D96E0 * g * (lbl_806D96E8 - (x) * (g * g)); \
        g = lbl_806D96E0 * g * (lbl_806D96E8 - (x) * (g * g)); \
        g = lbl_806D96E0 * g * (lbl_806D96E8 - (x) * (g * g)); \
        y = (float)((x) * g); \
        (x) = y; \
    } \
} while (0)

void KartMovement_AddHorizontalImpulse(KartForceState *k, const Vec3 *input) {
    Vec3 v;
    Vec3 n;
    float len;
    volatile float initialRoot, impulseRoot, normalRoot;
    float vx, vy, vz;
    float nx, ny, nz;
    vx = input->x; vy = input->y; vz = input->z;
    v.x = vx; v.y = vy; v.z = vz;
    vy = lbl_806D96D0;
    v.y = vy;
    /* Preserve the separate products used by the vector length operation. */
    {
        float xx = vx*vx;
        float yy = vy*vy;
        float zz = vz*vz;
        len = zz + (xx + yy);
    }
    FORCE_ROOT(len, initialRoot);
    if (len <= lbl_806D96D0) return;
    nx = k->forward.x; ny = lbl_806D96D0; nz = k->forward.z;
    n.x = nx; n.y = ny; n.z = nz;
    {
        float xx = nx*nx;
        float yy = ny*ny;
        float zz = nz*nz;
        len = zz + (xx + yy);
    }
    FORCE_ROOT(len, normalRoot);
    if (len <= lbl_806D96D0) {
        n.z = lbl_806D96D0;
        n.y = lbl_806D96D0;
        n.x = lbl_806D96D0;
    } else {
        float scale = lbl_806D96D4 / len;
        ForceScale(&n, scale);
    }
    ApplyHorizontalForce(k, &v, &n);
    len = k->impulse.z*k->impulse.z + (k->impulse.x*k->impulse.x + k->impulse.y*k->impulse.y);
    FORCE_ROOT(len, impulseRoot);
    if (len > lbl_806D9714) {
        float scale = lbl_806D9714 / len;
        k->impulse.x *= scale;
        k->impulse.y *= scale;
        k->impulse.z *= scale;
    }
}
#pragma cplusplus reset

/* ---- KartMovement_CollisionUpdate ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/MathInline.h"
#include "libc/stddef.h"
#include "game/kartmove/collision_private.h"

static inline float LengthSquared(const CollisionVec& v) {
    return v.z*v.z + (v.x*v.x + v.y*v.y);
}
static inline void Normalize(CollisionVec& v) {
    float len = LengthSquared(v);
    len = MathInline_sqrtf(len);
    if (len <= 0.0f) {
        v.z = 0.0f; v.y = 0.0f; v.x = 0.0f;
    } else {
        float scale = lbl_806D96D4 / len;
        float x = v.x, y = v.y, z = v.z;
        x *= scale; y *= scale; z *= scale;
        v.x = x; v.y = y; v.z = z;
    }
}
static inline void ScaleCollisionVector(CollisionVec &v, float scale) {
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}
static inline void SetJumpNormal(Vec3 &n, float x, float y, float z) {
    n.x = x;
    n.y = y;
    n.z = z;
}
struct CollisionMatrix {
    float m[16];
    void Identity() {
        m[15] = m[10] = m[5] = m[0] = lbl_806D96D0;
        m[4] = m[3] = m[2] = m[1] = lbl_806D96D0;
        m[9] = m[8] = m[7] = m[6] = lbl_806D96D0;
        m[14] = m[13] = m[12] = m[11] = lbl_806D96D0;
        m[0] = m[5] = m[10] = m[15] = lbl_806D96D4;
    }
    void Scale(float scale) {
        for (int row = 0; row < 3; ++row) {
            m[row*4] *= scale;
            m[row*4+1] *= scale;
            m[row*4+2] *= scale;
        }
    }
    void Transform(const Vec3& v, CollisionVec& out) const {
        float vx=v.x,vy=v.y,vz=v.z;
        out.x = m[12] + (vz*m[8] + (m[0]*vx + vy*m[4]));
        out.y = m[13] + (vz*m[9] + (m[1]*vx + vy*m[5]));
        out.z = m[14] + (vz*m[10] + (vx*m[2] + vy*m[6]));
    }
    void MultiplyRows(const CollisionMatrix& b, const float *&row) {
        float out[16];
        const float *column;
        float *output = out;
        const float *right = b.m;
        int n = 0;
        for (int i = 0; i < 4; i++) {
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = row[0] * column[0];
                value += row[1] * column[4];
                value += row[2] * column[8];
                value += row[3] * column[12];
                output[n + j] = value;
            }
            row += 4;
            n += 4;
        }
        for (int i = 0; i < 16; ++i) m[i] = out[i];
    }
    static void MultiplyKart(const CollisionMatrix& b, KartCollisionState *kart, float (&out)[16]) {
        const char *base;
        const float *column;
        float *output = out;
        const float *right = b.m;
        int n = 0;
        int i=0;
        base = reinterpret_cast<const char *>(kart);
        for (;i<4;i++) {
            const float *row = reinterpret_cast<const float *>(base + offsetof(KartCollisionState, matrix));
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = row[0] * column[0];
                value += row[1] * column[4];
                value += row[2] * column[8];
                value += row[3] * column[12];
                output[n + j] = value;
            }
            base += 4 * sizeof(float);
            n += 4;
        }
        for (int i = 0; i < 16; ++i) kart->matrix[i] = out[i];
    }
};
static inline float PlainDot(const CollisionVec& a, const CollisionVec& b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x + y);
}
static inline void RemoveNormal(Vec3& v, const Vec3& n) {
    float dot = v.z*n.z + (v.x*n.x + v.y*n.y);
    v.x -= n.x*dot; v.y -= n.y*dot; v.z -= n.z*dot;
}

extern "C" void KartMovement_CollisionUpdate(KartCollisionState* k) {
    CollisionVec previous(k->prevPos.x, k->prevPos.y, k->prevPos.z);
    Vec3 point, normal;
    CollisionVec *cp;
    int retries = 0;
    if (Terrain_RaycastWall(&previous, &k->pos, &point, &normal) == 1) {
        k->pos.x = point.x;
        k->pos.z = point.z;
    }
    CollisionVec forward(k->matrix[8], k->matrix[9], k->matrix[10]);
    Normalize(forward);
    CollisionVec up(k->matrix[4], k->matrix[5], k->matrix[6]);
    Normalize(up);
    float len = MathInline_sqrtf(LengthSquared(up));
    ScaleCollisionVector(up, lbl_806D9718 * (lbl_806D96D4 - len));
    unsigned char collided;
    CollisionVec hitPoint, hitNormal, contact;
    cp = &contact;
    do {
        collided = 0;
        for (int corner = 0; corner < 4; ++corner) {
            CollisionMatrix transform;
            for (int j = 0; j < 16; ++j) transform.m[j] = k->matrix[j];
            transform.Scale(k->scale);
            const Vec3* local = &k->params->probes[corner];
            transform.Transform(*local, *cp);
            if (Terrain_RaycastWall(&k->pos, cp, &hitPoint, &hitNormal) != 1) continue;
            k->wallPoint.x = hitPoint.x; k->wallPoint.y = hitPoint.y; k->wallPoint.z = hitPoint.z;
            hitPoint.x -= cp->x; hitPoint.y -= cp->y; hitPoint.z -= cp->z;
            hitPoint.y = lbl_806D96D0;
            k->pos.x += hitPoint.x; k->pos.y += hitPoint.y; k->pos.z += hitPoint.z;
            k->matrix[12] = k->pos.x; k->matrix[14] = k->pos.z;
            if (corner < 2) {
                Saturate_Double(PlainDot(forward, hitNormal), lbl_806D9704, lbl_806D96D4);
                float yawChange = lbl_806D971C * k->steering;
                float c, s;
                double angle = lbl_806D96F0 * yawChange;
                k->yaw += yawChange;
                CollisionMatrix identity, rotation;
                float kartProduct[16];
                const float *rotationRow=rotation.m;
                identity.Identity(); rotation.Identity();
                c = (float)cos((float)angle);
                s = (float)sin((float)angle);
                rotation.m[0] = c; rotation.m[8] = s; rotation.m[10] = c; rotation.m[2] = -s;
                rotation.MultiplyRows(identity,rotationRow);
                identity = rotation;
                CollisionMatrix::MultiplyKart(identity,k,kartProduct);
                k->matrix[12] = k->pos.x; k->matrix[13] = k->pos.y; k->matrix[14] = k->pos.z;
                float vx = k->velocity.x, vy = k->velocity.y, vz = k->velocity.z;
                /* fakematch: an unused intrinsic result is kept by the frontend and
                 * deleted at register allocation. Until then its fdivs occupies the
                 * FPU, so every matrix coefficient and the 1.0f argument below are
                 * loaded before the first multiply, and the block is scheduled again
                 * afterwards (docs/regalloc_patterns.md section 112).
                 * natural: unknown; some unused value computed from the old velocity. */
#ifdef __MWERKS__
                float slope = __fabsf(vx / vz);
#endif
                k->velocity.x = identity.m[12] + (vz*identity.m[8] + (identity.m[0]*vx + vy*identity.m[4]));
                k->velocity.y = identity.m[13] + (vz*identity.m[9] + (identity.m[1]*vx + vy*identity.m[5]));
                k->velocity.z = identity.m[14] + (vz*identity.m[10] + (vx*identity.m[2] + vy*identity.m[6]));
                float groundHeight;
                if (Terrain_GetGroundHeightWithPenetration(&contact, &groundHeight, 0, 0, lbl_806D96D4) == 1) {
                    float height = groundHeight - cp->y;
                    if (height > lbl_806D9720 && height < lbl_806D9718 && k->groundSpeed > lbl_806D9724) {
                        float speed = lbl_806D9728*k->speed;
                        float maxSpeed = k->speedTable[k->speedClass].maxSpeed;
                        if (speed > maxSpeed) speed = maxSpeed;
                        k->speed = speed;
                        int count = 0;
                        if (k->grounded[0] == 1) count = 1;
                        if (k->grounded[1] == 1) ++count;
                        if (k->grounded[2] == 1) ++count;
                        if (k->grounded[3] == 1) ++count;
                        if (count > 1 && !(k->jumpTimer > lbl_806D96D0)) {
                            k->jumpTimer = lbl_806D9700 * (lbl_806D96D4-k->matrix[5]) + lbl_806D972C;
                            SetJumpNormal(k->jumpNormal,k->matrix[4],k->matrix[5],k->matrix[6]);
                            RemoveNormal(k->velocity, k->jumpNormal);
                            k->acceleration.z = k->acceleration.y = k->acceleration.x = lbl_806D96D0;
                            k->jumpOrigin = k->pos;
                            k->jumping = 1;
                        }
                    }
                }
                k->frontHit = 1;
                CollisionVec n;
                // fakematch: sample Z before X and Y, as in the original collision-normal copy.
                float nz = *static_cast<const volatile float *>(&hitNormal.z);
                float ny=hitNormal.y;
                float nx=hitNormal.x;
                n.y=ny; n.x=nx; n.z=nz;
                if (k->hitTimer == 0) {
                    float damping=k->wallDamping;
                    k->velocity.x *= damping; k->velocity.y *= damping; k->velocity.z *= damping;
                    k->velocity.x += hitNormal.x; k->velocity.y += hitNormal.y; k->velocity.z += hitNormal.z;
                }
                n.x *= lbl_806D9730; n.y *= lbl_806D9730; n.z *= lbl_806D9730;
                float dot = k->velocity.z*n.z + (k->velocity.x*n.x + k->velocity.y*n.y);
                k->velocity.x -= n.x*dot; k->velocity.y -= n.y*dot; k->velocity.z -= n.z*dot;
                k->hitTimer = 15;
                if (k->speed > lbl_806D9734) {
                    float speed = lbl_806D9738*k->speed;
                    float maxSpeed = k->speedTable[k->speedClass].maxSpeed;
                    if (speed > maxSpeed) speed = maxSpeed;
                    k->speed = speed;
                }
            } else {
                k->rearHit = 1;
            }
            k->hit = 1;
            collided = 1;
            ++retries;
            k->angularVelocity.z = k->angularVelocity.y = k->angularVelocity.x = lbl_806D96D0;
            break;
        }
    } while (collided && retries < 16);
}
#pragma pop

/* ---- KartMovement_OrientFromCorners ---- */
/* 0x8019BF80: rebuild the kart's orientation matrix from its four ground
 * contact corners. */

#include "game/types/Vec3f.h"


typedef struct KartFrame {
    char pad0[0x44];
    float height;
    char pad48[0x58 - 0x48];
    float mtx[3][4];
    char pad88[0x8c - 0x88];
    float height2;
    char pad90[0x258 - 0x90];
    Vec3f cornerB;
    Vec3f cornerA;
    Vec3f cornerD;
    Vec3f cornerC;
} KartFrame;

extern "C" {
extern void QuadFrame_FromPackedCorners(Vec *corners, Vec *axes, float *h);
extern void Mtx34_Orthonormalize(float *mtx);
}

extern "C" void KartMovement_OrientFromCorners(KartFrame *k) {
    Vec c[4];
    Vec axes[3];
    float h;
    c[0].x = k->cornerA.x;
    c[0].y = k->cornerA.y;
    c[0].z = k->cornerA.z;
    c[1].x = k->cornerB.x;
    c[1].y = k->cornerB.y;
    c[1].z = k->cornerB.z;
    c[2].x = k->cornerC.x;
    c[2].y = k->cornerC.y;
    c[2].z = k->cornerC.z;
    c[3].x = k->cornerD.x;
    c[3].y = k->cornerD.y;
    c[3].z = k->cornerD.z;
    QuadFrame_FromPackedCorners(c, axes, &h);
    k->height = h;
    k->mtx[0][0] = axes[0].x;
    k->mtx[0][1] = axes[0].y;
    k->mtx[0][2] = axes[0].z;
    k->mtx[1][0] = axes[1].x;
    k->mtx[1][1] = axes[1].y;
    k->mtx[1][2] = axes[1].z;
    k->mtx[2][0] = axes[2].x;
    k->mtx[2][1] = axes[2].y;
    k->mtx[2][2] = axes[2].z;
    k->height2 = h;
    Mtx34_Orthonormalize(&k->mtx[0][0]);
}

/* ---- KartMovement_UpdateSuspension ---- */
#pragma cplusplus off
#include "game/types/Vec3.h"

#include "game/types/SuspParam.h"

typedef struct Car {
    unsigned char pad0[0x6c];
    float speed;
    unsigned char pad70[0x254 - 0x70];
    unsigned char active[4];
    Vec3 corner[4];
    float susp[4];
} Car;

extern SuspParam g_suspParams[];
extern const float lbl_806D96D0;
extern const float lbl_806D9740;
extern double __fabs(double);

void KartMovement_UpdateSuspension(Car *car) {
    int i;
    if (car->speed < lbl_806D96D0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        float v = car->susp[i];
        if (car->active[i] == 1) {
            SuspParam *p = &g_suspParams[i >> 1];
            float *tgt = &p->target;
            float d = *tgt - v;
            if (d < lbl_806D96D0) {
                v = d * p->rateDown + v;
                if (v < *tgt || (float)__fabs(v - *tgt) < lbl_806D9740) {
                    v = *tgt;
                }
            } else {
                v = d * p->rateUp + v;
                if (v > *tgt || (float)__fabs(v - *tgt) < lbl_806D9740) {
                    v = *tgt;
                }
            }
            car->susp[i] = v;
            car->corner[i].y += v;
        }
    }
}
#pragma cplusplus reset

/* ---- KartMovement_UpdateGroundContact ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/kartmove/ground_private.h"
#include "game/kartmove/speed_private.h"

extern SuspParam g_suspParams[2];
extern const float lbl_806D9704, lbl_806D973C, lbl_806D9744;
extern const float lbl_806D9748, lbl_806D974C, lbl_806D9728;
extern "C" {
float Terrain_GetTractionFactor(int);
float Terrain_GetSlipFactor(int);
float LUT_Cosine(float);
void DebugPrintf(const char *, ...);
}

static inline void TransformCorner(Vec3 *dst, Matrix44 *m, Vec3 *v) {
    float z, y, x;
    x = v->x; y = v->y; z = v->z;
    dst->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));
    dst->y = m->m[3][1] + (z*m->m[2][1] + (m->m[0][1]*x + y*m->m[1][1]));
    dst->z = m->m[3][2] + (z*m->m[2][2] + (x*m->m[0][2] + y*m->m[1][2]));
}

extern "C" void KartMovement_UpdateGroundContact(MovementInit *k) {
    InitVec up;
    Vec3 normal;
    int terrain;
    float height;
    unsigned char contact = 0;
    float lift;
    float zero, uy, ux, uz;
    zero = lbl_806D96D0;
    lift = zero;
    k->groundNormal.x = zero; k->groundNormal.y = zero; k->groundNormal.z = zero;
    uy = k->orientation.m[1][1]; uz = k->orientation.m[1][2]; ux = k->orientation.m[1][0];
    up.x = ux; up.y = uy; up.z = uz;
    unsigned char inverted;
    if (up.y < lbl_806D96D0) inverted = 1;
    else inverted = 0;
    if (Terrain_GetGroundHeightWithPenetration(&k->pos, &height, &normal, &terrain, lbl_806D973C) == 1) {
        k->flagsL = terrain;
        k->flagsR = terrain;
        if (k->airborne == 0) {
            float traction = Terrain_GetTractionFactor(k->flagsR);
            float tractionB = Terrain_GetTractionFactor(k->flagsL);
            tractionB = tractionB + traction;
            traction = lbl_806D9704 * tractionB;
            float slip = Terrain_GetSlipFactor(k->flagsR);
            float slipB = Terrain_GetSlipFactor(k->flagsL);
            slipB = slipB + slip;
            k->mueScale = lbl_806D9704 * slipB;
            if (k->spdScale > traction) {
                k->velocity.x *= lbl_806D9728;
                k->velocity.y *= lbl_806D9728;
                k->velocity.z *= lbl_806D9728;
            }
            k->spdScale = traction;
        }
    } else DebugPrintf(lbl_8037DDC8);
    for (int i = 0; i < 4; i++) {
        float h, compression;
        Vec3 n;
        Vec3 *corner = (Vec3 *)&k->elems[i];
        k->flags[i] = 1;
        TransformCorner(corner, &k->orientation, (Vec3 *)&k->config->box[i]);
        h = lbl_806D96D0;
        if (Terrain_GetGroundHeightWithPenetration(corner, &h, &n, 0, lbl_806D9744) == 1) {
            if (!inverted) {
                compression = corner->y - h;
                if (compression >= 0.0f) {
                    if (compression > g_suspParams[i >> 1].limit) {
                        compression = g_suspParams[i >> 1].limit;
                        k->flags[i] = 0;
                        h = corner->y;
                    } else {
                        contact = 1;
                        if (n.y > 0.0f) {
                            k->groundNormal.x += n.x;
                            k->groundNormal.y += n.y;
                            k->groundNormal.z += n.z;
                        }
                    }
                } else { compression = 0.0f; contact = 1; }
            } else {
                compression = g_suspParams[i >> 1].limit;
                float clearance = lbl_806D9748 * LUT_Cosine(lbl_806D974C * up.y);
                float d = corner->y - h;
                if (d < clearance) {
                    float delta = clearance - d;
                    if (lift < delta) lift = delta;
                    h = corner->y;
                    k->flags[i] = 1;
                } else { k->flags[i] = 0; h = corner->y; }
            }
        } else {
            DebugPrintf(lbl_8037DDD4);
            h = ((Vec3 *)&k->elems[i])->y;
            compression = k->wheelValues[i];
        }
        ((Vec3 *)&k->elems[i])->y = h;
        k->wheelValues[i] = compression;
    }
    for (int j = 0; j < 4; j++) ((Vec3 *)&k->elems[j])->y += lift;
    if (contact == 1) {
        k->fallVelocity.y += lbl_806D96D4;
        if (k->fallVelocity.y > 0.0f) k->fallVelocity.y = 0.0f;
    }
    float len = k->groundNormal.z*k->groundNormal.z + (k->groundNormal.x*k->groundNormal.x + k->groundNormal.y*k->groundNormal.y);
    KART_SPEED_ROOT(len);
    if (len > lbl_806D96D0) {
        len = k->groundNormal.z*k->groundNormal.z + (k->groundNormal.x*k->groundNormal.x + k->groundNormal.y*k->groundNormal.y);
        KART_SPEED_ROOT(len);
        if (len <= lbl_806D96D0) {
            k->groundNormal.z = lbl_806D96D0; k->groundNormal.y = lbl_806D96D0; k->groundNormal.x = lbl_806D96D0;
        } else {
            float scale = lbl_806D96D4 / len;
            k->groundNormal.x *= scale; k->groundNormal.y *= scale; k->groundNormal.z *= scale;
        }
    } else {
        float x, y, z;
        z = k->orientation.m[1][2]; y = k->orientation.m[1][1]; x = k->orientation.m[1][0];
        k->groundNormal.x = x; k->groundNormal.y = y; k->groundNormal.z = z;
    }
}
#pragma pop

/* ---- KartMovement_ApplyYaw ---- */
#include "game/kartmove/rotation_private.h"
#include "game/kartmove/speed_private.h"

extern const float lbl_806D96D0, lbl_806D96D4;
extern const float lbl_806D9704, lbl_806D9708, lbl_806D970C;
extern "C" double sin(double);
extern "C" double cos(double);




static inline double QuatX(const MovementQuat *q) { return q->x; }
static inline double QuatY(const MovementQuat *q) { return q->y; }
static inline double QuatZ(const MovementQuat *q) { return q->z; }
static inline double QuatW(const MovementQuat *q) { return q->w; }



extern const double lbl_806D96F0;
static inline void QSet(MovementQuat *q, float x, float y, float z, float w) { q->x = x; q->y = y; q->z = z; q->w = w; }
extern "C" float LUT_Sine(float);
extern "C" float LUT_Cosine(float);
extern "C" void Mtx34_Orthonormalize(float *);

/* The angle test, the quaternion and the matrix build are ONE inline in the
 * original: `angle` and the q products are coloured among the matrix
 * temporaries (regalloc_patterns 88). Inline locals are created in reverse
 * declaration order. */
/* The unit is built with a larger inline size limit (configure.py:
 * -pragma "inline_max_size(100000)"); under the default limit Turn is not
 * inlined. */
static inline void Turn(MovementInit *k, InitVec &target, MovementQuat &q, float a) {
    float half, scale, sw; float w, z, angle, y, x;
    float xx, yy, zz, xy, xz, yz, wx, wy, wz;
    float qz, qy, qx;
    angle = a;
    if (lbl_806D96D0 != angle) {
        half = lbl_806D9704 * angle;
        scale = LUT_Cosine(half) / angle;
        sw = LUT_Sine(half);
        qz = target.z*scale;
        qy = target.y*scale;
        qx = target.x*scale;
        QSet(&q, qx, qy, qz, sw);
        Matrix44 rotation;
        IdentityUnrolled(&rotation);
        x = QuatX(&q);
        y = QuatY(&q);
        z = QuatZ(&q);
        w = QuatW(&q);
        xx = x*x;
        yy = y*y;
        zz = z*z;
        xy = x*y;
        xz = x*z;
        yz = y*z;
        wx = w*x;
        wy = w*y;
        wz = w*z;
        rotation.m[0][0] = 1.0f - 2.0f*(yy+zz);
        rotation.m[1][0] = 2.0f*(xy-wz);
        rotation.m[2][0] = 2.0f*(xz+wy);
        rotation.m[0][1] = 2.0f*(xy+wz);
        rotation.m[1][1] = 1.0f - 2.0f*(xx+zz);
        rotation.m[2][1] = 2.0f*(yz-wx);
        rotation.m[0][2] = 2.0f*(xz-wy);
        rotation.m[1][2] = 2.0f*(yz+wx);
        rotation.m[2][2] = 1.0f - 2.0f*(xx+yy);
        Multiply(&k->orientation, &rotation);
        for (int i = 12; i > 0; i--) {}
        Mtx34_Orthonormalize(&k->orientation.m[0][0]);
    }
}

extern "C" void KartMovement_ApplyYaw(MovementInit *k) {
    float dz = k->orientation.m[2][2];
    float dx = k->orientation.m[2][0];
    InitVec direction(dx, lbl_806D96D0, dz);
    float len = direction.z*direction.z + (direction.x*direction.x + direction.y*direction.y);
    KART_SPEED_ROOT(len);
    if (len <= lbl_806D96D0) {
        direction.z = lbl_806D96D0; direction.y = lbl_806D96D0; direction.x = lbl_806D96D0;
    } else {
        float scale = lbl_806D96D4 / len;
        direction.x *= scale; direction.y *= scale; direction.z *= scale;
    }
    float s = LUT_Sine((float)(lbl_806D96F0 * k->yaw));
    InitVec target(LUT_Cosine((float)(lbl_806D96F0 * k->yaw)), lbl_806D96D0, s);
    MovementQuat q;
    float y, x, z;
    x = direction.y*target.z - direction.z*target.y;
    y = direction.z*target.x - direction.x*target.z;
    z = direction.x*target.y - direction.y*target.x;
    target.x = x; target.y = y; target.z = z;
    Turn(k, target, q, z + (x+y));
    k->orientation.m[3][0] = k->pos.x;
    k->orientation.m[3][1] = k->pos.y;
    k->orientation.m[3][2] = k->pos.z;
}

/* ---- KartMovement_SyncPrevMatrices ---- */
#pragma cplusplus off
#include "game/KartMovement.h"

void KartMovement_SyncPrevMatrices(KartMovement *o) {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            o->matrixD8[i][j] = o->orientation[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            o->previous[i][j] = o->orientation[i][j];
        }
    }
}
#pragma cplusplus reset

/* ---- KartMovement_PhysicsStep ---- */
#include "game/kartmove/carobject_private.h"

extern const float lbl_806D96D0, lbl_806D96D4, lbl_806D9704;
extern const float lbl_806D973C, lbl_806D9740, lbl_806D974C;
extern const float lbl_806D9750, lbl_806D9754, lbl_806D9758, lbl_806D975C;
extern const float lbl_806D9760, lbl_806D9764, lbl_806D9768, lbl_806D976C;
extern const float lbl_806D9770, lbl_806D9774, lbl_806D9778, lbl_806D977C;
extern const float lbl_806D9780, lbl_806D9784, lbl_806D9788, lbl_806D978C;
extern const float lbl_806D9790, lbl_806D9794, lbl_806D9798, lbl_806D979C;
extern const float lbl_806D97A8;
extern const double lbl_806D96F0, lbl_806D96F8, lbl_806D97A0;

extern "C" {
float Car_Vec3Normalize(Vec3 *);
float Car_Vec3Length(const Vec3 *);
float Car_Vec3CrossInPlace(Vec3 *, const Vec3 *);
void Car_Mtx44PreRotateY(Matrix44 *, float);
void Car_Mtx44TransformPoint(const Matrix44 *, Vec3 *, const Vec3 *);
float Saturate_Double(float, float, float);
float LUT_Cosine(float);
double asin(double);
void SpeedCurve_UpdateSpeedCap(struct SpeedCurve *, float);
void KartMovement_ApplyYaw(MovementInit *);
void KartMovement_UpdateGroundContact(MovementInit *);
unsigned char Terrain_GetGroundHeight(Vec3 *, float *, void *, void *);
}

static inline float HalfPlusBase(float value) {
    return value * lbl_806D9704 + lbl_806D9768;
}
static inline float YawScale(float gain, float offset, float turnMagnitude) {
    return gain * (offset + turnMagnitude);
}
static inline float MinimumResponse(MovementInit *k) {
    return k->config->minResponse * k->mueScale;
}
static inline void Scale(Vec3 &v, float s) { v.x *= s; v.y *= s; v.z *= s; }
static inline void Add(Vec3 &v, const Vec3 &b) { v.x += b.x; v.y += b.y; v.z += b.z; }
static inline void Sub(Vec3 &v, const Vec3 &b) { v.x -= b.x; v.y -= b.y; v.z -= b.z; }
static inline void Copy(Vec3 &v, const Vec3 &b) { v.x = b.x; v.y = b.y; v.z = b.z; }
static inline float Dot(const Vec3 &a, const Vec3 &b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x+y);
}
static inline float Abs(float v) { return __fabs(v); }
static inline void Clear(Vec3 &v) { v.x = lbl_806D96D0; v.y = lbl_806D96D0; v.z = lbl_806D96D0; }

static inline float SteeringMagnitude(float value) {
    double magnitude = __fabs(value);
    return (float)magnitude;
}

static inline int QuantizeSteering(float value) {
    return (int)(lbl_806D9750 * value);
}

static inline void ProjectScale(Vec3 &v, float scale) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] *= scale;
}
static inline void ProjectAdd(Vec3 &v, const Vec3 &b) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] += (&b.x)[i];
}

static inline float ProjectionDot(float zProduct, const Vec3 &delta, const Vec3 &normal) {
    float xProduct = delta.x * normal.x;
    float yProduct = delta.y * normal.y;
    return zProduct + (xProduct + yProduct);
}

static inline void ProjectOntoGround(InitVec &delta, MovementInit *k,
                                     float x, float y, float z, float normalY, float normalZ) {
    delta.Set(x, y, z);
    delta.x = x - k->supportPoint.x;
    delta.y = y - k->supportPoint.y;
    delta.z = z - k->supportPoint.z;

    /* fakematch (permuter): MWCC takes a second normal-Z sample for the dot
     * product and assigns the product before it loads the copy's X component.
     * natural: copy the normal and scale it by -Dot(delta, normal). */
    float zProduct;
    InitVec projected((zProduct = delta.z * *(const volatile float *)&k->supportNormal.z,
                       k->supportNormal.x), normalY, normalZ);
    ProjectScale(projected, -ProjectionDot(zProduct, delta, k->supportNormal));
    ProjectAdd(projected, k->pos);
    Copy(k->supportPoint, projected);
}

static inline void ApplyLift(MovementInit *k, float lift) {
    InitVec normal(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
    Scale(normal, lbl_806D9740 * lift);
    Add(k->supportPoint, normal);
    float height;
    if (Terrain_GetGroundHeight(&k->supportPoint, &height, 0, 0) == 1 && height > k->supportPoint.y) {
        k->supportPoint.y = height;
    }
}

static inline void ApplyDisplacement(MovementInit *k, Vec3 &displacement, float scale) {
    k->prev.Set(k->pos.x, k->pos.y, k->pos.z);
    Scale(displacement, scale);
    Add(k->pos, displacement);
}

extern "C" void KartMovement_PhysicsStep(MovementInit *k, float steering, float throttle, float brake, unsigned char active) {
    float force;
    float yawTurn;
    float turn;
    float grip = lbl_806D96D4;
    int wheelsOff = 0;
    Scale((Vec3 &)k->movementOffset, k->movementOffsetDecay);
    k->yawThresholdExceeded = 0;
    if (k->hitTimer > 0) --k->hitTimer;
    if (k->flags[0] == 0) wheelsOff = 1;
    if (k->flags[1] == 0) ++wheelsOff;
    if (k->flags[2] == 0) ++wheelsOff;
    if (k->flags[3] == 0) ++wheelsOff;
    if (wheelsOff == 4) k->airborne = 1;
    else {
        if (k->airborne == 1) k->landed = 1;
        else k->landed = 0;
        k->airborne = 0;
    }
    float quantized = (float)QuantizeSteering(steering) / 32.0f;
    float absolute = SteeringMagnitude(quantized);
    if (absolute < 0.1f) turn = lbl_806D96D0;
    else {
        float v = absolute - 0.1f;
        if (quantized < lbl_806D96D0) v = -v;
        turn = lbl_806D9758 * v;
    }
    yawTurn = -turn;
    k->steerTurn = yawTurn;
    if (k->reverseSteer == 1) k->steerTurn = -k->steerTurn;
    Scale(k->impulse, lbl_806D975C);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        InitVec velocity = k->velocity;
        Car_Vec3Normalize(&velocity);
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        Car_Vec3Normalize(&forward);
        float blend = lbl_806D9704 * (1.0f + Dot(velocity, forward));
        Scale(k->velocity, blend * k->config->keepAhead + (1.0f-blend)*k->config->keepSideways);
    }
    k->prevYaw = k->yaw;
    Matrix44 matrix;
    for (int i = 0; i < 16; ++i) ((float *)&matrix)[i] = ((float *)&k->orientation)[i];
    Car_Mtx44PreRotateY(&matrix, (float)(lbl_806D96F0 * (lbl_806D9760 * k->steerTurn)));
    matrix.m[3][0] = lbl_806D96D0; matrix.m[3][1] = lbl_806D96D0; matrix.m[3][2] = lbl_806D96D0;
    k->heading.x = lbl_806D96D0; k->heading.y = lbl_806D96D0;
    k->heading.z = lbl_806D96D4;
    Car_Mtx44TransformPoint(&matrix, &k->heading, &k->heading);
    k->throttle = lbl_806D96D0;
    if (brake > lbl_806D96D0) {
        grip = lbl_806D96D4 - brake;
        if (throttle <= lbl_806D96D0) grip *= lbl_806D9704;
    }
    if (throttle > 0.0f) k->throttle = throttle;
    Copy(k->desiredVelocity, k->heading);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        float speed = k->speedScale * (k->reverse == 0 ? k->driveSpeed : -k->driveSpeed);
        Scale(k->desiredVelocity, speed);
        float resistance = lbl_806D9764 * (lbl_806D96D4-grip);
        float normal = k->groundNormal.z*k->desiredVelocity.z + (k->groundNormal.x*k->desiredVelocity.x + k->groundNormal.y*k->desiredVelocity.y);
        k->desiredVelocity.x -= k->groundNormal.x * normal;
        k->desiredVelocity.y -= k->groundNormal.y * normal;
        k->desiredVelocity.z -= k->groundNormal.z * normal;
        k->velocity.x -= k->velocity.x * resistance;
        k->velocity.y -= k->velocity.y * resistance;
        k->velocity.z -= k->velocity.z * resistance;
    } else Scale(k->desiredVelocity, Car_Vec3Length(&k->velocity));
    if (!active) Clear(k->desiredVelocity);
    Copy(k->velocityDelta, k->desiredVelocity);
    Scale(k->velocityDelta, k->spdScale);
    Sub(k->velocityDelta, k->velocity);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) KartMovement_AddHorizontalImpulse((KartForceState *)k, &k->velocityDelta);
    force = Car_Vec3Length(&k->velocityDelta);
    float previousSpeed = Car_Vec3Length(&k->previousVelocity);
    float drag = k->config->drag;
    float response = k->response;
    previousSpeed = drag * previousSpeed;
    force += response * previousSpeed;
    float targetSpeed = Car_Vec3Length(&k->desiredVelocity);
    if (Car_Vec3Length(&k->velocity) > targetSpeed) force *= lbl_806D9768;
    float limit = k->gripScale * (k->gripLimit + k->boostGrip);
    float targetResponse, targetDamping;
    if (force > limit) {
        targetResponse = limit / force;
        targetResponse *= k->responseScale;
        Scale(k->previousVelocity, targetResponse);
        float lower = MinimumResponse(k);
        if (targetResponse <= lower) targetResponse = lower;
        targetDamping = k->config->slideDamping;
    } else {
        targetDamping = k->config->gripDamping;
        Scale(k->previousVelocity, lbl_806D96D0);
        targetResponse = lbl_806D96D4;
    }
    {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = lbl_806D96D0;
        Car_Vec3Normalize(&desired);
        float alignment = Dot(desired, velocity);
        if (alignment > lbl_806D96D0)
        {
            float correction = alignment*k->config->alignResponse;
            targetResponse = Saturate_Double(targetResponse + correction, MinimumResponse(k), lbl_806D96D4);
        }
        if (k->response > targetResponse) {
            k->response -= k->config->responseFall;
            if (k->response < targetResponse) k->response = targetResponse;
        } else {
            k->response += k->config->responseRise;
            if (k->response > targetResponse) k->response = targetResponse;
        }
        if (k->damping > targetDamping) {
            k->damping -= k->config->dampingStep;
            if (k->damping < targetDamping) k->damping = targetDamping;
        } else {
            k->damping += k->config->dampingStep;
            if (k->damping > targetDamping) k->damping = targetDamping;
        }
        Scale(k->velocityDelta, k->response);
        Add(k->velocity, k->velocityDelta);
    }
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        float current = Car_Vec3Length(&k->velocity);
        float desiredSpeed = Car_Vec3Length(&k->desiredVelocity);
        k->atTargetSpeed = 1;
        if (current < desiredSpeed) k->atTargetSpeed = 0;
        if (k->field2fc == 1 && current < k->boostSpeed + (desiredSpeed+k->config->boostExtraSpeed)) {
            InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
            InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
            {
                InitVec extra(desired.x, desired.y, desired.z);
                Car_Vec3Normalize(&extra);
                Scale(extra, k->config->boostExtraSpeed + k->boostSpeed);
                Add(desired, extra);
                Scale(desired, lbl_806D9704+k->boostAccel);
                Add(velocity, desired);
            }
            Car_Vec3Normalize(&velocity);
            Scale(velocity, lbl_806D9704*(current/desiredSpeed));
            Add(k->velocity, velocity);
        }
    }
    brake = Saturate_Double(k->spdScale * LUT_Cosine(lbl_806D974C*(k->currentSpeed/lbl_806D9770)+lbl_806D976C)+lbl_806D96D4, lbl_806D9768, lbl_806D96D4);
    if (k->field2fc == 1 || k->field2fd == 1) brake *= lbl_806D9774*k->config->drag;
    else {
        Saturate_Double(lbl_806D9768+k->response, lbl_806D96D0, lbl_806D96D4);
        float response = k->response;
        float drag = k->config->drag;
        brake *= lbl_806D9778 * (lbl_806D96D4 - response) + lbl_806D977C * (drag * response);
    }
    {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        Scale(velocity, 1.0f / 60.0f);
        float angle = SteeringMagnitude(lbl_806D9760*k->steerTurn);
        float speed = Car_Vec3Length(&velocity);
        if (angle > lbl_806D96D0 && speed > lbl_806D96D0) {
            float delta = (float)(lbl_806D96F8*(float)asin(speed/(brake/LUT_Cosine((float)(lbl_806D96F0*angle)))));
            if (k->airborne == 1 || k->liftVelocity.y > lbl_806D96D0) delta = lbl_806D96D0;
            if (k->liftVelocity.y > lbl_806D96D0) delta += Abs(lbl_806D9784*yawTurn);
            k->prevYaw = k->yaw;
            if (k->steerTurn > lbl_806D96D0) { k->yaw += delta; k->yawDelta = delta; }
            else { k->yaw -= delta; k->yawDelta = -delta; }
        }
    }
    if (k->liftVelocity.y > lbl_806D96D0) {
        k->liftVelocity.y += lbl_806D9788;
        if (k->liftVelocity.y < lbl_806D96D0) k->liftVelocity.y = lbl_806D96D0;
        k->fallVelocity.y = lbl_806D96D0;
    } else {
        if (wheelsOff != 4) k->jumping = 0;
        if (k->jumping == 1 && k->supportPoint.y >= k->orientation.m[3][1]) k->jumping = 0;
    }
    if (wheelsOff != 0 && k->liftVelocity.y <= lbl_806D96D0) {
        k->fallVelocity.y += lbl_806D978C;
        float magnitude = Abs(k->fallVelocity.y);
        if (magnitude > k->maxFallSpeed) k->fallVelocity.y *= k->maxFallSpeed / magnitude;
    }
    {
        float dx = k->velocity.x;
        float dz = k->velocity.z;
        float dy = k->liftVelocity.y+(k->velocity.y+k->fallVelocity.y);
        float dxOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dx + dx);
        float dzOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dz + dz);
        float dyOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dy + dy);
        InitVec displacement(dxOut, dyOut, dzOut);
        ApplyDisplacement(k, displacement, lbl_806D973C+k->coinBonus);
        Add(k->pos, k->positionOffset);
        Add(k->pos, (Vec3 &)k->movementOffset);
    }
    Copy(k->previousVelocity, k->velocity);
    Scale(k->previousVelocity, k->config->carryOver);
    if (k->airborne == 0) {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = lbl_806D96D0;
        Car_Vec3Normalize(&desired);
        float angle = Car_Vec3CrossInPlace(&velocity, &desired);
        angle = Saturate_Double(angle, lbl_806D9794, lbl_806D96D4);
        angle = (float)(lbl_806D96F8*(float)asin(angle));
        angle = Saturate_Double(angle, -k->config->yawLimit, k->config->yawLimit);
        float yawCorrection = angle;
        if (Abs(angle) > k->config->yawThreshold) {
            k->yawThresholdExceeded = 1;
            if (k->field2fc == 1 || k->field2fd == 1) {
                float basis = angle;
                basis *= k->config->yawBoostBasis;
                yawCorrection -= lbl_806D9704 * angle;
                yawCorrection *= yawTurn * k->config->yawBoostGain;
                k->yaw -= basis + yawCorrection;
            } else {
                float offset = k->config->yawOffset;
                float gain = k->config->yawGain;
                float turnMagnitude = Abs(turn);
                yawCorrection *= YawScale(gain, offset, turnMagnitude);
                k->yaw -= yawCorrection;
            }
        } else if (lbl_806D96D0 == k->steerTurn) {
            yawCorrection *= k->config->yawStraightGain;
            k->yaw += yawCorrection;
        }
    }
    {
    InitVec scaled(k->velocity.x, k->velocity.y, k->velocity.z);
    Scale(scaled, 1.0f / 60.0f);
    if (active == 1) { k->brake = lbl_806D9798*(lbl_806D96D4-grip); k->accelScale = lbl_806D96D4; }
    else { k->brake = lbl_806D96D0; k->accelScale = lbl_806D979C; }
    {
        InitVec velocity = k->velocity;
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        forward.y = lbl_806D96D0;
        Car_Vec3Normalize(&forward);
        float speed = Car_Vec3Length(&k->velocity);
        float factor = Saturate_Double(HalfPlusBase(lbl_806D96D4 + Dot(velocity, forward)), lbl_806D9704, lbl_806D96D4);
        SpeedCurve_UpdateSpeedCap((SpeedCurve *)&k->speedClass, (float)(lbl_806D97A0*(speed*factor)));
    }
    }
    k->currentSpeed = KartMovement_CalcSpeedWithCoinBonus((KartSpeedState *)k, 0);
    {
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        float sign = Dot(k->velocity, forward) > lbl_806D96D0 ? lbl_806D96D4 : lbl_806D9794;
        float invX = lbl_806D96D4/k->config->wheelRadius;
        float invY = lbl_806D96D4/k->config->driveWheelRadius;
        k->wheelSpin += sign*(lbl_806D9780*(invX*Car_Vec3Length(&k->velocity)));
        float rotation = k->speedScale*(invY*(k->reverse == 0 ? k->driveSpeed : -k->driveSpeed));
        float minimum = invY*Car_Vec3Length(&k->velocity);
        if (Abs(rotation) < Abs(minimum)) rotation = minimum;
        if (active == 1) k->driveWheelSpin += lbl_806D9780*rotation;
    }
    KartMovement_ApplyYaw(k);
    k->hit = 0; k->frontHit = 0; k->rearHit = 0;
    KartMovement_CollisionUpdate((KartCollisionState *)k);
    KartMovement_UpdateGroundContact(k);
    Clear(k->impulse);
    KartMovement_UpdateSuspension((Car *)k);
    KartMovement_OrientFromCorners((KartFrame *)k);
    unsigned char collision = k->hit;
    k->hit = 0;
    KartMovement_CollisionUpdate((KartCollisionState *)k);
    k->hit = collision;
    for (int i = 0; i < 16; ++i) ((float *)&k->previous)[i] = ((float *)&k->orientation)[i];
    float offset = lbl_806D96D0;
    offset *= lbl_806D97A8;
    k->previous.m[3][1] = k->previous.m[3][1] - offset;
    {
        InitVec delta;
        ProjectOntoGround(delta, k, k->pos.x, k->pos.y, k->pos.z, k->supportNormal.y, k->supportNormal.z);
    }
    float lift = Car_Vec3Length(&k->liftVelocity);
    if (lift > lbl_806D96D0) {
        ApplyLift(k, lift);
    }
    for (int i = 0; i < 16; ++i) ((float *)&k->matrixD8)[i] = ((float *)&k->orientation)[i];
    Clear(k->positionOffset);
}

/* ---- car object setup, vector/matrix helpers, speed curves ---- */
/* Car object / speed curve code, .text 0x8019E1A8..0x8019F5BC.
 * The exception tables are shared across this span. */

typedef struct { float v; float k; } CurveKey;
typedef struct { float k; float v; } CurveKeyKV;

extern "C" {
extern void MemoryManager_TimedFree(void *p);
int Curve_EvalCatmullRomInverse(CurveKeyKV *keys, int n, float t, float *out);
int Curve_EvalCatmullRom(CurveKey *keys, int n, float t, float *out);
}

#include "game/kartmove/carobject_init_private.h"

KartMovement::~KartMovement() {}

extern "C" {
extern double cos(double);
extern double sin(double);
extern int g_gameMode;
#include "game/types/SuspParam.h"
extern SuspParam g_suspParams[2];
extern const float lbl_806D96D0, lbl_806D96D4;
extern const float lbl_806D971C, lbl_806D97CC, lbl_806D97D0, lbl_806D973C, lbl_806D9728;
extern const double lbl_806D96F0;
}

static inline void MatrixIdentity(Matrix44 *a) {
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) a->m[i][j] = 0.0f;
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}


static inline void MatrixMultiply(Matrix44 *dst, const Matrix44 *a, const Matrix44 *b) {
    float tmp[16];
    float *out;
    int k, i;
    if (dst == a || dst == b) {
        out = tmp;
    } else {
        out = dst->m[0];
    }
    for (k = 0, i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float sum = a->m[i][0] * b->m[0][j];
            AccumulateProduct(sum, b->m[1][j], a->m[i][1]);
            AccumulateProduct(sum, b->m[2][j], a->m[i][2]);
            AccumulateProduct(sum, b->m[3][j], a->m[i][3]);
            out[k + j] = sum;
        }
        k += 4;
    }
    if (dst == a || dst == b) {
        for (int i = 0; i < 16; ++i) {
            dst->m[0][i] = tmp[i];
        }
    }
}

static inline int IsSpecialMovementMode() { return g_gameMode == 2 ? 1 : 0; }

inline CarTrivial::CarTrivial() {}

inline MovementState::MovementState(float a, float b) : scale(a), decay(b) {
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
}

inline MovementSettings::MovementSettings(int table, int curveCount, bool special) {
    clamp = special;
    speedTable = table;
    numSpeedCurves = curveCount;
    progress = 0.0f;
    throttle = 0.0f;
    driveSpeed = 0.0f;
    speedClass = 0;
    brake = 0.0f;
    accelScale = 1.0f;
    capped = 1;
    reverse = 0;
}

/* fakematch: expand four columns and two rows of the inlined product on GC/2.6. */
#pragma ppc_unroll_instructions_limit 88
CarMovementInit::CarMovementInit(void *o, unsigned char *cfg, void *audio, float x, float z, float angle)
    : owner(o), config((const KartParamSet *)cfg), settings((int)config->speedCurves, config->numSpeedCurves, IsSpecialMovementMode()),
      state(1.5f, 0.95f)
{
    audioChannel = audio;
    gripLimit = config->gripLimit;
    responseScale = config->responseScale;
    pos.Set(x, 0.0f, z);
    prev.Set(pos.x, pos.y, pos.z);
    yaw = angle;
    MatrixIdentity(&orientation);
    Matrix44 rotation;
    MatrixIdentity(&rotation);
    float radians = (float)(0.017453292519943295 * yaw);
    float c = (float)cos(radians);
    float sn = (float)sin(radians);
    rotation.m[0][0] = c; rotation.m[2][0] = sn;
    rotation.m[2][2] = c; rotation.m[0][2] = -sn;
    MatrixMultiply(&rotation, &rotation, &orientation);
    orientation = rotation;
    for (int i = 0; i < 16; i++) ((float *)&previous)[i] = ((float *)&orientation)[i];
    MatrixIdentity(&matrixD8);
    heading.Set(0.0f, 0.0f, 0.0f);
    velocityDelta.Set(0.0f, 0.0f, 0.0f);
    desiredVelocity.Set(0.0f, 0.0f, 0.0f);
    velocity.Set(0.0f, 0.0f, 0.0f);
    previousVelocity.Set(0.0f, 0.0f, 0.0f);
    fallVelocity.Set(0.0f, 0.0f, 0.0f);
    yawDelta = 0.0f; prevYaw = yaw;
    response = 0.0f; damping = 0.0f; currentSpeed = 0.0f; wheelSpin = 0.0f; driveWheelSpin = 0.0f;
    v1ec.Set(0.0f, 0.0f, 0.0f);
    impulse.Set(0.0f, 0.0f, 0.0f);
    MatrixIdentity(&matrix204);
    hit = 0; frontHit = 0; rearHit = 0; hitTimer = 0; field24c = 1.0f; field250 = 0.0f;
    field1c0 = 0.0f; landed = 0;
    groundNormal.Set(0.0f, 1.0f, 0.0f);
    flags[0] = 1; wheelValues[0] = g_suspParams[0].target;
    flags[1] = 1; wheelValues[1] = g_suspParams[0].target;
    flags[2] = 1; wheelValues[2] = g_suspParams[1].target;
    flags[3] = 1; wheelValues[3] = g_suspParams[1].target;
    supportPoint.Set(0.0f, 0.0f, 0.0f);
    liftVelocity.Set(0.0f, 0.0f, 0.0f);
    jumping = 0; airborne = 0;
    field2c0 = 1; flagsL = 1; flagsR = 1;
    maxFallSpeed = 35.0f; speedScale = 1.0f; yawThresholdExceeded = 0;
    coinBonus = 0.0f; spdScale = 1.0f; mueScale = 1.0f;
    field2fc = 0; field2fd = 0; atTargetSpeed = 0;
    boostSpeed = 0.0f; boostAccel = 0.0f; boostGrip = 0.0f;
    gripScale = 1.0f; scale = 1.0f;
    positionOffset.Set(0.0f, 0.0f, 0.0f);
    GroundHeight ground;
    if (Terrain_GetGroundHeightWithPenetration(&pos, &ground.value, 0, 0, 10.0f) == 1) {
        pos.y = ground.value; prev.y = ground.value;
    }
    wallDamping = 0.7f; reverseSteer = 0;
}

struct SpeedCurveTbl {
    CurveKey *keys;
    int n;
    float maxSpeed;
    float accel;
    float limit;
    float offset;
};

struct SpeedCurve {
    int idx;
    float speed;
    float prog;
    float throttle;
    float brake;      /* slows the kart by brake * accel per frame; any brake caps the speed */
    float accelScale; /* scales the class acceleration */
    unsigned char capped;
    char pad19;
    unsigned char clamp;
    char pad1b;
    SpeedCurveTbl *tbl;
};

extern "C" {

float Car_Vec3CrossInPlace(Vec3 *a, const Vec3 *b) {
    float x = b->y * a->z - b->z * a->y;
    float y = b->z * a->x - b->x * a->z;
    float z = b->x * a->y - b->y * a->x;
    a->x = x;
    a->y = y;
    a->z = z;
    return x + y + z;
}

extern double __frsqrte(double x);

static inline float Car_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

float Car_Vec3Length(const Vec3 *v) {
    volatile float y;
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        double guess = __frsqrte(len);
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        y = (float)(len * guess);
        len = y;
    }
    return len;
}

float Car_Vec3Normalize(Vec3 *v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        volatile float y;
        double guess = __frsqrte(len);
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        y = (float)(len * guess);
        len = y;
    }
    if (len <= 0.0f) {
        v->x = v->y = v->z = 0.0f;
        return 0.0f;
    } else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
    return len;
}
}

CarTrivial::~CarTrivial() {}

extern "C" {
float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t);
float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t);

void Car_Mtx44TransformPoint(const Matrix44 *a, Vec3 *out, const Vec3 *v) {
    float vx = v->x;
    float vy = v->y;
    float vz = v->z;
    out->x = a->m[0][0] * vx + vy * a->m[1][0] + vz * a->m[2][0] + a->m[3][0];
    out->y = a->m[0][1] * vx + vy * a->m[1][1] + vz * a->m[2][1] + a->m[3][1];
    out->z = vx * a->m[0][2] + vy * a->m[1][2] + vz * a->m[2][2] + a->m[3][2];
}

#include "game/types/Mtx44S.h"

/* Alias-safe 4x4 product (out may be a or b), result through a scratch buffer. */
static inline void Mtx44S_Mul(Mtx44S *out, const Mtx44S *a, const Mtx44S *b) {
    float tmp[16];
    float *m;
    int k;
    int i;
    int j;

    if (out == a || out == b) {
        m = tmp;
    } else {
        m = out->v;
    }
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            float sum = a->v[k + 0] * b->v[0 * 4 + j];
            sum += a->v[k + 1] * b->v[1 * 4 + j];
            sum += a->v[k + 2] * b->v[2 * 4 + j];
            sum += a->v[k + 3] * b->v[3 * 4 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; i++) {
            out->v[i] = tmp[i];
        }
    }
}

void Car_Mtx44PreRotateY(Matrix44 *a, float angle) {
    Mtx44S rot;
    Mtx44S *dst = (Mtx44S *)a;
    float c;
    float s;
    int i;

    for (i = 0; i < 16; i++) {
        rot.v[i] = 0.0f;
    }
    rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
    c = (float)cos(angle);
    s = (float)sin(angle);
    rot.v[0] = c;
    rot.v[8] = s;
    rot.v[10] = c;
    rot.v[2] = -s;
    Mtx44S_Mul(&rot, &rot, dst);
    *dst = rot;
}

void SpeedCurve_UpdateSpeedCap(SpeedCurve *s, float v) {
    float x0C = s->throttle;
    if (x0C <= s->tbl[s->idx].limit && s->brake <= 0.0f) {
        s->capped = 0;
        if (v <= 0.0) {
            s->prog = 0.0f;
            s->speed = 0.0f;
        } else {
            s->prog = v / 3.6f - s->tbl[s->idx].offset;
            if (s->prog < 0.0f) s->prog = 0.0f;
            s->speed = SpeedCurve_LookupFromSpeed(s, s->prog);
        }
    } else {
        float target;
        float a;
        float maxSpeed;
        float x10 = s->brake;
        s->capped = 1;
        a = s->accelScale * s->tbl[s->idx].accel;
        maxSpeed = s->tbl[s->idx].maxSpeed;
        target = x0C * maxSpeed;
        x10 *= a;
        s->speed = s->speed - x10;
        if (s->speed < 0.0f) s->speed = 0.0f;
        if (s->speed > target) {
            s->speed -= a;
            if (s->speed < target) s->speed = target;
        } else if (s->speed < target) {
            s->speed += a;
            if (s->speed > target) s->speed = target;
        }
        if (s->speed > maxSpeed) s->speed = maxSpeed;
        s->prog = SpeedCurve_LookupFromProgress(s, s->speed);
    }
}

float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRomInverse((CurveKeyKV *)s->tbl[s->idx].keys, s->tbl[s->idx].n, t, &out);
    return out;
}


float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRom(s->tbl[s->idx].keys, s->tbl[s->idx].n, t, &out);
    if (s->clamp == 1 && out >= 55.555557f) out = 55.555557f;
    return out;
}


static inline float CurveHeadKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    return p[0].v * (0.5f * u2 + -1.5f * u + 1.0f) + p[1].v * (-1.0f * u2 + 2.0f * u) + p[2].v * (0.5f * u2 + -0.5f * u);
}

static inline float CurveTailKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    return p[0].v * (0.5f * u2 + -0.5f * u) + p[1].v * (-1.0f * u2 + 1.0f) + p[2].v * (0.5f * u2 + 0.5f * u);
}

static inline float CurveMidKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    return p[0].v * (-0.5f * u3 + u2 + -0.5f * u) + p[1].v * (1.5f * u3 + -2.5f * u2 + 1.0f) + p[2].v * (-1.5f * u3 + 2.0f * u2 + 0.5f * u) + p[3].v * (0.5f * u3 + -0.5f * u2);
}

int Curve_EvalCatmullRomInverse(CurveKeyKV *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        *out = CurveHeadKV(p, (t - p[0].k) / (p[1].k - p[0].k));
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTailKV(&p[n - 3], u);
    } else {
        i = 1;
        do {
            if (p[i].k > t) goto found;
            i++;
        } while (i < n);
        *out = 0.0f;
        return 0;
    found:
        i--;
        *out = CurveMidKV(&p[i - 1], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}

static inline float CurveHead(const CurveKey *p, float u) {
    float u2 = u * u;
    return p[0].v * (0.5f * u2 + -1.5f * u + 1.0f) + p[1].v * (-1.0f * u2 + 2.0f * u) + p[2].v * (0.5f * u2 + -0.5f * u);
}

static inline float CurveTail(const CurveKey *p, float u) {
    float u2 = u * u;
    return p[0].v * (0.5f * u2 + -0.5f * u) + p[1].v * (-1.0f * u2 + 1.0f) + p[2].v * (0.5f * u2 + 0.5f * u);
}

static inline float CurveMid(const CurveKey *p, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    return p[0].v * (-0.5f * u3 + u2 + -0.5f * u) + p[1].v * (1.5f * u3 + -2.5f * u2 + 1.0f) + p[2].v * (-1.5f * u3 + 2.0f * u2 + 0.5f * u) + p[3].v * (0.5f * u3 + -0.5f * u2);
}

int Curve_EvalCatmullRom(CurveKey *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        *out = CurveHead(p, (t - p[0].k) / (p[1].k - p[0].k));
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTail(&p[n - 3], u);
    } else {
        i = 1;
        do {
            if (p[i].k > t) goto found;
            i++;
        } while (i < n);
        *out = 0.0f;
        return 0;
    found:
        i--;
        *out = CurveMid(&p[i - 1], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}

}

