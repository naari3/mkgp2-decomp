#include "game/types/KartCond.h"
#include "game/types/PathVariantEntry.h"

extern PathVariantEntry g_pathRules[];

int PathRule_GetPath(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_pathRules[idx].variantB;
}

int PathRule_GetKind(int idx) {
    if (idx < 0) {
        return -1;
    }
    return g_pathRules[idx].variantA;
}
