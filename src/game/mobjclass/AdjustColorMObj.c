#include "game/types/MObjView.h"

#include "game/types/MObjClassView.h"

extern MObjClassView hsdMObj;
extern void *HSD_TExpCnst(void *val, int comp, int ctype, void **list);
extern void *HSD_TExpTev(void **list);
extern void HSD_TExpColorOp(void *tev, int a, int b, int c, int d);
extern void HSD_TExpColorIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);
extern void HSD_TExpAlphaOp(void *tev, int a, int b, int c, int d);
extern void HSD_TExpAlphaIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);

void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list) {
    void *t = hsdMObj.setupTev(mobj, arg, list);
    void *c1 = HSD_TExpCnst(&mobj->color[0], 1, 0, list);
    void *c2 = HSD_TExpCnst(&mobj->color[3], 6, 0, list);
    void *tev = HSD_TExpTev(list);
    HSD_TExpColorOp(tev, 0, 0, 0, 1);
    HSD_TExpColorIn(tev, 1, t, 7, 0, 5, c2, 1, c1);
    HSD_TExpAlphaOp(tev, 1, 0, 0, 1);
    HSD_TExpAlphaIn(tev, 5, t, 7, 0, 5, c2, 5, t);
    return tev;
}

int AdjustColorMObj_Load(MObjView *mobj, void *desc) {
    int r = hsdMObj.load(mobj, desc);
    if (r != 0) {
        return r;
    }
    mobj->color[0] = 0;
    mobj->color[1] = 0;
    mobj->color[2] = 0;
    mobj->color[3] = 0xFF;
    return 0;
}

extern MObjClassView g_adjustColorMObjClass;
extern const char lbl_80376FC4[];
extern const char lbl_80376FD8[];
extern void hsdInitClassInfo(MObjClassView *, MObjClassView *, const char *, const char *, unsigned int, unsigned int);
extern int AdjustColorMObj_Load(MObjView *, void *);
extern void *AdjustColorMObj_SetupTev(MObjView *, void *, void **);

void AdjustColorMObj_InitClass(void) {
    hsdInitClassInfo(&g_adjustColorMObjClass, &hsdMObj, lbl_80376FC4, lbl_80376FD8, 0x54, 0x24);
    g_adjustColorMObjClass.load = AdjustColorMObj_Load;
    g_adjustColorMObjClass.setupTev = AdjustColorMObj_SetupTev;
}

