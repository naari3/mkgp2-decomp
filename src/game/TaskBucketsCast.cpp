#include "game/types/BucketTask.h"
#include "game/types/TaskBucket.h"
extern "C" {
extern char __RTTI__9clMapAnim[8], __RTTI__13clMapAnimBase[8];
void *__dynamic_cast(void *, int, void *, void *, int);
void Seek__9clMapAnimFi(void *, int);
void TaskBucket_SeekMapAnims(TaskBucket *self, int group, int value) {
    if (group < 0 || (unsigned int)group >= self[group].count) return;
    TaskBucket *bucket = &self[group];
    for (BucketTask **it = bucket->start; it != bucket->End(); ++it) {
        void *p = __dynamic_cast(*it, 0, __RTTI__9clMapAnim, __RTTI__13clMapAnimBase, 0);
        if (p) Seek__9clMapAnimFi(p, value);
    }
}
}
