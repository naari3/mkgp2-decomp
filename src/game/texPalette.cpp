/*
 * texPalette.cpp (the name is in the version check's OSPanic): the game's
 * copy of the Dolphin SDK texture palette loader, 0x8008E3E0..0x8008E9A0.
 * Palettes are read through the game's DVD loader, optionally compressed,
 * into the heap g_texPaletteHeap names.
 */
#include "game/types/le.h"
#include "game/types/DVDFileInfo.h"
#include "game/types/TEXHeader.h"
#include "game/types/CLUTHeader.h"
#include "game/types/TEXDescriptor.h"
#include "game/types/TEXPalette.h"

extern "C" {
#include "game/extlib.h"
unsigned int g_texPaletteTotalLoadedSize;
#include "game/OSAlloc_Game.h"
/* 1: palette files are compressed */
#include "game/texconfig.h"

#include "game/types/str_fns.h"
int DVDOpen(const char *, DVDFileInfo *); /* dolphin/dvd.h needs MSL's stdarg.h, not on the game units' include path */
void DVDClose(DVDFileInfo *); /* dolphin/dvd.h needs MSL's stdarg.h, not on the game units' include path */
#include "game/DVDLoad.h"
int DVDLoad_ReadChunkHandle(struct DVDLoadFile *file, void *dst, int length, int offset, int stage); /* not in game/DVDLoad.h */
void *ZlibInflate_BufferToBuffer(const void *src, void *dst, int srcLen); /* no header declares it */
#include "dolphin/os/OSCache.h"
#include "game/Debug.h"
#include <dolphin/gx/GXTexture.h>

#include "game/texPalette.h"
}

/* Calls TEXLoadPalette until it gives a palette: a failed open or read
 * leaves *pal null, and this tries again without end. */
void TEXLoadPalette_Retry(TEXPalette **pal, const char *path)
{
    while (!*pal) {
        *pal = 0;
        TEXLoadPalette(pal, path);
    }
}

/* Turns the file's offsets into pointers (the SDK's UnpackTexPalette). */
static inline void UnpackTexPalette(TEXPalette *pal)
{
    unsigned short i;

    if (pal->versionNumber != 0x20af30) {
        OSPanic("texPalette.cpp", 0xd2, "invalid version number for texture palette");
    }
    pal->descriptorArray = (TEXDescriptor *)((unsigned int)pal->descriptorArray + (unsigned int)pal);
    for (i = 0; i < pal->numDescriptors; i++) {
        if (pal->descriptorArray[i].tex) {
            pal->descriptorArray[i].tex =
                (TEXHeader *)((unsigned int)pal + (unsigned int)pal->descriptorArray[i].tex);
            if (!pal->descriptorArray[i].tex->unpacked) {
                pal->descriptorArray[i].tex->data =
                    (void *)((unsigned int)pal + (unsigned int)pal->descriptorArray[i].tex->data);
                pal->descriptorArray[i].tex->unpacked = 1;
            }
        }
        if (pal->descriptorArray[i].clut) {
            pal->descriptorArray[i].clut =
                (CLUTHeader *)((unsigned int)pal + (unsigned int)pal->descriptorArray[i].clut);
            if (!pal->descriptorArray[i].clut->unpacked) {
                pal->descriptorArray[i].clut->data =
                    (void *)((unsigned int)pal + (unsigned int)pal->descriptorArray[i].clut->data);
                pal->descriptorArray[i].clut->unpacked = 1;
            }
        }
    }
}

/* The SDK's TEXGetPalette on the game's loader. */
void TEXLoadPalette(TEXPalette **pal, const char *path)
{
    DVDFileInfo file;
    if (!DVDOpen(path, &file)) return;
    int heap;
    unsigned int diskSize = (file.length + 31) & ~31;
    heap = g_texPaletteHeap;
    unsigned int *header = (unsigned int *)OSAllocFromHeap(__OSCurrHeap, 0x41);
    if (!DVDLoad_ReadFileTimed(path, header, 0x20, 0, 9)) {
        *pal = 0;
        OSFreeToHeap(__OSCurrHeap, header);
        return;
    }
    unsigned int x = *header;
    int size = LE32(x); /* uncompressed size, little-endian in the file */
    OSFreeToHeap(__OSCurrHeap, header);
    if (size <= 0) {
        DVDClose(&file);
        return;
    }
    if (heap == -1) *pal = (TEXPalette *)OSAllocFromHeap(__OSCurrHeap, size);
    else *pal = (TEXPalette *)OSAllocFromHeap(heap, size);
    if (!*pal) {
        DVDClose(&file);
        return;
    }
    void *compressed = OSAllocFromHeap(__OSCurrHeap, diskSize);
    if (g_texPaletteCompressed == 1) DVDClose(&file);
    g_texPaletteTotalLoadedSize += size;
    if (g_texPaletteCompressed == 0) {
        if (!(unsigned char)DVDLoad_ReadChunkHandle((struct DVDLoadFile *)&file, *pal, size, 0, 9)) {
            OSFreeToHeap(__OSCurrHeap, *pal);
            *pal = 0;
            DVDClose(&file);
            return;
        }
    } else {
        if (!DVDLoad_ReadFileTimed(path, compressed, diskSize, 0, 9)) {
            OSFreeToHeap(__OSCurrHeap, *pal);
            OSFreeToHeap(__OSCurrHeap, compressed);
            *pal = 0;
            return;
        }
        ZlibInflate_BufferToBuffer(compressed, *pal, diskSize);
        DCFlushRange(*pal, size);
        OSFreeToHeap(__OSCurrHeap, compressed);
    }
    if (g_texPaletteCompressed == 0) DVDClose(&file);
    UnpackTexPalette(*pal);
}

/* The SDK's TEXGet. */
TEXDescriptor *TEXGetPaletteEntry(TEXPalette *pal, unsigned int id)
{
    return &pal->descriptorArray[id];
}

void TEXReleasePalette(TEXPalette **pal)
{
    char buf[0x200];

    sprintf(buf, "TEXReleasePalette %08x %08x\n", pal, *pal);
    if (g_texPaletteHeap == -1) {
        OSFreeToHeap(__OSCurrHeap, *pal);
    } else {
        OSFreeToHeap(g_texPaletteHeap, *pal);
    }
    *pal = 0;
}

/* The SDK's TEXGetGXTexObjFromPalette. */
void TEXBindPaletteEntry_RGB(TEXPalette *pal, GXTexObj *obj, int id)
{
    TEXDescriptor *descriptors = pal->descriptorArray;
    unsigned char mipMap;
    TEXHeader *tex;

    if (descriptors[id].tex->minLOD == descriptors[id].tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    tex = descriptors[id].tex;
    GXInitTexObj(obj, tex->data, tex->width, tex->height, (GXTexFmt)tex->format, tex->wrapS, tex->wrapT, mipMap);
    tex = descriptors[id].tex;
    GXInitTexObjLOD(obj, tex->minFilter, tex->magFilter, tex->minLOD, tex->maxLOD, tex->lodBias, GX_FALSE,
                    tex->edgeLODEnable, GX_ANISO_1);
}

/* The SDK's TEXGetGXTexObjFromPaletteCI. */
void TEXBindPaletteEntry_CI(TEXPalette *pal, GXTexObj *obj, GXTlutObj *tlutObj, unsigned int tlutName, int id)
{
    TEXDescriptor *tdp = &pal->descriptorArray[id];
    unsigned char mipMap;
    TEXHeader *tex;
    CLUTHeader *clut;

    if (tdp->tex->minLOD == tdp->tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    clut = tdp->clut;
    GXInitTlutObj(tlutObj, clut->data, clut->format, clut->numEntries);
    tex = tdp->tex;
    GXInitTexObjCI(obj, tex->data, tex->width, tex->height, (GXCITexFmt)tex->format, tex->wrapS, tex->wrapT,
                   mipMap, tlutName);
    tex = tdp->tex;
    GXInitTexObjLOD(obj, tex->minFilter, tex->magFilter, tex->minLOD, tex->maxLOD, tex->lodBias, GX_FALSE,
                    tex->edgeLODEnable, GX_ANISO_1);
}
