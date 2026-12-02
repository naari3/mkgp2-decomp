/* LinkedNode_GetField10_OrFallback: the first child of `target`, or of the
 * model's root joint (at 0x2C of the model object) when target is null. */
#include "game/types/HSD_JObj.h"

typedef struct JObjModel {
    char pad_00[0x2C];
    HSD_JObj *root;  /* 0x2C */
} JObjModel;

HSD_JObj *LinkedNode_GetField10_OrFallback(JObjModel *self, HSD_JObj *target)
{
    if (target == 0) {
        target = self->root;
    }
    if (target == 0) {
        return 0;
    }
    return target->child;
}
