
#include "game/types/HSD_JObj.h"

int clNormal3D_CountJObjs(void *self, HSD_JObj *jobj, int count)
{
    HSD_JObj *child;

    if (jobj != 0) {
        count++;
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != 0; child = child->next) {
                count = clNormal3D_CountJObjs(self, child, count);
            }
        }
    }
    return count;
}
