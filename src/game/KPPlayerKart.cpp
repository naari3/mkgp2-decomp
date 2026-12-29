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
#include "game/types/operator_new.h"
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
#ifdef __MWERKS__
extern "C" {
#endif

/* 0x8012B924..0x8012BDA4: player kart animation requests. Each one picks
 * the next animation and its camera framing, and fails while another
 * request is still pending. */

#ifdef __MWERKS__
} /* extern "C" */
#endif

/* KPPlayerKart::Clear: clears the player kart before its models are loaded. */
void KPPlayerKart::Clear() {
    kart = 0;
    tireFx = 0;
    body = 0;
    hand = 0;
    effect = 0;
    unkD8 = 0;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    for (int i = 0; i < 49; i++) {
        parts[i] = 0;
    }
    characterId = -1;
    animNext = 0;
    animCur = animNext;
    animBase = 0;
    steer = 0.0f;
    lean = 0.0f;
    leanBlend = 1.0f;
    leanSet = 0;
    frame = 0.0f;
    speed = 0.0f;
    frameEnd = 0.0f;
    inBlend = 0.0f;
    inBlendStep = 0.0f;
    outBlend = 0.0f;
    outBlendStep = 0.0f;
    attach = 0;
    attachJoint = 0;
    tireFL = 0;
    tireFR = 0;
    tireRL = 0;
    tireRR = 0;
    pose = 0;
    handGoo = 0;
    handPa = 0;
    handFin = 0;
    rHandNull = 0;
}

/* The result pose (KARTANIM_LOSES, looped to CharacterData::placedAnimEnd)
 * with the character's hand pose. */
void KPPlayerKart::StartPose() {
    animNext = KARTANIM_LOSES;
    frame = 0.0f;
    speed = 1.0f;
    pose = GetCharacterDataEntry(characterId)->pose;
}

inline void KPPlayerKart::SetAnim(int anim) {
    int cur = animNext;
    if (cur == 0) {
        animCur = cur + animBase;
    } else if (cur == -1) {
        animCur = cur + animBase;
    } else {
        animCur = cur;
    }
    animNext = anim;
}

/* Start an animation at its first frame, blended in and out by the steps. */
inline void KPPlayerKart::StartAnim(int anim, const float &speed, const float &inStep, const float &outStep, const float &end) {
    SetAnim(anim);
    this->speed = speed;
    inBlendStep = inStep;
    outBlendStep = outStep;
    frameEnd = end;
    inBlend = 0.0f;
    outBlend = 0.0f;
    frame = 0.0f;
}

int KPPlayerKart::AnimFireballHit() {
    StartAnim(KARTANIM_DAMAGE, g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn, g_kartAnimDamageBlendOut, g_kartAnimDamageWeight);
    return 1;
}

/* The jump (clCGameKP, when the lane command detects a jump): the jump of
 * the current hand pose. Returns 0 while another request still plays. */
int KPPlayerKart::AnimJump() {
    if (animNext != 0) {
        return 0;
    }
    if (animBase == 0) {
        StartAnim(KARTANIM_JUMP, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (animBase == HOLDPOSE_FART) {
        StartAnim(KARTANIM_FART_JUMP, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (animBase == HOLDPOSE_PICK) {
        StartAnim(KARTANIM_PICK_JUMP, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else {
        StartAnim(KARTANIM_ITEM_JUMP, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    }
    return 1;
}

/* The cheer when the thrown shell hits a block (KARTANIM_JOY), only with
 * empty hands. */
int KPPlayerKart::AnimShellHit() {
    if (animNext != 0) {
        return 0;
    }
    if (animBase != 0) {
        return 0;
    }
    StartAnim(KARTANIM_JOY, g_kartAnimJoySpeed, g_kartAnimJoyBlendIn, g_kartAnimJoyBlendOut, g_kartAnimJoyWeight);
    return 1;
}

/* Takes the landed shell in an open hand (HOLDPOSE_PA). */
unsigned char KPPlayerKart::AnimHoldShell() {
    if (animNext != 0) {
        return 0;
    }
    StartAnim(KARTANIM_ITEM_HANDLE, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight);
    animBase = HOLDPOSE_PA;
    pose = 1;
    return 1;
}

/* Throws the held shell forward and empties the hands. Returns 0 with
 * nothing held. */
unsigned char KPPlayerKart::AnimThrowShell() {
    int base = animBase;
    if (base == 0) {
        return 0;
    }
    int cur = animNext;
    if (cur == 0) {
        animCur = cur + base;
    } else if (cur == -1) {
        animCur = cur + base;
    } else {
        animCur = cur;
    }
    animNext = KARTANIM_ITEM_ATTACK;
    speed = g_kartAnimUseItemSpeed;
    inBlendStep = g_kartAnimUseItemBlendIn;
    outBlendStep = g_kartAnimUseItemBlendOut;
    frameEnd = g_kartAnimUseItemWeight;
    inBlend = 0.0f;
    outBlend = 0.0f;
    frame = 0.0f;
    animBase = 0;
    return 1;
}

/* Drops the held shell (time ran out): back to steering, empty hands. */
int KPPlayerKart::AnimDropShell() {
    int base = animBase;
    if (base == 0) {
        return 0;
    }
    int cur = animNext;
    if (cur == 0) {
        animCur = cur + base;
    } else if (cur == -1) {
        animCur = cur + base;
    } else {
        animCur = cur;
    }
    animNext = -1;
    speed = 1.0f;
    inBlendStep = 1.0f;
    outBlendStep = 0.1f;
    frameEnd = -1.0f;
    inBlend = 0.0f;
    outBlend = 0.0f;
    frame = 0.0f;
    animBase = 0;
    return 1;
}

/* 0x8012B48C..0x8012B924: loads the kart, driver and animation models of
 * character id, binds them to follow and finds the tire, engine and hand
 * joints. Peach also gets her pony tail (pony.dat). */
KPPlayerKart::KPPlayerKart(int id, float (*follow)[4]) {
    Clear();
    characterId = id;
    if (characterId < 0 || characterId >= CHARA_COUNT) {
        return;
    }
    KartModelFiles *files = GetKartModelNameEntry(characterId, -1);
    CharacterData *chara = GetCharacterDataEntry(characterId);
    kart = new clNormal3D(files->full, 0);
    body = new clNormal3D(chara->driver_model, 0);
    hand = new clNormal3D(chara->bone_model, 0);
    effect = new clNormal3D(chara->bone_b_model, 0);
    kart->SetAnimBinding(follow, 0);
    body->SetAnimBinding(follow, 0);
    body->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < 0x31; i++) {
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
    for (int i = 0; i < 49; i++) {
        delete parts[i];
    }
    if (attach != 0) {
        delete attach;
    }
}

/* Plays the steering pose set (KARTANIM_TAMB_CEN, _L or _R) for animBase,
 * blending into it while leanBlend is below 1. */
void KPPlayerKart::DriveLean(int set) {
    leanSet = set;
    if ((frame += 1.0f) > 60.0f) {
        frame = 0.0f;
    }
    hand->DriveAnimAndSkin(frame, 0.0f, parts[animBase + set]);
    if (leanBlend < 1.0f) {
        effect->DriveAnimAndSkin(-1.0f, 0.0f, parts[animBase]);
        body->BlendOrCopyTimed(effect->GetRootJObj(), hand->GetRootJObj(),
                                     leanBlend, body->GetRootJObj());
        if ((leanBlend += 0.1f) >= 1.0f) {
            leanBlend = 1.0f;
        }
    } else {
        body->BlendOrCopyTimed(hand->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
    }
}

/* Per frame: eases steer to target and lean after it, plays the current
 * request (the win / result pose loops, the others blend in and out of
 * the steering poses), shows the hand joint of pose, bobs the engine and
 * body joints and swings the attachment faster with a higher vel. */
int KPPlayerKart::Update(float target) {
    float end;

    if (kart == 0 || body == 0) {
        return 0;
    }
    kart->DriveAnimMatrix();

    if (steer > target) {
        if ((steer -= g_kartSteerStep) < target) {
            steer = target;
        }
    } else {
        if ((steer += g_kartSteerStep) > target) {
            steer = target;
        }
    }

    if (-0.26f < steer && steer < 0.26f) {
        if (lean < 0.0f) {
            if ((lean += 0.045f) > 0.0f) {
                lean = 0.0f;
            }
        } else if (lean > 0.0f) {
            if ((lean -= 0.045f) < 0.0f) {
                lean = 0.0f;
            }
        }
    } else if (steer < 0.0f) {
        if ((lean -= 0.045f) < -1.0f) {
            lean = -1.0f;
        }
    } else {
        if ((lean += 0.045f) > 1.0f) {
            lean = 1.0f;
        }
    }

    float leanFrame = 30.0f * (2.0f - (1.0f + lean));
    int action = animNext;
    if (action == KARTANIM_WIN || action == KARTANIM_LOSES) {
        hand->DriveAnimAndSkin(frame, 0.0f, parts[action]);
        body->BlendOrCopyTimed(hand->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
        if (animNext == KARTANIM_WIN) {
            end = GetCharacterDataEntry(characterId)->winAnimEnd;
        } else {
            end = GetCharacterDataEntry(characterId)->placedAnimEnd;
        }
        if ((frame += speed) >= end) {
            frame = 0.0f;
        }
    } else if (action == KARTANIM_ITEM_HANDLE) {
        hand->DriveAnimAndSkin(leanFrame, 0.0f, parts[animBase]);
        effect->DriveAnimAndSkin(-1.0f, 0.0f, parts[0]);
        body->BlendOrCopyTimed(effect->GetRootJObj(), hand->GetRootJObj(), outBlend,
                                     body->GetRootJObj());
        if ((outBlend += outBlendStep) >= 1.0f) {
            animNext = 0;
        }
    } else if (action != 0) {
        if (action != -1 && frame < frameEnd) {
            hand->DriveAnimAndSkin(frame, 0.0f, parts[action]);
            frame += speed;
            if (inBlend < 1.0f) {
                effect->DriveAnimAndSkin(-1.0f, 0.0f, parts[animCur]);
                body->BlendOrCopyTimed(effect->GetRootJObj(), hand->GetRootJObj(),
                                             inBlend, body->GetRootJObj());
                inBlend += inBlendStep;
            } else {
                parts[animNext]->Exec();
                effect->DriveAnimAndSkin(frame, 0.0f, parts[animNext]);
                body->BlendOrCopyTimed(effect->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
            }
        } else {
            hand->DriveAnimAndSkin(leanFrame, 0.0f, parts[leanSet + animBase]);
            effect->DriveAnimAndSkin(-1.0f, 0.0f, parts[animNext]);
            body->BlendOrCopyTimed(effect->GetRootJObj(), hand->GetRootJObj(),
                                         outBlend, body->GetRootJObj());
            outBlend += outBlendStep;
            if (outBlend >= 1.0f) {
                animNext = 0;
            }
        }
    } else if (-0.26f < lean && lean < 0.26f) {
        DriveLean(KARTANIM_TAMB_CEN);
    } else if (0.9f < lean) {
        DriveLean(KARTANIM_TAMB_L);
    } else if (lean < -0.9f) {
        DriveLean(KARTANIM_TAMB_R);
    } else {
        hand->DriveAnimAndSkin(leanFrame, 0.0f, parts[animBase]);
        if (leanBlend > 0.0f) {
            effect->DriveAnimAndSkin(-1.0f, 0.0f, parts[leanSet + animBase]);
            body->BlendOrCopyTimed(effect->GetRootJObj(), hand->GetRootJObj(),
                                         1.0f - leanBlend, body->GetRootJObj());
            if ((leanBlend -= 0.1f) <= 0.0f) {
                leanBlend = 0.0f;
                leanSet = 0;
            }
        } else {
            body->BlendOrCopyTimed(hand->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
        }
    }

    body->DriveAnimMatrix();
    if (pose == 2) {
        if (handGoo != 0) {
            body->HideJObj(handGoo, JOBJ_HIDDEN);
        }
        if (handPa != 0) {
            body->HideJObj(handPa, JOBJ_HIDDEN);
        }
        if (handFin != 0) {
            body->ShowJObj(handFin, JOBJ_HIDDEN);
        }
    } else if (pose == 1) {
        if (handGoo != 0) {
            body->HideJObj(handGoo, JOBJ_HIDDEN);
        }
        if (handPa != 0) {
            body->ShowJObj(handPa, JOBJ_HIDDEN);
        }
        if (handFin != 0) {
            body->HideJObj(handFin, JOBJ_HIDDEN);
        }
    } else {
        if (handGoo != 0) {
            body->ShowJObj(handGoo, JOBJ_HIDDEN);
        }
        if (handPa != 0) {
            body->HideJObj(handPa, JOBJ_HIDDEN);
        }
        if (handFin != 0) {
            body->HideJObj(handFin, JOBJ_HIDDEN);
        }
    }

    bobPhase += 98.67f;
    float bob = 0.2f * (bobAmp * LUT_Sin12Bit(bobPhase));
    HSD_JObjSetTranslateY(engine, bob + engineY);
    bob = 0.08f * (bobAmp * LUT_Sin12Bit(bobPhase));
    HSD_JObjSetTranslateY(cartBody, bob + bodyY);

    if (attach != 0 && attachJoint != 0) {
        attach->Exec();
        if ((int)attach->GetAnimFrame() % 30 == 0) {
            int t = 0;
            float mag = PSVECMag(&vel);
            if (mag > 0.6f) {
                t = 90;
            } else if (mag > 0.4f) {
                t = 60;
            } else if (mag > 0.2f) {
                t = 30;
            }
            attach->StartAnim(t, 1.0f, t + 30);
        }
        HSD_JObj *joint = attachJoint;
        HSD_JObjSetupMatrix(joint);
        attach->SetAnimBinding(joint->mtx, 0);
        attach->Exec();
        attach->DriveAnimMatrix();
    }
    return 1;
}

/* Draws the kart, its tires, the driver and the attachment. */
void KPPlayerKart::Draw() {
    HSD_JObj *j;

    if (kart == 0 || body == 0) {
        return;
    }
    kart->RenderJObjTree(7);
    tireFx->ApplyAndRender();
    body->RenderJObjTree(7);
    if (attach != 0 && (j = attachJoint) != 0) {
        HSD_JObjSetupMatrix(j);
        attach->SetAnimBinding(j->mtx, 0);
        attach->DriveAnimMatrix();
        attach->RenderJObjTree(7);
    }
}
