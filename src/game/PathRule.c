#include "game/types/Entry_804E3C5C.h"

extern Entry_804E3C5C lbl_804E3C5C[];

int PathRule_GetPath(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E3C5C[idx].f10;
}

int PathRule_GetKind(int idx) {
    if (idx < 0) {
        return -1;
    }
    return lbl_804E3C5C[idx].fC;
}
