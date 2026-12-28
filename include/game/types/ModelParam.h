#ifndef GAME_TYPES_MODELPARAM_H
#define GAME_TYPES_MODELPARAM_H

#include "game/types/Vec.h"

/* Where a placed course model stands and how it is rotated (mapobject.cpp's
 * sPlace_* tables). */
typedef struct ModelParam {
    Vec pos;
    float rotX;
    float rotY;
    float rotZ;
} ModelParam;

#endif /* GAME_TYPES_MODELPARAM_H */
