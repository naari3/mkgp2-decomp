#ifndef ITEM_EFFECT_IMPACT_ARM_PRIVATE_H
#define ITEM_EFFECT_IMPACT_ARM_PRIVATE_H
#include "game/C7ItemCtorPrivate.h"

extern "C" {
extern double sin(double);
extern double cos(double);
}
struct ImpactArmQuat { float x,y,z,w; ~ImpactArmQuat() {} };
static inline float Root(float x) {
    volatile float y;
    if(x>0.0f) {
        double guess=__frsqrte(x);
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        y=(float)(x*guess); return y;
    }
    return x;
}
static inline void Normalize(C7Vec* v) {
    float length=Root(v->z*v->z+(v->x*v->x+v->y*v->y));
    if(length<=0.0f) { v->z=0.0f; v->y=0.0f; v->x=0.0f; }
    else { float inv=1.0f/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}
static inline void NormalizeCopy(C7Vec* v, const C7Vec* src) {
    float x=src->z*src->z+(src->x*src->x+src->y*src->y);
    *v=*src;
    float length=Root(x);
    if(length<=0.0f) {v->z=0.0f;v->y=0.0f;v->x=0.0f;}
    else {float inv=1.0f/length;v->x*=inv;v->y*=inv;v->z*=inv;}
}
#endif
