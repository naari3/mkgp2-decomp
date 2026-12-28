/* 0x8017A52C..0x8017AA80. Course joints that swap between a low- and a
 * high-detail model by camera distance (SwitchList): only the Mario
 * highway's jungle and sea house, and only on the long round; the short
 * round keeps their low-detail models. Both are hidden while out of view. A unit of its own: the clModel code after it
 * (mapobject.cpp) reaches its .rodata from its own section start. */
#include "game/mapobject/mapobject.h"
#include "game/clNormal3D.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"

#include "game/types/SwitchList.h"
extern "C" {
#include "game/clGame.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/mtx_fns.h"
#include "sysdolphin/baselib/jobj.h"

void SwitchList::Update() {
    for (SwitchNode *entry = this->head; entry; entry = entry->next) {
        if (0.0f != entry->radius) {
            if (Cull_SphereInFrustum(&entry->center, entry->radius)) {
                Vec pos;
                GetCourseScene3D()->GetEyePosition(&pos);
                PSVECSubtract(&entry->center, &pos, &pos);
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
        if (p) {
            delete p;
        }
        p = next;
    }
}

#include "game/MapSwitchBoundsPrivate.h"

static inline void AppendSwitchPair(SwitchList *list, HSD_JObj *lowDetail, HSD_JObj *highDetail) {
    if (lowDetail && highDetail) {
        list->Append(new SwitchNode(lowDetail, highDetail));
    }
}

SwitchList::SwitchList(clNormal3D *root) {
    head = 0;
    if (!root) {
        return;
    }
    switch (g_cupId) {
    case CUP_DK:
    case CUP_WC:
        break;
    case CUP_MR:
        if (g_longRoundFlag == 1) {
            AppendSwitchPair(this, root->ResolveJointByName("MR_highway_jungle_low_joint"),
                             root->ResolveJointByName("MR_highway_jungle_hi_joint"));
            AppendSwitchPair(this, root->ResolveJointByName("MR_highway_seahouse_low_joint"),
                             root->ResolveJointByName("MR_highway_seahouse_hi_joint"));
        } else {
            HSD_JObjClearFlags(root->ResolveJointByName("MR_highway_jungle_low_joint"), JOBJ_HIDDEN);
            HSD_JObjSetFlags(root->ResolveJointByName("MR_highway_jungle_hi_joint"), JOBJ_HIDDEN);
            HSD_JObjClearFlags(root->ResolveJointByName("MR_highway_seahouse_low_joint"), JOBJ_HIDDEN);
            HSD_JObjSetFlags(root->ResolveJointByName("MR_highway_seahouse_hi_joint"), JOBJ_HIDDEN);
        }
        break;
    }
}
