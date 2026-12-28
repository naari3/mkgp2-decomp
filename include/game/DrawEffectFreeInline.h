#ifndef GAME_DRAWEFFECTFREEINLINE_H
#define GAME_DRAWEFFECTFREEINLINE_H

/* Freeing a draw effect through the pointer that holds it, as the item and
 * effect ticks repeat it. In its own header so that only its users carry
 * the inline. */

struct DrawEffect;
extern "C" {
void DrawEffect_Free(struct DrawEffect *self);
}

/* Free the effect and clear the pointer to it. */
static inline void DrawEffect_FreeAndClear(struct DrawEffect **slot)
{
    DrawEffect_Free(*slot);
    *slot = 0;
}

#endif /* GAME_DRAWEFFECTFREEINLINE_H */
