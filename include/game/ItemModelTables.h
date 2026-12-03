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
    signed char mode;  /* mode 1 advances frame through lastFrame */
    unsigned char pad05[3];
    int lastFrame;
    signed char loop;  /* restart at the end of the animation */
    unsigned char pad0D[3];
    int pad10;
} EffectModelRow;

#ifdef __cplusplus
extern "C" {
#endif
extern ItemModelRow g_itemDescriptorTable[203];
extern EffectModelRow g_effectModelTable[152];
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMMODELTABLES_H */
