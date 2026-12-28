/* model.c (the name is in its assert): this game's HSD subclasses for
 * models, 0x8003A154..0x8003A71C. MJObj is a JObj with an RGBA colour at
 * 0x88, the model MObj remembers the MJObj it was loaded for at 0x20, and
 * MObj1 multiplies that colour into the TEV stages. */
#include "game/types/MJObj.h"
#include "game/types/MObjView.h"
#include "game/types/MObjClassView.h"
#include "game/types/AnimRow.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/debug.h"


/* sysdolphin/baselib/jobj.h and mobj.h declare these with their own class
 * types; this unit reads them through its MJObj / MObjClassView views and
 * does not build with the sysdolphin class headers (see below). */
extern HSD_JObjInfo hsdJObj;
extern MObjClassView hsdMObj;
char *g_mobjLoadOwner;

/* sysdolphin/baselib/class.h declares these on HSD's class types; this unit passes its MObjClassView / HSD_JObjInfo views ("illegal implicit conversion") */
extern "C" int hsdObjIsDescendantOf(void *obj, void *info);
extern "C" char *hsdNew(void *);
/* see hsdObjIsDescendantOf above */
extern "C" void hsdInitClassInfo(void *, void *, const char *, const char *, unsigned int, unsigned int);
/* sysdolphin/baselib/jobj.h declares these on struct HSD_JObj / HSD_Joint / the anim joints; this unit holds them as void * */
extern "C" void *HSD_JObjLoadJoint(void *);
extern "C" void HSD_JObjAddAnimAll(void *jobj, void *anim, void *matAnim, void *shapeAnim);
extern "C" void HSD_JObjAddChild(void *, void *);

/* Defined below; the class records that follow name the ClassInit ones. */
void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a);
void *MObj1_TEVStateInit(MObjView *self, void *tobjTop, void **list);
int MObj_InitMember(MObjView *self, void *desc);
int MJObj_InitMember_RGBA(void *obj);
void model_jobj_ClassInit();
void MObj_ClassInit();
void MObj1_ClassInit();

/* The three classes, .data 0x803F57E0..0x803F58DC. Each record starts with
 * the function that fills it in on first use. */
HSD_JObjInfo g_mjobjClassInfo = { model_jobj_ClassInit };
MObjClassView g_modelMObjClassInfo = { MObj_ClassInit };
MObjClassView g_mobj1ClassInfo = { MObj1_ClassInit };

#define CLAMP_U8(dst, v) \
    if ((v) > 0xff) { \
        (dst) = 0xff; \
    } else if ((v) < 0) { \
        (dst) = 0; \
    } else { \
        (dst) = (v); \
    }

/* Set an MJObj's RGBA colour, clamping each channel to 0..255. */
void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a) {
    if (!hsdObjIsDescendantOf(self, &g_mjobjClassInfo)) {
        __assert("model.c", 0x31, "hsdIsDerivedFrom(mjobj, &mJObj)");
    }
    CLAMP_U8(self->rgba[0], r)
    CLAMP_U8(self->rgba[1], g)
    CLAMP_U8(self->rgba[2], b)
    CLAMP_U8(self->rgba[3], a)
}

/* MJObj member init: run the parent class init, then default the RGBA
 * colour to opaque white. */
int MJObj_InitMember_RGBA(void *obj) {
    MJObj *self = (MJObj *)obj;
    int ret = hsdJObj.parent.init(self);
    int i;

    if (ret != 0) {
        return ret;
    }
    for (i = 0; i < 4; i++) {
        self->rgba[i] = 0xff;
    }
    return 0;
}

void model_jobj_ClassInit() {
    hsdInitClassInfo(&g_mjobjClassInfo, &hsdJObj, "my class library", "model jobj", 0x54, 0x8C);
    g_mjobjClassInfo.parent.init = MJObj_InitMember_RGBA;
}

int MObj_InitMember(MObjView *self, void *desc) {
    int result = hsdMObj.load(self, desc);
    if (result != 0) {
        return result;
    }
    self->ext.owner = (unsigned int)g_mobjLoadOwner;
    return 0;
}

void MObj_ClassInit() {
    hsdInitClassInfo(&g_modelMObjClassInfo, &hsdMObj, "my class library", "model mobj", 0x54, 0x24);
    g_modelMObjClassInfo.load = MObj_InitMember;
}

/* The material's TEV setup, then one more stage that multiplies its colour
 * and alpha by the owning model's RGBA. */
void *MObj1_TEVStateInit(MObjView *self, void *tobjTop, void **list) {
    HSD_TExp *parent = (HSD_TExp *)g_modelMObjClassInfo.setupTev(self, tobjTop, list);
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

void MObj1_ClassInit() {
    hsdInitClassInfo(&g_mobj1ClassInfo, &g_modelMObjClassInfo, "my class library", "model mobj 1", 0x54,
                     0x24);
    g_mobj1ClassInfo.setupTev = MObj1_TEVStateInit;
}

/* Makes the model root and loads row's joint tree under it with its
 * joint, material and shape animations, its materials of the tinting class
 * above (owned by this model). */
extern "C" void clModelM_Construct(AnimRow *row, HSD_JObj **outModel, HSD_JObj **outJObj) {
    HSD_JObj *jobj;
    void *heap;
    char *model;
    char *saved;

    model = hsdNew(&g_mjobjClassInfo);
    heap = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(&g_mobj1ClassInfo);
    saved = g_mobjLoadOwner;
    g_mobjLoadOwner = model + 0x88;
    jobj = (HSD_JObj *)HSD_JObjLoadJoint(row->descriptor);
    HSD_JObjAddAnimAll(jobj, row->joint != 0 ? *row->joint : 0,
                row->material != 0 ? *row->material : 0,
                row->shape != 0 ? *row->shape : 0);
    HSD_JObjAddChild(model, jobj);
    HSD_MObjSetDefaultClass(heap);
    g_mobjLoadOwner = saved;
    *outJObj = jobj;
    *outModel = (HSD_JObj *)model;
}

/* Set an MJObj's RGBA colour from float channels (0.0 .. 1.0). */
extern "C" void MJObj_SetColorRGBA_Float(MJObj *self, float r, float g, float b, float a)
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
