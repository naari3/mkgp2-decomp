#ifndef GAME_DRAWEFFECTSPIN_H
#define GAME_DRAWEFFECTSPIN_H

#include "game/types/DrawEffect.h"
#ifdef __MWERKS__
#include "libc/stddef.h"
#else
#include <stddef.h>
#endif

/* The child loop advances by one pointer from the start of the work area. */
#define DRAW_EFFECT_SPIN_WORK(effect) ((unsigned char *)(effect) + offsetof(DrawEffect, target))
#define DRAW_EFFECT_SPIN_OFFSET(member) (offsetof(DrawEffect, member) - offsetof(DrawEffect, target))

static inline DrawEffect **DrawEffectSpin_Children(unsigned char *work)
{
    return (DrawEffect **)(work + DRAW_EFFECT_SPIN_OFFSET(children));
}

static inline float *DrawEffectSpin_Angles(unsigned char *work)
{
    return (float *)(work + DRAW_EFFECT_SPIN_OFFSET(param));
}

static inline signed char *DrawEffectSpin_SoundChannel(unsigned char *work)
{
    return (signed char *)(work + DRAW_EFFECT_SPIN_OFFSET(flags));
}

#undef DRAW_EFFECT_SPIN_OFFSET
#endif /* GAME_DRAWEFFECTSPIN_H */
