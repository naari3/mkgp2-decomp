/*
 * The button lamps (clButtonLamp, types/clButtonLamp.h), 0x801DABFC..
 * 0x801DAF38: Update (steady and blinking modes), then the
 * singleton g_buttonLamp's Destroy and GetInstance, which end
 * the unit.
 */
extern "C" {
#include "game/types/operator_new.h"
#include "game/Debug.h"
}

#include "game/types/clButtonLamp.h"
#include "game/StrPcbDevice.h"

/* The PCB status bit of each lamp. */
static const unsigned char s_lamp0StatusBit = 0x04;
static const unsigned char s_lamp1StatusBit = 0x08;

void clButtonLamp::Update() {
    unsigned char on, off;
    int frame;
    if (this->enabled) {
        frame = this->frame;
        switch (this->mode[0]) {
        case LAMP_ON:
            this->out[0] = 1;
            break;
        case LAMP_BLINK_SLOW:
            if (frame % 10 == 0) {
                this->out[0] = !this->out[0];
            }
            break;
        case LAMP_BLINK_FAST:
            if (frame % 4 == 0) {
                this->out[0] = !this->out[0];
            }
            break;
        case LAMP_FLICKER:
            this->out[0] = !this->out[0];
            break;
        case LAMP_OFF:
        default:
            this->out[0] = 0;
            break;
        }
        switch (this->mode[1]) {
        case LAMP_ON:
            this->out[1] = 1;
            break;
        case LAMP_BLINK_SLOW:
            if (frame % 10 == 0) {
                this->out[1] = !this->out[1];
            }
            break;
        case LAMP_BLINK_FAST:
            if (frame % 4 == 0) {
                this->out[1] = !this->out[1];
            }
            break;
        case LAMP_FLICKER:
            this->out[1] = !this->out[1];
            break;
        case LAMP_OFF:
        default:
            this->out[1] = 0;
            break;
        }
        on = 0;
        off = 0;
        if (this->out[0]) {
            on |= s_lamp0StatusBit;
        } else {
            off |= s_lamp0StatusBit;
        }
        if (this->out[1]) {
            on |= s_lamp1StatusBit;
        } else {
            off |= s_lamp1StatusBit;
        }
        if (StrPcb_GetInstance()) {
            if (on) {
                StrPcb_GetInstance()->SetStatusBits(on, this->status);
            }
            if (off) {
                StrPcb_GetInstance()->ClearStatusBits(off);
            }
        }
        this->frame++;
        if (this->frame >= 60) {
            this->frame = 0;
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
        delete p;
    }
}

void clButtonLamp::Destroy(void) {
    if (g_buttonLamp != 0) {
        DeleteButtonLamp(g_buttonLamp);
        g_buttonLamp = 0;
    }
}

clButtonLamp *clButtonLamp::GetInstance(void) {
    if (g_buttonLamp == 0) {
        g_buttonLamp = new clButtonLamp;
    }
    return g_buttonLamp;
}
