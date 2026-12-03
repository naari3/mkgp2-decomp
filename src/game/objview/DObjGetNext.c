#include "game/types/HSD_DObj.h"

HSD_DObj *DObjGetNext(HSD_DObj *dobj) {
    if (dobj != 0) {
        return dobj->next;
    }
    return 0;
}
