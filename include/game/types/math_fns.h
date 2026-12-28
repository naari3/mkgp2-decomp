#ifndef GAME_TYPES_MATH_FNS_H
#define GAME_TYPES_MATH_FNS_H

/* First, outside extern "C": the dolphin headers bring in the same prototypes. */
#include "cmath.h"

/* The double-precision libm functions the game units call, as MSL's
 * <math.h> declares them (MSL is not on their include path); the runtime
 * library defines them. */
extern "C" {

double sin(double x);
double cos(double x);
double tan(double x);
double atan(double x);
double atan2(double y, double x);
double asin(double x);
double fmod(double x, double y);

}

/* The float versions, inline in MSL's <math.h>. */
inline float sinf(float x) { return (float)sin(x); }
inline float cosf(float x) { return (float)cos(x); }
inline float tanf(float x) { return (float)tan(x); }
inline float asinf(float x) { return (float)asin(x); }
inline float atanf(float x) { return (float)atan(x); }
inline float atan2f(float y, float x) { return (float)atan2(y, x); }
inline float fabsf(float x) { return (float)__fabs(x); } /* __fabs: the fabs instruction */

#endif /* GAME_TYPES_MATH_FNS_H */
