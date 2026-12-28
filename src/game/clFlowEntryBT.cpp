/*
 * 0x8020DAA0..0x8020E2D8: battle entry flow. Shows how many cabinets have
 * joined and waits for the linked cabinets to sync; INPUT_CANCEL opens a
 * dialog that leaves for a solo Grand Prix instead. While it waits it also
 * has the card reader take in a card when the service settings allow it.
 */

#include "game/ChoicePanelClass.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/ChoicePanel.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/os_time.h"
#include "game/types/Sprite.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clInputInterface.h"
#include "game/types/clFlowProcess.h"
#include "game/types/clFlowEntryBT.h"
#include "game/BootDispatcher.h"
#include "game/clFlow.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
typedef clInputInterface InputPlayer;

/* Flow base (clFlowProcess constructor and destructor). */

extern "C" {
#include "game/types/BackupData.h"
int g_entryBTPeerAnimIds[5] = {
    6936, 6937, 6938, 6939, 7874
};
struct InputManager;
#include "game/InputMgr.h"
#include "game/PCBCheck.h"
#include "game/Sci2CardRW.h"
}

/* The versus entry wait: shows how many cabinets have joined and the time
 * left, and takes a card if the card reader is fitted and turned on. */
clFlowEntryBT::clFlowEntryBT() {
    SetSyncTarget(FLOW_ENTRY_BT + 1);
    SetLocalPcbRole(5);
    waiting = 1;
    startTime = OSGetTime();
    active = 0;
    finished = 0;
    dialog = 0;
    sync = PcbSyncTable_GetMyValue();
    peerCount = CountPeersInBattleWithRole(g_localPcbRole);
    icon = new Sprite(0x1E5, 1, 0.0f, 0.0f);
    fade = new Sprite(0x5B, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    state = -1;
    takeCard = 1;
    icon->SetAnimParam(6936, g_entryBTPeerAnimIds[peerCount]);
    if (!CardRwAvailable_Get() || CardRwOff_Get()) {
        takeCard = 0;
    } else if (!g_backupData.options.cardRwAvailable || !g_backupData.options.cardRw) {
        takeCard = 0;
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    SetupBgSprites(1);
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    if (takeCard) {
        card_send_insert_cmd_init();
    } else {
        icon->SetAnimParam(6945, 6944);
    }
}

clFlowEntryBT::~clFlowEntryBT() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    MenuInput_Disable();
    if (icon != 0) {
        icon->SetAnimParam(g_entryBTPeerAnimIds[peerCount], 6936);
    }
    delete dialog;
    delete icon;
    delete fade;
    FlowTimer_Set(-1.0f);
}

/* The item button tells the others this cabinet is in. With more than 3
 * seconds left, cancel opens the "play by yourself?" popup; yes leaves the
 * group and goes on as a GP player, and under 1.5 seconds left the popup is
 * answered no and closed. Returns the next flow once Step decides it. */
int clFlowEntryBT::Update() {
    InputPlayer *in;
    int n;

    RumbleUpdate();
    if (takeCard) {
        card_insert_state_machine();
    }
    n = CountPeersInBattleWithRole(g_localPcbRole);
    if (peerCount != n) {
        if (icon != 0) {
            icon->SetAnimParam(g_entryBTPeerAnimIds[peerCount], g_entryBTPeerAnimIds[n]);
        }
        peerCount = n;
    }
    sync = PcbSyncTable_GetMyValue();
    FlowTimer_Set(sync);
    {
        float s = sync;
        if (s < 6.0f && fade != 0) {
            fade->SetAnimTime(6.0f - s);
        }
    }
    if (icon != 0) {
        icon->AdvanceAnim(0.0165f);
    }
    if (state == -1) {
        Step();
        if (state != -1) {
            return state;
        }
    }
    in = GetInputManager()->GetPlayer(0);
    if (waiting) {
        int st = state;
        if (st == -1) {
            if (active) {
                int dir = 0;
                bool edge = false;
                if (finished) {
                    if (dialog != 0 && dialog->state == 6) {
                        delete dialog;
                        dialog = 0;
                        active = 0;
                    }
                } else if (sync < 1.5f) {
                    if (dialog != 0) {
                        ChoicePanel_Choose(dialog, 1, 0);
                        ChoicePanel_Close(dialog);
                    }
                    finished = 1;
                } else {
                    clMenuInput *ip = teSingleton<clMenuInput>::GetInstance();
                    if (ip != 0) {
                        bool e = ip->Decided();
                        dir = ip->dir;
                        edge = e;
                        if (e) {
                            SetRumbleMode(0, RUMBLE_FLASH, 1);
                        }
                    }
                }
                if (dialog != 0) {
                    ChoicePanel_Update(dialog, dir, edge);
                    if (!finished) {
                        if (dialog->Choice() == 1) {
                            ChoicePanel_Close(dialog);
                            finished = 1;
                        } else if (dialog->Choice() == 0) {
                            ChoicePanel_Close(dialog);
                            finished = 1;
                            g_gameMode = GAMEMODE_GP;
                            SetTimerModeEnabled(0);
                            SetLocalPcbRole(0);
                            state = FLOW_CARD;
                        }
                    }
                }
            } else if (sync > 3.0f && in->GetPressed(INPUT_CANCEL)) {
                SetRumbleMode(1, RUMBLE_FLASH, 1);
                active = 1;
                finished = 0;
                dialog = new ChoicePanel(1, 0, 9);
                dialog->showFrame = 1;
            }
        } else if (dialog != 0) {
            if (dialog->state == 6) {
                return st;
            }
            ChoicePanel_Update(dialog, 0, 0);
        } else {
            return st;
        }
    }
    if (sync > 0.0f && in->GetPressed(INPUT_ITEM)) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        PCBComm_SetEntryPressed();
    }
    return -1;
}

void clFlowEntryBT::Draw() {
    if (icon != 0) {
        icon->Draw();
    }
    if (sync < 6.0f && fade != 0) {
        fade->Draw();
    }
    if (dialog != 0) {
        ChoicePanel_Draw(dialog);
    }
}

/* When no cabinet is still entering, waits half a second for the host's go
 * and starts versus (or GP for a cabinet that is alone, role 0). */
int clFlowEntryBT::Step() {
    SetSyncTarget(FLOW_ENTRY_BT + 1);
    if (waiting) {
        if (PcbSync_CountConfirmedAtEntryOrFigure() == 0) {
            delete dialog;
            waiting = 0;
            startTime = OSGetTime();
            active = 0;
            finished = 0;
            dialog = 0;
        }
    } else {
        OSTime now = OSGetTime();
        if (OSTicksToMilliseconds(now - startTime) / 1000.0f >= 0.5f && PCBComm_ConfirmHostBattle()) {
            if (g_localPcbRole != 0) {
                g_gameMode = GAMEMODE_VS;
                SetTimerModeEnabled(1);
            } else {
                g_gameMode = GAMEMODE_GP;
                SetTimerModeEnabled(0);
            }
            state = FLOW_CARD;
        }
    }
    return state;
}
