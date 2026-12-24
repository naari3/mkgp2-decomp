#ifndef GAME_MAP_SWITCH_BOUNDS_PRIVATE_H
#define GAME_MAP_SWITCH_BOUNDS_PRIVATE_H
#include "game/types/size_t.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/SwitchList.h"
extern "C" {
extern int g_cupId, g_longRoundFlag;
HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
unsigned char JObjTree_GetBounds(HSD_JObj *, Vec3 *, Vec3 *);
float Vec3_Magnitude(Vec3 *);
}
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
inline SwitchNode::SwitchNode(HSD_JObj *a,HSD_JObj *b) {
        next=0;lowDetail=0;highDetail=0;
        center.x=0.0f;center.y=0.0f;center.z=0.0f;radius=0.0f;distanceSquared=0.0f;
        if (!a || !b) return;
        lowDetail=a;highDetail=b;
        Vec3 lo={0.0f,0.0f,0.0f};
        Vec3 hi={0.0f,0.0f,0.0f};
        HSD_JObjClearFlags(lowDetail,JOBJ_HIDDEN);
        HSD_JObjClearFlags(highDetail,JOBJ_HIDDEN);
        if (!JObjTree_GetBounds(b,&lo,&hi)) return;
        center.x=0.5f*(hi.x+lo.x);
        center.y=0.5f*(hi.y+lo.y);
        center.z=0.5f*(hi.z+lo.z);
        hi.x-=center.x;
        hi.y-=center.y;
        hi.z-=center.z;
        radius=Vec3_Magnitude(&hi);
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
