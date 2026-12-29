/*
 * 0x80169978..0x80169DF0: the rumble (lamp) controller: mode set / reset,
 * the per-frame update, shutdown and the lazy init of g_rumble.
 */

#include "game/types/RumbleState.h"
#include "game/StrPcbDevice.h"
#include "game/types/clButtonLamp.h"
#include "game/Rumble.h"
#include "game/types/operator_new.h"

extern "C" {
RumbleState *g_rumble;
}

inline void RumbleState::operator delete(void *p) {
    ::operator delete(p);
}

/* Sends the two outputs to the lamps: through the JVS button lamps, or as
 * status bits 4 and 8 of the STR PCB. */
inline void RumbleState::Apply() {
    if (useJvs) {
        clButtonLamp::GetInstance()->SetLamp0(out[0]);
        clButtonLamp::GetInstance()->SetLamp1(out[1]);
        clButtonLamp::GetInstance()->Update();
    } else {
        unsigned char on = 0, off = 0;
        if (out[0]) {
            on |= STRPCB_LAMP_BLUE;
        }
        if (!out[0]) {
            off |= STRPCB_LAMP_BLUE;
        }
        if (out[1]) {
            on |= STRPCB_LAMP_RED;
        }
        if (!out[1]) {
            off |= STRPCB_LAMP_RED;
        }
        if (StrPcb_GetInstance()) {
            if (on) {
                StrPcb_GetInstance()->SetStatusBits(on, 0);
            }
            if (off) {
                StrPcb_GetInstance()->ClearStatusBits(off);
            }
        }
    }
}

inline RumbleState::~RumbleState() {
    out[0] = base[0];
    out[1] = base[1];
    Apply();
}

/*
 * InitRumbleController @ 0x80169D60 (size 0x90).
 *
 * Lazy-init for the global rumble controller state buffer (`g_rumble`,
 * .sbss). On first call, allocates a 0x20 byte buffer with new, stores
 * useJvs and clears both channels (the unrolled channel
 * loop gives the target's mixed byte/word store order). Returns 1 if the
 * buffer is (now) non-NULL, otherwise 0.
 */
int InitRumbleController(int useJvs) {
    RumbleState *p;
    if (g_rumble == 0) {
        p = new RumbleState;
        if (p != 0) {
            p->useJvs = useJvs;
            for (int i = 0; i < 2; i++) {
                p->base[i] = 0;
                p->out[i] = 0;
                p->mode[i] = RUMBLE_STEADY;
                p->duration[i] = 0;
                p->timer[i] = 0;
            }
        }
        g_rumble = p;
    }
    if (g_rumble != 0) {
        return 1;
    }
    return 0;
}

extern "C" void DestroyRumbleController(void) {
    if (g_rumble) {
        delete g_rumble;
        g_rumble = 0;
    }
}

/* One frame of each channel's pattern (flash once, blink every 10 or 4
 * frames, flicker every frame, or steady at its base); a pattern with a
 * duration returns to steady when it runs out (a negative duration never
 * does). */
void RumbleState::Tick() {
    for (int ch = 0; ch < 2; ++ch) {
        switch (this->mode[ch]) {
        case RUMBLE_FLASH:
            this->out[ch] = !this->out[ch];
            this->mode[ch] = RUMBLE_STEADY;
            break;
        case RUMBLE_BLINK_SLOW:
            if (this->timer[ch] % 10 == 0) {
                this->out[ch] = !this->out[ch];
            }
            break;
        case RUMBLE_BLINK_FAST:
            if (this->timer[ch] % 4 == 0) {
                this->out[ch] = !this->out[ch];
            }
            break;
        case RUMBLE_FLICKER:
            this->out[ch] = !this->out[ch];
            break;
        default:
            this->out[ch] = this->base[ch];
            break;
        }
        if (this->mode[ch]) {
            ++this->timer[ch];
            if (this->duration[ch] >= 0 && this->timer[ch] >= this->duration[ch]) {
                this->mode[ch] = RUMBLE_STEADY;
            }
        }
    }
    this->Apply();
}

extern "C" void RumbleUpdate(void) {
    if (g_rumble) {
        g_rumble->Tick();
    }
}

/* Sets channel ch (0 or 1) steady on or off. */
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
    r->mode[ch] = RUMBLE_STEADY;
    r->duration[ch] = 0;
    r->timer[ch] = 0;
}

/* Starts pattern mode (RUMBLE_*) on channel ch for duration frames, -1 for no
 * end. A flash lasts one frame. */
void SetRumbleMode(unsigned int ch, unsigned int mode, int duration) {
    RumbleState *r = g_rumble;
    if (r == 0) {
        return;
    }
    if (ch >= 2) {
        return;
    }
    if (mode >= RUMBLE_MODE_COUNT) {
        return;
    }
    r->mode[ch] = mode;
    r->duration[ch] = duration;
    r->timer[ch] = 0;
    if (r->mode[ch] == RUMBLE_STEADY) {
        r->duration[ch] = 0;
    } else if (r->mode[ch] == RUMBLE_FLASH) {
        r->duration[ch] = 1;
    }
}
