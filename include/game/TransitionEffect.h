#ifndef GAME_TRANSITIONEFFECT_H
#define GAME_TRANSITIONEFFECT_H

#include "game/types/clScreenEffect.h"

/* The screen transitions (clScreenEffect, game/types/clScreenEffect.h). */
struct clScreenEffect;

/* clScreenEffect::mode, the effect clScreenEffect::Start (or, for QUAD,
 * clScreenEffect::SetQuadColor) started last; clScreenEffect::RenderPass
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

struct clScreenEffect *TransitionEffect_GetOrCreate(void);
extern "C" {


}

#endif /* GAME_TRANSITIONEFFECT_H */
