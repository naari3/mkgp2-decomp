#ifndef GAME_DRAWEFFECTFREEINLINE_H
#define GAME_DRAWEFFECTFREEINLINE_H
#include "game/types/DrawEffect.h"

/* Freeing or ending a draw effect through the pointer that holds it, as the
 * item and effect ticks repeat it. In its own header so that only its users
 * carry the inlines. */

struct DrawEffect;

/* Free the effect and clear the pointer to it. */
static inline void DrawEffect_FreeAndClear(struct DrawEffect **slot)
{
    (*slot)->Free();
    *slot = 0;
}

/* The same where there may be no effect. */
static inline void DrawEffect_FreeIfAny(struct DrawEffect **slot)
{
    if (*slot != 0) {
        (*slot)->Free();
    }
    *slot = 0;
}

/* Let the effect end by itself, if there is one, and clear the pointer. */
static inline void DrawEffect_FinishAndClear(struct DrawEffect **slot)
{
    if (*slot != 0) {
        (*slot)->finished = 1;
    }
    *slot = 0;
}

#endif /* GAME_DRAWEFFECTFREEINLINE_H */
