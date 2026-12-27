/*
 * The button lamps (clButtonLamp, types/clButtonLamp.h), 0x801DABFC..
 * 0x801DAF38: StatusOutput_Update (steady and blinking modes), then the
 * singleton g_buttonLamp's clButtonLamp_Destroy and clButtonLamp_GetInstance, which end
 * the unit.
 */
extern "C" {
#include "game/MemoryManager_Alloc.h"
#include "game/Debug.h"
}

#define CLBUTTONLAMP_CTOR
#include "game/types/clButtonLamp.h"
#include "game/StrPcbDevice.h"

/* The PCB status bit of each lamp. */
static const unsigned char s_lamp0StatusBit = 0x04;
static const unsigned char s_lamp1StatusBit = 0x08;

extern "C" void StatusOutput_Update(clButtonLamp *self) {
    unsigned char on, off;
    int frame;
    if (self->enabled) {
        frame = self->frame;
        switch (self->mode[0]) {
        case LAMP_ON:
            self->out[0] = 1;
            break;
        case LAMP_BLINK_SLOW:
            if (frame % 10 == 0) {
                self->out[0] = !self->out[0];
            }
            break;
        case LAMP_BLINK_FAST:
            if (frame % 4 == 0) {
                self->out[0] = !self->out[0];
            }
            break;
        case LAMP_FLICKER:
            self->out[0] = !self->out[0];
            break;
        case LAMP_OFF:
        default:
            self->out[0] = 0;
            break;
        }
        switch (self->mode[1]) {
        case LAMP_ON:
            self->out[1] = 1;
            break;
        case LAMP_BLINK_SLOW:
            if (frame % 10 == 0) {
                self->out[1] = !self->out[1];
            }
            break;
        case LAMP_BLINK_FAST:
            if (frame % 4 == 0) {
                self->out[1] = !self->out[1];
            }
            break;
        case LAMP_FLICKER:
            self->out[1] = !self->out[1];
            break;
        case LAMP_OFF:
        default:
            self->out[1] = 0;
            break;
        }
        on = 0;
        off = 0;
        if (self->out[0]) {
            on |= s_lamp0StatusBit;
        } else {
            off |= s_lamp0StatusBit;
        }
        if (self->out[1]) {
            on |= s_lamp1StatusBit;
        } else {
            off |= s_lamp1StatusBit;
        }
        if (StrPcb_GetInstance()) {
            if (on) {
                StrPcb_GetInstance()->SetStatusBits(on, self->status);
            }
            if (off) {
                StrPcb_GetInstance()->ClearStatusBits(off);
            }
        }
        self->frame++;
        if (self->frame >= 60) {
            self->frame = 0;
        }
    }
}

extern "C" { clButtonLamp *g_buttonLamp; }

/* The destructor (expanded here): lamps off, then the "_dt" message. */
static inline void DeleteButtonLamp(void *p) {
    if (p != 0) {
        if (StrPcb_GetInstance() != 0) {
            StrPcb_GetInstance()->ClearStatusBits(s_lamp0StatusBit | s_lamp1StatusBit);
        }
        DebugPrintf("clButtonLamp _dt\n");
        MemoryManager_TimedFree(p);
    }
}

extern "C" void clButtonLamp_Destroy(void) {
    if (g_buttonLamp != 0) {
        DeleteButtonLamp(g_buttonLamp);
        g_buttonLamp = 0;
    }
}

extern "C" clButtonLamp *clButtonLamp_GetInstance(void) {
    if (g_buttonLamp == 0) {
        g_buttonLamp = new clButtonLamp;
    }
    return g_buttonLamp;
}
