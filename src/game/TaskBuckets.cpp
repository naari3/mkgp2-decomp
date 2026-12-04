/* ---- TaskBucketsCast.cpp ---- */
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

/* ---- TaskBuckets.cpp ---- */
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
