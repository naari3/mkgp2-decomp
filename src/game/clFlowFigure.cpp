/* Attract-mode join screen: counts the linked cabinets and waits for a coin
 * or the start button to choose solo play or the battle entry. */
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/InputButtons.h"
#include "game/clFlow.h"
#include "game/types/InputManager.h"
#include "game/sprite/Sprite.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include <dolphin/os/OSTime.h>
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/clFlowFigure.h"
#include "game/PCBCheck.h"
#include "game/CreditMgr.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/TestMenuPage.h"
#include "game/PlayStats.h"
#include "game/PeerDigitAnims.h"
#include "game/FlowScene.h"

clFlowFigure::clFlowFigure() {
    SetSyncTarget(FLOW_FIGURE);
    SetLocalPcbRole(PCBROLE_NONE);
    PreloadResource(RES_VS_ENTRY_OPEN);
    PreloadResource(RES_PLATE_BLUE);
    background = new Sprite(SPR_TAB_VSWAIT_BG);
    peerDigit = new Sprite(SPR_TAB_VSWAIT_MSG02, 1, 180.0f, 56.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fade = new Sprite(SPR_ANI_NAMCAMSHOT_COUNT, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    openingAnim = new Sprite(SPR_ANI_BLUE_PLATE01_START, 0, 320.0f, 223.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    skipButton = new Sprite(SPR_ANI_CANSEL_BUTTON, 1, 57.0f, 402.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    peerCount = CountPeersWithRole(1);
    next = -1;
    timeLeft = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0);
    startTime = OSGetTime();
    inputDelay = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    peerDigit->SetAnimParam(RES_VS_WAIT_DIGIT_0, kPeerDigitAnims[peerCount]);
    MenuInput_Enable();
}

clFlowFigure::~clFlowFigure() {
    MenuInput_Disable();
    StopRumble();
    DestroyRumbleController();
    ReleaseResource(RES_VS_ENTRY_OPEN);
    ReleaseResource(RES_PLATE_BLUE);
    peerDigit->SetAnimParam(kPeerDigitAnims[peerCount], RES_VS_WAIT_DIGIT_0);
    delete background;
    delete peerDigit;
    delete fade;
    delete openingAnim;
    delete skipButton;
    FlowTimer_Set(-1.0f);
}

/* The "challenger wanted" screen of a cabinet that is not playing while a
 * linked one waits for opponents (role 1). Plays sound 0x271 every 4 seconds
 * and shows how many have joined and the time left. */
int clFlowFigure::Update() {
    RumbleUpdate();
    OSTime now = OSGetTime();
    if ((float)OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (background != 0) {
        background->AdvanceAnim(0.0165f);
    }
    if (openingAnim != 0 && openingAnim->AdvanceAnim(0.0165f) == 0) {
        delete openingAnim;
        openingAnim = 0;
    }
    if (skipButton != 0) {
        skipButton->AdvanceAnim(0.0165f);
    }
    int peers = CountPeersWithRole(1);
    if (peerCount != peers) {
        if (peerDigit != 0) {
            peerDigit->SetAnimParam(kPeerDigitAnims[peerCount], kPeerDigitAnims[peers]);
        }
        peerCount = peers;
    }
    timeLeft = PcbSyncTable_GetMyValue();
    FlowTimer_Set(timeLeft);
    if (timeLeft < 6.0f && fade != 0) {
        fade->SetAnimTime(6.0f - timeLeft);
    }
    return PollJoin();
}

/* Sprite 0, the entry plate (animation 0x10, or the still plate
 * with "entry open" and, when the hint is up, the skip hint),
 * the sprite at (180, 56), and the full-screen fade in the last 6 seconds. */
void clFlowFigure::Draw() {
    if (background != 0) {
        background->Draw();
    }
    if (openingAnim != 0) {
        openingAnim->Draw();
    } else {
        SprSlot_Create(RES_PLATE_BLUE, 4);
        SprSlot_SetPos(320.0f, 223.0f);
        SprSlot_Commit();
        SprSlot_Create(RES_VS_ENTRY_OPEN, 4);
        SprSlot_SetPos(320.0f, 226.0f);
        SprSlot_Commit();
        if (skipButton != 0) {
            SprSlot_Create(RES_VS_SKIP_ENTRY_HINT, 4);
            SprSlot_SetPos(160.0f, 403.0f);
            SprSlot_Commit();
            skipButton->Draw();
        }
    }
    if (peerDigit != 0) {
        peerDigit->Draw();
    }
    if (timeLeft < 6.0f && fade != 0) {
        fade->Draw();
    }
}

/* PollJoin comes first in .text: -inline deferred emits in reverse order. */
/* Start (or a coin going in) pays for a play and joins the versus entry;
 * with cancel held, or under half a second left, the player starts a GP game
 * alone instead. Back to the title when the time runs out or nobody is
 * waiting any more. A coin that does not start a play sets g_pcbCreditChanged. */
int clFlowFigure::PollJoin() {
    if (next != -1) {
        return next;
    }
    InputPlayer *player = GetInputManager()->GetPlayer(0);
    if (player->IsHeld(INPUT_CANCEL)) {
        SetRumbleMode(1, RUMBLE_FLASH, 1);
    }
    unsigned char pressed = 0;
    if (inputDelay != 0) {
        inputDelay--;
    } else if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        pressed = 1;
    }
    if (g_creditReadyAtTitle == 0) {
        if (coins != (float)CreditMgr_GetCoinCount(0)) {
            pressed = 1;
        }
    }
    if (timeLeft <= 0.0f || CountPeersWithRole(1) == 0) {
        next = FLOW_TITLE;
    } else if (pressed) {
        unsigned char confirmed = 0;
        if (CreditMgr_AcceptorIsAbsent()) {
            confirmed = 1;
            PlayStats_IncPlayCount();
            PlayStats_BeginPlaySession();
        } else if (CreditMgr_TryConfirmPlay(0)) {
            confirmed = 1;
        }
        if (confirmed) {
            SetRumbleMode(0, RUMBLE_FLASH, 1);
            if (timeLeft <= 0.5f || player->GetHeld(INPUT_CANCEL) != 0) {
                g_gameMode = GAMEMODE_GP;
                SetTimerModeEnabled(0);
                next = FLOW_CARD;
            } else {
                g_pcbCreditChanged = 1;
                SetLocalPcbRole(PCBROLE_ENTRY);
                next = FLOW_ENTRY;
            }
            SetSyncTarget(next);
        } else if (coins != (float)CreditMgr_GetCoinCount(0)) {
            g_pcbCreditChanged = 1;
        }
    } else if (coins != (float)CreditMgr_GetCoinCount(0)) {
        g_pcbCreditChanged = 1;
    }
    coins = (float)CreditMgr_GetCoinCount(0);
    return next;
}
