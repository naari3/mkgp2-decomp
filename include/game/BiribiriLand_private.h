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
    struct clNormal3D *model[7];
    BiribiriObstacle obstacles[9];
    void DestroyObstacles();
    unsigned char CheckHit(Vec *pos);
    void DrawObstacles();
} BiribiriObstacles;
#include "game/types/HSD_ClassInfo.h"
/* The course light (HSD_LObj), seen as its class pointer and reference count. */
typedef struct HSD_LObj {
    HSD_ClassInfo *info;
    unsigned short references;
} BiribiriLight;
#endif
