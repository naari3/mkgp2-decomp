#include "game/types/Entry_806792D8.h"

extern Entry_806792D8 lbl_806792D8[];

int fn_801DC69C(int idx) { return lbl_806792D8[idx].itemUse; }
void fn_801DC6B4(int idx, int v) { lbl_806792D8[idx].itemUse = v; }
int fn_801DC6CC(int idx) { return lbl_806792D8[idx].itemTarget; }
void fn_801DC6E4(int idx, int v) { lbl_806792D8[idx].itemTarget = v; }
int fn_801DC6FC(int idx) { return lbl_806792D8[idx].grantedItem; }
void fn_801DC714(int idx, int v) { lbl_806792D8[idx].grantedItem = v; }
Entry_806792D8 *fn_801DC72C(int idx) { return &lbl_806792D8[idx]; }
