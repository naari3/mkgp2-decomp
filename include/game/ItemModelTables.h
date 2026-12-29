#ifndef GAME_ITEMMODELTABLES_H
#define GAME_ITEMMODELTABLES_H

#include "game/types/SpriteAnimEntry.h"

struct ItemModelRow {
    const char *model;
    SpriteAnimEntry *anims;
    float radius;
    signed char hasJoint;
    const char *joint;
};

struct EffectModelRow {
    const char *archive;
    signed char mode;  /* 0: the model runs its own animation; 1: VfxSlot::TickAnim steps the frame up to lastFrame */
    int lastFrame;
    signed char loop;  /* mode 1: start over at lastFrame (SPRITE_ANIM_WRAP), else hold it */
    int unused;  /* 0 in every row */
};

extern "C" {
extern ItemModelRow g_itemDescriptorTable[203];
extern EffectModelRow g_effectModelTable[152];
}

#endif /* GAME_ITEMMODELTABLES_H */
