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

extern "C" const unsigned char g_lamp0StatusBit, g_lamp1StatusBit;
extern "C" void StatusOutput_Update(clButtonLamp *self) {
    unsigned char on, off;
    int frame;
    if (self->enabled) {
        frame = self->frame;
        switch (self->mode[0]) {
        case 1: self->out[0] = 1; break;
        case 2: if (frame % 10 == 0) self->out[0] = !self->out[0]; break;
        case 3: if (frame % 4 == 0) self->out[0] = !self->out[0]; break;
        case 4: self->out[0] = !self->out[0]; break;
        case 0:
        default: self->out[0] = 0; break;
        }
        switch (self->mode[1]) {
        case 1: self->out[1] = 1; break;
        case 2: if (frame % 10 == 0) self->out[1] = !self->out[1]; break;
        case 3: if (frame % 4 == 0) self->out[1] = !self->out[1]; break;
        case 4: self->out[1] = !self->out[1]; break;
        case 0:
        default: self->out[1] = 0; break;
        }
        on = 0; off = 0;
        /* fakematch (branch layout): each output adds its bit to one of the
         * two masks; the gotos keep that an if/else with one test.
         * natural: if (self->out[0]) on |= g_lamp0StatusBit;
         *          else off |= g_lamp0StatusBit;   (and the same for out[1])
         * Tried 12-24 (target 150 lines): the plain if/else is compiled as
         * two tests of the same byte, one per mask, with a `clrlwi` after
         * each `or` (154 lines); the same with the test inverted or `!= 0`
         * and braces (156), with the masks declared on two lines (154),
         * as a switch on the byte (152), and as `(out ? on : off) |= bit`
         * (155).
         * 12-25 (fable thread), whole unit, target 207 lines: the masks as
         * int or unsigned int 209 (still two tests, the clrlwi moves to the
         * call arguments), as signed char 213; `out ? (on |= bit) : (off |=
         * bit);` as a statement 211; an inline taking both masks by
         * reference 211; `*(out ? &on : &off) |= bit` through an inline
         * 212; `else if (!out)` 209; `out == 1` 213. The target sets the
         * first bit with a plain load into the mask register (`on = bit`),
         * which the first `|=` on a zero mask also gives.
         * 12-25, search over 9100 forms (both lamps in a loop, an inline per
         * lamp by reference or pointer, a small mask class, mask types,
         * operand and declaration orders): 12 instruction lines at best
         * (a switch on the byte), 20 for the plain if/else. */
        if (!self->out[0]) goto output0_off;
        on |= g_lamp0StatusBit;
        goto output0_done;
    output0_off:
        off |= g_lamp0StatusBit;
    output0_done:;
        if (!self->out[1]) goto output1_off;
        on |= g_lamp1StatusBit;
        goto output1_done;
    output1_off:
        off |= g_lamp1StatusBit;
    output1_done:;
        if (StrPcb_GetInstance()) {
            if (on) StrPcb_SetStatusBits(StrPcb_GetInstance(), on, self->status);
            if (off) StrPcb_ClearStatusBits(StrPcb_GetInstance(), off);
        }
        self->frame++;
        if (self->frame >= 60) self->frame = 0;
    }
}



extern "C" { clButtonLamp *g_buttonLamp; }

/* The destructor (expanded here): lamps off, then the "_dt" message. */
static inline void DeleteButtonLamp(void *p) {
    if (p != 0) {
        if (StrPcb_GetInstance() != 0) {
            StrPcb_ClearStatusBits(StrPcb_GetInstance(), 0xC);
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
