#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern float lbl_806D6D28;
extern float lbl_806D6D3C;
extern float lbl_806D6D4C;

void Item_Tick_Unibo(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int i;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x84);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6D28;
        self->state = 1;
    case 1:
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->launch) {
        if (w->launch == 1) {
            for (i = 0; i < 3; i++) {
                o = ItemObject_SpawnWithAlias(0x8D, 0xFF);
                if (o) {
                    *(int *)(o + 0x10) = i;
                    *(int *)(o + 0x180) = (int)w->owner;
                    *(int *)(o + 0x184) = (int)w->driver;
                }
            }
        }
        SpriteSlot_Container_Free(self);
    } else {
        GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6D3C, lbl_806D6D28, lbl_806D6D4C, self, 1);
    }
}
