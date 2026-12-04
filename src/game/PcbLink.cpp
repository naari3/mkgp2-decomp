/*
 * The clButtonLamp singleton g_pcbLink (types/clButtonLamp.h),
 * 0x801DAE54..0x801DAF38: PcbLink_Destroy, then PcbLink_GetInstance.
 * Joined 12-04 from PcbLink_Destroy.c and PcbLink_GetInstance.cpp.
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

extern "C" clButtonLamp *g_pcbLink;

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
