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
void GetSpawnPosition(Vec *out, float x, float y, float z);
void Matrix4_Copy(float dst[4][4], float src[4][4]);
void Matrix4_Identity(float m[4][4]);
void Matrix4_Multiply(float out[4][4], float left[4][4], float right[4][4]);
void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
float Mtx44_GetPitchOfPosZ(float m[4][4]);
float Mtx44_GetPitchOfPosZ_Padded(const void *);
void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
float Mtx44_GetYawOfPosZ(float m[4][4]);
float Mtx44_GetYawOfPosZ_Padded(void *mtx);
float Mtx44_GetZAxisScale(float src[4][4]);
void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
void Mtx44_TransformVec3(Vec *out, float m[4][4], const Vec *v);
void Mtx44_Translate(float dst[4][4], float src[4][4], const Vec *t);
void Mtx_Copy(void *dst, void *src);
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
#if defined(__MWERKS__) && defined(MATHLIB_VEC3_LERP_BY_VALUE)
/* Units whose calls pass the two vectors by value (the compiler copies them
 * and passes the copies' addresses) define MATHLIB_VEC3_LERP_BY_VALUE: an
 * inline wrapper over the pointer form loads the float argument at another
 * point. Other compilers use the pointer form through a wrapper; see
 * docs/notes/port_abi.md. */
void Vec3_Lerp(Vec *dst, Vec first, Vec second, float t);
#else
void Vec3_Lerp(Vec *dst, const Vec *first, const Vec *second, float t);
#endif
float Vec3_Magnitude_Wrapper(const Vec *v);
float Vec3_PitchTo(const Vec *from, const Vec *to);
void Vec3_Scale(float scale, Vec *dst, const Vec *src);
void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
float Vec3_ToPitch(const Vec *v);
float Vec3_ToYaw(const Vec *v);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Matrix.h"
#include "game/types/Vec.h"
#include "game/types/Vec3f.h"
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
#include "game/types/Vec.h"
#include "game/types/Vec3f.h"
struct EulerAngles;
struct MgrVec;
struct Mtx34;

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif /* GAME_MATHLIB_H */
