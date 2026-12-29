/* The scene light pool's slots, 0x8006609C..0x80066350 (the file name is an
 * old guess): set up, cleared, and filled with the lights of an archive's
 * scene_data. TransparentDraw.cpp makes them current each frame. */
#include "game/SceneDrawList.h"
#include "game/types/SceneLightEntry.h"
#include "game/types/SceneLightSlot.h"
#include "game/clRom.h"
#include "game/types/clRom.h"
#include "game/TransparentDraw.h"
#include "sysdolphin/baselib/archive.h"

extern "C" {
/* The list's zero data: .sbss 0x806D10F0 and the slot table at .bss
 * 0x805987E0. TransparentDraw.cpp (the entry class and the sort) uses the
 * table, the flag and the chain head from here. */
unsigned char g_sceneLightsActive;
int g_sceneLightsNextId;
HSD_LObj *g_sceneLightsHead;
SceneLightSlot g_sceneLightSlots[SCENE_LIGHT_SLOTS];
unsigned int g_sceneLightsUnreadLimit = 8; /* set to 8 here and in Init, never read */
}

/* Set up the 32 light slots (stride 0x14): each gets a
 * `new SceneLightEntry`. */
extern "C" void SceneLights_Init() {
    if (g_sceneLightsActive == 1) {
        return;
    }
    for (int i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        if (g_sceneLightSlots[i].owner != -1) {
            g_sceneLightSlots[i].owner = -1;
            g_sceneLightSlots[i].state = SCENELIGHT_NONE;
        }
        g_sceneLightSlots[i].entry = new SceneLightEntry;
    }
    g_sceneLightsUnreadLimit = 8;
    g_sceneLightsNextId = 0;
    g_sceneLightsHead = 0;
    g_sceneLightsActive = 1;
}

/* Frees every slot's entry, marks the slots free and turns the
 * pool off. */
extern "C" void SceneLights_Reset() {
    if (g_sceneLightsActive) {
        for (int i = 0; i < SCENE_LIGHT_SLOTS; i++) {
            SceneLightSlot *slot = &g_sceneLightSlots[i];
            if (slot->owner != -1) {
                slot->owner = -1;
                slot->state = SCENELIGHT_NONE;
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

static SceneLightSlot *FindSlot() {
    for (int i = 0; i < SCENE_LIGHT_SLOTS; i++) {
        if (g_sceneLightSlots[i].owner == -1 && g_sceneLightSlots[i].entry) {
            return &g_sceneLightSlots[i];
        }
    }
    return 0;
}

/* Copies every light of the archive's scene_data into a free slot, all under
 * one new owner id, which it returns (-1 if nothing fitted; the owner goes to
 * SceneLights_RemoveByOwner). With SCENELIGHT_LOCAL the ambient lights (type 0)
 * get SCENELIGHT_AMBIENT; with any other state they are skipped. */
extern "C" int SceneLights_RegisterArchive(clRom *archive, int mode) {
    if (!archive) return -1;
    BuiltinSceneDesc *desc = (BuiltinSceneDesc *)HSD_ArchiveGetPublicAddress(archive->GetCurrent(), "scene_data");
    if (!desc) return -1;
    if (!desc->lights) return -1;
    int count = 0;
    for (int i = 0; desc->lights[i]; i++) {
        for (HSD_LightDesc *node = desc->lights[i]->desc; node; node = node->next) {
            int selected;
            if (mode == SCENELIGHT_LOCAL) {
                if (!(node->flags & 3)) {
                    selected = SCENELIGHT_AMBIENT;
                } else {
                    selected = mode;
                }
            } else {
                if (!(node->flags & 3)) {
                    selected = SCENELIGHT_NONE;
                } else {
                    selected = mode;
                }
            }
            if (selected != SCENELIGHT_NONE) {
                SceneLightSlot *slot = FindSlot();
                if (!slot) {
                    if (count) {
                        return g_sceneLightsNextId++;
                    }
                    return -1;
                }
                slot->entry->Init(node);
                slot->owner = g_sceneLightsNextId;
                slot->state = selected;
                count++;
            }
        }
    }
    return g_sceneLightsNextId++;
}
