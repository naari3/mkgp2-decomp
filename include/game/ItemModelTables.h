#ifndef GAME_ITEMMODELTABLES_H
#define GAME_ITEMMODELTABLES_H

#include "game/types/SpriteAnimEntry.h"

typedef struct ItemModelRow {
    const char *model;
    SpriteAnimEntry *anims;
    float radius;
    signed char hasJoint;
    unsigned char pad0D[3];
    const char *joint;
} ItemModelRow;

typedef struct EffectModelRow {
    const char *archive;
    signed char mode;  /* 0: the model runs its own animation; 1: VfxSlot::TickAnim steps the frame up to lastFrame */
    unsigned char pad05[3];
    int lastFrame;
    signed char loop;  /* mode 1: start over at lastFrame (SPRITE_ANIM_WRAP), else hold it */
    unsigned char pad0D[3];
    int pad10;
} EffectModelRow;

extern "C" {
extern ItemModelRow g_itemDescriptorTable[203];
extern EffectModelRow g_effectModelTable[152];
}

#endif /* GAME_ITEMMODELTABLES_H */
