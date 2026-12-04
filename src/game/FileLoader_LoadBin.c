/* ---- FileLoader_LoadBin.c ---- */
#include "game/types/clRom.h"

extern int g_romActiveCount;
extern int g_romActiveCountPeak;
extern clRom *g_romListHead;
extern clRom *g_romListTail;
extern char lbl_802E9800[];
extern void *DVDLoad_OpenAllocReadRelocSync(char *path);
extern void DebugPrintf(const char *, ...);

clRom *__ct__5clRomFPCc(clRom *loader, char *path) {
    int attempt;

    g_romActiveCount++;
    if (g_romActiveCountPeak < g_romActiveCount) {
        g_romActiveCountPeak = g_romActiveCount;
    }
    loader->rawBlock = 0;
    loader->references = 1;
    loader->path = path;
    loader->previous = 0;
    loader->next = 0;
    loader->archive = 0;
    attempt = 1;
    while ((loader->archive = DVDLoad_OpenAllocReadRelocSync(path)) == 0) {
        attempt++;
        DebugPrintf(lbl_802E9800, attempt);
    }
    if (g_romListHead == 0) {
        g_romListHead = loader;
        g_romListTail = loader;
    } else {
        loader->previous = g_romListTail;
        g_romListTail->next = loader;
        g_romListTail = loader;
    }
    return loader;
}

/* ---- DVDFile_LoadSync.c ---- */
extern int DVDLoad_GetFileLength(char *path);
extern void *AllocArray(int size);
extern void DVDLoad_ReadFileTimed(char *path, void *buf, int size, int offset, int flags);

void *DVDFile_LoadSync(char *path) {
    int size = (DVDLoad_GetFileLength(path) + 0x1F) & ~0x1F;
    void *buf = AllocArray(size);

    DVDLoad_ReadFileTimed(path, buf, size, 0, 0);
    return buf;
}
