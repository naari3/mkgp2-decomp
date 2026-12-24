/* Course joints that swap between a low- and a high-detail model by camera
 * distance (SwitchList). A unit of its own: the clModel code after it
 * (mapobject.cpp) reaches its .rodata from its own section start. */
#include "game/mapobject/mapobject.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"

#include "game/types/SwitchList.h"
extern "C" {
struct clCamera *GetCourseScene3D(void);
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
                    HSD_JObjClearFlags(entry->lowDetail, JOBJ_HIDDEN);
                    HSD_JObjSetFlags(entry->highDetail, JOBJ_HIDDEN);
                } else {
                    HSD_JObjSetFlags(entry->lowDetail, JOBJ_HIDDEN);
                    HSD_JObjClearFlags(entry->highDetail, JOBJ_HIDDEN);
                }
            } else {
                HSD_JObjSetFlags(entry->lowDetail, JOBJ_HIDDEN);
                HSD_JObjSetFlags(entry->highDetail, JOBJ_HIDDEN);
            }
        }
    }
}
}

SwitchList::~SwitchList() {
    SwitchNode *p = head;
    while (p) {
        SwitchNode *next = p->next;
        if (p) delete p;
        p = next;
    }
}

#include "game/MapSwitchBoundsPrivate.h"


static inline void AppendSwitchPair(SwitchList *list, HSD_JObj *shown,
                                    HSD_JObj *hidden) {
    if (shown && hidden) list->Append(new SwitchNode(shown, hidden));
}

SwitchList::SwitchList(clNormal3D *root) {
        head=0;
        if (!root) return;
        switch (g_cupId) {
        case CUP_DK:
        case CUP_WC:
            break;
        case CUP_MR:
            if (g_longRoundFlag==1) {
                AppendSwitchPair(this, ResolveJointByName(root,"MR_highway_jungle_low_joint"),
                                 ResolveJointByName(root,"MR_highway_jungle_hi_joint"));
                AppendSwitchPair(this, ResolveJointByName(root,"MR_highway_seahouse_low_joint"),
                                 ResolveJointByName(root,"MR_highway_seahouse_hi_joint"));
            } else {
                HSD_JObjClearFlags(ResolveJointByName(root,"MR_highway_jungle_low_joint"), JOBJ_HIDDEN);
                HSD_JObjSetFlags(ResolveJointByName(root,"MR_highway_jungle_hi_joint"), JOBJ_HIDDEN);
                HSD_JObjClearFlags(ResolveJointByName(root,"MR_highway_seahouse_low_joint"), JOBJ_HIDDEN);
                HSD_JObjSetFlags(ResolveJointByName(root,"MR_highway_seahouse_hi_joint"), JOBJ_HIDDEN);
            }
            break;
        }
    }
