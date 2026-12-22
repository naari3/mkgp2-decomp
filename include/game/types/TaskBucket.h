#ifndef GAME_TYPES_TASKBUCKET_H
#define GAME_TYPES_TASKBUCKET_H

struct clMapAnimBase;

/* One bucket of the map animation manager (MapAnim.cpp): the animated
 * joints of a cup group. TaskBucket_Init.c is the empty-bucket ctor. */
struct TaskBucket {
    void *allocation;
    unsigned int count;
    clMapAnimBase **start;
    clMapAnimBase **End() { return start + count; }
};

#endif /* GAME_TYPES_TASKBUCKET_H */
