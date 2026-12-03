#include "game/types/BucketTask.h"
#include "game/types/TaskBucket.h"
extern "C" {
extern char __RTTI__9clMapAnim[8], __RTTI__13clMapAnimBase[8];
void *__dynamic_cast(void *, int, void *, void *, int);
void Seek__9clMapAnimFi(void *, int);
void TaskBucket_DrawGroup(TaskBucket *self, int group) {
    TaskBucket *bucket = &self[group];
    if (bucket->count != 0) {
        for (BucketTask **it = bucket->start; it != bucket->End(); ++it) (*it)->Draw();
    }
}
int TaskBucket_UpdateGroup(TaskBucket *self, int group) {
    TaskBucket *bucket = &self[group];
    if (bucket->count == 0) return 0;
    for (BucketTask **it = bucket->start; it != bucket->End(); ++it) (*it)->Update();
    return 1;
}
void Update__16clMapAnimManagerFv(TaskBucket *self) {
    BucketTask **it;
    TaskBucket *bucket = self;
    int i = 0;
    do {
        if (bucket->count != 0) {
            for (it = bucket->start; it != bucket->End(); ++it) (*it)->Update();
        }
        ++i;
        ++bucket;
    } while (i < 32);
}
}
