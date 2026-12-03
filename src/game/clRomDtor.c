#include "game/types/c_region.h"
C_REGION_BEGIN
/* Observed list-owner layout only; no virtual base or exception specification. */
C_REGION_END
#pragma cplusplus on

#include "game/types/clRom.h"

extern "C" {
extern clRom *g_romListHead;
extern clRom *g_romListTail;
extern unsigned int g_romActiveCount;
void HSD_ArchiveFree(void *);
void HSD_Free(void *);
}
void operator delete(void *);

clRom::~clRom() {
    --g_romActiveCount;
    if (archive != 0) {
        if (rawBlock == 0) HSD_ArchiveFree(archive);
        else HSD_Free(archive);
    }
    if (previous == 0) g_romListHead = next;
    else previous->next = next;
    if (next == 0) g_romListTail = previous;
    else next->previous = previous;
}

