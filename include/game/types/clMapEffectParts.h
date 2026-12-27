#ifndef GAME_TYPES_CLMAPEFFECTPARTS_H
#define GAME_TYPES_CLMAPEFFECTPARTS_H

/* The base of the course effects (birds, sea, candles...). Every member is
 * inline, so each effect's file writes weak copies; the linker keeps
 * clDKBirdB.cpp's, the first in link order. */
struct clMapEffectParts {
    clMapEffectParts() {}
    virtual ~clMapEffectParts() {}
    virtual void Update() {}
    virtual void Draw() {}
    virtual void Enable(bool on) {} /* bool: clRBBubble::Enable tests the low byte */
};

#endif /* GAME_TYPES_CLMAPEFFECTPARTS_H */
