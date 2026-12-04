/* ---- ItemModelSet_Destroy.cpp ---- */
/* --- owned .rodata 0x803BFB30..0x803BFB90 (tools/own_data.py) --- */
extern "C" const char lbl_803BFB30[96] = { 68, 101, 115, 116, 114, 111, 121, 32, 105, 116, 101, 109, 32, 109, 111, 100, 101, 108, 46, 46, 46, 10, 0, 0, 46, 47, 105, 116, 101, 109, 95, 98, 111, 120, 46, 100, 97, 116, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 104, 97, 104, 101, 110, 95, 110, 117, 108, 108, 49, 95, 106, 111, 105, 110, 116, 0, 0, 67, 114, 101, 97, 116, 101, 32, 105, 116, 101, 109, 32, 109, 111, 100, 101, 108, 46, 46, 46, 10, 0, 0, 0, 0, 0, 0, 0 };
extern "C" /* Item box model set owned by g_itemModelSet; deleted through its inline dtor. */
struct HSD_Obj;
#include "game/types/ObjEntry.h"
#include "game/types/ItemModelSet.h"
extern "C" {
extern ObjEntry *g_itemModelSetsService[3];
extern ObjEntry *g_itemModelSetsDefault[3];
void Object_DtorWithGXSync(clNormal3D *obj, int del);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
void DebugPrintf(const char *fmt, ...);
}


inline ItemModelSet::~ItemModelSet()
{
    ObjEntry *e;
    clNormal3D **o;
    int i;
    for (i = 0; i < 3; i++) {
        Object_DtorWithGXSync(extra[i], 1);
        extra[i] = 0;
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            e = g_itemModelSetsService[i];
        } else {
            e = g_itemModelSetsDefault[i];
        }
        for (o = objs[i]; e->id != -1; o++, e++) {
            if (*o != 0) {
                Object_DtorWithGXSync(*o, 1);
                *o = 0;
            }
        }
    }
    DebugPrintf(lbl_803BFB30);
}

extern "C" {
extern ItemModelSet *g_itemModelSet;
}

void operator delete(void *p);

extern "C" void ItemModelSet_Destroy(void)
{
    if (g_itemModelSet != 0) {
        delete g_itemModelSet;
        g_itemModelSet = 0;
    }
}

/* ---- ItemModelSet_GetInstance.cpp ---- */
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
