#ifndef GAME_TYPES_CLMODELGROUP_H
#define GAME_TYPES_CLMODELGROUP_H

#include "game/types/ModelEntry.h"

struct clNormal3D;
namespace { class clModel; }

/* One course model archive and the clModel list built from its ModelDefs;
 * clModelMgr chains them through next. */
struct clModelGroup {
    clModelGroup *next;
    clNormal3D *obj;
    clModel *models;
    clModelGroup(const ModelEntry *entry);
#ifdef CLMODELGROUP_DTOR
    ~clModelGroup();
#endif
    void Append(clModelGroup *node);
};

#endif /* GAME_TYPES_CLMODELGROUP_H */
