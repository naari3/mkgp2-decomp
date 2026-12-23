#ifndef GAME_MATHLIB_H
#define GAME_MATHLIB_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

float AngleStepForward_OrSnap(float current, float target, float step);
float AngleStepTowards_Shortest(float cur, float target, float step);
float BuildOrientationFromYaw(float yaw);
float FAbs_FloatAsDouble(float x);
void GetSpawnPosition(void *out, float x, float y, float z);
void Matrix4_Copy(float dst[4][4], float src[4][4]);
void Matrix4_Identity(float m[4][4]);
void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
float Mtx44_GetPitchOfPosZ(float m[4][4]);
float Mtx44_GetPitchOfPosZ_Padded(const void *);
void Mtx44_GetTranslation_ColMajor(struct Vec *out, float m[4][4]);
void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
float Mtx44_GetYawOfPosZ(float m[4][4]);
float Mtx44_GetYawOfPosZ_Padded(void *mtx);
float Mtx44_GetZAxisScale(float m[4][4]);
void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
void Mtx44_TransformVec3(void *, float m[4][4], struct Vec *);
void Mtx44_Translate(float dst[4][4], float src[4][4], struct Vec *);
void Mtx_Copy(void *dst, void *src);
float Rand_RangeFloat(float lo, float hi);
float Rand_RangeFloatMax(float max);
int Rand_RangeInt(int lo, int hi);
int Rand_RangeIntMax(int max);
void Vec2_RotateX(void *dst, void *src, float a);
void Vec2_RotateY(void *dst, void *src, float a);
void Vec3_Add_DestFirst(void *dst, void *a, void *b);
void Vec3_Copy(void *dst, void *src);
float Vec3_DistanceSqrt(const struct Vec *a, const struct Vec *b);
float Vec3_HorizontalDistance(const struct Vec *a, const struct Vec *b);
float Vec3_HorizontalMagnitude(const struct Vec *v);
float Vec3_HorizontalYawTo(const struct Vec *from, const struct Vec *to);
#ifdef __MWERKS__
void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes the structs by address; see docs/notes/port_abi.md. */
void Vec3_Lerp(float *dst, const float *a, const float *b, float t);
#endif
float Vec3_Magnitude_Wrapper(const struct Vec *v);
float Vec3_PitchTo(void *a, void *b);
void Vec3_Scale(float scale, struct Vec *dst, const struct Vec *src);
void Vec3_ScaleXZ(struct Vec *out, const struct Vec *in, float s);
void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
float Vec3_ToPitch(void *v);
float Vec3_ToYaw(void *v);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MATHLIB_H */
