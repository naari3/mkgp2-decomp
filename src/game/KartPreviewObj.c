/* ---- KartPreview_Draw.c ---- */
/* KartPreview_Draw: draws the preview kart, its driver model and the optional
 * attachment bound to a joint of the driver. */
#include "game/types/HSD_JObj.h"

typedef struct KartPreviewDraw {
    void *kart;
    void *tires;
    void *driver;
    char pad0C[0x124 - 0xC];
    void *attach;
    HSD_JObj *attachJoint;
} KartPreviewDraw;

extern char lbl_806D70C8[7];
extern char lbl_806D70D0[5];
extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void Object_RenderJObjTree(void *obj, int mask);
extern void KartTireFX_ApplyAndRender(void *fx);
extern void Object_SetAnimBinding(void *obj, float (*mtx)[4], int flag);
extern void Object_DriveAnimMatrix(void *obj);

static inline void SetupJointMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert(lbl_806D70C8, 0x47C, lbl_806D70D0);
    }
    if (jobj != 0) {
        unsigned int flags;
        unsigned char dirty;
        if (jobj == 0) {
            __assert(lbl_806D70C8, 0x25D, lbl_806D70D0);
        }
        flags = jobj->flags;
        dirty = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            dirty = 1;
        }
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

void KartPreview_Draw(KartPreviewDraw *self)
{
    HSD_JObj *j;

    if (self->kart == 0 || self->driver == 0) {
        return;
    }
    Object_RenderJObjTree(self->kart, 7);
    KartTireFX_ApplyAndRender(self->tires);
    Object_RenderJObjTree(self->driver, 7);
    if (self->attach != 0 && (j = self->attachJoint) != 0) {
        SetupJointMatrix(j);
        Object_SetAnimBinding(self->attach, j->mtx, 0);
        Object_DriveAnimMatrix(self->attach);
        Object_RenderJObjTree(self->attach, 7);
    }
}

/* ---- KartPreviewObj.c ---- */
#pragma cplusplus on
/*
 * 0x8012A71C..0x8012B394: challenge scene update.
 * Steers the preview driver toward the target lean, blends the driver /
 * lean / reaction animations, toggles the parts per mode, bobs two joints
 * and drives the attachment bound to a driver joint.
 */

#include "game/types/HSD_JObj.h"

#include "game/types/CharacterData.h"
#include "game/types/CharacterDataEntry.h"

typedef struct ChallengeDriver {
    void *kart;         /* 0x000 */
    void *pad04;
    void *driver;       /* 0x008 */
    void *base;         /* 0x00C */
    void *over;         /* 0x010 */
    void *anim[50];     /* 0x014 */
    float vel[3];       /* 0x0DC */
    int charId;         /* 0x0E8 */
    int overAnim;       /* 0x0EC */
    int action;         /* 0x0F0 */
    int dir;            /* 0x0F4 */
    float steer;        /* 0x0F8 */
    float lean;         /* 0x0FC */
    float leanBlend;    /* 0x100 */
    int leanSet;        /* 0x104 */
    float frame;        /* 0x108 */
    float speed;        /* 0x10C */
    float frameEnd;     /* 0x110 */
    float inBlend;      /* 0x114 */
    float inBlendStep;  /* 0x118 */
    float outBlend;     /* 0x11C */
    float outBlendStep; /* 0x120 */
    void *attach;       /* 0x124 */
    HSD_JObj *attachJoint; /* 0x128 */
    HSD_JObj *bob0;     /* 0x12C */
    HSD_JObj *bob1;     /* 0x130 */
    float bobAmp;       /* 0x134 */
    float bobPhase;     /* 0x138 */
    float bobBase0;     /* 0x13C */
    float bobBase1;     /* 0x140 */
    unsigned char pad144[0x10];
    int partMode;       /* 0x154 */
    void *part0;        /* 0x158 */
    void *part1;        /* 0x15C */
    void *part2;        /* 0x160 */
} ChallengeDriver;

extern "C" {
void *Archive_GetRootJObj(void *obj);
CharacterDataEntry *GetCharacterDataEntry(int id);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void JObj_Hide(void *obj, void *part, int flag);
void JObj_Show(void *obj, void *part, int flag);
float LUT_Sin12Bit(float deg);
void ObjectTree_BlendOrCopy_Timed(void *obj, void *a, void *b, float t, void *c);
void Object_DriveAnimAndSkin(void *obj, float frame, float rate, void *anim);
void Object_DriveAnimMatrix(void *obj);
float Object_GetField8(void *obj);
void Object_SetAnimBinding(void *obj, float (*mtx)[4], int flag);
void Object_SetField8_10_14(void *obj, float a, float b, float c);
float Vec3_Magnitude(float *v);
void __assert(const char *file, int line, const char *expr);
void clNormal3D_Exec(void *obj);
extern float g_kartSteerStep;
extern char lbl_806D70C8[7];
extern char lbl_806D70D0[5];
}

static inline int HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;
    if (!jobj) {
        __assert(lbl_806D70C8, 0x25d, lbl_806D70D0);
    }
    result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y)
{
    if (!jobj) {
        __assert(lbl_806D70C8, 0x3c6, lbl_806D70D0);
    }
    jobj->translate.y = y;
    if (!(jobj->flags & 0x02000000)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert(lbl_806D70C8, 0x47C, lbl_806D70D0);
    }
    if (jobj != 0 && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

extern "C" int KartPreview_Update(ChallengeDriver *s, float target)
{
    float leanFrame;
    float end;
    float bob;
    int action;
    int t;

    if (s->kart == 0 || s->driver == 0) {
        return 0;
    }
    Object_DriveAnimMatrix(s->kart);

    if (s->steer > target) {
        if ((s->steer -= g_kartSteerStep) < target) {
            s->steer = target;
        }
    } else {
        if ((s->steer += g_kartSteerStep) > target) {
            s->steer = target;
        }
    }

    if (-0.26f < s->steer && s->steer < 0.26f) {
        if (s->lean < 0.0f) {
            if ((s->lean += 0.045f) > 0.0f) {
                s->lean = 0.0f;
            }
        } else if (s->lean > 0.0f) {
            if ((s->lean -= 0.045f) < 0.0f) {
                s->lean = 0.0f;
            }
        }
    } else if (s->steer < 0.0f) {
        if ((s->lean -= 0.045f) < -1.0f) {
            s->lean = -1.0f;
        }
    } else {
        if ((s->lean += 0.045f) > 1.0f) {
            s->lean = 1.0f;
        }
    }

    leanFrame = 30.0f * (2.0f - (1.0f + s->lean));
    action = s->action;
    if (action == 0x2a || action == 0x2b) {
        Object_DriveAnimAndSkin(s->base, s->frame, 0.0f, s->anim[action]);
        ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->base), Archive_GetRootJObj(s->driver), 0.0f, 0);
        if (s->action == 0x2a) {
            end = ((CharacterData *)GetCharacterDataEntry(s->charId))->anim1C;
        } else {
            end = ((CharacterData *)GetCharacterDataEntry(s->charId))->anim24;
        }
        if ((s->frame += s->speed) >= end) {
            s->frame = 0.0f;
        }
    } else if (action == 1) {
        Object_DriveAnimAndSkin(s->base, leanFrame, 0.0f, s->anim[s->dir]);
        Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[0]);
        ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->outBlend, Archive_GetRootJObj(s->driver));
        if ((s->outBlend += s->outBlendStep) >= 1.0f) {
            s->action = 0;
        }
    } else if (action != 0) {
        if (action != -1 && s->frame < s->frameEnd) {
            Object_DriveAnimAndSkin(s->base, s->frame, 0.0f, s->anim[action]);
            s->frame += s->speed;
            if (s->inBlend < 1.0f) {
                Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->overAnim]);
                ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->inBlend, Archive_GetRootJObj(s->driver));
                s->inBlend += s->inBlendStep;
            } else {
                clNormal3D_Exec(s->anim[s->action]);
                Object_DriveAnimAndSkin(s->over, s->frame, 0.0f, s->anim[s->action]);
                ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->driver), 0.0f, 0);
            }
        } else {
            Object_DriveAnimAndSkin(s->base, leanFrame, 0.0f, s->anim[s->leanSet + s->dir]);
            Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->action]);
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->outBlend, Archive_GetRootJObj(s->driver));
            s->outBlend += s->outBlendStep;
            if (s->outBlend >= 1.0f) {
                s->action = 0;
            }
        }
    } else if (-0.26f < s->lean && s->lean < 0.26f) {
        s->leanSet = 5;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->base, s->frame, 0.0f, s->anim[s->dir + 5]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->dir]);
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->leanBlend, Archive_GetRootJObj(s->driver));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->base), Archive_GetRootJObj(s->driver), 0.0f, 0);
        }
    } else if (0.9f < s->lean) {
        s->leanSet = 10;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->base, s->frame, 0.0f, s->anim[s->dir + 10]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->dir]);
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->leanBlend, Archive_GetRootJObj(s->driver));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->base), Archive_GetRootJObj(s->driver), 0.0f, 0);
        }
    } else if (s->lean < -0.9f) {
        s->leanSet = 15;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->base, s->frame, 0.0f, s->anim[s->dir + 15]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->dir]);
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), s->leanBlend, Archive_GetRootJObj(s->driver));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->base), Archive_GetRootJObj(s->driver), 0.0f, 0);
        }
    } else {
        Object_DriveAnimAndSkin(s->base, leanFrame, 0.0f, s->anim[s->dir]);
        if (s->leanBlend > 0.0f) {
            Object_DriveAnimAndSkin(s->over, -1.0f, 0.0f, s->anim[s->leanSet + s->dir]);
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->over), Archive_GetRootJObj(s->base), 1.0f - s->leanBlend, Archive_GetRootJObj(s->driver));
            if ((s->leanBlend -= 0.1f) <= 0.0f) {
                s->leanBlend = 0.0f;
                s->leanSet = 0;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->driver, Archive_GetRootJObj(s->base), Archive_GetRootJObj(s->driver), 0.0f, 0);
        }
    }

    Object_DriveAnimMatrix(s->driver);
    if (s->partMode == 2) {
        if (s->part0 != 0) {
            JObj_Hide(s->driver, s->part0, 0x10);
        }
        if (s->part1 != 0) {
            JObj_Hide(s->driver, s->part1, 0x10);
        }
        if (s->part2 != 0) {
            JObj_Show(s->driver, s->part2, 0x10);
        }
    } else if (s->partMode == 1) {
        if (s->part0 != 0) {
            JObj_Hide(s->driver, s->part0, 0x10);
        }
        if (s->part1 != 0) {
            JObj_Show(s->driver, s->part1, 0x10);
        }
        if (s->part2 != 0) {
            JObj_Hide(s->driver, s->part2, 0x10);
        }
    } else {
        if (s->part0 != 0) {
            JObj_Show(s->driver, s->part0, 0x10);
        }
        if (s->part1 != 0) {
            JObj_Hide(s->driver, s->part1, 0x10);
        }
        if (s->part2 != 0) {
            JObj_Hide(s->driver, s->part2, 0x10);
        }
    }

    s->bobPhase += 98.67f;
    bob = 0.2f * (s->bobAmp * LUT_Sin12Bit(s->bobPhase));
    HSD_JObjSetTranslateY(s->bob0, bob + s->bobBase0);
    bob = 0.08f * (s->bobAmp * LUT_Sin12Bit(s->bobPhase));
    HSD_JObjSetTranslateY(s->bob1, bob + s->bobBase1);

    if (s->attach != 0 && s->attachJoint != 0) {
        HSD_JObj *joint;

        clNormal3D_Exec(s->attach);
        if ((int)Object_GetField8(s->attach) % 30 == 0) {
            float mag;

            t = 0;
            mag = Vec3_Magnitude(s->vel);
            if (mag > 0.6f) {
                t = 90;
            } else if (mag > 0.4f) {
                t = 60;
            } else if (mag > 0.2f) {
                t = 30;
            }
            Object_SetField8_10_14(s->attach, t, 1.0f, t + 30);
        }
        joint = s->attachJoint;
        HSD_JObjSetupMatrix(joint);
        Object_SetAnimBinding(s->attach, joint->mtx, 0);
        clNormal3D_Exec(s->attach);
        Object_DriveAnimMatrix(s->attach);
    }
    return 1;
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* KartPreview_dtor: deleting destructor of the kart preview (kart, tires,
 * driver and the part models). */
#include "game/types/KartPreviewParts.h"

extern void Object_DtorWithGXSync(void *obj, int del);
extern void KartTireFX_Dtor(void *fx, int del);
extern void MemoryManager_TimedFree(void *p);

KartPreviewParts *KartPreview_dtor(KartPreviewParts *self, short flag)
{
    int i;

    if (self != 0) {
        if (self->kart != 0) {
            Object_DtorWithGXSync(self->kart, 1);
        }
        if (self->tires != 0) {
            KartTireFX_Dtor(self->tires, 1);
        }
        if (self->driver != 0) {
            Object_DtorWithGXSync(self->driver, 1);
        }
        if (self->extraA != 0) {
            Object_DtorWithGXSync(self->extraA, 1);
        }
        if (self->extraB != 0) {
            Object_DtorWithGXSync(self->extraB, 1);
        }
        for (i = 0; i < 49; i++) {
            Object_DtorWithGXSync(self->parts[i], 1);
        }
        if (self->attach != 0) {
            Object_DtorWithGXSync(self->attach, 1);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8012B48C..0x8012B924: challenge scene init.
 */

#include "game/types/KartTireFX.h"

#include "game/types/KartModelFiles.h"

struct ChallengeScene {
    clNormal3D *kart;
    KartTireFX *tireFx;
    clNormal3D *body;
    clNormal3D *hand;
    clNormal3D *effect;
    clNormal3D *parts[0x31];
    unsigned char padD8[0x10];
    int id;
    unsigned char padEC[0x38];
    clNormal3D *extra;
    HSD_JObj *extraJoint;
    HSD_JObj *engine;
    HSD_JObj *cartBody;
    float scale;
    float scale2;
    float engineY;
    float bodyY;
    HSD_JObj *tireFL;
    HSD_JObj *tireFR;
    HSD_JObj *tireRL;
    HSD_JObj *tireRR;
    unsigned char pad154[4];
    HSD_JObj *handGoo;
    HSD_JObj *handPa;
    HSD_JObj *handFin;
    HSD_JObj *rHandNull;
};

extern "C" {
extern char lbl_806D70C8[7];
extern char lbl_806D70D0[5];
extern const float lbl_806D70E0;
extern const float lbl_806D70EC;
extern const float lbl_806D70F0;
extern char *chara_mario_hand_fin_joint[];
extern char *chara_mario_hand_goo_joint[];
extern char *chara_mario_hand_pa_joint[];
extern char *chara_mario_r_hand_null_joint[];
extern char lbl_80356708[];
extern char lbl_80356724[];
extern char *mario_cart_body_joint[];
extern char *mario_cart_engine_joint[];
extern char *mario_cart_tire_fl_joint[];
extern char *mario_cart_tire_fr_joint[];
extern char *mario_cart_tire_rl_joint[];
extern char *mario_cart_tire_rr_joint[];
void __assert(const char *file, int line, const char *cond);
void KartPreview_Clear(KartPreviewParts *s);
KartModelFiles *GetKartModelNameEntry(int id, int variant);
CharacterDataEntry *GetCharacterDataEntry(int id);
HSD_JObj *ResolveJointByName(clNormal3D *obj, const char *name);
void KartTireFX_SetVisibleAll4Wheels(KartTireFX *fx, int visible);
void clNormal3D_SetScale(clNormal3D *obj, float t, int anim, float a, float b, float c);
}

static inline bool JObjMtxIsDirty(HSD_JObj *jobj) {
    bool result;
    if (jobj == 0) {
        __assert(lbl_806D70C8, 0x25D, lbl_806D70D0);
    }
    result = false;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = true;
    }
    return result;
}

static inline void JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        return;
    }
    if (JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline float JObjGetWorldY(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806D70C8, 0x47C, lbl_806D70D0);
    }
    JObjSetupMatrix(jobj);
    return jobj->mtx[1][3];
}

extern "C" ChallengeScene *KartPreview_ctor(ChallengeScene *s, int id, void *anim) {
    KartModelFiles *kart;
    CharacterDataEntry *chara;
    int i;

    KartPreview_Clear((KartPreviewParts *)s);
    s->id = id;
    if (s->id < 0 || s->id >= 13) {
        return s;
    }
    kart = GetKartModelNameEntry(s->id, -1);
    chara = GetCharacterDataEntry(s->id);
    s->kart = new clNormal3D(kart->full, 0);
    s->body = new clNormal3D(chara->body, 0);
    s->hand = new clNormal3D(chara->hand, 0);
    s->effect = new clNormal3D(chara->effect, 0);
    Object_SetAnimBinding(s->kart, (float (*)[4])anim, 0);
    Object_SetAnimBinding(s->body, (float (*)[4])anim, 0);
    Object_DriveAnimAndSkin(s->body, lbl_806D70E0, lbl_806D70EC, 0);
    for (i = 0; i < 0x31; i++) {
        if (chara->parts[i] != 0) {
            s->parts[i] = new clNormal3D(chara->parts[i], 0);
        } else {
            s->parts[i] = 0;
        }
    }
    Object_DriveAnimAndSkin(s->hand, lbl_806D70F0, lbl_806D70E0, s->parts[0]);
    ObjectTree_BlendOrCopy_Timed(s->body, (HSD_JObj *)Archive_GetRootJObj(s->hand), (HSD_JObj *)Archive_GetRootJObj(s->body), lbl_806D70E0, 0);
    s->tireFL = ResolveJointByName(s->kart, mario_cart_tire_fl_joint[s->id]);
    s->tireFR = ResolveJointByName(s->kart, mario_cart_tire_fr_joint[s->id]);
    s->tireRL = ResolveJointByName(s->kart, mario_cart_tire_rl_joint[s->id]);
    s->tireRR = ResolveJointByName(s->kart, mario_cart_tire_rr_joint[s->id]);
    s->engine = ResolveJointByName(s->kart, mario_cart_engine_joint[s->id]);
    s->cartBody = ResolveJointByName(s->kart, mario_cart_body_joint[s->id]);
    if (s->id != 12) {
        s->handGoo = ResolveJointByName(s->body, chara_mario_hand_goo_joint[s->id]);
        s->handPa = ResolveJointByName(s->body, chara_mario_hand_pa_joint[s->id]);
        s->handFin = ResolveJointByName(s->body, chara_mario_hand_fin_joint[s->id]);
    }
    s->rHandNull = ResolveJointByName(s->body, chara_mario_r_hand_null_joint[s->id]);
    s->tireFx = new KartTireFX(id, 0, s->tireFL, s->tireFR, s->tireRL, s->tireRR);
    if (s->tireFx != 0) {
        KartTireFX_SetVisibleAll4Wheels(s->tireFx, 0);
    }
    if (s->id == 3) {
        s->extraJoint = ResolveJointByName(s->body, lbl_80356708);
        s->extra = new clNormal3D(lbl_80356724, 0);
        clNormal3D_SetScale(s->extra, lbl_806D70E0, 0, lbl_806D70EC, lbl_806D70E0, lbl_806D70F0);
    }
    s->engineY = JObjGetWorldY(s->engine);
    s->bodyY = JObjGetWorldY(s->cartBody);
    s->scale = lbl_806D70EC;
    s->scale2 = lbl_806D70E0;
    return s;
}
#pragma pop
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* 0x8012B924..0x8012BDA4: kart preview animation requests. Each one picks
 * the next animation and its camera framing, and fails while another
 * request is still pending. */

extern float g_kartAnimFireballHitSpeed, g_kartAnimFireballHitBlendIn, g_kartAnimFireballHitBlendOut, g_kartAnimFireballHitWeight, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight, g_kartAnimKnockdownSpeed, g_kartAnimKnockdownBlendIn, g_kartAnimKnockdownBlendOut, g_kartAnimKnockdownWeight, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight;

static inline void KartPreview_SetAnim(KartPreviewParts *self, int anim)
{
    int cur = self->animNext;
    if (cur == 0) {
        self->animCur = cur + self->animBase;
    } else if (cur == -1) {
        self->animCur = cur + self->animBase;
    } else {
        self->animCur = cur;
    }
    self->animNext = anim;
}

int KartPreview_AnimDropShell(KartPreviewParts *self)
{
    int base = self->animBase;
    int cur;
    if (base == 0) {
        return 0;
    }
    cur = self->animNext;
    if (cur == 0) {
        self->animCur = cur + base;
    } else if (cur == -1) {
        self->animCur = cur + base;
    } else {
        self->animCur = cur;
    }
    self->animNext = -1;
    self->f10C = 1.0f;
    self->f118 = 1.0f;
    self->f120 = 0.1f;
    self->f110 = -1.0f;
    self->f114 = 0.0f;
    self->f11C = 0.0f;
    self->f108 = 0.0f;
    self->animBase = 0;
    return 1;
}

int KartPreview_AnimThrowShell(KartPreviewParts *self)
{
    int base = self->animBase;
    int cur;
    if (base == 0) {
        return 0;
    }
    cur = self->animNext;
    if (cur == 0) {
        self->animCur = cur + base;
    } else if (cur == -1) {
        self->animCur = cur + base;
    } else {
        self->animCur = cur;
    }
    self->animNext = 0x17;
    self->f10C = g_kartAnimUseItemSpeed;
    self->f118 = g_kartAnimUseItemBlendIn;
    self->f120 = g_kartAnimUseItemBlendOut;
    self->f110 = g_kartAnimUseItemWeight;
    self->f114 = 0.0f;
    self->f11C = 0.0f;
    self->f108 = 0.0f;
    self->animBase = 0;
    return 1;
}

int KartPreview_AnimHoldShell(KartPreviewParts *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    KartPreview_SetAnim(self, 1);
    self->f10C = g_kartAnimHoldShellSpeed;
    self->f118 = g_kartAnimHoldShellBlendIn;
    self->f120 = g_kartAnimHoldShellBlendOut;
    self->f110 = g_kartAnimHoldShellWeight;
    self->f114 = 0.0f;
    self->f11C = 0.0f;
    self->f108 = 0.0f;
    self->animBase = 1;
    self->f154 = 1;
    return 1;
}

int KartPreview_AnimShellHit(KartPreviewParts *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    if (self->animBase != 0) {
        return 0;
    }
    KartPreview_SetAnim(self, 0x25);
    self->f10C = g_kartAnimKnockdownSpeed;
    self->f118 = g_kartAnimKnockdownBlendIn;
    self->f120 = g_kartAnimKnockdownBlendOut;
    self->f110 = g_kartAnimKnockdownWeight;
    self->f114 = 0.0f;
    self->f11C = 0.0f;
    self->f108 = 0.0f;
    return 1;
}

int KartPreview_AnimJump(KartPreviewParts *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    if (self->animBase == 0) {
        KartPreview_SetAnim(self, 0x18);
        self->f10C = g_kartAnimJumpSpeed;
        self->f118 = g_kartAnimJumpBlendIn;
        self->f120 = g_kartAnimJumpBlendOut;
        self->f110 = g_kartAnimJumpWeight;
        self->f114 = 0.0f;
        self->f11C = 0.0f;
        self->f108 = 0.0f;
    } else if (self->animBase == 3) {
        KartPreview_SetAnim(self, 0x1A);
        self->f10C = g_kartAnimJumpSpeed;
        self->f118 = g_kartAnimJumpBlendIn;
        self->f120 = g_kartAnimJumpBlendOut;
        self->f110 = g_kartAnimJumpWeight;
        self->f114 = 0.0f;
        self->f11C = 0.0f;
        self->f108 = 0.0f;
    } else if (self->animBase == 4) {
        KartPreview_SetAnim(self, 0x1B);
        self->f10C = g_kartAnimJumpSpeed;
        self->f118 = g_kartAnimJumpBlendIn;
        self->f120 = g_kartAnimJumpBlendOut;
        self->f110 = g_kartAnimJumpWeight;
        self->f114 = 0.0f;
        self->f11C = 0.0f;
        self->f108 = 0.0f;
    } else {
        KartPreview_SetAnim(self, 0x19);
        self->f10C = g_kartAnimJumpSpeed;
        self->f118 = g_kartAnimJumpBlendIn;
        self->f120 = g_kartAnimJumpBlendOut;
        self->f110 = g_kartAnimJumpWeight;
        self->f114 = 0.0f;
        self->f11C = 0.0f;
        self->f108 = 0.0f;
    }
    return 1;
}

int KartPreview_AnimFireballHit(KartPreviewParts *self)
{
    KartPreview_SetAnim(self, 0x14);
    self->f10C = g_kartAnimFireballHitSpeed;
    self->f118 = g_kartAnimFireballHitBlendIn;
    self->f120 = g_kartAnimFireballHitBlendOut;
    self->f110 = g_kartAnimFireballHitWeight;
    self->f114 = 0.0f;
    self->f11C = 0.0f;
    self->f108 = 0.0f;
    return 1;
}

/* KartPreview_StartPose: starts the kart preview's character pose animation. */

extern CharacterDataEntry *GetCharacterDataEntry(int id);

void KartPreview_StartPose(KartPreviewParts *self)
{
    self->animNext = 0x2B;
    self->f108 = 0.0f;
    self->f10C = 1.0f;
    self->f154 = GetCharacterDataEntry(self->characterId)->pose;
}

/* KartPreview_Clear: clears a kart preview before its models are loaded. */

void KartPreview_Clear(KartPreviewParts *self)
{
    int i;

    self->kart = 0;
    self->tires = 0;
    self->driver = 0;
    self->extraA = 0;
    self->extraB = 0;
    self->fD8 = 0;
    self->fDC[0] = 0.0f;
    self->fDC[1] = 0.0f;
    self->fDC[2] = 0.0f;
    for (i = 0; i < 49; i++) {
        self->parts[i] = 0;
    }
    self->characterId = -1;
    self->animNext = 0;
    self->animCur = self->animNext;
    self->animBase = 0;
    self->fF8 = 0.0f;
    self->fFC = 0.0f;
    self->f100 = 1.0f;
    self->f104 = 0;
    self->f108 = 0.0f;
    self->f10C = 0.0f;
    self->f110 = 0.0f;
    self->f114 = 0.0f;
    self->f118 = 0.0f;
    self->f11C = 0.0f;
    self->f120 = 0.0f;
    self->attach = 0;
    self->attachJoint = 0;
    self->f144 = 0;
    self->f148 = 0;
    self->f14C = 0;
    self->f150 = 0;
    self->f154 = 0;
    self->f158 = 0;
    self->f15C = 0;
    self->f160 = 0;
    self->f164 = 0;
}
