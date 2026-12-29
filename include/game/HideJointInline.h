#ifndef GAME_HIDEJOINTINLINE_H
#define GAME_HIDEJOINTINLINE_H

/* Hiding a part of a model by the name of its joint. */

#include "game/types/HSD_JObj.h"
#include "game/clNormal3D.h"

static inline void Model_HideJoint(clNormal3D *&model, const char *name) {
    model->HideJObj(model->ResolveJointByName(name), JOBJ_HIDDEN);
}

#endif /* GAME_HIDEJOINTINLINE_H */
