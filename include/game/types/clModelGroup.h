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
    clModelGroup(ModelEntry *entry);
    ~clModelGroup();
    void Append(clModelGroup *node);
    void UpdateGroup();
    void DrawGroup(int mask);
};

#endif /* GAME_TYPES_CLMODELGROUP_H */
