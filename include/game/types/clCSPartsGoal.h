#ifndef GAME_TYPES_CLCSPARTSGOAL_H
#define GAME_TYPES_CLCSPARTSGOAL_H

#include "game/types/operator_new.h"
#include "game/types/clYTaskInterface.h"

/* clCSPartsGoal (game/LogoAnim.cpp): the "goal" logo (resource 0x139F) the
 * result screens show. */

struct clCSPartsGoal : clCTaskInterface {
    int layer;
    int done;
    float t;
    virtual void Finish() { delete this; }
    virtual ~clCSPartsGoal();
    virtual void run();
    virtual void Draw();
    clCSPartsGoal(int layer, int id);
};

/* Preloads the goal banner (LogoAnim.cpp). */
void clCSPartsGoal_Load(void);

#endif /* GAME_TYPES_CLCSPARTSGOAL_H */
