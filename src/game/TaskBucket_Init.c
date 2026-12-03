#pragma cplusplus on
#include "game/types/TaskBucket.h"

/* Element ctor clMapAnimManager_Ctor passes to __construct_array: an empty bucket. */
extern "C" TaskBucket *TaskBucket_Init(TaskBucket *bucket) {
    bucket->allocation = 0;
    bucket->count = 0;
    bucket->start = 0;
    return bucket;
}
