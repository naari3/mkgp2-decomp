/* LObjList, 0x80076370..0x8007660C: a scene archive's lights. */
#include "game/LObjList.h"
#include "game/types/hsd_desc.h"
#include "game/types/LObjList.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/clRom.h"
#include "game/types/clRom.h"
#include "game/types/operator_new.h"
#include "sysdolphin/baselib/archive.h"
extern "C" {
/* The head of the scene's light list (.sbss 0x806D1130). */
HSD_LObj *g_sceneLights;
}

/* The constructor loads a scene archive and its lights into the list. */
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

static inline void LoadSeparateLights(LObjList *self) {
    int i;
    for (i = 0; i < LOBJ_LIST_LIGHTS; ++i) {
        BuiltinSceneLight *entry = self->scene->lights[i];
        if (!entry) {
            break;
        }
        if (entry->desc) {
            self->lights[i] = HSD_LObjLoadDesc(entry->desc);
        }
    }
}

static inline void LoadSceneLights(LObjList *self, unsigned char chainLights) {
    int i;
    if (self->scene->lights) {
        if (chainLights == 1) {
            BuiltinLightDesc *prev = self->scene->lights[0]->desc;
            if (!prev) {
                return;
            }
            for (i = 1; self->scene->lights[i]; ++i) {
                prev->next = self->scene->lights[i]->desc;
                prev = self->scene->lights[i]->desc;
            }
            self->lights[0] = HSD_LObjLoadDesc(self->scene->lights[0]->desc);
        } else {
            LoadSeparateLights(self);
        }
        if (!g_sceneLights) {
            g_sceneLights = HSD_LObjLoadDesc(&g_sceneDefaultLightDesc);
        }
    }
}

LObjList::LObjList(const char* path, unsigned char chainLights) {
    int i;
    archive = 0;
    for (i = 0; i < LOBJ_LIST_LIGHTS; ++i) lights[i] = 0;
    archive = FileLoader_Open(path);
    if (archive) {
        scene = (BuiltinSceneDesc *)HSD_ArchiveGetPublicAddress(archive->GetCurrent(), "scene_data");
        LoadSceneLights(this, chainLights);
    }
}

LObjList::~LObjList() {
    if (archive) {
        for (int i = 0; i < LOBJ_LIST_LIGHTS; ++i) {
            if (lights[i]) {
                HSD_LObjRemoveAll(lights[i]);
            }
        }
        archive->Release();
    }
    if (g_sceneLights) {
        HSD_LObjRemoveAll(g_sceneLights);
        g_sceneLights = 0;
    }
}

int LObjList::ApplyForCObj() {
    if (!this->archive) {
        return 0;
    }
    HSD_LObjDeleteCurrentAll(0);
    for (int i = 0; i < LOBJ_LIST_LIGHTS; ++i) {
        if (this->lights[i]) {
            HSD_LObjAddCurrent(this->lights[i]);
        }
    }
    return 1;
}
