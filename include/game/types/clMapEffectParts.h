#ifndef GAME_TYPES_CLMAPEFFECTPARTS_H
#define GAME_TYPES_CLMAPEFFECTPARTS_H

/* A unit that only creates effects through out-of-line constructors and
 * deletes them through the table, and whose target has no copy of the
 * inline destructor, defines CLMAPEFFECTPARTS_DTOR_EXTERN (CodeWarrior
 * would emit an unreferenced weak copy). */
struct clMapEffectParts {
#ifdef CLMAPEFFECTPARTS_DTOR_EXTERN
    virtual ~clMapEffectParts();
#else
    virtual ~clMapEffectParts() {}
#endif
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
