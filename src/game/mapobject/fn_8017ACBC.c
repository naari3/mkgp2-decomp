/* clModel::Update (0x8017ACBC): advances a looping model's frame.
 *
 * Written in C under the mangled name: defined as a C++ member here, this
 * unit would also emit __vt__7clModel (the first virtual function decides
 * where the vtable goes), but the vtable's .data lies in
 * autodata/data_80491704.c, which this unit's split cannot reach. */
#include "game/types/ModelDef.h"

typedef struct clModel {
    struct clModel *next;
    ModelDef *def;
    void *jobj;
    float frame;
} clModel;

void Update__7clModelFv(clModel *self) {
    ModelDef *def = self->def;
    if (def->flags & 1) {
        if ((self->frame += 1.0f) > def->frameEnd) {
            self->frame = 0.0f;
        }
    }
}
