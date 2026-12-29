#ifndef GAME_CLDRAWMANAGER_H
#define GAME_CLDRAWMANAGER_H

#include "game/Clamp.h"
#include "game/types/teSingleton.h"

/* clDrawManager (RTTI "clDrawManager", a teSingleton<clDrawManager>): the
 * singleton that collects draw callbacks into depth buckets and runs them
 * back to front. Defined in clDrawManager.cpp; teSingleton<clDrawManager>::ms_instance is the instance
 * (DrawManager_GetOrCreate). */

extern "C" void DebugPrintf(const char *fmt, ...);

typedef void (*DrawCallback)(void *);

struct DrawNode {
    DrawCallback callback;
    void *object;
    float z;
    DrawNode *prev, *next;
    DrawNode();
    ~DrawNode();
    void Reset() {
        callback = 0;
        object = 0;
        z = 0.0f;
        prev = 0;
        next = 0;
    }
};

struct DrawBucket {
    DrawNode head, tail;
    DrawBucket();
    ~DrawBucket();
    void Dispatch();
    void Reset() {
        head.Reset();
        tail.Reset();
        head.z = 1000.0f;
        tail.z = 0.0f;
        head.next = &tail;
        tail.prev = &head;
    }
    int Insert(DrawNode *node) {
        float z = node->z;
        if (head.z <= z) {
            head.next->prev = node;
            node->prev = &head;
            node->next = head.next;
            head.next = node;
            return 1;
        }
        DrawNode *cur = head.next;
        DrawNode *end = &tail;
        while (cur != end) {
            if (cur->z <= z) {
                cur->prev->next = node;
                node->prev = cur->prev;
                cur->prev = node;
                node->next = cur;
                return 1;
            }
            cur = cur->next;
        }
        tail.prev->next = node;
        node->prev = tail.prev;
        tail.prev = node;
        node->next = end;
        return 1;
    }
};

class clDrawManager;
typedef clDrawManager DrawManager;

class clDrawManager : public teSingleton<clDrawManager> {
public:
    DrawBucket *buckets;
    DrawNode *nodes;
    int bucketCount, nodeCapacity, nodeCount;
    float maxClipZ, minClipZ, depthStep, inverseStep;
    clDrawManager();
    virtual ~clDrawManager();
    void SetDefaultRange();
    int AddSorted_DepthRange(DrawCallback callback, void *object, float x, float y, float z, float bias);
    int AddSorted_NoDepthBias(DrawCallback callback, void *object, float x, float y, float z, float bias);
    int AddSorted(DrawCallback callback, void *object, float x, float y, float z, float bias);
    void SetMaxClipZ(float z);
    void Dispatch();
    void ResetBuckets();
    void Reset() {
        int i = bucketCount;
        while (i-- > 0) buckets[i].Reset();
        nodeCount = 0;
    }
    DrawNode *AllocateNode() {
        if (nodeCount >= nodeCapacity) return 0;
        DrawNode *node = &nodes[nodeCount];
        ++nodeCount;
        return node;
    }
    int Insert(DrawCallback callback, void *object, float z) {
        DrawNode *node = AllocateNode();
        if (!node) {
            DebugPrintf("clDrawNode empty\n");
            return 0;
        }
        z -= minClipZ;
        node->callback = callback;
        node->object = object;
        node->z = z;
        int bucket = Clamp<int>((int)(z * inverseStep), 0, bucketCount - 1);
        return buckets[bucket].Insert(node);
    }
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clDrawManager;

extern "C" {

struct clDrawManager *DrawManager_GetOrCreate();
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);

}

#endif /* GAME_CLDRAWMANAGER_H */
