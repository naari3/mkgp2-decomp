#ifndef GAME_TYPES_MODELDEF_H
#define GAME_TYPES_MODELDEF_H

/* ModelDef::type: which clModel class clModelGroup builds for the entry
 * (mapobject.cpp). MODEL_END ends a table. */
enum ModelDefType {
    MODEL_END = -1,
    MODEL_PLAIN = 0,   /* clModel */
    MODEL_POS = 1,     /* clModelP: param is its position (Vec3f) */
    MODEL_POS_ROT = 2, /* clModelPR: param is a ModelParam (position, rotation) */
    MODEL_PATH = 3     /* clModelM: moves along the ModelPath in param */
};

typedef struct ModelDef {
    const char *name;
    int type;           /* ModelDefType */
    float height;
    float frameEnd;
    unsigned int flags;
    const void *param;
    int mask;           /* 0x18: the ZoneVisibility zones it is drawn in, one bit per zone id */
} ModelDef;

#endif /* GAME_TYPES_MODELDEF_H */
