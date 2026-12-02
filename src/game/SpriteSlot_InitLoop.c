#include "game/types/c_region.h"
C_REGION_BEGIN
/* Initialize the sprite slot and start the first model animation. */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#include "game/types/SpriteAnimEntry.h"
#include "game/types/Vec.h"

void* operator new(size_t);
void operator delete(void*);

struct LoopModelEntry {
    const char* model;
    SpriteAnimEntry* rows;
    unsigned char opaque[12];
};
struct LoopSpriteSlot {
    unsigned char active, state, opaque2[2];
    clNormal3D* object;
    unsigned char modelIndex;
    signed char rowIndex;
    unsigned char completed, opaqueB;
    float frameOffset, speed;
    unsigned char looping, opaque15[3];
    float scale;
    Vec position;
};
extern "C" {
extern const float lbl_806D5960;
extern const float lbl_806D5964;
extern LoopModelEntry g_itemDescriptorTable[];
void Object_JObjUpdate_870(clNormal3D*, unsigned int);
int Object_SetField14_IfValid(clNormal3D*, float);
void GetSpawnPosition(Vec*, float, float, float);
int clNormal3D_SetScale(clNormal3D*, clNormal3D*, float, float, float, float);

static inline float SpriteSlot_GetFrame(LoopSpriteSlot *slot)
{
    const SpriteAnimEntry *anim = &g_itemDescriptorTable[slot->modelIndex].rows[slot->rowIndex];
    return anim->start + slot->frameOffset;
}

void SpriteSlot_InitLoop(LoopSpriteSlot* self, unsigned char modelIndex)
{
    self->active = 0;
    self->state = 0;
    self->modelIndex = modelIndex;
    self->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    Object_JObjUpdate_870(self->object, 0x800);
    Object_SetField14_IfValid(self->object, lbl_806D5960);
    self->speed = lbl_806D5964;
    self->looping = 1;
    self->scale = lbl_806D5964;
    GetSpawnPosition(&self->position, lbl_806D5964, lbl_806D5964, lbl_806D5964);
    if (self->object != 0) {
        self->rowIndex = 0;
        float frame = lbl_806D5960 + g_itemDescriptorTable[self->modelIndex].rows[self->rowIndex].start;
        if (g_itemDescriptorTable[self->modelIndex].rows[self->rowIndex].end < frame)
            frame = g_itemDescriptorTable[self->modelIndex].rows[self->rowIndex].end;
        self->completed = 0;
        self->frameOffset = frame - g_itemDescriptorTable[self->modelIndex].rows[self->rowIndex].start;
        float scaleFrame = SpriteSlot_GetFrame(self);
        clNormal3D_SetScale(self->object, 0, scaleFrame,
            lbl_806D5964, lbl_806D5960, lbl_806D5960);
        Object_SetField14_IfValid(self->object, lbl_806D5960);
    }
}
}
#pragma cplusplus off

