/*
 * 0x8020D1C0..0x8020DAA0: the join screen of a linked battle, the battle
 * twin of clFlowFigure: the "versus entry open" banner (RES_VS_ENTRY_OPEN),
 * the number of joined cabinets (kPeerDigitAnims) and the countdown
 * of the sync table; a coin inserted meanwhile sets g_pcbCreditChanged.
 * Step picks the next sync target.
 */

#include "game/SpriteAnimIds.h"
#include "game/sprite/Sprite.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include <dolphin/os/OSTime.h>
#include "game/types/clInputInterface.h"
#include "game/types/clFlowFigureBT.h"
#include "game/PCBCheck.h"
#include "game/SpriteHandle.h"
#include "game/CreditMgr.h"
#include "game/clFlow.h"
#include "game/clGame.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/InputMgr.h"
#include "game/PlayStats.h"
#include "game/PeerDigitAnims.h"
typedef clInputInterface InputPlayer;

/* Flow base (clFlowProcess constructor and destructor). */

clFlowFigureBT::clFlowFigureBT() {
    SetSyncTarget(FLOW_FIGURE_BT);
    role = PcbSync_AnyPeerConfirmed();
    SetLocalPcbRole(role);
    PreloadResource(RES_VS_ENTRY_OPEN);
    PreloadResource(RES_PLATE_BLUE);
    background = new Sprite(SPR_TAB_VSWAIT_BG);
    peerDigit = new Sprite(SPR_TAB_VSWAIT_MSG02, 1, 180.0f, 56.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fade = new Sprite(SPR_ANI_NAMCAMSHOT_COUNT, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    openingAnim = new Sprite(SPR_ANI_BLUE_PLATE01_START, 0, 320.0f, 223.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    skipButton = new Sprite(SPR_ANI_CANSEL_BUTTON, 1, 57.0f, 402.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    state = -1;
    peerCount = CountPeersInBattleWithRole(role);
    sync = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0);
    wait = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    peerDigit->SetAnimParam(RES_VS_WAIT_DIGIT_0, kPeerDigitAnims[peerCount]);
    MenuInput_Enable();
}

clFlowFigureBT::~clFlowFigureBT() {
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

/* clFlowFigure for a battle group already racing: the same "challenger
 * wanted" screen, counting the cabinets of that group (role). */
int clFlowFigureBT::Update() {
    RumbleUpdate();
    OSTime now = OSGetTime();
    if (OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (background != 0) {
        background->AdvanceAnim(0.0165f);
    }
    if (openingAnim != 0) {
        if (!openingAnim->AdvanceAnim(0.0165f)) {
            delete openingAnim;
            openingAnim = 0;
        }
    }
    if (skipButton != 0) {
        skipButton->AdvanceAnim(0.0165f);
    }
    int n = CountPeersInBattleWithRole(role);
    if (peerCount != n) {
        if (peerDigit != 0) {
            peerDigit->SetAnimParam(kPeerDigitAnims[peerCount], kPeerDigitAnims[n]);
        }
        peerCount = n;
    }
    sync = PcbSyncTable_GetMyValue();
    FlowTimer_Set(sync);
    if (sync < 6.0f && fade != 0) {
        fade->SetAnimTime(6.0f - sync);
    }
    return Step();
}

/* Sprite 0, the entry plate (animation 0x10, or the still plate
 * with "entry open" and, when the hint is up, the skip hint),
 * the sprite at (180, 56), and the full-screen fade once sync is under 6. */
void clFlowFigureBT::Draw() {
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
    if (sync < 6.0f && fade != 0) {
        fade->Draw();
    }
}

inline void clFlowFigureBT::CheckCoins() {
    if (coins != CreditMgr_GetCoinCount(0)) {
        g_pcbCreditChanged = 1;
    }
}

/* As clFlowFigure::PollJoin, but joining goes to the battle entry with the
 * group's role, and the screen leaves the group when it ends unjoined. */
int clFlowFigureBT::Step() {
    if (state != -1) {
        return state;
    }
    InputPlayer *in = GetInputManager()->GetPlayer(0);
    if (in->IsHeld(INPUT_CANCEL)) {
        SetRumbleMode(1, RUMBLE_FLASH, 1);
    }
    unsigned char go = 0;
    if (wait != 0) {
        wait--;
    } else if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        go = 1;
    }
    if (!g_creditReadyAtTitle) {
        if (coins != CreditMgr_GetCoinCount(0)) {
            go = 1;
        }
    }
    if (sync <= 0.0f || PcbSync_CountConfirmedAtEntryOrBattle() == 0) {
        state = FLOW_TITLE;
        SetSyncTarget(state);
        SetLocalPcbRole(PCBROLE_NONE);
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
                SetLocalPcbRole(PCBROLE_NONE);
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
    coins = CreditMgr_GetCoinCount(0);
    return state;
}
