#define CLMODELGROUP_DTOR
#include "game/types/clModelGroup.h"
#include "game/types/clNormal3D.h"

class clModel {
public:
    clModel *next;
    char pad04[0x18];
    virtual void Update();
    virtual void Draw();
    ~clModel() {
        if (next) delete next;
    }
};


clModelGroup::~clModelGroup() {
    if (next) delete next;
    if (models) delete models;
    if (obj) delete obj;
}
