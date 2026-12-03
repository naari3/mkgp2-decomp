#include "game/types/DVDFileInfo.h"
#include "game/DVDLoad_ReadChunkHandle_private.h"

/* A hook on the TEV stage callback: `stage` runs from it with the stage
 * result, `done` runs once when the hook is removed. (The DVDLoad_ names of
 * these three are historical; KartItem_FlushRender is the user.) */
typedef void (*DVDLoadCallback)(int result, void *arg);

extern DVDLoadCallback DVDLoad_bss_806D1150; /* stage */
extern DVDLoadCallback DVDLoad_bss_806D1154; /* done */
extern void *DVDLoad_bss_806D1158;           /* arg */
extern int DVDLoad_bss_806D115C;             /* last stage result */
extern void HSD_MObjSetTevStageCallback(void *cb);
extern void HSD_StateInvalidate(int state);

void DVDLoad_DrawDoneCallback(int result)
{
    DVDLoad_bss_806D115C = result;
    DVDLoad_bss_806D1150(result, DVDLoad_bss_806D1158);
}

void DVDLoad_AsyncStop(void)
{
    if (DVDLoad_bss_806D1154 != 0) {
        DVDLoad_bss_806D1154(DVDLoad_bss_806D115C, DVDLoad_bss_806D1158);
    }
    HSD_MObjSetTevStageCallback(0);
    DVDLoad_bss_806D1150 = 0;
    DVDLoad_bss_806D1154 = 0;
    HSD_StateInvalidate(-1);
}

int DVDLoad_AsyncStart(DVDLoadCallback stage, DVDLoadCallback done, void *arg)
{
    if (stage == 0 || DVDLoad_bss_806D1150 != 0) {
        return 0;
    }
    HSD_MObjSetTevStageCallback(DVDLoad_DrawDoneCallback);
    DVDLoad_bss_806D1150 = stage;
    DVDLoad_bss_806D1154 = done;
    DVDLoad_bss_806D1158 = arg;
    return 1;
}

/*
 * DVDLoad_OpenAllocReadRelocSync, 0x8007DD00..0x8007DFD4: loads a relocatable
 * archive synchronously. It reads the 0x20-byte header, checks the file size,
 * reads the data block, the relocation/public/extern tables and the symbol
 * strings into separate 32-byte rounded buffers, keeps a copy of the path and
 * applies the relocations. The idle callback is told the current stage.
 */

typedef unsigned long u32;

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
} Archive;

extern int DVDOpen(const char *path, DVDFileInfo *info);
extern int DVDClose(DVDFileInfo *info);
extern unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage);
extern void *HSD_MemAlloc(u32 size);
extern void HSD_ArchiveFree(Archive *archive);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, int c, u32 n);
extern u32 strlen(const char *s);
extern void (*g_dvdLoadCallback)(int stage); /* idle callback while reading */

#define ROUND32(x) (((x) + 0x1F) & ~0x1F)

static inline void ArchiveRelocate(Archive *archive)
{
    u32 i;

    for (i = 0; i < archive->header.nb_reloc; i++) {
        *(u32 *)(archive->data + archive->reloc_info[i]) += (u32)archive->data;
    }
}

#pragma push
#pragma use_lmw_stmw on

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
    archive = HSD_MemAlloc(sizeof(Archive));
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
    archive->data = HSD_MemAlloc(ROUND32(data_size));
    if (archive->data == 0) {
        goto fail;
    }
    archive->flags = 0;
    if (!DVDLoad_ReadFileTimed(path, archive->data, ROUND32(data_size), 0x20, 3)) {
        goto fail;
    }
    offset = data_size + 0x20;

    if (archive->header.nb_reloc != 0) {
        size = archive->header.nb_reloc * 4;
            archive->reloc_info = HSD_MemAlloc(ROUND32(size));
        if (archive->reloc_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->reloc_info, ROUND32(size), offset, 4)) {
            goto fail;
        }
        offset += size;
    }
    if (archive->header.nb_public != 0) {
        size = archive->header.nb_public * 8;
            archive->public_info = HSD_MemAlloc(ROUND32(size));
        if (archive->public_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->public_info, ROUND32(size), offset, 5)) {
            goto fail;
        }
        offset += size;
    }
    if (archive->header.nb_extern != 0) {
        size = archive->header.nb_extern * 8;
            archive->extern_info = HSD_MemAlloc(ROUND32(size));
        if (archive->extern_info == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->extern_info, ROUND32(size), offset, 6)) {
            goto fail;
        }
        offset += size;
    }
    if ((size = archive->header.file_size - offset) != 0) {
            archive->symbols = HSD_MemAlloc(ROUND32(size));
        if (archive->symbols == 0) {
            goto fail;
        }
        if (!DVDLoad_ReadFileTimed(path, archive->symbols, ROUND32(size), offset, 7)) {
            goto fail;
        }
    }

    length = strlen(path);
    archive->name = HSD_MemAlloc(length + 1);
    if (archive->name == 0) {
        goto fail;
    }
    memcpy(archive->name, path, length + 1);

    ArchiveRelocate(archive);
    g_dvdLoadCallback(8);
    return archive;

fail:
    if (archive != 0) {
        HSD_ArchiveFree(archive);
    }
    return 0;
}
#pragma pop

extern float g_dvdLastReadSec;
extern float g_dvdMaxReadSec;

float DVDLoad_GetMaxReadSec(void) {
    return g_dvdMaxReadSec;
}

float DVDLoad_GetLastReadSec(void) {
    return g_dvdLastReadSec;
}

#pragma push
#pragma use_lmw_stmw on
/*
 * DVDLoad_ReadFileTimed, 0x8007DFE4..0x8007E178: opens a DVD file, reads a range of
 * it with priority 2 while polling the callback, and records how long the
 * read took (DVDLoad_GetLastReadSec / DVDLoad_GetMaxReadSec).
 */

typedef long long s64;

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
#define OSTicksToMicroseconds(ticks) ((ticks) * 8 / (OS_TIMER_CLOCK / 125000))

extern int DVDReadAsyncPrio(void *info, void *buf, long len, long offset, void *cb, long prio);
extern long DVDGetCommandBlockStatus(void *block);
extern u32 OSGetTick(void);
extern s64 OSGetTime(void);

extern u32 g_dvdLastReadPage; /* last read end sector (>> 10) */
extern u32 g_dvdLastReadTick; /* tick of the last read */
extern float g_dvdLastReadSec; /* last read seconds */
extern float g_dvdMaxReadSec; /* max read seconds */

unsigned char DVDLoad_ReadFileTimed(const char *path, void *buf, long len, long offset, int stage)
{
    DVDFileInfo info;
    u32 end;
    int count;
    s64 start;

    if (DVDOpen(path, &info) == 0) {
        return 0;
    }
    end = info.startAddr + info.length - 1;
    if (g_dvdLastReadPage == info.startAddr >> 10) {
        while (OSTicksToMicroseconds(OSGetTick() - g_dvdLastReadTick) < 66) {
        }
    }
    if (DVDReadAsyncPrio(&info, buf, len, offset, 0, 2) == 0) {
        return 0;
    }
    count = 16;
    start = OSGetTime();
    while (DVDGetCommandBlockStatus(&info) == 1) {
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
#pragma pop

/* Narrow DVD file ABI view: the SDK aggregate header imports unavailable MSL headers. */
typedef signed long s32;
extern u32 g_dvdLastReadPage, g_dvdLastReadTick;
#pragma push
#pragma use_lmw_stmw on
int DVDLoad_ReadChunkHandle(DVDLoadFile *file, void *dst, s32 length, s32 offset, int stage)
{
    u32 end = file->startAddr + file->length - 1;
    int countdown;
    if (g_dvdLastReadPage == (file->startAddr >> 10)) {
        while (((OSGetTick() - g_dvdLastReadTick) * 8 / (OS_TIMER_CLOCK / 125000)) < 66) {}
    }
    if (!DVDReadAsyncPrio(file, dst, length, offset, 0, 2)) return 0;
    countdown = 16;
    while (DVDGetCommandBlockStatus(file) == 1) {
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
#pragma pop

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
            if (OSTicksToMicroseconds(OSGetTick() - g_dvdLastReadTick) >= 0x42) {
                break;
            }
            spins++;
        }
    }
    return spins;
}

/* 0x8007E344: length of a disc file, or -1 if it cannot be opened. */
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

