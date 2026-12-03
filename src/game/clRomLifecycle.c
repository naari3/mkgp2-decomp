/* clRom list maintenance: purge all, release one reference. */
struct clRom;
extern "C" {
extern clRom* g_romListHead;
extern clRom* g_romListTail;
extern int g_romActiveCount;
void HSD_ArchiveFree(void* archive);
void HSD_Free(void* block);
}

#include "game/types/clRom.h"

/* inlined into the deletes below; out of line in clRomDtor.c */
inline clRom::~clRom()
{
    --g_romActiveCount;
    if (archive != 0) {
        if (rawBlock == 0) {
            HSD_ArchiveFree(archive);
        } else {
            HSD_Free(archive);
        }
    }
    if (previous == 0) {
        g_romListHead = next;
    } else {
        previous->next = next;
    }
    if (next == 0) {
        g_romListTail = previous;
    } else {
        next->previous = previous;
    }
}

extern "C" int clRom_PurgeAll(void)
{
    int count = 0;
    clRom* cursor = g_romListHead;
    while (cursor != 0) {
        clRom* next = cursor->next;
        delete cursor;
        cursor = next;
        ++count;
    }
    return count;
}

extern "C" void clRom_Release(clRom* self)
{
    if (self != 0) {
        --self->references;
        if (self->references <= 0) {
            delete self;
        }
    }
}
