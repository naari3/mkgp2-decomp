#include "game/types/HSD_DObj.h"

struct HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    if (dobj != 0) {
        return dobj->mobj;
    }
    return 0;
}
