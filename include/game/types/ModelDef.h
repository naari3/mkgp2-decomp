#ifndef GAME_TYPES_MODELDEF_H
#define GAME_TYPES_MODELDEF_H

typedef struct ModelDef {
    const char *name;
    int type;
    float height;
    float frameEnd;
    unsigned int flags;
    void *param;
    int mask;           /* 0x18: the cameras that draw it, one bit per camera index */
} ModelDef;

#endif /* GAME_TYPES_MODELDEF_H */
