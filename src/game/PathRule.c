#include "game/types/KartCond.h"
#include "game/types/PathVariantEntry.h"

extern PathVariantEntry lbl_804E3C5C[];

int PathRule_GetPath(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E3C5C[idx].variantB;
}

int PathRule_GetKind(int idx) {
    if (idx < 0) {
        return -1;
    }
    return lbl_804E3C5C[idx].variantA;
}
