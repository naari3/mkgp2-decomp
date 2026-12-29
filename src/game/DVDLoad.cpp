/* 0x8007DC08..0x8007E390: reading files from the disc. The TevStageHook_*
 * functions run a callback from the TEV stage callback while a read is in
 * flight; DVDLoad_OpenAllocReadRelocSync loads and relocates an archive,
 * DVDLoad_ReadFileTimed / ReadChunkHandle read with a time limit and keep
 * the longest and last read times, and DVDLoad_WaitIfSamePage spins while a
 * read lands on the 1 KiB page of the last one, until 66 us after it. */
#include "game/DVDLoad.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/types.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/archive.h"
#include "game/types/mem_fns.h"
#include "game/types/str_fns.h"
#include <dolphin/os/OSTime.h>
#include "sysdolphin/baselib/mobj.h"

/* A hook on the TEV stage callback: `stage` runs from it with the stage
 * result, `done` runs once when the hook is removed. (The DVDLoad_ names of
 * functions are historical; KartVisual::FlushPendingRender is the user.) */

unsigned long g_dvdLastReadPage; /* last read end sector (>> 10) */
unsigned long g_dvdLastReadTick; /* tick of the last read */
float g_dvdLastReadSec;
float g_dvdMaxReadSec;
TevStageHookFunc g_tevStageHook; /* stage */
TevStageHookFunc g_tevStageHookDone; /* done */
int g_tevStageHookArg;             /* arg */
int g_tevStageHookResult;             /* last stage result */

void TevStageHook_Dispatch(int result)
{
    g_tevStageHookResult = result;
    g_tevStageHook(result, g_tevStageHookArg);
}

void TevStageHook_End(void)
{
    if (g_tevStageHookDone != 0) {
        g_tevStageHookDone(g_tevStageHookResult, g_tevStageHookArg);
    }
    HSD_MObjSetTevStageCallback(0);
    g_tevStageHook = 0;
    g_tevStageHookDone = 0;
    HSD_StateInvalidate(HSD_STATE_ALL);
}

/* Installs a TEV stage hook for the next materials drawn (one at a time; 0
 * when one is already set): `stage` runs from each material's TEV setup with
 * `arg`, `done` at TevStageHook_End. */
int TevStageHook_Begin(TevStageHookFunc stage, TevStageHookFunc done, int arg)
{
    if (stage == 0 || g_tevStageHook != 0) {
        return 0;
    }
    HSD_MObjSetTevStageCallback((void *)TevStageHook_Dispatch);
    g_tevStageHook = stage;
    g_tevStageHookDone = done;
    g_tevStageHookArg = arg;
    return 1;
}

/* Loads a relocatable archive synchronously. It reads the 0x20-byte header,
 * checks the file size, reads the data block, the relocation/public/extern
 * tables and the symbol strings into separate 32-byte rounded buffers, keeps
 * a copy of the path and applies the relocations. The idle callback is told
 * the current stage. */

typedef struct ArchiveHeader {
    u32 file_size;  /* 0x00 */
    u32 data_size;  /* 0x04 */
    u32 nb_reloc;   /* 0x08 */
    u32 nb_public;  /* 0x0C */
    u32 nb_extern;  /* 0x10 */
    u32 pad[3];     /* 0x14 */
} ArchiveHeader;

typedef struct Archive {
    ArchiveHeader header; /* 0x00 */
    unsigned char *data;  /* 0x20 */
    u32 *reloc_info;      /* 0x24 */
    void *public_info;    /* 0x28 */
    void *extern_info;    /* 0x2C */
    char *symbols;        /* 0x30 */
    void *next;           /* 0x34 */
    char *name;           /* 0x38 */
    u32 pad3C;            /* 0x3C */
    u32 flags;            /* 0x40 */
    void Relocate();
} Archive;

extern void (*g_dvdLoadCallback)(int stage); /* idle callback while reading */

static unsigned int RoundUp32(unsigned int x) {
    return (x + 0x1F) & ~0x1F;
}

inline void Archive::Relocate() {
    for (u32 i = 0; i < header.nb_reloc; i++) {
        *(u32 *)(data + reloc_info[i]) += (u32)data;
    }
}

/* Loads an HSD archive in pieces: the 0x20-byte header (its file size must
 * match the disc's), the data, the relocation, public and extern tables and
 * the symbol names, each in its own 32-byte-rounded allocation, then a copy
 * of the path, and relocates the data. g_dvdLoadCallback hears steps 0 and
 * 1, 2..7 from the reads, and 8 at the end. Any failure frees what was
 * loaded and returns 0 (a file that will not open returns 0 and leaks the
 * header block). */
Archive *DVDLoad_OpenAllocReadRelocSync(const char *path)
{
    Archive *archive;
    DVDFileInfo info;
    u32 length;
    u32 offset;
    u32 size;
    u32 data_size;

    g_dvdLoadCallback(0);
    g_dvdLoadCallback(1);
    archive = (Archive *)HSD_MemAlloc(sizeof(Archive));
    if (archive == 0) {
        goto fail;
    }
    memset(archive, 0, sizeof(Archive));
    if (!DVDLoad_ReadFileTimed(path, archive, 0x20, 0, 2)) {
        goto fail;
    }
    if (DVDOpen(path, &info) == 0) {
        return 0;
    }
    length = info.length;
    DVDClose(&info);
    if (archive->header.file_size != length) {
        goto fail;
    }

    data_size = archive->header.data_size;
    archive->data = (unsigned char *)HSD_MemAlloc(RoundUp32(data_size));
    if (archive->data == 0) {
        goto fail;
    }
    archive->flags = 0;
    if (!DVDLoad_ReadFileTimed(path, archive->data, RoundUp32(data_size), 0x20, 3)) {
        goto fail;
    }
    offset = data_size + 0x20;

    if (archive->header.nb_reloc != 0) {
        size = archive->header.nb_reloc * 4;
        archive->reloc_info = (unsigned long *)HSD_MemAlloc(RoundUp32(size));
        if (archive->reloc_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->reloc_info, RoundUp32(size), offset, 4)) {
            goto fail;
        }
        offset += size;
    }
    if (archive->header.nb_public != 0) {
        size = archive->header.nb_public * 8;
        archive->public_info = HSD_MemAlloc(RoundUp32(size));
        if (archive->public_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->public_info, RoundUp32(size), offset, 5)) {
            goto fail;
        }
        offset += size;
    }
    if (archive->header.nb_extern != 0) {
        size = archive->header.nb_extern * 8;
        archive->extern_info = HSD_MemAlloc(RoundUp32(size));
        if (archive->extern_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->extern_info, RoundUp32(size), offset, 6)) {
            goto fail;
        }
        offset += size;
    }
    if ((size = archive->header.file_size - offset) != 0) {
        archive->symbols = (char *)HSD_MemAlloc(RoundUp32(size));
        if (archive->symbols == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->symbols, RoundUp32(size), offset, 7)) {
            goto fail;
        }
    }

    length = strlen(path);
    archive->name = (char *)HSD_MemAlloc(length + 1);
    if (archive->name == 0) {
        goto fail;
    }
    memcpy(archive->name, path, length + 1);

    archive->Relocate();
    g_dvdLoadCallback(8);
    return archive;

fail:
    if (archive != 0) {
        HSD_ArchiveFree(archive);
    }
    return 0;
}

float DVDLoad_GetMaxReadSec(void) {
    return g_dvdMaxReadSec;
}

float DVDLoad_GetLastReadSec(void) {
    return g_dvdLastReadSec;
}

/* Opens a DVD file, reads a range of it with priority 2 while polling the
 * callback, and records how long the read took (DVDLoad_GetLastReadSec /
 * DVDLoad_GetMaxReadSec). */
unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage)
{
    DVDFileInfo info;

    if (DVDOpen(path, &info) == 0) {
        return 0;
    }
    u32 end = info.startAddr + info.length - 1;
    if (g_dvdLastReadPage == info.startAddr >> 10) {
        while (OSTicksToMicroseconds(OSGetTick() - g_dvdLastReadTick) < 66) {
        }
    }
    if (DVDReadAsyncPrio(&info, buf, len, offset, 0, 2) == 0) {
        return 0;
    }
    int count = 16;
    s64 start = OSGetTime();
    while (DVDGetCommandBlockStatus(&info.cb) == DVD_STATE_BUSY) {
        if (--count < 0) {
            g_dvdLoadCallback(stage);
            count = 16;
        }
    }
    g_dvdLastReadSec = (float)OSTicksToMilliseconds(OSGetTime() - start) / 1000.0f;
    g_dvdLoadCallback(stage);
    g_dvdLastReadPage = end >> 10;
    g_dvdLastReadTick = OSGetTick();
    DVDClose(&info);
    if (g_dvdMaxReadSec <= g_dvdLastReadSec) {
        g_dvdMaxReadSec = g_dvdLastReadSec;
    }
    return 1;
}

/* Reads a piece of an open file: when the last read ended in the 1 KiB
 * page this file starts in, it first waits until 66 microseconds have
 * passed since then. While the read runs, g_dvdLoadCallback hears `stage`
 * every 16 polls and once at the end. 0 when the read cannot start. */
extern "C" int DVDLoad_ReadChunkHandle(DVDFileInfo *file, void *dst, s32 length, s32 offset, int stage)
{
    u32 end = file->startAddr + file->length - 1;
    if (g_dvdLastReadPage == (file->startAddr >> 10)) {
        while (OSTicksToMicroseconds(OSGetTick() - g_dvdLastReadTick) < 66) {}
    }
    if (!DVDReadAsyncPrio(file, dst, length, offset, 0, 2)) return 0;
    int countdown = 16;
    while (DVDGetCommandBlockStatus(&file->cb) == DVD_STATE_BUSY) {
        if (--countdown < 0) {
            g_dvdLoadCallback(stage);
            countdown = 16;
        }
    }
    g_dvdLoadCallback(stage);
    g_dvdLastReadPage = end >> 10;
    g_dvdLastReadTick = OSGetTick();
    return 1;
}

void DVDLoad_RecordOpStart(unsigned int offset)
{
    g_dvdLastReadPage = offset >> 10;
    g_dvdLastReadTick = OSGetTick();
}

/* If the read lands on the same 1 KiB page as the previous one, spin until
 * 66 us have passed since it. Returns the number of spins. */
int DVDLoad_WaitIfSamePage(unsigned int offset)
{
    int spins = 0;

    if (g_dvdLastReadPage == (offset >> 10)) {
        while (1) {
            if (OSTicksToMicroseconds(OSGetTick() - g_dvdLastReadTick) >= 66) {
                break;
            }
            spins++;
        }
    }
    return spins;
}

/* Length of a disc file, or -1 if it cannot be opened. */
int DVDLoad_GetFileLength(const char *path)
{
    DVDFileInfo info;
    int length;

    if (DVDOpen(path, &info) == 0) {
        return -1;
    }
    length = info.length;
    DVDClose(&info);
    return length;
}

