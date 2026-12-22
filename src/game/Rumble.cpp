/*
 * 0x80169978..0x80169DF0: the rumble (lamp) controller: mode set / reset,
 * the per-frame update, shutdown and the lazy init of g_rumble.
 */

#include "game/types/RumbleState.h"
#include "game/types/clButtonLamp.h"
#include "game/Rumble.h"

extern "C" {
RumbleState *g_rumble;
extern void *Alloc(int size);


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

extern "C" {
void *StrPcb_GetInstance();
void StrPcb_SetStatusBits(void *, unsigned char, int);
void StrPcb_ClearStatusBits(void *, unsigned char);
void MemoryManager_TimedFree(void *);
}
static inline void RumbleApply(RumbleState *r) {
    if (r->useJvs) {
        PcbLink_GetInstance()->SetLamp0(r->out[0]);
        PcbLink_GetInstance()->SetLamp1(r->out[1]);
        StatusOutput_Update(PcbLink_GetInstance());
    } else {
        unsigned char on = 0, off = 0;
        if (r->out[0]) on |= 4;
        if (!r->out[0]) off |= 4;
        if (r->out[1]) on |= 8;
        if (!r->out[1]) off |= 8;
        if (StrPcb_GetInstance()) {
            if (on) StrPcb_SetStatusBits(StrPcb_GetInstance(), on, 0);
            if (off) StrPcb_ClearStatusBits(StrPcb_GetInstance(), off);
        }
    }
}

inline RumbleState::~RumbleState() {
    out[0] = base[0];
    out[1] = base[1];
    RumbleApply(this);
}
inline void RumbleState::operator delete(void *p) { MemoryManager_TimedFree(p); }

#pragma push
#pragma exceptions on
extern "C" void RumbleUpdate(void) {
    int ch;
    RumbleState *cursor;
    RumbleState *r = g_rumble;
    if (!r) return;
    for (ch = 0, cursor = r; ch < 2; cursor = (RumbleState *)((char *)cursor + 4), ++ch) {
        switch (cursor->mode[0]) {
        case 1: r->out[ch] = !r->out[ch]; cursor->mode[0] = 0; break;
        case 2: if (cursor->timer[0] % 10 == 0) r->out[ch] = !r->out[ch]; break;
        case 3: if (cursor->timer[0] % 4 == 0) r->out[ch] = !r->out[ch]; break;
        case 4: r->out[ch] = !r->out[ch]; break;
        default: r->out[ch] = r->base[ch]; break;
        }
        if (cursor->mode[0]) {
            ++cursor->timer[0];
            if (cursor->duration[0] >= 0 && cursor->timer[0] >= cursor->duration[0]) cursor->mode[0] = 0;
        }
    }
    RumbleApply(r);
}
#pragma pop

#pragma push
#pragma exceptions on
extern "C" void DestroyRumbleController(void) {
    if (g_rumble) {
        delete g_rumble;
        g_rumble = 0;
    }
}
#pragma pop

#pragma push
#pragma exceptions on
extern "C" {
/*
 * InitRumbleController @ 0x80169D60 (size 0x90).
 *
 * Lazy-init for the global rumble controller state buffer (`g_rumble`,
 * .sbss). On first call, allocates a 0x20 byte buffer via Alloc(), stores
 * the device id in useJvs and clears both channels (the unrolled channel
 * loop gives the target's mixed byte/word store order). Returns 1 if the
 * buffer is (now) non-NULL, otherwise 0.
 *
 * Singleton dtk reversed-extab group `auto_InitRumbleController_text` --
 * the function has an extab/extabindex entry (Large-Frame flag, saved
 * GPR range r31). #pragma exceptions on/reset wraps the function so CW
 * auto-emits the extab/extabindex entry (same pattern as AI_GetYaw.c,
 * GetCourseSectionType.c).
 */

int InitRumbleController(int deviceId) {
    RumbleState *p;
    int i;
    if (g_rumble == 0) {
        p = (RumbleState *)Alloc(sizeof(RumbleState));
        if (p != 0) {
            p->useJvs = deviceId;
            for (i = 0; i < 2; i++) {
                p->base[i] = 0;
                p->out[i] = 0;
                p->mode[i] = 0;
                p->duration[i] = 0;
                p->timer[i] = 0;
            }
        }
        g_rumble = p;
    }
    if (g_rumble != 0) return 1;
    return 0;
}
#pragma pop
}
