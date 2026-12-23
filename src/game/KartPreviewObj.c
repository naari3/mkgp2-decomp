/* KartPreview_Draw: draws the preview kart, its driver model and the optional
 * attachment bound to a joint of the driver. */
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
/* The model classes are C++; declare them before the C parts use them. */
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#include "game/types/KartTireFX.h"
#include "game/types/KartPreview.h"
#pragma cplusplus reset


extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void Object_RenderJObjTree(void *obj, int mask);
extern void KartTireFX_ApplyAndRender(void *fx);
extern void Object_SetAnimBinding(void *obj, float (*mtx)[4], int flag);
extern void Object_DriveAnimMatrix(void *obj);

static inline void SetupJointMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (jobj != 0) {
        unsigned int flags;
        unsigned char dirty;
        if (jobj == 0) {
            __assert("jobj.h", 0x25D, "jobj");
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

void KartPreview_Draw(KartPreview *self)
{
    HSD_JObj *j;

    if (self->kart == 0 || self->body == 0) {
        return;
    }
    Object_RenderJObjTree(self->kart, 7);
    KartTireFX_ApplyAndRender(self->tireFx);
    Object_RenderJObjTree(self->body, 7);
    if (self->attach != 0 && (j = self->attachJoint) != 0) {
        SetupJointMatrix(j);
        Object_SetAnimBinding(self->attach, j->mtx, 0);
        Object_DriveAnimMatrix(self->attach);
        Object_RenderJObjTree(self->attach, 7);
    }
}

#pragma cplusplus on
#include "game/miyazakishare/DListUtil.h"
/*
 * 0x8012A71C..0x8012B394: challenge scene update.
 * Steers the preview driver toward the target lean, blends the driver /
 * lean / reaction animations, toggles the parts per mode, bobs two joints
 * and drives the attachment bound to a driver joint.
 */

#include "game/types/HSD_JObj.h"

#include "game/types/CharacterData.h"
#include "game/types/CharacterDataEntry.h"


extern "C" {
void *Archive_GetRootJObj(void *obj);
CharacterDataEntry *GetCharacterDataEntry(int id);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void JObj_Hide(void *obj, void *part, int flag);
void JObj_Show(void *obj, void *part, int flag);
void ObjectTree_BlendOrCopy_Timed(void *obj, void *a, void *b, float t, void *c);
void Object_DriveAnimAndSkin(void *obj, float frame, float rate, void *anim);
void Object_DriveAnimMatrix(void *obj);
float Object_GetAnimFrame(void *obj);
void Object_SetAnimBinding(void *obj, float (*mtx)[4], int flag);
void Object_StartAnim(void *obj, float a, float b, float c);
float Vec3_Magnitude(float *v);
void __assert(const char *file, int line, const char *expr);
void clNormal3D_Exec(void *obj);
extern float g_kartSteerStep;
}

static inline int HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;
    if (!jobj) {
        __assert("jobj.h", 0x25d, "jobj");
    }
    result = 0;
    if (!(jobj->flags & JOBJ_USER_DEFINED_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
        result = 1;
    }
    return result;
}

static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y)
{
    if (!jobj) {
        __assert("jobj.h", 0x3c6, "jobj");
    }
    jobj->translate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (jobj != 0 && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

extern "C" int KartPreview_Update(KartPreview *s, float target)
{
    float leanFrame;
    float end;
    float bob;
    int action;
    int t;

    if (s->kart == 0 || s->body == 0) {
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
    action = s->animNext;
    if (action == 0x2a || action == 0x2b) {
        Object_DriveAnimAndSkin(s->hand, s->frame, 0.0f, s->parts[action]);
        ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->hand), Archive_GetRootJObj(s->body), 0.0f, 0);
        if (s->animNext == 0x2a) {
            end = ((CharacterData *)GetCharacterDataEntry(s->characterId))->winAnimEnd;
        } else {
            end = ((CharacterData *)GetCharacterDataEntry(s->characterId))->placedAnimEnd;
        }
        if ((s->frame += s->speed) >= end) {
            s->frame = 0.0f;
        }
    } else if (action == 1) {
        Object_DriveAnimAndSkin(s->hand, leanFrame, 0.0f, s->parts[s->animBase]);
        Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[0]);
        ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->outBlend, Archive_GetRootJObj(s->body));
        if ((s->outBlend += s->outBlendStep) >= 1.0f) {
            s->animNext = 0;
        }
    } else if (action != 0) {
        if (action != -1 && s->frame < s->frameEnd) {
            Object_DriveAnimAndSkin(s->hand, s->frame, 0.0f, s->parts[action]);
            s->frame += s->speed;
            if (s->inBlend < 1.0f) {
                Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->animCur]);
                ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->inBlend, Archive_GetRootJObj(s->body));
                s->inBlend += s->inBlendStep;
            } else {
                clNormal3D_Exec(s->parts[s->animNext]);
                Object_DriveAnimAndSkin(s->effect, s->frame, 0.0f, s->parts[s->animNext]);
                ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->body), 0.0f, 0);
            }
        } else {
            Object_DriveAnimAndSkin(s->hand, leanFrame, 0.0f, s->parts[s->leanSet + s->animBase]);
            Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->animNext]);
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->outBlend, Archive_GetRootJObj(s->body));
            s->outBlend += s->outBlendStep;
            if (s->outBlend >= 1.0f) {
                s->animNext = 0;
            }
        }
    } else if (-0.26f < s->lean && s->lean < 0.26f) {
        s->leanSet = 5;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->hand, s->frame, 0.0f, s->parts[s->animBase + 5]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->animBase]);
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->leanBlend, Archive_GetRootJObj(s->body));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->hand), Archive_GetRootJObj(s->body), 0.0f, 0);
        }
    } else if (0.9f < s->lean) {
        s->leanSet = 10;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->hand, s->frame, 0.0f, s->parts[s->animBase + 10]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->animBase]);
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->leanBlend, Archive_GetRootJObj(s->body));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->hand), Archive_GetRootJObj(s->body), 0.0f, 0);
        }
    } else if (s->lean < -0.9f) {
        s->leanSet = 15;
        if ((s->frame += 1.0f) > 60.0f) {
            s->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(s->hand, s->frame, 0.0f, s->parts[s->animBase + 15]);
        if (s->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->animBase]);
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), s->leanBlend, Archive_GetRootJObj(s->body));
            if ((s->leanBlend += 0.1f) >= 1.0f) {
                s->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->hand), Archive_GetRootJObj(s->body), 0.0f, 0);
        }
    } else {
        Object_DriveAnimAndSkin(s->hand, leanFrame, 0.0f, s->parts[s->animBase]);
        if (s->leanBlend > 0.0f) {
            Object_DriveAnimAndSkin(s->effect, -1.0f, 0.0f, s->parts[s->leanSet + s->animBase]);
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->effect), Archive_GetRootJObj(s->hand), 1.0f - s->leanBlend, Archive_GetRootJObj(s->body));
            if ((s->leanBlend -= 0.1f) <= 0.0f) {
                s->leanBlend = 0.0f;
                s->leanSet = 0;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(s->body, Archive_GetRootJObj(s->hand), Archive_GetRootJObj(s->body), 0.0f, 0);
        }
    }

    Object_DriveAnimMatrix(s->body);
    if (s->pose == 2) {
        if (s->handGoo != 0) {
            JObj_Hide(s->body, s->handGoo, 0x10);
        }
        if (s->handPa != 0) {
            JObj_Hide(s->body, s->handPa, 0x10);
        }
        if (s->handFin != 0) {
            JObj_Show(s->body, s->handFin, 0x10);
        }
    } else if (s->pose == 1) {
        if (s->handGoo != 0) {
            JObj_Hide(s->body, s->handGoo, 0x10);
        }
        if (s->handPa != 0) {
            JObj_Show(s->body, s->handPa, 0x10);
        }
        if (s->handFin != 0) {
            JObj_Hide(s->body, s->handFin, 0x10);
        }
    } else {
        if (s->handGoo != 0) {
            JObj_Show(s->body, s->handGoo, 0x10);
        }
        if (s->handPa != 0) {
            JObj_Hide(s->body, s->handPa, 0x10);
        }
        if (s->handFin != 0) {
            JObj_Hide(s->body, s->handFin, 0x10);
        }
    }

    s->bobPhase += 98.67f;
    bob = 0.2f * (s->bobAmp * LUT_Sin12Bit(s->bobPhase));
    HSD_JObjSetTranslateY(s->engine, bob + s->engineY);
    bob = 0.08f * (s->bobAmp * LUT_Sin12Bit(s->bobPhase));
    HSD_JObjSetTranslateY(s->cartBody, bob + s->bodyY);

    if (s->attach != 0 && s->attachJoint != 0) {
        HSD_JObj *joint;

        clNormal3D_Exec(s->attach);
        if ((int)Object_GetAnimFrame(s->attach) % 30 == 0) {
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
            Object_StartAnim(s->attach, t, 1.0f, t + 30);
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

extern void Object_DtorWithGXSync(void *obj, int del);
extern void KartTireFX_Dtor(void *fx, int del);
#include "game/MemoryManager_Alloc.h"

KartPreview *KartPreview_dtor(KartPreview *self, short flag)
{
    int i;

    if (self != 0) {
        if (self->kart != 0) {
            Object_DtorWithGXSync(self->kart, 1);
        }
        if (self->tireFx != 0) {
            KartTireFX_Dtor(self->tireFx, 1);
        }
        if (self->body != 0) {
            Object_DtorWithGXSync(self->body, 1);
        }
        if (self->hand != 0) {
            Object_DtorWithGXSync(self->hand, 1);
        }
        if (self->effect != 0) {
            Object_DtorWithGXSync(self->effect, 1);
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
/*
 * 0x8012B48C..0x8012B924: challenge scene init.
 */

#include "game/types/KartTireFX.h"

#include "game/types/KartModelFiles.h"


extern "C" {
extern char *chara_mario_hand_fin_joint[];
extern char *chara_mario_hand_goo_joint[];
extern char *chara_mario_hand_pa_joint[];
extern char *chara_mario_r_hand_null_joint[];
extern char *mario_cart_body_joint[];
extern char *mario_cart_engine_joint[];
extern char *mario_cart_tire_fl_joint[];
extern char *mario_cart_tire_fr_joint[];
extern char *mario_cart_tire_rl_joint[];
extern char *mario_cart_tire_rr_joint[];
void __assert(const char *file, int line, const char *cond);
void KartPreview_Clear(KartPreview *s);
KartModelFiles *GetKartModelNameEntry(int id, int variant);
CharacterDataEntry *GetCharacterDataEntry(int id);
HSD_JObj *ResolveJointByName(clNormal3D *obj, const char *name);
void KartTireFX_SetVisibleAll4Wheels(KartTireFX *fx, int visible);
void clNormal3D_SetAnimLoop(clNormal3D *obj, float t, int anim, float a, float b, float c);
}

static inline bool JObjMtxIsDirty(HSD_JObj *jobj) {
    bool result;
    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    result = false;
    if (!(jobj->flags & JOBJ_USER_DEFINED_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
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
        __assert("jobj.h", 0x47C, "jobj");
    }
    JObjSetupMatrix(jobj);
    return jobj->mtx[1][3];
}

extern "C" KartPreview *KartPreview_ctor(KartPreview *s, int id, void *anim) {
    KartModelFiles *kart;
    CharacterDataEntry *chara;
    int i;

    KartPreview_Clear(s);
    s->characterId = id;
    if (s->characterId < 0 || s->characterId >= 13) {
        return s;
    }
    kart = GetKartModelNameEntry(s->characterId, -1);
    chara = GetCharacterDataEntry(s->characterId);
    s->kart = new clNormal3D(kart->full, 0);
    s->body = new clNormal3D(chara->body, 0);
    s->hand = new clNormal3D(chara->hand, 0);
    s->effect = new clNormal3D(chara->effect, 0);
    Object_SetAnimBinding(s->kart, (float (*)[4])anim, 0);
    Object_SetAnimBinding(s->body, (float (*)[4])anim, 0);
    Object_DriveAnimAndSkin(s->body, 0.0f, 1.0f, 0);
    for (i = 0; i < 0x31; i++) {
        if (chara->parts[i] != 0) {
            s->parts[i] = new clNormal3D(chara->parts[i], 0);
        } else {
            s->parts[i] = 0;
        }
    }
    Object_DriveAnimAndSkin(s->hand, 30.0f, 0.0f, s->parts[0]);
    ObjectTree_BlendOrCopy_Timed(s->body, (HSD_JObj *)Archive_GetRootJObj(s->hand), (HSD_JObj *)Archive_GetRootJObj(s->body), 0.0f, 0);
    s->tireFL = ResolveJointByName(s->kart, mario_cart_tire_fl_joint[s->characterId]);
    s->tireFR = ResolveJointByName(s->kart, mario_cart_tire_fr_joint[s->characterId]);
    s->tireRL = ResolveJointByName(s->kart, mario_cart_tire_rl_joint[s->characterId]);
    s->tireRR = ResolveJointByName(s->kart, mario_cart_tire_rr_joint[s->characterId]);
    s->engine = ResolveJointByName(s->kart, mario_cart_engine_joint[s->characterId]);
    s->cartBody = ResolveJointByName(s->kart, mario_cart_body_joint[s->characterId]);
    if (s->characterId != CHARA_MAMETCH) {
        s->handGoo = ResolveJointByName(s->body, chara_mario_hand_goo_joint[s->characterId]);
        s->handPa = ResolveJointByName(s->body, chara_mario_hand_pa_joint[s->characterId]);
        s->handFin = ResolveJointByName(s->body, chara_mario_hand_fin_joint[s->characterId]);
    }
    s->rHandNull = ResolveJointByName(s->body, chara_mario_r_hand_null_joint[s->characterId]);
    s->tireFx = new KartTireFX(id, 0, s->tireFL, s->tireFR, s->tireRL, s->tireRR);
    if (s->tireFx != 0) {
        KartTireFX_SetVisibleAll4Wheels(s->tireFx, 0);
    }
    if (s->characterId == CHARA_PEACH) {
        s->attachJoint = ResolveJointByName(s->body, "chara_peach_pony_null_joint");
        s->attach = new clNormal3D("pony.dat", 0);
        clNormal3D_SetAnimLoop(s->attach, 0.0f, 0, 1.0f, 0.0f, 30.0f);
    }
    s->engineY = JObjGetWorldY(s->engine);
    s->bodyY = JObjGetWorldY(s->cartBody);
    s->bobAmp = 1.0f;
    s->bobPhase = 0.0f;
    return s;
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* 0x8012B924..0x8012BDA4: kart preview animation requests. Each one picks
 * the next animation and its camera framing, and fails while another
 * request is still pending. */

extern float g_kartAnimFireballHitSpeed, g_kartAnimFireballHitBlendIn, g_kartAnimFireballHitBlendOut, g_kartAnimFireballHitWeight, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight, g_kartAnimKnockdownSpeed, g_kartAnimKnockdownBlendIn, g_kartAnimKnockdownBlendOut, g_kartAnimKnockdownWeight, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight;

static inline void KartPreview_SetAnim(KartPreview *self, int anim)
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

int KartPreview_AnimDropShell(KartPreview *self)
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
    self->speed = 1.0f;
    self->inBlendStep = 1.0f;
    self->outBlendStep = 0.1f;
    self->frameEnd = -1.0f;
    self->inBlend = 0.0f;
    self->outBlend = 0.0f;
    self->frame = 0.0f;
    self->animBase = 0;
    return 1;
}

int KartPreview_AnimThrowShell(KartPreview *self)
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
    self->speed = g_kartAnimUseItemSpeed;
    self->inBlendStep = g_kartAnimUseItemBlendIn;
    self->outBlendStep = g_kartAnimUseItemBlendOut;
    self->frameEnd = g_kartAnimUseItemWeight;
    self->inBlend = 0.0f;
    self->outBlend = 0.0f;
    self->frame = 0.0f;
    self->animBase = 0;
    return 1;
}

int KartPreview_AnimHoldShell(KartPreview *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    KartPreview_SetAnim(self, 1);
    self->speed = g_kartAnimHoldShellSpeed;
    self->inBlendStep = g_kartAnimHoldShellBlendIn;
    self->outBlendStep = g_kartAnimHoldShellBlendOut;
    self->frameEnd = g_kartAnimHoldShellWeight;
    self->inBlend = 0.0f;
    self->outBlend = 0.0f;
    self->frame = 0.0f;
    self->animBase = 1;
    self->pose = 1;
    return 1;
}

int KartPreview_AnimShellHit(KartPreview *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    if (self->animBase != 0) {
        return 0;
    }
    KartPreview_SetAnim(self, 0x25);
    self->speed = g_kartAnimKnockdownSpeed;
    self->inBlendStep = g_kartAnimKnockdownBlendIn;
    self->outBlendStep = g_kartAnimKnockdownBlendOut;
    self->frameEnd = g_kartAnimKnockdownWeight;
    self->inBlend = 0.0f;
    self->outBlend = 0.0f;
    self->frame = 0.0f;
    return 1;
}

int KartPreview_AnimJump(KartPreview *self)
{
    if (self->animNext != 0) {
        return 0;
    }
    if (self->animBase == 0) {
        KartPreview_SetAnim(self, 0x18);
        self->speed = g_kartAnimJumpSpeed;
        self->inBlendStep = g_kartAnimJumpBlendIn;
        self->outBlendStep = g_kartAnimJumpBlendOut;
        self->frameEnd = g_kartAnimJumpWeight;
        self->inBlend = 0.0f;
        self->outBlend = 0.0f;
        self->frame = 0.0f;
    } else if (self->animBase == 3) {
        KartPreview_SetAnim(self, 0x1A);
        self->speed = g_kartAnimJumpSpeed;
        self->inBlendStep = g_kartAnimJumpBlendIn;
        self->outBlendStep = g_kartAnimJumpBlendOut;
        self->frameEnd = g_kartAnimJumpWeight;
        self->inBlend = 0.0f;
        self->outBlend = 0.0f;
        self->frame = 0.0f;
    } else if (self->animBase == 4) {
        KartPreview_SetAnim(self, 0x1B);
        self->speed = g_kartAnimJumpSpeed;
        self->inBlendStep = g_kartAnimJumpBlendIn;
        self->outBlendStep = g_kartAnimJumpBlendOut;
        self->frameEnd = g_kartAnimJumpWeight;
        self->inBlend = 0.0f;
        self->outBlend = 0.0f;
        self->frame = 0.0f;
    } else {
        KartPreview_SetAnim(self, 0x19);
        self->speed = g_kartAnimJumpSpeed;
        self->inBlendStep = g_kartAnimJumpBlendIn;
        self->outBlendStep = g_kartAnimJumpBlendOut;
        self->frameEnd = g_kartAnimJumpWeight;
        self->inBlend = 0.0f;
        self->outBlend = 0.0f;
        self->frame = 0.0f;
    }
    return 1;
}

int KartPreview_AnimFireballHit(KartPreview *self)
{
    KartPreview_SetAnim(self, 0x14);
    self->speed = g_kartAnimFireballHitSpeed;
    self->inBlendStep = g_kartAnimFireballHitBlendIn;
    self->outBlendStep = g_kartAnimFireballHitBlendOut;
    self->frameEnd = g_kartAnimFireballHitWeight;
    self->inBlend = 0.0f;
    self->outBlend = 0.0f;
    self->frame = 0.0f;
    return 1;
}

/* KartPreview_StartPose: starts the kart preview's character pose animation. */

extern CharacterDataEntry *GetCharacterDataEntry(int id);

void KartPreview_StartPose(KartPreview *self)
{
    self->animNext = 0x2B;
    self->frame = 0.0f;
    self->speed = 1.0f;
    self->pose = GetCharacterDataEntry(self->characterId)->pose;
}

/* KartPreview_Clear: clears a kart preview before its models are loaded. */

void KartPreview_Clear(KartPreview *self)
{
    int i;

    self->kart = 0;
    self->tireFx = 0;
    self->body = 0;
    self->hand = 0;
    self->effect = 0;
    self->unkD8 = 0;
    self->vel[0] = 0.0f;
    self->vel[1] = 0.0f;
    self->vel[2] = 0.0f;
    for (i = 0; i < 49; i++) {
        self->parts[i] = 0;
    }
    self->characterId = -1;
    self->animNext = 0;
    self->animCur = self->animNext;
    self->animBase = 0;
    self->steer = 0.0f;
    self->lean = 0.0f;
    self->leanBlend = 1.0f;
    self->leanSet = 0;
    self->frame = 0.0f;
    self->speed = 0.0f;
    self->frameEnd = 0.0f;
    self->inBlend = 0.0f;
    self->inBlendStep = 0.0f;
    self->outBlend = 0.0f;
    self->outBlendStep = 0.0f;
    self->attach = 0;
    self->attachJoint = 0;
    self->tireFL = 0;
    self->tireFR = 0;
    self->tireRL = 0;
    self->tireRR = 0;
    self->pose = 0;
    self->handGoo = 0;
    self->handPa = 0;
    self->handFin = 0;
    self->rHandNull = 0;
}
