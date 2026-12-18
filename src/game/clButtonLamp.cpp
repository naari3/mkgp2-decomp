/*
 * The button lamps (clButtonLamp, types/clButtonLamp.h), 0x801DABFC..
 * 0x801DAF38: StatusOutput_Update (steady and blinking modes), then the
 * singleton g_pcbLink's PcbLink_Destroy and PcbLink_GetInstance, which end
 * the unit.
 */
extern "C" {
extern char lbl_8039FCF0[];
extern char lbl_8039FD04[];
void MemoryManager_TimedFree(void *);
void *StrPcb_GetInstance(void);
void StrPcb_ClearStatusBits(void *pcb, int bits);
void DebugPrintf(const char *fmt, ...);
}

#define CLBUTTONLAMP_CTOR
#include "game/types/clButtonLamp.h"

extern "C" const unsigned char lbl_806DA260, lbl_806DA261;
extern "C" void StrPcb_SetStatusBits(void *, int, int);
extern "C" void StrPcb_ClearStatusBits(void *, int);
extern "C" void StatusOutput_Update(clButtonLamp *self) {
    unsigned int on, off;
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
        /* Select exactly one mask for each output before applying both masks. */
        if (!self->out[0]) goto output0_off;
        on |= lbl_806DA260;
        goto output0_done;
    output0_off:
        off |= lbl_806DA260;
    output0_done:;
        if (!self->out[1]) goto output1_off;
        on |= lbl_806DA261;
        goto output1_done;
    output1_off:
        off |= lbl_806DA261;
    output1_done:;
        if (StrPcb_GetInstance()) {
            if ((unsigned char)on) StrPcb_SetStatusBits(StrPcb_GetInstance(), on, self->status);
            if ((unsigned char)off) StrPcb_ClearStatusBits(StrPcb_GetInstance(), off);
        }
        self->frame++;
        if (self->frame >= 60) self->frame = 0;
    }
}



extern "C" { clButtonLamp *g_pcbLink; }

/* The destructor (expanded here): lamps off, then the "_dt" message. */
static inline void DeletePcbLink(void *p) {
    if (p != 0) {
        if (StrPcb_GetInstance() != 0) {
            StrPcb_ClearStatusBits(StrPcb_GetInstance(), 0xC);
        }
        DebugPrintf(lbl_8039FCF0);
        MemoryManager_TimedFree(p);
    }
}

extern "C" void PcbLink_Destroy(void) {
    if (g_pcbLink != 0) {
        DeletePcbLink(g_pcbLink);
        g_pcbLink = 0;
    }
}

extern "C" clButtonLamp *PcbLink_GetInstance(void) {
    if (g_pcbLink == 0) {
        g_pcbLink = new clButtonLamp;
    }
    return g_pcbLink;
}
