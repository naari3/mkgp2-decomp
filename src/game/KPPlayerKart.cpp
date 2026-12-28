/* KPPlayerKart::Draw: draws the kart, its driver model and the optional
 * attachment bound to a joint of the driver. */
#include "game/types/HSD_JObj.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/types/clNormal3D.h"
#include "game/types/KartTireFX.h"
#include "game/types/KPPlayerKart.h"
#include "sysdolphin/baselib/debug.h"
#include "game/clNormal3D.h"
#include "game/JObjInline.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/CharacterData.h"
#include "game/types/mtx_fns.h"
#include "game/KartJointData.h"
#include "game/types/KartModelFiles.h"
#include "game/types/KartAnimId.h"
extern "C" {
/* The model classes are C++; declare them before the C parts use them. */
} /* extern "C" */
/*
 * 0x8012A71C..0x8012B394: challenge scene update.
 * Steers the driver toward the target lean, blends the driver /
 * lean / reaction animations, toggles the parts per mode, bobs two joints
 * and drives the attachment bound to a driver joint.
 */

struct HSD_JObj;
struct HSD_JObj;
#ifdef __MWERKS__
extern "C" {
#endif

#include "game/types/operator_new.h"

#ifdef __MWERKS__
} /* extern "C" */
#endif
#ifdef __MWERKS__
extern "C" {
#endif

/* 0x8012B924..0x8012BDA4: player kart animation requests. Each one picks
 * the next animation and its camera framing, and fails while another
 * request is still pending. */

extern float g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn, g_kartAnimDamageBlendOut, g_kartAnimDamageWeight;
extern float g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight;
extern float g_kartAnimJoySpeed, g_kartAnimJoyBlendIn, g_kartAnimJoyBlendOut, g_kartAnimJoyWeight;
extern float g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight;
extern float g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight;
#ifdef __MWERKS__
} /* extern "C" */
#endif

/* KPPlayerKart::Clear: clears the player kart before its models are loaded. */
void KPPlayerKart::Clear() {
    int i;

    this->kart = 0;
    this->tireFx = 0;
    this->body = 0;
    this->hand = 0;
    this->effect = 0;
    this->unkD8 = 0;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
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

/* The result pose (KARTANIM_LOSES, looped to CharacterData::placedAnimEnd)
 * with the character's hand pose. */
void KPPlayerKart::StartPose() {
    this->animNext = KARTANIM_LOSES;
    this->frame = 0.0f;
    this->speed = 1.0f;
    this->pose = GetCharacterDataEntry(this->characterId)->pose;
}

inline void KPPlayerKart::SetAnim(int anim) {
    int cur = this->animNext;
    if (cur == 0) {
        this->animCur = cur + this->animBase;
    } else if (cur == -1) {
        this->animCur = cur + this->animBase;
    } else {
        this->animCur = cur;
    }
    this->animNext = anim;
}

int KPPlayerKart::AnimFireballHit() {
    SetAnim(KARTANIM_DAMAGE);
    this->speed = g_kartAnimDamageSpeed;
    this->inBlendStep = g_kartAnimDamageBlendIn;
    this->outBlendStep = g_kartAnimDamageBlendOut;
    this->frameEnd = g_kartAnimDamageWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    return 1;
}

/* The jump (clCGameKP, when the lane command detects a jump): the jump of
 * the current hand pose. Returns 0 while another request still plays. */
int KPPlayerKart::AnimJump() {
    if (this->animNext != 0) {
        return 0;
    }
    if (this->animBase == 0) {
        SetAnim(KARTANIM_JUMP);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else if (this->animBase == HOLDPOSE_FART) {
        SetAnim(KARTANIM_FART_JUMP);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else if (this->animBase == HOLDPOSE_PICK) {
        SetAnim(KARTANIM_PICK_JUMP);
        this->speed = g_kartAnimJumpSpeed;
        this->inBlendStep = g_kartAnimJumpBlendIn;
        this->outBlendStep = g_kartAnimJumpBlendOut;
        this->frameEnd = g_kartAnimJumpWeight;
        this->inBlend = 0.0f;
        this->outBlend = 0.0f;
        this->frame = 0.0f;
    } else {
        SetAnim(KARTANIM_ITEM_JUMP);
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

/* The cheer when the thrown shell hits a block (KARTANIM_JOY), only with
 * empty hands. */
int KPPlayerKart::AnimShellHit() {
    if (this->animNext != 0) {
        return 0;
    }
    if (this->animBase != 0) {
        return 0;
    }
    SetAnim(KARTANIM_JOY);
    this->speed = g_kartAnimJoySpeed;
    this->inBlendStep = g_kartAnimJoyBlendIn;
    this->outBlendStep = g_kartAnimJoyBlendOut;
    this->frameEnd = g_kartAnimJoyWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    return 1;
}

/* Takes the landed shell in an open hand (HOLDPOSE_PA). */
unsigned char KPPlayerKart::AnimHoldShell() {
    if (this->animNext != 0) {
        return 0;
    }
    SetAnim(KARTANIM_ITEM_HANDLE);
    this->speed = g_kartAnimHoldShellSpeed;
    this->inBlendStep = g_kartAnimHoldShellBlendIn;
    this->outBlendStep = g_kartAnimHoldShellBlendOut;
    this->frameEnd = g_kartAnimHoldShellWeight;
    this->inBlend = 0.0f;
    this->outBlend = 0.0f;
    this->frame = 0.0f;
    this->animBase = HOLDPOSE_PA;
    this->pose = 1;
    return 1;
}

/* Throws the held shell forward and empties the hands. Returns 0 with
 * nothing held. */
unsigned char KPPlayerKart::AnimThrowShell() {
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
    this->animNext = KARTANIM_ITEM_ATTACK;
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

/* Drops the held shell (time ran out): back to steering, empty hands. */
int KPPlayerKart::AnimDropShell() {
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

/* 0x8012B48C..0x8012B924: loads the kart, driver and animation models of
 * character id, binds them to follow and finds the tire, engine and hand
 * joints. Peach also gets her pony tail (pony.dat). */
KPPlayerKart::KPPlayerKart(int id, float (*follow)[4]) {
    KartModelFiles *files;
    CharacterData *chara;
    int i;

    Clear();
    characterId = id;
    if (characterId < 0 || characterId >= CHARA_COUNT) {
        return;
    }
    files = GetKartModelNameEntry(characterId, -1);
    chara = GetCharacterDataEntry(characterId);
    kart = new clNormal3D(files->full, 0);
    body = new clNormal3D(chara->driver_model, 0);
    hand = new clNormal3D(chara->bone_model, 0);
    effect = new clNormal3D(chara->bone_b_model, 0);
    kart->SetAnimBinding(follow, 0);
    body->SetAnimBinding(follow, 0);
    body->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (i = 0; i < 0x31; i++) {
        if (chara->anims[i] != 0) {
            parts[i] = new clNormal3D(chara->anims[i], 0);
        } else {
            parts[i] = 0;
        }
    }
    hand->DriveAnimAndSkin(30.0f, 0.0f, parts[0]);
    body->BlendOrCopyTimed(hand->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
    tireFL = kart->ResolveJointByName(mario_cart_tire_fl_joint[characterId]);
    tireFR = kart->ResolveJointByName(mario_cart_tire_fr_joint[characterId]);
    tireRL = kart->ResolveJointByName(mario_cart_tire_rl_joint[characterId]);
    tireRR = kart->ResolveJointByName(mario_cart_tire_rr_joint[characterId]);
    engine = kart->ResolveJointByName(mario_cart_engine_joint[characterId]);
    cartBody = kart->ResolveJointByName(mario_cart_body_joint[characterId]);
    if (characterId != CHARA_MAMETCH) {
        handGoo = body->ResolveJointByName(chara_mario_hand_goo_joint[characterId]);
        handPa = body->ResolveJointByName(chara_mario_hand_pa_joint[characterId]);
        handFin = body->ResolveJointByName(chara_mario_hand_fin_joint[characterId]);
    }
    rHandNull = body->ResolveJointByName(chara_mario_r_hand_null_joint[characterId]);
    tireFx = new KartTireFX(id, KART_NORMAL, tireFL, tireFR, tireRL, tireRR);
    if (tireFx != 0) {
        tireFx->SetStage(0);
    }
    if (characterId == CHARA_PEACH) {
        attachJoint = body->ResolveJointByName("chara_peach_pony_null_joint");
        attach = new clNormal3D("pony.dat", 0);
        attach->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
    }
    engineY = HSD_JObjGetMtxPtr(engine)[1][3];
    bodyY = HSD_JObjGetMtxPtr(cartBody)[1][3];
    bobAmp = 1.0f;
    bobPhase = 0.0f;
}

/* The destructor deletes the kart, the tires,
 * the driver and the part models. */
KPPlayerKart::~KPPlayerKart()
{
    int i;

    if (kart != 0) {
        delete kart;
    }
    if (tireFx != 0) {
        delete tireFx;
    }
    if (body != 0) {
        delete body;
    }
    if (hand != 0) {
        delete hand;
    }
    if (effect != 0) {
        delete effect;
    }
    for (i = 0; i < 49; i++) {
        delete parts[i];
    }
    if (attach != 0) {
        delete attach;
    }
}

/* Plays the steering pose set (KARTANIM_TAMB_CEN, _L or _R) for animBase,
 * blending into it while leanBlend is below 1. */
void KPPlayerKart::DriveLean(int set) {
    this->leanSet = set;
    if ((this->frame += 1.0f) > 60.0f) {
        this->frame = 0.0f;
    }
    this->hand->DriveAnimAndSkin(this->frame, 0.0f, this->parts[this->animBase + set]);
    if (this->leanBlend < 1.0f) {
        this->effect->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->animBase]);
        this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->hand->GetRootJObj(),
                                     this->leanBlend, this->body->GetRootJObj());
        if ((this->leanBlend += 0.1f) >= 1.0f) {
            this->leanBlend = 1.0f;
        }
    } else {
        this->body->BlendOrCopyTimed(this->hand->GetRootJObj(), this->body->GetRootJObj(), 0.0f, 0);
    }
}

/* Per frame: eases steer to target and lean after it, plays the current
 * request (the win / result pose loops, the others blend in and out of
 * the steering poses), shows the hand joint of pose, bobs the engine and
 * body joints and swings the attachment faster with a higher vel. */
int KPPlayerKart::Update(float target) {
    float leanFrame;
    float end;
    float bob;
    int action;
    int t;

    if (this->kart == 0 || this->body == 0) {
        return 0;
    }
    this->kart->DriveAnimMatrix();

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
    if (action == KARTANIM_WIN || action == KARTANIM_LOSES) {
        this->hand->DriveAnimAndSkin(this->frame, 0.0f, this->parts[action]);
        this->body->BlendOrCopyTimed(this->hand->GetRootJObj(), this->body->GetRootJObj(), 0.0f, 0);
        if (this->animNext == KARTANIM_WIN) {
            end = GetCharacterDataEntry(this->characterId)->winAnimEnd;
        } else {
            end = GetCharacterDataEntry(this->characterId)->placedAnimEnd;
        }
        if ((this->frame += this->speed) >= end) {
            this->frame = 0.0f;
        }
    } else if (action == KARTANIM_ITEM_HANDLE) {
        this->hand->DriveAnimAndSkin(leanFrame, 0.0f, this->parts[this->animBase]);
        this->effect->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[0]);
        this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->hand->GetRootJObj(), this->outBlend,
                                     this->body->GetRootJObj());
        if ((this->outBlend += this->outBlendStep) >= 1.0f) {
            this->animNext = 0;
        }
    } else if (action != 0) {
        if (action != -1 && this->frame < this->frameEnd) {
            this->hand->DriveAnimAndSkin(this->frame, 0.0f, this->parts[action]);
            this->frame += this->speed;
            if (this->inBlend < 1.0f) {
                this->effect->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->animCur]);
                this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->hand->GetRootJObj(),
                                             this->inBlend, this->body->GetRootJObj());
                this->inBlend += this->inBlendStep;
            } else {
                this->parts[this->animNext]->Exec();
                this->effect->DriveAnimAndSkin(this->frame, 0.0f, this->parts[this->animNext]);
                this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->body->GetRootJObj(), 0.0f, 0);
            }
        } else {
            this->hand->DriveAnimAndSkin(leanFrame, 0.0f, this->parts[this->leanSet + this->animBase]);
            this->effect->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->animNext]);
            this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->hand->GetRootJObj(),
                                         this->outBlend, this->body->GetRootJObj());
            this->outBlend += this->outBlendStep;
            if (this->outBlend >= 1.0f) {
                this->animNext = 0;
            }
        }
    } else if (-0.26f < this->lean && this->lean < 0.26f) {
        DriveLean(KARTANIM_TAMB_CEN);
    } else if (0.9f < this->lean) {
        DriveLean(KARTANIM_TAMB_L);
    } else if (this->lean < -0.9f) {
        DriveLean(KARTANIM_TAMB_R);
    } else {
        this->hand->DriveAnimAndSkin(leanFrame, 0.0f, this->parts[this->animBase]);
        if (this->leanBlend > 0.0f) {
            this->effect->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->leanSet + this->animBase]);
            this->body->BlendOrCopyTimed(this->effect->GetRootJObj(), this->hand->GetRootJObj(),
                                         1.0f - this->leanBlend, this->body->GetRootJObj());
            if ((this->leanBlend -= 0.1f) <= 0.0f) {
                this->leanBlend = 0.0f;
                this->leanSet = 0;
            }
        } else {
            this->body->BlendOrCopyTimed(this->hand->GetRootJObj(), this->body->GetRootJObj(), 0.0f, 0);
        }
    }

    this->body->DriveAnimMatrix();
    if (this->pose == 2) {
        if (this->handGoo != 0) {
            this->body->HideJObj(this->handGoo, JOBJ_HIDDEN);
        }
        if (this->handPa != 0) {
            this->body->HideJObj(this->handPa, JOBJ_HIDDEN);
        }
        if (this->handFin != 0) {
            this->body->ShowJObj(this->handFin, JOBJ_HIDDEN);
        }
    } else if (this->pose == 1) {
        if (this->handGoo != 0) {
            this->body->HideJObj(this->handGoo, JOBJ_HIDDEN);
        }
        if (this->handPa != 0) {
            this->body->ShowJObj(this->handPa, JOBJ_HIDDEN);
        }
        if (this->handFin != 0) {
            this->body->HideJObj(this->handFin, JOBJ_HIDDEN);
        }
    } else {
        if (this->handGoo != 0) {
            this->body->ShowJObj(this->handGoo, JOBJ_HIDDEN);
        }
        if (this->handPa != 0) {
            this->body->HideJObj(this->handPa, JOBJ_HIDDEN);
        }
        if (this->handFin != 0) {
            this->body->HideJObj(this->handFin, JOBJ_HIDDEN);
        }
    }

    this->bobPhase += 98.67f;
    bob = 0.2f * (this->bobAmp * LUT_Sin12Bit(this->bobPhase));
    HSD_JObjSetTranslateY(this->engine, bob + this->engineY);
    bob = 0.08f * (this->bobAmp * LUT_Sin12Bit(this->bobPhase));
    HSD_JObjSetTranslateY(this->cartBody, bob + this->bodyY);

    if (this->attach != 0 && this->attachJoint != 0) {
        HSD_JObj *joint;

        this->attach->Exec();
        if ((int)this->attach->GetAnimFrame() % 30 == 0) {
            float mag;

            t = 0;
            mag = PSVECMag(&this->vel);
            if (mag > 0.6f) {
                t = 90;
            } else if (mag > 0.4f) {
                t = 60;
            } else if (mag > 0.2f) {
                t = 30;
            }
            this->attach->StartAnim(t, 1.0f, t + 30);
        }
        joint = this->attachJoint;
        HSD_JObjSetupMatrix(joint);
        this->attach->SetAnimBinding(joint->mtx, 0);
        this->attach->Exec();
        this->attach->DriveAnimMatrix();
    }
    return 1;
}

/* Draws the kart, its tires, the driver and the attachment. */
void KPPlayerKart::Draw() {
    HSD_JObj *j;

    if (this->kart == 0 || this->body == 0) {
        return;
    }
    this->kart->RenderJObjTree(7);
    this->tireFx->ApplyAndRender();
    this->body->RenderJObjTree(7);
    if (this->attach != 0 && (j = this->attachJoint) != 0) {
        HSD_JObjSetupMatrix(j);
        this->attach->SetAnimBinding(j->mtx, 0);
        this->attach->DriveAnimMatrix();
        this->attach->RenderJObjTree(7);
    }
}
