/* clFlowTitle (0x801B785C..0x801B7B04): the title step of the flow, which
 * runs the attract loop (clAttract) until a player joins. */
#include "game/types/clFlowProcess.h"
#include "game/types/clInputInterface.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/PCBCheck.h"
#include "game/GameIds.h"
#include "game/StrPcbDevice.h"
#include "game/singleton.h"

#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"

#include "game/types/clJobRunner.h"

extern "C" {
extern unsigned char g_flowTitleActive;
#include "game/clGame.h"
}

extern "C" {
#include "game/CreditMgr.h"
#include "game/clFlow.h"
/* Returns the attract-mode clAttract (ZoneList_Attract.cpp), a clJobRunner. */
struct clJobRunner;
struct clJobRunner *clAttract_Create(void);
}

#include "game/types/clFlowTitle.h"
#include "game/SpriteHandle.h"

clFlowTitle::clFlowTitle() {
    g_flowTitleActive = 1;
    SetSyncTarget(FLOW_TITLE);
    child = clAttract_Create();
    next = -1;
    timer = 0xF;
    SetLocalPcbRole(0);
    g_playConfirmed = 0;
    PlayerData_ResetForFlow();
    SetCardUse(0);
    g_continueChosen = 0;
    g_continueAsBattleGuest = 0;
    g_continueAfterGpClear = 0;
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(0) <= 0;
    if (teSingleton<clMenuInput>::GetInstance()) {
        StrPcb_GetInstance()->ResetCommandsZero(1);
        StrPcb_GetInstance()->ResetCommandsNeutralDefault();
    }
    delete teSingleton<clMenuInput>::ms_instance;
    teSingleton<clMenuInput>::ms_instance = 0;
}

clFlowTitle::~clFlowTitle() {
    if (child != 0) {
        delete child;
    }
    RaceFlow_ResetState_FullColdInit();
    RaceSlot_ResetAll();
    if (teSingleton<clMenuInput>::GetInstance() == 0) {
        new clMenuInput;
    }
    StrPcb_GetInstance()->ForceRunNeutral();
    StrPcb_GetInstance()->ResetCommandsNeutral(1);
    SpriteHandle_ResetAll();
    g_flowTitleActive = 0;
}

int clFlowTitle::Update() {
    if (child != 0) {
        child->Update();
    }
    return this->PollEntry();
}

void clFlowTitle::Draw() {
    if (child != 0) {
        child->Draw();
    }
}

/* The entry check: a start press with the coins in, or a linked host that
 * has started. */
int clFlowTitle::PollEntry() {
    unsigned char ready;
    clInputInterface *player;
    unsigned char confirmed;

    if (this->next != -1) {
        return this->next;
    }
    ready = 0;
    if (PcbSync_AnyJoinedIsHost() && PcbSyncTable_GetMyValue() > 1.5f) {
        ready = 1;
    }
    player = GetInputManager()->GetPlayer(0);
    confirmed = 0;
    if (g_creditReadyAtTitle == 1) {
        if (player->IsPressed(0x2100) && CreditMgr_TryConfirmPlay(0)) {
            confirmed = 1;
        }
    } else if (CreditMgr_TryConfirmPlay(0)) {
        confirmed = 1;
    }
    if (confirmed) {
        g_playConfirmed = 1;
        if (player->IsHeld(0x400) || PcbSync_CountJoinedPcbsAdvancedKarts() == 1) {
            g_gameMode = GAMEMODE_GP;
            SetTimerModeEnabled(0);
            this->next = FLOW_CARD;
        } else {
            SetSyncTarget(FLOW_ENTRY);
            SetLocalPcbRole(1);
            this->next = FLOW_ENTRY;
        }
    } else if (this->timer == 0) {
        if (ready) {
            this->next = FLOW_FIGURE;
        } else if (PcbSync_AnyPeerConfirmed()) {
            this->next = FLOW_FIGURE_BT;
        }
    } else {
        this->timer--;
    }
    return this->next;
}
