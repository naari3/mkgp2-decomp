/*
 * HUD_SetRacePosition @ 0x80253E68 (size 0x50, 21 instr).
 *
 * Forward the new race position to the RnkDisp owned by the HUD object at
 * offset 0x20 (a generic class-instance pointer). The __dynamic_cast call
 * looks like a CDispInterface lookup factory: it takes the parent object,
 * an empty key (0), the two sdata __vt__9clCGameKP pointers (HUD_SetRacePosition_data_806D0A50 = clRnkDisp,
 * s_clCDispInterface = clCDispInterface), and another null arg, and returns the
 * RnkDisp slot pointer in r3. That return is then passed to
 * RnkDisp_SetPosition along with the new position value (preserved in r31
 * across the first call).
 *
 * The two sdata labels are referenced via @sda21 (1-instr `li rD, lbl@sda21`)
 * so they must be declared as `extern char lbl_XXX[8]` to keep CW on the
 * SDA21 path (target sdata size = 0x8 each).
 */

#include "game/types/RaceHudSlots.h"

extern char s_clCDispInterface[8];
extern char HUD_SetRacePosition_data_806D0A50[8];
extern void *__dynamic_cast(unsigned int slot, int a2, void *vtable1, void *vtable2, int a5);
extern void RnkDisp_SetPosition(void *disp, int newPosition);

#pragma exceptions on
void HUD_SetRacePosition(RaceHudSlots *hud, int newPosition) {
    void *disp;
    if (hud->rankDisp != 0) {
        disp = __dynamic_cast(hud->rankDisp, 0,
                           HUD_SetRacePosition_data_806D0A50, s_clCDispInterface, 0);
        RnkDisp_SetPosition(disp, newPosition);
    }
}
#pragma exceptions reset
