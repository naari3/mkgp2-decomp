#ifndef GAME_TYPES_CL_MAP_ANIM_H
#define GAME_TYPES_CL_MAP_ANIM_H

#include "game/Debug.h"

#include <vector>

#include "sysdolphin/baselib/jobj.h"
#include "game/types/operator_new.h"
#include "game/clNormal3D.h"
#include <dolphin/mtx.h>
#include "game/clGame.h"
#include "game/JObjInline.h"
#include "game/types/TrackKey.h"
#include "game/types/TrackGroup.h"
extern "C" HSD_JObj *HSD_JObjAlloc();
extern "C" void HSD_JObjReqAnim(HSD_JObj *, float);
extern "C" void HSD_JObjDestroy(HSD_JObj *);
extern "C" int strcmp(const char *, const char *);
extern "C" void HSD_JObjAnim(HSD_JObj *);

static inline void DirtyMatrix(HSD_JObj *j) {
    HSD_JObjSetMtxDirty(j);
}
static inline float (*Matrix(HSD_JObj *j))[4] {
    return HSD_JObjGetMtxPtr(j);
}

static inline void SetMatrix(HSD_JObj *j, float (*m)[4]) {
    HSD_JObjCopyMtx(j, m);
    j->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
    DirtyMatrix(j);
}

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
    /* where each track stands */
    TrackState translateX, translateY, translateZ;
    TrackState rotateX, rotateY, rotateZ;
    TrackState scaleX, scaleY, scaleZ;
    std::vector<MatrixChild *> children;
    void AddChild(HSD_JObj *child) { children.push_back(new MatrixChild(joint, child)); }
    clMapAnim(HSD_JObj *j, const TrackSet *t) : clMapAnimBase(j), tracks(t) {
        translateX.frame = 0; translateX.key = 0;
        translateY.frame = 0; translateY.key = 0;
        translateZ.frame = 0; translateZ.key = 0;
        rotateX.frame = 0; rotateX.key = 0;
        rotateY.frame = 0; rotateY.key = 0;
        rotateZ.frame = 0; rotateZ.key = 0;
        scaleX.frame = 0; scaleX.key = 0;
        scaleY.frame = 0; scaleY.key = 0;
        scaleZ.frame = 0; scaleZ.key = 0;
    }
};
// Header-only: its lazy class action follows the ordinary deferred code.
struct clMapAnimHSD : clMapAnimBase {
    virtual ~clMapAnimHSD() {}
    virtual void Update() { HSD_JObjAnim(joint); }
    virtual void Draw() {}
    clMapAnimHSD(HSD_JObj *j) : clMapAnimBase(j) {
        HSD_JObjReqAnim(joint, 0.0f);
    }
};

/* One bucket of the map animation manager: the animations of a group. */
typedef std::vector<clMapAnimBase *> TaskBucket;
#define CLMAPANIMMANAGER_BUCKETS TaskBucket
#include "game/types/clMapAnimManager.h"
#endif
