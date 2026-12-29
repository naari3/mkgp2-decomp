#ifndef GAME_TYPES_SCENELIGHTSLOT_H
#define GAME_TYPES_SCENELIGHTSLOT_H

struct SceneLightEntry;

/* One of the SCENE_LIGHT_SLOTS scene light slots (g_sceneLightSlots,
 * SceneDrawList.cpp; TransparentDraw.cpp sorts them): the owner (-1 =
 * free), its rank by camera distance, the distance, its state
 * (enum SceneLightState; SceneLights_RegisterArchive) and the light it
 * holds. */
enum { SCENE_LIGHT_SLOTS = 32 };

/* How TransparentDraw.cpp picks the light: the ambient one and the first
 * main one always, then the nearest of the local ones. The game only
 * registers SCENELIGHT_LOCAL ones (and their ambient lights). */
enum SceneLightState {
    SCENELIGHT_AMBIENT = 0,
    SCENELIGHT_MAIN = 1,
    SCENELIGHT_LOCAL_2 = 2,
    SCENELIGHT_LOCAL_3 = 3,
    SCENELIGHT_LOCAL = 4,
    SCENELIGHT_NONE = 5
};

typedef struct SceneLightSlot SceneLightSlot;
struct SceneLightSlot {
    /* 0x000 */ int owner;
    /* 0x004 */ int rank;
    /* 0x008 */ float dist;
    /* 0x00C */ int state; /* enum SceneLightState */
    /* 0x010 */ struct SceneLightEntry *entry;
};

#endif /* GAME_TYPES_SCENELIGHTSLOT_H */
