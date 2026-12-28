#ifndef GAME_TYPES_CLCSPARTSGOAL_H
#define GAME_TYPES_CLCSPARTSGOAL_H

#include "game/types/size_t.h"
#include "game/types/operator_new.h"

extern "C++" {
}

/* clCSPartsGoal (game/LogoAnim.cpp): the "goal" logo (resource 0x139F) the
 * result screens show. */
#include "game/types/clYTaskInterface.h"

struct clCSPartsGoal : clCTaskInterface {
    int layer;
    int done;
    float t;
    virtual void Finish() { delete this; }
    virtual ~clCSPartsGoal();
    virtual void Update();
    virtual void Draw();
    clCSPartsGoal(int layer, int id);
};

#endif /* GAME_TYPES_CLCSPARTSGOAL_H */
