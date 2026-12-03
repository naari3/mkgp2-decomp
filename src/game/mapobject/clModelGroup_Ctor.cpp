#define CLMODEL_DTOR
#include "game/mapobject/mapobject.h"

extern "C" void clModel_ListAppend(clModel *, clModel *);

clModelGroup::clModelGroup(const ModelEntry *entry) {
    next = 0;
    models = 0;
    obj = 0;
    obj = new clNormal3D(entry->desc, 0);
    clNormal3D_SetScale(obj, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    for (int i = 0; ; i++) {
        ModelDef *d = &entry->defs[i];
        if (d->type == -1) break;
        clModel *m;
        switch (d->type) {
        case 1: m = new clModelP(obj, d); break;
        case 2: m = new clModelPR(obj, d); break;
        case 3: m = new clModelM(obj, d); break;
        default: m = new clModel(obj, d); break;
        }
        if (models) clModel_ListAppend(models, m);
        else models = m;
    }
}
