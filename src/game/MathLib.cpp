/* The game's math library, 0x800D2C28..0x800D6568: random numbers, Vec3 and
 * Vec2 operations, Matrix4 / Mtx44 builders and conversions, angle helpers.
 *
 * The unit is built `-inline deferred`, which generates the functions last
 * definition first: the file starts with the leaf operations (Rand_*,
 * Vec3_*, Matrix4_Copy, Matrix4_Identity, Matrix4_Multiply) and ends with
 * the functions that use them, the reverse of the .text order. That is what
 * lets the Matrix4_PreMultiply* functions and the Mtx44 builders call
 * Matrix4_Identity and Matrix4_Multiply and have the compiler inline them;
 * in .text order those calls stayed calls and each user carried a hand copy
 * (docs/thread_tips.md, "MathLib"). The inline helpers that are left are
 * gathered in front of the functions. */
#include "game/DegToRad.h"
#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"
#include "game/MathInline.h"

#include "game/MathLib.h"
#include "game/types/math_fns.h"
#include "game/LUT_Trig.h"
#include "game/Rand.h"

#include <dolphin/mtx.h>

static void Vec3_NormalizeInline(Vec *out, Vec v) {
    float mag = PSVECMag(&v);
    if (0.0001f < mag) {
        out->x = v.x / mag;
        out->y = v.y / mag;
        out->z = v.z / mag;
    } else {
        Vec3_Set(out, 0.0f, 0.0f, 1.0f);
    }
}

static void Vec3_ScaleByDot(Vec *out, const Vec *n, Vec a, Vec b) {
    Vec3_Scale(2.0f, out, n);
    PSVECScale(out, out, a.z * b.z + (a.x * b.x + a.y * b.y));
}

/* The three rotation matrices. The sines and cosines go in this order. */

static void MathLib_FillX(float rotation[4][4], float angle) {
    Matrix4_Identity(rotation);
    float cosine = LUTTrig_CosRad(angle);
    float sine = LUTTrig_SinRad(angle);
    rotation[1][1] = cosine;
    rotation[2][1] = -sine;
    rotation[1][2] = sine;
    rotation[2][2] = cosine;
}

static void MathLib_FillY(float rotation[4][4], float angle) {
    Matrix4_Identity(rotation);
    float cosine = LUTTrig_CosRad(angle);
    float sine = LUTTrig_SinRad(angle);
    rotation[2][2] = cosine;
    rotation[2][0] = sine;
    rotation[0][2] = -sine;
    rotation[0][0] = cosine;
}

static void MathLib_FillZ(float rotation[4][4], float angle) {
    Matrix4_Identity(rotation);
    float cosine = LUTTrig_CosRad(angle);
    float sine = LUTTrig_SinRad(angle);
    rotation[0][0] = cosine;
    rotation[0][1] = sine;
    rotation[1][0] = -sine;
    rotation[1][1] = cosine;
}

/* The source matrix is not const: GC/2.6 gives a pointer to const its own
 * alias set and schedules the loads differently. */
static void Mtx44_CopyInline(float out[4][4], float in[4][4]) {
    out[0][0] = in[0][0];
    out[0][1] = in[0][1];
    out[0][2] = in[0][2];
    out[0][3] = in[0][3];
    out[1][0] = in[1][0];
    out[1][1] = in[1][1];
    out[1][2] = in[1][2];
    out[1][3] = in[1][3];
    out[2][0] = in[2][0];
    out[2][1] = in[2][1];
    out[2][2] = in[2][2];
    out[2][3] = in[2][3];
    out[3][0] = in[3][0];
    out[3][1] = in[3][1];
    out[3][2] = in[3][2];
    out[3][3] = in[3][3];
}

static void Swap(float &a, float &b) {
    float t = a;
    a = b;
    b = t;
}

/* Note the order: t = 1 gives a and t = 0 gives b. The Vec3, Mtx44 and Mtx
 * lerps below weigh their arguments the same way. */
static float Lerp1(float a, float b, float t) {
    return a * t + b * (1.0f - t);
}

/* Uniform random float in [0, max]: Rand15 / 32767 can reach 1. */
float Rand_RangeFloatMax(float max) {
    return max * ((float)Rand15() / 32767.0f);
}

/* Uniform random float in [min, max] (see Rand_RangeFloatMax). */
float Rand_RangeFloat(float min, float max) {
    return (max - min) * ((float)Rand15() / 32767.0f) + min;
}

/* Random int in [0, max]; Rand15 = 32767 would give max + 1, clamped. */
int Rand_RangeIntMax(int max) {
    int value = ((max + 1) * Rand15()) / 32767;

    if (max < value) {
        value = max;
    }
    return value;
}

/* Random int in [min, max], clamped the same way. */
int Rand_RangeInt(int min, int max) {
    int value = min + ((max - min + 1) * Rand15()) / 32767;
    if (max < value) {
        value = max;
    }
    return value;
}

void Vec3_Copy(Vec *dst, const Vec *src) {
    Vec3_Set(dst, src->x, src->y, src->z);
}

void Vec3_Set(Vec *dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b) {
    PSVECAdd(a, b, dst);
}

void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b) {
    PSVECSubtract(a, b, dst);
}

/* Vec2_RotateX, _RotateY and _RotateZ rotate a Vec about one axis with the
 * table sine and cosine (LUTTrig_SinRad / LUTTrig_CosRad, LUT_Trig.cpp):
 * the two other components turn, the one on the axis is copied.
 *
 * Load-bearing idioms for the fp scratch register assignment
 * (target: passthrough=f0, t=b*c temp=f2, b=f3, a=f4, fmadds result=f1):
 * (1) `in` is a pointer to const: the unit is GC/2.6, where such a parameter
 *     has its own alias set (docs/regalloc_patterns.md section 130), so
 *     in->x/in->y are not reloaded after the first out-> store;
 * (2) passthrough component read directly (`out->z = in->z;` as last
 *     statement, no named local) -- its web then takes f0 ahead of the
 *     product temps; a named local instead lands it in f4;
 * (3) rotated results computed into named locals (rx/ry) stored before the
 *     passthrough -- naming them merges the result web with the b*c fmuls
 *     temp so the temp takes f2 before b/a (direct expression stores give
 *     t=f3/b=f2 swap instead).
 */
void Vec2_RotateX(Vec *out, const Vec *in, float angle) {
    float c = LUTTrig_CosRad(angle);
    float s = LUTTrig_SinRad(angle);
    float ry = in->y * c - in->z * s;
    float rz = in->y * s + in->z * c;
    out->y = ry;
    out->z = rz;
    out->x = in->x;
}

void Vec2_RotateY(Vec *out, const Vec *in, float angle) {
    float c = LUTTrig_CosRad(angle);
    float s = LUTTrig_SinRad(angle);
    float rz = in->z * c - in->x * s;
    float rx = in->z * s + in->x * c;
    out->z = rz;
    out->x = rx;
    out->y = in->y;
}

void Vec2_RotateZ(Vec *out, const Vec *in, float angle) {
    float c = LUTTrig_CosRad(angle);
    float s = LUTTrig_SinRad(angle);
    float rx = in->x * c - in->y * s;
    float ry = in->x * s + in->y * c;
    out->x = rx;
    out->y = ry;
    out->z = in->z;
}

void Vec3_Scale(float scale, Vec *dst, const Vec *src) {
    PSVECScale(src, dst, scale);
}

void Vec3_ScaleXZ(Vec *dst, const Vec *src, float scale) {
    dst->x = src->x * scale;
    dst->y = src->y;
    dst->z = src->z * scale;
}

float Vec3_Magnitude(const Vec *vec) {
    return PSVECMag(vec);
}

float Vec3_HorizontalMagnitude(const Vec *v) {
    return sqrtf(v->x * v->x + v->z * v->z);
}

/* Vec3_ToPitch and Vec3_ToYaw take a pointer to const: in GC/2.6 it has its
 * own alias set, which lets the vector loads move above the prologue stores
 * and the LR save (GC/1.3.2 would keep the stores first). */
float Vec3_ToPitch(const Vec *v) {
    return atan2f(-v->y, Vec3_HorizontalMagnitude(v));
}

float Vec3_ToYaw(const Vec *v) {
    return atan2f(v->x, v->z);
}

void Vec3_ToYawPitch(const Vec *v, float *outPitch, float *outYaw) {
    float horizontal = Vec3_HorizontalMagnitude(v);
    float up = -v->y;

    *outYaw = Vec3_ToYaw(v);
    *outPitch = atan2f(up, horizontal);
}

/* src as a unit vector, or +Z when it is (nearly) zero. */
void Vec3_NormalizeOrForward(Vec *dst, Vec *src) {
    float mag = PSVECMag(src);

    if (0.0001f < mag) {
        dst->x = src->x / mag;
        dst->y = src->y / mag;
        dst->z = src->z / mag;
    } else {
        Vec3_Set(dst, 0.0f, 0.0f, 1.0f);
    }
}

/* first x t + second x (1 - t), per component (Lerp1). */
void Vec3_Lerp(Vec *out, Vec first, Vec second, float t) {
    float x = Lerp1(first.x, second.x, t);
    float y = Lerp1(first.y, second.y, t);
    float z = Lerp1(first.z, second.z, t);
    Vec3_Set(out, x, y, z);
}

/* The matrix leaf operations; the builders below inline them. */
void Matrix4_Copy(float dst[4][4], float src[4][4]) {
    for (int i = 0; i < 16; ++i) {
        dst[0][i] = src[0][i];
    }
}

void Matrix4_Identity(Mtx44 matrix) {
    matrix[0][0] = 1.0f;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0f;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = 1.0f;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}

/* Compute into a separate matrix so either input may alias the output. */
void Matrix4_Multiply(Mtx44 out, Mtx44 left, Mtx44 right) {
    Mtx44 result;

    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            result[row][column] = left[row][0] * right[0][column] + left[row][1] * right[1][column] +
                                  left[row][2] * right[2][column] + left[row][3] * right[3][column];
        }
    }
    /* not Matrix4_Copy: Mtx44_FromEulerXYZTrans, which inlines this four
     * times, shows the elements copied one by one */
    out[0][0] = result[0][0];
    out[0][1] = result[0][1];
    out[0][2] = result[0][2];
    out[0][3] = result[0][3];
    out[1][0] = result[1][0];
    out[1][1] = result[1][1];
    out[1][2] = result[1][2];
    out[1][3] = result[1][3];
    out[2][0] = result[2][0];
    out[2][1] = result[2][1];
    out[2][2] = result[2][2];
    out[2][3] = result[2][3];
    out[3][0] = result[3][0];
    out[3][1] = result[3][1];
    out[3][2] = result[3][2];
    out[3][3] = result[3][3];
}

void Matrix4_PreMultiplyRotX(float angle, Mtx44 destination, Mtx44 source) {
    Mtx44 rotation;

    MathLib_FillX(rotation, angle);
    Matrix4_Multiply(destination, source, rotation);
}

void Matrix4_PreMultiplyRotY(float angle, Mtx44 destination, Mtx44 source) {
    Mtx44 rotation;

    MathLib_FillY(rotation, angle);
    Matrix4_Multiply(destination, source, rotation);
}

void Matrix4_PreMultiplyRotZ(float angle, Mtx44 destination, Mtx44 source) {
    Mtx44 rotation;

    MathLib_FillZ(rotation, angle);
    Matrix4_Multiply(destination, source, rotation);
}

void Matrix4_PreMultiplyTranslation(float x, float y, float z, Mtx44 destination, Mtx44 source) {
    Mtx44 translation;

    Matrix4_Identity(translation);
    translation[3][0] = x;
    translation[3][1] = y;
    translation[3][2] = z;
    Matrix4_Multiply(destination, source, translation);
}

void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t) {
    float tr[4][4];

    Matrix4_Identity(tr);
    tr[3][0] = t.x;
    tr[3][1] = t.y;
    tr[3][2] = t.z;
    Matrix4_Multiply(dst, src, tr);
}

/* dst = src with its columns 0, 1 and 2 scaled by sx, sy and sz. */
void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float sx, float sy, float sz) {
    dst[0][0] = sx * src[0][0];
    dst[1][0] = sx * src[1][0];
    dst[2][0] = sx * src[2][0];
    dst[3][0] = sx * src[3][0];
    dst[0][1] = sy * src[0][1];
    dst[1][1] = sy * src[1][1];
    dst[2][1] = sy * src[2][1];
    dst[3][1] = sy * src[3][1];
    dst[0][2] = sz * src[0][2];
    dst[1][2] = sz * src[1][2];
    dst[2][2] = sz * src[2][2];
    dst[3][2] = sz * src[3][2];
    dst[0][3] = src[0][3];
    dst[1][3] = src[1][3];
    dst[2][3] = src[2][3];
    dst[3][3] = src[3][3];
}

void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]) {
    Mtx44_Scale_PerAxis(dst, src, s, s, s);
}

/* 4x4 matrix inverse by Gauss-Jordan elimination with partial pivoting (same
 * algorithm as the SDK's C_MTX44Inverse, but dst-first and without a return
 * value). Leaves dst partially reduced if src is singular. */
void Mtx44_Inverse_GaussJordan(Mtx44 inv, Mtx44 src) {
    Mtx44 gjm;
    int k;

    PSMTX44Copy(src, gjm);
    PSMTX44Identity(inv);
    for (int i = 0; i < 4; i++) {
        float max = 0.0f;
        int swp = i;

        for (k = i; k < 4; k++) {
            float ftmp = fabsf(gjm[k][i]);
            if (ftmp > max) {
                max = ftmp;
                swp = k;
            }
        }
        if (0.0f == max) {
            return;
        }
        if (swp != i) {
            for (k = 0; k < 4; k++) {
                Swap(gjm[i][k], gjm[swp][k]);
                Swap(inv[i][k], inv[swp][k]);
            }
        }
        float w = 1.0f / gjm[i][i];
        for (int j = 0; j < 4; j++) {
            gjm[i][j] *= w;
            inv[i][j] *= w;
        }
        for (k = 0; k < 4; k++) {
            if (k == i) {
                continue;
            }
            w = gjm[k][i];
            for (int j = 0; j < 4; j++) {
                gjm[k][j] -= gjm[i][j] * w;
                inv[k][j] -= inv[i][j] * w;
            }
        }
    }
}

/* a x t + b x (1 - t), element by element. */
void Mtx44_Lerp(float out[4][4], float a[4][4], float b[4][4], float t) {
    float s = 1.0f - t;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            out[i][j] = t * a[i][j] + s * b[i][j];
        }
    }
}

void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]) {
    out->x = m[3][0];
    out->y = m[3][1];
    out->z = m[3][2];
}

float Mtx44_GetPitchOfPosZ(float m[4][4]) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Mtx44_TransformVec3(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
}

float Mtx44_GetYawOfPosZ(float m[4][4]) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Mtx44_TransformVec3(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(dir.x, dir.z);
}

float Mtx44_GetPitchOfNegX(float m[4][4]) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    Vec3_Set(&dir, -1.0f, 0.0f, 0.0f);
    Mtx44_TransformVec3(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
}

void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Mtx44_TransformVec3(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    Vec3_ToYawPitch(&dir, pitch, yaw);
}

/* The length src gives the unit z axis, translation taken out. */
float Mtx44_GetZAxisScale(float src[4][4]) {
    float m[4][4];
    Vec v;

    Mtx44_CopyInline(m, src);
    Vec3_Set(&v, m[3][0], m[3][1], m[3][2]);
    Vec3_Scale(-1.0f, &v, &v);
    Mtx44_Translate(m, m, v);
    Vec3_Set(&v, 0.0f, 0.0f, 1.0f);
    Mtx44_TransformVec3(&v, m, v);
    return PSVECMag(&v);
}

void Mtx_Copy(Mtx dst, const Mtx src) {
    PSMTXCopy(src, dst);
}

/* a x t + b x (1 - t), element by element. */
void Mtx_Lerp(float out[3][4], float a[3][4], float b[3][4], float t) {
    float s = 1.0f - t;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            out[i][j] = t * a[i][j] + s * b[i][j];
        }
    }
}

void Mtx44_GetTranslation_RowMajor(Vec *out, float m[3][4]) {
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

float Mtx_GetPitchOfPosZ(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetPitchOfPosZ(m);
}

float Mtx_GetYawOfPosZ(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetYawOfPosZ(m);
}

float Mtx_GetPitchOfNegX(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetPitchOfNegX(m);
}

float Math_FAbs(float x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* angle wrapped to (-pi, pi] (by whole turns). */
float Angle_Wrap(float angle) {
    while (angle > DEG_TO_RAD(180.0f)) {
        angle -= DEG_TO_RAD(360.0f);
    }
    while (angle <= DEG_TO_RAD(-180.0f)) {
        angle += DEG_TO_RAD(360.0f);
    }
    return angle;
}

void Mtx44_FromEulerXYZTrans(float dst[4][4], Vec translation, Vec angles) {
    Matrix4_Identity(dst);
    Matrix4_PreMultiplyRotX(angles.x, dst, dst);
    Matrix4_PreMultiplyRotY(angles.y, dst, dst);
    Matrix4_PreMultiplyRotZ(angles.z, dst, dst);
    Mtx44_Translate(dst, dst, translation);
}

void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v) {
    out->x = v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0];
    out->y = v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1];
    out->z = v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2];
}

float Vec3_Distance(const Vec *a, const Vec *b) {
    return sqrtf(PSVECSquareDistance(a, b));
}

float Vec3_HorizontalDistance(const Vec *a, const Vec *b) {
    Vec d;
    Vec3_Subtract_DestFirst(&d, a, b);
    return sqrtf(d.x * d.x + d.z * d.z);
}

float Vec3_PitchTo(const Vec *from, const Vec *to) {
    Vec d;
    Vec3_Subtract_DestFirst(&d, to, from);
    return atan2f(-d.y, sqrtf(d.x * d.x + d.z * d.z));
}

float Vec3_HorizontalYawTo(const Vec *from, const Vec *to) {
    Vec d;
    Vec3_Subtract_DestFirst(&d, to, from);
    return atan2f(d.x, d.z);
}

/* cur turned by step towards target the short way round, or target once
 * within step; wrapped to (-pi, pi]. */
float AngleStepTowards_Shortest(float cur, float target, float step) {
    float diff = Angle_Wrap(target - cur);

    if (Math_FAbs(diff) < step) {
        return target;
    }
    if (0.0f < diff) {
        cur += step;
    } else {
        cur -= step;
    }
    return Angle_Wrap(cur);
}

/* cur turned forwards (increasing) by step, whichever side target is on, or
 * target once within step; wrapped to (-pi, pi]. */
float AngleStepForward_OrSnap(float cur, float target, float step) {
    float diff = Angle_Wrap(target - cur);

    if (Math_FAbs(diff) < step) {
        return target;
    }
    if (0.0f < diff) {
        cur += step;
    } else {
        cur += step;
    }
    return Angle_Wrap(cur);
}

/* dir reflected off the plane with unit normal `normal` (dir - 2 n (n.dir)),
 * at dir's length: a bounce. */
void Vec3_ReflectKeepLength(Vec *out, Vec dir, Vec normal) {
    float len = Vec3_Magnitude(&dir);
    Vec r;
    Vec neg;

    Vec3_Scale(-1.0f, &neg, &dir);
    Vec3_ScaleByDot(&r, &normal, normal, neg);
    Vec3_Subtract_DestFirst(&r, &r, &neg);
    Vec3_NormalizeInline(&r, r);
    Vec3_Scale(len, &r, &r);
    *out = r;
}

/* The two 3x4 / 4x4 transposes, the first functions of this unit's .text. */

void Mtx_TransposeToMtx44(float dst[4][4], float src[3][4]) {
    PSMTX44Identity(dst);
    dst[0][0] = src[0][0];
    dst[0][1] = src[1][0];
    dst[0][2] = src[2][0];
    dst[1][0] = src[0][1];
    dst[1][1] = src[1][1];
    dst[1][2] = src[2][1];
    dst[2][0] = src[0][2];
    dst[2][1] = src[1][2];
    dst[2][2] = src[2][2];
    dst[3][0] = src[0][3];
    dst[3][1] = src[1][3];
    dst[3][2] = src[2][3];
}

/* The 3x4 transpose of src's top three columns (the inverse of
 * Mtx_TransposeToMtx44). */
void Mtx_TransposeFromMtx44(float dst[3][4], float src[4][4]) {
    dst[0][0] = src[0][0];
    dst[1][0] = src[0][1];
    dst[2][0] = src[0][2];
    dst[0][1] = src[1][0];
    dst[1][1] = src[1][1];
    dst[2][1] = src[1][2];
    dst[0][2] = src[2][0];
    dst[1][2] = src[2][1];
    dst[2][2] = src[2][2];
    dst[0][3] = src[3][0];
    dst[1][3] = src[3][1];
    dst[2][3] = src[3][2];
}
