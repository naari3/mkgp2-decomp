/* LinkedNode_GetField10_OrFallback: the first child of `target`, or of the
 * model's root joint (at 0x2C of the model object) when target is null. */
#include "game/types/Normal3DView.h"

HSD_JObj *LinkedNode_GetField10_OrFallback(Normal3DView *self, HSD_JObj *target)
{
    if (target == 0) {
        target = self->jobj;
    }
    if (target == 0) {
        return 0;
    }
    return target->child;
}
