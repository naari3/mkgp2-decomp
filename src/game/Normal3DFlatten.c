/* Observed HSD_JObj links; no complete SDK layout is implied. */
#include "game/types/HSD_JObj.h"

int clNormal3D_FlattenJObjTree(HSD_JObj* jobj, HSD_JObj** table, int index)
{
    HSD_JObj* child;
    if (jobj != 0) {
        table[index++] = jobj;
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != 0; child = child->next) {
                index = clNormal3D_FlattenJObjTree(child, table, index);
            }
        }
    }
    return index;
}
