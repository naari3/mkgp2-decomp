/*
 * HUD manager: forward a value to the clCDispInterface part (slot 8)
 * @ 0x80253E18..0x80253E68.
 */

#include "game/HudManager.h"

extern "C" {
extern char HudManagerDisp_data_806D0A58[8];
extern char s_clCDispInterface[8];
void *__dynamic_cast(void *p, int offset, void *from, void *to, int rethrow);
void SetValue__10clCoinDispFi(void *disp, int value);
}

extern "C" void HudManager_SetCoinCount(HudManager *self, int value) {
    if (self->parts[8]) {
        SetValue__10clCoinDispFi(__dynamic_cast(self->parts[8], 0, HudManagerDisp_data_806D0A58, s_clCDispInterface, 0), value);
    }
}
