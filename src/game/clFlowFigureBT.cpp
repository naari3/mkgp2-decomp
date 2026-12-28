/*
 * 0x8020D1C0..0x8020DAA0: the join screen of a linked battle, the battle
 * twin of clFlowFigure: the "versus entry open" banner (RES_VS_ENTRY_OPEN),
 * the number of joined cabinets (g_figureBTPeerAnimIds) and the countdown
 * of the sync table; a coin inserted meanwhile sets g_pcbCreditChanged.
 * Step picks the next sync target.
 */

#include "game/sprite/Sprite.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/os_time.h"
#include "game/types/Sprite.h"
#include "game/types/clInputInterface.h"
#include "game/types/clFlowProcess.h"
#include "game/types/clFlowFigureBT.h"
#include "game/PCBCheck.h"
#include "game/SpriteHandle.h"
#include "game/CreditMgr.h"
#include "game/clFlow.h"
#include "game/clGame.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
typedef clInputInterface InputPlayer;

/* Flow base (clFlowProcess constructor and destructor). */

extern "C" {
int g_figureBTPeerAnimIds[5] = {
    RES_VS_WAIT_DIGIT_0, RES_VS_WAIT_DIGIT_0 + 1, RES_VS_WAIT_DIGIT_0 + 2, RES_VS_WAIT_DIGIT_0 + 3,
    RES_VS_WAIT_DIGIT_4
};
struct InputManager;
#include "game/InputMgr.h"
#include "game/PCBCheck.h"
#include "game/PlayStats.h"
}

clFlowFigureBT::clFlowFigureBT() {
    SetSyncTarget(FLOW_FIGURE_BT);
    role = PcbSync_AnyPeerConfirmed();
    SetLocalPcbRole(role);
    PreloadResource(RES_VS_ENTRY_OPEN);
    PreloadResource(RES_PLATE_BLUE);
    sprites[0] = new Sprite(0x1E2, 1, 0);
    sprites[1] = new Sprite(0x1E4, 1, 180.0f, 56.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[2] = new Sprite(0x5B, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[3] = new Sprite(0x10, 0, 320.0f, 223.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[4] = new Sprite(0x14, 1, 57.0f, 402.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    state = -1;
    peerCount = CountPeersInBattleWithRole(role);
    sync = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0, -1);
    wait = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    sprites[1]->SetAnimParam(RES_VS_WAIT_DIGIT_0, g_figureBTPeerAnimIds[peerCount]);
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
}

clFlowFigureBT::~clFlowFigureBT() {
    MenuInput_Disable();
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    ReleaseResource(RES_VS_ENTRY_OPEN);
    ReleaseResource(RES_PLATE_BLUE);
    sprites[1]->SetAnimParam(g_figureBTPeerAnimIds[peerCount], RES_VS_WAIT_DIGIT_0);
    delete sprites[0];
    delete sprites[1];
    delete sprites[2];
    delete sprites[3];
    delete sprites[4];
    FlowTimer_Set(-1.0f);
}

/* clFlowFigure for a battle group already racing: the same "challenger
 * wanted" screen, counting the cabinets of that group (role). */
int clFlowFigureBT::Update() {
    OSTime now;
    int n;

    RumbleUpdate();
    now = OSGetTime();
    if (OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (sprites[0] != 0) {
        sprites[0]->AdvanceAnim(0.0165f);
    }
    if (sprites[3] != 0) {
        if (!sprites[3]->AdvanceAnim(0.0165f)) {
            delete sprites[3];
            sprites[3] = 0;
        }
    }
    if (sprites[4] != 0) {
        sprites[4]->AdvanceAnim(0.0165f);
    }
    n = CountPeersInBattleWithRole(role);
    if (peerCount != n) {
        if (sprites[1] != 0) {
            sprites[1]->SetAnimParam(g_figureBTPeerAnimIds[peerCount], g_figureBTPeerAnimIds[n]);
        }
        peerCount = n;
    }
    sync = PcbSyncTable_GetMyValue();
    FlowTimer_Set(sync);
    {
        float s = sync;
        if (s < 6.0f && sprites[2] != 0) {
            sprites[2]->SetAnimTime(6.0f - s);
        }
    }
    return Step();
}

void clFlowFigureBT::Draw() {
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
    if (sync < 6.0f && sprites[2] != 0) {
        sprites[2]->Draw();
    }
}

inline void clFlowFigureBT::CheckCoins() {
    if (coins != CreditMgr_GetCoinCount(0, -1)) {
        g_pcbCreditChanged = 1;
    }
}

/* As clFlowFigure::PollJoin, but joining goes to the battle entry with the
 * group's role, and the screen leaves the group when it ends unjoined. */
int clFlowFigureBT::Step() {
    InputPlayer *in;
    unsigned char go;

    if (state != -1) {
        return state;
    }
    in = GetInputManager()->GetPlayer(0);
    if (in->IsHeld(INPUT_CANCEL)) {
        SetRumbleMode(1, RUMBLE_FLASH, 1);
    }
    go = 0;
    if (wait != 0) {
        wait--;
    } else if (teSingleton<clMenuInput>::GetInstance()->held == 1) {
        go = 1;
    }
    if (!g_creditReadyAtTitle) {
        if (coins != CreditMgr_GetCoinCount(0, -1)) {
            go = 1;
        }
    }
    if (sync <= 0.0f || PcbSync_CountConfirmedAtEntryOrBattle() == 0) {
        state = FLOW_TITLE;
        SetSyncTarget(state);
        SetLocalPcbRole(0);
    } else if (go) {
        unsigned char ok = 0;
        if (CreditMgr_AcceptorIsAbsent()) {
            ok = 1;
            PlayStats_IncPlayCount();
            PlayStats_BeginPlaySession();
        } else if (CreditMgr_TryConfirmPlay(0)) {
            ok = 1;
        }
        if (ok) {
            SetRumbleMode(0, RUMBLE_FLASH, 1);
            if (sync <= 0.5f || in->GetHeld(INPUT_CANCEL)) {
                SetLocalPcbRole(0);
                g_gameMode = GAMEMODE_GP;
                SetTimerModeEnabled(0);
                state = FLOW_CARD;
            } else {
                g_pcbCreditChanged = 1;
                SetLocalPcbRole(role);
                state = FLOW_ENTRY_BT;
            }
            SetSyncTarget(state);
        } else {
            CheckCoins();
        }
    } else {
        CheckCoins();
    }
    coins = CreditMgr_GetCoinCount(0, -1);
    return state;
}
