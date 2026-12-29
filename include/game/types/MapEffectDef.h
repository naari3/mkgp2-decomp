#ifndef GAME_TYPES_MAPEFFECTDEF_H
#define GAME_TYPES_MAPEFFECTDEF_H

/* One effect of a course (MapEffectFA): a model, the joint it hangs on and
 * its animation. */
typedef struct MapEffectDef MapEffectDef;
struct MapEffectDef {
    /* 0x000 */ int model;
    /* 0x004 */ const char *joint;
    /* 0x008 */ const struct EffectKey *animation;
};

#endif /* GAME_TYPES_MAPEFFECTDEF_H */
