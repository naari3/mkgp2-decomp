/*
 * 0x80169978..0x80169A14: rumble controller mode set / reset. The state
 * buffer lives in g_rumble and is allocated by InitRumbleController.
 */

#include "game/types/RumbleState.h"

extern "C" {
extern RumbleState *g_rumble;


void SetRumbleMode(unsigned int ch, unsigned int mode, int duration) {
    RumbleState *r = g_rumble;
    if (r == 0) {
        return;
    }
    if (ch >= 2) {
        return;
    }
    if (mode >= 5) {
        return;
    }
    r->mode[ch] = mode;
    r->duration[ch] = duration;
    r->timer[ch] = 0;
    if (r->mode[ch] == 0) {
        r->duration[ch] = 0;
    } else if (r->mode[ch] == 1) {
        r->duration[ch] = 1;
    }
}

void SetRumbleOutput(unsigned int ch, bool on) {
    RumbleState *r = g_rumble;
    if (r == 0) {
        return;
    }
    if (ch >= 2) {
        return;
    }
    r->base[ch] = on;
    r->out[ch] = on;
    r->mode[ch] = 0;
    r->duration[ch] = 0;
    r->timer[ch] = 0;
}

}
