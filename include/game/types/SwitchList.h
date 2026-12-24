#ifndef GAME_TYPES_SWITCHLIST_H
#define GAME_TYPES_SWITCHLIST_H

#include "game/types/HSD_JObj.h"
#include "game/types/Vec3.h"

/* A pair of course joints that swap by camera distance: the low-detail
 * joint is shown far away, the high-detail one up close. Built by
 * SwitchList's constructor from the course model, ticked by
 * SwitchList::Update (DistanceSwitchList_Update). */
struct SwitchNode {
    SwitchNode *next;
    HSD_JObj *lowDetail;
    HSD_JObj *highDetail;
    Vec3 center;
    float radius;
    float distanceSquared;
    inline SwitchNode(HSD_JObj *low, HSD_JObj *high);
};

struct SwitchList {
    SwitchNode *head;
    inline void Append(SwitchNode *n);
    SwitchList(struct clNormal3D *root);
    ~SwitchList();
    void Update();
};

#endif
