#ifndef GAME_TYPES_MODELDEF_H
#define GAME_TYPES_MODELDEF_H

typedef struct ModelDef {
    const char *name;
    int type;
    float height;
    float frameEnd;
    unsigned int flags;
    const void *param;
    int mask;           /* 0x18: the ZoneVisibility zones it is drawn in, one bit per zone id */
} ModelDef;

#endif /* GAME_TYPES_MODELDEF_H */
