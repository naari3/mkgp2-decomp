/*
 * HUD manager: forward the lap scale to the slot 5 part @ 0x80253EC4..0x80253F2C.
 */

#include "game/HudManager.h"

extern "C" {
extern char HudManagerLap_data_806D0A48[8];
extern char s_clCDispInterface[8];
void *__dynamic_cast(void *p, int offset, void *from, void *to, int rethrow);
void SetLapTime__9clRecDispFif(void *part, int lap, float v);
}

void HudManager::SetLapScale(float v) {
    lapScale = v;
    if (parts[5]) {
        SetLapTime__9clRecDispFif(__dynamic_cast(parts[5], 0, HudManagerLap_data_806D0A48, s_clCDispInterface, 0), lap - 1, v);
    }
}
