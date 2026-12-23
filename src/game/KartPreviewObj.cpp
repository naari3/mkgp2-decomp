/* KartPreview::Draw: draws the preview kart, its driver model and the optional
 * attachment bound to a joint of the driver. */
extern "C" {
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
/* The model classes are C++; declare them before the C parts use them. */
} /* extern "C" */
#include "game/types/clNormal3D.h"
#include "game/types/KartTireFX.h"
#include "game/types/KartPreview.h"
extern "C" {


extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void Object_RenderJObjTree(void *obj, int mask);
extern void KartTireFX_ApplyAndRender(void *fx);
extern void Object_SetAnimBinding(void *obj, float (*mtx)[4], int flag);
extern void Object_DriveAnimMatrix(void *obj);

#include "game/JObjInline.h"
void KartPreview::Draw() {
    HSD_JObj *j;

    if (this->kart == 0 || this->body == 0) {
        return;
    }
    Object_RenderJObjTree(this->kart, 7);
    KartTireFX_ApplyAndRender(this->tireFx);
    Object_RenderJObjTree(this->body, 7);
    if (this->attach != 0 && (j = this->attachJoint) != 0) {
        HSD_JObjSetupMatrix(j);
        Object_SetAnimBinding(this->attach, j->mtx, 0);
        Object_DriveAnimMatrix(this->attach);
        Object_RenderJObjTree(this->attach, 7);
    }
}

} /* extern "C" */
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

int KartPreview::Update(float target) {
    float leanFrame;
    float end;
    float bob;
    int action;
    int t;

    if (this->kart == 0 || this->body == 0) {
        return 0;
    }
    Object_DriveAnimMatrix(this->kart);

    if (this->steer > target) {
        if ((this->steer -= g_kartSteerStep) < target) {
            this->steer = target;
        }
    } else {
        if ((this->steer += g_kartSteerStep) > target) {
            this->steer = target;
        }
    }

    if (-0.26f < this->steer && this->steer < 0.26f) {
        if (this->lean < 0.0f) {
            if ((this->lean += 0.045f) > 0.0f) {
                this->lean = 0.0f;
            }
        } else if (this->lean > 0.0f) {
            if ((this->lean -= 0.045f) < 0.0f) {
                this->lean = 0.0f;
            }
        }
    } else if (this->steer < 0.0f) {
        if ((this->lean -= 0.045f) < -1.0f) {
            this->lean = -1.0f;
        }
    } else {
        if ((this->lean += 0.045f) > 1.0f) {
            this->lean = 1.0f;
        }
    }

    leanFrame = 30.0f * (2.0f - (1.0f + this->lean));
    action = this->animNext;
    if (action == 0x2a || action == 0x2b) {
        Object_DriveAnimAndSkin(this->hand, this->frame, 0.0f, this->parts[action]);
        ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->hand), Archive_GetRootJObj(this->body), 0.0f, 0);
        if (this->animNext == 0x2a) {
            end = ((CharacterData *)GetCharacterDataEntry(this->characterId))->winAnimEnd;
        } else {
            end = ((CharacterData *)GetCharacterDataEntry(this->characterId))->placedAnimEnd;
        }
        if ((this->frame += this->speed) >= end) {
            this->frame = 0.0f;
        }
    } else if (action == 1) {
        Object_DriveAnimAndSkin(this->hand, leanFrame, 0.0f, this->parts[this->animBase]);
        Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[0]);
        ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->outBlend, Archive_GetRootJObj(this->body));
        if ((this->outBlend += this->outBlendStep) >= 1.0f) {
            this->animNext = 0;
        }
    } else if (action != 0) {
        if (action != -1 && this->frame < this->frameEnd) {
            Object_DriveAnimAndSkin(this->hand, this->frame, 0.0f, this->parts[action]);
            this->frame += this->speed;
            if (this->inBlend < 1.0f) {
                Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->animCur]);
                ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->inBlend, Archive_GetRootJObj(this->body));
                this->inBlend += this->inBlendStep;
            } else {
                clNormal3D_Exec(this->parts[this->animNext]);
                Object_DriveAnimAndSkin(this->effect, this->frame, 0.0f, this->parts[this->animNext]);
                ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->body), 0.0f, 0);
            }
        } else {
            Object_DriveAnimAndSkin(this->hand, leanFrame, 0.0f, this->parts[this->leanSet + this->animBase]);
            Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->animNext]);
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->outBlend, Archive_GetRootJObj(this->body));
            this->outBlend += this->outBlendStep;
            if (this->outBlend >= 1.0f) {
                this->animNext = 0;
            }
        }
    } else if (-0.26f < this->lean && this->lean < 0.26f) {
        this->leanSet = 5;
        if ((this->frame += 1.0f) > 60.0f) {
            this->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(this->hand, this->frame, 0.0f, this->parts[this->animBase + 5]);
        if (this->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->animBase]);
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->leanBlend, Archive_GetRootJObj(this->body));
            if ((this->leanBlend += 0.1f) >= 1.0f) {
                this->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->hand), Archive_GetRootJObj(this->body), 0.0f, 0);
        }
    } else if (0.9f < this->lean) {
        this->leanSet = 10;
        if ((this->frame += 1.0f) > 60.0f) {
            this->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(this->hand, this->frame, 0.0f, this->parts[this->animBase + 10]);
        if (this->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->animBase]);
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->leanBlend, Archive_GetRootJObj(this->body));
            if ((this->leanBlend += 0.1f) >= 1.0f) {
                this->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->hand), Archive_GetRootJObj(this->body), 0.0f, 0);
        }
    } else if (this->lean < -0.9f) {
        this->leanSet = 15;
        if ((this->frame += 1.0f) > 60.0f) {
            this->frame = 0.0f;
        }
        Object_DriveAnimAndSkin(this->hand, this->frame, 0.0f, this->parts[this->animBase + 15]);
        if (this->leanBlend < 1.0f) {
            Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->animBase]);
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), this->leanBlend, Archive_GetRootJObj(this->body));
            if ((this->leanBlend += 0.1f) >= 1.0f) {
                this->leanBlend = 1.0f;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->hand), Archive_GetRootJObj(this->body), 0.0f, 0);
        }
    } else {
        Object_DriveAnimAndSkin(this->hand, leanFrame, 0.0f, this->parts[this->animBase]);
        if (this->leanBlend > 0.0f) {
            Object_DriveAnimAndSkin(this->effect, -1.0f, 0.0f, this->parts[this->leanSet + this->animBase]);
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->effect), Archive_GetRootJObj(this->hand), 1.0f - this->leanBlend, Archive_GetRootJObj(this->body));
            if ((this->leanBlend -= 0.1f) <= 0.0f) {
                this->leanBlend = 0.0f;
                this->leanSet = 0;
            }
        } else {
            ObjectTree_BlendOrCopy_Timed(this->body, Archive_GetRootJObj(this->hand), Archive_GetRootJObj(this->body), 0.0f, 0);
        }
    }

    Object_DriveAnimMatrix(this->body);
    if (this->pose == 2) {
        if (this->handGoo != 0) {
            JObj_Hide(this->body, this->handGoo, 0x10);
        }
        if (this->handPa != 0) {
            JObj_Hide(this->body, this->handPa, 0x10);
        }
        if (this->handFin != 0) {
            JObj_Show(this->body, this->handFin, 0x10);
        }
    } else if (this->pose == 1) {
        if (this->handGoo != 0) {
            JObj_Hide(this->body, this->handGoo, 0x10);
        }
        if (this->handPa != 0) {
            JObj_Show(this->body, this->handPa, 0x10);
        }
        if (this->handFin != 0) {
            JObj_Hide(this->body, this->handFin, 0x10);
        }
    } else {
        if (this->handGoo != 0) {
            JObj_Show(this->body, this->handGoo, 0x10);
        }
        if (this->handPa != 0) {
            JObj_Hide(this->body, this->handPa, 0x10);
        }
        if (this->handFin != 0) {
            JObj_Hide(this->body, this->handFin, 0x10);
        }
    }

    this->bobPhase += 98.67f;
    bob = 0.2f * (this->bobAmp * LUT_Sin12Bit(this->bobPhase));
    HSD_JObjSetTranslateY(this->engine, bob + this->engineY);
    bob = 0.08f * (this->bobAmp * LUT_Sin12Bit(this->bobPhase));
    HSD_JObjSetTranslateY(this->cartBody, bob + this->bodyY);

    if (this->attach != 0 && this->attachJoint != 0) {
        HSD_JObj *joint;

        clNormal3D_Exec(this->attach);
        if ((int)Object_GetAnimFrame(this->attach) % 30 == 0) {
            float mag;

            t = 0;
            mag = Vec3_Magnitude(this->vel);
            if (mag > 0.6f) {
                t = 90;
            } else if (mag > 0.4f) {
                t = 60;
            } else if (mag > 0.2f) {
                t = 30;
            }
            Object_StartAnim(this->attach, t, 1.0f, t + 30);
        }
        joint = this->attachJoint;
        HSD_JObjSetupMatrix(joint);
        Object_SetAnimBinding(this->attach, joint->mtx, 0);
        clNormal3D_Exec(this->attach);
        Object_DriveAnimMatrix(this->attach);
    }
    return 1;
}
#ifdef __MWERKS__
extern "C" {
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

} /* extern "C" */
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
KartModelFiles *GetKartModelNameEntry(int id, int variant);
CharacterDataEntry *GetCharacterDataEntry(int id);
HSD_JObj *ResolveJointByName(clNormal3D *obj, const char *name);
void KartTireFX_SetVisibleAll4Wheels(KartTireFX *fx, int visible);
void clNormal3D_SetAnimLoop(clNormal3D *obj, float t, int anim, float a, float b, float c);
}

static inline void JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        return;
    }
    if (HSD_JObjMtxIsDirty(jobj)) {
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

    s->Clear();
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
extern "C" {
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
int KartPreview::AnimDropShell() {
    int base = this->animBase;
    int cur;
    if (base == 0) {
        return 0;
    }
    cur = this->animNext;
    if (cur == 0) {
        this->animCur = cur + base;
    } else if (cur == -1) {
        this->animCur = cur + base;
    } else {
        this->animCur = cur;
    }
    this->animNext = -1;
    this->speed = 1.0f;
    this->inBlendStep = 1.0f;
    this->outBlendStep = 0.1f;
    this->frameEnd = -1.0f;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    this->animBase = 0;
    return 1;
}
unsigned char KartPreview::AnimThrowShell() {
    int base = this->animBase;
    int cur;
    if (base == 0) {
        return 0;
    }
    cur = this->animNext;
    if (cur == 0) {
        this->animCur = cur + base;
    } else if (cur == -1) {
        this->animCur = cur + base;
    } else {
        this->animCur = cur;
    }
    this->animNext = 0x17;
    this->speed = g_kartAnimUseItemSpeed;
    this->inBlendStep = g_kartAnimUseItemBlendIn;
    this->outBlendStep = g_kartAnimUseItemBlendOut;
    this->frameEnd = g_kartAnimUseItemWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    this->animBase = 0;
    return 1;
}
unsigned char KartPreview::AnimHoldShell() {
    if (this->animNext != 0) {
        return 0;
    }
    KartPreview_SetAnim(this, 1);
    this->speed = g_kartAnimHoldShellSpeed;
    this->inBlendStep = g_kartAnimHoldShellBlendIn;
    this->outBlendStep = g_kartAnimHoldShellBlendOut;
    this->frameEnd = g_kartAnimHoldShellWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    this->animBase = 1;
    this->pose = 1;
    return 1;
}
int KartPreview::AnimShellHit() {
    if (this->animNext != 0) {
        return 0;
    }
    if (this->animBase != 0) {
        return 0;
    }
    KartPreview_SetAnim(this, 0x25);
    this->speed = g_kartAnimKnockdownSpeed;
    this->inBlendStep = g_kartAnimKnockdownBlendIn;
    this->outBlendStep = g_kartAnimKnockdownBlendOut;
    this->frameEnd = g_kartAnimKnockdownWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    return 1;
}
int KartPreview::AnimJump() {
    if (this->animNext != 0) {
        return 0;
    }
    if (this->animBase == 0) {
        KartPreview_SetAnim(this, 0x18);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else if (this->animBase == 3) {
        KartPreview_SetAnim(this, 0x1A);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else if (this->animBase == 4) {
        KartPreview_SetAnim(this, 0x1B);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else {
        KartPreview_SetAnim(this, 0x19);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    }
    return 1;
}
int KartPreview::AnimFireballHit() {
    KartPreview_SetAnim(this, 0x14);
    this->speed = g_kartAnimFireballHitSpeed;
    this->inBlendStep = g_kartAnimFireballHitBlendIn;
    this->outBlendStep = g_kartAnimFireballHitBlendOut;
    this->frameEnd = g_kartAnimFireballHitWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    return 1;
}

/* KartPreview::StartPose: starts the kart preview's character pose animation. */

extern CharacterDataEntry *GetCharacterDataEntry(int id);
void KartPreview::StartPose() {
    this->animNext = 0x2B;
    this->frame = 0.0f;
    this->speed = 1.0f;
    this->pose = GetCharacterDataEntry(this->characterId)->pose;
}

/* KartPreview::Clear: clears a kart preview before its models are loaded. */
void KartPreview::Clear() {
    int i;

    this->kart = 0;
    this->tireFx = 0;
    this->body = 0;
    this->hand = 0;
    this->effect = 0;
    this->unkD8 = 0;
    this->vel[0] = 0.0f;
    this->vel[1] = 0.0f;
    this->vel[2] = 0.0f;
    for (i = 0; i < 49; i++) {
        this->parts[i] = 0;
    }
    this->characterId = -1;
    this->animNext = 0;
    this->animCur = this->animNext;
    this->animBase = 0;
    this->steer = 0.0f;
    this->lean = 0.0f;
    this->leanBlend = 1.0f;
    this->leanSet = 0;
    this->frame = 0.0f;
    this->speed = 0.0f;
    this->frameEnd = 0.0f;
    this->inBlend = 0.0f;
    this->inBlendStep = 0.0f;
    this->outBlend = 0.0f;
    this->outBlendStep = 0.0f;
    this->attach = 0;
    this->attachJoint = 0;
    this->tireFL = 0;
    this->tireFR = 0;
    this->tireRL = 0;
    this->tireRR = 0;
    this->pose = 0;
    this->handGoo = 0;
    this->handPa = 0;
    this->handFin = 0;
    this->rHandNull = 0;
}
} /* extern "C" */
