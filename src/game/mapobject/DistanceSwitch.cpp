/* Course joints that swap between a low- and a high-detail model by camera
 * distance (SwitchList). A unit of its own: the clModel code after it
 * (mapobject.cpp) reaches its .rodata from its own section start. */
#include "game/mapobject/mapobject.h"

#include "game/types/SwitchList.h"
extern "C" {
void *GetCourseScene3D();
void CObj_GetEyePosition(void *, Vec3f *);
unsigned char Cull_SphereInFrustum(Vec3f *, float);
float PSVECSquareMag(const Vec3f *);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);

void DistanceSwitchList_Update(SwitchList *self) {
    for (SwitchNode *entry = self->head; entry; entry = entry->next) {
        if (0.0f != entry->radius) {
            if (Cull_SphereInFrustum(&entry->center, entry->radius)) {
                Vec3f pos;
                CObj_GetEyePosition(GetCourseScene3D(), &pos);
                Vec3_Subtract(&entry->center, &pos, &pos);
                if (PSVECSquareMag(&pos) > entry->distanceSquared) {
                    HSD_JObjClearFlags(entry->lowDetail, 0x10);
                    HSD_JObjSetFlags(entry->highDetail, 0x10);
                } else {
                    HSD_JObjSetFlags(entry->lowDetail, 0x10);
                    HSD_JObjClearFlags(entry->highDetail, 0x10);
                }
            } else {
                HSD_JObjSetFlags(entry->lowDetail, 0x10);
                HSD_JObjSetFlags(entry->highDetail, 0x10);
            }
        }
    }
}
}

#include "game/types/DistanceSwitchNode.h"

typedef struct DistanceSwitchList {
    DistanceSwitchNode *head;
} DistanceSwitchList;

extern "C" {
extern void MemoryManager_TimedFree(void *p);

DistanceSwitchList *DistanceSwitchList_Destroy(DistanceSwitchList *self, short flag) {
    if (self) {
        DistanceSwitchNode *p = self->head;
        while (p) {
            DistanceSwitchNode *next = p->next;
            if (p) {
                MemoryManager_TimedFree(p);
            }
            p = next;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
}

#pragma push
#pragma use_lmw_stmw on
#include "game/MapSwitchBoundsPrivate.h"

static const char jungleHigh[] = "MR_highway_jungle_hi_joint";
static const char jungleLow[] = "MR_highway_jungle_low_joint";
static const char seahouseHigh[] = "MR_highway_seahouse_hi_joint";
static const char seahouseLow[] = "MR_highway_seahouse_low_joint";

static inline void AppendSwitchPair(SwitchList *list, HSD_JObj *shown,
                                    HSD_JObj *hidden) {
    if (shown && hidden) list->Append(new SwitchNode(shown, hidden));
}

SwitchList::SwitchList(void *root) {
        head=0;
        if (!root) return;
        switch (g_cupId) {
        case 2:
        case 3:
            break;
        case 1:
            if (g_longRoundFlag==1) {
                AppendSwitchPair(this, ResolveJointByName(root,jungleLow),
                                 ResolveJointByName(root,jungleHigh));
                AppendSwitchPair(this, ResolveJointByName(root,seahouseLow),
                                 ResolveJointByName(root,seahouseHigh));
            } else {
                HSD_JObjClearFlags(ResolveJointByName(root,jungleLow),0x10);
                HSD_JObjSetFlags(ResolveJointByName(root,jungleHigh),0x10);
                HSD_JObjClearFlags(ResolveJointByName(root,seahouseLow),0x10);
                HSD_JObjSetFlags(ResolveJointByName(root,seahouseHigh),0x10);
            }
            break;
        }
    }
