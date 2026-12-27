/* Kart movement: speed tables, orientation, collision response, ground
 * contact and the physics step, then the car object. One translation unit:
 * the functions share one float literal pool (tools/float_pool_bounds.py).
 * The vector, matrix and speed curve functions behind this file in the image
 * are inline functions of types/Vec3c.h, kartmove/KartMatrix.h and
 * kartmove/SpeedCurve.h: PhysicsStep is too long to expand them, so the
 * compiler generates one copy of each behind it. */
#include "game/KartMovement.h"
#include "game/GameIds.h"
#include "game/types/SuspParam.h"
#include "game/Terrain.h"
extern "C" {
float Saturate_Double(float, float, float);
double cos(double);
double sin(double);
}
#include "game/kartmove/KartMatrix.h"
#include "game/kartmove/SpeedCurve.h"
#include "game/kartmove/GroundHeight.h"

#define KART_SPEED_ROOT(x) do { \
    volatile float y; \
    if ((x) > 0.0f) { \
        double g = __frsqrte(x); \
        g = 0.5 * g * (3.0 - (x) * (g * g)); \
        g = 0.5 * g * (3.0 - (x) * (g * g)); \
        g = 0.5 * g * (3.0 - (x) * (g * g)); \
        y = (float)((x) * g); \
        (x) = y; \
    } \
} while (0)

/* A file setting: loops are unrolled up to this many instructions. Without
 * it KartMovement's constructor's inlined matrix product is unrolled two columns at a
 * time instead of four; the other functions come out the same. Any value
 * from 68 to 90 gives this object, below that five functions change and
 * above it UpdateSuspension does. */
#pragma ppc_unroll_instructions_limit 80

/* The two suspension parameter sets. */
SuspParam g_suspParams[2] = {
    { 2.0f, 1.0f, 0.4f, 0.3f, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2.0f, 1.0f, 0.4f, 0.3f, { 0, 0, 0, 0, 0, 0, 0, 0 } }
};

/* ---- KartMovement::CalcMaxSpeed ---- */
extern "C" {
#include "game/types/SpeedTable.h"

extern double __fabs(double);

static inline float LookupSpeed(KartMovement *k) {
    int i;
    float s = 0.0f;
    for (i = 0; i < k->speedCurve.speedTable[k->speedCurve.speedClass].count; i++) {
        const SpeedTable *t = &k->speedCurve.speedTable[k->speedCurve.speedClass];
        if ((float)__fabs(t->pts[i].key - t->maxProgress) < 1.0f) {
            s = k->speedCurve.speedTable[k->speedCurve.speedClass].pts[i].speed;
            break;
        }
    }
    if (k->speedCurve.clamp == 1 && s >= 55.555557f) {
        s = 55.555557f;
    }
    return s;
}

/* The reverse switch: the steering flag and the movement flag together
 * (was its own unit, KartMovement_SetReverse.c, right before this file). */
void KartMovement::SetReverse(int v) {
    reverseSteer = v;
    speedCurve.reverse = reverseSteer;
}

float KartMovement::CalcMaxSpeed(int) {
    return 3.6f * LookupSpeed(this);
}
} /* extern "C" */

#include "game/types/Vec3c.h"
/* ---- KartMovement::CalcCurrentSpeed ---- */
extern "C" {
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

/* ---- KartMovement::RotateByYaw ---- */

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

void KartMovement::RotateByYaw(float angle) {
    Matrix44 transform;
    this->yaw += angle;
    Identity(&transform);
    RotateYaw(&transform, angle);
    TransformVector(&this->velocity, &transform);
    TransformVector(&this->impulse, &transform);
    Multiply(&this->orientation, &transform);
    Multiply(&this->matrixD8, &transform);
}

/* ---- KartMovement::SetPosition ---- */
extern "C" {
/*
 * KartMovement::SetPosition @ 0x8019A4A0 (size 0x40).
 *
 * Teleports a kart to (pos.x, pos.y, pos.z).
 *
 *   orientation.m[3] <- pos   (always)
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
 *   - The first store (`self->orientation.m[3][0] = x;`) is interleaved
 *     between `y = pos->y;` and `z = pos->z;` so that CW emits
 *     `lfs x; clrlwi; lfs y; cmplwi; stfs x; lfs z; ...` which is the
 *     target schedule. Loading all three before any store produces
 *     a different (matching-failing) interleave.
 */

typedef unsigned char u8;

void KartMovement::SetPosition(Vec *pos, u8 flag) {
    float z, y, x;

    x = pos->x;
    y = pos->y;
    orientation.m[3][0] = x;
    z = pos->z;
    orientation.m[3][1] = y;
    orientation.m[3][2] = z;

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

static inline void SetV3(Vec *d, float x, float y, float z) {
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
        ((float *)this->orientation.m)[i] = m[i];
    }
    SetV3(&this->posXYZ, m[12], m[13], m[14]);
    Vec3c dir(this->orientation.m[2][0], 0.0f, this->orientation.m[2][2]);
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
    float tx = this->orientation.m[3][0];
    float ty = this->orientation.m[3][1];
    float tz = this->orientation.m[3][2];
    for (i = 0; i < 16; i++) {
        ((float *)this->orientation.m)[i] = m[i];
    }
    this->orientation.m[3][0] = tx;
    this->orientation.m[3][1] = ty;
    this->orientation.m[3][2] = tz;
    Vec3c dir(this->orientation.m[2][0], 0.0f, this->orientation.m[2][2]);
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

/* ---- KartMovement::GetWheelDrop ---- */
extern "C" {

float KartMovement::GetWheelDrop(int i) {
    const KartParamSet *r = config;
    float v = wheelCompression[i];
    float d = v - r->driveWheelRadius;
    if (i < 2) {
        d = v - r->wheelRadius;
    }
    return d;
}

/* ---- KartMovement::SetTravelProgress ---- */

void KartMovement::SetTravelProgress(float p) {
    if (p > speedCurve.speedTable[speedCurve.speedClass].maxProgress) {
        p = speedCurve.speedTable[speedCurve.speedClass].maxProgress;
    }
    speedCurve.progress = p;
}
} /* extern "C" */

/* ---- KartMovement::TryJump ---- */
extern "C" {
#include "game/types/Vec.h"

static inline void RemoveComponent(Vec *v, Vec *n) {
    float d = v->x * n->x + v->y * n->y + v->z * n->z;
    v->x -= n->x * d;
    v->y -= n->y * d;
    v->z -= n->z * d;
}

unsigned char KartMovement::TryJump(float f) {
    int n;
    float zero;

    n = 0;
    if (wheelGrounded[0] == 1) {
        n++;
    }
    if (wheelGrounded[1] == 1) {
        n++;
    }
    if (wheelGrounded[2] == 1) {
        n++;
    }
    if (wheelGrounded[3] == 1) {
        n++;
    }
    if (n <= 1 || liftVelocity.y > (zero = 0.0f)) {
        return 0;
    }
    liftVelocity.y = 12.5f * (1.0f - orientation.m[1][1]) + 12.5f * f;
    SetV3(&supportNormal, orientation.m[1][0], orientation.m[1][1], orientation.m[1][2]);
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

/* ---- KartMovement::PitchUpAndLift ---- */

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

void KartMovement::PitchUpAndLift(float, float, float) {
    Matrix44 rotation;
    MovementQuat q;
    Identity(&rotation);
    SetAxisAngle(&q, this->orientation.m[0], 1.0f);
    QuatMatrix(&rotation, &q);
    Vec position;
    position.x = this->orientation.m[3][0];
    position.y = 50.0f + this->orientation.m[3][1];
    position.z = this->orientation.m[3][2];
    this->orientation.m[3][0] = 0.0f;
    this->orientation.m[3][1] = 0.0f;
    this->orientation.m[3][2] = 0.0f;
    Multiply(&this->orientation, &rotation);
    this->orientation.m[3][0] = position.x;
    this->orientation.m[3][1] = position.y;
    this->orientation.m[3][2] = position.z;
}

/* ---- KartMovement::AddHorizontalImpulse ---- */
extern "C" {

static inline void ForceSet(Vec &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
static inline void ForceAdd(Vec &v, const Vec &b) { v.x += b.x; v.y += b.y; v.z += b.z; }
static inline void ForceScale(Vec &v, float s) { v.x *= s; v.y *= s; v.z *= s; }
static inline float ForceLength(const Vec &v) {
    return MathInline_sqrtf(v.z * v.z + (v.x * v.x + v.y * v.y));
}
static inline void ForceNormalize(Vec &v) {
    float len = ForceLength(v);
    if (len <= 0.0f) {
        v.x = v.y = v.z = 0.0f;
    } else {
        ForceScale(v, 1.0f / len);
    }
}
static inline float ForceDot(const Vec *const a, const Vec *const b) {
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;
    return z + (x + y);
}
/* Adds a thousandth of the component along `n`, horizontally. `n` is itself
 * const: a plain pointer or a reference gives other registers. */
static inline void ForceAddAlong(Vec &v, const Vec *const n, float dot) {
    v.x += 0.001f * (n->x * dot);
    v.z += 0.001f * (n->z * dot);
}

void KartMovement::AddHorizontalImpulse(const Vec *input) {
    Vec v;
    ForceSet(v, input->x, input->y, input->z);
    v.y = 0.0f;
    if (ForceLength(v) <= 0.0f) return;
    Vec n;
    ForceSet(n, this->orientation.m[0][0], 0.0f, this->orientation.m[0][2]);
    ForceNormalize(n);
    ForceAddAlong(v, &n, ForceDot(&n, &v));
    ForceAdd(this->impulse, v);
    float len = ForceLength(this->impulse);
    if (len > 1000.0f) {
        ForceScale(this->impulse, 1000.0f / len);
    }
}
} /* extern "C" */

/* ---- KartMovement::CollisionUpdate ---- */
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
static inline void SetJumpNormal(Vec &n, float x, float y, float z) {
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
    void Transform(const Vec& v, Vec3c& out) const {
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
    static void MultiplyKart(const CollisionMatrix& b, KartMovement *kart, float (&out)[16]) {
        const char *base;
        const float *column;
        float *output = out;
        const float *right = b.m;
        int n = 0;
        int i=0;
        base = reinterpret_cast<const char *>(kart);
        for (;i<4;i++) {
            const float *row = reinterpret_cast<const float *>(base + offsetof(KartMovement, orientation));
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
        for (int i = 0; i < 16; ++i) kart->orientation.v[i] = out[i];
    }
};
static inline float PlainDot(const Vec3c& a, const Vec3c& b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x + y);
}
static inline void RemoveNormal(Vec& v, const Vec& n) {
    float dot = v.z*n.z + (v.x*n.x + v.y*n.y);
    v.x -= n.x*dot; v.y -= n.y*dot; v.z -= n.z*dot;
}

void KartMovement::CollisionUpdate() {
    Vec3c previous(this->prevPos.x, this->prevPos.y, this->prevPos.z);
    Vec point, normal;
    Vec3c *cp;
    int retries = 0;
    if (Terrain_RaycastWall(&previous, &this->posXYZ, &point, &normal) == 1) {
        this->posXYZ.x = point.x;
        this->posXYZ.z = point.z;
    }
    Vec3c forward(this->orientation.v[8], this->orientation.v[9], this->orientation.v[10]);
    Normalize(forward);
    Vec3c up(this->orientation.v[4], this->orientation.v[5], this->orientation.v[6]);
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
            for (int j = 0; j < 16; ++j) transform.m[j] = this->orientation.v[j];
            transform.Scale(this->scale);
            const Vec* local = &this->config->box[corner];
            transform.Transform(*local, *cp);
            if (Terrain_RaycastWall(&this->posXYZ, cp, &hitPoint, &hitNormal) != 1) continue;
            this->wallPoint.x = hitPoint.x; this->wallPoint.y = hitPoint.y; this->wallPoint.z = hitPoint.z;
            hitPoint.x -= cp->x; hitPoint.y -= cp->y; hitPoint.z -= cp->z;
            hitPoint.y = 0.0f;
            this->posXYZ.x += hitPoint.x; this->posXYZ.y += hitPoint.y; this->posXYZ.z += hitPoint.z;
            this->orientation.v[12] = this->posXYZ.x; this->orientation.v[14] = this->posXYZ.z;
            if (corner < 2) {
                Saturate_Double(PlainDot(forward, hitNormal), 0.5f, 1.0f);
                float yawChange = 1.5f * this->steerTurn;
                float c, s;
                double angle = 0.017453292519943295 * yawChange;
                this->yaw += yawChange;
                CollisionMatrix identity, rotation;
                float kartProduct[16];
                const float *rotationRow=rotation.m;
                identity.Identity(); rotation.Identity();
                c = (float)cos((float)angle);
                s = (float)sin((float)angle);
                rotation.m[0] = c; rotation.m[8] = s; rotation.m[10] = c; rotation.m[2] = -s;
                rotation.MultiplyRows(identity,rotationRow);
                identity = rotation;
                CollisionMatrix::MultiplyKart(identity,this,kartProduct);
                this->orientation.v[12] = this->posXYZ.x; this->orientation.v[13] = this->posXYZ.y; this->orientation.v[14] = this->posXYZ.z;
                float vx = this->velocity.x, vy = this->velocity.y, vz = this->velocity.z;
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
                this->velocity.x = identity.m[12] + (vz*identity.m[8] + (identity.m[0]*vx + vy*identity.m[4]));
                this->velocity.y = identity.m[13] + (vz*identity.m[9] + (identity.m[1]*vx + vy*identity.m[5]));
                this->velocity.z = identity.m[14] + (vz*identity.m[10] + (vx*identity.m[2] + vy*identity.m[6]));
                float groundHeight;
                if (Terrain_GetGroundHeightWithPenetration(&contact, &groundHeight, 0, 0, 1.0f) == 1) {
                    float height = groundHeight - cp->y;
                    if (height > 5.0f && height < 15.0f && this->currentSpeed > 100.0f) {
                        float speed = 0.7f*this->speedCurve.progress;
                        float maxSpeed = this->speedCurve.speedTable[this->speedCurve.speedClass].maxProgress;
                        if (speed > maxSpeed) speed = maxSpeed;
                        this->speedCurve.progress = speed;
                        int count = 0;
                        if (this->wheelGrounded[0] == 1) count = 1;
                        if (this->wheelGrounded[1] == 1) ++count;
                        if (this->wheelGrounded[2] == 1) ++count;
                        if (this->wheelGrounded[3] == 1) ++count;
                        if (count > 1 && !(this->liftVelocity.y > 0.0f)) {
                            this->liftVelocity.y = 12.5f * (1.0f-this->orientation.v[5]) + 18.75f;
                            SetJumpNormal(this->supportNormal,this->orientation.v[4],this->orientation.v[5],this->orientation.v[6]);
                            RemoveNormal(this->velocity, this->supportNormal);
                            this->fallVelocity.z = this->fallVelocity.y = this->fallVelocity.x = 0.0f;
                            this->supportPoint = this->posXYZ;
                            this->jumping = 1;
                        }
                    }
                }
                this->frontHit = 1;
                const Vec *const hit = &hitNormal;
                Vec3c n(hit->x, hit->y, hit->z);
                if (this->hitTimer == 0) {
                    float damping=this->wallDamping;
                    this->velocity.x *= damping; this->velocity.y *= damping; this->velocity.z *= damping;
                    this->velocity.x += hitNormal.x; this->velocity.y += hitNormal.y; this->velocity.z += hitNormal.z;
                }
                n.x *= 0.35f; n.y *= 0.35f; n.z *= 0.35f;
                float dot = this->velocity.z*n.z + (this->velocity.x*n.x + this->velocity.y*n.y);
                this->velocity.x -= n.x*dot; this->velocity.y -= n.y*dot; this->velocity.z -= n.z*dot;
                this->hitTimer = 15;
                if (this->speedCurve.progress > 2000.0f) {
                    float speed = 0.99f*this->speedCurve.progress;
                    float maxSpeed = this->speedCurve.speedTable[this->speedCurve.speedClass].maxProgress;
                    if (speed > maxSpeed) speed = maxSpeed;
                    this->speedCurve.progress = speed;
                }
            } else {
                this->rearHit = 1;
            }
            this->hit = 1;
            collided = 1;
            ++retries;
            this->movementOffset.z = this->movementOffset.y = this->movementOffset.x = 0.0f;
            break;
        }
    } while (collided && retries < 16);
}

/* ---- KartMovement::OrientFromCorners ---- */
/* 0x8019BF80: rebuild the kart's orientation matrix from its four ground
 * contact corners. */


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
    this->orientation.m[0][0] = axes[0].x;
    this->orientation.m[0][1] = axes[0].y;
    this->orientation.m[0][2] = axes[0].z;
    this->orientation.m[1][0] = axes[1].x;
    this->orientation.m[1][1] = axes[1].y;
    this->orientation.m[1][2] = axes[1].z;
    this->orientation.m[2][0] = axes[2].x;
    this->orientation.m[2][1] = axes[2].y;
    this->orientation.m[2][2] = axes[2].z;
    this->orientation.m[3][1] = h;
    Mtx34_Orthonormalize(&this->orientation.m[0][0]);
}

/* Ground query with the usual depth. An ordinary function that its callers
 * expand; the linker drops its own copy, which leaves 10.0f in front of
 * KartMovement::UpdateSuspension's 0.1f in the pool. */
unsigned char KartMovement_ProbeGround(Vec *pos, float *height, Vec *normal, unsigned int *terrain) {
    return Terrain_GetGroundHeightWithPenetration(pos, height, normal, terrain, 10.0f);
}
/* ---- KartMovement::UpdateSuspension ---- */
extern "C" {

void KartMovement::UpdateSuspension() {
    int i;
    if (this->orientation.m[1][1] < 0.0f) {
        return;
    }
    for (i = 0; i < 4; i++) {
        float v = this->wheelCompression[i];
        if (this->wheelGrounded[i] == 1) {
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
            this->wheelCompression[i] = v;
            this->elems[i].y += v;
        }
    }
}
} /* extern "C" */

/* ---- KartMovement::UpdateGroundContact ---- */

extern SuspParam g_suspParams[2];
extern "C" {
#include "game/Terrain_FlagsToTypeId.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
}

static inline void TransformCorner(Vec *dst, Matrix44 *m, Vec *v) {
    float z, y, x;
    x = v->x; y = v->y; z = v->z;
    dst->x = m->m[3][0] + (z*m->m[2][0] + (m->m[0][0]*x + y*m->m[1][0]));
    dst->y = m->m[3][1] + (z*m->m[2][1] + (m->m[0][1]*x + y*m->m[1][1]));
    dst->z = m->m[3][2] + (z*m->m[2][2] + (x*m->m[0][2] + y*m->m[1][2]));
}

static inline void Clear0(Vec &v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
void KartMovement::UpdateGroundContact() {
    Vec3c up;
    Vec normal;
    unsigned int terrain;
    float height;
    unsigned char contact = 0;
    float lift;
    float uy, ux, uz;
    Clear0(this->groundNormal);
    lift = 0.0f;
    uy = this->orientation.m[1][1]; uz = this->orientation.m[1][2]; ux = this->orientation.m[1][0];
    up.x = ux; up.y = uy; up.z = uz;
    unsigned char inverted;
    if (up.y < 0.0f) inverted = 1;
    else inverted = 0;
    if (KartMovement_ProbeGround(&this->posXYZ, &height, &normal, &terrain) == 1) {
        this->terrainL = terrain;
        this->terrainR = terrain;
        if (this->airborne == 0) {
            float traction = Terrain_GetTractionFactor(this->terrainR);
            float tractionB = Terrain_GetTractionFactor(this->terrainL);
            tractionB = tractionB + traction;
            traction = 0.5f * tractionB;
            float slip = Terrain_GetSlipFactor(this->terrainR);
            float slipB = Terrain_GetSlipFactor(this->terrainL);
            slipB = slipB + slip;
            this->mueScale = 0.5f * slipB;
            if (this->spdScale > traction) {
                this->velocity.x *= 0.7f;
                this->velocity.y *= 0.7f;
                this->velocity.z *= 0.7f;
            }
            this->spdScale = traction;
        }
    } else DebugPrintf("fall out 1\n");
    for (int i = 0; i < 4; i++) {
        float h, compression;
        Vec n;
        Vec *corner = &this->elems[i];
        this->wheelGrounded[i] = 1;
        TransformCorner(corner, &this->orientation, (Vec *)&this->config->box[i]);
        h = 0.0f;
        if (Terrain_GetGroundHeightWithPenetration(corner, &h, &n, 0, 20.0f) == 1) {
            if (!inverted) {
                compression = corner->y - h;
                if (compression >= 0.0f) {
                    if (compression > g_suspParams[i >> 1].limit) {
                        compression = g_suspParams[i >> 1].limit;
                        this->wheelGrounded[i] = 0;
                        h = corner->y;
                    } else {
                        contact = 1;
                        if (n.y > 0.0f) {
                            this->groundNormal.x += n.x;
                            this->groundNormal.y += n.y;
                            this->groundNormal.z += n.z;
                        }
                    }
                } else { compression = 0.0f; contact = 1; }
            } else {
                compression = g_suspParams[i >> 1].limit;
                float clearance = -10.0f * LUTTrig_SinRad(1.5707964f * up.y);
                float d = corner->y - h;
                if (d < clearance) {
                    float delta = clearance - d;
                    if (lift < delta) lift = delta;
                    h = corner->y;
                    this->wheelGrounded[i] = 1;
                } else { this->wheelGrounded[i] = 0; h = corner->y; }
            }
        } else {
            DebugPrintf("fall out 2\n");
            h = this->elems[i].y;
            compression = this->wheelCompression[i];
        }
        this->elems[i].y = h;
        this->wheelCompression[i] = compression;
    }
    for (int j = 0; j < 4; j++) this->elems[j].y += lift;
    if (contact == 1) {
        this->fallVelocity.y += 1.0f;
        if (this->fallVelocity.y > 0.0f) this->fallVelocity.y = 0.0f;
    }
    float len = this->groundNormal.z*this->groundNormal.z + (this->groundNormal.x*this->groundNormal.x + this->groundNormal.y*this->groundNormal.y);
    KART_SPEED_ROOT(len);
    if (len > 0.0f) {
        len = this->groundNormal.z*this->groundNormal.z + (this->groundNormal.x*this->groundNormal.x + this->groundNormal.y*this->groundNormal.y);
        KART_SPEED_ROOT(len);
        if (len <= 0.0f) {
            this->groundNormal.z = 0.0f; this->groundNormal.y = 0.0f; this->groundNormal.x = 0.0f;
        } else {
            float scale = 1.0f / len;
            this->groundNormal.x *= scale; this->groundNormal.y *= scale; this->groundNormal.z *= scale;
        }
    } else {
        float x, y, z;
        z = this->orientation.m[1][2]; y = this->orientation.m[1][1]; x = this->orientation.m[1][0];
        this->groundNormal.x = x; this->groundNormal.y = y; this->groundNormal.z = z;
    }
}

/* ---- KartMovement::ApplyYaw ---- */

static inline double QuatX(const MovementQuat *q) { return q->x; }
static inline double QuatY(const MovementQuat *q) { return q->y; }
static inline double QuatZ(const MovementQuat *q) { return q->z; }
static inline double QuatW(const MovementQuat *q) { return q->w; }

static inline void QSet(MovementQuat *q, float x, float y, float z, float w) { q->x = x; q->y = y; q->z = z; q->w = w; }
extern "C" void Mtx34_Orthonormalize(float *);

/* The rotation is written out here: as an inline function it is over the
 * default size limit (inline_max_size 512). `z = qz = ...` keeps the three
 * products in order z, y, x. */
void KartMovement::ApplyYaw() {
    float dz = this->orientation.m[2][2];
    float dx = this->orientation.m[2][0];
    Vec3c direction(dx, 0.0f, dz);
    Car_Vec3Normalize(&direction);
    float c = LUTTrig_CosRad((float)(0.017453292519943295 * this->yaw));
    Vec3c target(LUTTrig_SinRad((float)(0.017453292519943295 * this->yaw)), 0.0f, c);
    MovementQuat q;
    float qx, qy, qz;
    float wz, wy, wx, yz, xz, xy, zz, yy, xx;
    float angle, x, y, z, w;
    float sw, scale, half;
    Car_Vec3CrossInPlace(&target, &direction);
    angle = target.x + target.y + target.z;
    if (0.0f != angle) {
        half = 0.5f * angle;
        scale = LUTTrig_SinRad(half) / angle;
        sw = LUTTrig_CosRad(half);
        z = qz = target.z*scale;
        y = qy = target.y*scale;
        x = qx = target.x*scale;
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
        Multiply(&this->orientation, &rotation);
        for (int i = 12; i > 0; i--) {}
        Mtx34_Orthonormalize(&this->orientation.m[0][0]);
    }
    this->orientation.m[3][0] = this->posXYZ.x;
    this->orientation.m[3][1] = this->posXYZ.y;
    this->orientation.m[3][2] = this->posXYZ.z;
}

/* ---- KartMovement::SyncPrevMatrices ---- */
extern "C" {

void KartMovement::SyncPrevMatrices() {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            matrixD8.m[i][j] = orientation.m[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            previous.m[i][j] = orientation.m[i][j];
        }
    }
}
} /* extern "C" */

/* ---- KartMovement::PhysicsStep ---- */

extern "C" {
/* SDK and C library prototypes; see the note above */
double asin(double);
void SpeedCurve_UpdateSpeedCap(struct SpeedCurve *, float);
}

static inline float ScaleOffset(float value, float scale, float offset) {
    return value * scale + offset;
}
static inline float YawScale(float gain, float offset, float turnMagnitude) {
    return gain * (offset + turnMagnitude);
}
static inline float MinimumResponse(KartMovement *k) {
    return k->config->minResponse * k->mueScale;
}
static inline void Scale(Vec &v, float s) { v.x *= s; v.y *= s; v.z *= s; }
static inline void Add(Vec &v, const Vec &b) { v.x += b.x; v.y += b.y; v.z += b.z; }
static inline void Sub(Vec &v, const Vec &b) { v.x -= b.x; v.y -= b.y; v.z -= b.z; }
static inline void Copy(Vec &v, const Vec &b) { v.x = b.x; v.y = b.y; v.z = b.z; }
static inline float Dot(const Vec &a, const Vec &b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x+y);
}
static inline float Abs(float v) { return __fabs(v); }
static inline void Clear(Vec &v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

static inline float SteeringMagnitude(float value) {
    double magnitude = __fabs(value);
    return (float)magnitude;
}

static inline int QuantizeSteering(float value) {
    return (int)(32.0f * value);
}

static inline void ProjectScale(Vec &v, float scale) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] *= scale;
}
static inline void ProjectAdd(Vec &v, const Vec &b) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] += (&b.x)[i];
}

static inline float ProjectionDot(const Vec *const a, const Vec *const b) {
    float x = a->x * b->x;
    float y = a->y * b->y;
    float z = a->z * b->z;
    return z + (x + y);
}

static inline void ApplyLift(KartMovement *k, float lift) {
    Vec3c normal(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
    Scale(normal, 0.1f * lift);
    Add(k->supportPoint, normal);
    float height;
    if (Terrain_GetGroundHeight(&k->supportPoint, &height, 0, 0) == 1 && height > k->supportPoint.y) {
        k->supportPoint.y = height;
    }
}

static inline void ApplyDisplacement(KartMovement *k, Vec &displacement, float scale) {
    k->prevPos.Set(k->posXYZ.x, k->posXYZ.y, k->posXYZ.z);
    Scale(displacement, scale);
    Add(k->posXYZ, displacement);
}

void KartMovement::PhysicsStep(float steering, float throttle, float brake, unsigned char active) {
    float force;
    float yawTurn;
    float turn;
    float grip = 1.0f;
    int wheelsOff = 0;
    Scale(this->movementOffset, this->movementOffset.decay);
    this->yawThresholdExceeded = 0;
    if (this->hitTimer > 0) --this->hitTimer;
    if (this->wheelGrounded[0] == 0) wheelsOff = 1;
    if (this->wheelGrounded[1] == 0) ++wheelsOff;
    if (this->wheelGrounded[2] == 0) ++wheelsOff;
    if (this->wheelGrounded[3] == 0) ++wheelsOff;
    if (wheelsOff == 4) this->airborne = 1;
    else {
        if (this->airborne == 1) this->landed = 1;
        else this->landed = 0;
        this->airborne = 0;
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
    this->steerTurn = yawTurn;
    if (this->reverseSteer == 1) this->steerTurn = -this->steerTurn;
    Scale(this->impulse, 0.025f);
    if (wheelsOff != 4 && this->liftVelocity.y <= 0.0f) {
        Vec3c velocity = this->velocity;
        Car_Vec3Normalize(&velocity);
        Vec3c forward(this->orientation.m[2][0], this->orientation.m[2][1], this->orientation.m[2][2]);
        Car_Vec3Normalize(&forward);
        float blend = 0.5f * (1.0f + Dot(velocity, forward));
        Scale(this->velocity, blend * this->config->keepAhead + (1.0f-blend)*this->config->keepSideways);
    }
    this->prevYaw = this->yaw;
    Matrix44 matrix;
    /* fakematch (cast): this and the three other Matrix44 copies below go
     * float by float through casts.
     * natural: matrix = this->orientation; (12-27, lane 2: the struct copy
     * changes this function, 18/32 against 19/32) */
    for (int i = 0; i < 16; ++i) ((float *)&matrix)[i] = ((float *)&this->orientation)[i];
    Car_Mtx44PreRotateY(&matrix, (float)(0.017453292519943295 * (1.2f * this->steerTurn)));
    matrix.m[3][0] = 0.0f; matrix.m[3][1] = 0.0f; matrix.m[3][2] = 0.0f;
    this->heading.x = 0.0f; this->heading.y = 0.0f;
    this->heading.z = 1.0f;
    Car_Mtx44TransformPoint(&matrix, &this->heading, &this->heading);
    this->speedCurve.throttle = 0.0f;
    if (brake > 0.0f) {
        grip = 1.0f - brake;
        if (throttle <= 0.0f) grip *= 0.5f;
    }
    if (throttle > 0.0f) this->speedCurve.throttle = throttle;
    Copy(this->desiredVelocity, this->heading);
    if (wheelsOff != 4 && this->liftVelocity.y <= 0.0f) {
        float speed = this->speedScale * (this->speedCurve.reverse == 0 ? this->speedCurve.driveSpeed : -this->speedCurve.driveSpeed);
        Scale(this->desiredVelocity, speed);
        float resistance = 0.02f * (1.0f-grip);
        float normal = this->groundNormal.z*this->desiredVelocity.z + (this->groundNormal.x*this->desiredVelocity.x + this->groundNormal.y*this->desiredVelocity.y);
        this->desiredVelocity.x -= this->groundNormal.x * normal;
        this->desiredVelocity.y -= this->groundNormal.y * normal;
        this->desiredVelocity.z -= this->groundNormal.z * normal;
        this->velocity.x -= this->velocity.x * resistance;
        this->velocity.y -= this->velocity.y * resistance;
        this->velocity.z -= this->velocity.z * resistance;
    } else Scale(this->desiredVelocity, Car_Vec3Length(&this->velocity));
    if (!active) Clear(this->desiredVelocity);
    Copy(this->velocityDelta, this->desiredVelocity);
    Scale(this->velocityDelta, this->spdScale);
    Sub(this->velocityDelta, this->velocity);
    if (wheelsOff != 4 && this->liftVelocity.y <= 0.0f) AddHorizontalImpulse(&this->velocityDelta);
    force = Car_Vec3Length(&this->velocityDelta);
    float previousSpeed = Car_Vec3Length(&this->previousVelocity);
    float drag = this->config->drag;
    float response = this->response;
    previousSpeed = drag * previousSpeed;
    force += response * previousSpeed;
    float targetSpeed = Car_Vec3Length(&this->desiredVelocity);
    if (Car_Vec3Length(&this->velocity) > targetSpeed) force *= 0.3f;
    float limit = this->gripScale * (this->gripLimit + this->boostGrip);
    float targetResponse, targetDamping;
    if (force > limit) {
        targetResponse = limit / force;
        targetResponse *= this->responseScale;
        Scale(this->previousVelocity, targetResponse);
        float lower = MinimumResponse(this);
        if (targetResponse <= lower) targetResponse = lower;
        targetDamping = this->config->slideDamping;
    } else {
        targetDamping = this->config->gripDamping;
        Scale(this->previousVelocity, 0.0f);
        targetResponse = 1.0f;
    }
    {
        Vec3c velocity(this->velocity.x, this->velocity.y, this->velocity.z);
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c desired(this->desiredVelocity.x, this->desiredVelocity.y, this->desiredVelocity.z);
        desired.y = 0.0f;
        Car_Vec3Normalize(&desired);
        float alignment = Dot(desired, velocity);
        if (alignment > 0.0f)
        {
            float correction = alignment*this->config->alignResponse;
            targetResponse = Saturate_Double(targetResponse + correction, MinimumResponse(this), 1.0f);
        }
        if (this->response > targetResponse) {
            this->response -= this->config->responseFall;
            if (this->response < targetResponse) this->response = targetResponse;
        } else {
            this->response += this->config->responseRise;
            if (this->response > targetResponse) this->response = targetResponse;
        }
        if (this->damping > targetDamping) {
            this->damping -= this->config->dampingStep;
            if (this->damping < targetDamping) this->damping = targetDamping;
        } else {
            this->damping += this->config->dampingStep;
            if (this->damping > targetDamping) this->damping = targetDamping;
        }
        Scale(this->velocityDelta, this->response);
        Add(this->velocity, this->velocityDelta);
    }
    if (wheelsOff != 4 && this->liftVelocity.y <= 0.0f) {
        float current = Car_Vec3Length(&this->velocity);
        float desiredSpeed = Car_Vec3Length(&this->desiredVelocity);
        this->atTargetSpeed = 1;
        if (current < desiredSpeed) this->atTargetSpeed = 0;
        if (this->jumpBoost == 1 && current < this->boostSpeed + (desiredSpeed+this->config->boostExtraSpeed)) {
            Vec3c velocity(this->velocity.x, this->velocity.y, this->velocity.z);
            Vec3c desired(this->desiredVelocity.x, this->desiredVelocity.y, this->desiredVelocity.z);
            {
                Vec3c extra(desired.x, desired.y, desired.z);
                Car_Vec3Normalize(&extra);
                Scale(extra, this->config->boostExtraSpeed + this->boostSpeed);
                Add(desired, extra);
                Scale(desired, 0.5f+this->boostAccel);
                Add(velocity, desired);
            }
            Car_Vec3Normalize(&velocity);
            Scale(velocity, 0.5f*(current/desiredSpeed));
            Add(this->velocity, velocity);
        }
    }
    brake = Saturate_Double(this->spdScale * LUTTrig_SinRad(1.5707964f*(this->currentSpeed/160.0f)+4.712389f)+1.0f, 0.3f, 1.0f);
    if (this->jumpBoost == 1 || this->unk2FD == 1) brake *= 0.9f*this->config->drag;
    else {
        Saturate_Double(0.3f+this->response, 0.0f, 1.0f);
        float response = this->response;
        float drag = this->config->drag;
        brake *= 0.82f * (1.0f - response) + 0.85f * (drag * response);
    }
    {
        Vec3c velocity(this->velocity.x, this->velocity.y, this->velocity.z);
        Scale(velocity, 1.0f / 60.0f);
        float angle = SteeringMagnitude(1.2f*this->steerTurn);
        float speed = Car_Vec3Length(&velocity);
        if (angle > 0.0f && speed > 0.0f) {
            float delta = (float)(57.29577951308232*(float)asin(speed/(brake/LUTTrig_SinRad((float)(0.017453292519943295*angle)))));
            if (this->airborne == 1 || this->liftVelocity.y > 0.0f) delta = 0.0f;
            if (this->liftVelocity.y > 0.0f) delta += Abs(3.5f*yawTurn);
            this->prevYaw = this->yaw;
            if (this->steerTurn > 0.0f) { this->yaw += delta; this->yawDelta = delta; }
            else { this->yaw -= delta; this->yawDelta = -delta; }
        }
    }
    if (this->liftVelocity.y > 0.0f) {
        this->liftVelocity.y += -1.15f;
        if (this->liftVelocity.y < 0.0f) this->liftVelocity.y = 0.0f;
        this->fallVelocity.y = 0.0f;
    } else {
        if (wheelsOff != 4) this->jumping = 0;
        if (this->jumping == 1 && this->supportPoint.y >= this->orientation.m[3][1]) this->jumping = 0;
    }
    if (wheelsOff != 0 && this->liftVelocity.y <= 0.0f) {
        this->fallVelocity.y += -1.16f;
        float magnitude = Abs(this->fallVelocity.y);
        if (magnitude > this->maxFallSpeed) this->fallVelocity.y *= this->maxFallSpeed / magnitude;
    }
    {
        float dx = this->velocity.x;
        float dz = this->velocity.z;
        float dy = this->liftVelocity.y+(this->velocity.y+this->fallVelocity.y);
        float dxOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dx + dx);
        float dzOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dz + dz);
        float dyOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dy + dy);
        Vec3c displacement(dxOut, dyOut, dzOut);
        ApplyDisplacement(this, displacement, 10.0f+this->coinBonus);
        Add(this->posXYZ, this->positionOffset);
        Add(this->posXYZ, this->movementOffset);
    }
    Copy(this->previousVelocity, this->velocity);
    Scale(this->previousVelocity, this->config->carryOver);
    if (this->airborne == 0) {
        Vec3c velocity(this->velocity.x, this->velocity.y, this->velocity.z);
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c desired(this->desiredVelocity.x, this->desiredVelocity.y, this->desiredVelocity.z);
        desired.y = 0.0f;
        Car_Vec3Normalize(&desired);
        float angle = Car_Vec3CrossInPlace(&velocity, &desired);
        angle = Saturate_Double(angle, -1.0f, 1.0f);
        angle = (float)(57.29577951308232*(float)asin(angle));
        angle = Saturate_Double(angle, -this->config->yawLimit, this->config->yawLimit);
        float yawCorrection = angle;
        if (Abs(angle) > this->config->yawThreshold) {
            this->yawThresholdExceeded = 1;
            if (this->jumpBoost == 1 || this->unk2FD == 1) {
                float basis = angle;
                basis *= this->config->yawBoostBasis;
                yawCorrection -= 0.5f * angle;
                yawCorrection *= yawTurn * this->config->yawBoostGain;
                this->yaw -= basis + yawCorrection;
            } else {
                float offset = this->config->yawOffset;
                float gain = this->config->yawGain;
                float turnMagnitude = Abs(turn);
                yawCorrection *= YawScale(gain, offset, turnMagnitude);
                this->yaw -= yawCorrection;
            }
        } else if (0.0f == this->steerTurn) {
            yawCorrection *= this->config->yawStraightGain;
            this->yaw += yawCorrection;
        }
    }
    {
    Vec3c scaled(this->velocity.x, this->velocity.y, this->velocity.z);
    Scale(scaled, 1.0f / 60.0f);
    if (active == 1) { this->speedCurve.brake = 4.0f*(1.0f-grip); this->speedCurve.accelScale = 1.0f; }
    else { this->speedCurve.brake = 0.0f; this->speedCurve.accelScale = 3.0f; }
    {
        Vec3c velocity = this->velocity;
        velocity.y = 0.0f;
        Car_Vec3Normalize(&velocity);
        Vec3c forward(this->orientation.m[2][0], this->orientation.m[2][1], this->orientation.m[2][2]);
        forward.y = 0.0f;
        Car_Vec3Normalize(&forward);
        float speed = Car_Vec3Length(&this->velocity);
        float factor = Saturate_Double(ScaleOffset(1.0f + Dot(velocity, forward), 0.5f, 0.3f), 0.5f, 1.0f);
        SpeedCurve_UpdateSpeedCap(&this->speedCurve, (float)(3.6*(speed*factor)));
    }
    }
    this->currentSpeed = CalcSpeedWithCoinBonus(0);
    {
        Vec3c forward(this->orientation.m[2][0], this->orientation.m[2][1], this->orientation.m[2][2]);
        float sign = Dot(this->velocity, forward) > 0.0f ? 1.0f : -1.0f;
        float invX = 1.0f/this->config->wheelRadius;
        float invY = 1.0f/this->config->driveWheelRadius;
        this->wheelSpin += sign*(0.016666668f*(invX*Car_Vec3Length(&this->velocity)));
        float rotation = this->speedScale*(invY*(this->speedCurve.reverse == 0 ? this->speedCurve.driveSpeed : -this->speedCurve.driveSpeed));
        float minimum = invY*Car_Vec3Length(&this->velocity);
        if (Abs(rotation) < Abs(minimum)) rotation = minimum;
        if (active == 1) this->driveWheelSpin += 0.016666668f*rotation;
    }
    ApplyYaw();
    this->hit = 0; this->frontHit = 0; this->rearHit = 0;
    CollisionUpdate();
    UpdateGroundContact();
    Clear(this->impulse);
    UpdateSuspension();
    OrientFromCorners();
    unsigned char collision = this->hit;
    this->hit = 0;
    CollisionUpdate();
    this->hit = collision;
    for (int i = 0; i < 16; ++i) ((float *)&this->previous)[i] = ((float *)&this->orientation)[i];
    float offset = 0.0f;
    offset *= 0.25f;
    this->previous.m[3][1] = this->previous.m[3][1] - offset;
    /* The support point follows the car over the ground plane through it. */
    {
        Vec3c delta(this->posXYZ.x, this->posXYZ.y, this->posXYZ.z);
        Sub(delta, this->supportPoint);
        float height = -ProjectionDot(&delta, &this->supportNormal);
        Vec3c projected(this->supportNormal.x, this->supportNormal.y, this->supportNormal.z);
        ProjectScale(projected, height);
        ProjectAdd(projected, this->posXYZ);
        Copy(this->supportPoint, projected);
    }
    float lift = Car_Vec3Length(&this->liftVelocity);
    if (lift > 0.0f) {
        Vec3c normal(this->supportNormal.x, this->supportNormal.y, this->supportNormal.z);
        Scale(normal, 0.1f * lift);
        Add(this->supportPoint, normal);
        float height;
        if (Terrain_GetGroundHeight(&this->supportPoint, &height, 0, 0) == 1 && height > this->supportPoint.y) {
            this->supportPoint.y = height;
        }
    }
    for (int i = 0; i < 16; ++i) ((float *)&this->matrixD8)[i] = ((float *)&this->orientation)[i];
    Clear(this->positionOffset);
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
/* g_suspParams, 0.0f/96D4 and 10.0f are declared above. */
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

inline SpeedCurve::SpeedCurve(const SpeedTable *table, int curveCount, bool clampSpeed) {
    clamp = clampSpeed;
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

KartMovement::KartMovement(int slot, const KartParamSet *params, KartAudioChannel *audio, float x, float z, float angle)
    : kartSlot(slot), config(params),
      speedCurve(config->speedCurves, config->numSpeedCurves, IsSpecialMovementMode()),
      movementOffset(1.5f, 0.95f)
{
    audioChannel = audio;
    gripLimit = config->gripLimit;
    responseScale = config->responseScale;
    posXYZ.Set(x, 0.0f, z);
    prevPos.Set(posXYZ.x, posXYZ.y, posXYZ.z);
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
    unk1EC.Set(0.0f, 0.0f, 0.0f);
    impulse.Set(0.0f, 0.0f, 0.0f);
    Identity(&matrix204);
    hit = 0; frontHit = 0; rearHit = 0; hitTimer = 0; unk24C = 1.0f; unk250 = 0.0f;
    unk1C0 = 0.0f; landed = 0;
    groundNormal.Set(0.0f, 1.0f, 0.0f);
    wheelGrounded[0] = 1; wheelCompression[0] = g_suspParams[0].target;
    wheelGrounded[1] = 1; wheelCompression[1] = g_suspParams[0].target;
    wheelGrounded[2] = 1; wheelCompression[2] = g_suspParams[1].target;
    wheelGrounded[3] = 1; wheelCompression[3] = g_suspParams[1].target;
    supportPoint.Set(0.0f, 0.0f, 0.0f);
    liftVelocity.Set(0.0f, 0.0f, 0.0f);
    jumping = 0; airborne = 0;
    unk2C0 = 1; terrainL = 1; terrainR = 1;
    maxFallSpeed = 35.0f; speedScale = 1.0f; yawThresholdExceeded = 0;
    coinBonus = 0.0f; spdScale = 1.0f; mueScale = 1.0f;
    jumpBoost = 0; unk2FD = 0; atTargetSpeed = 0;
    boostSpeed = 0.0f; boostAccel = 0.0f; boostGrip = 0.0f;
    gripScale = 1.0f; scale = 1.0f;
    positionOffset.Set(0.0f, 0.0f, 0.0f);
    GroundHeight ground;
    if (KartMovement_ProbeGround(&posXYZ, &ground.value, 0, 0) == 1) {
        posXYZ.y = ground.value; prevPos.y = ground.value;
    }
    wallDamping = 0.7f; reverseSteer = 0;
}

