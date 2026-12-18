/* model.c (the name is in its assert): this game's HSD subclasses for
 * models, 0x8003A154..0x8003A71C. MJObj is a JObj with an RGBA colour at
 * 0x88, the model MObj remembers the MJObj it was loaded for at 0x20, and
 * MObj1 multiplies that colour into the TEV stages. */
#include "game/types/MJObj.h"
#include "game/types/MObjView.h"
#include "game/types/MObjClassView.h"
#include "game/types/ModelDesc.h"

/* A JObj class info as far as this file uses it. */
typedef struct MJObjClassInfo {
    void (*info_init)(void);
    unsigned char pad04[0x28];
    int (*member_init)(MJObj *self);
    unsigned char pad30[0x24];
} MJObjClassInfo;

typedef struct Tev Tev;

extern MJObjClassInfo hsdJObj;
extern MObjClassView hsdMObj;
extern char *g_mobjLoadOwner;

extern int hsdObjIsDescendantOf(void *obj, void *info);
extern char *hsdNew(void *);
extern void hsdInitClassInfo(void *, void *, const char *, const char *, unsigned int, unsigned int);
extern void *HSD_MObjGetDefaultClass(void);
extern void HSD_MObjSetDefaultClass(void *);
extern void *HSD_JObjLoadJoint(void *);
extern void HSD_JObjAddAnimAll(void *jobj, void *anim, void *matAnim, void *shapeAnim);
extern void HSD_JObjAddChild(void *, void *);
extern Tev *HSD_TExpCnst(unsigned char *, int, int, void *);
extern Tev *HSD_TExpTev(void *);
extern void HSD_TExpOrder(Tev *, int, int);
extern void HSD_TExpColorOp(Tev *, int, int, int, int);
extern void HSD_TExpColorIn(Tev *, int, Tev *, int, int, int, Tev *, int, Tev *);
extern void HSD_TExpAlphaOp(Tev *, int, int, int, int);
extern void HSD_TExpAlphaIn(Tev *, int, Tev *, int, int, int, Tev *, int, Tev *);
extern void __assert(const char *file, int line, const char *cond);

void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a);
void *MObj1_TEVStateInit(MObjView *, void *, void **);
int MObj_InitMember(MObjView *, void *);
int MJObj_InitMember_RGBA(MJObj *self);
void model_jobj_ClassInit(void);
void MObj_ClassInit(void);
void MObj1_ClassInit(void);

/* The three classes, .data 0x803F57E0..0x803F58DC. Each record starts with
 * the function that fills it in on first use. */
MJObjClassInfo g_mjobjClassInfo = { model_jobj_ClassInit };
MObjClassView g_modelMObjClassInfo = { MObj_ClassInit };
MObjClassView g_mobj1ClassInfo = { MObj1_ClassInit };

#pragma exceptions on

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

#pragma push
#pragma use_lmw_stmw on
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
#pragma pop

void MObj1_ClassInit(void) {
    hsdInitClassInfo(&g_mobj1ClassInfo, &g_modelMObjClassInfo, "my class library", "model mobj 1", 0x54, 0x24);
    g_mobj1ClassInfo.setupTev = MObj1_TEVStateInit;
}

void *MObj1_TEVStateInit(MObjView *self, void *arg, void **list) {
    Tev *parent = g_modelMObjClassInfo.setupTev(self, arg, list);
    /* the word at 0x20 is the address of the owning MJObj's rgba */
    Tev *color = HSD_TExpCnst((unsigned char *)self->ext.owner, 1, 0, list);
    Tev *result;
    Tev *alpha = HSD_TExpCnst((unsigned char *)self->ext.owner + 3, 6, 0, list);
    result = HSD_TExpTev(list);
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

int MObj_InitMember(MObjView *self, void *arg) {
    int result = hsdMObj.load(self, arg);
    if (result != 0) return result;
    self->ext.owner = (unsigned int)g_mobjLoadOwner;
    return 0;
}

void model_jobj_ClassInit(void) {
    hsdInitClassInfo(&g_mjobjClassInfo, &hsdJObj, "my class library", "model jobj", 0x54, 0x8C);
    g_mjobjClassInfo.member_init = MJObj_InitMember_RGBA;
}

/* MJObj member init: run the parent class init, then default the RGBA
 * colour to opaque white. */
int MJObj_InitMember_RGBA(MJObj *self)
{
    int ret = hsdJObj.member_init(self);

    if (ret != 0) {
        return ret;
    }
    self->rgba[0] = 0xff;
    self->rgba[1] = 0xff;
    self->rgba[2] = 0xff;
    self->rgba[3] = 0xff;
    return 0;
}

#define CLAMP_U8(dst, v)      \
    if ((v) > 0xff) {         \
        (dst) = 0xff;         \
    } else if ((v) < 0) {     \
        (dst) = 0;            \
    } else {                  \
        (dst) = (v);          \
    }

/* Set an MJObj's RGBA colour, clamping each channel to 0..255. */
#pragma push
#pragma use_lmw_stmw on
#pragma readonly_strings on
void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a)
{
    if (!hsdObjIsDescendantOf(self, &g_mjobjClassInfo)) {
        __assert("model.c", 0x31, "hsdIsDerivedFrom(mjobj, &mJObj)");
    }
    CLAMP_U8(self->rgba[0], r);
    CLAMP_U8(self->rgba[1], g);
    CLAMP_U8(self->rgba[2], b);
    CLAMP_U8(self->rgba[3], a);
}
#pragma pop
