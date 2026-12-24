/* LObjList, 0x80076370..0x8007660C: a scene archive's lights. */
#include "game/LObjList.h"
#include "game/types/LObjList.h"
extern "C" {
void HSD_LObjDeleteCurrentAll(struct HSD_LObj *);
void HSD_LObjAddCurrent(struct HSD_LObj *);
void HSD_LObjRemoveAll(struct HSD_LObj *);
#include "game/clRom.h"
#include "game/types/clRom.h"
#include "game/MemoryManager_Alloc.h"
/* The head of the scene's light list (.sbss 0x806D1130). */
struct HSD_LObj *g_sceneLights;

int LObjList::ApplyForCObj() {
    if (!this->archive) return 0;
    HSD_LObjDeleteCurrentAll(0);
    for (int i = 0; i < 8; ++i) {
        if (this->lights[i]) HSD_LObjAddCurrent(this->lights[i]);
    }
    return 1;
}
extern "C++" LObjList::~LObjList() {
    if (archive) {
        for (int i = 0; i < 8; ++i) {
            if (lights[i]) HSD_LObjRemoveAll(lights[i]);
        }
        clRom_Release(archive);
    }
    if (g_sceneLights) {
        HSD_LObjRemoveAll(g_sceneLights);
        g_sceneLights = 0;
    }
}
}

/* The constructor loads a scene archive and its lights into the list. */
struct LObjEntry {
    void* desc;
};
struct LObjScene {
    unsigned char pad00[8];
    LObjEntry** lights;
};
struct LObjDesc {
    void* pad_00;
    void* next;
};
extern "C" {
}
#include "game/types/hsd_desc.h"
/* The lights a scene without its own gets: two infinite lights and the
 * ambient light that heads the list. */
float g_sceneKeyLightShininess = 16.0f;
float g_sceneFillLightShininess = 16.0f;
BuiltinWObjDesc g_sceneKeyLightPos = { 0, { -1.0f, 1.0f, -1.0f }, 0 };
BuiltinLightDesc g_sceneKeyLightDesc = {
    0, 0, 0x000D, 0, { 0x7F, 0x7F, 0x7F, 0x00 },
    &g_sceneKeyLightPos, 0, &g_sceneKeyLightShininess
};
BuiltinWObjDesc g_sceneFillLightPos = { 0, { 1.0f, 1.0f, 1.0f }, 0 };
BuiltinLightDesc g_sceneFillLightDesc = {
    0, &g_sceneKeyLightDesc, 0x000D, 0, { 0x7F, 0x7F, 0x7F, 0x00 },
    &g_sceneFillLightPos, 0, &g_sceneFillLightShininess
};
BuiltinLightDesc g_sceneDefaultLightDesc = {
    0, &g_sceneFillLightDesc, 0x0004, 0, { 0xFF, 0xFF, 0xFF, 0xFF }, 0, 0, 0
};
extern "C" {
void* HSD_ArchiveGetPublicAddress(void*, const char*);
struct HSD_LObj *HSD_LObjLoadDesc(void *);

static inline void LoadSeparateLights(LObjList* self) {
    int i;
    for (i = 0; i < 8; ++i) {
        LObjEntry* entry = self->scene->lights[i];
        if (!entry) break;
        if (entry->desc) self->lights[i] = HSD_LObjLoadDesc(entry->desc);
    }
}
static inline void LoadSceneLights(LObjList* self, unsigned char chainLights) {
    int i;
    if (self->scene->lights) {
        if (chainLights == 1) {
            LObjDesc* prev = (LObjDesc*)self->scene->lights[0]->desc;
            if (!prev) return;
            for (i = 1; self->scene->lights[i]; ++i) {
                prev->next = self->scene->lights[i]->desc;
                prev = (LObjDesc*)self->scene->lights[i]->desc;
            }
            self->lights[0] = HSD_LObjLoadDesc(self->scene->lights[0]->desc);
        } else {
            LoadSeparateLights(self);
        }
        if (!g_sceneLights) g_sceneLights = HSD_LObjLoadDesc(&g_sceneDefaultLightDesc);
    }
}

extern "C++" LObjList::LObjList(const char* path, unsigned char chainLights) {
    int i;
    archive = 0;
    for (i = 0; i < 8; ++i) lights[i] = 0;
    archive = FileLoader_Open(path);
    if (archive) {
        scene = (LObjScene*)HSD_ArchiveGetPublicAddress(archive->GetCurrent(), "scene_data");
        LoadSceneLights(this, chainLights);
    }
}
}
