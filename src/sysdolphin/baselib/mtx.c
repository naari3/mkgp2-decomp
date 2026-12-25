#include "mkgp2_names.h"

/* the shared melee header declares the older void version */
#define HSD_MtxInverseConcat HSD_MtxInverseConcat_melee
#include "mtx.h"
#undef HSD_MtxInverseConcat

#include <math.h>

#include "debug.h"

/* MSL's float.h declares these int[]; this unit reads them as float */
extern float __float_epsilon[];
#undef FLT_EPSILON
#define FLT_EPSILON (*__float_epsilon)
extern float __float_min[]; /* as __float_epsilon above */
/* <math.h> above declares the math functions too, but the image changes without these local declarations (checked 12-25). The _savegpr/_restgpr pair is the runtime's (runtime.c). */
double sin(double);
void _savegpr_27();
void _restgpr_27();
double atan2(double, double);
double asin(double);
double acos(double);
#include "dolphin/mtx.h"
/* as above */
double cos(double);

#define EPSILON 0.0000000001f
#define FLOAT_MIN (*__float_min)

HSD_ObjAllocData vec_alloc_data;
HSD_ObjAllocData mtx_alloc_data;

/// Calculates the determinant of the top 3x3 section of a 3x4 matrix
static inline f32 HSD_CalcDeterminantMatrix3x4(Mtx m)
{
    return m[0][0] * m[1][1] * m[2][2] + m[0][1] * m[1][2] * m[2][0] +
           m[0][2] * m[1][0] * m[2][1] - m[2][0] * m[1][1] * m[0][2] -
           m[1][0] * m[0][1] * m[2][2] - m[0][0] * m[2][1] * m[1][2];
}

/* mkgp2's HSD returns whether the matrix was invertible and tests det == 0
 * (melee's version is void and uses an epsilon). The determinant is written
 * out here: calling HSD_CalcDeterminantMatrix3x4 colors one FPR differently
 * (f22 gets used). */
int HSD_MtxInverseConcat(Mtx inv, Mtx src, Mtx dest)
{
    Mtx m;
    f32 det;
    /* iRC: row R, column C of the inverse of inv (the 3x3 part through the
     * cofactors, column 3 the inverted translation) */
    f32 i00;
    f32 i01;
    f32 i10;
    f32 i11;
    f32 i20;
    f32 i21;
    f32 i02;
    f32 i12;
    f32 i22;
    f32 i03;
    f32 i13;
    f32 i23;

    det = inv[0][0] * inv[1][1] * inv[2][2] + inv[0][1] * inv[1][2] * inv[2][0] +
          inv[0][2] * inv[1][0] * inv[2][1] - inv[2][0] * inv[1][1] * inv[0][2] -
          inv[1][0] * inv[0][1] * inv[2][2] - inv[0][0] * inv[2][1] * inv[1][2];
    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    i00 = ((inv[1][1] * inv[2][2]) - (inv[2][1] * inv[1][2])) * det;
    i01 = (-((inv[0][1] * inv[2][2]) - (inv[2][1] * inv[0][2]))) * det;
    i10 = (-((inv[1][0] * inv[2][2]) - (inv[2][0] * inv[1][2]))) * det;
    i02 = ((inv[0][1] * inv[1][2]) - (inv[1][1] * inv[0][2])) * det;
    i11 = ((inv[0][0] * inv[2][2]) - (inv[2][0] * inv[0][2])) * det;
    i12 = (-((inv[0][0] * inv[1][2]) - (inv[1][0] * inv[0][2]))) * det;
    i20 = ((inv[1][0] * inv[2][1]) - (inv[2][0] * inv[1][1])) * det;
    i21 = (-((inv[0][0] * inv[2][1]) - (inv[2][0] * inv[0][1]))) * det;
    i22 = ((inv[0][0] * inv[1][1]) - (inv[1][0] * inv[0][1])) * det;
    i03 = -((i02 * inv[2][3]) -
               (((-i00) * inv[0][3]) - (i01 * inv[1][3])));
    i13 = -((i12 * inv[2][3]) -
               (((-i10) * inv[0][3]) - (i11 * inv[1][3])));
    i23 = -((i22 * inv[2][3]) -
               (((-i20) * inv[0][3]) - (i21 * inv[1][3])));

    if (inv == dest || src == dest) {
        m[0][0] =
            i02 * src[2][0] + (i00 * src[0][0] + i01 * src[1][0]);
        m[0][1] =
            i02 * src[2][1] + (i00 * src[0][1] + i01 * src[1][1]);
        m[0][2] =
            i02 * src[2][2] + (i00 * src[0][2] + i01 * src[1][2]);
        m[0][3] = i02 * src[2][3] +
                  (i00 * src[0][3] + i01 * src[1][3]) + i03;
        m[1][0] =
            i12 * src[2][0] + (i10 * src[0][0] + i11 * src[1][0]);
        m[1][1] =
            i12 * src[2][1] + (i10 * src[0][1] + i11 * src[1][1]);
        m[1][2] =
            i12 * src[2][2] + (i10 * src[0][2] + i11 * src[1][2]);
        m[1][3] = i12 * src[2][3] +
                  (i10 * src[0][3] + i11 * src[1][3]) + i13;
        m[2][0] =
            i22 * src[2][0] + (i20 * src[0][0] + i21 * src[1][0]);
        m[2][1] =
            i22 * src[2][1] + (i20 * src[0][1] + i21 * src[1][1]);
        m[2][2] =
            i22 * src[2][2] + (i20 * src[0][2] + i21 * src[1][2]);
        m[2][3] = i22 * src[2][3] +
                  (i20 * src[0][3] + i21 * src[1][3]) + i23;

        PSMTXCopy(m, dest);
    } else {
        dest[0][0] =
            i02 * src[2][0] + (i00 * src[0][0] + i01 * src[1][0]);
        dest[0][1] =
            i02 * src[2][1] + (i00 * src[0][1] + i01 * src[1][1]);
        dest[0][2] =
            i02 * src[2][2] + (i00 * src[0][2] + i01 * src[1][2]);
        dest[0][3] = i02 * src[2][3] +
                     (i00 * src[0][3] + i01 * src[1][3]) + i03;
        dest[1][0] =
            i12 * src[2][0] + (i10 * src[0][0] + i11 * src[1][0]);
        dest[1][1] =
            i12 * src[2][1] + (i10 * src[0][1] + i11 * src[1][1]);
        dest[1][2] =
            i12 * src[2][2] + (i10 * src[0][2] + i11 * src[1][2]);
        dest[1][3] = i12 * src[2][3] +
                     (i10 * src[0][3] + i11 * src[1][3]) + i13;
        dest[2][0] =
            i22 * src[2][0] + (i20 * src[0][0] + i21 * src[1][0]);
        dest[2][1] =
            i22 * src[2][1] + (i20 * src[0][1] + i21 * src[1][1]);
        dest[2][2] =
            i22 * src[2][2] + (i20 * src[0][2] + i21 * src[1][2]);
        dest[2][3] = i22 * src[2][3] +
                     (i20 * src[0][3] + i21 * src[1][3]) + i23;
    }
    return 1;
}

static inline f32 mk_asinf(f32 x) { return asin(x); }
static inline f32 mk_atan2f(f32 y, f32 x) { return atan2(y, x); }
static inline f32 mk_sinf(f32 x) { return sin(x); }
static inline f32 mk_cosf(f32 x) { return cos(x); }

static inline f32 calcVal(f32 x, f32 y)
{
    if (x == 0.0F) {
        if (y >= 0) {
            return M_PI / 2;
        } else {
            return -M_PI / 2;
        }
    } else {
        return mk_atan2f(y, x);
    }
}

void HSD_MtxGetRotation(Mtx m, Vec3* vec)
{
    f32 length0;
    f32 length1;
    f32 length2;
    f32 testVal_1;
    f32 val_01;

    length0 = sqrtf(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
    if (!(length0 < FLOAT_MIN)) {
        length1 =
            sqrtf(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
        if (!(length1 < FLOAT_MIN)) {
            length2 = sqrtf(m[0][2] * m[0][2] + m[1][2] * m[1][2] +
                            m[2][2] * m[2][2]);
            if (!(length2 < FLOAT_MIN)) {
                testVal_1 = -m[2][0];
                testVal_1 /= length0;

                if (testVal_1 >= 1.0f) {
                    val_01 = M_PI / 2;
                } else if (testVal_1 <= -1) {
                    val_01 = -M_PI / 2;
                } else {
                    val_01 = mk_asinf(testVal_1);
                }

                vec->y = val_01;

                if (mk_cosf(vec->y) >= FLOAT_MIN) {
                    f32 testVal_2_pre = m[2][2] / length2;
                    f32 testVal_3_pre = m[2][1] / length1;

                    vec->x = calcVal(testVal_2_pre, testVal_3_pre);
                    vec->z = calcVal(m[0][0], m[1][0]);
                    return;
                }

                vec->x = calcVal(m[1][1], m[0][1]);
                vec->z = 0;
                return;
            }
        }
    }

    vec->x = 0;
    vec->y = 0;
    vec->z = 0;
}

/// These parameters may not be right
void HSD_MtxGetTranslate(Mtx mat, Vec3* vec)
{
    vec->x = mat[0][3];
    vec->y = mat[1][3];
    vec->z = mat[2][3];
}

void HSD_MtxGetScale(Mtx m, Vec3* out)
{
    Vec3 vec1;
    Vec3 vec2;
    Vec3 vec3;
    Vec3 vec4;
    f32 sq;
    f32 inv;
    f64 scale;

    vec1.x = m[0][0];
    vec1.y = m[1][0];
    vec1.z = m[2][0];
    sq = VECSquareMag(&vec1);
    if (sq > EPSILON) {
        inv = sqrtf(1.0F / sq);
        out->x = 1.0F / inv;
        VECScale(&vec1, &vec1, inv);

        vec2.x = m[0][1];
        vec2.y = m[1][1];
        vec2.z = m[2][1];
        VECScale(&vec1, &vec4, VECDotProduct(&vec1, &vec2));
        VECSubtract(&vec2, &vec4, &vec2);
        sq = VECSquareMag(&vec2);
        if (sq > EPSILON) {
            inv = sqrtf(1.0F / sq);
            out->y = 1.0F / inv;
            VECScale(&vec2, &vec2, inv);

            vec3.x = m[0][2];
            vec3.y = m[1][2];
            vec3.z = m[2][2];
            VECScale(&vec2, &vec4, VECDotProduct(&vec2, &vec3));
            VECSubtract(&vec3, &vec4, &vec3);
            VECScale(&vec1, &vec4, VECDotProduct(&vec1, &vec3));
            VECSubtract(&vec3, &vec4, &vec3);
            sq = VECSquareMag(&vec3);
            if (sq > EPSILON) {
                out->z = sqrtf(sq);
                VECCrossProduct(&vec2, &vec3, &vec4);
                if (VECDotProduct(&vec1, &vec4) < 0.0) {
                    scale = -1.0;
                    out->x *= scale;
                    out->y *= scale;
                    out->z *= scale;
                }
            } else {
                out->z = 0.0F;
            }
        } else {
            out->y = 0.0F;
            vec3.x = m[0][2];
            vec3.y = m[1][2];
            vec3.z = m[2][2];
            VECScale(&vec1, &vec4, VECDotProduct(&vec1, &vec3));
            VECSubtract(&vec3, &vec4, &vec3);
            sq = VECSquareMag(&vec3);
            if (sq > EPSILON) {
                out->z = sqrtf(sq);
            } else {
                out->z = 0.0F;
            }
        }
    } else {
        out->x = 0.0F;
        vec2.x = m[0][1];
        vec2.y = m[1][1];
        vec2.z = m[2][1];
        sq = VECSquareMag(&vec2);
        if (sq > EPSILON) {
            inv = sqrtf(1.0F / sq);
            out->y = 1.0F / inv;
            VECScale(&vec2, &vec2, inv);

            vec3.x = m[0][2];
            vec3.y = m[1][2];
            vec3.z = m[2][2];
            VECScale(&vec2, &vec4, VECDotProduct(&vec2, &vec3));
            VECSubtract(&vec3, &vec4, &vec3);
            out->z = VECMag(&vec3);
        } else {
            out->y = 0.0F;
            vec3.x = m[0][2];
            vec3.y = m[1][2];
            vec3.z = m[2][2];
            out->z = VECMag(&vec3);
        }
    }
}

void HSD_MkRotationMtx(Mtx m, Vec3* rot)
{
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;
    f32 sinXsinY;
    f32 cosXsinY;

    sinX = sin(rot->x);
    cosX = cos(rot->x);
    sinY = sin(rot->y);
    cosY = cos(rot->y);
    sinZ = sin(rot->z);
    cosZ = cos(rot->z);

    sinXsinY = sinX * sinY;
    m[0][0] = cosY * cosZ;
    m[1][0] = cosY * sinZ;
    m[2][0] = -sinY;
    cosXsinY = cosX * sinY;
    m[0][1] = (cosZ * sinXsinY) - (cosX * sinZ);
    m[1][1] = (sinZ * sinXsinY) + (cosX * cosZ);
    m[2][1] = sinX * cosY;
    m[0][2] = (cosZ * cosXsinY) + (sinX * sinZ);
    m[1][2] = (sinZ * cosXsinY) - (sinX * cosZ);
    m[2][2] = cosX * cosY;
    m[0][3] = 0;
    m[1][3] = 0;
    m[2][3] = 0;
}

static inline f32 HSD_SafeInv(f32 x)
{
    if (x >= 0.0F) {
        return 1.0F / (x + FLT_EPSILON);
    } else {
        return 1.0F / (x - FLT_EPSILON);
    }
}

void HSD_MtxSRT(Mtx m, Vec3* scale, Vec3* rot, Vec3* trans, Vec3* parentScale)
{
    /* sN: the scale used for row N, corrected by the parent scale of the
     * other two axes (the compensation of a non-uniform parent scale) */
    f32 sx0;
    f32 sy0;
    f32 sz0;
    f32 sx1;
    f32 sy1;
    f32 sz1;
    f32 sx2;
    f32 sy2;
    f32 sz2;
    f32 sinX = mk_sinf(rot->x);
    f32 cosX = mk_cosf(rot->x);
    f32 sinY = mk_sinf(rot->y);
    f32 cosY = mk_cosf(rot->y);
    f32 sinZ = mk_sinf(rot->z);
    f32 cosZ = mk_cosf(rot->z);

    sx0 = sx1 = sx2 = scale->x;
    sy0 = sy1 = sy2 = scale->y;
    sz0 = sz1 = sz2 = scale->z;

    if (parentScale != NULL) {
        f32 invPX = HSD_SafeInv(parentScale->x);
        f32 invPY = HSD_SafeInv(parentScale->y);
        f32 invPZ = HSD_SafeInv(parentScale->z);

        sy0 *= parentScale->y * invPX;
        sz0 *= parentScale->z * invPX;
        sx1 *= parentScale->x * invPY;
        sz1 *= parentScale->z * invPY;
        sx2 *= parentScale->x * invPZ;
        sy2 *= parentScale->y * invPZ;
    }

    m[0][0] = cosZ * (sx0 * cosY);
    m[1][0] = sinZ * (sx1 * cosY);
    m[2][0] = -sx2 * sinY;
    m[0][1] = sy0 * ((cosZ * (sinX * sinY)) - (cosX * sinZ));
    m[1][1] = sy1 * ((sinZ * (sinX * sinY)) + (cosX * cosZ));
    m[2][1] = cosY * (sy2 * sinX);
    m[0][2] = sz0 * ((cosZ * (cosX * sinY)) + (sinX * sinZ));
    m[1][2] = sz1 * ((sinZ * (cosX * sinY)) - (sinX * cosZ));
    m[2][2] = cosY * (sz2 * cosX);
    m[0][3] = trans->x;
    m[1][3] = trans->y;
    m[2][3] = trans->z;
}

void HSD_MtxSRTQuat(Mtx m, Vec3* s, Quaternion* r, Vec3* t, Vec3* ps)
{
    Mtx temp;

    PSMTXScale(m, s->x, s->y, s->z);
    PSMTXQuat(temp, r);
    if (ps != NULL) {
        f32 ix = HSD_SafeInv(ps->x);
        f32 iy = HSD_SafeInv(ps->y);
        f32 iz = HSD_SafeInv(ps->z);

        /* mkgp2 scales [0][2] by ps->y (melee's HSD_MtxSRT uses ps->z) */
        temp[0][1] *= ps->y * ix;
        temp[0][2] *= ps->y * ix;
        temp[1][0] *= ps->x * iy;
        temp[1][2] *= ps->z * iy;
        temp[2][0] *= ps->x * iz;
        temp[2][1] *= ps->y * iz;
    }
    PSMTXConcat(temp, m, m);
    m[0][3] = t->x;
    m[1][3] = t->y;
    m[2][3] = t->z;
}

void HSD_MtxScaledAdd(Mtx add, Mtx base, Mtx dst, f32 scale)
{
    f32* arr0 = (&add[0][0]);
    f32* arr1 = (&base[0][0]);
    f32* arr2 = (&dst[0][0]);

    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);

    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);

    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
    *arr2++ = *arr1++ + (scale * *arr0++);
}

void HSD_VecPerpendicular(Vec3* v, Vec3* out)
{
    Vec3 axis;

    if (v->x <= v->y) {
        if (v->x <= v->z) {
            axis.x = 1.0F;
            axis.y = 0.0F;
            axis.z = 0.0F;
            PSVECCrossProduct(&axis, v, out);
        } else {
            axis.x = 0.0F;
            axis.y = 0.0F;
            axis.z = 1.0F;
            PSVECCrossProduct(&axis, v, out);
        }
    } else if (v->y <= v->z) {
        axis.x = 0.0F;
        axis.y = 1.0F;
        axis.z = 0.0F;
        PSVECCrossProduct(&axis, v, out);
    } else {
        axis.x = 0.0F;
        axis.y = 0.0F;
        axis.z = 1.0F;
        PSVECCrossProduct(&axis, v, out);
    }
}

void* HSD_VecAlloc(void)
{
    void* vec = HSD_ObjAlloc(&vec_alloc_data);

    HSD_ASSERT(908, vec);

    return vec;
}

void HSD_VecFree(void* vec)
{
    if (vec != NULL) {
        HSD_ObjFree(&vec_alloc_data, vec);
    }
}

void* HSD_MtxAlloc(void)
{
    void* mtx;

    mtx = HSD_ObjAlloc(&mtx_alloc_data);
    HSD_ASSERT(939, mtx);
    return mtx;
}

void HSD_MtxFree(void* mtx)
{
    if (mtx != NULL) {
        HSD_ObjFree(&mtx_alloc_data, mtx);
    }
}

HSD_ObjAllocData* HSD_VecGetAllocData(void)
{
    return &vec_alloc_data;
}

void HSD_VecInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_VecGetAllocData(), sizeof(Vec), 4);
}

HSD_ObjAllocData* HSD_MtxGetAllocData(void)
{
    return &mtx_alloc_data;
}

void HSD_MtxInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_MtxGetAllocData(), sizeof(Mtx), 4);
}
