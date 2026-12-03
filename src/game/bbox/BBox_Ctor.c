#include "game/types/Vec3.h"

#include "game/types/BBox.h"

extern int g_bboxNodeCount;
extern void BBox_SetBounds(BBox *box, Vec3 *min, Vec3 *max);

BBox *__ct__4BBoxFP4Vec3P4Vec3P4BBoxi(BBox *box, Vec3 *min, Vec3 *max, int a, int b) {
    g_bboxNodeCount++;
    box->min.x = 0.0f;
    box->min.y = 0.0f;
    box->min.z = 0.0f;
    box->max.x = 0.0f;
    box->max.y = 0.0f;
    box->max.z = 0.0f;
    box->x28 = b;
    box->x2c = a;
    box->x30 = 0;
    box->x34 = 0;
    box->x38 = 0;
    BBox_SetBounds(box, min, max);
    return box;
}
