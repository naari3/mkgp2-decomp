#ifndef GAME_TYPES_SCENELIGHTSLOT_H
#define GAME_TYPES_SCENELIGHTSLOT_H

struct SceneLightEntry;

/* One of the SCENE_LIGHT_SLOTS scene light slots (g_sceneLightSlots,
 * SceneDrawList.cpp; TransparentDraw.cpp sorts them): the owner (-1 =
 * free), its rank by camera distance, the distance, its state (0 ambient,
 * 1, 2-4 ranked, 5 unused; SceneLights_RegisterArchive) and the light it
 * holds. */
enum { SCENE_LIGHT_SLOTS = 32 };

typedef struct SceneLightSlot SceneLightSlot;
struct SceneLightSlot {
    /* 0x000 */ int owner;
    /* 0x004 */ int rank;
    /* 0x008 */ float dist;
    /* 0x00C */ int state;
    /* 0x010 */ struct SceneLightEntry *entry;
};

#endif /* GAME_TYPES_SCENELIGHTSLOT_H */
