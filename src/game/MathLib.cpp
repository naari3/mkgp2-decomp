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
#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"
#include "game/MathInline.h"

#include "game/MathLib.h"
#include "game/types/math_fns.h"
#include "game/LUT_Trig.h"
#include "game/Rand.h"

#include <dolphin/mtx.h>

/* MathLib.cpp's private row-major Mtx44 helpers (the unit was two TUs,
 * 0x800D3278 and 0x800D4174, that both used them). */

static inline void MathLib_Mtx44Identity(float m[4][4])
{
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}

static inline void MathLib_Mtx44Mul(float out[4][4], float a[4][4], float b[4][4])
{
    float tmp[4][4];
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            tmp[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
    out[0][0] = tmp[0][0]; out[0][1] = tmp[0][1]; out[0][2] = tmp[0][2]; out[0][3] = tmp[0][3];
    out[1][0] = tmp[1][0]; out[1][1] = tmp[1][1]; out[1][2] = tmp[1][2]; out[1][3] = tmp[1][3];
    out[2][0] = tmp[2][0]; out[2][1] = tmp[2][1]; out[2][2] = tmp[2][2]; out[2][3] = tmp[2][3];
    out[3][0] = tmp[3][0]; out[3][1] = tmp[3][1]; out[3][2] = tmp[3][2]; out[3][3] = tmp[3][3];
}

static inline void MathLib_Mtx44Translate(float dst[4][4], float src[4][4], Vec t)
{
    float tr[4][4];
    MathLib_Mtx44Identity(tr);
    tr[3][0] = t.x;
    tr[3][1] = t.y;
    tr[3][2] = t.z;
    MathLib_Mtx44Mul(dst, src, tr);
}

static inline void MathLib_Mtx44Xform(Vec *out, float m[4][4], Vec v)
{
    out->x = m[3][0] + (v.z * m[2][0] + (v.x * m[0][0] + v.y * m[1][0]));
    out->y = m[3][1] + (v.z * m[2][1] + (v.x * m[0][1] + v.y * m[1][1]));
    out->z = m[3][2] + (v.z * m[2][2] + (v.x * m[0][2] + v.y * m[1][2]));
}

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

static float Vec3_Length(const Vec *v) {
    return PSVECMag(v);
}

static float Angle_Abs(float a) {
    return a < 0.0f ? -a : a;
}

/* The three rotation matrices. The sines and cosines go in this order. */

static void MathLib_FillX(float rotation[4][4], float angle) {
    float cosine, sine;
    Matrix4_Identity(rotation);
    cosine = LUTTrig_CosRad(angle);
    sine = LUTTrig_SinRad(angle);
    rotation[1][1] = cosine;
    rotation[2][1] = -sine;
    rotation[1][2] = sine;
    rotation[2][2] = cosine;
}

static void MathLib_FillY(float rotation[4][4], float angle) {
    float cosine, sine;
    Matrix4_Identity(rotation);
    cosine = LUTTrig_CosRad(angle);
    sine = LUTTrig_SinRad(angle);
    rotation[2][2] = cosine;
    rotation[2][0] = sine;
    rotation[0][2] = -sine;
    rotation[0][0] = cosine;
}

static void MathLib_FillZ(float rotation[4][4], float angle) {
    float cosine, sine;
    Matrix4_Identity(rotation);
    cosine = LUTTrig_CosRad(angle);
    sine = LUTTrig_SinRad(angle);
    rotation[0][0] = cosine;
    rotation[0][1] = sine;
    rotation[1][0] = -sine;
    rotation[1][1] = cosine;
}

/* The source matrix is not const: GC/2.6 gives a pointer to const its own alias set and schedules the loads differently. */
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

static float Lerp1(float a, float b, float t) {
    return a * t + b * (1.0f - t);
}

/* Uniform random float in [0, max). */

float Rand_RangeFloatMax(float max) {
    return max * ((float)Rand15() / 32767.0f);
}

/* Uniform random float in [min, max). */

float Rand_RangeFloat(float min, float max) {
    return (max - min) * ((float)Rand15() / 32767.0f) + min;
}

int Rand_RangeIntMax(int max) {
    int value = ((max + 1) * Rand15()) / 32767;

    if (max < value) {
        value = max;
    }
    return value;
}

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

/* Vec2_RotateZ / Vec2_RotateY / Vec2_RotateX (0x800D6188..0x800D6338, 0x90 each).
 *
 * Rotate a Vec about one axis using the 16-bit binary-angle LUT helpers
 * (LUTTrig_SinRad / LUTTrig_CosRad, LUT_Trig.cpp). Each fn rotates the two
 * off-axis components and passes the on-axis component through.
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

/* Needs a GC/2.5+ compiler (2.5, 2.6 and 2.7 all match; 2.7 chosen) plus
 * a pointer-to-const parameter (its own alias set under 2.5+): only that
 * pairing sinks the prologue stores below the vector loads. GC/1.3.2 keeps
 * them at the top. */

float Vec3_ToPitch(const Vec *v) {
    return atan2f(-v->y, Vec3_HorizontalMagnitude(v));
}

/* Same compiler setup as Vec3_ToYawPitch: GC/2.7; the const source lets the
 * loads schedule ahead of the LR save. */

float Vec3_ToYaw(const Vec *v) {
    return atan2f(v->x, v->z);
}

void Vec3_ToYawPitch(const Vec *v, float *outPitch, float *outYaw) {
    float horizontal = Vec3_HorizontalMagnitude(v);
    float up = -v->y;

    *outYaw = Vec3_ToYaw(v);
    *outPitch = atan2f(up, horizontal);
}

void Vec3_Normalize_SafeXZY(Vec *dst, Vec *src) {
    float mag = PSVECMag(src);

    if (0.0001f < mag) {
        dst->x = src->x / mag;
        dst->y = src->y / mag;
        dst->z = src->z / mag;
    } else {
        Vec3_Set(dst, 0.0f, 0.0f, 1.0f);
    }
}

void Vec3_Lerp(Vec *out, Vec first, Vec second, float t) {
    float x = Lerp1(first.x, second.x, t);
    float y = Lerp1(first.y, second.y, t);
    float z = Lerp1(first.z, second.z, t);
    Vec3_Set(out, x, y, z);
}

void Matrix4_Copy(float dst[4][4], float src[4][4]) {
    int i;
    for (i = 0; i < 16; ++i) {
        dst[0][i] = src[0][i];
    }
}

/* Mtx44 and Vec leaf operations. */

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
    int row;
    int column;

    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            result[row][column] = left[row][0] * right[0][column] + right[1][column] * left[row][1] +
                                  right[2][column] * left[row][2] + right[3][column] * left[row][3];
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

/* Mtx44_Inverse_GaussJordan: 4x4 matrix inverse by Gauss-Jordan elimination
 * with partial pivoting (same algorithm as the SDK's C_MTX44Inverse, but
 * dst-first and without a return value). Leaves dst partially reduced if src
 * is singular. */
void Mtx44_Inverse_GaussJordan(Mtx44 inv, Mtx44 src) {
    Mtx44 gjm;
    int i;
    int j;
    int k;
    float w;

    PSMTX44Copy(src, gjm);
    PSMTX44Identity(inv);
    for (i = 0; i < 4; i++) {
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
        w = 1.0f / gjm[i][i];
        for (j = 0; j < 4; j++) {
            gjm[i][j] *= w;
            inv[i][j] *= w;
        }
        for (k = 0; k < 4; k++) {
            if (k == i) {
                continue;
            }
            w = gjm[k][i];
            for (j = 0; j < 4; j++) {
                gjm[k][j] -= gjm[i][j] * w;
                inv[k][j] -= inv[i][j] * w;
            }
        }
    }
}

void Mtx44_Lerp(float out[4][4], float a[4][4], float b[4][4], float t) {
    float s = 1.0f - t;
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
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
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    MathLib_Mtx44Xform(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
}

float Mtx44_GetYawOfPosZ(float m[4][4]) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    MathLib_Mtx44Xform(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(dir.x, dir.z);
}

float Mtx44_GetPitchOfNegX_Lean(float m[4][4]) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    dir.x = -1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    MathLib_Mtx44Xform(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    return atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
}

void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw) {
    Vec pos;
    Vec dir;

    Mtx44_GetTranslation_ColMajor(&pos, m);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    MathLib_Mtx44Xform(&dir, m, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &pos);
    Vec3_ToYawPitch(&dir, pitch, yaw);
}

/* The length src gives the unit z axis, translation taken out. */
float Mtx44_GetZAxisScale(float src[4][4]) {
    float m[4][4];
    Vec v;

    Mtx44_CopyInline(m, src);
    v.x = m[3][0];
    v.y = m[3][1];
    v.z = m[3][2];
    Vec3_Scale(-1.0f, &v, &v);
    MathLib_Mtx44Translate(m, m, v);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    MathLib_Mtx44Xform(&v, m, v);
    return PSVECMag(&v);
}

void Mtx_Copy(Mtx dst, const Mtx src) {
    PSMTXCopy(src, dst);
}

void Mtx_Lerp(float out[3][4], float a[3][4], float b[3][4], float t) {
    float s = 1.0f - t;
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            out[i][j] = t * a[i][j] + s * b[i][j];
        }
    }
}

void Mtx44_GetTranslation_RowMajor(Vec *out, float m[3][4]) {
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

float Mtx44_GetPitchOfPosZ_Padded(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetPitchOfPosZ(m);
}

float Mtx44_GetYawOfPosZ_Padded(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetYawOfPosZ(m);
}

float Mtx44_GetPitchOfNegX(float src[3][4]) {
    float m[4][4];

    Mtx_TransposeToMtx44(m, src);
    return Mtx44_GetPitchOfNegX_Lean(m);
}

float FAbs_FloatAsDouble(float x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* angle wrapped to (-pi, pi] (by whole turns). */
float Angle_Wrap(float angle) {
    while (angle > 3.141592f) {
        angle -= 6.283184f;
    }
    while (angle <= -3.141592f) {
        angle += 6.283184f;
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
    float y = v.y;
    float x = v.x;
    float z = v.z;
    out->x = m[3][0] + (z * m[2][0] + (x * m[0][0] + y * m[1][0]));
    out->y = m[3][1] + (z * m[2][1] + (x * m[0][1] + y * m[1][1]));
    out->z = m[3][2] + (z * m[2][2] + (x * m[0][2] + y * m[1][2]));
}

float Vec3_DistanceSqrt(const Vec *a, const Vec *b) {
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

    if (Angle_Abs(diff) < step) {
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

    if (Angle_Abs(diff) < step) {
        return target;
    }
    if (0.0f < diff) {
        cur += step;
    } else {
        cur += step;
    }
    return Angle_Wrap(cur);
}

void Vec3_OrthoProjectThenScaleByLen(Vec *out, Vec dir, Vec normal) {
    float len = Vec3_Length(&dir);
    Vec r;
    Vec neg;

    Vec3_Scale(-1.0f, &neg, &dir);
    Vec3_ScaleByDot(&r, &normal, normal, neg);
    Vec3_Subtract_DestFirst(&r, &r, &neg);
    Vec3_NormalizeInline(&r, r);
    Vec3_Scale(len, &r, &r);
    *out = r;
}

/* The two 3x4 / 4x4 transposes, the first functions in .text (were units of
 * their own, Mtx_TransposeToMtx44.c and DbgScene_CopyMatrix3x4Transpose.c). */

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
