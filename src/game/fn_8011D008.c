#include "game/types/ItemObject.h"
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int a, float x, float y, float z);
extern float lbl_806D6D28;
extern float lbl_806D6D3C;
extern float lbl_806D6D4C;

void fn_8011D008(ItemObject *self)
{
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
    if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (*(signed char *)(self->work + 0xA0)) {
        if (*(signed char *)(self->work + 0xA0) == 1) {
            for (i = 0; i < 3; i++) {
                o = ItemObject_SpawnWithAlias(0x8D, 0xFF);
                if (o) {
                    *(int *)(o + 0x10) = i;
                    *(int *)(o + 0x180) = *(int *)(self->work + 0x94);
                    *(int *)(o + 0x184) = *(int *)(self->work + 0x98);
                }
            }
        }
        SpriteSlot_Container_Free(self);
    } else {
        GabyouItem_BuildLocalTransformFromHandJoint(self, 1, lbl_806D6D3C, lbl_806D6D28, lbl_806D6D4C);
    }
}
