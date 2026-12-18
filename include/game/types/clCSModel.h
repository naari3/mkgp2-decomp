#ifndef GAME_TYPES_CLCSMODEL_H
#define GAME_TYPES_CLCSMODEL_H

#include "game/types/clCSModelInterface.h"

struct clNormal3D;

/* A 0x20-byte coloured 3D model (game/PreviewModel.c): the constructor loads
 * `resource` into a clNormal3D; Draw renders it at (x, y) in (r, g, b, a). */
struct clCSModel : clCSModelInterface {
    clNormal3D *model;
    float x, y;
    float r, g, b, a;
    clCSModel(void *resource, unsigned char flag);
    virtual ~clCSModel();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLCSMODEL_H */
