#ifndef GAME_DRAWEFFECTFREEINLINE_H
#define GAME_DRAWEFFECTFREEINLINE_H
#include "game/types/DrawEffect.h"

/* Freeing a draw effect through the pointer that holds it, as the item and
 * effect ticks repeat it. In its own header so that only its users carry
 * the inline. */

struct DrawEffect;
extern "C" {
}

/* Free the effect and clear the pointer to it. */
static inline void DrawEffect_FreeAndClear(struct DrawEffect **slot)
{
    (*slot)->Free();
    *slot = 0;
}

#endif /* GAME_DRAWEFFECTFREEINLINE_H */
