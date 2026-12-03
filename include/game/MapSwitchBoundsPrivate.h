#ifndef GAME_MAP_SWITCH_BOUNDS_PRIVATE_H
#define GAME_MAP_SWITCH_BOUNDS_PRIVATE_H
#include "game/types/size_t.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/SwitchList.h"
extern "C" {
extern const float lbl_806D8E98, lbl_806D8E9C, lbl_806D8EA0;
extern int g_cupId, g_longRoundFlag;
HSD_JObj *ResolveJointByName(void *, const char *);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
unsigned char JObjTree_GetBounds(HSD_JObj *, Vec3 *, Vec3 *);
float Vec3_Magnitude(Vec3 *);
}
void *operator new(size_t);
void operator delete(void *);
inline SwitchNode::SwitchNode(HSD_JObj *a,HSD_JObj *b) {
        next=0;lowDetail=0;highDetail=0;
        center.x=lbl_806D8E98;center.y=lbl_806D8E98;center.z=lbl_806D8E98;radius=lbl_806D8E98;distanceSquared=lbl_806D8E98;
        if (!a || !b) return;
        lowDetail=a;highDetail=b;
        Vec3 lo={0.0f,0.0f,0.0f};
        Vec3 hi={0.0f,0.0f,0.0f};
        HSD_JObjClearFlags(lowDetail,0x10);
        HSD_JObjClearFlags(highDetail,0x10);
        if (!JObjTree_GetBounds(b,&lo,&hi)) return;
        center.x=lbl_806D8E9C*(hi.x+lo.x);
        center.y=lbl_806D8E9C*(hi.y+lo.y);
        center.z=lbl_806D8E9C*(hi.z+lo.z);
        hi.x-=center.x;
        hi.y-=center.y;
        hi.z-=center.z;
        radius=Vec3_Magnitude(&hi);
        distanceSquared=lbl_806D8EA0;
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
