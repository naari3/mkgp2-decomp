#ifndef GAME_TYPES_TASKNODE_H
#define GAME_TYPES_TASKNODE_H

#include "game/types/clYTaskInterface.h"


typedef struct TaskNode {
    TaskNode *prev;
    TaskNode *next;
    clCTaskInterface *task;
} TaskNode;

#endif /* GAME_TYPES_TASKNODE_H */
