#include "game/mapobject/mapobject.h"
#include "game/types/ObjEntry.h"
extern "C" {
struct ItemModelPool { char pad0[0x708]; char extra[0x10]; char joint[0x1C]; char ready[4]; };
extern const ItemModelPool lbl_803BF440;
extern ObjEntry *g_itemModelSetsService[3];
extern ObjEntry *g_itemModelSetsDefault[3];
extern const float lbl_806DA7D8;
unsigned char ServiceEnable_Get();
unsigned char ServiceValue_Get();
const void *ItemRes_GetDatPathByKey(int);
void Object_SetColorAlphaOnly(clNormal3D *, float, int);
void JObj_Hide(clNormal3D *, HSD_JObj *, int);
}
#include "game/types/ItemModelSet.h"
inline ItemModelSet::ItemModelSet(const ItemModelPool *pool) {
    for (int i = 0; i < 3; i++) {
        clNormal3D **o;
        ObjEntry *e;
        if (ServiceEnable_Get() && !ServiceValue_Get()) e = g_itemModelSetsService[i];
        else e = g_itemModelSetsDefault[i];
        o = objs[i];
        for (; e->id != -1; e++, o++) {
            const void *desc = ItemRes_GetDatPathByKey(e->id);
            if (desc) *o = new clNormal3D((const char *)desc, 1);
            else *o = 0;
            if (*o) Object_SetColorAlphaOnly(*o, lbl_806DA7D8, 0);
        }
        extra[i] = new clNormal3D(pool->extra, 1);
        JObj_Hide(extra[i], ResolveJointByName(extra[i], pool->joint), 0x10);
    }
    DebugPrintf(pool->ready);
}
extern "C" ItemModelSet *g_itemModelSet;
extern "C" ItemModelSet *ItemModelSet_GetInstance() {
    const ItemModelPool *pool = &lbl_803BF440;
    if (!g_itemModelSet) g_itemModelSet = new ItemModelSet(pool);
    return g_itemModelSet;
}
