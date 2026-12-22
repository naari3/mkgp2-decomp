/* ---- Terrain_FlagsToTypeId.c ---- */
#include "game/types/RaceContextSlot.h"
#include "game/types/TerrainTypeEntry.h"

TerrainTypeEntry g_terrainTypeTable[9] = {
    { 3, 1 },
    { 0x24, 3 },
    { 0x40, 4 },
    { 0x80, 5 },
    { 0x10, 2 },
    { 0x300, 1 },
    { 0x400, 6 },
    { 0x800, 1 },
    { 0x1000, 1 }
};
extern int g_cupId;
extern int g_courseVariantIdx;

void RaceContextSlot_Init(RaceContextSlot *slot)
{
    slot->type = -1;
    slot->id = -1;
    slot->phase = 0;
    slot->word0C = 0;
    slot->driver = 0;
    slot->index84 = 0;
    slot->word88 = 0;
    slot->word8C = 0;
    slot->index90 = -1;
    slot->index94 = -1;
}

static inline unsigned int Terrain_TestMask(unsigned int mask, unsigned int flags)
{
    return (mask & flags) != 0;
}

int Terrain_FlagsToTypeId(unsigned int flags)
{
    int id = 0;
    int i;

    for (i = 0; i < 9; i++) {
        if (Terrain_TestMask(g_terrainTypeTable[i].mask, flags) == 1) {
            id = g_terrainTypeTable[i].id;
            break;
        }
    }
    return id;
}

unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags)
{
    unsigned int r = flags & 0xFF0FFFFF;
    if (g_cupId == 2 && (flags & 0x80)) {
        r &= ~0x80;
        r |= 0x40;
    }
    return r;
}

/* ---- Terrain_TractionSlip.c ---- */
/*
 * Terrain traction and slip factors for a face's flags, 0x800A5284..0x800A5384.
 * One unit: the two functions share their float literals.
 */
extern int g_cupId;
extern int g_courseVariantIdx;

static inline unsigned int Terrain_PatchHi(unsigned int flags)
{
    unsigned int mask = 0;
    unsigned int add = 0;
    if (flags & 0x800000) {
        mask |= 0x800000;
        add |= 0x100000;
    }
    flags &= mask;
    flags |= add;
    return flags;
}

static inline float Terrain_TractionForFlags(unsigned int flags)
{
    unsigned int f = flags & 0x500000;
    if (f & 0x100000) {
        return 0.56f;
    }
    if (f & 0x400000) {
        return 0.42000002f;
    }
    return 1.0f;
}

float Terrain_GetTractionFactor(unsigned int flags)
{
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    if (g_cupId == 2 && (f & 0x80)) {
        f &= ~0x80;
        f |= 0x40;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_TractionForFlags(f);
}

static inline float Terrain_SlipForFlags(unsigned int flags, int cup)
{
    unsigned int f = flags & 0xA00000;
    float v = 1.0f;
    if (cup == 2 && g_courseVariantIdx == 1) {
        v = 0.9f;
    }
    if (f & 0x200000) {
        v *= 0.63f;
    }
    if (f & 0x800000) {
        v *= 0.56f;
    }
    return v;
}

/* The cup id is read once into a long (s32) local and shared with the slip
 * helper; the int -> long conversion keeps it in its own register, so no
 * opt_common_subs pragma is needed. */
float Terrain_GetSlipFactor(unsigned int flags)
{
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    long cup = g_cupId;
    if (cup == 2 && (f & 0x80)) {
        f &= ~0x80;
        f |= 0x40;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_SlipForFlags(f, cup);
}

/* ---- Terrain_FlagsToDebugString.c ---- */
#pragma push
#pragma exceptions on
#pragma readonly_strings on
/* Terrain_FlagsToDebugString (0x800A5384): debug name for a terrain flag
 * word ("ROAD_ISIDATAMI_..."). In cup 2 a bit-0x80 surface reads as 0x40
 * and the slip bits are remapped. */
extern char g_terrainDebugString[0x400];
extern void *memset(void *dst, int c, unsigned long n);
extern char *strcat(char *dst, const char *src);

static inline void Terrain_PatchHiInPlace(unsigned int *flags)
{
    unsigned int keep = 0;
    unsigned int set = 0;
    if (*flags & 0x00800000) {
        keep |= 0x00800000;
        set |= 0x00100000;
    }
    *flags &= keep;
    *flags |= set;
}

char *Terrain_FlagsToDebugString(unsigned int flags)
{
    unsigned int f;
    char *buf = g_terrainDebugString;
    unsigned int g;

    memset(buf, 0, 0x400);
    g = flags;
    f = flags & ~0x00F00000;
    if (g_cupId == 2 && (f & 0x80)) {
        f &= ~0x80;
        f |= 0x40;
        Terrain_PatchHiInPlace(&g);
    }
    f |= g & 0x00F00000;

    if (f & 0x1) strcat(buf, "ROAD_");
    if (f & 0x800) strcat(buf, "ISIDATAMI_");
    if (f & 0x2) strcat(buf, "_RUNOFF");
    if (f & 0x4) strcat(buf, "_WOODROAD");
    if (f & 0x8) strcat(buf, "_WATER");
    if (f & 0x10) strcat(buf, "_SAND");
    if (f & 0x20) strcat(buf, "_MUD");
    if (f & 0x40) strcat(buf, "_WATER_SPLASH");
    if (f & 0x80) strcat(buf, "_MUD_SPLASH");
    if (f & 0x100) strcat(buf, "_KANAAMI1");
    if (f & 0x200) strcat(buf, "_KANAAMI2");
    if (f & 0x400) strcat(buf, "_GRASS");
    if (f & 0x100000) strcat(buf, "_SLOWDOWN");
    if (f & 0x200000) strcat(buf, "_SLIP");
    if (f & 0x400000) strcat(buf, "_SLOWDOWN2");
    if (f & 0x800000) strcat(buf, "_SLIP2");
    return buf;
}
#pragma pop
