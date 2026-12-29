#ifndef GAME_TYPES_MODELDEF_H
#define GAME_TYPES_MODELDEF_H

/* ModelDef::type: which clModel class clModelGroup builds for the entry
 * (mapobject.cpp). MODEL_END ends a table. */
enum ModelDefType {
    MODEL_END = -1,
    MODEL_PLAIN = 0,   /* clModel */
    MODEL_POS = 1,     /* clModelP: param is its position (Vec) */
    MODEL_POS_ROT = 2, /* clModelPR: param is a ModelParam (position, rotation) */
    MODEL_PATH = 3     /* clModelM: moves along the ModelPath in param */
};

/* ModelDef::flags. */
enum ModelDefFlag {
    MODEL_ANIMATED = 0x1,
    MODEL_NOT_CULLED = 0x2,    /* drawn without the sphere test */
    MODEL_WHOLE = 0x4,         /* the root joint, not the joint called name */
    MODEL_CULL_UP = 0x8,       /* the culling sphere's centre is height above the joint */
    MODEL_CULL_HALF_UP = 0x10  /* the same, half of height */
};

typedef struct ModelDef {
    const char *name;
    int type;           /* ModelDefType */
    float height;
    float frameEnd;
    unsigned int flags; /* ModelDefFlag */
    const void *param;
    int mask;           /* 0x18: the ZoneVisibility zones it is drawn in, one bit per zone id */
} ModelDef;

#endif /* GAME_TYPES_MODELDEF_H */
