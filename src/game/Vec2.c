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

#include "game/types/Vec3.h"

extern float LUT_Sine(float angle);
extern float LUT_Cosine(float angle);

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
