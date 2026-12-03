#include "game/types/ModelDesc.h"

extern char g_mjobjClassInfo[];
extern char g_mobj1ClassInfo[];
extern char *g_mobjLoadOwner;
extern char *hsdNew(void *);
extern void *HSD_MObjGetDefaultClass(void);
extern void HSD_MObjSetDefaultClass(void *);
extern void *HSD_JObjLoadJoint(void *);
extern void HSD_JObjAddAnimAll(void *jobj, void *anim, void *matAnim, void *shapeAnim);
extern void HSD_JObjAddChild(void *, void *);

void clModelM_Construct(ModelDesc *desc, void **outModel, void **outJObj) {
    void *jobj;
    void *heap;
    char *model;
    char *saved;

    model = hsdNew(g_mjobjClassInfo);
    heap = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(g_mobj1ClassInfo);
    saved = g_mobjLoadOwner;
    g_mobjLoadOwner = model + 0x88;
    jobj = HSD_JObjLoadJoint(desc->jobjDesc);
    HSD_JObjAddAnimAll(jobj, desc->animJoint != 0 ? *desc->animJoint : 0,
                desc->matAnimJoint != 0 ? *desc->matAnimJoint : 0,
                desc->shapeAnimJoint != 0 ? *desc->shapeAnimJoint : 0);
    HSD_JObjAddChild(model, jobj);
    HSD_MObjSetDefaultClass(heap);
    g_mobjLoadOwner = saved;
    *outJObj = jobj;
    *outModel = model;
}
