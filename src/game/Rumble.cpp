/*
 * 0x80169978..0x80169DF0: the rumble (lamp) controller: mode set / reset,
 * the per-frame update, shutdown and the lazy init of g_rumble.
 */

#include "game/types/RumbleState.h"
#include "game/StrPcbDevice.h"
#include "game/types/clButtonLamp.h"
#include "game/Rumble.h"

extern "C" {
RumbleState *g_rumble;
#include "game/MemoryManager_Alloc.h"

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
}

static inline void RumbleApply(RumbleState *r) {
    if (r->useJvs) {
        clButtonLamp_GetInstance()->SetLamp0(r->out[0]);
        clButtonLamp_GetInstance()->SetLamp1(r->out[1]);
        StatusOutput_Update(clButtonLamp_GetInstance());
    } else {
        unsigned char on = 0, off = 0;
        if (r->out[0]) {
            on |= 4;
        }
        if (!r->out[0]) {
            off |= 4;
        }
        if (r->out[1]) {
            on |= 8;
        }
        if (!r->out[1]) {
            off |= 8;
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
    RumbleApply(this);
}
inline void RumbleState::operator delete(void *p) {
    MemoryManager_TimedFree(p);
}

static inline void Rumble_Tick(RumbleState *r) {
    int ch;
    /* r->mode[ch], r->timer[ch], r->duration[ch] compile differently (tried
     * 2026-12-25): the cursor is the original's. */
    for (ch = 0; ch < 2; ++ch) {
        switch (r->mode[ch]) {
        case RUMBLE_FLASH:
            r->out[ch] = !r->out[ch];
            r->mode[ch] = RUMBLE_STEADY;
            break;
        case RUMBLE_BLINK_SLOW:
            if (r->timer[ch] % 10 == 0) {
                r->out[ch] = !r->out[ch];
            }
            break;
        case RUMBLE_BLINK_FAST:
            if (r->timer[ch] % 4 == 0) {
                r->out[ch] = !r->out[ch];
            }
            break;
        case RUMBLE_FLICKER:
            r->out[ch] = !r->out[ch];
            break;
        default:
            r->out[ch] = r->base[ch];
            break;
        }
        if (r->mode[ch]) {
            ++r->timer[ch];
            if (r->duration[ch] >= 0 && r->timer[ch] >= r->duration[ch]) {
                r->mode[ch] = RUMBLE_STEADY;
            }
        }
    }
    RumbleApply(r);
}

extern "C" void RumbleUpdate(void) {
    if (g_rumble) {
        Rumble_Tick(g_rumble);
    }
}

extern "C" void DestroyRumbleController(void) {
    if (g_rumble) {
        delete g_rumble;
        g_rumble = 0;
    }
}

extern "C" {
/*
 * InitRumbleController @ 0x80169D60 (size 0x90).
 *
 * Lazy-init for the global rumble controller state buffer (`g_rumble`,
 * .sbss). On first call, allocates a 0x20 byte buffer via Alloc(), stores
 * useJvs and clears both channels (the unrolled channel
 * loop gives the target's mixed byte/word store order). Returns 1 if the
 * buffer is (now) non-NULL, otherwise 0.
 */

int InitRumbleController(int useJvs) {
    RumbleState *p;
    int i;
    if (g_rumble == 0) {
        p = (RumbleState *)Alloc(sizeof(RumbleState));
        if (p != 0) {
            p->useJvs = useJvs;
            for (i = 0; i < 2; i++) {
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
}
