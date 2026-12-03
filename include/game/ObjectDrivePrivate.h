#include "game/types/Quat.h"
#include "game/types/Vec3.h"
typedef void (*AnimCallback)(void);
#include "game/types/HSD_JObj.h"
#include "game/types/AnimRow.h"
#include "game/types/clNormal3D.h"
extern "C" {
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int, float);
void HSD_JObjAddAnimAll(HSD_JObj *, void *, void *, void *);
void HSD_JObjReqAnimByFlags(HSD_JObj *, unsigned int, float);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjInterpretAnim(void *, HSD_JObj *, AnimCallback);
void HSD_DObjAnimAll(void *);
void HSD_JObjCheckDepend(HSD_JObj *);
extern const float lbl_806D2340;
extern const float lbl_806D2360;
}
class ScopedTimer {
public:
    inline ScopedTimer(int id) { slot = id; start = OSGetTick(); }
    inline ~ScopedTimer() {
        Profiler_RecordFrame(slot,
            (float)(((OSGetTick() - start) * 8) /
                ((*(unsigned int *)0x800000F8 / 4) / 125000)) / lbl_806D2360);
    }
private:
    unsigned int start;
    int slot;
};
static inline void *First(void **list) { if (list == 0) return 0; return list[0]; }
static inline void Attach(clNormal3D *self, AnimRow *row) {
    void *joint = First(row->joint);
    void *material = First(row->material);
    void *shape = First(row->shape);
    HSD_JObjAddAnimAll(self->root, joint, material, shape);
}
static inline void Request(clNormal3D *self, clNormal3D *source) {
    int count;
    int i;
    HSD_JObj **cursor;
    float frame;
    cursor = self->table;
    frame = source->frame;
    count = self->count;
    if (cursor != 0) {
        for (i = 0; i < count; ++cursor, ++i)
            HSD_JObjReqAnimByFlags(*cursor, 0x7FF, frame);
    }
}
static inline bool HasDObj(HSD_JObj *node) { return !(node->flags & 0x4020); }
static inline void Animate(HSD_JObj **table, int count) {
    if (table != 0) {
        HSD_JObj **cursor = table;
        for (int i = 0; i < count; ++cursor, ++i) {
            HSD_JObj *node = *cursor;
            if (node != 0) {
                HSD_AObjInterpretAnim(node->aobj, node, node->class_info->animate);
                if (HasDObj(node) == true) HSD_DObjAnimAll(node->dobj);
            }
        }
        HSD_JObjCheckDepend(*table);
    }
}
extern "C" {
int clNormal3D_CountJObjs(clNormal3D *, HSD_JObj *, int);
void *AllocArray(unsigned int);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void EulerToQuat(Vec3 *, Quat *);
void __assert(char *, int, char *);
extern char lbl_806D2348[7], lbl_806D2350[5], lbl_806D2370[4];
}
static inline unsigned char Dirty(HSD_JObj *j) {
    unsigned char result=0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result=1;
    return result;
}
static inline void SetDirty(HSD_JObj *j) {
    if (j) {
        if (!j) __assert(lbl_806D2348,0x25D,lbl_806D2350);
        if (!Dirty(j)) HSD_JObjSetMtxDirtySub(j);
    }
}
static inline void GetRotation(HSD_JObj *j, Quat *q) {
    if (!j) __assert(lbl_806D2348,0x2DD,lbl_806D2350);
    if (!q) __assert(lbl_806D2348,0x2DE,lbl_806D2370);
    q->x=j->rotate.x; q->y=j->rotate.y; q->z=j->rotate.z; q->w=j->rotate.w;
}
static inline void SetRotation(HSD_JObj *j, Quat *q) {
    if (!j) __assert(lbl_806D2348,0x290,lbl_806D2350);
    if (!q) __assert(lbl_806D2348,0x291,lbl_806D2370);
    j->rotate.x=q->x; j->rotate.y=q->y; j->rotate.z=q->z; j->rotate.w=q->w;
    if (!(j->flags & 0x2000000)) SetDirty(j);
}
