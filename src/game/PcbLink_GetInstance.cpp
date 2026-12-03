extern "C" {
extern char lbl_8039FD04[];
void DebugPrintf(const char *fmt, ...);
}

#define CLBUTTONLAMP_CTOR
#include "game/types/clButtonLamp.h"

extern "C" clButtonLamp *g_pcbLink;

extern "C" clButtonLamp *PcbLink_GetInstance(void) {
    if (g_pcbLink == 0) {
        g_pcbLink = new clButtonLamp;
    }
    return g_pcbLink;
}
