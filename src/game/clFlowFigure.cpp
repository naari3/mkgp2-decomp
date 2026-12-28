/* Attract-mode join screen: counts the linked cabinets and waits for a coin
 * or the start button to choose solo play or the battle entry. */
#include "game/GameIds.h"
#include "game/InputButtons.h"
extern "C" {
int g_figurePeerAnimIds[5] = {RES_VS_WAIT_DIGIT_0, RES_VS_WAIT_DIGIT_0 + 1, RES_VS_WAIT_DIGIT_0 + 2,
                             RES_VS_WAIT_DIGIT_0 + 3, RES_VS_WAIT_DIGIT_4};
}
#include "game/clFlow.h"
#include "game/types/InputManager.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include "game/os_time.h"
#include "game/types/Sprite.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/clFlowFigure.h"

extern "C" {
#include "game/PCBCheck.h"
#include "game/CreditMgr.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clMenuInput.h"
}

clFlowFigure::clFlowFigure() {
    SetSyncTarget(FLOW_FIGURE);
    SetLocalPcbRole(0);
    PreloadResource(RES_VS_ENTRY_OPEN);
    PreloadResource(RES_PLATE_BLUE);
    sprites[0] = new Sprite(0x1E2, 1, 0);
    sprites[1] = new Sprite(0x1E4, 1, 180.0f, 56.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[2] = new Sprite(0x5B, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[3] = new Sprite(0x10, 0, 320.0f, 223.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[4] = new Sprite(0x14, 1, 57.0f, 402.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    peerCount = CountPeersWithRole(1);
    next = -1;
    timeLeft = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0, -1);
    startTime = OSGetTime();
    inputDelay = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    sprites[1]->SetAnimParam(6936, g_figurePeerAnimIds[peerCount]);
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
}

clFlowFigure::~clFlowFigure() {
    MenuInput_Disable();
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    ReleaseResource(RES_VS_ENTRY_OPEN);
    ReleaseResource(RES_PLATE_BLUE);
    sprites[1]->SetAnimParam(g_figurePeerAnimIds[peerCount], 6936);
    delete sprites[0];
    delete sprites[1];
    delete sprites[2];
    delete sprites[3];
    delete sprites[4];
    FlowTimer_Set(-1.0f);
}

/* The "challenger wanted" screen of a cabinet that is not playing while a
 * linked one waits for opponents (role 1). Plays sound 0x271 every 4 seconds
 * and shows how many have joined and the time left. */
int clFlowFigure::Update() {
    OSTime now;
    int peers;

    RumbleUpdate();
    now = OSGetTime();
    if ((float)OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (sprites[0] != 0) {
        sprites[0]->AdvanceAnim(0.0165f);
    }
    if (sprites[3] != 0 && sprites[3]->AdvanceAnim(0.0165f) == 0) {
        delete sprites[3];
        sprites[3] = 0;
    }
    if (sprites[4] != 0) {
        sprites[4]->AdvanceAnim(0.0165f);
    }
    peers = CountPeersWithRole(1);
    if (peerCount != peers) {
        if (sprites[1] != 0) {
            sprites[1]->SetAnimParam(g_figurePeerAnimIds[peerCount], g_figurePeerAnimIds[peers]);
        }
        peerCount = peers;
    }
    timeLeft = PcbSyncTable_GetMyValue();
    FlowTimer_Set(timeLeft);
    if (timeLeft < 6.0f && sprites[2] != 0) {
        sprites[2]->SetAnimTime(6.0f - timeLeft);
    }
    return PollJoin();
}

void clFlowFigure::Draw() {
    if (sprites[0] != 0) {
        sprites[0]->Draw();
    }
    if (sprites[3] != 0) {
        sprites[3]->Draw();
    } else {
        SprSlot_Create(RES_PLATE_BLUE, 4, 0, 0, 0);
        SprSlot_SetPos(320.0f, 223.0f);
        SprSlot_Commit();
        SprSlot_Create(RES_VS_ENTRY_OPEN, 4, 0, 0, 0);
        SprSlot_SetPos(320.0f, 226.0f);
        SprSlot_Commit();
        if (sprites[4] != 0) {
            SprSlot_Create(RES_VS_SKIP_ENTRY_HINT, 4, 0, 0, 0);
            SprSlot_SetPos(160.0f, 403.0f);
            SprSlot_Commit();
            sprites[4]->Draw();
        }
    }
    if (sprites[1] != 0) {
        sprites[1]->Draw();
    }
    if (timeLeft < 6.0f && sprites[2] != 0) {
        sprites[2]->Draw();
    }
}

/* PollJoin comes first in .text: -inline deferred emits in reverse order. */
#include "game/FlowScene.h"
#include "game/TestMenuPage.h"
extern "C" {
#include "game/PlayStats.h"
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
    } else if (teSingleton<clMenuInput>::GetInstance()->held == 1) {
        pressed = 1;
    }
    if (g_creditReadyAtTitle == 0) {
        if (coins != (float)CreditMgr_GetCoinCount(0, -1)) {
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
                SetLocalPcbRole(1);
                next = FLOW_ENTRY;
            }
            SetSyncTarget(next);
        } else {
            if (coins != (float)CreditMgr_GetCoinCount(0, -1)) {
                g_pcbCreditChanged = 1;
            }
        }
    } else {
        if (coins != (float)CreditMgr_GetCoinCount(0, -1)) {
            g_pcbCreditChanged = 1;
        }
    }
    coins = (float)CreditMgr_GetCoinCount(0, -1);
    return next;
}
}
