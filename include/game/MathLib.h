#ifndef GAME_MATHLIB_H
#define GAME_MATHLIB_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

float AngleStepForward_OrSnap(float current, float target, float step);
float AngleStepTowards_Shortest(float cur, float target, float step);
float BuildOrientationFromYaw(float yaw);
float FAbs_FloatAsDouble(float x);
void Vec3_Set(Vec *out, float x, float y, float z);
void Matrix4_Copy(float dst[4][4], float src[4][4]);
void Matrix4_Identity(float m[4][4]);
void Matrix4_Multiply(float out[4][4], float left[4][4], float right[4][4]);
void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
float Mtx44_GetPitchOfPosZ(float m[4][4]);
float Mtx44_GetPitchOfPosZ_Padded(float m[3][4]);
void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
void Mtx44_GetTranslation_RowMajor(Vec *out, float m[3][4]);
float Mtx44_GetYawOfPosZ(float m[4][4]);
float Mtx44_GetYawOfPosZ_Padded(float m[3][4]);
float Mtx44_GetZAxisScale(float src[4][4]);
void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
void Mtx_TransposeToMtx44(float dst[4][4], float src[3][4]);
void Mtx_TransposeFromMtx44(float dst[3][4], float src[4][4]);
void Mtx_Copy(float dst[3][4], const float src[3][4]);
float Mtx44_GetPitchOfNegX(float m[3][4]);
void Mtx_Lerp(float out[3][4], float a[3][4], float b[3][4], float t);
void Vec3_Normalize_SafeXZY(Vec *dst, Vec *src);
float Rand_RangeFloat(float lo, float hi);
float Rand_RangeFloatMax(float max);
int Rand_RangeInt(int lo, int hi);
int Rand_RangeIntMax(int max);
void Vec2_RotateX(Vec *out, const Vec *in, float angle);
void Vec2_RotateY(Vec *out, const Vec *in, float angle);
void Vec2_RotateZ(Vec *out, const Vec *in, float angle);
void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
void Vec3_Copy(Vec *dst, const Vec *src);
float Vec3_DistanceSqrt(const Vec *a, const Vec *b);
float Vec3_HorizontalDistance(const Vec *a, const Vec *b);
float Vec3_HorizontalMagnitude(const Vec *v);
float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
void Vec3_Lerp(Vec *dst, Vec first, Vec second, float t);
float Vec3_Magnitude_Wrapper(const Vec *v);
float Vec3_PitchTo(const Vec *from, const Vec *to);
void Vec3_Scale(float scale, Vec *dst, const Vec *src);
void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
float Vec3_ToPitch(const Vec *v);
float Vec3_ToYaw(const Vec *v);
void Vec3_OrthoProjectThenScaleByLen(Vec *out, Vec dir, Vec normal);
void Vec3_ToYawPitch(const Vec *v, float *outPitch, float *outYaw);
void Mtx44_FromEulerXYZTrans(float dst[4][4], Vec translation, Vec angles);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Matrix.h"
struct EulerAngles;
struct MgrVec;
struct Mtx34;

#ifdef __cplusplus
extern "C" {
#endif

float Mtx44_GetPitchOfNegX_Lean(float m[4][4]);
void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw);
void Mtx44_Lerp(float out[4][4], float a[4][4], float b[4][4], float t);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Matrix.h"
struct EulerAngles;
struct MgrVec;
struct Mtx34;

#endif /* GAME_MATHLIB_H */
