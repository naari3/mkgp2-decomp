#ifndef GAME_FACEROTMTX_H
#define GAME_FACEROTMTX_H

/* The rotation the face effects (FaceEffect, EnmyFaceEffect) build for
 * their sprites from three angles in degrees, through the sine / cosine
 * tables. Only the entries below are written; the caller sets the rest.
 * In its own header so that only its users carry the inline. */

#include "game/LUT_Trig.h"

static inline void FaceEffect_RotMtx(float rot[3][4], float rx, float ry, float rz)
{
    float cx = LUTTrig_CosDeg(rx);
    float sx = LUTTrig_SinDeg(rx);
    float cy = LUTTrig_CosDeg(ry);
    float sy = LUTTrig_SinDeg(ry);
    float cz = LUTTrig_CosDeg(rz);
    float sz = LUTTrig_SinDeg(rz);
    rot[1][1] = cx;
    rot[2][2] = cx;
    rot[2][1] = -sx;
    rot[1][2] = sx;
    rot[0][0] = cy;
    rot[2][2] *= cy;
    rot[2][0] = sy;
    rot[0][2] = -sy;
    rot[0][0] *= cz;
    rot[1][1] *= cz;
    rot[1][0] = -sz;
    rot[0][1] = sz;
}

#endif /* GAME_FACEROTMTX_H */
