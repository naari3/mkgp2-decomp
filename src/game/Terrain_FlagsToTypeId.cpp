/* Terrain flags (TerrainFlags.h): the surface type a flag word maps to
 * (g_terrainTypeTable, first match wins), its slip and traction factors,
 * the CUP_DK patch that turns mud splash into water splash, and a debug
 * name. */
#include "game/Terrain_FlagsToTypeId.h"
#include "game/types/RaceContextSlot.h"
#include "game/GameIds.h"
#include "game/types/TerrainTypeEntry.h"
#include "game/TerrainFlags.h"
#include "game/clGame.h"
#include "game/ItemGroundProbe.h"
#include "game/types/mem_fns.h"

TerrainTypeEntry g_terrainTypeTable[9]
    __attribute__((aligned(32))) = {
        { TERRAINF_ROAD | TERRAINF_RUNOFF, TERRAIN_ROAD },
        { TERRAINF_WOODROAD | TERRAINF_MUD, TERRAIN_MUD },
        { TERRAINF_WATER_SPLASH, TERRAIN_WATER_SPLASH },
        { TERRAINF_MUD_SPLASH, TERRAIN_MUD_SPLASH },
        { TERRAINF_SAND, TERRAIN_SAND },
        { TERRAINF_KANAAMI1 | TERRAINF_KANAAMI2, TERRAIN_ROAD },
        { TERRAINF_GRASS, TERRAIN_GRASS },
        { TERRAINF_ISIDATAMI, TERRAIN_ROAD },
        { 0x1000, TERRAIN_ROAD } /* the flag with no name (TerrainFlags.h) */
    };

char g_terrainDebugString[0x400];
extern "C" char *strcat(char *dst, const char *src); /* no game header declares strcat (libc/string.h has strncat only) */

/* ---- traction and slip ---- */

static inline void Terrain_PatchHiInPlace(unsigned int *flags) {
    unsigned int keep = 0;
    unsigned int set = 0;
    if (*flags & TERRAINF_SLIP2) {
        keep |= TERRAINF_SLIP2;
        set |= TERRAINF_SLOWDOWN;
    }
    *flags &= keep;
    *flags |= set;
}

/* Terrain_FlagsToDebugString: debug name for a terrain flag word
 * ("ROAD_ISIDATAMI_..."). In CUP_DK a TERRAINF_MUD_SPLASH surface reads as
 * TERRAINF_WATER_SPLASH and the slip bits are remapped. */
char *Terrain_FlagsToDebugString(unsigned int flags) {
    unsigned int f;
    char *buf = g_terrainDebugString;
    unsigned int g;

    memset(buf, 0, 0x400);
    g = flags;
    f = flags & ~0x00F00000;
    if (g_cupId == CUP_DK && (f & TERRAINF_MUD_SPLASH)) {
        f &= ~TERRAINF_MUD_SPLASH;
        f |= TERRAINF_WATER_SPLASH;
        Terrain_PatchHiInPlace(&g);
    }
    f |= g & 0x00F00000;

    if (f & TERRAINF_ROAD) {
        strcat(buf, "ROAD_");
    }
    if (f & TERRAINF_ISIDATAMI) {
        strcat(buf, "ISIDATAMI_");
    }
    if (f & TERRAINF_RUNOFF) {
        strcat(buf, "_RUNOFF");
    }
    if (f & TERRAINF_WOODROAD) {
        strcat(buf, "_WOODROAD");
    }
    if (f & TERRAINF_WATER) {
        strcat(buf, "_WATER");
    }
    if (f & TERRAINF_SAND) {
        strcat(buf, "_SAND");
    }
    if (f & TERRAINF_MUD) {
        strcat(buf, "_MUD");
    }
    if (f & TERRAINF_WATER_SPLASH) {
        strcat(buf, "_WATER_SPLASH");
    }
    if (f & TERRAINF_MUD_SPLASH) {
        strcat(buf, "_MUD_SPLASH");
    }
    if (f & TERRAINF_KANAAMI1) {
        strcat(buf, "_KANAAMI1");
    }
    if (f & TERRAINF_KANAAMI2) {
        strcat(buf, "_KANAAMI2");
    }
    if (f & TERRAINF_GRASS) {
        strcat(buf, "_GRASS");
    }
    if (f & TERRAINF_SLOWDOWN) {
        strcat(buf, "_SLOWDOWN");
    }
    if (f & TERRAINF_SLIP) {
        strcat(buf, "_SLIP");
    }
    if (f & TERRAINF_SLOWDOWN2) {
        strcat(buf, "_SLOWDOWN2");
    }
    if (f & TERRAINF_SLIP2) {
        strcat(buf, "_SLIP2");
    }
    return buf;
}

/*
 * Terrain traction and slip factors for a face's flags, 0x800A5284..0x800A5384.
 * One unit: the two functions share their float literals.
 */
static inline unsigned int Terrain_PatchHi(unsigned int flags) {
    unsigned int mask = 0;
    unsigned int add = 0;
    if (flags & TERRAINF_SLIP2) {
        mask |= TERRAINF_SLIP2;
        add |= TERRAINF_SLOWDOWN;
    }
    flags &= mask;
    flags |= add;
    return flags;
}

/* The grip factor of the slip flags: 0.63 and 0.56 multiplied in, from
 * 0.9 on DK's second course and 1 elsewhere. */
static inline float Terrain_SlipForFlags(unsigned int flags, int cup) {
    unsigned int f = flags & (TERRAINF_SLIP | TERRAINF_SLIP2);
    float v = 1.0f;
    if (cup == CUP_DK && g_courseVariantIdx == 1) {
        v = 0.9f;
    }
    if (f & TERRAINF_SLIP) {
        v *= 0.63f;
    }
    if (f & TERRAINF_SLIP2) {
        v *= 0.56f;
    }
    return v;
}

/* The cup id is read once into a long (s32) local and shared with the slip
 * helper; the int -> long conversion keeps it in its own register, so no
 * opt_common_subs pragma is needed. */
float Terrain_GetSlipFactor(unsigned int flags) {
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    long cup = g_cupId;
    if (cup == CUP_DK && (f & TERRAINF_MUD_SPLASH)) {
        f &= ~TERRAINF_MUD_SPLASH;
        f |= TERRAINF_WATER_SPLASH;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_SlipForFlags(f, cup);
}

static inline float Terrain_TractionForFlags(unsigned int flags) {
    unsigned int f = flags & (TERRAINF_SLOWDOWN | TERRAINF_SLOWDOWN2);
    if (f & TERRAINF_SLOWDOWN) {
        return 0.56f;
    }
    if (f & TERRAINF_SLOWDOWN2) {
        return 0.42000002f;
    }
    return 1.0f;
}

float Terrain_GetTractionFactor(unsigned int flags) {
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    if (g_cupId == CUP_DK && (f & TERRAINF_MUD_SPLASH)) {
        f &= ~TERRAINF_MUD_SPLASH;
        f |= TERRAINF_WATER_SPLASH;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_TractionForFlags(f);
}

unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags) {
    unsigned int r = flags & 0xFF0FFFFF;
    if (g_cupId == CUP_DK && (flags & TERRAINF_MUD_SPLASH)) {
        r &= ~TERRAINF_MUD_SPLASH;
        r |= TERRAINF_WATER_SPLASH;
    }
    return r;
}

static inline unsigned int Terrain_TestMask(unsigned int mask, unsigned int flags) {
    return (mask & flags) != 0;
}

int Terrain_FlagsToTypeId(unsigned int flags) {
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
