/* The scene light pool's slots, 0x8006609C..0x80066350 (the file name is an
 * old guess): set up, cleared, and filled with the lights of an archive's
 * scene_data. TransparentDraw.cpp makes them current each frame. */
#include "game/SceneDrawList.h"
#include "game/types/SceneLightEntry.h"
#include "game/types/SceneLightSlot.h"
#include "game/clRom.h"
#include "game/types/clRom.h"
#include "game/TransparentDraw.h"
extern "C" {
/* The list's zero data: .sbss 0x806D10F0 and the slot table at .bss
 * 0x805987E0. TransparentDraw.cpp (the entry class and the sort) uses the
 * table, the flag and the chain head from here. */
unsigned char g_sceneLightsActive;
int g_sceneLightsNextId;
SceneLightObj *g_sceneLightsHead;
SceneLightSlot g_sceneLightSlots[SCENE_LIGHT_SLOTS];
unsigned int g_sceneLightsUnreadLimit = 8; /* set to 8 here and in Init, never read */
/* sysdolphin/baselib/archive.h returns void *, which C++ does not convert to this unit's BuiltinSceneDesc * */
BuiltinSceneDesc* HSD_ArchiveGetPublicAddress(void*, const char*);
}

/* Set up the 32 light slots (stride 0x14): each gets a
 * `new SceneLightEntry`. */
extern "C" void SceneLights_Init() {
    int i;

    if (g_sceneLightsActive == 1) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (g_sceneLightSlots[i].owner != -1) {
            g_sceneLightSlots[i].owner = -1;
            g_sceneLightSlots[i].state = 5;
        }
        g_sceneLightSlots[i].entry = new SceneLightEntry;
    }
    g_sceneLightsUnreadLimit = 8;
    g_sceneLightsNextId = 0;
    g_sceneLightsHead = 0;
    g_sceneLightsActive = 1;
}

/* Frees every slot's entry, marks the slots free (state 5) and turns the
 * pool off. */
extern "C" void SceneLights_Reset() {
    if (g_sceneLightsActive) {
        for (int i = 0; i < SCENE_LIGHT_SLOTS; i++) {
            SceneLightSlot *slot = &g_sceneLightSlots[i];
            if (slot->owner != -1) {
                slot->owner = -1;
                slot->state = 5;
            }
            if (slot->entry) {
                delete slot->entry;
            }
            slot->entry = 0;
        }
        g_sceneLightsNextId = 0;
        g_sceneLightsHead = 0;
        g_sceneLightsActive = 0;
    }
}

static inline SceneLightSlot *FindSlot() {
    for (int i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        if (g_sceneLightSlots[i].owner == -1 && g_sceneLightSlots[i].entry) {
            return &g_sceneLightSlots[i];
        }
    }
    return 0;
}

/* Copies every light of the archive's scene_data into a free slot, all under
 * one new owner id, which it returns (-1 if nothing fitted; the owner goes to
 * SceneLights_RemoveByOwner). With state 4 the ambient lights (type 0) get
 * state 0; with any other state they are skipped. */
extern "C" int SceneLights_RegisterArchive(struct clRom *archive, int mode) {
    if (!archive) return -1;
    BuiltinSceneDesc *desc = HSD_ArchiveGetPublicAddress(archive->GetCurrent(), "scene_data");
    if (!desc) return -1;
    if (!desc->lights) return -1;
    int count = 0;
    for (int i = 0; desc->lights[i]; i++) {
        for (BuiltinLightDesc *node = desc->lights[i]->desc; node; node = node->next) {
            int selected;
            if (mode == 4) {
                if (!(node->flags & 3)) {
                    selected = 0;
                } else {
                    selected = mode;
                }
            } else {
                if (!(node->flags & 3)) {
                    selected = 5;
                } else {
                    selected = mode;
                }
            }
            if (selected != 5) {
                SceneLightSlot *slot = FindSlot();
                if (!slot) {
                    if (count) {
                        return g_sceneLightsNextId++;
                    }
                    return -1;
                }
                SceneLightEntry_Init(slot->entry, node);
                slot->owner = g_sceneLightsNextId;
                slot->state = selected;
                count++;
            }
        }
    }
    return g_sceneLightsNextId++;
}
