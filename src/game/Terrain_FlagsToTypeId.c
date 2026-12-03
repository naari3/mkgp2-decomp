#include "game/types/RaceContextSlot.h"
#include "game/types/TerrainTypeEntry.h"

extern TerrainTypeEntry Terrain_FlagsToTypeId_data_8040F100[9];
extern int g_cupId;
extern int g_courseVariantIdx;
extern const float lbl_806D48B0;
extern const float lbl_806D48B4;
extern const float lbl_806D48B8;
extern const float lbl_806D48BC;
extern const float lbl_806D48C0;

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
        if (Terrain_TestMask(Terrain_FlagsToTypeId_data_8040F100[i].mask, flags) == 1) {
            id = Terrain_FlagsToTypeId_data_8040F100[i].id;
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
