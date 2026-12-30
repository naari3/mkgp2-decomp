#ifndef GAME_MATHLIB_H
#define GAME_MATHLIB_H

#include "game/types/Vec.h"

extern "C" {

float AngleStepForward_OrSnap(float cur, float target, float step);
float AngleStepTowards_Shortest(float cur, float target, float step);
float Angle_Wrap(float angle);
float Math_FAbs(float x);
void Vec3_Set(Vec *dst, float x, float y, float z);
void Matrix4_Copy(float dst[4][4], float src[4][4]);
void Matrix4_Identity(float matrix[4][4]);
void Matrix4_Multiply(float out[4][4], float left[4][4], float right[4][4]);
void Matrix4_PreMultiplyRotX(float angle, float destination[4][4], float source[4][4]);
void Matrix4_PreMultiplyRotY(float angle, float destination[4][4], float source[4][4]);
void Matrix4_PreMultiplyRotZ(float angle, float destination[4][4], float source[4][4]);
void Matrix4_PreMultiplyTranslation(float x, float y, float z, float destination[4][4], float source[4][4]);
float Mtx44_GetPitchOfPosZ(float m[4][4]);
float Mtx_GetPitchOfPosZ(float src[3][4]);
void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
void Mtx44_GetTranslation_RowMajor(Vec *out, float m[3][4]);
float Mtx44_GetYawOfPosZ(float m[4][4]);
float Mtx_GetYawOfPosZ(float src[3][4]);
float Mtx44_GetZAxisScale(float src[4][4]);
void Mtx44_Inverse_GaussJordan(float inv[4][4], float src[4][4]);
void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float sx, float sy, float sz);
void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
void Mtx_TransposeToMtx44(float dst[4][4], float src[3][4]);
void Mtx_TransposeFromMtx44(float dst[3][4], float src[4][4]);
void Mtx_Copy(float dst[3][4], const float src[3][4]);
float Mtx_GetPitchOfNegX(float src[3][4]);
void Mtx_Lerp(float out[3][4], float a[3][4], float b[3][4], float t);
void Vec3_NormalizeOrForward(Vec *dst, Vec *src);
float Rand_RangeFloat(float min, float max);
float Rand_RangeFloatMax(float max);
int Rand_RangeInt(int min, int max);
int Rand_RangeIntMax(int max);
void Vec2_RotateX(Vec *out, const Vec *in, float angle);
void Vec2_RotateY(Vec *out, const Vec *in, float angle);
void Vec2_RotateZ(Vec *out, const Vec *in, float angle);
void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
void Vec3_Copy(Vec *dst, const Vec *src);
float Vec3_Distance(const Vec *a, const Vec *b);
float Vec3_HorizontalDistance(const Vec *a, const Vec *b);
float Vec3_HorizontalMagnitude(const Vec *v);
float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
void Vec3_Lerp(Vec *out, Vec first, Vec second, float t);
float Vec3_Magnitude(const Vec *vec);
float Vec3_PitchTo(const Vec *from, const Vec *to);
void Vec3_Scale(float scale, Vec *dst, const Vec *src);
void Vec3_ScaleXZ(Vec *dst, const Vec *src, float scale);
void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
float Vec3_ToPitch(const Vec *v);
float Vec3_ToYaw(const Vec *v);
void Vec3_ReflectKeepLength(Vec *out, Vec dir, Vec normal);
void Vec3_ToYawPitch(const Vec *v, float *outPitch, float *outYaw);
void Mtx44_FromEulerXYZTrans(float dst[4][4], Vec translation, Vec angles);

}

#ifdef __cplusplus
/* `src` scaled to the given length; it must not be the zero vector. */
inline void Vec3_SetLength(Vec *dst, const Vec *src, float length) {
    Vec3_Scale(length * (1.0f / Vec3_Magnitude(src)), dst, src);
}

/* The same, for something drawn at `scale`: to length * scale. */
inline void Vec3_SetLength(Vec *dst, const Vec *src, float length, const float &scale) {
    Vec3_Scale(length * (1.0f / Vec3_Magnitude(src)) * scale, dst, src);
}

/* The matrix that only scales. */
inline void Matrix4_FromScale(float (*matrix)[4], const float &scale) {
    Matrix4_Identity(matrix);
    Mtx44_Scale_Uniform(scale, matrix, matrix);
}
#endif

#ifdef __cplusplus
/* Turns what `matrix` transforms by `rotation`: z, then x, then y. */
static inline void Matrix4_RotateZXY(float matrix[4][4], const Vec &rotation) {
    Matrix4_PreMultiplyRotZ(rotation.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(rotation.x, matrix, matrix);
    Matrix4_PreMultiplyRotY(rotation.y, matrix, matrix);
}
#endif

extern "C" {

float Mtx44_GetPitchOfNegX(float m[4][4]);
void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw);
void Mtx44_Lerp(float out[4][4], float a[4][4], float b[4][4], float t);

}

#endif /* GAME_MATHLIB_H */
