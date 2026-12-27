#ifndef GAME_TRANSITIONEFFECT_H
#define GAME_TRANSITIONEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

/* The screen transitions (clScreenEffect, game/types/clScreenEffect.h). */
struct clScreenEffect;

/* clScreenEffect::mode, the effect TransitionEffect_Start (or, for QUAD,
 * TransitionEffect_SetQuadColor) started last; TransitionEffect_RenderPass
 * draws the effect its pass names, at that point of the frame. */
enum ScreenEffectKind {
    SCREENFX_NONE = 0,
    SCREENFX_FADE = 1,     /* the backup frame faded out over the screen */
    SCREENFX_IRIS = 2,
    SCREENFX_FLASH = 3,
    SCREENFX_SHAKE = 4,
    SCREENFX_QUAD = 5,     /* a full-screen colour */
    SCREENFX_ROULETTE = 6  /* the car roulette overlay */
};

#ifdef __cplusplus
extern "C" {
#endif

struct clScreenEffect *TransitionEffect_GetOrCreate(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#ifndef TESINGLETON_OWN /* for units with their own teSingleton */
#include "game/types/clScreenEffect.h"
#endif
extern "C" {
#endif
/* Methods of clScreenEffect (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
int TransitionEffect_Start(struct clScreenEffect *self, float duration, int mode);
int TransitionEffect_SetQuadColor(struct clScreenEffect *self, int mode, float r, float g, float b, float alpha);
void TransitionEffect_RenderPass(struct clScreenEffect *self, int pass);
void TransitionEffect_Tick(struct clScreenEffect *self);
#ifdef __cplusplus
}
#endif

#endif /* GAME_TRANSITIONEFFECT_H */
