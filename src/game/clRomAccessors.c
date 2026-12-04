#include "game/types/c_region.h"
C_REGION_BEGIN
/* Observed link fields only; these are not complete SDK object layouts. */
typedef struct JObjLinkView {
    unsigned char pad00[8];
    struct JObjLinkView* next;
    unsigned char pad0C[4];
    struct JObjLinkView* child;
} JObjLinkView;

typedef struct DObjLinkView {
    unsigned char pad00[4];
    struct DObjLinkView* next;
} DObjLinkView;

extern unsigned int g_romActiveCountPeak;

JObjLinkView* JObj_GetNext(JObjLinkView* self)
{
    if (self == 0) {
        return 0;
    }
    return self->next;
}

JObjLinkView* JObj_GetChild(JObjLinkView* self)
{
    if (self == 0) {
        return 0;
    }
    return self->child;
}

DObjLinkView* DObj_GetNext(DObjLinkView* self)
{
    if (self != 0) {
        return self->next;
    }
    return 0;
}

unsigned int clRom_GetActiveCount(void)
{
    return g_romActiveCountPeak;
}

C_REGION_END
#pragma cplusplus on

#include "game/types/clRom.h"

extern "C" void *Archive_GetCurrent(clRom *self) {
    return self->archive;
}

#pragma push
#pragma exceptions on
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
#pragma pop
