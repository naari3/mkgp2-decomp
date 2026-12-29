/* clDrawManager: the singleton that collects draw callbacks into depth
 * buckets and runs them back to front. 0x80079B24..0x8007ADC0. */
#include "game/clDrawManager.h"
#include "game/types/clCamera.h"
#include "game/types/size_t.h"
#include "game/Scene3D.h"

#include "game/types/operator_new.h"
#include "game/types/clDrawManager.h"
#include "game/types/ScopedTimer.h"

#include "game/Debug.h"
#include "game/StrPcbDevice.h"
#include "game/clGame.h"

inline void DrawBucket::Dispatch() {
    ScopedTimer total(METRIC_DRAWMAN);
    ScopedTimer draw(METRIC_DRAWMAN_DRAW);
    DrawNode *node = head.next;
    while (node != &tail) {
        if (node->callback) {
            node->callback(node->object);
        }
        node = node->next;
    }
}

/* Deferred code generation: the functions below are in reverse address
 * order. */

static inline void UnprojectDepth(float x, float y, float z, float *xx, float *yy, float *zz) {
    GetCourseScene3D()->UnprojectPoint(x, y, z, xx, yy, zz);
    *zz = -*zz;
}

/* The two no-bias variants test clipping before applying the depth bias. */

/* Queued at the point's view depth plus bias, if the unbiased depth lies
 * between minClipZ and maxClipZ. */
int clDrawManager::AddSorted_DepthRange(DrawCallback callback, void *object, float x, float y, float z,
                                        float bias) {
    ScopedTimer total(METRIC_DRAWMAN);
    ScopedTimer sort(METRIC_DRAWMAN_ENTRY);
    if (!GetCourseScene3D()) {
        return 0;
    }
    float xx, yy, zz;
    UnprojectDepth(x, y, z, &xx, &yy, &zz);
    if (zz < minClipZ || zz > maxClipZ) {
        return 0;
    }
    return Insert(callback, object, zz + bias);
}

/* As AddSorted_DepthRange with only the near test: the bias is left out
 * of the clip test (hence the name) but still sorts the entry. */
int clDrawManager::AddSorted_NoDepthBias(DrawCallback callback, void *object, float x, float y, float z,
                                         float bias) {
    ScopedTimer total(METRIC_DRAWMAN);
    ScopedTimer sort(METRIC_DRAWMAN_ENTRY);
    if (!GetCourseScene3D()) {
        return 0;
    }
    float xx, yy, zz;
    UnprojectDepth(x, y, z, &xx, &yy, &zz);
    if (zz < minClipZ) {
        return 0;
    }
    return Insert(callback, object, zz + bias);
}

/* Queues callback(object) sorted by the view depth of (x, y, z) plus bias;
 * 0 when nearer than minClipZ or there is no course camera. */
/* Queued at the point's view depth plus bias, if that biased depth is past
 * minClipZ. */
int clDrawManager::AddSorted(DrawCallback callback, void *object, float x, float y, float z, float bias) {
    ScopedTimer total(METRIC_DRAWMAN);
    ScopedTimer sort(METRIC_DRAWMAN_ENTRY);
    if (!GetCourseScene3D()) {
        return 0;
    }
    float xx, yy, zz;
    UnprojectDepth(x, y, z, &xx, &yy, &zz);
    zz += bias;
    if (zz < minClipZ) {
        return 0;
    }
    return Insert(callback, object, zz);
}

void clDrawManager::SetMaxClipZ(float z) {
    maxClipZ = z;
}

void clDrawManager::Dispatch() {
    int i = bucketCount;
    while (i-- > 0) {
        DrawBucket *bucket = &buckets[i];
        bucket->Dispatch();
    }
}

void clDrawManager::ResetBuckets() {
    Reset();
}

extern "C" void clDrawMan_EndFrame_NoOp(clDrawManager *) {}

extern "C" clDrawManager *DrawManager_GetOrCreate()
{
    if (!teSingleton<clDrawManager>::GetInstance()) new DrawManager;
    return teSingleton<clDrawManager>::GetInstance();
}

/* An ordinary out-of-line constructor: deferred mode inlines it into
 * DrawManager_GetOrCreate and mwld strips this copy, but it is generated
 * here (right before GetOrCreate), and its cleanup names the inline
 * ~teSingleton, which is therefore generated next, as in the target. */
clDrawManager::clDrawManager() {
    buckets = 0;
    nodes = 0;
    DebugPrintf("clDrawManager constructor\n");
    bucketCount = 100;
    buckets = new DrawBucket[bucketCount];
    nodeCapacity = 512;
    nodes = new DrawNode[nodeCapacity];
    SetDefaultRange();
    Reset();
}

DrawBucket::DrawBucket() {
    Reset();
}
DrawNode::DrawNode() {
    Reset();
}

/* ASSUMED: the depth range the constructor sets is a function of its own.
 * Deferred mode compiles the file from its end, and the float pool
 * (0x806D2F20: 1000, 0, 10, 1, then 1e6) shows that something using these
 * four values in this order was compiled before the DrawNode constructor
 * (which would otherwise put 0 first). The constructor inlines it, nothing
 * else calls it and the linker drops the copy. Name is a guess. */
void clDrawManager::SetDefaultRange() {
    SetMaxClipZ(1000.0f);
    minClipZ = 0.0f;
    depthStep = 10.0f;
    inverseStep = 1.0f / depthStep;
}

DrawBucket::~DrawBucket() {}
DrawNode::~DrawNode() {}

clDrawManager::~clDrawManager() {
    DebugPrintf("clDrawMan destructor\n");
    delete[] buckets;
    buckets = 0;
    delete[] nodes;
    nodes = 0;
}
