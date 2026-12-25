/* Kart movement: speed tables, orientation, collision response, ground
 * contact and the physics step, then the car object. One translation unit:
 * the functions share one float literal pool (tools/float_pool_bounds.py).
 * The vector, matrix and speed curve functions behind this file in the image
 * are inline functions of types/Vec3c.h, kartmove/KartMatrix.h and
 * kartmove/SpeedCurve.h: PhysicsStep is too long to expand them, so the
 * compiler generates one copy of each behind it. */
#include "game/kartmove/carobject_init_private.h"
#include "game/GameIds.h"
#include "game/kartmove/collision_private.h"
#include "game/types/SuspParam.h"
#include "game/KartMovement.h"
#include "game/kartmove/KartMatrix.h"
#include "game/kartmove/SpeedCurve.h"

/* A file setting: loops are unrolled up to this many instructions. Without
 * it CarMovementInit's inlined matrix product is unrolled two columns at a
 * time instead of four; the other functions come out the same. Any value
 * from 68 to 90 gives this object, below that five functions change and
 * above it UpdateSuspension does. */
#pragma ppc_unroll_instructions_limit 80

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
extern "C" {
#include "game/types/SpeedTable.h"

extern double __fabs(double);

static inline float LookupSpeed(KartMovement *k) {
    int i;
    float s = 0.0f;
    for (i = 0; i < k->speedTable[k->speedClass].count; i++) {
        SpeedTable *t = &k->speedTable[k->speedClass];
        if ((float)__fabs(t->pts[i].key - t->maxProgress) < 1.0f) {
            s = k->speedTable[k->speedClass].pts[i].speed;
            break;
        }
    }
    if (k->clamp == 1 && s >= 55.555557f) {
        s = 55.555557f;
    }
    return s;
}

/* The reverse switch: the steering flag and the movement flag together
 * (was its own unit, KartMovement_SetReverse.c, right before this file). */
void KartMovement::SetReverse(unsigned char v) {
    reverseSteer = v;
    reverse = reverseSteer;
}

float KartMovement::CalcMaxSpeed(int) {
    return 3.6f * LookupSpeed(this);
}
} /* extern "C" */

#include "game/types/Vec3c.h"
/* ---- KartMovement_CalcCurrentSpeed ---- */
extern "C" {
#include "game/kartmove/speed_private.h"
float KartMovement::CalcCurrentSpeed(int) const {
    float speed = Car_Vec3Length(&velocity);
    speed *= 3.6f;
    return speed;
}
float KartMovement::CalcSpeedWithCoinBonus(unsigned char bonus) const {
    float speed = Car_Vec3Length(&velocity);
    if (bonus == 1) speed *= 1.0f + coinBonus;
    speed *= 3.6f;
    return speed;
}
} /* extern "C" */

/* ---- KartMovement_RotateByYaw ---- */
#include "game/kartmove/carobject_private.h"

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

static inline void TransformVector(Vec3c *v, const Matrix44 *m) {
    float x = v->x, y = v->y, z = v->z;
    v->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));
    v->y = m->m[3][1] + (z*m->m[2][1] + (m->m[0][1]*x + y*m->m[1][1]));
    v->z = m->m[3][2] + (z*m->m[2][2] + (x*m->m[0][2] + y*m->m[1][2]));
}

static inline void RotateYaw(Matrix44 *transform, float angle) {
    Matrix44 rotation;
    Identity(&rotation);
    float c, s;
    double radians = 0.017453292519943295 * angle;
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
extern "C" {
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

typedef unsigned char u8;

void KartMovement::SetPosition(Vec3 *pos, u8 flag) {
    float z, y, x;

    x = pos->x;
    y = pos->y;
    orientation[3][0] = x;
    z = pos->z;
    orientation[3][1] = y;
    orientation[3][2] = z;

    posXYZ.x = x;
    posXYZ.y = y;
    posXYZ.z = z;

    if (flag == 1) {
        prevPos.x = x;
        prevPos.y = y;
        prevPos.z = z;
    }
}
} /* extern "C" */

/* ---- KartMovement::SetMatrix ---- */
#include "game/MathInline.h"

#include "game/types/V3.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern double atan2(double y, double x);
}

static inline void SetV3(Vec3 *d, float x, float y, float z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

void KartMovement::SetMatrix(float *m) {
    int i;
    this->prevPos.x = this->posXYZ.x;
    this->prevPos.y = this->posXYZ.y;
    this->prevPos.z = this->posXYZ.z;
    for (i = 0; i < 16; i++) {
        ((float *)this->orientation)[i] = m[i];
    }
    SetV3(&this->posXYZ, m[12], m[13], m[14]);
    Vec3c dir(this->orientation[2][0], 0.0f, this->orientation[2][2]);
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
    this->yaw = 57.29577951308232 * (float)atan2(dir.x, dir.z);
}

/* ---- KartMovement::SetRotation ---- */

void KartMovement::SetRotation(float *m) {
    int i;
    float tx = this->orientation[3][0];
    float ty = this->orientation[3][1];
    float tz = this->orientation[3][2];
    for (i = 0; i < 16; i++) {
        ((float *)this->orientation)[i] = m[i];
    }
    this->orientation[3][0] = tx;
    this->orientation[3][1] = ty;
    this->orientation[3][2] = tz;
    Vec3c dir(this->orientation[2][0], 0.0f, this->orientation[2][2]);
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
    this->yaw = 57.29577951308232 * (float)atan2(dir.x, dir.z);
}

/* ---- KartMovement_GetWheelDrop ---- */
extern "C" {

float KartMovement::GetWheelDrop(int i) {
    KartMoveParams *r = config;
    float v = wheelValues[i];
    float d = v - r->rearWheelRadius;
    if (i < 2) {
        d = v - r->frontWheelRadius;
    }
    return d;
}

/* ---- KartMovement_SetTravelProgress ---- */

void KartMovement::SetTravelProgress(float p) {
    if (p > speedTable[speedClass].maxProgress) {
        p = speedTable[speedClass].maxProgress;
    }
    progress = p;
}
} /* extern "C" */

/* ---- KartMovement_TryJump ---- */
extern "C" {
#include "game/types/Vec3.h"

static inline void RemoveComponent(Vec3 *v, Vec3 *n) {
    float d = v->x * n->x + v->y * n->y + v->z * n->z;
    v->x -= n->x * d;
    v->y -= n->y * d;
    v->z -= n->z * d;
}

unsigned char KartMovement::TryJump(float f) {
    int n;
    float zero;

    n = 0;
    if (wheelFlags[0] == 1) {
        n++;
    }
    if (wheelFlags[1] == 1) {
        n++;
    }
    if (wheelFlags[2] == 1) {
        n++;
    }
    if (wheelFlags[3] == 1) {
        n++;
    }
    if (n <= 1 || liftVelocity.y > (zero = 0.0f)) {
        return 0;
    }
    liftVelocity.y = 12.5f * (1.0f - orientation[1][1]) + 12.5f * f;
    SetV3(&supportNormal, orientation[1][0], orientation[1][1], orientation[1][2]);
    RemoveComponent(&velocity, &supportNormal);
    fallVelocity.x = zero;
    fallVelocity.y = zero;
    fallVelocity.z = zero;
    supportPoint.x = posXYZ.x;
    supportPoint.y = posXYZ.y;
    supportPoint.z = posXYZ.z;
    jumping = 1;
    return 1;
}
} /* extern "C" */

/* ---- KartMovement_PitchUpAndLift ---- */

static inline void SetRotation(Matrix44 *m, float m00, float m10, float m20,
                               float m01, float m11, float m21,
                               float m02, float m12, float m22) {
    m->m[0][0] = m00; m->m[1][0] = m10; m->m[2][0] = m20;
    m->m[0][1] = m01; m->m[1][1] = m11; m->m[2][1] = m21;
    m->m[0][2] = m02; m->m[1][2] = m12; m->m[2][2] = m22;
}

static inline void QuatMatrix(Matrix44 *m, MovementQuat *q) {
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

static inline float sinf(float x) { return (float)sin(x); }
static inline float cosf(float x) { return (float)cos(x); }
static inline void SetAxisAngle(MovementQuat *q, const float *axis, float angle) {
    float z = axis[2];
    float y = axis[1];
    float x = axis[0];
    float half = 0.5f * angle;
    float s = sinf(half);
    q->x = x*s; q->y = y*s; q->z = z*s;
    q->w = cosf(half);
}

extern "C" void KartMovement_PitchUpAndLift(MovementInit *k) {
    Matrix44 rotation;
    MovementQuat q;
    Identity(&rotation);
    SetAxisAngle(&q, k->orientation.m[0], 1.0f);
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
extern "C" {

static inline void ForceSet(Vec3 &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
static inline void ForceAdd(Vec3 &v, const Vec3 &b) { v.x += b.x; v.y += b.y; v.z += b.z; }
static inline void ForceScale(Vec3 &v, float s) { v.x *= s; v.y *= s; v.z *= s; }
static inline float ForceLength(const Vec3 &v) {
    return MathInline_sqrtf(v.z * v.z + (v.x * v.x + v.y * v.y));
}
static inline void ForceNormalize(Vec3 &v) {
    float len = ForceLength(v);
    if (len <= 0.0f) {
        v.x = v.y = v.z = 0.0f;
    } else {
        ForceScale(v, 1.0f / len);
    }
}
static inline float ForceDot(const Vec3 *const a, const Vec3 *const b) {
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;
    return z + (x + y);
}
/* Adds a thousandth of the component along `n`, horizontally. `n` is itself
 * const: a plain pointer or a reference gives other registers. */
static inline void ForceAddAlong(Vec3 &v, const Vec3 *const n, float dot) {
    v.x += 0.001f * (n->x * dot);
    v.z += 0.001f * (n->z * dot);
}

void KartMovement_AddHorizontalImpulse(KartForceState *k, const Vec3 *input) {
    Vec3 v;
    ForceSet(v, input->x, input->y, input->z);
    v.y = 0.0f;
    if (ForceLength(v) <= 0.0f) return;
    Vec3 n;
    ForceSet(n, k->forward.x, 0.0f, k->forward.z);
    ForceNormalize(n);
    ForceAddAlong(v, &n, ForceDot(&n, &v));
    ForceAdd(k->impulse, v);
    float len = ForceLength(k->impulse);
    if (len > 1000.0f) {
        ForceScale(k->impulse, 1000.0f / len);
    }
}
} /* extern "C" */

/* ---- KartMovement_CollisionUpdate ---- */
#include "libc/stddef.h"

static inline float LengthSquared(const Vec3c& v) {
    return v.z*v.z + (v.x*v.x + v.y*v.y);
}
static inline void Normalize(Vec3c& v) {
    float len = LengthSquared(v);
    len = MathInline_sqrtf(len);
    if (len <= 0.0f) {
        v.z = 0.0f; v.y = 0.0f; v.x = 0.0f;
    } else {
        float scale = 1.0f / len;
        float x = v.x, y = v.y, z = v.z;
        x *= scale; y *= scale; z *= scale;
        v.x = x; v.y = y; v.z = z;
    }
}
static inline void ScaleCollisionVector(Vec3c &v, float scale) {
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
        m[15] = m[10] = m[5] = m[0] = 0.0f;
        m[4] = m[3] = m[2] = m[1] = 0.0f;
        m[9] = m[8] = m[7] = m[6] = 0.0f;
        m[14] = m[13] = m[12] = m[11] = 0.0f;
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
    void Scale(float scale) {
        for (int row = 0; row < 3; ++row) {
            m[row*4] *= scale;
            m[row*4+1] *= scale;
            m[row*4+2] *= scale;
        }
    }
    void Transform(const Vec3& v, Vec3c& out) const {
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
static inline float PlainDot(const Vec3c& a, const Vec3c& b) {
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
    Vec3c previous(k->prevPos.x, k->prevPos.y, k->prevPos.z);
    Vec3 point, normal;
    Vec3c *cp;
    int retries = 0;
    if (Terrain_RaycastWall(&previous, &k->pos, &point, &normal) == 1) {
        k->pos.x = point.x;
        k->pos.z = point.z;
    }
    Vec3c forward(k->matrix[8], k->matrix[9], k->matrix[10]);
    Normalize(forward);
    Vec3c up(k->matrix[4], k->matrix[5], k->matrix[6]);
    Normalize(up);
    float len = MathInline_sqrtf(LengthSquared(up));
    ScaleCollisionVector(up, 15.0f * (1.0f - len));
    unsigned char collided;
    Vec3c hitPoint, hitNormal, contact;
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
            hitPoint.y = 0.0f;
            k->pos.x += hitPoint.x; k->pos.y += hitPoint.y; k->pos.z += hitPoint.z;
            k->matrix[12] = k->pos.x; k->matrix[14] = k->pos.z;
            if (corner < 2) {
                Saturate_Double(PlainDot(forward, hitNormal), 0.5f, 1.0f);
                float yawChange = 1.5f * k->steering;
                float c, s;
                double angle = 0.017453292519943295 * yawChange;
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
                 * natural: unknown; some unused value computed from the old velocity.
                 * 12-25: reading the coefficients through a pointer advanced by hand
                 * does not load them early (58 lines). */
#ifdef __MWERKS__
                float slope = __fabsf(vx / vz);
#endif
                k->velocity.x = identity.m[12] + (vz*identity.m[8] + (identity.m[0]*vx + vy*identity.m[4]));
                k->velocity.y = identity.m[13] + (vz*identity.m[9] + (identity.m[1]*vx + vy*identity.m[5]));
                k->velocity.z = identity.m[14] + (vz*identity.m[10] + (vx*identity.m[2] + vy*identity.m[6]));
                float groundHeight;
                if (Terrain_GetGroundHeightWithPenetration(&contact, &groundHeight, 0, 0, 1.0f) == 1) {
                    float height = groundHeight - cp->y;
                    if (height > 5.0f && height < 15.0f && k->groundSpeed > 100.0f) {
                        float speed = 0.7f*k->speed;
                        float maxSpeed = k->speedTable[k->speedClass].maxSpeed;
                        if (speed > maxSpeed) speed = maxSpeed;
                        k->speed = speed;
                        int count = 0;
                        if (k->grounded[0] == 1) count = 1;
                        if (k->grounded[1] == 1) ++count;
                        if (k->grounded[2] == 1) ++count;
                        if (k->grounded[3] == 1) ++count;
                        if (count > 1 && !(k->jumpTimer > 0.0f)) {
                            k->jumpTimer = 12.5f * (1.0f-k->matrix[5]) + 18.75f;
                            SetJumpNormal(k->jumpNormal,k->matrix[4],k->matrix[5],k->matrix[6]);
                            RemoveNormal(k->velocity, k->jumpNormal);
                            k->acceleration.z = k->acceleration.y = k->acceleration.x = 0.0f;
                            k->jumpOrigin = k->pos;
                            k->jumping = 1;
                        }
                    }
                }
                k->frontHit = 1;
                const Vec3 *const hit = &hitNormal;
                Vec3c n(hit->x, hit->y, hit->z);
                if (k->hitTimer == 0) {
                    float damping=k->wallDamping;
                    k->velocity.x *= damping; k->velocity.y *= damping; k->velocity.z *= damping;
                    k->velocity.x += hitNormal.x; k->velocity.y += hitNormal.y; k->velocity.z += hitNormal.z;
                }
                n.x *= 0.35f; n.y *= 0.35f; n.z *= 0.35f;
                float dot = k->velocity.z*n.z + (k->velocity.x*n.x + k->velocity.y*n.y);
                k->velocity.x -= n.x*dot; k->velocity.y -= n.y*dot; k->velocity.z -= n.z*dot;
                k->hitTimer = 15;
                if (k->speed > 2e+03f) {
                    float speed = 0.99f*k->speed;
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
            k->angularVelocity.z = k->angularVelocity.y = k->angularVelocity.x = 0.0f;
            break;
        }
    } while (collided && retries < 16);
}

/* ---- KartMovement::OrientFromCorners ---- */
/* 0x8019BF80: rebuild the kart's orientation matrix from its four ground
 * contact corners. */

#include "game/types/Vec3f.h"

extern "C" {
/* QuadFrame.cpp takes float *, and Mtx34_Orthonormalize is a header inline
 * (types/Mtx34Orthonormalize.h) that ShadowBillboard emits; this unit calls
 * both out of line with its own Vec3c and float * views. */
extern void QuadFrame_FromPackedCorners(Vec3c *corners, Vec3c *axes, float *h);
extern void Mtx34_Orthonormalize(float *mtx);
}

void KartMovement::OrientFromCorners() {
    Vec3c c[4];
    Vec3c axes[3];
    float h;
    c[0].x = this->elems[1].x;
    c[0].y = this->elems[1].y;
    c[0].z = this->elems[1].z;
    c[1].x = this->elems[0].x;
    c[1].y = this->elems[0].y;
    c[1].z = this->elems[0].z;
    c[2].x = this->elems[3].x;
    c[2].y = this->elems[3].y;
    c[2].z = this->elems[3].z;
    c[3].x = this->elems[2].x;
    c[3].y = this->elems[2].y;
    c[3].z = this->elems[2].z;
    QuadFrame_FromPackedCorners(c, axes, &h);
    this->posXYZ.y = h;
    this->orientation[0][0] = axes[0].x;
    this->orientation[0][1] = axes[0].y;
    this->orientation[0][2] = axes[0].z;
    this->orientation[1][0] = axes[1].x;
    this->orientation[1][1] = axes[1].y;
    this->orientation[1][2] = axes[1].z;
    this->orientation[2][0] = axes[2].x;
    this->orientation[2][1] = axes[2].y;
    this->orientation[2][2] = axes[2].z;
    this->orientation[3][1] = h;
    Mtx34_Orthonormalize(&this->orientation[0][0]);
}

/* Ground query with the usual depth. An ordinary function that its callers
 * expand; the linker drops its own copy, which leaves 10.0f in front of
 * KartMovement_UpdateSuspension's 0.1f in the pool. */
unsigned char KartMovement_ProbeGround(Vec3 *pos, float *height, Vec3 *normal, unsigned int *terrain) {
    return Terrain_GetGroundHeightWithPenetration(pos, height, normal, terrain, 10.0f);
}
/* ---- KartMovement_UpdateSuspension ---- */
extern "C" {

void KartMovement_UpdateSuspension(struct KartMovement *car) {
    int i;
    if (car->orientation[1][1] < 0.0f) {
        return;
    }
    for (i = 0; i < 4; i++) {
        float v = car->wheelValues[i];
        if (car->wheelFlags[i] == 1) {
            SuspParam *p = &g_suspParams[i >> 1];
            float *tgt = &p->target;
            float d = *tgt - v;
            if (d < 0.0f) {
                v = d * p->rateDown + v;
                if (v < *tgt || (float)__fabs(v - *tgt) < 0.1f) {
                    v = *tgt;
                }
            } else {
                v = d * p->rateUp + v;
                if (v > *tgt || (float)__fabs(v - *tgt) < 0.1f) {
                    v = *tgt;
                }
            }
            car->wheelValues[i] = v;
            car->elems[i].y += v;
        }
    }
}
} /* extern "C" */

/* ---- KartMovement_UpdateGroundContact ---- */

extern SuspParam g_suspParams[2];
extern "C" {
#include "game/Terrain_FlagsToTypeId.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
}

static inline void TransformCorner(Vec3 *dst, Matrix44 *m, Vec3 *v) {
    float z, y, x;
    x = v->x; y = v->y; z = v->z;
    dst->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));
    dst->y = m->m[3][1] + (z*m->m[2][1] + (m->m[0][1]*x + y*m->m[1][1]));
    dst->z = m->m[3][2] + (z*m->m[2][2] + (x*m->m[0][2] + y*m->m[1][2]));
}

static inline void Clear0(Vec3 &v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" void KartMovement_UpdateGroundContact(MovementInit *k) {
    Vec3c up;
    Vec3 normal;
    unsigned int terrain;
    float height;
    unsigned char contact = 0;
    float lift;
    float uy, ux, uz;
    Clear0(k->groundNormal);
    lift = 0.0f;
    uy = k->orientation.m[1][1]; uz = k->orientation.m[1][2]; ux = k->orientation.m[1][0];
    up.x = ux; up.y = uy; up.z = uz;
    unsigned char inverted;
    if (up.y < 0.0f) inverted = 1;
    else inverted = 0;
    if (KartMovement_ProbeGround(&k->pos, &height, &normal, &terrain) == 1) {
        k->terrainL = terrain;
        k->terrainR = terrain;
        if (k->airborne == 0) {
            float traction = Terrain_GetTractionFactor(k->terrainR);
            float tractionB = Terrain_GetTractionFactor(k->terrainL);
            tractionB = tractionB + traction;
            traction = 0.5f * tractionB;
            float slip = Terrain_GetSlipFactor(k->terrainR);
            float slipB = Terrain_GetSlipFactor(k->terrainL);
            slipB = slipB + slip;
            k->mueScale = 0.5f * slipB;
            if (k->spdScale > traction) {
                k->velocity.x *= 0.7f;
                k->velocity.y *= 0.7f;
                k->velocity.z *= 0.7f;
            }
            k->spdScale = traction;
        }
    } else DebugPrintf(lbl_8037DDC8);
    for (int i = 0; i < 4; i++) {
        float h, compression;
        Vec3 n;
        Vec3 *corner = &k->elems[i];
        k->flags[i] = 1;
        TransformCorner(corner, &k->orientation, (Vec3 *)&k->config->box[i]);
        h = 0.0f;
        if (Terrain_GetGroundHeightWithPenetration(corner, &h, &n, 0, 2e+01f) == 1) {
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
                float clearance = -1e+01f * LUT_Cosine(1.5707964f * up.y);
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
            h = k->elems[i].y;
            compression = k->wheelValues[i];
        }
        k->elems[i].y = h;
        k->wheelValues[i] = compression;
    }
    for (int j = 0; j < 4; j++) k->elems[j].y += lift;
    if (contact == 1) {
        k->fallVelocity.y += 1.0f;
        if (k->fallVelocity.y > 0.0f) k->fallVelocity.y = 0.0f;
    }
    float len = k->groundNormal.z*k->groundNormal.z + (k->groundNormal.x*k->groundNormal.x + k->groundNormal.y*k->groundNormal.y);
    KART_SPEED_ROOT(len);
    if (len > 0.0f) {
        len = k->groundNormal.z*k->groundNormal.z + (k->groundNormal.x*k->groundNormal.x + k->groundNormal.y*k->groundNormal.y);
        KART_SPEED_ROOT(len);
        if (len <= 0.0f) {
            k->groundNormal.z = 0.0f; k->groundNormal.y = 0.0f; k->groundNormal.x = 0.0f;
        } else {
            float scale = 1.0f / len;
            k->groundNormal.x *= scale; k->groundNormal.y *= scale; k->groundNormal.z *= scale;
        }
    } else {
        float x, y, z;
        z = k->orientation.m[1][2]; y = k->orientation.m[1][1]; x = k->orientation.m[1][0];
        k->groundNormal.x = x; k->groundNormal.y = y; k->groundNormal.z = z;
    }
}

/* ---- KartMovement_ApplyYaw ---- */

static inline double QuatX(const MovementQuat *q) { return q->x; }
static inline double QuatY(const MovementQuat *q) { return q->y; }
static inline double QuatZ(const MovementQuat *q) { return q->z; }
static inline double QuatW(const MovementQuat *q) { return q->w; }

static inline void QSet(MovementQuat *q, float x, float y, float z, float w) { q->x = x; q->y = y; q->z = z; q->w = w; }
extern "C" void Mtx34_Orthonormalize(float *);

/* The angle test, the quaternion and the matrix build are ONE inline in the
 * original: `angle` and the q products are coloured among the matrix
 * temporaries (regalloc_patterns 88). Inline locals are created in reverse
 * declaration order. */
/* Turn's size estimate is about 690, above the default limit of 512, so it
 * needs a larger one here (700 is enough, 600 is not). The original shape
 * that stays under the default is not known (docs/thread_tips.md). */
#pragma push
#pragma inline_max_size(1000)
static inline float Sum(const Vec3 &v) { return v.x + v.y + v.z; }
static inline void Turn(MovementInit *k, Vec3c &target, MovementQuat &q) {
    float half, scale, sw; float w, z, angle, y, x;
    float xx, yy, zz, xy, xz, yz, wx, wy, wz;
    float qz, qy, qx;
    angle = target.x + target.y + target.z;
    if (0.0f != angle) {
        half = 0.5f * angle;
        scale = LUT_Cosine(half) / angle;
        sw = LUT_Sine(half);
        qz = target.z*scale;
        qy = target.y*scale;
        qx = target.x*scale;
        QSet(&q, qx, qy, qz, sw);
        Matrix44 rotation;
        Identity(&rotation);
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
    Vec3c direction(dx, 0.0f, dz);
    Car_Vec3Normalize(&direction);
    float s = LUT_Sine((float)(0.017453292519943295 * k->yaw));
    Vec3c target(LUT_Cosine((float)(0.017453292519943295 * k->yaw)), 0.0f, s);
    MovementQuat q;
    Car_Vec3CrossInPlace(&target, &direction);
    Turn(k, target, q);
    k->orientation.m[3][0] = k->pos.x;
    k->orientation.m[3][1] = k->pos.y;
    k->orientation.m[3][2] = k->pos.z;
}
#pragma pop

/* ---- KartMovement_SyncPrevMatrices ---- */
extern "C" {

void KartMovement::SyncPrevMatrices() {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            matrixD8[i][j] = orientation[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            previous[i][j] = orientation[i][j];
        }
    }
}
} /* extern "C" */

/* ---- KartMovement_PhysicsStep ---- */

extern "C" {
float Car_Vec3Normalize(Vec3 *);
float Car_Vec3Length(const Vec3 *);
float Car_Vec3CrossInPlace(Vec3 *, const Vec3 *);
void Car_Mtx44PreRotateY(Matrix44 *, float);
void Car_Mtx44TransformPoint(const Matrix44 *, Vec3 *, const Vec3 *);
/* SDK and C library prototypes; see the note above */
double asin(double);
void SpeedCurve_UpdateSpeedCap(struct SpeedCurve *, float);
void KartMovement_ApplyYaw(MovementInit *);
void KartMovement_UpdateGroundContact(MovementInit *);
}

static inline float ScaleOffset(float value, float scale, float offset) {
    return value * scale + offset;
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
static inline void Clear(Vec3 &v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

static inline float SteeringMagnitude(float value) {
    double magnitude = __fabs(value);
    return (float)magnitude;
}

static inline int QuantizeSteering(float value) {
    return (int)(32.0f * value);
}

static inline void ProjectScale(Vec3 &v, float scale) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] *= scale;
}
static inline void ProjectAdd(Vec3 &v, const Vec3 &b) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] += (&b.x)[i];
}

static inline float ProjectionDot(const Vec3 *const a, const Vec3 *const b) {
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;
    return z + (x + y);
}

static inline void ApplyLift(MovementInit *k, float lift) {
    Vec3c normal(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
    Scale(normal, 0.1f * lift);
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
    float grip = 1.0f;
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
    if (absolute < 0.1f) turn = 0.0f;
    else {
        float v = absolute - 0.1f;
        if (quantized < 0.0f) v = -v;
        turn = 1.1111112f * v;
    }
    yawTurn = -turn;
    k->steerTurn = yawTurn;
    if (k->reverseSteer == 1) k->steerTurn = -k->steerTurn;
    Scale(k->impulse, 0.025f);
    if (wheelsOff != 4 && k->liftVelocity.y <= 0.0f) {
        Vec3c velocity = k->velocity;
        Car_Vec3Normalize(&velocity);
        Vec3c forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        Car_Vec3Normalize(&forward);
        float blend = 0.5f * (1.0f + Dot(velocity, forward));
        Scale(k->velocity, blend * k->config->keepAhead + (1.0f-blend)*k->config->keepSideways);
    }
    k->prevYaw = k->yaw;
    Matrix44 matrix;
    for (int i = 0; i < 16; ++i) ((float *)&matrix)[i] = ((float *)&k->orientation)[i];
    Car_Mtx44PreRotateY(&matrix, (float)(0.017453292519943295 * (1.2f * k->steerTurn)));
    matrix.m[3][0] = 0.0f; matrix.m[3][1] = 0.0f; matrix.m[3][2] = 0.0f;
    k->heading.x = 0.0f; k->heading.y = 0.0f;
    k->heading.z = 1.0f;
    Car_Mtx44TransformPoint(&matrix, &k->heading, &k->heading);
    k->throttle = 0.0f;
    if (brake > 0.0f) {
        grip = 1.0f - brake;
        if (throttle <= 0.0f) grip *= 0.5f;
    }
    if (throttle > 0.0f) k->throttle = throttle;
    Copy(k->desiredVelocity, k->heading);
    if (wheelsOff != 4 && k->liftVelocity.y <= 0.0f) {
        float speed = k->speedScale * (k->reverse == 0 ? k->driveSpeed : -k->driveSpeed);
        Scale(k->desiredVelocity, speed);
        float resistance = 0.02f * (1.0f-grip);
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
    if (wheelsOff != 4 && k->liftVelocity.y <= 0.0f) KartMovement_AddHorizontalImpulse((KartForceState *)k, &k->velocityDelta);
    force = Car_Vec3Length(&k->velocityDelta);
    float previousSpeed = Car_Vec3Length(&k->previousVelocity);
    float drag = k->config->drag;
    float response = k->response;
    previousSpeed = drag * previousSpeed;
    force += response * previousSpeed;
    float targetSpeed = Car_Vec3Length(&k->desiredVelocity);
    if (Car_Vec3Length(&k->velocity) > targetSpeed) force *= 0.3f;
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
        Scale(k->previousVelocity, 0.0f);
        targetResponse = 1.0f;
    }
    {
        Vec3c velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = 0.0f;
        Car_Vec3Normalize(&desired);
        float alignment = Dot(desired, velocity);
        if (alignment > 0.0f)
        {
            float correction = alignment*k->config->alignResponse;
            targetResponse = Saturate_Double(targetResponse + correction, MinimumResponse(k), 1.0f);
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
    if (wheelsOff != 4 && k->liftVelocity.y <= 0.0f) {
        float current = Car_Vec3Length(&k->velocity);
        float desiredSpeed = Car_Vec3Length(&k->desiredVelocity);
        k->atTargetSpeed = 1;
        if (current < desiredSpeed) k->atTargetSpeed = 0;
        if (k->jumpBoost == 1 && current < k->boostSpeed + (desiredSpeed+k->config->boostExtraSpeed)) {
            Vec3c velocity(k->velocity.x, k->velocity.y, k->velocity.z);
            Vec3c desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
            {
                Vec3c extra(desired.x, desired.y, desired.z);
                Car_Vec3Normalize(&extra);
                Scale(extra, k->config->boostExtraSpeed + k->boostSpeed);
                Add(desired, extra);
                Scale(desired, 0.5f+k->boostAccel);
                Add(velocity, desired);
            }
            Car_Vec3Normalize(&velocity);
            Scale(velocity, 0.5f*(current/desiredSpeed));
            Add(k->velocity, velocity);
        }
    }
    brake = Saturate_Double(k->spdScale * LUT_Cosine(1.5707964f*(k->currentSpeed/1.6e+02f)+4.712389f)+1.0f, 0.3f, 1.0f);
    if (k->jumpBoost == 1 || k->field2fd == 1) brake *= 0.9f*k->config->drag;
    else {
        Saturate_Double(0.3f+k->response, 0.0f, 1.0f);
        float response = k->response;
        float drag = k->config->drag;
        brake *= 0.82f * (1.0f - response) + 0.85f * (drag * response);
    }
    {
        Vec3c velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        Scale(velocity, 1.0f / 60.0f);
        float angle = SteeringMagnitude(1.2f*k->steerTurn);
        float speed = Car_Vec3Length(&velocity);
        if (angle > 0.0f && speed > 0.0f) {
            float delta = (float)(57.29577951308232*(float)asin(speed/(brake/LUT_Cosine((float)(0.017453292519943295*angle)))));
            if (k->airborne == 1 || k->liftVelocity.y > 0.0f) delta = 0.0f;
            if (k->liftVelocity.y > 0.0f) delta += Abs(3.5f*yawTurn);
            k->prevYaw = k->yaw;
            if (k->steerTurn > 0.0f) { k->yaw += delta; k->yawDelta = delta; }
            else { k->yaw -= delta; k->yawDelta = -delta; }
        }
    }
    if (k->liftVelocity.y > 0.0f) {
        k->liftVelocity.y += -1.15f;
        if (k->liftVelocity.y < 0.0f) k->liftVelocity.y = 0.0f;
        k->fallVelocity.y = 0.0f;
    } else {
        if (wheelsOff != 4) k->jumping = 0;
        if (k->jumping == 1 && k->supportPoint.y >= k->orientation.m[3][1]) k->jumping = 0;
    }
    if (wheelsOff != 0 && k->liftVelocity.y <= 0.0f) {
        k->fallVelocity.y += -1.16f;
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
        Vec3c displacement(dxOut, dyOut, dzOut);
        ApplyDisplacement(k, displacement, 1e+01f+k->coinBonus);
        Add(k->pos, k->positionOffset);
        Add(k->pos, (Vec3 &)k->movementOffset);
    }
    Copy(k->previousVelocity, k->velocity);
    Scale(k->previousVelocity, k->config->carryOver);
    if (k->airborne == 0) {
        Vec3c velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = 0.0f;
        Car_Vec3Normalize(&desired);
        float angle = Car_Vec3CrossInPlace(&velocity, &desired);
        angle = Saturate_Double(angle, -1.0f, 1.0f);
        angle = (float)(57.29577951308232*(float)asin(angle));
        angle = Saturate_Double(angle, -k->config->yawLimit, k->config->yawLimit);
        float yawCorrection = angle;
        if (Abs(angle) > k->config->yawThreshold) {
            k->yawThresholdExceeded = 1;
            if (k->jumpBoost == 1 || k->field2fd == 1) {
                float basis = angle;
                basis *= k->config->yawBoostBasis;
                yawCorrection -= 0.5f * angle;
                yawCorrection *= yawTurn * k->config->yawBoostGain;
                k->yaw -= basis + yawCorrection;
            } else {
                float offset = k->config->yawOffset;
                float gain = k->config->yawGain;
                float turnMagnitude = Abs(turn);
                yawCorrection *= YawScale(gain, offset, turnMagnitude);
                k->yaw -= yawCorrection;
            }
        } else if (0.0f == k->steerTurn) {
            yawCorrection *= k->config->yawStraightGain;
            k->yaw += yawCorrection;
        }
    }
    {
    Vec3c scaled(k->velocity.x, k->velocity.y, k->velocity.z);
    Scale(scaled, 1.0f / 60.0f);
    if (active == 1) { k->brake = 4.0f*(1.0f-grip); k->accelScale = 1.0f; }
    else { k->brake = 0.0f; k->accelScale = 3.0f; }
    {
        Vec3c velocity = k->velocity;
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        forward.y = 0.0f;
        Car_Vec3Normalize(&forward);
        float speed = Car_Vec3Length(&k->velocity);
        float factor = Saturate_Double(ScaleOffset(1.0f + Dot(velocity, forward), 0.5f, 0.3f), 0.5f, 1.0f);
        SpeedCurve_UpdateSpeedCap((SpeedCurve *)&k->speedClass, (float)(3.6*(speed*factor)));
    }
    }
    k->currentSpeed = ((KartMovement *)k)->CalcSpeedWithCoinBonus(0);
    {
        Vec3c forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        float sign = Dot(k->velocity, forward) > 0.0f ? 1.0f : -1.0f;
        float invX = 1.0f/k->config->wheelRadius;
        float invY = 1.0f/k->config->driveWheelRadius;
        k->wheelSpin += sign*(0.016666668f*(invX*Car_Vec3Length(&k->velocity)));
        float rotation = k->speedScale*(invY*(k->reverse == 0 ? k->driveSpeed : -k->driveSpeed));
        float minimum = invY*Car_Vec3Length(&k->velocity);
        if (Abs(rotation) < Abs(minimum)) rotation = minimum;
        if (active == 1) k->driveWheelSpin += 0.016666668f*rotation;
    }
    KartMovement_ApplyYaw(k);
    k->hit = 0; k->frontHit = 0; k->rearHit = 0;
    KartMovement_CollisionUpdate((KartCollisionState *)k);
    KartMovement_UpdateGroundContact(k);
    Clear(k->impulse);
    KartMovement_UpdateSuspension((KartMovement *)k);
    ((KartMovement *)k)->OrientFromCorners();
    unsigned char collision = k->hit;
    k->hit = 0;
    KartMovement_CollisionUpdate((KartCollisionState *)k);
    k->hit = collision;
    for (int i = 0; i < 16; ++i) ((float *)&k->previous)[i] = ((float *)&k->orientation)[i];
    float offset = 0.0f;
    offset *= 0.25f;
    k->previous.m[3][1] = k->previous.m[3][1] - offset;
    /* The support point follows the car over the ground plane through it. */
    {
        Vec3c delta(k->pos.x, k->pos.y, k->pos.z);
        Sub(delta, k->supportPoint);
        float height = -ProjectionDot(&delta, &k->supportNormal);
        Vec3c projected(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
        ProjectScale(projected, height);
        ProjectAdd(projected, k->pos);
        Copy(k->supportPoint, projected);
    }
    float lift = Car_Vec3Length(&k->liftVelocity);
    if (lift > 0.0f) {
        Vec3c normal(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
        Scale(normal, 0.1f * lift);
        Add(k->supportPoint, normal);
        float height;
        if (Terrain_GetGroundHeight(&k->supportPoint, &height, 0, 0) == 1 && height > k->supportPoint.y) {
            k->supportPoint.y = height;
        }
    }
    for (int i = 0; i < 16; ++i) ((float *)&k->matrixD8)[i] = ((float *)&k->orientation)[i];
    Clear(k->positionOffset);
}

/* ---- car object setup, vector/matrix helpers, speed curves ---- */
/* Car object / speed curve code, .text 0x8019E1A8..0x8019F5BC.
 * The exception tables are shared across this span. */

extern "C" {
#include "game/MemoryManager_Alloc.h"
}

KartMovement::~KartMovement() {}

extern "C" {
#include "game/clGame.h"
/* g_suspParams, 0.0f/96D4 and 1e+01f are declared above. */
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

static inline int IsSpecialMovementMode() { return g_gameMode == GAMEMODE_VS ? 1 : 0; }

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
    Identity(&orientation);
    Matrix44 rotation;
    Identity(&rotation);
    float radians = (float)(0.017453292519943295 * yaw);
    float c = (float)cos(radians);
    float sn = (float)sin(radians);
    rotation.m[0][0] = c; rotation.m[2][0] = sn;
    rotation.m[2][2] = c; rotation.m[0][2] = -sn;
    MatrixMultiply(&rotation, &rotation, &orientation);
    orientation = rotation;
    for (int i = 0; i < 16; i++) ((float *)&previous)[i] = ((float *)&orientation)[i];
    Identity(&matrixD8);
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
    Identity(&matrix204);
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
    field2c0 = 1; terrainL = 1; terrainR = 1;
    maxFallSpeed = 35.0f; speedScale = 1.0f; yawThresholdExceeded = 0;
    coinBonus = 0.0f; spdScale = 1.0f; mueScale = 1.0f;
    jumpBoost = 0; field2fd = 0; atTargetSpeed = 0;
    boostSpeed = 0.0f; boostAccel = 0.0f; boostGrip = 0.0f;
    gripScale = 1.0f; scale = 1.0f;
    positionOffset.Set(0.0f, 0.0f, 0.0f);
    GroundHeight ground;
    if (KartMovement_ProbeGround(&pos, &ground.value, 0, 0) == 1) {
        pos.y = ground.value; prev.y = ground.value;
    }
    wallDamping = 0.7f; reverseSteer = 0;
}

