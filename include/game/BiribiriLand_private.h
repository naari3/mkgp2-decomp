#ifndef GAME_BIRIBIRILAND_PRIVATE_H
#define GAME_BIRIBIRILAND_PRIVATE_H
#include "game/MathInline.h"
#include "game/types/Vec.h"

typedef struct BiribiriObstacle {
    Vec a, b, center, direction;
    float phase;
    unsigned char hit;
    unsigned char pad[3];
} BiribiriObstacle;
typedef struct BiribiriObstacles {
    void *model[7];
    BiribiriObstacle obstacles[9];
} BiribiriObstacles;
typedef struct BiribiriLightInfo {
    unsigned char pad[0x30];
    void (*release)(void *);
    void (*destroy)(void *);
} BiribiriLightInfo;
/* The course light (HSD_LObj), seen as its class pointer and reference count. */
typedef struct HSD_LObj {
    BiribiriLightInfo *info;
    unsigned short references;
} BiribiriLight;
#endif
