#ifndef GAME_TYPES_MJOBJ_H
#define GAME_TYPES_MJOBJ_H

#include "game/types/HSD_JObj.h"

/* model.cpp's joint class: a joint with an RGBA colour. */
typedef struct MJObj {
    struct HSD_JObj jobj;
    unsigned char rgba[4];
} MJObj;

#endif /* GAME_TYPES_MJOBJ_H */
