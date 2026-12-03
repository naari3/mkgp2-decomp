/* The course's model groups (mapobject.h): draws each group's models. */
#include "game/mapobject/mapobject.h"
#include "game/types/ZoneVisibility.h"

static inline void GroupUpdate(clModelGroup *g) {
    for (clModel *o = g->models; o != 0; o = o->next) {
        o->Update();
    }
}

static inline void GroupDraw(clModelGroup *g, int mask) {
    for (clModel *o = g->models; o != 0; o = o->next) {
        if (o->def->mask & mask) {
            o->Draw();
        }
    }
}

#include "game/types/clModelMgr.h"

extern "C" void clModelMgr_Draw(clModelMgr *mgr) {
    int mask;
    if (mgr->zones != 0 && mgr->zones->cur >= 0) {
        mask = 1 << mgr->zones->cur;
    } else {
        mask = -1;
    }
    for (clModelGroup *g = mgr->groups; g != 0; g = g->next) {
        GroupDraw(g, mask);
    }
}
