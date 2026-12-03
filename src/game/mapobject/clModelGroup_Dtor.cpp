#define CLMODEL_DTOR
#define CLMODELGROUP_DTOR
#include "game/mapobject/mapobject.h"

inline clModel::~clModel() {
    if (next) delete next;
}

clModelGroup::~clModelGroup() {
    if (next) delete next;
    if (models) delete models;
    if (obj) delete obj;
}
