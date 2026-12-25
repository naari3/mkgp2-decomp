#ifndef GAME_TYPES_MATH_FNS_H
#define GAME_TYPES_MATH_FNS_H

/* The double-precision libm functions the game units call, as MSL's
 * <math.h> declares them (MSL is not on their include path); the runtime
 * library defines them. */
#ifdef __cplusplus
extern "C" {
#endif

double sin(double x);
double cos(double x);
double tan(double x);
double atan(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_MATH_FNS_H */
