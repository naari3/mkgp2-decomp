/* .rodata 0x803F1020..0x803F1070: the tail of KartAlertPanel.cpp's .rodata.
 * Built from literals in the unit, "Super Star Stop" comes out in front of
 * "Super Star Restart" and the two counter class names (RTTI names of a
 * clFloatCounter whose table the original unit emitted) are missing, so these
 * stay here and the unit names them (docs/thread_tips.md). */
#include "game/autodata.h"

const char lbl_803F1020[] = "Super Star Restart\n";
const char KartAlertPanel_rodata_803F1034[20] = "Super Star Stop\n";
const char lbl_803F1048[20] = "clCounterInterface";
const char lbl_803F105C[] = "clFloatCounter";
