/* Transparent draw list, 0x8006609C..0x80066350: the slot pool and the
 * registration of an archive's draw nodes. */
#include "game/SceneDrawList.h"
#include "game/types/SceneDrawNode.h"
#include "game/types/TDrawEntry.h"
struct DrawRoot { SceneDrawNode* nodes; };
struct DrawArchive { void* a; void* b; DrawRoot** roots; };
#include "game/types/TDrawSlot.h"
extern "C" {
/* The list's zero data: .sbss 0x806D10F0 and the slot table at .bss
 * 0x805987E0. TransparentDraw.cpp (the entry class and the sort) uses the
 * table, the flag and the chain head from here. */
unsigned char g_transparentDrawActive;
int g_sceneDrawListNextId;
struct TDrawObj *g_transparentDrawHead;
TDrawSlot g_transparentDrawSlots[32];
unsigned int DMAChannelManager_Init_data_806CEF20 = 8;
#include "game/clRom.h"
#include "game/types/clRom.h"
DrawArchive* HSD_ArchiveGetPublicAddress(void*, const char*);
void TransparentDraw_InitEntry(TDrawEntry *, SceneDrawNode *);
void TransparentDraw_DestroyEntry(void*, int);
}
static inline TDrawSlot* FindSlot() {
    for (int i=0;i<32;i++) {
        if (g_transparentDrawSlots[i].owner == -1 && g_transparentDrawSlots[i].entry)
            return &g_transparentDrawSlots[i];
    }
    return 0;
}
extern "C" int SceneDrawList_RegisterArchive(struct clRom *archive, int mode) {
    if (!archive) return -1;
    DrawArchive* desc=HSD_ArchiveGetPublicAddress(archive->GetCurrent(),"scene_data");
    if (!desc) return -1;
    if (!desc->roots) return -1;
    int count=0;
    for (int i=0;desc->roots[i];i++) {
        for (SceneDrawNode* node=desc->roots[i]->nodes;node;node=node->next) {
            int selected;
            if (mode==4) {
                if (!(node->flags&3)) selected=0;
                else selected=mode;
            } else {
                if (!(node->flags&3)) selected=5;
                else selected=mode;
            }
            if (selected!=5) {
                TDrawSlot* slot=FindSlot();
                if (!slot) {
                    if (count) return g_sceneDrawListNextId++;
                    return -1;
                }
                TransparentDraw_InitEntry(slot->entry,node);
                slot->owner=g_sceneDrawListNextId;
                slot->state=selected;
                count++;
            }
        }
    }
    return g_sceneDrawListNextId++;
}
extern "C" void SceneDrawList_Reset() {
    if (g_transparentDrawActive) {
        for (int i=0;i<32;i++) {
            TDrawSlot* slot=&g_transparentDrawSlots[i];
            if (slot->owner!=-1) { slot->owner=-1; slot->state=5; }
            if (slot->entry) TransparentDraw_DestroyEntry(slot->entry,1);
            slot->entry=0;
        }
        g_sceneDrawListNextId=0;
        g_transparentDrawHead=0;
        g_transparentDrawActive=0;
    }
}

/* Set up the 32 transparent-draw slots (stride 0x14): each gets a
 * `new TDrawEntry` (operator new = Alloc, constructor =
 * TransparentDraw_ResetEntry through tools/extab_user_renames.json). */
extern "C" void DMAChannelManager_Init(void) {
    int i;

    if (g_transparentDrawActive == 1) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (g_transparentDrawSlots[i].owner != -1) {
            g_transparentDrawSlots[i].owner = -1;
            g_transparentDrawSlots[i].state = 5;
        }
        g_transparentDrawSlots[i].entry = new TDrawEntry;
    }
    DMAChannelManager_Init_data_806CEF20 = 8;
    g_sceneDrawListNextId = 0;
    g_transparentDrawHead = 0;
    g_transparentDrawActive = 1;
}
