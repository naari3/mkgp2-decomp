/* KPPlayerKart: the player's kart of the Koopa coin challenge (clCGameKP): its
 * models, the animation requests (jump, cheer, catch, throw, drop; each picks
 * the next animation and fails while another one is still pending), the
 * per-frame update (steering lean, the animation blends, the bobbing joints
 * and the attachment bound to a driver joint) and Draw. */
#include "game/FloatStep.h"
#include "game/types/HSD_JObj.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/clNormal3D.h"
#include "game/types/KartTireFX.h"
#include "game/types/KPPlayerKart.h"
#include "game/JObjInline.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/CharacterData.h"
#include <dolphin/mtx.h>
#include "game/KartJointData.h"
#include "game/types/KartModelFiles.h"
#include "game/types/KartAnimId.h"
#include "game/types/operator_new.h"
#include "game/types/Vec3c.h"

/* Clears the player kart before its models are loaded. */
void KPPlayerKart::Clear() {
    kart = 0;
    tireFx = 0;
    body = 0;
    pose = 0;
    blendPose = 0;
    unkD8 = 0;
    SetVec(&vel, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < KARTANIM_COUNT; i++) {
        anims[i] = 0;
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
    handPose = HANDPOSE_GOO;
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
    handPose = GetCharacterDataEntry(characterId)->handPose;
}

inline void KPPlayerKart::SetAnim(int anim) {
    if (animNext == 0) {
        animCur = animNext + animBase;
    } else if (animNext == -1) {
        animCur = animNext + animBase;
    } else {
        animCur = animNext;
    }
    animNext = anim;
}

/* Start an animation at its first frame, blended in and out by the steps. */
inline void KPPlayerKart::StartAnim(int anim, const float &speed, const float &inStep,
                                    const float &outStep, const float &end) {
    SetAnim(anim);
    this->speed = speed;
    inBlendStep = inStep;
    outBlendStep = outStep;
    frameEnd = end;
    inBlend = 0.0f;
    outBlend = 0.0f;
    frame = 0.0f;
}

inline void KPPlayerKart::PlayJumpAnim(int anim) {
    StartAnim(anim, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpFrameEnd);
}

int KPPlayerKart::AnimFireballHit() {
    StartAnim(KARTANIM_DAMAGE, g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn,
              g_kartAnimDamageBlendOut, g_kartAnimDamageFrameEnd);
    return 1;
}

/* The jump (clCGameKP, when its input pattern asks for one): the jump of
 * the current hand pose. Returns 0 while another request still plays. */
int KPPlayerKart::AnimJump() {
    if (animNext != 0) {
        return 0;
    }
    if (animBase == 0) {
        PlayJumpAnim(KARTANIM_JUMP);
    } else if (animBase == HOLDPOSE_FART) {
        PlayJumpAnim(KARTANIM_FART_JUMP);
    } else if (animBase == HOLDPOSE_PICK) {
        PlayJumpAnim(KARTANIM_PICK_JUMP);
    } else {
        PlayJumpAnim(KARTANIM_ITEM_JUMP);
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
    StartAnim(KARTANIM_JOY, g_kartAnimJoySpeed, g_kartAnimJoyBlendIn, g_kartAnimJoyBlendOut, g_kartAnimJoyFrameEnd);
    return 1;
}

/* Takes the landed shell in an open hand (HOLDPOSE_PA). */
unsigned char KPPlayerKart::AnimHoldShell() {
    if (animNext != 0) {
        return 0;
    }
    StartAnim(KARTANIM_ITEM_HANDLE, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn,
              g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellFrameEnd);
    animBase = HOLDPOSE_PA;
    handPose = HANDPOSE_PA;
    return 1;
}

/* Throws the held shell forward and empties the hands. Returns 0 with
 * nothing held. */
unsigned char KPPlayerKart::AnimThrowShell() {
    if (animBase == 0) {
        return 0;
    }
    StartAnim(KARTANIM_ITEM_ATTACK, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn,
              g_kartAnimUseItemBlendOut, g_kartAnimUseItemFrameEnd);
    animBase = 0;
    return 1;
}

/* Drops the held shell (Bowser's fire reached the kart): back to steering,
 * empty hands. */
int KPPlayerKart::AnimDropShell() {
    if (animBase == 0) {
        return 0;
    }
    SetAnim(-1);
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

/* Loads the kart, driver and animation models of character id, binds them to
 * follow and finds the tire, engine and hand joints. Peach also gets her pony
 * tail (pony.dat). */
KPPlayerKart::KPPlayerKart(int id, float (*follow)[4]) {
    Clear();
    characterId = id;
    if (characterId < 0 || characterId >= CHARA_COUNT) {
        return;
    }
    KartModelFiles *files = GetKartModelNameEntry(characterId);
    CharacterData *chara = GetCharacterDataEntry(characterId);
    kart = new clNormal3D(files->full, 0);
    body = new clNormal3D(chara->driver_model, 0);
    pose = new clNormal3D(chara->bone_model, 0);
    blendPose = new clNormal3D(chara->bone_b_model, 0);
    kart->SetAnimBinding(follow);
    body->SetAnimBinding(follow);
    body->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < KARTANIM_COUNT; i++) {
        if (chara->anims[i] != 0) {
            anims[i] = new clNormal3D(chara->anims[i], 0);
        } else {
            anims[i] = 0;
        }
    }
    pose->DriveAnimAndSkin(30.0f, 0.0f, anims[0]);
    body->BlendOrCopyTimed(pose->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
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
    if (pose != 0) {
        delete pose;
    }
    if (blendPose != 0) {
        delete blendPose;
    }
    for (int i = 0; i < KARTANIM_COUNT; i++) {
        delete anims[i];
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
    pose->DriveAnimAndSkin(frame, 0.0f, anims[animBase + set]);
    if (leanBlend < 1.0f) {
        blendPose->DriveAnimAndSkin(-1.0f, 0.0f, anims[animBase]);
        body->BlendOrCopyTimed(blendPose->GetRootJObj(), pose->GetRootJObj(),
                                     leanBlend, body->GetRootJObj());
        if ((leanBlend += 0.1f) >= 1.0f) {
            leanBlend = 1.0f;
        }
    } else {
        body->BlendOrCopyTimed(pose->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
    }
}

/* Shows or hides one of the hand models, when the kart has it. */
inline void KPPlayerKart::ShowHand(HSD_JObj *hand)
{
    if (hand != 0) {
        body->ShowJObj(hand, JOBJ_HIDDEN);
    }
}

inline void KPPlayerKart::HideHand(HSD_JObj *hand)
{
    if (hand != 0) {
        body->HideJObj(hand, JOBJ_HIDDEN);
    }
}

/* Peach's pony tail swings more the faster the kart goes. */
inline void KPPlayerKart::TickAttach() {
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
        attach->SetAnimBinding(joint->mtx);
        attach->Exec();
        attach->DriveAnimMatrix();
    }
}

/* Shows the hand of the pose and hides the other two. */
inline void KPPlayerKart::ShowHandPose() {
    if (handPose == HANDPOSE_FIN) {
        HideHand(handGoo);
        HideHand(handPa);
        ShowHand(handFin);
    } else if (handPose == HANDPOSE_PA) {
        HideHand(handGoo);
        ShowHand(handPa);
        HideHand(handFin);
    } else {
        ShowHand(handGoo);
        HideHand(handPa);
        HideHand(handFin);
    }
}

/* The driver between upright and the full lean. */
inline void KPPlayerKart::DriveLeanBetween(float leanFrame) {
    pose->DriveAnimAndSkin(leanFrame, 0.0f, anims[animBase]);
    if (leanBlend > 0.0f) {
        blendPose->DriveAnimAndSkin(-1.0f, 0.0f, anims[leanSet + animBase]);
        body->BlendOrCopyTimed(blendPose->GetRootJObj(), pose->GetRootJObj(),
                                     1.0f - leanBlend, body->GetRootJObj());
        if ((leanBlend -= 0.1f) <= 0.0f) {
            leanBlend = 0.0f;
            leanSet = 0;
        }
    } else {
        body->BlendOrCopyTimed(pose->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
    }
}

/* Plays the requested animation, blended in and at its end out again. */
inline void KPPlayerKart::BlendAnim(float leanFrame) {
    if (animNext != -1 && frame < frameEnd) {
        pose->DriveAnimAndSkin(frame, 0.0f, anims[animNext]);
        frame += speed;
        if (inBlend < 1.0f) {
            blendPose->DriveAnimAndSkin(-1.0f, 0.0f, anims[animCur]);
            body->BlendOrCopyTimed(blendPose->GetRootJObj(), pose->GetRootJObj(),
                                         inBlend, body->GetRootJObj());
            inBlend += inBlendStep;
        } else {
            anims[animNext]->Exec();
            blendPose->DriveAnimAndSkin(frame, 0.0f, anims[animNext]);
            body->BlendOrCopyTimed(blendPose->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
        }
    } else {
        pose->DriveAnimAndSkin(leanFrame, 0.0f, anims[leanSet + animBase]);
        blendPose->DriveAnimAndSkin(-1.0f, 0.0f, anims[animNext]);
        body->BlendOrCopyTimed(blendPose->GetRootJObj(), pose->GetRootJObj(),
                                     outBlend, body->GetRootJObj());
        outBlend += outBlendStep;
        if (outBlend >= 1.0f) {
            animNext = 0;
        }
    }
}

/* Leans into the turn, upright again when going straight. */
inline void KPPlayerKart::Lean() {
    if (-0.26f < steer && steer < 0.26f) {
        Float_ApproachZero(lean, 0.045f);
    } else if (steer < 0.0f) {
        if ((lean -= 0.045f) < -1.0f) {
            lean = -1.0f;
        }
    } else if ((lean += 0.045f) > 1.0f) {
        lean = 1.0f;
    }
}

/* The item-handle pose: the steering frame from the lean, blended back out
 * over outBlend. */
inline void KPPlayerKart::PlayItemHandle(float leanFrame) {
    pose->DriveAnimAndSkin(leanFrame, 0.0f, anims[animBase]);
    blendPose->DriveAnimAndSkin(-1.0f, 0.0f, anims[0]);
    body->BlendOrCopyTimed(blendPose->GetRootJObj(), pose->GetRootJObj(), outBlend,
                                 body->GetRootJObj());
    if ((outBlend += outBlendStep) >= 1.0f) {
        animNext = 0;
    }
}

/* The win or lose pose of the results, looped up to the character's end
 * frame. */
inline void KPPlayerKart::PlayResultPose() {
    float end;
    pose->DriveAnimAndSkin(frame, 0.0f, anims[animNext]);
    body->BlendOrCopyTimed(pose->GetRootJObj(), body->GetRootJObj(), 0.0f, 0);
    if (animNext == KARTANIM_WIN) {
        end = GetCharacterDataEntry(characterId)->winAnimEnd;
    } else {
        end = GetCharacterDataEntry(characterId)->placedAnimEnd;
    }
    if ((frame += speed) >= end) {
        frame = 0.0f;
    }
}

/* Per frame: eases steer to target and lean after it, plays the current
 * request (the win / result pose loops, the others blend in and out of
 * the steering poses), shows the hand joint of pose, bobs the engine and
 * body joints and swings the attachment faster with a higher vel. */
int KPPlayerKart::Update(float target) {
    if (kart == 0 || body == 0) {
        return 0;
    }
    kart->DriveAnimMatrix();

    Float_Approach(steer, target, g_kartSteerStep);

    Lean();

    float leanFrame = 30.0f * (2.0f - (1.0f + lean));
    if (animNext == KARTANIM_WIN || animNext == KARTANIM_LOSES) {
        PlayResultPose();
    } else if (animNext == KARTANIM_ITEM_HANDLE) {
        PlayItemHandle(leanFrame);
    } else if (animNext != 0) {
        BlendAnim(leanFrame);
    } else if (-0.26f < lean && lean < 0.26f) {
        DriveLean(KARTANIM_TAMB_CEN);
    } else if (0.9f < lean) {
        DriveLean(KARTANIM_TAMB_L);
    } else if (lean < -0.9f) {
        DriveLean(KARTANIM_TAMB_R);
    } else {
        DriveLeanBetween(leanFrame);
    }

    body->DriveAnimMatrix();
    ShowHandPose();

    bobPhase += 98.67f;
    float bob = 0.2f * (bobAmp * LUT_Sin12Bit(bobPhase));
    HSD_JObjSetTranslateY(engine, bob + engineY);
    bob = 0.08f * (bobAmp * LUT_Sin12Bit(bobPhase));
    HSD_JObjSetTranslateY(cartBody, bob + bodyY);

    TickAttach();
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
        attach->SetAnimBinding(j->mtx);
        attach->DriveAnimMatrix();
        attach->RenderJObjTree(7);
    }
}
