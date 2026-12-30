/* The THP movie decoder of the Dolphin SDK (THPDec): Huffman decoding,
 * dequantisation and the IDCT of THP frames. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

typedef s16 THPCoeff;
typedef f32 THPQuantTab[64];

typedef struct _THPHuffmanTab {
    /* 0x00 */ u8* bits;
    /* 0x04 */ s8* sizeTab;
    /* 0x08 */ u32* codeTab;
    /* 0x0C */ u16 numVij;
    /* 0x10 */ u8* Vij;
    /* 0x14 */ s32 maxCode[18];
    /* 0x5C */ s32 valPtr[18];
    /* 0xA4 */ u32 numCodes;
} THPHuffmanTab; // size = 0xA8

typedef struct _THPComponent {
    /* 0x00 */ u8 componentID;
    /* 0x01 */ u8 samplingH;
    /* 0x02 */ u8 samplingV;
    /* 0x03 */ u8 quantizationTableSelector;
    /* 0x04 */ u8 DCTableSelector;
    /* 0x05 */ u8 ACTableSelector;
    /* 0x06 */ THPCoeff predDC;
    /* 0x08 */ u32 width;
    /* 0x0C */ u32 height;
    /* 0x10 */ u8* rowBuffer;
    /* 0x14 */ u8* tile;
    /* 0x18 */ s32 blocksH;
    /* 0x1C */ s32 blocksV;
    /* 0x20 */ s32 blocksPerMCU;
    /* 0x24 */ s32 mcuWidth;
    /* 0x28 */ s32 heightInMCUs;
    /* 0x2C */ s32 widthInMCUs;
} THPComponent; // size = 0x30

typedef struct _THPFileInfo {
    /* 0x000 */ THPQuantTab quantTabs[4];
    /* 0x400 */ u8* file;
    /* 0x404 */ u8* scanStart;
    /* 0x408 */ u16 xPixelSize;
    /* 0x40A */ u16 yPixelSize;
    /* 0x40C */ u16 x40C;
    /* 0x40E */ u16 x40E;
    /* 0x410 */ u32 currByte;
    /* 0x414 */ s32 cnt;
    /* 0x418 */ u8 validHuffmanTabs;
    /* 0x419 */ u8 validQuantTabs;
    /* 0x41A */ u8 samplingHMax;
    /* 0x41B */ u8 samplingVMax;
    /* 0x41C */ u8 nComponents;
    /* 0x41D */ u8 x41D;
    /* 0x41E */ u8 RST;
    /* 0x41F */ u8 outputFormat;
    /* 0x420 */ THPHuffmanTab huffmanTabs[4];
    /* 0x6C0 */ THPComponent components[3];
    /* 0x750 */ THPCoeff* mcuBuffer[16];
    /* 0x790 */ u8 blockComponent[16];
    /* 0x7A0 */ u16 MCUsPerRow;
    /* 0x7A2 */ u16 blocksPerMCU;
    /* 0x7A4 */ u16 mcuRows;
    /* 0x7A6 */ u16 currMCURow;
    /* 0x7A8 */ u16 mcuRowHeight;
    /* 0x7AA */ u16 rowY;
    /* 0x7AC */ u16 decodedY;
    /* 0x7AE */ u16 nMCU;
    /* 0x7B0 */ u16 currMCU;
    /* 0x7B4 */ u8* scratch;
    /* 0x7B8 */ u32 oldGQR2;
    /* 0x7BC */ u32 oldGQR5;
    /* 0x7C0 */ u32 oldGQR6;
    /* 0x7C4 */ u32 oldGQR7;
} THPFileInfo;

#include "thp/THPDecHandle.h"

typedef struct THPDecDesc {
    u32 x0;
    u16 width;
    u16 height;
    s32 format;
} THPDecDesc;

#define NULL ((void*)0)
/* SDK functions as this unit calls them: the SDK headers pull libc/stdio.h, which needs MSL's <stdarg.h>, not on this unit's path (checked 12-25). */
void* memset(void* dst, int c, unsigned long n); /* game/types/mem_fns.h gives the same code, but with it the unit fails the port's host check (tools/host_check.py) */

#define OSRoundUp32B(x) (((u32) (x) + 32 - 1) & ~(32 - 1))
#define THPROUNDUP(a, b) ((((s32) (a)) + ((s32) (b) - 1L)) / ((s32) (b)))

static const u8 __THPJpegNaturalOrder[80] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
    63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63
};

static const f64 __THPAANScaleFactor[8] = {
    1.0f, 1.387039845f, 1.306562965f, 1.175875602f,
    1.0f, 0.785694958f, 0.541196100f, 0.275899379f,
};


/* as above */
void PPCMtmmcr0(u32 newMmcr0);
void PPCMtmmcr1(u32 newMmcr1);
u32 PPCMfpmc1(void);
u32 PPCMfpmc2(void);
u32 PPCMfpmc3(void);
u32 PPCMfpmc4(void);
void DCStoreRange(void* addr, u32 nBytes);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

typedef struct THPPerfRec {
    /* 0x00 */ u32 pmc4Start;
    /* 0x04 */ u32 pmc4End;
    /* 0x08 */ u32 pmc2Start;
    /* 0x0C */ u32 pmc2End;
    /* 0x10 */ u32 pmc3Start;
    /* 0x14 */ u32 pmc3End;
    /* 0x18 */ u32 pmc1Start;
    /* 0x1C */ u32 pmc1End;
    /* 0x20 */ u32 pmc4Total;
    /* 0x24 */ u32 pmc2Total;
    /* 0x28 */ u32 pmc3Total;
    /* 0x2C */ u32 pmc1Total;
    /* 0x30 */ u32 pmc4Max;
    /* 0x34 */ u32 count;
} THPPerfRec; // size = 0x38

extern THPPerfRec THPPerfRecords[10];

#define THP_PERF_START(r)                                                      \
    PPCMtmmcr1(0);                                                             \
    PPCMtmmcr0(0);                                                             \
    (r).pmc4Start = PPCMfpmc4();                                               \
    (r).pmc3Start = PPCMfpmc3();                                               \
    (r).pmc2Start = PPCMfpmc2();                                               \
    (r).pmc1Start = PPCMfpmc1();                                               \
    PPCMtmmcr0(0x8B);                                                          \
    PPCMtmmcr1(0x78400000)

#define THP_PERF_END(r)                                                        \
    PPCMtmmcr1(0);                                                             \
    PPCMtmmcr0(0);                                                             \
    (r).count++;                                                               \
    (r).pmc4End = PPCMfpmc4();                                                 \
    (r).pmc3End = PPCMfpmc3();                                                 \
    (r).pmc2End = PPCMfpmc2();                                                 \
    (r).pmc1End = PPCMfpmc1();                                                 \
    {                                                                          \
        u32 d = (r).pmc4End - (r).pmc4Start;                                   \
        u32 m = (r).pmc4Max;                                                   \
        if (d > m) {                                                           \
            m = d;                                                             \
        }                                                                      \
        (r).pmc4Max = m;                                                       \
    }                                                                          \
    (r).pmc4Total += (r).pmc4End - (r).pmc4Start;                              \
    (r).pmc3Total += (r).pmc3End - (r).pmc3Start;                              \
    (r).pmc2Total += (r).pmc2End - (r).pmc2Start;                              \
    (r).pmc1Total += (r).pmc1End - (r).pmc1Start;                              \
    PPCMtmmcr0(0x8B);                                                          \
    PPCMtmmcr1(0x78400000)

static f32 __THPIDCTWorkspace[64] __attribute__((aligned(32)));

static u8 __THPReadFrameHeader(THPFileInfo* info);
static u8 __THPReadQuantizationTable(THPFileInfo* info);
static u8 __THPReadHuffmanTableSpecification(THPFileInfo* info);
static u8 __THPReadScaneHeader(THPFileInfo* info);
static u8 __THPHuffGenerateSizeTable(THPFileInfo* info, u8 tab_index, u8* bits);
static u8 __THPHuffGenerateCodeTable(THPFileInfo* info, u8 tab_index);
static u8 __THPHuffGenerateDecoderTables(THPFileInfo* info, u8 tabIndex);
static u8 __THPSetupMCUs(THPFileInfo* info);
u8 __THPDecompressRow(THPFileInfo* info);
u8 __THPDecompressRowPlanar(THPFileInfo* info);
static void __THPDecodeBlock(THPFileInfo* info, u8 c, THPCoeff* block);
static s32 __THPReceive(THPFileInfo* info, u8 n);
static s32 __THPHuffDecode(THPFileInfo* info, u8 tabIndex);
static s32 __THPHuffDecodeTab(THPFileInfo* info, THPHuffmanTab* h);
s32 THPDecGetInfo(u8* data, THPDecDesc* out);
u32 THPDecGetWorkSize(THPDecDesc* desc);
s32 THPVideoDecode(THPDecHandle* handle, u8* statusOut, THPFileInfo* work, void* data, THPDecDesc* desc);
void THPDecDecode(THPDecHandle* handle, void* tileY, void* tileU, void* tileV);
void __THPYUV422ToYUYV(register u8* dst, register u8* y, register u8* u, register u8* v, u32 n);
void __THPYUV422ToRGBA8(register u8* dst, register u8* y, register u8* u, register u8* v, register u8* a);
void __THPYUV444ToRGBA8(register u8* dst, register u8* y, register u8* u, register u8* v, register u8* a);
void __THPYUV444ToYUYV(register u8* dst, register u8* y, register u8* u, register u8* v, u32 n);
static s32 __THPGetBit(THPFileInfo* info);

static void __THPSetupBuffers(THPFileInfo* info)
{
    u8* p;
    u8 i;

    p = (u8*) OSRoundUp32B(info->scratch);
    info->scratch = p + 16 * 128;
    for (i = 0; i < 16; i++) {
        info->mcuBuffer[i] = (THPCoeff*) p;
        p += 128;
    }
}

static s32 __THPSkipSegment(u8** data)
{
    u32 i;
    u8* ptr = *data;
    u16 high = ptr[0];
    u16 low = ptr[1];

    u16 count = (high << 8) | low;
    for (i = 0; i < count; i++) {
        (*data)++;
    }

    return 0;
}

static inline void __THPGQRSetup(register THPFileInfo* info)
{
    register u32 tmp;
    asm {
        mfspr tmp, GQR2
        stw tmp, 0x7B8(info)
        li tmp, 0x0004
        oris tmp, tmp, 0x0004
        mtspr GQR2, tmp
        mfspr tmp, GQR5
        stw tmp, 0x7BC(info)
        li tmp, 0x0007
        oris tmp, tmp, 0x0007
        mtspr GQR5, tmp
        mfspr tmp, GQR6
        stw tmp, 0x7C0(info)
        li tmp, 0x3D04
        oris tmp, tmp, 0x3D04
        mtspr GQR6, tmp
        mfspr tmp, GQR7
        stw tmp, 0x7C4(info)
        li tmp, 0x0104
        oris tmp, tmp, 0x0104
        mtspr GQR7, tmp
    }
}

static inline void __THPGQRRestore(register THPFileInfo* info)
{
    register u32 tmp;
    asm {
        lwz tmp, 0x7B8(info)
        mtspr GQR2, tmp
        lwz tmp, 0x7BC(info)
        mtspr GQR5, tmp
        lwz tmp, 0x7C0(info)
        mtspr GQR6, tmp
        lwz tmp, 0x7C4(info)
        mtspr GQR7, tmp
    }
}

static u8 __THPReadFrameHeader(THPFileInfo* info)
{
    u8 i;
    u8 j;
    u8 k;
    THPComponent* comp;
    u8 utmp8;
    u16 ySize;

    info->file += 2;

    utmp8 = (*(info->file)++);

    if (utmp8 != 8) {
        return 4;
    }

    info->yPixelSize = (u16) ((info->file)[0] << 8 | (info->file)[1]);
    info->file += 2;
    info->xPixelSize = (u16) ((info->file)[0] << 8 | (info->file)[1]);
    info->file += 2;

    info->nComponents = (*(info->file)++);
    if (info->nComponents != 3 && info->nComponents != 1) {
        return 6;
    }

    for (i = 0; i < info->nComponents; i++) {
        info->components[i].componentID = (*(info->file)++);
        utmp8 = (*(info->file)++);
        info->components[i].samplingH = (u8) (utmp8 >> 4);
        info->components[i].samplingV = (u8) (utmp8 & 0xF);
        info->components[i].quantizationTableSelector = (*(info->file)++);
    }

    info->samplingHMax = 1;
    info->samplingVMax = 1;
    for (j = 0; j < info->nComponents; j++) {
        comp = &info->components[j];
        info->samplingHMax = info->samplingHMax > comp->samplingH
                                 ? info->samplingHMax
                                 : comp->samplingH;
        info->samplingVMax = info->samplingVMax > comp->samplingV
                                 ? info->samplingVMax
                                 : comp->samplingV;
    }

    ySize = info->yPixelSize;
    info->mcuRowHeight =
        (u16) THPROUNDUP(ySize, THPROUNDUP(ySize, info->samplingVMax * 8));
    for (k = 0; k < info->nComponents; k++) {
        info->components[k].width =
            THPROUNDUP(info->xPixelSize * info->components[k].samplingH,
                       info->samplingHMax);
        info->components[k].height =
            THPROUNDUP(info->yPixelSize * info->components[k].samplingV,
                       info->samplingVMax);
    }

    return 0;
}

static u8 __THPReadQuantizationTable(THPFileInfo* info)
{
    u16 length, id, i, row, col;
    f32 q_temp[64];

    length = (u16) ((info->file)[0] << 8 | (info->file)[1]);
    info->file += 2;
    length -= 2;

    for (;;) {
        id = (*(info->file)++);

        for (i = 0; i < 64; i++) {
            q_temp[__THPJpegNaturalOrder[i]] = (f32) (*(info->file)++);
        }

        info->validQuantTabs |= 1 << id;

        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                info->quantTabs[id][i] = q_temp[i] * __THPAANScaleFactor[row] *
                                         __THPAANScaleFactor[col];
                i++;
            }
        }

        length -= 65;
        if (!length) {
            break;
        }
    }

    return 0;
}

static u8 __THPReadHuffmanTableSpecification(THPFileInfo* info)
{
    u8 t_class, id, i;
    u8 tab_index;
    u16 length, num_Vij;
    u8* huffmanBits;
    u8 result;

    length = (u16) ((info->file)[0] << 8 | (info->file)[1]);
    info->file += 2;
    length -= 2;

    for (;;) {
        i = (*(info->file)++);
        huffmanBits = info->file;
        t_class = (u8) (i >> 4);
        id = (u8) (i & 15);
        if (t_class > 1 || id >= 2) {
            return 7;
        }
        tab_index = (u8) ((id << 1) + t_class);
        num_Vij = 0;

        for (i = 0; i < 16; i++) {
            num_Vij += (*(info->file)++);
        }

        info->huffmanTabs[tab_index].bits = huffmanBits;
        info->huffmanTabs[tab_index].Vij = info->file;
        info->huffmanTabs[tab_index].numVij = num_Vij;
        for (i = 0; i < num_Vij; i++) {
            info->file++;
        }
        result = __THPHuffGenerateSizeTable(info, tab_index, huffmanBits);
        if (result) {
            return result;
        }
        result = __THPHuffGenerateCodeTable(info, tab_index);
        if (result) {
            return result;
        }
        __THPHuffGenerateDecoderTables(info, tab_index);

        length -= 17 + num_Vij;
        info->validHuffmanTabs |= 1 << tab_index;

        if (length == 0) {
            break;
        }
    }

    return 0;
}

static u8 __THPReadScaneHeader(THPFileInfo* info)
{
    u8 numComponents;
    u8 i;
    info->file += 2;
    numComponents = *info->file++;

    if (numComponents != info->nComponents) {
        return 6;
    }

    for (i = 0; i < numComponents; i++) {
        u8 selectors;
        u16 blocksPerRow;
        u16 rows;

        info->file++;
        selectors = *info->file++;

        info->components[i].DCTableSelector = (u8) (selectors >> 4);
        info->components[i].ACTableSelector = (u8) (selectors & 0xF);

        if (!(info->validHuffmanTabs & (1 << (selectors >> 4)))) {
            return 9;
        }
        if (!(info->validHuffmanTabs & (1 << ((selectors & 0xF) + 1)))) {
            return 9;
        }

        blocksPerRow = info->components[i].width;
        rows = 16 >> (info->samplingVMax - info->components[i].samplingV);
        info->components[i].rowBuffer = info->scratch;
        info->scratch += blocksPerRow * rows;
    }

    info->file += 3;
    return __THPSetupMCUs(info);
}

static u8 __THPHuffGenerateSizeTable(THPFileInfo* info, u8 tab_index, u8* bits)
{
    s32 p;
    s32 l;
    s32 i;

    p = 0;
    for (l = 1; l <= 16; l++) {
        p += bits[l - 1];
    }

    info->huffmanTabs[tab_index].sizeTab = (s8*) info->scratch;
    info->scratch += p + 1;

    p = 0;
    for (l = 1; l <= 16; l++) {
        i = bits[l - 1];
        while (i--) {
            info->huffmanTabs[tab_index].sizeTab[p++] = (s8) l;
        }
    }

    info->huffmanTabs[tab_index].sizeTab[p] = 0;
    info->huffmanTabs[tab_index].numCodes = p;
    return 0;
}

static u8 __THPHuffGenerateCodeTable(THPFileInfo* info, u8 tab_index)
{
    s32 si;
    u32 code;
    s32 p;

    p = 0;
    si = info->huffmanTabs[tab_index].sizeTab[0];
    while (info->huffmanTabs[tab_index].sizeTab[p]) {
        while (info->huffmanTabs[tab_index].sizeTab[p] == si) {
            p++;
        }
        si++;
    }

    info->huffmanTabs[tab_index].codeTab = (u32*) info->scratch;
    info->scratch += p * sizeof(u32);

    p = 0;
    code = 0;
    si = info->huffmanTabs[tab_index].sizeTab[0];
    while (info->huffmanTabs[tab_index].sizeTab[p]) {
        while (info->huffmanTabs[tab_index].sizeTab[p] == si) {
            info->huffmanTabs[tab_index].codeTab[p++] = code;
            code++;
        }

        code <<= 1;
        si++;
    }

    return 0;
}

static u8 __THPHuffGenerateDecoderTables(THPFileInfo* info, u8 tabIndex)
{
    s32 p, l;
    THPHuffmanTab* h;

    p = 0;
    h = &info->huffmanTabs[tabIndex];
    for (l = 1; l <= 16; l++) {
        if (h->bits[l - 1]) {
            h->valPtr[l] = p - h->codeTab[p];
            p += h->bits[l - 1];
            h->maxCode[l] = h->codeTab[p - 1];
        } else {
            h->maxCode[l] = -1;
            h->valPtr[l] = -1;
        }
    }

    h->maxCode[17] = 0xfffffL;
    return 0;
}

static u8 __THPSetupMCUs(THPFileInfo* info)
{
    u32 i;
    s32 j;

    info->MCUsPerRow =
        (u16) THPROUNDUP(info->xPixelSize, info->samplingHMax * 8);
    info->mcuRows = (u16) THPROUNDUP(info->yPixelSize, info->samplingVMax * 8);
    info->blocksPerMCU = 0;

    for (i = 0; i < info->nComponents; i++) {
        THPComponent* c = &info->components[i];

        c->widthInMCUs = THPROUNDUP(info->xPixelSize * c->samplingH,
                            info->samplingHMax * 8);
        c->heightInMCUs = THPROUNDUP(info->yPixelSize * c->samplingV,
                            info->samplingVMax * 8);
        c->blocksH = c->samplingH;
        c->blocksV = c->samplingV;
        c->blocksPerMCU = c->blocksH * c->blocksV;
        c->mcuWidth = c->blocksH * 8;

        j = c->blocksPerMCU;
        if (info->blocksPerMCU + c->blocksPerMCU > 0x10) {
            return 11;
        }

        while (j-- > 0) {
            info->blockComponent[info->blocksPerMCU++] = i;
        }

        c->predDC = 0;
    }

    return 0;
}

/* mkgp2 additions to the THP still decoder, named from what they do:
 * Asset_LoadAndDecompressByType picks the output by type: 0 THPDecDecode
 * (texture tiles), 1 THPDecDecodeYUYV (2 bytes per pixel, video-range scale),
 * 2 THPDecDecodePlanar (plain Y, U, V planes), 3 THPDecDecodeRGBA8 (AR / GB
 * halves 0x20 apart, the GX RGBA8 block, with a constant alpha).
 * The YUV444 / YUV422 converters are chosen by the chroma sampling ratio. */
u8 __THPDecompressRow(THPFileInfo* info)
{
    register f32 bias, cc2c6a, cc2c6s, cc2, cc4;
    register f32* ws;
    register f32* q;
    u8 c;
    register u32 stride;
    u8 b;
    u8 h;
    u8 v;
    s32 x;
    register u8* base;
    register u32 off;
    s32 y;
    u8 j;
    register u8* out;
    THPComponent* comp;
    u8 i;
    register THPCoeff* in;
    s32 k;

    cc4 = 1.4142135f;
    cc2 = 1.847759f;
    cc2c6s = 1.0823922f;
    cc2c6a = -2.613126f;
    bias = 1024.0f;
    for (i = 0; i < info->MCUsPerRow; i++) {
        for (j = 0; j < info->blocksPerMCU; j++) {
            __THPDecodeBlock(info, info->blockComponent[j], info->mcuBuffer[j]);
        }
        b = 0;
        for (c = 0; c < info->nComponents; c++) {
            comp = &info->components[c];
            y = info->rowY >> (info->samplingVMax - comp->samplingV);
            for (v = 0; v < comp->blocksV; v++, y += 8) {
                x = i * comp->mcuWidth;
                for (h = 0; h < comp->blocksH; h++) {
                    in = info->mcuBuffer[b + h];
                    q = info->quantTabs[info->components[c].quantizationTableSelector];
                    ws = __THPIDCTWorkspace - 2;
                    for (k = 0; k < 8; k++) {
                        if (((s32*)in)[3] == 0 && ((s32*)in)[2] == 0) {
                            if (((s32*)in)[1] == 0) {
                                if ((s32)((u16*)in)[1] == 0) {
                                    asm {
                                        psq_l f9, 0(in), 1, 5
                                        lfs f8, 0(q)
                                        addi in, in, 0x10
                                        ps_muls0 f9, f8, f9
                                        addi q, q, 0x20
                                        psq_stu f9, 8(ws), 0, 0
                                        psq_stu f9, 8(ws), 0, 0
                                        psq_stu f9, 8(ws), 0, 0
                                        psq_stu f9, 8(ws), 0, 0
                                    }
                                } else {
                                    asm {
                                        psq_l f9, 0(in), 0, 5
                                        psq_l f1, 0(q), 0, 0
                                        ps_sub f8, cc2, cc2c6s
                                        ps_mul f9, f9, f1
                                        addi in, in, 0x10
                                        ps_msub f7, f9, cc2, f9
                                        ps_merge00 f0, f9, f9
                                        ps_msub f6, f9, cc4, f7
                                        ps_merge11 f4, f9, f7
                                        ps_nmsub f5, f9, f8, f6
                                        ps_add f2, f0, f4
                                        ps_sub f4, f0, f4
                                        ps_merge11 f3, f6, f5
                                        psq_stu f2, 8(ws), 0, 0
                                        ps_add f1, f0, f3
                                        ps_sub f3, f0, f3
                                        psq_stu f1, 8(ws), 0, 0
                                        ps_merge10 f3, f3, f3
                                        ps_merge10 f4, f4, f4
                                        psq_stu f3, 8(ws), 0, 0
                                        addi q, q, 0x20
                                        psq_stu f4, 8(ws), 0, 0
                                    }
                                }
                            } else {
                                asm {
                                    psq_l f9, 0(in), 0, 5
                                    psq_l f1, 0(q), 0, 0
                                    ps_mul f9, f9, f1
                                    psq_l f8, 4(in), 0, 5
                                    psq_l f0, 8(q), 0, 0
                                    ps_mul f8, f8, f0
                                    addi in, in, 0x10
                                    ps_sub f6, f9, f8
                                    ps_add f7, f9, f8
                                    ps_madd f5, f8, cc4, f6
                                    ps_nmsub f4, f8, cc4, f7
                                    ps_mul f1, f6, cc2
                                    ps_merge00 f5, f7, f5
                                    ps_nmsub f3, f8, cc2c6a, f1
                                    ps_merge00 f4, f4, f6
                                    ps_sub f3, f3, f7
                                    ps_nmsub f2, f9, cc2c6s, f1
                                    ps_merge11 f7, f7, f3
                                    ps_msub f1, f6, cc4, f3
                                    ps_add f0, f5, f7
                                    ps_sub f2, f2, f1
                                    psq_stu f0, 8(ws), 0, 0
                                    ps_merge11 f6, f1, f2
                                    ps_sub f5, f5, f7
                                    ps_add f9, f4, f6
                                    ps_sub f8, f4, f6
                                    psq_stu f9, 8(ws), 0, 0
                                    ps_merge10 f8, f8, f8
                                    ps_merge10 f5, f5, f5
                                    psq_stu f8, 8(ws), 0, 0
                                    addi q, q, 0x20
                                    psq_stu f5, 8(ws), 0, 0
                                }
                            }
                        } else {
                            asm {
                                psq_l f1, 0(in), 0, 5
                                psq_l f5, 0(q), 0, 0
                                ps_mul f1, f1, f5
                                psq_l f0, 4(in), 0, 5
                                psq_l f4, 8(q), 0, 0
                                ps_mul f0, f0, f4
                                psq_l f7, 8(in), 0, 5
                                psq_l f3, 0x10(q), 0, 0
                                ps_merge01 f9, f1, f0
                                psq_l f6, 0xc(in), 0, 5
                                ps_merge01 f8, f0, f1
                                psq_l f2, 0x18(q), 0, 0
                                ps_madd f5, f7, f3, f9
                                ps_nmsub f4, f7, f3, f9
                                ps_madd f3, f6, f2, f8
                                ps_nmsub f2, f6, f2, f8
                                ps_add f9, f5, f3
                                ps_sub f6, f5, f3
                                ps_msub f7, f2, cc4, f3
                                ps_sub f1, f2, f4
                                ps_add f8, f4, f7
                                ps_sub f7, f4, f7
                                ps_mul f1, f1, cc2
                                ps_merge00 f8, f9, f8
                                ps_nmsub f3, f4, cc2c6a, f1
                                ps_msub f5, f2, cc2c6s, f1
                                ps_merge00 f7, f7, f6
                                ps_sub f3, f3, f9
                                addi in, in, 0x10
                                ps_madd f4, f6, cc4, f3
                                ps_merge11 f2, f9, f3
                                ps_sub f5, f5, f4
                                ps_add f6, f8, f2
                                ps_merge11 f5, f4, f5
                                ps_sub f9, f8, f2
                                psq_stu f6, 8(ws), 0, 0
                                ps_add f4, f7, f5
                                ps_sub f3, f7, f5
                                ps_merge10 f4, f4, f4
                                psq_stu f3, 8(ws), 0, 0
                                ps_merge10 f9, f9, f9
                                psq_stu f4, 8(ws), 0, 0
                                addi q, q, 0x20
                                psq_stu f9, 8(ws), 0, 0
                            }
                        }
                    }
                    stride = info->components[c].width;
                    base = info->components[c].tile;
                    ws = __THPIDCTWorkspace;
                    off = x + y * stride;
                    for (k = 0; k < 4; k++) {
                        asm {
                            psq_l f9, 0(ws), 0, 0
                            psq_l f8, 0x80(ws), 0, 0
                            add out, base, off
                            ps_add f3, f9, f8
                            psq_l f7, 0x40(ws), 0, 0
                            ps_sub f1, f9, f8
                            ps_add f3, f3, bias
                            psq_l f6, 0xc0(ws), 0, 0
                            ps_add f2, f7, f6
                            ps_sub f0, f7, f6
                            psq_l f5, 0x20(ws), 0, 0
                            ps_add f9, f3, f2
                            ps_add f1, f1, bias
                            psq_l f4, 0x60(ws), 0, 0
                            ps_msub f0, f0, cc4, f2
                            ps_sub f6, f3, f2
                            psq_l f3, 0xa0(ws), 0, 0
                            ps_add f8, f1, f0
                            psq_l f2, 0xe0(ws), 0, 0
                            ps_sub f7, f1, f0
                            ps_add f1, f3, f4
                            ps_sub f3, f3, f4
                            ps_add f0, f5, f2
                            ps_sub f5, f5, f2
                            ps_add f2, f0, f1
                            ps_sub f4, f0, f1
                            ps_add f1, f3, f5
                            ps_add f0, f9, f2
                            ps_mul f1, f1, cc2
                            ps_sub f9, f9, f2
                            ps_madd f3, f3, cc2c6a, f1
                            psq_st f0, 0(out), 0, 6
                            ps_sub f3, f3, f2
                            ps_msub f5, f5, cc2c6s, f1
                            ps_add f0, f8, f3
                            ps_msub f4, f4, cc4, f3
                            ps_sub f8, f8, f3
                            psq_stux f0, out, stride, 0, 6
                            ps_add f1, f7, f4
                            ps_add f5, f5, f4
                            psq_stux f1, out, stride, 0, 6
                            ps_sub f0, f6, f5
                            ps_add f6, f6, f5
                            psq_stux f0, out, stride, 0, 6
                            ps_sub f1, f7, f4
                            psq_stux f6, out, stride, 0, 6
                            addi ws, ws, 8
                            psq_stux f1, out, stride, 0, 6
                            addi off, off, 2
                            psq_stux f8, out, stride, 0, 6
                            psq_stux f9, out, stride, 0, 6
                        }
                    }
                    x += 8;
                }
                b += (u8)comp->blocksH;
            }
        }
        if (info->RST) {
            info->currMCU--;
            if (info->currMCU == 0) {
                info->currMCU = info->nMCU;
                info->cnt = 33;
                for (c = 0; c < info->nComponents; c++) {
                    info->components[c].predDC = 0;
                }
            }
        }
    }
    info->currMCURow++;
    info->rowY += info->mcuRowHeight;
    return info->currMCURow < info->mcuRows ? 0 : 1;
}

u8 __THPDecompressRowPlanar(THPFileInfo* info)
{
    register f32 bias;
    register f32 cc2c6a;
    register f32 cc2c6s;
    register f32 cc2;
    register f32 cc4;
    /* The IDCT's fourteen paired temporaries, one name each. Declared in this
     * order the compiler gives them f0..f13, and the update-form stores keep
     * r24 for the workspace. */
    register f32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6;
    register f32 tmp7, tmp8, tmp9, tmp10, tmp11, tmp12, tmp13;
    register u8* out1;
    u8 c;
    register u8* out0;
    u8 i;
    register u32 off1;
    register u32 itmp0;
    register u32 itmp1;
    register f32* ws;
    u8 h;
    u8 v;
    register u32 itmp3;
    register s32 y;
    register u32 itmp2;
    u8 b;
    register f32* q;
    register THPCoeff* in;
    register u8* base;
    THPComponent* comp;
    u8 j;
    register s32 x;

    cc4 = 1.4142135f;
    cc2 = 1.847759f;
    cc2c6s = 1.0823922f;
    cc2c6a = -2.613126f;
    bias = 1024.0f;
    for (i = 0; i < info->MCUsPerRow; i++) {
        for (j = 0; j < info->blocksPerMCU; j++) {
            __THPDecodeBlock(info, info->blockComponent[j], info->mcuBuffer[j]);
        }
        b = 0;
        for (c = 0; c < info->nComponents; c++) {
            comp = &info->components[c];
            y = info->rowY >> (info->samplingVMax - comp->samplingV);
            for (v = 0; v < comp->blocksV; v++, y += 8) {
                x = i * comp->mcuWidth * 4;
                for (h = 0; h < comp->blocksH; h++) {
                    {
                        in = info->mcuBuffer[b + h];
                        q = info->quantTabs[info->components[c].quantizationTableSelector];
                        ws = __THPIDCTWorkspace - 2;
                        asm {
        li itmp2, 0x8
        mtctr itmp2
    _L80299E64:
        psq_l tmp7, 0x0(in), 0, 5
        psq_l tmp6, 0x0(q), 0, 0
        ps_mul tmp7, tmp7, tmp6
        lwz itmp0, 0xc(in)
        lwz itmp3, 0x8(in)
        or itmp0, itmp0, itmp3
        lwz itmp1, 0x4(in)
        lhz itmp2, 0x2(in)
    _L80299E84:
        cmpwi itmp0, 0x0
        bne _L80299FD0
        cmpwi itmp1, 0x0
        bne _L80299F34
        cmpwi itmp2, 0x0
        bne _L80299EC0
        ps_merge00 tmp4, tmp7, tmp7
        addi q, q, 0x20
        psq_stu tmp4, 0x8(ws), 0, 0
        psq_stu tmp4, 0x8(ws), 0, 0
        addi in, in, 0x10
        psq_stu tmp4, 0x8(ws), 0, 0
        psq_stu tmp4, 0x8(ws), 0, 0
        bdnz _L80299E64
        b _L8029A098
    _L80299EC0:
        ps_msub tmp13, tmp7, cc2, tmp7
        addi in, in, 0x10
        ps_merge00 tmp2, tmp7, tmp7
        addi q, q, 0x20
        ps_sub tmp1, cc2, cc2c6s
        lwz itmp1, 0x4(in)
        ps_msub tmp12, tmp7, cc4, tmp13
        lhz itmp2, 0x2(in)
        ps_merge11 tmp10, tmp7, tmp13
        psq_l tmp6, 0x0(q), 0, 0
        ps_nmsub tmp11, tmp7, tmp1, tmp12
        ps_add tmp8, tmp2, tmp10
        psq_l tmp7, 0x0(in), 0, 5
        ps_merge11 tmp9, tmp12, tmp11
        ps_sub tmp10, tmp2, tmp10
        lwz itmp0, 0xc(in)
        ps_add tmp3, tmp2, tmp9
        lwz itmp3, 0x8(in)
        ps_sub tmp9, tmp2, tmp9
        psq_stu tmp8, 0x8(ws), 0, 0
        ps_merge10 tmp9, tmp9, tmp9
        psq_stu tmp3, 0x8(ws), 0, 0
        ps_merge10 tmp10, tmp10, tmp10
        or itmp0, itmp0, itmp3
        psq_stu tmp9, 0x8(ws), 0, 0
        ps_mul tmp7, tmp7, tmp6
        psq_stu tmp10, 0x8(ws), 0, 0
        bdnz _L80299E84
        b _L8029A098
    _L80299F34:
        psq_l tmp1, 0x4(in), 0, 5
        psq_l tmp2, 0x8(q), 0, 0
        addi in, in, 0x10
        ps_mul tmp1, tmp1, tmp2
        addi q, q, 0x20
        ps_sub tmp12, tmp7, tmp1
        ps_add tmp13, tmp7, tmp1
        lwz itmp0, 0xc(in)
        ps_madd tmp11, tmp1, cc4, tmp12
        ps_nmsub tmp10, tmp1, cc4, tmp13
        ps_mul tmp3, tmp12, cc2
        ps_merge00 tmp11, tmp13, tmp11
        lwz itmp3, 0x8(in)
        ps_nmsub tmp9, tmp1, cc2c6a, tmp3
        ps_merge00 tmp10, tmp10, tmp12
        lwz itmp1, 0x4(in)
        ps_sub tmp9, tmp9, tmp13
        ps_nmsub tmp8, tmp7, cc2c6s, tmp3
        lhz itmp2, 0x2(in)
        ps_merge11 tmp13, tmp13, tmp9
        ps_msub tmp3, tmp12, cc4, tmp9
        psq_l tmp7, 0x0(in), 0, 5
        ps_add tmp2, tmp11, tmp13
        ps_sub tmp8, tmp8, tmp3
        psq_l tmp6, 0x0(q), 0, 0
        ps_merge11 tmp12, tmp3, tmp8
        ps_sub tmp11, tmp11, tmp13
        psq_stu tmp2, 0x8(ws), 0, 0
        ps_add tmp4, tmp10, tmp12
        ps_sub tmp1, tmp10, tmp12
        or itmp0, itmp0, itmp3
        psq_stu tmp4, 0x8(ws), 0, 0
        ps_merge10 tmp1, tmp1, tmp1
        ps_merge10 tmp11, tmp11, tmp11
        psq_stu tmp1, 0x8(ws), 0, 0
        ps_mul tmp7, tmp7, tmp6
        psq_stu tmp11, 0x8(ws), 0, 0
        bdnz _L80299E84
        b _L8029A098
    _L80299FD0:
        psq_l tmp2, 0x4(in), 0, 5
        psq_l tmp10, 0x8(q), 0, 0
        ps_mul tmp2, tmp2, tmp10
        psq_l tmp13, 0x8(in), 0, 5
        psq_l tmp9, 0x10(q), 0, 0
        ps_merge01 tmp4, tmp7, tmp2
        psq_l tmp12, 0xc(in), 0, 5
        ps_merge01 tmp1, tmp2, tmp7
        psq_l tmp8, 0x18(q), 0, 0
        addi in, in, 0x10
        ps_madd tmp11, tmp13, tmp9, tmp4
        ps_nmsub tmp10, tmp13, tmp9, tmp4
        ps_madd tmp9, tmp12, tmp8, tmp1
        ps_nmsub tmp8, tmp12, tmp8, tmp1
        addi q, q, 0x20
        ps_add tmp4, tmp11, tmp9
        ps_sub tmp12, tmp11, tmp9
        ps_msub tmp13, tmp8, cc4, tmp9
        lwz itmp0, 0xc(in)
        ps_sub tmp3, tmp8, tmp10
        ps_add tmp1, tmp10, tmp13
        ps_sub tmp13, tmp10, tmp13
        ps_mul tmp3, tmp3, cc2
        lwz itmp3, 0x8(in)
        ps_merge00 tmp1, tmp4, tmp1
        ps_nmsub tmp9, tmp10, cc2c6a, tmp3
        ps_msub tmp11, tmp8, cc2c6s, tmp3
        lwz itmp1, 0x4(in)
        ps_sub tmp9, tmp9, tmp4
        ps_merge00 tmp13, tmp13, tmp12
        lhz itmp2, 0x2(in)
        ps_madd tmp10, tmp12, cc4, tmp9
        ps_merge11 tmp8, tmp4, tmp9
        psq_l tmp7, 0x0(in), 0, 5
        ps_sub tmp11, tmp11, tmp10
        ps_add tmp12, tmp1, tmp8
        psq_l tmp6, 0x0(q), 0, 0
        ps_merge11 tmp11, tmp10, tmp11
        ps_sub tmp4, tmp1, tmp8
        ps_mul tmp7, tmp7, tmp6
        ps_add tmp10, tmp13, tmp11
        ps_sub tmp9, tmp13, tmp11
        psq_stu tmp12, 0x8(ws), 0, 0
        ps_merge10 tmp10, tmp10, tmp10
        psq_stu tmp9, 0x8(ws), 0, 0
        ps_merge10 tmp4, tmp4, tmp4
        psq_stu tmp10, 0x8(ws), 0, 0
        or itmp0, itmp0, itmp3
        psq_stu tmp4, 0x8(ws), 0, 0
        bdnz _L80299E84
        
    _L8029A098:
                        }
                    }
                    {
                        itmp2 = info->components[c].width;
                        ws = __THPIDCTWorkspace;
                        base = info->components[c].tile;
                        asm {
        psq_l tmp7, 0x0(ws), 0, 0
        mullw itmp0, itmp2, y
        psq_l tmp6, 0x80(ws), 0, 0
        psq_l tmp5, 0x40(ws), 0, 0
        slwi off1, itmp2, 2
        ps_add tmp9, tmp7, tmp6
        add itmp0, itmp0, x
        psq_l tmp4, 0xc0(ws), 0, 0
        ps_sub tmp3, tmp7, tmp6
        add off1, itmp0, off1
        ps_add tmp9, tmp9, bias
        li itmp1, 0x3
        ps_add tmp8, tmp5, tmp4
        
        add out0, base, itmp0
        ps_sub tmp2, tmp5, tmp4
        add out1, base, off1
        ps_add tmp4, tmp9, tmp8
        mtctr itmp1
        ps_add tmp3, tmp3, bias
    _L8029A0F0:
        psq_l tmp11, 0x20(ws), 0, 0
        ps_msub tmp2, tmp2, cc4, tmp8
        psq_l tmp10, 0x60(ws), 0, 0
        ps_sub tmp12, tmp9, tmp8
        ps_add tmp1, tmp3, tmp2
        psq_l tmp9, 0xa0(ws), 0, 0
        ps_sub tmp13, tmp3, tmp2
        psq_l tmp8, 0xe0(ws), 0, 0
        ps_add tmp3, tmp9, tmp10
        ps_sub tmp9, tmp9, tmp10
        ps_add tmp2, tmp11, tmp8
        ps_sub tmp11, tmp11, tmp8
        addi ws, ws, 0x8
        ps_add tmp8, tmp2, tmp3
        ps_sub tmp10, tmp2, tmp3
        psq_l tmp7, 0x0(ws), 0, 0
        ps_add tmp3, tmp9, tmp11
        psq_l tmp6, 0x80(ws), 0, 0
        ps_add tmp2, tmp4, tmp8
        ps_mul tmp3, tmp3, cc2
        psq_l tmp5, 0x40(ws), 0, 0
        ps_sub tmp0, tmp4, tmp8
        ps_madd tmp9, tmp9, cc2c6a, tmp3
        psq_l tmp4, 0xc0(ws), 0, 0
        ps_sub tmp9, tmp9, tmp8
        addi itmp0, itmp0, 0x2
        psq_st tmp2, 0x0(out0), 0, 6
        ps_msub tmp11, tmp11, cc2c6s, tmp3
        ps_add tmp2, tmp1, tmp9
        ps_msub tmp10, tmp10, cc4, tmp9
        ps_sub tmp1, tmp1, tmp9
        psq_stu tmp2, 0x8(out0), 0, 6
        ps_add tmp3, tmp13, tmp10
        ps_add tmp11, tmp11, tmp10
        psq_stu tmp3, 0x8(out0), 0, 6
        addi off1, off1, 0x2
        ps_sub tmp2, tmp12, tmp11
        ps_add tmp3, tmp12, tmp11
        psq_stu tmp2, 0x8(out0), 0, 6
        ps_sub tmp2, tmp13, tmp10
        ps_add tmp9, tmp7, tmp6
        psq_st tmp3, 0x0(out1), 0, 6
        ps_sub tmp3, tmp7, tmp6
        ps_add tmp9, tmp9, bias
        psq_stu tmp2, 0x8(out1), 0, 6
        ps_add tmp8, tmp5, tmp4
        ps_sub tmp2, tmp5, tmp4
        psq_stu tmp1, 0x8(out1), 0, 6
        add out0, base, itmp0
        ps_add tmp4, tmp9, tmp8
        psq_stu tmp0, 0x8(out1), 0, 6
        ps_add tmp3, tmp3, bias
        add out1, base, off1
        bdnz _L8029A0F0
        psq_l tmp11, 0x20(ws), 0, 0
        ps_msub tmp2, tmp2, cc4, tmp8
        psq_l tmp10, 0x60(ws), 0, 0
        ps_sub tmp12, tmp9, tmp8
        ps_add tmp1, tmp3, tmp2
        psq_l tmp9, 0xa0(ws), 0, 0
        ps_sub tmp13, tmp3, tmp2
        psq_l tmp8, 0xe0(ws), 0, 0
        ps_add tmp3, tmp9, tmp10
        ps_sub tmp9, tmp9, tmp10
        ps_add tmp2, tmp11, tmp8
        ps_sub tmp11, tmp11, tmp8
        ps_add tmp8, tmp2, tmp3
        ps_sub tmp10, tmp2, tmp3
        ps_add tmp3, tmp9, tmp11
        ps_add tmp2, tmp4, tmp8
        ps_mul tmp3, tmp3, cc2
        ps_sub tmp0, tmp4, tmp8
        ps_madd tmp9, tmp9, cc2c6a, tmp3
        psq_st tmp2, 0x0(out0), 0, 6
        ps_sub tmp9, tmp9, tmp8
        ps_msub tmp11, tmp11, cc2c6s, tmp3
        psq_st tmp0, 0x18(out1), 0, 6
        ps_add tmp2, tmp1, tmp9
        ps_msub tmp10, tmp10, cc4, tmp9
        ps_sub tmp1, tmp1, tmp9
        psq_st tmp2, 0x8(out0), 0, 6
        ps_add tmp3, tmp13, tmp10
        ps_add tmp11, tmp11, tmp10
        psq_st tmp3, 0x10(out0), 0, 6
        ps_sub tmp2, tmp12, tmp11
        psq_st tmp1, 0x10(out1), 0, 6
        ps_add tmp3, tmp12, tmp11
        psq_st tmp2, 0x18(out0), 0, 6
        ps_sub tmp2, tmp13, tmp10
        psq_st tmp3, 0x0(out1), 0, 6
        psq_st tmp2, 0x8(out1), 0, 6
        
                        }
                    }
                    x += 32;
                }
                b += (u8)comp->blocksH;
            }
        }
        if (info->RST) {
            info->currMCU--;
            if (info->currMCU == 0) {
                info->currMCU = info->nMCU;
                info->cnt = 33;
                for (c = 0; c < info->nComponents; c++) {
                    info->components[c].predDC = 0;
                }
            }
        }
    }
    info->currMCURow++;
    info->rowY += info->mcuRowHeight;
    return info->currMCURow < info->mcuRows ? 0 : 1;
}

static void __THPDecodeBlock(THPFileInfo* info, u8 c, THPCoeff* block)
{
    THPHuffmanTab* ac;
    s32 s;
    s32 k;
    s32 r;
    s32 v;
    s16 diff;
    u8 dcTab;

    __dcbz(block, 0);
    dcTab = info->components[c].DCTableSelector << 1;
    __dcbz(block, 32);
    k = __THPHuffDecode(info, dcTab);
    __dcbz(block, 64);
    diff = 0;
    __dcbz(block, 96);
    ac = &info->huffmanTabs[(u8) ((info->components[c].ACTableSelector << 1) + 1)];
    if (k != 0) {
        diff = __THPReceive(info, k);
        if (__cntlzw(diff) > 32 - k) {
            diff += (-1 << k) + 1;
        }
    }
    block[0] = info->components[c].predDC += diff;

    for (k = 1; k < 64; k++) {
        r = __THPHuffDecodeTab(info, ac);
        s = r & 15;
        r >>= 4;
        if (s != 0) {
            k += r;
            v = __THPReceive(info, s);
            if (__cntlzw(v) > 32 - s) {
                v += (-1 << s) + 1;
            }
            block[__THPJpegNaturalOrder[k]] = v;
        } else {
            if (r != 15) {
                break;
            }
            k += 15;
        }
    }
}

static s32 __THPReceive(THPFileInfo* info, u8 n)
{
    s32 v;
    s32 i;

    v = __THPGetBit(info);
    if (n == 1) {
        return v;
    }
    if (n == 2) {
        return (v << 1) + __THPGetBit(info);
    }
    if (n == 3) {
        v = (v << 1) + __THPGetBit(info);
        return (v << 1) + __THPGetBit(info);
    }
    v = (v << 1) + __THPGetBit(info);
    v = (v << 1) + __THPGetBit(info);
    v = (v << 1) + __THPGetBit(info);
    if (n == 4) {
        return v;
    }
    for (i = 4; i < n; i++) {
        v = (v << 1) + __THPGetBit(info);
    }
    return v;
}

static s32 __THPHuffDecode(THPFileInfo* info, u8 tabIndex)
{
    THPHuffmanTab* h;
    s32 code;
    s32 l;

    h = &info->huffmanTabs[tabIndex];
    l = 1;
    code = __THPGetBit(info);
    while (code > h->maxCode[l]) {
        code <<= 1;
        code |= __THPGetBit(info);
        l++;
    }
    return h->Vij[(s32)(code + h->valPtr[l])];
}

static s32 __THPHuffDecodeTab(THPFileInfo* info, THPHuffmanTab* h)
{
    s32 code;
    s32 cnt;

    cnt = 1;
    code = __THPGetBit(info);
    while (code > h->maxCode[cnt]) {
        code <<= 1;
        code |= __THPGetBit(info);
        cnt++;
    }
    return h->Vij[(s32)(code + h->valPtr[cnt])];
}

void __THPYUV422ToYUYV(register u8* dst, register u8* y, register u8* u, register u8* v, u32 n)
{
    register f32 c0 = 16.5f;
    register f32 c1 = 0.8595f;
    register f32 c2 = 0.8757f;
    register f32 c3 = 0.878f;
    u32 i;
    for (i = 0; i < n; i += 4) {
        asm {
            psq_lu f4, 2(y), 0, 2
            psq_lu f6, 2(u), 0, 2
            ps_madd f4, f4, c1, c0
            ps_madd f6, f6, c2, c0
            psq_lu f5, 2(y), 0, 2
            psq_lu f7, 2(v), 0, 2
            ps_madd f5, f5, c1, c0
            ps_madd f7, f7, c3, c0
            ps_merge00 f8, f4, f6
            ps_merge10 f4, f4, f7
            psq_stu f8, 2(dst), 0, 2
            psq_stu f4, 2(dst), 0, 2
            ps_merge01 f4, f5, f6
            ps_merge11 f5, f5, f7
            psq_stu f4, 2(dst), 0, 2
            psq_stu f5, 2(dst), 0, 2
        }
    }
}

void __THPYUV444ToYUYV(register u8* dst, register u8* y, register u8* u, register u8* v, u32 n)
{
    register f32 c0 = 16.5f;
    register f32 c1 = 0.8595f;
    register f32 c2 = 0.8757f;
    register f32 c3 = 0.878f;
    u32 i;
    asm {
        ps_merge00 f4, c1, c2
        ps_merge00 f5, c1, c3
    }
    for (i = 0; i < n; i += 2) {
        asm {
            psq_lu c1, 2(y), 0, 2
            psq_lu c3, 2(v), 0, 7
            psq_lu c2, 2(u), 0, 7
            ps_sum0 c3, c3, c1, c3
            ps_sum1 c1, c2, c1, c2
            ps_merge10 c3, c3, c3
            ps_madd c1, c1, f4, c0
            ps_madd c3, c3, f5, c0
            psq_stu c1, 2(dst), 0, 2
            psq_stu c3, 2(dst), 0, 2
        }
    }
}

void __THPYUV422ToRGBA8(register u8* dst, register u8* y, register u8* u, register u8* v, register u8* a)
{
    register f32 c0 = 128.0f;
    register f32 c1 = 1.4026f;
    register f32 c2 = -0.71414f;
    register f32 c3 = -0.34414f;
    register f32 c4 = 1.772f;
    asm {
        psq_l f5, 0(u), 0, 2
        psq_l f6, 0(v), 0, 2
        ps_sub f5, f5, c0
        ps_sub f6, f6, c0
        psq_l c0, 0(y), 0, 2
        psq_l f9, 0(a), 1, 2
        ps_madds0 f8, c4, f5, c0
        ps_madds0 f7, c2, f6, c0
        ps_madds0 c0, c1, f6, c0
        ps_madds0 f7, c3, f5, f7
        ps_merge00 f10, f9, c0
        ps_merge00 f11, f7, f8
        psq_st f10, 0(dst), 0, 2
        psq_st f11, 0x20(dst), 0, 2
        ps_merge01 f10, f9, c0
        ps_merge11 f11, f7, f8
        psq_st f10, 2(dst), 0, 2
        psq_st f11, 0x22(dst), 0, 2
        psq_l c0, 2(y), 0, 2
        ps_madds1 f8, c4, f5, c0
        ps_madds1 f7, c2, f6, c0
        ps_madds1 c0, c1, f6, c0
        ps_madds1 f7, c3, f5, f7
        ps_merge00 f10, f9, c0
        ps_merge00 f11, f7, f8
        psq_st f10, 4(dst), 0, 2
        psq_st f11, 0x24(dst), 0, 2
        ps_merge01 f10, f9, c0
        ps_merge11 f11, f7, f8
        psq_st f10, 6(dst), 0, 2
        psq_st f11, 0x26(dst), 0, 2
    }
}

void __THPYUV444ToRGBA8(register u8* dst, register u8* y, register u8* u, register u8* v, register u8* a)
{
    register f32 c0 = 128.0f;
    register f32 c1 = 1.4026f;
    register f32 c2 = -0.71414f;
    register f32 c3 = -0.34414f;
    register f32 c4 = 1.772f;
    asm {
        psq_l f6, 0(u), 0, 2
        psq_l f7, 0(v), 0, 2
        ps_sub f6, f6, c0
        ps_sub f7, f7, c0
        psq_l f5, 0(y), 0, 2
        psq_l f10, 0(a), 1, 2
        ps_madd f9, f6, c4, f5
        ps_madd f8, f7, c2, f5
        ps_madd f5, f7, c1, f5
        ps_madd f8, f6, c3, f8
        ps_merge00 f6, f10, f5
        ps_merge00 f7, f8, f9
        psq_st f6, 0(dst), 0, 2
        psq_st f7, 0x20(dst), 0, 2
        ps_merge01 f6, f10, f5
        ps_merge11 f7, f8, f9
        psq_st f6, 2(dst), 0, 2
        psq_st f7, 0x22(dst), 0, 2
        psq_l f6, 2(u), 0, 2
        psq_l f7, 2(v), 0, 2
        ps_sub f6, f6, c0
        ps_sub f7, f7, c0
        psq_l f5, 2(y), 0, 2
        ps_madd f9, f6, c4, f5
        ps_madd f8, f7, c2, f5
        ps_madd f5, f7, c1, f5
        ps_madd f8, f6, c3, f8
        ps_merge00 f6, f10, f5
        ps_merge00 f7, f8, f9
        psq_st f6, 4(dst), 0, 2
        psq_st f7, 0x24(dst), 0, 2
        ps_merge01 f6, f10, f5
        ps_merge11 f7, f8, f9
        psq_st f6, 6(dst), 0, 2
        psq_st f7, 0x26(dst), 0, 2
    }
}

s32 THPDecGetInfo(u8* data, THPDecDesc* out)
{
    u8 hSample[4];
    u8 vSample[4];
    u8 componentId[4];
    u8 quantizationSelector[4];
    u8 unused[12];
    u8 marker;
    u8 componentCount;
    u8 i;
    u32 j;
    u16 length;

    memset(out, 0, sizeof(THPDecDesc));

    {
        u8 soi0 = *data++;
        u8 soi1 = *data++;

        if (soi0 != 0xFF || soi1 != 0xD8) {
            return 0;
        }
    }

    for (;;) {
        if (*data++ != 0xFF) {
            return 0;
        }

        while (*data == 0xFF) {
            data++;
        }
        marker = *data++;

        if (marker == 0xC0) {
            out->height = data[4] | (data[3] << 8);
            out->width = data[6] | (data[5] << 8);
            componentCount = data[7];
            data += 8;

            if (componentCount != 3) {
                return 0;
            }

            for (i = 0; i < componentCount; i++) {
                u8 factors;

                data++;
                factors = *data++;
                hSample[i] = (u8) (factors >> 4);
                vSample[i] = (u8) (factors & 0xF);
                data++;
            }

            if (hSample[0] / hSample[1] == 2 && hSample[0] / hSample[2] == 2) {
                if (vSample[0] / vSample[1] == 2 &&
                    vSample[0] / vSample[2] == 2)
                {
                    out->format = 4;
                } else if (vSample[0] == vSample[1] &&
                           vSample[0] == vSample[2])
                {
                    out->format = 2;
                }
            } else if (hSample[0] == hSample[1] && hSample[0] == hSample[2]) {
                if (vSample[0] == vSample[1] && vSample[0] == vSample[2]) {
                    out->format = 1;
                }
            } else {
                return 0;
            }
            break;
        } else if (0xC0 <= marker && marker <= 0xFE) {
            length = data[1] | (data[0] << 8);
            data += 2;

            for (j = 0; j < (u32) (length - 2); j++) {
                data++;
            }
        } else {
            return 0;
        }
    }

    return 1;
}

u32 THPDecGetWorkSize(THPDecDesc* desc)
{
    if (desc->format == 4) {
        return (desc->width + desc->width / 2) * 16 + 0x2400;
    } else if (desc->format == 2) {
        return desc->width * 16 + (desc->width / 2) * 32 + 0x2400;
    } else if (desc->format == 1) {
        return desc->width * 0x30 + 0x2400;
    }
    return 0;
}

s32 THPVideoDecode(THPDecHandle* handle, u8* statusOut, THPFileInfo* work, void* data, THPDecDesc* desc)
{
    u8 done;
    THPFileInfo* info;
    u8 status;
    s32 length;
    u32 j;

    handle->data = data;
    handle->info = work;
    if (work == NULL) {
        goto _err_no_work;
    }

    info = work;
    memset(info, 0, 0x7C8);
    info->scratch = (u8*) info;
    info->scratch += 0x7E0;
    info->file = info->scanStart;
    info->cnt = 33;
    info->rowY = 0;
    info->decodedY = 0;
    info->currMCURow = 0;
    info->x41D = 0;
    info->x40C = 0;
    info->x40E = 0;
    info->validHuffmanTabs = 0;
    info->validQuantTabs = 0;

    __THPSetupBuffers(info);

    done = 0;
    info->file = handle->data;

    for (;;) {
        if ((*(info->file)++) != 0xFF) {
            goto _err_bad_syntax;
        }

        while (*info->file == 0xFF) {
            info->file++;
        }

        status = (*(info->file)++);

        if (status <= 0xD7) {
            if (status == 0xC4) {
                status = __THPReadHuffmanTableSpecification(info);
                if (status != 0) {
                    goto _err_bad_status;
                }
            } else if (status == 0xC0) {
                status = __THPReadFrameHeader(info);
                info->outputFormat = desc->format;
                if (status != 0) {
                    goto _err_bad_status;
                }
            } else {
                *statusOut = 5;
                return 0;
            }
        } else if (0xD8 <= status && status <= 0xDF) {
            if (status == 0xDD) {
                info->RST = 1;
                info->file += 2;
                info->nMCU = (u16) ((info->file[0] << 8) | info->file[1]);
                info->file += 2;
                info->currMCU = info->nMCU;
            } else if (status == 0xDB) {
                status = __THPReadQuantizationTable(info);
                if (status != 0) {
                    goto _err_bad_status;
                }
            } else if (status == 0xDA) {
                status = __THPReadScaneHeader(info);
                if (status != 0) {
                    goto _err_bad_status;
                }
                done = 1;
                info->scanStart = info->file;
            } else if (status != 0xD8) {
                *statusOut = 5;
                return 0;
            }
        } else if (0xE0 <= status) {
            if (0xE0 <= status && status <= 0xEF) {
                __THPSkipSegment(&info->file);
            } else if (status == 0xFE) {
                length = (info->file[0] << 8) | info->file[1];
                info->file += 2;
                for (j = 0; j < length - 2; j++) {
                    info->file++;
                }
            } else {
                *statusOut = 5;
                return 0;
            }
        }

        if (done) {
            *statusOut = 0;
            return 1;
        }
    }

_err_no_work:
    *statusOut = 2;
    goto _err_exit;

_err_bad_syntax:
    *statusOut = 1;
    goto _err_exit;

_err_bad_status:
    *statusOut = status;

_err_exit:
    return 0;
}

void THPDecDecode(THPDecHandle* handle, void* tileY, void* tileU, void* tileV)
{
    register THPFileInfo* info;
    u32 i;

    info = handle->info;
    info->file = info->scanStart;
    info->cnt = 33;
    info->rowY = 0;
    info->decodedY = 0;
    info->currMCURow = 0;
    info->x41D = 0;
    info->x40C = 0;
    info->x40E = 0;

    info->components[0].tile = tileY;
    if (info->nComponents >= 2) {
        info->components[1].tile = tileU;
    }
    if (info->nComponents >= 3) {
        info->components[2].tile = tileV;
    }

    __THPGQRSetup(info);

    while (info->decodedY < info->yPixelSize) {
        info->rowY = 0;
        __THPDecompressRow(info);
        info->decodedY += info->mcuRowHeight;
        for (i = 0; i < info->nComponents; i++) {
            info->components[i].tile += info->components[i].blocksH *
                                        (info->MCUsPerRow * info->components[i].blocksV) * 64;
        }
    }

    __THPGQRRestore(info);
}

void THPDecDecodeYUYV(THPDecHandle* handle, u8* dst, u32 width, u32 height)
{
    u8 hs;
    u8 vs;
    u32 j;
    u32 ystride;
    u32 uvstride;
    u32 w;
    u32 h;
    u32 i;
    u8* d;
    u8* y;
    THPFileInfo* info;
    u8* u;
    u8* v;

    d = dst - 2;
    info = handle->info;
    info->file = info->scanStart;
    info->cnt = 33;
    info->rowY = 0;
    info->decodedY = 0;
    info->currMCURow = 0;
    info->x41D = 0;
    info->x40C = 0;
    info->x40E = 0;

    w = info->xPixelSize > width ? width : info->xPixelSize;
    h = info->yPixelSize > height ? height : info->yPixelSize;
    hs = info->samplingHMax - info->components[1].samplingH;
    vs = info->samplingVMax - info->components[1].samplingV;
    ystride = info->components[0].width;
    uvstride = info->components[1].width;

    for (i = 0; i < info->nComponents; i++) {
        info->components[i].tile = info->components[i].rowBuffer;
    }
    info->decodedY = 0;

    THP_PERF_START(THPPerfRecords[5]);
    __THPGQRSetup(info);

    while (info->decodedY < h) {
        info->rowY = 0;
        __THPDecompressRow(info);
        info->decodedY += info->mcuRowHeight;
        y = info->components[0].tile - 2;
        u = info->components[1].tile - 2;
        v = info->components[2].tile - 2;
        if (hs == 0) {
            for (j = 0; j < info->mcuRowHeight; j++) {
                __THPYUV444ToYUYV(d, y, u, v, w);
                d += width * 2;
                y += ystride;
                u += uvstride;
                v += uvstride;
            }
        } else if (vs == 0) {
            for (j = 0; j < info->mcuRowHeight; j++) {
                __THPYUV422ToYUYV(d, y, u, v, w);
                d += width * 2;
                y += ystride;
                u += uvstride;
                v += uvstride;
            }
        } else {
            for (j = 0; j < info->mcuRowHeight; j += 2) {
                __THPYUV422ToYUYV(d, y, u, v, w);
                d += width * 2;
                y += ystride;
                __THPYUV422ToYUYV(d, y, u, v, w);
                d += width * 2;
                y += ystride;
                u += uvstride;
                v += uvstride;
            }
        }
    }

    THP_PERF_END(THPPerfRecords[5]);
    THP_PERF_START(THPPerfRecords[9]);
    DCStoreRange(dst, width * height * 2);
    THP_PERF_END(THPPerfRecords[9]);
    __THPGQRRestore(info);
}

void THPDecDecodePlanar(THPDecHandle* handle, u8* tileY, u8* tileU, u8* tileV)
{
    THPFileInfo* info;
    u32 i;
    u32 ysize;
    u32 uvsize;

    info = handle->info;
    info->file = info->scanStart;
    info->cnt = 33;
    info->rowY = 0;
    info->decodedY = 0;
    info->currMCURow = 0;
    info->x41D = 0;
    info->x40C = 0;
    info->x40E = 0;
    info->decodedY = 0;

    info->components[0].tile = tileY;
    if (info->nComponents >= 2) {
        info->components[1].tile = tileU;
    }
    if (info->nComponents >= 3) {
        info->components[2].tile = tileV;
    }

    __THPGQRSetup(info);

    while (info->decodedY < info->yPixelSize) {
        info->rowY = 0;
        __THPDecompressRowPlanar(info);
        info->decodedY += info->mcuRowHeight;
        for (i = 0; i < info->nComponents; i++) {
            info->components[i].tile += info->components[i].blocksH *
                                        (info->MCUsPerRow * info->components[i].blocksV) * 64;
        }
    }

    THP_PERF_START(THPPerfRecords[2]);
    ysize = info->components[0].width * info->components[0].height;
    uvsize = info->components[1].width * info->components[1].height;
    DCStoreRange(tileY, ysize);
    DCStoreRange(tileU, uvsize);
    DCStoreRange(tileV, uvsize);
    THP_PERF_END(THPPerfRecords[2]);
    __THPGQRRestore(info);
}

void THPDecDecodeRGBA8(THPDecHandle* handle, u8* dst, u8 alpha)
{
    THPFileInfo* info;
    u8 hs;
    u8 vs;
    u32 ystride;
    u32 uvstride;
    u32 j;
    u32 k;
    u32 n;
    u8* out;
    u8* y;
    u8* u;
    u8* v;
    u8* yy;
    u8* uu;
    u8* vv;

    out = dst;
    info = handle->info;
    info->file = info->scanStart;
    info->cnt = 33;
    info->rowY = 0;
    info->decodedY = 0;
    info->currMCURow = 0;
    info->x41D = 0;
    info->x40C = 0;
    info->x40E = 0;

    hs = info->samplingHMax - info->components[1].samplingH;
    vs = info->samplingVMax - info->components[1].samplingV;
    ystride = info->components[0].width;
    uvstride = info->components[1].width;

    for (k = 0; k < info->nComponents; k++) {
        info->components[k].tile = info->components[k].rowBuffer;
    }
    info->decodedY = 0;

    THP_PERF_START(THPPerfRecords[5]);
    __THPGQRSetup(info);

    while (info->decodedY < info->yPixelSize) {
        info->rowY = 0;
        __THPDecompressRow(info);
        info->decodedY += info->mcuRowHeight;
        y = info->components[0].tile;
        u = info->components[1].tile;
        v = info->components[2].tile;
        if (hs == 0) {
            for (j = 0; j < (info->mcuRowHeight >> 2); j++) {
                for (n = 0; n < ystride / 4; n++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        __THPYUV444ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += uvstride;
                        vv += uvstride;
                        out += 8;
                    }
                    out += 32;
                    y += 4;
                    u += 4;
                    v += 4;
                }
                y += ystride * 3;
                u += uvstride * 3;
                v += uvstride * 3;
            }
        } else if (vs == 0) {
            for (j = 0; j < (info->mcuRowHeight >> 2); j++) {
                for (n = 0; n < ystride / 4; n++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 4; k++) {
                        __THPYUV422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += uvstride;
                        vv += uvstride;
                        out += 8;
                    }
                    out += 32;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride * 3;
                u += uvstride * 3;
                v += uvstride * 3;
            }
        } else {
            for (j = 0; j < (info->mcuRowHeight >> 2); j++) {
                for (n = 0; n < ystride / 4; n++) {
                    yy = y;
                    uu = u;
                    vv = v;
                    for (k = 0; k < 2; k++) {
                        __THPYUV422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        out += 8;
                        __THPYUV422ToRGBA8(out, yy, uu, vv, &alpha);
                        yy += ystride;
                        uu += uvstride;
                        vv += uvstride;
                        out += 8;
                    }
                    out += 32;
                    y += 4;
                    u += 2;
                    v += 2;
                }
                y += ystride * 3;
                u += uvstride;
                v += uvstride;
            }
        }
    }

    THP_PERF_END(THPPerfRecords[5]);
    THP_PERF_START(THPPerfRecords[2]);
    DCStoreRange(dst, GXGetTexBufferSize(info->xPixelSize, info->yPixelSize, 6, 0, 0));
    THP_PERF_END(THPPerfRecords[2]);
    __THPGQRRestore(info);
}

/* fakematch (pragma): three settings around __THPGetBit only; as file
 * settings they break the rest of the unit (tried 12-23). natural: no pragma.
 * 12-28, with the file's settings (about 12,000 generated forms): plain C is
 * 7 of 37 lines off. With the bit taken by `asm { extrwi b, b, 1, 24 }` and
 * the count stored by `asm { stw t, ... }`, as this file mixes C and asm
 * elsewhere, one line is left: a dead `b` in front of the loop. The compiler
 * puts it before every loop it finds, however it is spelled (goto, while, do,
 * for, asm branches), and a body written wholly in one asm block stops it
 * with an internal error in LoopDetection.c. So either the original compiled
 * this function below -O3 or it was an asm function. */
#pragma push
#pragma optimization_level 2
#pragma scheduling off
#pragma opt_propagation off /* the third of the settings above */
/* Unscheduled: GC/1.2.5's scheduler always orders two stores through a pointer
 * (no offset check, docs/mwcc_internals.md "GC/1.x backend"), so the target's
 * addi-before-stw tails are code-generation order. The separate q/n pointers keep
 * the adds out of place so peephole-forward does not sink them to the branch. */
static s32 __THPGetBit(THPFileInfo* info)
{
    u8* p;
    u8* q;
    u8* n;
    u32 b;
    s32 cnt;
    s32 t;

    cnt = info->cnt;
    if (cnt == 33) {
        p = info->file;
        t = 26;
        b = *p;
        info->cnt = t;
        if (b == 0xFF) goto check;
        n = p + 1;
        info->currByte = b;
        b = (b >> 7) & 1;
        info->file = n;
        goto done;
    again:
        p = q - 1;
    check:
        if (p[1] != 0) {
            b = p[2];
            q = p + 3;
            if (b == 0xFF) goto again;
            info->currByte = b;
            b = (b >> 7) & 1;
            info->file = q;
        } else {
            p += 2;
            info->currByte = b;
            b = (b >> 7) & 1;
            info->file = p;
        }
    } else {
        b = info->currByte;
        t = cnt + 1;
        info->cnt = t;
        b = __rlwnm(b, cnt, 31, 31);
    }
done:
    return b;
}
#pragma pop /* end of the __THPGetBit settings */

/* The handlers above use the external declaration when forming addresses. */
THPPerfRec THPPerfRecords[10];
