#ifndef GAME_TYPES_CL_MAP_ANIM_H
#define GAME_TYPES_CL_MAP_ANIM_H
#include <vector>
#include "game/types/size_t.h"

extern "C" {
#include "sysdolphin/baselib/jobj.h"
void *Alloc(unsigned long);
void MemoryManager_TimedFree(void *);
HSD_JObj *ResolveJointByName(void *, const char *);
HSD_JObj *HSD_JObjAlloc();
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlagsAll(HSD_JObj *, unsigned int);
void HSD_JObjClearFlagsAll(HSD_JObj *, unsigned int);
void HSD_JObjSetupMatrixSub(HSD_JObj *);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void HSD_JObjReqAnim(HSD_JObj *, float);
void HSD_JObjDispAll(HSD_JObj *, int, int, int);
void HSD_JObjDestroy(HSD_JObj *);
void PSMTXCopy(const float (*)[4], float (*)[4]);
void __assert(const char *, int, const char *);
void DebugPrintf(const char *, ...);
int strcmp(const char *, const char *);
extern const char lbl_806DBDE4[7], lbl_806DBDEC[5], lbl_806DBDF4[4];
extern const float lbl_806DBDE0, lbl_806DBE00;
void HSD_JObjAnim(HSD_JObj *);
extern int g_cupId;
}

extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}

// The canonical JObj header leaves the transform portion opaque.
#include "game/types/JointTransform.h"
static inline JointTransform *Transform(HSD_JObj *j) {
    return (JointTransform *)&j->rotate;
}
static inline unsigned char NeedsMatrix(HSD_JObj *j) {
    if (!j) __assert(lbl_806DBDE4, 0x25D, lbl_806DBDEC);
    unsigned int flags = j->flags;
    unsigned char result = 0;
    if (!(flags & 0x800000) && (flags & 0x40)) result = 1;
    return result;
}
static inline void DirtyMatrix(HSD_JObj *j) {
    if (j && !NeedsMatrix(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline float (*Matrix(HSD_JObj *j))[4] {
    if (!j) __assert(lbl_806DBDE4, 0x47C, lbl_806DBDEC);
    if (j && NeedsMatrix(j)) HSD_JObjSetupMatrixSub(j);
    return Transform(j)->matrix;
}
static inline void SetMatrix(HSD_JObj *j, float (*m)[4]) {
    if (!j) __assert(lbl_806DBDE4, 0x495, lbl_806DBDEC);
    if (!m) __assert(lbl_806DBDE4, 0x496, lbl_806DBDF4);
    PSMTXCopy(m, Transform(j)->matrix);
    j->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
    DirtyMatrix(j);
}

#include "game/types/TrackKey.h"
struct TrackSet { const TrackKey *channels[9]; };
struct TrackState { int key, frame; };
struct clMapAnimBase {
    virtual ~clMapAnimBase() {}
    virtual void Update() = 0;
    virtual void Draw() = 0;
    HSD_JObj *joint;
    clMapAnimBase(HSD_JObj *j) { joint = j; }
};
struct MatrixChild {
    HSD_JObj *joint;
    float matrix[3][4];
    MatrixChild(HSD_JObj *parent, HSD_JObj *source) : joint(0) {
        joint = HSD_JObjAlloc();
        HSD_JObjSetFlags(joint, JOBJ_INSTANCE);
        joint->child = parent;
        PSMTXCopy(Matrix(source), matrix);
        SetMatrix(joint, matrix);
    }
    ~MatrixChild() { HSD_JObjDestroy(joint); }
};
struct clMapAnim : clMapAnimBase {
    virtual ~clMapAnim();
    virtual void Update();
    virtual void Draw();
    void Seek(int frame);
    const TrackSet *tracks;
    TrackState state[9];
    std::vector<MatrixChild *> children;
    clMapAnim(HSD_JObj *j, const TrackSet *t) : clMapAnimBase(j), tracks(t) {
        state[0].frame = 0; state[0].key = 0;
        state[1].frame = 0; state[1].key = 0;
        state[2].frame = 0; state[2].key = 0;
        state[3].frame = 0; state[3].key = 0;
        state[4].frame = 0; state[4].key = 0;
        state[5].frame = 0; state[5].key = 0;
        state[6].frame = 0; state[6].key = 0;
        state[7].frame = 0; state[7].key = 0;
        state[8].frame = 0; state[8].key = 0;
    }
};
// Header-only: its lazy class action follows the ordinary deferred code.
struct clMapAnimHSD : clMapAnimBase {
    virtual ~clMapAnimHSD() {}
    virtual void Update() { HSD_JObjAnim(joint); }
    virtual void Draw() {}
    clMapAnimHSD(HSD_JObj *j) : clMapAnimBase(j) {
        HSD_JObjReqAnim(joint, lbl_806DBDE0);
    }
};
/* One bucket of the map animation manager: the animations of a group. */
typedef std::vector<clMapAnimBase *> TaskBucket;
#define CLMAPANIMMANAGER_BUCKETS TaskBucket
#include "game/types/clMapAnimManager.h"
struct TrackBinding { const char *name; const TrackSet *tracks; };
struct ChildBinding { const char *name; const char **children; };
struct TrackGroup {
    const char *name;
    const TrackBinding *tracks;
    const ChildBinding *children;
    const char **animated;
};
extern "C" {
void MapAnim_AddInstances(clMapAnimManager *, const ChildBinding *, int, void *);
int MapAnim_LoadGroup(clMapAnimManager *, const char *, int, void *, const TrackGroup *);
}
#endif
