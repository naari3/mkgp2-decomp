#ifndef GAME_SWITCHLISTINLINE_H
#define GAME_SWITCHLISTINLINE_H

/* The inline members of SwitchNode and SwitchList (types/SwitchList.h), for
 * the two units that make the pairs. A header of their own: under -sym on
 * their copies stand in this header's .text, and inside types/SwitchList.h
 * they move (tried 12-29). */

#include "game/clGame.h"
#include "game/types/size_t.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/SwitchList.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/clNormal3D.h"
#include <dolphin/mtx.h>
#include "game/types/operator_new.h"

/* The pair starts with both models shown; the bounding sphere is the
 * high-detail model's, and the switch distance is 2860 units. */
inline SwitchNode::SwitchNode(HSD_JObj *low,HSD_JObj *high) {
        next=0;lowDetail=0;highDetail=0;
        center.x=0.0f;center.y=0.0f;center.z=0.0f;radius=0.0f;distanceSquared=0.0f;
        if (!low || !high) return;
        lowDetail=low;highDetail=high;
        Vec lo={0.0f,0.0f,0.0f};
        Vec hi={0.0f,0.0f,0.0f};
        HSD_JObjClearFlags(lowDetail,JOBJ_HIDDEN);
        HSD_JObjClearFlags(highDetail,JOBJ_HIDDEN);
        if (!JObjTree_GetBounds(high,&lo,&hi)) return;
        center.x=0.5f*(hi.x+lo.x);
        center.y=0.5f*(hi.y+lo.y);
        center.z=0.5f*(hi.z+lo.z);
        hi.x-=center.x;
        hi.y-=center.y;
        hi.z-=center.z;
        radius=PSVECMag(&hi);
        distanceSquared=8179600.0f;
}
inline void SwitchList::Append(SwitchNode *n) {
        if (!n) return;
        if (!head) head=n;
        else {
            SwitchNode *p=head;
            while (p->next) p=p->next;
            p->next=n;
        }
        n->next=0;
}

#endif
