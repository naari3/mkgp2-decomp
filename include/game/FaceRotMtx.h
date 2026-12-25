#ifndef GAME_FACEROTMTX_H
#define GAME_FACEROTMTX_H

/* The rotation the face effects (FaceEffect, EnmyFaceEffect) build for
 * their sprites from three angles in degrees, through the sine / cosine
 * tables. Only the entries below are written; the caller sets the rest.
 * In its own header so that only its users carry the inline. */

#include "game/LUT_Trig.h"

static inline void FaceEffect_RotMtx(float rot[3][4], float rx, float ry, float rz)
{
    float sx = Sinf_LUT_Wrap(rx);
    float cx = Cosf_LUT_Wrap(rx);
    float sy = Sinf_LUT_Wrap(ry);
    float cy = Cosf_LUT_Wrap(ry);
    float sz = Sinf_LUT_Wrap(rz);
    float cz = Cosf_LUT_Wrap(rz);
    rot[1][1] = sx;
    rot[2][2] = sx;
    rot[2][1] = -cx;
    rot[1][2] = cx;
    rot[0][0] = sy;
    rot[2][2] *= sy;
    rot[2][0] = cy;
    rot[0][2] = -cy;
    rot[0][0] *= sz;
    rot[1][1] *= sz;
    rot[1][0] = -cz;
    rot[0][1] = cz;
}

#endif /* GAME_FACEROTMTX_H */
