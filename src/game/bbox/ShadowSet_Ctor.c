#include "game/types/Vec3.h"

#include "game/types/BBox.h"

extern int g_bboxNodeCount;

BBox *__ct__9ShadowSetFv(BBox *box) {
    g_bboxNodeCount++;
    box->min.x = 0.0f;
    box->min.y = 0.0f;
    box->min.z = 0.0f;
    box->max.x = 0.0f;
    box->max.y = 0.0f;
    box->max.z = 0.0f;
    box->x28 = 0;
    box->x2c = 0;
    box->x30 = 0;
    box->x34 = 0;
    box->x38 = 0;
    return box;
}
