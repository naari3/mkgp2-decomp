#ifndef GAME_TYPES_CLMAPEFFECTPARTS_H
#define GAME_TYPES_CLMAPEFFECTPARTS_H

struct clMapEffectParts {
    virtual ~clMapEffectParts() {}
#ifdef CLMAPEFFECTPARTS_WEAK_TABLE
    /* All four virtuals inline: the unit writes a weak table, which the
     * linker zero-fills when an earlier unit has one (clKPChara). */
    inline virtual void Update();
    inline virtual void Draw();
    inline virtual void Enable(bool on);
#else
    virtual void Update();
    virtual void Draw();
    virtual void Enable(bool on); /* bool: clRBBubble::Enable tests the low byte */
#endif
    clMapEffectParts() {}
};

#endif /* GAME_TYPES_CLMAPEFFECTPARTS_H */
