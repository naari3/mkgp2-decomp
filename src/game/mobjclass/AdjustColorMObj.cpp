/* The AdjustColorMObj material class (an HSD_MObj subclass with a constant
 * colour of its own) and the helpers that install it and set its alpha over
 * a joint tree.
 *
 * Built with -inline deferred, which lets a function inline callees defined
 * after it and emits the functions in reverse source order: the file reads
 * from MObj_SetRenderModeFlags down to AdjustColorMObj_SetupTev (0x8018201C). */
#include "game/types/HSD_MObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_JObj.h"

extern "C" {
#include "game/types/MObjView.h"
#include "game/types/MObjClassView.h"

extern MObjClassView hsdMObj;
extern MObjClassView g_adjustColorMObjClass;
extern void *g_savedMObjDefaultClass;
extern const char lbl_80376FC4[];
extern const char lbl_80376FD8[];

HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
int hsdObjIsDescendantOf(void *obj, void *info);
void *HSD_MObjGetDefaultClass(void);
void HSD_MObjSetDefaultClass(void *info);
void hsdInitClassInfo(MObjClassView *, MObjClassView *, const char *, const char *, unsigned int, unsigned int);
void *HSD_TExpCnst(void *val, int comp, int ctype, void **list);
void *HSD_TExpTev(void **list);
void HSD_TExpColorOp(void *tev, int a, int b, int c, int d);
void HSD_TExpColorIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);
void HSD_TExpAlphaOp(void *tev, int a, int b, int c, int d);
void HSD_TExpAlphaIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);

int AdjustColorMObj_Load(MObjView *mobj, void *desc);
void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list);
}

inline HSD_DObj *DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}

inline HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}

typedef struct FlagObj {
    void *parent;
    unsigned int flags;
} FlagObj;

/* Sets render-mode flags on a material, first clearing the diffuse (0x3)
 * or alpha (0x6000) mode group a new flag replaces. */
extern "C" void MObj_SetRenderModeFlags(FlagObj *obj, unsigned int flags) {
    if (obj == 0) {
        return;
    }
    if (flags & 3) {
        obj->flags &= ~3;
    }
    if (flags & 0x6000) {
        obj->flags &= ~0x6000;
    }
    obj->flags |= flags;
}

extern "C" int MObjDefaultClass_Override(void) {
    if (g_savedMObjDefaultClass != 0) {
        return 0;
    }
    g_savedMObjDefaultClass = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(&g_adjustColorMObjClass);
    return 1;
}

extern "C" void MObjDefaultClass_Restore(void) {
    if (g_savedMObjDefaultClass != 0) {
        HSD_MObjSetDefaultClass(g_savedMObjDefaultClass);
        g_savedMObjDefaultClass = 0;
    }
}

extern "C" void SetMObjFlag(HSD_MObj *mobj, unsigned char v) {
    if (hsdObjIsDescendantOf(mobj, &g_adjustColorMObjClass)) {
        mobj->x23 = v;
    }
}

extern "C" void SetJObjDObjsFlag(HSD_JObj *jobj, unsigned char v) {
    HSD_DObj *dobj;
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = DObjGetNext(dobj)) {
        SetMObjFlag(DObjGetMObj(dobj), v);
    }
}

extern "C" void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char v) {
    if (jobj == 0) {
        return;
    }
    SetJObjDObjsFlag(jobj, v);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != 0; jobj = jobj->next) {
            JObjTree_SetAdjustColorAlpha(jobj, v);
        }
    }
}

extern "C" void AdjustColorMObj_InitClass(void) {
    hsdInitClassInfo(&g_adjustColorMObjClass, &hsdMObj, lbl_80376FC4, lbl_80376FD8, 0x54, 0x24);
    g_adjustColorMObjClass.load = AdjustColorMObj_Load;
    g_adjustColorMObjClass.setupTev = AdjustColorMObj_SetupTev;
}

extern "C" int AdjustColorMObj_Load(MObjView *mobj, void *desc) {
    int r = hsdMObj.load(mobj, desc);
    if (r != 0) {
        return r;
    }
    mobj->ext.color[0] = 0;
    mobj->ext.color[1] = 0;
    mobj->ext.color[2] = 0;
    mobj->ext.color[3] = 0xFF;
    return 0;
}

extern "C" void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list) {
    void *t = hsdMObj.setupTev(mobj, arg, list);
    void *c1 = HSD_TExpCnst(&mobj->ext.color[0], 1, 0, list);
    void *c2 = HSD_TExpCnst(&mobj->ext.color[3], 6, 0, list);
    void *tev = HSD_TExpTev(list);
    HSD_TExpColorOp(tev, 0, 0, 0, 1);
    HSD_TExpColorIn(tev, 1, t, 7, 0, 5, c2, 1, c1);
    HSD_TExpAlphaOp(tev, 1, 0, 0, 1);
    HSD_TExpAlphaIn(tev, 5, t, 7, 0, 5, c2, 5, t);
    return tev;
}
