#ifndef GAME_TYPES_EFFECTOBJ_H
#define GAME_TYPES_EFFECTOBJ_H

/* A 2D sprite texture object loaded by name (HomingMarker's markers). */
struct EffectObj {
    EffectObj(const char *name);
    ~EffectObj();
    char pad00[0x4];
};

#endif /* GAME_TYPES_EFFECTOBJ_H */
