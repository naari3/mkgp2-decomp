#include "game/types/Normal3DView.h"

/* Archive_GetRootJObj: the model's root joint. */
HSD_JObj *Archive_GetRootJObj(Normal3DView *archive) {
    HSD_JObj *root = archive->root;
    if (root != 0) return root;
    return 0;
}
