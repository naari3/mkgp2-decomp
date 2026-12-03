#include "game/MathInline.h"
#include "game/C7Mtx44Inline.h"
#include "game/types/Vec3.h"

/* ---- Vec3_OrthoProjectThenScaleByLen.c ---- */

extern float Vec3_Magnitude(const Vec3f *v);
extern void PSVECScale(const Vec3f *src, Vec3f *dst, float scale);
extern void Vec3_Subtract(const Vec3f *a, const Vec3f *b, Vec3f *out);

static inline float Vec3_DotInline(Vec3f a, Vec3f b)
{
    return a.z * b.z + (a.x * b.x + a.y * b.y);
}

static inline void Vec3_NormalizeInline(Vec3f *out, Vec3f v)
{
    float mag = Vec3_Magnitude(&v);
    if (0.0001f < mag) {
        out->x = v.x / mag;
        out->y = v.y / mag;
        out->z = v.z / mag;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 1.0f;
    }
}

static inline void Vec3_ScaleByDot(Vec3f *out, const Vec3f *n, Vec3f a, Vec3f b)
{
    PSVECScale(n, out, 2.0f);
    PSVECScale(out, out, a.z * b.z + (a.x * b.x + a.y * b.y));
}

static inline float Vec3_Length(const Vec3f *v)
{
    return Vec3_Magnitude(v);
}

void Vec3_OrthoProjectThenScaleByLen(Vec3f *out, const Vec3f *dir, const Vec3f *normal)
{
    float len = Vec3_Length(dir);
    Vec3f r;
    Vec3f neg;

    PSVECScale(dir, &neg, (-1.0f));
    Vec3_ScaleByDot(&r, normal, *normal, neg);
    Vec3_Subtract(&r, &neg, &r);
    Vec3_NormalizeInline(&r, r);
    PSVECScale(&r, &r, len);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

/* ---- AngleStepForward_OrSnap.c ---- */
static inline float Angle_Wrap(float a)
{
    while (a > 3.1415920f) {
        a -= 6.2831840f;
    }
    while (a <= -3.1415920f) {
        a += 6.2831840f;
    }
    return a;
}

static inline float Angle_Abs(float a)
{
    return a < 0.0f ? -a : a;
}

float AngleStepForward_OrSnap(float cur, float target, float step)
{
    float diff = Angle_Wrap(target - cur);

    if (Angle_Abs(diff) < step) {
        return target;
    }
    if (0.0f < diff) {
        cur = cur + step;
    } else {
        cur = cur + step;
    }
    return Angle_Wrap(cur);
}

float AngleStepTowards_Shortest(float cur, float target, float step)
{
    float diff = Angle_Wrap(target - cur);

    if (Angle_Abs(diff) < step) {
        return target;
    }
    if (0.0f < diff) {
        cur = cur + step;
    } else {
        cur = cur - step;
    }
    return Angle_Wrap(cur);
}

/* ---- Vec3_HorizontalYawTo.c ---- */

extern double atan2(double, double);

float Vec3_HorizontalYawTo(const Vec3f *from, const Vec3f *to)
{
    Vec3f d;
    Vec3_Subtract(to, from, &d);
    return atan2(d.x, d.z);
}

/* ---- Vec3_PitchTo.c ---- */

float Vec3_PitchTo(const Vec3f *from, const Vec3f *to)
{
    Vec3f d;
    Vec3_Subtract(to, from, &d);
    return atan2(-d.y, MathInline_sqrtf(d.x * d.x + d.z * d.z));
}

/* ---- Vec3_HorizontalDistance.c ---- */

float Vec3_HorizontalDistance(const Vec3f *a, const Vec3f *b)
{
    Vec3f d;
    Vec3_Subtract(a, b, &d);
    return MathInline_sqrtf(d.x * d.x + d.z * d.z);
}

/* ---- Vec3_DistanceSqrt.c ---- */

extern float PSVECSquareDistance(const Vec3f *a, const Vec3f *b);

float Vec3_DistanceSqrt(const Vec3f *a, const Vec3f *b)
{
    return MathInline_sqrtf(PSVECSquareDistance(a, b));
}

/* ---- Mtx44_TransformVec3.c ---- */

void Mtx44_TransformVec3(Vec3f *out, float m[4][4], const Vec3f *v)
{
    float y = v->y;
    float x = v->x;
    float z = v->z;
    out->x = m[3][0] + (z * m[2][0] + (x * m[0][0] + y * m[1][0]));
    out->y = m[3][1] + (z * m[2][1] + (x * m[0][1] + y * m[1][1]));
    out->z = m[3][2] + (z * m[2][2] + (x * m[0][2] + y * m[1][2]));
}

/* ---- Mtx44_FromEulerXYZTrans.c ---- */
/* Native reconstruction of the target X/Y/Z composition and translation.
 * Keep the LUT assignments in target order; these follow Matrix4RotXY/Z. */

static inline void Mtx44IdentityLocal(float m[4][4])
{
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}

static inline void Mtx44MulLocal(float out[4][4], float a[4][4], float b[4][4])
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

extern float LUT_Sine(float angle);
extern float LUT_Cosine(float angle);

static inline void C7_FillX(float rotation[4][4], float angle)
{
    float sine, cosine;
    Mtx44IdentityLocal(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    rotation[1][1] = sine;
    rotation[2][1] = -cosine;
    rotation[1][2] = cosine;
    rotation[2][2] = sine;
}

static inline void C7_FillY(float rotation[4][4], float angle)
{
    float sine, cosine;
    Mtx44IdentityLocal(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    rotation[2][2] = sine;
    rotation[2][0] = cosine;
    rotation[0][2] = -cosine;
    rotation[0][0] = sine;
}

static inline void C7_FillZ(float rotation[4][4], float angle)
{
    float sine, cosine;
    Mtx44IdentityLocal(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    rotation[0][0] = sine;
    rotation[0][1] = cosine;
    rotation[1][0] = -cosine;
    rotation[1][1] = sine;
}

void Mtx44_FromEulerXYZTrans(float dst[4][4], const Vec3f *translation, const Vec3f *angles)
{
    float rotationX[4][4];
    float rotationY[4][4];
    float rotationZ[4][4];
    float tr[4][4];
    Vec3f t;

    Mtx44IdentityLocal(dst);
    C7_FillX(rotationX, angles->x);
    Mtx44MulLocal(dst, dst, rotationX);
    C7_FillY(rotationY, angles->y);
    Mtx44MulLocal(dst, dst, rotationY);
    C7_FillZ(rotationZ, angles->z);
    Mtx44MulLocal(dst, dst, rotationZ);
    t = *translation;
    Mtx44IdentityLocal(tr);
    tr[3][0] = t.x;
    tr[3][1] = t.y;
    tr[3][2] = t.z;
    Mtx44MulLocal(dst, dst, tr);
}

/* ---- BuildOrientationFromYaw.c ---- */
float BuildOrientationFromYaw(float angle)
{
    while (angle > 3.1415920f) {
        angle -= 6.283184f;
    }
    while (angle <= -3.1415920f) {
        angle += 6.283184f;
    }
    return angle;
}

float FAbs_FloatAsDouble(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* ---- Mtx44_GetPitchOfNegX.c ---- */

extern void PSMTX44Identity(float dst[4][4]);

static inline void Mtx_TransposeToMtx44_Inline(float dst[4][4], float src[3][4])
{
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

static inline void Mtx44_Xform(Vec3f *out, float m[4][4], Vec3f v)
{
    out->x = m[3][0] + (v.z * m[2][0] + (v.x * m[0][0] + v.y * m[1][0]));
    out->y = m[3][1] + (v.z * m[2][1] + (v.x * m[0][1] + v.y * m[1][1]));
    out->z = m[3][2] + (v.z * m[2][2] + (v.x * m[0][2] + v.y * m[1][2]));
}

static inline float AngleOf_PitchOfNegX(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = -1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(-dir.y, MathInline_sqrtf(dir.x * dir.x + dir.z * dir.z));
}

float Mtx44_GetPitchOfNegX(float src[3][4])
{
    float m[4][4];

    Mtx_TransposeToMtx44_Inline(m, src);
    return AngleOf_PitchOfNegX(m);
}

/* ---- Mtx44_GetYawOfPosZ_Padded.c ---- */

static inline float AngleOf_YawOfPosZ_Padded(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(dir.x, dir.z);
}

float Mtx44_GetYawOfPosZ_Padded(float src[3][4])
{
    float m[4][4];

    Mtx_TransposeToMtx44_Inline(m, src);
    return AngleOf_YawOfPosZ_Padded(m);
}

/* ---- Mtx44_GetPitchOfPosZ_Padded.c ---- */

static inline float AngleOf_PitchOfPosZ_Padded(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(-dir.y, MathInline_sqrtf(dir.x * dir.x + dir.z * dir.z));
}

float Mtx44_GetPitchOfPosZ_Padded(float src[3][4])
{
    float m[4][4];

    Mtx_TransposeToMtx44_Inline(m, src);
    return AngleOf_PitchOfPosZ_Padded(m);
}

/* ---- Mtx44_GetTranslation_RowMajor.c ---- */

void Mtx44_GetTranslation_RowMajor(Vec3f *out, float m[3][4])
{
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

void Mtx_Lerp(float out[3][4], float a[3][4], float b[3][4], float t)
{
    float s = 1.0f - t;
    int i;

    for (i = 0; i < 3; i++) {
        out[i][0] = t * a[i][0] + s * b[i][0];
        out[i][1] = t * a[i][1] + s * b[i][1];
        out[i][2] = t * a[i][2] + s * b[i][2];
        out[i][3] = t * a[i][3] + s * b[i][3];
    }
}

/* ---- Mtx_Copy.c ---- */
typedef float Mtx[3][4];

extern void PSMTXCopy(const Mtx src, Mtx dst);

void Mtx_Copy(Mtx dst, const Mtx src) {
    PSMTXCopy(src, dst);
}

/* ---- Mtx44_GetZAxisScale.c ---- */
/* Measure the transformed +Z vector after removing the matrix translation. */

/* The source matrix is not const: with a pointer to const GC/2.0 schedules the loads differently. */
static inline void Mtx44_CopyInline(float out[4][4], float in[4][4])
{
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

float Mtx44_GetZAxisScale(float src[4][4])
{
    float m[4][4];
    Vec3f v;

    Mtx44_CopyInline(m, src);
    v.x = m[3][0];
    v.y = m[3][1];
    v.z = m[3][2];
    PSVECScale(&v, &v, (-1.0f));
    C7_Mtx44Translate(m, m, v);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    C7_Mtx44Xform(&v, m, v);
    return Vec3_Magnitude(&v);
}

/* ---- Mtx44_GetYawPitchOfPosZ.c ---- */

static inline void GetAngles(const Vec3f *d, float *pitch, float *yaw)
{
    float h = MathInline_sqrtf(d->x * d->x + d->z * d->z);
    float ny = -d->y;
    *yaw = atan2(d->x, d->z);
    *pitch = atan2(ny, h);
}

void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw)
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    GetAngles(&dir, pitch, yaw);
}

/* ---- Mtx44_GetPitchOfNegX_Lean.c ---- */

float Mtx44_GetPitchOfNegX_Lean(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = -1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(-dir.y, MathInline_sqrtf(dir.x * dir.x + dir.z * dir.z));
}

/* ---- Mtx44_GetYawOfPosZ.c ---- */

float Mtx44_GetYawOfPosZ(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(dir.x, dir.z);
}

/* ---- Mtx44_GetPitchOfPosZ.c ---- */

float Mtx44_GetPitchOfPosZ(float m[4][4])
{
    Vec3f pos;
    Vec3f dir;

    pos.x = m[3][0];
    pos.y = m[3][1];
    pos.z = m[3][2];
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    Mtx44_Xform(&dir, m, dir);
    Vec3_Subtract(&dir, &pos, &dir);
    return atan2(-dir.y, MathInline_sqrtf(dir.x * dir.x + dir.z * dir.z));
}

/* ---- Mtx44_GetTranslation_ColMajor.c ---- */

void Mtx44_GetTranslation_ColMajor(Vec3f *out, float m[4][4])
{
    out->x = m[3][0];
    out->y = m[3][1];
    out->z = m[3][2];
}

void Mtx44_Lerp(float out[4][4], float a[4][4], float b[4][4], float t)
{
    float s = 1.0f - t;
    int i;

    for (i = 0; i < 4; i++) {
        out[i][0] = t * a[i][0] + s * b[i][0];
        out[i][1] = t * a[i][1] + s * b[i][1];
        out[i][2] = t * a[i][2] + s * b[i][2];
        out[i][3] = t * a[i][3] + s * b[i][3];
    }
}

/* ---- Mtx44_Inverse_GaussJordan.c ---- */
/* Mtx44_Inverse_GaussJordan (0x800D4B0C): 4x4 matrix inverse by
 * Gauss-Jordan elimination with partial pivoting (same algorithm as the
 * SDK's C_MTX44Inverse, but dst-first and without a return value). Leaves
 * dst partially reduced if src is singular. */

typedef float Mtx44[4][4];

extern void PSMTX44Copy(Mtx44 src, Mtx44 dst);
extern void PSMTX44Identity(Mtx44 m);

#define SWAPF(a, b) \
    {               \
        float t = a; \
        a = b;      \
        b = t;      \
    }

void Mtx44_Inverse_GaussJordan(Mtx44 inv, Mtx44 src)
{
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
            float ftmp = __fabs(gjm[k][i]);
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
                SWAPF(gjm[i][k], gjm[swp][k]);
                SWAPF(inv[i][k], inv[swp][k]);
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

/* ---- Mtx44_Scale_Uniform.c ---- */
void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4])
{
    dst[0][0] = s * src[0][0];
    dst[1][0] = s * src[1][0];
    dst[2][0] = s * src[2][0];
    dst[3][0] = s * src[3][0];
    dst[0][1] = s * src[0][1];
    dst[1][1] = s * src[1][1];
    dst[2][1] = s * src[2][1];
    dst[3][1] = s * src[3][1];
    dst[0][2] = s * src[0][2];
    dst[1][2] = s * src[1][2];
    dst[2][2] = s * src[2][2];
    dst[3][2] = s * src[3][2];
    dst[0][3] = src[0][3];
    dst[1][3] = src[1][3];
    dst[2][3] = src[2][3];
    dst[3][3] = src[3][3];
}

void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float sx, float sy, float sz)
{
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

/* ---- Mtx44_Translate.c ---- */

static inline void Mtx44_Identity(float m[4][4])
{
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}

static inline void Mtx44_Mul(float out[4][4], float a[4][4], float b[4][4])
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

void Mtx44_Translate(float dst[4][4], float src[4][4], const Vec3f *t)
{
    float tr[4][4];

    Mtx44_Identity(tr);
    tr[3][0] = t->x;
    tr[3][1] = t->y;
    tr[3][2] = t->z;
    Mtx44_Mul(dst, src, tr);
}

/* ---- Matrix4Translation.c ---- */
/* Authoritative target/callee assembly reconstruction; Ghidra unavailable. */
typedef float Matrix4[4][4];

static inline void Matrix4_IdentityInline(Matrix4 matrix)
{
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

static inline void Matrix4_MultiplyInline_Translation(const Matrix4 left, const Matrix4 right,
                                    Matrix4 output)
{
    int row;
    int column;
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            output[row][column] = left[row][0] * right[0][column]
                + right[1][column] * left[row][1]
                + right[2][column] * left[row][2]
                + right[3][column] * left[row][3];
        }
    }
}

static inline void Matrix4_SetTranslation(Matrix4 matrix, float x, float y, float z)
{
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
}

void Matrix4_PreMultiplyTranslation(float x, float y, float z, Matrix4 destination, const Matrix4 source)
{
    Matrix4 translation;
    Matrix4 product;
    int row;
    int column;

    Matrix4_IdentityInline(translation);
    Matrix4_SetTranslation(translation, x, y, z);
    Matrix4_MultiplyInline_Translation(source, translation, product);
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            destination[row][column] = product[(unsigned int)row][column];
        }
    }
}

/* ---- Matrix4RotZ.c ---- */
/* Authoritative target/callee assembly reconstruction; Ghidra unavailable. */

static inline void Matrix4_MultiplyInline_RotZ(const Matrix4 left, const Matrix4 right,
                                    Matrix4 output)
{
    int row;
    int column;
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            output[row][column] = left[row][0] * right[0][column]
                + right[1][column] * left[row][1]
                + right[2][column] * left[row][2]
                + right[3][column] * left[row][3];
        }
    }
}

void Matrix4_PreMultiplyRotZ(float angle, Matrix4 destination, const Matrix4 source)
{
    Matrix4 rotation;
    Matrix4 product;
    float sine;
    float cosine;
    int row;
    int column;

    Matrix4_IdentityInline(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    rotation[0][0] = sine;
    rotation[0][1] = cosine;
    rotation[1][0] = -cosine;
    rotation[1][1] = sine;
    Matrix4_MultiplyInline_RotZ(source, rotation, product);
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            destination[row][column] = product[(unsigned int)row][column];
        }
    }
}

/* ---- Matrix4RotXY.c ---- */
/* Complete authoritative target/callee ASM reconstruction; Ghidra unavailable. */

static inline void Matrix4_MultiplyInline_RotXY(const Matrix4 left, const Matrix4 right,
                                    Matrix4 output)
{
    int row, column;
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            output[row][column] = left[row][0] * right[0][column]
                + right[1][column] * left[row][1]
                + right[2][column] * left[row][2]
                + right[3][column] * left[row][3];
        }
    }
}

static inline void Matrix4_CopyInline(Matrix4 destination, const Matrix4 source)
{
    int row, column;
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            destination[row][column] = source[row][column];
        }
    }
}

static inline void Matrix4_ApplyY(const Matrix4 source, Matrix4 rotation,
                                  Matrix4 product, float sine, float cosine)
{
    rotation[2][2] = sine;
    rotation[2][0] = cosine;
    rotation[0][2] = -cosine;
    rotation[0][0] = sine;
    Matrix4_MultiplyInline_RotXY(source, rotation, product);
}

static inline void Matrix4_ApplyX(const Matrix4 source, Matrix4 rotation,
                                  Matrix4 product, float sine, float cosine)
{
    rotation[1][1] = sine;
    rotation[2][1] = -cosine;
    rotation[1][2] = cosine;
    rotation[2][2] = sine;
    Matrix4_MultiplyInline_RotXY(source, rotation, product);
}

void Matrix4_PreMultiplyRotY(float angle, Matrix4 destination, const Matrix4 source)
{
    Matrix4 rotation;
    Matrix4 product;
    float sine, cosine;
    Matrix4_IdentityInline(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    Matrix4_ApplyY(source, rotation, product, sine, cosine);
    {
        float (*p)[4] = product;
        Matrix4_CopyInline(destination, p);
    }
}

void Matrix4_PreMultiplyRotX(float angle, Matrix4 destination, const Matrix4 source)
{
    Matrix4 rotation;
    Matrix4 product;
    float sine, cosine;
    Matrix4_IdentityInline(rotation);
    sine = LUT_Sine(angle);
    cosine = LUT_Cosine(angle);
    Matrix4_ApplyX(source, rotation, product, sine, cosine);
    {
        float (*p)[4] = product;
        Matrix4_CopyInline(destination, p);
    }
}

/* ---- Matrix4Multiply.c ---- */

/* Compute into a separate matrix so either input may alias the output. */
void Matrix4_Multiply(Matrix4 out, const Matrix4 left, const Matrix4 right)
{
    Matrix4 result;
    int row;
    int column;

    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            result[row][column] = left[row][0] * right[0][column]
                + right[1][column] * left[row][1]
                + right[2][column] * left[row][2]
                + right[3][column] * left[row][3];
        }
    }
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            out[row][column] = result[(unsigned int)row][column];
        }
    }
}

/* ---- Matrix4Leaf.c ---- */
/* Contiguous observed Matrix4/Vec3 leaf operations. Shared constants stay external. */

void Matrix4_Identity(float *matrix)
{
    matrix[0] = 1.0f;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    matrix[4] = 0.0f;
    matrix[5] = 1.0f;
    matrix[6] = 0.0f;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = 0.0f;
    matrix[10] = 1.0f;
    matrix[11] = 0.0f;
    matrix[12] = 0.0f;
    matrix[13] = 0.0f;
    matrix[14] = 0.0f;
    matrix[15] = 1.0f;
}

void Matrix4_Copy(float *destination, float *source)
{
    int i;
    for (i = 0; i < 16; ++i) destination[i] = source[i];
}

static inline float Lerp1(float a, float b, float t)
{
    return a * t + b * (1.0f - t);
}

void Vec3_Lerp(float *out, const float *first, const float *second, float t)
{
    float x = Lerp1(first[0], second[0], t);
    float y = Lerp1(first[1], second[1], t);
    float z = Lerp1(first[2], second[2], t);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* ---- Vec3_Normalize_SafeXZY.c ---- */

#pragma exceptions on
void Vec3_Normalize_SafeXZY(float *dst, float *src) {
    float mag = Vec3_Magnitude((void *)src);

    if (0.0001f < mag) {
        dst[0] = src[0] / mag;
        dst[1] = src[1] / mag;
        dst[2] = src[2] / mag;
    } else {
        dst[0] = 0.0f;
        dst[1] = 0.0f;
        dst[2] = 1.0f;
    }
}

/* ---- Vec3_ToYawPitch.c ---- */
/* Same compiler setup as Vec3_ToPitch.c: GC/2.7 (no qualifier needed here). */

static inline float Vec3_sqrtf(float x) {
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

#pragma exceptions on
void Vec3_ToYawPitch(float *v, float *outPitch, float *outYaw) {
    float horizontal = Vec3_sqrtf(v[0] * v[0] + v[2] * v[2]);
    float up = -v[1];

    *outYaw = atan2(v[0], v[2]);
    *outPitch = atan2(up, horizontal);
}

/* ---- Vec3_ToYaw.c ---- */
/* Same compiler setup as Vec3_ToYawPitch.c: GC/2.7; the const source lets the
 * loads schedule ahead of the LR save. */

#pragma exceptions on
float Vec3_ToYaw(const float *v) {
    return atan2(v[0], v[2]);
}

/* ---- Vec3_ToPitch.c ---- */
/* Needs a GC/2.5+ compiler (2.5, 2.6 and 2.7 all match; 2.7 chosen) plus
 * a pointer-to-const parameter (its own alias set under 2.5+): only that
 * pairing sinks the prologue stores below the vector loads. GC/1.3.2 keeps
 * them at the top. */

#pragma exceptions on
float Vec3_ToPitch(const float *v) {
    return atan2(-v[1], Vec3_sqrtf(v[0] * v[0] + v[2] * v[2]));
}

float Vec3_HorizontalMagnitude(const float *v) {
    return Vec3_sqrtf(v[0] * v[0] + v[2] * v[2]);
}

/* ---- Vec3_Magnitude_Wrapper.c ---- */

#pragma exceptions on
float Vec3_Magnitude_Wrapper(void *vec) {
    return Vec3_Magnitude(vec);
}

/* ---- Vec3_ScaleXZ.c ---- */

void Vec3_ScaleXZ(Vec3 *dst, const Vec3 *src, float scale) {
    dst->x = src->x * scale;
    dst->y = src->y;
    dst->z = src->z * scale;
}

/* ---- Vec3_Scale.c ---- */

extern void PSVECScale(const Vec3 *src, Vec3 *dst, float scale);

void Vec3_Scale(float scale, Vec3 *dst, const Vec3 *src) {
    PSVECScale(src, dst, scale);
}

/* ---- Vec2.c ---- */
/* Vec2_RotateZ / Vec2_RotateY / Vec2_RotateX (0x800D6188..0x800D6338, 0x90 each).
 *
 * Rotate a Vec3 about one axis using the 16-bit binary-angle LUT helpers
 * (LUT_Sine / LUT_Cosine, game/LUT_Sine.c). Each fn rotates the two
 * off-axis components and passes the on-axis component through. Each has
 * an extab/extabindex entry (compiled with -Cpp_exceptions on, CW
 * auto-emit, same as sibling Vec3_Scale.c).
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

void Vec2_RotateZ(Vec3 *out, const Vec3 *in, float angle) {
    float s = LUT_Sine(angle);
    float c = LUT_Cosine(angle);
    float rx = in->x * s - in->y * c;
    float ry = in->x * c + in->y * s;
    out->x = rx;
    out->y = ry;
    out->z = in->z;
}

void Vec2_RotateY(Vec3 *out, const Vec3 *in, float angle) {
    float s = LUT_Sine(angle);
    float c = LUT_Cosine(angle);
    float rz = in->z * s - in->x * c;
    float rx = in->z * c + in->x * s;
    out->z = rz;
    out->x = rx;
    out->y = in->y;
}

void Vec2_RotateX(Vec3 *out, const Vec3 *in, float angle) {
    float s = LUT_Sine(angle);
    float c = LUT_Cosine(angle);
    float ry = in->y * s - in->z * c;
    float rz = in->y * c + in->z * s;
    out->y = ry;
    out->z = rz;
    out->x = in->x;
}

/* ---- Vec3_Subtract_DestFirst.c ---- */
extern void PSVECAdd(float *a, float *b, float *dst);

#pragma exceptions on
void Vec3_Subtract_DestFirst(float *dst, float *a, float *b) {
    Vec3_Subtract((void *)a, (void *)b, (void *)dst);
}

void Vec3_Add_DestFirst(float *dst, float *a, float *b) {
    PSVECAdd(a, b, dst);
}

void GetSpawnPosition(float *dst, float x, float y, float z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

void Vec3_Copy(float *dst, const float *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

/* ---- Rand_RangeInt.c ---- */
extern int Rand15(void);

#pragma exceptions on
int Rand_RangeInt(int min, int max) {
    int value = min + ((max - min + 1) * Rand15()) / 32767;
    if (max < value) {
        value = max;
    }
    return value;
}

/* ---- Rand_RangeIntMax.c ---- */

#pragma exceptions on
int Rand_RangeIntMax(int max)
{
    int value = ((max + 1) * Rand15()) / 32767;

    if (max < value) {
        value = max;
    }
    return value;
}

/* ---- Rand_RangeFloat.c ---- */
/* Uniform random float in [min, max). */

float Rand_RangeFloat(float min, float max)
{
    return (max - min) * ((float)Rand15() / 32767.0f) + min;
}

/* ---- Rand_RangeFloatMax.c ---- */
/* Uniform random float in [0, max). */

float Rand_RangeFloatMax(float max)
{
    return max * ((float)Rand15() / 32767.0f);
}

