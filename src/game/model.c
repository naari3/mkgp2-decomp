/* model.c (the name is in its assert): this game's HSD subclasses for
 * models, 0x8003A154..0x8003A71C. MJObj is a JObj with an RGBA colour at
 * 0x88, the model MObj remembers the MJObj it was loaded for at 0x20, and
 * MObj1 multiplies that colour into the TEV stages. */
#include "game/types/MJObj.h"
#include "game/types/MObjView.h"
#include "game/types/MObjClassView.h"
#include "game/types/ModelDesc.h"


typedef struct HSD_TExp HSD_TExp;

/* sysdolphin/baselib/jobj.h and mobj.h declare these with their own class
 * types; this unit reads them through its MJObj / MObjClassView views and
 * does not build with the sysdolphin class headers (see below). */
extern HSD_JObjInfo hsdJObj;
extern MObjClassView hsdMObj;
char *g_mobjLoadOwner;

/* kept local: with sysdolphin/baselib/class.h in place of the local copies this unit does not build */
extern int hsdObjIsDescendantOf(void *obj, void *info);
extern char *hsdNew(void *);
/* kept local: with sysdolphin/baselib/class.h in place of the local copies this unit does not build */
extern void hsdInitClassInfo(void *, void *, const char *, const char *, unsigned int, unsigned int);
#include "sysdolphin/baselib/mobj.h"
/* kept local: with sysdolphin/baselib/jobj.h in place of the local copies this unit does not build */
extern void *HSD_JObjLoadJoint(void *);
extern void HSD_JObjAddAnimAll(void *jobj, void *anim, void *matAnim, void *shapeAnim);
extern void HSD_JObjAddChild(void *, void *);
#include "sysdolphin/baselib/texp.h"
extern void HSD_TExpOrder(HSD_TExp *, int, int); /* sysdolphin/baselib/texp.h with the definition's declaration did not replace this here (tried 12-25) */
#include "sysdolphin/baselib/debug.h"

void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a);
void *MObj1_TEVStateInit(MObjView *self, void *tobjTop, void **list);
int MObj_InitMember(MObjView *self, void *desc);
int MJObj_InitMember_RGBA(void *obj);
void model_jobj_ClassInit(void);
void MObj_ClassInit(void);
void MObj1_ClassInit(void);

/* The three classes, .data 0x803F57E0..0x803F58DC. Each record starts with
 * the function that fills it in on first use. */
HSD_JObjInfo g_mjobjClassInfo = { model_jobj_ClassInit };
MObjClassView g_modelMObjClassInfo = { MObj_ClassInit };
MObjClassView g_mobj1ClassInfo = { MObj1_ClassInit };


/* Set an MJObj's RGBA colour from float channels (0.0 .. 1.0). */
void MJObj_SetColorRGBA_Float(MJObj *self, float r, float g, float b, float a)
{
    int ir = 0.5f * (255.0f * r);
    int ig = 0.5f * (255.0f * g);
    int ib = 0.5f * (255.0f * b);
    int ia;

    a = (a > 1.0f) ? 1.0f : a;
    a = (a < 0.0f) ? 0.0f : a;
    ia = 255.0f * a;

    if (hsdObjIsDescendantOf(self, &g_mjobjClassInfo)) {
        MJObj_SetColorRGBA(self, ir & 0xFF, ig & 0xFF, ib & 0xFF, ia & 0xFF);
    }
}

void clModelM_Construct(ModelDesc *desc, void **outModel, void **outJObj) {
    void *jobj;
    void *heap;
    char *model;
    char *saved;

    model = hsdNew(&g_mjobjClassInfo);
    heap = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(&g_mobj1ClassInfo);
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

void MObj1_ClassInit(void) {
    hsdInitClassInfo(&g_mobj1ClassInfo, &g_modelMObjClassInfo, "my class library", "model mobj 1", 0x54, 0x24);
    g_mobj1ClassInfo.setupTev = MObj1_TEVStateInit;
}

void *MObj1_TEVStateInit(MObjView *self, void *tobjTop, void **list) {
    HSD_TExp *parent = g_modelMObjClassInfo.setupTev(self, tobjTop, list);
    /* the word at 0x20 is the address of the owning MJObj's rgba */
    HSD_TExp *color = HSD_TExpCnst((unsigned char *)self->ext.owner, 1, 0, (HSD_TExp **)list);
    HSD_TExp *result;
    HSD_TExp *alpha = HSD_TExpCnst((unsigned char *)self->ext.owner + 3, 6, 0, (HSD_TExp **)list);
    result = HSD_TExpTev((HSD_TExp **)list);
    HSD_TExpOrder(result, 0, 4);
    HSD_TExpColorOp(result, 1, 0, 1, 1);
    HSD_TExpColorIn(result, 1, parent, 7, 0, 1, color, 1, parent);
    HSD_TExpAlphaOp(result, 1, 0, 0, 1);
    HSD_TExpAlphaIn(result, 5, parent, 7, 0, 5, alpha, 5, parent);
    return result;
}

void MObj_ClassInit(void) {
    hsdInitClassInfo(&g_modelMObjClassInfo, &hsdMObj, "my class library", "model mobj", 0x54, 0x24);
    g_modelMObjClassInfo.load = MObj_InitMember;
}

int MObj_InitMember(MObjView *self, void *desc) {
    int result = hsdMObj.load(self, desc);
    if (result != 0) return result;
    self->ext.owner = (unsigned int)g_mobjLoadOwner;
    return 0;
}

void model_jobj_ClassInit(void) {
    hsdInitClassInfo(&g_mjobjClassInfo, &hsdJObj, "my class library", "model jobj", 0x54, 0x8C);
    g_mjobjClassInfo.parent.init = MJObj_InitMember_RGBA;
}

/* MJObj member init: run the parent class init, then default the RGBA
 * colour to opaque white. */
int MJObj_InitMember_RGBA(void *obj)
{
    MJObj *self = obj;
    int ret = hsdJObj.parent.init(self);

    if (ret != 0) {
        return ret;
    }
    self->rgba[0] = 0xff;
    self->rgba[1] = 0xff;
    self->rgba[2] = 0xff;
    self->rgba[3] = 0xff;
    return 0;
}

static inline void ClampU8(unsigned char *dst, int v)
{
    if (v > 0xff) {
        *dst = 0xff;
    } else if (v < 0) {
        *dst = 0;
    } else {
        *dst = v;
    }
}

/* Set an MJObj's RGBA colour, clamping each channel to 0..255. */
void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a)
{
    if (!hsdObjIsDescendantOf(self, &g_mjobjClassInfo)) {
        __assert("model.c", 0x31, "hsdIsDerivedFrom(mjobj, &mJObj)");
    }
    ClampU8(&self->rgba[0], r);
    ClampU8(&self->rgba[1], g);
    ClampU8(&self->rgba[2], b);
    ClampU8(&self->rgba[3], a);
}
