#include <dolphin/types.h>
/* cobj.c's own .sdata2 pool, still a unit of its own: compiled into cobj.c
 * the pool comes out 0.0f, 1.0f, u32/s32 magic, deg2rad, 0.5 (with
 * makeProjectionMtx/setupOffscreenCamera/setupNormalCamera as plain statics
 * before setupTopHalfCamera, as in melee), but the target starts with 0.5.
 * melee's HSD_CObjEraseScreen (first in its file) would put 0.5 first, but
 * it also has 0.5F, which the target pool lacks (lane 1, 12-23). */
const double lbl_806DCC08 = 0.5;
const float lbl_806DCC10 = 0.0f;
const float lbl_806DCC14 = 1.0f;
const double lbl_806DCC18 = 4503599627370496.0;
const double lbl_806DCC20 = 4503601774854144.0;
const double lbl_806DCC28 = 0.01745329238474369;
const float lbl_806DCC30 = 2.0f;
const float lbl_806DCC34 = -1.0f;
const float lbl_806DCC38 = 1.5707963267948966f;
const float lbl_806DCC3C = -1.5707963267948966f;
const double lbl_806DCC40 = 1.0;
const double lbl_806DCC48 = 0.0001;
const double lbl_806DCC50 = 3.0;
